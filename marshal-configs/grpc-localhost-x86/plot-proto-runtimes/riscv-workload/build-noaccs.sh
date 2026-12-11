#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

source $SCRIPT_DIR/../../../common-top.sh
source $SCRIPT_DIR/../../../common-on-riscv.sh

BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET_SANS_COLON="protos_main_random_tput_new"
BAZEL_TARGET=":$BAZEL_TARGET_SANS_COLON"

BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build --verbose_failures //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)

cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/$BAZEL_TARGET_SANS_COLON overlay/root/
