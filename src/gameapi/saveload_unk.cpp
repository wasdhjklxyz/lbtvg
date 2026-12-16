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

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

extern struct vufnt_s *QFont2D;

extern struct vufnt_s *QFont3DZ;

extern struct vufnt_s *QFont3D;

extern struct vufnt_s *QFont2DZ;

void NuQFntDestroy(VUFNT *);

extern struct vufnt_s *QFont2DLower;

i32 memcard_autosave = 0;

i32 memcard_autosaveenabled = 0;

i32 saveload_autosave = -1;

i32 memcard_autosaveneeded = 0;

i32 MenuSaveOccurred = 0;

extern i32 memcard_autosave_blocked;
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c1d40
i32 TriggerAutoSave(void) {
  if (memcard_autosave_blocked == 0 && memcard_autosave != 0 &&
      memcard_autosaveenabled != 0 && saveload_autosave != -1) {
    memcard_autosaveneeded = 1;
    MenuSaveOccurred = 0;
    return 1;
  }
  return 0;
}

extern void (*buttonmapfn)(char *, char *);
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrCpy(char *dst, const char *src);
int PcInput_GetCtrlStringPlayer();
extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out);

extern i32 g_unk00ad746c;

typedef struct vufnt_s VUFNT;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);
unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

// STUB: LEGOBATMAN 0x006c1d90
void MatrixTextStringEncodeSpace_006c1d90(unsigned char *source,
                                          u16 *destination, void *font) {
  u16 character;
  u16 pad;
  if (*source != '\0') {
    do {
      source = NuUnicodeCharFromUTF8(&character, source);
      if (character == 0xac) {
        character = ' ';
      } else if (character == '~') {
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
    } while (*source != '\0');
    *destination = 0;
    return;
  }
  *destination = 0;
}

// FUNCTION: LEGOBATMAN 0x006c1e50
extern i32 g_unk00ad7448;
extern void *g_unk00ad7434;
void Text3DStringEncode(char *source, u16 *destination) {
  void *font = (void *)g_unk00ad7448;
  if (font == 0) {
    font = g_unk00ad7434;
  }
  MatrixTextStringEncodeSpace_006c1d90((u8 *)source, destination, font);
}

// FUNCTION: LEGOBATMAN 0x006c1e80
void SetUnk00ad746c(i32 v) {
  if (v) {
    g_unk00ad746c = v;
  }
}

// FUNCTION: LEGOBATMAN 0x006c1ee0
// from saga-pc gameapi/gamemenuall.cpp
void TextDecodeCodeword(char *source, char *destination) {
  i32 button;
  i32 device;
  if (buttonmapfn != NULL) {
    buttonmapfn(source, source);
  }
  if (NuStrICmp(source, "back") == 0) {
    NuStrCpy(source, "circle");
  }
  if (NuStrICmp(source, "accept") == 0) {
    NuStrCpy(source, "cross");
  }
  if (NuStrICmp(source, "back") == 0) {
    NuStrCpy(source, "triangle");
  }
  if (NuStrICmp(source, "wii") == 0) {
    NuStrCpy(source, "logo");
  }
  if (NuStrICmp(source, "playstation") == 0) {
    NuStrCpy(source, "logo");
  }
  NuStrCpy(destination, source);
  button = -1;
  if (NuStrICmp(source, "padup") == 0) {
    button = 8;
  } else if (NuStrICmp(source, "padright") == 0) {
    button = 9;
  } else if (NuStrICmp(source, "paddown") == 0) {
    button = 10;
  } else if (NuStrICmp(source, "padleft") == 0) {
    button = 11;
  } else if (NuStrICmp(source, "triangle") == 0) {
    button = 12;
  } else if (NuStrICmp(source, "circle") == 0) {
    button = 13;
  } else if (NuStrICmp(source, "cross") == 0) {
    button = 14;
  } else if (NuStrICmp(source, "square") == 0) {
    button = 15;
  } else if (NuStrICmp(source, "l1") == 0) {
    button = 16;
  } else if (NuStrICmp(source, "l2") == 0) {
    button = 17;
  } else if (NuStrICmp(source, "r1") == 0) {
    button = 18;
  } else if (NuStrICmp(source, "r2") == 0) {
    button = 19;
  } else if (NuStrICmp(source, "l3") == 0) {
    button = 20;
  } else if (NuStrICmp(source, "r3") == 0) {
    button = 21;
  } else if (NuStrICmp(source, "select") == 0) {
    button = 22;
  } else if (NuStrICmp(source, "start") == 0) {
    button = 23;
  }
  device = PcInput_GetCtrlStringPlayer();
  if (device < 0) {
    device = 0;
  }
  PcInput_GetCtrlInputString(device, button, destination);
}

extern i32 g_unk00ad7470;

extern i32 g_unk00ad7448;
extern void *g_unk00ad7434;
extern void *g_unk00ad744c;
extern f32 g_unk0099f02c;
extern f32 g_unk0099eff0;
extern f32 g_unk0099efec;
struct Fnt006c2370 {
  char pad0[0x14];
  f32 f14;
};
extern "C" void NuQFntSet(void *font);
extern "C" void NuQFntSetScale(void *font, f32 x, f32 y);
extern "C" void NuQFntSetColour(void *font, u32 colour);
extern "C" void NuQFntMove(void *font, f32 x, f32 y, f32 z);
extern "C" void NuQFntPrintW(void *font, u16 *text);
void FUN_006c1d90(void *text, u16 *dst, void *font);
f32 FUN_007105a0(void *font, f32 *out);

// STUB: LEGOBATMAN 0x006c2370
f32 FUN_006c2370(void *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, u32 colour,
                 i32 flag) {
  u16 buf[0x1fc];
  f32 out[2];
  void *c;
  void *b = (void *)g_unk00ad7448;
  void *font = g_unk00ad7434;
  Fnt006c2370 *a = (Fnt006c2370 *)(b ? b : font);
  if (flag != 0 && (c = g_unk00ad744c) != NULL) {
    font = c;
    out[0] = a->f14 / ((Fnt006c2370 *)font)->f14 * g_unk0099f02c;
  } else {
    if (b != NULL) {
      font = b;
    }
    out[0] = 1.0f;
  }
  NuQFntSet(font);
  NuQFntSetScale(font, g_unk0099efec * sx * out[0],
                 g_unk0099eff0 * sy * out[0]);
  FUN_006c1d90(text, buf, font);
  out[0] = FUN_007105a0(font, &out[1]);
  NuQFntSetColour(font, colour);
  NuQFntMove(font, x, y, z);
  NuQFntPrintW(font, buf);
  return out[1];
}

// FUNCTION: LEGOBATMAN 0x006c24a0
void SetUnk00ad7470(i32 v) { g_unk00ad7470 = v; }

extern i32 g_unk00ad7448;

extern VUFNT *SmartTextFont;
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

void FUN_006c24b0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u32 alpha, i32 a,
                  i32 b);
// STUB: LEGOBATMAN 0x006c2fd0
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
  FUN_006c24b0(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha,
               -1, 0);
}

// FUNCTION: LEGOBATMAN 0x006c3030
void Text3DEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
               u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
  if (QFont2DLower != NULL) {
    VUFNT *saved_font = SmartTextFont;
    SmartTextFont = QFont2DLower;
    FUN_006c2fd0(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha);
    SmartTextFont = saved_font;
  }
}

struct MSGMTL_s {
  u8 pad0[0x40];
  u32 b0 : 1;
  u32 b1 : 3;
  u32 b4 : 2;
  u32 b6 : 2;
  u32 b8 : 2;
  u32 b10 : 2;
  u32 b12 : 2;
  u32 b14 : 2;
  u32 b16 : 2;
  u32 b18 : 1;
};
MSGMTL_s *NuMtlCreate(i32 count);
void NuMtlUpdate(MSGMTL_s *mtl);
extern MSGMTL_s *MessageMtl;
extern i32 MessageMtlInit;

// STUB: LEGOBATMAN 0x006c3500
void MessageBoxInitMtl(void) {
  MessageMtl = NuMtlCreate(1);
  MessageMtl->b14 = 3;
  MessageMtl->b4 = 1;
  MessageMtl->b16 = 2;
  MessageMtl->b8 = 1;
  MessageMtl->b10 = 1;
  MessageMtl->b18 = 1;
  MessageMtl->b0 = 1;
  MessageMtl->b1 = 0;
  NuMtlUpdate(MessageMtl);
  MessageMtlInit = 1;
}

// FUNCTION: LEGOBATMAN 0x006c37a0
void SetUnk00ad7448(i32 v) { g_unk00ad7448 = v; }

VUFNT *NuQFntLoadPtr(char *, char *, i32, i32, VARIPTR *, VARIPTR *);

i32 create_qfont2dlower = 0;

VUFNT *NuQFntDuplicate(VUFNT *, i32, i32, VARIPTR *, VARIPTR *);

i32 create_qfont2dz = 0;

i32 create_qfont3d = 0;

i32 create_qfont3dz = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c37d0
VUFNT *LoadGameFont(char *path, char *texture_path, VARIPTR *buffer,
                    VARIPTR *end, i32 plane) {
  QFont2D = NuQFntLoadPtr(path, texture_path, 4, plane, buffer, end);
  if (QFont2D != NULL) {
    if (create_qfont2dlower != 0) {
      QFont2DLower = NuQFntDuplicate(QFont2D, 4, plane - 1, buffer, end);
    }
    if (create_qfont2dz != 0) {
      QFont2DZ = NuQFntDuplicate(QFont2D, 4, 0x40000, buffer, end);
    }
    if (create_qfont3d != 0) {
      QFont3D = NuQFntDuplicate(QFont2D, 0x18, plane, buffer, end);
    }
    if (create_qfont3dz != 0) {
      QFont3DZ = NuQFntDuplicate(QFont2D, 0x4c, plane, buffer, end);
    }
  }
  return QFont2D;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c38a0
void UnloadGameFont(i32 unused) {
  if (QFont2DLower != NULL) {
    NuQFntDestroy(QFont2DLower);
    QFont2DLower = NULL;
  }
  if (QFont2DZ != NULL) {
    NuQFntDestroy(QFont2DZ);
    QFont2DZ = NULL;
  }
  if (QFont3D != NULL) {
    NuQFntDestroy(QFont3D);
    QFont3D = NULL;
  }
  if (QFont3DZ != NULL) {
    NuQFntDestroy(QFont3DZ);
    QFont3DZ = NULL;
  }
  NuQFntDestroy(QFont2D);
}

i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSet(VUFNT *font);
void NuQFntSetSpaceWidth(VUFNT *font, f32 width);

// FUNCTION: LEGOBATMAN 0x006c3920
void SetQFont2D() {
  NuQFntSetCoordinateSystem(3);
  NuQFntSet(QFont2D);
  NuQFntSetSpaceWidth(QFont2D, 12.0f);
}

extern f32 g_unk0099efec;
extern f32 g_unk0099f028;

// FUNCTION: LEGOBATMAN 0x006c3950
void SetUnk0099efec(f32 a, f32 b) {
  g_unk0099efec = a;
  g_unk0099f028 = b;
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

extern void FUN_006c2150(void *src, u8 *dst);
extern int NuStrLenU(u8 *str);

// FUNCTION: LEGOBATMAN 0x006c3c00
int FUN_006c3c00(void *src) {
  u8 buf[0x200];
  FUN_006c2150(src, buf);
  return NuStrLenU(buf);
}
// write it here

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

struct FntEnt006c3f10 {
  u16 id;
  u16 idx;
};
struct FntGlyph006c3f10 {
  char pad0[8];
  f32 f8;
};
struct Fnt006c3f10 {
  char pad0[0xc];
  i32 count;
  char pad10[4];
  f32 f14;
  char pad18[0x34 - 0x18];
  FntGlyph006c3f10 *tab34;
  FntEnt006c3f10 *list38;
};
extern void *g_unk00ad744c;
extern f32 g_unk0099f02c;

struct NumtxMT {
  f32 m[16];
};
extern "C" void NuMtxMul(NumtxMT *m, NumtxMT *m0, NumtxMT *m1);
extern "C" void NuQFntPushPrintMode(u32 mode);
extern "C" void NuQFntPopPrintMode(void);
extern "C" void NuQFntPushCoordinateSystem(i32 mode);
extern "C" void NuQFntPopCoordinateSystem(void);
extern "C" void NuQFntSet(void *font);
extern "C" void NuQFntSetScale(void *font, f32 x, f32 y);
extern "C" f32 NuQFntPrintLenW(void *font, u16 *text);
extern "C" f32 NuQFntHeight(void *font);
extern "C" void NuQFntSetMtx(void *font, NumtxMT *mtx);
extern "C" void NuQFntSetColour(void *font, u32 colour);
extern "C" void NuQFntSetICGap(void *font, f32 gap);
extern "C" void NuQFntMove(void *font, f32 x, f32 y, f32 z);
extern "C" void NuQFntPrintW(void *font, u16 *text);
extern "C" NumtxMT *NuCameraGetAxes2(void);
extern i32 MenuStopDraw;
extern void *g_unk00ad7444;
extern f32 g_unk0099eff8;

// FUNCTION: LEGOBATMAN 0x006c3d00
extern "C" void MatrixText(void *font, unsigned char *text, f32 x, f32 y, f32 z,
                           f32 x_scale, f32 y_scale, u32 alignment, u32 colour,
                           NumtxMT *matrix, i32 camera_relative) {
  u16 encoded[512];
  f32 width;
  f32 height;
  NumtxMT draw_matrix;
  if (text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
    return;
  }
  if (font == NULL) {
    font = g_unk00ad7444;
  }
  if (font == NULL) {
    return;
  }
  NuQFntPushPrintMode(4);
  NuQFntPushCoordinateSystem(4);
  NuQFntSet(font);
  MatrixTextStringEncode(font, text, encoded);
  NuQFntSetScale(font, x_scale * g_unk0099eff8, y_scale * g_unk0099eff8);
  width = NuQFntPrintLenW(font, encoded);
  height = NuQFntHeight(font);
  y -= height * 0.5;
  if ((alignment & 4) != 0) {
    y -= height * 0.5;
  } else if ((alignment & 1) != 0) {
    y += height * 0.5;
  }
  if ((alignment & 2) == 0) {
    if ((alignment & 8) != 0) {
      x -= width;
    } else {
      x -= width * 0.5;
    }
  }
  if (camera_relative != 0) {
    NuMtxMul(&draw_matrix, matrix, NuCameraGetAxes2());
  } else {
    draw_matrix = *matrix;
  }
  NuQFntSetMtx(font, &draw_matrix);
  NuQFntSetColour(font, colour);
  NuQFntSetICGap(font, 2.0f);
  NuQFntMove(font, x, y, z);
  NuQFntPrintW(font, encoded);
  NuQFntPopCoordinateSystem();
  NuQFntPopPrintMode();
}

// STUB: LEGOBATMAN 0x006c3f10
void FUN_006c3f10(Fnt006c3f10 *dst, Fnt006c3f10 *src) {
  Fnt006c3f10 *a = dst;
  if (a == NULL) {
    a = (Fnt006c3f10 *)g_unk00ad7434;
  }
  dst = a;
  if (src == NULL) {
    src = (Fnt006c3f10 *)g_unk00ad744c;
  }
  if (dst != NULL && src != NULL) {
    f32 ratio = dst->f14 / src->f14 * g_unk0099f02c;
    for (i32 i = 0; i < src->count; i++) {
      for (i32 j = 0; j < dst->count; j++) {
        if (dst->list38[j].id == src->list38[i].id) {
          if (src->list38[i].id >= 0x531 && src->list38[i].id <= 0x540) {
            f32 v = src->tab34[src->list38[i].idx].f8 * ratio;
            dst->tab34[dst->list38[j].idx].f8 = v;
          }
          break;
        }
      }
    }
  }
}

extern "C" int NuSPrintf(char *buf, char *fmt, ...);
extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4);
int NuPadUnk006d5df0(int i);
extern char g_getbutton_buf[];

// STUB: LEGOBATMAN 0x006c4020
extern "C" char *_getbutton(int flag, int ctrl) {
  char a[32] = "";
  char b[32] = "";
  int p0 = NuPadUnk006d5df0(0);
  int p1 = NuPadUnk006d5df0(1);
  if (flag != 0 && p0 >= 0) {
    NuStrCpy(a, PcInput_GetInputName(p0, ctrl, 0, 0));
  }
  if (ctrl != 0 && p1 >= 0) {
    NuStrCpy(b, PcInput_GetInputName(p1, ctrl, 0, 0));
  }
  if (a[0] != 0 && b[0] != 0) {
    NuSPrintf(g_getbutton_buf, "~0%s~~ \\ ~0%s~~", a, b);
  } else {
    NuSPrintf(g_getbutton_buf, "~0%s%s~~", a, b);
  }
  return g_getbutton_buf;
}

void DrawMenuButtonPromptsEx(i32, i32, i32, i32, u32, u32, u32, u32);

extern i32 MenuDrawDropShadows;

// FUNCTION: LEGOBATMAN 0x006c4810
void MenuText3DShadow(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                      u32 alignment, u32 red, u32 green, u32 blue, u32 alpha) {
  if (MenuDrawDropShadows != 0) {
    f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
    f32 shadow_y = y - sy * 0.015f;
    Text3DEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0,
              (u8)alpha >> 2);
  }
  FUN_006c24b0(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha,
               -1, 0);
}

extern char *g_unk0099e480;
extern char *g_unk0099e484;
extern f32 g_unk0099e3cc;
extern f32 g_unk0099e3c4;
extern f32 g_unk0099f02c;
extern "C" i32 PcInput_PortIsKeyboard(i32 port);
extern "C" i32 PcInput_PortIsUC(i32 port);
extern "C" i32 PcInput_GetValue_0051ff60();

// STUB: LEGOBATMAN 0x006c48f0
void DrawMenuButtonPromptsEx(i32 confirm, i32 cancel, i32 flags, i32 enabled,
                             u32 red, u32 green, u32 blue, u32 alpha) {
  char accept_text[128];
  char cancel_text[128];
  char axes_text[128];
  char *accept = "[[accept]]";
  char *back = "[[back]]";
  char *left = "[[padleft]]";
  char *right = "[[padright]]";
  char **keys;
  i32 device;
  f64 row_delta;
  f32 y;
  f32 scale;
  f64 x;
  u32 r = red;
  u32 g = green;
  u32 b = blue;
  device = NuPadUnk006d5df0(PcInput_GetCtrlStringPlayer());
  if (PcInput_PortIsKeyboard(device)) {
    keys = (char **)PcInput_GetValue_0051ff60();
    accept = keys[0x70 / 4];
    back = keys[1];
    left = keys[0x32c / 4];
    right = keys[0x334 / 4];
  }
  if (enabled) {
    NuSPrintf(accept_text, "%s ~0%s", g_unk0099e480, accept);
    NuSPrintf(cancel_text, "%s ~0%s", g_unk0099e484, back);
  } else {
    NuSPrintf(accept_text, "~0$s~~ %s", accept, g_unk0099e480);
    NuSPrintf(cancel_text, "~0%s~~ %s", back, g_unk0099e484);
  }
  if (!PcInput_PortIsUC(device)) {
    NuSPrintf(axes_text, "%s ~0%s~~ / ~0$s", g_unk0099e480, left, right);
  } else {
    NuSPrintf(axes_text, "~0$s~~ %s ~0$s", left, g_unk0099e480, right);
  }

  row_delta = (f64)g_unk0099e3cc * (f64)0.8f * g_unk0099f02c;
  y = (f32)(row_delta - (f64)0.85f);
  y = y + row_delta;
  y = y - 0.05f;
  if (confirm) {
    y = (f32)((f64)y - row_delta);
  }
  if (cancel) {
    y = (f32)((f64)y - row_delta);
  }
  if (flags) {
    y = (f32)((f64)y - row_delta);
  }
  if (confirm) {
    x = enabled ? 0.85f : -0.85f;
    scale = 0.8f * g_unk0099e3c4;
    MenuText3DShadow(accept_text, x, y, 1, scale, scale, scale,
                     enabled ? 12 : 6, r, g, b, alpha);
    row_delta = (f64)g_unk0099e3cc * (f64)0.8f * g_unk0099f02c;
    y = y + row_delta;
  }
  if (cancel) {
    x = enabled ? 0.85f : -0.85f;
    scale = 0.8f * g_unk0099e3c4;
    MenuText3DShadow(cancel_text, x, y, 1, scale, scale, scale,
                     enabled ? 12 : 6, r, g, b, alpha);
    row_delta = (f64)g_unk0099e3cc * (f64)0.8f * g_unk0099f02c;
    y = y + row_delta;
  }
  if (flags) {
    x = enabled ? 0.85f : -0.85f;
    scale = 0.8f * g_unk0099e3c4;
    MenuText3DShadow(axes_text, x, y, 1, scale, scale, scale, enabled ? 12 : 6,
                     r, g, b, alpha);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c4c60
void DrawMenuButtonPrompts(i32 confirm, i32 cancel, i32 enabled, u32 red,
                           u32 green, u32 blue, u32 alpha) {
  DrawMenuButtonPromptsEx(confirm, cancel, 0, enabled, red, green, blue, alpha);
}

void saveloadASCallEachFrame(void);
void FUN_006c16e0(void);
extern i32 saveload_cardchanged;
extern i32 memcard_cardchanged;
extern i32 memcard_slotsused;
extern i32 saveload_savepresent;
extern i32 saveload_slotused[];

// FUNCTION: LEGOBATMAN 0x006c5350
void loadsaveCallEachFrame(void) {
  saveloadASCallEachFrame();
  if (saveload_cardchanged != 0) {
    memcard_cardchanged = 1;
  }
  FUN_006c16e0();
  memcard_slotsused = 0;
  if (saveload_savepresent != 0) {
    i32 i;
    for (i = 0; i < SAVESLOTS; ++i) {
      if (saveload_slotused[i] != 0) {
        ++memcard_slotsused;
      }
    }
  }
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

#include <stdio.h>

// TCS layout, from saga-pc gameapi/gui/apimenu.h
typedef struct menu_s {     // size 0xe0
  f32 menu_time;            // 0x00
  f32 time_04;              // 0x04
  i16 selected_column;      // 0x08
  i16 selected_row;         // 0x0a
  i16 first_column;         // 0x0c
  i16 first_row;            // 0x0e
  i16 last_column;          // 0x10
  i16 last_row;             // 0x12
  i16 menu;                 // 0x14
  i8 previous_menu;         // 0x16
  i8 flags_17;              // 0x17
  f32 transition_time;      // 0x18
  f32 transition_duration;  // 0x1c
  f32 repeat_up_time;       // 0x20
  f32 repeat_down_time;     // 0x24
  f32 repeat_left_time;     // 0x28
  f32 repeat_right_time;    // 0x2c
  u8 repeat_up_count;       // 0x30
  u8 repeat_down_count;     // 0x31
  u8 repeat_left_count;     // 0x32
  u8 repeat_right_count;    // 0x33
  i32 selected_item;        // 0x34
  i32 selected_item_column; // 0x38
  i32 previous_item;        // 0x3c
  u32 buttons_held;         // 0x40
  u32 buttons_pressed;      // 0x44
  i32 column_count;         // 0x48
  i32 row_count;            // 0x4c
  i32 enter_state;          // 0x50
  i32 up_pressed;           // 0x54
  i32 down_pressed;         // 0x58
  i32 left_pressed;         // 0x5c
  i32 right_pressed;        // 0x60
  i32 confirm_pressed;      // 0x64
  i32 cancel_pressed;       // 0x68
  i32 up_held;              // 0x6c
  i32 down_held;            // 0x70
  i32 left_held;            // 0x74
  i32 right_held;           // 0x78
  u32 start_pressed;        // 0x7c
  u32 select_pressed;       // 0x80
  u32 action_04_pressed;    // 0x84
  u32 action_08_pressed;    // 0x88
  i32 draw_item;            // 0x8c
  f32 item_scale;           // 0x90
  f32 draw_x;               // 0x94
  f32 draw_y;               // 0x98
  f32 draw_z;               // 0x9c
  f32 draw_offset;          // 0xa0
  f32 centre_offset;        // 0xa4
  u8 reserved_a8[4];        // 0xa8
  i32 paused;               // 0xac
  i32 state_b0;             // 0xb0
  i32 state_b4;             // 0xb4
  i32 state_b8;             // 0xb8
  i32 state_bc;             // 0xbc
  i32 state_c0;             // 0xc0
  f32 *item_offsets;        // 0xc4
  f32 item_offset_scale;    // 0xc8
  u8 unknown_00cc[4];       // 0xcc
  f32 item_scale_x;         // 0xd0
  f32 item_spacing;         // 0xd4
  i32 input_disabled;       // 0xd8
  i32 state;                // 0xdc
} MENU;

void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32,
                     i32, void *, i32, i32);

extern i32 MenuA;

extern u8 MENUNORMALB;

extern u8 MENUNORMALG;

extern u8 MENUNORMALR;

extern char *apitxt_NOTENOUGHSPACE;

extern f32 MenuTextScale;

extern void *FUN_0072e270(void *a, void *b, i32 c, void *d, void *e, void *f);

// FUNCTION: LEGOBATMAN 0x006c6170
void *FUN_006c6170(void *a1, void *a2, void *a3, void *a4, void *a5) {
  g_unk0099f02c = 1.0f;
  void *r = g_unk00ad744c;
  if (r == NULL) {
    r = FUN_0072e270(a1, a2, 4, a5, a3, a4);
    g_unk00ad744c = r;
    if (r != NULL) {
      FUN_006c3f10((Fnt006c3f10 *)g_unk00ad7434, (Fnt006c3f10 *)r);
      r = g_unk00ad744c;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x006c63c0
void MenuDrawTextColoured(char *text, i32 red, i32 green, i32 blue) {
  MenuSmartTextEx(text, 0.0f, 0.15f, 1.0f, MenuTextScale, MenuTextScale,
                  MenuTextScale, 0, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

extern f32 g_unk0099e3cc;
extern f32 g_unk0099e3dc;
extern f32 g_unk0099e3e0;
extern f32 g_unk0099e3e4;
extern f32 g_unk00ad7314;
extern i32 g_unk00ad735c;
extern i32 g_unk00ad6974;
extern i32 g_unk00ad7358;
extern u8 g_unk00ad7355, g_unk0099e3d7, g_unk0099e3d8, g_unk0099e3d9,
    g_unk00ad7356, g_unk0099e3da, g_unk00ad6970, g_unk00ad6971, g_unk00ad6972,
    g_unk00ad7351, g_unk0099e3d2, g_unk0099e3d3;

// STUB: LEGOBATMAN 0x006c6480
void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha) {
  MENU *view = menu;
  f32 scale;
  f32 spacing;
  union {
    u8 byte;
    u32 slot;
  } red, green, blue;

  alpha = alpha > 128 ? 128 : alpha;
  scale = (view->item_scale_x == 0.0f ? g_unk0099e3c4 : view->item_scale_x) *
          g_unk0099e3e0;
  spacing = (view->item_spacing == 0.0f ? g_unk0099e3cc : view->item_spacing) *
            g_unk0099e3e0;
  if (view->item_offsets != NULL) {
    Text3DEx2(text,
              (f32)(view->draw_x +
                    (f64)view->item_offset_scale * (f64)*view->item_offsets),
              (f32)(view->draw_y +
                    (f64)view->item_offsets[1] * view->item_offset_scale),
              view->draw_z, (f32)((f64)scale * g_unk0099e3dc), scale, scale,
              g_unk00ad735c, 0, 0, 0, alpha >> 2);
  }
  if (view->draw_item >= *(i16 *)((u8 *)view + 0xe) &&
      view->draw_item <= *(i16 *)((u8 *)view + 0x12)) {
    if (view->draw_item == *(i16 *)((u8 *)menu + 0xa)) {
      if (g_unk00ad6974 != 0) {
        red.byte = g_unk00ad7355;
        green.byte = g_unk0099e3d7;
        blue.byte = g_unk0099e3d8;
      } else {
        red.byte = g_unk0099e3d9;
        green.byte = g_unk00ad7356;
        blue.byte = g_unk0099e3da;
      }
      if (g_unk00ad7314 > 0.0f) {
        red.byte = (u8)(g_unk00ad7355 * (f64)g_unk00ad7314 +
                        g_unk0099e3d9 * (1.0 - g_unk00ad7314));
        green.byte = (u8)(g_unk0099e3d7 * (f64)g_unk00ad7314 +
                          g_unk00ad7356 * (1.0 - g_unk00ad7314));
        blue.byte = (u8)(g_unk0099e3d8 * (f64)g_unk00ad7314 +
                         g_unk0099e3da * (1.0 - g_unk00ad7314));
      }
    } else if (g_unk00ad7358 != 0) {
      red.byte = g_unk00ad6971;
      green.byte = g_unk00ad6972;
      blue.byte = g_unk00ad6970;
    } else {
      red.byte = g_unk00ad7351;
      green.byte = g_unk0099e3d2;
      blue.byte = g_unk0099e3d3;
    }
    if (view->item_offsets != NULL) {
      FUN_006c2fd0(text, view->draw_x, view->draw_y, view->draw_z,
                   (f32)((f64)scale * g_unk0099e3dc), scale, scale,
                   g_unk00ad735c, red.slot, green.slot, blue.slot, alpha);
    } else {
      MenuSmartTextEx(text, view->draw_x, view->draw_y, view->draw_z,
                      (f32)((f64)scale * g_unk0099e3dc), scale, scale,
                      g_unk00ad735c, red.slot, green.slot, blue.slot,
                      g_unk0099e3e4, 1, NULL, 0, alpha);
    }
  }
  ++view->draw_item;
  view->draw_y = (f32)((f64)spacing + view->draw_y);
  g_unk00ad7358 = 0;
  g_unk00ad735c = 0;
  g_unk0099e3dc = 1.0f;
  g_unk0099e3e0 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x006c6b90
static void MenuDrawNotEnoughSpaceMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_NOTENOUGHSPACE, 0.0f, 0.3f, 1.0f, scale, scale, scale,
                  0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0,
                  MenuA);
}

void SmartTextEx2(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32,
                  i32, void *, i32, u32);

VUFNT *SmartTextFont = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c5f80
void SmartTextEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                  i32 max_lines, void *box, i32 suppress, u32 alpha) {
  VUFNT *saved_font = SmartTextFont;
  if (QFont2DLower != NULL) {
    SmartTextFont = QFont2DLower;
  }
  SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width,
              max_lines, box, suppress, alpha);
  SmartTextFont = saved_font;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c6010
extern "C" void SmartTextExDrop(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                                f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                                u8 green, u8 blue, f32 max_width, i32 max_lines,
                                void *message_box, i32 suppress_draw,
                                u32 alpha) {
  SmartTextEx2(text, x - x_scale * 0.007f, y - y_scale * 0.01f, z, x_scale,
               y_scale, z_scale, alignment, 0, 0, 0, max_width, max_lines,
               message_box, suppress_draw, alpha);
  SmartTextEx(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green,
              blue, max_width, max_lines, message_box, suppress_draw, alpha);
}

i32 MenuDrawDropShadows = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c61d0
void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                     u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha) {
  if (MenuDrawDropShadows != 0) {
    f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
    f32 shadow_y = y - sy * 0.015f;
    SmartTextEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0,
                 max_width, max_lines, box, suppress, alpha >> 2);
  }
  SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width,
              max_lines, box, suppress, alpha);
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c73e0
void MenuDrawNotEnoughSpace(MENU *menu) {
  char message[1024];
  if (0) {
    sprintf(message, "");
  }
  MenuDrawNotEnoughSpaceMessage();
}

extern char *apitxt_FORMATTING;

extern char *apitxt_FORMATTINGCOMPLETE;

static void MenuDrawFormattedMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_FORMATTINGCOMPLETE, 0.0f, 0.0f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3,
                  NULL, 0, MenuA);
}

extern f32 MenuAlpha;

extern i32 memcard_formatfailed;

static void MenuDrawFormattingMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_FORMATTING, 0.0f, 0.2f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                  MenuA);
}

static i32 MenuFormattingResultShown = 0;

extern f32 memcard_formatmessage_delay;

extern i32 memcard_formatme;

extern i32 memcard_formatting;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7400
extern "C" void MenuDrawFormatting(MENU *menu) {
  if (memcard_formatting != 0 || memcard_formatme != 0 ||
      memcard_formatmessage_delay > 0.0f) {
    MenuFormattingResultShown = 0;
    MenuDrawFormattingMessage();
    return;
  }
  if (memcard_formatfailed != 0) {
    if (MenuFormattingResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuFormattingResultShown = 1;
    }
    return;
  }
  if (MenuFormattingResultShown == 0) {
    MenuAlpha = 0.0f;
    MenuA = 0;
    MenuFormattingResultShown = 1;
  }
  MenuDrawFormattedMessage();
}

extern char *apitxt_DELETING;

extern char *apitxt_DELETECOMPLETE;

static void MenuDrawDeletedMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_DELETECOMPLETE, 0.0f, 0.0f, 1.0f, scale, scale, scale,
                  0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0,
                  MenuA);
}

extern i32 memcard_deletefailed;

static void MenuDrawDeletingMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_DELETING, 0.0f, 0.2f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                  MenuA);
}

static i32 MenuDeleteResultShown = 0;

extern f32 memcard_deletemessage_delay;

extern i32 memcard_deletestarted;

extern i32 memcard_deleteneeded;

static u8 MENUHEADERB = 0xff;

static i32 header_b = 0;

static u8 MENUHEADERG = 0x7f;

static i32 header_g = 0;

static u8 MENUHEADERR = 0;

static i32 header_r = 0;

extern i32 MenuDisableHeaders;
extern char MenuHeader[];
extern f32 MenuTopY;
// FUNCTION: LEGOBATMAN 0x006c62e0
void DrawMenuHeader(void) {
  if (MenuDisableHeaders == 0) {
    MenuSmartTextEx(MenuHeader, 0, MenuTopY, 1, MenuTextScale, MenuTextScale,
                    MenuTextScale, 0, (u8)header_r, (u8)header_g, (u8)header_b,
                    1.2f, 1, NULL, 0, MenuA);
  }
}

int NuStrCpy(char *dst, const char *src);

extern char *apitxt_DELETEGAME;

extern char MenuHeader[64];

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7490
void MenuDrawDeleting(MENU *menu) {
  NuStrCpy(MenuHeader, apitxt_DELETEGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (memcard_deleteneeded != 0 || memcard_deletestarted != 0 ||
      memcard_deletemessage_delay > 0.0f) {
    MenuDeleteResultShown = 0;
    MenuDrawDeletingMessage();
  } else if (memcard_deletefailed != 0) {
    if (MenuDeleteResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuDeleteResultShown = 1;
    }
  } else {
    if (MenuDeleteResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuDeleteResultShown = 1;
    }
    MenuDrawDeletedMessage();
  }
}

extern char *apitxt_GAMESAVING;

extern char *apitxt_FAILEDTOSAVE;

extern char *apitxt_FAILEDTOOVERWRITE;

extern i32 Menu_Overwriteflag;

extern char *apitxt_GAMESAVED;

static void MenuDrawSavedMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_GAMESAVED, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                  MenuA);
}

static void MenuDrawSaveFailedMessage(void) {
  f32 scale = MenuTextScale;
  if (Menu_Overwriteflag != 0) {
    MenuSmartTextEx(apitxt_FAILEDTOOVERWRITE, 0.0f, 0.0f, 1.0f, scale, scale,
                    scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3,
                    NULL, 0, MenuA);
  } else {
    MenuSmartTextEx(apitxt_FAILEDTOSAVE, 0.0f, 0.0f, 1.0f, scale, scale, scale,
                    0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0,
                    MenuA);
  }
}

extern i32 memcard_savefailed;

static void MenuDrawSavingMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_GAMESAVING, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                  MenuA);
}

static i32 MenuSaveResultShown = 0;

extern f32 memcard_savemessage_delay;

extern i32 memcard_savestarted;

extern i32 memcard_saveneeded;

extern char *apitxt_SAVEGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c75f0
void MenuDrawSaving(MENU *menu) {
  NuStrCpy(MenuHeader, apitxt_SAVEGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (memcard_saveneeded != 0 || memcard_savestarted != 0 ||
      memcard_savemessage_delay > 0.0f) {
    MenuSaveResultShown = 0;
    MenuDrawSavingMessage();
  } else if (memcard_savefailed != 0) {
    if (MenuSaveResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuSaveResultShown = 1;
    }
    MenuDrawSaveFailedMessage();
  } else {
    if (MenuSaveResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuSaveResultShown = 1;
    }
    MenuDrawSavedMessage();
  }
}

extern char *apitxt_CANCEL;

void DrawMenuEntryEx(MENU *, char *, u8);

extern char *apitxt_RETRY;

extern f32 MENUDY;

extern f32 MENUBOTY;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c77d0
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy,
                          f32 sz, i32 align, i32 red, i32 green, i32 blue,
                          f32 max_width, i32 center) {
  SmartTextEx(text, x, y, z, sx, sy, sz, align, red, green, blue, max_width,
              center, NULL, 0, 128);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7840
extern "C" void DrawMenuEntry(MENU *menu, char *text) {
  DrawMenuEntryEx(menu, text, MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7970
void MenuDrawNoMemoryCard(MENU *menu) {
  menu->draw_y = MENUBOTY - MENUDY;
  DrawMenuEntryEx(menu, apitxt_RETRY, (u8)MenuA);
  DrawMenuEntryEx(menu, apitxt_CANCEL, (u8)MenuA);
}

extern char *apitxt_NO;

extern char *apitxt_YES;

extern char *apitxt_CONFIRMDELETE;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c79f0
void MenuDrawDeleteConfirm(MENU *menu) {
  MenuSmartTextEx(apitxt_CONFIRMDELETE, 0.0f, 0.0f, 1.0f, MenuTextScale,
                  MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                  MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
  DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

void MenuText3DEx(char *, f32, f32, f32, f32, f32, f32, u32, u32, u32, u32,
                  i32);

extern char *apitxt_CONFIRMLOAD;

extern char *apitxt_LOADGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7d40
void MenuDrawLoadConfirm(MENU *menu) {
  NuStrCpy(MenuHeader, apitxt_LOADGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  MenuText3DEx(apitxt_CONFIRMLOAD, 0.0f, -0.3f, 1.0f, MenuTextScale,
               MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
               MENUNORMALB, (u8)MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
  DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

extern char *apitxt_DOYOUWANTTOABORTFORMAT;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c8000
void MenuDrawFormatCancel(MENU *menu) {
  MenuSmartTextEx(apitxt_DOYOUWANTTOABORTFORMAT, 0.0f, -0.3f, 1.0f,
                  MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                  MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
  DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c8d20
void Unk_006c8d20(void) {}

// FUNCTION: LEGOBATMAN 0x006c8d40
void Unk_006c8d40(void) {}

// FUNCTION: LEGOBATMAN 0x006c8d50
void Unk_006c8d50(void) {}
