#!/bin/bash

set -ex

# TODO: programmatically update this
date -s "Thu 24 Oct 2024 11:12:09 AM PDT"
export GRPC_SSL_CIPHER_SUITES="TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA256"

# compress should be equal to client
# seconds_to_run is basically infinite (only keeping stats on client-side)
# termination should happen by client powering off, then causing networked node to terminate
mkdir -p /root/server
/usr/bin/firesim-start-trigger
/root/rpcperf_main \
	--compress \
	--ports "50051" \
	--workers 1 \
	--logstats \
	--logstats_output_path /root/server \
	--seconds_to_run 100000
/usr/bin/firesim-end-trigger
