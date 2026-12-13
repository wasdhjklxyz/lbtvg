// nu2api/numath/nuvec_unk.cpp: x87 vector helpers between the listman_gen.cpp
// (0x0067dd00) and nugraph_gen.cpp (0x0068e660) anchors. Real file name
// unknown.

#include <math.h>

#include "./nuinline_unk.h"
#include "numath.h"
#include "nuplane.h"
#include "nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00683fc0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00683f70
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00684000
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00684030
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00684230
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00684330
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern "C" float NuFsqrt(float f);

static f32 NumathIncludesFdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f) {
    return 0.0f;
  }
  return a / b;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00684560
f32 NuVecMtxTransformH(NUVEC *out, NUVEC *v, NUMTX *m) {
  f32 reciprocal_w = NumathIncludesFdiv(1.0f, v->x * m->m03 + v->y * m->m13 +
                                                  v->z * m->m23 + m->m33);
  f32 y =
      (v->x * m->m01 + v->y * m->m11 + v->z * m->m21 + m->m31) * reciprocal_w;
  f32 z =
      (v->x * m->m02 + v->y * m->m12 + v->z * m->m22 + m->m32) * reciprocal_w;
  out->x =
      (v->x * m->m00 + v->y * m->m10 + v->z * m->m20 + m->m30) * reciprocal_w;
  out->y = y;
  out->z = z;
  return reciprocal_w;
}

// FUNCTION: LEGOBATMAN 0x00684620
void NuVecMtxTranslate(nuvec_s *out, nuvec_s *v, numtx_s *m) {
  out->x = v->x + m->m30;
  out->y = v->y + m->m31;
  out->z = v->z + m->m32;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006848c0
void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m) {
  f32 y = v->x * m->m10 + v->y * m->m11 + v->z * m->m12;
  f32 z = v->x * m->m20 + v->y * m->m21 + v->z * m->m22;

  out->x = v->x * m->m00 + v->y * m->m01 + v->z * m->m02;
  out->y = y;
  out->z = z;
}

// FUNCTION: LEGOBATMAN 0x00684bc0
void NuVecNeg(nuvec_s *out, nuvec_s *v) {
  out->x = -v->x;
  out->y = -v->y;
  out->z = -v->z;
}

// FUNCTION: LEGOBATMAN 0x00684be0
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b) {
  out->x = a->x + b->x;
  out->y = a->y + b->y;
  out->z = a->z + b->z;
}

// FUNCTION: LEGOBATMAN 0x00684c10
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b) {
  out->x = a->x - b->x;
  out->y = a->y - b->y;
  out->z = a->z - b->z;
}

// FUNCTION: LEGOBATMAN 0x00684c40
void NuVecScale(nuvec_s *out, nuvec_s *v, float s) {
  out->x = s * v->x;
  out->y = s * v->y;
  out->z = s * v->z;
}

// FUNCTION: LEGOBATMAN 0x00684c70
void NuVecAddScale(nuvec_s *v, nuvec_s *v0, nuvec_s *v1, f32 k) {
  v->x = v0->x + v1->x * k;
  v->y = v0->y + v1->y * k;
  v->z = v0->z + v1->z * k;
}

// FUNCTION: LEGOBATMAN 0x00684cb0
void NuVecScaleAccum(nuvec_s *v, nuvec_s *v0, f32 k) {
  v->x += v0->x * k;
  v->y += v0->y * k;
  v->z += v0->z * k;
}

// FUNCTION: LEGOBATMAN 0x00684ce0
void NuVecInvScale(nuvec_s *v, nuvec_s *v0, f32 k) {
  f32 ki;

  if (k == 0.0f) {
    ki = 0.0f;
  } else {
    ki = 1.0f / k;
  }

  v->x = v0->x * ki;
  v->y = v0->y * ki;
  v->z = v0->z * ki;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00684d30
void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right) {
  f32 y;
  f32 z;

  y = (left->z * right->x) - (left->x * right->z);
  z = left->x * right->y - left->y * right->x;
  out->x = left->y * right->z - left->z * right->y;
  out->y = y;
  out->z = z;
}

// FUNCTION: LEGOBATMAN 0x00684df0
float NuVecDot(nuvec_s *a, nuvec_s *b) {
  return a->x * b->x + a->y * b->y + a->z * b->z;
}

// FUNCTION: LEGOBATMAN 0x00684e20
f32 NuVecMagXZ(nuvec_s *v0) { return NuFsqrt(v0->x * v0->x + v0->z * v0->z); }

// FUNCTION: LEGOBATMAN 0x00684e50
void NuVecMax(nuvec_s *v, nuvec_s *v0, nuvec_s *v1) {
  v->x = (v0->x > v1->x) ? v0->x : v1->x;
  v->y = (v0->y > v1->y) ? v0->y : v1->y;
  v->z = (v0->z > v1->z) ? v0->z : v1->z;
}

// FUNCTION: LEGOBATMAN 0x00684ed0
void NuVecMin(nuvec_s *v, nuvec_s *v0, nuvec_s *v1) {
  v->x = (v0->x < v1->x) ? v0->x : v1->x;
  v->y = (v0->y < v1->y) ? v0->y : v1->y;
  v->z = (v0->z < v1->z) ? v0->z : v1->z;
}

// FUNCTION: LEGOBATMAN 0x00684f50
float NuVecMagSqr(nuvec_s *v) {
  return v->x * v->x + v->y * v->y + v->z * v->z;
}

// FUNCTION: LEGOBATMAN 0x00684f80
float NuVecNorm(nuvec_s *out, nuvec_s *v) {
  float mag = NuFsqrt(v->x * v->x + v->y * v->y + v->z * v->z);
  float inv;
  if (mag > 0.0f)
    inv = 1.0f / mag;
  else
    inv = 0.0f;
  out->x = inv * v->x;
  out->y = inv * v->y;
  out->z = inv * v->z;
  return mag;
}

// FUNCTION: LEGOBATMAN 0x00685000
void NuVecSurfaceNormal(nuvec_s *out, nuvec_s *a, nuvec_s *b, nuvec_s *c) {
  nuvec_s d1;
  nuvec_s d2;
  NuVecSub(&d1, a, b);
  NuVecSub(&d2, a, c);
  out->x = d1.z * d2.y - d1.y * d2.z;
  out->y = d2.z * d1.x - d1.z * d2.x;
  out->z = d1.y * d2.x - d1.x * d2.y;
  NuVecNorm(out, out);
}

// FUNCTION: LEGOBATMAN 0x006850a0
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d) {
  nuvec_s t;
  if (d) {
    NuVecSub(d, a, b);
    return NuVecMagSqr(d);
  }
  NuVecSub(&t, a, b);
  return NuVecMagSqr(&t);
}

// FUNCTION: LEGOBATMAN 0x00685140
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d) {
  nuvec_s t;
  if (d) {
    d->x = a->x - b->x;
    d->y = 0.0f;
    d->z = a->z - b->z;
    return NuVecMagSqr(d);
  }
  t.x = a->x - b->x;
  t.y = 0.0f;
  t.z = a->z - b->z;
  return NuVecMagSqr(&t);
}

// GLOBAL: LEGOBATMAN 0x00ad3b90
extern numtx_s numtx_zero;

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006851d0
void NuVecLerp(NUVEC *out, NUVEC *left, NUVEC *right, f32 t) {
  out->x = ((left->x - right->x) * t) + right->x;
  out->y = ((left->y - right->y) * t) + right->y;
  out->z = ((left->z - right->z) * t) + right->z;
}

#include "nuvec4.h"

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00685270
void NuVec4Scale(NUVEC4 *out, NUVEC4 *input, f32 scale) {
  out->x = input->x * scale;
  out->y = input->y * scale;
  out->z = input->z * scale;
  out->w = input->w * scale;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00685350
void NuVec4MtxTransform(NUVEC4 *out, const NUVEC *v, const NUMTX *m) {
  f32 y = v->x * m->m01 + v->y * m->m11 + v->z * m->m21 + m->m31;
  f32 z = v->x * m->m02 + v->y * m->m12 + v->z * m->m22 + m->m32;
  f32 w = v->x * m->m03 + v->y * m->m13 + v->z * m->m23 + m->m33;
  out->x = v->x * m->m00 + v->y * m->m10 + v->z * m->m20 + m->m30;
  out->y = y;
  out->z = z;
  out->w = w;
}

// FUNCTION: LEGOBATMAN 0x00685650
void NuMtxSetZero(numtx_s *m) { *m = numtx_zero; }

// FUNCTION: LEGOBATMAN 0x00685670
void NuMtxSetIdentity(numtx_s *m) { *m = numtx_identity; }

// FUNCTION: LEGOBATMAN 0x00685690
void NuMtxSetTranslation(numtx_s *m, nuvec_s *v) {
  m->m30 = v->x;
  m->m31 = v->y;
  m->m32 = v->z;
  m->m23 = 0.0f;
  m->m21 = 0.0f;
  m->m20 = 0.0f;
  m->m13 = 0.0f;
  m->m12 = 0.0f;
  m->m10 = 0.0f;
  m->m03 = 0.0f;
  m->m02 = 0.0f;
  m->m01 = 0.0f;
  m->m33 = 1.0f;
  m->m22 = 1.0f;
  m->m11 = 1.0f;
  m->m00 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x006856e0
void NuMtxSetTranslationNeg(numtx_s *m, nuvec_s *t) {
  m->m30 = -t->x;
  m->m31 = -t->y;
  m->m32 = -t->z;
  m->m01 = m->m02 = m->m03 = m->m10 = m->m12 = m->m13 = m->m20 = m->m21 =
      m->m23 = 0.0f;
  m->m00 = m->m11 = m->m22 = m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00685730
void NuMtxSetScale(numtx_s *m, nuvec_s *s) {
  m->m00 = s->x;
  m->m11 = s->y;
  m->m22 = s->z;
  m->m01 = m->m02 = m->m03 = m->m10 = m->m12 = m->m13 = m->m20 = m->m21 =
      m->m23 = m->m30 = m->m31 = m->m32 = 0.0f;
  m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00685780
void NuMtxSetRotationX(numtx_s *m, i32 a) {
  m->m11 = m->m22 = NuSinApprox(a + 0x4000);
  m->m12 = NuSinApprox(a);
  m->m21 = -m->m12;
  m->m00 = 1.0f;
  m->m01 = m->m02 = m->m03 = m->m23 = m->m10 = m->m20 = m->m13 = m->m30 =
      m->m31 = m->m32 = 0.0f;
  m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x006857f0
void NuMtxSetRotationY(numtx_s *m, i32 a) {
  m->m00 = m->m22 = NuSinApprox(a + 0x4000);
  m->m20 = NuSinApprox(a);
  m->m02 = -m->m20;
  m->m11 = 1.0f;
  m->m01 = m->m10 = m->m03 = m->m23 = m->m12 = m->m21 = m->m13 = m->m30 =
      m->m31 = m->m32 = 0.0f;
  m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00685860
void NuMtxSetRotationZ(numtx_s *m, i32 a) {
  m->m00 = m->m11 = NuSinApprox(a + 0x4000);
  m->m01 = NuSinApprox(a);
  m->m10 = -m->m01;
  m->m22 = 1.0;
  m->m02 = m->m12 = m->m03 = m->m23 = m->m20 = m->m21 = m->m13 = m->m30 =
      m->m31 = m->m32 = 0.0f;
  m->m33 = 1.0;
}

// FUNCTION: LEGOBATMAN 0x00685a50
void NuMtxTranslate(numtx_s *m, nuvec_s *v) {
  m->m30 += v->x;
  m->m31 += v->y;
  m->m32 += v->z;
}

// FUNCTION: LEGOBATMAN 0x00685a80
void NuMtxTranslateNeg(numtx_s *m, nuvec_s *t) {
  m->m30 -= t->x;
  m->m31 -= t->y;
  m->m32 -= t->z;
}

// FUNCTION: LEGOBATMAN 0x00685ab0
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t) {
  m->m30 += t->x * m->m00 + t->y * m->m10 + t->z * m->m20;
  m->m31 += t->x * m->m01 + t->y * m->m11 + t->z * m->m21;
  m->m32 += t->x * m->m02 + t->y * m->m12 + t->z * m->m22;
}

// FUNCTION: LEGOBATMAN 0x00685b10
void NuMtxPreTranslateX(numtx_s *m, f32 tx) {
  m->m30 = m->m30 + m->m00 * tx;
  m->m31 = m->m31 + m->m01 * tx;
  m->m32 = m->m32 + m->m02 * tx;
}

// FUNCTION: LEGOBATMAN 0x00685b40
void NuMtxPreTranslateNeg(numtx_s *m, nuvec_s *t) {
  m->m30 -= t->x * m->m00 + t->y * m->m10 + t->z * m->m20;
  m->m31 -= t->x * m->m01 + t->y * m->m11 + t->z * m->m21;
  m->m32 -= t->x * m->m02 + t->y * m->m12 + t->z * m->m22;
}

// FUNCTION: LEGOBATMAN 0x00685ba0
void NuMtxScale(numtx_s *m, nuvec_s *s) {
  m->m00 *= s->x;
  m->m01 *= s->y;
  m->m02 *= s->z;
  m->m10 *= s->x;
  m->m11 *= s->y;
  m->m12 *= s->z;
  m->m20 *= s->x;
  m->m21 *= s->y;
  m->m22 *= s->z;
  m->m30 *= s->x;
  m->m31 *= s->y;
  m->m32 *= s->z;
}

// FUNCTION: LEGOBATMAN 0x00685c10
void NuMtxScaleU(numtx_s *m, f32 s) {
  m->m00 *= s;
  m->m01 *= s;
  m->m02 *= s;
  m->m10 *= s;
  m->m11 *= s;
  m->m12 *= s;
  m->m20 *= s;
  m->m21 *= s;
  m->m22 *= s;
  m->m30 *= s;
  m->m31 *= s;
  m->m32 *= s;
}

// FUNCTION: LEGOBATMAN 0x00685c80
void NuMtxPreScaleU(numtx_s *m, f32 s) {
  m->m00 *= s;
  m->m01 *= s;
  m->m02 *= s;
  m->m10 *= s;
  m->m11 *= s;
  m->m12 *= s;
  m->m20 *= s;
  m->m21 *= s;
  m->m22 *= s;
}

// FUNCTION: LEGOBATMAN 0x00685ce0
nuvec_s NuMtxGetScale(numtx_s *m) {
  nuvec_s scale;

  scale.x = NuFsqrt(m->m00 * m->m00 + m->m01 * m->m01 + m->m02 * m->m02);
  scale.y = NuFsqrt(m->m10 * m->m10 + m->m11 * m->m11 + m->m12 * m->m12);
  scale.z = NuFsqrt(m->m20 * m->m20 + m->m21 * m->m21 + m->m22 * m->m22);

  return scale;
}

// FUNCTION: LEGOBATMAN 0x00685d80
void NuMtxPreScale(numtx_s *m, nuvec_s *s) {
  m->m00 *= s->x;
  m->m01 *= s->x;
  m->m02 *= s->x;
  m->m10 *= s->y;
  m->m11 *= s->y;
  m->m12 *= s->y;
  m->m20 *= s->z;
  m->m21 *= s->z;
  m->m22 *= s->z;
}

// FUNCTION: LEGOBATMAN 0x00685de0
void NuMtxPreScaleX(numtx_s *m, f32 ScaleX) {
  m->m00 = m->m00 * ScaleX;
  m->m01 = m->m01 * ScaleX;
  m->m02 = m->m02 * ScaleX;
}

// saga body; the first row written as -(m02 * sin) + m01 * cos (x87 order).
// FUNCTION: LEGOBATMAN 0x00685e40
void NuMtxRotateX(numtx_s *m, i32 a) {
  f32 cosx = NuSinApprox(a + 0x4000);
  f32 sinx = NuSinApprox(a);
  f32 m01 = m->m01;
  f32 m11 = m->m11;
  f32 m21 = m->m21;
  f32 m31 = m->m31;

  m->m01 = -(m->m02 * sinx) + m01 * cosx;
  m->m02 = m01 * sinx + m->m02 * cosx;
  m->m11 = m11 * cosx - m->m12 * sinx;
  m->m12 = m11 * sinx + m->m12 * cosx;
  m->m21 = m21 * cosx - m->m22 * sinx;
  m->m22 = m21 * sinx + m->m22 * cosx;
  m->m31 = m31 * cosx - m->m32 * sinx;
  m->m32 = m31 * sinx + m->m32 * cosx;
}

// FUNCTION: LEGOBATMAN 0x00685f20
void NuMtxPreRotateX(numtx_s *m, i32 a) {
  f32 cosx = NuSinApprox(a + 0x4000);
  f32 sinx = NuSinApprox(a);
  f32 m10 = m->m10;
  f32 m11 = m->m11;
  f32 m12 = m->m12;

  m->m10 = cosx * m10 + m->m20 * sinx;
  m->m11 = cosx * m11 + m->m21 * sinx;
  m->m12 = cosx * m12 + m->m22 * sinx;
  m->m20 = m->m20 * cosx - sinx * m10;
  m->m21 = m->m21 * cosx - sinx * m11;
  m->m22 = m->m22 * cosx - sinx * m12;
}

// FUNCTION: LEGOBATMAN 0x006860a0
void NuMtxRotateY(numtx_s *m, i32 a) {
  f32 cosx = NuSinApprox(a + 0x4000);
  f32 sinx = NuSinApprox(a);
  f32 m00 = m->m00;
  f32 m10 = m->m10;
  f32 m20 = m->m20;
  f32 m30 = m->m30;

  m->m00 = m00 * cosx + m->m02 * sinx;
  m->m02 = m->m02 * cosx - m00 * sinx;
  m->m10 = m10 * cosx + m->m12 * sinx;
  m->m12 = m->m12 * cosx - m10 * sinx;
  m->m20 = m20 * cosx + m->m22 * sinx;
  m->m22 = m->m22 * cosx - m20 * sinx;
  m->m30 = m30 * cosx + m->m32 * sinx;
  m->m32 = m->m32 * cosx - m30 * sinx;
}

// saga body; the m00 row written as -(m20 * sin) + cos * m00 (x87 order).
// FUNCTION: LEGOBATMAN 0x00686180
void NuMtxPreRotateY(numtx_s *m, i32 a) {
  f32 cosx = NuSinApprox(a + 0x4000);
  f32 sinx = NuSinApprox(a);
  f32 m00 = m->m00;
  f32 m01 = m->m01;
  f32 m02 = m->m02;

  m->m00 = -(m->m20 * sinx) + cosx * m00;
  m->m01 = cosx * m01 - m->m21 * sinx;
  m->m02 = cosx * m02 - m->m22 * sinx;
  m->m20 = sinx * m00 + m->m20 * cosx;
  m->m21 = sinx * m01 + m->m21 * cosx;
  m->m22 = sinx * m02 + m->m22 * cosx;
}

// saga body; the first row written as -(m01 * sin) + m00 * cos (x87 order).
// FUNCTION: LEGOBATMAN 0x00686270
void NuMtxRotateZ(numtx_s *m, i32 a) {
  f32 cosx = NuSinApprox(a + 0x4000);
  f32 sinx = NuSinApprox(a);
  f32 m00 = m->m00;
  f32 m10 = m->m10;
  f32 m20 = m->m20;
  f32 m30 = m->m30;

  m->m00 = -(m->m01 * sinx) + m00 * cosx;
  m->m01 = m00 * sinx + m->m01 * cosx;
  m->m10 = m10 * cosx - m->m11 * sinx;
  m->m11 = m10 * sinx + m->m11 * cosx;
  m->m20 = m20 * cosx - m->m21 * sinx;
  m->m21 = m20 * sinx + m->m21 * cosx;
  m->m30 = m30 * cosx - m->m31 * sinx;
  m->m31 = m30 * sinx + m->m31 * cosx;
}

// saga body; m01/m11 rows load m->m11 before sinx in ours (x87).
// STUB: LEGOBATMAN 0x00686340
void NuMtxPreRotateZ(numtx_s *m, i32 a) {
  f32 cosx = NuSinApprox(a + 0x4000);
  f32 sinx = NuSinApprox(a);
  f32 m00 = m->m00;
  f32 m01 = m->m01;
  f32 m02 = m->m02;

  m->m00 = cosx * m00 + m->m10 * sinx;
  m->m01 = cosx * m01 + m->m11 * sinx;
  m->m02 = cosx * m02 + m->m12 * sinx;
  m->m10 = m->m10 * cosx - sinx * m00;
  m->m11 = m->m11 * cosx - sinx * m01;
  m->m12 = m->m12 * cosx - sinx * m02;
}

// FUNCTION: LEGOBATMAN 0x00686230
void NuMtxPreRotateY180(numtx_s *m) {
  m->m00 = -m->m00;
  m->m01 = -m->m01;
  m->m02 = -m->m02;
  m->m20 = -m->m20;
  m->m21 = -m->m21;
  m->m22 = -m->m22;
}

// saga body; the m10 row written as -(m20 * sin) + cos * m10 (x87 order).
// FUNCTION: LEGOBATMAN 0x00685fd0
void NuMtxPreRotateY180X(numtx_s *m, i32 a) {
  f32 cosx = NuSinApprox(a + 0x4000);
  f32 sinx = NuSinApprox(a);
  f32 m10 = m->m10;
  f32 m11 = m->m11;
  f32 m12 = m->m12;

  m->m00 = -m->m00;
  m->m01 = -m->m01;
  m->m02 = -m->m02;
  m->m10 = -(m->m20 * sinx) + cosx * m10;
  m->m11 = cosx * m11 - m->m21 * sinx;
  m->m12 = cosx * m12 - m->m22 * sinx;
  m->m20 = -(m->m20 * cosx) - sinx * m10;
  m->m21 = -(m->m21 * cosx) - sinx * m11;
  m->m22 = -(m->m22 * cosx) - sinx * m12;
}

// FUNCTION: LEGOBATMAN 0x00685e10
void NuMtxPreSkewYX(numtx_s *Mtx, f32 SkewVal) {
  Mtx->m00 = Mtx->m00 + Mtx->m10 * SkewVal;
  Mtx->m01 = Mtx->m01 + Mtx->m11 * SkewVal;
  Mtx->m02 = Mtx->m02 + Mtx->m12 * SkewVal;
}

// FUNCTION: LEGOBATMAN 0x00686b20
void NuMtxTransposeR(numtx_s *m, numtx_s *m0) {
  f32 t;

  t = m0->m01;
  m->m01 = m0->m10;
  m->m10 = t;
  t = m0->m02;
  m->m02 = m0->m20;
  m->m20 = t;
  t = m0->m12;
  m->m12 = m0->m21;
  m->m21 = t;
  m->m00 = m0->m00;
  m->m11 = m0->m11;
  m->m22 = m0->m22;
  m->m30 = m0->m30;
  m->m31 = m0->m31;
  m->m32 = m0->m32;
  m->m33 = m0->m33;
}

// FUNCTION: LEGOBATMAN 0x00686b90
void NuMtxTranspose(numtx_s *m, numtx_s *m0) {
  f32 t;

  t = m0->m01;
  m->m01 = m0->m10;
  m->m10 = t;
  t = m0->m02;
  m->m02 = m0->m20;
  m->m20 = t;
  t = m0->m03;
  m->m03 = m0->m30;
  m->m30 = t;
  t = m0->m12;
  m->m12 = m0->m21;
  m->m21 = t;
  t = m0->m13;
  m->m13 = m0->m31;
  m->m31 = t;
  t = m0->m23;
  m->m23 = m0->m32;
  m->m32 = t;
  m->m00 = m0->m00;
  m->m11 = m0->m11;
  m->m22 = m0->m22;
  m->m33 = m0->m33;
}

// FUNCTION: LEGOBATMAN 0x00686c30
void NuMtxInv(numtx_s *m, numtx_s *m0) {
  f32 t;

  f32 tx = -m0->m30;
  f32 ty = -m0->m31;
  f32 tz = -m0->m32;

  t = m0->m01;
  m->m01 = m0->m10;
  m->m10 = t;
  t = m0->m02;
  m->m02 = m0->m20;
  m->m20 = t;
  t = m0->m12;
  m->m12 = m0->m21;
  m->m21 = t;
  m->m00 = m0->m00;
  m->m11 = m0->m11;
  m->m22 = m0->m22;
  m->m30 = m->m00 * tx + m->m10 * ty + m->m20 * tz;
  m->m31 = m->m01 * tx + m->m11 * ty + m->m21 * tz;
  m->m32 = m->m02 * tx + m->m12 * ty + m->m22 * tz;
  m->m23 = 0.0f;
  m->m13 = m->m23;
  m->m03 = m->m13;
  m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00686d10
void NuMtxInvR(numtx_s *m, numtx_s *m0) {
  f32 t;

  t = m0->m01;
  m->m01 = m0->m10;
  m->m10 = t;
  t = m0->m02;
  m->m02 = m0->m20;
  m->m20 = t;
  t = m0->m12;
  m->m12 = m0->m21;
  m->m21 = t;
  m->m00 = m0->m00;
  m->m11 = m0->m11;
  m->m22 = m0->m22;
  m->m23 = 0.0f;
  m->m13 = m->m23;
  m->m03 = m->m13;
  m->m32 = 0.0f;
  m->m31 = m->m32;
  m->m30 = m->m31;
  m->m33 = 1.0f;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00686620
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1) {
  numtx_s gm;

  if ((m == m0) || (m == m1)) {
    gm.m00 = (m0->m00 * m1->m00) + (m0->m01 * m1->m10) + (m0->m02 * m1->m20);
    gm.m01 = (m0->m00 * m1->m01) + (m0->m01 * m1->m11) + (m0->m02 * m1->m21);
    gm.m02 = (m0->m00 * m1->m02) + (m0->m01 * m1->m12) + (m0->m02 * m1->m22);
    gm.m03 = 0.0f;
    gm.m10 = (m0->m10 * m1->m00) + (m0->m11 * m1->m10) + (m0->m12 * m1->m20);
    gm.m11 = (m0->m10 * m1->m01) + (m0->m11 * m1->m11) + (m0->m12 * m1->m21);
    gm.m12 = (m0->m10 * m1->m02) + (m0->m11 * m1->m12) + (m0->m12 * m1->m22);
    gm.m13 = 0.0f;
    gm.m20 = (m0->m20 * m1->m00) + (m0->m21 * m1->m10) + (m0->m22 * m1->m20);
    gm.m21 = (m0->m20 * m1->m01) + (m0->m21 * m1->m11) + (m0->m22 * m1->m21);
    gm.m22 = (m0->m20 * m1->m02) + (m0->m21 * m1->m12) + (m0->m22 * m1->m22);
    gm.m23 = 0.0f;
    gm.m30 = (m0->m30 * m1->m00) + (m0->m31 * m1->m10) + (m0->m32 * m1->m20) +
             m1->m30;
    gm.m31 = (m0->m30 * m1->m01) + (m0->m31 * m1->m11) + (m0->m32 * m1->m21) +
             m1->m31;
    gm.m32 = (m0->m30 * m1->m02) + (m0->m31 * m1->m12) + (m0->m32 * m1->m22) +
             m1->m32;
    gm.m33 = 1.0f;
    *m = gm;
  } else {
    m->m00 = (m0->m00 * m1->m00) + (m0->m01 * m1->m10) + (m0->m02 * m1->m20);
    m->m01 = (m0->m00 * m1->m01) + (m0->m01 * m1->m11) + (m0->m02 * m1->m21);
    m->m02 = (m0->m00 * m1->m02) + (m0->m01 * m1->m12) + (m0->m02 * m1->m22);
    m->m03 = 0.0f;
    m->m10 = (m0->m10 * m1->m00) + (m0->m11 * m1->m10) + (m0->m12 * m1->m20);
    m->m11 = (m0->m10 * m1->m01) + (m0->m11 * m1->m11) + (m0->m12 * m1->m21);
    m->m12 = (m0->m10 * m1->m02) + (m0->m11 * m1->m12) + (m0->m12 * m1->m22);
    m->m13 = 0.0f;
    m->m20 = (m0->m20 * m1->m00) + (m0->m21 * m1->m10) + (m0->m22 * m1->m20);
    m->m21 = (m0->m20 * m1->m01) + (m0->m21 * m1->m11) + (m0->m22 * m1->m21);
    m->m22 = (m0->m20 * m1->m02) + (m0->m21 * m1->m12) + (m0->m22 * m1->m22);
    m->m23 = 0.0f;
    m->m30 = (m0->m30 * m1->m00) + (m0->m31 * m1->m10) + (m0->m32 * m1->m20) +
             m1->m30;
    m->m31 = (m0->m30 * m1->m01) + (m0->m31 * m1->m11) + (m0->m32 * m1->m21) +
             m1->m31;
    m->m32 = (m0->m30 * m1->m02) + (m0->m31 * m1->m12) + (m0->m32 * m1->m22) +
             m1->m32;
    m->m33 = 1.0f;
  }
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006868f0
void NuMtxMulR(numtx_s *m, numtx_s *m0, numtx_s *m1) {
  numtx_s gm;

  if ((m == m0) || (m == m1)) {
    gm.m00 = (m0->m00 * m1->m00) + (m0->m01 * m1->m10) + (m0->m02 * m1->m20);
    gm.m01 = (m0->m00 * m1->m01) + (m0->m01 * m1->m11) + (m0->m02 * m1->m21);
    gm.m02 = (m0->m00 * m1->m02) + (m0->m01 * m1->m12) + (m0->m02 * m1->m22);
    gm.m03 = 0.0;
    gm.m10 = (m0->m10 * m1->m00) + (m0->m11 * m1->m10) + (m0->m12 * m1->m20);
    gm.m11 = (m0->m10 * m1->m01) + (m0->m11 * m1->m11) + (m0->m12 * m1->m21);
    gm.m12 = (m0->m10 * m1->m02) + (m0->m11 * m1->m12) + (m0->m12 * m1->m22);
    gm.m13 = 0.0;
    gm.m20 = (m0->m20 * m1->m00) + (m0->m21 * m1->m10) + (m0->m22 * m1->m20);
    gm.m21 = (m0->m20 * m1->m01) + (m0->m21 * m1->m11) + (m0->m22 * m1->m21);
    gm.m22 = (m0->m20 * m1->m02) + (m0->m21 * m1->m12) + (m0->m22 * m1->m22);
    gm.m23 = 0.0;
    gm.m30 = gm.m31 = gm.m32 = 0.0f;
    gm.m33 = 1.0;
    *m = gm;
  } else {
    m->m00 = (m0->m00 * m1->m00) + (m0->m01 * m1->m10) + (m0->m02 * m1->m20);
    m->m01 = (m0->m00 * m1->m01) + (m0->m01 * m1->m11) + (m0->m02 * m1->m21);
    m->m02 = (m0->m00 * m1->m02) + (m0->m01 * m1->m12) + (m0->m02 * m1->m22);
    m->m03 = 0.0;
    m->m10 = (m0->m10 * m1->m00) + (m0->m11 * m1->m10) + (m0->m12 * m1->m20);
    m->m11 = (m0->m10 * m1->m01) + (m0->m11 * m1->m11) + (m0->m12 * m1->m21);
    m->m12 = (m0->m10 * m1->m02) + (m0->m11 * m1->m12) + (m0->m12 * m1->m22);
    m->m13 = 0.0;
    m->m20 = (m0->m20 * m1->m00) + (m0->m21 * m1->m10) + (m0->m22 * m1->m20);
    m->m21 = (m0->m20 * m1->m01) + (m0->m21 * m1->m11) + (m0->m22 * m1->m21);
    m->m22 = (m0->m20 * m1->m02) + (m0->m21 * m1->m12) + (m0->m22 * m1->m22);
    m->m23 = 0.0;
    m->m30 = m->m31 = m->m32 = 0.0f;
    m->m33 = 1.0;
  }
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00686d80
void NuMtxInvRSS(numtx_s *inverse, numtx_s *matrix) {
  numtx_s result;
  f32 determinant;
  f32 inverse_determinant;

  determinant =
      (matrix->m00 * (matrix->m11 * matrix->m22 - matrix->m12 * matrix->m21)) -
      (matrix->m01 * (matrix->m10 * matrix->m22 - matrix->m12 * matrix->m20)) +
      (matrix->m02 * (matrix->m10 * matrix->m21 - matrix->m11 * matrix->m20));
  inverse_determinant = determinant != 0.0f ? 1.0f / determinant : 0.0f;

  result.m00 = (matrix->m11 * matrix->m22 - matrix->m12 * matrix->m21) *
               inverse_determinant;
  result.m10 = (matrix->m10 * matrix->m22 - matrix->m12 * matrix->m20) *
               -inverse_determinant;
  result.m20 = (matrix->m10 * matrix->m21 - matrix->m11 * matrix->m20) *
               inverse_determinant;
  result.m01 = (matrix->m01 * matrix->m22 - matrix->m02 * matrix->m21) *
               -inverse_determinant;
  result.m11 = (matrix->m00 * matrix->m22 - matrix->m02 * matrix->m20) *
               inverse_determinant;
  result.m21 = (matrix->m00 * matrix->m21 - matrix->m01 * matrix->m20) *
               -inverse_determinant;
  result.m02 = (matrix->m01 * matrix->m12 - matrix->m02 * matrix->m11) *
               inverse_determinant;
  result.m12 = (matrix->m00 * matrix->m12 - matrix->m02 * matrix->m10) *
               -inverse_determinant;
  result.m22 = (matrix->m00 * matrix->m11 - matrix->m01 * matrix->m10) *
               inverse_determinant;
  result.m03 = 0.0f;
  result.m13 = 0.0f;
  result.m23 = 0.0f;
  result.m33 = 1.0f;
  result.m30 = 0.0f;
  result.m31 = 0.0f;
  result.m32 = 0.0f;
  *inverse = result;
}

void NuMtxAlignX(numtx_s *m, nuvec_s *v);
void NuMtxAlignY(numtx_s *m, nuvec_s *v);
void NuMtxAlignZ(numtx_s *m, nuvec_s *v);

static f32 NumathIncludesFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006871e0
void NuMtxInvH(NUMTX *mi, const NUMTX *m0) {
  i32 p[4];
  i32 j;
  i32 k;
  i32 i;
  f32 a[4][4];
  i32 n;
  f32 local_1c;
  f32 localm20;
  f32 localm28;
  f32 localm30;

  n = 4;

  a[0][0] = m0->m00;
  a[0][1] = m0->m01;
  a[0][2] = m0->m02;
  a[0][3] = m0->m03;
  a[1][0] = m0->m10;
  a[1][1] = m0->m11;
  a[1][2] = m0->m12;
  a[1][3] = m0->m13;
  a[2][0] = m0->m20;
  a[2][1] = m0->m21;
  a[2][2] = m0->m22;
  a[2][3] = m0->m23;
  a[3][0] = m0->m30;
  a[3][1] = m0->m31;
  a[3][2] = m0->m32;
  a[3][3] = m0->m33;

  for (i = 0; i < n; i++) {
    localm20 = 0.0f;
    p[i] = 0;

    for (j = i; j < n; j++) {
      local_1c = 0.0f;

      for (k = i; k < n; k++) {
        local_1c += NumathIncludesFabs(a[j][k]);
      }

      localm28 = NumathIncludesFdiv(NumathIncludesFabs(a[j][i]), local_1c);

      if (localm20 < localm28) {
        localm20 = localm28;
        p[i] = j;
      }
    }

    if (localm20 == 0.0f) {
      return;
    }

    if (p[i] != i) {
      for (k = 0; k < n; k++) {
        f32 f;

        f = a[i][k];
        a[i][k] = a[p[i]][k];
        a[p[i]][k] = f;
      }
    }

    localm30 = a[i][i];

    for (k = 0; k < n; k++) {
      if (k != i) {
        a[i][k] = -a[i][k] / localm30;
        for (j = 0; j < n; j++) {
          if (j != i) {
            a[j][k] += a[j][i] * a[i][k];
          }
        }
      }
    }

    for (j = 0; j < n; j++) {
      a[j][i] = a[j][i] / localm30;
    }

    a[i][i] = 1.0f / localm30;
  }

  for (i = n - 1; i >= 0; i--) {
    if (p[i] != i) {
      for (j = 0; j < n; j++) {
        f32 f;

        f = a[j][i];
        a[j][i] = a[j][p[i]];
        a[j][p[i]] = f;
      }
    }
  }

  mi->m00 = a[0][0];
  mi->m01 = a[0][1];
  mi->m02 = a[0][2];
  mi->m03 = a[0][3];
  mi->m10 = a[1][0];
  mi->m11 = a[1][1];
  mi->m12 = a[1][2];
  mi->m13 = a[1][3];
  mi->m20 = a[2][0];
  mi->m21 = a[2][1];
  mi->m22 = a[2][2];
  mi->m23 = a[2][3];
  mi->m30 = a[3][0];
  mi->m31 = a[3][1];
  mi->m32 = a[3][2];
  mi->m33 = a[3][3];
}

// FUNCTION: LEGOBATMAN 0x00687d30
void NuMtxLookAtX(numtx_s *m, nuvec_s *pnt) {
  nuvec_s v;

  v.x = pnt->x - m->m30;
  v.y = pnt->y - m->m31;
  v.z = pnt->z - m->m32;

  NuVecNorm(&v, &v);
  NuMtxAlignX(m, &v);
}

// FUNCTION: LEGOBATMAN 0x00687d80
void NuMtxLookAtY(numtx_s *m, nuvec_s *pnt) {
  nuvec_s v;

  v.x = pnt->x - m->m30;
  v.y = pnt->y - m->m31;
  v.z = pnt->z - m->m32;

  NuVecNorm(&v, &v);
  NuMtxAlignY(m, &v);
}

// FUNCTION: LEGOBATMAN 0x00687dd0
void NuMtxLookAtZ(numtx_s *m, nuvec_s *pnt) {
  nuvec_s v;

  v.x = pnt->x - m->m30;
  v.y = pnt->y - m->m31;
  v.z = pnt->z - m->m32;

  NuVecNorm(&v, &v);
  NuMtxAlignZ(m, &v);
}

// FUNCTION: LEGOBATMAN 0x00687e20
void NuMtxInvLookAtX(numtx_s *m, nuvec_s *pnt) {
  nuvec_s v;

  v.x = m->m30 - pnt->x;
  v.y = m->m31 - pnt->y;
  v.z = m->m32 - pnt->z;

  NuVecNorm(&v, &v);
  NuMtxAlignX(m, &v);
}

// FUNCTION: LEGOBATMAN 0x00687e70
void NuMtxInvLookAtY(numtx_s *m, nuvec_s *pnt) {
  nuvec_s v;

  v.x = m->m30 - pnt->x;
  v.y = m->m31 - pnt->y;
  v.z = m->m32 - pnt->z;

  NuVecNorm(&v, &v);
  NuMtxAlignY(m, &v);
}

// FUNCTION: LEGOBATMAN 0x00687ec0
void NuMtxInvLookAtZ(numtx_s *m, nuvec_s *pnt) {
  nuvec_s v;

  v.x = m->m30 - pnt->x;
  v.y = m->m31 - pnt->y;
  v.z = m->m32 - pnt->z;

  NuVecNorm(&v, &v);
  NuMtxAlignZ(m, &v);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00688070
void NuMtxOrth(NUMTX *m) {
  f32 magnitude;

  magnitude =
      1.0f / NuFsqrt(m->m00 * m->m00 + m->m01 * m->m01 + m->m02 * m->m02);
  m->m00 = m->m00 * magnitude;
  m->m01 = m->m01 * magnitude;
  m->m02 = m->m02 * magnitude;

  magnitude =
      1.0f / NuFsqrt(m->m10 * m->m10 + m->m11 * m->m11 + m->m12 * m->m12);
  m->m10 = m->m10 * magnitude;
  m->m11 = m->m11 * magnitude;
  m->m12 = m->m12 * magnitude;

  m->m20 = (m->m01 * m->m12) - (m->m02 * m->m11);
  m->m21 = (m->m02 * m->m10) - (m->m00 * m->m12);
  m->m22 = (m->m00 * m->m11) - (m->m01 * m->m10);
  m->m10 = m->m21 * m->m02 - m->m22 * m->m01;
  m->m11 = m->m22 * m->m00 - m->m20 * m->m02;
  m->m12 = m->m20 * m->m01 - m->m21 * m->m00;
}

// FUNCTION: LEGOBATMAN 0x006881b0
void NuMtxGetXAxis(numtx_s *m, nuvec_s *x) {
  x->x = m->m00;
  x->y = m->m01;
  x->z = m->m02;
}

// FUNCTION: LEGOBATMAN 0x006881d0
void NuMtxGetYAxis(numtx_s *m, nuvec_s *y) {
  y->x = m->m10;
  y->y = m->m11;
  y->z = m->m12;
}

// FUNCTION: LEGOBATMAN 0x006881f0
void NuMtxGetZAxis(numtx_s *m, nuvec_s *z) {
  z->x = m->m20;
  z->y = m->m21;
  z->z = m->m22;
}

// FUNCTION: LEGOBATMAN 0x00688210
void NuMtxGetTranslation(numtx_s *m, nuvec_s *t) {
  t->x = m->m30;
  t->y = m->m31;
  t->z = m->m32;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006876d0
void NuMtxAlignX(numtx_s *m, nuvec_s *v) {
  f32 s;
  m->m00 = v->x;
  m->m01 = v->y;
  m->m02 = v->z;
  m->m20 = (m->m01 * m->m12) - (m->m02 * m->m11);
  m->m21 = (m->m02 * m->m10) - (m->m00 * m->m12);
  m->m22 = (m->m00 * m->m11) - (m->m01 * m->m10);

  s = NuFsqrt(m->m20 * m->m20 + m->m21 * m->m21 + m->m22 * m->m22);
  s = NuFdiv(1.0f, s);

  m->m20 = m->m20 * s;
  m->m21 = m->m21 * s;
  m->m22 = m->m22 * s;
  m->m10 = m->m21 * m->m02 - m->m22 * m->m01;
  m->m11 = m->m22 * m->m00 - m->m20 * m->m02;
  m->m12 = m->m20 * m->m01 - m->m21 * m->m00;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006877e0
void NuMtxAlignY(numtx_s *m, nuvec_s *v) {
  f32 s;
  m->m10 = v->x;
  m->m11 = v->y;
  m->m12 = v->z;
  m->m00 = (m->m11 * m->m22) - (m->m12 * m->m21);
  m->m01 = (m->m12 * m->m20) - (m->m10 * m->m22);
  m->m02 = (m->m10 * m->m21) - (m->m11 * m->m20);

  s = NuFsqrt(m->m00 * m->m00 + m->m01 * m->m01 + m->m02 * m->m02);
  s = NuFdiv(1.0f, s);

  m->m00 = m->m00 * s;
  m->m01 = m->m01 * s;
  m->m02 = m->m02 * s;
  m->m20 = (m->m01 * m->m12) - (m->m02 * m->m11);
  m->m21 = (m->m02 * m->m10) - (m->m00 * m->m12);
  m->m22 = (m->m00 * m->m11) - (m->m01 * m->m10);
}

// FUNCTION: LEGOBATMAN 0x00687f10
void NuMtxAddR(numtx_s *m, numtx_s *m0, numtx_s *m1) {
  m->m00 = m0->m00 + m1->m00;
  m->m01 = m0->m01 + m1->m01;
  m->m02 = m0->m02 + m1->m02;
  m->m03 = 0.0f;
  m->m10 = m0->m10 + m1->m10;
  m->m11 = m0->m11 + m1->m11;
  m->m12 = m0->m12 + m1->m12;
  m->m13 = 0.0f;
  m->m20 = m0->m20 + m1->m20;
  m->m21 = m0->m21 + m1->m21;
  m->m22 = m0->m22 + m1->m22;
  m->m23 = 0.0f;
  m->m30 = 0.0f;
  m->m31 = 0.0f;
  m->m32 = 0.0f;
  m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00687f90
void NuMtxSubR(numtx_s *m, numtx_s *m0, numtx_s *m1) {
  m->m00 = m0->m00 - m1->m00;
  m->m01 = m0->m01 - m1->m01;
  m->m02 = m0->m02 - m1->m02;
  m->m03 = 0.0f;
  m->m10 = m0->m10 - m1->m10;
  m->m11 = m0->m11 - m1->m11;
  m->m12 = m0->m12 - m1->m12;
  m->m13 = 0.0f;
  m->m20 = m0->m20 - m1->m20;
  m->m21 = m0->m21 - m1->m21;
  m->m22 = m0->m22 - m1->m22;
  m->m23 = 0.0f;
  m->m30 = 0.0f;
  m->m31 = 0.0f;
  m->m32 = 0.0f;
  m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00688010
void NuMtxSkewSymmetric(numtx_s *m, nuvec_s *v) {
  m->m00 = 0.0;
  m->m01 = -v->z;
  m->m02 = v->y;
  m->m03 = 0.0;
  m->m10 = v->z;
  m->m11 = 0.0;
  m->m12 = -v->x;
  m->m13 = 0.0;
  m->m20 = -v->y;
  m->m21 = v->x;
  m->m22 = 0.0;
  m->m23 = 0.0;
  m->m30 = 0.0;
  m->m31 = 0.0;
  m->m32 = 0.0;
  m->m33 = 1.0;
}

// FUNCTION: LEGOBATMAN 0x00688290
f32 NuMtxDet3(numtx_s *m) {
  return m->m00 * (m->m11 * m->m22 - m->m12 * m->m21) -
         m->m01 * (m->m10 * m->m22 - m->m12 * m->m20) +
         m->m02 * (m->m10 * m->m21 - m->m11 * m->m20);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00688330
f32 NuMtxSSE(NUMTX *a, NUMTX *b) {
  f32 sse;

  sse = (a->m00 - b->m00) * (a->m00 - b->m00);
  sse += (a->m01 - b->m01) * (a->m01 - b->m01);
  sse += (a->m02 - b->m02) * (a->m02 - b->m02);
  sse += (a->m03 - b->m03) * (a->m03 - b->m03);
  sse += (a->m10 - b->m10) * (a->m10 - b->m10);
  sse += (a->m11 - b->m11) * (a->m11 - b->m11);
  sse += (a->m12 - b->m12) * (a->m12 - b->m12);
  sse += (a->m13 - b->m13) * (a->m13 - b->m13);
  sse += (a->m20 - b->m20) * (a->m20 - b->m20);
  sse += (a->m21 - b->m21) * (a->m21 - b->m21);
  sse += (a->m22 - b->m22) * (a->m22 - b->m22);
  sse += (a->m23 - b->m23) * (a->m23 - b->m23);
  sse += (a->m30 - b->m30) * (a->m30 - b->m30);
  sse += (a->m31 - b->m31) * (a->m31 - b->m31);
  sse += (a->m32 - b->m32) * (a->m32 - b->m32);
  sse += (a->m33 - b->m33) * (a->m33 - b->m33);

  return sse;
}

#include <string.h>

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006884c0
void NuMtxTruncate24Bit(NUMTX *out, NUMTX *input) {
  union {
    f32 value;
    u32 bits;
  } packed;

  memcpy(&packed.bits, &input->m00, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m00, &packed.bits, sizeof(out->m00));
  memcpy(&packed.bits, &input->m01, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m01, &packed.bits, sizeof(out->m01));
  memcpy(&packed.bits, &input->m02, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m02, &packed.bits, sizeof(out->m02));
  memcpy(&packed.bits, &input->m03, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m03, &packed.bits, sizeof(out->m03));
  memcpy(&packed.bits, &input->m10, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m10, &packed.bits, sizeof(out->m10));
  memcpy(&packed.bits, &input->m11, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m11, &packed.bits, sizeof(out->m11));
  memcpy(&packed.bits, &input->m12, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m12, &packed.bits, sizeof(out->m12));
  memcpy(&packed.bits, &input->m13, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m13, &packed.bits, sizeof(out->m13));
  memcpy(&packed.bits, &input->m20, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m20, &packed.bits, sizeof(out->m20));
  memcpy(&packed.bits, &input->m21, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m21, &packed.bits, sizeof(out->m21));
  memcpy(&packed.bits, &input->m22, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m22, &packed.bits, sizeof(out->m22));
  memcpy(&packed.bits, &input->m23, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m23, &packed.bits, sizeof(out->m23));
  memcpy(&packed.bits, &input->m30, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m30, &packed.bits, sizeof(out->m30));
  memcpy(&packed.bits, &input->m31, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m31, &packed.bits, sizeof(out->m31));
  memcpy(&packed.bits, &input->m32, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m32, &packed.bits, sizeof(out->m32));
  memcpy(&packed.bits, &input->m33, sizeof(packed.bits));
  packed.bits &= 0xffffff00u;
  memcpy(&out->m33, &packed.bits, sizeof(out->m33));
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00688c50
void NuMtxSetFrustumBlend(NUMTX *matrix, f32 left, f32 right, f32 bottom,
                          f32 top, f32 z_near, f32 z_far) {
  matrix->m00 = 2.0f * z_near / (right - left);
  matrix->m01 = 0.0f;
  matrix->m02 = 0.0f;
  matrix->m03 = 0.0f;
  matrix->m10 = 0.0f;
  matrix->m11 = 2.0f * z_near / (top - bottom);
  matrix->m12 = 0.0f;
  matrix->m13 = 0.0f;
  matrix->m20 = (right + left) / (left - right);
  matrix->m21 = (top + bottom) / (bottom - top);
  matrix->m22 = (z_far + z_near) / (z_far - z_near);
  matrix->m23 = 1.0f;
  matrix->m30 = 0.0f;
  matrix->m31 = 0.0f;
  matrix->m32 = (z_far * -2.0f * z_near) / (z_far - z_near);
  matrix->m33 = 0.0f;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00688d90
void NuMtxSetOrthoBlend(NUMTX *mtx, f32 l, f32 r, f32 b, f32 t, f32 n, f32 f) {
  mtx->m00 = 2.0f / (r - l);
  mtx->m01 = 0.0f;
  mtx->m02 = 0.0f;
  mtx->m03 = 0.0f;
  mtx->m10 = 0.0f;
  mtx->m11 = 2.0f / (t - b);
  mtx->m12 = 0.0f;
  mtx->m13 = 0.0f;
  mtx->m20 = 0.0f;
  mtx->m21 = 0.0f;
  mtx->m22 = 2.0f / (f - n);
  mtx->m23 = 0.0f;
  mtx->m30 = (r + l) / (l - r);
  mtx->m31 = (t + b) / (b - t);
  mtx->m32 = (f + n) / (n - f);
  mtx->m33 = 1.0f;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00688e30
void NuMtxGetFrustumD3D(NUMTX *matrix, f32 *left, f32 *right, f32 *bottom,
                        f32 *top, f32 *z_near_out, f32 *z_far_out) {
  f32 q = matrix->m22;
  f32 z_near = -matrix->m32 / q;

  if (z_far_out != NULL) {
    *z_far_out = (q * z_near) / (q - 1.0f);
  }
  if (left != NULL) {
    *left = ((-1.0f - matrix->m20) * z_near) / matrix->m00;
  }
  if (right != NULL) {
    *right = ((1.0f - matrix->m20) * z_near) / matrix->m00;
  }
  if (bottom != NULL) {
    *bottom = ((-1.0f - matrix->m21) * z_near) / matrix->m11;
  }
  if (top != NULL) {
    *top = ((1.0f - matrix->m21) * z_near) / matrix->m11;
  }
  if (z_near_out != NULL) {
    *z_near_out = z_near;
  }
}

// FUNCTION: LEGOBATMAN 0x00689100
float NuFmod(float a, float b) { return a - b * (int)(a / b); }

// GLOBAL: LEGOBATMAN 0x00ad3b6c
unsigned int fseed;

typedef struct NuMtxIndexedView { // size 0x40
  f32 elements[4][4];             // 0x00
} NuMtxIndexedView;

typedef struct nuquat_s { // size 0x10
  f32 x;                  // 0x0
  f32 y;                  // 0x4
  f32 z;                  // 0x8
  f32 w;                  // 0xc
} NUQUAT;

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00689440
void NuMtxToQuat(NUMTX *m, NUQUAT *out) {
  NuMtxIndexedView *indexed = (NuMtxIndexedView *)m;
  i32 next[3];
  f32 q[4];
  f32 s;
  f32 trace;
  i32 i;
  i32 j;
  i32 k;

  next[0] = 1;
  next[1] = 2;
  next[2] = 0;
  trace = m->m00 + m->m11 + m->m22;

  if (trace > 0.0f) {
    s = NuFsqrt(trace + 1.0f);
    out->w = s * 0.5f;
    s = 0.5f / s;
    out->x = (m->m12 - m->m21) * s;
    out->y = (m->m20 - m->m02) * s;
    out->z = (m->m01 - m->m10) * s;
  } else {
    i = 0;
    if (m->m11 > m->m00) {
      i = 1;
    }
    if (m->m22 > indexed->elements[i][i]) {
      i = 2;
    }
    j = next[i];
    k = next[j];
    s = NuFsqrt((indexed->elements[i][i] -
                 (indexed->elements[j][j] + indexed->elements[k][k])) +
                1.0f);
    q[i] = s * 0.5f;
    if (s != 0.0f) {
      s = 0.5f / s;
    }
    q[3] = (indexed->elements[j][k] - indexed->elements[k][j]) * s;
    q[j] = (indexed->elements[i][j] + indexed->elements[j][i]) * s;
    q[k] = (indexed->elements[i][k] + indexed->elements[k][i]) * s;
    out->x = q[0];
    out->y = q[1];
    out->z = q[2];
    out->w = q[3];
  }
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00689790
void NuQuatToMtx(NUQUAT *quat, NUMTX *out) {
  f32 w_sq;
  f32 x_sq;
  f32 y_sq;
  f32 z_sq;
  f32 xy_times_2;
  f32 xz_times_2;
  f32 xw_times_2;
  f32 yz_times_2;
  f32 yw_times_2;
  f32 zw_times_2;

  w_sq = quat->w * quat->w;
  x_sq = quat->x * quat->x;
  y_sq = quat->y * quat->y;
  z_sq = quat->z * quat->z;

  xy_times_2 = (quat->x * quat->y) * 2.0;
  xz_times_2 = (quat->x * quat->z) * 2.0;
  xw_times_2 = (quat->x * quat->w) * 2.0;
  yz_times_2 = (quat->y * quat->z) * 2.0;
  yw_times_2 = (quat->y * quat->w) * 2.0;
  zw_times_2 = (quat->z * quat->w) * 2.0;

  out->m00 = w_sq + x_sq - y_sq - z_sq;
  out->m10 = xy_times_2 - zw_times_2;
  out->m20 = xz_times_2 + yw_times_2;
  out->m30 = 0.0f;

  out->m01 = xy_times_2 + zw_times_2;
  out->m11 = w_sq - x_sq + y_sq - z_sq;
  out->m21 = yz_times_2 - xw_times_2;
  out->m31 = 0.0f;

  out->m02 = xz_times_2 - yw_times_2;
  out->m12 = yz_times_2 + xw_times_2;
  out->m22 = w_sq - x_sq - y_sq + z_sq;
  out->m32 = 0.0f;

  out->m03 = 0.0f;
  out->m13 = 0.0f;
  out->m23 = 0.0f;
  out->m33 = 1.0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00689910
void NuQuatMul(NUQUAT *out, NUQUAT *q0, NUQUAT *q1) {
  NUQUAT result;
  result.w =
      (q1->w * q0->w) - (q1->x * q0->x) - (q1->y * q0->y) - (q1->z * q0->z);
  result.x = q1->w * q0->x + q1->x * q0->w + q1->y * q0->z - q1->z * q0->y;
  result.y = q1->w * q0->y + q1->y * q0->w + q1->z * q0->x - q1->x * q0->z;
  out->z = q1->w * q0->z + q1->z * q0->w + q1->x * q0->y - q1->y * q0->x;
  out->x = result.x;
  out->y = result.y;
  out->w = result.w;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00689a20
void NuQuatNormalise(NUQUAT *out, NUQUAT *q) {
  f32 magnitude_squared = q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z;
  if (magnitude_squared > 0.0f) {
    f32 inverse_magnitude = NumathIncludesFdiv(1.0, NuFsqrt(magnitude_squared));
    out->w = q->w * inverse_magnitude;
    out->x = q->x * inverse_magnitude;
    out->y = q->y * inverse_magnitude;
    out->z = q->z * inverse_magnitude;
  } else {
    *out = *q;
  }
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00689b00
void NuQuatHarmonize(NUQUAT *a, NUQUAT *b) {
  f32 dot = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;

  if (dot < 0.0f) {
    b->x = -b->x;
    b->y = -b->y;
    b->z = -b->z;
    b->w = -b->w;
  }
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00689b60
void NuQuatLerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
  out->x = (to->x - from->x) * t + from->x;
  out->y = (to->y - from->y) * t + from->y;
  out->z = (to->z - from->z) * t + from->z;
  out->w = (to->w - from->w) * t + from->w;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00689bb0
f32 NuCubicInterpolation(f32 m, f32 y0, f32 y1, f32 y2, f32 t) {
  f32 a;
  f32 b;
  f32 c;
  f32 t2;
  f32 t3;

  a = (-m / 6.0) + (y0 / 2.0) + (-y1 / 2.0) + (y2 / 6.0);
  b = (m / 2.0) + (-y0) + (y1 / 2.0);
  c = (-m / 3.0) + (-y0 / 2.0) + y1 + (-y2 / 6.0);
  t2 = t * t;
  t3 = t2 * t;
  return a * t3 + b * t2 + c * t + y0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00689d50
f32 NuHermiteInterpolation(f32 m, f32 y0, f32 y1, f32 y2, f32 t) {
  f32 m0;
  f32 m1;
  f32 t_sq;
  f32 t_cb;
  f32 h0;
  f32 h1;
  f32 h2;
  f32 h3;

  m0 = (y1 - m) / 2.0;
  m1 = (y2 - y0) / 2.0;

  t_sq = t * t;
  t_cb = t * t_sq;

  h0 = 2.0 * t_cb - 3.0 * t_sq + 1.0;
  h1 = t_cb - 2.0 * t_sq + t;
  h2 = (t_cb * -2.0) + (t_sq * 3.0);
  h3 = t_cb - t_sq;

  return h0 * y0 + h1 * m0 + h2 * y1 + h3 * m1;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068a130
void NuQuatSlerpFast(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
  f32 dot =
      from->x * to->x + from->y * to->y + from->z * to->z + from->w * to->w;
  NUQUAT negative;
  NUQUAT *target;
  if (dot < 0.0f) {
    dot = -dot;
    target = &negative;
    target->x = -to->x;
    target->y = -to->y;
    target->z = -to->z;
    target->w = -to->w;
  } else {
    target = to;
  }
  if (dot > 0.8500000238418579) {
    f32 inverse_t = 1.0f - t;
    out->x = from->x * inverse_t + target->x * t;
    out->y = from->y * inverse_t + target->y * t;
    out->z = from->z * inverse_t + target->z * t;
    out->w = from->w * inverse_t + target->w * t;
    NuQuatNormalise(out, out);
  } else {
    f32 a;
    f32 b;
    f32 angle;
    f32 inverse_sine;
    f32 u;
    f32 v;
    f32 sin_u;
    f32 sin_v;
    f32 from_factor;
    f32 to_factor;
    dot = dot < 0.9950000047683716 ? dot : 0.995f;
    a = 2.2184808254241943 + (dot * 0.223403662443161) * dot;
    b = dot * 2.4418842792510986;
    angle = 1.5707963705062866 + (NuFsqrt(a - b) - NuFsqrt(a + b)) +
            dot * 0.6391287446022034;
    inverse_sine = 1.0f / NuFsqrt(1.0f - dot * dot);
    u = (1.0f - t) * angle - 1.5707963705062866;
    u = u * u;
    v = t * angle - 1.5707963705062866;
    v = v * v;
    sin_u = 0.9999999403953552 +
            (((u * 2.3154014343163e-05 - 0.0013853708514943719) * u +
              0.04166358336806297) *
                 u -
             0.4999990463256836) *
                u;
    sin_v = 0.9999999403953552 +
            (((v * 2.3154014343163e-05 - 0.0013853708514943719) * v +
              0.04166358336806297) *
                 v -
             0.4999990463256836) *
                v;
    from_factor = sin_u * inverse_sine;
    to_factor = sin_v * inverse_sine;
    out->x = from->x * from_factor + target->x * to_factor;
    out->y = from->y * from_factor + target->y * to_factor;
    out->z = from->z * from_factor + target->z * to_factor;
    out->w = from->w * from_factor + target->w * to_factor;
  }
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068aa90
i32 NuPtInPolyXY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
  if ((t1->x - t0->x) * (pnt->y - t1->y) - (pnt->x - t1->x) * (t1->y - t0->y) <=
          0.0f &&
      (t2->x - t1->x) * (pnt->y - t2->y) - (pnt->x - t2->x) * (t2->y - t1->y) <=
          0.0f &&
      (t0->x - t2->x) * (pnt->y - t0->y) - (pnt->x - t0->x) * (t0->y - t2->y) <=
          0.0f) {
    if ((t0->x != t1->x || t0->y != t1->y) &&
        (t0->x != t2->x || t0->y != t2->y) &&
        (t1->x != t2->x || t1->y != t2->y)) {
      return 1;
    }
  }

  return 0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068ab80
i32 NuPtInPolyYX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
  if ((t1->y - t0->y) * (pnt->x - t1->x) -
              ((pnt->y - t1->y) * (t1->x - t0->x)) <=
          0.0f &&
      (t2->y - t1->y) * (pnt->x - t2->x) - (pnt->y - t2->y) * (t2->x - t1->x) <=
          0.0f &&
      (t0->y - t2->y) * (pnt->x - t0->x) - (pnt->y - t0->y) * (t0->x - t2->x) <=
          0.0f) {
    if ((t0->y != t1->y || t0->x != t1->x) &&
        (t0->y != t2->y || t0->x != t2->x) &&
        (t1->y != t2->y || t1->x != t2->x)) {
      return 1;
    }
  }

  return 0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068ac70
i32 NuPtInPolyXZ(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
  if ((t1->x - t0->x) * (pnt->z - t1->z) - (pnt->x - t1->x) * (t1->z - t0->z) <=
          0.0f &&
      (t2->x - t1->x) * (pnt->z - t2->z) - (pnt->x - t2->x) * (t2->z - t1->z) <=
          0.0f &&
      (t0->x - t2->x) * (pnt->z - t0->z) - (pnt->x - t0->x) * (t0->z - t2->z) <=
          0.0f) {
    if ((t0->x != t1->x || t0->z != t1->z) &&
        (t0->x != t2->x || t0->z != t2->z) &&
        (t1->x != t2->x || t1->z != t2->z)) {
      return 1;
    }
  }

  return 0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068ad60
i32 NuPtInPolyZX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
  if ((t1->z - t0->z) * (pnt->x - t1->x) -
              ((pnt->z - t1->z) * (t1->x - t0->x)) <=
          0.0f &&
      (t2->z - t1->z) * (pnt->x - t2->x) - (pnt->z - t2->z) * (t2->x - t1->x) <=
          0.0f &&
      (t0->z - t2->z) * (pnt->x - t0->x) - (pnt->z - t0->z) * (t0->x - t2->x) <=
          0.0f) {
    if ((t0->z != t1->z || t0->x != t1->x) &&
        (t0->z != t2->z || t0->x != t2->x) &&
        (t1->z != t2->z || t1->x != t2->x)) {
      return 1;
    }
  }

  return 0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068ae50
i32 NuPtInPolyYZ(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
  if ((t1->y - t0->y) * (pnt->z - t1->z) - (pnt->y - t1->y) * (t1->z - t0->z) <=
          0.0f &&
      (t2->y - t1->y) * (pnt->z - t2->z) - (pnt->y - t2->y) * (t2->z - t1->z) <=
          0.0f &&
      (t0->y - t2->y) * (pnt->z - t0->z) - (pnt->y - t0->y) * (t0->z - t2->z) <=
          0.0f) {
    if ((t0->y != t1->y || t0->z != t1->z) &&
        (t0->y != t2->y || t0->z != t2->z) &&
        (t1->y != t2->y || t1->z != t2->z)) {
      return 1;
    }
  }

  return 0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068af50
i32 NuPtInPolyZY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2) {
  if ((t1->z - t0->z) * (pnt->y - t1->y) -
              ((pnt->z - t1->z) * (t1->y - t0->y)) <=
          0.0f &&
      (t2->z - t1->z) * (pnt->y - t2->y) - (pnt->z - t2->z) * (t2->y - t1->y) <=
          0.0f &&
      (t0->z - t2->z) * (pnt->y - t0->y) - (pnt->z - t0->z) * (t0->y - t2->y) <=
          0.0f) {
    if ((t0->z != t1->z || t0->y != t1->y) &&
        (t0->z != t2->z || t0->y != t2->y) &&
        (t1->z != t2->z || t1->y != t2->y)) {
      return 1;
    }
  }

  return 0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068b050
i32 NuPlnPlnIntersect(NUPLANE *first, NUPLANE *second, NUVEC *point,
                      NUVEC *direction) {
  f32 cross_y = (first->c * second->a) - (first->a * second->c);
  f32 cross_z = first->a * second->b - first->b * second->a;
  NUVEC normal;
  normal.x = (first->b * second->c) - first->c * second->b;
  normal.y = cross_y;
  normal.z = cross_z;
  NuVecNorm(&normal, &normal);
  *direction = normal;
  normal.x = NumathIncludesFabs(normal.x);
  normal.y = NumathIncludesFabs(normal.y);
  normal.z = NumathIncludesFabs(normal.z);
  if (normal.z >= normal.x && normal.z >= normal.y) {
    if (NumathIncludesFabs(second->a) < 0.0001f) {
      point->y = (first->d * second->a / first->a - second->d) /
                 (-second->a * first->b / first->a + second->b);
      point->x = (-first->d - first->b * point->y) / first->a;
      point->z = 0.0f;
    } else {
      point->y = (second->d * first->a / second->a - first->d) /
                 (-first->a * second->b / second->a + first->b);
      point->x = (-second->d - second->b * point->y) / second->a;
      point->z = 0.0f;
    }
  } else if (normal.y >= normal.x && normal.y >= normal.z) {
    if (NumathIncludesFabs(second->a) < 0.0001f) {
      point->z = (first->d * second->a / first->a - second->d) /
                 (-second->a * first->c / first->a + second->c);
      point->x = (-first->d - first->c * point->z) / first->a;
      point->y = 0.0f;
    } else {
      point->z = (second->d * first->a / second->a - first->d) /
                 (-first->a * second->c / second->a + first->c);
      point->x = (-second->d - second->c * point->z) / second->a;
      point->y = 0.0f;
    }
  } else {
    if (NumathIncludesFabs(second->b) < 0.0001f) {
      point->z = (first->d * second->b / first->b - second->d) /
                 (-second->b * first->c / first->b + second->c);
      point->y = (-first->d - first->c * point->z) / first->b;
      point->x = 0.0f;
    } else {
      point->z = (second->d * first->b / second->b - first->d) /
                 (-first->b * second->c / second->b + first->c);
      point->y = (-second->d - second->c * point->z) / second->b;
      point->x = 0.0f;
    }
  }
  // The original evaluates this residual but returns zero on both paths.
  if (first->a * point->x + first->b * point->y + first->c * point->z +
          first->d >
      0.0001f) {
    return 0;
  }
  return 0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068b350
i32 NuPointRelToBoundingBox(NUVEC *point, NUVEC *maximum, NUVEC *minimum) {
  i32 result = 0;
  if (point->x >= maximum->x) {
    result |= 1;
  } else if (point->x <= minimum->x) {
    result |= 8;
  }
  if (point->y >= maximum->y) {
    result |= 2;
  } else if (point->y <= minimum->y) {
    result |= 16;
  }
  if (point->z >= maximum->z) {
    result |= 4;
  } else if (point->z <= minimum->z) {
    result |= 32;
  }
  return result;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068b3e0
void NuClipXPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane) {
  f32 delta;
  if (plane != NULL) {
    out->x = *plane;
  } else {
    out->x = 0.0f;
  }
  delta = out->x - point->x;
  out->y = point->y + (direction->y * delta) / direction->x;
  out->z = point->z + (direction->z * delta) / direction->x;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068b430
void NuClipYPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane) {
  f32 delta;
  if (plane != NULL) {
    out->y = *plane;
  } else {
    out->y = 0.0f;
  }
  delta = out->y - point->y;
  out->x = point->x + (direction->x * delta) / direction->y;
  out->z = point->z + (direction->z * delta) / direction->y;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068b480
void NuClipZPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane) {
  f32 delta;
  if (plane != NULL) {
    out->z = *plane;
  } else {
    out->z = 0.0f;
  }
  delta = out->z - point->z;
  out->x = point->x + (direction->x * delta) / direction->z;
  out->y = point->y + (direction->y * delta) / direction->z;
}

// FUNCTION: LEGOBATMAN 0x0068b4d0
void NuRandSeed(unsigned int seed) { fseed = seed; }

// FUNCTION: LEGOBATMAN 0x0068b4e0
unsigned int NuRandGetSeed(void) { return fseed; }

// FUNCTION: LEGOBATMAN 0x0068b4f0
float NuRandFloatSeeded(unsigned int *seed) {
  unsigned int bits;
  *seed = *seed * 0x19660d + 0x3c6ef35f;
  bits = (*seed & 0x7fffff) | 0x3f800000;
  return *(float *)&bits - 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0068b530
float NuRandFloat(void) {
  unsigned int bits;
  fseed = fseed * 0x19660d + 0x3c6ef35f;
  bits = (fseed & 0x7fffff) | 0x3f800000;
  return *(float *)&bits - 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0068b570
unsigned int NuRandIntSeeded(unsigned int *seed) {
  *seed = *seed * 0x19660d + 0x3c6ef35f;
  return *seed;
}

// FUNCTION: LEGOBATMAN 0x0068b590
unsigned int NuRandInt(void) {
  fseed = fseed * 0x19660d + 0x3c6ef35f;
  return fseed;
}

// GLOBAL: LEGOBATMAN 0x0096962c
extern int qseed;

// FUNCTION: LEGOBATMAN 0x0068b5b0
int qrand(void) {
  qseed = qseed * 0x24cd + 1 & 0xffff;
  return qseed;
}

typedef struct NURAND {
  int value;
} NURAND;

// GLOBAL: LEGOBATMAN 0x00969730
extern NURAND global_rand;

// FUNCTION: LEGOBATMAN 0x0068b5d0
void NuRandSetSeed(NURAND *rand, int seed) {
  if (rand == 0)
    rand = &global_rand;
  rand->value = seed;
}

// FUNCTION: LEGOBATMAN 0x0068b5f0
int NuRand(NURAND *rand) {
  if (rand != 0) {
    if (rand->value == 0)
      rand->value = 1;
  } else {
    rand = &global_rand;
  }
  int x = rand->value ^ 0x075bd924;
  rand->value = x * 0x41a7 - (x / 0x1f31d) * 0x7fffffff;
  if (rand->value < 0)
    rand->value += 0x7fffffff;
  rand->value ^= 0x075bd924;
  return rand->value;
}

// FUNCTION: LEGOBATMAN 0x0068b650
float NuFloatRand(NURAND *rand) { return NuRand(rand) / 2.1474836e+09f; }

// FUNCTION: LEGOBATMAN 0x00684190
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00684480
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m) {
  f32 y = v->x * m->m01 + v->y * m->m11 + v->z * m->m21 + m->m31;
  f32 z = v->x * m->m02 + v->y * m->m12 + v->z * m->m22 + m->m32;
  out->x = v->x * m->m00 + v->y * m->m10 + v->z * m->m20 + m->m30;
  out->y = y;
  out->z = z;
}

// FUNCTION: LEGOBATMAN 0x00684650
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m) {
  f32 y = v->x * m->m01 + v->y * m->m11 + v->z * m->m21;
  f32 z = v->x * m->m02 + v->y * m->m12 + v->z * m->m22;
  out->x = v->x * m->m00 + v->y * m->m10 + v->z * m->m20;
  out->y = y;
  out->z = z;
}

// STUB: LEGOBATMAN 0x006849f0
// 100/100 bytes but the v->y line multiplies v0->z from memory instead of
// loading it first; operand/temp order not found.
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a) {
  f32 c = NuSinApprox(a + 0x4000);
  f32 s = NuSinApprox(a);
  f32 y = v0->y;
  v->x = v0->x;
  v->y = y * c - v0->z * s;
  v->z = y * s + v0->z * c;
}

// FUNCTION: LEGOBATMAN 0x00684a60
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a) {
  f32 c = NuSinApprox(a + 0x4000);
  f32 s = NuSinApprox(a);
  f32 x = v0->x;
  v->x = x * c + v0->z * s;
  v->y = v0->y;
  v->z = v0->z * c - x * s;
}

// FUNCTION: LEGOBATMAN 0x0068a6a0
void NuPlnEqn(nuplane_s *out, nuvec_s *pnt0, nuvec_s *pnt1, nuvec_s *pnt2) {
  nuvec_s v1;
  nuvec_s v2;
  nuvec_s normal;
  NuVecSub(&v1, pnt1, pnt0);
  NuVecSub(&v2, pnt2, pnt0);
  normal.x = v1.y * v2.z - v1.z * v2.y;
  normal.y = v1.z * v2.x - v1.x * v2.z;
  normal.z = v1.x * v2.y - v1.y * v2.x;
  NuVecNorm((nuvec_s *)out, &normal);
  out->d = -(out->a * pnt0->x + out->b * pnt0->y + out->c * pnt0->z);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nuvec_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_00684030(f32 a) { return NuASin(a); }

void NuVec4MtxTransformH(NUVEC4 *, const NUVEC4 *, const struct numtx_s *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068b7c0
extern "C" NUVEC NuBezierCubicPatchEvaluate(NUVEC *control, f32 u, f32 v) {
  u32 i;
  u32 j;
  f32 remaining_u = 1.0f - u;
  f32 remaining_v = 1.0f - v;
  f32 weights_u[4];
  f32 weights_v[4];
  NUVEC result;
  weights_u[0] = remaining_u * remaining_u * remaining_u;
  weights_u[1] = 3.0f * remaining_u * remaining_u * u;
  weights_u[2] = 3.0f * remaining_u * u * u;
  weights_u[3] = u * u * u;
  weights_v[0] = remaining_v * remaining_v * remaining_v;
  weights_v[1] = 3.0f * remaining_v * remaining_v * v;
  weights_v[2] = 3.0f * remaining_v * v * v;
  weights_v[3] = v * v * v;
  result.x = 0.0f;
  result.y = 0.0f;
  result.z = 0.0f;
  for (i = 0; i < sizeof(weights_u) / sizeof(weights_u[0]); ++i) {
    for (j = 0; j < sizeof(weights_v) / sizeof(weights_v[0]); ++j) {
      NuVecScaleAccum(&result, control + i + j * 4,
                      weights_u[i] * weights_v[j]);
    }
  }
  return result;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068da10
extern "C" f32 NuBez3EvaluateX(NUVEC4 *control, f32 t) {
  NUVEC4 powers;
  NUVEC4 coefficients;
  NUMTX basis = {-1.0f, 3.0f, -3.0f, 1.0f, 3.0f, -6.0f, 3.0f, 0.0f,
                 -3.0f, 3.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f};
  powers.x = t * t * t;
  powers.y = t * t;
  powers.z = t;
  powers.w = 1.0f;
  NuVec4MtxTransformH(&coefficients, control, &basis);
  return coefficients.x * powers.x + coefficients.w * powers.w +
         coefficients.y * powers.y + coefficients.z * powers.z;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068dd20
extern "C" f32 nugraph_blend(i32 interval, i32 degree, i32 *knots,
                             f32 parameter) {
  f32 result;
  if (degree == 1) {
    if ((f32)knots[interval] <= parameter &&
        parameter < (f32)knots[interval + 1]) {
      result = 1.0f;
    } else {
      result = 0.0f;
    }
  } else {
    if (knots[interval + degree - 1] == knots[interval] &&
        knots[interval + degree] == knots[interval + 1]) {
      result = 0.0f;
    } else if (knots[interval + degree - 1] == knots[interval]) {
      result = ((f32)knots[interval + degree] - parameter) /
               (f32)(knots[interval + degree] - knots[interval + 1]) *
               nugraph_blend(interval + 1, degree - 1, knots, parameter);
    } else if (knots[interval + degree] == knots[interval + 1]) {
      result = (parameter - (f32)knots[interval]) /
               (f32)(knots[interval + degree - 1] - knots[interval]) *
               nugraph_blend(interval, degree - 1, knots, parameter);
    } else {
      result = (parameter - (f32)knots[interval]) /
                   (f32)(knots[interval + degree - 1] - knots[interval]) *
                   nugraph_blend(interval, degree - 1, knots, parameter) +
               ((f32)knots[interval + degree] - parameter) /
                   (f32)(knots[interval + degree] - knots[interval + 1]) *
                   nugraph_blend(interval + 1, degree - 1, knots, parameter);
    }
  }
  return result;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068dec0
extern "C" void nugraph_compute_point(i32 *knots, i32 segment_count, i32 degree,
                                      f32 parameter, NUVEC *control_points,
                                      NUVEC *point) {
  i32 i;
  f32 weight;
  point->x = 0.0f;
  point->y = 0.0f;
  point->z = 0.0f;
  for (i = 0; i <= segment_count; ++i) {
    weight = nugraph_blend(i, degree, knots, parameter);
    point->x += control_points[i].x * weight;
    point->y += control_points[i].y * weight;
  }
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068df30
extern "C" void nugraph_compute_catmull_point(i32 segment_count, f32 parameter,
                                              NUVEC *control_points,
                                              NUVEC *point) {
  NUVEC first;
  NUVEC last;
  i32 segment;
  NUVEC *p0;
  NUVEC *p3;
  f32 start;
  f32 fraction;
  NUVEC *p1;
  NUVEC *p2;
  if (segment_count < 1) {
    return;
  }
  first.x =
      control_points[0].x + (control_points[0].x - control_points[1].x) * 0.1f;
  first.y =
      control_points[0].y + (control_points[0].y - control_points[1].y) * 0.1f;
  last.x =
      control_points[segment_count].x +
      (control_points[segment_count].x - control_points[segment_count - 1].x) *
          0.1f;
  last.y =
      control_points[segment_count].y +
      (control_points[segment_count].y - control_points[segment_count - 1].y) *
          0.1f;
  for (segment = 1; segment <= segment_count; ++segment) {
    if ((f32)segment / (f32)segment_count > parameter) {
      break;
    }
  }
  start = (f32)(segment - 1) / (f32)segment_count;
  fraction = parameter - start;
  fraction *= (f32)segment_count;
  if (segment == 1) {
    p0 = &first;
  } else {
    p0 = &control_points[segment - 2];
  }
  p1 = &control_points[segment - 1];
  p2 = &control_points[segment];
  if (segment >= segment_count) {
    p3 = &last;
  } else {
    p3 = &control_points[segment + 1];
  }
  point->x = 0.5f * (2.0f * p1->x + (p2->x - p0->x) * fraction +
                     (2.0f * p0->x - 5.0f * p1->x + 4.0f * p2->x - p3->x) *
                         (fraction * fraction) +
                     (3.0f * p1->x - p0->x - 3.0f * p2->x + p3->x) *
                         (fraction * fraction * fraction));
  point->y = 0.5f * (2.0f * p1->y + (p2->y - p0->y) * fraction +
                     (2.0f * p0->y - 5.0f * p1->y + 4.0f * p2->y - p3->y) *
                         (fraction * fraction) +
                     (3.0f * p1->y - p0->y - 3.0f * p2->y + p3->y) *
                         (fraction * fraction * fraction));
  point->z = 0.0f;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068e210
extern "C" void nugraph_compute_linear_point(i32 segment_count, f32 parameter,
                                             NUVEC *control_points,
                                             NUVEC *point) {
  i32 segment;
  f32 start;
  f32 fraction;
  for (segment = 1; segment <= segment_count; ++segment) {
    if ((f32)segment / (f32)segment_count > parameter) {
      break;
    }
  }
  start = (f32)(segment - 1) / (f32)segment_count;
  fraction = parameter - start;
  fraction *= (f32)segment_count;
  point->x =
      control_points[segment - 1].x +
      (control_points[segment].x - control_points[segment - 1].x) * fraction;
  point->y =
      control_points[segment - 1].y +
      (control_points[segment].y - control_points[segment - 1].y) * fraction;
  point->z = 0.0f;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068e3e0
extern "C" void nugraph_compute_intervals(i32 *knots, i32 segment_count,
                                          i32 degree) {
  i32 i;
  for (i = 0; i <= segment_count + degree; ++i) {
    if (i < degree) {
      knots[i] = 0;
    } else if (degree <= i && i <= segment_count) {
      knots[i] = i - degree + 1;
    } else if (i > segment_count) {
      knots[i] = segment_count - degree + 2;
    }
  }
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068e430
extern "C" void nugraph_bspline(i32 segment_count, i32 degree,
                                NUVEC *control_points, NUVEC *output,
                                i32 output_count) {
  i32 knots[18];
  f32 increment;
  f32 parameter;
  i32 i;
  NUVEC point;
  nugraph_compute_intervals(knots, segment_count, degree);
  increment = (f32)(segment_count - degree + 2) / (f32)(output_count - 1);
  parameter = 0.0f;
  for (i = 0; i < output_count - 1; ++i) {
    nugraph_compute_point(knots, segment_count, degree, parameter,
                          control_points, &point);
    output[i].x = point.x;
    output[i].y = point.y;
    output[i].z = point.z;
    parameter += increment;
  }
  output[output_count - 1].x = control_points[segment_count].x;
  output[output_count - 1].y = control_points[segment_count].y;
  output[output_count - 1].z = control_points[segment_count].z;
}
