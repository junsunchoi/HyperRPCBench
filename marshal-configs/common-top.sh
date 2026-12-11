# should be sourced in build.sh files

# see https://github.com/raghav-g13/grpc-acc/tree/main for notes
# bazel6 (version used for grpc) doesn't respect XDG_CACHE_HOME
STARTUP_FLAGS=""
STARTUP_FLAGS+=" --output_user_root=$XDG_CACHE_HOME/bazel/_bazel_$USER"

BUILD_FLAGS=""
# use build:chipyard options defined in .bazelrc
BUILD_FLAGS+=" --config=chipyard"
# provide environment variables to toolchain/* files
BUILD_FLAGS+=" --action_env=RISCV=$RISCV"
BUILD_FLAGS+=" --action_env=CONDA_PREFIX=$CONDA_PREFIX"
BUILD_FLAGS+=" --copt=-DACC_SPEEDUP=4"

# # enable using TLS
# BUILD_FLAGS+=" --copt=-DUSE_TLS"

# fastest version of the build (no debug symbols, NDEBUG set, no asserts)
#BUILD_FLAGS+=" --compilation_mode=opt --copt=-DNDEBUG"
#BUILD_FLAGS+=" --compilation_mode=dbg"
