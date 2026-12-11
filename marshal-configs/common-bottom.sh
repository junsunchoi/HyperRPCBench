# should be sourced in build.sh files

BAZEL_BUILD_PATH="fleetbench/rpc"
BAZEL_TARGET=":rpcperf_main"

BAZEL="bazel $STARTUP_FLAGS"

$BAZEL build //$BAZEL_BUILD_PATH$BAZEL_TARGET $BUILD_FLAGS

BAZEL_BIN=$($BAZEL info bazel-bin $BUILD_FLAGS)
