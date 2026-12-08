#include "include/util.h"

#define X_LCASE(c) ((c >= 'A' && c <= 'Z') ? c + 32 : c)
#define X_VALID_BASE(base) (base == 2 || base == 8 || base == 10 || base == 16)
#define X_DIGIT(c, base)                                                                                               \
  (((base) == 2)    ? ((c) >= '0' && (c) <= '1')                                                                       \
   : ((base) == 8)  ? ((c) >= '0' && (c) <= '7')                                                                       \
   : ((base) == 10) ? ((c) >= '0' && (c) <= '9')                                                                       \
   : ((base) == 16) ? (((c) >= '0' && (c) <= '9') || ((c) >= 'a' && (c) <= 'f') || ((c) >= 'A' && (c) <= 'F'))         \
                    : false)

bool is_integer(const u8* start, u16 len, u8 base) {
  if(start == NULL) return false;
  if(len == 0) return false;
  if(!X_VALID_BASE(base)) return false;
  if(start[0] == '_' || start[len - 1] == '_') return false;

  u16 offset = 0;

  if(base != 10) {
    if(len < 3) return false;
    if(start[0] != '0') return false;
    if(start[2] == '_') return false;
    if(!X_DIGIT(start[2], base)) return false;

    u8 prefix = X_LCASE(start[1]);

    if((base == 2 && prefix != 'b') || (base == 8 && prefix != 'o') || (base == 16 && prefix != 'x')) { return false; }
    offset = 2;
  }

  bool prev_was_separator = false;

  for(usize_t i = offset; i < len; ++i) {
    if(start[i] == '_') {
      if(prev_was_separator) return false;
      prev_was_separator = true;
      continue;
    }

    prev_was_separator = false;

    if(!X_DIGIT(start[i], base)) return false;
  }

  return !prev_was_separator && offset < len;
}

#undef X_LCASE
#undef X_VALID_BASE
#undef X_DIGIT
