#include "include/args.h"

#include <stdio.h>

#include "include/config.h"
#include "include/util.h"
#include "include/types.h"

static void zn_args_help(void) {
  printf("Usage: zinc [options] file.zn\n");
  printf("\nOptions:\n");
  printf("  -h, --help       Display help\n");
  printf("  -t, --tokens     Display lexer tokens and exit\n");
  printf("  -v, --version    Print version info and exit\n");

}

znstatus_t zn_parse_args(u32 argc, u8** argv, znargs_t* args) {
  for (u32 i = 1; i < argc; i++) {
    const u8* arg = (const u8*)argv[i];

    if (zn_cstring_equal(arg, (const u8*)"-h") || zn_cstring_equal(arg, (const u8*)"--help")) {
      args->help = true;
      zn_args_help();
      return ZNS_EXIT;
    }
    if (zn_cstring_equal(arg, (const u8*)"-v") || zn_cstring_equal(arg, (const u8*)"--version")) {
      args->version = true;
      printf("zinc %s (%s %s)\n", ZN_VERSION_STRING, ZN_GIT_HASH, ZN_BUILD_DATE);
      return ZNS_EXIT;
    }
    if (zn_cstring_equal(arg, (const u8*)"-t") || zn_cstring_equal(arg, (const u8*)"--tokens")) {
      args->tokens = true;
    }
  }
  return ZNS_OK;
}
