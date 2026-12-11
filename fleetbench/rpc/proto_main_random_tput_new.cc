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
#include <openssl/evp.h>
#include <openssl/err.h>
extern "C" {
#include "helpers.h"
#include "descriptor_printer.h"
}

#define WARMUP_RUNS 2
#define MEASURED_RUNS 5
#define TOTAL_RUNS (WARMUP_RUNS + MEASURED_RUNS)

void handleErrors(void) {
  ERR_print_errors_fp(stderr);
  exit(1);
}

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

      std::string serstr;
      auto ser_start = std::chrono::steady_clock::now();
      inmsg->SerializeToString(&serstr);
      auto ser_end = std::chrono::steady_clock::now();

      ser_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (ser_end - ser_start).count());
      ser_l[inmsgid] = serstr.length();
      //LOG(INFO) << "SER: " << inmsgid << ": " << ser_t[inmsgid].back() << "ns, " << ser_l[inmsgid] << "B";

      // Compress
      std::string compstr;
      auto comp_start = std::chrono::steady_clock::now();
      snappy::Compress(serstr.c_str(), serstr.length(), &compstr);
      auto comp_end = std::chrono::steady_clock::now();

      std::string paddedcompstr = padString(compstr);
      comp_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (comp_end - comp_start).count());
      comp_l[inmsgid] = paddedcompstr.length();
      //LOG(INFO) << "COMP: " << inmsgid << ": " << comp_t[inmsgid].back() << "ns, " << comp_l[inmsgid] << "B";

      // Encrypt
      size_t tmp1;
      uint8_t* ciphertext_area = (uint8_t*)AllocAligned(paddedcompstr.length() + PAD_AMT, &tmp1);
      ForcePagedIn((void*)ciphertext_area, tmp1);

      EVP_CIPHER_CTX *ctx;
      int final_len;
      int len;
      if (!(ctx = EVP_CIPHER_CTX_new()))
        handleErrors();

      EVP_CIPHER_CTX_set_padding(ctx, 0);

      if (!EVP_EncryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, (uint8_t*)key, (uint8_t*)iv))
        handleErrors();

      len = 0;
      auto enc_start = std::chrono::steady_clock::now();
      if (!EVP_EncryptUpdate(ctx, ciphertext_area, &len, (const uint8_t*)paddedcompstr.c_str(), paddedcompstr.length()))
        handleErrors();
      auto enc_end = std::chrono::steady_clock::now();
      final_len = len;

      if (!EVP_EncryptFinal_ex(ctx, ciphertext_area + len, &len))
        handleErrors();
      final_len += len;

      // encryption always pads an extra block size
      assert(final_len == paddedcompstr.length() + PAD_AMT);

      EVP_CIPHER_CTX_free(ctx);

      enc_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (enc_end - enc_start).count());
      enc_l[inmsgid] = final_len;
      //LOG(INFO) << "ENC: " << inmsgid << ": " << enc_t[inmsgid].back() << "ns, " << enc_l[inmsgid] << "B";

      // Decrypt
      size_t tmp2;
      uint8_t* plaintext_area = (uint8_t*)AllocAligned(final_len, &tmp2);
      ForcePagedIn((void*)plaintext_area, tmp2);

      EVP_CIPHER_CTX *decctx;
      if (!(decctx = EVP_CIPHER_CTX_new()))
        handleErrors();

      EVP_CIPHER_CTX_set_padding(decctx, 0);

      if (!EVP_DecryptInit_ex(decctx, EVP_aes_128_cbc(), NULL, (uint8_t*)key, (uint8_t*)iv))
        handleErrors();

      len = 0;
      auto dec_start = std::chrono::steady_clock::now();
      if (!EVP_DecryptUpdate(decctx, plaintext_area, &len, ciphertext_area, final_len))
        handleErrors();
      auto dec_end = std::chrono::steady_clock::now();
      final_len = len;

      if (!EVP_DecryptFinal_ex(decctx, plaintext_area + len, &len))
        handleErrors();
      final_len += len;

      EVP_CIPHER_CTX_free(decctx);

      dec_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (dec_end - dec_start).count());
      dec_l[inmsgid] = final_len;
      //LOG(INFO) << "DEC: " << inmsgid << ": " << dec_t[inmsgid].back() << "ns, " << dec_l[inmsgid] << "B";

      std::string decryptstr((char*)plaintext_area, final_len);
      assert(decryptstr == paddedcompstr);
      free(ciphertext_area);
      free(plaintext_area);

      // Decompress
      std::string decompstr;
      auto decomp_start = std::chrono::steady_clock::now();
      snappy::Uncompress(decryptstr.c_str(), decryptstr.length(), &decompstr);
      auto decomp_end = std::chrono::steady_clock::now();

      decomp_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (decomp_end - decomp_start).count());
      decomp_l[inmsgid] = decompstr.length();
      //LOG(INFO) << "DECOMP: " << inmsgid << ": " << decomp_t[inmsgid].back() << "ns, " << decomp_l[inmsgid] << "B";

      // Deserialize
      auto deser_start = std::chrono::steady_clock::now();
      outmsg->ParseFromString(decompstr);
      auto deser_end = std::chrono::steady_clock::now();

      deser_t[inmsgid].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (deser_end - deser_start).count());
      deser_l[inmsgid] = decompstr.length();
      //LOG(INFO) << "DESER: " << inmsgid << ": " << deser_t[inmsgid].back() << "ns, " << deser_l[inmsgid] << "B";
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

  LOG(INFO) << "Starting...";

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

  do_loop();

  ta = std::chrono::steady_clock::now();
  if (munlockall() != 0) {
    return -1;
  }
  tb = std::chrono::steady_clock::now();
  LOG(ERROR) << "munlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  LOG(INFO) << "Completed";

  return 0;
}
