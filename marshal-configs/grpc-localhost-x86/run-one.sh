#!/bin/bash

set -ex

# the last arg (naccs) only used for FCFS_SKIP
SWEEP=32

# typ, num_inflight_rpcs, num_accs, prog
./test-me.sh FCFS_SKIP $SWEEP 2 All
