#!/bin/bash

set -ex
: ${CY_DIR:?set CY_DIR to your chipyard checkout}
spike \
	-l \
	--log=$PWD/here.log \
	--extension=memcpy \
	-p1  -m16384 \
        ${CY_DIR}/software/firemarshal/images/firechip/iperf3/iperf3-bin-nodisk
