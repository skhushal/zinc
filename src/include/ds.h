#ifndef ZN_DS_H
#define ZN_DS_H

#include "types.h"

typedef struct string_t {
  u8* data;
  usize_t len;
  usize_t cap;
} string_t;

bool zn_string_equal(const string_t s1, const string_t s2);
bool zn_cstring_equal(const u8* s1, const u8* s2);
usize_t zn_cstring_len(const u8* s);

#endif
