#!/bin/bash

set -ex

# the last arg (naccs) only used for FCFS_SKIP
SWEEP=8,16,32,64,96,128,192,256,512,1024

# typ, num_inflight_rpcs, num_accs, prog
./test-me.sh FCFS_SKIP $SWEEP 1 All
./test-me.sh FCFS_SKIP $SWEEP 2 All
./test-me.sh FCFS_SKIP $SWEEP 4 All
./test-me.sh FCFS_SKIP $SWEEP 8 All

# # typ, num_inflight_rpcs, num_accs, prog
# ./test-me.sh FCFS_RUNTIME_SKIP_OPT $SWEEP 2 0
# ./test-me.sh FCFS_SKIP $SWEEP 2 0
#
# # generally pass
# ./test-me.sh CPU_ONLY $SWEEP 512 0
# ./test-me.sh UNLIMITED $SWEEP 512 0
#
# # testing other sizes
# ./test-me.sh FCFS_RUNTIME_SKIP_OPT $SWEEP 16 0
# ./test-me.sh FCFS_SKIP $SWEEP 16 0
#
# ./test-me.sh FCFS_RUNTIME_SKIP_OPT $SWEEP 128 0
# ./test-me.sh FCFS_SKIP $SWEEP 128 0
#
# ./test-me.sh FCFS_RUNTIME_SKIP_OPT $SWEEP 512 0
# ./test-me.sh FCFS_SKIP $SWEEP 512 0
#
# # typ, num_inflight_rpcs, num_accs, prog
# ./test-me.sh FCFS_RUNTIME_SKIP_OPT $SWEEP 2 5
# ./test-me.sh FCFS_SKIP $SWEEP 2 5
#
# # generally pass
# ./test-me.sh CPU_ONLY $SWEEP 512 5
# ./test-me.sh UNLIMITED $SWEEP 512 5
#
# # testing other sizes
# ./test-me.sh FCFS_RUNTIME_SKIP_OPT $SWEEP 16 5
# ./test-me.sh FCFS_SKIP $SWEEP 16 5
#
# ./test-me.sh FCFS_RUNTIME_SKIP_OPT $SWEEP 128 5
# ./test-me.sh FCFS_SKIP $SWEEP 128 5
#
# ./test-me.sh FCFS_RUNTIME_SKIP_OPT $SWEEP 512 5
# ./test-me.sh FCFS_SKIP $SWEEP 512 5
