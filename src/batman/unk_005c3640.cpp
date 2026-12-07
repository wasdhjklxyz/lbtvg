// batman/unk_005c3640.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005c3640
static f32 NuFabs(f32 f);
f32 NuFsqrt(f32 f);

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))

// Header static (Mac `_NuASin` is a local 't' in many TUs); saga nutrig.h
// body, with Batman's clamps compiled as NuFsign and an int result.
// FUNCTION: LEGOBATMAN 0x005c3690
static i32 NuASin(f32 sin) {
  f32 abs = NuFabs(sin);
  f32 sqrt = NuFsqrt(1.0f - sin * sin);
  f32 a = sqrt < abs ? sqrt : abs;
  f32 b = NuFsign(abs - 0.70710677f);
  f32 c = NuFsign(sin);
  f32 d = b * c + c;
  return (i32)((d * 0.785398f + (-1.0f * (b * c * a)) +
                (-0.166667f * (b * c * a) * POW2(b * c * a)) +
                (-0.075f * POW2(b * c * a) * POW3(b * c * a)) +
                (-0.0446429f * POW3(b * c * a) * POW4(b * c * a)) +
                (-0.0303819f * POW4(b * c * a) * POW5(b * c * a))) *
               10430.4f);
}

// 0x4000 - NuASin (saga NuACos is global; this copy is a static).
// STUB: LEGOBATMAN 0x005c37d0
// `sub ecx, eax` lands before `add esp, 4` in ours (return types, casts,
// locals and definition order tried).
static i16 NuACosUnk005c37d0(f32 cos) { return 0x4000 - NuASin(cos); }

// FUNCTION: LEGOBATMAN 0x005c37f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c3890
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c38c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005c3640(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  v[3] = NuACosUnk005c37d0(a);
}
