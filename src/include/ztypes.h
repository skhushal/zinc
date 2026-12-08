#ifndef ZNX_TYPES_H
#define ZNX_TYPES_H

#include "zn/types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// zn status code
typedef enum znstatus_t : u32 {
  ZNS_OK = 0,
  ZNS_EARLY_OK = 0,
  ZNS_EXIT,
  ZNS_FILE_OPEN_ERR,
  ZNS_FILE_INVALID_ERR,
  ZNS_NULL_READ_ERR,
  ZNS_ALLOC_ERR,
  ZNS_LEX_ERR,
  ZNS_MULTI_FILE_ERR,
} znstatus_t;

// zn defaults
enum : u32 {
  ZND_TOKBUF_CAPACITY = 128,
  ZND_NLBUF_CAPACITY = 64,
};

#endif
