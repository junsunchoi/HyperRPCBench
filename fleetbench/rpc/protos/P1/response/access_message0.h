#include "fleetbench/rpc/protos/strings/P1responseMessage0.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P1_RESPONSE_ACCESS_MESSAGE0_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P1_RESPONSE_ACCESS_MESSAGE0_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/ResponseMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P1_response_Message0_Set_1(fleetbench_rpc_P1_response_Message0* message, std::string* s) {
  message->set_f_0(p1responseM0S1.substr(0, 5));
}
inline void fleetbench_rpc_P1_response_Message0_Set_2(fleetbench_rpc_P1_response_Message0* message, std::string* s) {
  fleetbench_rpc_P1_response_Message0::M1* v0_0 = message->mutable_f_5();
  fleetbench_rpc_P1_response_Message0::M1::M3* v1 = v0_0->mutable_f_3();
  v1->set_f_1(true);
  v1->set_f_4(true);
  v1->set_f_3(0x1a);
  fleetbench_rpc_P1_response_Message0::M1::M3::M4* v2_0 = v1->mutable_f_11();
  fleetbench_rpc_P1_response_Message0::M1::M3::M4::M6* v3_0 = v2_0->mutable_f_3();
  v3_0->set_f_0(0x6dda4970);
  v1->set_f_2(false);
  message->set_f_1(0x50);
  message->set_f_0(p1responseM0S2.substr(0, 17));
}
inline void fleetbench_rpc_P1_response_Message0_Set_3(fleetbench_rpc_P1_response_Message0* message, std::string* s) {
  message->set_f_1(0x6a);
}
inline void fleetbench_rpc_P1_response_Message0_Set_4(fleetbench_rpc_P1_response_Message0* message, std::string* s) {
  message->set_f_0(p1responseM0S4.substr(0, 340));
  message->set_f_1(0xb);
}
inline void fleetbench_rpc_P1_response_Message0_Set(const int i, fleetbench_rpc_P1_response_Message0* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P1_response_Message0_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P1_response_Message0_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P1_response_Message0_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P1_response_Message0_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P1::response::fleetbench_rpc_P1_response_Message0

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P1_RESPONSE_ACCESS_MESSAGE0_H_
