#!/usr/bin/env bash

set -x

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

source $SCRIPT_DIR/common.sh

#single() {
#    build ${1} ${2}
#    run_save_ttype 200   ${1} ${2} ${3} INLINE
#}
#
#
## TODO: rename binname
#DIR=tmp
#rm -rf $DIR
#mkdir -p $DIR
#single "FCFS_SKIP" modeling_poc_streamprespawned_cpuworkmisc ${DIR}

single() {
    build ${1} ${2}
	run_save 2000 ${1} ${2} ${3} 0000
}


# TODO: rename binname
DIR=tmp
rm -rf $DIR
mkdir -p $DIR
single "FCFS_SKIP" modeling_poc_onlysrtf2_streamprespawned ${DIR}
