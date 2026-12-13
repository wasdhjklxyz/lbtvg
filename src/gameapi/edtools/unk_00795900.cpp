// gameapi/edtools/unk_00795900.cpp: TU of unknown name between
// job_occlusion.cpp and edstring.cpp, found by its header-static copies (the
// functions after them are not matched yet).

#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h/
// numtx_inline_unk.h).
// FUNCTION: LEGOBATMAN 0x00795900
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00795920
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00795960
static i32 NuAngSubInline(i32 a, i32 b);
// FUNCTION: LEGOBATMAN 0x00795980
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00795a20
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00795a30
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00795a50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00795a70
static void NuVec4ZeroW1Inline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00795a80
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00795aa0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00795ac0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00795ae0
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00795b00
static f32 NuVecMagSqrInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00795b30
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00795b60
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00795bc0
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);
// FUNCTION: LEGOBATMAN 0x00795bd0
static void NuMtxSetTransInline(f32 *m, f32 *v);
// FUNCTION: LEGOBATMAN 0x00795c70
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x00795ce0
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00795900(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = (f32)NuAngSubInline(i, (i32)a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVec4ZeroW1Inline(v + 12);
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
  NuVecScaleInline(v + 8, v, a);
  v[6] = NuVecDotInline(v, v + 4);
  v[7] = NuVecMagSqrInline(v);
  v[48] = NuVecMagInline(v);
  NuMtxCopyInline(v + 32, v + 16);
  NuVecMtxTransformInline(v, v + 4, v + 8);
  NuMtxSetTransInline(v + 16, v);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00795c70(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00795ce0(f32 *v, i32 i) {
  NuPrim2DAddXYZInline(v[0], v[1], v[2]);
}

#define EDDRAW_PRIM_TRIANGLES 3

#define EDDRAW_PRIM_LINES 2

#define EDDRAW_PRIM_NONE 0

void NuPrim3DEnd(void);

extern i32 NewPrim;

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796bb0
void EdDrawEnd(void) {
  if (NewPrim != EDDRAW_PRIM_NONE) {
    if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
      NuPrim3DEnd();
    }
    NewPrim = EDDRAW_PRIM_NONE;
  }
}
