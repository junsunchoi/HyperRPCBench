// Copyright 2024 The Fleetbench Authors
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

#include "fleetbench/rpc/grpc_server.h"

#include <chrono>  // NOLINT
#include <cstddef>
#include <memory>
#include <utility>
#include <random>
#include <algorithm>

#include "absl/hash/hash.h"
#include "absl/log/check.h"
#include "absl/strings/str_cat.h"
#include "absl/strings/string_view.h"
#include "absl/time/clock.h"
#include "absl/time/time.h"
#include "fleetbench/rpc/fleetbenchservice.grpc.pb.h"
#include "fleetbench/rpc/generator_process.h"
#include "fleetbench/rpc/protos/combo.h"
#include "fleetbench/rpc/rpc_counters.h"
#include "include/grpc/grpc.h"
#include "include/grpcpp/server_builder.h"
#include "include/grpcpp/server_context.h"
#include "include/grpcpp/support/server_callback.h"
#include "include/grpcpp/support/status.h"
#if defined(USE_PROTO_DES_ACC) || defined(USE_PROTO_SER_ACC)
extern "C" {
#include "proto_rocc.h"
#include "rerocc_scheduler.h"
}
#endif
#if defined(USE_COMPRESS_ACC) || defined(USE_DECOMPRESS_ACC)
extern "C" {
#include "compress_rocc.h"
#include "rerocc_scheduler.h"
}
#endif
extern "C" {
#include "rerocc_scheduler.h"
}


namespace fleetbench::rpc {

namespace {

class PerfCallback final
    : public fleetbench::rpc::FleetBenchPerf::CallbackService {
 public:
  explicit PerfCallback(GRPCServer* server) : server_(server) {}
  ~PerfCallback() override = default;

  // on the server, the objects these point to are controlled by the grpc server code
  // normally they are just normally created objects that go out of scope after the func ends
  // if using an arena the memory that they use isn't deallocated when the go out-of-scope
  //
  // todo: make both the request/response managed by the server call be allocated from an arena
  //
  //
  // the response msg is easy... make it arena then make the Buffer call just increment through which to use
  //   shuffle in the constructor
  //
  // the request msg make it arena too then when the request is deserialized it will use the HW arena assigned
  ::grpc::ServerUnaryReactor* Message(
      ::grpc::CallbackServerContext* context,
      const fleetbench::rpc::RequestMessage* request,
      fleetbench::rpc::ResponseMessage* response) override {
    // TODO: chance that the request object that is alloc'ed by grpc "free's the data" put inside...

    //LOG(INFO) << "Filled proto from TID: " << std::hash<std::thread::id>{}(std::this_thread::get_id());
    // request ptr is created by the grpc code whereas the resp. is given by us
    // hopefully this does a move constructor
    *response = *server_->Buffer();
    response->SetUniqueId(server_->Buffer()->GetUniqueId());
    //LOG(INFO) << response->GetUniqueId() << " " << server_->Buffer()->GetUniqueId();

    // Wait before the response if configured.
    server_->Delay();

    auto* reactor = context->DefaultReactor();
    reactor->Finish(::grpc::Status::OK);
    auto cntr = server_->GetStatsCounters();
    if (cntr) cntr->ServerRPCComplete();
    return reactor;
  }

 private:
  GRPCServer* const server_;
};

// NOTE: similar to fleetbench/proto/lifecycle.h
const int kMaxValueStringSize = 4 << 20; // larger breaks RISC-V sim

}  // namespace

GRPCServer::GRPCServer(const GRPCServerOptions& opts, DelayProcess delay_type,
                       std::unique_ptr<RandomDistribution> delay_dist,
                       absl::string_view program, bool use_simple_responses)
    : opts_(opts),
      s_(kMaxValueStringSize, 'a'),
      delay_type_(delay_type),
      delay_dist_(std::move(delay_dist)),
      program_(program),
      callback_service_(new PerfCallback(this)) {

  srand(67890); // init random number (constant for now)

  LOG(INFO) << "GRPCServer: Creating '" << program_ << "' response messages. Override to use simple?: " << use_simple_responses;

  // Must be random vector of response messages (since this is shared across threads)
  if (use_simple_responses && program_ != "Minimal") {
    for (size_t i = 0; i < opts_.total_connections; ++i) {
      // even though this msg is "alloc" by an arena, in practice this arena memory is held by the HW/acc
      // this just tells the msg to not deallocate any memory that it's supposed to have when destroyed
      fleetbench::rpc::ResponseMessage* msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena);
      fleetbench::rpc::SimpleResponseMessage_Set(program_, 0, 0, msg, &s_);
      message_buffers_.push_back(msg);
    }
  } else {
    // use top-programs to send random RPC responses.
    // for all programs, create N protos with M different fills (i.e. 10 programs * N protos * M fills worth of messages).
    // this pool is shared across all threads.
    // expectation is that some of these messages will be contended, some will be cached.
    // duplication factor is to have some messages be unique/cached (chosen to be arb).
    const size_t duplication_factor = 2;

    if (program_ == "All") {
      for (auto const& pair : *fleetbench::rpc::kPrograms) {
        if (pair.first != "Fleet" && pair.first != "Minimal") {
          for (size_t j = 0; j < fleetbench::rpc::kMaxMessagesPerProgram; j++) {
            for (size_t k = 0; k < fleetbench::rpc::kMaxSettersPerMessage; k++) {
              for (size_t l = 0; l < duplication_factor; l++) {
                //LOG(INFO) << "Filling with '" << pair.first << "' M" << j << " F" << k;
                // even though this msg is "alloc" by an arena, in practice this arena memory is held by the HW/acc
                // this just tells the msg to not deallocate any memory that it's supposed to have when destroyed
                fleetbench::rpc::ResponseMessage* msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena);
                fleetbench::rpc::ResponseMessage_Set(pair.first, j, k, msg, &s_);
                message_buffers_.push_back(msg);
              }
            }
          }
        }
      }
    } else {
      // this is a specific program, so fill the pool from only that program.
      for (size_t j = 0; j < fleetbench::rpc::kMaxMessagesPerProgram; j++) {
        for (size_t k = 0; k < fleetbench::rpc::kMaxSettersPerMessage; k++) {
          for (size_t l = 0; l < duplication_factor; l++) {
            // even though this msg is "alloc" by an arena, in practice this arena memory is held by the HW/acc
            // this just tells the msg to not deallocate any memory that it's supposed to have when destroyed
            fleetbench::rpc::ResponseMessage* msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena);
            fleetbench::rpc::ResponseMessage_Set(program_, j, k, msg, &s_);
            message_buffers_.push_back(msg);
          }
        }
      }
    }

    // Seed the random number generator
    std::mt19937 generator(1234);

    // Shuffle the vector
    std::shuffle(message_buffers_.begin(), message_buffers_.end(), generator);

    // Fill stats
    size_t max_id = GetLargestId();
    for (size_t i = 0; i < message_buffers_.size(); i++) {
      uint64_t size = message_buffers_[i]->ByteSizeLong();

      std::string serstr;
      size_t duration;
      for (size_t j = 0; j < 10; ++j) {
        auto t0 = std::chrono::steady_clock::now();
        message_buffers_[i]->SerializeToString(&serstr);
        auto t1 = std::chrono::steady_clock::now();
        duration = std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();
      }
      auto msgtmp = google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena);
      msgtmp->ParseFromString(serstr);
      message_buffers_[i]->SetUniqueId(i + max_id); // needs to be non-clashing w/ client
      FillPreSerializedData(message_buffers_[i]->GetUniqueId(), (uint8_t*)serstr.c_str(), serstr.length(), duration);
      //SetTputSer(message_buffers_[i]->GetAccelDescriptor(), duration/size);
      SchedSetEstimatedCPUTput(message_buffers_[i]->GetUniqueId(), size, duration);
    }
  }

  LOG(INFO) << "GRPCServer: Done creating response messages";

  init_scheduler();

#if defined(USE_PROTO_DES_ACC) || defined(USE_PROTO_SER_ACC)
  LOG(INFO) << "GRPCServer: Creating proto arenas";
  // per connection create it's own arena that the accelerator can play with
  for (size_t i = 0; i < opts.total_connections; ++i) {
    volatile uint8_t** spr; // string ptr region
    volatile uint8_t* sdr; // string data region
    // max size empirically gotten from max(msg.ByteSizeLong()) (don't recalc here for time)
    // doubling to be safe
    // also mlocks this area (since we know the ptr and the size)
    SerCreateArenas(/*total # protos*/1, /*max ser. size*/84212 * 2, &spr, &sdr);
    // HACKY: have the scheduler track the buffers s.t. you can init the buffers globally
    PassSerInfoToScheduler(spr, sdr);
    // HACKY: don't need to "free" since they will be free'd on process terminate

    volatile uint8_t* far; // fixed alloc region
    volatile uint8_t* aar; // array alloc region
    DeserCreateArenas(84212 * 2, &far, &aar); // assuming max size of things is same as ser
    PassDeserInfoToScheduler(far, aar);
  }
#endif

  //LOG(INFO) << "GRPCServer: Done";
}

void GRPCServer::StartCallback(grpc::ServerBuilder* builder) {
  builder->RegisterService(callback_service_.get());
  server_ = builder->BuildAndStart();
}

void GRPCServer::Start(absl::string_view filepath,
                       grpc::ServerBuilder* builder) {
  if (!filepath.empty()) {
    stats_counters_ =
        std::make_shared<RPCCounters>(absl::StrCat(filepath, "/server.txt"));
  }
  StartCallback(builder);
}

fleetbench::rpc::ResponseMessage* GRPCServer::Buffer() {
 absl::MutexLock l(&resp_msg_buf_mtx_);
 auto buf = message_buffers_[alloc_resp_message_buffer_idx_ % message_buffers_.size()];
 ++alloc_resp_message_buffer_idx_;
 return buf;
}

void GRPCServer::Delay() {
  if (delay_type_ == DelayProcess::RANDOM_DELAY) {
    int usec = delay_dist_->sample();
    usec = usec < 0 ? 0 : usec;
    absl::SleepFor(absl::Microseconds(usec));
  }
}

std::shared_ptr<RPCCounters> GRPCServer::GetStatsCounters() {
  return stats_counters_;
}

void GRPCServer::Wait() { server_->Wait(); }

void GRPCServer::Shutdown() {
  server_->Shutdown(
      std::chrono::system_clock::now());  // using absl::Now() fails
}

std::unique_ptr<GRPCServer> StartGRPCServer(
    const GRPCServerOptions& opts, absl::string_view filepath,
    const DistributionArgs& resp_delay_us_dist_args,
    grpc::ServerBuilder* builder,
    bool use_simple_responses,
    absl::string_view program) {
  // Enable TCP Tx Zerocopy if requested for server.
  if (opts.tx_zerocopy) {
    builder->AddChannelArgument(GRPC_ARG_TCP_TX_ZEROCOPY_ENABLED, 1);
    const int tx_zerocopy_threshold = opts.tx_zerocopy_threshold_bytes;
    CHECK_GE(tx_zerocopy_threshold, 0);
    builder->AddChannelArgument(GRPC_ARG_TCP_TX_ZEROCOPY_SEND_BYTES_THRESHOLD,
                                tx_zerocopy_threshold);
  }

  auto resp_delay_dist =
      GetDistribution(resp_delay_us_dist_args, "resp_delay_usec");
  bool no_delay = resp_delay_dist->clamp_value() == 0;
  if (no_delay) {
    auto server = std::make_unique<GRPCServer>(opts, DelayProcess::NO_DELAY,
                                               nullptr, program, use_simple_responses);
    server->Start(filepath, builder);
    return server;
  } else {
    auto server = std::make_unique<GRPCServer>(
        opts, DelayProcess::RANDOM_DELAY, std::move(resp_delay_dist), program, use_simple_responses);
    server->Start(filepath, builder);
    return server;
  }
}

}  // namespace fleetbench::rpc
