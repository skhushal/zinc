#ifndef ZN_TOKEN_H
#define ZN_TOKEN_H

#include "ztypes.h"

// TOKENDEF = X(NAME, NAME_STRING, LEXEME_STRING, CATEGORY_STRING, LEN_INTEGER)
#define TOK_LEX_LIST(X)                                                                                                \
  X(ERROR, "error", ".err", "lexword", 0)                                                                              \
  X(NONE, "none", ".non", "lexword", 0)                                                                                \
  X(EOF, "eof", ".eof", "lexword", 0)                                                                                  \
  X(IDENTIFIER, "identifier", ".idn", "lexword", 0)
#define TOK_OPR_LIST(X)                                                                                                \
  X(TILDE, "tilde", "~", "operator", 1)                                                                                \
  X(AT, "at", "@", "operator", 1)                                                                                      \
  X(ADD_ASSIGN, "add_assign", "+=", "operator", 2)                                                                     \
  X(PLUS, "plus", "+", "operator", 1)                                                                                  \
  X(POW, "pow", "**", "operator", 2)                                                                     \
  X(MUL_ASSIGN, "mul_assign", "*=", "operator", 2)                                                                     \
  X(ASTERISK, "asterisk", "*", "operator", 1)                                                                          \
  X(DIV_ASSIGN, "div_assign", "/=", "operator", 2)                                                                     \
  X(SLASH, "slash", "/", "operator", 1)                                                                                \
  X(MOD_ASSIGN, "mod_assign", "%=", "operator", 2)                                                                     \
  X(PERCENT, "percent", "%", "operator", 1)                                                                            \
  X(XOR_ASSIGN, "xor_assign", "^=", "operator", 2)                                                                     \
  X(CARET, "caret", "^", "operator", 1)                                                                                \
  X(EQ, "eq", "==", "operator", 2)                                                                                     \
  X(FARROW, "farrow", "=>", "operator", 2)                                                                             \
  X(ASSIGN, "assign", "=", "operator", 1)                                                                              \
  X(NEQ, "neq", "!=", "operator", 2)                                                                                   \
  X(BANG, "bang", "!", "operator", 1)                                                                                  \
  X(SUB_ASSIGN, "sub_assign", "-=", "operator", 2)                                                                     \
  X(ARROW, "arrow", "->", "operator", 2)                                                                               \
  X(MINUS, "minus", "-", "operator", 1)                                                                                \
  X(NIL_COALESCE_ASSIGN, "nil_coalesce_assign", "?\?=", "operator", 3)                                                 \
  X(NIL_COALESCE, "nil_coalesce", "??", "operator", 2)                                                                 \
  X(QUESTION_DOT, "question_dot", "?.", "operator", 2)                                                                 \
  X(QUESTION, "question", "?", "operator", 1)                                                                          \
  X(LOGICAL_AND_ASSIGN, "logical_and_assign", "&&=", "operator", 3)                                                    \
  X(LOGICAL_AND, "logical_and", "&&", "operator", 2)                                                                   \
  X(AND_ASSIGN, "and_assign", "&=", "operator", 2)                                                                     \
  X(AMPERSAND, "ampersand", "&", "operator", 1)                                                                        \
  X(LOGICAL_OR_ASSIGN, "logical_or_assign", "||=", "operator", 3)                                                      \
  X(LOGICAL_OR, "logical_or", "||", "operator", 2)                                                                     \
  X(OR_ASSIGN, "or_assign", "|=", "operator", 2)                                                                       \
  X(PIPE, "pipe", "|", "operator", 1)                                                                                  \
  X(RSHIFT_ASSIGN, "rshift_assign", ">>=", "operator", 3)                                                              \
  X(RSHIFT, "rshift", ">>", "operator", 2)                                                                             \
  X(GTE, "gte", ">=", "operator", 2)                                                                                   \
  X(GT, "gt", ">", "operator", 1)                                                                                      \
  X(SPACESHIP, "spaceship", "<=>", "operator", 3)                                                                      \
  X(LSHIFT_ASSIGN, "lshift_assign", "<<=", "operator", 3)                                                              \
  X(LSHIFT, "lshift", "<<", "operator", 2)                                                                             \
  X(LTE, "lte", "<=", "operator", 2)                                                                                   \
  X(LT, "lt", "<", "operator", 1)                                                                                      \
  X(ELLIPSIS, "ellipsis", "...", "operator", 3)                                                                        \
  X(INCLUSIVE_RANGE, "inclusive_range", "..=", "operator", 3)                                                          \
  X(RANGE, "range", "..", "operator", 2)                                                                               \
  X(DEREF, "deref", ".*", "operator", 2)                                                                               \
  X(DOT, "dot", ".", "operator", 1)
#define TOK_KWD_LIST(X)                                                                                                \
  X(ALIGNOF, "alignof", "alignof", "keyword", 7)                                                                       \
  X(ASM, "asm", "asm", "keyword", 3)                                                                                   \
  X(AS, "as", "as", "keyword", 2)                                                                                      \
  X(BREAK, "break", "break", "keyword", 5)                                                                             \
  X(CATCH, "catch", "catch", "keyword", 5)                                                                             \
  X(CONST, "const", "const", "keyword", 5)                                                                             \
  X(CONTINUE, "continue", "continue", "keyword", 8)                                                                    \
  X(DEFAULT, "default", "default", "keyword", 7)                                                                       \
  X(DEFER, "defer", "defer", "keyword", 5)                                                                             \
  X(ELSE, "else", "else", "keyword", 4)                                                                                \
  X(ENUM, "enum", "enum", "keyword", 4)                                                                                \
  X(FN, "fn", "fn", "keyword", 2)                                                                                      \
  X(GOTO, "goto", "goto", "keyword", 4)                                                                                \
  X(IF, "if", "if", "keyword", 2)                                                                                      \
  X(IN, "in", "in", "keyword", 2)                                                                                      \
  X(IS, "is", "is", "keyword", 2)                                                                                      \
  X(LOOP, "loop", "loop", "keyword", 4)                                                                                \
  X(OFFSETOF, "offsetof", "offsetof", "keyword", 8)                                                                    \
  X(PROP, "prop", "prop", "keyword", 4)                                                                                \
  X(PUB, "pub", "pub", "keyword", 3)                                                                                   \
  X(RETURN, "return", "return", "keyword", 6)                                                                          \
  X(SIZEOF, "sizeof", "sizeof", "keyword", 6)                                                                          \
  X(STRUCT, "struct", "struct", "keyword", 6)                                                                          \
  X(TUPLE, "tuple", "tuple", "keyword", 5)                                                                             \
  X(TYPEOF, "typeof", "typeof", "keyword", 6)                                                                          \
  X(USE, "use", "use", "keyword", 3)                                                                                   \
  X(VAR, "var", "var", "keyword", 3)                                                                                   \
  X(WITH, "with", "with", "keyword", 4)
#define TOK_PRI_LIST(X)                                                                                                \
  X(BOOL, "bool", "bool", "primitive", 4)                                                                              \
  X(I8, "i8", "i8", "primitive", 2)                                                                                    \
  X(I16, "i16", "i16", "primitive", 3)                                                                                 \
  X(I32, "i32", "i32", "primitive", 3)                                                                                 \
  X(I64, "i64", "i64", "primitive", 3)                                                                                 \
  X(U8, "u8", "u8", "primitive", 2)                                                                                    \
  X(U16, "u16", "u16", "primitive", 3)                                                                                 \
  X(U32, "u32", "u32", "primitive", 3)                                                                                 \
  X(U64, "u64", "u64", "primitive", 3)                                                                                 \
  X(F32, "f32", "f32", "primitive", 3)                                                                                 \
  X(F64, "f64", "f64", "primitive", 3)
#define TOK_DLM_LIST(X)                                                                                                \
  X(LPAREN, "lparen", "(", "delimiter", 1)                                                                             \
  X(RPAREN, "rparen", ")", "delimiter", 1)                                                                             \
  X(LBRACE, "lbrace", "{", "delimiter", 1)                                                                             \
  X(RBRACE, "rbrace", "}", "delimiter", 1)                                                                             \
  X(LBRACKET, "lbracket", "[", "delimiter", 1)                                                                         \
  X(RBRACKET, "rbracket", "]", "delimiter", 1)                                                                         \
  X(COMMA, "comma", ",", "delimiter", 1)                                                                               \
  X(COLON, "colon", ":", "delimiter", 1)                                                                               \
  X(SEMICOLON, "semicolon", ";", "delimiter", 1)
#define TOK_CON_LIST(X)                                                                                                \
  X(INF, "inf", "inf", "constant", 3)                                                                                  \
  X(NAN, "nan", "nan", "constant", 3)                                                                                  \
  X(NIL, "nil", "nil", "constant", 3)                                                                                  \
  X(TRUE, "true", "true", "constant", 4)                                                                               \
  X(FALSE, "false", "false", "constant", 5)                                                                            \
  X(UNDEFINED, "undefined", "undefined", "constant", 9)
#define TOK_LIT_LIST(X)                                                                                                \
  X(CHARL, "charl", "'\0'", "literal", 0)                                                                              \
  X(INTL, "intl", "0", "literal", 0)                                                                                   \
  X(FLOATL, "floatl", "0.0", "literal", 0)                                                                             \
  X(STRINGL, "stringl", "\"\"", "literal", 0)

// clang-format off
#define X(name, lcase, lexeme, category, length) TOK_##name,
typedef enum tokentype_t : u8 {
  TOK_LEX_BEGIN, TOK_LEX_LIST(X) TOK_LEX_END,
  TOK_OPR_BEGIN, TOK_OPR_LIST(X) TOK_OPR_END,
  TOK_KWD_BEGIN, TOK_KWD_LIST(X) TOK_KWD_END,
  TOK_PRI_BEGIN, TOK_PRI_LIST(X) TOK_PRI_END,
  TOK_DLM_BEGIN, TOK_DLM_LIST(X) TOK_DLM_END,
  TOK_CON_BEGIN, TOK_CON_LIST(X) TOK_CON_END,
  TOK_LIT_BEGIN, TOK_LIT_LIST(X) TOK_LIT_END,
} tokentype_t;
#undef X
// clang-format on

// enum tokenflag_t { ... }
typedef enum tokenflag_t : u8 {
  TOK_FLAG_NONE = 0,
  TOK_FLAG_ESCAPED = 1 << 0,
  TOK_FLAG_INVALID = 1 << 1,
} tokenflag_t;

// token_t { offset: u32, len: u16, type: tokentype_t, flag: tokenflag_t }
typedef struct token_t {
  u32 offset;
  u16 len;
  tokentype_t type;
  tokenflag_t flag;
} token_t;

// tokenbuf_t { data: *token_t, len: u32, cap: u32 }
typedef struct tokenbuf_t {
  token_t* data;
  u32 len;
  u32 cap;
} tokenbuf_t;

// enum tokentype_t's metadata (compile-time constants)
enum : u32 {
  ZN_INFO_TOKEN_COUNT_LEX = TOK_OPR_BEGIN - TOK_NONE,
  ZN_INFO_TOKEN_COUNT_OPERATOR = TOK_OPR_END - TOK_OPR_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_KEYWORD = TOK_KWD_END - TOK_KWD_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_PRIITIVE = TOK_PRI_END - TOK_PRI_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_DLMITER = TOK_DLM_END - TOK_DLM_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_CONANT = TOK_CON_END - TOK_CON_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_LITERAL = TOK_LIT_END - TOK_LIT_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_BOUNDS = 2 * (1 + 1 + 1 + 1 + 1 + 1),
  ZN_INFO_TOKEN_COUNT = (ZN_INFO_TOKEN_COUNT_LEX + ZN_INFO_TOKEN_COUNT_OPERATOR + ZN_INFO_TOKEN_COUNT_KEYWORD +
                         ZN_INFO_TOKEN_COUNT_PRIITIVE + ZN_INFO_TOKEN_COUNT_DLMITER + ZN_INFO_TOKEN_COUNT_CONANT +
                         ZN_INFO_TOKEN_COUNT_LITERAL),
};

typedef struct tokeninfo_t {
  const u8* name;
  const u8* lexeme;
  const u8* category;
  u16 len;
} tokeninfo_t;

const u8* token_name(tokentype_t tt);
const u8* token_lexeme(tokentype_t tt);
const u8* token_category(tokentype_t tt);
const tokeninfo_t* token_get_info(tokentype_t tt);

#endif
