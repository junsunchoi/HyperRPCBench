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

int do_loop(bool is_req, google::protobuf::Arena* arena) {
  std::string s_(1 << 20, 'a');

  // tuple{sermsg, instr, outstr, uint8, desermsg}
  std::vector<std::tuple<google::protobuf::MessageLite*, std::string, uint8_t*, google::protobuf::MessageLite*, std::string>> message_buffers_;

  size_t i = 0;
  for (auto const& pair : *fleetbench::rpc::kPrograms) {
    for (size_t j = 0; j < fleetbench::rpc::kMaxMessagesPerProgram; j++) {
      for (size_t k = 0; k < fleetbench::rpc::kMaxSettersPerMessage; k++) {
        google::protobuf::MessageLite* msg;
        google::protobuf::MessageLite* msg2;

        msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(arena);
        fleetbench::rpc::RequestMessage_Set(pair.first/*"Minimal"*/, j, k, static_cast<fleetbench::rpc::RequestMessage*>(msg), &s_);
        msg->SetUniqueId(i);
        msg2 = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(arena);
        msg2->SetUniqueId(i);
        message_buffers_.push_back(std::make_tuple(msg, "", (uint8_t*)NULL, msg2, ""));

        msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(arena);
        fleetbench::rpc::ResponseMessage_Set(pair.first/*"Minimal"*/, j, k, static_cast<fleetbench::rpc::ResponseMessage*>(msg), &s_);
        msg->SetUniqueId(i + 1);
        msg2 = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(arena);
        msg2->SetUniqueId(i + 1);
        message_buffers_.push_back(std::make_tuple(msg, "", (uint8_t*)NULL, msg2, ""));

        i += 2;
      }
    }
  }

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

  // Seed the random number generator
  std::mt19937 generator(1234);

  // Shuffle the vector
  std::shuffle(message_buffers_.begin(), message_buffers_.end(), generator);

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

  // Serialize
  for (size_t l = 0; l < TOTAL_RUNS; l++) {
    for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
      auto tup = message_buffers_[mi];
      auto msg = std::get<0>(tup);

      std::string serstr;
      auto ser_start = std::chrono::steady_clock::now();
      msg->SerializeToString(&serstr);
      auto ser_end = std::chrono::steady_clock::now();

      ser_t[msg->GetUniqueId()].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (ser_end - ser_start).count());
      ser_l[msg->GetUniqueId()] = serstr.length();
      LOG(INFO) << "SER: " << msg->GetUniqueId() << ": " << ser_t[msg->GetUniqueId()].back() << "ns, " << ser_l[msg->GetUniqueId()] << "B";

      message_buffers_[mi] = std::make_tuple(msg, serstr, std::get<2>(tup), std::get<3>(tup), "");
    }
  }

  // Compress
  for (size_t l = 0; l < TOTAL_RUNS; l++) {
    for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
      auto tup = message_buffers_[mi];
      auto msg = std::get<0>(tup);
      auto serstr = std::get<1>(tup);

      std::string compstr;
      auto comp_start = std::chrono::steady_clock::now();
      snappy::Compress(serstr.c_str(), serstr.length(), &compstr);
      auto comp_end = std::chrono::steady_clock::now();

      std::string paddedcompstr = padString(compstr);
      comp_t[msg->GetUniqueId()].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (comp_end - comp_start).count());
      comp_l[msg->GetUniqueId()] = paddedcompstr.length();
      LOG(INFO) << "COMP: " << msg->GetUniqueId() << ": " << comp_t[msg->GetUniqueId()].back() << "ns, " << comp_l[msg->GetUniqueId()] << "B";

      // keep same serstr for future iters
      message_buffers_[mi] = std::make_tuple(msg, serstr, std::get<2>(tup), std::get<3>(tup), paddedcompstr);
    }
  }

  // Encrypt
  for (size_t l = 0; l < TOTAL_RUNS; l++) {
    for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
      auto tup = message_buffers_[mi];
      auto msg = std::get<0>(tup);
      auto compstr = std::get<4>(tup);

      size_t tmp1;
      uint8_t* ciphertext_area = (uint8_t*)AllocAligned(compstr.length() + PAD_AMT, &tmp1);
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
      if (!EVP_EncryptUpdate(ctx, ciphertext_area, &len, (const uint8_t*)compstr.c_str(), compstr.length()))
        handleErrors();
      auto enc_end = std::chrono::steady_clock::now();
      final_len = len;

      if (!EVP_EncryptFinal_ex(ctx, ciphertext_area + len, &len))
        handleErrors();
      final_len += len;

      // encryption always pads an extra block size
      assert(final_len == compstr.length() + 16);

      EVP_CIPHER_CTX_free(ctx);

      enc_t[msg->GetUniqueId()].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (enc_end - enc_start).count());
      enc_l[msg->GetUniqueId()] = final_len;
      LOG(INFO) << "ENC: " << msg->GetUniqueId() << ": " << enc_t[msg->GetUniqueId()].back() << "ns, " << enc_l[msg->GetUniqueId()] << "B";

      auto old_ciphertext_area = std::get<2>(tup);
      if (old_ciphertext_area != NULL) {
        free(old_ciphertext_area);
      }

      message_buffers_[mi] = std::make_tuple(msg, std::get<1>(tup), ciphertext_area, std::get<3>(tup), std::get<4>(tup));
    }
  }

  // Decrypt
  for (size_t l = 0; l < TOTAL_RUNS; l++) {
    for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
      auto tup = message_buffers_[mi];
      auto msg = std::get<0>(tup);
      auto ciphertext_area = std::get<2>(tup);
      auto final_len = enc_l[msg->GetUniqueId()];

      size_t tmp1;
      uint8_t* plaintext_area = (uint8_t*)AllocAligned(final_len, &tmp1);
      ForcePagedIn((void*)plaintext_area, tmp1);

      EVP_CIPHER_CTX *ctx;
      int len;
      if (!(ctx = EVP_CIPHER_CTX_new()))
        handleErrors();

      EVP_CIPHER_CTX_set_padding(ctx, 0);

      if (!EVP_DecryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, (uint8_t*)key, (uint8_t*)iv))
        handleErrors();

      len = 0;
      auto dec_start = std::chrono::steady_clock::now();
      if (!EVP_DecryptUpdate(ctx, plaintext_area, &len, ciphertext_area, final_len))
        handleErrors();
      auto dec_end = std::chrono::steady_clock::now();
      final_len = len;

      if (!EVP_DecryptFinal_ex(ctx, plaintext_area + len, &len))
        handleErrors();
      final_len += len;

      EVP_CIPHER_CTX_free(ctx);

      dec_t[msg->GetUniqueId()].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (dec_end - dec_start).count());
      dec_l[msg->GetUniqueId()] = final_len;
      LOG(INFO) << "DEC: " << msg->GetUniqueId() << ": " << dec_t[msg->GetUniqueId()].back() << "ns, " << dec_l[msg->GetUniqueId()] << "B";

      // if this is true we can just re-use the compstr from before (should have already removed the padding given in encryption)
      std::string decstr((char*)plaintext_area, final_len);
      auto olddecstr = std::get<4>(tup);
      assert(decstr == olddecstr);
      free(plaintext_area);

      // pass through the ciphertext_area and free it in the decompress step
      message_buffers_[mi] = std::make_tuple(msg, olddecstr, ciphertext_area, std::get<3>(tup), olddecstr);
    }
  }

  // Decompress
  for (size_t l = 0; l < TOTAL_RUNS; l++) {
    for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
      auto tup = message_buffers_[mi];
      auto msg = std::get<0>(tup);
      auto compstr = std::get<1>(tup);

      std::string decompstr;
      auto decomp_start = std::chrono::steady_clock::now();
      snappy::Uncompress(compstr.c_str(), compstr.length(), &decompstr);
      auto decomp_end = std::chrono::steady_clock::now();

      decomp_t[msg->GetUniqueId()].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (decomp_end - decomp_start).count());
      decomp_l[msg->GetUniqueId()] = decompstr.length();
      LOG(INFO) << "DECOMP: " << msg->GetUniqueId() << ": " << decomp_t[msg->GetUniqueId()].back() << "ns, " << decomp_l[msg->GetUniqueId()] << "B";

      // done here instead of before to avoid segfault freeing stuff
      auto old_ciphertext_area = std::get<2>(tup);
      if (old_ciphertext_area != NULL) {
        free(old_ciphertext_area);
      }

      message_buffers_[mi] = std::make_tuple(msg, compstr, (uint8_t*)NULL, std::get<3>(tup), decompstr);
    }
  }

  // Deserialize
  for (size_t l = 0; l < TOTAL_RUNS; l++) {
    for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
      auto tup = message_buffers_[mi];
      auto serstr = std::get<4>(tup);
      auto msg = std::get<3>(tup);

      auto deser_start = std::chrono::steady_clock::now();
      msg->ParseFromString(serstr);
      auto deser_end = std::chrono::steady_clock::now();

      deser_t[msg->GetUniqueId()].push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (deser_end - deser_start).count());
      deser_l[msg->GetUniqueId()] = serstr.length();
      LOG(INFO) << "DESER: " << msg->GetUniqueId() << ": " << deser_t[msg->GetUniqueId()].back() << "ns, " << deser_l[msg->GetUniqueId()] << "B";

      message_buffers_[mi] = std::make_tuple(std::get<0>(tup), std::get<1>(tup), (uint8_t*)NULL, msg, serstr);
    }
  }

  // this is in-order
  LOG(ERROR) << "ser/comp-tput-ratio, comp/enc-tput-ratio, dec/decomp-tput-ratio, decomp/deser-tput-ratio";
  for (size_t mi = 0; mi < message_buffers_.size(); mi++) {
    auto ser_v = ser_t[mi]; // vec
    auto ser_lv = ser_l[mi];
    auto comp_v = comp_t[mi]; // vec
    auto comp_lv = comp_l[mi];
    auto enc_v = enc_t[mi]; // vec
    auto enc_lv = enc_l[mi];
    auto dec_v = dec_t[mi]; // vec
    auto dec_lv = dec_l[mi];
    auto decomp_v = decomp_t[mi]; // vec
    auto decomp_lv = decomp_l[mi];
    auto deser_v = deser_t[mi]; // vec
    auto deser_lv = deser_l[mi];

    auto ser_mean = std::accumulate(ser_v.begin() + WARMUP_RUNS, ser_v.end(), 0.0) / (ser_v.size() - WARMUP_RUNS);
    auto ser_mean_tput = ser_mean / ser_lv;
    auto comp_mean = std::accumulate(comp_v.begin() + WARMUP_RUNS, comp_v.end(), 0.0) / (comp_v.size() - WARMUP_RUNS);
    auto comp_mean_tput = comp_mean / comp_lv;
    auto enc_mean = std::accumulate(enc_v.begin() + WARMUP_RUNS, enc_v.end(), 0.0) / (enc_v.size() - WARMUP_RUNS);
    auto enc_mean_tput = enc_mean / enc_lv;
    auto dec_mean = std::accumulate(dec_v.begin() + WARMUP_RUNS, dec_v.end(), 0.0) / (dec_v.size() - WARMUP_RUNS);
    auto dec_mean_tput = dec_mean / dec_lv;
    auto decomp_mean = std::accumulate(decomp_v.begin() + WARMUP_RUNS, decomp_v.end(), 0.0) / (decomp_v.size() - WARMUP_RUNS);
    auto decomp_mean_tput = decomp_mean / decomp_lv;
    auto deser_mean = std::accumulate(deser_v.begin() + WARMUP_RUNS, deser_v.end(), 0.0) / (deser_v.size() - WARMUP_RUNS);
    auto deser_mean_tput = deser_mean / deser_lv;

    LOG(ERROR) << ser_mean_tput/comp_mean_tput << ", " << comp_mean_tput/enc_mean_tput << ", " << dec_mean_tput/decomp_mean_tput << ", " << decomp_mean_tput/deser_mean_tput;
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
  //LOG(ERROR) << "mlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  // share arena between all messages created
  google::protobuf::Arena arena;

  do_loop(true, &arena);

  ta = std::chrono::steady_clock::now();
  if (munlockall() != 0) {
    return -1;
  }
  tb = std::chrono::steady_clock::now();
  //LOG(ERROR) << "munlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  return 0;
}
