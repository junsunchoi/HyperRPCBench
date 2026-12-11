#include "fleetbench/rpc/protos/strings/P4requestMessage1.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_REQUEST_ACCESS_MESSAGE1_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_REQUEST_ACCESS_MESSAGE1_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P4_request_Message1_Set_1(fleetbench_rpc_P4_request_Message1* message, std::string* s) {
  message->set_f_0(p4requestM1S1.substr(0, 34));
  fleetbench_rpc_P4_request_Message1::M1* v0 = message->mutable_f_10();
  fleetbench_rpc_P4_request_Message1::M1::M2* v1_0 = v0->mutable_f_8();
  v1_0->set_f_3(p4requestM1S1.substr(34, 50));
  v1_0->set_f_6(p4requestM1S1.substr(50, 67));
  v1_0->set_f_2(0x3f);
  v1_0->set_f_5(0x5f);
  fleetbench_rpc_P4_request_Message1::M1::M2* v1_1 = v0->mutable_f_8();
  v1_1->set_f_1(0x19396d1bdb342);
  v1_1->set_f_4(p4requestM1S1.substr(67, 82));
  v1_1->set_f_3(p4requestM1S1.substr(82, 91));
}
inline void fleetbench_rpc_P4_request_Message1_Set_2(fleetbench_rpc_P4_request_Message1* message, std::string* s) {
  message->set_f_0(p4requestM1S2.substr(0, 19));
  fleetbench_rpc_P4_request_Message1::M1* v0 = message->mutable_f_10();
  fleetbench_rpc_P4_request_Message1::M1::M2* v1_0 = v0->mutable_f_8();
  v1_0->set_f_2(0x6d);
  v1_0->set_f_5(0x1a);
  v1_0->set_f_6(p4requestM1S2.substr(19, 37));
  v1_0->set_f_0(p4requestM1S2.substr(37, 46));
  fleetbench_rpc_P4_request_Message1::M1::M2* v1_1 = v0->mutable_f_8();
  v1_1->set_f_0(p4requestM1S2.substr(46, 74));
  v1_1->set_f_6(p4requestM1S2.substr(74, 91));
  v1_1->set_f_1(0xc6f7172fb8c83b);
  v1_1->set_f_4(p4requestM1S2.substr(91, 118));
  v1_1->set_f_2(0x34);
}
inline void fleetbench_rpc_P4_request_Message1_Set_3(fleetbench_rpc_P4_request_Message1* message, std::string* s) {
  message->set_f_0(p4requestM1S3.substr(0, 70));
  fleetbench_rpc_P4_request_Message1::M1* v0 = message->mutable_f_10();
  (void)v0;  // Suppresses clang-tidy.
}
inline void fleetbench_rpc_P4_request_Message1_Set_4(fleetbench_rpc_P4_request_Message1* message, std::string* s) {
  fleetbench_rpc_P4_request_Message1::M1* v0 = message->mutable_f_10();
  fleetbench_rpc_P4_request_Message1::M1::M2* v1_0 = v0->mutable_f_8();
  v1_0->set_f_4(p4requestM1S4.substr(0, 31));
  v1_0->set_f_5(0x6b);
  v1_0->set_f_1(0x8f5d0da53ad809);
  v1_0->set_f_0(p4requestM1S4.substr(31, 53));
  v1_0->set_f_2(0x64);
  v1_0->set_f_3(p4requestM1S4.substr(53, 56));
  v1_0->set_f_6(p4requestM1S4.substr(56, 91));
  fleetbench_rpc_P4_request_Message1::M1::M2* v1_1 = v0->mutable_f_8();
  v1_1->set_f_3(p4requestM1S4.substr(91, 104));
  v1_1->set_f_1(0x355c3590b864);
  v1_1->set_f_4(p4requestM1S4.substr(104, 138));
  v1_1->set_f_6(p4requestM1S4.substr(138, 156));
  v1_1->set_f_2(0xf);
}
inline void fleetbench_rpc_P4_request_Message1_Set(const int i, fleetbench_rpc_P4_request_Message1* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P4_request_Message1_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P4_request_Message1_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P4_request_Message1_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P4_request_Message1_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P4::request::fleetbench_rpc_P4_request_Message1

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_REQUEST_ACCESS_MESSAGE1_H_
