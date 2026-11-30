#ifndef ZN_DS_H
#define ZN_DS_H

#include "types.h"

bool zn_string_equal(const string_t s1, const string_t s2);
bool zn_cstring_equal(const u8* s1, const u8* s2);
// check if s2 starts with s1. e.g. f("zinc", "zi")
bool zn_cstring_starts_with(const u8* s1, const u8* s2);
usize_t zn_cstring_len(const u8* s);

static inline u8 to_lower(u8 c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }
static inline bool is_nl(u8 c) { return (c == '\n' || c == '\r'); }
static inline bool is_ws(u8 c) { return (c == ' ' || c == '\t'); }
static inline bool is_alpha(u8 c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
static inline bool is_digit(u8 c, u8 base) {
  switch (base) {
    case 2:
      return (c >= '0' && c <= '1');
    case 8:
      return (c >= '0' && c <= '7');
    case 10:
      return (c >= '0' && c <= '9');
    case 16:
      return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
    default:
      return false;
  }
}
static inline bool is_alnum(u8 c) { return is_alpha(c) || is_digit(c, 10); }
static inline bool is_delimiter(u8 c) {
  return ( c=='(' || c==')'|| c=='{'|| c=='}'|| c=='['|| c==']'|| c==','|| c==':'|| c==';');
}
static inline bool is_operator_start(u8 c) {
  return (c == '~' || c == '@' || c == '+' || c == '*' || c == '/' || c == '%' || c == '^' ||
          c == '=' || c == '!' || c == '?' || c == '-' || c == '&' || c == '|' || c == '<' ||
          c == '>' || c == '.');
}
static inline bool is_valid_numbase(u8 base) {
    return (
      base == 2 ||
      base == 8 ||
      base == 10 ||
      base == 16
    );
}
bool is_integer(const u8* start, u16 len, u8 base);

#endif
