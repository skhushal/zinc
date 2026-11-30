#include <stdio.h>

#include "include/args.h"
#include "include/config.h"
#include "include/util.h"
#include "include/types.h"

static void zn_args_emit_description(){
  printf(
    "  \033[1;93m-e, --emit\033[0m\033[32m=<TYPE>\033[0m\n"
    "  \tSpecify the type of output to emit.\n"
    "  \tAvailable types:\n"
    "  \t  \033[32mtokens\033[0m    # Display lexer tokens\n"
  );
}
static void zn_args_help_description(){
  printf(
    "  \033[1;93m-h, --help\033[0m\n"
    "  \tDisplay help message.\n"
  );
}
static void zn_args_version_description(){
  printf(
    "  \033[1;93m-v, --version\033[0m\n"
    "  \tDisplay version information and exit.\n"
  );
}
static void zn_args_file_description(void) {
  printf(
    "  \033[1;93m-f, --file\033[0m\033[32m=<PATH>\033[0m\n"
    "  \tSpecify the source file to compile.\n"
    "  \tExample: \033[32mzinc -f=docs/sample.zn\033[0m\n"
  );
}

static void zn_args_help_header(){
  puts("\033[1;96mUsage:\033[0m zinc [options] file.zn\n");
  puts("\033[1;96mOptions:\033[0m");
}

static void zn_args_error_header(void) {
    fprintf(stderr,
        "\033[1;91m[x]\033[0m Invalid command argument. Try \033[1;96mzinc --help\033[0m\n"
    );
}

static void zn_args_help() {
  zn_args_help_header();
  zn_args_emit_description();
  puts("\n");
  zn_args_file_description();
  puts("\n");
  zn_args_help_description();
  puts("\n");
  zn_args_version_description();
}

static void zn_parse_args_debug(u32 argc, u8** argv){
  fprintf(stdout,"[ ");
  for (u32 i = 0; i < argc; i++) {
    if(i==argc-1){
      fprintf(stdout,"\"%s\"", argv[i]);
      continue;
    }
    fprintf(stdout, "\"%s\", ", argv[i]);
  }
  fprintf(stdout,"]\n");
}

znstatus_t zn_parse_args(u32 argc, u8** argv, znargs_t* args) {
  zn_parse_args_debug(argc,argv);
  for (u32 i = 1; i < argc; i++) {
    const u8* arg = (const u8*)argv[i];

    // -h, --help
    if (
      zn_cstring_equal(arg, (const u8*)"-h") ||
      zn_cstring_equal(arg, (const u8*)"--help")
    ) {
      args->help = true;
      zn_args_help();
      return ZNS_EXIT;
    }

    // -v, --version
    if (
      zn_cstring_equal(arg, (const u8*)"-v") ||
      zn_cstring_equal(arg, (const u8*)"--version")
    ) {
      args->version = true;
      printf("zinc %s (%s %s)\n",
        ZN_VERSION_STRING,
        ZN_GIT_HASH,
        ZN_BUILD_DATE
      );
      return ZNS_EXIT;
    }

    // -f, --file
    if (
      zn_cstring_starts_with(arg, (const u8*)"-f=") ||
      zn_cstring_starts_with(arg, (const u8*)"--file=")
    ) {
      const u8* value = (
        zn_cstring_starts_with(arg, (const u8*)"-f=")
          ? arg + 3
          : arg + 7
      );
      args->filepath = value;
      return ZNS_OK;
    }

    // -e, --emit
    if (
      zn_cstring_starts_with(arg, (const u8*)"-e=") ||
      zn_cstring_starts_with(arg, (const u8*)"--emit=")
    ) {
        const u8* value = (
          zn_cstring_starts_with(arg, (const u8*)"-e=")
            ? arg + 3
            : arg + 7
        );

        if (zn_cstring_equal(value, (const u8*)"tokens")) {
          args->tokens = true;
          continue;
        }

        fprintf(stderr, "\033[1;91m[x]\033[0m Unknown emit type : \"%s\"\n", value);
        fprintf(stderr, "\033[1;96m[?]\033[0m Allowed emits     : tokens\n");
        return ZNS_EXIT;
    }

    zn_args_error_header();
    return ZNS_EXIT;
  }

  return ZNS_OK;
}
