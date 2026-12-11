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

#include <sched.h>
#include <atomic>
#include <numeric>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <sys/mman.h>
#include <stdlib.h>
#define __STDC_FORMAT_MACROS 1
#include <inttypes.h>

#include "absl/flags/parse.h"
#include "absl/log/log.h"
#if defined(USE_ENCRYPT_ACC) || defined(USE_DECRYPT_ACC)
extern "C" {
#include "rerocc.h"
#include "crypto_rocc.h"
}
#endif
extern "C" {
#include "helpers.h"
}
#include <openssl/evp.h>
#include <openssl/err.h>

#define AES_BLOCK_BITS (128)
#define AES_BLOCK_BYTES (AES_BLOCK_BITS / 8)

#define MAX_DATA_LEN_BYTES (1UL << 20)

#define WARMUP_RUNS 1
#define MEASURED_RUNS 5
#define TOTAL_RUNS (WARMUP_RUNS + MEASURED_RUNS)

#define CHECK

void print_blocks(unsigned char* data, size_t blk_cnt) {
  uint64_t* data64 = (uint64_t*)data;
  for (size_t i = 0; i < blk_cnt; i++) {
    uint64_t* data64_1 = data64 + (2*i) + 1;
    uint64_t* data64_0 = data64 + (2*i) + 0;

    printf("Block[%" PRIu64 "]: 0x%016" PRIx64 "%016" PRIx64 " (%p,%p)\n", i, *data64_1, *data64_0, data64_1, data64_0);
  }
}

void handleErrors(void) {
  ERR_print_errors_fp(stderr);
  exit(1);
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
  LOG(INFO) << "mlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  srand(0);

  // initialize large array of data to process
  unsigned char data[MAX_DATA_LEN_BYTES];
  for (size_t i = 0; i < MAX_DATA_LEN_BYTES; ++i) {
    data[i] = rand();
  }

  // initialize random key
  uint64_t key[2];
  for (size_t i = 0; i < 4; ++i) {
    key[i] = rand();
  }
  LOG(INFO) << "Set key";

  // initialize random iv
  uint64_t iv[2];
  for (size_t i = 0; i < 2; ++i) {
    iv[i] = rand();
  }
  LOG(INFO) << "Set IV";

  //print_blocks((uint8_t*)iv, 1);

  // since they share the same opcode
#if defined(USE_ENCRYPT_ACC) || defined(USE_DECRYPT_ACC)
  rr_acquire_single(0, 0);
  rr_set_opc(AES_OPCODE, 0);
#endif

#if defined(USE_ENCRYPT_ACC) || defined(USE_DECRYPT_ACC)
  uint8_t* ciphertext_area = (uint8_t*)AESCBCAccelSetup(MAX_DATA_LEN_BYTES + AES_BLOCK_BYTES); // +block for sw encrypt
#else
  size_t tmp0;
  uint8_t* ciphertext_area = (uint8_t*)AllocAligned(MAX_DATA_LEN_BYTES + AES_BLOCK_BYTES, &tmp0); // +block for sw encrypt
  ForcePagedIn((void*)ciphertext_area, tmp0);
#endif
  LOG(INFO) << "Setup ciphertext_area";

#if defined(USE_ENCRYPT_ACC) || defined(USE_DECRYPT_ACC)
  uint8_t* plaintext_area = (uint8_t*)AESCBCAccelSetup(MAX_DATA_LEN_BYTES + AES_BLOCK_BYTES); // +block for sw encrypt
#else
  size_t tmp1;
  uint8_t* plaintext_area = (uint8_t*)AllocAligned(MAX_DATA_LEN_BYTES + AES_BLOCK_BYTES, &tmp1); // +block for sw encrypt
  ForcePagedIn((void*)plaintext_area, tmp1);
#endif
  LOG(INFO) << "Setup plaintext_area";

  // sweep 16B -> MAX_DATA_LEN_BYTES (which is a pow2)
  size_t cur_sz_bytes = AES_BLOCK_BYTES;
  while (cur_sz_bytes <= MAX_DATA_LEN_BYTES) {
    uint64_t data_len = cur_sz_bytes;

    std::vector<size_t> enc_v;
    std::vector<size_t> dec_v;
    for (size_t i = 0; i < TOTAL_RUNS; ++i) {
#if !defined(USE_ENCRYPT_ACC) || !defined(USE_DECRYPT_ACC)
      EVP_CIPHER_CTX *ctx;
      int len;
#endif
      int final_len;

#ifdef USE_ENCRYPT_ACC
      auto enc_start = std::chrono::steady_clock::now();
      AESCBCAccel(true,
                  data,
                  data_len,
                  key[0],
                  key[1],
                  0,
                  0,
                  iv[0],
                  iv[1],
                  ciphertext_area);
      auto enc_end = std::chrono::steady_clock::now();
      final_len = data_len;
#else
      if (!(ctx = EVP_CIPHER_CTX_new()))
        handleErrors();

      EVP_CIPHER_CTX_set_padding(ctx, 0);

      if (!EVP_EncryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, (uint8_t*)key, (uint8_t*)iv))
        handleErrors();

      len = 0;
      auto enc_start = std::chrono::steady_clock::now();
      if (!EVP_EncryptUpdate(ctx, ciphertext_area, &len, data, data_len))
        handleErrors();
      auto enc_end = std::chrono::steady_clock::now();
      final_len = len;

      if (!EVP_EncryptFinal_ex(ctx, ciphertext_area + len, &len))
        handleErrors();
      final_len += len;

      assert(final_len == data_len + 16);

      EVP_CIPHER_CTX_free(ctx);
#endif
      enc_v.push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (enc_end - enc_start).count());

      // LOG(INFO) << "Encrypt " << data_len << " success. Printing IV";
      // print_blocks((uint8_t*)iv, 1);

#ifdef USE_DECRYPT_ACC
      auto dec_start = std::chrono::steady_clock::now();
      AESCBCAccel(false,
                  ciphertext_area,
                  data_len,
                  key[0],
                  key[1],
                  0,
                  0,
                  iv[0],
                  iv[1],
                  plaintext_area);
      auto dec_end = std::chrono::steady_clock::now();
      final_len = data_len;
#else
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

      assert(final_len == data_len);

      EVP_CIPHER_CTX_free(ctx);
#endif
      dec_v.push_back(std::chrono::duration_cast<std::chrono::nanoseconds> (dec_end - dec_start).count());

      // LOG(INFO) << "Decrypt " << data_len << " success. Printing IV";
      // print_blocks((uint8_t*)iv, 1);

#ifdef CHECK
      bool fail = false;
      for (size_t j = 0; j < data_len; j++) {
        if (data[j] != plaintext_area[j]) {
          LOG(INFO) << "idx " << j << ": expected: " << data[j] << " got: " << plaintext_area[j];
          exit(1);
        }
      }
#endif

      memset(plaintext_area, 0, data_len);
      memset(ciphertext_area, 0, data_len);
    }

    auto enc_min = std::min_element(enc_v.begin() + WARMUP_RUNS, enc_v.end());
    auto enc_max = std::max_element(enc_v.begin() + WARMUP_RUNS, enc_v.end());
    auto enc_mean = (std::accumulate(enc_v.begin() + WARMUP_RUNS, enc_v.end(), 0.0) / (enc_v.size() - WARMUP_RUNS));
    auto dec_min = std::min_element(dec_v.begin() + WARMUP_RUNS, dec_v.end());
    auto dec_max = std::max_element(dec_v.begin() + WARMUP_RUNS, dec_v.end());
    auto dec_mean = (std::accumulate(dec_v.begin() + WARMUP_RUNS, dec_v.end(), 0.0) / (dec_v.size() - WARMUP_RUNS));

    LOG(INFO) << "3:C:DC:L, " <<
      *enc_min << ", " << *enc_max << ", " << enc_mean <<
      ", " <<
      *dec_min << ", " << *dec_max << ", " << dec_mean <<
      ", " <<
      data_len;

    cur_sz_bytes *= 2;
  }

#ifdef USE_ENCRYPT_ACC
  free(ciphertext_area);
  rr_release(0);
#endif

  ta = std::chrono::steady_clock::now();
  if (munlockall() != 0) {
    return -1;
  }
  tb = std::chrono::steady_clock::now();
  LOG(INFO) << "munlockall time (ns): " << std::chrono::duration_cast<std::chrono::nanoseconds> (tb - ta).count();

  return 0;
}
