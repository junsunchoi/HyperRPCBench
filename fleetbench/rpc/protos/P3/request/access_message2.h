#include "fleetbench/rpc/protos/strings/P3requestMessage2.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P3_REQUEST_ACCESS_MESSAGE2_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P3_REQUEST_ACCESS_MESSAGE2_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P3_request_Message2_Set_1(fleetbench_rpc_P3_request_Message2* message, std::string* s) {
  fleetbench_rpc_P3_request_Message2::M2* v0_0 = message->mutable_f_4();
  fleetbench_rpc_P3_request_Message2::M2::M7* v1 = v0_0->mutable_f_5();
  fleetbench_rpc_P3_request_Message2::M2::M7::M9* v2 = v1->mutable_f_3();
  fleetbench_rpc_P3_request_Message2::M2::M7::M9::M17* v3_0 = v2->mutable_f_4();
  v3_0->set_f_0(0x2c4f2232df9);
  fleetbench_rpc_P3_request_Message2::M2::M7::M9::M17* v3_1 = v2->mutable_f_4();
  (void)v3_1;  // Suppresses clang-tidy.
}
inline void fleetbench_rpc_P3_request_Message2_Set_2(fleetbench_rpc_P3_request_Message2* message, std::string* s) {
  message->set_f_1(p3requestM2S2.substr(0, 7));
  fleetbench_rpc_P3_request_Message2::M1* v0 = message->mutable_f_3();
  (void)v0;  // Suppresses clang-tidy.
}
inline void fleetbench_rpc_P3_request_Message2_Set_3(fleetbench_rpc_P3_request_Message2* message, std::string* s) {
  (void)message;  // Suppresses clang-tidy.
}
inline void fleetbench_rpc_P3_request_Message2_Set_4(fleetbench_rpc_P3_request_Message2* message, std::string* s) {
  message->set_f_1(p3requestM2S4.substr(0, 16));
  message->set_f_0(0xfccda5510e66);
}
inline void fleetbench_rpc_P3_request_Message2_Set(const int i, fleetbench_rpc_P3_request_Message2* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P3_request_Message2_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P3_request_Message2_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P3_request_Message2_Set_3(message, s);
      break;
    case 3:
      // working
      //fleetbench_rpc_P3_request_Message2_Set_3(message, s);
      fleetbench_rpc_P3_request_Message2_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P3::request::fleetbench_rpc_P3_request_Message2

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P3_REQUEST_ACCESS_MESSAGE2_H_
