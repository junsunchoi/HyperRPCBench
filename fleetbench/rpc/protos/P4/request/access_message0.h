#include "fleetbench/rpc/protos/strings/P4requestMessage0.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_REQUEST_ACCESS_MESSAGE0_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_REQUEST_ACCESS_MESSAGE0_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P4_request_Message0_Set_1(fleetbench_rpc_P4_request_Message0* message, std::string* s) {
  fleetbench_rpc_P4_request_Message0::M2* v0_0 = message->mutable_f_52();
  (void)v0_0;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M2* v0_1 = message->mutable_f_52();
  v0_1->set_f_0(true);
  fleetbench_rpc_P4_request_Message0::M11* v1 = message->mutable_f_82();
  (void)v1;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M13* v2 = message->mutable_f_86();
  fleetbench_rpc_P4_request_Message0::M13::M16* v3 = v2->mutable_f_5();
  fleetbench_rpc_P4_request_Message0::M13::M16::M23* v4 = v3->mutable_f_9();
  (void)v4;  // Suppresses clang-tidy.
  message->set_f_7(0x8e244230c892);
  message->set_f_11(p4requestM0S1.substr(0, 7));
  fleetbench_rpc_P4_request_Message0::M15* v5_0 = message->mutable_f_93();
  v5_0->set_f_4(0x69);
  v5_0->set_f_3(0x22);
  v5_0->set_f_6(0x4d3);
  v5_0->set_f_2(p4requestM0S1.substr(7, 18));
  fleetbench_rpc_P4_request_Message0::M15* v5_1 = message->mutable_f_93();
  v5_1->set_f_1(p4requestM0S1.substr(18, 31));
  v5_1->set_f_2(p4requestM0S1.substr(31, 44));
  v5_1->set_f_4(0x78);
  v5_1->set_f_5(0x36);
  message->set_f_2(0x61);
  fleetbench_rpc_P4_request_Message0::M12* v6 = message->mutable_f_84();
  v6->set_f_3(0x61);
  v6->set_f_1(p4requestM0S1.substr(44, 67));
  v6->set_f_5(0x2807);
  v6->add_f_2(fleetbench_rpc_P4_request_Message0::M12::E1_CONST_3);
  fleetbench_rpc_P4_request_Message0::M3* v7 = message->mutable_f_55();
  v7->set_f_0(p4requestM0S1.substr(67, 92));
  message->set_f_12(0x3352a7d7964b63);
  fleetbench_rpc_P4_request_Message0::M14* v8_0 = message->mutable_f_89();
  v8_0->set_f_0(p4requestM0S1.substr(92, 102));
  fleetbench_rpc_P4_request_Message0::M14* v8_1 = message->mutable_f_89();
  v8_1->set_f_0(p4requestM0S1.substr(102, 122));
  message->set_f_6(p4requestM0S1.substr(122, 123));
  message->set_f_1(0x33);
  fleetbench_rpc_P4_request_Message0::M4* v9_0 = message->mutable_f_59();
  v9_0->set_f_0(p4requestM0S1.substr(123, 143));
  fleetbench_rpc_P4_request_Message0::M4* v9_1 = message->mutable_f_59();
  v9_1->set_f_0(p4requestM0S1.substr(143, 175));
  message->set_f_3(0x3c446efc70ff8d);
  message->set_f_9(0x3d);
}
inline void fleetbench_rpc_P4_request_Message0_Set_2(fleetbench_rpc_P4_request_Message0* message, std::string* s) {
  fleetbench_rpc_P4_request_Message0::M11* v0 = message->mutable_f_82();
  v0->set_f_0(p4requestM0S2.substr(0, 19));
  message->set_f_6(p4requestM0S2.substr(19, 38));
  fleetbench_rpc_P4_request_Message0::M1* v1 = message->mutable_f_48();
  v1->set_f_0(p4requestM0S2.substr(38, 61));
  fleetbench_rpc_P4_request_Message0::M1::M19* v2 = v1->mutable_f_5();
  v2->set_f_1(0x26);
  v2->set_f_5(p4requestM0S2.substr(61, 70));
  v2->set_f_0(true);
  fleetbench_rpc_P4_request_Message0::M5* v3 = message->mutable_f_64();
  v3->set_f_0(p4requestM0S2.substr(70, 75));
  fleetbench_rpc_P4_request_Message0::M5::M20* v4_0 = v3->mutable_f_6();
  v4_0->set_f_0(0x29);
  fleetbench_rpc_P4_request_Message0::M5::M20* v4_1 = v3->mutable_f_6();
  (void)v4_1;  // Suppresses clang-tidy.
  message->set_f_3(0x7f2e79d9b4cdfb);
  fleetbench_rpc_P4_request_Message0::M3* v5 = message->mutable_f_55();
  v5->set_f_0(p4requestM0S2.substr(75, 100));
  fleetbench_rpc_P4_request_Message0::M9* v6 = message->mutable_f_79();
  fleetbench_rpc_P4_request_Message0::M9::M22* v7_0 = v6->mutable_f_7();
  v7_0->set_f_5(p4requestM0S2.substr(100, 104));
  v7_0->set_f_4(0x1272e3548d6be);
  v7_0->set_f_3(p4requestM0S2.substr(104, 130));
  v7_0->set_f_6(p4requestM0S2.substr(130, 148));
  fleetbench_rpc_P4_request_Message0::M9::M22::M24* v8 = v7_0->mutable_f_42();
  fleetbench_rpc_P4_request_Message0::M9::M22::M24::M29* v9_0 = v8->mutable_f_9();
  fleetbench_rpc_P4_request_Message0::M9::M22::M24::M29::M31* v10 = v9_0->mutable_f_12();
  (void)v10;  // Suppresses clang-tidy.
  v9_0->set_f_0(false);
  fleetbench_rpc_P4_request_Message0::M9::M22::M24::M29* v9_1 = v8->mutable_f_9();
  fleetbench_rpc_P4_request_Message0::M9::M22::M24::M29::M31* v11 = v9_1->mutable_f_12();
  (void)v11;  // Suppresses clang-tidy.
  v8->set_f_0(p4requestM0S2.substr(148, 165));
  fleetbench_rpc_P4_request_Message0::M9::M22::M25* v12_0 = v7_0->mutable_f_46();
  v12_0->set_f_0(p4requestM0S2.substr(165, 182));
  fleetbench_rpc_P4_request_Message0::M9::M22::M25* v12_1 = v7_0->mutable_f_46();
  (void)v12_1;  // Suppresses clang-tidy.
  v7_0->set_f_1(p4requestM0S2.substr(182, 196));
  fleetbench_rpc_P4_request_Message0::M9::M22::M28* v13 = v7_0->mutable_f_54();
  (void)v13;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M9::M22* v7_1 = v6->mutable_f_7();
  v7_1->set_f_6(p4requestM0S2.substr(196, 216));
  v7_1->set_f_2(p4requestM0S2.substr(216, 220));
  v7_1->set_f_0(0x6a);
  fleetbench_rpc_P4_request_Message0::M9::M22::M25* v14_0 = v7_1->mutable_f_46();
  v14_0->set_f_0(p4requestM0S2.substr(220, 233));
  fleetbench_rpc_P4_request_Message0::M9::M22::M25* v14_1 = v7_1->mutable_f_46();
  (void)v14_1;  // Suppresses clang-tidy.
  v7_1->set_f_5(p4requestM0S2.substr(233, 235));
  v7_1->set_f_4(0x4a);
  v6->set_f_0(false);
  message->set_f_2(0x64);
  message->set_f_7(0x79f3fef966b20d);
  message->set_f_11(p4requestM0S2.substr(235, 238));
  fleetbench_rpc_P4_request_Message0::M15* v15_0 = message->mutable_f_93();
  v15_0->set_f_3(0x2f);
  v15_0->set_f_2(p4requestM0S2.substr(238, 261));
  v15_0->set_f_0(0x46);
  v15_0->set_f_5(0x4d);
  fleetbench_rpc_P4_request_Message0::M15* v15_1 = message->mutable_f_93();
  v15_1->set_f_6(0x64);
  v15_1->set_f_0(0x16);
  v15_1->set_f_5(0x326a);
  v15_1->set_f_4(0x37);
  v15_1->set_f_1(p4requestM0S2.substr(261, 263));
  fleetbench_rpc_P4_request_Message0::M6* v16 = message->mutable_f_68();
  v16->set_f_5(0x53b8d2bfd7ad58);
  v16->set_f_0(p4requestM0S2.substr(263, 294));
  message->set_f_9(0x2b);
  message->set_f_0(p4requestM0S2.substr(294, 325));
  fleetbench_rpc_P4_request_Message0::M10* v17 = message->mutable_f_80();
  v17->set_f_0(0x4);
  fleetbench_rpc_P4_request_Message0::M10::M17* v18_0 = v17->mutable_f_3();
  v18_0->set_f_0(0x61);
  fleetbench_rpc_P4_request_Message0::M10::M17* v18_1 = v17->mutable_f_3();
  fleetbench_rpc_P4_request_Message0::M10::M17::M26* v19_0 = v18_1->mutable_f_7();
  v19_0->set_f_1(0xfea1b1d786c30d);
  fleetbench_rpc_P4_request_Message0::M10::M17::M26* v19_1 = v18_1->mutable_f_7();
  v19_1->set_f_1(0x10a6d6841edcd);
  message->set_f_12(0x472384afa3e0);
  message->set_f_10(0xe);
  fleetbench_rpc_P4_request_Message0::M7* v20_0 = message->mutable_f_69();
  (void)v20_0;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M7* v20_1 = message->mutable_f_69();
  v20_1->set_f_0(p4requestM0S2.substr(325, 327));
  fleetbench_rpc_P4_request_Message0::M8* v21_0 = message->mutable_f_73();
  v21_0->set_f_0(p4requestM0S2.substr(327, 332));
  fleetbench_rpc_P4_request_Message0::M8* v21_1 = message->mutable_f_73();
  v21_1->set_f_0(p4requestM0S2.substr(332, 336));
}
inline void fleetbench_rpc_P4_request_Message0_Set_3(fleetbench_rpc_P4_request_Message0* message, std::string* s) {
  message->set_f_6(p4requestM0S3.substr(0, 6));
  fleetbench_rpc_P4_request_Message0::M5* v0 = message->mutable_f_64();
  v0->set_f_0(p4requestM0S3.substr(6, 17));
  fleetbench_rpc_P4_request_Message0::M5::M20* v1_0 = v0->mutable_f_6();
  (void)v1_0;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M5::M20* v1_1 = v0->mutable_f_6();
  (void)v1_1;  // Suppresses clang-tidy.
  message->set_f_8(p4requestM0S3.substr(17, 30));
  fleetbench_rpc_P4_request_Message0::M7* v2_0 = message->mutable_f_69();
  v2_0->set_f_0(p4requestM0S3.substr(30, 40));
  fleetbench_rpc_P4_request_Message0::M7* v2_1 = message->mutable_f_69();
  v2_1->set_f_0(p4requestM0S3.substr(40, 60));
  fleetbench_rpc_P4_request_Message0::M11* v3 = message->mutable_f_82();
  (void)v3;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M4* v4_0 = message->mutable_f_59();
  v4_0->set_f_0(p4requestM0S3.substr(60, 70));
  fleetbench_rpc_P4_request_Message0::M4* v4_1 = message->mutable_f_59();
  v4_1->set_f_0(p4requestM0S3.substr(70, 87));
  message->set_f_1(0x30);
  message->set_f_12(0xee96a17ef657ea);
  fleetbench_rpc_P4_request_Message0::M3* v5 = message->mutable_f_55();
  v5->set_f_0(p4requestM0S3.substr(87, 117));
  fleetbench_rpc_P4_request_Message0::M12* v6 = message->mutable_f_84();
  v6->set_f_3(0x6a);
  v6->set_f_0(p4requestM0S3.substr(117, 146));
  v6->set_f_1(p4requestM0S3.substr(146, 164));
  v6->add_f_2(fleetbench_rpc_P4_request_Message0::M12::E1_CONST_4);
  v6->set_f_5(0x4b);
  v6->set_f_4(p4requestM0S3.substr(164, 168));
  fleetbench_rpc_P4_request_Message0::M12::M21* v7 = v6->mutable_f_23();
  (void)v7;  // Suppresses clang-tidy.
  message->set_f_3(0xf56bdf9c1ff5);
  fleetbench_rpc_P4_request_Message0::M2* v8_0 = message->mutable_f_52();
  (void)v8_0;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M2* v8_1 = message->mutable_f_52();
  (void)v8_1;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M1* v9 = message->mutable_f_48();
  fleetbench_rpc_P4_request_Message0::M1::M19* v10 = v9->mutable_f_5();
  v10->set_f_1(0x63);
  v10->set_f_3(0xd487143a18d0e5);
  v10->set_f_6(0x73);
  v9->set_f_0(p4requestM0S3.substr(168, 174));
  message->set_f_4(p4requestM0S3.substr(174, 181));
  fleetbench_rpc_P4_request_Message0::M9* v11 = message->mutable_f_79();
  v11->set_f_0(false);
  fleetbench_rpc_P4_request_Message0::M15* v12_0 = message->mutable_f_93();
  v12_0->set_f_1(p4requestM0S3.substr(181, 197));
  v12_0->set_f_4(0x5e);
  fleetbench_rpc_P4_request_Message0::M15* v12_1 = message->mutable_f_93();
  v12_1->set_f_5(0x3);
  v12_1->set_f_3(0x7b);
  v12_1->set_f_6(0x6c);
  v12_1->set_f_1(p4requestM0S3.substr(197, 219));
  v12_1->set_f_0(0x73);
  v12_1->set_f_4(0x24);
  message->set_f_5(0x45);
  message->set_f_11(p4requestM0S3.substr(219, 239));
  fleetbench_rpc_P4_request_Message0::M8* v13_0 = message->mutable_f_73();
  (void)v13_0;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M8* v13_1 = message->mutable_f_73();
  (void)v13_1;  // Suppresses clang-tidy.
  message->set_f_9(0x58);
  message->set_f_0(p4requestM0S3.substr(239, 266));
  fleetbench_rpc_P4_request_Message0::M10* v14 = message->mutable_f_80();
  fleetbench_rpc_P4_request_Message0::M10::M17* v15_0 = v14->mutable_f_3();
  v15_0->set_f_0(0x3a09);
  fleetbench_rpc_P4_request_Message0::M10::M17* v15_1 = v14->mutable_f_3();
  fleetbench_rpc_P4_request_Message0::M10::M17::M26* v16_0 = v15_1->mutable_f_7();
  v16_0->set_f_0(p4requestM0S3.substr(266, 278));
  fleetbench_rpc_P4_request_Message0::M10::M17::M26* v16_1 = v15_1->mutable_f_7();
  v16_1->set_f_1(0x91f7a4dd27bef7);
  v14->set_f_0(0x1b);
  fleetbench_rpc_P4_request_Message0::M6* v17 = message->mutable_f_68();
  v17->set_f_1(0x74);
  v17->set_f_4(p4requestM0S3.substr(278, 289));
  v17->set_f_2(0x6d);
  fleetbench_rpc_P4_request_Message0::M14* v18_0 = message->mutable_f_89();
  (void)v18_0;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M14* v18_1 = message->mutable_f_89();
  v18_1->set_f_0(p4requestM0S3.substr(289, 310));
}
inline void fleetbench_rpc_P4_request_Message0_Set_4(fleetbench_rpc_P4_request_Message0* message, std::string* s) {
  message->set_f_6(p4requestM0S4.substr(0, 15));
  fleetbench_rpc_P4_request_Message0::M13* v0 = message->mutable_f_86();
  (void)v0;  // Suppresses clang-tidy.
  message->set_f_5(0x4f);
  message->set_f_3(0x162dd5ad6a609);
  message->set_f_9(0xa);
  fleetbench_rpc_P4_request_Message0::M10* v1 = message->mutable_f_80();
  fleetbench_rpc_P4_request_Message0::M10::M17* v2_0 = v1->mutable_f_3();
  fleetbench_rpc_P4_request_Message0::M10::M17::M26* v3_0 = v2_0->mutable_f_7();
  v3_0->set_f_1(0x183e7895284ba);
  fleetbench_rpc_P4_request_Message0::M10::M17::M26* v3_1 = v2_0->mutable_f_7();
  v3_1->set_f_1(0xf83bd88447b5ab);
  v2_0->set_f_0(0x72);
  fleetbench_rpc_P4_request_Message0::M10::M17* v2_1 = v1->mutable_f_3();
  fleetbench_rpc_P4_request_Message0::M10::M17::M26* v4_0 = v2_1->mutable_f_7();
  v4_0->set_f_1(0x6015bb1228b18a);
  fleetbench_rpc_P4_request_Message0::M10::M17::M26* v4_1 = v2_1->mutable_f_7();
  v4_1->set_f_0(p4requestM0S4.substr(15, 36));
  v2_1->set_f_0(0xa);
  v1->set_f_0(0xa);
  fleetbench_rpc_P4_request_Message0::M6* v5 = message->mutable_f_68();
  v5->set_f_0(p4requestM0S4.substr(36, 56));
  v5->set_f_1(0x1dde);
  v5->set_f_2(0x7a);
  v5->set_f_5(0x1adb9d1146c9);
  fleetbench_rpc_P4_request_Message0::M6::M18* v6_0 = v5->mutable_f_29();
  v6_0->set_f_2(p4requestM0S4.substr(56, 59));
  v6_0->set_f_1(0x13);
  v6_0->set_f_0(p4requestM0S4.substr(59, 80));
  fleetbench_rpc_P4_request_Message0::M6::M18::M27* v7_0 = v6_0->mutable_f_16();
  v7_0->set_f_0(p4requestM0S4.substr(80, 109));
  fleetbench_rpc_P4_request_Message0::M6::M18::M27::M30* v8_0 = v7_0->mutable_f_10();
  v8_0->set_f_2(p4requestM0S4.substr(109, 133));
  v8_0->set_f_1(p4requestM0S4.substr(133, 191));
  v8_0->set_f_5(true);
  v8_0->set_f_3(p4requestM0S4.substr(191, 208));
  v8_0->set_f_0(0x1a);
  fleetbench_rpc_P4_request_Message0::M6::M18::M27::M30* v8_1 = v7_0->mutable_f_10();
  v8_1->set_f_3(p4requestM0S4.substr(208, 211));
  v8_1->set_f_1(p4requestM0S4.substr(211, 233));
  v8_1->set_f_4(p4requestM0S4.substr(233, 243));
  v8_1->set_f_5(false);
  fleetbench_rpc_P4_request_Message0::M6::M18::M27* v7_1 = v6_0->mutable_f_16();
  v7_1->set_f_0(p4requestM0S4.substr(243, 274));
  fleetbench_rpc_P4_request_Message0::M6::M18::M27::M30* v9_0 = v7_1->mutable_f_10();
  v9_0->set_f_2(p4requestM0S4.substr(274, 284));
  v9_0->set_f_1(p4requestM0S4.substr(284, 296));
  v9_0->set_f_3(p4requestM0S4.substr(296, 313));
  fleetbench_rpc_P4_request_Message0::M6::M18::M27::M30* v9_1 = v7_1->mutable_f_10();
  v9_1->set_f_5(true);
  v9_1->set_f_1(p4requestM0S4.substr(313, 321));
  v9_1->set_f_0(0xb98);
  fleetbench_rpc_P4_request_Message0::M6::M18* v6_1 = v5->mutable_f_29();
  v6_1->set_f_0(p4requestM0S4.substr(321, 341));
  v6_1->set_f_2(p4requestM0S4.substr(341, 343));
  fleetbench_rpc_P4_request_Message0::M6::M18::M27* v10_0 = v6_1->mutable_f_16();
  v10_0->set_f_0(p4requestM0S4.substr(343, 345));
  fleetbench_rpc_P4_request_Message0::M6::M18::M27* v10_1 = v6_1->mutable_f_16();
  v10_1->set_f_0(p4requestM0S4.substr(345, 364));
  fleetbench_rpc_P4_request_Message0::M6::M18::M27::M30* v11_0 = v10_1->mutable_f_10();
  v11_0->set_f_3(p4requestM0S4.substr(364, 376));
  v11_0->set_f_0(0x15);
  fleetbench_rpc_P4_request_Message0::M6::M18::M27::M30* v11_1 = v10_1->mutable_f_10();
  v11_1->set_f_1(p4requestM0S4.substr(376, 398));
  v11_1->set_f_0(0x19);
  v11_1->set_f_4(p4requestM0S4.substr(398, 419));
  v11_1->set_f_3(p4requestM0S4.substr(419, 439));
  v11_1->set_f_2(p4requestM0S4.substr(439, 444));
  v11_1->set_f_5(false);
  v6_1->set_f_1(0x55);
  message->set_f_2(0x9d4);
  message->set_f_8(p4requestM0S4.substr(444, 479));
  message->set_f_12(0x27224650d6c1d1);
  fleetbench_rpc_P4_request_Message0::M2* v12_0 = message->mutable_f_52();
  v12_0->set_f_0(true);
  fleetbench_rpc_P4_request_Message0::M2* v12_1 = message->mutable_f_52();
  (void)v12_1;  // Suppresses clang-tidy.
  fleetbench_rpc_P4_request_Message0::M3* v13 = message->mutable_f_55();
  v13->set_f_0(p4requestM0S4.substr(479, 497));
  message->set_f_7(0x364d705f9758ce);
}
inline void fleetbench_rpc_P4_request_Message0_Set(const int i, fleetbench_rpc_P4_request_Message0* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P4_request_Message0_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P4_request_Message0_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P4_request_Message0_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P4_request_Message0_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P4::request::fleetbench_rpc_P4_request_Message0

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P4_REQUEST_ACCESS_MESSAGE0_H_
