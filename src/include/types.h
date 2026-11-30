#ifndef ZN_TYPES_H
#define ZN_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float f32;
typedef double f64;

typedef ptrdiff_t isize_t;
typedef size_t usize_t;

// string_t { data: *u8, len: usize_t, cap: usize_t }
typedef struct string_t {
  u8* data;
  usize_t len;
  usize_t cap;
} string_t;

// wstring_t { data: *u32, len: usize_t, cap: usize_t }
typedef struct wstring_t {
  u32* data;
  usize_t len;
  usize_t cap;
} wstring_t;

// zn valid arguments
typedef struct znargs_t {
  bool help;
  bool tokens;
  bool version;
  const u8* filepath;
} znargs_t;

// zn status code
typedef enum znstatus_t : u32 {
  ZNS_OK = 0,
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
