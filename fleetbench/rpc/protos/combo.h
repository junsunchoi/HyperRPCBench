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

// WARNING: DO NOT EDIT! This file is auto-generated.

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_COMBO_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_COMBO_H_

#include <map>
#include <string>
#include <chrono>

#include "absl/log/log.h"
#include "absl/log/check.h"
#include "absl/strings/string_view.h"
#include "fleetbench/rpc/protos/P0RequestMessage.h"
#include "fleetbench/rpc/protos/P0ResponseMessage.h"
#include "fleetbench/rpc/protos/P10RequestMessage.h"
#include "fleetbench/rpc/protos/P10ResponseMessage.h"
#include "fleetbench/rpc/protos/P1RequestMessage.h"
#include "fleetbench/rpc/protos/P1ResponseMessage.h"
#include "fleetbench/rpc/protos/P2RequestMessage.h"
#include "fleetbench/rpc/protos/P2ResponseMessage.h"
#include "fleetbench/rpc/protos/P3RequestMessage.h"
#include "fleetbench/rpc/protos/P3ResponseMessage.h"
#include "fleetbench/rpc/protos/P4RequestMessage.h"
#include "fleetbench/rpc/protos/P4ResponseMessage.h"
#include "fleetbench/rpc/protos/P5RequestMessage.h"
#include "fleetbench/rpc/protos/P5ResponseMessage.h"
#include "fleetbench/rpc/protos/P6RequestMessage.h"
#include "fleetbench/rpc/protos/P6ResponseMessage.h"
#include "fleetbench/rpc/protos/P7RequestMessage.h"
#include "fleetbench/rpc/protos/P7ResponseMessage.h"
#include "fleetbench/rpc/protos/P8RequestMessage.h"
#include "fleetbench/rpc/protos/P8ResponseMessage.h"
#include "fleetbench/rpc/protos/P9RequestMessage.h"
#include "fleetbench/rpc/protos/P9ResponseMessage.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"
#include "fleetbench/rpc/protos/ResponseMessage.pb.h"

namespace fleetbench::rpc {

const int kMaxSettersPerMessage = 4;
const int kMaxMessagesPerProgram = 3;
inline const std::map<absl::string_view, int>* kPrograms = new
std::map<absl::string_view, int>({{"0", 0}, {"1", 1}, {"2", 2}, {"3", 3},
{"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"Fleet", 10}, {"Minimal", 11}});

inline void RequestMessage_Set(absl::string_view program, const int msg_idx,
                               const int var_idx,
                               fleetbench::rpc::RequestMessage* message,
                               std::string* s) {
  CHECK(kPrograms->count(program)) << "Invalid program";
  switch (kPrograms->at(program)) {
    case 0:
      fleetbench::rpc::P0RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p0(), s);
      break;

    case 1:
      fleetbench::rpc::P1RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p1(), s);
      break;

    case 2:
      fleetbench::rpc::P2RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p2(), s);
      break;

    case 3:
      fleetbench::rpc::P3RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p3(), s);
      break;

    case 4:
      fleetbench::rpc::P4RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p4(), s);
      break;

    case 5:
      fleetbench::rpc::P5RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p5(), s);
      break;

    case 6:
      fleetbench::rpc::P6RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p6(), s);
      break;

    case 7:
      fleetbench::rpc::P7RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p7(), s);
      break;

    case 8:
      fleetbench::rpc::P8RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p8(), s);
      break;

    case 9:
      fleetbench::rpc::P9RequestMessage_Set(msg_idx, var_idx,
                                            message->mutable_p9(), s);
      break;

    case 10:
      fleetbench::rpc::P10RequestMessage_Set(msg_idx, var_idx,
                                             message->mutable_p10(), s);
      break;

    case 11:
      message->mutable_mrm()->set_payload(0);
      break;

    default:
      break;
  }

#ifdef MEASUREMENTS
  auto t0 = std::chrono::steady_clock::now();
#endif
  // call so this can be cached for downstream message operations
  size_t sersz = message->ByteSizeLong();
#ifdef MEASUREMENTS
  auto t1 = std::chrono::steady_clock::now();
  int cachedsz = message->GetCachedSize();
  auto t2 = std::chrono::steady_clock::now();
  int cachedsz1 = message->GetCachedSize();
  auto t3 = std::chrono::steady_clock::now();
  auto uncached_t = std::chrono::duration_cast<std::chrono::nanoseconds> (t1 - t0).count();
  auto cached0_t = std::chrono::duration_cast<std::chrono::nanoseconds> (t2 - t1).count();
  auto cached1_t = std::chrono::duration_cast<std::chrono::nanoseconds> (t3 - t2).count();

  LOG(INFO) << "ReqProg, MsgIdx, VarIdx, SerSz, UncT, C0T, C1T: " <<
    program << ", " <<
    msg_idx << ", " <<
    var_idx << ", " <<
    sersz << ", " <<
    uncached_t << ", " <<
    cached0_t << ", " <<
    cached1_t;
#endif
}


inline void ResponseMessage_Set(absl::string_view program, const int msg_idx,
                                const int var_idx,
                                fleetbench::rpc::ResponseMessage* message,
                                std::string* s) {
  CHECK(kPrograms->count(program)) << "Invalid program";
  switch (kPrograms->at(program)) {
    case 0:
      fleetbench::rpc::P0ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p0(), s);
      break;

    case 1:
      fleetbench::rpc::P1ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p1(), s);
      break;

    case 2:
      fleetbench::rpc::P2ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p2(), s);
      break;

    case 3:
      fleetbench::rpc::P3ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p3(), s);
      break;

    case 4:
      fleetbench::rpc::P4ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p4(), s);
      break;

    case 5:
      fleetbench::rpc::P5ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p5(), s);
      break;

    case 6:
      fleetbench::rpc::P6ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p6(), s);
      break;

    case 7:
      fleetbench::rpc::P7ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p7(), s);
      break;

    case 8:
      fleetbench::rpc::P8ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p8(), s);
      break;

    case 9:
      fleetbench::rpc::P9ResponseMessage_Set(msg_idx, var_idx,
                                             message->mutable_p9(), s);
      break;

    case 10:
      fleetbench::rpc::P10ResponseMessage_Set(msg_idx, var_idx,
                                              message->mutable_p10(), s);
      break;

    case 11:
      message->mutable_mrm()->set_payload(0);
      break;

    default:
      break;
  }

#ifdef MEASUREMENTS
  auto t0 = std::chrono::steady_clock::now();
#endif
  // call so this can be cached for downstream message operations
  size_t sersz = message->ByteSizeLong();
#ifdef MEASUREMENTS
  auto t1 = std::chrono::steady_clock::now();
  int cachedsz = message->GetCachedSize();
  auto t2 = std::chrono::steady_clock::now();
  int cachedsz1 = message->GetCachedSize();
  auto t3 = std::chrono::steady_clock::now();
  auto uncached_t = std::chrono::duration_cast<std::chrono::nanoseconds> (t1 - t0).count();
  auto cached0_t = std::chrono::duration_cast<std::chrono::nanoseconds> (t2 - t1).count();
  auto cached1_t = std::chrono::duration_cast<std::chrono::nanoseconds> (t3 - t2).count();

  LOG(INFO) << "RespProg, MsgIdx, VarIdx, SerSz, UncT, C0T, C1T: " <<
    program << ", " <<
    msg_idx << ", " <<
    var_idx << ", " <<
    sersz << ", " <<
    uncached_t << ", " <<
    cached0_t << ", " <<
    cached1_t;
#endif
}

typedef std::tuple<absl::string_view, size_t, size_t> key_t;

struct key_hash : public std::unary_function<key_t, std::size_t> {
  std::size_t operator()(const key_t& k) const {

    return std::hash<std::string_view>()(std::get<0>(k)) ^ std::get<1>(k) ^ std::get<2>(k);
  }
};

struct key_equal : public std::binary_function<key_t, key_t, bool> {
  bool operator()(const key_t& v0, const key_t& v1) const {
    return (
      std::get<0>(v0) == std::get<0>(v1) &&
      std::get<1>(v0) == std::get<1>(v1) &&
      std::get<2>(v0) == std::get<2>(v1)
    );
  }
};

typedef std::unordered_map<const key_t,size_t,key_hash,key_equal> map_t;

inline const map_t* cached_sizes = new map_t({
{  std::make_tuple("0",	0,	0),	1599 },
{  std::make_tuple("0",	0,	1),	1752 },
{  std::make_tuple("0",	0,	2),	877 },
{  std::make_tuple("0",	0,	3),	452 },
{  std::make_tuple("0",	1,	0),	10348 },
{  std::make_tuple("0",	1,	1),	3672 },
{  std::make_tuple("0",	1,	2),	2641 },
{  std::make_tuple("0",	1,	3),	1823 },
{  std::make_tuple("0",	2,	0),	283 },
{  std::make_tuple("0",	2,	1),	1146 },
{  std::make_tuple("0",	2,	2),	2588 },
{  std::make_tuple("0",	2,	3),	1564 },
{  std::make_tuple("1",	0,	0),	2755 },
{  std::make_tuple("1",	0,	1),	1111 },
{  std::make_tuple("1",	0,	2),	1189 },
{  std::make_tuple("1",	0,	3),	5040 },
{  std::make_tuple("1",	1,	0),	2273 },
{  std::make_tuple("1",	1,	1),	2700 },
{  std::make_tuple("1",	1,	2),	374 },
{  std::make_tuple("1",	1,	3),	9343 },
{  std::make_tuple("1",	2,	0),	6036 },
{  std::make_tuple("1",	2,	1),	4392 },
{  std::make_tuple("1",	2,	2),	6192 },
{  std::make_tuple("1",	2,	3),	7720 },
{  std::make_tuple("2",	0,	0),	1795 },
{  std::make_tuple("2",	0,	1),	1428 },
{  std::make_tuple("2",	0,	2),	4644 },
{  std::make_tuple("2",	0,	3),	552 },
{  std::make_tuple("2",	1,	0),	2825 },
{  std::make_tuple("2",	1,	1),	4862 },
{  std::make_tuple("2",	1,	2),	2105 },
{  std::make_tuple("2",	1,	3),	1938 },
{  std::make_tuple("2",	2,	0),	4606 },
{  std::make_tuple("2",	2,	1),	25475 },
{  std::make_tuple("2",	2,	2),	678 },
{  std::make_tuple("2",	2,	3),	5032 },
{  std::make_tuple("3",	0,	0),	3980 },
{  std::make_tuple("3",	0,	1),	1717 },
{  std::make_tuple("3",	0,	2),	4240 },
{  std::make_tuple("3",	0,	3),	3669 },
{  std::make_tuple("3",	1,	0),	6060 },
{  std::make_tuple("3",	1,	1),	2947 },
{  std::make_tuple("3",	1,	2),	1060 },
{  std::make_tuple("3",	1,	3),	1334 },
{  std::make_tuple("3",	2,	0),	2579 },
{  std::make_tuple("3",	2,	1),	5122 },
{  std::make_tuple("3",	2,	2),	7041 },
{  std::make_tuple("3",	2,	3),	1130 },
{  std::make_tuple("4",	0,	0),	36576 },
{  std::make_tuple("4",	0,	1),	29250 },
{  std::make_tuple("4",	0,	2),	9427 },
{  std::make_tuple("4",	0,	3),	84212 },
{  std::make_tuple("4",	1,	0),	4696 },
{  std::make_tuple("4",	1,	1),	5507 },
{  std::make_tuple("4",	1,	2),	11130 },
{  std::make_tuple("4",	1,	3),	25415 },
{  std::make_tuple("4",	2,	0),	1075 },
{  std::make_tuple("4",	2,	1),	2683 },
{  std::make_tuple("4",	2,	2),	2187 },
{  std::make_tuple("4",	2,	3),	32626 },
{  std::make_tuple("5",	0,	0),	1480 },
{  std::make_tuple("5",	0,	1),	1029 },
{  std::make_tuple("5",	0,	2),	609 },
{  std::make_tuple("5",	0,	3),	1924 },
{  std::make_tuple("5",	1,	0),	5901 },
{  std::make_tuple("5",	1,	1),	2192 },
{  std::make_tuple("5",	1,	2),	5103 },
{  std::make_tuple("5",	1,	3),	1102 },
{  std::make_tuple("5",	2,	0),	835 },
{  std::make_tuple("5",	2,	1),	2011 },
{  std::make_tuple("5",	2,	2),	5133 },
{  std::make_tuple("5",	2,	3),	1393 },
{  std::make_tuple("6",	0,	0),	8781 },
{  std::make_tuple("6",	0,	1),	1074 },
{  std::make_tuple("6",	0,	2),	5235 },
{  std::make_tuple("6",	0,	3),	1146 },
{  std::make_tuple("6",	1,	0),	2092 },
{  std::make_tuple("6",	1,	1),	4604 },
{  std::make_tuple("6",	1,	2),	2857 },
{  std::make_tuple("6",	1,	3),	1629 },
{  std::make_tuple("6",	2,	0),	3242 },
{  std::make_tuple("6",	2,	1),	8231 },
{  std::make_tuple("6",	2,	2),	1541 },
{  std::make_tuple("6",	2,	3),	688 },
{  std::make_tuple("7",	0,	0),	1451 },
{  std::make_tuple("7",	0,	1),	2364 },
{  std::make_tuple("7",	0,	2),	527 },
{  std::make_tuple("7",	0,	3),	2179 },
{  std::make_tuple("7",	1,	0),	1564 },
{  std::make_tuple("7",	1,	1),	1284 },
{  std::make_tuple("7",	1,	2),	794 },
{  std::make_tuple("7",	1,	3),	2137 },
{  std::make_tuple("7",	2,	0),	1855 },
{  std::make_tuple("7",	2,	1),	1318 },
{  std::make_tuple("7",	2,	2),	642 },
{  std::make_tuple("7",	2,	3),	3194 },
{  std::make_tuple("8",	0,	0),	1700 },
{  std::make_tuple("8",	0,	1),	1122 },
{  std::make_tuple("8",	0,	2),	1202 },
{  std::make_tuple("8",	0,	3),	3559 },
{  std::make_tuple("8",	1,	0),	425 },
{  std::make_tuple("8",	1,	1),	529 },
{  std::make_tuple("8",	1,	2),	2036 },
{  std::make_tuple("8",	1,	3),	3181 },
{  std::make_tuple("8",	2,	0),	690 },
{  std::make_tuple("8",	2,	1),	1578 },
{  std::make_tuple("8",	2,	2),	4318 },
{  std::make_tuple("8",	2,	3),	1413 },
{  std::make_tuple("9",	0,	0),	3040 },
{  std::make_tuple("9",	0,	1),	724 },
{  std::make_tuple("9",	0,	2),	673 },
{  std::make_tuple("9",	0,	3),	2379 },
{  std::make_tuple("9",	1,	0),	550 },
{  std::make_tuple("9",	1,	1),	3915 },
{  std::make_tuple("9",	1,	2),	527 },
{  std::make_tuple("9",	1,	3),	984 },
{  std::make_tuple("9",	2,	0),	3541 },
{  std::make_tuple("9",	2,	1),	4676 },
{  std::make_tuple("9",	2,	2),	1574 },
{  std::make_tuple("9",	2,	3),	3344 },
{  std::make_tuple("Fleet",	0,	0),	9195 },
{  std::make_tuple("Fleet",	0,	1),	3479 },
{  std::make_tuple("Fleet",	0,	2),	1701 },
{  std::make_tuple("Fleet",	0,	3),	8006 },
{  std::make_tuple("Fleet",	1,	0),	4142 },
{  std::make_tuple("Fleet",	1,	1),	6149 },
{  std::make_tuple("Fleet",	1,	2),	4902 },
{  std::make_tuple("Fleet",	1,	3),	6378 },
{  std::make_tuple("Fleet",	2,	0),	4871 },
{  std::make_tuple("Fleet",	2,	1),	4476 },
{  std::make_tuple("Fleet",	2,	2),	7886 },
{  std::make_tuple("Fleet",	2,	3),	31950 },
});

// Rough P99 CDF based on Samira's paper
inline const std::map<size_t, double>* resp2reqratiocdf = new std::map<size_t, double>({
  {  0, 0.00001 },
  {  2, 0.001 },
  {  5, 0.1 },
  { 10, 0.2 },
  { 15, 0.316227766 },
  { 20, 0.7 },
  { 25, 1 },
  { 30, 2 },
  { 35, 3 },
  { 40, 4 },
  { 45, 4 },
  { 50, 5 },
  { 55, 6.5 },
  { 60, 8 },
  { 65, 10 },
  { 70, 20 },
  { 75, 31.5 },
  { 80, 40 },
  { 85, 50 },
  { 90, 100 },
  { 95, 1000 },
  {100, 10000 },
});



inline void SimpleResponseMessage_Set(absl::string_view program,
                                const int msg_idx,
                                const int var_idx,
                                fleetbench::rpc::ResponseMessage* message,
                                std::string* s) {

  auto random_number = rand() % (100 + 1);

  double mult;
  auto itr = resp2reqratiocdf->find(random_number);
  if (itr != resp2reqratiocdf->end()) {
    mult = itr->second;
  } else {
    auto up = resp2reqratiocdf->lower_bound(random_number);
    // ^ guaranteed to be key if matched or upper so this is safe since we have 0/100 in map
    auto low = std::prev(up);
    auto diff = up->second - low->second;
    auto steps = up->first - low->first;
    double slope = diff / steps;
    mult = slope * (random_number - low->first) + low->second;
  }

#define MAX_OFFSET 128
  size_t final_payload_sz = mult * cached_sizes->at(std::make_tuple(program, msg_idx, var_idx));
  // max size is 4MB so bound to that
  final_payload_sz = (final_payload_sz <= (4 << 20)) ? final_payload_sz : ((4 << 20) - MAX_OFFSET);
  auto random_start = rand() % MAX_OFFSET;

  message->mutable_srm()->set_payload(s->substr(random_start, final_payload_sz));

#ifdef MEASUREMENTS
  auto t0 = std::chrono::steady_clock::now();
#endif
  // call so this can be cached for downstream message operations
  size_t sersz = message->ByteSizeLong();
#ifdef MEASUREMENTS
  auto t1 = std::chrono::steady_clock::now();
  int cachedsz = message->GetCachedSize();
  auto t2 = std::chrono::steady_clock::now();
  int cachedsz1 = message->GetCachedSize();
  auto t3 = std::chrono::steady_clock::now();
  auto uncached_t = std::chrono::duration_cast<std::chrono::nanoseconds> (t1 - t0).count();
  auto cached0_t = std::chrono::duration_cast<std::chrono::nanoseconds> (t2 - t1).count();
  auto cached1_t = std::chrono::duration_cast<std::chrono::nanoseconds> (t3 - t2).count();

  LOG(INFO) << "RespProg, MsgIdx, VarIdx, SerSz, UncT, C0T, C1T: " <<
    program << ", " <<
    msg_idx << ", " <<
    var_idx << ", " <<
    sersz << ", " <<
    uncached_t << ", " <<
    cached0_t << ", " <<
    cached1_t;
#endif
}

}  // namespace fleetbench::rpc

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_COMBO_H_
