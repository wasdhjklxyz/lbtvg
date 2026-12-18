// gameapi/utilities_unk.cpp: placed by tools/new.py; file name unproven.
// One TU from 0x5adfa0 to 0x5b2cc0 (qrand, move, utilities and some
// gameobjects code): qrand is inlined into FloorTarget_Init.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/numath_types.h"
#include "gameapi_types.h"
#define NuFsign NuFsignStaticCopy
#include "../nu2api/numath/nuinline_unk.h"
#undef NuFsign
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005adfa0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005adfc0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005ae000
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005ae0a0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005ae0b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005ae0d0
static void NuMtxCopyInline(f32 *dst, f32 *src);

// GLOBAL: LEGOBATMAN 0x0095fd5c
i32 qseed = 0x3039;

// from saga legoapi/core/input/qrand.cpp
// FUNCTION: LEGOBATMAN 0x005ae160
i32 qrand(void) {
  qseed = qseed * 0x24cd + 1 & 0xffff;

  return qseed;
}

// FUNCTION: LEGOBATMAN 0x005ae180
i32 getqseed(void) { return qseed; }

typedef struct nurand_s NURAND;

// GLOBAL: LEGOBATMAN 0x0095fd58
extern i32 GAMERAND;

extern "C" void srand(unsigned int seed);
void NuRandSeed(unsigned int seed);
void DebrisSetSeed(i32 seed);
void NuRandSetSeed(NURAND *rand, int seed);
void NuPartSetSeed(i32 seed);

// from saga legoapi/misc/utilities.cpp (srand48 on PC is srand)
// FUNCTION: LEGOBATMAN 0x005ae190
void ResetSeeds(void) {
  srand(0);
  qseed = 0x3039;
  GAMERAND = 0x1f3ad27f;
  NuRandSeed(0);
  DebrisSetSeed(0);
  NuRandSetSeed(NULL, 0);
  NuPartSetSeed(0);
}

// from saga legoapi/characters/motion/move.cpp
// FUNCTION: LEGOBATMAN 0x005ae1d0
float SeekLinearF(float current, float target, float step) {
  if (current > target) {
    current -= step;
    if (current < target) {
      current = target;
    }
  } else if (current < target) {
    current += step;
    if (current > target) {
      current = target;
    }
  }
  return current;
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x005ae240
f32 SeekValF(f32 current, f32 target, f32 rate) {
  rate = FRAMETIME * rate;
  if (rate > 1.0f)
    rate = 1.0f;
  rate = current + (target - current) * rate;
  return rate;
}

// FUNCTION: LEGOBATMAN 0x005ae280
void SeekVec(NUVEC *result, NUVEC *current, NUVEC *target, f32 rate) {
  rate = FRAMETIME * rate;
  if (rate > 1.0f)
    rate = 1.0f;
  result->x = current->x + (target->x - current->x) * rate;
  result->y = current->y + (target->y - current->y) * rate;
  result->z = current->z + (target->z - current->z) * rate;
}

// GLOBAL: LEGOBATMAN 0x00ab0568
i16 temp_yrot;

i32 NuAtan2D(f32 dx, f32 dy);

// GLOBAL: LEGOBATMAN 0x00aa0558
i32 i_temp_xrot;

extern "C" f32 NuFsqrt(f32 f);

// Batman keeps these as i_temp_xrot, temp_zrot, temp_xrot; saga-pc's TCS order
// is x then z, so pairing its names by address is off by a slot.
// GLOBAL: LEGOBATMAN 0x00aa0560
i16 temp_xrot;

void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);

// GLOBAL: LEGOBATMAN 0x00aa055c
i16 temp_zrot;

// FUNCTION: LEGOBATMAN 0x005ae2e0
void CapVec(nuvec_s *input, float maximum, nuvec_s *output) {
  f32 length_squared =
      input->x * input->x + input->y * input->y + input->z * input->z;
  if (length_squared > maximum * maximum) {
    f32 factor = maximum / NuFsqrt(length_squared);
    output->x *= factor;
    output->y *= factor;
    output->z *= factor;
  }
}

// FUNCTION: LEGOBATMAN 0x005ae370
i32 SphereSphereOverlap(NUVEC *a, f32 radius_a, NUVEC *b, f32 radius_b) {
  f32 x = b->x - a->x;
  f32 y = b->y - a->y;
  f32 z = b->z - a->z;
  f32 radius = radius_b + radius_a;
  return x * x + y * y + z * z <= radius * radius;
}

// FUNCTION: LEGOBATMAN 0x005ae3e0
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float y_radius_a, nuvec_s *position_b,
                              float radius_b, float y_radius_b) {
  f32 dx = position_b->x - position_a->x;
  f32 dz = position_b->z - position_a->z;
  f32 dy = position_b->y - position_a->y;
  if (radius_a != y_radius_a || radius_b != y_radius_b) {
    dy *= (radius_b + radius_a) / (y_radius_b + y_radius_a);
  }
  f32 radius = radius_b + radius_a;
  return dx * dx + dy * dy + dz * dz <= radius * radius;
}

void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x005ae490
i32 OnOrInsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *plane_normal,
                    nuvec_s *corrected_point, float normal_offset,
                    float *distance_out) {
  NUVEC test_point;
  if (normal_offset == 0.0f) {
    test_point = *point;
  } else {
    NuVecScale(&test_point, plane_normal, normal_offset);
    NuVecAdd(&test_point, &test_point, point);
  }

  f32 distance = (test_point.x - plane_point->x) * plane_normal->x +
                 (test_point.y - plane_point->y) * plane_normal->y +
                 (test_point.z - plane_point->z) * plane_normal->z;
  if (distance_out != NULL) {
    *distance_out = distance;
  }
  if (distance <= 0.0f) {
    if (corrected_point != NULL) {
      NuVecScale(corrected_point, plane_normal, -(distance - 0.5f));
      NuVecAdd(corrected_point, corrected_point, point);
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ae580
i32 OnOrOutsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *normal) {
  return (point->x - plane_point->x) * normal->x +
             (point->y - plane_point->y) * normal->y +
             (point->z - plane_point->z) * normal->z >=
         0.0f;
}

// FUNCTION: LEGOBATMAN 0x005ae5c0
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation) {
  u16 x_angle = NuAtan2D(normal->z, normal->y);
  if (x_rotation != 0) {
    *x_rotation = x_angle;
  }
  temp_xrot = x_angle;

  NUVEC rotated;
  NuVecRotateX(&rotated, normal, -(i32)x_angle);
  u16 z_angle = NuAtan2D(rotated.x, rotated.y);
  if (z_rotation != 0) {
    *z_rotation = -z_angle;
  }
  temp_zrot = -z_angle;
}

// name is a Mac pairing hint (order): verify
// from saga legoapi/misc/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005ae640
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation) {
  temp_yrot = NuAtan2D(direction->x, direction->z);
  if (y_rotation != NULL)
    *y_rotation = temp_yrot;
  i_temp_xrot = -NuAtan2D(direction->y, NuFsqrt(direction->x * direction->x +
                                                direction->z * direction->z));
  temp_xrot = i_temp_xrot;
  if (x_rotation != NULL)
    *x_rotation = temp_xrot;
}

void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x005ae6c0
void GetRotationAngles(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation) {
  NUVEC rotated;
  NUVEC copy = *direction;
  u16 y_angle = -NuAtan2D(copy.z, copy.x);
  NuVecRotateY(&rotated, &copy, -static_cast<i32>(static_cast<u16>(y_angle)));
  *x_rotation = -NuAtan2D(rotated.x, rotated.y);
  *y_rotation = y_angle;
}

// from saga legoapi/misc/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005ae740
i32 RotDiff(u16 current, u16 target) {
  i32 difference = static_cast<u32>(target) - static_cast<u32>(current);
  if (difference > 0x8000) {
    difference -= 0x10000;
  } else if (difference < -0x8000) {
    difference += 0x10000;
  }
  return difference;
}

// FUNCTION: LEGOBATMAN 0x005ae770
u16 SeekRot(u16 current, u16 target, f32 rate) {
  rate = FRAMETIME * rate;
  if (rate > 1.0f)
    rate = 1.0f;
  return (u16)(current + RotDiff(current, target) * rate);
}

// FUNCTION: LEGOBATMAN 0x005ae800
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference) {
  if (target == current)
    return target;
  i32 step = (i32)(rate * FRAMETIME);
  if (step == 0)
    return current;
  i32 diff = RotDiff(current, target);
  if (difference != NULL)
    *difference = diff;
  if (diff > 0) {
    if (diff <= step)
      return target;
    return current + step;
  }
  if (diff >= -step)
    return target;
  return current - step;
}

// FUNCTION: LEGOBATMAN 0x005ae880
u16 TurnRotClockwise(u16 current, u16 target, i32 rate) {
  if (target == current)
    return target;
  rate = abs(rate);
  i32 step = (i32)(rate * FRAMETIME);
  if (step == 0)
    return current;
  i32 from = current;
  i32 to = target;
  if (to < from)
    to += 0x10000;
  if (to - from > step)
    return from + step;
  return to;
}

// FUNCTION: LEGOBATMAN 0x005ae8e0
u16 TurnRotAntiClockwise(u16 current, u16 target, i32 rate) {
  if (target == current)
    return target;
  rate = abs(rate);
  i32 step = (i32)(rate * FRAMETIME);
  if (step == 0)
    return current;
  i32 from = current;
  i32 to = target;
  if (from < to)
    to -= 0x10000;
  if (abs(to - from) <= step)
    return to;
  return from - step;
}

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

// FUNCTION: LEGOBATMAN 0x005ae950
f32 PushingTowardsAngle(u16 input_angle, u16 direction) {
  NUVEC input, target;
  NuVecRotateY(&input, &v001, input_angle);
  NuVecRotateY(&target, &v001, direction);
  return input.x * target.x + input.z * target.z;
}

// FUNCTION: LEGOBATMAN 0x005ae9a0
void AnglesBetweenPoints(nuvec_s *from, nuvec_s *to, u16 *vertical,
                         u16 *horizontal) {
  f32 x = to->x - from->x;
  f32 y = to->y - from->y;
  f32 z = to->z - from->z;
  *vertical = NuAtan2D(y, NuFsqrt(x * x + z * z));
  *horizontal = NuAtan2D(x, z);
}

// GLOBAL: LEGOBATMAN 0x0095fd14
extern nuvec_s v100;

void NuVecCross(nuvec_s *v, nuvec_s *v0, nuvec_s *v1);

// FUNCTION: LEGOBATMAN 0x005aea20
i32 RotatingSameDirection(u16 a, u16 b, u16 c) {
  NUVEC va = v100;
  NuVecRotateY(&va, &va, a);
  NUVEC vb = v100;
  NuVecRotateY(&vb, &vb, b);
  NUVEC cross_b;
  NuVecCross(&cross_b, &va, &vb);
  NUVEC vc = v100;
  NuVecRotateY(&vc, &vc, c);
  NUVEC cross_c;
  NuVecCross(&cross_c, &va, &vc);
  return (cross_b.y < 0.0f && cross_c.y < 0.0f) ||
         (cross_b.y >= 0.0f && cross_c.y >= 0.0f);
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAddScale(nuvec_s *v, nuvec_s *v0, nuvec_s *v1, f32 k);

// FUNCTION: LEGOBATMAN 0x005aeb30
void CalculateInterceptVector(NUVEC *origin, NUVEC *target, NUVEC *velocity,
                              f32 speed, NUVEC *direction, NUVEC *intercept) {
  NUVEC prediction = *target;
  for (i32 i = 0; i < 3; i++) {
    NuVecSub(direction, &prediction, origin);
    f32 distance = NuVecMag(direction);
    NuVecAddScale(&prediction, target, velocity, NuFdiv(distance, speed));
  }
  NuVecSub(direction, &prediction, origin);
  if (intercept != NULL)
    *intercept = prediction;
}

void NuMtxRotateX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxRotateZ(numtx_s *m, i32 a);

// FUNCTION: LEGOBATMAN 0x005aec10
void RotateGameMatrix(numtx_s *matrix, i32 order, u16 x, u16 y, u16 z) {
  switch (order) {
  case 0:
    if (x != 0)
      NuMtxRotateX(matrix, x);
    if (y != 0)
      NuMtxRotateY(matrix, y);
    if (z != 0)
      NuMtxRotateZ(matrix, z);
    break;
  case 1:
    if (y != 0)
      NuMtxRotateY(matrix, y);
    if (x != 0)
      NuMtxRotateX(matrix, x);
    if (z != 0)
      NuMtxRotateZ(matrix, z);
    break;
  case 2:
    if (y != 0)
      NuMtxRotateY(matrix, y);
    if (z != 0)
      NuMtxRotateZ(matrix, z);
    if (x != 0)
      NuMtxRotateX(matrix, x);
    break;
  case 3:
    if (z != 0)
      NuMtxRotateZ(matrix, z);
    if (x != 0)
      NuMtxRotateX(matrix, x);
    if (y != 0)
      NuMtxRotateY(matrix, y);
    break;
  }
}

// Saga's name; the Mac target is the static MatrixReflection_CanOverride(),
// which takes no arguments.
// GLOBAL: LEGOBATMAN 0x00ab0580
i32 (*MatrixReflection_CanOverrideFn)(void);

// FUNCTION: LEGOBATMAN 0x005aed70
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result) {
  switch (axis) {
  case 1:
    *result = *matrix;
    result->m00 = -result->m00;
    result->m10 = -result->m10;
    result->m20 = -result->m20;
    result->m30 = plane - (result->m30 - plane);
    return 1;
  case 2:
    if (override_plane != 2000000.0f &&
        (MatrixReflection_CanOverrideFn == NULL ||
         MatrixReflection_CanOverrideFn() != 0)) {
      plane = override_plane;
    }
    *result = *matrix;
    result->m01 = -result->m01;
    result->m11 = -result->m11;
    result->m21 = -result->m21;
    result->m31 = plane - (result->m31 - plane);
    return 1;
  case 3:
    *result = *matrix;
    result->m02 = -result->m02;
    result->m12 = -result->m12;
    result->m22 = -result->m22;
    result->m32 = plane - (result->m32 - plane);
    return 1;
  default:
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005aee80
i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane,
                              numtx_s *result) {
  if (override_plane != 2000000.0f && (MatrixReflection_CanOverrideFn == NULL ||
                                       MatrixReflection_CanOverrideFn() != 0)) {
    plane = override_plane;
  }
  NuMtxCopyInline(&result->m00, &matrix->m00);
  result->m01 = -result->m01;
  result->m11 = -result->m11;
  result->m21 = -result->m21;
  result->m31 = plane - (result->m31 - plane);
  return 1;
}

float NuVecNorm(nuvec_s *out, nuvec_s *v);

// No caller found and no Mac counterpart: seeks the three rotation rows of
// `result` from `current` towards `target`, then renormalises them.
// FUNCTION: LEGOBATMAN 0x005aeef0
void SeekMtxUnk005aeef0(numtx_s *result, numtx_s *current, numtx_s *target,
                        f32 rate) {
  SeekVec((NUVEC *)&result->m00, (NUVEC *)&current->m00, (NUVEC *)&target->m00,
          rate);
  SeekVec((NUVEC *)&result->m10, (NUVEC *)&current->m10, (NUVEC *)&target->m10,
          rate);
  SeekVec((NUVEC *)&result->m20, (NUVEC *)&current->m20, (NUVEC *)&target->m20,
          rate);
  NuVecNorm((NUVEC *)&result->m00, (NUVEC *)&result->m00);
  NuVecNorm((NUVEC *)&result->m10, (NUVEC *)&result->m10);
  NuVecNorm((NUVEC *)&result->m20, (NUVEC *)&result->m20);
}

extern "C" {
void NuMtxToQuat(NUMTX *m, NUQUAT *q);
void NuQuatSlerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t);
void NuQuatToMtx(NUQUAT *quat, NUMTX *out);
}

// FUNCTION: LEGOBATMAN 0x005aef70
void QuatInterpolateRotationMatrix(NUMTX *result, NUMTX *first, NUMTX *second,
                                   f32 fraction) {
  NUQUAT a, b, interpolated;
  NuMtxToQuat(second, &b);
  NuMtxToQuat(first, &a);
  NuQuatSlerp(&interpolated, &a, &b, fraction);
  NuQuatToMtx(&interpolated, result);
}

struct CHARPLATFORM_s {
  nuhspecial_s special; // 0x00
  i16 object_id;        // 0x0c
  i16 platform_id;      // 0x0e
  GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
  i32 field_0x00;
  i32 platform_count;          // 0x04
  CHARPLATFORM_s platforms[1]; // 0x08
};

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x0095fd44
extern u32 LAYER_HOVERIGNORE;

extern "C" void PlatOnOff(i32 index, i32 enabled);
extern "C" f32 NewShadowEx(nuvec_s *position, f32 unk, f32 height_above,
                           f32 height_below, i32 terrain_mask);

// FUNCTION: LEGOBATMAN 0x005aefd0
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask) {
  i32 disabled_platforms[16];
  i32 disabled_platform_count = 0;

  if (object != 0) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    if (object->platform_id != -1)
      disabled_platforms[disabled_platform_count++] = object->platform_id;

    if (world != 0 && world->char_platform_sys != 0 && VehicleArea == 0 &&
        (object->flags1fc & 0x80) == 0) {
      CHARPLATFORMSYS_s *system = world->char_platform_sys;
      for (i32 i = 0; i < system->platform_count; i++) {
        if (system->platforms[i].object != 0)
          disabled_platforms[disabled_platform_count++] =
              system->platforms[i].object->platform_id;
      }
    }

    for (i32 i = 0; i < disabled_platform_count; i++)
      PlatOnOff(disabled_platforms[i], 0);

    if (LAYER_HOVERIGNORE != 0xffffffff && object->p54->p24->fbc == 0.0f)
      terrain_mask &= ~LAYER_HOVERIGNORE;
  }

  f32 shadow_height =
      NewShadowEx(position, 0.0f, probe_height, probe_height, terrain_mask);

  if (object != 0 && object->platform_id != -1)
    PlatOnOff(object->platform_id, 1);
  for (i32 i = 0; i < disabled_platform_count; i++)
    PlatOnOff(disabled_platforms[i], 1);
  return shadow_height;
}

// The camera position is its matrix row 3 (+0x30).
#include "../nu2api/nu3d/nucamera.h"

// GLOBAL: LEGOBATMAN 0x00a96128
extern NUCAMERA *pNuCam;

// FUNCTION: LEGOBATMAN 0x005af110
f32 BlobShadowFade(NUVEC *position, f32 fade_start, f32 fade_end, f32 alpha) {
  if (alpha <= 0.0f) {
    return 0.0f;
  }

  NUVEC camera_delta;
  NuVecSub(&camera_delta, position, (NUVEC *)&pNuCam->mtx.m30);
  f32 distance_squared = camera_delta.x * camera_delta.x +
                         camera_delta.y * camera_delta.y +
                         camera_delta.z * camera_delta.z;

  if (distance_squared < fade_end * fade_end) {
    if (distance_squared > fade_start * fade_start) {
      f32 distance = NuFsqrt(distance_squared);
      return (1.0f - (distance - fade_start) / (fade_end - fade_start)) * alpha;
    }
    return alpha;
  }
  return 0.0f;
}

// from saga-pc legoapi/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005af1d0
static void SplinePointAngles(nugspline_s *spline, i32 index, i32 looping,
                              u16 *pitch, u16 *angle) {
  NUVEC *current;
  NUVEC *previous;
  NUVEC *next;
  i32 previous_index;
  i32 next_index;
  f32 dx;
  f32 dy;
  f32 dz;

  if (pitch == NULL && angle == NULL) {
    return;
  }
  dx = dy = dz = 0.0f;
  current = &spline->pts[index];
  previous = NULL;
  previous_index = index - 1;
  if (previous_index < 0 && looping) {
    previous = &spline->pts[spline->length - 1];
  } else if (previous_index >= 0) {
    previous = &spline->pts[previous_index];
  }
  if (previous != NULL) {
    dx += current->x - previous->x;
    dy += current->y - previous->y;
    dz += current->z - previous->z;
  }
  next = NULL;
  next_index = index + 1;
  if (next_index >= spline->length && looping) {
    next = spline->pts;
  } else if (next_index < spline->length) {
    next = &spline->pts[next_index];
  }
  if (next != NULL) {
    dx += next->x - current->x;
    dy += next->y - current->y;
    dz += next->z - current->z;
  }
  if (pitch != NULL) {
    *pitch = NuAtan2D(dy, NuFsqrt(dx * dx + dz * dz));
  }
  if (angle != NULL) {
    *angle = NuAtan2D(dx, dz);
  }
}

// from saga-pc legoapi/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005af300
void PointAlongSpline(nugspline_s *spline, f32 along, NUVEC *position,
                      u16 *angle, u16 *pitch, i32 looping) {
  u32 extent;
  u32 fixed;
  i32 index;
  i32 next_index;
  NUVEC *current;
  NUVEC *next;
  f32 fraction;
  u16 next_angle;
  u16 next_pitch;

  if (angle != NULL) {
    *angle = 0;
  }
  if (pitch != NULL) {
    *pitch = 0;
  }
  if (spline == NULL) {
    return;
  }
  if (along > 1.0f) {
    along = 1.0f;
  } else if (along < 0.0f) {
    along = 0.0f;
  }

  if (looping) {
    extent = (u32)spline->length << 16;
  } else {
    extent = (u32)(spline->length - 1) << 16;
  }
  fixed = (u32)(i32)((f32)extent * along);
  index = (i32)(fixed >> 16);
  current = &spline->pts[index];
  *position = *current;
  SplinePointAngles(spline, index, looping, pitch, angle);
  next_index = index + 1;
  if (next_index >= spline->length) {
    if (!looping) {
      return;
    }
    next_index = 0;
  } else if (next_index < 0) {
    return;
  }
  fixed &= 0xffff;
  if (fixed == 0) {
    return;
  }

  next = &spline->pts[next_index];
  fraction = fixed * (1.0f / 65536.0f);
  position->x += (next->x - current->x) * fraction;
  position->y += (next->y - current->y) * fraction;
  position->z += (next->z - current->z) * fraction;
  SplinePointAngles(spline, next_index, looping,
                    pitch != NULL ? &next_pitch : NULL,
                    angle != NULL ? &next_angle : NULL);
  if (angle != NULL) {
    *angle += (i32)(RotDiff(*angle, next_angle) * fraction);
  }
  if (pitch != NULL) {
    *pitch += (i32)(RotDiff(*pitch, next_pitch) * fraction);
  }
}

// FUNCTION: LEGOBATMAN 0x005af530
f32 SplineLength(nugspline_s *spline, i32 closed) {
  if (spline == NULL)
    return 0.0f;
  if (spline->length < 2)
    return 0.0f;
  i32 segment_count = closed != 0 ? spline->length : spline->length - 1;
  f32 length = 0.0f;
  NUVEC *previous = spline->pts;
  for (i32 segment = 0; segment < segment_count; ++segment) {
    NUVEC *point =
        &spline->pts[segment == spline->length - 1 ? 0 : segment + 1];
    NUVEC difference;
    NuVecSub(&difference, point, previous);
    length += NuVecMag(&difference);
    previous = point;
  }
  return length;
}

// FUNCTION: LEGOBATMAN 0x005af5d0
i32 InsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1) {
  return (x - x0) * (z1 - z0) + (z - z0) * (x0 - x1) >= 0.0f;
}

// from saga-pc legoapi/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005af620
i32 LineCrossedXZ(f32 ax, f32 az, f32 bx, f32 bz, f32 cx, f32 cz, f32 dx,
                  f32 dz) {
  i32 result;
  if (!((bx - cx) * (dz - cz) + (bz - cz) * (cx - dx) >= 0.0f) &&
      (ax - cx) * (dz - cz) + (az - cz) * (cx - dx) >= 0.0f) {
    result = 1;
    if ((bx - ax) * (cz - az) + (bz - az) * (ax - cx) >= 0.0f &&
        (bx - dx) * (az - dz) + (bz - dz) * (dx - ax) >= 0.0f) {
      result = 2;
    }
  } else {
    result = 0;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x005af700
f32 RatioAlongLineXZ(nuvec_s *point, nuvec_s *start, nuvec_s *end) {
  f32 dx = end->x - start->x;
  f32 dz = end->z - start->z;
  u16 angle = -NuAtan2D(dx, dz);
  f32 sine = NuSinApprox(angle);
  f32 cosine = NuCosApprox(angle);
  f32 along = (point->z - start->z) * cosine - (point->x - start->x) * sine;
  if (along <= 0.0f)
    return 0.0f;
  f32 length = dz * cosine - dx * sine;
  if (along >= length)
    return 1.0f;
  return along / length;
}

// FUNCTION: LEGOBATMAN 0x005af7e0
f32 DistanceToLineXZ(NUVEC *position, NUVEC *first, NUVEC *second) {
  u16 angle = -NuAtan2D(second->x - first->x, second->z - first->z);
  return NuFabs((position->x - first->x) * NuCosApprox(angle) +
                (position->z - first->z) * NuSinApprox(angle));
}

// FUNCTION: LEGOBATMAN 0x005af870
f32 RatioBetweenEdgesXZ(nuvec_s *point, nuvec_s *edge_a0, nuvec_s *edge_a1,
                        nuvec_s *edge_b0, nuvec_s *edge_b1) {
  f32 distance_a = DistanceToLineXZ(point, edge_a0, edge_a1);
  f32 distance_b = DistanceToLineXZ(point, edge_b0, edge_b1);
  return distance_a / (distance_a + distance_b);
}

// from saga-pc legoapi/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005af8c0
i32 LineIntersectXY(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, NUVEC *first,
                    NUVEC *second) {
  f32 t_numerator =
      (d->x - c->x) * (a->y - c->y) - (d->y - c->y) * (a->x - c->x);
  f32 t_denominator =
      (d->y - c->y) * (b->x - a->x) - (d->x - c->x) * (b->y - a->y);
  f32 u_numerator =
      (b->x - a->x) * (a->y - c->y) - (b->y - a->y) * (a->x - c->x);
  f32 u_denominator =
      (d->y - c->y) * (b->x - a->x) - (d->x - c->x) * (b->y - a->y);
  f32 t;
  f32 u;

  if (t_numerator == 0.0f && t_denominator == 0.0f && u_numerator == 0.0f &&
      u_denominator == 0.0f) {
    return 0;
  }
  if (t_denominator == 0.0f || u_denominator == 0.0f) {
    return 0;
  }
  t = t_numerator / t_denominator;
  u = u_numerator / u_denominator;
  if (first != NULL) {
    first->x = (b->x - a->x) * t + a->x;
    first->y = (b->y - a->y) * t + a->y;
  }
  if (second != NULL) {
    second->x = (d->x - c->x) * u + c->x;
    second->y = (d->y - c->y) * u + c->y;
  }
  return t >= 0.0f && t <= 1.0f && u >= 0.0f && u <= 1.0f;
}

static __inline f32 UtilitiesFabs(f32 value) {
  u32 bits = *(u32 *)&value & 0x7fffffff;
  return *(f32 *)&bits;
}

extern "C" f32 NuFsign(f32 value);

// from saga-pc legoapi/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005afa40
i32 XZLinesIntersect(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, float *first,
                     float *second) {
  i32 angle;
  NUVEC ac;
  NUVEC bc;
  NUVEC ca;
  NUVEC da;
  NUVEC direction;
  NuVecSub(&direction, b, a);
  angle = NuAtan2D(direction.x, direction.z);
  NuVecSub(&ca, c, a);
  NuVecRotateY(&ca, &ca, -angle);
  NuVecSub(&da, d, a);
  NuVecRotateY(&da, &da, -angle);
  if (NuFsign(ca.x) != NuFsign(da.x)) {
    NuVecSub(&direction, d, c);
    angle = NuAtan2D(direction.x, direction.z);
    NuVecSub(&ac, a, c);
    NuVecRotateY(&ac, &ac, -angle);
    NuVecSub(&bc, b, c);
    NuVecRotateY(&bc, &bc, -angle);
    if (NuFsign(ac.x) != NuFsign(bc.x)) {
      if (first != NULL) {
        *first =
            UtilitiesFabs(ac.x) / (UtilitiesFabs(ac.x) + UtilitiesFabs(bc.x));
      }
      if (second != NULL) {
        *second =
            UtilitiesFabs(ca.x) / (UtilitiesFabs(ca.x) + UtilitiesFabs(da.x));
      }
      return 1;
    }
  }
  return 0;
}

f32 NuVecXZDist(NUVEC *, NUVEC *, NUVEC *);

f32 __fastcall XZPointToSegment(NUVEC *point, f32 *fraction, NUVEC *start,
                                NUVEC *end, f32 length);

// from saga-pc legoapi/utilities.cpp
// STUB: LEGOBATMAN 0x005afcb0
f32 XZLinesClosest(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, f32 *first,
                   f32 *second) {
  i32 angle;
  f32 ab_length;
  f32 cd_length;
  f32 closest;
  f32 distance;
  f32 fraction;
  NUVEC direction;
  NUVEC ca;
  NUVEC da;
  NUVEC ac;
  NUVEC bc;
  closest = 1000000000.0f;
  NuVecSub(&direction, b, a);
  angle = NuAtan2D(direction.x, direction.z);
  NuVecSub(&ca, c, a);
  NuVecRotateY(&ca, &ca, -angle);
  NuVecSub(&da, d, a);
  NuVecRotateY(&da, &da, -angle);
  NuVecSub(&direction, d, c);
  angle = NuAtan2D(direction.x, direction.z);
  NuVecSub(&ac, a, c);
  NuVecRotateY(&ac, &ac, -angle);
  NuVecSub(&bc, b, c);
  NuVecRotateY(&bc, &bc, -angle);

  if (NuFsign(ca.x) != NuFsign(da.x) && NuFsign(ac.x) != NuFsign(bc.x)) {
    *first = UtilitiesFabs(ac.x) / (UtilitiesFabs(ac.x) + UtilitiesFabs(bc.x));
    *second = UtilitiesFabs(ca.x) / (UtilitiesFabs(ca.x) + UtilitiesFabs(da.x));
    return 0.0f;
  }

  ab_length = NuVecXZDist(b, a, NULL);
  cd_length = NuVecXZDist(d, c, NULL);

  distance = XZPointToSegment(&ca, &fraction, a, b, ab_length);
  if (distance < closest) {
    closest = distance;
    *first = fraction;
    *second = 0.0f;
  }
  distance = XZPointToSegment(&da, &fraction, a, b, ab_length);
  if (distance < closest) {
    closest = distance;
    *first = fraction;
    *second = 1.0f;
  }
  distance = XZPointToSegment(&ac, &fraction, c, d, cd_length);
  if (distance < closest) {
    closest = distance;
    *second = fraction;
    *first = 0.0f;
  }
  distance = XZPointToSegment(&bc, &fraction, c, d, cd_length);
  if (distance < closest) {
    closest = distance;
    *second = fraction;
    *first = 1.0f;
  }
  return closest;
}

// from saga legoapi/misc/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005b0000
i32 LineIntersectSphere(NUVEC *origin, NUVEC *direction, NUVEC *center,
                        f32 radius_squared, f32 *distance_squared) {
  NUVEC v;
  v.x = center->x - origin->x;
  v.y = center->y - origin->y;
  v.z = center->z - origin->z;
  f32 projection = direction->x * v.x + direction->y * v.y + direction->z * v.z;
  if (projection < 0.0f)
    return 0;
  f32 distance = v.x * v.x + v.y * v.y + v.z * v.z;
  projection *= projection;
  distance -= projection;
  if (distance <= radius_squared) {
    if (distance_squared != NULL)
      *distance_squared = distance;
    return 1;
  }
  return 0;
}

// name is a Mac pairing hint (order): verify
// from saga legoapi/misc/utilities.cpp
// from saga-pc legoapi/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005b00d0
i32 LineIntersectCircle(NUVEC *origin, NUVEC *direction, NUVEC *center,
                        f32 radius_squared) {
  NUVEC delta;
  f32 projection;
  f32 point_squared;
  f32 projection_squared;
  f32 distance;
  delta.x = center->x - origin->x;
  delta.z = center->z - origin->z;
  projection = direction->x * delta.x + direction->z * delta.z;
  if (projection < 0.0f) {
    return 0;
  }
  point_squared = delta.x * delta.x + delta.z * delta.z;
  projection_squared = projection * projection;
  distance = point_squared - projection_squared;
  if (distance <= radius_squared) {
    return 1;
  }
  return 0;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

struct SPLINEPOS_s {
  nugspline_s *spline; // 0x00
  i16 segment;         // 0x04
  u8 looping;          // 0x06
  u8 finished;         // 0x07
  f32 distance;        // 0x08
  f32 segment_length;  // 0x0c
  nuvec_s position;    // 0x10
  f32 along;           // 0x1c
};

// from saga-pc legoapi/utilities.cpp
// FUNCTION: LEGOBATMAN 0x005b0170
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance) {
  i32 points;
  NUVEC offset;
  NUVEC *current;
  NUVEC *next;
  f32 fraction;

  if (position == NULL || position->spline == NULL ||
      position->spline->length <= 1) {
    return;
  }
  if (position->looping) {
    points = position->spline->length + 1;
  } else {
    points = position->spline->length;
  }
  if (position->segment >= points - 1) {
    return;
  }

  if (distance >= 0.0f) {
    if (distance > 0.0f) {
      do {
        position->distance += distance;
        if (!(position->distance >= position->segment_length)) {
          current = (NUVEC *)((u8 *)(position->spline)->pts +
                              position->segment * (position->spline)->pt_size);
          next =
              (NUVEC *)((u8 *)(position->spline)->pts +
                        ((position->segment + 1) % position->spline->length) *
                            (position->spline)->pt_size);
          NuVecSub(&offset, next, current);
          fraction = position->segment_length != 0.0f
                         ? position->distance / position->segment_length
                         : 0.0f;
          NuVecScale(&offset, &offset, fraction);
          NuVecAdd(&position->position, current, &offset);
          break;
        }
        distance = position->distance - position->segment_length;
        position->segment++;
        if (position->segment >= points - 1) {
          if (!position->looping) {
            position->finished = 1;
            position->position =
                *((NUVEC *)((u8 *)(position->spline)->pts +
                            position->segment * (position->spline)->pt_size));
            position->segment--;
            position->along = 1.0f;
            position->distance = position->segment_length;
            return;
          }
          position->segment = 0;
        }
        current = (NUVEC *)((u8 *)(position->spline)->pts +
                            position->segment * (position->spline)->pt_size);
        next = (NUVEC *)((u8 *)(position->spline)->pts +
                         ((position->segment + 1) % position->spline->length) *
                             (position->spline)->pt_size);
        position->distance = 0.0f;
        position->segment_length = NuVecDist(next, current, &offset);
        if (distance == 0.0f) {
          position->position = *current;
        }
      } while (distance > 0.0f);
    }
  } else if (position->segment >= 0 && distance < 0.0f) {
    do {
      position->distance += distance;
      if (!(position->distance < 0.0f)) {
        current = (NUVEC *)((u8 *)(position->spline)->pts +
                            position->segment * (position->spline)->pt_size);
        next = (NUVEC *)((u8 *)(position->spline)->pts +
                         ((position->segment + 1) % position->spline->length) *
                             (position->spline)->pt_size);
        NuVecSub(&offset, next, current);
        fraction = position->segment_length != 0.0f
                       ? position->distance / position->segment_length
                       : 0.0f;
        NuVecScale(&offset, &offset, fraction);
        NuVecAdd(&position->position, current, &offset);
        break;
      }
      distance = position->distance;
      position->segment--;
      if (position->segment < 0) {
        if (!position->looping) {
          position->finished = 1;
          position->position = *((NUVEC *)((u8 *)(position->spline)->pts +
                                           0 * (position->spline)->pt_size));
          position->segment++;
          position->along = 0.0f;
          position->distance = 0.0f;
          return;
        }
        position->segment = (i16)(points - 2);
      }
      current = (NUVEC *)((u8 *)(position->spline)->pts +
                          position->segment * (position->spline)->pt_size);
      next = (NUVEC *)((u8 *)(position->spline)->pts +
                       ((position->segment + 1) % position->spline->length) *
                           (position->spline)->pt_size);
      position->segment_length = NuVecDist(next, current, &offset);
      position->distance = position->segment_length;
      if (distance == 0.0f) {
        position->position = *next;
      }
    } while (distance < 0.0f);
  }
  fraction = position->distance / position->segment_length;
  position->along = (fraction + position->segment) / (points - 1);
}

#if 0
f32 NuVecNorm(NUVEC *v, NUVEC *v0);

f32 NuTrigTable[NUTRIGTABLE_COUNT];

// from saga legoapi/misc/utilities.cpp
// STUB: LEGOBATMAN 0x005b0e00
// heavy x87 (axis-angle rotation with double temporaries); not attempted
void VecRotateAxis(nuvec_s *vector, u16 angle, nuvec_s *axis) {
    NuVecNorm(axis, axis);
    const f32 cosine = NuTrigTable[((static_cast<u32>(angle) + 0x4000) >> 1) & 0x7fff];
    const f32 sine = NuTrigTable[angle >> 1];
    const f32 complement = 1.0f - cosine;
    const f32 x = axis->x;
    const f32 y = axis->y;
    const f32 z = axis->z;
    const NUVEC source = *vector;
    const f32 tx = complement * x;
    const f32 ty = complement * y;
    const f32 tz = complement * z;
    const f32 xy = tx * y;
    const f32 xz = tx * z;
    const f32 yz = ty * z;
    const f32 sx = sine * x;
    const f32 sy = sine * y;
    const f32 sz = z * sine;
    vector->x = ((tx * x + cosine) * source.x + 0.0f) + (xy - sz) * source.y + (xz + sy) * source.z;
    vector->y = ((xy + sz) * source.x + 0.0f) + (y * ty + cosine) * source.y + (yz - sx) * source.z;
    vector->z = ((xz - sy) * source.x + 0.0f) + (sx + yz) * source.y + (tz * z + cosine) * source.z;
}
#endif

// FUNCTION: LEGOBATMAN 0x005b0f40
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size) {
  void *ptr = 0;
  if (buf != 0 && buf_end != 0 && buf->addr + size < buf_end->addr) {
    ptr = (void *)((buf->addr + 15) & ~15);
    buf->addr = ((buf->addr + 15) & ~15) + size;
    if (ptr != 0) {
      memset(ptr, 0, size);
    }
  }
  return ptr;
}

numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
void NuMtxSetIdentity(numtx_s *m);
// Names after saga (0x737910, 0x72d910).
void NuAnimData2CalcMatrix(void *animation, i32 unused, f32 frame,
                           numtx_s *matrix);
void NuSpecialUpdate(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x005b0f90
void EvalAnim(nuhspecial_s *special, float frame, numtx_s *matrix,
              i32 include_instance_translation) {
  if (special == NULL)
    return;
  if (matrix == NULL)
    return;
  nuinstanim_s *instance_animation = NuSpecialGetInstAnim(special);
  if (instance_animation != NULL) {
    void *animation =
        special->scene->instance_animation_data[instance_animation->anim_ix];
    if (animation != NULL) {
      NuAnimData2CalcMatrix(animation, 0, frame, matrix);
      if (include_instance_translation != 0) {
        numtx_s *instance_matrix = NuSpecialGetInstanceMtx(special);
        if (instance_matrix != NULL) {
          matrix->m30 += instance_matrix->m30;
          matrix->m31 += instance_matrix->m31;
          matrix->m32 += instance_matrix->m32;
        }
      }
      return;
    }
  } else if (include_instance_translation != 0) {
    numtx_s *instance_matrix = NuSpecialGetInstanceMtx(special);
    if (instance_matrix != NULL) {
      *matrix = *instance_matrix;
      return;
    }
  }
  NuMtxSetIdentity(matrix);
}

// FUNCTION: LEGOBATMAN 0x005b1040
void EvalAnim2(nuhspecial_s *special, float frame) {
  nuinstanim_s *instance_animation = NuSpecialGetInstAnim(special);
  if (instance_animation == NULL)
    return;
  nugscn_s *scene = special->scene;
  void *animation = scene->instance_animation_data[instance_animation->anim_ix];
  if (animation == NULL || instance_animation->prev_eval_time == frame)
    return;
  numtx_s *instance_matrix = NuSpecialGetInstanceMtx(special);
  NuAnimData2CalcMatrix(animation, 0, frame, &instance_animation->mtx);
  instance_animation->prev_eval_time = frame;
  i32 instance_index = instance_animation - scene->instance_animations;
  scene->instance_animation_matrices[instance_index] = instance_animation->mtx;
  instance_animation->mtx.m30 += instance_matrix->m30;
  instance_animation->mtx.m31 += instance_matrix->m31;
  instance_animation->mtx.m32 += instance_matrix->m32;
  NuSpecialUpdate(special);
}

int NuSpecialExistsFn(nuhspecial_s *sp);

// STUB: LEGOBATMAN 0x005b1100
// differs: orig re-tests the reloaded anim pointer before
// NuAnimData2CalcMatrix (test ecx, ecx); ours folds that test away after the
// cmp [slot], 0 check (also tried a __forceinline helper).
void SetAnimFrame(nuhspecial_s *special, float frame) {
  if (NuSpecialExistsFn(special) == 0)
    return;
  numtx_s matrix;
  NuMtxSetIdentity(&matrix);
  nuinstanim_s *instance_animation = NuSpecialGetInstAnim(special);
  if (instance_animation == NULL)
    return;
  if (special->scene->instance_animation_data[instance_animation->anim_ix] ==
      NULL)
    return;
  void *animation =
      special->scene->instance_animation_data[instance_animation->anim_ix];
  // The animation data starts with its end frame.
  f32 end_frame = *(f32 *)animation;
  if (frame == 1000000000.0)
    frame = end_frame;
  if (frame >= 1.0f && frame <= end_frame) {
    if (animation != NULL)
      NuAnimData2CalcMatrix(animation, 0, frame, &matrix);
    instance_animation->mtx = matrix;
    numtx_s *instance_matrix = NuSpecialGetInstanceMtx(special);
    instance_animation->mtx.m30 = instance_matrix->m30;
    instance_animation->mtx.m31 = instance_matrix->m31;
    instance_animation->mtx.m32 = instance_matrix->m32;
    instance_animation->ltime = frame;
  }
}

// Name after saga (0x72c7f0).
f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x005b11f0
f32 NuSpecialGetAnimPos(nuhspecial_s *special) {
  f32 position = 0.0f;
  nuinstanim_s *animation = NuSpecialGetInstAnim(special);
  if (animation != NULL &&
      special->scene->instance_animation_data[animation->anim_ix] != NULL) {
    f32 end_frame = NuSpecialGetAnimEndFrame(special);
    position = (animation->ltime - 1.0f) / (end_frame - 1.0f);
    if (position < 0.0f)
      position = 0.0f;
    else if (position > 1.0f)
      position = 1.0f;
  }
  return position;
}

// FUNCTION: LEGOBATMAN 0x005b1280
void SaveSceneObjectAnimTFactors(nugscn_s *scene) {
  if (scene == NULL)
    return;
  if (scene->display_list != NULL)
    return;
  i32 count = scene->instance_count;
  nuinstance_s *instance = &scene->instances[count];
  if (count == 0)
    return;
  do {
    instance--;
    nuinstanim_s *animation = instance->animation;
    count--;
    if (animation != NULL)
      animation->saved_tfactor = animation->tfactor;
  } while (count != 0);
}

struct numtl_s;
// Name after saga (0x71af80).
void NuRndrRect2di(i32 x, i32 y, i32 width, i32 height, u32 colour,
                   numtl_s *material);

// FUNCTION: LEGOBATMAN 0x005b12c0
void DrawRectRGBA(float x, float y, float width, float height, u32 colour,
                  numtl_s *material, i32 alignment, float scale) {
  width = width * scale;
  height = height * scale;
  i32 rect_width = (i32)(width * 10240.0f * 0.5f);
  i32 rect_height = (i32)(height * 3584.0f * 0.5f);
  if ((alignment & 5) == 4)
    y += height;
  else if ((alignment & 5) == 0)
    y += height * 0.5f;
  alignment &= 10;
  if (alignment == 8)
    x -= width;
  else if (alignment == 0)
    x -= width * 0.5f;
  NuRndrRect2di((i32)((x + 1.0f) * 0.5f * 10240.0f),
                (i32)((2.0f - (y + 1.0f)) * 0.5f * 3584.0f), rect_width,
                rect_height, colour, material);
}

struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

// Raw view of the WORLDINFO_s level-object table (0x2b04): 16-byte entries,
// drawn only when the byte at +0xe is set.
struct LevelObjectUnk {
  nuhspecial_s special; // 0x00
  u8 pad0c[0xe - 0xc];
  u8 active; // 0x0e
  u8 pad0f;
};

struct LevelObjectWorldUnk {
  u8 pad0[0x2b04];
  LevelObjectUnk *objects; // 0x2b04
};

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" void NuMtxMulVU0(numtx_s *out, numtx_s *a, numtx_s *b);
// Names after saga (0x7163a0, 0x6edd70).
numtx_s *NuCameraGetMtx(void);
void NuSpecialDrawAtAlpha(nuhspecial_s *special, numtx_s *matrix, f32 alpha);

typedef struct nufpar_s {
  u32 pad0[0x910 / 4];
  char *word_buf; // 0x910
} NUFPAR;

int NuStrCpy(char *dst, const char *src);
void NuStrCat(char *dst, const char *src);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
// Name after saga (0x7121a0).
void NuTexAnimProgReadScript(char *path, variptr_u *buffer, variptr_u end,
                             i32 fps);

// GLOBAL: LEGOBATMAN 0x00a958a4
extern variptr_u things_buffer;

// GLOBAL: LEGOBATMAN 0x00a95fec
extern f32 DEFAULTFPS;

// FUNCTION: LEGOBATMAN 0x005b13c0
void InitTexAnimScripts(char *dir, char *file, variptr_u *buffer,
                        variptr_u end) {
  u32 count = 0;
  char names[32][64];
  if (dir == NULL || file == NULL)
    return;
  NuStrCpy(names[0], dir);
  NuStrCat(names[0], "\\");
  NuStrCat(names[0], file);
  NUFPAR *parser = NuFParCreate(names[0]);
  if (parser == NULL)
    return;
  while (NuFParGetLine(parser)) {
    if (NuFParGetWord(parser)) {
      NuStrCpy(names[count], dir);
      NuStrCat(names[count], "\\");
      NuStrCat(names[count], parser->word_buf);
      things_buffer.addr = (buffer->addr + 3) & ~3;
      count++;
    }
  }
  NuFParDestroy(parser);
  for (u32 i = 0; i < count; i++)
    NuTexAnimProgReadScript(names[i], buffer, end, (i32)DEFAULTFPS);
}

// GLOBAL: LEGOBATMAN 0x00ab0584
extern i32 texanimbits;

// Name after saga (0x712c70).
void NuTexAnimSetSignals(i32 bits);

// FUNCTION: LEGOBATMAN 0x005b1500
void SetTexAnimSignals(void) { NuTexAnimSetSignals(texanimbits); }

void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x005b1510
i32 Draw3DObject(WORLDINFO_s *world, i32 object_index, nuvec_s *position,
                 u16 x_rotation, u16 y_rotation, u16 z_rotation, f32 scale_x,
                 f32 scale_y, f32 scale_z, i32 rotate_order) {
  if (object_index == -1)
    return 1;
  if (world == NULL) {
    world = WorldInfo_CurrentlyActive();
    if (world == NULL)
      return 1;
  }
  if (((LevelObjectWorldUnk *)world)->objects[object_index].active != 0 &&
      (scale_x != 0.0f || scale_y != 0.0f || scale_z != 0.0f)) {
    nuvec_s scale = {scale_x, scale_y, scale_z};
    numtx_s matrix;
    NuMtxSetScale(&matrix, &scale);
    RotateGameMatrix(&matrix, rotate_order, x_rotation, y_rotation, z_rotation);
    NuMtxTranslate(&matrix, position);
    return NuSpecialDrawAt(
        &((LevelObjectWorldUnk *)world)->objects[object_index].special,
        &matrix);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b1600
i32 Draw3DObjectMtx(WORLDINFO_s *world, i32 object_index, numtx_s *mtx) {
  numtx_s aligned;
  if (object_index == -1)
    return 1;
  if (world == NULL) {
    world = WorldInfo_CurrentlyActive();
    if (world == NULL)
      return 1;
  }
  if (((LevelObjectWorldUnk *)world)->objects[object_index].active != 0) {
    if ((u32)mtx & 0xf) {
      aligned = *mtx;
      mtx = &aligned;
    }
    return NuSpecialDrawAt(
        &((LevelObjectWorldUnk *)world)->objects[object_index].special, mtx);
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x009cca74
extern f32 PANEL3DMULX;

// GLOBAL: LEGOBATMAN 0x009ccac4
extern f32 PANEL3DMULY;

// FUNCTION: LEGOBATMAN 0x005b1680
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha) {
  if (alpha > 0.0f && special != NULL && NuSpecialExistsFn(special) != 0 &&
      (scale_x != 0.0f || scale_y != 0.0f || scale_z != 0.0f)) {
    nuvec_s scale = {scale_x, scale_y, scale_z};
    numtx_s matrix;
    NuMtxSetScale(&matrix, &scale);
    RotateGameMatrix(&matrix, rotate_order, rotate_x, rotate_y, rotate_z);
    matrix.m30 = x * PANEL3DMULX;
    matrix.m31 = y * PANEL3DMULY;
    matrix.m32 = z;
    NuMtxMulVU0(&matrix, &matrix, NuCameraGetMtx());
    NuSpecialDrawAtAlpha(special, &matrix, alpha);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b1780
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order) {
  if (special == NULL || NuSpecialExistsFn(special) == 0 ||
      (scale_x == 0.0f && scale_y == 0.0f && scale_z == 0.0f))
    return 0;
  nuvec_s scale = {scale_x, scale_y, scale_z};
  numtx_s matrix;
  NuMtxSetScale(&matrix, &scale);
  RotateGameMatrix(&matrix, rotate_order, rotate_x, rotate_y, rotate_z);
  matrix.m30 = x * PANEL3DMULX;
  matrix.m31 = y * PANEL3DMULY;
  matrix.m32 = z;
  NuMtxMulVU0(&matrix, &matrix, NuCameraGetMtx());
  NuSpecialDrawAt(special, &matrix);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b1870
i32 DrawPanel3DObjectMtx(nuhspecial_s *special, numtx_s *matrix, float alpha) {
  if (alpha <= 0.0f)
    return 0;
  numtx_s aligned;
  if ((u32)matrix & 0xf) {
    aligned = *matrix;
    matrix = &aligned;
  }
  if (special != NULL && NuSpecialExistsFn(special) != 0) {
    NuMtxMulVU0(matrix, matrix, NuCameraGetMtx());
    NuSpecialDrawAtAlpha(special, matrix, alpha);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b18e0
i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *special, numtx_s *matrix) {
  numtx_s aligned;
  if ((u32)matrix & 0xf) {
    aligned = *matrix;
    matrix = &aligned;
  }
  if (special == NULL || NuSpecialExistsFn(special) == 0)
    return 0;
  NuMtxMulVU0(matrix, matrix, NuCameraGetMtx());
  return NuSpecialDrawAt(special, matrix);
}

struct USEFULMTL_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 attrib4 : 10;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 13;
};

// Names after saga (0x727d90, 0x727dd0).
USEFULMTL_s *NuMtlCreate(i32 count);
USEFULMTL_s *NuMtlCreate3D(i32 count);
void NuMtlUpdate(USEFULMTL_s *mtl);

// GLOBAL: LEGOBATMAN 0x00ab05a4
USEFULMTL_s *SolidMtl;

// GLOBAL: LEGOBATMAN 0x00ab05a8
USEFULMTL_s *SolidMtl3D;

struct DcoModel {
  u8 pad0[0x14];
  void *points_of_interest[1]; // 0x14
};
struct DcoLevel {
  u8 pad0[0xd0];
  f32 reflection_y; // 0xd0
};
struct DcoObject {
  u8 pad0[0x50];
  DcoModel *model; // 0x50
  u8 pad54[0x12c - 0x54];
  DcoLevel *level; // 0x12c
  u8 pad130[0x1548 - 0x130];
  f32 reflection_height; // 0x1548
  u8 pad154c[0x15c3 - 0x154c];
  u8 reflection_enabled; // 0x15c3
};
struct DcoObjTab {
  u8 pad0;
  u8 use_alpha;
  u8 pad2[6];
};
struct DcoCutScene {
  u8 pad0[8];
  i16 object_id;
};
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x0095fd60
extern i32 dco_id;
// GLOBAL: LEGOBATMAN 0x0095fd64
extern f32 dco_reflectcoord;
// GLOBAL: LEGOBATMAN 0x00ab0588
extern void *dco_gcdata;
// GLOBAL: LEGOBATMAN 0x00ab058c
extern DcoModel *dco_cmodel;
// GLOBAL: LEGOBATMAN 0x00ab0590
extern i32 dco_reflectaxis;
// GLOBAL: LEGOBATMAN 0x00ab0594
extern u16 dco_prerotatez;
// GLOBAL: LEGOBATMAN 0x00ab0598
extern i32 dco_locatorposonly;
// GLOBAL: LEGOBATMAN 0x00ab059c
extern i32 dco_normalize;
// GLOBAL: LEGOBATMAN 0x00ab05a0
extern i32 DisguiseAdjustFn;
// GLOBAL: LEGOBATMAN 0x00aca8dc
extern DcoObjTab *ObjTabList;
// GLOBAL: LEGOBATMAN 0x00963964
extern DcoCutScene *CutSceneSys;
void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxMulR(numtx_s *m, numtx_s *m0, numtx_s *m1);
void FUN_00686340(numtx_s *m, u32 angle);
void NuMtxPreScaleU(numtx_s *m, f32 s);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

// STUB: LEGOBATMAN 0x005b1940
void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *gobj,
                           i32 object_id, nuhspecial_s *special, i32 locator,
                           i32 second_locator, numtx_s *joints, i32 reflect,
                           u32 layers, numtx_s *rotation, nuvec_s *translation,
                           f32 alpha, f32 scale, i32 extra, numtx_s *out) {
  DcoObject *object = (DcoObject *)gobj;
  DcoModel *model;
  f32 plane;
  i32 axis;
  i32 use_alpha;
  numtx_s local;
  numtx_s reflected;
  nuvec_s adjustment = v000;
  nuvec_s offset = v000;
  numtx_s *mp = out;
  if (mp == NULL) {
    mp = &local;
  }
  i32 normalize = dco_normalize;
  u32 rotate_z = dco_prerotatez;
  i32 position_only = dco_locatorposonly;
  dco_locatorposonly = 0;
  dco_normalize = 0;
  dco_prerotatez = 0;
  if (object != NULL) {
    axis = object->reflection_enabled;
    plane = object->reflection_height;
    model = object->model;
  } else {
    if (dco_id == -1 || dco_gcdata == NULL || (model = dco_cmodel) == NULL) {
      return;
    }
    axis = dco_reflectaxis;
    plane = dco_reflectcoord;
  }
  dco_id = -1;
  dco_reflectcoord = 2000000.0f;
  dco_gcdata = NULL;
  dco_cmodel = NULL;
  if (world == NULL) {
    world = WorldInfo_CurrentlyActive();
  }
  if (object_id != -1) {
    if (!((LevelObjectWorldUnk *)world)->objects[object_id].active) {
      return;
    }
  } else if (special == NULL || !NuSpecialExistsFn(special)) {
    return;
  }
  if (locator == -1 || model->points_of_interest[locator] == NULL) {
    return;
  }
  if (position_only) {
    NuMtxSetTranslation(mp, (nuvec_s *)&joints[locator].m30);
  } else {
    *mp = joints[locator];
    if (normalize) {
      NuVecNorm((nuvec_s *)&mp->m00, (nuvec_s *)&mp->m00);
      NuVecNorm((nuvec_s *)&mp->m10, (nuvec_s *)&mp->m10);
      NuVecNorm((nuvec_s *)&mp->m20, (nuvec_s *)&mp->m20);
    }
  }
  if (second_locator != -1 &&
      model->points_of_interest[second_locator] != NULL) {
    nuvec_s position = *(nuvec_s *)&mp->m30;
    if (!position_only) {
      numtx_s first = *mp;
      numtx_s second = joints[second_locator];
      first.m30 = first.m31 = first.m32 = 0.0f;
      second.m30 = second.m31 = second.m32 = 0.0f;
      QuatInterpolateRotationMatrix(mp, &first, &second, 0.5f);
    }
    mp->m30 = (f64)(position.x + joints[second_locator].m30) * 0.5;
    mp->m31 = (f64)(position.y + joints[second_locator].m31) * 0.5;
    mp->m32 = (f64)(position.z + joints[second_locator].m32) * 0.5;
  }
  if ((u16)rotate_z != 0) {
    FUN_00686340(mp, (u16)rotate_z);
  }
  if (object_id != -1 && object_id == CutSceneSys->object_id &&
      DisguiseAdjustFn != 0) {
    if (adjustment.x != 1.0f || adjustment.y != 1.0f || adjustment.z != 1.0f) {
      NuMtxPreScale(mp, &adjustment);
    }
    if (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f) {
      NuMtxPreTranslate(mp, &offset);
    }
  }
  if (translation != NULL && extra != 0) {
    NuMtxPreTranslate(mp, translation);
  }
  if (rotation != NULL) {
    nuvec_s position = *(nuvec_s *)&mp->m30;
    NuMtxMulR(mp, rotation, mp);
    *(nuvec_s *)&mp->m30 = position;
  }
  if (translation != NULL && extra == 0) {
    NuMtxTranslate(mp, translation);
  }
  use_alpha = 0;
  if (object_id != -1) {
    special = &((LevelObjectWorldUnk *)world)->objects[object_id].special;
    if (ObjTabList != NULL) {
      use_alpha = ObjTabList[object_id].use_alpha;
    }
  }
  if (scale != 1.0f) {
    NuMtxPreScaleU(mp, scale);
  }
  if (use_alpha) {
    NuSpecialDrawAtAlpha(special, mp, alpha);
  } else {
    NuSpecialDrawAt(special, mp);
  }
  if (reflect && MatrixReflection(mp, axis, plane, object->level->reflection_y,
                                  &reflected)) {
    NuRndrStartReflectionRender(0);
    if (use_alpha) {
      NuSpecialDrawAtAlpha(special, &reflected, alpha);
    } else {
      NuSpecialDrawAt(special, &reflected);
    }
    NuRndrEndReflectionRender();
  }
}

// FUNCTION: LEGOBATMAN 0x005b1e50
void CreateUsefulMaterials(void) {
  SolidMtl = NuMtlCreate(1);
  SolidMtl->z_mode = 0;
  SolidMtl->filter_mode = 0;
  SolidMtl->attrib18 = 1;
  NuMtlUpdate(SolidMtl);

  SolidMtl3D = NuMtlCreate3D(1);
  SolidMtl3D->z_mode = 0;
  SolidMtl3D->filter_mode = 0;
  SolidMtl3D->attrib18 = 1;
  NuMtlUpdate(SolidMtl3D);
}

// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

// FUNCTION: LEGOBATMAN 0x005b21d0
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier) {
  if (apply_multiplier != 0 && BonusArea == 0) {
    if (Cheats_CheckFlags(4) != 0)
      amount *= 2;
    if (Cheats_CheckFlags(8) != 0)
      amount *= 4;
    if (Cheats_CheckFlags(0x10) != 0)
      amount *= 6;
    if (Cheats_CheckFlags(0x20) != 0)
      amount *= 8;
    if (Cheats_CheckFlags(0x40) != 0)
      amount *= 10;
  }
  unsigned __int64 sum = *total + amount;
  if (sum > 4000000000ULL)
    sum = 4000000000ULL;
  *total = (u32)sum;
}

typedef struct FLOORTARGETOBJ_s {
  nuhspecial_s special; // 0x00
  f32 period;           // 0x0c
  u16 angle;            // 0x10
  u16 pad12;
} FLOORTARGETOBJ;

typedef struct FLOORTARGET_s {
  FLOORTARGETOBJ obj[2]; // 0x00
  f32 cycle;             // 0x28
  f32 timer;             // 0x2c
} FLOORTARGET;

// GLOBAL: LEGOBATMAN 0x0095fd6c
static FLOORTARGET FloorTarget;

// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);

// FUNCTION: LEGOBATMAN 0x005b22d0
void FloorTarget_Init(char *name, f32 period, char *name2, f32 period2,
                      f32 cycle) {
  if (name != NULL) {
    NuSpecialFind(things_scene, &FloorTarget.obj[0].special, name, 1);
    FloorTarget.obj[0].period = period;
    FloorTarget.obj[0].angle = qrand();
  } else {
    memset(&FloorTarget.obj[0], 0, sizeof(FLOORTARGETOBJ));
  }
  if (name2 != NULL) {
    NuSpecialFind(things_scene, &FloorTarget.obj[1].special, name2, 1);
    FloorTarget.obj[1].period = period2;
    FloorTarget.obj[1].angle = qrand();
  } else {
    memset(&FloorTarget.obj[1], 0, sizeof(FLOORTARGETOBJ));
  }
  if (cycle > 0.0f)
    FloorTarget.cycle = cycle;
  FloorTarget.timer = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x005b23c0
void FloorTarget_Update(void) {
  for (i32 i = 0; i < 2; i++) {
    if (FloorTarget.obj[i].period != 0.0f)
      FloorTarget.obj[i].angle +=
          (u16)((1.0f / FloorTarget.obj[i].period) * 65536.0f * FRAMETIME);
  }
  FloorTarget.timer += FRAMETIME;
  if (FRAMETIME > 0.0f) {
    while (FloorTarget.timer > FloorTarget.cycle)
      FloorTarget.timer -= FloorTarget.cycle;
  }
}

void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxPreScaleU(numtx_s *m, f32 s);

// FUNCTION: LEGOBATMAN 0x005b2480
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1) {
  if (position->y == 2000000.0f || scale <= 0.0f)
    return;
  i32 objects[2];
  numtx_s matrix;
  objects[0] = object0;
  objects[1] = object1;
  f32 pulse =
      NuSinApprox((i32)(FloorTarget.timer / FloorTarget.cycle * 65536.0f)) *
          0.2f +
      0.8f;
  pulse *= alpha;
  for (i32 i = 0; i < 2; i++) {
    nuhspecial_s *special;
    if (objects[i] != -1) {
      if (((LevelObjectWorldUnk *)world)->objects[objects[i]].active == 0)
        continue;
      special = &((LevelObjectWorldUnk *)world)->objects[objects[i]].special;
    } else {
      special = &FloorTarget.obj[i].special;
      if (NuSpecialExistsFn(special) == 0)
        continue;
    }
    NuMtxSetRotationY(&matrix, FloorTarget.obj[i].angle);
    if (z_rotation != 0)
      NuMtxRotateZ(&matrix, z_rotation);
    if (x_rotation != 0)
      NuMtxRotateX(&matrix, x_rotation);
    if (scale != 1.0f)
      NuMtxPreScaleU(&matrix, scale);
    NuMtxTranslate(&matrix, position);
    NuSpecialDrawAtAlpha(special, &matrix, pulse);
  }
}

// Only the position, the colour and the 0x24 stride are known.
struct nuvtx_tc1_s {
  nuvec_s pnt; // 0x00
  u32 pad0c[(0x18 - 0xc) / 4];
  i32 colour; // 0x18
  u32 pad1c[(0x24 - 0x1c) / 4];
};

extern "C" void NuRndrLine3d(nuvtx_tc1_s *verts, numtl_s *material, i32 a);

// GLOBAL: LEGOBATMAN 0x0095fe40
extern i32 g_unk0095fe40;

extern double g_unk00851018;
// STUB: LEGOBATMAN 0x005b2600
// differs: register/slot allocation (orig keeps verts in ebx only for the
// first segment, p0/p1 in ebx/ebp, u and c share a slot); bezier maths and
// calls line up.
void DrawRopeCurved(nuvec_s *start, nuvtx_tc1_s *verts, i32 count, i32 unused,
                    numtl_s *material) {
  nuvtx_tc1_s line[2];
  if (count < 3)
    return;
  line[0].colour = -1;
  line[1].colour = -1;
  nuvec_s mid;
  mid.x = (verts[0].pnt.x - start->x) * g_unk00851018 + start->x;
  mid.y = (verts[0].pnt.y - start->y) * g_unk00851018 + start->y;
  mid.z = (verts[0].pnt.z - start->z) * g_unk00851018 + start->z;
  line[0].pnt = *start;
  line[1].pnt = mid;
  NuRndrLine3d(line, (numtl_s *)SolidMtl3D, 0);
  f32 step = 1.0f / g_unk0095fe40;
  nuvtx_tc1_s *p0 = verts;
  i32 i;
  for (i = 0; i < count - 1; i++) {
    nuvtx_tc1_s *p1 = p0 + 1;
    nuvec_s next;
    next.x = (p1->pnt.x - p0->pnt.x) * g_unk00851018 + p0->pnt.x;
    next.y = (p1->pnt.y - p0->pnt.y) * g_unk00851018 + p0->pnt.y;
    next.z = (p1->pnt.z - p0->pnt.z) * g_unk00851018 + p0->pnt.z;
    line[0].pnt = mid;
    f32 t = 1.0f - step;
    for (i32 j = 0; j < g_unk0095fe40; j++) {
      f32 u = 1.0f - t;
      f32 a = t * t;
      f32 c = u * u;
      f32 b = (t + t) * u;
      line[1].pnt.x = mid.x * a + p0->pnt.x * b + next.x * c;
      line[1].pnt.y = mid.y * a + p0->pnt.y * b + next.y * c;
      line[1].pnt.z = mid.z * a + p0->pnt.z * b + next.z * c;
      NuRndrLine3d(line, (numtl_s *)SolidMtl3D, 0);
      line[0] = line[1];
      t -= step;
    }
    mid = next;
    p0 = p1;
  }
  line[1].pnt = verts[i].pnt;
  NuRndrLine3d(line, (numtl_s *)SolidMtl3D, 0);
}

extern "C" void NuRndrCurve(f32 *points, i32 count, i32 a, f32 b, f32 c,
                            numtl_s *material, u32 colour, f32 d);

// GLOBAL: LEGOBATMAN 0x0095fe44
extern f32 g_unk0095fe44;

// FUNCTION: LEGOBATMAN 0x005b2890
void DrawRopeCurvedDC(nuvtx_tc1_s *start, nuvtx_tc1_s *verts, i32 count,
                      i32 unused, numtl_s *material, f32 a, f32 b, u8 shade) {
  __declspec(align(16)) f32 points[32][4];
  if (count < 2)
    return;
  if (count > 32)
    count = 32;
  NuVec4Set(points[0], start->pnt.x, start->pnt.y, start->pnt.z, 1.0f);
  for (i32 i = 1; i <= count; i++) {
    nuvec_s *p = &verts[i - 1].pnt;
    NuVec4Set(points[i], p->x, p->y, p->z, 1.0f);
  }
  NuRndrCurve(points[0], count + 1, 3, a, g_unk0095fe44, material,
              0x80000000 | (shade << 16) | (shade << 8) | shade, b);
}

// GLOBAL: LEGOBATMAN 0x00a958a8
extern variptr_u things_buffer_end;
// GLOBAL: LEGOBATMAN 0x00a958b0
extern void *things_terrain;

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern "C" void edbitsRegisterThingsScene(struct nugscn_s *scene);
extern "C" void *TerrainInitEx(i32 level_idx, variptr_u *buffer,
                               variptr_u buffer_end, i32 a, char *path,
                               void *gscn, i32 b, u32 groups, u32 groups2,
                               u32 platforms);
void Unk00564210(char *path, void **terrain);

// FUNCTION: LEGOBATMAN 0x005b2a40
void LoadThingsScene() {
  char path[0x40];
  things_buffer.addr = (things_buffer.addr + 3) & ~3;
  i32 plane = NuMtlSetCurrentRenderPlane(0);
  things_scene =
      NuGScnRead(&things_buffer, things_buffer_end, "stuff\\things.gsc");
  NuStrCpy(path, "stuff\\things");
  NuMtlSetCurrentRenderPlane(plane);
  if (things_scene != NULL) {
    edbitsRegisterThingsScene(things_scene);
    if (things_scene->display_list != NULL)
      *(u32 *)((u8 *)things_scene->display_list + 0x74) |= 0x10;
  }
  things_buffer.addr = (things_buffer.addr + 3) & ~3;
  things_terrain = TerrainInitEx(-1, &things_buffer, things_buffer_end, 0, path,
                                 things_scene, 0, 0x14, 0x14, 0x14);
  Unk00564210(path, &things_terrain);
}

// FUNCTION: LEGOBATMAN 0x005b2b30
u8 StreakTimeCharFromFloat(f32 time) {
  if (time < 0.0f)
    time = 0.0f;
  else if (time > 1.0f)
    time = 1.0f;
  return (u8)(time * 128.0f);
}

// FUNCTION: LEGOBATMAN 0x005b2b90
f32 StreakTimeFloatFromChar(u8 time) { return time * 0.0078125f; }

// GLOBAL: LEGOBATMAN 0x009623c8
extern TERRSURFACE_s TerSurface[32];

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;

extern "C" void NewTerrPlatformsOff(void);
extern "C" i32 ShadowInfo(void);

// FUNCTION: LEGOBATMAN 0x005b2bb0
f32 FindReflectionNoPlatforms(nuvec_s *position) {
  NewTerrPlatformsOff();
  f32 height = NewShadowEx(position, 0.0f, g_unk009ca98c, g_unk009ca98c, -1);
  if (height != 2000000.0f) {
    u32 surface = ShadowInfo();
    if (surface <= 31 && (TerSurface[surface].flags & 2) != 0)
      return height;
  }
  return 2000000.0f;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);

// FUNCTION: LEGOBATMAN 0x005b2c20
void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline,
                        f32 distance, i32 looping) {
  nuvec_s delta;
  if (position == NULL)
    return;
  memset(position, 0, sizeof(*position));
  if (spline == NULL || spline->length <= 1)
    return;
  position->spline = spline;
  position->looping = (u8)looping;
  nuvec_s *first = spline->pts;
  nuvec_s *second = (nuvec_s *)((u8 *)spline->pts + (i16)spline->pt_size);
  position->segment_length = NuVecDist(second, first, &delta);
  if (distance > 0.0f) {
    MoveSplinePosition(position, distance);
  } else {
    position->position = *first;
    position->along = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005b2cd0
void Unk_005b2cd0(void) {}
