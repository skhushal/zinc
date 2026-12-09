#!/usr/bin/env sh
set -eu

usage(){
  printf '%s\n' \
    "Usage: ./sh <command> [mode]" \
    "" \
    "Commands:" \
    "  fmt              Format source and header files" \
    "  sync             Initialize and update Git-submodules" \
    "  test             Compile and run lexer tests" \
    "  build debug      Strict debug compilation" \
    "  build release    Strict optimized compilation"
}

fmt(){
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

build(){
  mode="${1:-}"

  CC="clang"

  TARGET="zinc"

  CFLAGS="
    -std=c23
    -Wall
    -Wextra
    -Werror
    -Wpedantic
    -Wconversion
    -Wsign-conversion
    -Wshadow
    -Wformat=2
    -Wformat-overflow
    -Wformat-truncation
    -Wformat-signedness
    -Wformat-security
    -Wformat-nonliteral
    -Wundef
    -Wswitch-enum
    -Wstrict-prototypes
    -Wmissing-prototypes
    -fno-common
    -fstack-protector-strong
    -fPIE
  "

  WARNINGS="
    -Wextra-semi
    -Wnewline-eof
    -Wdocumentation
    -Wunreachable-code
    -Wunused
    -Wnull-dereference
    -Wimplicit-fallthrough
    -Wloop-analysis
    -Wtautological-compare
    -Wempty-body
    -Wlogical-op-parentheses
    -Wbitwise-op-parentheses
    -Wcomma
    -Wconditional-uninitialized
    -Wuninitialized
    -Wcast-qual
    -Wcast-align
    -Wcast-function-type
    -Wdouble-promotion
    -Wfloat-equal
    -Wenum-conversion
    -Wimplicit-int-conversion
    -Wpointer-arith
    -Wvla
    -Wcovered-switch-default
    -Wmisleading-indentation
    -Wdangling-else
    -Wduplicate-enum
    -Wduplicate-decl-specifier
    -Wreserved-identifier
    -Wreserved-macro-identifier
    -Wstrict-aliasing
    -Wbad-function-cast
    -Wmissing-variable-declarations
    -Wmissing-noreturn
    -Wdeprecated
    -Wdeprecated-declarations
  "

  EXTREMEWARNINGS="
    -Wunsafe-buffer-usage
  "

  LDFLAGS=""

  if [ "$(uname)" = "Linux" ]; then
      LDFLAGS="
        -pie
        -Wl,-z,relro
        -Wl,-z,now
        -Wl,-z,noexecstack
      "
  fi

  DEBUG_CFLAGS="
    -Og
    -g3
    -fno-omit-frame-pointer
    -fsanitize=address,undefined,integer
    -fno-sanitize-recover=all
    -ftrivial-auto-var-init=pattern
  "

  DEBUG_LDFLAGS="
    -fsanitize=address,undefined,integer
  "

  RELEASE_CFLAGS="
    -O2
    -flto
    -U_FORTIFY_SOURCE
    -D_FORTIFY_SOURCE=3
    -DNDEBUG
    -march=native
    -mtune=native
  "
  RELEASE_LDFLAGS="
    -flto
  "

  case "$mode" in
    debug)
      mode_cflags="$DEBUG_CFLAGS"
      mode_ldflags="$DEBUG_LDFLAGS"
      ;;
    release)
      mode_cflags="$RELEASE_CFLAGS"
      mode_ldflags="$RELEASE_LDFLAGS"
      ;;
    *)
      usage >&2
      exit 1
      ;;
  esac

  if [ "$mode" = "release" ]; then
    BUILD_NAME="${2:-${TARGET}}"
  else
    BUILD_NAME="${2:-${TARGET}-${mode}}"
  fi

  LDLIBS=""

  TEST_SRC="
    ./src/args.c
    ./src/lexer.c
    ./src/main.c
    ./src/token.c
    ./src/util.c
    ./libzn/znstr.c
  "
  GIT_HASH=$(git diff --quiet && git diff --cached --quiet && git rev-parse --short HEAD || echo "localbuild")
  BUILD_DATE=$(date -I)

  # shellcheck disable=SC2086
  "$CC" \
    $CFLAGS \
    -DZN_GIT_HASH="\"$GIT_HASH\"" \
    -DZN_BUILD_DATE="\"$BUILD_DATE\"" \
    $WARNINGS \
    $mode_cflags \
    $TEST_SRC \
    $LDFLAGS \
    $mode_ldflags \
    $LDLIBS \
    -o "$BUILD_NAME"

  echo "[+] $(pwd)/$BUILD_NAME"
}

test() {
  CC="clang"

  trap 'rm -f ./testbin' EXIT HUP INT TERM

  "$CC" \
    test/lex.c \
    src/util.c \
    libzn/znstr.c \
    -o testbin

  ./testbin
}

case "${1:-}" in
  sync)
    # git clone --recurse-submodules https://github.com/skhushal/zinc
    git submodule update --init --recursive
  ;;
  fmt)
    [ "$#" -eq 1 ] || {
      usage >&2
      exit 1
    }
    fmt
    ;;
  test)
    [ "$#" -eq 1 ] || {
      usage >&2
      exit 1
    }
    test
    ;;
  build)
    [ "$#" -ge 2 ] && [ "$#" -le 3 ] || {
      usage >&2
      exit 1
    }
    build "$2" "${3:-}"
    ;;
  *)
    usage >&2
    exit 1
    ;;
esac
