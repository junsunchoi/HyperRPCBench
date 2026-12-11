#include "fleetbench/rpc/protos/strings/P5responseMessage0.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P5_RESPONSE_ACCESS_MESSAGE0_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P5_RESPONSE_ACCESS_MESSAGE0_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/ResponseMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P5_response_Message0_Set_1(fleetbench_rpc_P5_response_Message0* message, std::string* s) {
  message->set_f_2(0x1e);
  message->set_f_0(0xcf);
}
inline void fleetbench_rpc_P5_response_Message0_Set_2(fleetbench_rpc_P5_response_Message0* message, std::string* s) {
  message->set_f_1(p5responseM0S2.substr(0, 15985));
  message->set_f_2(0xcf6cbbd2);
  fleetbench_rpc_P5_response_Message0::M3* v0 = message->mutable_f_7();
  v0->set_f_10(fleetbench_rpc_P5_response_Message0::M3::E3_CONST_1);
  v0->set_f_0(p5responseM0S2.substr(15985, 16000));
  v0->set_f_5(0x28f2736d);
  v0->set_f_6(0x13ae7d2d);
  v0->add_f_13(s->substr(0, 2810));
  v0->set_f_11(0x4a48e870);
  v0->set_f_9(p5responseM0S2.substr(16000, 16048));
  fleetbench_rpc_P5_response_Message0::M2* v1 = message->mutable_f_5();
  fleetbench_rpc_P5_response_Message0::M2::M4* v2 = v1->mutable_f_3();
  fleetbench_rpc_P5_response_Message0::M2::M4::M15* v3 = v2->mutable_f_4();
  (void)v3;  // Suppresses clang-tidy.
  fleetbench_rpc_P5_response_Message0::M2::M4::M13* v4 = v2->mutable_f_3();
  fleetbench_rpc_P5_response_Message0::M2::M4::M13::M16* v5_0 = v4->mutable_f_3();
  (void)v5_0;  // Suppresses clang-tidy.
  v2->set_f_0(0x2d8df0eeb78);
  fleetbench_rpc_P5_response_Message0::M1* v6 = message->mutable_f_4();
  fleetbench_rpc_P5_response_Message0::M1::M6* v7 = v6->mutable_f_3();
  v7->set_f_3(p5responseM0S2.substr(16048, 16086));
  v7->set_f_2(0x3652b4ed0fb1d1);
  v7->add_f_9(s->substr(0, 25));
  v7->set_f_1(0x228f);
  v7->set_f_12(p5responseM0S2.substr(16086, 16089));
  v7->set_f_5(0xd86864f);
  v7->set_f_4(0x644a860d);
  v7->add_f_13(s->substr(0, 400));
  fleetbench_rpc_P5_response_Message0::M1::M6::M10* v8 = v7->mutable_f_22();
  fleetbench_rpc_P5_response_Message0::M1::M6::M10::M17* v9_0 = v8->mutable_f_3();
  v9_0->set_f_4(0x4f);
  fleetbench_rpc_P5_response_Message0::M1::M6::M10::M17::M18* v10 = v9_0->mutable_f_7();
  fleetbench_rpc_P5_response_Message0::M1::M6::M10::M17::M18::M19* v11 = v10->mutable_f_8();
  fleetbench_rpc_P5_response_Message0::M1::M6::M10::M17::M18::M19::M20* v12_0 = v11->mutable_f_4();
  fleetbench_rpc_P5_response_Message0::M1::M6::M10::M17::M18::M19::M20::M22* v13 = v12_0->mutable_f_5();
  v13->set_f_1(0x1d4c848c);
  v13->set_f_0(fleetbench_rpc_P5_response_Message0::M1::M6::M10::M17::M18::M19::M20::M22::E7_CONST_3);
  fleetbench_rpc_P5_response_Message0::M1::M6::M10::M17::M18::M19::M20::M21* v14 = v12_0->mutable_f_3();
  (void)v14;  // Suppresses clang-tidy.
  v11->set_f_0(0x395b8e52);
  v9_0->add_f_0(s->substr(0, 25408));
}
inline void fleetbench_rpc_P5_response_Message0_Set_3(fleetbench_rpc_P5_response_Message0* message, std::string* s) {
  message->set_f_0(0x73);
  message->set_f_1(p5responseM0S3.substr(0, 18));
  message->set_f_2(0x61);
}
inline void fleetbench_rpc_P5_response_Message0_Set_4(fleetbench_rpc_P5_response_Message0* message, std::string* s) {
  message->set_f_1(p5responseM0S4.substr(0, 18));
}
inline void fleetbench_rpc_P5_response_Message0_Set(const int i, fleetbench_rpc_P5_response_Message0* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P5_response_Message0_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P5_response_Message0_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P5_response_Message0_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P5_response_Message0_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P5::response::fleetbench_rpc_P5_response_Message0

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P5_RESPONSE_ACCESS_MESSAGE0_H_
