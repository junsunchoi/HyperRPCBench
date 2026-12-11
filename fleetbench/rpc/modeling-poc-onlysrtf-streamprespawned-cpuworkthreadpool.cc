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
#include <x86intrin.h>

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

ABSL_FLAG(uint64_t, stream_length, 16, "");
ABSL_FLAG(uint64_t, avg_time_between_arrivals_ns, 2000, "");
ABSL_FLAG(uint64_t, variations, 1, "");

inline void fake_compress_accelerator(const size_t mid, uint64_t& duration_ns) {
  cycles_timepoint_t t_start_cycles = mark_cycles();
  ns_timepoint_t t_start_ns = mark_ns();

  cycles_timepoint_t t_acc_start_cycles = mark_cycles();
  cycles_timepoint_t t_acc_done_cycles = t_acc_start_cycles;
  // TODO: always verify that this is the same type (cycles or ns)
  uint64_t acc_cycles = Hacks_GetPreCompressedACCTimeC(mid);
  cycles_timepoint_t t_acc_expected_done_cycles = t_acc_start_cycles + acc_cycles;
  while (t_acc_done_cycles < t_acc_expected_done_cycles) {
    t_acc_done_cycles = mark_cycles();
  }

  duration_ns = markdiffnow_ns(t_start_ns);

  // LOG(INFO) << "mid: " << mid << " AccDuration v. Requested: " << duration_ns << "ns v. (" << acc_cycles / 3 << "ns, " << acc_cycles << "c)";
}

inline void compress_cpu(const char* uncompressed_input, const size_t uncompressed_input_size, uint64_t& duration_ns, uint64_t& duration_cycles) {
  cycles_timepoint_t t_start_cycles = mark_cycles();
  ns_timepoint_t t_start_ns = mark_ns();

  std::string compstr;
  snappy::Compress(uncompressed_input, uncompressed_input_size, &compstr);

  duration_cycles = markdiffnow_cycles(t_start_cycles);
  duration_ns = markdiffnow_ns(t_start_ns);
}

// two mids could be running back to back... can't use mid
// mid, running_on_thread
struct State {
  std::condition_variable* cv;
  bool killed = false;
  int tid_to_kill = -1;
  ns_timepoint_t start_ns;
  size_t mid;
};

// main_thread_id, state
std::unordered_map<std::thread::id, State> thread_state;
std::mutex mtx;

void cpu_thread_function(int id, const char* uncompressed_input, const size_t uncompressed_input_size, uint64_t* duration_ns, bool* cpucomplete, std::thread::id main_tid, std::condition_variable* cv, std::condition_variable* cv_constructed, size_t mid) {
  {
    std::lock_guard<std::mutex> lock(mtx);
    // if not constructed here, construct. otherwise edit
    thread_state[main_tid].tid_to_kill = id;
    thread_state[main_tid].killed = false;
    thread_state[main_tid].cv = cv;
    thread_state[main_tid].start_ns = mark_ns();
    thread_state[main_tid].mid = mid;
  }
  cv_constructed->notify_one();

  // std::atomic<bool> docleanup = true;
  // *shouldcontinue = &docleanup;

  // LOG(INFO) << "Running on CPU: MainThread: " << main_tid << " PoolId: " << id;

  // wait until other thread is complete
  // if thread isn't complete then run the acc
  uint64_t __unused;
  uint64_t duration_ns_inner;
  compress_cpu(uncompressed_input, uncompressed_input_size, duration_ns_inner, __unused);

  {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = thread_state.find(main_tid);
    if (it != thread_state.end() && !it->second.killed) {
      //LOG(INFO) << "Setting CPU comp + notify: " << main_tid << " PoolId: " << id;
      *cpucomplete = true; // only 1 thread can modify no need for lock
      it->second.cv->notify_one();
      *duration_ns = duration_ns_inner;
      //LOG(INFO) << "Done here: " << main_tid << " PoolId: " << id;
    }
  }
  // LOG(INFO) << "Done running on CPU: MainThread: " << main_tid << " PoolId: " << id;
}

struct ThreadData {
  size_t wait_cycles;
  const char* uncompressed_input;
  size_t uncompressed_input_size;
  size_t mid;
  ctpl::thread_pool* cpupool;
};
moodycamel::ConcurrentQueue<ThreadData> thread_data_queue;
std::atomic<size_t> consumers_done(0);
size_t total_thread_data;

void thread_function_inf() {
  std::thread::id id = std::this_thread::get_id();
  //LOG(INFO) << "Spawned thread: " << id;
  ThreadData td;
  bool items_left;
  do {
    // LOG(INFO) << "NumDone: " << consumers_done.load(std::memory_order_acq_rel);
    items_left = false;
    while (thread_data_queue.try_dequeue(td)) {
      items_left = true;

      // work
      //LOG(INFO) << "Running mid: " << td.mid << ", first stall for: " << td.wait_cycles << " on: " << id;
      busywait_sleep_cycles(td.wait_cycles);

      // auto st = std::chrono::system_clock::now();
      // std::time_t st_ts = std::chrono::system_clock::to_time_t(st);
      // LOG(INFO) << "Running tfoo: " << id << " mid: " << mid << " at: " << std::ctime(&st_ts) << std::endl;
      metadata_t metadata;
      metadata.size = td.uncompressed_input_size;
      metadata.acc_type = COMPRESS;
      metadata.mid = td.mid;
      schedule_run_on_acc(&metadata);
      if (metadata.given_accelerator) {
        fake_compress_accelerator(td.mid, metadata.runtime_ns);
        schedule_release_and_update(&metadata);

        // LOG(INFO) << "Ran on ACC: " << id;

        std::unique_lock<std::mutex> lock(mtx);
        if (!thread_state.empty()) {
          auto cur_state_it = thread_state.begin();
          float cur_min_pred_acc = INFINITY;
          for (auto it = thread_state.begin(); it != thread_state.end(); it++) {
            // since the CPU has to context switch anyways, then you only have to compare acc time to cpu time
            size_t cpu_prediction, acc_prediction;
            schedule_acc_compress_runtime_ns(it->second.mid, &cpu_prediction, &acc_prediction);
            uint64_t cpu_time_remaining_ns = cpu_prediction - markdiffnow_ns(it->second.start_ns);
            if (acc_prediction < cpu_time_remaining_ns) {

              // maybe good - currently SRTF
              if (acc_prediction < cur_min_pred_acc) {
                cur_min_pred_acc = acc_prediction;
                cur_state_it = it;
              }
            }
          }

          if (cur_min_pred_acc != INFINITY) {
            if (!cur_state_it->second.killed) {
              int tid_to_kill;
              std::thread::id inner_id;
              cur_state_it->second.killed = true;
              tid_to_kill = cur_state_it->second.tid_to_kill;
              inner_id = cur_state_it->first;
              cur_state_it->second.cv->notify_one();
              lock.unlock();

              assert(tid_to_kill != -1);
              // LOG(INFO) << "KillSrc: " << id << " FoundId: " << inner_id << " KillId: " << tid_to_kill;
              assert(td.cpupool->replace_thread(tid_to_kill));

              lock.lock();
            }
          }
        }
        // unlock since out of scope
      } else {
        bool cpucomplete = false;
        std::condition_variable cv;
        std::condition_variable cv_constructed;
        auto spawned_thread = td.cpupool->push(cpu_thread_function, td.uncompressed_input, td.uncompressed_input_size, &metadata.runtime_ns, &cpucomplete, id, &cv, &cv_constructed, td.mid);

        std::unique_lock<std::mutex> lock(mtx);
        cv_constructed.wait(lock, [&id]{ return thread_state.find(id) != thread_state.end(); });
        cv.wait(lock, [id, &cpucomplete]{ return thread_state[id].killed || cpucomplete; });
        if (cpucomplete) {
          lock.unlock();
          // LOG(INFO) << "Release on : " << id << " ran on CPU";
          schedule_release_and_update(&metadata);
          lock.lock();
        } else {
          lock.unlock();
          //LOG(INFO) << "KillDest: " << id << " running on ACC";
          schedule_override_grab_acc(&metadata);
          fake_compress_accelerator(td.mid, metadata.runtime_ns);
          schedule_release_and_update(&metadata);
          //LOG(INFO) << "Release ACC (stolen): " << id;
          lock.lock();
        }
        thread_state.erase(id);
        // out of scope so it auto unlocks
      }
    }
  } while (items_left || consumers_done.fetch_add(1, std::memory_order_acq_rel) + 1 == total_thread_data);
  //LOG(INFO) << "Thread exiting: " << id;
}

int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);

  std::map<std::tuple<std::string, std::string, size_t, size_t>, RuntimeValues> dataMap = prior_runtimes("accdata.csv");

  std::mt19937 generator(1234);

  std::vector<std::string> serialized_strings;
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
            if (pair.first == "5") {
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
    float conversion_factor = (float)diff_c / diff_ns;
    LOG(INFO) << "ConversionFactor: " << conversion_factor << " diffc,diffns: " << diff_c << "," << diff_ns;

    std::shuffle(message_buffers_.begin(), message_buffers_.end(), generator); // shuffle to attempt to make things uncached (since same messages but different fills in order are cached)
    for (size_t i = 0; i < message_buffers_.size(); i++) {
      message_buffers_[i]->SetUniqueId(i);

      uint64_t size = message_buffers_[i]->ByteSizeLong();
      uint8_t* buf = new uint8_t[size];
      // call ByteSize then SerializeToArrayWithCachedSizes (to avoid another ByteSize call internally)
      message_buffers_[i]->SerializeWithCachedSizesToArray(buf);

      cycles_timepoint_t t0_cycles = mark_cycles();
      ns_timepoint_t t0_ns = mark_ns();

      std::string compstr;
      snappy::Compress((const char*)buf, size, &compstr);

      uint64_t duration_cycles = markdiffnow_cycles(t0_cycles);
      uint64_t duration_ns = markdiffnow_ns(t0_ns);

      serialized_strings.push_back(std::string((char*)buf, size));
      Hacks_InitPreCompressedData(i, (uint8_t*)compstr.c_str(), compstr.length(), duration_ns, acc_estimates_ns_[i], duration_cycles, (float)acc_estimates_ns_[i] * conversion_factor); // used for fake acc. PoC
      Sched_InitEstimatedCompressCPUThroughput(i, compstr.length(), duration_ns, acc_estimates_ns_[i]); // used for scheduler (needs ns if using time across threads - can't use cycles)
    }
  }

  size_t stream_length = absl::GetFlag(FLAGS_stream_length);
  size_t avg_time_between_arrivals_ns = absl::GetFlag(FLAGS_avg_time_between_arrivals_ns);
  size_t variations = absl::GetFlag(FLAGS_variations);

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
      // string, id, arrival_time
      std::vector<std::tuple<std::string, size_t, size_t>> payload_stream_strings(stream_length);
      for (size_t k = 0; k < stream_length; k++) {
        payload_stream_strings[k] = std::make_tuple(serialized_strings[id_groups[i][k]], id_groups[i][k], arrival_time_between_groups[j][k]);
      }

      const size_t max_num_threads = MAX_THREADS_USED;
      total_thread_data = stream_length;

      ctpl::thread_pool cpupool(max_num_threads);
      for (size_t k = 0; k < stream_length; k++) {
        const auto& [istring, id, arrt] = payload_stream_strings[k];
        ThreadData td = {arrt, istring.c_str(), istring.size(), id, &cpupool};
        thread_data_queue.enqueue(td);
      }

      //LOG(INFO) << "Enqueued data";

      std::vector<std::thread> consumers;
      for (size_t k = 0; k < max_num_threads; k++) {
        std::thread thread(thread_function_inf);
        consumers.push_back(std::move(thread));
      }

      //LOG(INFO) << "Spawned all threads";

      for (auto& thread : consumers) {
        thread.join();
      }

      //LOG(INFO) << "All threads done";

      cpupool.stop(true);
    }
  }

  return 0;
}
