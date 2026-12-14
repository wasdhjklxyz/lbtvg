// nu2api/nu3d/nuinstsurfgeom_gen.cpp (leaked __FILE__ in Destroy).

#include "../nucore/common.h"
#include <stddef.h>

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

struct NuInstSurfGeom {
  static i32 Destroy();
  static i32 DestroyPS();
};

// GLOBAL: LEGOBATMAN 0x029f3ebc
extern i32 g_nuInstSurfGeomUnk029f3ebc;
// GLOBAL: LEGOBATMAN 0x029f3ecc
extern i32 g_nuInstSurfGeomUnk029f3ecc;
// GLOBAL: LEGOBATMAN 0x029f3ed0
extern void *g_nuInstSurfGeomUnk029f3ed0;
// GLOBAL: LEGOBATMAN 0x029f3ed8
extern i32 g_nuInstSurfGeomUnk029f3ed8;
// GLOBAL: LEGOBATMAN 0x029f3edc
extern void *g_nuInstSurfGeomUnk029f3edc;

// FUNCTION: LEGOBATMAN 0x00709de0
i32 NuInstSurfGeom::Destroy() {
  if (g_nuInstSurfGeomUnk029f3ed0 != NULL)
    NuMemFreeFn(g_nuInstSurfGeomUnk029f3ed0, __FILE__, 0x84);
  if (g_nuInstSurfGeomUnk029f3edc != NULL)
    NuMemFreeFn(g_nuInstSurfGeomUnk029f3edc, __FILE__, 0x86);
  g_nuInstSurfGeomUnk029f3ecc = 0;
  g_nuInstSurfGeomUnk029f3ed0 = NULL;
  g_nuInstSurfGeomUnk029f3ed8 = 0;
  g_nuInstSurfGeomUnk029f3edc = NULL;
  DestroyPS();
  g_nuInstSurfGeomUnk029f3ebc = 0;
  return 1;
}

extern i32 NuAnimDataBitCountInitialized;

extern u8 NuAnimDataBitCount[256];

// from saga nu2api/nu3d/nu3d_includes.cpp
static f32 nu2api_paused = 0.0f;

// FUNCTION: LEGOBATMAN 0x0070a4c0
void NuPause(i32 paused) { nu2api_paused = (f32)paused; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a4d0
void buildBitCountTable(void) {
  i32 value;
  for (value = 0; value < 256; ++value) {
    u32 bit;
    NuAnimDataBitCount[value] = 0;
    for (bit = 0; bit < 8; ++bit) {
      if ((value >> bit) & 1) {
        ++NuAnimDataBitCount[value];
      }
    }
  }
  NuAnimDataBitCountInitialized = 1;
}

#include "../../gameapi/gameobject_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_KEY { // size 0x10
  f32 time;                        // 0x0
  f32 reciprocal_span;             // 0x4
  f32 tangent;                     // 0x8
  f32 value;                       // 0xc
} NUANIM_LEGACY_KEY;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_TIME2 { // size 0x18
  f32 time;                   // 0x00
  f32 time_offset;            // 0x04
  i32 chunk;                  // 0x08
  u32 time_mask;              // 0x0c
  u32 time_byte;              // 0x10
  i32 chunk_frame;            // 0x14
} NUANIM_TIME2;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_CURVE { // size 0x10
  u8 key_mask[4];                    // 0x0
  NUANIM_LEGACY_KEY *keys;           // 0x4
  i32 key_count;                     // 0x8
  u32 flags;                         // 0xc
} NUANIM_LEGACY_CURVE;

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a550
f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *curve, NUANIM_TIME2 *time) {
  i32 key = 0;
  NUANIM_LEGACY_KEY *first;
  f32 t;
  f32 span;
  f32 tangent0;
  f32 tangent1;
  f32 polynomial;
  f32 result;
  f64 delta;
  switch (time->time_byte) {
  case 0:
    key = NuAnimDataBitCount[curve->key_mask[0] & time->time_mask];
    break;
  case 1:
    key = NuAnimDataBitCount[curve->key_mask[1] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 2:
    key = NuAnimDataBitCount[curve->key_mask[2] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 3:
    key = NuAnimDataBitCount[curve->key_mask[3] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[2]] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  }
  first = &curve->keys[key - 1];
  if (curve->flags & 1) {
    if ((curve->flags & 2) && key - 1 < curve->key_count &&
        (f64)time->time - first->time > (f64)first[1].time - time->time) {
      result = first[1].value;
    } else {
      result = first->value;
    }
    return result;
  }
  t = (time->time - first->time) * first->reciprocal_span;
  span = first[1].time - first->time;
  tangent0 = first->tangent * span;
  tangent1 = first[1].tangent * span;
  delta = first->value - first[1].value;
  polynomial = (delta * 2.0 + tangent0 + tangent1) * t - delta * 3.0 -
               tangent0 * 2.0 - tangent1;
  result = (polynomial * (f64)t + tangent0) * t + first->value;
  return result;
}

#include "../numath/numtx.h"

#define ANI3_NODE_SCALE 0x8

#define ANI3_NODE_ROTATION 0x1

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANGVEC { // size 0xc
  NUANG x;                // 0x0
  NUANG y;                // 0x4
  NUANG z;                // 0x8
} NUANGVEC;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_SET { // size 0x10
  u32 flags;                       // 0x0
  f32 *constants;                  // 0x4
  NUANIM_LEGACY_CURVE **curves;    // 0x8
  i8 curve_count;                  // 0xc
  u8 unknown_0d[3];                // 0xd
} NUANIM_LEGACY_SET;

static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

void NuMtxTranslate(numtx_s *m, nuvec_s *v);

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);

void NuMtxSetIdentity(numtx_s *m);

void NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a6c0
void NuAnimCurveSetApplyToMatrix(NUANIM_LEGACY_SET *set, NUANIM_TIME2 *time,
                                 NUMTX *matrix) {
  NUVEC rotation;
  NUVEC translation;
  NUVEC scale;
  NUANGVEC angles;
  if (set->flags & ANI3_NODE_ROTATION) {
    if (set->curves[3] != NULL) {
      rotation.x = NuAnimCurveCalcVal2(set->curves[3], time);
    } else {
      rotation.x = set->constants[3];
    }
    if (set->curves[4] != NULL) {
      rotation.y = NuAnimCurveCalcVal2(set->curves[4], time);
    } else {
      rotation.y = set->constants[4];
    }
    if (set->curves[5] != NULL) {
      rotation.z = NuAnimCurveCalcVal2(set->curves[5], time);
    } else {
      rotation.z = set->constants[5];
    }
    angles.x = (i32)(rotation.x * 10430.378f);
    angles.y = (i32)(rotation.y * 10430.378f);
    angles.z = (i32)(rotation.z * 10430.378f);
    NuMtxSetRotateXYZVU0(matrix, &angles);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if (set->flags & ANI3_NODE_SCALE) {
    if (set->curves[6] != NULL) {
      scale.x = NuAnimCurveCalcVal2(set->curves[6], time);
    } else {
      scale.x = set->constants[6];
    }
    if (set->curves[7] != NULL) {
      scale.y = NuAnimCurveCalcVal2(set->curves[7], time);
    } else {
      scale.y = set->constants[7];
    }
    if (set->curves[8] != NULL) {
      scale.z = NuAnimCurveCalcVal2(set->curves[8], time);
    } else {
      scale.z = set->constants[8];
    }
    NuMtxPreScaleVU0(matrix, &scale);
  }
  if (set->curves[0] != NULL) {
    translation.x = NuAnimCurveCalcVal2(set->curves[0], time);
  } else {
    translation.x = set->constants[0];
  }
  if (set->curves[1] != NULL) {
    translation.y = NuAnimCurveCalcVal2(set->curves[1], time);
  } else {
    translation.y = set->constants[1];
  }
  if (set->curves[2] != NULL) {
    translation.z = NuAnimCurveCalcVal2(set->curves[2], time);
  } else {
    translation.z = set->constants[2];
  }
  NuMtxTranslate(matrix, &translation);
  Nu3dIncludesMtxFlipZ(matrix);
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_HEADER {  // size 0x10
  f32 duration;                        // 0x0
  u32 unknown_04;                      // 0x4
  i32 chunk_count;                     // 0x8
  struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

f32 NuFloor(f32 value);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070af80
void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame,
                        NUANIM_TIME2 *time) {
  i32 chunk_frame;
  u32 shift;
  if (frame >= animation->duration) {
    if (animation->duration == 1.0f) {
      time->time = 1.0f;
      time->chunk = 0;
      time->time_byte = 0;
      time->time_mask = 1;
      return;
    }
    time->time = animation->duration - (f64)0.01f;
  } else if (frame < 1.0f) {
    time->time = 1.0f;
  } else {
    time->time = frame;
  }
  time->chunk = ((i32)time->time - 1) >> 5;
  if (time->chunk >= animation->chunk_count) {
    time->chunk = animation->chunk_count - 1;
  }
  time->time_offset = time->time - (i32)((u32)time->chunk << 5);
  chunk_frame = (i32)NuFloor(time->time_offset) - 1;
  time->chunk_frame = chunk_frame;
  time->time_byte = (u8)(chunk_frame / 8);
  shift = (u32)(chunk_frame % 8 + 1);
  time->time_mask = (u8)((1 << shift) - 1);
}
