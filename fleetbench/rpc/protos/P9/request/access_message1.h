#include "fleetbench/rpc/protos/strings/P9requestMessage1.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P9_REQUEST_ACCESS_MESSAGE1_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P9_REQUEST_ACCESS_MESSAGE1_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P9_request_Message1_Set_1(fleetbench_rpc_P9_request_Message1* message, std::string* s) {
  fleetbench_rpc_P9_request_Message1::M1* v0 = message->mutable_f_6();
  v0->set_f_3(0x7596b2e1);
  v0->set_f_2(0x341e0d90);
  v0->set_f_0(0x11f2d0);
}
inline void fleetbench_rpc_P9_request_Message1_Set_2(fleetbench_rpc_P9_request_Message1* message, std::string* s) {
  message->set_f_0(0x4e30dfdbc84755);
}
inline void fleetbench_rpc_P9_request_Message1_Set_3(fleetbench_rpc_P9_request_Message1* message, std::string* s) {
  (void)message;  // Suppresses clang-tidy.
}
inline void fleetbench_rpc_P9_request_Message1_Set_4(fleetbench_rpc_P9_request_Message1* message, std::string* s) {
  message->set_f_0(0xfeb567218b4442);
}
inline void fleetbench_rpc_P9_request_Message1_Set(const int i, fleetbench_rpc_P9_request_Message1* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P9_request_Message1_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P9_request_Message1_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P9_request_Message1_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P9_request_Message1_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P9::request::fleetbench_rpc_P9_request_Message1

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P9_REQUEST_ACCESS_MESSAGE1_H_
