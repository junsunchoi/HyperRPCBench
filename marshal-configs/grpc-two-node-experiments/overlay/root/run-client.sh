#!/bin/bash

set -ex

# TODO: programmatically update this
date -s "Thu 24 Oct 2024 11:12:09 AM PDT"
export GRPC_SSL_CIPHER_SUITES="TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA256"

ifconfig

# expects server to be on firesim simulation 0 (of 0,1) (assigned IP of *.*.*.2)
export GRPC_VERBOSITY=DEBUG
sleep 1
mkdir -p /root/results/${1}/client
/usr/bin/firesim-start-trigger
/root/${1} \
	--compress \
	--noskip_loopback \
	--peers "${2}:50051" \
	--connections_per_peer 1 \
	--logstats \
	--logstats_output_path /root/results/${1}/client \
	--seconds_to_run 3
/usr/bin/firesim-end-trigger
