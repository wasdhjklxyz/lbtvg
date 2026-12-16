// nu2api/numath/nutrig_gen.cpp: functions ahead of the nutrig_gen.cpp
// __FILE__ anchor (0x0068fed0).

#include "../nucore/common.h"
#include "./nutrig_unk.h"
#include <float.h>
#include <math.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0068f4c0
static f32 NuSinApprox(i32 angle);

// LUT helpers (static in saga nutrig.cpp); their own bodies are not matched
// yet.
u16 fxyd(f32 dx, f32 dy);
u16 fxyda(f32 dx, f32 dy);

static f32 NuSinApprox3(i32 angle) {
  f32 x;
  f64 x2;
  f64 x3;
  f64 x5;
  f64 x7;
  f64 term3;
  f64 term5;
  f64 term7;
  f64 term9;
  angle &= 0xffff;
  if (angle > 0xc000) {
    angle -= 0xc000;
  } else if (angle > 0x4000) {
    angle = 0xc000 - angle;
  } else {
    angle += 0x4000;
  }
  x = angle * 9.58738019107841e-05;
  x -= 1.5707963705062866;
  x2 = x * x;
  x3 = x * x2;
  x5 = x3 * x2;
  x7 = x5 * x2;
  term3 = x3 * -0.16666656732559204;
  term5 = x5 * 0.008333025500178337;
  term7 = -0.00019807413627859205 * x7;
  term9 = x7 * x2 * 2.601886990305502e-6;
  return x + term3 + term5 + term7 + term9;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f570
extern "C" f32 NuCosApprox2(i32 angle) { return NuSinApprox3(angle + 0x4000); }

extern u16 ang[513];

// FUNCTION: LEGOBATMAN 0x0068f590
static u16 NuAngAtanQuadrantI(u32 dx, u32 dy) {
  if (dx > dy) {
    return 0x4000 - ang[(dy << 9) / dx];
  }
  return ang[(dx << 9) / dy];
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f5c0
i32 NuAtani(i32 dx, i32 dy) {
  if (dx == 0) {
    return dy < 0 ? 0x8000 : 0;
  }
  if (dy == 0) {
    return dx < 0 ? 0xc000 : 0x4000;
  }
  if (dx < 0) {
    if (dy < 0) {
      return NuAngAtanQuadrantI(0U - (u32)dx, 0U - (u32)dy) + 0x8000;
    }
    return -NuAngAtanQuadrantI(0U - (u32)dx, (u32)dy);
  }
  if (dy < 0) {
    return 0x8000 - NuAngAtanQuadrantI((u32)dx, 0U - (u32)dy);
  }
  return NuAngAtanQuadrantI((u32)dx, (u32)dy);
}

extern const f64 PCAtan2RadianScale;

// FUNCTION: LEGOBATMAN 0x0068f650
static f32 NuAngAtanQuadrantRadI(u32 dx, u32 dy) {
  if (dx > dy) {
    return (f32)((0x4000 - ang[(dy << 9) / dx]) * PCAtan2RadianScale);
  }
  return (f32)((u32)ang[(dx << 9) / dy] * PCAtan2RadianScale);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f6b0
f32 NuAtanf(i32 dx, i32 dy) {
  if (dx == 0) {
    return dy < 0 ? 3.1415927f : 0.0f;
  }
  if (dy == 0) {
    return dx < 0 ? 4.712389f : 1.5707964f;
  }
  if (dx < 0) {
    if (dy < 0) {
      return (f32)(NuAngAtanQuadrantRadI(0U - (u32)dx, 0U - (u32)dy) +
                   3.1415927410125732);
    }
    return -NuAngAtanQuadrantRadI(0U - (u32)dx, (u32)dy);
  }
  if (dy < 0) {
    return (f32)(3.1415927410125732 -
                 NuAngAtanQuadrantRadI((u32)dx, 0U - (u32)dy));
  }
  return NuAngAtanQuadrantRadI((u32)dx, (u32)dy);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f760
u16 NuAngAtanQuadrant(f32 dx, f32 dy) {
  i32 index;
  if (dx > dy) {
    index = (i32)((dy * 512.0) / dx);
    return 0x4000 - ang[index];
  }
  index = (i32)((dx * 512.0) / dy);
  return ang[index];
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f7b0
u16 NuAngAtanQuadrantInterp(f32 dx, f32 dy) {
  f32 fraction;
  i32 index;
  f32 result;

  if (dx > dy) {
    fraction = dy * 512.0f / dx;
    index = (i32)fraction;
    fraction -= index;
    result = (0x4000 - ang[index]) * (1.0f - fraction);
    result += (0x4000 - ang[index + 1]) * fraction;
    return (u16)result;
  }
  if (dx == dy) {
    return ang[512];
  }
  fraction = dx * 512.0f / dy;
  index = (i32)fraction;
  fraction -= index;
  result = ang[index] * (1.0f - fraction);
  result += ang[index + 1] * fraction;
  return (u16)result;
}

// FUNCTION: LEGOBATMAN 0x0068f8f0
// does not compile yet: C2375: 'NuAngAtanQuadrantInterpF' : redefinition;
// different linkage
#if 0
// from saga-pc nu2api/numath_includes.cpp
f32 NuAngAtanQuadrantInterpF(f32 dx, f32 dy) {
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
#endif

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

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fd30
void NuAng2AltSol(NUANG *out_x, NUANG *out_y, NUANG *out_z, NUANG x, NUANG y,
                  NUANG z) {
  *out_x = x + 0x8000;
  *out_y = -0x8000 - y;
  *out_z = z + 0x8000;
}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
static int NuExp10FirstTime = 1;
static f32 *NuExp10Table;

extern f32 FUN_00742370(f32 x);
extern f32 FUN_007424bc(f32 x);
extern int NuPowFirstTime;
extern f32 NuPowKeyX[];
extern f32 NuPowKeyY[];
extern f32 NuPowVal[];
extern int NuPowHead;

// STUB: LEGOBATMAN 0x0068fd60
f32 NuPowCached(f32 x, f32 y) {
  int i;
  f32 r;
  int idx;

  if (x == 0.0f) {
    return 0.0f;
  }
  i = 0;
  if (NuPowFirstTime != 0) {
    NuPowFirstTime = 0;
    for (int k = 1; k < 33; k++) {
      NuPowKeyX[k] = 3.40282346e+38f;
    }
  }
  do {
    if (NuPowKeyX[i + 1] == x && NuPowKeyY[i + 1] == y) {
      return NuPowVal[i + 1];
    }
    i++;
  } while (i < 32);
  r = FUN_00742370(x);
  r = r * y;
  r = FUN_007424bc(r);
  idx = NuPowHead + 1;
  NuPowKeyX[idx] = x;
  NuPowKeyY[idx] = y;
  NuPowVal[idx] = r;
  NuPowHead = idx & 0x1f;
  return r;
}

// FUNCTION: LEGOBATMAN 0x006900c0
// from saga-pc nu2api/numath_includes.cpp
f32 NuExp10(f32 value) {
  f32 result;
  f32 counter;
  f32 position;
  f32 fraction;
  i32 exponent;
  i32 index;
  if (NuExp10FirstTime) {
    NuExp10Table = static_cast<f32 *>(NuMemAllocFn(40000, __FILE__, 871));
    if (NuExp10Table == 0) {
      return 0.0f;
    }
    for (counter = 0.0f; counter <= 9999.0f; counter += 1.0f) {
      f32 arg = (f32)(counter / 10000.0);
      NuExp10Table[(i32)counter] = (f32)pow(10.0, (double)arg);
    }
    NuExp10FirstTime = 0;
  }
  if (value == FLT_MAX) {
    return FLT_MAX;
  }
  exponent = (i32)value;
  value -= exponent;
  if (value < 0.0f) {
    --exponent;
    value += 1.0f;
  }
  position = (f32)(value * 10000.0);
  index = (i32)position;
  fraction = position - index;
  if (index < 9999) {
    result = NuExp10Table[index + 1] * fraction +
             NuExp10Table[index] * (1.0f - fraction);
  } else {
    result = NuExp10Table[index];
  }
  if (exponent > 0) {
    while (exponent > 0) {
      result *= 10.0f;
      --exponent;
    }
  } else if (exponent < 0) {
    while (exponent < 0) {
      result *= 0.1f;
      ++exponent;
    }
  }
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690350
i32 NuMiscNextPow2(i32 value) {
  i32 shift;
  for (shift = 0; (1 << shift) < value; shift++) {
  }
  return 1 << shift;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690380
extern "C" i32 NuMiscPow2Exp(i32 value) {
  i32 shift = 0;
  while (value > 1) {
    value >>= 1;
    ++shift;
  }
  return shift;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006903a0
extern "C" i32 NuMiscNextPow2Exp(i32 value) {
  i32 shift = 0;
  while ((1 << shift) < value) {
    ++shift;
  }
  return shift;
}
