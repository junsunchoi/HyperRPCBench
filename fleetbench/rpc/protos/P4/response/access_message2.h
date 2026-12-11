#include "fleetbench/rpc/protos/strings/P4responseMessage2.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_RESPONSE_ACCESS_MESSAGE2_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_RESPONSE_ACCESS_MESSAGE2_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/ResponseMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P4_response_Message2_Set_1(fleetbench_rpc_P4_response_Message2* message, std::string* s) {
  message->set_f_1(0.052652);
  message->add_f_0(fleetbench_rpc_P4_response_Message2::E1_CONST_5);
}
inline void fleetbench_rpc_P4_response_Message2_Set_2(fleetbench_rpc_P4_response_Message2* message, std::string* s) {
  message->add_f_0(fleetbench_rpc_P4_response_Message2::E1_CONST_3);
  message->set_f_1(0.402276);
}
inline void fleetbench_rpc_P4_response_Message2_Set_3(fleetbench_rpc_P4_response_Message2* message, std::string* s) {
  (void)message;  // Suppresses clang-tidy.
}
inline void fleetbench_rpc_P4_response_Message2_Set_4(fleetbench_rpc_P4_response_Message2* message, std::string* s) {
  message->set_f_1(0.812037);
  message->add_f_0(fleetbench_rpc_P4_response_Message2::E1_CONST_1);
}
inline void fleetbench_rpc_P4_response_Message2_Set(const int i, fleetbench_rpc_P4_response_Message2* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P4_response_Message2_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P4_response_Message2_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P4_response_Message2_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P4_response_Message2_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P4::response::fleetbench_rpc_P4_response_Message2

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_RESPONSE_ACCESS_MESSAGE2_H_
