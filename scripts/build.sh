
#!/bin/sh
set -eu

build() {
    CC=${CC:-clang}
    TARGET=${TARGET:-zn}

    usage() {
        printf '%s\n' \
            "Usage: ./build.sh <debug|release> [output]" \
            "" \
            "Modes:" \
            "  debug      Sanitizers, debug symbols, runtime checks" \
            "  release    Optimized, hardened executable"
    }

    if [ "$#" -lt 1 ] || [ "$#" -gt 2 ]; then
        usage
        exit 2
    fi

    mode=$1
    BUILD_NAME=${2:-$TARGET}

    # Common compilation flags.
    COMMON_CFLAGS="
        -std=c23

        -Wall
        -Wextra
        -Wpedantic
        -Werror

        -Wconversion
        -Wsign-conversion
        -Wshadow

        -Wformat=2
        -Wformat-security
        -Wformat-nonliteral

        -Wundef
        -Wswitch-enum
        -Wstrict-prototypes
        -Wmissing-prototypes
        -Wmissing-variable-declarations

        -Wextra-semi
        -Wnewline-eof
        -Wdocumentation
        -Wunreachable-code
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
        -Wdeprecated-declarations

        -fno-common
        -fstack-protector-strong
        -fPIE
    "

    # Debug configuration.
    DEBUG_CFLAGS="
        -O1
        -g3
        -fno-omit-frame-pointer
        -fsanitize=address,undefined,integer
        -fno-sanitize-recover=all
        -ftrivial-auto-var-init=pattern
    "

    DEBUG_LDFLAGS="
        -fsanitize=address,undefined,integer
    "

    # Release configuration.
    RELEASE_CFLAGS="
        -O2
        -flto
        -D_FORTIFY_SOURCE=3
        -DNDEBUG
        -march=native
    "

    RELEASE_LDFLAGS="
        -flto
    "

    # Select configuration.
    case "$mode" in
        debug)
            MODE_CFLAGS=$DEBUG_CFLAGS
            MODE_LDFLAGS=$DEBUG_LDFLAGS
            ;;
        release)
            MODE_CFLAGS=$RELEASE_CFLAGS
            MODE_LDFLAGS=$RELEASE_LDFLAGS
            ;;
        *)
            usage
            exit 2
            ;;
    esac

    # Platform-specific linker hardening.
    LDFLAGS=""

    case "$(uname -s)" in
        Linux)
            LDFLAGS="
                -pie
                -Wl,-z,relro
                -Wl,-z,now
                -Wl,-z,noexecstack
            "
            ;;
    esac

    # Source files.
    set -- \
        ./src/args.c \
        ./src/lexer.c \
        ./src/main.c \
        ./src/token.c \
        ./src/util.c \
        ./src/include/zn/str.c

    # Build metadata.
    GIT_HASH=$(
        git diff --quiet &&
        git diff --cached --quiet &&
        git rev-parse --short HEAD ||
        printf '%s' "localbuild"
    )

    BUILD_DATE=$(date +%Y-%m-%d)

    # Intentional word splitting: compiler flag strings.
    # shellcheck disable=SC2086
    "$CC" \
        $COMMON_CFLAGS \
        $MODE_CFLAGS \
        "-DZN_GIT_HASH=\"$GIT_HASH\"" \
        "-DZN_BUILD_DATE=\"$BUILD_DATE\"" \
        "$@" \
        $LDFLAGS \
        $MODE_LDFLAGS \
        -o "$BUILD_NAME"

    printf '[+] Built: %s/%s\n' "$(pwd)" "$BUILD_NAME"
}

build "$@"
