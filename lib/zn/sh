#!/bin/sh
set -eu

usage() {
  printf '%s\n' \
    "Usage: ./sh <command> [mode]" \
    "" \
    "Commands:" \
    "  fmt              Format source and header files"
}

fmt() {
  if ! command -v clang-format >/dev/null 2>&1; then
    echo "error: clang-format not found" >&2
    exit 1
  fi

  find . \
    -type d -name .git -prune -o \
    -type f \( -name '*.c' -o -name '*.h' \) \
    -exec clang-format -i {} +

  printf '%s\n' "[DONE] Formatting"
}

case "${1:-}" in
  fmt)
    [ "$#" -eq 1 ] || {
      usage >&2
      exit 1
    }
    fmt
    ;;
  *)
    usage >&2
    exit 1
    ;;
esac
