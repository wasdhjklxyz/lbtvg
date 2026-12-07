// gameapi/unk_005e4dd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005e4f20
static f32 NuVecMagInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x005e4dd0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005e4df0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005e4e90
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005e4ea0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005e4ec0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005e4ee0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x005e4f00
static f32 NuVecDotInline(f32 *a, f32 *b);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005e4dd0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_005e4dd0(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_005e4ec0(f32 *v) { NuVecSubInline(v, v + 4, v + 8); }

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_005e4f00(f32 *v) { v[12] = NuVecDotInline(v, v + 4); }
