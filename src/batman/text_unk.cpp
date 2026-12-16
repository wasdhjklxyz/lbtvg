// batman/, file unknown (between LoadPerm2 and Text_LoadStrings).

#include "../nu2api/nucore/nustring.h"
#include <stdio.h>
#include <string.h>

extern char **TTab;
char *getbutton(i32 button, char *a, char *b);

// TCS layout, from saga-pc nu2api/nuwin32/pcapi.h
typedef struct PC_WINDOW_OPTIONS { // size 0x460
  i32 context;                     // 0x000
  char file_name[1024];            // 0x004
  i32 device_width;                // 0x404
  i32 device_height;               // 0x408
  i32 client_width;                // 0x40c
  i32 client_height;               // 0x410
  i32 window_x;                    // 0x414
  i32 window_y;                    // 0x418
  i32 refresh_rate;                // 0x41c
  i32 multisample;                 // 0x420
  i32 aspect_mode;                 // 0x424
  i32 sfxvolume;                   // 0x428
  i32 musicvolume;                 // 0x42c
  i32 mastervolume;                // 0x430
  u8 musicenabled;                 // 0x434
  u8 unknown_435[3];               // 0x435
  i32 mousesensitivity;            // 0x438
  u8 inverty;                      // 0x43c
  u8 vibration;                    // 0x43d
  u8 unknown_43e[2];               // 0x43e
  i32 bloommethod;                 // 0x440
  i32 desiredbloommethod;          // 0x444
  u8 bloomenabled;                 // 0x448
  u8 unknown_449[3];               // 0x449
  i32 shadowmethod;                // 0x44c
  i32 desiredshadowmethod;         // 0x450
  u8 shadowsenabled;               // 0x454
  u8 speedblursupported;           // 0x455
  u8 speedblurenabled;             // 0x456
  u8 usehires;                     // 0x457
  u8 usehirespending;              // 0x458
  u8 option459;                    // 0x459
  u8 unknown_45a[2];               // 0x45a
  i32 forceshadermodel;            // 0x45c
#ifdef __cplusplus
  PC_WINDOW_OPTIONS();
  void SetWidth(i32 value);
  void SetHeight(i32 value);
  void SetDeviceWidth(i32 value);
  void SetDeviceHeight(i32 value);
  void SetRefresh(i32 value);
  void SetMultisample(i32 value);
  void SetSfxVolume(i32 value);
  void SetMusicVolume(i32 value);
  void SetMasterVolume(i32 value);

  i32 GetSfxVolume() { return sfxvolume; }

  i32 GetMusicVolume() { return musicvolume; }

  i32 GetMasterVolume() { return mastervolume; }

  i32 GetAspectMode() { return aspect_mode; }

  void SetMusicEnabled(u8 value);
  void SetBloomMethod(i32 value);
  void SetShadowMethod(i32 value);

  i32 GetShadowMethod() { return shadowmethod; }

  i32 GetForceShaderModel() { return forceshadermodel; }

  void SetSpeedBlurSupported(u8 value);
  void Save();
  void Defaults();
  void Validate();
  void InitializePath();
  void Load();
  void SetDesiredBloomMethod(i32 value);
  void SetDesiredShadowMethod(i32 value);
  void SetSpeedBlurEnabled(u8 value);
  void SetUseHires(u8 value);
  void SetOption459(u8 value);
  void SetWindowX(i32 value);
  void SetWindowY(i32 value);
  i32 GetDeviceWidth();
  i32 GetDeviceHeight();
  i32 GetRefresh();
  i32 GetMultisample();
  i32 GetBloomMethod();
  i32 GetDesiredBloomMethod();
  i32 GetDesiredShadowMethod();
  u8 GetSpeedBlurSupported();
  i32 GetClientWidth();
  i32 GetClientHeight();
  i32 GetWindowX();
  i32 GetWindowY();
  void SetMouseSensitivity(i32 value);
  void SetInvertY(u8 value);
  void SetVibration(u8 value);
  void SetForceShaderModel(i32 value);

  void SetAspectMode(i32);
  void SetShadowsEnabled(u8);
  void SetBloomEnabled(u8);
  void SetUseHiresPending(u8);
  u8 IsBloomEnabled();
  u8 AreShadowsEnabled();
  u8 IsSpeedBlurEnabled();
  u8 IsHiresEnabled();
  u8 IsHiresPending();
  u8 fun_00509080();
#endif
} PC_WINDOW_OPTIONS;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00408740
i32 PC_WINDOW_OPTIONS::GetBloomMethod() { return bloommethod; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00408750
i32 PC_WINDOW_OPTIONS::GetDesiredBloomMethod() { return desiredbloommethod; }

i32 PcInput_PortIsKeyboard(i32);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/pcbatman.cpp
// FUNCTION: LEGOBATMAN 0x004088c0
i32 PcInputCommandAllowed(i32 port, i32 command) {
  if (PcInput_PortIsKeyboard(port) &&
      ((command >= 4 && command <= 7) || (u32)(command - 8) <= 3)) {
    return 0;
  }
  return 1;
}
extern "C" char __ImageBase;
extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuFileSetAppDirectory(char *path);
extern "C" i32 NuInitHardware(VARIPTR *buffer, VARIPTR *end, ...);
extern "C" int NuRegionGet(void);
extern "C" void InitPadDescriptors(const u16 *first, const u16 *second,
                                   const u16 *third, const u16 *fourth,
                                   const i8 *order);
void InitGameBeforeConfig(void);
void InitPanel(u8 widescreen);
void Unk_006f11e0(f32 a, f32 b, i32 c);
void NuTimeBarInit(void);
struct NUCAMERA;
extern "C" NUCAMERA *NuCameraCreate();
i32 NuTimeBarCreateSet(i32 *colours);
struct OPTIONSSAVE_s;
f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product,
                  const char *icon, const char *title, i32 flags);

extern i32 g_unk0093547c;
extern VARIPTR g_unk00a958a0;
extern VARIPTR g_unk00a958a8;
extern VARIPTR g_unk00a9589c;
extern VARIPTR g_unk00a958d8;
extern char g_unk009be490[];
extern i32 *g_unk00a96384;
extern i32 g_unk00a97b88[];
extern char g_unk008511c0[];
extern i32 g_unk009be48c;
extern i32 g_unk00a28b4c;
extern i32 g_unk00a96070;
extern i32 g_unk009be594;
extern i32 g_unk0093546c;
extern i32 g_unk009be5a0;
extern i32 g_unk009be59c;
extern i32 g_unk0093555c;
extern i32 g_unk0094c070;
extern i32 g_unk009d0efc;
extern char *g_unk009c59cc;
extern i32 g_unk0094c080;
extern i32 g_unk0094c084;
extern char g_unk0094c088;
extern u8 g_unk0094c08c;
extern char *g_unk00940ef4;
extern char g_unk00940ef8[];
extern char g_unk009cabdc[];
extern NUCAMERA *g_unk00a96128;
extern i32 g_unk00a95fe8;
extern i32 g_unk00a95fb4;
extern i32 g_unk00a95fb8;
extern i32 g_unk00a95fbc;

// STUB: LEGOBATMAN 0x00408900
extern "C" void InitOnce(i32 argc, char **argv) {
  g_unk00a958a0.void_ptr = NuMemAllocFn(g_unk0093547c, ".\\pcbatman.cpp", 0x66);
  g_unk00a958d8.addr = g_unk00a958a0.addr + (u32)g_unk0093547c;
  g_unk00a9589c = g_unk00a958a0;
  InitGameBeforeConfig();
  NuFileSetAppDirectory(g_unk009be490);
  NuFileSetAppDirectory(g_unk009be490);
  Unk_006f11e0(1.0f, 0.5f, 0);
  g_unk00a96384 = g_unk00a97b88;
  i16 first[] = {0x1e, 0x20, 0x11, 0x1f, -1,   -1,   -1,   -1, -1,
                 -1,   0x1d, 0x39, 0x25, 0x24, 0x16, 0x23, -1, -1,
                 -1,   0x1c, -1,   -1,   -1,   -1,   -1};
  i16 third[] = {0xcb, 0xcd, 0xc8, 0xd0, -1,   -1,   -1,   -1, -1,
                 -1,   0x9d, 0x52, 0x51, 0x50, 0x4c, 0x4f, -1, -1,
                 -1,   0x9c, -1,   -1,   -1,   -1,   -1};
  i8 order[] = {0,  1, 2, 3, 12, 13, 14, 15, 16, 18,
                23, 4, 5, 6, 7,  8,  10, 11, 9,  -1};
  InitPadDescriptors((const u16 *)first, NULL, (const u16 *)third, NULL, order);

  NuInitHardware(&g_unk00a958a0, &g_unk00a958d8, 4, g_unk009be59c, 0x18,
                 &g_unk0093555c, 7, 6, g_unk0093546c, 7, g_unk009be5a0, 0x19,
                 "game.dat", 8, &__ImageBase, 0x12, g_unk00a96070 ? 8 : 0, 0x21,
                 0x200, g_unk00a96070 ? 0x100 : 0xe0, 0x1a, 0x602, 0x15, 1, 5,
                 &g_unk009be594, g_unk00a28b4c ? 0x1c : 0xa, 0, 0x640, 0, 0,
                 0xb, 5, 0x1fff, 0xe, g_unk00a96384, 0xf, g_unk00a96384 + 1,
                 0x2e, g_unk008511c0, 0x2d, g_unk008511c0, 0x2f,
                 "Warner Bros Interactive Entertainment\\LEGOBatman", 0x30,
                 "Warner Bros. Interactive Entertainment", 0x31, "LEGO Batman",
                 0x35, g_unk009be48c, 0x33, 0, 0x48, 1, 0x49, 1, 0x4b, 1, 0x4d,
                 1, 0x5b, 8, 0x54, 1, 0x5c, 0x65, 0);

  if (NuRegionGet() != 2) {
    g_unk00a96070 = 1;
  }
  i32 m = g_unk0094c070;
  if (m == 3) {
    m = g_unk009d0efc;
  }
  *(u8 *)(g_unk009c59cc + 0x10) = (m != 0);
  NuTimeBarInit();
  g_unk00a96128 = NuCameraCreate();
  InitPanel(*(u8 *)(g_unk009c59cc + 0x10));
  g_unk00a95fe8 = NuTimeBarCreateSet(NULL);
  g_unk00a95fb4 = NuTimeBarCreateSet(NULL);
  g_unk00a95fb8 = NuTimeBarCreateSet(NULL);
  g_unk00a95fbc = NuTimeBarCreateSet(NULL);
  *(u8 *)(g_unk009c59cc + 8) = g_unk0094c080;
  *(u8 *)(g_unk009c59cc + 9) = g_unk0094c084;
  *(u8 *)(g_unk009c59cc + 0xa) = g_unk0094c088;
  *(u8 *)(g_unk009c59cc + 0xb) = (g_unk0094c08c != 0);
  SetSfxVolumeFromOptions0059f430((OPTIONSSAVE_s *)(g_unk009c59cc + 4));
  SetMusicVolumeFromOptions0059f3c0((OPTIONSSAVE_s *)(g_unk009c59cc + 4));
  saveloadInit(&g_unk00a958a0, g_unk00a958a8, 0x7e18, g_unk009cabdc,
               g_unk00940ef4, g_unk00940ef8, 4);
}

// FUNCTION: LEGOBATMAN 0x00408e60
i32 Text_ExpandButtonString(char *input, char *output) {
  if (NuStrICmp(input, "[TAG]") == 0 || NuStrICmp(input, "[TRIANGLE]") == 0 ||
      NuStrICmp(input, "[T]") == 0) {
    NuStrCpy(output, getbutton(0xc, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[ACTION]") == 0 || NuStrICmp(input, "[SQUARE]") == 0 ||
      NuStrICmp(input, "[S]") == 0) {
    NuStrCpy(output, getbutton(0xf, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[SPECIAL]") == 0 || NuStrICmp(input, "[CIRCLE]") == 0 ||
      NuStrICmp(input, "[O]") == 0) {
    NuStrCpy(output, getbutton(0xd, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[JUMP]") == 0 || NuStrICmp(input, "[CROSS]") == 0 ||
      NuStrICmp(input, "[X]") == 0) {
    NuStrCpy(output, getbutton(0xe, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[TOGGLELEFT]") == 0) {
    NuStrCpy(output, getbutton(0x10, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[TOGGLERIGHT]") == 0) {
    NuStrCpy(output, getbutton(0x12, TTab[0x330], TTab[0x331]));
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004090b0
void TextNoOp(void) {}

extern i32 Text_Language;
extern i32 g_unk0095f728;
extern i32 g_unk0095f72c;
extern i32 g_unk0095f730;
extern i32 g_unk0095f734;
extern i32 g_unk0095f750;
extern i32 g_unk0095f778;
extern i32 g_unk0095f77c;

// FUNCTION: LEGOBATMAN 0x004090c0
void FUN_004090c0(void) {
  g_unk0095f728 = 0x40;
  g_unk0095f72c = 0x80;
  g_unk0095f730 = 0x20;
  g_unk0095f734 = 0x10;
  g_unk0095f750 = 0x840;
  g_unk0095f77c = 0x120;
  g_unk0095f778 = 0x20;
  if (Text_Language != 0) {
    g_unk0095f778 = 0x40;
  }
}

extern f32 DAT_00a97cb0, DAT_00a97cb4, DAT_00a97cb8, DAT_00a97cd8, DAT_00a97cdc;
extern i32 DAT_00a97cbc;
void FUN_006f0220(f32 a, f32 b, i32 c, i32 d, i32 e, i32 f, f32 g, f32 h,
                  f32 i);

// FUNCTION: LEGOBATMAN 0x00409140
void FUN_00409140(void) {
  FUN_006f0220(DAT_00a97cb0, DAT_00a97cb4, DAT_00a97cbc, 0, 0, 1, DAT_00a97cb8,
               DAT_00a97cd8, DAT_00a97cdc);
}

// FUNCTION: LEGOBATMAN 0x004f9a60
void Text_DecodeButtons(char *in, char *out) {
  if (!NuStrICmp(in, "wibble"))
    NuStrCpy(out, "cross");
}

// GLOBAL: LEGOBATMAN 0x00a957f4
extern char **TTab_Original;
// GLOBAL: LEGOBATMAN 0x00a95810
extern i32 Text_MaxStrings_Overall;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x00a95814
extern u32 *Text_StringBits;
// GLOBAL: LEGOBATMAN 0x0095eb64
extern char *Text_ErrString;

typedef struct vufnt_s VUFNT;

// GLOBAL: LEGOBATMAN 0x00ad745c
extern i32 create_qfont3dz;
// GLOBAL: LEGOBATMAN 0x00a957f0
extern VUFNT *app_fnt;

VUFNT *LoadGameFont(char *path, char *name, variptr_u *buf, variptr_u *buf_end,
                    i32 render_plane);
VUFNT *LoadButtonFont(char *path, char *name, variptr_u *buf,
                      variptr_u *buf_end, i32 render_plane);

void TextRegisterButtonMapFn(void (*fn)(char *, char *));
extern i32 Text_Language;
char *Text_GetLanguagePath(i32 language);
void Text_LoadAndFixUpStrings(unsigned char *filename, unsigned char **buffer,
                              char **table, i32 count);
int NuRegionGet(void);
void MenuLoadTechnicalStrings(char *filepath, char *language, variptr_u *buf,
                              variptr_u buf_end);

// FUNCTION: LEGOBATMAN 0x004f9aa0
void Text_Nop() {}

// from saga legoapi/menus/core/text.cpp
// FUNCTION: LEGOBATMAN 0x004f9ab0
void Text_LoadStrings(variptr_u *buf, variptr_u *buf_end) {
  unsigned char *string_buffer;
  char language[32];
  char path[256];

  TextRegisterButtonMapFn(Text_DecodeButtons);
  NuStrCpy(language, Text_GetLanguagePath(Text_Language));
  NuStrCpy(path, "stuff\\text\\");
  NuStrCat(path, language);
  NuStrCat(path, ".txt");
  string_buffer = buf->u8_ptr;
  Text_LoadAndFixUpStrings((unsigned char *)path, &string_buffer, TTab, 1000);
  buf->u8_ptr = string_buffer;
  if (Text_Language == 3 && NuRegionGet() == 2) {
    string_buffer = buf->u8_ptr;
    Text_LoadAndFixUpStrings((unsigned char *)"stuff\\text\\american.txt",
                             &string_buffer, TTab, 1000);
    buf->u8_ptr = string_buffer;
    NuStrCpy(language, "american");
  }
  buf->addr = ((u32)string_buffer + 3) & ~3;
  MenuLoadTechnicalStrings("stuff\\text\\trc.csv", language, buf, *buf_end);
}

// FUNCTION: LEGOBATMAN 0x0059d770
void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end) {
  create_qfont3dz = 1;
  app_fnt = LoadGameFont(path, path, buf, buf_end, 1);
  LoadButtonFont("stuff\\text\\buttons_PC", 0, buf, buf_end, 0);
}

// FUNCTION: LEGOBATMAN 0x0059d7b0
VUFNT *Text_IsFontLoaded(void) { return app_fnt; }

// STUB: LEGOBATMAN 0x0059d7c0
// close: register allocation only; orig aligns into eax and copies to esi
// for the table pointer, this aligns straight into esi.
void Text_InitStringTable(i32 count, variptr_u *buf, variptr_u *) {
  u32 table_size = (count + 1) * sizeof(char *);
  char **tab = (char **)((buf->addr + 3) & ~3);
  buf->addr = ((u32)tab + table_size + 3) & ~3;
  TTab_Original = tab;
  memset(tab, 0, table_size);
  tab[0] = Text_ErrString;
  TTab = tab + 1;

  u32 *bits = buf->u32_ptr;
  i32 flags_size = (count + 31) / 32 * (i32)sizeof(u32);
  Text_MaxStrings_Overall = count;
  Text_StringBits = bits;
  memset(bits, 0, flags_size);
  buf->addr += flags_size;
}

// FUNCTION: LEGOBATMAN 0x0059d840
i32 Text_GetMaxOverallStrings(void) { return Text_MaxStrings_Overall; }

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00408700
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// STUB: LEGOBATMAN 0x0059dea0
void Text_ExpandButtons(char *src, char *dst) {
  char button[0x40];
  char name[0xf0];
  char *p;
  i32 n;
  i32 len;
  *dst = 0;
  while (*src) {
    if (*src == '[') {
      n = 1;
      p = src + 1;
      name[0] = '[';
      while (*p && *p != ']') {
        name[n] = *p;
        p++;
        n++;
      }
      if (src[n]) {
        name[n] = ']';
        name[n + 1] = 0;
        len = NuStrLen(name);
        if (len > 0 && Text_ExpandButtonString(name, button)) {
          char *b = button;
          while (*b) {
            *dst = *b;
            dst[1] = 0;
            dst++;
            b++;
          }
          NuStrCat(dst, button);
          src += len;
          continue;
        }
      }
      *dst = *src;
      dst[1] = 0;
      dst++;
      src = p;
    } else {
      *dst = *src;
      dst[1] = 0;
      dst++;
      src++;
    }
  }
  *dst = 0;
}

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059dfc0
i32 Text_StripComments(char *text, char *dest, i32 separators) {
  i32 count = 0;
  char *end = text + NuStrLen(text);

  while (text <= end) {
    char character = *text;
    if (character == ';' || character == '#' ||
        (character == '/' && *++text == '/')) {
      ++text;
      while ((character = *text) != '\r' && character != '\n' &&
             character != '\0') {
        ++text;
      }
    }
    character = *text++;
    if (separators != 0 && (character == '=' || character == ',')) {
      character = ' ';
    }
    *dest++ = character;
    ++count;
  }
  *dest = '\0';
  return count;
}

f32 NuQFntPrintJustifiedW(VUFNT *, u16 *, f32, f32, f32, f32, f32, f32, f32,
                          u32, struct numtx_s *);

extern f32 INTROTEXT_SCALE;

extern f32 INTROTEXT_Y;

void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch);

void Text3DStringEncode(char *source, u16 *destination);

void NuQFntSetSpaceWidth(VUFNT *, f32);

extern struct vufnt_s *QFont2D;

void SetQFont2D(void);

extern i32 INTROTEXT_ID;

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e050
void IntroText_SetTextID(i32 id) {
  if (id > 0 && TTab[id] != NULL) {
    INTROTEXT_ID = id;
  }
}

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e070
void IntroText_Draw(f32 alpha) {
  u16 encoded[128];
  u32 colour;
  if (INTROTEXT_ID == -1) {
    return;
  }
  SetQFont2D();
  NuQFntSetSpaceWidth(QFont2D, 8.0f);
  Text3DStringEncode(TTab[INTROTEXT_ID], encoded);
  NuQFntSetJustifiedTolerances(1.0f, 1.0f);
  colour = ((u32)((f64)alpha * 128.0) << 24) | 0x7f5f00;
  NuQFntPrintJustifiedW(QFont2D, encoded, -0.85f, INTROTEXT_Y, 1.0f,
                        INTROTEXT_SCALE, INTROTEXT_SCALE, 1.7f, 1.0f, colour,
                        NULL);
}

#include "../nu2api/numath/numtx.h"

// TCS layout, from saga-pc legoapi/menus/core/text.h
typedef struct textcrawl_s { // size 0x10
  i16 *heading_text;         // 0x0
  i16 *vehicle_bonus_text;   // 0x4
  i16 *character_bonus_text; // 0x8
  u8 paragraph_count;        // 0xc
  i8 area;                   // 0xd
  u8 unknown_0e[2];          // 0xe
} TEXTCRAWL;

extern f32 TextCrawlTime;

void NuMtxTranslate(numtx_s *m, nuvec_s *v);

static NUVEC TextCrawlOffset = {0.0f, -1.0f, 10.0f};

void NuMtxRotateZ(numtx_s *m, i32 a);

extern u16 TextCrawlRotateZ;

void NuMtxRotateY(numtx_s *m, i32 a);

extern u16 TextCrawlRotateY;

void NuMtxSetRotationX(numtx_s *m, i32 a);

extern u16 TextCrawlRotateX;

static NUMTX TextCrawlMatrix = {0};

extern i32 AREACOUNT;

static TEXTCRAWL *TextCrawlCurrent = 0;

extern struct vufnt_s *QFont3DZ;

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e180
void TextCrawl_Init(TEXTCRAWL *crawl, i32 id, i32 reset) {
  if (crawl == NULL || QFont3DZ == NULL) {
    return;
  }
  TextCrawlCurrent = crawl;
  crawl->area = (i8)(id >= 0 && id < AREACOUNT ? id : -1);
  NuMtxSetRotationX(&TextCrawlMatrix, TextCrawlRotateX);
  NuMtxRotateY(&TextCrawlMatrix, TextCrawlRotateY);
  NuMtxRotateZ(&TextCrawlMatrix, TextCrawlRotateZ);
  NuMtxTranslate(&TextCrawlMatrix, &TextCrawlOffset);
  if (reset != 0) {
    TextCrawlTime = 0.0f;
  }
}

struct TextResetView {
  char pad0[0x53ac];
  i32 enabled;
};
extern i32 g_unk00ad7434;
extern f32 g_unk0095ebcc, g_unk0095ebd0, g_unk0099efe4, g_unk0099efe8;
extern i32 g_unk0099f070, g_unk0099f074, g_unk0099f078;
void SetUnk00ad7448(i32 v);

struct TextFontView {
  char pad0[0x53ac];
  VUFNT *font;
};
extern f32 g_unk0095ebd4, g_unk0095ebd8;
void NuQFntSet(VUFNT *font);

// FUNCTION: LEGOBATMAN 0x0059ee70
i32 Text_SelectFont(TextFontView *t) {
  if (t->font) {
    NuQFntSet(t->font);
    SetUnk00ad7448((i32)t->font);
    NuQFntSetSpaceWidth(t->font, 24.0f);
    g_unk0095ebcc = g_unk0099efe4;
    g_unk0095ebd0 = g_unk0099efe8;
    g_unk0099f070 = 0xff;
    g_unk0099f074 = 0xff;
    g_unk0099f078 = 0xff;
    g_unk0099efe4 = g_unk0099efe4 * g_unk0095ebd4;
    g_unk0099efe8 = g_unk0099efe8 * g_unk0095ebd8;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059ef00
void TextResetState_0059ef00(TextResetView *view) {
  if (view->enabled != 0) {
    SetUnk00ad7448(g_unk00ad7434);
    SetQFont2D();
    g_unk0099efe4 = g_unk0095ebcc;
    g_unk0099f070 = -1;
    g_unk0099efe8 = g_unk0095ebd0;
    g_unk0099f074 = -1;
    g_unk0099f078 = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x005a0fa0
static f32 NuSinApprox(i32 angle);

struct TIMER_s {
  union {
    struct {
      f32 time_elapsed;
      f32 last_time_elapsed;
      f32 time_elapsed_mod_seconds;
    };
    NUVEC elapsed_components;
  };
  i32 update_count;
};
typedef struct TIMER_s TIMER;

f32 NuFmod(f32 a, f32 b);

void Text_InsertCommasIntoNumber(char *number, char *text, i32 length);

// GLOBAL: LEGOBATMAN 0x0095eb8c
extern i32 Text_Language;

struct TEXTENTRY {
  i16 *text_id;
  i16 value;
  i16 pad;
};

// FUNCTION: LEGOBATMAN 0x0059db20
void Text_InitTable(TEXTENTRY *entry, i32 first, i32 last) {
  i32 index = 0;
  if (entry == 0)
    return;

  u32 *bits = Text_StringBits;
  do {
    if (entry->text_id != 0 && entry->value != -1) {
      index = entry->value;
      if (index >= first && index <= last) {
        entry->value = index;
        *entry->text_id = index;
      }
      index++;
      entry++;
    }
    while (entry->text_id != 0 && entry->value == -1) {
      if (index >= first && index <= last) {
        entry->value = index;
        *entry->text_id = index;
        bits[index / 32] |= 1 << (index & 0x1f);
      } else {
        entry->value = 0;
        *entry->text_id = 0;
      }
      entry++;
      index++;
    }
  } while (entry->text_id != 0);
}

// FUNCTION: LEGOBATMAN 0x0059dbd0
void Text_InsertCommasIntoNumber(char *number, char *text, i32 length) {
  char separator = ',';
  if (Text_Language == 5 || (Text_Language != 2 && Text_Language != 3)) {
    separator = '.';
  }

  i32 count = length < 0 ? NuStrLen(number) : length;

  i32 output = 0;
  for (i32 digit = 0; digit < count; ++digit) {
    text[output++] = number[digit];
    const i32 remaining = count - digit - 1;
    if (remaining != 0 && remaining % 3 == 0) {
      text[output++] = separator;
    }
  }
  text[output] = '\0';
}

// from saga legoapi/menus/core/text.cpp
// FUNCTION: LEGOBATMAN 0x0059dc80
void Text_MakeScore(u32 score, char *text) {
  char digits[64];
  char *end = &digits[63];
  char *first = end - 1;
  *end = '\0';
  *first = static_cast<char>('0' + score % 10);
  score /= 10;
  while (score != 0) {
    *--first = static_cast<char>('0' + score % 10);
    score /= 10;
  }

  Text_InsertCommasIntoNumber(first, text, static_cast<i32>(end - first));
}

f32 NuFmod(f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x0059dd10
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text) {
  if (time < 0.0f)
    time = 0.0f;

  i32 hours;
  i32 minutes;
  if (show_hours != 0) {
    hours = static_cast<i32>(time / 3600.0f);
    minutes = static_cast<i32>(NuFmod(time / 60.0f, 60.0f));
  } else {
    hours = 0;
    minutes = static_cast<i32>(time / 60.0f);
  }

  i32 seconds;
  if (show_hours != 0 || show_minutes != 0) {
    seconds = static_cast<i32>(NuFmod(time, 60.0f));
  } else {
    seconds = static_cast<i32>(time);
  }
  const i32 centiseconds = static_cast<i32>(NuFmod(time, 1.0f) * 100.0f);

  if (text == 0) {
    return;
  }

  if (show_hours != 0) {
    if (show_centiseconds != 0) {
      sprintf(text, "%i:%.2i:%.2i.%.2i", hours, minutes, seconds, centiseconds);
    } else {
      sprintf(text, "%i:%.2i:%.2i", hours, minutes, seconds);
    }
  } else if (show_minutes != 0) {
    if (show_centiseconds != 0) {
      sprintf(text, "%i:%.2i.%.2i", minutes, seconds, centiseconds);
    } else {
      sprintf(text, "%i:%.2i", minutes, seconds);
    }
  } else if (show_centiseconds != 0) {
    sprintf(text, "%i.%.2i", seconds, centiseconds);
  } else {
    sprintf(text, "%i", seconds);
  }
}

// from saga legoapi/core/input/timer.cpp
// FUNCTION: LEGOBATMAN 0x005a1060
void ResetTimer(TIMER *timer, f32 reset_time) {
  timer->last_time_elapsed = reset_time;
  timer->time_elapsed = reset_time;
  timer->time_elapsed_mod_seconds = NuFmod(reset_time, 1.0f);
  timer->update_count = 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_text_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[0] = NuSinApprox(i);
}

extern f32 FRAMETIME;

// from saga-pc legoapi/timing.cpp
// FUNCTION: LEGOBATMAN 0x005a1090
void UpdateTimer(TIMER *timer) {
  timer->last_time_elapsed = timer->time_elapsed;
  timer->time_elapsed += FRAMETIME;
  timer->time_elapsed_mod_seconds += FRAMETIME;

  while (timer->time_elapsed_mod_seconds >= 1.0f) {
    timer->time_elapsed_mod_seconds -= 1.0f;
  }

  if (timer->update_count >= 0xffffffffu) {
    return;
  }

  timer->update_count++;
}

// TCS layout, from saga-pc legoapi/core/input/timing.h
typedef struct main_frame_counters_s { // size 0x5
  i8 warmup_frame;                     // 0x0
  i8 every_frame;                      // 0x1
  i8 alternate_frame;                  // 0x2
  i8 third_frame;                      // 0x3
  i8 fourth_frame;                     // 0x4
} MAINFRAMECOUNTERS;

extern MAINFRAMECOUNTERS MainFrameCounters;

// from saga-pc legoapi/timing.cpp
// FUNCTION: LEGOBATMAN 0x005a15b0
void ResetFrameCounters(void) {
  MainFrameCounters.warmup_frame = 0;
  MainFrameCounters.every_frame = -1;
  MainFrameCounters.alternate_frame = -1;
  MainFrameCounters.third_frame = -1;
  MainFrameCounters.fourth_frame = -1;
}

extern i32 do_multiframe_update;

// from saga-pc legoapi/timing.cpp
// FUNCTION: LEGOBATMAN 0x005a15d0
void UpdateFrameCounters(void) {
  if (do_multiframe_update != 0) {
    if (MainFrameCounters.warmup_frame > 0) {
      MainFrameCounters.every_frame = 1;
      MainFrameCounters.alternate_frame =
          (MainFrameCounters.alternate_frame + 1) & 1;
      if (++MainFrameCounters.third_frame == 3) {
        MainFrameCounters.third_frame = 0;
      }
      MainFrameCounters.fourth_frame = (MainFrameCounters.fourth_frame + 1) & 3;
    } else {
      ++MainFrameCounters.warmup_frame;
    }
    return;
  }

  ResetFrameCounters();
}
