// gameapi/unk_00642690.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00642690
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006426b0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x006426e0
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00642820
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00642690(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_006426e0(f32 a) { return NuASin(a); }
