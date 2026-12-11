#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

source $SCRIPT_DIR/../common-top.sh
source $SCRIPT_DIR/../common-on-riscv.sh
BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
BUILD_FLAGS+=" --copt=-DUSE_ENCRYPT_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECRYPT_ACC"

BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":encrypt_test"

BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)

cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/encrypt_test overlay/root/
