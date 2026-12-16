// nu2api/numath/nuvec4_unk.cpp: VU0-named generic fallbacks after NuFsqrt
// (0x00691b30), like saga's numaths.c.

#include "./nuinline_unk.h"
#include "./nutrig_unk.h"
#include "numath.h"
#include "nuvec4.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00691c20
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00691cc0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00691cd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// TCS layout, from saga-pc externals.h
typedef struct D3DXMATRIX D3DXMATRIX;

D3DXMATRIX *__stdcall D3DXMatrixMultiply(D3DXMATRIX *, const D3DXMATRIX *,
                                         const D3DXMATRIX *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691d30
void NuMtxMulArrayVU0(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
  while (count-- != 0) {
    D3DXMatrixMultiply(((D3DXMATRIX *)(out)), ((D3DXMATRIX *)(left)),
                       ((D3DXMATRIX *)(right)));
    ++out;
    ++left;
    ++right;
  }
}

// FUNCTION: LEGOBATMAN 0x00691db0
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m) {
  f32 y = in->x * m->m01 + in->y * m->m11 + in->z * m->m21 + in->w * m->m31;
  f32 z = in->x * m->m02 + in->y * m->m12 + in->z * m->m22 + in->w * m->m32;
  f32 w = in->x * m->m03 + in->y * m->m13 + in->z * m->m23 + in->w * m->m33;
  out->x = in->x * m->m00 + in->y * m->m10 + in->z * m->m20 + in->w * m->m30;
  out->y = y;
  out->z = z;
  out->w = w;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nuvec4_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// d3dx9math.h
extern "C" numtx_s *__stdcall
D3DXMatrixMultiply(numtx_s *out, const numtx_s *m1, const numtx_s *m2);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691e60
void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix) {
  f32 y =
      matrix->m01 * input->x + matrix->m11 * input->y + matrix->m21 * input->z;
  f32 z =
      matrix->m02 * input->x + matrix->m12 * input->y + matrix->m22 * input->z;
  out->x =
      matrix->m10 * input->y + input->x * matrix->m00 + matrix->m20 * input->z;
  out->y = y;
  out->z = z;
  out->w = input->w;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691ed0
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right) {
  D3DXMatrixMultiply(result, left, right);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691f10
void NuVec4MtxTransformVU0x2(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  i32 i;
  for (i = 0; i < 2; ++i) {
    f32 y =
        ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
    f32 z =
        (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
    f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) +
            in->w * m->m33;
    f32 x =
        ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    ++out;
    ++in;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691fe0
void NuVec4MtxTransformVU0x3(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  i32 i;
  for (i = 0; i < 3; ++i) {
    f32 y =
        ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
    f32 z =
        (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
    f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) +
            in->w * m->m33;
    f32 x =
        ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    ++out;
    ++in;
  }
}

#include <stdlib.h>

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006920b0
void NuVec4MtxTransformVU0x4(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  i32 i;
  for (i = 0; i < 4; ++i) {
    f32 y =
        ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
    f32 z =
        (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
    f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) +
            in->w * m->m33;
    f32 x =
        ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    ++out;
    ++in;
  }
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006923d0
f32 randyfloat(void) { return rand() / 32767.0; }

static NUVEC tempvec = {0};

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692480
NUVEC *makenuvec(f32 x, f32 y, f32 z) {
  tempvec.x = x;
  tempvec.y = y;
  tempvec.z = z;
  return &tempvec;
}

static NUVEC4 tempvec4 = {0};

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006924b0
NUVEC4 *makenuvec4(f32 x, f32 y, f32 z, f32 w) {
  tempvec4.x = x;
  tempvec4.y = y;
  tempvec4.z = z;
  tempvec4.w = w;
  return &tempvec4;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006924e0
u32 NuVecToRGBA(NUVEC *v, f32 alpha) {
  u32 red = (v->x + 1.0f) * 127.5f;
  u32 green = (v->y + 1.0f) * 127.5f;
  u32 blue = (v->z + 1.0f) * 127.5f;
  u32 opacity = alpha * 255.0f;
  return (opacity << 24) + (red << 16) + (green << 8) + blue;
}

// TCS layout, from saga-pc nu2api/numath/nuquat.h
typedef struct nuquat_s { // size 0x10
  f32 x;                  // 0x0
  f32 y;                  // 0x4
  f32 z;                  // 0x8
  f32 w;                  // 0xc
} NUQUAT;

void NuMtxInv(numtx_s *m, numtx_s *m0);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692650
void NuVec4MtxInvTransformVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *matrix) {
  NUMTX inverse;
  NuMtxInv(&inverse, matrix);
  NuVec4MtxTransformVU0(out, v, &inverse);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692680
void NuVec4MtxInvRotVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *m) {
  f32 y = v->x * m->m10 + v->y * m->m11 + v->z * m->m12;
  f32 z = v->x * m->m20 + v->y * m->m21 + v->z * m->m22;
  f32 w = v->x * m->m30 + v->y * m->m31 + v->z * m->m32;
  out->x = v->x * m->m00 + v->y * m->m01 + v->z * m->m02;
  out->y = y;
  out->z = z;
  out->w = w;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692710
f32 NuVecDiffVU0(NUVEC *a, NUVEC *b) {
  f32 x = a->x - b->x;
  f32 y = a->y - b->y;
  f32 z = a->z - b->z;
  f32 squared = x * x + y * y + z * z;
  return NuFsqrt(squared);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006927b0
f32 NuVecDiffSqrVU0(NUVEC *a, NUVEC *b) {
  f32 x = a->x - b->x;
  f32 y = a->y - b->y;
  f32 z = a->z - b->z;
  f32 squared = x * x + y * y + z * z;
  return squared;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692800
void NuQuatLerp2(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
  f32 dot =
      to->x * from->x + to->y * from->y + to->z * from->z + to->w * from->w;
  if (dot < 0.0f) {
    out->x = (to->x + from->x) * t - from->x;
    out->y = (to->y + from->y) * t - from->y;
    out->z = (to->z + from->z) * t - from->z;
    out->w = (to->w + from->w) * t - from->w;
  } else {
    out->x = (to->x - from->x) * t + from->x;
    out->y = (to->y - from->y) * t + from->y;
    out->z = (to->z - from->z) * t + from->z;
    out->w = (to->w - from->w) * t + from->w;
  }
}

// from saga-pc nushadermanager_gen.cpp: ref_count at 0x4 (ShaderManager.h
// NuShaderObject)
struct Unk00693010Shader {
  i32 marker;
  i32 ref_count;
};

// FUNCTION: LEGOBATMAN 0x00693010
void NuShaderManagerReleaseShader(Unk00693010Shader *shader) {
  --shader->ref_count;
}

struct PC_SHADER_MATERIAL_DESC {
  u8 pad0[0x44];
  u8 layer_index[3]; // 0x44, 0xff = layer absent
  u8 pad47[0x13c - 0x47];
  u32 flags; // 0x13c
  u8 pad140[0x1b8 - 0x140];
  u32 layer_flags; // 0x1b8, bit 0x40 << layer - 1
};

class PC_SHADER_MATERIAL_FILTER {
public:
  PC_SHADER_MATERIAL_DESC *desc;

  bool HasVertexSkin();
  bool HasVertexSkinAlt();
  bool UnfilteredHasLayer(i32 layer);
};

// FUNCTION: LEGOBATMAN 0x00693250
bool PC_SHADER_MATERIAL_FILTER::HasVertexSkin() {
  u32 f = desc->flags;
  return (f & 0x30000) != 0 && (f & 0x400000) == 0;
}

// FUNCTION: LEGOBATMAN 0x00693270
bool PC_SHADER_MATERIAL_FILTER::HasVertexSkinAlt() {
  u32 f = desc->flags;
  return (f & 0x30000) != 0 && (f & 0x400000) != 0;
}

// from saga-pc nu2api/nushadermanager_gen.cpp
// FUNCTION: LEGOBATMAN 0x006934a0
bool PC_SHADER_MATERIAL_FILTER::UnfilteredHasLayer(i32 layer) {
  switch (layer) {
  case 0:
    return true;
  case 1:
    return (desc->layer_flags & 0x40) != 0 && desc->layer_index[0] != 0xff;
  case 2:
    return (desc->layer_flags & 0x80) != 0 && desc->layer_index[1] != 0xff;
  case 3:
    return (desc->layer_flags & 0x100) != 0 && desc->layer_index[2] != 0xff;
  default:
    return false;
  }
}
