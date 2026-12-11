#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

source $SCRIPT_DIR/../common-top.sh
BUILD_FLAGS+=" --copt=-DFCFS_SKIP"
source $SCRIPT_DIR/../common-bottom.sh

cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/rpcperf_main .
