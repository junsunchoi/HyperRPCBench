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

#include "fleetbench/rpc/grpc_client.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <utility>

#include "absl/log/check.h"
#include "absl/log/log.h"
#include "absl/strings/match.h"
#include "absl/strings/str_cat.h"
#include "absl/strings/string_view.h"
#include "absl/synchronization/mutex.h"
#include "absl/time/clock.h"
#include "absl/time/time.h"
#include "fleetbench/rpc/fleetbenchservice.grpc.pb.h"
#include "fleetbench/rpc/generator_process.h"
#include "fleetbench/rpc/protos/combo.h"
#include "fleetbench/rpc/rpc_counters.h"
#include "fleetbench/rpc/loadhelper.h"
#include "include/grpc/grpc.h"
#include "include/grpcpp/client_context.h"
#include "include/grpcpp/create_channel.h"
#include "include/grpcpp/support/channel_arguments.h"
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
extern "C" {
#include "hacks.h"
}


namespace fleetbench::rpc {

namespace {

// NOTE: similar to fleetbench/proto/lifecycle.h
const int kMaxValueStringSize = 4 << 20; // larger breaks RISC-V sim
}  // namespace

void GRPCClient::SendOneRPC(GRPCClientStubBuffer* sb, size_t i) {
  auto* client_rpc = new GRPCClientRPC();
  client_rpc->stub_buf = sb;
  // rpc request msg ptr is used to serialize the message *but isn't modified in grpc*
  // this thread will serialize the message
  // since each thread is given an unique rpc request msg (ptr) and response msg (ptr) it is safe to serialize w/o thread safety issues
  // and deserialize into these ptrs
  size_t rnum = rand();
  client_rpc->request = sb->req_bufs[rnum % sb->req_bufs.size()];
  client_rpc->response = sb->resp_bufs[i];
  client_rpc->start = absl::Now();

  // here the response is a heap allocated object that is deleted after a response is given.
  // what is the delete doing... deleting a pointer to data that it doesn't own?
  // how to say this is an arena pointer... but the arena isn't the one managed by SW (but by HW)?
  // just want the response to be an HW arena
  sb->stub->async()->Message(
      &client_rpc->ctx, client_rpc->request, client_rpc->response,
      [this, client_rpc, i](grpc::Status s) {
        double latency = absl::FDivDuration((absl::Now() - client_rpc->start),
                                            absl::Microseconds(1));

        if (stats_counters_) {
          if (keep_running_() && !s.ok())
            LOG(INFO) << "ERROR: " << s.error_message();
          stats_counters_->ClientRPCComplete(latency,
                                             /*is_ok=*/s.ok());
        }
        GRPCClientStubBuffer* stub_buf = client_rpc->stub_buf;
        // Ensure client context is deleted before marking that we are done.
        // Otherwise we could race with the main thread shutting down and
        // destroying the stub.
        delete client_rpc;

        // Wait before the next send if configured.
        Delay();
        if (keep_running_()) {
          SendOneRPC(stub_buf, i);
        } else {
          MarkRPCStreamDone();
        }
      });
}

GRPCClient::GRPCClient(const GRPCClientOptions& opts,
                       absl::string_view filepath, DelayProcess delay_type,
                       std::unique_ptr<RandomDistribution> delay_dist,
                       absl::string_view program,
                       std::function<bool()> keep_running)
    : opts_(opts),
      delay_type_(delay_type),
      delay_dist_(std::move(delay_dist)),
      program_(program),
      keep_running_(keep_running),
      s_(kMaxValueStringSize, 'a'),
      inflight_rpcs_count_(0) {
  ::grpc::ChannelArguments channel_args;

  // // no need to set the server-side args since the server can send arg. amounts of data
  // channel_args.SetMaxReceiveMessageSize(1UL << 30);
  // channel_args.SetMaxSendMessageSize(1UL << 30);

  // Enable TCP Tx Zerocopy if requested for client.
  if (opts.tx_zerocopy) {
    channel_args.SetInt(GRPC_ARG_TCP_TX_ZEROCOPY_ENABLED, 1);
    const int tx_zerocopy_threshold = opts.tx_zerocopy_threshold_bytes;
    CHECK_GE(tx_zerocopy_threshold, 0);
    channel_args.SetInt(GRPC_ARG_TCP_TX_ZEROCOPY_SEND_BYTES_THRESHOLD,
                        tx_zerocopy_threshold);
  }
#if defined(USE_TLS)
  channel_args.SetSslTargetNameOverride("localhost");
#endif

  if (opts.compress) {
    channel_args.SetCompressionAlgorithm(GRPC_COMPRESS_GZIP);
  } else {
    channel_args.SetCompressionAlgorithm(GRPC_COMPRESS_NONE);
  }

  // this is also max num of threads
  // this * max_outstanding_rpcs is number of unique rpcs
  size_t total_connections = opts_.peers.size() * opts_.connections_per_peer;
  size_t total_unique_rpcs = total_connections * opts_.max_outstanding_rpcs;

  srand(12345); // init random number (constant for now)

  // use top-programs to send random RPC requests.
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
              fleetbench::rpc::RequestMessage* msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
              fleetbench::rpc::RequestMessage_Set(pair.first, j, k, msg, &s_);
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
          fleetbench::rpc::RequestMessage* msg = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
          fleetbench::rpc::RequestMessage_Set(program_, j, k, msg, &s_);
          message_buffers_.push_back(msg);
        }
      }
    }
  }

  // unique location for rpcs to deserialize into, this needs to be unique to avoid deserialization into same pointer
  for (size_t i = 0; i < total_unique_rpcs; ++i) {
    response_message_buffers_.push_back(google::protobuf::Arena::CreateMessage<fleetbench::rpc::ResponseMessage>(&arena));
  }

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
    auto msgtmp = google::protobuf::Arena::CreateMessage<fleetbench::rpc::RequestMessage>(&arena);
    msgtmp->ParseFromString(serstr);
    message_buffers_[i]->SetUniqueId(i/*hasher(serstr)*/);
    FillPreSerializedData(message_buffers_[i]->GetUniqueId(), (uint8_t*)serstr.c_str(), serstr.length(), duration);
    assert(serstr.length() == size);
    //SetTputSer(message_buffers_[i]->GetAccelDescriptor(), duration/size);
    SchedSetEstimatedCPUTput(message_buffers_[i]->GetUniqueId(), size, duration);
  }

  LOG(INFO) << "GRPCClient: Done creating request messages (and response buffers)";

  init_scheduler();


#if defined(USE_PROTO_DES_ACC) || defined(USE_PROTO_SER_ACC)
  LOG(INFO) << "GRPCClient: Creating proto arenas";
  // per connection create it's own arena that the accelerator can play with
  for (size_t i = 0; i < total_connections; ++i) {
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

#if defined(USE_TLS)
  LOG(INFO) << "GRPCClient: Loading certs";
  ::grpc::SslCredentialsOptions sslOpts;
  // taken from examples/cpp/auth/credentials/*
#if defined(USE_TLS_RISCV_PATHS)
  sslOpts.pem_root_certs = LoadStringFromFile("/root/root.crt");
#else
  // relative to marshal-configs/<workload>-x86/ (where the x86 run scripts cd to)
  sslOpts.pem_root_certs = LoadStringFromFile("../tlscreds/root.crt");  
#endif
#endif

  size_t conn_used = 0;
  for (const auto& peer : opts_.peers) {
    // TODO: more robust localhost matching
    if (peer.empty() ||
        (opts_.skip_loopback && absl::StrContains(peer, "localhost"))) {
      continue;
    }
    size_t start_conn = conn_used;
    for (int32_t i = 0; i < opts_.connections_per_peer; ++i) {
      std::vector<fleetbench::rpc::ResponseMessage*> resp_buffers;
      for (size_t j = 0; j < opts_.max_outstanding_rpcs; ++j) {
        //LOG(INFO) << "Filled resp of conn:" << conn_used << " with idx:" << conn_used*opts_.max_outstanding_rpcs + j;
        resp_buffers.push_back(response_message_buffers_[conn_used*opts_.max_outstanding_rpcs + j]);
      }
      std::shared_ptr<::grpc::Channel> channel = ::grpc::CreateCustomChannel(
          peer,
#if defined(USE_TLS)
          ::grpc::SslCredentials(sslOpts),
#else
          ::grpc::InsecureChannelCredentials(),
#endif
          channel_args);
      stub_bufs_.push_back(
          {.stub = fleetbench::rpc::FleetBenchPerf::NewStub(channel),
           .req_bufs = message_buffers_,
           .resp_bufs = resp_buffers, // copied (but fine since inner ptrs shoudl be correct)
        });
      ++conn_used;
    }
    LOG(INFO) << "GRPCClient: Connected " << peer << " connections #" << start_conn << "-#" << conn_used - 1;
  }

  if (!filepath.empty()) {
    stats_counters_ =
        std::make_unique<RPCCounters>(absl::StrCat(filepath, "/client.txt"));
  }

  LOG(INFO) << "GRPCClient: Starting RPC streams (" << opts_.max_outstanding_rpcs << " RPCs per connection (" << stub_bufs_.size() << " connections))";
  for (int j = 0; j < opts_.max_outstanding_rpcs; ++j) {
    for (auto& sb : stub_bufs_) {
      if (keep_running_()) {
        absl::MutexLock l(&inflight_rpcs_mtx_);
        SendOneRPC(&sb, j);
        inflight_rpcs_count_++;
      }
    }
  }
}

void GRPCClient::Wait() {
  inflight_rpcs_mtx_.LockWhen(absl::Condition(
      +[](uint64_t* count) { return *count == 0; }, &inflight_rpcs_count_));
  inflight_rpcs_mtx_.Unlock();
}

//fleetbench::rpc::ResponseMessage* GRPCClient::GiveResponsePointer() {
//  absl::MutexLock l(&resp_msg_buf_mtx_);
//  auto buf = response_message_buffers_[alloc_resp_message_buffer_idx_];
//  ++alloc_resp_message_buffer_idx_;
//  return buf;
//}

void GRPCClient::MarkRPCStreamDone() {
  absl::MutexLock l(&inflight_rpcs_mtx_);
  --inflight_rpcs_count_;
}

void GRPCClient::Delay() {
  if (delay_type_ == DelayProcess::RANDOM_DELAY) {
    int usec = delay_dist_->sample();
    usec = usec < 0 ? 0 : usec;
    absl::SleepFor(absl::Microseconds(usec));
  }
}

std::unique_ptr<GRPCClient> StartGRPCClient(
    const GRPCClientOptions& opts, absl::string_view filepath,
    const DistributionArgs& req_delay_us_dist_args, absl::string_view program,
    std::function<bool()> keep_running) {
  auto req_delay_dist =
      GetDistribution(req_delay_us_dist_args, "req_delay_usec");
  bool no_delay = req_delay_dist->clamp_value() == 0;
  if (no_delay) {
    return std::make_unique<GRPCClient>(opts, filepath, DelayProcess::NO_DELAY,
                                        nullptr, program,
                                        std::move(keep_running));
  } else {
    return std::make_unique<GRPCClient>(
        opts, filepath, DelayProcess::RANDOM_DELAY, std::move(req_delay_dist),
        program, keep_running);
  }
}
}  // namespace fleetbench::rpc
