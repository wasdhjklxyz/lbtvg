// gameapi/saveload_unk.cpp: placed by tools/new.py. The leaked __FILE__ says
// gameapi/gui/gamemenu/apisave.c (C linkage below to match).

#include "../nu2api/nucore/common.h"
#include <stddef.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// GLOBAL: LEGOBATMAN 0x0099efd0
extern i32 SAVESLOTS;
// GLOBAL: LEGOBATMAN 0x00ad7418
extern void *memcard_hashfn;
// GLOBAL: LEGOBATMAN 0x00ad7408
extern void *memcard_savedata;
// GLOBAL: LEGOBATMAN 0x00ad7410
extern i32 memcard_savedatasize;
// GLOBAL: LEGOBATMAN 0x00ad740c
extern void *memcard_savedatabuffer;
// GLOBAL: LEGOBATMAN 0x00ad7414
extern i32 g_saveUnk00ad7414;
// GLOBAL: LEGOBATMAN 0x00ad741c
extern i32 g_saveUnk00ad741c;

// Batman's version: no header data, at most 6 slots.
// FUNCTION: LEGOBATMAN 0x006c1590
extern "C" void SaveSystemInitialiseEx(i32 slots, void *make_save_hash,
                                       void *save, i32 save_size, i32 arg5,
                                       i32 arg6) {
  SAVESLOTS = slots;
  if (slots >= 6)
    SAVESLOTS = 6;
  memcard_hashfn = make_save_hash;
  memcard_savedata = save;
  memcard_savedatasize = save_size;
  memcard_savedatabuffer = NuMemAllocFn(save_size + 4, __FILE__, 0x6d);
  g_saveUnk00ad7414 = arg5;
  g_saveUnk00ad741c = arg6;
}

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale,
              f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue, i32 alpha,
              i32 a13, i32 a14);

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c16b0
i32 ChecksumSaveData(void *buffer, i32 size) {
  u32 sum;
  i32 i;
  sum = 0x5c0999;
  for (i = 0; i < size / 4; i++) {
    sum += ((u32 *)buffer)[i];
  }
  return (i32)sum;
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c39b0
i32 SplitTextFindNextWS(u8 *text, i32 position) {
  u8 character = text[position];
check_character:
  if (character == ' ') {
    const u8 next = text[position + 1];
    if (next == '!' || next == '?' || next == ';' || next == ':') {
      goto next_character;
    }
    return position;
  }
  if (character == '\0') {
    return position;
  }
  if (character == '\\' && text[position + 1] == 'n') {
    return position;
  }
next_character:
  ++position;
  character = text[position];
  while (character >= 0x80 && character <= 0xbf) {
    ++position;
    character = text[position];
  }
  goto check_character;
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c3c50
extern "C" void MatrixTextStringEncode(void *font, unsigned char *source,
                                       u16 *destination) {
  u16 character;
  while (*source != '\0') {
    source = NuUnicodeCharFromUTF8(&character, source);
    if (character == '~') {
      if (*source == '\0') {
        break;
      }
      source = NuUnicodeCharFromUTF8(&character, source);
      continue;
    }

    *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
    if (*destination == 0xffff) {
      NuUnicodeCharFromUTF8(&character,
                            (unsigned char *)((char *)("\xe2\x96\xa1")));
      *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
      if (*destination == 0xffff) {
        *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
      }
    }
    ++destination;
  }
  *destination = 0;
}

// Batman's Text3DEx takes two more arguments than saga's.
// FUNCTION: LEGOBATMAN 0x006c53b0
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue) {
  Text3DEx(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green,
           blue, 128, -1, 0);
}

extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                                 f32 y_scale, f32 z_scale, u32 alignment,
                                 u8 red, u8 green, u8 blue, f32 max_width,
                                 i32 max_lines, void *message_box,
                                 i32 suppress_draw, u32 alpha, i32 limit,
                                 i32 a18);

// FUNCTION: LEGOBATMAN 0x006c5f00
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, u32 alpha) {
  SmartTextExLimit(text, x, y, z, x_scale, y_scale, z_scale, alignment, red,
                   green, blue, max_width, max_lines, message_box,
                   suppress_draw, alpha, -1, 0);
}
