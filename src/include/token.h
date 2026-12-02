#ifndef ZN_TOKEN_H
#define ZN_TOKEN_H

#include "types.h"

#define TOK_OPR_LIST(X)                                                                                                \
  T(TILDE, "tilde", "~")                                                                                               \
  T(AT, "at", "@")                                                                                                     \
  T(ADD_ASSIGN, "add_assign", "+=")                                                                                    \
  T(PLUS, "plus", "+")                                                                                                 \
  T(MUL_ASSIGN, "mul_assign", "*=")                                                                                    \
  T(ASTERISK, "asterisk", "*")                                                                                         \
  T(DIV_ASSIGN, "div_assign", "/=")                                                                                    \
  T(SLASH, "slash", "/")                                                                                               \
  T(MOD_ASSIGN, "mod_assign", "%=")                                                                                    \
  T(PERCENT, "percent", "%")                                                                                           \
  T(XOR_ASSIGN, "xor_assign", "^=")                                                                                    \
  T(CARET, "caret", "^")                                                                                               \
  T(EQ, "eq", "==")                                                                                                    \
  T(FARROW, "farrow", "=>")                                                                                            \
  T(ASSIGN, "assign", "=")                                                                                             \
  T(NEQ, "neq", "!=")                                                                                                  \
  T(BANG, "bang", "!")                                                                                                 \
  T(SUB_ASSIGN, "sub_assign", "-=")                                                                                    \
  T(ARROW, "arrow", "->")                                                                                              \
  T(MINUS, "minus", "-")                                                                                               \
  T(NIL_COALESCE_ASSIGN, "nil_coalesce_assign", "?\?=")                                                                \
  T(NIL_COALESCE, "nil_coalesce", "??")                                                                                \
  T(QUESTION_DOT, "question_dot", "?.")                                                                                \
  T(QUESTION, "question", "?")                                                                                         \
  T(LOGICAL_AND_ASSIGN, "logical_and_assign", "&&=")                                                                   \
  T(LOGICAL_AND, "logical_and", "&&")                                                                                  \
  T(AND_ASSIGN, "and_assign", "&=")                                                                                    \
  T(AMPERSAND, "ampersand", "&")                                                                                       \
  T(LOGICAL_OR_ASSIGN, "logical_or_assign", "||=")                                                                     \
  T(LOGICAL_OR, "logical_or", "||")                                                                                    \
  T(OR_ASSIGN, "or_assign", "|=")                                                                                      \
  T(PIPE, "pipe", "|")                                                                                                 \
  T(RSHIFT_ASSIGN, "rshift_assign", ">>=")                                                                             \
  T(RSHIFT, "rshift", ">>")                                                                                            \
  T(GTE, "gte", ">=")                                                                                                  \
  T(GT, "gt", ">")                                                                                                     \
  T(SPACESHIP, "spaceship", "<=>")                                                                                     \
  T(LSHIFT_ASSIGN, "lshift_assign", "<<=")                                                                             \
  T(LSHIFT, "lshift", "<<")                                                                                            \
  T(LTE, "lte", "<=")                                                                                                  \
  T(LT, "lt", "<")                                                                                                     \
  T(ELLIPSIS, "ellipsis", "...")                                                                                       \
  T(INCLUSIVE_RANGE, "inclusive_range", "..=")                                                                         \
  T(RANGE, "range", "..")                                                                                              \
  T(DEREF, "deref", ".*")                                                                                              \
  T(DOT, "dot", ".")

#define TOK_KWD_LIST(X)                                                                                                \
  T(FN, "fn", "fn")                                                                                                    \
  T(IF, "if", "if")                                                                                                    \
  T(IN, "in", "in")                                                                                                    \
  T(IS, "is", "is")                                                                                                    \
  T(ASM, "asm", "asm")                                                                                                 \
  T(VAR, "var", "var")                                                                                                 \
  T(ELSE, "else", "else")                                                                                              \
  T(ENUM, "enum", "enum")                                                                                              \
  T(GOTO, "goto", "goto")                                                                                              \
  T(LOOP, "loop", "loop")                                                                                              \
  T(PROP, "prop", "prop")                                                                                              \
  T(WITH, "with", "with")                                                                                              \
  T(ALIAS, "alias", "alias")                                                                                           \
  T(BREAK, "break", "break")                                                                                           \
  T(CATCH, "catch", "catch")                                                                                           \
  T(CONST, "const", "const")                                                                                           \
  T(DEFER, "defer", "defer")                                                                                           \
  T(TUPLE, "tuple", "tuple")                                                                                           \
  T(EXPORT, "export", "export")                                                                                        \
  T(IMPORT, "import", "import")                                                                                        \
  T(RETURN, "return", "return")                                                                                        \
  T(SIZEOF, "sizeof", "sizeof")                                                                                        \
  T(STRUCT, "struct", "struct")                                                                                        \
  T(TYPEOF, "typeof", "typeof")                                                                                        \
  T(ALIGNOF, "alignof", "alignof")                                                                                     \
  T(DEFAULT, "default", "default")                                                                                     \
  T(CONTINUE, "continue", "continue")                                                                                  \
  T(OFFSETOF, "offsetof", "offsetof")

#define TOK_PRIM_LIST(X)                                                                                               \
  T(BOOL, "bool", "bool")                                                                                              \
  T(I8, "i8", "i8")                                                                                                    \
  T(I16, "i16", "i16")                                                                                                 \
  T(I32, "i32", "i32")                                                                                                 \
  T(I64, "i64", "i64")                                                                                                 \
  T(U8, "u8", "u8")                                                                                                    \
  T(U16, "u16", "u16")                                                                                                 \
  T(U32, "u32", "u32")                                                                                                 \
  T(U64, "u64", "u64")                                                                                                 \
  T(F32, "f32", "f32")                                                                                                 \
  T(F64, "f64", "f64")

#define TOK_DELIM_LIST(X)                                                                                              \
  T(LPAREN, "lparen", "(")                                                                                             \
  T(RPAREN, "rparen", ")")                                                                                             \
  T(LBRACE, "lbrace", "{")                                                                                             \
  T(RBRACE, "rbrace", "}")                                                                                             \
  T(LBRACKET, "lbracket", "[")                                                                                         \
  T(RBRACKET, "rbracket", "]")                                                                                         \
  T(COMMA, "comma", ",")                                                                                               \
  T(COLON, "colon", ":")                                                                                               \
  T(SEMICOLON, "semicolon", ";")

#define TOK_CONST_LIST(X)                                                                                              \
  T(NIL, "nil", "nil")                                                                                                 \
  T(NAN, "nan", "nan")                                                                                                 \
  T(INF, "inf", "inf")                                                                                                 \
  T(TRUE, "true", "true")                                                                                              \
  T(FALSE, "false", "false")                                                                                           \
  T(UNDEFINED, "undefined", "undefined")

#define TOK_LIT_LIST(X)                                                                                                \
  T(CHARL, "charl", "'Z'")                                                                                             \
  T(INTL, "intl", "0")                                                                                                 \
  T(FLOATL, "floatl", "0.0")                                                                                           \
  T(STRINGL, "stringl", "\"string\"")

// enum tokentype_t { ... }
typedef enum tokentype_t : u8 {
  TOK_META_BEGIN,
  TOK_NONE,
  TOK_EOF,
  TOK_IDENTIFIER,
  TOK_META_END,

#define T(name, lcase, lexeme) TOK_##name,
  TOK_OPR_BEGIN,
  TOK_OPR_LIST(T) TOK_OPR_END,

  TOK_KWD_BEGIN,
  TOK_KWD_LIST(T) TOK_KWD_END,

  TOK_PRIM_BEGIN,
  TOK_PRIM_LIST(T) TOK_PRIM_END,

  TOK_DELIM_BEGIN,
  TOK_DELIM_LIST(T) TOK_DELIM_END,

  TOK_CONST_BEGIN,
  TOK_CONST_LIST(T) TOK_CONST_END,

  TOK_LIT_BEGIN,
  TOK_LIT_LIST(T) TOK_LIT_END,
#undef T
} tokentype_t;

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
  ZN_INFO_TOKEN_COUNT_META = TOK_META_END - TOK_META_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_OPERATOR = TOK_OPR_END - TOK_OPR_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_KEYWORD = TOK_KWD_END - TOK_KWD_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_PRIMITIVE = TOK_PRIM_END - TOK_PRIM_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_DELIMITER = TOK_DELIM_END - TOK_DELIM_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_CONSTANT = TOK_CONST_END - TOK_CONST_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT_LITERAL = TOK_LIT_END - TOK_LIT_BEGIN - 1,
  ZN_INFO_TOKEN_COUNT = (ZN_INFO_TOKEN_COUNT_META + ZN_INFO_TOKEN_COUNT_OPERATOR + ZN_INFO_TOKEN_COUNT_KEYWORD +
                         ZN_INFO_TOKEN_COUNT_PRIMITIVE + ZN_INFO_TOKEN_COUNT_DELIMITER + ZN_INFO_TOKEN_COUNT_CONSTANT +
                         ZN_INFO_TOKEN_COUNT_LITERAL),
};

const u8* token_name(tokentype_t tt);
const u8* token_lexeme(tokentype_t tt);
const u8* token_category(tokentype_t tt);

#endif
