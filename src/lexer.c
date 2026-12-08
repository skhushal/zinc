#include "include/lexer.h"
#include "include/token.h"
#include "include/util.h"
#include "include/zn/str.h"
#include "include/zn/types.h"
#include "include/ztypes.h"
#include <stdio.h>
#include <stdlib.h>

#define X_LCASE(c) ((c >= 'A' && c <= 'Z') ? c + 32 : c)
#define X_NL(c) ((c == '\n') || (c == '\r'))
#define X_WS(c) (c == ' ' || c == '\t')
#define X_ALPHA(c) ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
#define X_DIGIT(c, base)                                                                                               \
  (((base) == 2)    ? ((c) >= '0' && (c) <= '1')                                                                       \
   : ((base) == 8)  ? ((c) >= '0' && (c) <= '7')                                                                       \
   : ((base) == 10) ? ((c) >= '0' && (c) <= '9')                                                                       \
   : ((base) == 16) ? (((c) >= '0' && (c) <= '9') || ((c) >= 'a' && (c) <= 'f') || ((c) >= 'A' && (c) <= 'F'))         \
                    : false)
#define X_ALNUM(c) ((X_ALPHA(c)) || (X_DIGIT(c, 10)))
#define X_DLM(c)                                                                                                       \
  (c == '(' || c == ')' || c == '{' || c == '}' || c == '[' || c == ']' || c == ',' || c == ':' || c == ';')
#define X_OPR_START(c)                                                                                                 \
  (c == '~' || c == '@' || c == '+' || c == '*' || c == '/' || c == '%' || c == '^' || c == '=' || c == '!' ||         \
   c == '?' || c == '-' || c == '&' || c == '|' || c == '<' || c == '>' || c == '.')

static inline bool at_end(const lexer_t* lx) {
  return lx->cursor >= lx->end;
}
static inline u8 n_peek(const lexer_t* lx, usize_t n) {
  usize_t remaining = (usize_t)(lx->end - lx->cursor);
  return n < remaining ? lx->cursor[n] : '\0';
}
static inline u8 n_advance(lexer_t* lx, usize_t n) {
  usize_t remaining = (usize_t)(lx->end - lx->cursor);
  if(n == 0 || n > remaining) return '\0';
  lx->cursor += n;
  return lx->cursor[-1];
}

static tokentype_t match_dlm(u8 c) {
  // clang-format off
  #define X(name, _, lex, __, ___) if(c == (u8)lex[0]) { return TOK_##name; }
    TOK_DLM_LIST(X)
  #undef X
  return TOK_ERR; // clang-format on
}
static tokentype_t match_opr(const lexer_t* lx, u16* out_len) {
  strview_t input = {
      .data = lx->cursor - 1,
      .len = (usize_t)(lx->end - (lx->cursor - 1)),
  };

  // clang-format off
  #define X_SW(a, b, c) str_starts_with(a, ((strview_t){(const u8*)b, c}))
  #define X(name, _, lex, __, len) \
  { if(X_SW(input, lex, len)) { \
    *out_len = len; return TOK_##name; \
  }}

  TOK_OPR_LIST(X)
  #undef X_SW
  #undef X
  // clang-format on

  *out_len = 1;
  return TOK_ERR;
}
static tokentype_t match_reserved(strview_t input) {
  // clang-format off
  #define X_EQ(a, b, c) str_equals(a, ((strview_t){(const u8*)b, c}))
  #define X(name, _, lex, __, len) { if(X_EQ(input, lex, len)) { return TOK_##name; } }
    TOK_KWD_LIST(X)
    TOK_PRI_LIST(X)
    TOK_CON_LIST(X)
  #undef X_EQ
  #undef X
  // clang-format on

  return TOK_IDN;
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
static znstatus_t push_dlm(u8 c, tokenbuf_t* tbuf, u32 offset) {
  tokentype_t tt = match_dlm(c);
  tokenflag_t flag = tt == TOK_ERR ? TOK_FLAG_INVALID : TOK_FLAG_NONE;
  return push_token(tbuf, (token_t){offset, 1, tt, flag});
}
static znstatus_t push_opr(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  u16 len = {0};
  tokentype_t tt = match_opr(lx, &len);
  tokenflag_t flag = tt == TOK_ERR ? TOK_FLAG_INVALID : TOK_FLAG_NONE;
  lx->cursor += len - 1;

  return push_token(tbuf, (token_t){offset, len, tt, flag});
}
static znstatus_t push_nloffset(lexer_t* lx, u32 offset) {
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

static znstatus_t lex_ws(lexer_t* lx) {
  while(!at_end(lx)) {
    u8 c = n_peek(lx, 0);

    // clang-format off
    #define X_IS(s) (n_peek(lx, 0) == s[0] && n_peek(lx, 1) == s[1])

    if(X_WS(c)) { n_advance(lx, 1); continue; }
    if(X_NL(c)) {
      u32 offset = (u32)(lx->cursor - lx->start);

      if(X_IS("\r\n")) n_advance(lx, 2);
      else n_advance(lx, 1);

      znstatus_t status = push_nloffset(lx, offset);
      if(status != ZNS_OK) return status;

      continue;
    }

    if(X_IS("//")) {
      while(!at_end(lx) && !X_NL(n_peek(lx, 0))) n_advance(lx, 1);
      continue;
    }
    if(X_IS("/*")) {
      n_advance(lx, 2);

      // TODO: support for nested comments
      while(!at_end(lx) && !X_IS("*/")) {
        if(X_NL(n_peek(lx, 0))) {
          u32 offset = (u32)(lx->cursor - lx->start);

          if(X_IS("\r\n")) n_advance(lx, 2);
          else n_advance(lx, 1);

          znstatus_t status = push_nloffset(lx, offset);
          if(status != ZNS_OK) return status;
        }
        else n_advance(lx, 1);
      }

      if(at_end(lx)) return ZNS_LEX_ERR;
      n_advance(lx, 2);
      continue;
    }

    #undef X_IS
    // clang-format on
    break;
  }

  return ZNS_OK;
}
static znstatus_t lex_idn(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  // clang-format off
  #define valid_idn (X_ALNUM(n_peek(lx, 0)) || n_peek(lx, 0) == '_')

  while(!at_end(lx) && valid_idn) { n_advance(lx, 1); }

  u16 len = (u16)((lx->cursor - lx->start) - offset);
  strview_t v = {lx->start + offset, len};
  tokentype_t tt = match_reserved(v);

  #undef valid_idn
  // clang-format on
  return push_token(tbuf, (token_t){offset, len, tt, TOK_FLAG_NONE});
}

static znstatus_t lex_num(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  u8 base = 10;
  if(lx->start[offset] == '0') {
    u8 prefix = X_LCASE(n_peek(lx, 0));
    if(prefix == 'b') {
      base = 2;
      n_advance(lx, 1);
    } else if(prefix == 'o') {
      base = 8;
      n_advance(lx, 1);
    } else if(prefix == 'x') {
      base = 16;
      n_advance(lx, 1);
    }
  }

  while(!at_end(lx) && (X_DIGIT(n_peek(lx, 0), base) || n_peek(lx, 0) == '_')) { n_advance(lx, 1); }

  tokentype_t type = TOK_INTL;

  // Float check (only applies if base 10 and followed by '.' not '..')
  if(base == 10 && n_peek(lx, 0) == '.' && n_peek(lx, 1) != '.' && n_peek(lx, 1) != '=') {
    type = TOK_FLOATL;
    n_advance(lx, 1); // consume '.'

    while(!at_end(lx) && (X_DIGIT(n_peek(lx, 0), 10) || n_peek(lx, 0) == '_')) { n_advance(lx, 1); }
  }

  u16 len = (u16)((lx->cursor - lx->start) - offset);
  bool valid = is_integer(lx->start + offset, len, base) || (type == TOK_FLOATL);

  tokenflag_t flag = valid ? TOK_FLAG_NONE : TOK_FLAG_INVALID;
  return push_token(tbuf, (token_t){offset, len, type, flag});
}
static znstatus_t lex_str(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  tokenflag_t flag = TOK_FLAG_NONE;

  while(!at_end(lx)) {
    u8 c = n_peek(lx, 0);

    if(c == '"') {
      n_advance(lx, 1);
      goto done;
    }

    if(X_NL(c)) {
      flag |= TOK_FLAG_INVALID;
      break;
    }

    if(c == '\\') {
      flag |= TOK_FLAG_ESCAPED;
      n_advance(lx, 1);

      if(at_end(lx) || X_NL(n_peek(lx, 0))) {
        flag |= TOK_FLAG_INVALID;
        break;
      }

      switch(n_peek(lx, 0)) {
      case '0':
      case 'n':
      case 'r':
      case 't':
      case '\\':
      case '"':
      case '\'':
        n_advance(lx, 1);
        break;

      default:
        flag |= TOK_FLAG_INVALID;
        n_advance(lx, 1);
        break;
      }

      continue;
    }

    n_advance(lx, 1);
  }

  if(at_end(lx)) { flag |= TOK_FLAG_INVALID; }

  // clang-format off
  done:
    return push_token(tbuf, (token_t){offset, (u16)((lx->cursor - lx->start) - offset), TOK_STRINGL, flag});
  // clang-format on
}
static znstatus_t lex_char(lexer_t* lx, tokenbuf_t* tbuf, u32 offset) {
  tokenflag_t flag = TOK_FLAG_NONE;

  if(at_end(lx) || X_NL(n_peek(lx, 0))) {
    flag = TOK_FLAG_INVALID;
    goto done;
  }

  if(n_peek(lx, 0) == '\\') {
    flag |= TOK_FLAG_ESCAPED;
    n_advance(lx, 1);

    if(at_end(lx) || X_NL(n_peek(lx, 0))) {
      flag |= TOK_FLAG_INVALID;
      goto done;
    }

    switch(n_peek(lx, 0)) {
    case '0':
    case 'n':
    case 'r':
    case 't':
    case '\\':
    case '\'':
    case '"':
      n_advance(lx, 1);
      break;

    default:
      flag |= TOK_FLAG_INVALID;
      n_advance(lx, 1);
      break;
    }
  } else {
    n_advance(lx, 1);
  }

  if(n_peek(lx, 0) == '\'') {
    n_advance(lx, 1);
  } else {
    flag |= TOK_FLAG_INVALID;
  }
  // clang-format off
  done:
    return push_token(tbuf, (token_t){offset, (u16)((lx->cursor - lx->start) - offset), TOK_CHARL, flag});
  // clang-format on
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

  if(lx->start[line_start] == '\r' && lx->start[line_start + 1] == '\n') {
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

    printf("%s:%u:%u %s '%.*s'\n", lx->filepath, line, column, token_name(tok.type), (int)tok.len, lexeme);
  }
}

znstatus_t lex(lexer_t* lx, tokenbuf_t* tbuf) {
  znstatus_t status = ZNS_OK;

  while(!at_end(lx)) {
    status = lex_ws(lx);
    if(status != ZNS_OK) return status;

    if(at_end(lx)) break;

    const u8* tok_start = lx->cursor;
    u32 offset = (u32)(tok_start - lx->start);
    u8 c = n_advance(lx, 1);

    if(X_DLM(c)) {
      status = push_dlm(c, tbuf, offset);
      if(status != ZNS_OK) return status;
      continue;
    }
    if(X_OPR_START(c)) {
      status = push_opr(lx, tbuf, offset);
      if(status != ZNS_OK) return status;
      continue;
    }

    switch(c) {
    case '"':
      status = lex_str(lx, tbuf, offset);
      break;
    case '\'':
      status = lex_char(lx, tbuf, offset);
      break;
    default:
      if(X_ALPHA(c) || c == '_') {
        status = lex_idn(lx, tbuf, offset);
      } else if(X_DIGIT(c, 10)) {
        status = lex_num(lx, tbuf, offset);
      } else {
        status = push_token(tbuf, (token_t){offset, 1, TOK_NON, TOK_FLAG_INVALID});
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

#undef X_LCASE
#undef X_NL
#undef X_WS
#undef X_ALPHA
#undef X_DIGIT
#undef X_ALNUM
#undef X_DLM
#undef X_OPR_START
