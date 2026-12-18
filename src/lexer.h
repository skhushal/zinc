#ifndef ZN_LEXER_H
#define ZN_LEXER_H

#include "token.h"

// linebuf_t { data: *u32, len: u32, cap: u32 }
typedef struct linebuf_t {
  u32* data;
  u32 len;
  u32 cap;
} linebuf_t;

// lexer_t { start: *const u8, cursor: *const u8, end: *const u8, filepath: *const u8, line: linebuf_t }
typedef struct lexer_t {
  const u8* start;
  const u8* cursor;
  const u8* end;
  const u8* filepath;
  linebuf_t line_offsets; // line-start-offsets buffer
} lexer_t;

znstatus_t lex(lexer_t* lx, tokbuf_t* tbuf);
void lex_dump(const lexer_t* lx, const tokbuf_t* tbuf);

#endif
