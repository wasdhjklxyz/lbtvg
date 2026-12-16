// gameapi/definedlocators_unk.cpp: DefinedLocators_* (Mac); file name
// unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006207a0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006207c0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00620800
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006208a0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006208b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x00acd768
extern char **DefinedLocatorNames;

// GLOBAL: LEGOBATMAN 0x00acd76c
extern i32 DefinedLocatorCount;

i32 NuStrLen(const char *s);
i32 NuStrCmp(const char *a, const char *b);

struct GCDataView {
  u8 pad0[0xc];
  char *names;
  i32 name_count;
  u8 pad1[0x240 - 0x14];
};

extern GCDataView *GCDataList;

// FUNCTION: LEGOBATMAN 0x006208d0
char *GCData_FindName(char *name) {
  for (i32 i = 0; i < CHARCOUNT; i++) {
    char *s = GCDataList[i].names;
    if (s) {
      for (i32 j = 0; j < GCDataList[i].name_count; j++) {
        if (NuStrCmp(s, name) == 0)
          return s;
        s += NuStrLen(s) + 1;
      }
    }
  }
  return 0;
}

struct DLFPar {
  char pad0[0x910];
  char *word_buf;
};
int NuFileOpen(char *path, int mode);
void NuFileClose(int file);
DLFPar *NuFParOpen(int file_handle);
i32 NuFParGetLine(DLFPar *parser);
i32 NuFParGetWord(DLFPar *parser);
void NuFParClose(DLFPar *parser);
void *GameBufferAlloc(void *buf, void *buf_end, i32 size);

// FUNCTION: LEGOBATMAN 0x00620950
void FUN_00620950(char *path, void *buf, void *buf_end) {
  i32 count = 0;
  if (path == 0) {
    return;
  }
  int file = NuFileOpen(path, 0);
  if (file == 0) {
    return;
  }
  DLFPar *parser = NuFParOpen(file);
  if (parser != 0) {
    while (NuFParGetLine(parser) != 0) {
      if (NuFParGetWord(parser) != 0) {
        count++;
      }
    }
    NuFParClose(parser);
    if (count != 0) {
      DefinedLocatorNames = (char **)GameBufferAlloc(buf, buf_end, count * 4);
      if (DefinedLocatorNames != 0) {
        parser = NuFParOpen(file);
        if (parser != 0) {
          DefinedLocatorCount = 0;
          while (NuFParGetLine(parser) != 0) {
            if (NuFParGetWord(parser) != 0 && DefinedLocatorCount < count) {
              char *s = (char *)GameBufferAlloc(buf, buf_end,
                                                NuStrLen(parser->word_buf) + 1);
              DefinedLocatorNames[DefinedLocatorCount] = s;
              NuStrCpy(s, parser->word_buf);
              DefinedLocatorCount++;
            }
          }
        }
      }
    }
  }
  NuFileClose(file);
}

// FUNCTION: LEGOBATMAN 0x00620aa0
i16 DefinedLocators_FindIX(char *name) {
  if (DefinedLocatorNames != 0) {
    for (i32 i = 0; i < DefinedLocatorCount; i++) {
      char *locator = DefinedLocatorNames[i];
      if (locator != 0 && NuStrICmp(locator, name) == 0)
        return i;
    }
  }
  return -1;
}

#if 0
typedef struct nufpar_s {
    char *file_buf;
    NUFILE file_handle;
    char file_name[256];

    char line_buf_store[514];
    char word_buf_store[514];
    char *line_buf;
    char *word_buf;
    i32 line_buf_size;
    i32 word_buf_size;

    i32 line_num;
    i32 line_pos;
    i32 char_pos;

    i32 buf_start;
    i32 buf_end;

    union {
        NUFPCOMJMP *jump[8];
        NUFPCOMJMPCTX *jump_ctx[8];
    } command_stack;
    union {
        NUFPCOMJMP *jump[8];
        NUFPCOMJMPCTX *jump_ctx[8];
    } command_stack2;
    i32 command_pos;

    i32 size;
    char is_utf16;
    char is_utf8;
    char *separator_list;
    char *separator_tokens;
} NUFPAR;

typedef int32_t i32;
typedef i32 NUFILE;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

i32 NuFParGetLine(NUFPAR *parser);

i32 Text_StripComments(char *text, char *destination, i32 separators);

i32 NuFParGetWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

// from saga legoapi/characters/core/charconfig.cpp
// STUB: LEGOBATMAN 0x00620b30
// not attempted: orig takes the buffer in eax (static custom convention,
// caller in charconfig); saga body below for reference.
static i32 RedirectTextFile(char *text, char *filename, i32 strip_comments) {
    i32 result = 0;
    NUFPAR *parser = NuFParCreateMem("redirect", text, 0xffff);
    if (parser != NULL) {
        while (NuFParGetLine(parser) != 0) {
            if (strip_comments != 0 && Text_StripComments(parser->line_buf, parser->line_buf, 1) == 0)
                continue;
            if (NuFParGetWord(parser) == 0)
                continue;
            if (NuStrICmp(parser->word_buf, "txt_file") == 0) {
                if (result == 0 && NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 64) {
                    result = 1;
                    NuStrCpy(filename, parser->word_buf);
                }
            } else if (result != 0) {
                result = 2;
                break;
            }
        }
        NuFParDestroy(parser);
    }
    return result;
}
#endif

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_definedlocators_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}
