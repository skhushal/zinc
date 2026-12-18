#include "znstr.h"
#include "zntypes.h"

static inline u8 u8_lower(u8 c) {
  return (c >= 'A' && c <= 'Z') ? c + 32 : c;
}
static inline u32 u32_lower(u32 c) {
  return (c >= 'A' && c <= 'Z') ? c + 32 : c;
}

void cstr_map(u8* s, u8_map_fn f) {
  if(!s || !f) return;
  while(*s) {
    *s = f(*s);
    s++;
  }
}
void cstr_lower(u8* s) {
  cstr_map(s, u8_lower);
}
usize_t cstr_len(const u8* s) {
  if(!s) return 0;
  const u8* tmp = s;
  while(*tmp++);
  return (usize_t)(tmp - s - 1);
}
comparison_t cstr_compare(const u8* a, const u8* b) {
  if(!a && !b) return ZN_COMP_EQ;
  if(!a) return ZN_COMP_LT;
  if(!b) return ZN_COMP_GT;

  while(*a && *b) {
    if(*a != *b) return *a < *b ? ZN_COMP_LT : ZN_COMP_GT;
    a++;
    b++;
  }
  return *a < *b ? ZN_COMP_LT : *a > *b ? ZN_COMP_GT : ZN_COMP_EQ;
}
bool cstr_equals(const u8* a, const u8* b) {
  if(!a || !b) return a == b;
  while(*a == *b) {
    if(*a == '\0') return true;
    a++;
    b++;
  }
  return false;
}
bool cstr_starts_with(const u8* a, const u8* b) {
  if(!a || !b) return false;
  if(*b == '\0') return true;

  while(*a == *b && *b != '\0') {
    a++;
    b++;
  }
  return *b == '\0';
}
bool cstr_ends_with(const u8* a, const u8* b) {
  if(!a || !b) return false;
  usize_t len_a = cstr_len(a);
  usize_t len_b = cstr_len(b);
  if(len_b > len_a) return false;

  a += (len_a - len_b);
  while(*a != '\0' && *a == *b) {
    a++;
    b++;
  }
  return *a == *b;
}
bool cstr_contains(const u8* a, const u8* b) {
  if(!a || !b) return false;
  usize_t len_a = cstr_len(a);
  usize_t len_b = cstr_len(b);
  if(len_b > len_a) return false;

  usize_t i = 0;
  while(i <= len_a - len_b) {
    usize_t j = 0;
    while(j < len_b && a[i + j] == b[j]) { j++; }
    if(j == len_b) return true;
    i++;
  }
  return false;
}

void str_map(str_t s, u8_map_fn f) {
  if(!s.data || !f) return;
  while(s.len--) {
    *s.data = f(*s.data);
    s.data++;
  }
}
void str_lower(str_t s) {
  str_map(s, u8_lower);
}
void wstr_map(wstr_t s, u32_map_fn f) {
  if(!s.data || !f) return;
  while(s.len--) {
    *s.data = f(*s.data);
    s.data++;
  }
}
void wstr_lower(wstr_t s) {
  wstr_map(s, u32_lower);
}

#define ZN_DEFINE_VIEW_OPS(PREFIX, T, VIEW_T)                                                                          \
  comparison_t PREFIX##_compare(VIEW_T a, VIEW_T b) {                                                                  \
    usize_t min_len = a.len < b.len ? a.len : b.len;                                                                   \
    if(min_len > 0) {                                                                                                  \
      if(!a.data && !b.data) return ZN_COMP_EQ;                                                                        \
      if(!a.data) return ZN_COMP_LT;                                                                                   \
      if(!b.data) return ZN_COMP_GT;                                                                                   \
    }                                                                                                                  \
    while(min_len--) {                                                                                                 \
      if(*a.data != *b.data) { return *a.data < *b.data ? ZN_COMP_LT : ZN_COMP_GT; }                                   \
      a.data++;                                                                                                        \
      b.data++;                                                                                                        \
    }                                                                                                                  \
    return a.len < b.len ? ZN_COMP_LT : a.len > b.len ? ZN_COMP_GT : ZN_COMP_EQ;                                       \
  }                                                                                                                    \
                                                                                                                       \
  bool PREFIX##_equals(VIEW_T a, VIEW_T b) {                                                                           \
    if(a.len != b.len) return false;                                                                                   \
    if(a.len == 0) return true;                                                                                        \
    if(!a.data || !b.data) return false;                                                                               \
    while(b.len--) {                                                                                                   \
      if(*b.data++ != *a.data++) return false;                                                                         \
    }                                                                                                                  \
    return true;                                                                                                       \
  }                                                                                                                    \
                                                                                                                       \
  bool PREFIX##_starts_with(VIEW_T a, VIEW_T b) {                                                                      \
    if(b.len > a.len) return false;                                                                                    \
    if(b.len == 0) return (a.len == 0 || a.data != NULL);                                                              \
    if(!a.data || !b.data) return false;                                                                               \
    while(b.len--) {                                                                                                   \
      if(*b.data++ != *a.data++) return false;                                                                         \
    }                                                                                                                  \
    return true;                                                                                                       \
  }                                                                                                                    \
                                                                                                                       \
  bool PREFIX##_ends_with(VIEW_T a, VIEW_T b) {                                                                        \
    if(b.len > a.len) return false;                                                                                    \
    if(b.len == 0) return (a.len == 0 || a.data != NULL);                                                              \
    if(!a.data || !b.data) return false;                                                                               \
    a.data += (a.len - b.len);                                                                                         \
    while(b.len--) {                                                                                                   \
      if(*b.data++ != *a.data++) return false;                                                                         \
    }                                                                                                                  \
    return true;                                                                                                       \
  }                                                                                                                    \
                                                                                                                       \
  bool PREFIX##_contains(VIEW_T a, VIEW_T b) {                                                                         \
    if(b.len > a.len) return false;                                                                                    \
    if(b.len == 0) return (a.len == 0 || a.data != NULL);                                                              \
    if(!a.data || !b.data) return false;                                                                               \
    usize_t max_start = a.len - b.len;                                                                                 \
    for(usize_t i = 0; i <= max_start; i++) {                                                                          \
      bool match = true;                                                                                               \
      for(usize_t j = 0; j < b.len; j++) {                                                                             \
        if(a.data[i + j] != b.data[j]) {                                                                               \
          match = false;                                                                                               \
          break;                                                                                                       \
        }                                                                                                              \
      }                                                                                                                \
      if(match) return true;                                                                                           \
    }                                                                                                                  \
    return false;                                                                                                      \
  }

ZN_DEFINE_VIEW_OPS(str, u8, strview_t)
ZN_DEFINE_VIEW_OPS(wstr, u32, wstrview_t)
#undef ZN_DEFINE_VIEW_OPS
