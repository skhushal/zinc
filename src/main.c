#include "args.h"
#include "lexer.h"
#include "token.h"
#include "types.h"
#include <stdio.h>
#include <stdlib.h>

static znstatus_t read_file(const u8* filepath, u8** buf, usize_t* b_size) {
  FILE* file = fopen((const char*)filepath, "rb");
  if(!file) return ZNS_FILE_OPEN_ERR;

  if(fseek(file, 0, SEEK_END) != 0) {
    fclose(file);
    return ZNS_FILE_INVALID_ERR;
  }

  i64 raw_size = ftell(file);
  if(raw_size < 0) {
    fclose(file);
    return ZNS_FILE_INVALID_ERR;
  }
  *b_size = (usize_t)raw_size;

  rewind(file);

  *buf = malloc(*b_size + 1);

  if(!*buf) {
    fclose(file);
    return ZNS_ALLOC_ERR;
  }

  if(fread(*buf, 1, *b_size, file) != *b_size) {
    free(*buf);
    *buf = 0;
    *b_size = 0;
    fclose(file);
    return ZNS_FILE_INVALID_ERR;
  }

  (*buf)[*b_size] = '\0';
  fclose(file);
  return ZNS_OK;
}

static znstatus_t alloc_tbuf(tokbuf_t* tbuf) {
  u32 cap = ZND_TOKBUF_CAPACITY;
  tok_t* tmp = malloc(sizeof(*tmp) * cap);
  if(!tmp) return ZNS_ALLOC_ERR;
  *tbuf = (tokbuf_t){
      .data = tmp,
      .len = 0,
      .cap = cap,
  };
  return ZNS_OK;
  ;
}

static znstatus_t alloc_linebuf(linebuf_t* vec) {
  u32 cap = ZND_NLBUF_CAPACITY;
  u32* tmp = malloc(sizeof(*tmp) * cap);
  if(!tmp) return ZNS_ALLOC_ERR;
  *vec = (linebuf_t){
      .data = tmp,
      .len = 0,
      .cap = cap,
  };
  return ZNS_OK;
}

int main(int argc, char** argv) {
  if(argc < 2) return 1;

  znargs_t args = {0};
  znstatus_t status = zn_parse_args((u32)argc, (u8**)argv, &args);

  if(status == ZNS_EARLY_OK) return 0;
  if(status != ZNS_OK) return (int)status;

  usize_t len = 0;
  u8* buf = 0;

  const char* file = (const char*)args.filepath;
  status = read_file((const u8*)file, &buf, &len);
  if(status) goto cleanup;

  tokbuf_t tbuf = {0};
  lexer_t lx = {0};

  lx = (lexer_t){
      .start = buf,
      .cursor = buf,
      .end = buf + len,
      .filepath = (const u8*)file,
      .line_offsets = {0},
  };

  status = alloc_tbuf(&tbuf);
  if(status) goto cleanup;

  status = alloc_linebuf(&lx.line_offsets);
  if(status) goto cleanup;

  status = lex(&lx, &tbuf);
  if(status) goto cleanup;

  if(args.tokens) { lex_dump(&lx, &tbuf); }

  // clang-format off
  cleanup:
    free(lx.line_offsets.data);
    free(tbuf.data);
    free(buf); // clang-format on

  return (int)status;
}
