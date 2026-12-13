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
