typedef const char* CString;

static CString compiler = "clang";
static CString target = "zinc";
static CString src[] = {
    "src/args.c",
    "src/lexer.c",
    "src/main.c",
    "src/token.c",
    "src/util.c",
    "src/include/zn/str.c"
};

static CString common_flags[] = {
  "-std=c23",
  "-Wall",
  "-Wextra",
  "-Werror",
  "-Wpedantic",
  "-Wconversion",
  "-Wsign-conversion",
  "-Wshadow",
  "-Wformat=2",
  "-Wformat-overflow",
  "-Wformat-truncation",
  "-Wformat-signedness",
  "-Wformat-security",
  "-Wformat-nonliteral",
  "-Wundef",
  "-Wswitch-enum",
  "-Wstrict-prototypes",
  "-Wmissing-prototypes",
  "-fno-common",
  "-fstack-protector-strong",
  "-fPIE"
}

static const char* const debug_flags[] = {
}
DEBUG_CFLAGS="
-Og
-g3
-fno-omit-frame-pointer
-fsanitize=address,undefined,integer
-fno-sanitize-recover=all
-ftrivial-auto-var-init=pattern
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
    LDFLAGS="-pie -Wl,-z,relro -Wl,-z,now -Wl,-z,noexecstack"
fi

LDLIBS=""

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

help() {
  printf '%s' "\
Usage: ./build.sh <debug|release>

Commands:
  debug     build with debugging & A-USAN flags
  release   build with nodebug and linker flags
"
}

[ "$#" -lt 1 ] && help && exit 1;

case "$1" in
  debug)
    mode_cflags=$DEBUG_CFLAGS
    mode_ldflags=$DEBUG_LDFLAGS
  ;;
  release)
    mode_cflags=$RELEASE_CFLAGS
    mode_ldflags=$RELEASE_LDFLAGS
  ;;
  *) help && exit 1;;
esac

BUILD_NAME=${2:-$TARGET}

set -- \
./src/args.c \
./src/lexer.c \
./src/main.c \
./src/token.c \
./src/util.c \
./src/include/zn/str.c

GIT_HASH=$(git diff --quiet && git diff --cached --quiet && git rev-parse --short HEAD || echo "localbuild")
BUILD_DATE=$(date -I)

# shellcheck disable=SC2086
"$CC" \
  $CFLAGS \
  -DZN_GIT_HASH="\"$GIT_HASH\"" \
  -DZN_BUILD_DATE="\"$BUILD_DATE\"" \
  $WARNINGS \
  $mode_cflags \
  "$@" \
  $LDFLAGS \
  $mode_ldflags \
  $LDLIBS \
  -o "$BUILD_NAME"

echo "[+] $(pwd)/$BUILD_NAME"
