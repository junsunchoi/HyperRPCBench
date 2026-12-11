#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

# if changing you need to clear the build
source $SCRIPT_DIR/../common-top.sh
#BUILD_FLAGS+=" --copt=-DFCFS_SKIP"
#BUILD_FLAGS+=" --copt=-DUNLIMITED"
source $SCRIPT_DIR/../common-bottom.sh

#gdb --args
#export GRPC_VERBOSITY=DEBUG
# export GRPC_TRACE=api
# valgrind --leak-check=full \
#          --show-leak-kinds=all \
#          --track-origins=yes \
#          --verbose \
#          --log-file=valgrind-out.txt \
$BAZEL_BIN/$BAZEL_BUILD_PATH/rpcperf_main \
	--max_outstanding_rpcs 1 \
	--noskip_loopback \
	--peers "localhost:20000" \
	--connections_per_peer 1 \
	--logstats \
	--logstats_output_path $PWD \
	--seconds_to_run 60 \
	--program All
	#--compress \

# if purely running on cpu expected to be 2x (since both server+client ser)
grep -n "^0," sched.txt | wc -l || true
./process-client-or-server-txt.py client.txt
./process-client-or-server-txt.py server.txt
