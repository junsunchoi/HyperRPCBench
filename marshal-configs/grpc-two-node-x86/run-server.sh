#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

# server
# std::vector<std::string> ports, int32_t workers, bool compress,
# std::string logstats_output_path,
# std::string resp_delay_us_dist, absl::string_view program) {
export GRPC_VERBOSITY=DEBUG
mkdir -p $PWD/server
./rpcperf_main \
	--ports 50051 \
	--workers 1 \
	--compress \
	--logstats \
	--logstats_output_path $PWD/server \
	--seconds_to_run 20
