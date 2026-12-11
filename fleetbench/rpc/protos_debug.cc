#include "fleetbench/rpc/protos/protolib.pb.h"

extern "C" {
#include "descriptor_printer.h"
}

using namespace protolib;

inline void fleetbench_rpc_P2_request_Message0_Set_1(fleetbench_rpc_P2_request_Message0* message, std::string* s) {
  message->add_f_0(0x7137379);
  message->set_f_7(s->substr(0, 7));
  message->set_f_9(s->substr(7, 200));
  message->set_f_3(s->substr(200, 210));
  fleetbench_rpc_P2_request_Message0::M1* v0_0 = message->mutable_f_32();
  v0_0->add_f_4(0x21cbf);
  v0_0->set_f_7(false);
  v0_0->add_f_6(s->substr(0, 6));
  v0_0->add_f_6(s->substr(0, 13));
  v0_0->set_f_5(0x5f6e31f6a);
  v0_0->set_f_2(0xd05341b73d530);
  fleetbench_rpc_P2_request_Message0::M1::M4* v1 = v0_0->mutable_f_41();
  v1->set_f_6(s->substr(210, 217));
  v1->set_f_1(s->substr(217, 228));
  v1->set_f_3(0x7e);
  v1->set_f_0(0x35);
  fleetbench_rpc_P2_request_Message0::M1::M4::M6* v2 = v1->mutable_f_50();
  v2->set_f_1(0xee1a007614e796);
  fleetbench_rpc_P2_request_Message0::M1::M4::M6::M7* v3 = v2->mutable_f_10();
  v3->set_f_4(s->substr(228, 234));
  v3->set_f_8(s->substr(234, 251));
  v3->set_f_2(0x95c0ff8f383e77);
  v3->set_f_0(0x42b5d67e3173ab87);
  v3->add_f_11(0x3db74);
  v3->set_f_10(true);
  v3->add_f_9(0x179880);
  v3->set_f_6(0x6c);
  fleetbench_rpc_P2_request_Message0::M1::M4::M6::M7::M8* v4_0 = v3->mutable_f_51();
  fleetbench_rpc_P2_request_Message0::M1::M4::M6::M7::M8::M10* v5 = v4_0->mutable_f_69();
  v5->set_f_1(0x637abc5);
  v5->set_f_0(0x54);
  v5->set_f_2(fleetbench_rpc_P2_request_Message0::M1::M4::M6::M7::M8::M10::E2_CONST_2);
  v4_0->set_f_1(0x64);
  v4_0->set_f_15(0x3efacae);
  v4_0->add_f_4(s->substr(0, 20));
  v4_0->set_f_10(0x110f3de1);
  v4_0->set_f_11(0x1d5f21e1e97d8d);
  v4_0->set_f_12(0x21afb72737e5b4);
  v4_0->set_f_3(0x47);
  v4_0->set_f_6(0x3a);
  v4_0->set_f_8(0x27);
  v4_0->set_f_16(s->substr(251, 297));
  v4_0->set_f_0(0x8d228f8);
  v4_0->set_f_9(s->substr(297, 299));
  v3->set_f_1(true);
  v1->set_f_2(0xfc67648);
  v1->set_f_10(0x1e);
  v1->set_f_8(s->substr(299, 329));
  v1->set_f_5(s->substr(329, 337));
  v1->set_f_7(fleetbench_rpc_P2_request_Message0::M1::M4::E1_CONST_4);
  v0_0->set_f_3(0x1d52fa38d57054);
  message->set_f_8(s->substr(337, 396));
  message->set_f_2(s->substr(396, 458));
  message->add_f_5(s->substr(0, 6));
  message->set_f_4(s->substr(458, 461));
}

inline void fleetbench_rpc_P6_request_Message1_Set_3(fleetbench_rpc_P6_request_Message1* message, std::string* s) {
  message->set_f_10(s->substr(0, 115));
  message->add_f_7(fleetbench_rpc_P6_request_Message1::E2_CONST_5); // rep
  message->set_f_4(s->substr(115, 141));
  message->set_f_2(0x4b270d5b);
  message->set_f_18(0x17f3445b);
  message->set_f_9(false);
  message->set_f_5(0x1beb6b);
  message->set_f_11(0x18c7347);
  message->set_f_13(0x465570d);
  message->set_f_19(s->substr(141, 142));
  message->add_f_3(s->substr(0, 4)); // rep
  message->add_f_3(s->substr(0, 2));
  message->add_f_3(s->substr(0, 86));
  message->add_f_3(s->substr(0, 17));
}

// 12 => key: field 2, LEN type
// 06 => length is 6
// 0a => key: field 1, LEN type
// 04 => length is 4
// 48 => key: field 9, VARINT type
// 72 => values (x3)
// 72
// 72
//
// 12 => key: field 2, LEN type
// 05 => length is 5
// 0a => key: field 1, LEN type
// 03 => length is 3
// 48 => key: field 9, VARINT type
// 72 => values (x2)
// 72

#define ACCEL_DESC(filename, msgtype) filename##_FriendStruct_##msgtype##_ACCEL_DESCRIPTORS::msgtype##_ACCEL_DESCRIPTORS
#define CREATE_MSG_PTR(filename, msgtype) \
  filename::msgtype* msg = google::protobuf::Arena::CreateMessage<filename::msgtype>(&arena); \
  const uint64_t* desc = ACCEL_DESC(filename, msgtype); \
  filename::msgtype* msg2 = google::protobuf::Arena::CreateMessage<filename::msgtype>(&arena); \
  const uint64_t* desc2 = ACCEL_DESC(filename, msgtype); \
  filename::msgtype* msg3 = google::protobuf::Arena::CreateMessage<filename::msgtype>(&arena); \
  const uint64_t* desc3 = ACCEL_DESC(filename, msgtype)

#ifdef RISCV
extern "C" {
#include "rerocc.h"
#include "proto_rocc.h"
#include "compress_rocc.h"
#include "helpers.h"
}
#endif

int main(int argc, char** argv) {
  GOOGLE_PROTOBUF_VERIFY_VERSION;
  google::protobuf::Arena arena;

  std::string s(500, 'a');
  CREATE_MSG_PTR(protolib, RequestMessage);
  // protolib::P6RequestMessage* msginner = msg->mutable_p6();
  // fleetbench_rpc_P6_request_Message1_Set_3(msginner->mutable_m_1(), &s);
  protolib::P2RequestMessage* msginner = msg->mutable_p2();
  fleetbench_rpc_P2_request_Message0_Set_1(msginner->mutable_m_0(), &s);
  print_desc(desc, reinterpret_cast<char*>(msg));

#ifdef RISCV

  // size_t tmp0;
  // uint8_t* compress_output_region = (uint8_t*)AllocAligned(32 << 10, &tmp0);// Allocate output buffer?
  // ForcePagedInOverride((void*)compress_output_region, tmp0, true);
  //
  // size_t tmp1;
  // uint8_t* decompress_output_region = (uint8_t*)AllocAligned(32 << 10, &tmp1);// Allocate output buffer?
  // ForcePagedInOverride((void*)decompress_output_region, tmp1, true);

  fflush(stderr);
  fflush(stdout);
  asm("addi x0, x1, 0");

  // rr_acquire_single(2, 8);
  // rr_set_opc(SNAPPY_COMP_OPCODE, 2);
  //
  // rr_acquire_single(3, 9);
  // rr_set_opc(SNAPPY_DECOMP_OPCODE, 3);

  rr_acquire_single(0, 6);
  rr_set_opc(PROTOACC_SER_OPCODE, 0);
  volatile uint8_t** output_buffer = AccelSetupAllocRegionSerializer(/*num_strs*/8, /*total_size*/32 << 10);

  rr_acquire_single(1, 4);
  rr_set_opc(PROTOACC_OPCODE, 1);
  AccelSetupFixedAllocRegion(/*total_size*/32 << 10);

  // printf("C0\n");

  AccelSerializeToString_Helper(desc, (void*)msg);
  volatile uint8_t* result = BlockOnSerializedValue(output_buffer, /*idx*/0);
  size_t ser_len = GetSerializedLength(output_buffer, /*idx*/0);
  std::string serstr((char*)result, ser_len);

  printf("C1: %ld\n", ser_len);

  // // double check
  // std::string serstr2;
  // msg->SerializeToString(&serstr2);
  // printf("C1aa: %ld\n", serstr2.size());
  // for (size_t i = 0; i < ser_len; ++i) {
  //   printf("%02x:%02x\n", serstr[i], serstr2[i]);
  //   printf("%02x\n", serstr[i]);
  // }
  // msg3->ParseFromString(serstr);
  //
  // printf("C1a\n");

  // size_t comp_size = SnappyCompress((uint8_t*)serstr.c_str(), serstr.length(), compress_output_region);
  // std::string compstr((char*)compress_output_region, comp_size);
  //
  // printf("C2: %ld\n", comp_size);
  //
  // size_t comp_len = GetSnappyDecompressSize((uint8_t*)compstr.c_str(), compstr.length()); // TODO: return from RTL?
  // SnappyDecompress((uint8_t*)compstr.c_str(), compstr.length(), decompress_output_region);
  // std::string decompstr((char*)decompress_output_region, comp_len);
  //
  // printf("C3: %ld\n", comp_len);
  //
  // // double check
  // msg3->ParseFromString(decompstr);
  // printf("C4\n");
#define decompstr (serstr)

  AccelParseFromString_Helper(desc2, msg2, decompstr.c_str(), decompstr.length());
  BlockOnDeserialization();
#endif

  printf("Success\n");

  return 0;
}
