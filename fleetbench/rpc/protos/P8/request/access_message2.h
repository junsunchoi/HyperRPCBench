#include "fleetbench/rpc/protos/strings/P8requestMessage2.h"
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

#ifndef THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P8_REQUEST_ACCESS_MESSAGE2_H_
#define THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P8_REQUEST_ACCESS_MESSAGE2_H_

#include <string>

#include "absl/log/check.h"
#include "fleetbench/rpc/protos/RequestMessage.pb.h"

namespace fleetbench::rpc {
inline void fleetbench_rpc_P8_request_Message2_Set_1(fleetbench_rpc_P8_request_Message2* message, std::string* s) {
  fleetbench_rpc_P8_request_Message2::M3* v0 = message->mutable_f_16();
  v0->set_f_7(0x4c);
  v0->set_f_5(p8requestM2S1.substr(0, 10));
  v0->set_f_4(0x6129b5fc4);
  v0->set_f_3(p8requestM2S1.substr(10, 16));
  message->set_f_0(p8requestM2S1.substr(16, 80));
  fleetbench_rpc_P8_request_Message2::M7* v1_0 = message->mutable_f_21();
  fleetbench_rpc_P8_request_Message2::M7::M14* v2 = v1_0->mutable_f_2();
  v2->set_f_0(p8requestM2S1.substr(80, 88));
  v2->set_f_1(p8requestM2S1.substr(88, 102));
  fleetbench_rpc_P8_request_Message2::M7::M15* v3 = v1_0->mutable_f_3();
  v3->set_f_2(p8requestM2S1.substr(102, 107));
  fleetbench_rpc_P8_request_Message2::M7::M15::M19* v4_0 = v3->mutable_f_9();
  v4_0->set_f_5(fleetbench_rpc_P8_request_Message2::M7::M15::M19::E10_CONST_2);
  v4_0->set_f_7(0xbc55fa4808);
  v4_0->set_f_13(p8requestM2S1.substr(107, 123));
  v4_0->set_f_6(p8requestM2S1.substr(123, 148));
  v4_0->set_f_9(0x853db79);
  v4_0->set_f_0(0x30);
  v4_0->set_f_10(0x7e);
  v4_0->set_f_12(p8requestM2S1.substr(148, 159));
  v4_0->set_f_1(fleetbench_rpc_P8_request_Message2::M7::M15::M19::E9_CONST_5);
  v3->set_f_4(0x74);
  v3->set_f_6(p8requestM2S1.substr(159, 166));
  v3->set_f_5(p8requestM2S1.substr(166, 194));
  v1_0->set_f_0(p8requestM2S1.substr(194, 199));
  fleetbench_rpc_P8_request_Message2::M4* v5_0 = message->mutable_f_17();
  v5_0->set_f_4(p8requestM2S1.substr(199, 207));
  v5_0->set_f_0(0x3409c08518f);
  v5_0->set_f_1(p8requestM2S1.substr(207, 225));
  v5_0->set_f_2(p8requestM2S1.substr(225, 365));
  v5_0->set_f_6(0x56);
  v5_0->set_f_7(p8requestM2S1.substr(365, 366));
  fleetbench_rpc_P8_request_Message2::M5* v6 = message->mutable_f_18();
  v6->set_f_2(0x14b7);
  v6->set_f_1(0x2ab91f57d56);
  v6->set_f_3(p8requestM2S1.substr(366, 409));
  v6->set_f_4(p8requestM2S1.substr(409, 420));
  fleetbench_rpc_P8_request_Message2::M1* v7 = message->mutable_f_14();
  v7->set_f_0(p8requestM2S1.substr(420, 427));
  v7->set_f_1(p8requestM2S1.substr(427, 435));
  message->set_f_6(p8requestM2S1.substr(435, 468));
  message->set_f_1(true);
  fleetbench_rpc_P8_request_Message2::M10* v8 = message->mutable_f_24();
  (void)v8;  // Suppresses clang-tidy.
  fleetbench_rpc_P8_request_Message2::M12* v9_0 = message->mutable_f_27();
  (void)v9_0;  // Suppresses clang-tidy.
  message->set_f_7(p8requestM2S1.substr(468, 481));
  fleetbench_rpc_P8_request_Message2::M2* v10_0 = message->mutable_f_15();
  v10_0->set_f_0(p8requestM2S1.substr(481, 488));
  v10_0->set_f_1(p8requestM2S1.substr(488, 520));
  fleetbench_rpc_P8_request_Message2::M9* v11_0 = message->mutable_f_23();
  v11_0->set_f_0(fleetbench_rpc_P8_request_Message2::M9::E3_CONST_1);
  v11_0->set_f_1(0x1bd8be4);
  fleetbench_rpc_P8_request_Message2::M8* v12 = message->mutable_f_22();
  v12->set_f_1(true);
  fleetbench_rpc_P8_request_Message2::M8::M17* v13 = v12->mutable_f_15();
  v13->set_f_2(p8requestM2S1.substr(520, 532));
  v13->set_f_24(0x6);
  v13->set_f_22(0x615fa95);
  v13->set_f_4(0x39ae00753dd);
  v13->set_f_8(0x6c);
  v13->set_f_1(p8requestM2S1.substr(532, 630));
  v13->set_f_16(0xb99a6b8);
  v13->set_f_23(p8requestM2S1.substr(630, 632));
  v13->set_f_7(p8requestM2S1.substr(632, 763));
  v13->set_f_6(true);
  v13->set_f_17(p8requestM2S1.substr(763, 914));
  v13->set_f_20(0x3374e62);
  v13->set_f_15(0xeb6ed85);
  v13->set_f_21(false);
  v13->set_f_12(false);
  v13->set_f_18(0x6651f95);
  v13->set_f_9(p8requestM2S1.substr(914, 937));
  v13->set_f_5(0x689def672f661b74);
  v12->set_f_9(true);
  v12->set_f_6(0x73);
  v12->set_f_0(0x96f3599);
  v12->set_f_5(p8requestM2S1.substr(937, 941));
  v12->set_f_4(fleetbench_rpc_P8_request_Message2::M8::E2_CONST_3);
  message->set_f_2(false);
}
inline void fleetbench_rpc_P8_request_Message2_Set_2(fleetbench_rpc_P8_request_Message2* message, std::string* s) {
  message->set_f_2(false);
  fleetbench_rpc_P8_request_Message2::M9* v0_0 = message->mutable_f_23();
  v0_0->set_f_1(0x277af68874a);
  v0_0->set_f_0(fleetbench_rpc_P8_request_Message2::M9::E3_CONST_3);
  message->set_f_8(p8requestM2S2.substr(0, 7));
  message->set_f_1(false);
  fleetbench_rpc_P8_request_Message2::M10* v1 = message->mutable_f_24();
  v1->set_f_0(p8requestM2S2.substr(7, 15));
  fleetbench_rpc_P8_request_Message2::M12* v2_0 = message->mutable_f_27();
  v2_0->set_f_1(0x30);
  v2_0->set_f_0(p8requestM2S2.substr(15, 19));
  fleetbench_rpc_P8_request_Message2::M5* v3 = message->mutable_f_18();
  v3->set_f_3(p8requestM2S2.substr(19, 37));
  v3->set_f_0(0x71f12d7ed);
  fleetbench_rpc_P8_request_Message2::M7* v4_0 = message->mutable_f_21();
  fleetbench_rpc_P8_request_Message2::M7::M14* v5 = v4_0->mutable_f_2();
  v5->set_f_1(p8requestM2S2.substr(37, 62));
  v5->set_f_0(p8requestM2S2.substr(62, 69));
  fleetbench_rpc_P8_request_Message2::M7::M15* v6 = v4_0->mutable_f_3();
  v6->set_f_3(p8requestM2S2.substr(69, 74));
  v6->set_f_6(p8requestM2S2.substr(74, 132));
  v6->set_f_1(p8requestM2S2.substr(132, 134));
  fleetbench_rpc_P8_request_Message2::M7::M15::M19* v7_0 = v6->mutable_f_9();
  v7_0->set_f_10(0x12927b497816a);
  v7_0->set_f_4(0x3d102676397);
  fleetbench_rpc_P8_request_Message2::M7::M15::M19::M21* v8 = v7_0->mutable_f_19();
  v8->set_f_0(0xb11609b);
  v7_0->set_f_13(p8requestM2S2.substr(134, 147));
  v7_0->set_f_8(p8requestM2S2.substr(147, 151));
  v7_0->set_f_5(fleetbench_rpc_P8_request_Message2::M7::M15::M19::E10_CONST_3);
  v7_0->set_f_7(0x1cfcfd303);
  v7_0->set_f_12(p8requestM2S2.substr(151, 165));
  v6->set_f_5(p8requestM2S2.substr(165, 172));
  v6->set_f_2(p8requestM2S2.substr(172, 182));
  fleetbench_rpc_P8_request_Message2::M2* v9_0 = message->mutable_f_15();
  v9_0->set_f_0(p8requestM2S2.substr(182, 185));
  v9_0->set_f_1(p8requestM2S2.substr(185, 202));
  fleetbench_rpc_P8_request_Message2::M4* v10_0 = message->mutable_f_17();
  v10_0->set_f_2(p8requestM2S2.substr(202, 233));
  v10_0->set_f_3(0x4e);
  message->set_f_6(p8requestM2S2.substr(233, 276));
}
inline void fleetbench_rpc_P8_request_Message2_Set_3(fleetbench_rpc_P8_request_Message2* message, std::string* s) {
  fleetbench_rpc_P8_request_Message2::M9* v0_0 = message->mutable_f_23();
  v0_0->set_f_0(fleetbench_rpc_P8_request_Message2::M9::E3_CONST_5);
  v0_0->set_f_1(0xc506b3d);
  message->set_f_2(false);
  fleetbench_rpc_P8_request_Message2::M3* v1 = message->mutable_f_16();
  v1->set_f_3(p8requestM2S3.substr(0, 8));
  v1->set_f_5(p8requestM2S3.substr(8, 17));
  v1->set_f_6(0x468517b);
  v1->set_f_7(0x5f);
  v1->set_f_2(0x67);
  v1->set_f_4(0xf);
  message->set_f_8(p8requestM2S3.substr(17, 18));
  fleetbench_rpc_P8_request_Message2::M11* v2 = message->mutable_f_25();
  fleetbench_rpc_P8_request_Message2::M11::M16* v3 = v2->mutable_f_4();
  fleetbench_rpc_P8_request_Message2::M11::M16::M18* v4 = v3->mutable_f_13();
  fleetbench_rpc_P8_request_Message2::M11::M16::M18::M20* v5_0 = v4->mutable_f_12();
  v5_0->set_f_0(true);
  v4->set_f_8(p8requestM2S3.substr(18, 44));
  v4->set_f_2(0x7202846d);
  fleetbench_rpc_P8_request_Message2::M11::M16::M18::M22* v6_0 = v4->mutable_f_13();
  v6_0->set_f_2(0x64);
  v6_0->set_f_1(fleetbench_rpc_P8_request_Message2::M11::M16::M18::M22::E11_CONST_5);
  fleetbench_rpc_P8_request_Message2::M11::M16::M18::M22* v6_1 = v4->mutable_f_13();
  v6_1->set_f_1(fleetbench_rpc_P8_request_Message2::M11::M16::M18::M22::E11_CONST_4);
  v6_1->set_f_0(p8requestM2S3.substr(44, 46));
  v6_1->set_f_2(0xb);
  v4->set_f_5(p8requestM2S3.substr(46, 77));
  v4->set_f_0(p8requestM2S3.substr(77, 83));
  v3->set_f_6(true);
  v3->set_f_8(0x2681d92ed);
  v3->set_f_0(0x3d6f662870b);
  v3->set_f_1(p8requestM2S3.substr(83, 93));
  v3->set_f_2(p8requestM2S3.substr(93, 98));
  v3->set_f_7(fleetbench_rpc_P8_request_Message2::M11::M16::E5_CONST_1);
  v2->set_f_0(p8requestM2S3.substr(98, 1129));
  message->set_f_1(false);
  fleetbench_rpc_P8_request_Message2::M7* v7_0 = message->mutable_f_21();
  v7_0->set_f_0(p8requestM2S3.substr(1129, 1131));
  fleetbench_rpc_P8_request_Message2::M7::M15* v8 = v7_0->mutable_f_3();
  fleetbench_rpc_P8_request_Message2::M7::M15::M19* v9_0 = v8->mutable_f_9();
  fleetbench_rpc_P8_request_Message2::M7::M15::M19::M21* v10 = v9_0->mutable_f_19();
  v10->set_f_0(0x25f7355c54b);
  v9_0->set_f_10(0x70);
  v9_0->set_f_2(0x7e);
  v9_0->set_f_5(fleetbench_rpc_P8_request_Message2::M7::M15::M19::E10_CONST_5);
  v9_0->set_f_6(p8requestM2S3.substr(1131, 1135));
  v9_0->set_f_3(p8requestM2S3.substr(1135, 2559));
  v9_0->set_f_9(0xd300f921e1f6);
  v9_0->set_f_7(0x4af93cdd2);
  v9_0->set_f_0(0x690);
  v9_0->set_f_8(p8requestM2S3.substr(2559, 2560));
  v9_0->set_f_12(p8requestM2S3.substr(2560, 2583));
  v9_0->set_f_11(0x7bcd909);
  v9_0->set_f_13(p8requestM2S3.substr(2583, 2584));
  fleetbench_rpc_P8_request_Message2::M7::M15::M19* v9_1 = v8->mutable_f_9();
  v9_1->set_f_9(0x27);
  v9_1->set_f_8(p8requestM2S3.substr(2584, 2592));
  v9_1->set_f_1(fleetbench_rpc_P8_request_Message2::M7::M15::M19::E9_CONST_1);
  v9_1->set_f_4(0x2c49557237c);
  v9_1->set_f_12(p8requestM2S3.substr(2592, 2667));
  v9_1->set_f_7(0x29e4c64dc98);
  fleetbench_rpc_P8_request_Message2::M7::M15::M19::M21* v11 = v9_1->mutable_f_19();
  (void)v11;  // Suppresses clang-tidy.
  v9_1->set_f_13(p8requestM2S3.substr(2667, 2674));
  v8->set_f_3(p8requestM2S3.substr(2674, 2692));
  v8->set_f_5(p8requestM2S3.substr(2692, 2707));
  v8->set_f_1(p8requestM2S3.substr(2707, 2737));
  v8->set_f_6(p8requestM2S3.substr(2737, 2755));
  v8->set_f_2(p8requestM2S3.substr(2755, 2761));
  fleetbench_rpc_P8_request_Message2::M7::M14* v12 = v7_0->mutable_f_2();
  v12->set_f_1(p8requestM2S3.substr(2761, 2784));
  fleetbench_rpc_P8_request_Message2::M7* v7_1 = message->mutable_f_21();
  fleetbench_rpc_P8_request_Message2::M7::M15* v13 = v7_1->mutable_f_3();
  v13->set_f_3(p8requestM2S3.substr(2784, 2790));
  v13->set_f_1(p8requestM2S3.substr(2790, 2822));
  fleetbench_rpc_P8_request_Message2::M7::M15::M19* v14_0 = v13->mutable_f_9();
  v14_0->set_f_4(0x37f11f086);
  v14_0->set_f_2(0x4c);
  v14_0->set_f_5(fleetbench_rpc_P8_request_Message2::M7::M15::M19::E10_CONST_2);
  v14_0->set_f_0(0x2e);
  v14_0->set_f_12(p8requestM2S3.substr(2822, 2884));
  v14_0->set_f_9(0x74b2786f4);
  v14_0->set_f_7(0x7d22869fa);
  fleetbench_rpc_P8_request_Message2::M7::M15::M19::M21* v15 = v14_0->mutable_f_19();
  v15->set_f_0(0x174a3c);
  v14_0->set_f_11(0xcedcc883);
  v14_0->set_f_6(p8requestM2S3.substr(2884, 2890));
  v14_0->set_f_3(p8requestM2S3.substr(2890, 2891));
  v14_0->set_f_13(p8requestM2S3.substr(2891, 2898));
  v13->set_f_5(p8requestM2S3.substr(2898, 2900));
  v7_1->set_f_0(p8requestM2S3.substr(2900, 2914));
  fleetbench_rpc_P8_request_Message2::M12* v16_0 = message->mutable_f_27();
  v16_0->set_f_0(p8requestM2S3.substr(2914, 2933));
  fleetbench_rpc_P8_request_Message2::M12* v16_1 = message->mutable_f_27();
  v16_1->set_f_1(0x4e);
  message->set_f_5(p8requestM2S3.substr(2933, 2968));
  message->set_f_4(p8requestM2S3.substr(2968, 2972));
  fleetbench_rpc_P8_request_Message2::M4* v17_0 = message->mutable_f_17();
  v17_0->set_f_4(p8requestM2S3.substr(2972, 2995));
  v17_0->set_f_8(p8requestM2S3.substr(2995, 3020));
  v17_0->set_f_2(p8requestM2S3.substr(3020, 3050));
  v17_0->set_f_3(0x1ecb);
  v17_0->set_f_7(p8requestM2S3.substr(3050, 3072));
  fleetbench_rpc_P8_request_Message2::M2* v18_0 = message->mutable_f_15();
  v18_0->set_f_0(p8requestM2S3.substr(3072, 3085));
  fleetbench_rpc_P8_request_Message2::M8* v19 = message->mutable_f_22();
  v19->set_f_6(0x19);
  v19->set_f_0(0x2f80e042d98);
  fleetbench_rpc_P8_request_Message2::M8::M17* v20 = v19->mutable_f_15();
  v20->set_f_15(0x2e3879eab28);
  v20->set_f_6(false);
  v20->set_f_10(0x1df463d75a378);
  v20->set_f_18(0x1f0a40);
  v20->set_f_21(true);
  v20->set_f_7(p8requestM2S3.substr(3085, 3114));
  v20->set_f_2(p8requestM2S3.substr(3114, 3148));
  v20->set_f_0(0x2c);
  v20->set_f_19(0xc52cc10);
  v20->set_f_17(p8requestM2S3.substr(3148, 3149));
  v20->set_f_8(0x5b);
  v20->set_f_13(0x1ef5089b12c);
  v20->set_f_9(p8requestM2S3.substr(3149, 3152));
  v20->set_f_4(0x18bd13362bf);
  v20->set_f_24(0x3a);
  v20->set_f_20(0x36d3d5b36e);
  v20->set_f_14(fleetbench_rpc_P8_request_Message2::M8::M17::E6_CONST_4);
  v20->set_f_1(p8requestM2S3.substr(3152, 3154));
  v19->set_f_5(p8requestM2S3.substr(3154, 3161));
  v19->set_f_7(p8requestM2S3.substr(3161, 3210));
  v19->set_f_4(fleetbench_rpc_P8_request_Message2::M8::E2_CONST_1);
  v19->set_f_2(fleetbench_rpc_P8_request_Message2::M8::E1_CONST_1);
  message->set_f_0(p8requestM2S3.substr(3210, 3224));
}
inline void fleetbench_rpc_P8_request_Message2_Set_4(fleetbench_rpc_P8_request_Message2* message, std::string* s) {
  fleetbench_rpc_P8_request_Message2::M11* v0 = message->mutable_f_25();
  v0->set_f_0(p8requestM2S4.substr(0, 5));
  fleetbench_rpc_P8_request_Message2::M11::M16* v1 = v0->mutable_f_4();
  v1->set_f_4(0x2bd8e2c3d9);
  v1->set_f_6(true);
  v1->set_f_3(p8requestM2S4.substr(5, 6));
  v1->set_f_7(fleetbench_rpc_P8_request_Message2::M11::M16::E5_CONST_2);
  v1->set_f_0(0xeb7f0fac6904);
  v1->set_f_5(p8requestM2S4.substr(6, 11));
  fleetbench_rpc_P8_request_Message2::M5* v2 = message->mutable_f_18();
  v2->set_f_1(0x292132c);
  v2->set_f_2(0x9ddea67);
  fleetbench_rpc_P8_request_Message2::M8* v3 = message->mutable_f_22();
  v3->set_f_9(true);
  v3->set_f_7(p8requestM2S4.substr(11, 26));
  v3->set_f_8(0x1f074d5b1ac72);
  v3->set_f_3(0x3f088bfabb7b53c7);
  v3->set_f_5(p8requestM2S4.substr(26, 29));
  v3->set_f_2(fleetbench_rpc_P8_request_Message2::M8::E1_CONST_5);
  v3->set_f_6(0x2c);
  v3->set_f_1(false);
  fleetbench_rpc_P8_request_Message2::M6* v4 = message->mutable_f_19();
  v4->set_f_2(0x6);
  v4->set_f_0(0x50);
  message->set_f_4(p8requestM2S4.substr(29, 32));
  fleetbench_rpc_P8_request_Message2::M1* v5 = message->mutable_f_14();
  v5->set_f_1(p8requestM2S4.substr(32, 62));
  v5->set_f_0(p8requestM2S4.substr(62, 106));
  message->set_f_3(p8requestM2S4.substr(106, 110));
  message->set_f_1(true);
  message->set_f_7(p8requestM2S4.substr(110, 128));
  message->set_f_6(p8requestM2S4.substr(128, 392));
  fleetbench_rpc_P8_request_Message2::M4* v6_0 = message->mutable_f_17();
  v6_0->set_f_6(0x53);
  v6_0->set_f_1(p8requestM2S4.substr(392, 393));
  v6_0->set_f_2(p8requestM2S4.substr(393, 396));
  v6_0->set_f_3(0x26);
  v6_0->set_f_4(p8requestM2S4.substr(396, 398));
  v6_0->set_f_8(p8requestM2S4.substr(398, 437));
  v6_0->set_f_0(0x2d356b4);
  v6_0->set_f_5(0x217119f9363);
  message->set_f_0(p8requestM2S4.substr(437, 451));
}
inline void fleetbench_rpc_P8_request_Message2_Set(const int i, fleetbench_rpc_P8_request_Message2* message, std::string* s) {
  switch (i) {
    case 0:
      fleetbench_rpc_P8_request_Message2_Set_1(message, s);
      break;
    case 1:
      fleetbench_rpc_P8_request_Message2_Set_2(message, s);
      break;
    case 2:
      fleetbench_rpc_P8_request_Message2_Set_3(message, s);
      break;
    case 3:
      fleetbench_rpc_P8_request_Message2_Set_4(message, s);
      break;
    default:
      break;
  }
}
}  // namespace fleetbench::rpc::P8::request::fleetbench_rpc_P8_request_Message2

#endif  // THIRD_PARTY_FLEETBENCH_RPC_PROTOS_P8_REQUEST_ACCESS_MESSAGE2_H_
