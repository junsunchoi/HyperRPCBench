#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

./shared-experiments-build.sh
#marshal -v build grpc-localhost-experiments.yaml
marshal -v build grpc-two-node-experiments.yaml

# have to open up the workload json and trim the experiments down to the ones that fit on the cluster
