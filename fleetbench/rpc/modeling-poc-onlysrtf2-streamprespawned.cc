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
#include "oneapi/tbb/concurrent_queue.h"
#include "oneapi/tbb/concurrent_set.h"

#ifndef KEEP_ASSERTS
#define assert(x) (x)
#endif

ABSL_FLAG(uint64_t, stream_length, 16, "");
ABSL_FLAG(uint64_t, avg_time_between_arrivals_ns, 2000, "");
ABSL_FLAG(uint64_t, variations, 1, "");
// obtained by, polling cost is roughly 8Kns. So for the cost to be less than ~25% you need the prediction to be more than 24K (24+8=32/4=25%)
ABSL_FLAG(uint64_t, heuristic_for_steal, 24000, "");
ABSL_FLAG(std::string, program, "5", "");
ABSL_FLAG(uint64_t, algotype, 0, "");
enum AlgoType {
    SRTF,
    LRTF,
    HSF,
    MTSF
};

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
}

inline void compress_cpu(const size_t mid, const char* uncompressed_input, const size_t uncompressed_input_size, uint64_t& duration_ns, uint64_t& duration_cycles) {
  cycles_timepoint_t t_start_cycles = mark_cycles();
  ns_timepoint_t t_start_ns = mark_ns();
  busywait_sleep_cycles(Hacks_GetPreCompressedCPUTimeC(mid));
  duration_cycles = markdiffnow_cycles(t_start_cycles);
  duration_ns = markdiffnow_ns(t_start_ns);
  Hacks_PutPreCompressedCPUTimeNs(mid, duration_ns);
}

struct State {
  size_t mid;
  ns_timepoint_t start_ns;
  std::atomic<bool>* killed_ptr;
  ns_timepoint_t kill_ns;
  ns_timepoint_t complete_ns;
  ns_timepoint_t true_start_ns;
};
//tbb::concurrent_unordered_map<std::thread::id, State> thread_state;
tbb::concurrent_set<State*> thread_state;

typedef hybrid_mutex my_mutex;
//typedef std::mutex my_mutex;
my_mutex mtx;



struct CompressConsumerThreadData {
  size_t mid;
  const char* uncompressed_input;
  size_t uncompressed_input_size;
  std::atomic<uint64_t>* duration_ns_ptr;
  std::atomic<bool>* complete_ptr;
  State* state_ptr;
};
moodycamel::ConcurrentQueue<CompressConsumerThreadData*> cpu_compress_thread_data_queue(MAX_THREADS_USED);
//tbb::concurrent_queue<CompressConsumerThreadData*> cpu_compress_thread_data_queue;

std::atomic<size_t> cpu_worker_thread_count(0);
void cpu_thread_function_inf(std::stop_token stoken) {
  ++cpu_worker_thread_count;

  CompressConsumerThreadData* cctd;
  do {
    //while (cpu_compress_thread_data_queue.try_pop(cctd)) {
    while (cpu_compress_thread_data_queue.try_dequeue(cctd)) {
      // construct here
      //{
      //    std::lock_guard<my_mutex> lock(mtx);
          //if (thread_state.contains(cctd.main_tid)) {
          //    LOG(INFO) << "Oops";
          //}
          //LOG(INFO) << "HERE";
          cctd->state_ptr->true_start_ns = mark_ns();
          assert(!thread_state.contains(cctd->state_ptr));
          thread_state.insert(cctd->state_ptr);
          cctd->state_ptr->start_ns = mark_ns();
          //LOG(INFO) << "POSTHERE";
      //}
      // signal to main thread it was constructed

      uint64_t __unused;
      uint64_t duration_ns_inner;
      compress_cpu(cctd->mid, cctd->uncompressed_input, cctd->uncompressed_input_size, duration_ns_inner, __unused);

      // if map element wasn't deleted yet, then signal completion and set times
      {
        std::lock_guard<my_mutex> lock(mtx);
        //LOG(INFO) << "GOTHERE";
        auto it = thread_state.find(cctd->state_ptr);
        //LOG(INFO) << "GOTHERE1";

        if (it != thread_state.end() && !*((*it)->killed_ptr)) {
            //LOG(INFO) << "GOTHERE2";
            //LOG(INFO) << "Setting CPU comp + notify: " << cctd->main_tid;
            (*it)->complete_ns = mark_ns();
            *(cctd->complete_ptr) = true; // only 1 thread can modify no need for lock
            *(cctd->duration_ns_ptr) = duration_ns_inner;
            //LOG(INFO) << "Done here: " << cctd->main_tid;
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
  size_t orderid;
  AlgoType algotype;
};
moodycamel::ConcurrentQueue<StreamConsumerThreadData> thread_data_queue(MAX_THREADS_USED);
std::atomic<size_t> consumers_done(0);
size_t total_thread_data;

std::atomic<bool> start(false);

std::atomic<size_t> stream_consumer_worker_thread_count(0);

tbb::concurrent_vector<std::vector<size_t>> per_id_plan_latencies;
tbb::concurrent_vector<std::vector<size_t>> per_id_release_latencies;
tbb::concurrent_vector<std::vector<size_t>> per_id_try_kill_latencies;
tbb::concurrent_vector<std::vector<size_t>> per_id_enqueue_latencies;
tbb::concurrent_vector<std::vector<size_t>> per_id_kill_cleanup_latencies;
tbb::concurrent_vector<std::vector<size_t>> per_id_markcomplete_to_actualcomplete;
tbb::concurrent_vector<std::vector<size_t>> per_id_markkilled_to_startacc;
tbb::concurrent_vector<std::vector<size_t>> per_id_bools;
tbb::concurrent_vector<std::vector<size_t>> per_id_plan_after_steal_latencies;
tbb::concurrent_vector<size_t> e2e_latencies;

void thread_function_inf() {
  const std::thread::id id = std::this_thread::get_id();
  StreamConsumerThreadData td;
  bool items_left;

  // try to cache this too
  uint64_t ignore1 = markdiffnow_ns(mark_ns());
  uint64_t ignore2 = markdiffnow_cycles(mark_cycles());

  bool usedspawned = false;
  bool waskilled = false;
  ns_timepoint_t plan_ts_start;
  ns_timepoint_t plan_ts_end;
  ns_timepoint_t post_acc_schedule_release_start;
  ns_timepoint_t post_acc_schedule_release_end;
  ns_timepoint_t done_attempt_kill;
  ns_timepoint_t enqueue_start;
  ns_timepoint_t enqueue_end;
  ns_timepoint_t post_poll_signal;
  ns_timepoint_t thread_state_complete_ns;
  ns_timepoint_t thread_state_kill_ns;
  ns_timepoint_t pre_kill_cleanup;
  ns_timepoint_t post_kill_cleanup;
  ns_timepoint_t pre_sched_start;
  ns_timepoint_t post_sched_start;
  ns_timepoint_t pre_impl_rel;
  ns_timepoint_t post_impl_rel;
  ns_timepoint_t set_start;
  ns_timepoint_t set_end;

  ++stream_consumer_worker_thread_count;
  while (!start) {}

  do {
    items_left = false;
    while (thread_data_queue.try_dequeue(td)) {
      items_left = true;

      busywait_sleep_cycles(td.wait_cycles);

      plan_ts_start = mark_ns();
      metadata_t metadata;
      metadata.mid = td.mid;
      Sched_plan(&metadata);
      plan_ts_end = mark_ns();

post_schedule:
      if (metadata.given_accelerator) {
        fake_compress_accelerator(td.mid, metadata.runtime_ns);

        post_acc_schedule_release_start = mark_ns();
        Sched_release(&metadata);
        post_acc_schedule_release_end = mark_ns();

        if (!thread_state.empty()) {
            // something running on the CPU at the time
            std::lock_guard<my_mutex> lock(mtx); // needed so that you can sync. the erase and the iteration

            auto cur_state_it = thread_state.begin();
            bool try_kill = false;

            switch (td.algotype) {
                case SRTF:
                    {
                      float cur_min_pred_acc = INFINITY;
                      for (auto it = thread_state.begin(); it != thread_state.end(); it++) {
                        // get the predictions
                        uint64_t cpu_prediction, acc_prediction;
                        Sched_get_estimates((*it)->mid, &cpu_prediction, &acc_prediction);
                        int64_t cpu_time_remaining_ns = cpu_prediction - markdiffnow_ns((*it)->start_ns);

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
                        if (acc_prediction + DELAY_TIME_NS < cpu_time_remaining_ns) {
                          //LOG(INFO) << "ID:" << it->first << " TimeComp: " << acc_prediction << " v " << cpu_time_remaining_ns;
                          // could work! sort by SRTF
                          if (acc_prediction < cur_min_pred_acc) {
                            cur_min_pred_acc = acc_prediction;
                            cur_state_it = it;
                            try_kill = true;
                          }
                        }
                      }
                    }
                    break;
                case LRTF:
                    {
                      uint64_t cur_max_pred_acc = 0;
                      for (auto it = thread_state.begin(); it != thread_state.end(); it++) {
                        // get the predictions
                        uint64_t cpu_prediction, acc_prediction;
                        Sched_get_estimates((*it)->mid, &cpu_prediction, &acc_prediction);
                        int64_t cpu_time_remaining_ns = cpu_prediction - markdiffnow_ns((*it)->start_ns);
                        if (acc_prediction + DELAY_TIME_NS < cpu_time_remaining_ns) {
                          if (acc_prediction > cur_max_pred_acc) {
                            cur_max_pred_acc = acc_prediction;
                            cur_state_it = it;
                            try_kill = true;
                          }
                        }
                      }
                    }
                    break;
                case HSF:
                    {
                      uint64_t cur_max_speedup = 0;
                      for (auto it = thread_state.begin(); it != thread_state.end(); it++) {
                        // get the predictions
                        uint64_t cpu_prediction, acc_prediction;
                        Sched_get_estimates((*it)->mid, &cpu_prediction, &acc_prediction);
                        int64_t cpu_time_remaining_ns = cpu_prediction - markdiffnow_ns((*it)->start_ns);
                        if (acc_prediction + DELAY_TIME_NS < cpu_time_remaining_ns) {
                          uint64_t speedup = cpu_time_remaining_ns / (acc_prediction + DELAY_TIME_NS);
                          if (speedup > cur_max_speedup) {
                            cur_max_speedup = speedup;
                            cur_state_it = it;
                            try_kill = true;
                          }
                        }
                      }
                    }
                    break;
                case MTSF:
                    {
                      uint64_t cur_max_time_saved = 0;
                      for (auto it = thread_state.begin(); it != thread_state.end(); it++) {
                        // get the predictions
                        uint64_t cpu_prediction, acc_prediction;
                        Sched_get_estimates((*it)->mid, &cpu_prediction, &acc_prediction);
                        int64_t cpu_time_remaining_ns = cpu_prediction - markdiffnow_ns((*it)->start_ns);
                        if (acc_prediction + DELAY_TIME_NS < cpu_time_remaining_ns) {
                          uint64_t time_saved = cpu_time_remaining_ns - (acc_prediction + DELAY_TIME_NS);
                          if (time_saved > cur_max_time_saved) {
                            cur_max_time_saved = time_saved;
                            cur_state_it = it;
                            try_kill = true;
                          }
                        }
                      }
                    }
                    break;
            }

            // if you have something to kill (and it isn't already killed by another thread), kill it
            if (try_kill && !*((*cur_state_it)->killed_ptr)) {
                //LOG(INFO).NoPrefix() << "KillSrc: " << id << " TSSz: " << thread_state.size() << " Killed?: " << *((*cur_state_it)->killed);
                (*cur_state_it)->kill_ns = mark_ns();
                *((*cur_state_it)->killed_ptr) = true;
            }
        }
        done_attempt_kill = mark_ns();
      } else {
        if (Hacks_GetPreCompressedCPUTimeC(td.mid) < td.heuristic_for_steal) {
            uint64_t __unused;
            compress_cpu(td.mid, td.uncompressed_input, td.uncompressed_input_size, metadata.runtime_ns, __unused);
        } else {
            std::atomic<bool> complete = false;
            std::atomic<bool> killed = false;
            std::atomic<uint64_t> duration_ns;
            usedspawned = true;

            enqueue_start = mark_ns();

            State s;
            s.mid = td.mid;
            s.killed_ptr = &killed;
            CompressConsumerThreadData cctd = {td.mid, td.uncompressed_input, td.uncompressed_input_size, &duration_ns, &complete, &s};
            cpu_compress_thread_data_queue.enqueue(&cctd);
            //cpu_compress_thread_data_queue.push(&cctd);

            enqueue_end = mark_ns();
            //LOG(INFO).NoPrefix() << "Enqueued: " << id;

            while (!(complete || killed)) {}

            post_poll_signal = mark_ns();

            //{
            //    std::lock_guard<my_mutex> lock(mtx);
                //LOG(INFO).NoPrefix() << "Something happened: " << id << ": " << complete << ", " << killed;
                if (complete) {
                    thread_state_complete_ns = s.complete_ns;
                } else {
                    waskilled = true;
                    thread_state_kill_ns = s.kill_ns;
                }
                set_start = s.true_start_ns;
                set_end = s.start_ns;
            //}

            pre_kill_cleanup = mark_ns();

            {
                std::lock_guard<my_mutex> lock(mtx);
                //LOG(INFO) << "ERASE0";
                thread_state.unsafe_erase(&s); // delete, either was completed or was killed, in either case don't track it - if it doesn't exist it just returns 0
                //LOG(INFO) << "ERASE1";
            }

            post_kill_cleanup = mark_ns();

            if (complete) {
                //LOG(INFO) << "Release on : " << id << " ran on CPU";
                // fallthrough
                metadata.runtime_ns = duration_ns;
            } else {
                //LOG(INFO) << "KillDest: " << id << " running on ACC";
                // killed
                pre_sched_start = mark_ns();
                do {
                    Sched_plan(&metadata);
                } while (!metadata.given_accelerator);

                post_sched_start = mark_ns();
                //LOG(INFO) << "Release ACC (stolen): " << id;
                goto post_schedule;
            }
        }

        post_acc_schedule_release_start = mark_ns();
        Sched_release(&metadata);
        post_acc_schedule_release_end = mark_ns();
      }

      const auto overall_end = mark_ns();

      if (metadata.given_accelerator && !waskilled) {
        // only ran on the acc
        per_id_plan_latencies[td.orderid].push_back(markdiff_ns(plan_ts_start, plan_ts_end));
        per_id_release_latencies[td.orderid].push_back(markdiff_ns(post_acc_schedule_release_start, post_acc_schedule_release_end));
        per_id_try_kill_latencies[td.orderid].push_back(markdiff_ns(post_acc_schedule_release_end , done_attempt_kill));
      }

      if (metadata.given_accelerator && waskilled) {
          // ran on cpu, then was moved to acc
          assert(usedspawned);

          per_id_plan_latencies[td.orderid].push_back(markdiff_ns(plan_ts_start, plan_ts_end));
          per_id_enqueue_latencies[td.orderid].push_back(
                  markdiff_ns(enqueue_start, enqueue_end) + markdiff_ns(set_start, set_end));
          per_id_markkilled_to_startacc[td.orderid].push_back(markdiff_ns(thread_state_kill_ns, post_poll_signal));

          per_id_plan_after_steal_latencies[td.orderid].push_back(markdiff_ns(pre_sched_start, post_sched_start));

          per_id_try_kill_latencies[td.orderid].push_back(markdiff_ns(post_acc_schedule_release_end , done_attempt_kill));
      }

      if (!metadata.given_accelerator) {
          // only ran on cpu
          if (usedspawned) {
              // ran on spawned thread then completed
              per_id_plan_latencies[td.orderid].push_back(markdiff_ns(plan_ts_start, plan_ts_end));
              per_id_enqueue_latencies[td.orderid].push_back(
                  markdiff_ns(enqueue_start, enqueue_end) + markdiff_ns(set_start, set_end));
              per_id_markcomplete_to_actualcomplete[td.orderid].push_back(markdiff_ns(thread_state_complete_ns, post_poll_signal));
              per_id_kill_cleanup_latencies[td.orderid].push_back(markdiff_ns(pre_kill_cleanup, post_kill_cleanup));
              per_id_release_latencies[td.orderid].push_back(markdiff_ns(post_acc_schedule_release_start, post_acc_schedule_release_end));
          } else {
              // ran inline
              per_id_plan_latencies[td.orderid].push_back(markdiff_ns(plan_ts_start, plan_ts_end));
              per_id_release_latencies[td.orderid].push_back(markdiff_ns(post_acc_schedule_release_start, post_acc_schedule_release_end));
          }
      }

      per_id_bools[td.orderid].push_back(metadata.given_accelerator);
      per_id_bools[td.orderid].push_back(waskilled);
      per_id_bools[td.orderid].push_back(usedspawned);
      e2e_latencies.push_back(markdiff_ns(plan_ts_start, overall_end));
    }
  } while (items_left || consumers_done.fetch_add(1, std::memory_order_acq_rel) + 1 == total_thread_data);
}

void clear_stats_containers(size_t stream_length) {
  per_id_plan_latencies.clear();
  per_id_release_latencies.clear();
  per_id_try_kill_latencies.clear();
  per_id_enqueue_latencies.clear();
  per_id_kill_cleanup_latencies.clear();
  per_id_markcomplete_to_actualcomplete.clear();
  per_id_markkilled_to_startacc.clear();
  per_id_bools.clear();
  per_id_plan_after_steal_latencies.clear();
  e2e_latencies.clear();

  per_id_plan_latencies.resize(stream_length);
  per_id_release_latencies.resize(stream_length);
  per_id_try_kill_latencies.resize(stream_length);
  per_id_enqueue_latencies.resize(stream_length);
  per_id_kill_cleanup_latencies.resize(stream_length);
  per_id_markcomplete_to_actualcomplete.resize(stream_length);
  per_id_markkilled_to_startacc.resize(stream_length);
  per_id_bools.resize(stream_length);
  per_id_plan_after_steal_latencies.resize(stream_length);
  e2e_latencies.reserve(stream_length);
}

int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);

  const size_t stream_length = absl::GetFlag(FLAGS_stream_length);
  const size_t avg_time_between_arrivals_ns = absl::GetFlag(FLAGS_avg_time_between_arrivals_ns);
  const size_t variations = absl::GetFlag(FLAGS_variations);
  const size_t heuristic_for_steal = absl::GetFlag(FLAGS_heuristic_for_steal);
  const std::string program = absl::GetFlag(FLAGS_program);
  const AlgoType algotype = (AlgoType)absl::GetFlag(FLAGS_algotype);

  // try to have the steady_clock code and tsc code cached to avoid timing issues
  LOG(INFO) << "Ignore this: " << markdiffnow_ns(mark_ns()) << "ns, " << markdiffnow_cycles(mark_cycles()) << "c";

  const auto s_ns = mark_ns();
  const auto s_c = mark_cycles();
  const auto e_ns = mark_ns();
  const auto e_c = mark_cycles();
  const auto diff_ns = markdiff_ns(s_ns, e_ns);
  const auto diff_c = markdiff_cycles(s_c, e_c);
  float conversion_factor = (float)diff_c / diff_ns;
  LOG(INFO) << "ConversionFactor: " << conversion_factor << " diffc,diffns: " << diff_c << "," << diff_ns;

#if defined(USE_COMPRESS_ACC)
  size_t tmp0;
  uint8_t* compress_output_region = (uint8_t*)AllocAligned(512<<10, &tmp0);// Allocate output buffer?
  ForcePagedInOverride((void*)compress_output_region, tmp0, true);
#endif

  clear_stats_containers(stream_length);

  std::mt19937 generator(1234);

  std::map<std::tuple<std::string, std::string, size_t, size_t>, RuntimeValues> dataMap = prior_runtimes("accdata.csv");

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

      uint64_t duration_cycles = *std::max_element(duration_cycles_l.begin(), duration_cycles_l.end());
      uint64_t duration_ns = *std::max_element(duration_ns_l.begin(), duration_ns_l.end());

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

      // something went wrong with the CPU measurement (i.e. cached), so make the runtime more realistic
      if (duration_ns < acc_ns_est) {
          LOG(INFO).NoPrefix() << "Runtime warning: " << duration_ns << " < " << acc_ns_est << ". Adjusting...";
          duration_ns = acc_ns_est * 4;
          duration_cycles = acc_cycles_est * 4;
      }

      serialized_strings.push_back(std::string((char*)buf, size));
      Hacks_InitPreCompressedData(i, (uint8_t*)compstr.c_str(), compstr.length(), duration_ns, acc_ns_est, duration_cycles, acc_cycles_est); // used for fake acc. PoC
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
  const size_t max_num_threads = MAX_THREADS_USED;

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

        LOG(INFO).NoPrefix() << "Spawned workers";

        // allocate stream data into queues
        for (size_t k = 0; k < stream_length; k++) {
            const auto& [istring, id, arrt_cycles] = payload_stream_strings[k];
            StreamConsumerThreadData td = {arrt_cycles, istring.c_str(), istring.size(), id, heuristic_for_steal, k, algotype};
            thread_data_queue.enqueue(td);
        }

        // spawn stream workers
        std::vector<std::thread> consumers;
        for (size_t k = 0; k < max_num_threads; k++) {
            std::thread thread(thread_function_inf);
            consumers.push_back(std::move(thread));
        }

        LOG(INFO).NoPrefix() << "Spawned stream consumers";

        // start work once all threads are ready
        while (stream_consumer_worker_thread_count != max_num_threads) {}
        start = true;

        LOG(INFO).NoPrefix() << "Waiting for consumers complete";

        for (auto& thread : consumers) {
            thread.join();
        }

        LOG(INFO).NoPrefix() << "Waiting for CPU workers complete";

        // terminate cpu worker threads
        stop_source.request_stop();
        for (auto& thread : cpuworkthreads) {
            thread.join();
        }

        cpu_worker_thread_count = 0;
        stream_consumer_worker_thread_count = 0;
        consumers_done = 0;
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

        // HACK: abuse the output of the write_file func
        std::vector<std::tuple<size_t, size_t, size_t, size_t>> stats_data;
        auto add = [&stats_data, &stream_length](const std::vector<std::vector<size_t>> vec) {
            std::vector<size_t> all;
            for (size_t k = 0; k < stream_length; k++) {
                //LOG(INFO) << k << ": vsz:" << vec.size() << " innervsz:" << vec[k].size();
                for (const auto& v : vec[k]) {
                    all.push_back(v);
                }
            }
            stats_data.push_back(get_vector_stats(all));
        };
        add(std::vector<std::vector<size_t>>(per_id_markcomplete_to_actualcomplete.begin(), per_id_markcomplete_to_actualcomplete.end()));
        add(std::vector<std::vector<size_t>>(per_id_markkilled_to_startacc.begin(), per_id_markkilled_to_startacc.end()));
        add(std::vector<std::vector<size_t>>(per_id_plan_latencies.begin(), per_id_plan_latencies.end()));
        add(std::vector<std::vector<size_t>>(per_id_release_latencies.begin(), per_id_release_latencies.end()));
        add(std::vector<std::vector<size_t>>(per_id_try_kill_latencies.begin(), per_id_try_kill_latencies.end()));
        add(std::vector<std::vector<size_t>>(per_id_enqueue_latencies.begin(), per_id_enqueue_latencies.end()));
        add(std::vector<std::vector<size_t>>(per_id_kill_cleanup_latencies.begin(), per_id_kill_cleanup_latencies.end()));
        write_file(absl::StrCat("stats", (i*variations)+j, ".txt"), stats_data);

        std::ofstream outputFile(absl::StrCat("peridstats", (i*variations)+j, ".txt"));
        for (size_t k = 0; k < stream_length; k++) {
            const auto& e2e = e2e_latencies[k];

            const auto& v0 = per_id_plan_latencies[k];
            const auto& v1 = per_id_release_latencies[k];
            const auto& v2 = per_id_try_kill_latencies[k];
            const auto& v3 = per_id_enqueue_latencies[k];
            const auto& v4 = per_id_kill_cleanup_latencies[k];
            const auto& v5 = per_id_markcomplete_to_actualcomplete[k];
            const auto& v6 = per_id_markkilled_to_startacc[k];
            const auto& v8 = per_id_plan_after_steal_latencies[k];
            const auto& v7 = per_id_bools[k]; // given, killed, usedspawned


            outputFile << std::setfill('0') << std::setw(6) << e2e << "::,";

            auto op = [&outputFile](const std::vector<size_t>& vec, bool fill) {
                if (!vec.empty()) {
                    for (const auto& v : vec) {
                        if (fill)
                            outputFile << std::setfill('0') << std::setw(6) << v << ":";
                        else
                            outputFile << v << ":";
                    }
                    outputFile << ",";
                } else {
                    if (fill)
                        outputFile << std::setfill('0') << std::setw(6) << 0 << ":,";
                    else
                        outputFile << 0 << ":,";
                }
            };

            op(v0, true);
            op(v1, true);
            op(v2, true);
            op(v3, true);
            op(v4, true);
            op(v5, true);
            op(v6, true);
            op(v8, true);
            op(v7, false);
            outputFile << std::endl;
        }
        outputFile.close();

        clear_stats_containers(stream_length);
      }
    }
  }

  return 0;
}
