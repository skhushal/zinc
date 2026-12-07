#ifndef ZN_ARGS_H
#define ZN_ARGS_H

#include "ztypes.h"

// zn valid arguments
typedef struct znargs_t {
  bool help;
  bool tokens;
  bool version;
  const u8* filepath;
} znargs_t;

znstatus_t zn_parse_args(u32 argc, u8** argv, znargs_t* args);

#endif
