#include "include/util.h"

#include "include/types.h"

usize_t zn_cstring_len(const u8* s) {
  if (!s) return 0;
  const u8* tmp = s;
  while (*tmp) tmp++;
  return (usize_t)(tmp - s);
}

bool zn_string_equal(const string_t s1, const string_t s2) {
  if (s1.len != s2.len) return false;
  if (s1.len == 0) return true;
  if (!s1.data || !s2.data) return false;

  for (usize_t i = 0; i < s1.len; i++) {
    if (s1.data[i] != s2.data[i]) return false;
  }
  return true;
}

bool zn_cstring_equal(const u8* s1, const u8* s2) {
  if (!s1 || !s2) return false;
  while (*s1 && *s2) {
    if (*s1 != *s2) return false;
    s1++;
    s2++;
  }
  return *s1 == *s2;
}
