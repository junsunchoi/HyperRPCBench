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

#include "fleetbench/rpc/rpc_counters.h"

#include <ios>
#include <string>
#include <unistd.h>

#include "absl/log/log.h"
#include "absl/strings/str_join.h"
#include "absl/strings/string_view.h"
#include "absl/synchronization/mutex.h"

namespace fleetbench::rpc {

RPCCounters::RPCCounters(absl::string_view filepath)
    : client_queries_(0), client_errors_(0), server_queries_(0) {
  if (filepath.empty()) {
    LOG(FATAL) << "No filepath provided";
  }
  fp = fopen(filepath.data(), "w");
  if (fp == NULL) {
    LOG(FATAL) << "Unable to open " << filepath << " for writing";
  }
  client_latency_.reserve(1024);
  fd = fileno(fp);
}

RPCCounters::~RPCCounters() {
  fprintf(fp, "%d,%d,%d\n", client_queries_, client_errors_, server_queries_);
  for (auto lat : client_latency_) {
    fprintf(fp, "%.2f\n", lat);
  }
  fsync(fd); // ensure it's put to disk
  fclose(fp);
}

void RPCCounters::ClientRPCComplete(double latency, bool is_ok) {
  absl::MutexLock l(&mtx_);
  ++client_queries_;
  if (!is_ok) ++client_errors_;
  client_latency_.push_back(latency);
  if (client_queries_ % 5 == 0) {
    fprintf(fp, "%d,%d,%d\n", client_queries_, client_errors_, server_queries_);
    for (auto lat : client_latency_) {
      fprintf(fp, "%.2f\n", lat);
    }
    fsync(fd); // ensure it's put to disk
    client_latency_.clear();
  }
}

void RPCCounters::ServerRPCComplete() {
  absl::MutexLock l(&mtx_);
  ++server_queries_;
}

}  // namespace fleetbench::rpc
