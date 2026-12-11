#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
# BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_ENCRYPT_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_DECRYPT_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
#
# BAZEL_BUILD_PATH="fleetbench/rpc"
# BAZEL_TARGET=":protos_main"
#
# BAZEL="bazel $STARTUP_FLAGS"
# $BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
# BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_accel

# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
# BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"
#
# BAZEL_BUILD_PATH="fleetbench/rpc"
# BAZEL_TARGET=":protos_main"
#
# BAZEL="bazel $STARTUP_FLAGS"
# $BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
# BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_compaccel

# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
# BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
# BUILD_FLAGS+=" --copt=-DSKIP_COMPRESS"
#
# BAZEL_BUILD_PATH="fleetbench/rpc"
# BAZEL_TARGET=":protos_main"
#
# BAZEL="bazel $STARTUP_FLAGS"
# $BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
# BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_protoaccel

# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
#
# BAZEL_BUILD_PATH="fleetbench/rpc"
# BAZEL_TARGET=":protos_main"
#
# BAZEL="bazel $STARTUP_FLAGS"
# $BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
# BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_noaccel
#
# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
# BUILD_FLAGS+=" --copt=-DUSE_ENCRYPT_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_DECRYPT_ACC"
#
# BAZEL_BUILD_PATH="fleetbench/rpc"
# BAZEL_TARGET=":encrypt_test"
#
# BAZEL="bazel $STARTUP_FLAGS"
# $BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
# BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/encrypt_test overlay/root/encrypt_test_accel
#
# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
#
# BAZEL_BUILD_PATH="fleetbench/rpc"
# BAZEL_TARGET=":encrypt_test"
#
# BAZEL="bazel $STARTUP_FLAGS"
# $BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
# BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
#
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/encrypt_test overlay/root/encrypt_test_noaccel

source $SCRIPT_DIR/../common-top.sh
source $SCRIPT_DIR/../common-on-riscv.sh
BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DITH=2"
BUILD_FLAGS+=" --copt=-DJTH=0"
BUILD_FLAGS+=" --copt=-DKTH=3"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":protos_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_protoaccel_0

source $SCRIPT_DIR/../common-top.sh
source $SCRIPT_DIR/../common-on-riscv.sh
BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DITH=2"
BUILD_FLAGS+=" --copt=-DJTH=2"
BUILD_FLAGS+=" --copt=-DKTH=1"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":protos_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_protoaccel_1

source $SCRIPT_DIR/../common-top.sh
source $SCRIPT_DIR/../common-on-riscv.sh
BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DITH=4"
BUILD_FLAGS+=" --copt=-DJTH=0"
BUILD_FLAGS+=" --copt=-DKTH=3"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":protos_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_protoaccel_2

source $SCRIPT_DIR/../common-top.sh
source $SCRIPT_DIR/../common-on-riscv.sh
BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DITH=5"
BUILD_FLAGS+=" --copt=-DJTH=1"
BUILD_FLAGS+=" --copt=-DKTH=0"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":protos_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_protoaccel_3

source $SCRIPT_DIR/../common-top.sh
source $SCRIPT_DIR/../common-on-riscv.sh
BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DITH=5"
BUILD_FLAGS+=" --copt=-DJTH=2"
BUILD_FLAGS+=" --copt=-DKTH=0"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":protos_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_protoaccel_4

source $SCRIPT_DIR/../common-top.sh
source $SCRIPT_DIR/../common-on-riscv.sh
BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DITH=6"
BUILD_FLAGS+=" --copt=-DJTH=1"
BUILD_FLAGS+=" --copt=-DKTH=3"
BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":protos_main"
BAZEL="bazel $STARTUP_FLAGS"
$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_protoaccel_5

# source $SCRIPT_DIR/../common-top.sh
# source $SCRIPT_DIR/../common-on-riscv.sh
# BUILD_FLAGS+=" --copt=-DMEASUREMENTS"
# BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
# BUILD_FLAGS+=" --copt=-DSKIP_COMPRESS"
# BUILD_FLAGS+=" --copt=-DITH=0"
# BUILD_FLAGS+=" --copt=-DJTH=0"
# BUILD_FLAGS+=" --copt=-DKTH=0"
# BAZEL_BUILD_PATH="fleetbench/rpc"
# BAZEL_TARGET=":protos_main"
# BAZEL="bazel $STARTUP_FLAGS"
# $BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS
# BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
# cp -f $BAZEL_BIN/$BAZEL_BUILD_PATH/protos_main overlay/root/protos_main_protoaccel_6
