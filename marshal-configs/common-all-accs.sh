# should be sourced in build.sh files

BUILD_FLAGS+=" --copt=-DUSE_COMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECOMPRESS_ACC"
BUILD_FLAGS+=" --copt=-DUSE_ENCRYPT_ACC"
BUILD_FLAGS+=" --copt=-DUSE_DECRYPT_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_PROTO_SER_ACC"
# BUILD_FLAGS+=" --copt=-DUSE_PROTO_DES_ACC"
BUILD_FLAGS+=" --copt=-DUSE_REROCC"
BUILD_FLAGS+=" --copt=-DUSE_MLOCK"

# should be set in top-level build
# BUILD_FLAGS+=" --copt=-DFCFS_SKIP"
# BUILD_FLAGS+=" --copt=-DFCFS_BLOCK"
# BUILD_FLAGS+=" --copt=-DFCFS_RUNTIME_SKIP"
