// batman/unk_004dbbc0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004dbbc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004dbc80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004dbca0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004dbcd0
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x004dbd60
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x004dbd80
static void NuPrimPopCoordSystemInline(void);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004dbbc0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004dbcd0(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004dbd60(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

void Arcade_ResetPanel();

extern f32 goldbricktime;

extern f32 CoinTotalScale;

extern f32 cointotaltime;

extern f32 DrawCoinTotalTime;

extern f32 RedBrickScale;

extern f32 DrawRedBrickTime;

extern f32 redbrickslidetime;

extern f32 BuildUpScale;

extern f32 builduptime;

extern f32 DrawBuildUpTime;

extern f32 MiniKitScale;

extern f32 DrawMiniKitTime;

extern f32 statstime;

// from saga-pc legogame/panel.cpp
// FUNCTION: LEGOBATMAN 0x004dfbc0
void Panel_Clear() {
  statstime = 0.0f;
  DrawMiniKitTime = 0.0f;
  MiniKitScale = 1.0f;
  DrawBuildUpTime = 0.0f;
  builduptime = 0.0f;
  BuildUpScale = 1.0f;
  redbrickslidetime = 0.0f;
  DrawRedBrickTime = 0.0f;
  RedBrickScale = 1.0f;
  DrawCoinTotalTime = 0.0f;
  cointotaltime = 0.0f;
  CoinTotalScale = 1.0f;
  goldbricktime = 0.0f;
  Arcade_ResetPanel();
}
