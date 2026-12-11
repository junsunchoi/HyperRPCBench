#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

source $SCRIPT_DIR/../common-top.sh
source $SCRIPT_DIR/../common-on-riscv.sh
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":single_proto"

BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)

cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/single_proto .
