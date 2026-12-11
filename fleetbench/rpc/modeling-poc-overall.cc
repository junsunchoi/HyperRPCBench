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

#include "absl/strings/str_join.h"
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
#include "oneapi/tbb/concurrent_unordered_map.h"
#include "oneapi/tbb/concurrent_vector.h"
//#ifdef __x86_64__
//#include <immintrin.h>
//#endif

#ifndef KEEP_ASSERTS
#define assert(x) (x)
#endif

ABSL_FLAG(uint64_t, stream_length, 16, "");
ABSL_FLAG(uint64_t, avg_time_between_arrivals_ns, 2000, "");
ABSL_FLAG(uint64_t, variations, 1, "");
// obtained by, polling cost is roughly 8Kns. So for the cost to be less than ~25% you need the prediction to be more than 24K (24+8=32/4=25%)
ABSL_FLAG(uint64_t, heuristic_for_steal, 24000, "");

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
}

struct CompressConsumerThreadData {
  size_t mid;
  const char* uncompressed_input;
  size_t uncompressed_input_size;
  std::atomic<uint64_t>* duration_ns;
  std::atomic<bool>* complete;
  std::atomic<bool>* killed;
  std::thread::id main_tid;
};
moodycamel::ConcurrentQueue<CompressConsumerThreadData> cpu_compress_thread_data_queue;

struct State {
  size_t mid;
  ns_timepoint_t start_ns;
  std::atomic<bool>* killed;
#ifdef DETAILED_STATS
  ns_timepoint_t kill_ns;
#endif
  ns_timepoint_t complete_ns;
};
tbb::concurrent_unordered_map<std::thread::id, State> thread_state;
std::mutex mtx;

std::atomic<size_t> cpu_worker_thread_count(0);
void cpu_thread_function_inf(std::stop_token stoken) {
  ++cpu_worker_thread_count;

  CompressConsumerThreadData td;
  do {
    while (cpu_compress_thread_data_queue.try_dequeue(td)) {
      // construct here
      assert(!thread_state.contains(td.main_tid));
      thread_state[td.main_tid] = {td.mid, mark_ns(), td.killed};
      // signal to main thread it was constructed

      uint64_t __unused;
      uint64_t duration_ns_inner;
      compress_cpu(td.mid, td.uncompressed_input, td.uncompressed_input_size, duration_ns_inner, __unused);

      // if map element wasn't deleted yet, then signal completion and set times
      {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = thread_state.find(td.main_tid);
        if (it != thread_state.end() && !*it->second.killed) {
            //LOG(INFO) << "Setting CPU comp + notify: " << td.main_tid;
            it->second.complete_ns = mark_ns();
            *td.complete = true; // only 1 thread can modify no need for lock
            *td.duration_ns = duration_ns_inner;
            //LOG(INFO) << "Done here: " << td.main_tid;
        }
      }
    }
  } while (!stoken.stop_requested());
}

// main_thread_id, state
struct StreamConsumerThreadData {
  size_t wait_cycles;
  const char* uncompressed_input;
  size_t uncompressed_input_size;
  size_t mid;
  size_t heuristic_for_steal;
};
moodycamel::ConcurrentQueue<StreamConsumerThreadData> thread_data_queue;
std::atomic<size_t> consumers_done(0);
size_t total_thread_data;

std::atomic<bool> start(false);

std::atomic<size_t> stream_consumer_worker_thread_count(0);

tbb::concurrent_vector<size_t> check_insertion_latency;
tbb::concurrent_vector<size_t> schedule_start_latencies;
tbb::concurrent_vector<size_t> schedule_end_latencies;
tbb::concurrent_vector<size_t> kill_latencies;
tbb::concurrent_vector<size_t> enqueue_latencies;
tbb::concurrent_vector<size_t> kill_cleanup_latencies;
tbb::concurrent_vector<size_t> markcomplete_to_actualcomplete;
tbb::concurrent_vector<size_t> markkilled_to_startacc;

struct MWaitVariables {
    std::atomic<bool> complete;
    std::atomic<bool> killed;
};

void thread_function_inf() {
  const std::thread::id id = std::this_thread::get_id();
  StreamConsumerThreadData td;
  bool items_left;

  // try to cache this too
  uint64_t ignore1 = markdiffnow_ns(mark_ns());
  uint64_t ignore2 = markdiffnow_cycles(mark_cycles());

  ++stream_consumer_worker_thread_count;
  while (!start) {}

  do {
    items_left = false;
    while (thread_data_queue.try_dequeue(td)) {
      items_left = true;

      busywait_sleep_cycles(td.wait_cycles);

#ifdef DETAILED_STATS
      const auto begin_op_generic = mark_ns();
#endif
      metadata_t metadata;
      metadata.size = td.uncompressed_input_size;
      metadata.acc_type = COMPRESS;
      metadata.mid = td.mid;
      schedule_run_on_acc(&metadata);
#ifdef DETAILED_STATS
      const auto end_schedule_start = mark_ns();
      schedule_start_latencies.push_back(markdiff_ns(begin_op_generic, end_schedule_start));
#endif
post_schedule:
      if (metadata.given_accelerator) {
        fake_compress_accelerator(td.mid, metadata.runtime_ns);

#ifdef DETAILED_STATS
        const auto post_acc_op_complete = mark_ns();
#endif
        schedule_release_and_update(&metadata);
#ifdef DETAILED_STATS
        const auto done_op_acc = mark_ns();
        schedule_end_latencies.push_back(markdiff_ns(post_acc_op_complete, done_op_acc));
        const auto done_op_acc_again = mark_ns();
#endif

        if (!thread_state.empty()) {
            // something running on the CPU at the time
            std::lock_guard<std::mutex> lock(mtx); // needed so that you can sync. the erase and the iteration

            // pick something to kill (potentially)
            auto cur_state_it = thread_state.begin();
            float cur_min_pred_acc = INFINITY;
            for (auto it = thread_state.begin(); it != thread_state.end(); it++) {
              // get the predictions
              size_t cpu_prediction, acc_prediction;
              schedule_acc_compress_runtime_ns(it->second.mid, &cpu_prediction, &acc_prediction);
              int64_t cpu_time_remaining_ns = cpu_prediction - markdiffnow_ns(it->second.start_ns);

              /*
                 Signal to kill (through polling) + Kill State Cleanup + Schedule Start (force) + Acc. Predition + Schedule End + Kill?
                 vs
                 CPU time remaining + signal (through polling) + kill state cleanup + schedule end

                 which if simplified is

                 Schedule Start (forced) + Acc. Prediction + Kill?
                 vs
                 CPU Time Remaining
              */
              // compare based on the heuristic #1 - does it make sense (greedily)
              if ((cpu_time_remaining_ns >= 0) && (acc_prediction + DELAY_TIME_NS < cpu_time_remaining_ns)) {
                //LOG(INFO) << "ID:" << it->first << " TimeComp: " << acc_prediction << " v " << cpu_time_remaining_ns;
                // could work! sort by SRTF
                if (acc_prediction < cur_min_pred_acc) {
                  cur_min_pred_acc = acc_prediction;
                  cur_state_it = it;
                }
              }
            }

            // if you have something to kill (and it isn't already killed by another thread), kill it
            if (cur_min_pred_acc != INFINITY) {
                if (!*cur_state_it->second.killed) {
                    //LOG(INFO) << "KillSrc: " << id << " FoundId: " << cur_state_it->first;
#ifdef DETAILED_STATS
                    cur_state_it->second.kill_ns = mark_ns();
#endif
                    *cur_state_it->second.killed = true;
                }
            }
        }

#ifdef DETAILED_STATS
        const auto done_attempt_kill = mark_ns();
        kill_latencies.push_back(markdiff_ns(done_op_acc_again, done_attempt_kill));
#endif
      } else {
        if (Hacks_GetPreCompressedCPUTimeC(td.mid) < td.heuristic_for_steal) {
            uint64_t __unused;
            compress_cpu(td.mid, td.uncompressed_input, td.uncompressed_input_size, metadata.runtime_ns, __unused);
        } else {
            alignas(64) MWaitVariables mw = {false, false};
            std::atomic<uint64_t> duration_ns;

#ifdef DETAILED_STATS
            const auto enqueue_start = mark_ns();
#endif

            CompressConsumerThreadData ctd = {td.mid, td.uncompressed_input, td.uncompressed_input_size, &duration_ns, &mw.complete, &mw.killed, id};
            cpu_compress_thread_data_queue.enqueue(ctd);

#ifdef DETAILED_STATS
            const auto enqueue_end = mark_ns();
            enqueue_latencies.push_back(markdiff_ns(enqueue_start, enqueue_end));
#endif

            while (!(mw.complete || mw.killed)) {}

#ifdef DETAILED_STATS
            const auto post_poll_signal = mark_ns();

            //LOG(INFO) << "Something happened: " << id << ": " << mw.complete << ", " << mw.killed;
            if (mw.complete) {
                markcomplete_to_actualcomplete.push_back(markdiff_ns(thread_state[id].complete_ns, post_poll_signal));
            } else {
                markkilled_to_startacc.push_back(markdiff_ns(thread_state[id].kill_ns, post_poll_signal));
            }

            const auto pre_kill_cleanup = mark_ns();
#endif

            {
                std::lock_guard<std::mutex> lock(mtx);
                thread_state.unsafe_erase(id); // delete, either was completed or was killed, in either case don't track it - if it doesn't exist it just returns 0
            }

#ifdef DETAILED_STATS
            const auto post_kill_cleanup = mark_ns();
            kill_cleanup_latencies.push_back(markdiff_ns(pre_kill_cleanup, post_kill_cleanup));
#endif

            if (mw.complete) {
                //LOG(INFO) << "Release on : " << id << " ran on CPU";
                // fallthrough
                metadata.runtime_ns = duration_ns;
            } else {
                //LOG(INFO) << "KillDest: " << id << " running on ACC";
                // killed
#ifdef DETAILED_STATS
                const auto pre_sched_start = mark_ns();
#endif
                schedule_override_grab_acc(&metadata);
#ifdef DETAILED_STATS
                const auto post_sched_start = mark_ns();
                schedule_start_latencies.push_back(markdiff_ns(pre_sched_start, post_sched_start));
#endif
                //LOG(INFO) << "Release ACC (stolen): " << id;
                goto post_schedule;
            }
        }

#ifdef DETAILED_STATS
        const auto start_rel = mark_ns();
#endif
        schedule_release_and_update(&metadata);
#ifdef DETAILED_STATS
        const auto end_rel = mark_ns();
        schedule_end_latencies.push_back(markdiff_ns(start_rel, end_rel));
#endif
      }
    }
  } while (items_left || consumers_done.fetch_add(1, std::memory_order_acq_rel) + 1 == total_thread_data);
}

#define USE_PRERECORDED_ACC_TIMES

int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);
  const size_t stream_length = absl::GetFlag(FLAGS_stream_length);
  const size_t avg_time_between_arrivals_ns = absl::GetFlag(FLAGS_avg_time_between_arrivals_ns);
  const size_t variations = absl::GetFlag(FLAGS_variations);
  const size_t heuristic_for_steal = absl::GetFlag(FLAGS_heuristic_for_steal);
  const size_t max_num_threads = MAX_THREADS_USED;

  // try to have the steady_clock code and tsc code cached to avoid timing issues
  LOG(INFO) << "Ignore this: " << markdiffnow_ns(mark_ns()) << "ns ~= " << markdiffnow_cycles(mark_cycles()) << "c";
  const auto s_ns = mark_ns();
  const auto s_c = mark_cycles();
  const auto e_ns = mark_ns();
  const auto e_c = mark_cycles();
  const auto diff_ns = markdiff_ns(s_ns, e_ns);
  const auto diff_c = markdiff_cycles(s_c, e_c);
  float conversion_factor = (float)diff_c / diff_ns;
  LOG(INFO) << "ConversionFactor: " << conversion_factor << " diffc,diffns: " << diff_c << "," << diff_ns;

  std::vector<size_t> insertion_latencies;
  check_insertion_latency.reserve(stream_length);
  for (size_t i = 0; i < stream_length; i++) {
      const auto s = mark_ns();
      check_insertion_latency.push_back(0);
      const auto e = mark_ns();
      insertion_latencies.push_back(markdiff_ns(s, e));
  }
  LOG(INFO).NoPrefix() << "InsertLatency: Stats: " << absl::StrJoin(get_vector_stats(insertion_latencies), ",") << " Vals: " << absl::StrJoin(insertion_latencies, ",");

  schedule_start_latencies.reserve(stream_length);
  schedule_end_latencies.reserve(stream_length);
  kill_latencies.reserve(stream_length);
  enqueue_latencies.reserve(stream_length);
  kill_cleanup_latencies.reserve(stream_length);
  markcomplete_to_actualcomplete.reserve(stream_length);
  markkilled_to_startacc.reserve(stream_length);

  std::mt19937 generator(1234);

#if defined(USE_COMPRESS_ACC)
  size_t tmp0;
  compress_output_region = (uint8_t*)AllocAligned(512 << 10, &tmp0); // 512MB
  ForcePagedInOverride((void*)compress_output_region, tmp0, true);
#endif

#ifdef USE_PRERECORDED_ACC_TIMES
  std::map<std::tuple<std::string, std::string, size_t, size_t>, RuntimeValues> dataMap = prior_runtimes("accdata.csv");
#endif

  std::vector<std::string> serialized_strings;
  {
    google::protobuf::Arena arena; // share arena for all messages
    std::string s_(1 << 20, 'a'); // unused but needed (since we override with hypercompress data)

    // TODO: make programatic, choose acc numbers from what, choose which program
    std::vector<google::protobuf::MessageLite*> message_buffers_;
    std::vector<size_t> acc_estimates_ns_;
    for (auto const& pair : *fleetbench::rpc::kPrograms) {
      if (pair.first != "Fleet" && pair.first != "Minimal") {
        for (size_t j = 0; j < fleetbench::rpc::kMaxMessagesPerProgram; j++) {
          for (size_t k = 0; k < fleetbench::rpc::kMaxSettersPerMessage; k++) {
            if (pair.first == "5") {
              fleetbench::rpc::RequestMessage* msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
              fleetbench::rpc::RequestMessage_Set(pair.first, j, k, msg, &s_);
              message_buffers_.push_back(msg);
#ifdef USE_PRERECORDED_ACC_TIMES
              auto& v0 = dataMap[std::make_tuple(std::string("REQ"), std::string(pair.first), j, k)];
              acc_estimates_ns_.push_back(v0.CompRuntime);
#else
              acc_estimates_ns_.push_back(0);
#endif

              fleetbench::rpc::ResponseMessage* msg2 = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena);
              fleetbench::rpc::ResponseMessage_Set(pair.first, j, k, msg2, &s_);
              message_buffers_.push_back(msg2);
#ifdef USE_PRERECORDED_ACC_TIMES
              auto& v1 = dataMap[std::make_tuple(std::string("RSP"), std::string(pair.first), j, k)];
              acc_estimates_ns_.push_back(v1.CompRuntime);
#else
              acc_estimates_ns_.push_back(0);
#endif
            }
          }
        }
      }
    }

    assert(message_buffers_.size() == acc_estimates_ns_.size());

    // TODO: shuffling isn't sufficient to uncache all items, tbd on how to uncache the items
    //       this is semi-ok to make some things uncached (since same messages but different fills in order are cached)
    std::shuffle(message_buffers_.begin(), message_buffers_.end(), generator);
    for (size_t i = 0; i < message_buffers_.size(); i++) {
      message_buffers_[i]->SetUniqueId(i);

      // serialize
      uint64_t size = message_buffers_[i]->ByteSizeLong();
      uint8_t* buf = new uint8_t[size];
      // call ByteSize then SerializeToArrayWithCachedSizes (to avoid another ByteSize call internally)
      message_buffers_[i]->SerializeWithCachedSizesToArray(buf);

      std::vector<uint64_t> duration_cycles_l;
      std::vector<uint64_t> duration_ns_l;

#define INNER_RUNS 1
      std::string compstr;
      for (int j = 0; j < INNER_RUNS; j++) {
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

      uint64_t duration_cycles = *std::max_element(duration_cycles_l.begin(), duration_cycles_l.end());
      uint64_t duration_ns = *std::max_element(duration_ns_l.begin(), duration_ns_l.end());

#ifndef USE_PRERECORDED_ACC_TIMES
#ifndef USE_COMPRESS_ACC
#error "NEED USE_COMPRESS_ACC if no USE_PRERECORDED_ACC_TIMES"
#endif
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
      size_t acc_ns_est = acc_estimates_ns_[i]
#endif

      // something went wrong with the CPU measurement (i.e. cached), so make the runtime more realistic
      if (duration_ns < acc_ns_est) {
          duration_ns *= duration_ns;
          duration_cycles *= duration_cycles;
      }

      serialized_strings.push_back(std::string((char*)buf, size));
      Hacks_InitPreCompressedData(i, (uint8_t*)compstr.c_str(), compstr.length(), duration_ns, acc_ns_est, duration_cycles, acc_cycles_est); // used for fake acc. PoC
      Sched_InitEstimatedCompressCPUThroughput(i, compstr.length(), duration_ns, acc_ns_est); // used for scheduler (needs ns if using time across threads - can't use cycles)
    }
  }

  // form variations of payloads streams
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
  init_scheduler();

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

        // spawn cpu worker threads
        std::vector<std::thread> cpuworkthreads;
        std::stop_source stop_source;
        for (size_t k = 0; k < max_num_threads; k++) {
            std::thread thread(cpu_thread_function_inf, stop_source.get_token());
            cpuworkthreads.push_back(std::move(thread));
        }
        while (cpu_worker_thread_count != max_num_threads) {}

        // allocate stream data into queues
        for (size_t k = 0; k < stream_length; k++) {
            const auto& [istring, id, arrt_cycles] = payload_stream_strings[k];
            StreamConsumerThreadData td = {arrt_cycles, istring.c_str(), istring.size(), id, heuristic_for_steal};
            thread_data_queue.enqueue(td);
        }

        // spawn stream workers
        std::vector<std::thread> consumers;
        for (size_t k = 0; k < max_num_threads; k++) {
            std::thread thread(thread_function_inf);
            consumers.push_back(std::move(thread));
        }

        // start work once all threads are ready
        while (stream_consumer_worker_thread_count != max_num_threads) {}
        start = true;

        for (auto& thread : consumers) {
            thread.join();
        }

        // terminate cpu worker threads
        stop_source.request_stop();
        for (auto& thread : cpuworkthreads) {
            thread.join();
        }

        cpu_worker_thread_count = 0;
        stream_consumer_worker_thread_count = 0;
        start = false;
        schedule_flush_file();
        LOG(INFO).NoPrefix() << "Variation: " << (i*variations)+j;

        // arrival time ns, cpu pred. ns, acc pred. ns, length - to match the same format as the model
        std::vector<std::tuple<size_t, size_t, size_t, size_t>> to_file_data;
        for (size_t k = 0; k < stream_length; k++) {
            const auto& [istring, id, arrt_cycles] = payload_stream_strings[k];
            to_file_data.push_back(std::make_tuple(arrt_cycles / conversion_factor, Hacks_GetPreCompressedCPUTimeNs(id), Hacks_GetPreCompressedACCTimeNs(id), id));
        }
        write_file(absl::StrCat("var", (i*variations)+j, ".txt"), to_file_data);

#ifdef DETAILED_STATS
        // HACK: abuse the output of the write_file func
        std::vector<std::tuple<size_t, size_t, size_t, size_t>> stats_data;
        stats_data.push_back(get_vector_stats(std::vector<size_t>(markcomplete_to_actualcomplete.begin(), markcomplete_to_actualcomplete.end())));
        stats_data.push_back(get_vector_stats(std::vector<size_t>(markkilled_to_startacc.begin(), markkilled_to_startacc.end())));
        stats_data.push_back(get_vector_stats(std::vector<size_t>(schedule_start_latencies.begin(), schedule_start_latencies.end())));
        stats_data.push_back(get_vector_stats(std::vector<size_t>(schedule_end_latencies.begin(), schedule_end_latencies.end())));
        stats_data.push_back(get_vector_stats(std::vector<size_t>(kill_latencies.begin(), kill_latencies.end())));
        stats_data.push_back(get_vector_stats(std::vector<size_t>(enqueue_latencies.begin(), enqueue_latencies.end())));
        stats_data.push_back(get_vector_stats(std::vector<size_t>(kill_cleanup_latencies.begin(), kill_cleanup_latencies.end())));
        write_file(absl::StrCat("stats", (i*variations)+j, ".txt"), stats_data);

        //LOG(INFO).NoPrefix() << "SignalComp: Stats: " << absl::StrJoin(get_vector_stats(std::vector<size_t>(markcomplete_to_actualcomplete.begin(), markcomplete_to_actualcomplete.end())), ",") << " Vals: " << absl::StrJoin(markcomplete_to_actualcomplete, ",");
        //LOG(INFO).NoPrefix() << "SignalKill: Stats: " << absl::StrJoin(get_vector_stats(std::vector<size_t>(markkilled_to_startacc.begin(), markkilled_to_startacc.end())), ",") << " Vals: " << absl::StrJoin(markkilled_to_startacc, ",");
        //LOG(INFO).NoPrefix() << "ScheduleStart: Stats: " << absl::StrJoin(get_vector_stats(std::vector<size_t>(schedule_start_latencies.begin(), schedule_start_latencies.end())), ",") << " Vals: " << absl::StrJoin(schedule_start_latencies, ",");
        //LOG(INFO).NoPrefix() << "ScheduleEnd: Stats: " << absl::StrJoin(get_vector_stats(std::vector<size_t>(schedule_end_latencies.begin(), schedule_end_latencies.end())), ",") << " Vals: " << absl::StrJoin(schedule_end_latencies, ",");
        //LOG(INFO).NoPrefix() << "Kill?: Stats: " << absl::StrJoin(get_vector_stats(std::vector<size_t>(kill_latencies.begin(), kill_latencies.end())), ",") << " Vals: " << absl::StrJoin(kill_latencies, ",");
        //LOG(INFO).NoPrefix() << "Enqueue: Stats: " << absl::StrJoin(get_vector_stats(std::vector<size_t>(enqueue_latencies.begin(), enqueue_latencies.end())), ",") << " Vals: " << absl::StrJoin(enqueue_latencies, ",");
        //LOG(INFO).NoPrefix() << "KillCleanup: Stats: " << absl::StrJoin(get_vector_stats(std::vector<size_t>(kill_cleanup_latencies.begin(), kill_cleanup_latencies.end())), ",") << " Vals: " << absl::StrJoin(kill_cleanup_latencies, ",");
#endif
      }
    }
  }

  return 0;
}
