// batman/, file unknown: hub functions near Hub_Reset.

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00492660
static void NuMtxSetRotationYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004927b0
static void NuMtxRotateXInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004928b0
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004929b0
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00492130
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00492160
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00492180
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004921c0
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00492380
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00492440
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00492460
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004925a0
static void NuMtxSetRotationXInline(f32 *m, i32 a);

void *Door_FindByName(WORLDINFO_s *wi, char *name);
GameObject_s *Unk0044c930(AISYS_s *aisys, char *name);

enum HubSwitchMode {};

// GLOBAL: LEGOBATMAN 0x009c9728
void *g_unk009c9728;
// GLOBAL: LEGOBATMAN 0x009c9720
i32 g_unk009c9720;
// GLOBAL: LEGOBATMAN 0x009c9724
f32 g_unk009c9724;

// Three {GameObject_s*, special} pairs at 0x009c9134, 0x10 apart.
// GLOBAL: LEGOBATMAN 0x009c9134
GameObject_s *g_unk009c9134;
// GLOBAL: LEGOBATMAN 0x009c9138
extern nuhspecial_s g_unk009c9138;
// GLOBAL: LEGOBATMAN 0x009c9144
GameObject_s *g_unk009c9144;
// GLOBAL: LEGOBATMAN 0x009c9148
extern nuhspecial_s g_unk009c9148;
// GLOBAL: LEGOBATMAN 0x009c9154
GameObject_s *g_unk009c9154;
// GLOBAL: LEGOBATMAN 0x009c9158
extern nuhspecial_s g_unk009c9158;

struct NUVEC4 {
  f32 x;
  f32 y;
  f32 z;
  f32 w;

  void NormaliseXYZ();
};

// FUNCTION: LEGOBATMAN 0x00492b50
void NUVEC4::NormaliseXYZ() { NuVec4NormInline(&x, &x); }

// STUB: LEGOBATMAN 0x004931b0
// 8 bytes short: the conditional name select is laid out differently around the
// push of g_unk00960894
void Hub_SignalSwitchHeroVillain(HubSwitchMode mode) {
  g_unk009c9728 = Door_FindByName(g_unk00960894, mode == 1 ? "door_from_arkham"
                                                           : "door_to_arkham");
  if (g_unk009c9728) {
    g_unk009c9720 = mode;
    g_unk009c9724 = 0.0f;
  }
}

void Arcade_AIKilled(i32);

void Arcade_PlayerKilled(i32 player_index, i32 extra);

extern i32 Arcade;

#include <stddef.h>

void ResetForceBack(void);

void SetForceBack(struct gameobject_s *, NUVEC *, f32, i32);

extern f32 HubForceBackRadius;

extern NUVEC HubForceBackPosition;

i32 Arcade_BothPlayersActive(void);

i32 GetMenuID();

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/hub.cpp

// FUNCTION: LEGOBATMAN 0x004942b0
void fun_00476210() {
  if (GetMenuID() == -1 && Arcade_BothPlayersActive() == 0) {
    SetForceBack(NULL, &HubForceBackPosition, HubForceBackRadius, 4);
  } else {
    ResetForceBack();
  }
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004942f0
void Arcade_Kill(i32 player_index, i32 killed_player) {
  if (Arcade != 0 && (player_index == 0 || player_index == 1)) {
    if ((killed_player == 0 || killed_player == 1)) {
      Arcade_PlayerKilled(player_index, 0);
    } else if (killed_player == -1) {
      Arcade_AIKilled(player_index);
    }
  }
}

#include <stddef.h>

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

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, u32 alpha);

extern i32 menu_flash;

extern f32 STATSPOSY;

extern i16 dat_0088075c;

extern char **TTab;

extern i32 MenuStopDraw;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004943c0
extern "C" void Arcade_DrawEndMenu(MENU *menu) {
  if (MenuStopDraw != 0) {
    return;
  }
  SmartTextEx(TTab[dat_0088075c], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0,
              menu_flash ? 191 : 255, 0, 1.7f, 1, NULL, 0, 128);
}

// FUNCTION: LEGOBATMAN 0x00497d70
void InitializeDummyChars(WORLDINFO_s *wi) {
  g_unk009c9134 = Unk0044c930(wi->aiSys2bf8, "dummychar_1");
  NuSpecialFind(wi->scn140, &g_unk009c9138, "batCar_door", 0);
  g_unk009c9144 = Unk0044c930(wi->aiSys2bf8, "dummychar_3");
  NuSpecialFind(wi->scn140, &g_unk009c9148, "batBoat_door", 0);
  g_unk009c9154 = Unk0044c930(wi->aiSys2bf8, "dummychar_5");
  NuSpecialFind(wi->scn140, &g_unk009c9158, "batWing_door", 0);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_hub_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_hub_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_hub_unk(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004921c0(f32 a) { return NuASin(a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004927b0(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004925a0(f32 *v, i32 i) {
  NuMtxSetRotationXInline(v + 64, i);
}

extern f32 goldbricktime;

extern f32 cointotaltime;

extern f32 statstime;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00498790
extern "C" void Hub_ClearStats(void) {
  statstime = 0.0f;
  cointotaltime = 0.0f;
  goldbricktime = 0.0f;
}

extern i32 HubMiniKitArea;

extern f32 HubMiniKitPanelTime;

extern i32 HubEpisode;

extern f32 HubStatsTime;

extern i32 HubLastArea;

extern f32 HubEpisodeTime;

extern i32 HubArea;

extern f32 HubAreaTime;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004991e0
extern "C" void Hub_ResetPanel(void) {
  HubAreaTime = 0.0f;
  HubArea = -1;
  HubEpisodeTime = 0.0f;
  HubLastArea = -1;
  HubStatsTime = 0.0f;
  HubEpisode = -1;
  HubMiniKitPanelTime = 0.0f;
  HubMiniKitArea = -1;
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00499d30
extern "C" i32 Hub_PanelBusy(void) {
  return HubArea != -1 || HubLastArea != -1 || HubMiniKitArea != -1 ||
         HubEpisode != -1;
}

// GLOBAL: LEGOBATMAN 0x0094c070
extern u32 g_unk0094c070;

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the custom aspect is
// kept.
struct PC_DEVICE_BACKEND { // size 0x700
  u8 pad00[0x630];         // 0x000
  f32 custom_aspect;       // 0x630

  f32 GetActiveAspect();
};

// 0: 4:3, 1: 16:9, 2: 16:10, 3: custom.
// FUNCTION: LEGOBATMAN 0x00492c30
f32 PC_DEVICE_BACKEND::GetActiveAspect() {
  switch (g_unk0094c070) {
  case 0:
    return 4.0f / 3.0f;
  case 1:
    return 16.0f / 9.0f;
  case 2:
    return 1.6f;
  case 3:
    return custom_aspect;
  default:
    return 4.0f / 3.0f;
  }
}

i32 qrand(void);

// GLOBAL: LEGOBATMAN 0x009c9734
extern u16 g_unk009c9734[4];
// GLOBAL: LEGOBATMAN 0x009c973c
extern f32 g_unk009c973c[4];

// FUNCTION: LEGOBATMAN 0x00494dd0
void fun_00476b70() {
  for (i32 i = 0; i < 4; i++) {
    g_unk009c9734[i] = qrand();
    g_unk009c973c[i] = 0.0f;
  }
}
