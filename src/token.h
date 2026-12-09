#ifndef ZN_TOKEN_H
#define ZN_TOKEN_H

#include "types.h"

// TOK_CATEGORY_LIST = X(ID, NAME)
#define TOK_CATEGORY_LIST(X)                                                                                           \
  X(LEXICAL, "lexical")                                                                                                \
  X(OPERATOR, "operator")                                                                                              \
  X(KEYWORD, "keyword")                                                                                                \
  X(PRIMITIVE, "primitive")                                                                                            \
  X(DELIMITER, "delimiter")                                                                                            \
  X(CONSTANT, "constant")                                                                                              \
  X(LITERAL, "literal")

// TOK_LIST = X(ID, NAME, LEXEME, CATEGORY, LENGTH)
#define TOK_LEXICAL_LIST(X)                                                                                            \
  X(ZN_ERR, "err", ".err", LEXICAL, 0)                                                                                 \
  X(ZN_EOF, "eof", ".eof", LEXICAL, 0)                                                                                 \
  X(ZN_IDN, "idn", ".idn", LEXICAL, 0)
#define TOK_OPERATOR_LIST(X)                                                                                           \
  X(TILDE, "tilde", "~", OPERATOR, 1)                                                                                  \
  X(AT, "at", "@", OPERATOR, 1)                                                                                        \
  X(ADD_ASSIGN, "add_assign", "+=", OPERATOR, 2)                                                                       \
  X(PLUS, "plus", "+", OPERATOR, 1)                                                                                    \
  X(POW, "pow", "**", OPERATOR, 2)                                                                                     \
  X(MUL_ASSIGN, "mul_assign", "*=", OPERATOR, 2)                                                                       \
  X(ASTERISK, "asterisk", "*", OPERATOR, 1)                                                                            \
  X(DIV_ASSIGN, "div_assign", "/=", OPERATOR, 2)                                                                       \
  X(SLASH, "slash", "/", OPERATOR, 1)                                                                                  \
  X(MOD_ASSIGN, "mod_assign", "%=", OPERATOR, 2)                                                                       \
  X(PERCENT, "percent", "%", OPERATOR, 1)                                                                              \
  X(XOR_ASSIGN, "xor_assign", "^=", OPERATOR, 2)                                                                       \
  X(CARET, "caret", "^", OPERATOR, 1)                                                                                  \
  X(EQ, "eq", "==", OPERATOR, 2)                                                                                       \
  X(FARROW, "farrow", "=>", OPERATOR, 2)                                                                               \
  X(ASSIGN, "assign", "=", OPERATOR, 1)                                                                                \
  X(NEQ, "neq", "!=", OPERATOR, 2)                                                                                     \
  X(BANG, "bang", "!", OPERATOR, 1)                                                                                    \
  X(SUB_ASSIGN, "sub_assign", "-=", OPERATOR, 2)                                                                       \
  X(ARROW, "arrow", "->", OPERATOR, 2)                                                                                 \
  X(MINUS, "minus", "-", OPERATOR, 1)                                                                                  \
  X(NIL_COALESCE_ASSIGN, "nil_coalesce_assign", "?\?=", OPERATOR, 3)                                                   \
  X(NIL_COALESCE, "nil_coalesce", "??", OPERATOR, 2)                                                                   \
  X(QUESTION_DOT, "question_dot", "?.", OPERATOR, 2)                                                                   \
  X(QUESTION, "question", "?", OPERATOR, 1)                                                                            \
  X(LOGICAL_AND_ASSIGN, "logical_and_assign", "&&=", OPERATOR, 3)                                                      \
  X(LOGICAL_AND, "logical_and", "&&", OPERATOR, 2)                                                                     \
  X(AND_ASSIGN, "and_assign", "&=", OPERATOR, 2)                                                                       \
  X(AMPERSAND, "ampersand", "&", OPERATOR, 1)                                                                          \
  X(LOGICAL_OR_ASSIGN, "logical_or_assign", "||=", OPERATOR, 3)                                                        \
  X(LOGICAL_OR, "logical_or", "||", OPERATOR, 2)                                                                       \
  X(OR_ASSIGN, "or_assign", "|=", OPERATOR, 2)                                                                         \
  X(PIPE, "pipe", "|", OPERATOR, 1)                                                                                    \
  X(RSHIFT_ASSIGN, "rshift_assign", ">>=", OPERATOR, 3)                                                                \
  X(RSHIFT, "rshift", ">>", OPERATOR, 2)                                                                               \
  X(GTE, "gte", ">=", OPERATOR, 2)                                                                                     \
  X(GT, "gt", ">", OPERATOR, 1)                                                                                        \
  X(SPACESHIP, "spaceship", "<=>", OPERATOR, 3)                                                                        \
  X(LSHIFT_ASSIGN, "lshift_assign", "<<=", OPERATOR, 3)                                                                \
  X(LSHIFT, "lshift", "<<", OPERATOR, 2)                                                                               \
  X(LTE, "lte", "<=", OPERATOR, 2)                                                                                     \
  X(LT, "lt", "<", OPERATOR, 1)                                                                                        \
  X(ELLIPSIS, "ellipsis", "...", OPERATOR, 3)                                                                          \
  X(INCLUSIVE_RANGE, "inclusive_range", "..=", OPERATOR, 3)                                                            \
  X(RANGE, "range", "..", OPERATOR, 2)                                                                                 \
  X(DEREF, "deref", ".*", OPERATOR, 2)                                                                                 \
  X(DOT, "dot", ".", OPERATOR, 1)
#define TOK_KEYWORD_LIST(X)                                                                                            \
  X(ALIGNOF, "alignof", "alignof", KEYWORD, 7)                                                                         \
  X(ASM, "asm", "asm", KEYWORD, 3)                                                                                     \
  X(AS, "as", "as", KEYWORD, 2)                                                                                        \
  X(BREAK, "break", "break", KEYWORD, 5)                                                                               \
  X(CATCH, "catch", "catch", KEYWORD, 5)                                                                               \
  X(CONST, "const", "const", KEYWORD, 5)                                                                               \
  X(CONTINUE, "continue", "continue", KEYWORD, 8)                                                                      \
  X(DEFAULT, "default", "default", KEYWORD, 7)                                                                         \
  X(DEFER, "defer", "defer", KEYWORD, 5)                                                                               \
  X(ELSE, "else", "else", KEYWORD, 4)                                                                                  \
  X(ENUM, "enum", "enum", KEYWORD, 4)                                                                                  \
  X(FN, "fn", "fn", KEYWORD, 2)                                                                                        \
  X(GOTO, "goto", "goto", KEYWORD, 4)                                                                                  \
  X(IF, "if", "if", KEYWORD, 2)                                                                                        \
  X(IN, "in", "in", KEYWORD, 2)                                                                                        \
  X(IS, "is", "is", KEYWORD, 2)                                                                                        \
  X(LOOP, "loop", "loop", KEYWORD, 4)                                                                                  \
  X(OFFSETOF, "offsetof", "offsetof", KEYWORD, 8)                                                                      \
  X(PROP, "prop", "prop", KEYWORD, 4)                                                                                  \
  X(PUB, "pub", "pub", KEYWORD, 3)                                                                                     \
  X(RETURN, "return", "return", KEYWORD, 6)                                                                            \
  X(SIZEOF, "sizeof", "sizeof", KEYWORD, 6)                                                                            \
  X(STRUCT, "struct", "struct", KEYWORD, 6)                                                                            \
  X(TUPLE, "tuple", "tuple", KEYWORD, 5)                                                                               \
  X(TYPEOF, "typeof", "typeof", KEYWORD, 6)                                                                            \
  X(USE, "use", "use", KEYWORD, 3)                                                                                     \
  X(VAR, "var", "var", KEYWORD, 3)                                                                                     \
  X(WITH, "with", "with", KEYWORD, 4)
#define TOK_PRIMITIVE_LIST(X)                                                                                          \
  X(BOOL, "bool", "bool", PRIMITIVE, 4)                                                                                \
  X(I8, "i8", "i8", PRIMITIVE, 2)                                                                                      \
  X(I16, "i16", "i16", PRIMITIVE, 3)                                                                                   \
  X(I32, "i32", "i32", PRIMITIVE, 3)                                                                                   \
  X(I64, "i64", "i64", PRIMITIVE, 3)                                                                                   \
  X(U8, "u8", "u8", PRIMITIVE, 2)                                                                                      \
  X(U16, "u16", "u16", PRIMITIVE, 3)                                                                                   \
  X(U32, "u32", "u32", PRIMITIVE, 3)                                                                                   \
  X(U64, "u64", "u64", PRIMITIVE, 3)                                                                                   \
  X(F32, "f32", "f32", PRIMITIVE, 3)                                                                                   \
  X(F64, "f64", "f64", PRIMITIVE, 3)
#define TOK_DELIMITER_LIST(X)                                                                                          \
  X(LPAREN, "lparen", "(", DELIMITER, 1)                                                                               \
  X(RPAREN, "rparen", ")", DELIMITER, 1)                                                                               \
  X(LBRACE, "lbrace", "{", DELIMITER, 1)                                                                               \
  X(RBRACE, "rbrace", "}", DELIMITER, 1)                                                                               \
  X(LBRACKET, "lbracket", "[", DELIMITER, 1)                                                                           \
  X(RBRACKET, "rbracket", "]", DELIMITER, 1)                                                                           \
  X(COMMA, "comma", ",", DELIMITER, 1)                                                                                 \
  X(COLON, "colon", ":", DELIMITER, 1)                                                                                 \
  X(SEMICOLON, "semicolon", ";", DELIMITER, 1)
#define TOK_CONSTANT_LIST(X)                                                                                           \
  X(INF, "inf", "inf", CONSTANT, 3)                                                                                    \
  X(NAN, "nan", "nan", CONSTANT, 3)                                                                                    \
  X(NIL, "nil", "nil", CONSTANT, 3)                                                                                    \
  X(TRUE, "true", "true", CONSTANT, 4)                                                                                 \
  X(FALSE, "false", "false", CONSTANT, 5)                                                                              \
  X(UNDEFINED, "undefined", "undefined", CONSTANT, 9)
#define TOK_LITERAL_LIST(X)                                                                                            \
  X(CHARL, "charl", ".charl", LITERAL, 0)                                                                              \
  X(INTL, "intl", ".intl", LITERAL, 0)                                                                                 \
  X(FLOATL, "floatl", ".floatl", LITERAL, 0)                                                                           \
  X(STRINGL, "stringl", ".stringl", LITERAL, 0)

// TOK_ALL_LIST
#define TOK_ALL_LIST(X)                                                                                                \
  TOK_LEXICAL_LIST(X)                                                                                                  \
  TOK_OPERATOR_LIST(X)                                                                                                 \
  TOK_KEYWORD_LIST(X)                                                                                                  \
  TOK_PRIMITIVE_LIST(X)                                                                                                \
  TOK_DELIMITER_LIST(X)                                                                                                \
  TOK_CONSTANT_LIST(X)                                                                                                 \
  TOK_LITERAL_LIST(X)

// toktype_t { TOK_##(TOK_LIST::ID) }
typedef enum toktype_t : u8 { // clang-format off
  #define X(ID, ...) TOK_##ID,
  TOK_LEXICAL_BEGIN,   TOK_LEXICAL_LIST(X)    TOK_LEXICAL_END,
  TOK_OPERATOR_BEGIN,  TOK_OPERATOR_LIST(X)   TOK_OPERATOR_END,
  TOK_KEYWORD_BEGIN,   TOK_KEYWORD_LIST(X)    TOK_KEYWORD_END,
  TOK_PRIMITIVE_BEGIN, TOK_PRIMITIVE_LIST(X)  TOK_PRIMITIVE_END,
  TOK_DELIMITER_BEGIN, TOK_DELIMITER_LIST(X)  TOK_DELIMITER_END,
  TOK_CONSTANT_BEGIN,  TOK_CONSTANT_LIST(X)   TOK_CONSTANT_END,
  TOK_LITERAL_BEGIN,       TOK_LITERAL_LIST(X)    TOK_LITERAL_END,
  #undef X
} toktype_t; // clang-format on

// tokflag_t { ... }
typedef enum tokflag_t : u8 {
  TOK_FLAG_NONE = 0,
  TOK_FLAG_ESCAPED = 1 << 0,
  TOK_FLAG_INVALID = 1 << 1,
} tokflag_t;

// tok_t { offset: u32, len: u16, type: toktype_t, flag: tokflag_t }
typedef struct tok_t {
  u32 offset;
  u16 len;
  toktype_t type;
  tokflag_t flag;
} tok_t;

// tokbuf_t { data: *tok_t, len: u32, cap: u32 }
typedef struct tokbuf_t {
  tok_t* data;
  u32 len;
  u32 cap;
} tokbuf_t;

// tokcategory_t { TOK_##(TOK_CATEGORY_LIST::ID) }
typedef enum tokcategory_t : u8 { // clang-format off
  #define X(ID, ...) TOK_##ID,
  TOK_CATEGORY_BEGIN,
  TOK_CATEGORY_LIST(X)
  TOK_CATEGORY_END,
  #undef X
} tokcategory_t; // clang-format on

// tokinfo_t { name: *const u8, lexeme: *const u8, category: tokcategory_t, lexeme_len: u8 }
typedef struct tokinfo_t {
  const u8* name;
  const u8* lexeme;
  tokcategory_t category;
  u8 lexeme_len;
} tokinfo_t;

// anon { ZN_INFO_TOK_COUNT_##(TOK_CATEGORY_LIST::ID, SENTINEL) }
enum { // clang-format off
  #define X(ID, ...) +1
  ZN_INFO_TOK_COUNT_LEXICAL = 0 TOK_LEXICAL_LIST(X),
  ZN_INFO_TOK_COUNT_OPERATOR = 0 TOK_OPERATOR_LIST(X),
  ZN_INFO_TOK_COUNT_KEYWORD = 0 TOK_KEYWORD_LIST(X),
  ZN_INFO_TOK_COUNT_PRIMITIVE = 0 TOK_PRIMITIVE_LIST(X),
  ZN_INFO_TOK_COUNT_DELIMITER = 0 TOK_DELIMITER_LIST(X),
  ZN_INFO_TOK_COUNT_CONSTANT = 0 TOK_CONSTANT_LIST(X),
  ZN_INFO_TOK_COUNT_LITERAL = 0 TOK_LITERAL_LIST(X),
  ZN_INFO_TOK_COUNT_CATEGORY = 0 TOK_CATEGORY_LIST(X),
  ZN_INFO_TOK_COUNT_SENTINEL = 2 * ZN_INFO_TOK_COUNT_CATEGORY,
  ZN_INFO_TOK_COUNT = (ZN_INFO_TOK_COUNT_LEXICAL + ZN_INFO_TOK_COUNT_OPERATOR + ZN_INFO_TOK_COUNT_KEYWORD +
                       ZN_INFO_TOK_COUNT_PRIMITIVE + ZN_INFO_TOK_COUNT_DELIMITER + ZN_INFO_TOK_COUNT_CONSTANT +
                       ZN_INFO_TOK_COUNT_LITERAL),
  #undef X
}; // clang-format on

bool tok_is_valid(toktype_t type);
bool tok_is_category(toktype_t type, tokcategory_t category);
bool tok_is_fixed(toktype_t type);

const u8* tok_get_name(toktype_t type);
const u8* tok_get_lexeme(toktype_t type);
tokcategory_t tok_get_category(toktype_t type);
const u8* tok_get_category_name(tokcategory_t category);
const tokinfo_t* tok_get_info(toktype_t type);

#endif
