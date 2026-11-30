#!/bin/sh
set -eu

find . \
  -type f \( -name "*.h" -o -name "*.c" \) \
  -exec clang-format --style='{
    BasedOnStyle: Google,
    IndentWidth: 2,
    TabWidth: 2,
    UseTab: Never,
    ColumnLimit: 100
  }' \
  -i {} +
