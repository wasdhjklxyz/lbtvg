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
