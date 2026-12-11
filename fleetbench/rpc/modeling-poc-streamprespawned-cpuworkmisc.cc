// Copyright 2024 The Fleetbench Authors
//
// Licensed under the Apache License, Version 2.0 (the "License" );
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an " AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <limits.h>
#include <unistd.h>

#include <atomic>
#include <thread>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <sched.h>
#include <sys/mman.h>
#include <random>
#include <algorithm>
#include <fstream>
//#include <x86intrin.h>

#include "absl/flags/parse.h"
#include "absl/flags/flag.h"
#include "absl/log/log.h"
#include "fleetbench/rpc/protos/combo.h"
#include "snappy.h"
#if defined(USE_PROTO_SER_ACC) || defined(USE_PROTO_DES_ACC)
extern "C" {
#include "rerocc.h"
#include "proto_rocc.h"
#include "helpers.h"
}
#endif
#if defined(USE_COMPRESS_ACC) || defined(USE_DECOMPRESS_ACC)
extern "C" {
#include "rerocc.h"
#include "compress_rocc.h"
#include "helpers.h"
}
#endif
extern "C" {
#include "helpers.h"
#include "descriptor_printer.h"
#include "rerocc_scheduler.h"
#include "hacks.h"
#include "proto_rocc.h"
}
#include "ctpl_stl.h"
#include "concurrentqueue.h"
#include "injector.h"
#include "time_helpers.h"
#include "parse.h"
#include "oneapi/tbb/concurrent_vector.h"

ABSL_FLAG(uint64_t, stream_length, 16, "");
ABSL_FLAG(uint64_t, avg_time_between_arrivals_ns, 2000, "");
ABSL_FLAG(uint64_t, variations, 1, "");
ABSL_FLAG(std::string, cpuworkthreadtype, "INLINE", "");
enum CpuWorkThreadType {
    INLINE,
    PRESPAWNEDSIGNAL,
    PRESPAWNEDPOLL,
    THREADPOOLSIGNAL,
    THREADPOOLPOLL
};
ABSL_FLAG(std::string, program, "5", "");

uint8_t* compress_output_region;

inline void fake_compress_accelerator(const size_t mid, uint64_t& duration_ns) {
  ns_timepoint_t t_start_ns = mark_ns();

//#ifdef USE_COMPRESS_ACC
//  uint8_t* serstr;
//  size_t serlen;
//  Hacks_GetCompressInput(mid, &serstr, &serlen);
//  // TODO: good for 1 accelerator, more than that this might be contended
//  size_t comp_size = SnappyCompress(serstr, serlen, compress_output_region);
//#else
  busywait_sleep_cycles(Hacks_GetPreCompressedACCTimeC(mid));
//#endif

  duration_ns = markdiffnow_ns(t_start_ns);
  Hacks_PutPreCompressedACCTimeNs(mid, duration_ns);

  // LOG(INFO) << "mid: " << mid << " AccDuration v. Requested: " << duration_ns << "ns v. (" << acc_cycles / 3 << "ns, " << acc_cycles << "c)";
}

#define FAKE_CPU_WORK
inline void compress_cpu(const size_t mid, const char* uncompressed_input, const size_t uncompressed_input_size, uint64_t& duration_ns, uint64_t& duration_cycles) {
  cycles_timepoint_t t_start_cycles = mark_cycles();
  ns_timepoint_t t_start_ns = mark_ns();
#ifndef FAKE_CPU_WORK
  // by the time it gets here it's uncached and the predictions are cached
  std::string compstr;
  snappy::Compress(uncompressed_input, uncompressed_input_size, &compstr);
#else
  busywait_sleep_cycles(Hacks_GetPreCompressedCPUTimeC(mid));
#endif
  duration_cycles = markdiffnow_cycles(t_start_cycles);
  duration_ns = markdiffnow_ns(t_start_ns);
  Hacks_PutPreCompressedCPUTimeNs(mid, duration_ns);

  //    std::vector<uint64_t> duration_cycles_l;
  //    std::vector<uint64_t> duration_ns_l;
  //  for (int j = 0; j < 10; j++) {
  //      cycles_timepoint_t t0_cycles = mark_cycles();
  //      ns_timepoint_t t0_ns = mark_ns();

  //      std::string compstrinner;
  //      snappy::Compress(uncompressed_input, uncompressed_input_size, &compstrinner);

  //      uint64_t duration_cycles = markdiffnow_cycles(t0_cycles);
  //      uint64_t duration_ns = markdiffnow_ns(t0_ns);

  //      duration_cycles_l.push_back(duration_cycles);
  //      duration_ns_l.push_back(duration_ns);
  //  }

  //  for (const auto& v : duration_ns_l) {
  //      std::cout << v << ", ";
  //  }
  //  std::cout << std::endl;

  //  duration_cycles = duration_cycles_l.back();
  //  duration_ns = duration_ns_l.back();

  // try again... this should cache things
  //  t_start_cycles = mark_cycles();
  //  t_start_ns = mark_ns();
  //
  //  std::string compstr2;
  //  snappy::Compress(uncompressed_input, uncompressed_input_size, &compstr2);
  //
  //  duration_cycles = markdiffnow_cycles(t_start_cycles);
  //  duration_ns = markdiffnow_ns(t_start_ns);
}

struct CompressConsumerThreadData {
  size_t mid;
  const char* uncompressed_input;
  size_t uncompressed_input_size;
  std::atomic<uint64_t>* duration_ns;
  std::atomic<bool>* complete;
  bool* completena;
  std::condition_variable* cv;
};
moodycamel::ConcurrentQueue<CompressConsumerThreadData> cpu_compress_thread_data_queue(MAX_THREADS_USED);
std::mutex mtx;

inline void finish(std::atomic<uint64_t>* duration_ns, std::atomic<bool>* complete, bool* completena, std::condition_variable* cv, uint64_t& duration_ns_inner) {
  if (cv != nullptr) {
    std::lock_guard<std::mutex> lock(mtx);
    *duration_ns = duration_ns_inner;
    *complete = true;
    *completena = true;
    cv->notify_one();
  } else {
    *duration_ns = duration_ns_inner;
    *complete = true;
    *completena = true;
  }
}

void cpu_thread_function(const int id, const size_t mid, const char* uncompressed_input, const size_t uncompressed_input_size, std::atomic<uint64_t>* duration_ns, std::atomic<bool>* complete, bool* completena, std::condition_variable* cv) {
  uint64_t __unused;
  uint64_t duration_ns_inner;
  compress_cpu(mid, uncompressed_input, uncompressed_input_size, duration_ns_inner, __unused);
  finish(duration_ns, complete, completena, cv, duration_ns_inner);
}

std::atomic<size_t> cpuworkthread_count(0);
void cpu_thread_function_inf(std::stop_token stoken) {
  // try to cache this too
  uint64_t ignore1 = markdiffnow_ns(mark_ns());
  uint64_t ignore2 = markdiffnow_cycles(mark_cycles());

  ++cpuworkthread_count;

  CompressConsumerThreadData td;
  do {
    while (cpu_compress_thread_data_queue.try_dequeue(td)) {
      cpu_thread_function(0, td.mid, td.uncompressed_input, td.uncompressed_input_size, td.duration_ns, td.complete, td.completena, td.cv);
    }
  } while (!stoken.stop_requested());
}

// main_thread_id, state
struct StreamConsumerThreadData {
  size_t wait_cycles;
  const char* uncompressed_input;
  size_t uncompressed_input_size;
  size_t mid;
  CpuWorkThreadType cpu_work_thread_type;
  ctpl::thread_pool* pool;
};
moodycamel::ConcurrentQueue<StreamConsumerThreadData> thread_data_queue(MAX_THREADS_USED);
std::atomic<size_t> consumers_done(0);
size_t total_thread_data;

std::atomic<bool> start(false);

std::atomic<size_t> consumer_workers(0);

tbb::concurrent_vector<size_t> schedule_start_latencies;
tbb::concurrent_vector<size_t> schedule_end_latencies;

void thread_function_inf() {
  StreamConsumerThreadData td;
  bool items_left;

  // try to cache this too
  uint64_t ignore1 = markdiffnow_ns(mark_ns());
  uint64_t ignore2 = markdiffnow_cycles(mark_cycles());

  ns_timepoint_t begin_op_generic;
  ns_timepoint_t end_schedule_start;
  ns_timepoint_t post_acc_op_complete;
  ns_timepoint_t done_op_acc;

  ++consumer_workers;
  while (!start) {}

  do {
    items_left = false;
    while (thread_data_queue.try_dequeue(td)) {
      items_left = true;

      busywait_sleep_cycles(td.wait_cycles);

      //auto start_ns = mark_ns();
      //{
      //    std::lock_guard<std::mutex> lock(mtxst);
      //    actual_start_times.push_back({start_ns, td.mid});
      //}

#ifdef DETAILED_STATS
      begin_op_generic = mark_ns();
#endif
      metadata_t metadata;
      metadata.mid = td.mid;
      Sched_plan(&metadata);
#ifdef DETAILED_STATS
      end_schedule_start = mark_ns();
#endif
      if (metadata.given_accelerator) {
        fake_compress_accelerator(td.mid, metadata.runtime_ns);
#ifdef DETAILED_STATS
        post_acc_op_complete = mark_ns();
#endif
        Sched_release(&metadata);
#ifdef DETAILED_STATS
        done_op_acc = mark_ns();
#endif
      } else {
        //auto start_ns_ts = mark_ns();
        std::atomic<bool> complete = false;
        bool completena = false;
        std::atomic<uint64_t> duration_ns;
        std::condition_variable cv;
        switch (td.cpu_work_thread_type) {
            case INLINE:
                {
                cpu_thread_function(0, td.mid, td.uncompressed_input, td.uncompressed_input_size, &duration_ns, &complete, &completena, nullptr);
                metadata.runtime_ns = duration_ns;
                }
                break;
            case THREADPOOLSIGNAL:
                {
                td.pool->push(cpu_thread_function, td.mid, td.uncompressed_input, td.uncompressed_input_size, &duration_ns, &complete, &completena, &cv);
                {
                    std::unique_lock<std::mutex> lock(mtx);
                    cv.wait(lock, [&completena]{ return completena; });
                    metadata.runtime_ns = duration_ns;
                }
                }
                break;
            case THREADPOOLPOLL:
                {
                td.pool->push(cpu_thread_function, td.mid, td.uncompressed_input, td.uncompressed_input_size, &duration_ns, &complete,  &completena, nullptr);
                while (!complete) {}
                metadata.runtime_ns = duration_ns;
                }
                break;
            case PRESPAWNEDSIGNAL:
                {
                CompressConsumerThreadData ctd = {td.mid, td.uncompressed_input, td.uncompressed_input_size, &duration_ns, &complete, &completena, &cv};
                cpu_compress_thread_data_queue.enqueue(ctd);
                {
                    std::unique_lock<std::mutex> lock(mtx);
                    cv.wait(lock, [&completena]{ return completena; });
                    metadata.runtime_ns = duration_ns;
                }
                }
                break;
            case PRESPAWNEDPOLL:
                {
                CompressConsumerThreadData ctd = {td.mid, td.uncompressed_input, td.uncompressed_input_size, &duration_ns, &complete, &completena, nullptr};
                cpu_compress_thread_data_queue.enqueue(ctd);
                while (!complete) {}
                metadata.runtime_ns = duration_ns;
                }
                break;
        }
        //auto end_ns_ts = mark_ns();
        //LOG(INFO).NoPrefix() << "CPURT: MID: " << td.mid << " PURERT: " << metadata.runtime_ns << " DELAYT: " << markdiff_ns(start_ns_ts, end_ns_ts) - metadata.runtime_ns;
        //metadata.runtime_ns = markdiff_ns(start_ns_ts, end_ns_ts);
#ifdef DETAILED_STATS
        post_acc_op_complete = mark_ns();
#endif
        Sched_release(&metadata);
#ifdef DETAILED_STATS
        done_op_acc = mark_ns();
#endif
      }

      schedule_start_latencies.push_back(markdiff_ns(begin_op_generic, end_schedule_start));
      schedule_end_latencies.push_back(markdiff_ns(post_acc_op_complete, done_op_acc));
    }
  } while (items_left || consumers_done.fetch_add(1, std::memory_order_acq_rel) + 1 == total_thread_data);
}

int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);

  std::string cpuworkthreadtype_str = absl::GetFlag(FLAGS_cpuworkthreadtype);
  CpuWorkThreadType cpuworkthreadtype;
  if (cpuworkthreadtype_str == "INLINE") {
    cpuworkthreadtype = INLINE;
  } else if (cpuworkthreadtype_str == "PRESPAWNEDSIGNAL") {
    cpuworkthreadtype = PRESPAWNEDSIGNAL;
  } else if (cpuworkthreadtype_str == "PRESPAWNEDPOLL") {
    cpuworkthreadtype = PRESPAWNEDPOLL;
  } else if (cpuworkthreadtype_str == "THREADPOOLSIGNAL") {
    cpuworkthreadtype = THREADPOOLSIGNAL;
  } else if (cpuworkthreadtype_str == "THREADPOOLPOLL") {
    cpuworkthreadtype = THREADPOOLPOLL;
  } else {
    LOG(ERROR) << "Wrong cpuworkthreadtype: " << cpuworkthreadtype_str;
    exit(1);
  }
  LOG(INFO) << "Running with " << cpuworkthreadtype_str;

#if defined(USE_COMPRESS_ACC)
  size_t tmp0;
  uint8_t* compress_output_region = (uint8_t*)AllocAligned(512<<10, &tmp0);// Allocate output buffer?
  ForcePagedInOverride((void*)compress_output_region, tmp0, true);
#endif

  std::map<std::tuple<std::string, std::string, size_t, size_t>, RuntimeValues> dataMap = prior_runtimes("accdata.csv");

  std::mt19937 generator(1234);

  const size_t stream_length = absl::GetFlag(FLAGS_stream_length);
  const size_t avg_time_between_arrivals_ns = absl::GetFlag(FLAGS_avg_time_between_arrivals_ns);
  const size_t variations = absl::GetFlag(FLAGS_variations);
  const size_t max_num_threads = MAX_THREADS_USED;
  const std::string program = absl::GetFlag(FLAGS_program);

  schedule_start_latencies.reserve(stream_length);
  schedule_end_latencies.reserve(stream_length);

  std::vector<std::string> serialized_strings;
  float conversion_factor;
  {
    // share arena between all messages created
    google::protobuf::Arena arena;
    std::string s_(1 << 20, 'a'); // really unused

    // TODO: programatic, choose acc numbers from what, choose which program

    std::vector<google::protobuf::MessageLite*> message_buffers_;
    std::vector<size_t> acc_estimates_ns_;
    for (auto const& pair : *fleetbench::rpc::kPrograms) {
      if (pair.first != "Fleet" && pair.first != "Minimal") {
        for (size_t j = 0; j < fleetbench::rpc::kMaxMessagesPerProgram; j++) {
          for (size_t k = 0; k < fleetbench::rpc::kMaxSettersPerMessage; k++) {
            if (pair.first == program) {
              fleetbench::rpc::RequestMessage* msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
              fleetbench::rpc::RequestMessage_Set(pair.first, j, k, msg, &s_);
              message_buffers_.push_back(msg);
              auto& v0 = dataMap[std::make_tuple(std::string("REQ"), std::string(pair.first), j, k)];
              acc_estimates_ns_.push_back(v0.CompRuntime);

              fleetbench::rpc::ResponseMessage* msg2 = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena);
              fleetbench::rpc::ResponseMessage_Set(pair.first, j, k, msg2, &s_);
              message_buffers_.push_back(msg2);
              auto& v1 = dataMap[std::make_tuple(std::string("RSP"), std::string(pair.first), j, k)];
              acc_estimates_ns_.push_back(v1.CompRuntime);
            }
          }
        }
      }
    }

    assert(message_buffers_.size() == acc_estimates_ns_.size());

    // try to have the steady_clock code and tsc code cached to avoid timing issues
    uint64_t ignore1 = markdiffnow_ns(mark_ns());
    LOG(INFO) << "Ignore this: " << ignore1 << "ns";
    uint64_t ignore2 = markdiffnow_cycles(mark_cycles());
    LOG(INFO) << "Ignore this: " << ignore2 << "c";

    auto s_ns = mark_ns();
    auto s_c = mark_cycles();
    auto e_ns = mark_ns();
    auto e_c = mark_cycles();
    auto diff_ns = markdiff_ns(s_ns, e_ns);
    auto diff_c = markdiff_cycles(s_c, e_c);
    conversion_factor = (float)diff_c / diff_ns;
    LOG(INFO) << "ConversionFactor: " << conversion_factor << " diffc,diffns: " << diff_c << "," << diff_ns;

    std::shuffle(message_buffers_.begin(), message_buffers_.end(), generator); // shuffle to attempt to make things uncached (since same messages but different fills in order are cached)
    for (size_t i = 0; i < message_buffers_.size(); i++) {
      message_buffers_[i]->SetUniqueId(i);

      uint64_t size = message_buffers_[i]->ByteSizeLong();
      uint8_t* buf = new uint8_t[size];
      // call ByteSize then SerializeToArrayWithCachedSizes (to avoid another ByteSize call internally)
      message_buffers_[i]->SerializeWithCachedSizesToArray(buf);

      std::vector<uint64_t> duration_cycles_l;
      std::vector<uint64_t> duration_ns_l;

      std::string compstr;
      for (int j = 0; j < 1; j++) {
        cycles_timepoint_t t0_cycles = mark_cycles();
        ns_timepoint_t t0_ns = mark_ns();

        std::string compstrinner;
        snappy::Compress((const char*)buf, size, &compstrinner);

        uint64_t duration_cycles = markdiffnow_cycles(t0_cycles);
        uint64_t duration_ns = markdiffnow_ns(t0_ns);

        duration_cycles_l.push_back(duration_cycles);
        duration_ns_l.push_back(duration_ns);
        compstr = compstrinner;
      }

#ifdef USE_COMPRESS_ACC
      cycles_timepoint_t t0_cycles = mark_cycles();
      ns_timepoint_t t0_ns = mark_ns();

      rr_acquire_single(0, 0);
      rr_set_opc(SNAPPY_COMP_OPCODE, 0);

      size_t comp_size = SnappyCompress(buf, size, compress_output_region);

      rr_release(0);

      size_t acc_cycles_est = markdiffnow_cycles(t0_cycles);
      size_t acc_ns_est = markdiffnow_ns(t0_ns);
#else
      size_t acc_cycles_est = (float)acc_estimates_ns_[i] * conversion_factor;
      size_t acc_ns_est = acc_estimates_ns_[i];
#endif

      uint64_t duration_cycles = *std::max_element(duration_cycles_l.begin(), duration_cycles_l.end());
      uint64_t duration_ns = *std::max_element(duration_ns_l.begin(), duration_ns_l.end());

      // something went wrong with the CPU measurement (i.e. cached), so make the runtime more realistic
      if (duration_ns < acc_ns_est) {
          LOG(INFO).NoPrefix() << "Runtime warning: " << duration_ns << " < " << acc_ns_est << ". Adjusting...";
          duration_ns = acc_ns_est * 4;
          duration_cycles = acc_cycles_est * 4;
      }

      serialized_strings.push_back(std::string((char*)buf, size));
      // TODO: hack, this is overridden to use the input to compression (instead of the compression itself)
      Hacks_InitPreCompressedData(i, buf, size, duration_ns, acc_ns_est, duration_cycles, acc_cycles_est); // used for fake acc. PoC
      Sched_init_estimates(i, compstr.length(), duration_ns, acc_ns_est); // used for scheduler (needs ns if using time across threads - can't use cycles)
    }
  }

  std::uniform_int_distribution<> uniform_distribution(0, serialized_strings.size() - 1);
  std::exponential_distribution<> exp_distribution((float)1 / avg_time_between_arrivals_ns);

  std::vector<std::vector<size_t>> id_groups;
  std::vector<std::vector<size_t>> arrival_time_between_groups;
  for (size_t v = 0; v < variations; ++v) {
    std::vector<size_t> id(stream_length);
    std::vector<size_t> arrival_time_between(stream_length);
    for (size_t i = 0; i < stream_length; i++) {
      id[i] = uniform_distribution(generator);
      arrival_time_between[i] = i == 0 ? 0 : exp_distribution(generator);
    }
    id_groups.push_back(id);
    arrival_time_between_groups.push_back(arrival_time_between);
  }

  srand(12345); // init random number (constant for now), must be after any C++ random number sampling
  Sched_init();

  // now do the cross
  for (size_t i = 0; i < variations; ++i) {
    for (size_t j = 0; j < variations; ++j) {
      for (size_t round = 0; round < 1; round++) {
        // string, id, arrival_time_in_cycles
        std::vector<std::tuple<std::string, size_t, size_t>> payload_stream_strings(stream_length);
        size_t cur_time = 0;
        for (size_t k = 0; k < stream_length; k++) {
            cur_time += arrival_time_between_groups[j][k] * conversion_factor;
            payload_stream_strings[k] = std::make_tuple(serialized_strings[id_groups[i][k]], id_groups[i][k], cur_time);
        }

        total_thread_data = stream_length;
        //actual_start_times.reserve(stream_length);

        // spawn cpu worker threads
        ctpl::thread_pool* cpu_work_pool;
        std::vector<std::thread> cpuworkthreads;
        std::stop_source stop_source;
        switch (cpuworkthreadtype) {
            case PRESPAWNEDSIGNAL:
            case PRESPAWNEDPOLL:
            for (size_t k = 0; k < max_num_threads; k++) {
                std::thread thread(cpu_thread_function_inf, stop_source.get_token());
                cpuworkthreads.push_back(std::move(thread));
            }
            while (cpuworkthread_count != max_num_threads) {}
            break;
            case THREADPOOLSIGNAL:
            case THREADPOOLPOLL:
            cpu_work_pool = new ctpl::thread_pool(max_num_threads);
            break;
        }

        // allocate stream data into queues
        for (size_t k = 0; k < stream_length; k++) {
            const auto& [istring, id, arrt_cycles] = payload_stream_strings[k];
            StreamConsumerThreadData td = {arrt_cycles, istring.c_str(), istring.size(), id, cpuworkthreadtype, cpu_work_pool};
            thread_data_queue.enqueue(td);
        }

        // spawn stream workers
        std::vector<std::thread> consumers;
        for (size_t k = 0; k < max_num_threads; k++) {
            std::thread thread(thread_function_inf);
            consumers.push_back(std::move(thread));
        }

        // start work once all threads are ready
        while (consumer_workers != max_num_threads) {}
        start = true;

        for (auto& thread : consumers) {
            thread.join();
        }

        // terminate cpu worker threads
        switch (cpuworkthreadtype) {
            case PRESPAWNEDSIGNAL:
            case PRESPAWNEDPOLL:
            stop_source.request_stop();
            for (auto& thread : cpuworkthreads) {
                thread.join();
            }
            break;
            case THREADPOOLSIGNAL:
            case THREADPOOLPOLL:
            cpu_work_pool->stop(true);
            delete cpu_work_pool;
            break;
        }

        cpuworkthread_count = 0;
        consumer_workers = 0;
        start = false;
        Sched_flush_file();
        LOG(INFO).NoPrefix() << "Variation: " << (i*variations)+j;


        // arrival time ns, cpu pred. ns, acc pred. ns, length - to match the same format as the model
        std::vector<std::tuple<size_t, size_t, size_t, size_t>> to_file_data;
        for (size_t k = 0; k < stream_length; k++) {
            const auto& [istring, id, arrt_cycles] = payload_stream_strings[k];
            size_t actual_cpu_ns = Hacks_GetPreCompressedCPUTimeNsActual(id);
            if (actual_cpu_ns == 0) {
                actual_cpu_ns = Hacks_GetPreCompressedCPUTimeNs(id);
            }
            size_t actual_acc_ns = Hacks_GetPreCompressedACCTimeNsActual(id);
            if (actual_acc_ns == 0) {
                actual_acc_ns = Hacks_GetPreCompressedACCTimeNs(id);
            }
            to_file_data.push_back(std::make_tuple(arrt_cycles / conversion_factor, actual_cpu_ns, actual_acc_ns, id));
        }
        write_file(absl::StrCat("var", (i*variations)+j, ".txt"), to_file_data);

#ifdef DETAILED_STATS
        // HACK: abuse the output of the write_file func
        std::vector<std::tuple<size_t, size_t, size_t, size_t>> stats_data;
        stats_data.push_back(std::make_tuple(0,0,0,0));
        stats_data.push_back(std::make_tuple(0,0,0,0));
        stats_data.push_back(get_vector_stats(std::vector<size_t>(schedule_start_latencies.begin(), schedule_start_latencies.end())));
        stats_data.push_back(get_vector_stats(std::vector<size_t>(schedule_end_latencies.begin(), schedule_end_latencies.end())));
        stats_data.push_back(std::make_tuple(0,0,0,0));
        stats_data.push_back(std::make_tuple(0,0,0,0));
        stats_data.push_back(std::make_tuple(0,0,0,0));
        write_file(absl::StrCat("stats", (i*variations)+j, ".txt"), stats_data);

        schedule_start_latencies.clear();
        schedule_end_latencies.clear();

        schedule_start_latencies.reserve(stream_length);
        schedule_end_latencies.reserve(stream_length);
#endif
      }
    }
  }

  return 0;
}
