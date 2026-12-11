#!/bin/bash

for file in *.h; do
  filename=${file%.h}
  cp "$file" "${filename}.cc"
  sed -i '1,2d; $d' "${filename}.cc"
  sed -i "1i #include \"$file\"" "${filename}.cc"
done
