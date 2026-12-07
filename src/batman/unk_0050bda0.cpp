// batman/unk_0050bda0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0050bda0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0050bdc0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x0050be00
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x0050bfc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0050c080
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0050c0a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0050c0c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0050bda0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_0050be00(f32 a) { return NuASin(a); }
