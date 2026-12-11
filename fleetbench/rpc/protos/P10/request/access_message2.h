#include "fleetbench/rpc/protos/strings/P10requestMessage2.h"
// Copyright 2023 The Fleetbench Authors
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P10_REQUEST_ACCESS_MESSAGE2_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P10_REQUEST_ACCESS_MESSAGE2_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P10_request_Message2_Set_1(fleetbench_rpc_P10_request_Message2* message, std::string* s) {
  fleetbench_rpc_P10_request_Message2::M2* v0_0 = message->mutable_f_6();
  v0_0->set_f_0(0x4a);
  message->set_f_1(0xeb707);
  message->set_f_0(0x61d4228a0);
  message->set_f_2(0x1305d5);
}
inline void fleetbench_rpc_P10_request_Message2_Set_2(fleetbench_rpc_P10_request_Message2* message, std::string* s) {
  fleetbench_rpc_P10_request_Message2::M1* v0_0 = message->mutable_f_5();
  v0_0->set_f_0(p10requestM2S2.substr(0, 28));
  message->set_f_0(0xef746f82b723ee);
  message->set_f_1(0x4a2e80);
  fleetbench_rpc_P10_request_Message2::M2* v1_0 = message->mutable_f_6();
  v1_0->set_f_0(0x5d);
}
inline void fleetbench_rpc_P10_request_Message2_Set_3(fleetbench_rpc_P10_request_Message2* message, std::string* s) {
  (void)message;  // Suppresses clang-tidy.
}
inline void fleetbench_rpc_P10_request_Message2_Set_4(fleetbench_rpc_P10_request_Message2* message, std::string* s) {
  fleetbench_rpc_P10_request_Message2::M1* v0_0 = message->mutable_f_5();
  (void)v0_0;  // Suppresses clang-tidy.
  fleetbench_rpc_P10_request_Message2::M1* v0_1 = message->mutable_f_5();
  (void)v0_1;  // Suppresses clang-tidy.
  message->set_f_1(0x3b);
}
inline void fleetbench_rpc_P10_request_Message2_Set(const int i, fleetbench_rpc_P10_request_Message2* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P10_request_Message2_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P10_request_Message2_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P10_request_Message2_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P10_request_Message2_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P10::request::fleetbench_rpc_P10_request_Message2

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P10_REQUEST_ACCESS_MESSAGE2_H_
