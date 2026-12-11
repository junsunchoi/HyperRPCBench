# should be sourced in build.sh files

# change cpu to riscv64 (instead of default for x86)
BUILD_FLAGS+=" --cpu=riscv64"
BUILD_FLAGS+=" --copt=-DUSE_TLS_RISCV_PATHS"
