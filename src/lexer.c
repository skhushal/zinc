#include "include/lexer.h"
#include "include/token.h"
#include "include/ztypes.h"
#include "include/util.h"
#include "include/zn/str.h"
#include <stdio.h>
#include <stdlib.h>

static inline bool is_cursor_at_end(const lexer_t* lx) {
  return lx->cursor >= lx->end;
}
static inline u8 peek(const lexer_t* lx) {
  return is_cursor_at_end(lx) ? '\0' : *(lx->cursor);
}
static inline u8 peek_next(const lexer_t* lx) {
  return lx->end - lx->cursor >= 2 ? lx->cursor[1] : '\0';
}
static inline u8 advance(lexer_t* lx) {
  return is_cursor_at_end(lx) ? '\0' : *(lx->cursor++);
}

static znstatus_t push_token(tokenbuf_t* tbuf, token_t tok) {
  if(tbuf->len >= tbuf->cap) {
    u32 new_cap = tbuf->cap ? tbuf->cap * 2 : ZND_TOKBUF_CAPACITY;
    token_t* tmp = realloc(tbuf->data, new_cap * sizeof(*tmp));
    if(!tmp) return ZNS_ALLOC_ERR;

    tbuf->data = tmp;
    tbuf->cap = new_cap;
  }

  tbuf->data[tbuf->len] = tok;
  tbuf->len += 1;
  return ZNS_OK;
}

static tokentype_t match_dlm(u8 c) {
  // clang-format off
  #define X(name, lcase, lex, cat, len) if(c == (u8)lex[0]) { return TOK_##name; }
    TOK_DLM_LIST(X)
  #undef X
  return TOK_ERROR; // clang-format on
}
static znstatus_t push_dlm(u8 c, tokenbuf_t* tbuf, u32 offset) {
  tokentype_t tt = match_dlm(c);
  tokenflag_t flag = tt == TOK_ERROR ? TOK_FLAG_INVALID : TOK_FLAG_NONE;
  return push_token(tbuf, (token_t){offset, 1, tt, flag});
}

static tokentype_t match_opr(lexer_t* lx, u16* out_len) {
  strview_t input = {
      .data = lx->cursor - 1,
      .len = (usize_t)(lx->end - (lx->cursor - 1)),
  };

  // clang-format off
  #define X(name, lcase, lexeme, category, length) \
    {                                               \
      static const u8 opr[] = lexeme;               \
      if(str_starts_with(input, (strview_t){opr, length})) { \
        *out_len = length;                          \
        lx->cursor += length - 1;                   \
        return TOK_##name;                          \
      }                                             \
    }

  TOK_OPR_LIST(X)
  #undef X
  // clang-format on

  *out_len = 1;
  return TOK_ERROR;
}
static znstatus_t push_opr(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  u16 len = {0};
  tokentype_t tt = match_opr(lx, &len);
  tokenflag_t flag = tt == TOK_ERROR ? TOK_FLAG_INVALID : TOK_FLAG_NONE;
  return push_token(tbuf, (token_t){offset, len, tt, flag});
}

static tokentype_t match_reserved(strview_t input) {
  // clang-format off
  #define X(name, lcase, lexeme, category, length)      \
    {                                                   \
      static const u8 kwd[] = lexeme;                   \
      if(str_equals(input, (strview_t){kwd, length})) { \
        return TOK_##name;                              \
      }                                                 \
    }

    TOK_KWD_LIST(X)
    TOK_PRI_LIST(X)
    TOK_CON_LIST(X)
  #undef X
  // clang-format on

  return TOK_IDENTIFIER;
}

static znstatus_t append_newloff(lexer_t* lx, u32 offset) {
  line_vec_t* vec = &lx->line;

  if(vec->len >= vec->cap) {
    u32 new_cap = vec->cap ? vec->cap * 2 : ZND_NLBUF_CAPACITY;
    u32* tmp = realloc(vec->data, new_cap * sizeof(*tmp));

    if(!tmp) return ZNS_ALLOC_ERR;

    vec->data = tmp;
    vec->cap = new_cap;
  }

  vec->data[vec->len] = offset;
  vec->len += 1;

  return ZNS_OK;
}

static znstatus_t lex_whitespace(lexer_t* lx) {
  while(!is_cursor_at_end(lx)) {
    u8 c = peek(lx);

    // newline: '\n' OR '\r' OR '\r''\n'
    if(is_nl(c)) {
      u32 offset = (u32)(lx->cursor - lx->start);

      if(c == '\r' && peek_next(lx) == '\n') {
        advance(lx);
        advance(lx);
      } else {
        advance(lx);
      }

      znstatus_t status = append_newloff(lx, offset);
      if(status != ZNS_OK) return status;

      continue;
    }

    // whitespace: '\t' OR ' '
    if(is_ws(c)) {
      advance(lx);
      continue;
    }

    // Line comment
    if(c == '/' && peek_next(lx) == '/') {
      while(!is_cursor_at_end(lx) && !is_nl(peek(lx))) advance(lx);

      continue;
    }

    // Block comment
    if(c == '/' && peek_next(lx) == '*') {
      advance(lx);
      advance(lx);

      while(!is_cursor_at_end(lx) && !(peek(lx) == '*' && peek_next(lx) == '/')) {
        if(is_nl(peek(lx))) {
          u32 offset = (u32)(lx->cursor - lx->start);

          if(peek(lx) == '\r' && peek_next(lx) == '\n') {
            advance(lx);
            advance(lx);
          } else {
            advance(lx);
          }

          znstatus_t status = append_newloff(lx, offset);
          if(status != ZNS_OK) return status;
        } else {
          advance(lx);
        }
      }

      if(is_cursor_at_end(lx)) return ZNS_LEX_ERR;
      advance(lx);
      advance(lx);
      continue;
    }

    break;
  }

  return ZNS_OK;
}
static znstatus_t lex_identifier(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  while(!is_cursor_at_end(lx) && (is_alnum(peek(lx)) || peek(lx) == '_')) { advance(lx); }

  u16 len = (u16)((lx->cursor - lx->start) - offset);
  strview_t input = {lx->start + offset, len};
  tokentype_t tt = match_reserved(input);

  return push_token(tbuf, (token_t){offset, len, tt, TOK_FLAG_NONE});
}
static znstatus_t lex_number(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  u8 base = 10;

  if(lx->start[offset] == '0') {
    u8 prefix = to_lower(peek(lx));
    if(prefix == 'b') {
      base = 2;
      advance(lx);
    } else if(prefix == 'o') {
      base = 8;
      advance(lx);
    } else if(prefix == 'x') {
      base = 16;
      advance(lx);
    }
  }

  while(!is_cursor_at_end(lx) && (is_digit(peek(lx), base) || peek(lx) == '_')) { advance(lx); }

  tokentype_t type = TOK_INTL;

  // Float check (only applies if base 10 and followed by '.' not '..')
  if(base == 10 && peek(lx) == '.' && peek_next(lx) != '.' && peek_next(lx) != '=') {
    type = TOK_FLOATL;
    advance(lx); // consume '.'

    while(!is_cursor_at_end(lx) && (is_digit(peek(lx), 10) || peek(lx) == '_')) { advance(lx); }
  }

  u16 len = (u16)((lx->cursor - lx->start) - offset);
  bool valid = is_integer(lx->start + offset, len, base) || (type == TOK_FLOATL);

  tokenflag_t flag = valid ? TOK_FLAG_NONE : TOK_FLAG_INVALID;
  return push_token(tbuf, (token_t){offset, len, type, flag});
}
static znstatus_t lex_string(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  tokenflag_t flag = TOK_FLAG_NONE;

  while(!is_cursor_at_end(lx)) {
    u8 c = peek(lx);

    if(c == '"') {
      advance(lx);
      goto done;
    }

    if(is_nl(c)) {
      flag |= TOK_FLAG_INVALID;
      break;
    }

    if(c == '\\') {
      flag |= TOK_FLAG_ESCAPED;
      advance(lx);

      if(is_cursor_at_end(lx) || is_nl(peek(lx))) {
        flag |= TOK_FLAG_INVALID;
        break;
      }

      switch(peek(lx)) {
        case '0':
        case 'n':
        case 'r':
        case 't':
        case '\\':
        case '"':
        case '\'':
          advance(lx);
          break;

        default:
          flag |= TOK_FLAG_INVALID;
          advance(lx);
          break;
      }

      continue;
    }

    advance(lx);
  }

  if(is_cursor_at_end(lx)) {
    flag |= TOK_FLAG_INVALID;
  }

  done:
    return push_token(tbuf, (token_t){
      offset,
      (u16)((lx->cursor - lx->start) - offset),
      TOK_STRINGL,
      flag
    });
}
static znstatus_t lex_char(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  tokenflag_t flag = TOK_FLAG_NONE;

  if(is_cursor_at_end(lx) || is_nl(peek(lx))) {
    flag = TOK_FLAG_INVALID;
    goto done;
  }

  if(peek(lx) == '\\') {
    flag |= TOK_FLAG_ESCAPED;
    advance(lx);

    if(is_cursor_at_end(lx) || is_nl(peek(lx))) {
      flag |= TOK_FLAG_INVALID;
      goto done;
    }

    switch(peek(lx)) {
      case '0':
      case 'n':
      case 'r':
      case 't':
      case '\\':
      case '\'':
      case '"':
        advance(lx);
        break;

      default:
        flag |= TOK_FLAG_INVALID;
        advance(lx);
        break;
    }
  } else {
    advance(lx);
  }

  if(peek(lx) == '\'') {
    advance(lx);
  } else {
    flag |= TOK_FLAG_INVALID;
  }

  done:
    return push_token(tbuf, (token_t){
      offset,
      (u16)((lx->cursor - lx->start) - offset),
      TOK_CHARL,
      flag
    });
}

static u32 line_for_offset(const lexer_t* lx, u32 offset) {
  u32 lo = 0;
  u32 hi = lx->line.len;

  while(lo < hi) {
    u32 mid = lo + (hi - lo) / 2;

    if(lx->line.data[mid] < offset) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }

  return lo + 1;
}
static u32 column_for_offset(const lexer_t* lx, u32 offset) {
  u32 lo = 0;
  u32 hi = lx->line.len;

  while(lo < hi) {
    u32 mid = lo + (hi - lo) / 2;

    if(lx->line.data[mid] < offset) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }

  if(lo == 0) return offset + 1;

  u32 line_start = lx->line.data[lo - 1];

  if(lx->start[line_start] == '\r' &&
     lx->start[line_start + 1] == '\n') {
    line_start += 2;
  } else {
    line_start += 1;
  }

  return offset - line_start + 1;
}

void lex_dump(const lexer_t* lx, const tokenbuf_t* tbuf) {
  for(u32 i = 0; i < tbuf->len; ++i) {
    token_t tok = tbuf->data[i];
    const u8* lexeme = lx->start + tok.offset;

    u32 line = line_for_offset(lx, tok.offset);
    u32 column = column_for_offset(lx, tok.offset);
    printf("%s '%.*s' %s:%u:%u\n", token_name(tok.type),(int)tok.len, lexeme, lx->filepath, line, column);
  }
}

znstatus_t lex(lexer_t* lx, tokenbuf_t* tbuf) {
  znstatus_t status = ZNS_OK;

  while(!is_cursor_at_end(lx)) {
    status = lex_whitespace(lx);
    if(status != ZNS_OK) return status;

    if(is_cursor_at_end(lx)) break;

    const u8* tok_start = lx->cursor;
    u32 offset = (u32)(tok_start - lx->start);
    u8 c = advance(lx);

    if(is_dlm(c)) {
      status = push_dlm(c, tbuf, offset);
      if(status != ZNS_OK) return status;
      continue;
    }
    if(is_opr_start(c)) {
      status = push_opr(lx, tbuf, offset);
      if(status != ZNS_OK) return status;
      continue;
    }

    switch(c) {
    case '"':
      status = lex_string(lx, tbuf, offset);
      break;
    case '\'':
      status = lex_char(lx, tbuf, offset);
      break;
    default:
      if(is_alpha(c) || c == '_') {
        status = lex_identifier(lx, tbuf, offset);
      } else if(is_digit(c, 10)) {
        status = lex_number(lx, tbuf, offset);
      } else {
        status = push_token(tbuf, (token_t){offset, 1, TOK_NONE, TOK_FLAG_INVALID});
      }
      break;
    }

    if(status != ZNS_OK) return status;
  }

  token_t teof = (token_t){
      .offset = (u32)(lx->end - lx->start),
      .len = 0,
      .type = TOK_EOF,
      .flag = TOK_FLAG_NONE,
  };

  status = push_token(tbuf, teof);

  return status;
}
