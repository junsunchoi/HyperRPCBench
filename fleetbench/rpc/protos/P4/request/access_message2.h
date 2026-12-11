#include "fleetbench/rpc/protos/strings/P4requestMessage2.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_REQUEST_ACCESS_MESSAGE2_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_REQUEST_ACCESS_MESSAGE2_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P4_request_Message2_Set_1(fleetbench_rpc_P4_request_Message2* message, std::string* s) {
  message->set_f_6(0x6d);
  fleetbench_rpc_P4_request_Message2::M2* v0 = message->mutable_f_56();
  fleetbench_rpc_P4_request_Message2::M2::M8* v1_0 = v0->mutable_f_49();
  v1_0->set_f_0(p4requestM2S1.substr(0, 15));
  fleetbench_rpc_P4_request_Message2::M2::M8* v1_1 = v0->mutable_f_49();
  v1_1->set_f_0(p4requestM2S1.substr(15, 34));
  fleetbench_rpc_P4_request_Message2::M2::M9* v2 = v0->mutable_f_54();
  fleetbench_rpc_P4_request_Message2::M2::M9::M13* v3_0 = v2->mutable_f_2();
  v3_0->set_f_7(0x2f);
  v3_0->set_f_13(p4requestM2S1.substr(34, 49));
  v3_0->set_f_0(p4requestM2S1.substr(49, 91));
  v3_0->set_f_15(p4requestM2S1.substr(91, 92));
  v3_0->set_f_1(p4requestM2S1.substr(92, 101));
  v3_0->set_f_12(0x2);
  v3_0->set_f_5(p4requestM2S1.substr(101, 106));
  fleetbench_rpc_P4_request_Message2::M2::M9::M13* v3_1 = v2->mutable_f_2();
  v3_1->set_f_2(p4requestM2S1.substr(106, 155));
  v3_1->set_f_3(p4requestM2S1.substr(155, 162));
  v3_1->set_f_11(0x35b0d16dd84e);
  v3_1->set_f_8(p4requestM2S1.substr(162, 189));
  v3_1->set_f_1(p4requestM2S1.substr(189, 196));
  v3_1->set_f_14(0x113ed78c943ed4);
  v3_1->set_f_10(false);
  v3_1->set_f_5(p4requestM2S1.substr(196, 216));
  v3_1->set_f_15(p4requestM2S1.substr(216, 245));
  v3_1->set_f_12(0x74);
  v3_1->set_f_9(p4requestM2S1.substr(245, 270));
  v2->set_f_0(0x175e207186b4a);
  v0->set_f_8(p4requestM2S1.substr(270, 298));
  v0->set_f_3(0x15);
  v0->set_f_4(p4requestM2S1.substr(298, 320));
  v0->set_f_7(0xd);
  message->set_f_7(p4requestM2S1.substr(320, 330));
  message->set_f_10(0xc);
  message->set_f_9(0x5f);
  message->set_f_5(p4requestM2S1.substr(330, 350));
  message->set_f_8(p4requestM2S1.substr(350, 355));
  message->set_f_0(0x18);
  message->set_f_3(p4requestM2S1.substr(355, 360));
  fleetbench_rpc_P4_request_Message2::M1* v4 = message->mutable_f_53();
  v4->set_f_0(p4requestM2S1.substr(360, 378));
  message->set_f_4(p4requestM2S1.substr(378, 388));
  message->set_f_11(p4requestM2S1.substr(388, 433));
}
inline void fleetbench_rpc_P4_request_Message2_Set_2(fleetbench_rpc_P4_request_Message2* message, std::string* s) {
  message->set_f_4(p4requestM2S2.substr(0, 8));
  message->set_f_6(0x30);
  message->set_f_8(p4requestM2S2.substr(8, 36));
  message->set_f_3(p4requestM2S2.substr(36, 43));
  message->set_f_2(p4requestM2S2.substr(43, 67));
  fleetbench_rpc_P4_request_Message2::M1* v0 = message->mutable_f_53();
  (void)v0;  // Suppresses clang-tidy.
  message->set_f_9(0x53);
  fleetbench_rpc_P4_request_Message2::M4* v1 = message->mutable_f_62();
  v1->set_f_0(0x1b3d3cab7a2ab);
  fleetbench_rpc_P4_request_Message2::M4::M10* v2 = v1->mutable_f_29();
  v2->set_f_0(p4requestM2S2.substr(67, 89));
  v1->set_f_4(0x5d);
  v1->set_f_5(p4requestM2S2.substr(89, 104));
  v1->set_f_2(p4requestM2S2.substr(104, 107));
  v1->set_f_3(0x68);
  v1->set_f_6(p4requestM2S2.substr(107, 125));
  v1->set_f_1(0x7c1a2d3d390d67);
}
inline void fleetbench_rpc_P4_request_Message2_Set_3(fleetbench_rpc_P4_request_Message2* message, std::string* s) {
  message->set_f_2(p4requestM2S3.substr(0, 6));
  message->set_f_0(0x73);
  fleetbench_rpc_P4_request_Message2::M4* v0 = message->mutable_f_62();
  v0->set_f_1(0x466ec033a47271);
  fleetbench_rpc_P4_request_Message2::M4::M10* v1 = v0->mutable_f_29();
  v1->set_f_0(p4requestM2S3.substr(6, 35));
  v0->set_f_0(0x18c2dbf617805);
  message->set_f_7(p4requestM2S3.substr(35, 39));
  message->set_f_1(p4requestM2S3.substr(39, 61));
  message->set_f_11(p4requestM2S3.substr(61, 76));
  fleetbench_rpc_P4_request_Message2::M3* v2 = message->mutable_f_59();
  v2->set_f_5(p4requestM2S3.substr(76, 94));
  v2->set_f_2(0x73);
  v2->set_f_1(p4requestM2S3.substr(94, 100));
  v2->set_f_7(p4requestM2S3.substr(100, 105));
  v2->set_f_3(p4requestM2S3.substr(105, 110));
  fleetbench_rpc_P4_request_Message2::M3::M7* v3 = v2->mutable_f_53();
  v3->set_f_0(p4requestM2S3.substr(110, 128));
  v2->set_f_0(p4requestM2S3.substr(128, 147));
  message->set_f_4(p4requestM2S3.substr(147, 164));
  fleetbench_rpc_P4_request_Message2::M2* v4 = message->mutable_f_56();
  v4->set_f_7(0x40);
  v4->set_f_4(p4requestM2S3.substr(164, 170));
  v4->set_f_8(p4requestM2S3.substr(170, 176));
  v4->set_f_1(p4requestM2S3.substr(176, 191));
  fleetbench_rpc_P4_request_Message2::M2::M8* v5_0 = v4->mutable_f_49();
  v5_0->set_f_0(p4requestM2S3.substr(191, 218));
  fleetbench_rpc_P4_request_Message2::M2::M8* v5_1 = v4->mutable_f_49();
  (void)v5_1;  // Suppresses clang-tidy.
  message->set_f_5(p4requestM2S3.substr(218, 224));
  message->set_f_9(0xf41);
}
inline void fleetbench_rpc_P4_request_Message2_Set_4(fleetbench_rpc_P4_request_Message2* message, std::string* s) {
  message->set_f_2(p4requestM2S4.substr(0, 29));
  message->set_f_3(p4requestM2S4.substr(29, 41));
  message->set_f_4(p4requestM2S4.substr(41, 50));
  message->set_f_8(p4requestM2S4.substr(50, 69));
  fleetbench_rpc_P4_request_Message2::M3* v0 = message->mutable_f_59();
  fleetbench_rpc_P4_request_Message2::M3::M6* v1_0 = v0->mutable_f_47();
  v1_0->set_f_0(p4requestM2S4.substr(69, 90));
  fleetbench_rpc_P4_request_Message2::M3::M6* v1_1 = v0->mutable_f_47();
  v1_1->set_f_0(p4requestM2S4.substr(90, 142));
  v0->set_f_9(0x744);
  v0->set_f_8(0x44);
  v0->set_f_5(p4requestM2S4.substr(142, 169));
  v0->set_f_6(p4requestM2S4.substr(169, 201));
  fleetbench_rpc_P4_request_Message2::M3::M5* v2 = v0->mutable_f_43();
  v2->set_f_11(p4requestM2S4.substr(201, 202));
  v2->set_f_1(0xdd6b4624ebff75);
  v2->set_f_7(0xb65fd8de778109);
  v2->set_f_2(0x24);
  v2->set_f_9(0x1e);
  v2->set_f_3(p4requestM2S4.substr(202, 227));
  v2->set_f_8(p4requestM2S4.substr(227, 228));
  v2->set_f_4(p4requestM2S4.substr(228, 234));
  v2->set_f_5(p4requestM2S4.substr(234, 273));
  v0->set_f_2(0x31);
  v0->set_f_1(p4requestM2S4.substr(273, 299));
  message->set_f_9(0x240e);
  message->set_f_1(p4requestM2S4.substr(299, 315));
  fleetbench_rpc_P4_request_Message2::M4* v3 = message->mutable_f_62();
  v3->set_f_5(p4requestM2S4.substr(315, 330));
  v3->set_f_0(0xc7a86f035b5e85);
  v3->set_f_1(0x6a6f3d7039da3d);
  v3->set_f_6(p4requestM2S4.substr(330, 331));
  v3->set_f_3(0x96c60);
}
inline void fleetbench_rpc_P4_request_Message2_Set(const int i, fleetbench_rpc_P4_request_Message2* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P4_request_Message2_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P4_request_Message2_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P4_request_Message2_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P4_request_Message2_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P4::request::fleetbench_rpc_P4_request_Message2

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_REQUEST_ACCESS_MESSAGE2_H_
