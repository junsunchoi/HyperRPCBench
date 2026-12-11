#!/bin/bash

set -ex

# remove comments
#sed -i '/^\/\/.*$/d' $1
# remove repeated messages
sed -i 's/repeated M/optional M/g' $1

# vim cmd to change accessors for repeated messages
# doesn't cover all line wrapping cases
#bufdo %s/\(::M\d\+\*\( \|\n\).* =\( \|\n\).*\)add\(.*\)/\1mutable\4/g
#
# TODO: seems like there is an issue with optional messages that aren't set fail ByteSizeLong()
#
# also remove all cords
