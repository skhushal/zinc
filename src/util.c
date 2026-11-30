#include "include/util.h"
#include "include/types.h"

bool zn_string_equal(const string_t s1, const string_t s2) {
  if (s1.len != s2.len) return false;
  if (s1.len == 0) return true;
  if (!s1.data || !s2.data) return false;

  for (usize_t i = 0; i < s1.len; i++) {
    if (s1.data[i] != s2.data[i]) return false;
  }
  return true;
}

usize_t zn_cstring_len(const u8* s) {
  if (!s) return 0;
  const u8* tmp = s;
  while (*tmp) tmp++;
  return (usize_t)(tmp - s);
}

bool zn_cstring_equal(const u8* s1, const u8* s2) {
  if (!s1 || !s2) return false;
  while (*s1 == *s2) {
    if (*s1 == '\0') return true;
    s1++;
    s2++;
  }
  return false;
}

bool zn_cstring_starts_with(const u8* s1, const u8* s2) {
    while (*s2) {
        if (*s1++ != *s2++)
            return false;
    }
    return true;
}

bool is_integer(const u8* start, u16 len, u8 base) {
  if (start == NULL) return false;
  if (len == 0) return false;
  if (!is_valid_numbase(base)) return false;
  if (start[0] == '_' || start[len - 1] == '_') return false;

  u16 offset = 0;

  if (base != 10) {
    if (len < 3) return false;
    if (start[0] != '0') return false;
    if (start[2] == '_') return false;
    if (!is_digit(start[2], base)) return false;

    u8 prefix = to_lower(start[1]);

    if ((base == 2 && prefix != 'b') ||
        (base == 8 && prefix != 'o') ||
        (base == 16 && prefix != 'x')) {
        return false;
    }
    offset = 2;
  }

  bool prev_was_separator = false;

  for (usize_t i = offset; i < len; ++i) {
    if (start[i] == '_') {
        if (prev_was_separator) return false;
        prev_was_separator = true;
        continue;
    }

    prev_was_separator = false;

    if (!is_digit(start[i], base)) return false;
  }

  return !prev_was_separator && offset < len;
}
