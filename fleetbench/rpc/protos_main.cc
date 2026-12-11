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

#include "absl/flags/parse.h"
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

#if defined(USE_COMPRESS_ACC)
  rr_acquire_single(2, 8);
  rr_set_opc(SNAPPY_COMP_OPCODE, 2);
  size_t tmp0;
  uint8_t* compress_output_region = (uint8_t*)AllocAligned(512<<10, &tmp0);// Allocate output buffer?
  ForcePagedInOverride((void*)compress_output_region, tmp0, true);
  LOG(ERROR) << "Acquired comp\n";
#endif

#if defined(USE_DECOMPRESS_ACC)
  rr_acquire_single(3, 9);
  rr_set_opc(SNAPPY_DECOMP_OPCODE, 3);
  size_t tmp1;
  uint8_t* decompress_output_region = (uint8_t*)AllocAligned(512<<10, &tmp1);// Allocate output buffer?
  ForcePagedInOverride((void*)decompress_output_region, tmp1, true);
  LOG(ERROR) << "Acquired decomp\n";
#endif

#ifndef ITH
#define ITHSTR "0"
#else
#define STRINGIZE(x) #x
#define STRINGIZE_VALUE_OF(x) STRINGIZE(x)
// redefine but make a string
#define ITHSTR STRINGIZE_VALUE_OF(ITH)
#endif

#ifndef JTH
#define JTH (0)
#endif

#ifndef KTH
#define KTH (0)
#endif

  bool continue_from_here = false;
  for (auto const& elem : *fleetbench::rpc::kPrograms) {
    if (continue_from_here || elem.first == ITHSTR) {
      continue_from_here = true;
    } else {
      // skip every iter until the one we care about
      continue;
    }
    for (size_t j = JTH; j < fleetbench::rpc::kMaxMessagesPerProgram; ++j) {
      for (size_t k = KTH; k < fleetbench::rpc::kMaxSettersPerMessage; ++k) {
        google::protobuf::MessageLite* msg;
        google::protobuf::MessageLite* msg2;

        if (is_req) {
          msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(arena);
          msg2 = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(arena);
          fleetbench::rpc::RequestMessage_Set(elem.first/*"Minimal"*/, j, k, static_cast<fleetbench::rpc::RequestMessage*>(msg), &s_);
        } else {
          msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(arena);
          msg2 = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(arena);
          fleetbench::rpc::ResponseMessage_Set(elem.first/*"Minimal"*/, j, k, static_cast<fleetbench::rpc::ResponseMessage*>(msg), &s_);
        }

        std::vector<size_t> ser_v;
        std::vector<size_t> deser_v;
        std::vector<size_t> comp_v;
        std::vector<size_t> decomp_v;
        size_t overall_ser_len;
        size_t overall_comp_len;

        const void* desc = msg->GetAccelDescriptor();
        if (desc == nullptr) {
          return -1;
        }
        //print_desc((const uint64_t*)desc, (char*)msg);

        const void* desc2 = msg2->GetAccelDescriptor();
        if (desc2 == nullptr) {
          return -1;
        }
        //print_desc((const uint64_t*)desc2, (char*)msg2);

        // fflush(stderr);
        // fflush(stdout);
        // asm ("addi x0, x5, 0");
        // asm("addi x0, x1, 0");

#if defined(USE_PROTO_SER_ACC)
        rr_acquire_single(0, 6);
        rr_set_opc(PROTOACC_SER_OPCODE, 0);
        volatile uint8_t** output_buffer = AccelSetupAllocRegionSerializer(/*num_strs*/1024, /*total_size*/512 << 10);
        //LOG(ERROR) << "Acquired proto ser\n";
#endif

#if defined(USE_PROTO_DES_ACC)
        rr_acquire_single(1, 4);
        rr_set_opc(PROTOACC_OPCODE, 1);
        AccelSetupFixedAllocRegion(/*total_size*/512 << 10);
        //LOG(ERROR) << "Acquired proto des\n";
#endif

        for (size_t l = 0; l < TOTAL_RUNS; l++) {
#ifndef USE_PROTO_SER_ACC
          std::string serstr;
          auto ser_start = std::chrono::steady_clock::now();
          msg->SerializeToString(&serstr);
          auto ser_end = std::chrono::steady_clock::now();
#else
          //ForcePagedIn((void*)output_buffer, 512 << 10);
          auto ser_start = std::chrono::steady_clock::now();
          AccelSerializeToString_Helper(desc, (void*)msg);
          volatile uint8_t* result = BlockOnSerializedValue(output_buffer, /*idx*/0);
          auto ser_end = std::chrono::steady_clock::now();
          size_t ser_len = GetSerializedLength(output_buffer, /*idx*/0);
          std::string serstr((char*)result, ser_len);
#endif
          ser_v.push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (ser_end - ser_start).count());
          overall_ser_len = serstr.length();

#ifndef SKIP_COMPRESS
#ifndef USE_COMPRESS_ACC
          std::string compstr;
          auto comp_start = std::chrono::steady_clock::now();
          snappy::Compress(serstr.c_str(), serstr.length(), &compstr);
          auto comp_end = std::chrono::steady_clock::now();
#else
          auto comp_start = std::chrono::steady_clock::now();
          size_t comp_size = SnappyCompress((uint8_t*)serstr.c_str(), serstr.length(), compress_output_region);
          auto comp_end = std::chrono::steady_clock::now();
          std::string compstr((char*)compress_output_region, comp_size);
#endif
          comp_v.push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (comp_end - comp_start).count());
          overall_comp_len = compstr.length();

#ifndef USE_DECOMPRESS_ACC
          std::string decompstr;
          auto decomp_start = std::chrono::steady_clock::now();
          snappy::Uncompress(compstr.c_str(), compstr.length(), &decompstr);
          auto decomp_end = std::chrono::steady_clock::now();
#else
          size_t comp_len = GetSnappyDecompressSize((uint8_t*)compstr.c_str(), compstr.length()); // TODO: return from RTL?
          auto decomp_start = std::chrono::steady_clock::now();
          SnappyDecompress((uint8_t*)compstr.c_str(), compstr.length(), decompress_output_region);
          auto decomp_end = std::chrono::steady_clock::now();
          std::string decompstr((char*)decompress_output_region, comp_len);
#endif
          decomp_v.push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (decomp_end - decomp_start).count());
#else
          std::string decompstr(serstr);
#endif

          auto deser_start = std::chrono::steady_clock::now();
#ifndef USE_PROTO_DES_ACC
          msg2->ParseFromString(decompstr);
#else
          AccelParseFromString_Helper(desc2, msg2, decompstr.c_str(), decompstr.length());
          BlockOnDeserialization();
#endif
          auto deser_end = std::chrono::steady_clock::now();
          deser_v.push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (deser_end - deser_start).count());
        }

#if defined(USE_PROTO_SER_ACC)
        rr_release(0);
#endif

#if defined(USE_PROTO_DES_ACC)
        rr_release(1);
#endif

        auto ser_min = std::min_element(ser_v.begin() + WARMUP_RUNS, ser_v.end());
        auto ser_max = std::max_element(ser_v.begin() + WARMUP_RUNS, ser_v.end());
        auto ser_mean = (std::accumulate(ser_v.begin() + WARMUP_RUNS, ser_v.end(), 0.0) / ser_v.size() - WARMUP_RUNS);
#ifndef SKIP_COMPRESS
        auto comp_min = std::min_element(comp_v.begin() + WARMUP_RUNS, comp_v.end());
        auto comp_max = std::max_element(comp_v.begin() + WARMUP_RUNS, comp_v.end());
        auto comp_mean = (std::accumulate(comp_v.begin() + WARMUP_RUNS, comp_v.end(), 0.0) / comp_v.size() - WARMUP_RUNS);
        auto decomp_min = std::min_element(decomp_v.begin() + WARMUP_RUNS, decomp_v.end());
        auto decomp_max = std::max_element(decomp_v.begin() + WARMUP_RUNS, decomp_v.end());
        auto decomp_mean = (std::accumulate(decomp_v.begin() + WARMUP_RUNS, decomp_v.end(), 0.0) / decomp_v.size() - WARMUP_RUNS);
#endif
        auto deser_min = std::min_element(deser_v.begin() + WARMUP_RUNS, deser_v.end());
        auto deser_max = std::max_element(deser_v.begin() + WARMUP_RUNS, deser_v.end());
        auto deser_mean = (std::accumulate(deser_v.begin() + WARMUP_RUNS, deser_v.end(), 0.0) / deser_v.size() - WARMUP_RUNS);

        LOG(ERROR) << "5:S:C:DC:DS.SL.CL, " <<
          *ser_min << ", " << *ser_max << ", " << ser_mean
          << ", " << percentile(ser_v.begin() + WARMUP_RUNS, ser_v.end(), 0.25)
          << ", " << percentile(ser_v.begin() + WARMUP_RUNS, ser_v.end(), 0.75)
          << ", " <<
#ifndef SKIP_COMPRESS
          *comp_min << ", " << *comp_max << ", " << comp_mean
          << ", " << percentile(comp_v.begin() + WARMUP_RUNS, comp_v.end(), 0.25)
          << ", " << percentile(comp_v.begin() + WARMUP_RUNS, comp_v.end(), 0.75)
          << ", " <<
          *decomp_min << ", " << *decomp_max << ", " << decomp_mean
          << ", " << percentile(decomp_v.begin() + WARMUP_RUNS, decomp_v.end(), 0.25)
          << ", " << percentile(decomp_v.begin() + WARMUP_RUNS, decomp_v.end(), 0.75)
          << ", " <<
#endif
          *deser_min << ", " << *deser_max << ", " << deser_mean
          << ", " << percentile(deser_v.begin() + WARMUP_RUNS, deser_v.end(), 0.25)
          << ", " << percentile(deser_v.begin() + WARMUP_RUNS, deser_v.end(), 0.75)
          << ", " <<
          overall_ser_len << ", " << overall_comp_len;

        //exit(11);
      }
    }
  }

#if defined(USE_COMPRESS_ACC)
  free(compress_output_region);
  rr_release(2);
#endif

#if defined(USE_DECOMPRESS_ACC)
  free(decompress_output_region);
  rr_release(3);
#endif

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

  if (do_loop(true, &arena) == 0) {
   LOG(ERROR) << "Request message loop passed";
  }

  if (do_loop(false, &arena) == 0) {
    LOG(ERROR) << "Response message loop passed";
  }

  ta = std::chrono::steady_clock::now();
  if (munlockall() != 0) {
    return -1;
  }
  tb = std::chrono::steady_clock::now();
  LOG(ERROR) << "munlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  return 0;
}
