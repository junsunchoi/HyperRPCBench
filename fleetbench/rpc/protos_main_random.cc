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
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <sched.h>
#include <sys/mman.h>
#include <random>
#include <algorithm>

#include "absl/flags/parse.h"
#include "absl/log/log.h"
#include "fleetbench/rpc/protos/combo.h"
#include "snappy.h"
extern "C" {
#include "helpers.h"
#include "descriptor_printer.h"
}

#define WARMUP_RUNS 5
#define MEASURED_RUNS 25
#define TOTAL_RUNS (WARMUP_RUNS + MEASURED_RUNS)

template <typename Iterator>
double percentile(Iterator begin, Iterator end, double p) {
    if (begin == end) {
      exit(1);
    }

    if (p == 0.0) {
        return *std::min_element(begin, end);
    } else if (p == 1.0) {
        return *std::max_element(begin, end);
    }

    std::vector<typename std::iterator_traits<Iterator>::value_type> data(begin, end);
    std::sort(data.begin(), data.end());

    size_t n = data.size();
    size_t index = (n - 1) * p;
    size_t lower = static_cast<size_t>(std::floor(index));
    size_t upper = static_cast<size_t>(std::ceil(index));

    double weight = index - lower;
    return data[lower] + weight * (data[upper] - data[lower]);
}

int do_loop(bool is_req, google::protobuf::Arena* arena) {
  std::string s_(1 << 20, 'a');

  std::vector<google::protobuf::MessageLite*> message_buffers_;

  size_t i = 0;
  for (auto const& pair : *fleetbench::rpc::kPrograms) {
    for (size_t j = 0; j < fleetbench::rpc::kMaxMessagesPerProgram; j++) {
      for (size_t k = 0; k < fleetbench::rpc::kMaxSettersPerMessage; k++) {
        google::protobuf::MessageLite* msg;

        msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(arena);
        fleetbench::rpc::RequestMessage_Set(pair.first/*"Minimal"*/, j, k, static_cast<fleetbench::rpc::RequestMessage*>(msg), &s_);
        msg->SetUniqueId(i);
        message_buffers_.push_back(msg);

        msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(arena);
        fleetbench::rpc::ResponseMessage_Set(pair.first/*"Minimal"*/, j, k, static_cast<fleetbench::rpc::ResponseMessage*>(msg), &s_);
        msg->SetUniqueId(i + 1);
        message_buffers_.push_back(msg);

        i += 2;
      }
    }
  }

  std::map<size_t, std::vector<size_t>> ser_t;
  std::map<size_t, size_t> ser_l;

  // Seed the random number generator
  std::mt19937 generator(1234);

  // Shuffle the vector
  std::shuffle(message_buffers_.begin(), message_buffers_.end(), generator);

  for (size_t l = 0; l < TOTAL_RUNS; l++) {
    for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
      auto msg = message_buffers_[mi];
      std::string serstr;
      auto ser_start = std::chrono::steady_clock::now();
      msg->SerializeToString(&serstr);
      auto ser_end = std::chrono::steady_clock::now();
      ser_t[msg->GetUniqueId()].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (ser_end - ser_start).count());
      ser_l[msg->GetUniqueId()] = serstr.length();
    }
  }

  for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
    auto ser_v = ser_t[mi];

    auto ser_min = std::min_element(ser_v.begin() + WARMUP_RUNS, ser_v.end());
    auto ser_max = std::max_element(ser_v.begin() + WARMUP_RUNS, ser_v.end());
    auto ser_mean = (std::accumulate(ser_v.begin() + WARMUP_RUNS, ser_v.end(), 0.0) / ser_v.size() - WARMUP_RUNS);

    auto overall_ser_len = ser_l[mi];

    LOG(ERROR) << *ser_min << ", " << *ser_max << ", " << ser_mean
          << ", " << percentile(ser_v.begin() + WARMUP_RUNS, ser_v.end(), 0.25)
          << ", " << percentile(ser_v.begin() + WARMUP_RUNS, ser_v.end(), 0.75)
          << ", " << overall_ser_len;
  }

  return 0;
}

int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);

  cpu_set_t cpuset;
  CPU_ZERO(&cpuset);
  CPU_SET(0, &cpuset); // pin to core 0
  if (sched_setaffinity(0, sizeof(cpu_set_t), &cpuset) == -1) {
      LOG(ERROR) << "sched_setaffinity failed";
      return 1;
  }

  auto ta = std::chrono::steady_clock::now();
  if (mlockall(/*MCL_CURRENT |*/ MCL_FUTURE) != 0) {
    return -1;
  }
  auto tb = std::chrono::steady_clock::now();
  LOG(ERROR) << "mlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  // share arena between all messages created
  google::protobuf::Arena arena;

  do_loop(true, &arena);

  ta = std::chrono::steady_clock::now();
  if (munlockall() != 0) {
    return -1;
  }
  tb = std::chrono::steady_clock::now();
  LOG(ERROR) << "munlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  return 0;
}
