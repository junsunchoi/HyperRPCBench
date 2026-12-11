#include "fleetbench/rpc/protos/strings/P2responseMessage0.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P2_RESPONSE_ACCESS_MESSAGE0_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P2_RESPONSE_ACCESS_MESSAGE0_H_

#include <cstddef>
#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/ResponseMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P2_response_Message0_Set_1(fleetbench_rpc_P2_response_Message0* message, std::string* s) {
  message->set_f_1(p2responseM0S1.substr(0, 4));
  fleetbench_rpc_P2_response_Message0::M3* v0_0 = message->mutable_f_7();
  v0_0->set_f_0(p2responseM0S1.substr(4, 7));
  fleetbench_rpc_P2_response_Message0::M3::M9* v1 = v0_0->mutable_f_11();
  v1->set_f_0(p2responseM0S1.substr(7, 66));
  fleetbench_rpc_P2_response_Message0::M3::M8* v2 = v0_0->mutable_f_9();
  (void)v2;  // Suppresses clang-tidy.
  v0_0->set_f_2(0x30);
  v0_0->set_f_1(true);
  message->set_f_0(0x1b);
}
inline void fleetbench_rpc_P2_response_Message0_Set_2(fleetbench_rpc_P2_response_Message0* message, std::string* s) {
  fleetbench_rpc_P2_response_Message0::M4* v0 = message->mutable_f_8();
  fleetbench_rpc_P2_response_Message0::M4::M13* v1 = v0->mutable_f_41();
  fleetbench_rpc_P2_response_Message0::M4::M13::M18* v2 = v1->mutable_f_5();
  v2->set_f_0(p2responseM0S2.substr(0, 7));
  v0->add_f_10(s->substr(0, 66));
  v0->set_f_13(fleetbench_rpc_P2_response_Message0::M4::E5_CONST_1);
  v0->set_f_23(p2responseM0S2.substr(7, 448));
  v0->set_f_1(p2responseM0S2.substr(448, 554));
  v0->set_f_6(fleetbench_rpc_P2_response_Message0::M4::E3_CONST_5);
  v0->set_f_5(0xb16);
  v0->set_f_12(p2responseM0S2.substr(554, 574));
  v0->set_f_14(0xc2ce1be091);
  v0->set_f_9(p2responseM0S2.substr(574, 688));
  v0->set_f_18(0x17);
  v0->set_f_20(0x35a0bb1ab);
  v0->set_f_4(0x1e);
  v0->set_f_15(fleetbench_rpc_P2_response_Message0::M4::E6_CONST_4);
  v0->set_f_17(0x72);
  v0->set_f_11(fleetbench_rpc_P2_response_Message0::M4::E4_CONST_2);
  v0->set_f_8(p2responseM0S2.substr(688, 693));
  v0->set_f_22(0.869593);
  message->set_f_0(0x56);
  fleetbench_rpc_P2_response_Message0::M1* v3 = message->mutable_f_4();
  v3->set_f_0(fleetbench_rpc_P2_response_Message0::M1::E1_CONST_4);
  v3->set_f_1(0x21);
  fleetbench_rpc_P2_response_Message0::M1::M10* v4 = v3->mutable_f_6();
  fleetbench_rpc_P2_response_Message0::M1::M10::M19* v5 = v4->mutable_f_5();
  v5->set_f_22(0x6f);
  v5->set_f_16(p2responseM0S2.substr(693, 786));
  v5->set_f_23(fleetbench_rpc_P2_response_Message0::M1::M10::M19::E11_CONST_5);
  v5->set_f_2(p2responseM0S2.substr(786, 861));
  v5->set_f_7(p2responseM0S2.substr(861, 869));
  v5->set_f_11(true);
  v5->set_f_15(0x1c);
  v5->set_f_3(0x3d);
  v5->set_f_19(0.270508);
  v5->set_f_10(0x79);
  v5->set_f_17(false);
  v5->set_f_6(0x2a706a098);
  v5->set_f_9(0x75);
  v5->set_f_13(true);
  v5->set_f_8(p2responseM0S2.substr(869, 908));
  v5->set_f_1(0x5d050c30d4a5);
  v5->set_f_20(fleetbench_rpc_P2_response_Message0::M1::M10::M19::E10_CONST_4);
  v5->set_f_5(0x22);
  fleetbench_rpc_P2_response_Message0::M3* v6_0 = message->mutable_f_7();
  fleetbench_rpc_P2_response_Message0::M3::M8* v7 = v6_0->mutable_f_9();
  fleetbench_rpc_P2_response_Message0::M3::M8::M17* v8 = v7->mutable_f_4();
  v8->set_f_0(0xc);
  v7->set_f_0(false);
  fleetbench_rpc_P2_response_Message0::M3::M9* v9 = v6_0->mutable_f_11();
  (void)v9;  // Suppresses clang-tidy.
  v6_0->set_f_3(fleetbench_rpc_P2_response_Message0::M3::E2_CONST_2);
  v6_0->set_f_2(0x1c);
  fleetbench_rpc_P2_response_Message0::M3::M11* v10 = v6_0->mutable_f_12();
  v10->add_f_2(s->substr(0, 32));
  v10->set_f_1(p2responseM0S2.substr(908, 1295));
  v6_0->set_f_0(p2responseM0S2.substr(1295, 1306));
  fleetbench_rpc_P2_response_Message0::M3* v6_1 = message->mutable_f_7();
  v6_1->set_f_3(fleetbench_rpc_P2_response_Message0::M3::E2_CONST_4);
  v6_1->set_f_2(0x1e);
  fleetbench_rpc_P2_response_Message0::M3::M8* v11 = v6_1->mutable_f_9();
  v11->set_f_0(true);
  v6_1->set_f_0(p2responseM0S2.substr(1306, 1316));
  fleetbench_rpc_P2_response_Message0::M3::M11* v12 = v6_1->mutable_f_12();
  v12->set_f_1(p2responseM0S2.substr(1316, 1319));
  int array_0[8] = {
      51, 31, 50, 32, 10, 17, 39, 23,
  };
  for (size_t i = 0; i < 8; ++i) {
    v12->add_f_2(s->substr(0, array_0[i]));
  }
  v12->set_f_0(0x65);
}
inline void fleetbench_rpc_P2_response_Message0_Set_3(fleetbench_rpc_P2_response_Message0* message, std::string* s) {
  fleetbench_rpc_P2_response_Message0::M4* v0 = message->mutable_f_8();
  v0->set_f_2(0.849571);
  v0->set_f_21(fleetbench_rpc_P2_response_Message0::M4::E7_CONST_5);
  v0->set_f_16(0.105692);
  v0->set_f_9(p2responseM0S3.substr(0, 25));
  v0->set_f_11(fleetbench_rpc_P2_response_Message0::M4::E4_CONST_4);
  v0->set_f_17(0x38d9);
  v0->add_f_10(s->substr(0, 35));
  v0->set_f_23(p2responseM0S3.substr(25, 144));
  v0->set_f_18(0x67);
  v0->set_f_8(p2responseM0S3.substr(144, 151));
  v0->set_f_7(0x79);
  fleetbench_rpc_P2_response_Message0::M4::M13* v1 = v0->mutable_f_41();
  v1->set_f_0(p2responseM0S3.substr(151, 182));
  fleetbench_rpc_P2_response_Message0::M4::M13::M18* v2 = v1->mutable_f_5();
  v2->set_f_0(p2responseM0S3.substr(182, 198));
  v0->set_f_13(fleetbench_rpc_P2_response_Message0::M4::E5_CONST_3);
  fleetbench_rpc_P2_response_Message0::M2* v3 = message->mutable_f_6();
  fleetbench_rpc_P2_response_Message0::M2::M7* v4 = v3->mutable_f_4();
  fleetbench_rpc_P2_response_Message0::M2::M7::M15* v5 = v4->mutable_f_4();
  (void)v5;  // Suppresses clang-tidy.
  message->set_f_0(0x29a5db754b6);
}
inline void fleetbench_rpc_P2_response_Message0_Set_4(fleetbench_rpc_P2_response_Message0* message, std::string* s) {
  message->set_f_1(p2responseM0S4.substr(0, 11));
  fleetbench_rpc_P2_response_Message0::M2* v0 = message->mutable_f_6();
  fleetbench_rpc_P2_response_Message0::M2::M12* v1 = v0->mutable_f_6();
  v1->set_f_0(fleetbench_rpc_P2_response_Message0::M2::M12::E8_CONST_3);
  fleetbench_rpc_P2_response_Message0::M2::M7* v2 = v0->mutable_f_4();
  fleetbench_rpc_P2_response_Message0::M2::M7::M15* v3 = v2->mutable_f_4();
  v3->set_f_1(0xdb31084c2bcf);
  v3->set_f_0(p2responseM0S4.substr(11, 61));
  v0->set_f_0(0x449356f);
  fleetbench_rpc_P2_response_Message0::M3* v4_0 = message->mutable_f_7();
  v4_0->set_f_3(fleetbench_rpc_P2_response_Message0::M3::E2_CONST_3);
  v4_0->set_f_2(0x3e);
  fleetbench_rpc_P2_response_Message0::M3::M8* v5 = v4_0->mutable_f_9();
  fleetbench_rpc_P2_response_Message0::M3::M8::M17* v6 = v5->mutable_f_4();
  v6->set_f_0(0x1ed993);
  v4_0->set_f_1(true);
  fleetbench_rpc_P2_response_Message0::M3* v4_1 = message->mutable_f_7();
  v4_1->set_f_2(0x18);
  v4_1->set_f_0(p2responseM0S4.substr(61, 76));
  fleetbench_rpc_P2_response_Message0::M3::M9* v7 = v4_1->mutable_f_11();
  (void)v7;  // Suppresses clang-tidy.
  fleetbench_rpc_P2_response_Message0::M3::M11* v8 = v4_1->mutable_f_12();
  v8->set_f_1(p2responseM0S4.substr(76, 115));
  v4_1->set_f_3(fleetbench_rpc_P2_response_Message0::M3::E2_CONST_4);
  message->set_f_0(0x1f4a70c00f768);
}
inline void fleetbench_rpc_P2_response_Message0_Set(const int i, fleetbench_rpc_P2_response_Message0* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P2_response_Message0_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P2_response_Message0_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P2_response_Message0_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P2_response_Message0_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P2::response::fleetbench_rpc_P2_response_Message0

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P2_RESPONSE_ACCESS_MESSAGE0_H_
