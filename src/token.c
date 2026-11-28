#include "include/token.h"

#define TOKEN_ENTRY(name, lcase, lexeme, category) \
  [TOK_##name] = {(const u8*)lcase, (const u8*)#lexeme, (const u8*)category},

typedef struct tokeninfo_t {
  const u8* name;
  const u8* lexeme;
  const u8* category;
} tokeninfo_t;

static const struct tokeninfo_t tokens_table[] = {

    TOKEN_ENTRY(NONE, "none", "none", "meta") TOKEN_ENTRY(EOF, "eof", "eof", "meta")
        TOKEN_ENTRY(IDENTIFIER, "idn", "idn", "meta")

#define T(name, lcase, lexeme) TOKEN_ENTRY(name, lcase, lexeme, "operator")
            TOK_OPR_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOKEN_ENTRY(name, lcase, lexeme, "keyword")
                TOK_KWD_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOKEN_ENTRY(name, lcase, lexeme, "primitive")
                    TOK_PRIM_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOKEN_ENTRY(name, lcase, lexeme, "delimiter")
                        TOK_DELIM_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOKEN_ENTRY(name, lcase, lexeme, "constant")
                            TOK_CONST_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOKEN_ENTRY(name, lcase, lexeme, "literal")
                                TOK_LIT_LIST(T)
#undef T
};

#undef TOKEN_ENTRY

#define TOKEN_COUNT (sizeof(tokens_table) / sizeof(tokens_table[0]))

static const tokeninfo_t* token_info(tokentype_t tt) {
  if (tt >= TOKEN_COUNT) return NULL;

  const tokeninfo_t* info = &tokens_table[tt];

  if (!info->name) return NULL;

  return info;
}

const u8* token_name(tokentype_t tt) {
  const tokeninfo_t* info = token_info(tt);
  return info ? info->name : (const u8*)"unknown";
}

const u8* token_lexeme(tokentype_t tt) {
  const tokeninfo_t* info = token_info(tt);
  return info ? info->lexeme : (const u8*)"invalid";
}

const u8* token_category(tokentype_t tt) {
  const tokeninfo_t* info = token_info(tt);
  return info ? info->category : (const u8*)"unknown";
}
