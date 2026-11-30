#!/bin/sh
set -eu

CC="clang"

"$CC" \
  src/test.c \
  src/util.c \
  -o "testbin"

./testbin && rm ./testbin
