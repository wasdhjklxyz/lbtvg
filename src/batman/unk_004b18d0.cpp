// batman/unk_004b18d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004b18d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004b1990
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004b18d0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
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

extern i32 saveload_autosave;

extern i32 startnewgame;

extern i32 startnewgame_initiated;

extern i32 MenuLoadOccurred;

// TCS layout, from saga-pc nu2api/pc_options.h; only the bloom fields are
// needed for the setters below (full struct in nuwin32_unk.cpp).
typedef struct PC_WINDOW_OPTIONS { // size 0x460
  u8 pad00[0x440];                 // 0x000
  i32 bloommethod;                 // 0x440
  i32 desiredbloommethod;          // 0x444

  void SetBloomMethod(i32 value);
  void SetDesiredBloomMethod(i32 value);
} PC_WINDOW_OPTIONS;

// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x004b19c0
void PC_WINDOW_OPTIONS::SetBloomMethod(i32 value) { bloommethod = value; }

// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x004b19d0
void PC_WINDOW_OPTIONS::SetDesiredBloomMethod(i32 value) {
  desiredbloommethod = value;
}

extern "C" void *memset(void *, int, unsigned int);
i32 GetMenuID();
i32 NuKeyboard_db(i32 key);
extern i32 Paused;
extern i32 g_unk009cadf0[15];
extern i32 g_unk00a96390;

// STUB: LEGOBATMAN 0x004b1c60
void FUN_004b1c60() {
  i32 i;
  i32 id = GetMenuID();
  if (Paused == 0 && id == -1) {
    NuKeyboard_db(0x3f);
    NuKeyboard_db(0x40);
    NuKeyboard_db(0x41);
    NuKeyboard_db(0x42);
    i32 v = g_unk00a96390;
    if (v != 0) {
      for (i = 14; i > 0; i--) {
        g_unk009cadf0[i] = g_unk009cadf0[i - 1];
      }
      g_unk009cadf0[0] = v;
    }
  } else {
    memset(g_unk009cadf0, 0, 0x3c);
  }
}

// STUB: LEGOBATMAN 0x004b2130
// does not compile yet: C2065: 'MenuSaveSlotsWidth' : undeclared identifier
// from saga-pc legogame/menu.cpp
#if 0
void DrawSaveSlotsImpl(MENU *menu, f32 y) {
    f32 width = MenuSaveSlotsWidth;
    f32 step_y = MenuSaveSlotsStepY;
    f32 x = (f32)(0.0f - (MenuSaveSlotsWidth + MenuSaveSlotsWidth) * 0.5);
    y = (f32)(y + (f64)0.3f);
    for (i32 slot = 0; slot < 6; ++slot) {
        if (slot == 3) {
            x = (f32)(0.0f - (width + width) * 0.5);
            y = (f32)(y - (f64)0.35f);
        }
        DrawGameState(x, y, menu->selected_row == menu->first_row && menu->selected_column == slot, slot);
        x += width;
        y += step_y;
    }
}
#endif

extern "C" int NuSPrintf(char *buf, char *fmt, ...);
extern "C" int NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *dst, const char *src);
extern "C" int memcmp(const void *a, const void *b, unsigned int n);
void GameDrawMenuEntry(MENU *menu, char *text);
void _PCInitStrings(void);
extern char **TTab;
extern i32 menu_flash;
extern f32 dme_sy;
extern i16 tAUDIOVOLUME;
extern i16 tMUSIC;
extern i16 tON;
extern i16 tOFF;
extern i16 tACCEPT;
extern i16 tBACK;
extern i16 tOPT_EXTRA;
extern u8 TempOptions_master_volume;
extern u8 TempOptions_music_enabled;
extern char TempOptions[16];
extern char *g_unk009c59cc;
extern i32 g_unk009d58f0;
extern char *g_unk009d5898;
extern char *g_unk009d58c4;

// FUNCTION: LEGOBATMAN 0x004b2710
void MenuDrawOptions(MENU *menu) {
  char text[256];
  i32 changed;
  menu->item_scale = 1.0f;

  NuSPrintf(text, "%s: %i/%i", TTab[tAUDIOVOLUME], TempOptions_master_volume,
            10);
  dme_sy = menu->item_scale;
  GameDrawMenuEntry(menu, text);

  NuStrCpy(text, TTab[tMUSIC]);
  NuStrCat(text, ": ");
  NuStrCat(text, TempOptions_music_enabled != 0 ? TTab[tON] : TTab[tOFF]);
  dme_sy = menu->item_scale;
  GameDrawMenuEntry(menu, text);

  GameDrawMenuEntry(menu, TTab[tOPT_EXTRA]);
  if (g_unk009d58f0 == 0) {
    _PCInitStrings();
  }
  GameDrawMenuEntry(menu, g_unk009d5898);
  if (g_unk009d58f0 == 0) {
    _PCInitStrings();
  }
  GameDrawMenuEntry(menu, g_unk009d58c4);

  changed = memcmp(TempOptions, g_unk009c59cc + 4, 16) != 0;
  if (menu->selected_row != menu->draw_item && changed && menu_flash != 0) {
    text[0] = '\0';
  } else if (changed) {
    NuStrCpy(text, TTab[tACCEPT]);
  } else {
    NuStrCpy(text, TTab[tBACK]);
  }
  dme_sy = menu->item_scale;
  GameDrawMenuEntry(menu, text);
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b2ee0
void MenuEnterNewGame(MENU *menu) {
  if (MenuLoadOccurred == 0 && startnewgame_initiated == 0 &&
      startnewgame == 0) {
    saveload_autosave = -1;
  }
}

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);

extern f32 STATSPOSY;

extern i32 menu_flash;

void Text_MakeScore(u32 score, char *text);

extern i32 MenuStopDraw;

void BackupMenu(void);

void NuPadMapPlayerToPort(int player, int port);

void ResumeGame(i32 play_sound);

extern i8 DropInPendingPlayer;

extern i8 DropInConfigurationPlayer;

i32 PcControlUpdate(struct FRAME_PAD *, struct FRAME_PAD *, f32);

extern f32 FRAMETIME;

extern struct FRAME_PAD **Game_NuPad;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b3a80
void MenuUpdateControlSetup(MENU *) {
  i32 result = PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME);
  if (DropInConfigurationPlayer >= 0) {
    if (result == 3) {
      DropInPendingPlayer = DropInConfigurationPlayer;
      DropInConfigurationPlayer = -1;
      ResumeGame(0);
    } else if (result == 2) {
      NuPadMapPlayerToPort(DropInConfigurationPlayer, -1);
      DropInConfigurationPlayer = -1;
      ResumeGame(0);
    }
  } else if (!result) {
    BackupMenu();
  }
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void FUN_004086c0(i32 a, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x004b3bb0
void MenuPlayBonusSfx(void) {
  GameAudio_PlaySfx(0x43, 0, 0, 0);
  FUN_004086c0(1, -1, -1, 0);
}

extern void *WORLD;
extern f32 g_unk_00aca840;
extern u8 g_unk_00aca82c;
extern f32 g_unk_009cca7c;
extern i32 g_unk0099e384;
extern char GameMenu[];
extern const f32 g_unk_00851108;
extern const f32 g_unk_00851120;
i32 FUN_00401af0(void *world);
void FUN_00401c71(void);
void *
InteractiveDisplayManager_IsDisplayOfClassInteractiveMode(const char *name);
void MenuRememberCursor(void *menu);
void MenuReset(void);
void Hint_Reset(void);

extern f32 g_unk00a96020;
extern i32 g_unk009cacc4;
extern i32 g_unk00ad342c;
i32 FUN_004b2a10(void);
i32 FUN_00522300(i32 a, i32 b, i32 *c, i32 *d, i32 e);
void NewMenuBattle(i32 a, i32 b, i32 c);
void PcInput_SetCtrlStringPlayer(signed char v);
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot);
char PcInput_SelectConfiguration(i32 a, i32 b, i32 c);
void NuPadUpdatePads(void);

// STUB: LEGOBATMAN 0x004b3c60
void FUN_004b3c60(f32 *p) {
  i32 b, a;
  i32 r;
  if (FUN_004b2a10() == 0) {
    if (*p >= 30.0) {
      g_unk009cacc4 = 2;
      return;
    }
    if (g_unk00a96020 >= 3.0f) {
      PcInput_SetCtrlStringPlayer(0);
      r = FUN_00522300(0, 0x1a, &a, &b, 1);
      if (r >= 0) {
        r = PcInput_RemapVirtualKeyboard(r, 0);
        NuPadMapPlayerToPort(0, r);
        NuPadUpdatePads();
        PcInput_SetCtrlStringPlayer(0);
        if (PcInput_SelectConfiguration(r, 0, -1)) {
          NewMenuBattle(1, g_unk00ad342c != 0, -1);
        } else {
          NewMenuBattle(0x18, 0, -1);
        }
        GameAudio_PlaySfx(0x43, 0, 0, 0);
      }
    }
  }
}

extern "C" i32 Players_BothActive();
extern "C" void *Mission_Active(void *ms);
extern "C" void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);
extern "C" void FUN_0040200e(void *a, void *b, i32 c);
extern "C" i32 g_unk009cae30;
extern "C" i16 g_unk009cd86c, g_unk009cd884, g_unk009cd948, g_unk009cd8d0,
    g_unk009cd928, g_unk009cd894;
extern "C" i32 ChallengeMode, SuperStory, GAMEDEMO, MenuA;
extern "C" u8 g_unkad6970, g_unkad6971, g_unkad6972;
extern "C" f64 g_unk00851018;
struct WorldView {
  char pad0[0x12c];
  char *p12c;
  char *p130;
};
#define WORLD_V ((WorldView *)WORLD)

// STUB: LEGOBATMAN 0x004b40f0
void FUN_004b40f0(MENU *menu) {
  i32 both = Players_BothActive();
  if (g_unk009cae30 != 0) {
    both = 0;
  }
  g_unkad6971 = 0;
  g_unkad6972 = 0xff;
  g_unkad6970 = 0x3f;
  GameDrawMenuEntry(menu, TTab[g_unk009cd86c]);
  GameDrawMenuEntry(menu, TTab[g_unk009cd884]);
  if (GAMEDEMO == 0) {
    if (SuperStory == 0 && ChallengeMode == 0 && Mission_Active(0) == 0) {
      GameDrawMenuEntry(menu, TTab[g_unk009cd948]);
    } else {
      _DrawMenuEntryEx(menu, TTab[g_unk009cd948],
                       (u8)(i32)(MenuA * g_unk00851018));
    }
  }
  if (both) {
    GameDrawMenuEntry(menu, TTab[g_unk009cd8d0]);
  }
  i32 sel;
  if ((*(u32 *)(WORLD_V->p12c + 0x64) & 0x1000000) == 0) {
    if (GAMEDEMO == 0) {
      i32 idx;
      FUN_0040200e(WORLD_V->p130, &idx, 0);
      GameDrawMenuEntry(menu, TTab[idx]);
      return;
    }
    sel = g_unk009cd928;
  } else {
    sel = g_unk009cd894;
  }
  GameDrawMenuEntry(menu, TTab[sel]);
}

// FUNCTION: LEGOBATMAN 0x004b49e0
void FUN_004b49e0(void) {
  g_unk_00aca840 = 0.6f;
  g_unk_00aca82c = 1;
  if (FUN_00401af0(WORLD) != 0 ||
      InteractiveDisplayManager_IsDisplayOfClassInteractiveMode(
          "ShopComputer") != 0) {
    g_unk_009cca7c = 2.0f;
  }
  MenuRememberCursor(GameMenu + g_unk0099e384 * 0xe0);
  MenuReset();
  FUN_00401c71();
  Hint_Reset();
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b5800
void MenuDrawBonusWin(MENU *unused0) {
  if (MenuStopDraw == 0) {
    i32 green;
    i32 red;
    char text[256];
    Text_MakeScore(1000000, text);
    red = 255;
    green = 191;
    if (menu_flash != 0) {
      red = 191;
      green = 143;
    }
    Text3D(text, 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, red, green, 0);
  }
}

void SmartText(char *, f32, f32, f32, f32, f32, f32, i32, i32, i32, i32, f32,
               i32);

extern i16 dat_00880fc4;

extern char **TTab;

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b5930
void MenuDrawBonusComplete(MENU *menu) {
  i32 red;
  i32 green;
  if (MenuStopDraw != 0) {
    return;
  }
  red = 255;
  green = 191;
  if (menu_flash != 0) {
    red = 191;
    green = 143;
  }
  SmartText(TTab[dat_00880fc4], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, red,
            green, 0, 1.7f, 1);
}
