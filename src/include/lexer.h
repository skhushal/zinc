#ifndef ZN_LEXER_H
#define ZN_LEXER_H

#include <stdio.h>

#include "token.h"
#include "types.h"

typedef struct line_vec_t {
  u32* data;
  u32 len;
  u32 cap;
} line_vec_t;

// lexer_t { start: const *u8, cursor: const *u8, end: const *u8, filepath: const *u8, line: { data: *u32; len: u32, cap: u32 } }
typedef struct lexer_t {
  const u8* start;
  const u8* cursor;
  const u8* end;
  const u8* filepath;
  line_vec_t line;  // line-start-offsets vector
} lexer_t;

znstatus_t lex(lexer_t* lx, tokenbuf_t* tbuf);
void lex_dump(FILE* out, const lexer_t* lx, const tokenbuf_t* tbuf);

#endif
