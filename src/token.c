#include "token.h"

#define X_U8(s) ((const u8*)(s))

static const tokinfo_t tokens_table[TOK_LITERAL_END] = {// clang-format off
  #define X(ID, NAME, LEXEME, CATEGORY, LENGTH) [TOK_##ID] = {X_U8(NAME), X_U8(LEXEME), TOK_##CATEGORY, LENGTH},
  TOK_ALL_LIST(X)
  #undef X
}; // clang-format on

bool tok_is_valid(toktype_t type) {
  if(type >= TOK_LITERAL_END) return false;
  return (tokens_table[type].name != NULL);
}

bool tok_is_category(toktype_t type, tokcategory_t category) {
  if(!tok_is_valid(type)) return false;
  if(category <= TOK_CATEGORY_BEGIN || category >= TOK_CATEGORY_END) return false;
  return tokens_table[type].category == category;
}

bool tok_is_fixed(toktype_t type) {
  if(!tok_is_valid(type)) return false;
  return (tokens_table[type].lexeme_len != 0);
}

const tokinfo_t* tok_get_info(toktype_t type) {
  return tok_is_valid(type) ? &tokens_table[type] : NULL;
}

const u8* tok_get_name(toktype_t type) {
  const tokinfo_t* ti = tok_get_info(type);
  return ti ? ti->name : NULL;
}

const u8* tok_get_lexeme(toktype_t type) {
  const tokinfo_t* ti = tok_get_info(type);
  return ti ? ti->lexeme : NULL;
}

tokcategory_t tok_get_category(toktype_t type) {
  const tokinfo_t* ti = tok_get_info(type);
  return ti ? ti->category : TOK_CATEGORY_END;
}

const u8* tok_get_category_name(tokcategory_t category) { // clang-format off
  #define X(ID, NAME) case TOK_##ID: return (X_U8(NAME));
  switch (category) {
    TOK_CATEGORY_LIST(X)
    case TOK_CATEGORY_BEGIN:
    case TOK_CATEGORY_END: return NULL;
  }
  #undef X
} // clang-format on

#undef X_U8
