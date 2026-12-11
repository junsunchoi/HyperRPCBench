#include "absl/flags/parse.h"
#include "absl/log/log.h"

#include "fleetbench/rpc/protos/combo.h"
#include "snappy.h"

int main(int argc, char** argv) {
  absl::ParseCommandLine(argc, argv);

  // share arena between all messages created
  google::protobuf::Arena arena;

  std::string s_(1 << 20, 'a');

  google::protobuf::MessageLite* inmsg;
  google::protobuf::MessageLite* outmsg;
  inmsg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
  outmsg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
  fleetbench::rpc::RequestMessage_Set("0", 0, 0, static_cast<fleetbench::rpc::RequestMessage*>(inmsg), &s_);

  std::string serstr;
  auto ser_start = std::chrono::steady_clock::now();
  inmsg->SerializeToString(&serstr);
  auto ser_end = std::chrono::steady_clock::now();
  LOG(INFO) << "SER: ns: " << std::chrono::duration_cast<std::chrono::nanoseconds> (ser_end - ser_start).count();
  LOG(INFO) << "SER: len: " << serstr.length();

  std::string compstr;
  auto comp_start = std::chrono::steady_clock::now();
  snappy::Compress(serstr.c_str(), serstr.length(), &compstr);
  auto comp_end = std::chrono::steady_clock::now();
  LOG(INFO) << "COMP: ns: " << std::chrono::duration_cast<std::chrono::nanoseconds> (comp_end - comp_start).count();
  LOG(INFO) << "COMP: len: " << compstr.length();

  std::string decompstr;
  auto decomp_start = std::chrono::steady_clock::now();
  snappy::Uncompress(compstr.c_str(), compstr.length(), &decompstr);
  auto decomp_end = std::chrono::steady_clock::now();
  LOG(INFO) << "DECOMP: ns: " << std::chrono::duration_cast<std::chrono::nanoseconds> (decomp_end - decomp_start).count();
  LOG(INFO) << "DECOMP: len: " << decompstr.length();

  auto deser_start = std::chrono::steady_clock::now();
  outmsg->ParseFromString(decompstr);
  auto deser_end = std::chrono::steady_clock::now();
  LOG(INFO) << "DESER: ns: " << std::chrono::duration_cast<std::chrono::nanoseconds> (deser_end - deser_start).count();

  return 0;
}
