#!/usr/bin/env bash

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
cd $SCRIPT_DIR

rm -rf ../../firemarshal/firechip

source $SCRIPT_DIR/common-top.sh
bazel $STARTUP_FLAGS clean --expunge
rm -rf ../bazel-bin/* ../bazel-out/* || true
pkill java || true
chmod a+rwX -R $XDG_CACHE_HOME/bazel/_bazel_$USER
rm -rf $XDG_CACHE_HOME/bazel/_bazel_$USER || true
