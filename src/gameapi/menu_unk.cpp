// gameapi/menu_unk.cpp: menu system setup (saga legoapi/menus/screens/
// gamemenuall.cpp); after AIBugPit.cpp, before apisave.c. File name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006bec30
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006becd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006becf0
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x006bed60
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x006bed70
static void NuPrimPopCoordSystemInline(void);

typedef struct MENUFNINFO_s {
  u32 data[7];
} MENUFNINFO;

typedef struct numtl_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 13;
} NUMTL;

// GLOBAL: LEGOBATMAN 0x0099e4e0
extern MENUFNINFO MenuInfo[0x64]; // first 0x1f reserved
// GLOBAL: LEGOBATMAN 0x0099e38c
extern i32 MenusUsed;
// GLOBAL: LEGOBATMAN 0x0099e388
extern i32 MenuLanguages;
// GLOBAL: LEGOBATMAN 0x00ad7352
extern u8 g_unk00ad7352;
// GLOBAL: LEGOBATMAN 0x00ad69cc
extern i32 g_unk00ad69cc;
// GLOBAL: LEGOBATMAN 0x00ad6988
extern char MenuHeader[];
// GLOBAL: LEGOBATMAN 0x0099e3d4
extern u8 MENUHEADERR;
// GLOBAL: LEGOBATMAN 0x0099e3d5
extern u8 MENUHEADERG;
// GLOBAL: LEGOBATMAN 0x00ad6978
extern i32 header_r;
// GLOBAL: LEGOBATMAN 0x00ad6984
extern i32 header_g;
// GLOBAL: LEGOBATMAN 0x0099e3a8
extern void (*drawslotinfofn)(f32, f32, i32, i32);
// GLOBAL: LEGOBATMAN 0x00ad7308
extern i32 MenuFadeEnabled;
// GLOBAL: LEGOBATMAN 0x00ad731c
extern i32 MenuDrawDropShadows;
// GLOBAL: LEGOBATMAN 0x00ad7330
extern NUMTL *MenuFadeMtl;

NUMTL *NuMtlCreate(i32 count);
void NuMtlUpdate(NUMTL *mtl);
void FUN_0051fd10(i32 unk);

extern i32 g_shadowMethod;
extern i32 g_menuShadowsLocked;

// GLOBAL: LEGOBATMAN 0x009d0f08
extern i32 g_menuMultisampleMode;
// GLOBAL: LEGOBATMAN 0x009d0f0c
extern u8 g_menuMultisampleAvailable;
// GLOBAL: LEGOBATMAN 0x009d0f10
extern i32 g_menuMultisampleLevels[5];

// FUNCTION: LEGOBATMAN 0x006bf160
i32 MenuCanChangeMultisample(void) {
  i32 i;
  for (i = 0; i != 5; i++) {
    if (i != 0 && g_menuMultisampleAvailable != 0 &&
        g_menuMultisampleLevels[i] != -1) {
      if (g_menuMultisampleMode == 6) {
        break;
      }
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006bf1a0
i32 MenuCanChangeShadows(void) {
  return g_menuShadowsLocked == 0 || g_shadowMethod == 1;
}

// FUNCTION: LEGOBATMAN 0x006bf2a0
void MenuInitialiseEx(MENUFNINFO *menu_info, i32 menu_id_count,
                      i32 language_count,
                      void (*draw_save_slots_info_fn)(f32, f32, i32, i32),
                      i32 is_fade_enabled, i32 is_shadow_enabled) {
  char menus_used_str[64];

  if (menu_id_count + 0x1f > 0x64)
    menu_id_count = 0x45;
  for (i32 i = 0; i < menu_id_count; i++)
    MenuInfo[0x1f + i] = menu_info[i];

  MenusUsed = menu_id_count + 0x1f;
  sprintf(menus_used_str, "Menus used: %d", MenusUsed);

  MenuLanguages = language_count;
  g_unk00ad69cc = g_unk00ad7352;
  MenuHeader[0] = '\0';
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;

  if (draw_save_slots_info_fn != 0)
    drawslotinfofn = draw_save_slots_info_fn;

  MenuFadeEnabled = is_fade_enabled;
  MenuDrawDropShadows = is_shadow_enabled;

  MenuFadeMtl = NuMtlCreate(1);
  MenuFadeMtl->z_mode = 3;
  MenuFadeMtl->alpha_mode = 1;
  MenuFadeMtl->attrib16 = 2;
  MenuFadeMtl->attrib8 = 1;
  MenuFadeMtl->attrib10 = 1;
  MenuFadeMtl->attrib18 = 1;
  MenuFadeMtl->filter_mode = 1;
  NuMtlUpdate(MenuFadeMtl);
  FUN_0051fd10(-1);
}

struct GAMEMENU_s {
  u8 pad0[0x14];
  i16 menu; // 0x14
  u8 pad16[0xe0 - 0x16];
};

// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOBATMAN 0x0099e380
extern i32 MenuSFX;
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 GameMenuLevel;

// from saga-pc gameapi/gamemenuall.cpp
struct menu_s;

// GLOBAL: LEGOBATMAN 0x0099e3ac
extern void (*drawslotsfn)(struct menu_s *, f32);

// FUNCTION: LEGOBATMAN 0x006bf410
void MenuInitialise(MENUFNINFO *menu_info, i32 menu_id_count,
                    i32 language_count,
                    void (*draw_save_slots_fn)(struct menu_s *, f32),
                    i32 is_fade_enabled, i32 is_shadow_enabled) {
  MenuInitialiseEx(menu_info, menu_id_count, language_count, NULL,
                   is_fade_enabled, is_shadow_enabled);
  if (draw_save_slots_fn != NULL) {
    drawslotsfn = draw_save_slots_fn;
  }
}

// from saga legoapi/menus/screens/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006bf550
void MenuReset(void) {
  memset(GameMenu, 0, sizeof(GameMenu));
  GameMenu[0].menu = -1;
  MenuSFX = -1;
  GameMenuLevel = 0;
  FUN_0051fd10(-1);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_menu_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006becf0(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006bed60(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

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

extern "C" i32 saveload_slotused[];

extern i32 Menu_Overwriteflag;

extern i32 memcard_slot;

extern i32 SAVESLOTS;

extern i32 Menu_InHeaderSave;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c01d0
extern "C" i32 GameMenuIsOpen(void) {
  return GameMenu[GameMenuLevel].menu != -1;
}

extern i32 memcard_loadcorrupt;

extern i32 memcard_loadfailed;

extern i32 memcard_loadstarted;

extern i32 memcard_loadneeded;

extern i32 MenuLoadStarted;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c01f0
extern "C" void MenuRequestLoad(void) {
  MenuLoadStarted = 1;
  memcard_loadneeded = 1;
  memcard_loadstarted = 0;
  memcard_loadfailed = 0;
  memcard_loadcorrupt = 0;
}

extern i32 memcard_savefailed;

extern i32 memcard_savestarted;

extern i32 memcard_saveneeded;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0220
extern "C" void MenuRequestSave(void) {
  memcard_saveneeded = 1;
  memcard_savestarted = 0;
  memcard_savefailed = 0;
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0410
void MenuEnterSaveConfirm(MENU *menu) {
  i32 slot = Menu_InHeaderSave != 0 ? SAVESLOTS : memcard_slot;
  Menu_Overwriteflag = saveload_slotused[slot] != 0;
}

extern i32 memcard_autosavedisabled;

extern i32 memcard_autosaveenabled;

extern i32 MenuASCancelFinished;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0460
void MenuEnterAutoSaveCancel(MENU *menu) {
  if (MenuASCancelFinished == 0) {
    memcard_autosaveenabled = 0;
    memcard_autosavedisabled = 0;
    menu->last_row = 0;
  }
}

void BackupMenu(void);

extern i32 saveload_status;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0710
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu) {
  if (menu->menu_time > 2.0f && saveload_status == 1) {
    BackupMenu();
  }
}

extern i32 memcard_formatfailed;

extern i32 memcard_cardchanged;

extern f32 memcard_formatresult_delay;

extern i32 memcard_formatting;

extern f32 memcard_formatmessage_delay;

extern i32 memcard_formatme;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c08f0
void MenuUpdateFormatting(MENU *menu) {
  if (memcard_formatme != 0) {
    memcard_formatmessage_delay = 1.5f;
  }
  if (memcard_formatme != 0 || memcard_formatting != 0 ||
      memcard_formatmessage_delay > 0.0f) {
    memcard_formatresult_delay = 1.5f;
    if (memcard_formatme != 0 && memcard_cardchanged != 0) {
      memcard_formatme = 0;
      memcard_formatfailed = 1;
    }
  }
  if (memcard_formatresult_delay <= 0.0f) {
    BackupMenu();
  }
}

extern i32 memcard_deletefailed;

extern f32 memcard_deleteresult_delay;

extern f32 memcard_deletemessage_delay;

extern i32 memcard_deleteneeded;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c09e0
void MenuUpdateDeleting(MENU *menu) {
  if (memcard_deleteneeded != 0 || memcard_deletemessage_delay > 0.0f) {
    memcard_deleteresult_delay = 1.5f;
    if (memcard_deleteneeded != 0 && memcard_cardchanged != 0) {
      memcard_deleteneeded = 0;
      memcard_deletefailed = 1;
    }
  }
  if (memcard_deleteresult_delay <= 0.0f) {
    BackupMenu();
  }
}
