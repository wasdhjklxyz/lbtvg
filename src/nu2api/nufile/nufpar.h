// nu2api/nufile/nufpar.h: the file parser (NUFPAR). One definition; Batman's
// offsets as far as matched code reaches (parser->word_buf is 0x910, line_num
// 0x91c, is_utf16 0x978). Layout from nupad_gen.cpp's NuFParGetWord* and
// saga-pc's nufpar.h, which agree to 0x92c.

#pragma once

typedef struct nufpar_s {
  char *file_buf;             // 0x00
  int file_handle;            // 0x04
  char file_name[0x100];      // 0x08
  char line_buf_store[0x402]; // 0x108
  char word_buf_store[0x402]; // 0x50a
  char *line_buf;             // 0x90c
  char *word_buf;             // 0x910
  int line_buf_size;          // 0x914
  int word_buf_size;          // 0x918
  int line_num;               // 0x91c
  int line_pos;               // 0x920
  int char_pos;               // 0x924
  int buf_start;              // 0x928
  int buf_end;                // 0x92c
  union {
    void *jump[8];
    struct nufpcomjump_s *jump_ctx[8];
  }; // 0x930
  union {
    void *jump2[8];
    struct nufpcomjump_s *jump_ctx2[8];
  }; // 0x950
  int command_pos; // 0x970
  int size;        // 0x974
  char is_utf16;   // 0x978
  char is_utf8;    // 0x979
  char pad97a[2];
  void *separator_list;   // 0x97c
  void *separator_tokens; // 0x980
} NUFPAR;
