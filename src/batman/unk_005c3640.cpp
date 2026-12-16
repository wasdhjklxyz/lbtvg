// batman/unk_005c3640.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005c3640
static f32 NuFabs(f32 f);
// Header static (Mac `_NuASin` 't'); body in nuinline_unk.h.
// FUNCTION: LEGOBATMAN 0x005c3690
static i32 NuASin(f32 sin);

// 0x4000 - NuASin (saga NuACos is global; this copy is a static).
// STUB: LEGOBATMAN 0x005c37d0
// `sub ecx, eax` lands before `add esp, 4` in ours (return types, casts,
// locals and definition order tried).
static i16 NuACosUnk005c37d0(f32 cos) {
  i32 r = NuASin(cos);
  return 0x4000 - r;
}

// FUNCTION: LEGOBATMAN 0x005c37f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c3890
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c38c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005c38e0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3900
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3940
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x005c3960
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3970
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3990
static f32 NuVecMagSqrInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x005c3a50
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);
// FUNCTION: LEGOBATMAN 0x005c3a60
static void NuMtxSetTransInline(f32 *m, f32 *v);

// Mac: class VuVec (16 bytes, 16-aligned); only what is used here.
struct __declspec(align(16)) VuVec {
  f32 x, y, z, w;
  VuVec operator^(const VuVec &v) const;
};

// The cross product (Mac `VuVec::operator^(VuVec const&) const`): the one
// out-of-line copy of this inline method landed in this TU.
// FUNCTION: LEGOBATMAN 0x005c3d90
inline VuVec VuVec::operator^(const VuVec &v) const {
  VuVec r;
  NuVecCross((struct nuvec_s *)&r, (struct nuvec_s *)this,
             (struct nuvec_s *)&v);
  return r;
}

void Unk_InlineUser_VuVec_005c3d90(VuVec *a, const VuVec *b) { *a = *a ^ *b; }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005c3640(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  v[3] = NuACosUnk005c37d0(a);
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005c3a60(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

struct Blk64 {
  int d[16];
};

struct Blk64Holder {
  Blk64 b;
  Blk64Holder &operator=(const Blk64Holder &o);
};

// FUNCTION: LEGOBATMAN 0x005c3dd0
Blk64Holder &Blk64Holder::operator=(const Blk64Holder &o) {
  b = o.b;
  return *this;
}
