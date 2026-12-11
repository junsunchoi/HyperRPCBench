#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

# TODO: inf. loop when seconds_to_run is -1

# client
# int32_t max_outstanding_rpcs, bool compress,
#    bool skip_loopback, std::vector<std::string> peers, int32_t max_peers,
#    int32_t connections_per_peer, std::string logstats_output_path,
#    std::string req_delay_us_dist, absl::string_view program,
#    std::function<bool()> keep_running) {
#
# usage: SERVER_IP=<server ip> ./run-client.sh
: ${SERVER_IP:?set SERVER_IP to the server machine IP}

export GRPC_VERBOSITY=DEBUG
mkdir -p $PWD/client
./rpcperf_main \
	--max_outstanding_rpcs 1 \
	--compress \
	--noskip_loopback \
        --peers "${SERVER_IP}:50051" \
	--connections_per_peer 1 \
	--logstats \
	--logstats_output_path $PWD/client \
	--seconds_to_run 10
