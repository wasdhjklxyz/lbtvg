// nu2api/numath/nutrig_gen.cpp: functions ahead of the nutrig_gen.cpp
// __FILE__ anchor (0x0068fed0).

#include "../nucore/common.h"
#include "./nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0068f4c0
static f32 NuSinApprox(i32 angle);

// LUT helpers (static in saga nutrig.cpp); their own bodies are not matched
// yet.
u16 fxyd(f32 dx, f32 dy);
u16 fxyda(f32 dx, f32 dy);

// FUNCTION: LEGOBATMAN 0x0068fa00
i32 NuAtan2D(f32 dx, f32 dy) {
  if (dx == 0.0f)
    return dy < 0.0f ? 0x8000 : 0;
  if (dy == 0.0f)
    return dx < 0.0f ? 0xc000 : 0x4000;
  if (dx < 0.0f) {
    if (dy < 0.0f)
      return fxyd(-dx, -dy) + 0x8000;
    return -fxyd(-dx, dy);
  }
  if (dy < 0.0f)
    return 0x8000 - fxyd(dx, -dy);
  return fxyd(dx, dy);
}

// FUNCTION: LEGOBATMAN 0x0068fae0
extern "C" i32 NuAtan2DA(f32 dx, f32 dy) {
  if (dx == 0.0f)
    return dy < 0.0f ? 0x8000 : 0;
  if (dy == 0.0f)
    return dx < 0.0f ? 0xc000 : 0x4000;
  if (dx < 0.0f) {
    if (dy < 0.0f)
      return fxyda(-dx, -dy) + 0x8000;
    return -fxyda(-dx, dy);
  }
  if (dy < 0.0f)
    return 0x8000 - fxyda(dx, -dy);
  return fxyda(dx, dy);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nutrig_gen(f32 *v, f32 a, i32 i) { v[0] = NuSinApprox(i); }

extern u16 ang[513];

static f32 NuAngAtanQuadrantInterpF(f32 dx, f32 dy) {
  f32 fraction;
  i32 index;
  f32 result;

  if (dx > dy) {
    fraction = dy * 512.0f / dx;
    index = (i32)fraction;
    fraction -= index;
    result = (0x4000 - ang[index]) * (1.0f - fraction);
    result += (0x4000 - ang[index + 1]) * fraction;
    return result;
  }
  if (dx == dy) {
    return (f32)ang[512];
  }
  fraction = dx * 512.0f / dy;
  index = (i32)fraction;
  fraction -= index;
  result = ang[index] * (1.0f - fraction);
  result += ang[index + 1] * fraction;
  return result;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fbc0
f32 NuAtan2DAF(f32 dx, f32 dy) {
  if (dx == 0.0f) {
    return dy < 0.0f ? 32768.0f : 0.0f;
  }
  if (dy == 0.0f) {
    return dx < 0.0f ? -16384.0f : 16384.0f;
  }
  if (dx < 0.0f) {
    if (dy < 0.0f) {
      return NuAngAtanQuadrantInterpF(-dx, -dy) - 32768.0f;
    }
    return -NuAngAtanQuadrantInterpF(-dx, dy);
  }
  if (dy < 0.0f) {
    return 32768.0f - NuAngAtanQuadrantInterpF(dx, -dy);
  }
  return NuAngAtanQuadrantInterpF(dx, dy);
}

typedef i32 NUANG;

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fcc0
NUANG NuAngAdd(NUANG a, NUANG b) {
  NUANG sum = (a + b) & 0xffff;
  // VC8 uses cmp 0x8000; jl for this normalization.
  if (sum >= 0x8000) {
    sum -= 0x10000;
  }
  return sum;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fce0
NUANG NuAngSub(NUANG a, NUANG b) {
  NUANG difference = (a - b) & 0xffff;
  if (difference >= 0x8000) {
    difference -= 0x10000;
  }
  return difference;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fd00
i32 NuPower2(i32 value) {
  i32 power;

  if (value >= 128) {
    power = 128;
  } else {
    power = 1;
  }
  while (power < value) {
    power += power;
  }
  return power;
}
