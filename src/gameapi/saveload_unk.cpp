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

static void MenuDrawNotEnoughSpaceMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx(apitxt_NOTENOUGHSPACE, 0.0f, 0.3f, 1.0f, scale, scale, scale,
                  0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0,
                  MenuA);
}

void SmartTextEx2(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32,
                  i32, void *, i32, u32);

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
