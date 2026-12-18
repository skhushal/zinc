#ifndef LIBZN_FLOAT_H
#define LIBZN_FLOAT_H

#include "zntypes.h"

#define F32_MIN __FLT_MIN__
#define F32_TRUE_MIN __FLT_DENORM_MIN__
#define F32_MAX __FLT_MAX__
#define F32_LOWEST (-__FLT_MAX__)
#define F32_EPSILON __FLT_EPSILON__
#define F32_MANT_DIG __FLT_MANT_DIG__
#define F32_NAN (__builtin_nanf(""))
#define F32_INFINITY (__builtin_inff())

#define F64_MIN __DBL_MIN__
#define F64_TRUE_MIN __DBL_DENORM_MIN__
#define F64_MAX __DBL_MAX__
#define F64_LOWEST (-__DBL_MAX__)
#define F64_EPSILON __DBL_EPSILON__
#define F64_MANT_DIG __DBL_MANT_DIG__
#define F64_NAN (__builtin_nan(""))
#define F64_INFINITY (__builtin_inf())

#define F32_PI 3.14159265358979323846f
#define F32_TAU 6.28318530717958647692f
#define F32_E 2.71828182845904523536f
#define F32_SQRT2 1.41421356237309504880f
#define F32_SQRT3 1.73205080756887729352f
#define F32_LN2 0.69314718055994530942f
#define F32_LN10 2.30258509299404568402f
#define F32_LOG2E 1.44269504088896340736f
#define F32_LOG10E 0.43429448190325182765f

#define F64_PI 3.14159265358979323846
#define F64_TAU 6.28318530717958647692
#define F64_E 2.71828182845904523536
#define F64_SQRT2 1.41421356237309504880
#define F64_SQRT3 1.73205080756887729352
#define F64_LN2 0.69314718055994530942
#define F64_LN10 2.30258509299404568402
#define F64_LOG2E 1.44269504088896340736
#define F64_LOG10E 0.43429448190325182765

static inline f32 f32_min(f32 a, f32 b) {
  return a < b ? a : b;
}
static inline f32 f32_max(f32 a, f32 b) {
  return a > b ? a : b;
}
static inline f32 f32_clamp(f32 value, f32 low, f32 high) {
  if(low > high) {
    f32 temp = low;
    low = high;
    high = temp;
  }
  return value < low ? low : value > high ? high : value;
}
static inline f64 f64_min(f64 a, f64 b) {
  return a < b ? a : b;
}
static inline f64 f64_max(f64 a, f64 b) {
  return a > b ? a : b;
}
static inline f64 f64_clamp(f64 value, f64 low, f64 high) {
  if(low > high) {
    f64 temp = low;
    low = high;
    high = temp;
  }
  return value < low ? low : value > high ? high : value;
}
static inline bool f32_is_nan(f32 value) {
  return __builtin_isnan(value);
}
static inline bool f32_is_infinite(f32 value) {
  return __builtin_isinf(value);
}
static inline bool f32_is_finite(f32 value) {
  return __builtin_isfinite(value);
}
static inline bool f64_is_nan(f64 value) {
  return __builtin_isnan(value);
}
static inline bool f64_is_infinite(f64 value) {
  return __builtin_isinf(value);
}
static inline bool f64_is_finite(f64 value) {
  return __builtin_isfinite(value);
}

#endif
