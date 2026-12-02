#include "include/token.h"

#define TOK_UNDEFINED_NAME "<undefined-token>"
#define TOK_UNDEFINED_LEXEME "<undefined-lexeme>"
#define TOK_UNDEFINED_CATEGORY "<undefined-category>"

typedef struct tokeninfo_t {
  const u8* name;
  const u8* lexeme;
  const u8* category;
} tokeninfo_t;

static const tokeninfo_t tokens_table[] = {
#define TOK_ENTRY(name, lcase, lexeme, category)                                                                       \
  [TOK_##name] = {(const u8*)lcase, (const u8*)lexeme, (const u8*)category}
    TOK_ENTRY(NONE, "none", "none", "meta"), TOK_ENTRY(EOF, "eof", "eof", "meta"),
    TOK_ENTRY(IDENTIFIER, "idn", "idn", "meta"),

#define T(name, lcase, lexeme) TOK_ENTRY(name, lcase, lexeme, "operator"),
    TOK_OPR_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOK_ENTRY(name, lcase, lexeme, "keyword"),
        TOK_KWD_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOK_ENTRY(name, lcase, lexeme, "primitive"),
            TOK_PRIM_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOK_ENTRY(name, lcase, lexeme, "delimiter"),
                TOK_DELIM_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOK_ENTRY(name, lcase, lexeme, "constant"),
                    TOK_CONST_LIST(T)
#undef T

#define T(name, lcase, lexeme) TOK_ENTRY(name, lcase, lexeme, "literal"),
                        TOK_LIT_LIST(T)
#undef T
#undef TOK_ENTRY
};

static const tokeninfo_t* token_info(tokentype_t tt) {
  if(tt >= (sizeof(tokens_table) / sizeof(tokens_table[0]))) return NULL;
  const tokeninfo_t* info = &tokens_table[tt];
  if(!info->name) return NULL;
  return info;
}

const u8* token_name(tokentype_t tt) {
  const tokeninfo_t* info = token_info(tt);
  return info ? info->name : (const u8*)TOK_UNDEFINED_NAME;
}

const u8* token_lexeme(tokentype_t tt) {
  const tokeninfo_t* info = token_info(tt);
  return info ? info->lexeme : (const u8*)TOK_UNDEFINED_LEXEME;
}

const u8* token_category(tokentype_t tt) {
  const tokeninfo_t* info = token_info(tt);
  return info ? info->category : (const u8*)TOK_UNDEFINED_CATEGORY;
}

#undef TOK_UNDEFINED_NAME
#undef TOK_UNDEFINED_LEXEME
#undef TOK_UNDEFINED_CATEGORY
