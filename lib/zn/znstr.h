#ifndef LIBZN_STRING_H
#define LIBZN_STRING_H

#include "zntypes.h"

typedef u8 (*u8_map_fn)(u8);
typedef u32 (*u32_map_fn)(u32);

void cstr_lower(u8* s);
void cstr_map(u8* s, u8_map_fn f);
usize_t cstr_len(const u8* s);
comparison_t cstr_compare(const u8* a, const u8* b);
bool cstr_equals(const u8* a, const u8* b);
bool cstr_starts_with(const u8* a, const u8* b);
bool cstr_ends_with(const u8* a, const u8* b);
bool cstr_contains(const u8* a, const u8* b);

void str_lower(str_t s);
void str_map(str_t s, u8_map_fn f);
comparison_t str_compare(strview_t a, strview_t b);
bool str_equals(strview_t a, strview_t b);
bool str_starts_with(strview_t a, strview_t b);
bool str_ends_with(strview_t a, strview_t b);
bool str_contains(strview_t a, strview_t b);

void wstr_lower(wstr_t s);
void wstr_map(wstr_t s, u32_map_fn f);
comparison_t wstr_compare(wstrview_t a, wstrview_t b);
bool wstr_equals(wstrview_t a, wstrview_t b);
bool wstr_starts_with(wstrview_t a, wstrview_t b);
bool wstr_ends_with(wstrview_t a, wstrview_t b);
bool wstr_contains(wstrview_t a, wstrview_t b);

#endif
