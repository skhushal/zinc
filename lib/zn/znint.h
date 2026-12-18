#ifndef LIBZN_INTEGER_H
#define LIBZN_INTEGER_H

#include "zntypes.h"

#define I8_MIN INT8_MIN
#define U8_MIN 0
#define I8_MAX INT8_MAX
#define U8_MAX UINT8_MAX

#define I16_MIN INT16_MIN
#define U16_MIN 0
#define I16_MAX INT16_MAX
#define U16_MAX UINT16_MAX

#define I32_MIN INT32_MIN
#define U32_MIN 0U
#define I32_MAX INT32_MAX
#define U32_MAX UINT32_MAX

#define I64_MIN INT64_MIN
#define U64_MIN 0ULL
#define I64_MAX INT64_MAX
#define U64_MAX UINT64_MAX

#define ZN_DEFINE_INT_COMMON(PREFIX, T)                                                                                \
  static inline T PREFIX##_min(T a, T b) {                                                                             \
    return a < b ? a : b;                                                                                              \
  }                                                                                                                    \
  static inline T PREFIX##_max(T a, T b) {                                                                             \
    return a > b ? a : b;                                                                                              \
  }                                                                                                                    \
  static inline T PREFIX##_clamp(T value, T low, T high) {                                                             \
    if(low > high) {                                                                                                   \
      T temp = low;                                                                                                    \
      low = high;                                                                                                      \
      high = temp;                                                                                                     \
    }                                                                                                                  \
    return value < low ? low : value > high ? high : value;                                                            \
  }

#define ZN_DEFINE_SIGNED_OPS(PREFIX, T)                                                                                \
  ZN_DEFINE_INT_COMMON(PREFIX, T)                                                                                      \
  static inline comparison_t PREFIX##_sign(T a) {                                                                      \
    return a < 0 ? ZN_COMP_LT : a == 0 ? ZN_COMP_EQ : ZN_COMP_GT;                                                      \
  }

#define ZN_DEFINE_UNSIGNED_OPS(PREFIX, T)                                                                              \
  ZN_DEFINE_INT_COMMON(PREFIX, T)                                                                                      \
  static inline comparison_t PREFIX##_sign(T a) {                                                                      \
    return a == 0 ? ZN_COMP_EQ : ZN_COMP_GT;                                                                           \
  }

ZN_DEFINE_SIGNED_OPS(i8, i8)
ZN_DEFINE_UNSIGNED_OPS(u8, u8)
ZN_DEFINE_SIGNED_OPS(i16, i16)
ZN_DEFINE_UNSIGNED_OPS(u16, u16)
ZN_DEFINE_SIGNED_OPS(i32, i32)
ZN_DEFINE_UNSIGNED_OPS(u32, u32)
ZN_DEFINE_SIGNED_OPS(i64, i64)
ZN_DEFINE_UNSIGNED_OPS(u64, u64)

#undef ZN_DEFINE_UNSIGNED_OPS
#undef ZN_DEFINE_SIGNED_OPS
#undef ZN_DEFINE_INT_COMMON

#endif
