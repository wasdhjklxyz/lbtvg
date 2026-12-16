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

extern i32 g_nuInstSurfGeomUnk009a2464;

// FUNCTION: LEGOBATMAN 0x00709dc0
i32 NuInstSurfGeom_GetUnk009a2464(void) { return g_nuInstSurfGeomUnk009a2464; }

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

struct InstSurfSlot {
  void *x0;
  char b4;
  char pad[0x12e4 - 5];
  i32 owner;
};

struct InstSurfSlots {
  InstSurfSlot *first;
  InstSurfSlot *items[32];
  i32 count;
  void ReleaseAll();
  bool Add(InstSurfSlot *slot);
};

struct InstSurfEntry44 {
  void *key;
  char pad[0x28];
};
extern i32 g_unk029f3ec0;
extern InstSurfEntry44 *g_unk029f3ec4;
// FUNCTION: LEGOBATMAN 0x0070a1e0
InstSurfEntry44 *FUN_0070a1e0(void *key) {
  for (i32 i = 0; i < g_unk029f3ec0; i++) {
    if (key == g_unk029f3ec4[i].key)
      return &g_unk029f3ec4[i];
  }
  return 0;
}

struct IsgHead {
  char pad0[4];
  i32 idx;
  char pad8[4];
  char *arr;
};
struct IsgSurf {
  i32 id;
  char pad[0x18];
};
struct IsgKey {
  char pad0[4];
  u32 count;
  u32 surf_count;
  char *items;
  IsgSurf *surfs;
  IsgSurf *Find(i32 *item) {
    IsgSurf *found = 0;
    IsgSurf *p = surfs;
    u32 n = surf_count;
    if (n != 0) {
      i32 id = *item;
      do {
        if (p->id == id)
          found = p;
        p++;
      } while (--n);
    }
    return found;
  }
};
struct IsgEntry {
  IsgHead *head;
  i32 f4;
  char pad8[4];
  void *fc;
  char pad10[0x14];
  i32 f24;
};
extern i32 g_unk00adf68c;
extern i32 g_unk009a246c;
extern i32 g_unk009a2470;
extern i32 g_unk009a2474;
bool FUN_006f4920(void *arg, void *b, void *c, bool d);
u8 FUN_006e9c90(void *a, void *b, i32 *c);
i32 PcUpdateGeometryDistances(void *output, void *items, i32 count);
i32 FUN_006e9f50(void *a, void *b, i32 c, i32 d);
i32 FUN_006e9250(void *p, i32 *arg);
i32 NuMovieGrabCopyEntries(void *src, void *dest, i32 count);
i32 FUN_006e9280(void *p);

// STUB: LEGOBATMAN 0x0070a220
i32 FUN_0070a220(IsgKey *key, void *b, void *c) {
  IsgEntry *entry = (IsgEntry *)FUN_0070a1e0(key);
  bool flag;
  i32 out;
  i32 last;
  u32 i;
  i32 buf;
  if (entry == 0)
    return 0;
  if (entry->f24 >= g_unk00adf68c)
    return 1;
  if (g_unk009a2470 == 0)
    return 1;
  flag = *(u8 *)(entry->head->arr + entry->head->idx * 0x78 - 0x64) > 0;
  out = 0;
  last = -1;
  for (i = 0; i < key->count; i++) {
    IsgSurf *found = key->Find((i32 *)(key->items + i * 0x78));
    if (found != 0) {
      if (g_unk009a246c == 1 && found->id != last) {
        if (!FUN_006f4920(found, b, c, flag))
          return 0;
        last = found->id;
      }
      if (g_unk009a2470 == 1) {
        if (!FUN_006e9c90(entry, key->items + i * 0x78, &out))
          return 0;
      }
    }
  }
  if (!PcUpdateGeometryDistances((void *)g_nuInstSurfGeomUnk029f3ed8, entry->fc,
                                 out = entry->f4))
    return 0;
  if (g_unk009a2474) {
    if (!FUN_006e9f50(entry->fc, (void *)g_nuInstSurfGeomUnk029f3ed8, 0,
                      out - 1))
      return 0;
  }
  buf = 0;
  if (!FUN_006e9250(entry, &buf))
    return 0;
  if (!NuMovieGrabCopyEntries(entry, (void *)buf, out))
    return 0;
  if (!FUN_006e9280(entry))
    return 0;
  entry->f24 = g_unk00adf68c;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0070a420
bool InstSurfSlots::Add(InstSurfSlot *slot) {
  if (slot != NULL && slot->owner == 0 && slot->b4 != 0) {
    bool ok = true;
    if (slot->x0 == NULL) {
      first = slot;
    } else {
      items[count++] = slot;
    }
    slot->owner = ok;
    return ok;
  }
  return false;
}

// FUNCTION: LEGOBATMAN 0x0070a470
void InstSurfSlots::ReleaseAll() {
  i32 i;
  if (first != NULL) {
    first->owner = NULL;
    first = NULL;
  }
  for (i = 0; i != count; ++i) {
    items[i]->owner = NULL;
    items[i] = NULL;
  }
  count = 0;
}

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

struct HdrView {
  u32 magic;
  u16 w4;
  char pad6[0x34 - 6];
  u32 f34;
  u32 pad38;
  i32 f3c;
};
struct SubView {
  i16 count;
  char pad2[2];
  char *base;
};
// STUB: LEGOBATMAN 0x0070ae40
i32 FUN_0070ae40(HdrView *h) {
  HdrView *p = h;
  u32 r;
  if (h->magic < 0x414e4938) {
    while (p->f3c != 0)
      p = (HdrView *)((char *)p + p->f3c);
    r = p->f34;
    if (r == 0)
      return r;
    return (i32)(r + p->w4 - (u32)h);
  }
  SubView *s = (SubView *)h->f3c;
  return (i32)(s->base + s->count * 4 - (char *)h);
}

struct RelocHdr {
  u32 magic;
  char pad4[0x20];
  u32 f24, f28, f2c, f30, f34, f38;
  i32 f3c;
};
struct RelocSub {
  i16 count;
  char pad2[2];
  u32 *items;
};

// FUNCTION: LEGOBATMAN 0x0070ae80
void FUN_0070ae80(RelocHdr *h, i32 d) {
  if (h->magic < 0x414e4938) {
    while (1) {
      if (h->f24)
        h->f24 += d;
      if (h->f28)
        h->f28 += d;
      if (h->f2c)
        h->f2c += d;
      if (h->f30)
        h->f30 += d;
      if (h->f34)
        h->f34 += d;
      if (h->f38)
        h->f38 += d;
      if (h->f3c == 0)
        return;
      h = (RelocHdr *)((char *)h + h->f3c);
    }
  }
  h->f3c += d;
  RelocSub *s = (RelocSub *)h->f3c;
  s->items = (u32 *)((char *)s->items + d);
  s = (RelocSub *)h->f3c;
  u32 *items = s->items;
  i32 n = s->count;
  i32 i = 0;
  for (i = 0; i < n; i++) {
    items[i] += d;
    *((char *)items[i] + 0x12) = 0;
  }
  for (i = 0; i < n; i++) {
    char *e = (char *)items[i];
    if (e[0x12] == 0) {
      e[0x12] = 1;
      u32 *q = (u32 *)e;
      if (q[9])
        q[9] += d;
      if (q[10])
        q[10] += d;
      if (q[11])
        q[11] += d;
      if (q[12])
        q[12] += d;
      if (q[13])
        q[13] += d;
      if (q[14])
        q[14] += d;
    }
  }
}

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

struct AnimHdrView {
  f32 duration;
  u32 unknown_04;
  i16 chunk_count;
  u16 frames;
};

// STUB: LEGOBATMAN 0x0070b060
void NuAnimDataCalcTimeV2(AnimHdrView *animation, f32 frame,
                          NUANIM_TIME2 *time) {
  i32 chunk_frame;
  u32 shift;
  if (((*(u32 *)animation) & 0xffffff00) == 0x414e4900) {
    if (!(frame >= 1.0f)) {
      time->time = 1.0f;
    } else if (!((f32)animation->frames > frame)) {
      time->time = (f32)animation->frames - (f64)0.01f;
    } else {
      time->time = frame;
    }
    return;
  }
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
