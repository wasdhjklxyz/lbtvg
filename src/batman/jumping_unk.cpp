// batman/jumping_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004b7f00
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x004b7f40
static void NuMtxSetRotationXInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004b8000
static void NuMtxRotateXInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004b8100
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004b8200
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004b7b00
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004b7b20
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004b7b60
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x004b7d20
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004b7de0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004b7e00
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004b7e20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004b7e50
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x004b7e80
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x004b7eb0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x004b7ed0
static f32 NuVecDotInline(f32 *a, f32 *b);

char DefinedLocators_FindIX(char *name);

// FUNCTION: LEGOBATMAN 0x004c0cb0
void StartBallooning(GameObject_s *object, i32 movement_state) {
  object->b9db = 0x5d;
  object->b9d9 = movement_state;
  if (object->p50->p0c->i2c8 != 0) {
    object->s9d0 = 0xb2;
  } else {
    object->s9d0 = object->s162c;
  }
  object->f988 = 1000000000.0f;
  object->b9da = DefinedLocators_FindIX("right_backpack");
  object->b9da = object->p54->p24->b1dc[object->b9da];
  object->f998 = 1.0f;
  object->b9d9 = 1;
  if (g_unk00960894->p2b04->bd7e) {
    object->s9d2 = 0xd7;
  } else if (g_unk00960894->p2b04->bd8e) {
    object->s9d2 = 0xd8;
  } else {
    object->s9d2 = g_unk00960894->p2b04->bd9e ? 0xd9 : -1;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_jumping_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_jumping_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_jumping_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004b7b60(f32 a) { return NuASin(a); }

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_004b7e50(f32 *v) { NuVecSubInline(v, v + 4, v + 8); }

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_004b7ed0(f32 *v) { v[12] = NuVecDotInline(v, v + 4); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_004b7eb0(f32 *v) { NuVec4NormInline(v, v + 4); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004b8000(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004b7f40(f32 *v, i32 i) {
  NuMtxSetRotationXInline(v + 64, i);
}
