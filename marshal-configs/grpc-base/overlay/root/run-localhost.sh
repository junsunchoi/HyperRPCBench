#!/bin/bash

set -ex

# TODO: programmatically update this
date -s "Thu 24 Oct 2024 11:12:09 AM PDT"
export GRPC_SSL_CIPHER_SUITES="TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA256"

export GRPC_VERBOSITY=DEBUG
/usr/bin/firesim-start-trigger
mkdir -p /root/results/${1}
/root/${1} \
	--noskip_loopback \
	--compress \
	--connections_per_peer 4 \
	--peers "localhost:20000" \
	--logstats \
	--logstats_output_path /root/results/${1} \
	--seconds_to_run 3
/usr/bin/firesim-end-trigger

cat /root/results/${1}/client.txt
cat /root/results/${1}/server.txt
