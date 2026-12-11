#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

source $SCRIPT_DIR/../common-top.sh
BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
# BUILD_FLAGS+=" --copt=-DITH=2"
# BUILD_FLAGS+=" --copt=-DJTH=1"
# BUILD_FLAGS+=" --copt=-DKTH=2"

BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":protos_main"

BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build --verbose_failures //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)

$BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main
