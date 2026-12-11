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
extern "C" {
#include "helpers.h"
#include "descriptor_printer.h"
#include "rerocc.h"
#include "proto_rocc.h"
#include "compress_rocc.h"
#include "crypto_rocc.h"
}
#include "snappy.h"

#define WARMUP_RUNS 2
#define MEASURED_RUNS 5
#define TOTAL_RUNS (WARMUP_RUNS + MEASURED_RUNS)

#define PAD_AMT 16
std::string padString(const std::string& input) {
  std::string paddedString = input;
  size_t paddingLength = PAD_AMT - (input.length() % PAD_AMT);

  if (paddingLength != PAD_AMT) { // No padding needed if already a multiple of 16. Avoids adding a full block of padding.
    paddedString.append(paddingLength, 0);
  }

  return paddedString;
}

int do_loop() {
  std::map<size_t, std::vector<size_t>> ser_t;
  std::map<size_t, size_t> ser_l;
  std::map<size_t, std::vector<size_t>> deser_t;
  std::map<size_t, size_t> deser_l;
  std::map<size_t, std::vector<size_t>> comp_t;
  std::map<size_t, size_t> comp_l;
  std::map<size_t, std::vector<size_t>> decomp_t;
  std::map<size_t, size_t> decomp_l;
  std::map<size_t, std::vector<size_t>> enc_t;
  std::map<size_t, size_t> enc_l;
  std::map<size_t, std::vector<size_t>> dec_t;
  std::map<size_t, size_t> dec_l;

  std::string s_(1 << 20, 'a');
  std::mt19937 generator(1234);
  // initialize random key
  uint64_t key[2];
  for (size_t i = 0; i < 4; ++i) {
    key[i] = generator();
  }

  // initialize random iv
  uint64_t iv[2];
  for (size_t i = 0; i < 2; ++i) {
    iv[i] = generator();
  }

  for (size_t l = 0; l < TOTAL_RUNS; l++) {
    std::vector<std::tuple<google::protobuf::MessageLite*, google::protobuf::MessageLite*>> message_buffers_;

    // share arena between all messages created per run
    google::protobuf::Arena arena;

    size_t i = 0;
    for (auto const& pair : *fleetbench::rpc::kPrograms) {
      for (size_t j = 0; j < fleetbench::rpc::kMaxMessagesPerProgram; j++) {
        for (size_t k = 0; k < fleetbench::rpc::kMaxSettersPerMessage; k++) {
          google::protobuf::MessageLite* msg;
          google::protobuf::MessageLite* msg2;

          msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
          fleetbench::rpc::RequestMessage_Set(pair.first/*"Minimal"*/, j, k, static_cast<fleetbench::rpc::RequestMessage*>(msg), &s_);
          msg->SetUniqueId(i);
          msg2 = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
          msg2->SetUniqueId(i);
          message_buffers_.push_back(std::make_tuple(msg, msg2));

          msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena);
          fleetbench::rpc::ResponseMessage_Set(pair.first/*"Minimal"*/, j, k, static_cast<fleetbench::rpc::ResponseMessage*>(msg), &s_);
          msg->SetUniqueId(i + 1);
          msg2 = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena);
          msg2->SetUniqueId(i + 1);
          message_buffers_.push_back(std::make_tuple(msg, msg2));

          i += 2;
        }
      }
    }

    // Shuffle the vector
    std::shuffle(message_buffers_.begin(), message_buffers_.end(), generator);

    for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
      // Serialize
      auto tup = message_buffers_[mi];
      auto inmsg = std::get<0>(tup);
      auto outmsg = std::get<1>(tup);
      auto inmsgid = inmsg->GetUniqueId();
      assert (inmsgid == outmsg->GetUniqueId());
      auto outmsgid = inmsgid;

      rr_acquire_single(0, 3);
      rr_set_opc(PROTOACC_SER_OPCODE, 0);
      //volatile uint8_t** output_buffer = AccelSetupAllocRegionSerializer(/*num_strs*/1024, /*total_size*/512 << 10);
      volatile uint8_t** output_buffer; // string ptr region
      volatile uint8_t* data_buffer; // string data region
      volatile uint8_t** free0;
      volatile uint8_t* free1;
      AccelSetupAllocRegionSerializerPtrPass(/*num_strs*/1024, /*total_size*/512 << 10, &output_buffer, &data_buffer, &free0, &free1);
      const void* desc = inmsg->GetAccelDescriptor();
      if (desc == nullptr) {
        return -1;
      }

      // auto ser_start = std::chrono::steady_clock::now();
      // AccelSerializeToString_Helper(desc, (void*)inmsg);
      // volatile uint8_t* result = BlockOnSerializedValue(output_buffer, /*idx*/0);
      // auto ser_end = std::chrono::steady_clock::now();
      // size_t ser_len = GetSerializedLength(output_buffer, /*idx*/0);
      // LOG(ERROR).NoPrefix() << "SERLEN: " << ser_len;
      // std::string serstr((char*)result, ser_len);
      //
      // rr_release(0);
      // free((void*)free0);
      // free((void*)free1);

      std::string serstr;
      auto ser_start = std::chrono::steady_clock::now();
      inmsg->SerializeToString(&serstr);
      auto ser_end = std::chrono::steady_clock::now();

      ser_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (ser_end - ser_start).count());
      ser_l[inmsgid] = serstr.length();
      LOG(ERROR).NoPrefix() << "SER: " << inmsgid << ": " << ser_t[inmsgid].back() << "ns, " << ser_l[inmsgid] << "B";

      // Compress
      // rr_acquire_single(1, 4);
      // rr_set_opc(SNAPPY_COMP_OPCODE, 1);
      // size_t tmp0;
      // uint8_t* compress_output_region = (uint8_t*)AllocAligned(512<<10, &tmp0);// Allocate output buffer?
      // ForcePagedIn((void*)compress_output_region, tmp0);
      //
      // auto comp_start = std::chrono::steady_clock::now();
      // size_t comp_size = SnappyCompress((uint8_t*)serstr.c_str(), serstr.length(), compress_output_region);
      // auto comp_end = std::chrono::steady_clock::now();
      // std::string compstr((char*)compress_output_region, comp_size);
      //
      // free(compress_output_region);
      // rr_release(1);

      std::string compstr;
      auto comp_start = std::chrono::steady_clock::now();
      snappy::Compress(serstr.c_str(), serstr.length(), &compstr);
      auto comp_end = std::chrono::steady_clock::now();

      std::string paddedcompstr = padString(compstr);
      comp_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (comp_end - comp_start).count());
      comp_l[inmsgid] = paddedcompstr.length();
      LOG(ERROR).NoPrefix() << "COMP: " << inmsgid << ": " << comp_t[inmsgid].back() << "ns, " << comp_l[inmsgid] << "B";

      // Encrypt
      rr_acquire_single(3, 0);
      rr_set_opc(AES_OPCODE, 3);

      uint8_t* ciphertext_area = (uint8_t*)AESCBCAccelSetup(paddedcompstr.length() + PAD_AMT);
      auto enc_start = std::chrono::steady_clock::now();
      AESCBCAccel(true,
                  (const uint8_t*)paddedcompstr.c_str(),
                  paddedcompstr.length(),
                  key[0],
                  key[1],
                  0,
                  0,
                  iv[0],
                  iv[1],
                  ciphertext_area);
      auto enc_end = std::chrono::steady_clock::now();

      enc_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (enc_end - enc_start).count());
      enc_l[inmsgid] = paddedcompstr.length();
      LOG(ERROR).NoPrefix() << "ENC: " << inmsgid << ": " << enc_t[inmsgid].back() << "ns, " << enc_l[inmsgid] << "B";

      // Decrypt
      uint8_t* plaintext_area = (uint8_t*)AESCBCAccelSetup(paddedcompstr.length() + PAD_AMT); // +block for sw encrypt

      auto dec_start = std::chrono::steady_clock::now();
      AESCBCAccel(false,
                  ciphertext_area,
                  paddedcompstr.length(),
                  key[0],
                  key[1],
                  0,
                  0,
                  iv[0],
                  iv[1],
                  plaintext_area);
      auto dec_end = std::chrono::steady_clock::now();

      std::string decryptstr((char*)plaintext_area, paddedcompstr.length());
      assert(decryptstr == paddedcompstr);
      free(ciphertext_area);
      free(plaintext_area);
      rr_release(3);

      dec_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (dec_end - dec_start).count());
      dec_l[inmsgid] = paddedcompstr.length();
      LOG(ERROR).NoPrefix() << "DEC: " << inmsgid << ": " << dec_t[inmsgid].back() << "ns, " << dec_l[inmsgid] << "B";

      // Decompress
      rr_acquire_single(4, 5);
      rr_set_opc(SNAPPY_DECOMP_OPCODE, 4);

      size_t tmp1;
      uint8_t* decompress_output_region = (uint8_t*)AllocAligned(512<<10, &tmp1);// Allocate output buffer?
      ForcePagedIn((void*)decompress_output_region, tmp1);

      size_t comp_len = GetSnappyDecompressSize((uint8_t*)decryptstr.c_str(), decryptstr.length()); // TODO: return from RTL?
      LOG(ERROR).NoPrefix() << "DL: " << comp_len;
      auto decomp_start = std::chrono::steady_clock::now();
      SnappyDecompress((uint8_t*)decryptstr.c_str(), decryptstr.length(), decompress_output_region);
      auto decomp_end = std::chrono::steady_clock::now();
      std::string decompstr((char*)decompress_output_region, comp_len);

      free(decompress_output_region);
      rr_release(4);

      // std::string decompstr;
      // auto decomp_start = std::chrono::steady_clock::now();
      // snappy::Uncompress(decryptstr.c_str(), decryptstr.length(), &decompstr);
      // auto decomp_end = std::chrono::steady_clock::now();

      decomp_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (decomp_end - decomp_start).count());
      decomp_l[inmsgid] = decompstr.length();
      LOG(ERROR).NoPrefix() << "DECOMP: " << inmsgid << ": " << decomp_t[inmsgid].back() << "ns, " << decomp_l[inmsgid] << "B";

      // Deserialize
      // rr_acquire_single(5, 2);
      // rr_set_opc(PROTOACC_OPCODE, 5);
      //
      // //AccelSetupFixedAllocRegion(/*total_size*/512 << 10);
      // volatile uint8_t* far; // fixed alloc region
      // volatile uint8_t* aar; // array alloc region
      // AccelSetupFixedAllocRegionPtrPass(/*total_size*/512 << 10, &far, &aar);
      //
      // const void* desc2 = outmsg->GetAccelDescriptor();
      // if (desc2 == nullptr) {
      //   return -1;
      // }
      //
      // auto deser_start = std::chrono::steady_clock::now();
      // AccelParseFromString_Helper(desc2, outmsg, decompstr.c_str(), decompstr.length());
      // BlockOnDeserialization();
      // auto deser_end = std::chrono::steady_clock::now();
      //
      // rr_release(5);
      // free((void*)far);
      // free((void*)aar);

      auto deser_start = std::chrono::steady_clock::now();
      outmsg->ParseFromString(decompstr);
      auto deser_end = std::chrono::steady_clock::now();

      deser_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (deser_end - deser_start).count());
      deser_l[inmsgid] = decompstr.length();
      LOG(ERROR).NoPrefix() << "DESER: " << inmsgid << ": " << deser_t[inmsgid].back() << "ns, " << deser_l[inmsgid] << "B";

    }
  }

  // // this is in-order
  // LOG(ERROR) << "ser/comp-tput-ratio, comp/enc-tput-ratio, dec/decomp-tput-ratio, decomp/deser-tput-ratio";

  size_t i = 0;
  for (auto const& pair : *fleetbench::rpc::kPrograms) {
    for (size_t j = 0; j < fleetbench::rpc::kMaxMessagesPerProgram; j++) {
      for (size_t k = 0; k < fleetbench::rpc::kMaxSettersPerMessage; k++) {
        // one for req other for resp
        for (size_t l = 0; l < 2; l++) {
          auto ser_v = ser_t[i]; // vec
          auto ser_lv = ser_l[i];
          auto comp_v = comp_t[i]; // vec
          auto comp_lv = comp_l[i];
          auto enc_v = enc_t[i]; // vec
          auto enc_lv = enc_l[i];
          auto dec_v = dec_t[i]; // vec
          auto dec_lv = dec_l[i];
          auto decomp_v = decomp_t[i]; // vec
          auto decomp_lv = decomp_l[i];
          auto deser_v = deser_t[i]; // vec
          auto deser_lv = deser_l[i];

          // auto ser_mean = std::accumulate(ser_v.begin() + WARMUP_RUNS, ser_v.end(), 0.0) / (ser_v.size() - WARMUP_RUNS);
          // auto ser_mean_tput = ser_mean / ser_lv;
          // auto comp_mean = std::accumulate(comp_v.begin() + WARMUP_RUNS, comp_v.end(), 0.0) / (comp_v.size() - WARMUP_RUNS);
          // auto comp_mean_tput = comp_mean / comp_lv;
          // auto enc_mean = std::accumulate(enc_v.begin() + WARMUP_RUNS, enc_v.end(), 0.0) / (enc_v.size() - WARMUP_RUNS);
          // auto enc_mean_tput = enc_mean / enc_lv;
          // auto dec_mean = std::accumulate(dec_v.begin() + WARMUP_RUNS, dec_v.end(), 0.0) / (dec_v.size() - WARMUP_RUNS);
          // auto dec_mean_tput = dec_mean / dec_lv;
          // auto decomp_mean = std::accumulate(decomp_v.begin() + WARMUP_RUNS, decomp_v.end(), 0.0) / (decomp_v.size() - WARMUP_RUNS);
          // auto decomp_mean_tput = decomp_mean / decomp_lv;
          // auto deser_mean = std::accumulate(deser_v.begin() + WARMUP_RUNS, deser_v.end(), 0.0) / (deser_v.size() - WARMUP_RUNS);
          // auto deser_mean_tput = deser_mean / deser_lv;
          //
          // LOG(ERROR) << ser_mean_tput/comp_mean_tput << ", " << comp_mean_tput/enc_mean_tput << ", " << dec_mean_tput/decomp_mean_tput << ", " << decomp_mean_tput/deser_mean_tput;

          std::string typ = (l == 0) ? "REQ" : "RSP";
          LOG(ERROR).NoPrefix() <<
            pair.first << "," << j << "," << k << "," << typ << "," <<
            TOTAL_RUNS << "," << ser_lv << "," << comp_lv << "," << enc_lv << "," << dec_lv << "," << decomp_lv << "," << deser_lv;
          std::stringstream ss;
          for (const auto& e : ser_v) {
            ss << e << ",";
          }
          LOG(ERROR).NoPrefix() << ss.str();
          ss.str("");
          for (const auto& e : comp_v) {
            ss << e << ",";
          }
          LOG(ERROR).NoPrefix() << ss.str();
          ss.str("");
          for (const auto& e : enc_v) {
            ss << e << ",";
          }
          LOG(ERROR).NoPrefix() << ss.str();
          ss.str("");
          for (const auto& e : dec_v) {
            ss << e << ",";
          }
          LOG(ERROR).NoPrefix() << ss.str();
          ss.str("");
          for (const auto& e : decomp_v) {
            ss << e << ",";
          }
          LOG(ERROR).NoPrefix() << ss.str();
          ss.str("");
          for (const auto& e : deser_v) {
            ss << e << ",";
          }
          LOG(ERROR).NoPrefix() << ss.str();
          ss.str("");

          i += 1;
        }
      }
    }
  }

  return 0;
}

int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);

  LOG(ERROR).NoPrefix() << "Starting...";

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
  LOG(ERROR).NoPrefix() << "mlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  asm volatile ("addi x0, x1, 0");
  do_loop();
  asm volatile ("addi x0, x2, 0");

  ta = std::chrono::steady_clock::now();
  if (munlockall() != 0) {
    return -1;
  }
  tb = std::chrono::steady_clock::now();
  LOG(ERROR).NoPrefix() << "munlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  LOG(ERROR).NoPrefix() << "Completed";

  return 0;
}
