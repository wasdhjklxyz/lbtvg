// nu2api/numath/numaths_unk.cpp: the TU after the nutrig_gen.cpp anchor
// (0x006900c0); NuVecMag is inlined into NuVecDist, so they share it.

#include "numath.h"

extern "C" f32 NuFsqrt(f32 f);

// Same-TU copy: NuVecDist only matches with this inlined, not hand-expanded.
static void NuVecSub(nuvec_s *v, nuvec_s *v0, nuvec_s *v1) {
  v->x = v0->x - v1->x;
  v->y = v0->y - v1->y;
  v->z = v0->z - v1->z;
}

// FUNCTION: LEGOBATMAN 0x006903d0
f32 NuVecMag(nuvec_s *v) {
  f32 sqr = v->x * v->x + v->y * v->y + v->z * v->z;
  return NuFsqrt(sqr);
}

// FUNCTION: LEGOBATMAN 0x00690410
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d) {
  nuvec_s dist;
  if (d) {
    NuVecSub(d, v0, v1);
    return NuVecMag(d);
  }
  NuVecSub(&dist, v0, v1);
  return NuVecMag(&dist);
}

#include <stddef.h>

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006904d0
f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d) {
  NUVEC dist;

  if (d != NULL) {
    d->x = v0->x - v1->x;
    d->y = 0.0f;
    d->z = v0->z - v1->z;
    return NuVecMag(d);
  } else {
    dist.x = v0->x - v1->x;
    dist.y = 0.0f;
    dist.z = v0->z - v1->z;
    return NuVecMag(&dist);
  }
}

static void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right) {
  f32 y;
  f32 z;

  y = (left->z * right->x) - (left->x * right->z);
  z = left->x * right->y - left->y * right->x;
  out->x = left->y * right->z - left->z * right->y;
  out->y = y;
  out->z = z;
}

static f32 NuMtxDet3(NUMTX *m) {
  return m->m00 * (m->m11 * m->m22 - m->m12 * m->m21) -
         m->m01 * (m->m10 * m->m22 - m->m12 * m->m20) +
         m->m02 * (m->m10 * m->m21 - m->m11 * m->m20);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690570
i32 NuLineLineIntersect(NUVEC *pnt0, NUVEC *v0, NUVEC *pnt1, NUVEC *v1, f32 *s,
                        f32 *t) {
  f32 *t_local = t;
  NUVEC cross;
  NUVEC *v0_local = v0;
  f32 len;
  f32 inv_len;
  NUMTX m;

  NuVecCross(&cross, v0_local, v1);
  len = NuVecMag(&cross);

  if (len == 0.0f) {
    inv_len = 0.0f;
  } else {
    inv_len = 1.0f / len;
  }

  inv_len *= inv_len;

  m.m00 = pnt1->x - pnt0->x;
  m.m01 = pnt1->y - pnt0->y;
  m.m02 = pnt1->z - pnt0->z;

  m.m10 = v1->x;
  m.m11 = v1->y;
  m.m12 = v1->z;

  m.m20 = cross.x;
  m.m21 = cross.y;
  m.m22 = cross.z;

  *s = NuMtxDet3(&m) * inv_len;

  m.m10 = v0_local->x;
  m.m11 = v0_local->y;
  m.m12 = v0_local->z;

  *t_local = NuMtxDet3(&m) * inv_len;

  if (inv_len != 0.0f) {
    return 1;
  }

  return 0;
}

void NuVecInvMtxRotateTranslate(NUVEC *out, NUVEC *v, NUMTX *m);
i32 NuPointRelToBoundingBox(NUVEC *point, NUVEC *maximum, NUVEC *minimum);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuClipXPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane);
void NuClipYPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane);
void NuClipZPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane);
// from saga-pc nu2api/numath_includes.cpp
// STUB: LEGOBATMAN 0x00690740
i32 BoundingBoxToLine(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix,
                      NUVEC *start, NUVEC *end, f32 expansion,
                      NUVEC *intersection) {
  NUVEC a;
  NUVEC direction;
  NUVEC hit;
  NUVEC lo;
  NUVEC hi;
  i32 ca;
  i32 cb;
  lo.x = minimum->x - expansion;
  lo.y = minimum->y - expansion;
  lo.z = minimum->z - expansion;
  hi.x = maximum->x + expansion;
  hi.y = maximum->y + expansion;
  hi.z = maximum->z + expansion;
  NuVecInvMtxRotateTranslate(&a, start, matrix);
  ca = NuPointRelToBoundingBox(&a, &hi, &lo);
  if (!ca && !intersection) {
    return 1;
  }
  NUVEC *e = end;
  NuVecInvMtxRotateTranslate(&hit, e, matrix);
  cb = NuPointRelToBoundingBox(&hit, &hi, &lo);
  if (!cb && !intersection) {
    return 1;
  }
  if (!ca && !cb) {
    if (intersection) {
      intersection->z = intersection->y = intersection->x = 0.0f;
    }
    return 1;
  }
  if (ca & cb) {
    return 0;
  }
  NuVecSub(&direction, &hit, &a);
  NuVecNorm(&direction, &direction);
  if (ca & 1) {
    NuClipXPlane(&hit, &a, &direction, &hi.x);
    if (hit.y < hi.y && hit.y > lo.y && hit.z < hi.z && hit.z > lo.z) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  } else if (ca & 8) {
    NuClipXPlane(&hit, &a, &direction, &lo.x);
    if (hit.y < hi.y && hit.y > lo.y && hit.z < hi.z && hit.z > lo.z) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  }
  if (ca & 2) {
    NuClipYPlane(&hit, &a, &direction, &hi.y);
    if (hit.x < hi.x && hit.x > lo.x && hit.z < hi.z && hit.z > lo.z) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  } else if (ca & 16) {
    NuClipYPlane(&hit, &a, &direction, &lo.y);
    if (hit.x < hi.x && hit.x > lo.x && hit.z < hi.z && hit.z > lo.z) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  }
  if (ca & 4) {
    NuClipZPlane(&hit, &a, &direction, &hi.z);
    if (hit.x < hi.x && hit.x > lo.x && hit.y < hi.y && hit.y > lo.y) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  } else if (ca & 32) {
    NuClipZPlane(&hit, &a, &direction, &lo.z);
    if (hit.x < hi.x && hit.x > lo.x && hit.y < hi.y && hit.y > lo.y) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  }
  return 0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690bc0
extern "C" i32 NuVecCompareTolerance(NUVEC *a, NUVEC *b, f32 tolerance) {
  NUVEC diff;
  NuVecSub(&diff, a, b);
  if (NuVecMag(&diff) > tolerance) {
    return 0;
  }
  return 1;
}

typedef i32 NUANG;

void NuMtxVecToEulerXYZ(NUVEC *, NUVEC *, NUANG *, NUANG *, NUANG *);

#include "./nutrig_unk.h"

i32 NuAtan2D(f32 dx, f32 dy);

// STUB: LEGOBATMAN 0x00690dc0
void NuMtxVecToEulerXYZ(NUVEC *XVec, NUVEC *ZVec, NUANG *x, NUANG *y,
                        NUANG *z) {
  NUVEC XVec2;
  NUVEC ZVec2;
  f32 sine, cosine;
  *z = NuAtan2D(XVec->y, XVec->x);
  sine = NuSinApprox(-*z);
  cosine = NuSinApprox(-*z + 0x4000);
  XVec2.x = XVec->x * cosine - XVec->y * sine;
  XVec2.y = XVec->x * sine + XVec->y * cosine;
  XVec2.z = XVec->z;
  sine = NuSinApprox(-*z);
  cosine = NuSinApprox(-*z + 0x4000);
  ZVec2.x = ZVec->x * cosine - ZVec->y * sine;
  ZVec2.y = ZVec->x * sine + ZVec->y * cosine;
  ZVec2.z = ZVec->z;
  *y = -NuAtan2D(XVec2.z, XVec2.x);
  sine = NuSinApprox(*y);
  cosine = NuSinApprox(*y + 0x4000);
  f32 rx = ZVec2.x * cosine - ZVec2.z * sine;
  f32 rz = ZVec2.x * sine + ZVec2.z * cosine;
  ZVec2.x = rx;
  ZVec2.z = rz;
  *x = -NuAtan2D(ZVec2.y, ZVec2.z);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690ee0
void NuMtxGetEulerXYZ(NUMTX *matrix, NUANG *x, NUANG *y, NUANG *z) {
  NUVEC x_vector;
  NUVEC z_vector;
  x_vector.x = matrix->m00;
  x_vector.y = matrix->m01;
  x_vector.z = matrix->m02;
  z_vector.x = matrix->m20;
  z_vector.y = matrix->m21;
  z_vector.z = matrix->m22;
  NuMtxVecToEulerXYZ(&x_vector, &z_vector, x, y, z);
}

typedef struct nuquat_s { // size 0x10
  f32 x;                  // 0x0
  f32 y;                  // 0x4
  f32 z;                  // 0x8
  f32 w;                  // 0xc
} NUQUAT;

i32 NuAtan2D(f32 dx, f32 dy);

i16 NuASin(f32);

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690f40
extern "C" void NuEulerXYZFromQuat(NUANG *x, NUANG *y, NUANG *z,
                                   NUQUAT *input) {
  NUQUAT q = *input;
  f32 sin_y = -2.0f * (q.x * q.z - q.w * q.y);
  if (sin_y < -1.0f) {
    sin_y = -1.0f;
  }
  if (sin_y > 1.0f) {
    sin_y = 1.0f;
  }

  *y = NuASin(sin_y);
  *x = NuAtan2D(2.0f * (q.y * q.z + q.w * q.x),
                q.w * q.w - q.x * q.x - q.y * q.y + q.z * q.z);
  *z = NuAtan2D(2.0f * (q.x * q.y + q.w * q.z),
                q.w * q.w + q.x * q.x - q.y * q.y - q.z * q.z);
}

#include "nuplane.h"

i32 NuPtInPolyXZ(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyZX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyYX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyXY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyZY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyYZ(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00691070
i32 NuPtInPoly(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2, NUPLANE *plane) {
  union {
    f32 value;
    u32 bits;
  } magnitude;

  f32 abs_a;
  f32 abs_b;
  f32 abs_c;
  magnitude.value = plane->a;
  magnitude.bits &= 0x7fffffff;
  abs_a = magnitude.value;
  magnitude.value = plane->b;
  magnitude.bits &= 0x7fffffff;
  abs_b = magnitude.value;
  magnitude.value = plane->c;
  magnitude.bits &= 0x7fffffff;
  abs_c = magnitude.value;
  if (abs_a > abs_b) {
    if (abs_a > abs_c) {
      if (plane->a <= 0.0f) {
        return NuPtInPolyYZ(pnt, t0, t1, t2);
      }
      return NuPtInPolyZY(pnt, t0, t1, t2);
    }
    if (plane->c <= 0.0f) {
      return NuPtInPolyXY(pnt, t0, t1, t2);
    }
    return NuPtInPolyYX(pnt, t0, t1, t2);
  }
  if (abs_b > abs_c) {
    if (plane->b <= 0.0f) {
      return NuPtInPolyZX(pnt, t0, t1, t2);
    }
    return NuPtInPolyXZ(pnt, t0, t1, t2);
  }
  if (plane->c <= 0.0f) {
    return NuPtInPolyXY(pnt, t0, t1, t2);
  }
  return NuPtInPolyYX(pnt, t0, t1, t2);
}

extern const f64 PCAtan2RadianScale;

void NuVecCross(NUVEC *dst, const NUVEC *a, const NUVEC *b);

f32 NuVecDot(NUVEC *a, NUVEC *b);

// from saga-pc nu2api/numath_includes.cpp
extern "C" f32 NuFsqrt(f32 f);

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);

void NuVecAdd(NUVEC *dst, const NUVEC *a, const NUVEC *b);

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);

// STUB: LEGOBATMAN 0x00691210
f32 NuLineSegToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point,
                              NUVEC *closest) {
  f32 length;
  f32 projection;
  f32 distance;
  NUVEC direction;
  NUVEC relative;
  NuVecSub(&direction, end, start);
  length = NuFsqrt(direction.y * direction.y + direction.x * direction.x +
                   direction.z * direction.z);
  if (length != 0.0f) {
    length = 1.0f / length;
  }
  {
    f32 s = length;
    f32 x = direction.x;
    direction.x = x * s;
    direction.y *= s;
    direction.z *= s;
  }
  NuVecSub(&relative, point, start);
  projection = relative.x * direction.x + relative.y * direction.y +
               relative.z * direction.z;
  if (projection <= 0.0f) {
    direction = *start;
  } else if (projection >= length) {
    direction = *end;
  } else {
    direction.x *= projection;
    direction.y *= projection;
    direction.z *= projection;
    direction.x += start->x;
    direction.y += start->y;
    direction.z += start->z;
  }
  distance = NuVecDistSqr(&direction, point, &relative);
  if (closest != NULL) {
    *closest = direction;
  }
  return distance;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006913f0
f32 NuInfiniteLineToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point,
                                   NUVEC *closest) {
  f32 length;
  f32 projection;
  f32 distance;
  NUVEC direction;
  NUVEC relative;
  NuVecSub(&direction, end, start);
  length = NuFsqrt(direction.y * direction.y + direction.x * direction.x +
                   direction.z * direction.z);
  length = 1.0f / length;
  direction.x *= length;
  direction.y *= length;
  direction.z *= length;
  NuVecSub(&relative, point, start);
  projection = relative.x * direction.x + relative.y * direction.y +
               relative.z * direction.z;
  direction.x *= projection;
  direction.y *= projection;
  direction.z *= projection;
  direction.x += start->x;
  direction.y += start->y;
  direction.z += start->z;
  distance = NuVecDistSqr(&direction, point, &relative);
  if (closest != NULL) {
    *closest = direction;
  }
  return distance;
}

// FUNCTION: LEGOBATMAN 0x00691540
f32 FUN_00691540(NUVEC *start, NUVEC *end, NUVEC *point) {
  return NuInfiniteLineToPointDistSqrEx(start, end, point, NULL);
}

// FUNCTION: LEGOBATMAN 0x00691560
extern "C" f32 NuLineToLineDist(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d) {
  NUVEC offset;
  NUVEC first;
  NUVEC second;
  NUVEC normal;
  f32 dot;
  NuVecSub(&offset, c, a);
  NuVecSub(&first, b, a);
  NuVecSub(&second, d, c);
  normal.x = first.y * second.z - first.z * second.y;
  normal.y = first.z * second.x - first.x * second.z;
  normal.z = first.x * second.y - first.y * second.x;
  dot = offset.x * normal.x + offset.y * normal.y + offset.z * normal.z;
  return dot / NuFsqrt(normal.x * normal.x + normal.y * normal.y +
                       normal.z * normal.z);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00691710
f32 NuAtan2(f32 x, f32 y) { return (f32)(NuAtan2D(x, y) * PCAtan2RadianScale); }

i32 NuPlnLine(NUPLANE *plane, NUVEC *s, NUVEC *e, NUVEC *out);

f32 NuLog10(f32 x);
f32 NuExp10(f32 x);
// FUNCTION: LEGOBATMAN 0x00691750
f32 NuPow(f32 x, f32 y) {
  if (x == 0.0f) {
    return 0.0f;
  }
  return NuExp10(NuLog10(x) * y);
}

// from saga-pc nu2api/numath_includes.cpp
// STUB: LEGOBATMAN 0x00691790
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar) {
  f32 Q = mtx->m22;
  *zNear = -mtx->m32 / Q;
  *zFar = (*zNear * Q) / (Q - 1.0f);
  *aspect = mtx->m11 / mtx->m00;
  f32 x = 1.0f;
  f32 y = x / mtx->m11;
  *fovy = NuAtan2(y, x) * 360.0f / (f32)3.141592653589793;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006919f0
extern "C" i32 NuPlnLine2(NUPLANE *plane, NUVEC *a, NUVEC *b, NUVEC *c,
                          NUVEC *start, NUVEC *end, NUVEC *out, f32 *distance,
                          f32 *fraction) {
  if (NuPlnLine(plane, start, end, out)) {
    if (NuPtInPoly(out, a, b, c, plane)) {
      if (distance != NULL || fraction != NULL) {
        f32 hit_distance;
        f32 line_length;
        NUVEC delta;
        NUVEC line;
        NuVecSub(&delta, out, start);
        hit_distance = NuVecMag(&delta);
        if (distance != NULL) {
          *distance = hit_distance;
        }
        if (fraction != NULL) {
          NuVecSub(&line, end, start);
          line_length = NuVecMag(&line);
          *fraction = hit_distance / line_length;
        }
      }
      return 1;
    }
  }
  return 0;
}
