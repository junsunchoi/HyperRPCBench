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

#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "absl/flags/flag.h"
#include "absl/log/log.h"
#include "absl/random/random.h"
#include "absl/status/status.h"
#include "absl/strings/ascii.h"
#include "absl/strings/match.h"
#include "absl/strings/numbers.h"
#include "absl/strings/str_cat.h"
#include "absl/strings/string_view.h"
#include "fleetbench/rpc/generator_process.h"
#include "fleetbench/rpc/grpc_client.h"
#include "fleetbench/rpc/grpc_server.h"
#include "fleetbench/rpc/util.h"
#include "fleetbench/rpc/loadhelper.h"
#include "include/grpcpp/security/server_credentials.h"
#include "include/grpcpp/server_builder.h"
#include "google/protobuf/text_format.h"

ABSL_FLAG(bool, grpc_tx_zerocopy, false,
          "Whether to enable gRPC TCP Tx Zerocopy");
ABSL_FLAG(int32_t, grpc_tx_zerocopy_threshold_bytes, 16 * 1024,
          "Only use gRPC TCP Tx Zerocopy for payloads > this size in bytes.");

namespace fleetbench::rpc {

namespace {

fleetbench::rpc::DistributionArgs ConstantDistribution(int32_t value) {
  fleetbench::rpc::DistributionArgs default_args;
  default_args.set_distribution(fleetbench::rpc::Constant::kName);
  default_args.set_constant_value(value);
  return default_args;
}

fleetbench::rpc::DistributionArgs DoParseDistributionArgs(
    absl::string_view dist_arg_spec, absl::string_view why,
    int32_t default_const_val) {
  fleetbench::rpc::DistributionArgs parsed;
  if (!fleetbench::rpc::ParseProto(&parsed, dist_arg_spec, why).ok()) {
    // Fallback to a constant distribution.
    // This means 0-byte sends/receives without delay.
    LOG(INFO) << "Using default constant distribution(" << default_const_val
              << ") for " << why;
    return ConstantDistribution(default_const_val);
  }
  return parsed;
}

fleetbench::rpc::DistributionArgs ParseDistributionArgs(
    absl::string_view dist_arg_spec, absl::string_view why,
    int32_t default_const_val) {
  fleetbench::rpc::DistributionArgs parsed =
      DoParseDistributionArgs(dist_arg_spec, why, default_const_val);
  std::string parsed_as_string;
  google::protobuf::TextFormat::PrintToString(parsed, &parsed_as_string);
  LOG(INFO) << "Parsed " << parsed_as_string << " for " << why;
  return parsed;
}

// Hosts that look like IPv6 address need to be wrapped in square brackets.
inline bool NeedsBrackets(absl::string_view host) {
  return !host.empty() && host[0] != '[' && absl::StrContains(host, ':');
}

std::string HostPortString(absl::string_view host, uint16_t port) {
  if (NeedsBrackets(host)) {
    return absl::StrCat("[", host, "]:", port);
  }
  return absl::StrCat(host, ":", port);
}

}  // namespace

std::unique_ptr<GRPCServer> CreateAndStartServer(
    std::vector<std::string> ports, bool compress,
    std::string logstats_output_path,
    std::string resp_delay_us_dist, absl::string_view program, bool use_simple_responses, size_t total_connections) {
  // First parse the distributions.
  fleetbench::rpc::DistributionArgs resp_delay_us_dist_args =
      ParseDistributionArgs(resp_delay_us_dist, "<Response delay distribution>",
                            0);

  grpc::ServerBuilder builder;

#if defined(USE_TLS)
  LOG(INFO) << "CreateAndStartServer: Loading key and chain";
  ::grpc::SslServerCredentialsOptions::PemKeyCertPair pemKeyCertPair;
  // taken from examples/cpp/auth/credentials/*
#if defined(USE_TLS_RISCV_PATHS)
  pemKeyCertPair.private_key = LoadStringFromFile("/root/localhost.key");
  pemKeyCertPair.cert_chain = LoadStringFromFile("/root/localhost.crt");
#else
  // relative to marshal-configs/<workload>-x86/ (where the x86 run scripts cd to)
  pemKeyCertPair.private_key = LoadStringFromFile("../tlscreds/localhost.key");
  pemKeyCertPair.cert_chain = LoadStringFromFile("../tlscreds/localhost.crt");
#endif
  ::grpc::SslServerCredentialsOptions sslOpts;
  sslOpts.pem_key_cert_pairs.push_back({pemKeyCertPair});
#endif

  if (compress) {
    builder.SetDefaultCompressionAlgorithm(GRPC_COMPRESS_GZIP);
  } else {
    builder.SetDefaultCompressionAlgorithm(GRPC_COMPRESS_NONE);
  }

  for (const auto& port_str : ports) {
    if (port_str.empty()) {
      continue;
    }
    int port;
    if (!absl::SimpleAtoi(absl::StripAsciiWhitespace(port_str), &port)) {
      LOG(ERROR) << "Cannot parse port " << port_str;
      continue;
    }

    builder.AddListeningPort(HostPortString("::", port),
#if defined(USE_TLS)
                             grpc::SslServerCredentials(sslOpts)
#else
                             grpc::InsecureServerCredentials()
#endif
                             );
  }

  LOG(INFO) << "CreateAndStartServer: Done creating listening ports";

  fleetbench::rpc::GRPCServerOptions opts;
  opts.tx_zerocopy = absl::GetFlag(FLAGS_grpc_tx_zerocopy);
  opts.tx_zerocopy_threshold_bytes =
      absl::GetFlag(FLAGS_grpc_tx_zerocopy_threshold_bytes);
  opts.total_connections = total_connections;

  LOG(INFO) << "CreateAndStartServer: Starting server";

  return StartGRPCServer(opts, logstats_output_path, resp_delay_us_dist_args,
                         &builder, use_simple_responses, program);
}

std::unique_ptr<GRPCClient> CreateAndStartClient(
    int32_t max_outstanding_rpcs, bool compress,
    bool skip_loopback, std::vector<std::string> peers, int32_t max_peers,
    int32_t connections_per_peer, std::string logstats_output_path,
    std::string req_delay_us_dist, absl::string_view program,
    std::function<bool()> keep_running) {
  // First parse the distributions.
  fleetbench::rpc::DistributionArgs req_delay_us_dist_args =
      ParseDistributionArgs(req_delay_us_dist,
                            "<Request/Inter-RPC delay distribution>", 0);

  std::shuffle(peers.begin(), peers.end(), absl::BitGen());
  if (max_peers > 0 && max_peers < peers.size()) {
    peers.resize(max_peers);
  }

  fleetbench::rpc::GRPCClientOptions client_opts;
  client_opts.max_outstanding_rpcs = max_outstanding_rpcs;
  client_opts.compress = compress;
  client_opts.peers = peers;
  client_opts.connections_per_peer = connections_per_peer;
  client_opts.skip_loopback = skip_loopback;
  client_opts.tx_zerocopy = absl::GetFlag(FLAGS_grpc_tx_zerocopy);
  client_opts.tx_zerocopy_threshold_bytes =
      absl::GetFlag(FLAGS_grpc_tx_zerocopy_threshold_bytes);

  return fleetbench::rpc::StartGRPCClient(client_opts, logstats_output_path,
                                          req_delay_us_dist_args, program,
                                          keep_running);
}

void Wait(std::unique_ptr<GRPCServer> server,
          std::unique_ptr<GRPCClient> client) {
  client->Wait();  // wait for all RPCs to be stopped sending
  server->Shutdown();
  server->Wait();  // wait for server completion
}

}  // namespace fleetbench::rpc
