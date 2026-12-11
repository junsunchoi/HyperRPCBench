#include "fleetbench/rpc/protos/strings/P0requestMessage2.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P0_REQUEST_ACCESS_MESSAGE2_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P0_REQUEST_ACCESS_MESSAGE2_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P0_request_Message2_Set_1(fleetbench_rpc_P0_request_Message2* message, std::string* s) {
  fleetbench_rpc_P0_request_Message2::M1* v0_0 = message->mutable_f_2();
  (void)v0_0;  // Suppresses clang-tidy.
  fleetbench_rpc_P0_request_Message2::M1* v0_1 = message->mutable_f_2();
  v0_1->set_f_0(0x21);
  fleetbench_rpc_P0_request_Message2::M2* v1 = message->mutable_f_3();
  v1->set_f_0(p0requestM2S1.substr(0, 7));
  message->set_f_0(0.614644);
}
inline void fleetbench_rpc_P0_request_Message2_Set_2(fleetbench_rpc_P0_request_Message2* message, std::string* s) {
  fleetbench_rpc_P0_request_Message2::M1* v0_0 = message->mutable_f_2();
  v0_0->set_f_0(0x4d);
  fleetbench_rpc_P0_request_Message2::M1* v0_1 = message->mutable_f_2();
  v0_1->set_f_0(0x5e);
  fleetbench_rpc_P0_request_Message2::M2* v1 = message->mutable_f_3();
  v1->set_f_0(p0requestM2S2.substr(0, 6));
  message->set_f_0(0.691690);
}
inline void fleetbench_rpc_P0_request_Message2_Set_3(fleetbench_rpc_P0_request_Message2* message, std::string* s) {
  message->set_f_0(0.905649);
  fleetbench_rpc_P0_request_Message2::M2* v0 = message->mutable_f_3();
  (void)v0;  // Suppresses clang-tidy.
  fleetbench_rpc_P0_request_Message2::M1* v1_0 = message->mutable_f_2();
  v1_0->set_f_0(0x3963);
  fleetbench_rpc_P0_request_Message2::M1* v1_1 = message->mutable_f_2();
  v1_1->set_f_0(0x2b);
}
inline void fleetbench_rpc_P0_request_Message2_Set_4(fleetbench_rpc_P0_request_Message2* message, std::string* s) {
  fleetbench_rpc_P0_request_Message2::M2* v0 = message->mutable_f_3();
  (void)v0;  // Suppresses clang-tidy.
  fleetbench_rpc_P0_request_Message2::M1* v1_0 = message->mutable_f_2();
  v1_0->set_f_0(0x3ccc);
  fleetbench_rpc_P0_request_Message2::M1* v1_1 = message->mutable_f_2();
  v1_1->set_f_0(0x38);
  message->set_f_0(0.171460);
}
inline void fleetbench_rpc_P0_request_Message2_Set(const int i, fleetbench_rpc_P0_request_Message2* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P0_request_Message2_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P0_request_Message2_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P0_request_Message2_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P0_request_Message2_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P0::request::fleetbench_rpc_P0_request_Message2

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P0_REQUEST_ACCESS_MESSAGE2_H_
