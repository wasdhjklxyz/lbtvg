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
  u32 data[5];
  i16 memory_x;
  i16 memory_y;
  u32 data2;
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
extern u8 g_unk00ad7350;
extern u8 g_unk00ad7351;
extern u8 g_unk00ad7353;
extern u8 g_unk00ad7354;
extern u8 g_unk00ad7355;
extern u8 g_unk00ad7356;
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

struct MenuFlagsView {
  char pad0[0x471];
  char a;
  char b;
  int Check();
};

// FUNCTION: LEGOBATMAN 0x006bedb0
int MenuFlagsView::Check() { return b && a; }

struct MenuFlagsView2 {
  char pad0[0x477];
  char a;
  char b;
  int Check();
};

// FUNCTION: LEGOBATMAN 0x006bedd0
int MenuFlagsView2::Check() { return b && a; }

extern i32 g_unk0094c070, g_unk0094c074, g_unk0094c0a8;
extern u8 g_unk0094c0a4, g_unk0094c097, g_unk0094c096, g_unk0094c09a,
    g_unk0094c099, g_unk0094c0b2, g_unk0094c0b1, g_unk0094c0bc, g_unk0094c0b6,
    g_unk0094c0b5, g_unk0094c0b8, g_unk0094c0b7;

struct Unk6befa0 {
  i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
  void Fill();
  void Apply();
  bool Differs();
};

struct Unk005329c0View {
  i32 FUN_005329c0();
};
extern char g_unk0094bc40[];

// STUB: LEGOBATMAN 0x006beea0
bool Unk6befa0::Differs() {
  if (f0 != g_unk0094c070)
    return true;
  return (f4 == 1) != g_unk0094c0a4 || f8 != g_unk0094c0a8 ||
         (fc == 1) != (u8)(g_unk0094c097 && g_unk0094c096) ||
         (f10 == 1) != (u8)(g_unk0094c09a && g_unk0094c099) ||
         (f14 == 1) != (u8)((MenuFlagsView *)g_unk0094bc40)->Check() ||
         (f18 == 1) != g_unk0094c0bc || f1c != g_unk0094c074 ||
         (f20 == 1) != (u8)((Unk005329c0View *)g_unk0094bc40)->FUN_005329c0() ||
         (f24 == 1) != (u8)((MenuFlagsView2 *)g_unk0094bc40)->Check();
}

// FUNCTION: LEGOBATMAN 0x006befa0
void Unk6befa0::Fill() {
  f0 = g_unk0094c070;
  f4 = g_unk0094c0a4 != 0;
  f8 = g_unk0094c0a8;
  i32 v = g_unk0094c097 && g_unk0094c096;
  fc = (u8)v != 0;
  v = g_unk0094c09a && g_unk0094c099;
  f10 = (u8)v != 0;
  v = g_unk0094c0b2 && g_unk0094c0b1;
  f14 = (u8)v != 0;
  f18 = g_unk0094c0bc != 0;
  f1c = g_unk0094c074;
  v = g_unk0094c0b6 && g_unk0094c0b5;
  f20 = (u8)v;
  v = g_unk0094c0b8 && g_unk0094c0b7;
  f24 = (u8)v;
}

struct Unk6bf090Settings {
  void SetV(i32 v);
  void FUN_00524330();
};
extern i32 g_unk009d0efc, g_unk00adf658;

// FUNCTION: LEGOBATMAN 0x006bf090
void Unk6befa0::Apply() {
  Unk6befa0 *s = this;
  ((Unk6bf090Settings *)g_unk0094bc40)->SetV(s->f0);
  ((Unk6bf090Settings *)g_unk0094bc40)->FUN_00524330();
  i32 t = g_unk0094c070;
  if (t == 3)
    t = g_unk009d0efc;
  g_unk00adf658 = t;
  g_unk0094c0a4 = s->f4 == 1;
  g_unk0094c0a8 = s->f8;
  g_unk0094c097 = s->fc == 1;
  g_unk0094c09a = s->f10 == 1;
  g_unk0094c0b2 = s->f14 == 1;
  g_unk0094c0bc = s->f18 == 1;
  g_unk0094c074 = s->f1c;
  g_unk0094c0b6 = s->f20 == 1;
  g_unk0094c0b8 = s->f24 == 1;
  ((Unk6bf090Settings *)g_unk0094bc40)->FUN_00524330();
}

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

u8 MENUNORMALR = 255;

u8 MENUNORMALG = 127;

u8 MENUNORMALB = 0;

u8 MENUENTRYR = 0;

u8 MENUENTRYG = 127;

u8 MENUENTRYB = 255;

static u8 MENUHEADERB = 0xff;

u8 MENUWARNR = 255;

u8 MENUWARNG = 0;

u8 MENUWARNB = 0;

u8 MENUFLASH0R = 0;

u8 MENUFLASH0G = 255;

u8 MENUFLASH0B = 255;

u8 MENUFLASH1R = 127;

u8 MENUFLASH1G = 0;

u8 MENUFLASH1B = 255;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006bf450
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r,
                    u8 entry_g, u8 entry_b, u8 header_r, u8 header_g,
                    u8 header_b, u8 warn_r, u8 warn_g, u8 warn_b, u8 flash0_r,
                    u8 flash0_g, u8 flash0_b, u8 flash1_r, u8 flash1_g,
                    u8 flash1_b) {
  MENUNORMALR = normal_r;
  MENUNORMALG = normal_g;
  g_unk00ad7350 = normal_b;
  g_unk00ad7351 = entry_r;
  MENUENTRYR = entry_g;
  MENUENTRYG = entry_b;
  g_unk00ad7352 = header_r;
  MENUHEADERR = header_g;
  MENUHEADERG = header_b;
  MENUHEADERB = warn_r;
  g_unk00ad7353 = warn_g;
  g_unk00ad7354 = warn_b;
  g_unk00ad7355 = flash0_r;
  MENUWARNR = flash0_g;
  MENUWARNG = flash0_b;
  MENUWARNB = flash1_r;
  g_unk00ad7356 = flash1_g;
  MENUFLASH0R = flash1_b;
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

extern int g_Unk0099e390;
extern int g_Unk0099e394;
extern int g_Unk0099e398;
extern int g_Unk0099e39c;

// FUNCTION: LEGOBATMAN 0x006bf590
void SetUnk006bf590(int a, int b, int c, int d) {
  g_Unk0099e390 = a;
  g_Unk0099e394 = b;
  g_Unk0099e398 = c;
  g_Unk0099e39c = d;
}

// FUNCTION: LEGOBATMAN 0x006bf5c0
// does not compile yet: C2039: 'memory_x' : is not a member of 'MENUFNINFO_s'

// from saga-pc gameapi/gamemenuall.cpp
void MenuRememberCursor(MENU *menu) {
  if (menu->menu == -1) {
    return;
  }
  if (MenuInfo[menu->menu].memory_x != -1) {
    MenuInfo[menu->menu].memory_x = menu->selected_column;
  }
  if (MenuInfo[menu->menu].memory_y != -1) {
    MenuInfo[menu->menu].memory_y = menu->selected_row;
  }
}

extern i32 g_menuback_sfx;
extern f32 MenuAlpha;
extern i32 MenuA;
extern i32 MenuValidated;
typedef void (*MENUEXITFN)(MENU *);
// FUNCTION: LEGOBATMAN 0x006bf8a0
void BackupMenu(void) {
  i32 level = GameMenuLevel;
  if (level != 0) {
    MENU *menu = (MENU *)&GameMenu[level];
    MENU *view = menu;
    MENU *parent;
    if (((MENUEXITFN)MenuInfo[menu->menu].data[4]) != NULL) {
      ((MENUEXITFN)MenuInfo[menu->menu].data[4])(menu);
      level = GameMenuLevel;
    }
    MenuRememberCursor(menu);
    view->menu = -1;
    view->state_b4 = 0;
    view->state_b8 = 1;
    view->state_bc = 0;
    --level;
    parent = (MENU *)&GameMenu[level];
    parent->state_b8 = 1;
    parent->menu_time = 0.0f;
    parent->state_b4 = 1;
    GameMenuLevel = level;
    parent->state_b0 = 0;
    parent->state_c0 = 0;
    if (parent->menu != -1 &&
        ((MENUEXITFN)MenuInfo[parent->menu].data[1]) != NULL) {
      ((MENUEXITFN)MenuInfo[parent->menu].data[1])(parent);
      level = GameMenuLevel;
    }
    if (MenuSFX == -1) {
      MenuSFX = g_menuback_sfx;
    }
    MenuAlpha = 0.0f;
    MenuA = 0;
    MenuValidated = 0;
    if (level == 0) {
      FUN_0051fd10(-1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006bf9b0
void BackupMenuNoFn(void) {
  i32 level = GameMenuLevel;
  if (level != 0) {
    MENU *menu = (MENU *)&GameMenu[level];
    MENU *view = menu;
    MENU *parent;
    if (((MENUEXITFN)MenuInfo[menu->menu].data[4]) != NULL) {
      ((MENUEXITFN)MenuInfo[menu->menu].data[4])(menu);
      level = GameMenuLevel;
    }
    MenuRememberCursor(menu);
    view->state_b4 = 0;
    view->state_b8 = 1;
    view->state_bc = 0;
    --level;
    parent = (MENU *)&GameMenu[level];
    view->menu = -1;
    parent->menu_time = 0.0f;
    GameMenuLevel = level;
    parent->state_b8 = 1;
    parent->state_b4 = 1;
    parent->state_b0 = 0;
    parent->state_c0 = 0;
    if (MenuSFX == -1) {
      MenuSFX = g_menuback_sfx;
    }
    if (level == 0) {
      FUN_0051fd10(-1);
    }
    MenuA = 0;
    MenuAlpha = 0.0f;
    MenuValidated = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006bfa90
void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count,
                f32 interval, f32 elapsed) {
  if (*held != 0) {
    if (*repeat_time > 0.0f) {
      *repeat_time -= elapsed;
      if (*repeat_time <= 0.0f) {
        *repeat = 1;
        *repeat_time = interval;
        ++*repeat_count;
      }
    }
  } else {
    *repeat_time = 0.5f;
    *repeat_count = 0;
  }
}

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

extern i32 g_unk0099e384;
extern i32 memcard_autosaveinprogress;
extern i32 memcard_autosaveneeded;
extern f32 g_unk00ad73e8;
extern f32 g_unk00ad739c;
extern i32 g_unk00ad72e8;
struct MenuIdxA {
  i16 menu;
  char pad[0xde];
};
struct MenuIdB {
  i32 id;
  char pad[0x18];
};
extern MenuIdxA g_unk00ad69e4[];
extern MenuIdB g_unk0099e4e0[];

// FUNCTION: LEGOBATMAN 0x006c0fd0
i32 MenuAutosaveBusyCheck(void) {
  i32 i = g_unk0099e384;
  if (i == -1)
    return 0;
  if (memcard_autosaveinprogress == 0 && memcard_autosaveneeded == 0) {
    if (!(g_unk00ad73e8 > 0.0f) && !(g_unk00ad739c > 0.0f)) {
      if (g_unk00ad72e8 == 0)
        return 0;
      i32 id = g_unk0099e4e0[g_unk00ad69e4[i].menu].id;
      if (id < 1000)
        return 0;
      if (id >= 1031)
        return 0;
    }
  }
  return 1;
}

extern void NuStringTableSetBank(unsigned int value);
extern void NuStringTableSetFormat(int value);
extern int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                                char *label, char *language);
extern unsigned short *NuStringTableGetByName(char *name);
extern unsigned short *g_txt_GAMENAME;
extern unsigned short *g_txt_GAMETITLE;
extern unsigned short *g_txt_GAMESUBTITLE;
extern unsigned short *g_txt_GEN_YES;
extern unsigned short *g_txt_GEN_NO;
extern unsigned short *g_txt_GEN_OK;
extern unsigned short *g_txt_GEN_CANCEL;
extern unsigned short *g_txt_GEN_RETRY;
extern unsigned short *g_txt_GEN_SLOT;
extern unsigned short *g_txt_GEN_PRESENT;
extern unsigned short *g_txt_GEN_EMPTY;
extern unsigned short *g_txt_GEN_NOSPACE;
extern unsigned short *g_txt_GEN_CONTINUE;
extern unsigned short *g_txt_GEN_SAVEGAME;
extern unsigned short *g_txt_GEN_LOADGAME;
extern unsigned short *g_txt_GEN_DELETEGAME;
extern unsigned short *g_txt_GEN_GAMESAVED;
extern unsigned short *g_txt_GEN_GAMEOVERWRITTEN;
extern unsigned short *g_txt_GEN_GAMELOADED;
extern unsigned short *g_txt_GEN_DELETING;
extern unsigned short *g_txt_GEN_FORMATTING;
extern unsigned short *g_txt_GEN_CORRUPTLOAD;
extern unsigned short *g_txt_GEN_CONFIRMLOAD;
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;
extern unsigned short *g_txt_GEN_DOYOUWANTTOSTART;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORT;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTFORMAT;
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTSAVING;
extern unsigned short *g_txt_GEN_GAMEOVERWRITING;
extern unsigned short *g_txt_GEN_NEWSAVE;
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTLOADING;
extern unsigned short *g_txt_GEN_COMPLETED;
extern unsigned short *g_txt_GEN_SELECT;
extern unsigned short *g_txt_GEN_BACK;
extern unsigned short *g_txt_GEN_VIBRATION;
extern unsigned short *g_txt_GEN_CONFIRMDELETE;
extern unsigned short *g_txt_GEN_PROGRESS;
extern unsigned short *g_txt_GEN_TIMEPLAYED;
extern unsigned short *g_txt_GEN_PCPRESSSTART;
extern unsigned short *g_txt_GEN_PCPRESSSTARTFE;
extern unsigned short *g_txt_GEN_PCPRESSSTARTP1;
extern unsigned short *g_txt_GEN_PCPRESSSTARTP2;
extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
extern unsigned short *g_txt_GEN_CONFIRMDISABLESAVE;
extern unsigned short *g_txt_PC_GAMESAVING;
extern unsigned short *g_txt_PC_GAMELOADING;
extern unsigned short *g_txt_PC_FAILEDTOLOAD;
extern unsigned short *g_txt_PC_FAILEDTOSAVE;
extern unsigned short *g_txt_PC_FAILEDTOOVERWRITE;
extern unsigned short *g_txt_PC_NODATAAVAILABLE;
extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;
extern unsigned short *g_txt_PC_FORMATTINGCOMPLETE;
extern unsigned short *g_txt_PC_DELETECOMPLETE;
extern unsigned short *g_txt_PC_NOTENOUGHSPACE;
extern unsigned short *g_txt_PC_CONTROLLERREMOVED;

// FUNCTION: LEGOBATMAN 0x006c1200
void MenuLoadTechnicalStrings(char *filepath, char *language, VARIPTR *buffer,
                              VARIPTR buffer_end) {
  NuStringTableSetBank(2);
  NuStringTableSetFormat(0);
  NuStringTableLoadCSV(filepath, buffer, buffer_end, "LABEL", language);
  g_txt_GAMENAME = NuStringTableGetByName("GAMENAME");
  g_txt_GAMETITLE = NuStringTableGetByName("GAMETITLE");
  g_txt_GAMESUBTITLE = NuStringTableGetByName("GAMESUBTITLE");
  g_txt_GEN_YES = NuStringTableGetByName("GEN_YES");
  g_txt_GEN_NO = NuStringTableGetByName("GEN_NO");
  g_txt_GEN_OK = NuStringTableGetByName("GEN_OK");
  g_txt_GEN_CANCEL = NuStringTableGetByName("GEN_CANCEL");
  g_txt_GEN_RETRY = NuStringTableGetByName("GEN_RETRY");
  g_txt_GEN_SLOT = NuStringTableGetByName("GEN_SLOT");
  g_txt_GEN_PRESENT = NuStringTableGetByName("GEN_PRESENT");
  g_txt_GEN_EMPTY = NuStringTableGetByName("GEN_EMPTY");
  g_txt_GEN_NOSPACE = NuStringTableGetByName("GEN_NOSPACE");
  g_txt_GEN_CONTINUE = NuStringTableGetByName("GEN_CONTINUE");
  g_txt_GEN_SAVEGAME = NuStringTableGetByName("GEN_SAVEGAME");
  g_txt_GEN_LOADGAME = NuStringTableGetByName("GEN_LOADGAME");
  g_txt_GEN_DELETEGAME = NuStringTableGetByName("GEN_DELETEGAME");
  g_txt_GEN_GAMESAVED = NuStringTableGetByName("GEN_GAMESAVED");
  g_txt_GEN_GAMEOVERWRITTEN = NuStringTableGetByName("GEN_GAMEOVERWRITTEN");
  g_txt_GEN_GAMELOADED = NuStringTableGetByName("GEN_GAMELOADED");
  g_txt_GEN_DELETING = NuStringTableGetByName("GEN_DELETING");
  g_txt_GEN_FORMATTING = NuStringTableGetByName("GEN_FORMATTING");
  g_txt_GEN_CORRUPTLOAD = NuStringTableGetByName("GEN_CORRUPTLOAD");
  g_txt_GEN_CONFIRMLOAD = NuStringTableGetByName("GEN_CONFIRMLOAD");
  g_txt_GEN_CONFIRMSAVE = NuStringTableGetByName("GEN_CONFIRMSAVE");
  g_txt_GEN_CONFIRMOVERWRITE = NuStringTableGetByName("GEN_CONFIRMOVERWRITE");
  g_txt_GEN_DOYOUWANTTOSTART = NuStringTableGetByName("GEN_DOYOUWANTTOSTART");
  g_txt_GEN_DOYOUWANTTOABORT = NuStringTableGetByName("GEN_DOYOUWANTTOABORT");
  g_txt_GEN_DOYOUWANTTOABORTLOAD =
      NuStringTableGetByName("GEN_DOYOUWANTTOABORTLOAD");
  g_txt_GEN_DOYOUWANTTOABORTFORMAT =
      NuStringTableGetByName("GEN_DOYOUWANTTOABORTFORMAT");
  g_txt_GEN_CONTINUEWITHOUTSAVING =
      NuStringTableGetByName("GEN_CONTINUEWITHOUTSAVING");
  g_txt_GEN_GAMEOVERWRITING = NuStringTableGetByName("GEN_GAMEOVERWRITING");
  g_txt_GEN_NEWSAVE = NuStringTableGetByName("GEN_NEWSAVE");
  g_txt_GEN_CONTINUEWITHOUTLOADING =
      NuStringTableGetByName("GEN_CONTINUEWITHOUTLOADING");
  g_txt_GEN_COMPLETED = NuStringTableGetByName("GEN_COMPLETED");
  g_txt_GEN_SELECT = NuStringTableGetByName("GEN_SELECT");
  g_txt_GEN_BACK = NuStringTableGetByName("GEN_BACK");
  g_txt_GEN_VIBRATION = NuStringTableGetByName("GEN_VIBRATION");
  g_txt_GEN_CONFIRMDELETE = NuStringTableGetByName("GEN_CONFIRMDELETE");
  g_txt_GEN_PROGRESS = NuStringTableGetByName("GEN_PROGRESS");
  g_txt_GEN_TIMEPLAYED = NuStringTableGetByName("GEN_TIMEPLAYED");
  g_txt_GEN_PCPRESSSTART = NuStringTableGetByName("GEN_PCPRESSSTART");
  g_txt_GEN_PCPRESSSTARTFE = NuStringTableGetByName("GEN_PCPRESSSTARTFE");
  g_txt_GEN_PCPRESSSTARTP1 = NuStringTableGetByName("GEN_PCPRESSSTARTP1");
  g_txt_GEN_PCPRESSSTARTP2 = NuStringTableGetByName("GEN_PCPRESSSTARTP2");
  g_txt_GEN_OVERWRITEWARNING = NuStringTableGetByName("GEN_OVERWRITEWARNING");
  g_txt_GEN_CONFIRMDISABLESAVE =
      NuStringTableGetByName("GEN_CONFIRMDISABLESAVE");
  g_txt_PC_GAMESAVING = NuStringTableGetByName("PC_GAMESAVING");
  g_txt_PC_GAMELOADING = NuStringTableGetByName("PC_GAMELOADING");
  g_txt_PC_FAILEDTOLOAD = NuStringTableGetByName("PC_FAILEDTOLOAD");
  g_txt_PC_FAILEDTOSAVE = NuStringTableGetByName("PC_FAILEDTOSAVE");
  g_txt_PC_FAILEDTOOVERWRITE = NuStringTableGetByName("PC_FAILEDTOOVERWRITE");
  g_txt_PC_NODATAAVAILABLE = NuStringTableGetByName("PC_NODATAAVAILABLE");
  g_txt_PC_AUTOSAVE_ENABLED = NuStringTableGetByName("PC_AUTOSAVE_ENABLED");
  g_txt_PC_FORMATTINGCOMPLETE = NuStringTableGetByName("PC_FORMATTINGCOMPLETE");
  g_txt_PC_DELETECOMPLETE = NuStringTableGetByName("PC_DELETECOMPLETE");
  g_txt_PC_NOTENOUGHSPACE = NuStringTableGetByName("PC_NOTENOUGHSPACE");
  g_txt_PC_CONTROLLERREMOVED = NuStringTableGetByName("PC_CONTROLLERREMOVED");
}
