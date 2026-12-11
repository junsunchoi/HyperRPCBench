#!/bin/bash

for file in P[0-9]*.h; do
  filename=${file%.h}
  num1=$(echo "$filename" | grep -oE 'P([0-9]+)')
  num1=${num1#P}
  type=$(echo "$filename" | grep -oE 'request|response')
  num2=$(echo "$filename" | grep -oE 'Message([0-9]+)')
  num2=${num2#Message}

  content=""

  for ((i=1; i<=4; i++)); do
    content+="extern unsigned char p${num1}${type}M${num2}S${i}_char[];\n"
    content+="extern unsigned int p${num1}${type}M${num2}S${i}_char_len;\n"
    content+="extern std::string p${num1}${type}M${num2}S${i};\n"
  done

  echo "#include <string>" > "${filename}.h"
  echo "#ifndef P${num1}$(echo ${type} | tr 'a-z' 'A-Z')MESSAGE${num2}_H" >> "${filename}.h"
  echo "#define P${num1}$(echo ${type} | tr 'a-z' 'A-Z')MESSAGE${num2}_H" >> "${filename}.h"
  echo -e "$content" >> "${filename}.h"
  echo "#endif" >> "${filename}.h"
done
