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

ABSL_FLAG(int32_t, threads, 100, "");

std::atomic<bool> keep_running(true);

typedef std::chrono::time_point<std::chrono::steady_clock> ns_timepoint_t;
inline ns_timepoint_t mark() {
  return std::chrono::steady_clock::now();
}
inline uint64_t markdiff(ns_timepoint_t s, ns_timepoint_t e) {
  return std::chrono::duration_cast<std::chrono::nanoseconds>(e - s).count();
}
inline uint64_t markdiffnow(ns_timepoint_t s) {
  return markdiff(s, mark());
}

typedef uint64_t cycles_timepoint_t;
inline cycles_timepoint_t cycles_mark() {
  return __rdtsc();
}
inline uint64_t cycles_markdiff(cycles_timepoint_t s, cycles_timepoint_t e) {
  return e - s;
}
inline uint64_t cycles_markdiffnow(cycles_timepoint_t s) {
  return cycles_markdiff(s, cycles_mark());
}

void thread_function(const std::vector<google::protobuf::MessageLite*>& message_buffers_, unsigned int* seed) {
  // choose a proto to serialize
  size_t rnum = rand_r(seed);
  size_t msg_id = rnum % message_buffers_.size();

  google::protobuf::MessageLite* msg = message_buffers_[msg_id];

  // run fake acceleration here with scheduler

  metadata_t metadata;
  metadata.size = msg->ByteSizeLong(); // expects that this was pre-cached
  metadata.acc_type = PROTOBUF_SER;
  metadata.mid = msg->GetUniqueId();
  //const void* desc = msg->GetAccelDescriptor();
  //metadata.descriptor_ptr = desc;
  //metadata.opcode = 0; // expects that this was pre-cached
  schedule_run_on_acc(&metadata);
  if (metadata.given_accelerator) {
    cycles_timepoint_t t_start_cycles = cycles_mark();
    ns_timepoint_t t_start_ns = mark();

    cycles_timepoint_t t_acc_start_cycles = cycles_mark();
    cycles_timepoint_t t_acc_done_cycles = t_acc_start_cycles;
    // TODO: always verify that this is the same type (cycles or ns)
    cycles_timepoint_t t_acc_expected_done_cycles = t_acc_start_cycles + (GetPreSerializedTime(metadata.mid) / ACC_SPEEDUP);
    while (t_acc_done_cycles < t_acc_expected_done_cycles) {
      t_acc_done_cycles = cycles_mark();
    }

    metadata.runtime_ns = markdiffnow(t_start_ns);
    schedule_release_and_update(&metadata);
    //LOG(ERROR) << metadata.mid << ": Waited " << cycles_markdiff(t_acc_start_cycles, t_acc_done_cycles);
  } else {
    cycles_timepoint_t t_start_cycles = cycles_mark();
    ns_timepoint_t t_start_ns = mark();

    uint8_t* buf = new uint8_t[metadata.size];
    msg->SerializeWithCachedSizesToArray(buf); // call ByteSize then SerializeToArrayWithCachedSizes (to avoid another ByteSize call)

    uint64_t duration = markdiffnow(t_start_ns);
    metadata.runtime_ns = duration;
    schedule_release_and_update(&metadata);

    // TODO: verify that this is right (cycles or ns)
    UpdatePreSerializedData(metadata.mid, cycles_markdiffnow(t_start_cycles));
    delete[] buf;
  }

  if (keep_running) {
    std::thread new_thread(thread_function, message_buffers_, seed);
    new_thread.detach();
  }
}

int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);

  // share arena between all messages created
  google::protobuf::Arena arena;
  std::string s_(1 << 20, 'a');

  std::vector<google::protobuf::MessageLite*> message_buffers_;
  const size_t duplication_factor = 2;
  for (auto const& pair : *fleetbench::rpc::kPrograms) {
    if (pair.first != "Fleet" && pair.first != "Minimal") {
      for (size_t j = 0; j < fleetbench::rpc::kMaxMessagesPerProgram; j++) {
        for (size_t k = 0; k < fleetbench::rpc::kMaxSettersPerMessage; k++) {
          if (pair.first == "5") {
            fleetbench::rpc::RequestMessage* msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
            fleetbench::rpc::RequestMessage_Set(pair.first, j, k, msg, &s_);
            message_buffers_.push_back(msg);

            fleetbench::rpc::ResponseMessage* msg2 = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena);
            fleetbench::rpc::ResponseMessage_Set(pair.first, j, k, msg2, &s_);
            message_buffers_.push_back(msg2);
          }
        }
      }
    }
  }

  // try to have the steady_clock code and tsc code cached to avoid timing issues
  uint64_t ignore1 = markdiffnow(mark());
  LOG(INFO) << "Ignore this: " << ignore1 << "ns";
  uint64_t ignore2 = cycles_markdiffnow(cycles_mark());
  LOG(INFO) << "Ignore this: " << ignore2 << "c";

  std::mt19937 generator(1234);
  std::shuffle(message_buffers_.begin(), message_buffers_.end(), generator); // shuffle to attempt to make things uncached (since same messages but different fills in order are cached)
  for (size_t i = 0; i < message_buffers_.size(); i++) {
    cycles_timepoint_t t0_cycles = cycles_mark();
    ns_timepoint_t t0_ns = mark();

    uint64_t size = message_buffers_[i]->ByteSizeLong();
    uint8_t* buf = new uint8_t[size];
    // call ByteSize then SerializeToArrayWithCachedSizes (to avoid another ByteSize call internally)
    message_buffers_[i]->SerializeWithCachedSizesToArray(buf);

    uint64_t duration_cycles = cycles_markdiffnow(t0_cycles);
    uint64_t duration_ns = markdiffnow(t0_ns);

    message_buffers_[i]->SetUniqueId(i);
    FillPreSerializedData(message_buffers_[i]->GetUniqueId(), buf, size, duration_cycles); // used for fake acc. PoC
    SchedSetEstimatedCPUTput(i, size, duration_ns); // used for scheduler (needs ns if using time across threads - can't use cycles)
    delete[] buf;
  }

  srand(12345); // init random number (constant for now)
  init_scheduler();

  size_t threads = absl::GetFlag(FLAGS_threads);

  LOG(INFO) << "Starting " << threads << " threads...";

  unsigned int* seeds = new unsigned int[threads];
  for (size_t i = 0; i < threads; i++) {
    std::thread thread(thread_function, message_buffers_, &seeds[i]);
    thread.detach();
  }

  LOG(INFO) << "Sleeping...";

  std::this_thread::sleep_for(std::chrono::seconds(10));
  keep_running = false;

  LOG(INFO) << "Done sleeping";

  std::this_thread::sleep_for(std::chrono::seconds(20));

  LOG(INFO) << "Done with all threads";
  delete[] seeds;

  return 0;
}
