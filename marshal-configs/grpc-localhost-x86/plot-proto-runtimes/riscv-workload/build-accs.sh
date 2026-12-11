#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR


./../../../clean-all.sh
source $SCRIPT_DIR/../../../common-top.sh
source $SCRIPT_DIR/../../../common-on-riscv.sh

BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET_SANS_COLON="test_all_proto_runtimes"
BAZEL_TARGET=":$BAZEL_TARGET_SANS_COLON"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
BUILD_FLAGS+=" --copt=-DUSE_ENCRYPT_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECRYPT_ACC"
BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"

BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build --verbose_failures //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)

cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/$BAZEL_TARGET_SANS_COLON overlay/root/
