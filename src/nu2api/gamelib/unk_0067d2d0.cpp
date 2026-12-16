// nu2api/gamelib/unk_0067d2d0.cpp: TU of unknown name, found by its
// header-static copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067d2d0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0067d2f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067d390
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067d3a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067d2d0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

extern f32 NuRainUVs[8];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nurain.c
// FUNCTION: LEGOBATMAN 0x0067dbf0
void NuRainSetTexture(f32 u0, f32 v0, f32 u1, f32 v1) {
  f32 left = u0 * 0.00390625;
  f32 right;
  f32 middle;
  NuRainUVs[0] = left;
  NuRainUVs[1] = v0 * 0.00390625;
  right = u1 * 0.00390625;
  NuRainUVs[2] = right;
  middle = (v0 + v1) * 0.001953125;
  NuRainUVs[3] = middle;
  NuRainUVs[5] = middle;
  NuRainUVs[4] = left;
  NuRainUVs[6] = right;
  NuRainUVs[7] = (v1 - v0) * 0.00048828125;
}

extern f32 NuRainFall;

// FUNCTION: LEGOBATMAN 0x0067dca0
void Unk_0067dca0(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nurain.c
// FUNCTION: LEGOBATMAN 0x0067dcb0
void NuRainSetFall(f32 fall) {
  if (fall < 0.0f) {
    NuRainFall = 0.0f;
  } else if (fall > 1.0f) {
    NuRainFall = 1.0f;
  } else {
    NuRainFall = fall;
  }
}
