// clang-format off
#include <stdio.h>

#define ZNULL ((void*)0)

typedef const char* const str;

static str compiler = "clang";
static str target = "zinc";

static str src[] = {
  "src/args.c",
  "src/lexer.c",
  "src/main.c",
  "src/token.c",
  "src/util.c",
  "src/include/zn/str.c",
  ZNULL
};

static str common_flags[] = {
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
  "-fPIE",
  ZNULL
};
static str warn_flags[] = {
  "-Wextra-semi",
  "-Wnewline-eof",
  "-Wdocumentation",
  "-Wunreachable-code",
  "-Wunused",
  "-Wnull-dereference",
  "-Wimplicit-fallthrough",
  "-Wloop-analysis",
  "-Wtautological-compare",
  "-Wempty-body",
  "-Wlogical-op-parentheses",
  "-Wbitwise-op-parentheses",
  "-Wcomma",
  "-Wconditional-uninitialized",
  "-Wuninitialized",
  "-Wcast-qual",
  "-Wcast-align",
  "-Wcast-function-type",
  "-Wdouble-promotion",
  "-Wfloat-equal",
  "-Wenum-conversion",
  "-Wimplicit-int-conversion",
  "-Wpointer-arith",
  "-Wvla",
  "-Wcovered-switch-default",
  "-Wmisleading-indentation",
  "-Wdangling-else",
  "-Wduplicate-enum",
  "-Wduplicate-decl-specifier",
  "-Wreserved-identifier",
  "-Wreserved-macro-identifier",
  "-Wstrict-aliasing",
  "-Wbad-function-cast",
  "-Wmissing-variable-declarations",
  "-Wmissing-noreturn",
  "-Wdeprecated",
  "-Wdeprecated-declarations",
  ZNULL
};
static str more_wflags[] = {
  "-Wunsafe-buffer-usage",
  ZNULL
};
static str ldflags[] = {
  "-pie",
  "-Wl,-z,relro",
  "-Wl,-z,now",
  "-Wl,-z,noexecstack",
  ZNULL
};
static str dbg_flags[] = {
  "-Og",
  "-g3",
  "-fno-omit-frame-pointer",
  "-fsanitize=address,undefined,integer",
  "-fno-sanitize-recover=all",
  "-ftrivial-auto-var-init=pattern",
  ZNULL
};
static str dbg_ldflags[] = {
  "-fsanitize=address,undefined,integer",
  ZNULL
};
static str release_flags[] = {
  "-O2",
  "-flto",
  "-U_FORTIFY_SOURCE",
  "-D_FORTIFY_SOURCE=3",
  "-DNDEBUG",
  "-march=native",
  "-mtune=native",
  ZNULL
};
static str release_ldflags[] = {
  "-flto",
  ZNULL
};

int build(void) {
  // Select compiler
  // Select build configuration
  // Construct compiler arguments
  // Compile source files
  // Link executable
  return 0;
}

void print_args(char** argv) {
  while (*argv) printf("%s\n", *argv++);
}

int main(int argc, char** argv) {
  print_args(argv);
  return 0;
}
