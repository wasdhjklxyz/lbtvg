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

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00691710
f32 NuAtan2(f32 x, f32 y) { return (f32)(NuAtan2D(x, y) * PCAtan2RadianScale); }

i32 NuPlnLine(NUPLANE *plane, NUVEC *s, NUVEC *e, NUVEC *out);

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
