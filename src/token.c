#include "include/token.h"

// clang-format off
#define X_U8(s) ((const u8*)(s))
#define X(name, nstr, lstr, cat, len) [TOK_##name] = {X_U8(nstr), X_U8(lstr), X_U8(cat), len},
static const tokeninfo_t tokens_table[] = {
  TOK_LEX_LIST(X)
  TOK_OPR_LIST(X)
  TOK_KWD_LIST(X)
  TOK_PRI_LIST(X)
  TOK_DLM_LIST(X)
  TOK_CON_LIST(X)
  TOK_LIT_LIST(X)
};
#undef X
#undef X_U8
// clang-format on

const tokeninfo_t* token_get_info(tokentype_t tt) {
  if((u32)tt >= sizeof(tokens_table) / sizeof(*tokens_table)) return NULL;
  const tokeninfo_t* ti = &tokens_table[tt];
  return ti->name ? ti : NULL;
}

const u8* token_name(tokentype_t tt) {
  const tokeninfo_t* ti = token_get_info(tt);
  return ti ? ti->name : (const u8*)"<invalid-token>";
}

const u8* token_lexeme(tokentype_t tt) {
  const tokeninfo_t* ti = token_get_info(tt);
  return ti ? ti->lexeme : (const u8*)"<invalid-lexeme>";
}

const u8* token_category(tokentype_t tt) {
  const tokeninfo_t* ti = token_get_info(tt);
  return ti ? ti->category : (const u8*)"<invalid-category>";
}
