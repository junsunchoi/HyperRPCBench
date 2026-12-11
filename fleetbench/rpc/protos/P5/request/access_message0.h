#include "fleetbench/rpc/protos/strings/P5requestMessage0.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P5_REQUEST_ACCESS_MESSAGE0_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P5_REQUEST_ACCESS_MESSAGE0_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P5_request_Message0_Set_1(fleetbench_rpc_P5_request_Message0* message, std::string* s) {
  (void)message;  // Suppresses clang-tidy.
}
inline void fleetbench_rpc_P5_request_Message0_Set_2(fleetbench_rpc_P5_request_Message0* message, std::string* s) {
  fleetbench_rpc_P5_request_Message0::M1* v0 = message->mutable_f_3();
  (void)v0;  // Suppresses clang-tidy.
  fleetbench_rpc_P5_request_Message0::M2* v1 = message->mutable_f_4();
  fleetbench_rpc_P5_request_Message0::M2::M3* v2 = v1->mutable_f_2();
  v2->set_f_0(fleetbench_rpc_P5_request_Message0::M2::M3::E1_CONST_2);
  v1->set_f_0(false);
}
inline void fleetbench_rpc_P5_request_Message0_Set_3(fleetbench_rpc_P5_request_Message0* message, std::string* s) {
  message->set_f_1(false);
  fleetbench_rpc_P5_request_Message0::M1* v0 = message->mutable_f_3();
  v0->set_f_0(p5requestM0S3.substr(0, 17));
}
inline void fleetbench_rpc_P5_request_Message0_Set_4(fleetbench_rpc_P5_request_Message0* message, std::string* s) {
  fleetbench_rpc_P5_request_Message0::M2* v0 = message->mutable_f_4();
  v0->set_f_0(true);
  message->set_f_1(false);
}
inline void fleetbench_rpc_P5_request_Message0_Set(const int i, fleetbench_rpc_P5_request_Message0* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P5_request_Message0_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P5_request_Message0_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P5_request_Message0_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P5_request_Message0_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P5::request::fleetbench_rpc_P5_request_Message0

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P5_REQUEST_ACCESS_MESSAGE0_H_
