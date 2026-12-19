// batman/unk_00608b00.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gizmo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stdlib.h>

// FUNCTION: LEGOBATMAN 0x00608b00
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00608b20
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00608bc0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00608bd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00608b00(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's PushBlocks file (.. PushBlocks
// RegisterGizmo 0x60c5d0); callbacks named by their RegisterGizmo slot.

#include "../nu2api/numath/numtx.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

struct PUSHBOUNDS {
  nuvec_s min;
  nuvec_s max;
};

typedef struct PUSHBLOCK_s {
  f32 ground_offset; // 0x00
  f32 ground_height; // 0x04
  u8 pad8[4];
  f32 settled_height; // 0x0c
  i8 terrain_info[4]; // 0x10
  union {
    i8 bytes[4];
    u32 word;
  } extra_terrain_info;                 // 0x14
  u32 previous_extra_terrain_info;      // 0x18
  struct PUSHBLOCK_s *supporting_block; // 0x1c
  u8 pad20[4];
  nuhspecial_s special; // 0x24
  void *pushing_object; // 0x30
  i32 platform_id;      // 0x34
  u8 pad38[0x40 - 0x38];
  f32 f40;                 // 0x40
  char name[0x10];         // 0x44
  nuvec_s *snap_positions; // 0x54
  nuvec_s *position;       // 0x58
  nuhspecial_s parts[1];   // 0x5c, num_parts of them
  u8 pad68[0x74 - 0x68];
  nuvec_s origins[2]; // 0x74
  u8 pad8c[0xa4 - 0x8c];
  nuvec_s velocity;        // 0xa4
  nuvec_s target_velocity; // 0xb0
  nuvec_s snap_origin;     // 0xbc
  PUSHBOUNDS bounds;       // 0xc8
  f32 fe0;                 // 0xe0
  union {
    u32 flags; // 0xe4
    struct {
      u32 flags_lo : 12;
      u32 anim_count : 3; // 0xe4 bits 12-14
      u32 flags_mid : 3;
      u32 visible : 1; // 0xe4 bit 18
      u32 b19 : 1;
      u32 b20 : 1;
      u32 b21 : 1;
      u32 b22 : 1;
      u32 b23 : 1;
      u32 active : 1; // 0xe4 bit 24
      u32 b25 : 1;
      u32 b26 : 1;
      u32 b27 : 1;
      u32 b28 : 1;
      u32 b29 : 1;
      u32 b30 : 1;
      u32 b31 : 1;
    };
  };
  u32 c0 : 1; // 0xe8
  u32 c1 : 1;
  u32 c2 : 1;
  u32 c3 : 1;
  u8 complete;    // 0xec, bit n = target n reached
  u8 num_parts;   // 0xed
  u8 num_outputs; // 0xee
  u8 padef[0xf4 - 0xef];
} PUSHBLOCK;

typedef struct PUSHBLOCKPROGRESS_s {
  u8 a0[0x10];        // 0x00, complete per block
  u32 f10[1];         // 0x10, visible bits
  u32 f14[1];         // 0x14, b25 bits
  u32 f18[1];         // 0x18, stored bits
  nuvec_s pos[3][16]; // 0x1c, block then its parts
} PUSHBLOCKPROGRESS;

// GLOBAL: LEGOBATMAN 0x00962f9c
extern char PushBlock_OutputNameBuf[];

i32 NuStrLen(const char *s);
void NuStrCat(char *dst, const char *src);
char *NuIToA(i32 value, char *buffer, i32 radix);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void PushBlocks_ResetUnk00608d30(void *world, void *progress);
void PushBlock_ActivateUnk00608c40(WORLDINFO_s *world, PUSHBLOCK *block,
                                   i32 index);
void PushBlocks_Update(void *world, void *unused, f32 dt);

struct PushBlockDirView {
  char pad0[0xa4];
  nuvec_s dir;
  char padb0[0xe4 - 0xb0];
  u32 flags;
};
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

// FUNCTION: LEGOBATMAN 0x00608bf0
void PushBlock_SetDirection(PushBlockDirView *block, nuvec_s *v) {
  if (block != NULL) {
    block->dir.x = -v->x;
    block->dir.y = -v->y;
    block->dir.z = -v->z;
    NuVecScale(&block->dir, &block->dir, 0.005f);
    block->flags |= 0x80;
  }
}

struct Unk60a2f0Ent {
  char pad0[0x58];
  f32 *pos;
  char pad5c[0xe4 - 0x5c];
  u32 flags;
  char padE8[0xf4 - 0xe8];
};
struct Unk60a2f0Ctx {
  char pad0[0x47d0];
  Unk60a2f0Ent *ents;
  i32 count;
};

struct Unk608c40Vec {
  u32 x, y, z;
};
struct Unk608c40View {
  char pad0[0x24];
  nuhspecial_s special;
  i32 i30;
  i32 i34;
  char pad38[0x54 - 0x38];
  f32 *p54;
  f32 *p58;
  char pad5c[0xc8 - 0x5c];
  Unk608c40Vec min;
  Unk608c40Vec max;
  char pade0[4];
  u32 flags;
  char pade8[4];
  u8 complete;
};
extern "C" i32 FindPlatInst(i32 instance);
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
void FUN_005b1100(nuhspecial_s *sp, f32 f);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
int NuSpecialExistsFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
extern Unk608c40Vec g_unk00aca774;
extern i32 g_unk00aca780;

// FUNCTION: LEGOBATMAN 0x00608c40
void PushBlock_ActivateUnk00608c40(WORLDINFO_s *world, PUSHBLOCK *block,
                                   i32 index) {
  Unk608c40View *b = (Unk608c40View *)block;
  b->i34 = FindPlatInst(NuSpecialGetInstanceix(&b->special));
  FUN_005b1100(&b->special, 1.0f);
  b->flags &= 0xfdfc70f2;
  b->i30 = 0;
  b->complete = 0;
  if (NuSpecialExistsFn(&b->special)) {
    NuSpecialGetBounds(&b->special, (nuvec_s *)&b->min, (nuvec_s *)&b->max);
    Unk608c40Vec *m =
        (Unk608c40Vec *)((f32 *)NuSpecialGetInstanceMtx(&b->special) + 12);
    b->p58 = (f32 *)m;
    if ((b->flags & 0x7000) > 0 && g_unk00aca780 == 0) {
      *m = *(Unk608c40Vec *)b->p54;
    }
  } else {
    b->min = g_unk00aca774;
    b->max = g_unk00aca774;
    b->p58 = (f32 *)&g_unk00aca774;
  }
}

void *NuSpecialGetInstAnim(nuhspecial_s *sp);
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);
void NuSpecialUpdate(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x00608d30
void PushBlocks_ResetUnk00608d30(void *world_ptr, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  PUSHBLOCK *block = world->pushblocks;
  if (block == NULL) {
    return;
  }
  PUSHBLOCKPROGRESS *progress = (PUSHBLOCKPROGRESS *)progress_ptr;
  for (i32 index = 0; index < world->pushblock_count; ++index, ++block) {
    if (progress != NULL && index < 16) {
      const i32 word = index / 32;
      const u32 bit = 1u << (index & 31);
      block->b25 = (progress->f14[word] & bit) != 0;
      block->visible = (progress->f10[word] & bit) != 0;
      if (block->visible == 0) {
        NuSpecialSetVisibility(&block->special, 0);
        block->visible = 0;
        for (i32 part = 0; part < block->num_parts; ++part) {
          NuSpecialSetVisibility(&block->parts[part], 0);
        }
      }
      if ((progress->f18[word] & bit) != 0) {
        void *animation = NuSpecialGetInstAnim(&block->special);
        if (block->visible == 0 && animation != NULL) {
          NUMTX evaluated;
          NUMTX *matrix = NuSpecialGetInstanceMtx(&block->special);
          EvalAnim(&block->special, 1.0f, &evaluated, 0);
          *(nuvec_s *)&matrix->m30 = *(nuvec_s *)&evaluated.m30;
          NuSpecialUpdate(&block->special);
          for (i32 part = 0; part < block->num_parts; ++part) {
            nuhspecial_s *special = &block->parts[part];
            if (special != NULL) {
              matrix = NuSpecialGetInstanceMtx(special);
              EvalAnim(special, 1.0f, &evaluated, 0);
              *(nuvec_s *)&matrix->m30 = *(nuvec_s *)&evaluated.m30;
              NuSpecialUpdate(special);
            }
          }
        } else {
          NUMTX *matrix = NuSpecialGetInstanceMtx(&block->special);
          *(nuvec_s *)&matrix->m30 = progress->pos[0][index];
          NuSpecialUpdate(&block->special);
          for (i32 part = 0; part < block->num_parts; ++part) {
            nuhspecial_s *special = &block->parts[part];
            if (special != NULL) {
              matrix = NuSpecialGetInstanceMtx(special);
              *(nuvec_s *)&matrix->m30 = progress->pos[part + 1][index];
              NuSpecialUpdate(special);
            }
          }
        }
      }
      block->complete = progress->a0[index];
    }
  }
}

struct Unk609660Obj {
  char pad0[0x30];
  void *p30;
  char pad1[0xe4 - 0x34];
  u32 flags;
};
struct Unk609660Src {
  char pad0[0x9db];
  char b9db;
};
struct Unk608fc0Obj {
  char pad0[0x5a];
  u16 facing; // 0x5a
  char pad5c[0x80 - 0x5c];
  nuvec_s collision; // 0x80
  char pad8c[0x194 - 0x8c];
  f32 upper_y; // 0x194
  char pad198[0x1a0 - 0x198];
  f32 lower_y; // 0x1a0
  char pad1a4[0x1dc - 0x1a4];
  f32 radius; // 0x1dc
  char pad1e0[0x9db - 0x1e0];
  char context; // 0x9db
};
// GLOBAL: LEGOBATMAN 0x009604b0
extern i32 g_unk009604b0;
// GLOBAL: LEGOBATMAN 0x00963050
extern u16 g_unk00963050;
// GLOBAL: LEGOBATMAN 0x00962f84
extern f32 g_unk00962f84;
int FUN_0070f780(nuhspecial_s *sp);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
static __inline f32 PushblocksFabs(f32 value) {
  f32 result;
  *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
  return result;
}

// FUNCTION: LEGOBATMAN 0x00608fc0
Unk609660Obj *FUN_00608fc0(WORLDINFO_s *world, Unk608fc0Obj *object,
                           f32 range) {
  if (world == NULL || world->pushblocks == NULL ||
      world->pushblock_count == 0 || g_unk009604b0 == -1 ||
      object->context != g_unk009604b0) {
    return NULL;
  }
  f32 max_y = object->upper_y;
  u16 facing = object->facing;
  f32 min_y = object->lower_y;
  f32 adjust = max_y - min_y;
  adjust *= 0.25;
  max_y -= adjust;
  min_y += adjust;
  i32 mode;
  PUSHBLOCK *nearest = NULL;
  if (facing == 0 || facing > 0x10000 - g_unk00963050 ||
      (facing > 0 && facing < g_unk00963050)) {
    mode = 2;
  } else if (facing == 0x4000 || (facing > 0x4000 - g_unk00963050 &&
                                  facing < 0x4000 + g_unk00963050)) {
    mode = 0;
  } else if (facing == 0x8000 || (facing > 0x8000 - g_unk00963050 &&
                                  facing < 0x8000 + g_unk00963050)) {
    mode = 3;
  } else if (facing == 0xc000 || (facing > 0xc000 - g_unk00963050 &&
                                  facing < 0xc000 + g_unk00963050)) {
    mode = 1;
  } else {
    return NULL;
  }
  f32 nearest_dist = 1000000000.0f;
  nearest = NULL;
  f32 gap = 0.0f;
  for (i32 i = 0; i < world->pushblock_count; ++i) {
    PUSHBLOCK *block = &world->pushblocks[i];
    if (NuSpecialExistsFn(&block->special) != 0) {
      if (FUN_0070f780(&block->special) == 0) {
        continue;
      }
      if (NuSpecialGetVisibilityFn(&block->special) == 0) {
        continue;
      }
    }
    if ((block->flags & 0x6000100u) != 0) {
      continue;
    }
    nuvec_s bmin = block->bounds.min;
    nuvec_s bmax = block->bounds.max;
    f32 top = block->position->y + PushblocksFabs(bmax.y);
    f32 bottom = block->position->y - PushblocksFabs(bmin.y);
    if (top > max_y && bottom > max_y) {
      continue;
    }
    if (min_y > top && min_y > bottom) {
      continue;
    }
    nuvec_s pos = *block->position;
    f32 dx = pos.x - object->collision.x;
    nuvec_s delta;
    delta.x = dx;
    delta.y = pos.y - object->collision.y;
    f32 dz = pos.z - object->collision.z;
    delta.z = dz;
    switch (mode) {
    case 0: {
      f32 bound;
      gap = delta.x - PushblocksFabs(bmin.x);
      bound = bmin.z + pos.z - g_unk00962f84;
      if (object->collision.z <= bound) {
        continue;
      }
      bound = pos.z + bmax.z - g_unk00962f84;
      if (object->collision.z >= bound) {
        continue;
      }
      if ((block->flags & 0x200000u) != 0) {
        continue;
      }
      if ((block->flags & 0x100000u) != 0 && (block->flags & 0x800000u) != 0) {
        continue;
      }
      break;
    }
    case 1: {
      f32 bound;
      gap = PushblocksFabs(delta.x) - bmax.x;
      bound = bmax.z + pos.z - g_unk00962f84;
      if (object->collision.z >= bound) {
        continue;
      }
      bound = pos.z + bmin.z - g_unk00962f84;
      if (object->collision.z <= bound) {
        continue;
      }
      if ((block->flags & 0x200000u) != 0) {
        continue;
      }
      if ((block->flags & 0x100000u) != 0 && (block->flags & 0x400000u) != 0) {
        continue;
      }
      break;
    }
    case 2: {
      f32 bound;
      gap = delta.z - PushblocksFabs(bmin.z);
      bound = bmax.x + pos.x - g_unk00962f84;
      if (object->collision.x >= bound) {
        continue;
      }
      bound = pos.x + bmin.x - g_unk00962f84;
      if (object->collision.x <= bound) {
        continue;
      }
      if ((block->flags & 0x100000u) != 0) {
        continue;
      }
      if ((block->flags & 0x200000u) != 0 && (block->flags & 0x800000u) != 0) {
        continue;
      }
      break;
    }
    case 3: {
      f32 bound;
      gap = PushblocksFabs(delta.z) - bmax.z;
      bound = bmin.x + pos.x - g_unk00962f84;
      if (object->collision.x <= bound) {
        continue;
      }
      bound = pos.x + bmax.x - g_unk00962f84;
      if (object->collision.x >= bound) {
        continue;
      }
      if ((block->flags & 0x100000u) != 0) {
        continue;
      }
      if ((block->flags & 0x200000u) != 0 && (block->flags & 0x400000u) != 0) {
        continue;
      }
      break;
    }
    }
    if (gap > (object->radius + g_unk00962f84) * 2.0f) {
      continue;
    }
    u16 yaw = NuAtan2D(dx, dz);
    NuVecRotateY(&delta, &delta, 0x4000 - yaw);
    u16 pitch = NuAtan2D(delta.x, delta.y);
    i32 pitch_diff = 0x4000 - pitch;
    u16 pitch_abs = (u16)abs(pitch_diff);
    i32 yaw_diff = (i16)(yaw - object->facing);
    u16 yaw_abs = (u16)abs(yaw_diff);
    if (yaw_abs > 0x2000) {
      continue;
    }
    if (pitch_abs > 0x4000) {
      continue;
    }
    gap = dx * dx + dz * dz;
    if (gap < range && gap < nearest_dist) {
      nearest_dist = gap;
      nearest = block;
    }
  }
  return (Unk609660Obj *)nearest;
}
void FUN_004013ca(void *a, void *b, i32 c);

// FUNCTION: LEGOBATMAN 0x00609660
i32 FUN_00609660(Unk609660Src *src) {
  Unk609660Obj *o = FUN_00608fc0(g_unk00960894, (Unk608fc0Obj *)src, 2.0f);
  if (o != 0) {
    u32 f = o->flags;
    if ((f & 0x1000000) != 0) {
      o->flags = f | 1;
      o->p30 = src;
      FUN_004013ca(src, (char *)src + 0x80, 0);
      return 1;
    }
  } else {
    src->b9db = (char)0xff;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00aca790
extern f32 g_unk00aca790;
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

// STUB: LEGOBATMAN 0x006096c0
// Same compare/branch logic as the original; only the order of the struct
// copies (offset / minimum / maximum) differs. See brain/fn/006096c0.md.
PUSHBLOCK *FUN_006096c0(void *world_ptr, void *block_ptr, i32 excluded,
                        PUSHBLOCK **support) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  PUSHBLOCK *block = (PUSHBLOCK *)block_ptr;
  nuvec_s *position = block->position;
  i32 i;
  if (support != NULL) {
    *support = NULL;
  }
  for (i = 0; i < world->pushblock_count; ++i) {
    PUSHBLOCK *other;
    i32 overlap_x;
    i32 overlap_y;
    i32 overlap_z;
    if (i == excluded) {
      continue;
    }
    other = &world->pushblocks[i];
    if ((other->flags & 0x2000000u) != 0) {
      continue;
    }
    if (NuSpecialGetVisibilityFn(&other->special) == 0) {
      continue;
    }
    nuvec_s offset = *position;
    offset.x -= other->position->x;
    offset.y -= other->position->y;
    offset.z -= other->position->z;
    nuvec_s minimum = other->bounds.min;
    nuvec_s maximum = other->bounds.max;
    minimum.x -= block->bounds.max.x;
    minimum.y -= block->bounds.max.y;
    minimum.z -= block->bounds.max.z;
    maximum.x -= block->bounds.min.x;
    maximum.y -= block->bounds.min.y;
    maximum.z -= block->bounds.min.z;
    if (g_unk00aca790 > 0.0f) {
      minimum.x += g_unk00aca790;
      minimum.y += g_unk00aca790;
      minimum.z += g_unk00aca790;
      maximum.x -= g_unk00aca790;
      maximum.y -= g_unk00aca790;
      maximum.z -= g_unk00aca790;
    }
    overlap_x = offset.x > minimum.x + g_unk00962f84 &&
                offset.x < maximum.x - g_unk00962f84;
    overlap_y = offset.y > minimum.y && offset.y < maximum.y;
    overlap_z = offset.z > minimum.z + g_unk00962f84 &&
                offset.z < maximum.z - g_unk00962f84;
    if (support != NULL && overlap_x && overlap_z) {
      f32 gap = offset.y - maximum.y;
      if (gap > 0.0f) {
        if (*support != NULL) {
          PUSHBLOCK *previous = *support;
          f32 previous_gap;
          offset = *position;
          offset.y -= previous->position->y;
          maximum = previous->bounds.max;
          maximum.y -= block->bounds.min.y;
          if (g_unk00aca790 > 0.0f) {
            maximum.y -= g_unk00aca790;
          }
          previous_gap = offset.y - maximum.y;
          if (previous_gap > gap) {
            other->supporting_block = previous;
            *support = other;
          }
        } else {
          *support = other;
        }
      }
    }
    if (overlap_x && overlap_y && overlap_z) {
      return other;
    }
  }
  return NULL;
}

void NuSpecialUpdate(nuhspecial_s *special);

// STUB: LEGOBATMAN 0x00609a00
// Logic matches; the other-block bounds locals sit in a different frame order
// and the y adds load their operands the other way round. See
// brain/fn/00609a00.md.
void FUN_00609a00(void *world_ptr, void *block_ptr, i32 excluded,
                  nuvec_s *delta) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  PUSHBLOCK *block = (PUSHBLOCK *)block_ptr;
  nuvec_s *position;
  PUSHBOUNDS box;
  i32 index;
  if ((block->flags & 0x400u) != 0) {
    return;
  }
  position = block->position;
  box = block->bounds;
  box.min.x += position->x;
  box.min.y += position->y;
  box.min.z += position->z;
  box.max.x += position->x;
  box.max.y += position->y;
  box.max.z += position->z;
  for (index = 0; index < world->pushblock_count; ++index) {
    PUSHBLOCK *other;
    nuvec_s *other_position;
    PUSHBOUNDS other_box;
    PUSHBOUNDS test;
    if (index == excluded) {
      continue;
    }
    other = &world->pushblocks[index];
    if ((other->flags & 0x04000000u) != 0 || (other->flags & 0x40000u) == 0) {
      continue;
    }
    other_position = other->position;
    if (other_position->y <= position->y) {
      continue;
    }
    other_box = other->bounds;
    test = box;
    test.min.x -= other_box.max.x;
    test.min.z -= other_box.max.z;
    test.max.x -= other_box.min.x;
    test.max.z -= other_box.min.z;
    if (g_unk00962f84 > 0.0f) {
      test.min.x = g_unk00962f84 + test.min.x;
      test.min.z += g_unk00962f84;
      test.max.x = test.max.x - g_unk00962f84;
      test.max.z = test.max.z - g_unk00962f84;
    }
    if (!(other_position->x >= test.min.x) ||
        !(other_position->x <= test.max.x) ||
        !(other_position->z >= test.min.z) ||
        !(other_position->z <= test.max.z)) {
      continue;
    }
    other->snap_origin = *other_position;
    other_position->x += delta->x;
    other_position->y -= delta->y;
    other->ground_offset -= delta->y;
    other_position->z = delta->z + other_position->z;
    other->flags |= 4u;
    if (FUN_006096c0(world_ptr, other, index, &other->supporting_block) !=
        NULL) {
      other->flags |= 0x400u;
    }
    NuSpecialUpdate(&other->special);
  }
}

struct Unk609cc0Pad {
  void *pad0;
};
struct Unk609cc0Pl {
  char pad0[0x112c];
  Unk609cc0Pad *p112c;
};
extern "C" i32 qrand(void);
f32 NuFmod(f32 a, f32 b);
void NewRumble(void *pad, f32 strength, i32 frames);
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00963058
extern f32 g_unk00963058;
// GLOBAL: LEGOBATMAN 0x00963054
extern f32 g_unk00963054;
void FUN_00609a00(void *world_ptr, void *block_ptr, i32 excluded,
                  nuvec_s *delta);

// STUB: LEGOBATMAN 0x00609cc0
// Logic matches; the matrix translation write keeps a pointer (add eax, 0x30)
// in the original and the tail merges its stack cleanup differently. See
// brain/fn/00609cc0.md.
void FUN_00609cc0(void *world_ptr, void *block_ptr, i32 index,
                  nuvec_s *velocity) {
  PUSHBLOCK *block = (PUSHBLOCK *)block_ptr;
  nuvec_s delta;
  PUSHBLOCK *hit;
  i32 j;
  delta.x = velocity->x;
  delta.y = 0.0f;
  delta.z = velocity->z;
  block->position->x += delta.x;
  block->position->z += delta.z;
  NuSpecialUpdate(&block->special);
  for (j = 0; j < block->num_parts; ++j) {
    NUMTX *matrix = NuSpecialGetInstanceMtx(&block->parts[j]);
    nuvec_s position = *block->position;
    matrix->m30 = block->origins[j].x + position.x;
    f32 *m = &matrix->m30;
    m[1] = block->origins[j].y + position.y;
    m[2] = block->origins[j].z + position.z;
    NuSpecialUpdate(&block->parts[j]);
  }
  if (FUN_006096c0(world_ptr, block_ptr, index, &block->supporting_block) !=
      NULL) {
    block->flags |= 0x400u;
  } else {
    FUN_00609a00(world_ptr, block_ptr, index, &delta);
    if (block->pushing_object != NULL &&
        (PushblocksFabs(delta.x) > 0.001f ||
         PushblocksFabs(delta.z) > 0.001f) &&
        NuFmod(g_unk00a96020, g_unk00963058) < g_unk00963054) {
      NewRumble(((Unk609cc0Pl *)block->pushing_object)->p112c->pad0,
                (f32)((f64)qrand() * 0.000015259021893143654 * (f64)0.05f), 0);
    }
  }
  if ((block->flags & 8u) != 0) {
    delta.x = 0.0f;
    delta.y = velocity->y;
    delta.z = 0.0f;
    block->position->y -= delta.y;
    block->ground_offset -= delta.y;
    hit = FUN_006096c0(world_ptr, block_ptr, index, &block->supporting_block);
    if (hit != NULL) {
      PUSHBLOCK *other = hit;
      block->settled_height = other->position->y + other->bounds.max.y;
      block->flags |= 0x800u;
      NuSpecialUpdate(&block->special);
      return;
    }
    FUN_00609a00(world_ptr, block_ptr, index, &delta);
    NuSpecialUpdate(&block->special);
  }
}

// FUNCTION: LEGOBATMAN 0x00609f20
i32 FUN_00609f20(void *world_ptr, void *block_ptr, nuvec_s *points,
                 f32 *heights) {
  PUSHBLOCK *block = (PUSHBLOCK *)block_ptr;
  i32 i;
  i32 j;
  if (points == NULL || heights == NULL) {
    return 0;
  }
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  heights[0] = -10000.0f;
  heights[1] = -10000.0f;
  heights[2] = -10000.0f;
  heights[3] = -10000.0f;
  for (i = 0; i < world->pushblock_count; ++i) {
    PUSHBLOCK *other = &world->pushblocks[i];
    nuvec_s min;
    nuvec_s max;
    if (other == block) {
      continue;
    }
    max = min = *other->position;
    min.x -= PushblocksFabs(other->bounds.min.x);
    min.z -= PushblocksFabs(other->bounds.min.z);
    max.x += PushblocksFabs(other->bounds.max.x);
    max.y += PushblocksFabs(other->bounds.max.y);
    max.z += PushblocksFabs(other->bounds.max.z);
    for (j = 0; j < 4; ++j) {
      if (points[j].x > min.x && points[j].x < max.x && points[j].z > min.z &&
          points[j].z < max.z) {
        heights[j] = max.y;
      }
    }
  }
  return 1;
}

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x0060a190
i32 FUN_0060a190(void *world_ptr, void *block_ptr, nuvec_s *position,
                 i32 excluded) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  PUSHBLOCK *block = (PUSHBLOCK *)block_ptr;
  nuvec_s centre;
  f32 radius;
  NuSpecialGetRadius(&block->special, &centre, &radius);
  radius *= radius;
  for (i32 i = 0; i < world->pushblock_count; ++i) {
    PUSHBLOCK *other;
    nuvec_s minimum;
    nuvec_s maximum;
    f32 other_radius;
    f32 x;
    f32 z;
    f32 sum;
    f32 distance;
    if (i == excluded) {
      continue;
    }
    other = &world->pushblocks[i];
    if (!other->visible || !other->active || other->b26) {
      continue;
    }
    if (NuSpecialGetVisibilityFn(&other->special) == 0) {
      continue;
    }
    NuSpecialGetBounds(&other->special, &minimum, &maximum);
    NuSpecialGetRadius(&other->special, &centre, &other_radius);
    centre = *other->position;
    x = centre.x - position->x;
    z = centre.z - position->z;
    sum = x * x + z * z;
    distance = sum - other_radius * other_radius;
    if (distance <= radius || distance <= 0.0f) {
      return 1;
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0060a2f0
// Matches except `excluded`: the original keeps it in ebp (push/pop ebp), ours
// compares against the stack slot.
i32 FUN_0060a2f0(void *world_ptr, void *block, nuvec_s *position,
                 i32 excluded) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 count = world->pushblock_count;
  i32 skip = excluded;
  i32 i;
  for (i = 0; i < count; ++i) {
    PUSHBLOCK *other;
    f32 x;
    f32 y;
    f32 z;
    if (i != skip) {
      other = &world->pushblocks[i];
      if ((*(u32 *)((char *)other + 0xe4) & 0x02000300u) != 0) {
        nuvec_s *p = other->position;
        x = p->x - position->x;
        y = p->y - position->y;
        z = p->z - position->z;
        if (x * x + y * y + z * z <= (f64)0.0025000002f) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct Unk60a3a0Pad {
  void *pad0;
};
struct Unk60a3a0Pl {
  char pad0[0x112c];
  Unk60a3a0Pad *p112c;
};
struct Unk60a3a0 {
  char pad0[0x30];
  Unk60a3a0Pl *player;
  char pad1[0xe4 - 0x34];
  u32 flags;
  char pad2[4];
  u8 bits;
};
void GameCam_RandomJudder(void);
void NewBuzz(void *pad, f32 duration, i32 frames);

// FUNCTION: LEGOBATMAN 0x0060a3a0
void FUN_0060a3a0(Unk60a3a0 *o, i32 bit) {
  o->bits |= (u8)(1 << bit);
  o->flags &= ~0x200u;
  if ((o->flags & 0x20000000u) == 0) {
    o->flags |= 0x02000100u;
  }
  if (o->player != NULL) {
    GameCam_RandomJudder();
    NewBuzz(o->player->p112c->pad0, 0.1f, 0);
  }
}

struct NearBoxEnt {
  char pad0[0x58];
  f32 *p58;
  char pad5c[0x88];
  u32 flagse4;
  char pade8[0xc];
};
struct NearBoxWorld {
  char pad0[0x47d0];
  NearBoxEnt *ents;
  i32 count;
};
extern const f32 g_unk00851344;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// STUB: LEGOBATMAN 0x0060b890
// Only diff: the original stores range+y with fstp and re-dups the running sum
// (fld st(0)); ours uses fst, which shifts the loop alignment padding.
NearBoxEnt *FUN_0060b890(NearBoxWorld *world, nuvec_s *position, f32 range) {
  if (world == NULL || position == NULL) {
    return NULL;
  }
  nuvec_s maximum;
  nuvec_s minimum;
  minimum.x = position->x - range;
  minimum.y = position->y - range;
  minimum.z = position->z - range;
  maximum.x = position->x + range;
  maximum.y = position->y + range;
  maximum.z = position->y + range + position->z;
  NearBoxEnt *nearest = NULL;
  f32 nearest_distance = g_unk00851344;
  NearBoxEnt *block = world->ents;
  for (i32 index = 0; index < world->count; ++index, ++block) {
    if ((block->flagse4 & 0x40000) == 0 || (block->flagse4 & 0x1000000) == 0 ||
        (block->flagse4 & 0x100) != 0) {
      continue;
    }
    nuvec_s *candidate = (nuvec_s *)block->p58;
    if (candidate->x < minimum.x || candidate->x > maximum.x ||
        candidate->z < minimum.z || candidate->z > maximum.z ||
        candidate->y < minimum.y || candidate->y > maximum.y) {
      continue;
    }
    f32 distance = NuVecDistSqr(position, candidate, NULL);
    if (distance < nearest_distance) {
      nearest_distance = distance;
      nearest = block;
    }
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x0060ba80
void *PushBlocks_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->pushblocks = NULL;
  world->pushblock_count = 0;
  if (world->current_level->max_pushblocks > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->pushblocks = (PUSHBLOCK *)world->buf104.void_ptr;
    world->buf104.addr +=
        world->current_level->max_pushblocks * sizeof(PUSHBLOCK);
  }
  return world->pushblocks;
}

// FUNCTION: LEGOBATMAN 0x0060bad0
void PushBlocks_Reset(void *world, void *unused, void *progress) {
  PushBlocks_ResetUnk00608d30(world, progress);
}

// FUNCTION: LEGOBATMAN 0x0060baf0
void PushBlock_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo == NULL)
    return;
  PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
  block->active = active != 0;
  if (active) {
    WORLDINFO_s *world = g_unk00960894;
    i32 i;
    for (i = 0; i < world->pushblock_count; i++) {
      if (block == &world->pushblocks[i])
        break;
    }
    if (i < world->pushblock_count)
      PushBlock_ActivateUnk00608c40(world, block, i);
    block->visible = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0060bb70
void PushBlock_SetVisibility(GIZMO *gizmo, i32 visible) {
  PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
  block->visible = visible != 0;
  NuSpecialSetVisibility(&block->special, visible);
  for (i32 i = 0; i < block->num_parts; i++)
    NuSpecialSetVisibility(&block->parts[i], block->visible);
}

// FUNCTION: LEGOBATMAN 0x0060bbe0
i32 PushBlocks_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_pushblocks;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060bc00
void PushBlocks_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                          void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->pushblock_count; i++) {
    if (NuStrLen(world->pushblocks[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->pushblocks[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0060bc70
char *PushBlock_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((PUSHBLOCK *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0060bc90
i32 PushBlock_IsCompleteUnk0060bc90(PUSHBLOCK *block, i32 target) {
  if (block != NULL) {
    if (target == 0) {
      if (block->complete != 0)
        return 1;
      return 0;
    }
    if (block->complete & (1 << target))
      return 1;
    return 0;
  }
  return -1;
}

// STUB: LEGOBATMAN 0x0060bcd0
// One jump differs: ours re-uses the output==0 jne, the original jumps
// straight to the return-0 tail. Run 37 tried 14 shapes (early return,
// if/else nesting, return-1 arms, a result local, ternary condition, `!`,
// `>> output & 1`, two flat `&&` tests): none better than this one.
i32 PushBlock_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
  if (block != NULL) {
    if (output == 0) {
      if (block->complete == 0)
        return 0;
    } else if ((block->complete & (1 << output)) == 0) {
      return 0;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060bd10
char *PushBlock_GetOutputName(GIZMO *gizmo, i32 output) {
  if (output < 0 || output > ((PUSHBLOCK *)gizmo->object)->num_outputs)
    return NULL;
  if (output == 0)
    return "Any Complete";
  NuIToA(output, PushBlock_OutputNameBuf, 10);
  NuStrCat(PushBlock_OutputNameBuf, " Complete");
  return PushBlock_OutputNameBuf;
}

// FUNCTION: LEGOBATMAN 0x0060bd60
i32 PushBlock_GetNumOutputs(GIZMO *gizmo) {
  return ((PUSHBLOCK *)gizmo->object)->num_outputs;
}

// FUNCTION: LEGOBATMAN 0x0060bd70
void *PushBlocks_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(PUSHBLOCKPROGRESS));
}

// STUB: LEGOBATMAN 0x0060bd90
// The three header stores interleave with the memset pushes differently.
void PushBlocks_ClearProgress(void *world, void *progress_ptr) {
  PUSHBLOCKPROGRESS *progress = (PUSHBLOCKPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->f14[0] = 0;
    progress->f10[0] = -1;
    progress->f18[0] = 0;
    memset(progress->pos[0], 0, 0);
    memset(progress->a0, 0, sizeof(progress->a0));
    memset(progress->pos[1], 0, sizeof(progress->pos[1]) * 2);
  }
}

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

int NuSpecialExistsFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x0060bde0
void PushBlocks_StoreProgress(void *world_ptr, void *unused,
                              void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  PUSHBLOCKPROGRESS *progress = (PUSHBLOCKPROGRESS *)progress_ptr;
  PUSHBLOCK *pb;
  i32 i;
  i32 j;
  PushBlocks_ClearProgress(world, progress);
  if (progress == NULL || world == NULL)
    return;
  pb = world->pushblocks;
  if (pb == NULL)
    return;
  for (i = 0; i < world->pushblock_count; i++, pb++) {
    if (i >= 16)
      break;
    i32 word = i / 32;
    u32 bit = 1 << (i & 31);
    if (!pb->visible)
      progress->f10[word] &= ~bit;
    if (pb->b25)
      progress->f14[word] |= bit;
    if (NuSpecialExistsFn(&pb->special))
      progress->pos[0][i] =
          *(nuvec_s *)&NuSpecialGetInstanceMtx(&pb->special)->m30;
    else
      progress->pos[0][i] = v000;
    for (j = 0; j < pb->num_parts; j++) {
      nuhspecial_s *sp = &pb->parts[j];
      if (sp != NULL) {
        if (NuSpecialExistsFn(sp))
          progress->pos[j + 1][i] =
              *(nuvec_s *)&NuSpecialGetInstanceMtx(sp)->m30;
        else
          progress->pos[j + 1][i] = v000;
      }
    }
    progress->a0[i] = pb->complete;
    progress->f18[word] |= bit;
  }
}
// GLOBAL: LEGOBATMAN 0x00963070
extern i32 g_unk00963070; // pushblock file version

i32 EdFileReadInt();
char EdFileReadChar();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);
char *NuSpecialGetName(nuhspecial_s *sp);
int NuStrCpy(char *dst, const char *src);
i32 Unk_FindSpecial005bd230(nugscn_s *scene, nuhspecial_s *out, char *name,
                            i32 a, GIZMOSYS_s *gizmo_sys, char *type_name,
                            char *gizmo_name);

// STUB: LEGOBATMAN 0x0060bfa0
// body matches; register choice differs (orig world in ebx, never spilled;
// ours world in ebp spilled to the stack, name pointer in ebx).
i32 PushBlocks_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char name[0x100];
  i32 i = 0;
  i32 count = 0;
  if (world->pushblock_count == 0) {
    g_unk00963070 = EdFileReadInt();
    world->pushblock_count = EdFileReadInt();
    for (i = 0; i < world->pushblock_count; i++) {
      PUSHBLOCK *pb = &world->pushblocks[count];
      i32 failed = 0;
      memset(name, 0, sizeof(name));
      EdFileRead(name, EdFileReadChar());
      if (!Unk_FindSpecial005bd230(world->scn140, &pb->special, name, 1,
                                   world->gizmoSys2b0c, "PushBlock", pb->name))
        failed = 1;
      else
        NuStrCpy(pb->name, NuSpecialGetName(&pb->special));
      if (g_unk00963070 >= 8) {
        memset(name, 0, sizeof(name));
        EdFileRead(name, EdFileReadChar());
        NuStrCpy(pb->name, name);
      }
      pb->f40 = EdFileReadFloat();
      pb->b26 = 0;
      if (EdFileReadChar())
        pb->b26 = 1;
      pb->b27 = 0;
      if (EdFileReadChar())
        pb->b27 = 1;
      pb->b20 = 0;
      if (EdFileReadChar())
        pb->b20 = 1;
      pb->b21 = 0;
      if (EdFileReadChar())
        pb->b21 = 1;
      if (g_unk00963070 >= 4) {
        pb->b29 = 0;
        if (EdFileReadChar())
          pb->b29 = 1;
        pb->b30 = 0;
        if (EdFileReadChar())
          pb->b30 = 1;
      }
      if (g_unk00963070 >= 5) {
        pb->b22 = 0;
        if (EdFileReadChar())
          pb->b22 = 1;
        pb->b23 = 0;
        if (EdFileReadChar())
          pb->b23 = 1;
      }
      pb->num_parts = 0;
      if (g_unk00963070 >= 3) {
        pb->num_parts = EdFileReadChar();
        for (i32 j = 0; j < pb->num_parts; j++) {
          memset(name, 0, sizeof(name));
          EdFileRead(name, EdFileReadChar());
          name[0x24] = 0;
          if (!Unk_FindSpecial005bd230(world->scn140, &pb->parts[j], name, 1,
                                       world->gizmoSys2b0c,
                                       "PushBlockLinkObject", pb->name))
            pb->num_parts--;
        }
      }
      pb->b31 = 0;
      if (g_unk00963070 >= 6) {
        if (EdFileReadChar())
          pb->b31 = 1;
        pb->fe0 = EdFileReadFloat();
      } else {
        pb->fe0 = 1.0f;
      }
      if (g_unk00963070 >= 7) {
        pb->c0 = 0;
        if (EdFileReadChar())
          pb->c0 = 1;
        pb->c1 = 0;
        if (EdFileReadChar())
          pb->c1 = 1;
        pb->c2 = 0;
        if (EdFileReadChar())
          pb->c2 = 1;
        pb->c3 = 0;
        if (EdFileReadChar())
          pb->c3 = 1;
      } else {
        pb->c0 = 0;
        pb->c1 = 0;
        pb->c2 = 0;
        pb->c3 = 1;
      }
      if (!failed) {
        pb->active = 1;
        count++;
      }
    }
    world->pushblock_count = count;
    return 1;
  }
  return 0;
}

void PushBlocks_PostLoad(void *world, void *unused);

// GLOBAL: LEGOBATMAN 0x00aca758
i32 pushblock_gizmotype_id;

struct PushBlockPickView {
  char pad0[0x4];
  char *p4;
  char pad8[0x100 - 8];
  i16 platinst;
};
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x0060c430
i32 PushBlock_BoltHitPlat(void *world_ptr, void *blocks_ptr,
                          PushBlockPickView *ctx) {
  char *world = (char *)world_ptr;
  char *blk = (char *)blocks_ptr;
  if (blk != NULL) {
    for (i32 i = 0; i < *(i32 *)(world + 0x47d4); i++, blk += 0xf4) {
      u32 fl = *(u32 *)(blk + 0xe4);
      if ((fl & 0x40000) && (fl & 0x1000000) && !(fl & 0x2000000)) {
        i32 pi =
            FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)(blk + 0x24)));
        if (pi != -1 && pi == ctx->platinst) {
          if (ctx->p4 != NULL) {
            nuvec_s v;
            NuVecSub(&v, (nuvec_s *)(ctx->p4 + 0x80),
                     *(nuvec_s **)(blk + 0x58));
            if (v.x == v.z) {
              if (v.x < 0.0f) {
                v.x = -(qrand() * (f64)1.52590219e-05f);
                v.z = -(qrand() * (f64)1.52590219e-05f);
              } else {
                v.x = qrand() * (f64)1.52590219e-05f;
                v.z = qrand() * (f64)1.52590219e-05f;
              }
            }
            if (PushblocksFabs(v.x) > PushblocksFabs(v.z)) {
              v.z = 0.0f;
            } else {
              v.x = 0.0f;
            }
            NuVecNorm(&v, &v);
            PushBlock_SetDirection((PushBlockDirView *)blk, &v);
          }
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060c5d0
ADDGIZMOTYPE *PushBlocks_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00963074
  static char *name = "PushBlocks";
  // GLOBAL: LEGOBATMAN 0x00aca798
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(PUSHBLOCKPROGRESS);
  addtype.fns.get_max_gizmos_fn = PushBlocks_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = PushBlocks_AddGizmos;
  addtype.fns.early_update_fn = PushBlocks_Update;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = PushBlock_GetGizmoName;
  addtype.fns.get_output_fn = PushBlock_GetOutput;
  addtype.fns.get_output_name_fn = PushBlock_GetOutputName;
  addtype.fns.get_num_outputs_fn = PushBlock_GetNumOutputs;
  addtype.fns.activate_fn = PushBlock_Activate;
  addtype.fns.set_visibility_fn = PushBlock_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)PushBlock_BoltHitPlat;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = PushBlocks_AllocateProgressData;
  addtype.fns.clear_progress_fn = PushBlocks_ClearProgress;
  addtype.fns.store_progress_fn = PushBlocks_StoreProgress;
  addtype.fns.reset_fn = PushBlocks_Reset;
  addtype.fns.reserve_buffer_space_fn = PushBlocks_ReserveBufferSpace;
  addtype.fns.load_fn = PushBlocks_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = PushBlocks_PostLoad;
  addtype.fns.add_level_sfx_fn = NULL;
  pushblock_gizmotype_id = type_id;
  return &addtype;
}

struct Unk60c6f0Pos {
  char pad0[4];
  f32 f4;
};
struct Unk60c6f0Obj {
  f32 f0;
  f32 f4;
  char pad8[0x1c - 8];
  Unk60c6f0Obj *p1c;
  char pad20[0x58 - 0x20];
  Unk60c6f0Pos *p58;
  char pad5c[0xcc - 0x5c];
  f32 fcc;
  char padd0[0xd8 - 0xd0];
  f32 fd8;
};

// FUNCTION: LEGOBATMAN 0x0060c6f0
void FUN_0060c6f0(void *a, Unk60c6f0Obj *o, void *c) {
  FUN_006096c0(a, (PUSHBLOCK *)o, (i32)c, (PUSHBLOCK **)&o->p1c);
  f64 k = g_unk00962f84;
  if (o->p1c != 0) {
    o->f4 = o->p1c->p58->f4 + o->p1c->fd8 + k;
  }
  f32 t = o->fcc + o->p58->f4;
  t = t - o->f4;
  o->f0 = t;
  if (t > k + 0.0) {
    o->p58->f4 = o->p58->f4 - t;
    o->f0 = 0.0f;
  }
}

struct Unk60c770Scene {
  char pad0[0x54];
  void **animations; // 0x54
};
struct Unk60c770Special {
  Unk60c770Scene *scene;
};
struct Unk60c770Anim {
  char pad0[0x50];
  u32 flags; // 0x50
  char pad54[0x5c - 0x54];
  u16 animation_index; // 0x5c
};
struct Unk60c770Level {
  char pad0[0x112];
  u8 max_endpos; // 0x112
};
struct Unk60c770World {
  char pad0[0x104];
  variptr_u buffer; // 0x104
  char pad108[0x12c - 0x108];
  Unk60c770Level *level; // 0x12c
  char pad130[0x47d0 - 0x130];
  PUSHBLOCK *blocks;  // 0x47d0
  i32 block_count;    // 0x47d4
  nuvec_s *positions; // 0x47d8
  i32 position_count; // 0x47dc
};
// GLOBAL: LEGOBATMAN 0x00aca780
extern i32 g_unk00aca780;
// GLOBAL: LEGOBATMAN 0x00aca784
extern i32 g_unk00aca784;
// GLOBAL: LEGOBATMAN 0x0096307c
extern f32 g_unk0096307c;
// GLOBAL: LEGOBATMAN 0x00963078
extern f32 g_unk00963078;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
extern "C" float NuAnimEndFrame_0070b990(void *animation_data);
extern "C" void PlatOnOff(i32 id, i32 on);
extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(void *object, nuvec_s *position, f32 probe_height, i32 a);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);

// STUB: LEGOBATMAN 0x0060c770
void FUN_0060c770(Unk60c770World *world, void *progress) {
  NUMTX evaluated;
  nuvec_s centre;
  nuvec_s corners[4];
  world->position_count = 0;
  g_unk00aca780 = 0;
  g_unk00aca784 = 0;
  world->positions = (nuvec_s *)world->buffer.void_ptr;
  world->buffer.addr =
      (world->buffer.addr + world->level->max_endpos * sizeof(nuvec_s) + 3) &
      ~3u;
  PUSHBLOCK *block = world->blocks;
  PushBlocks_ResetUnk00608d30(world, progress);
  for (i32 index = 0; index < world->block_count; ++index, ++block) {
    block->anim_count = 0;
    Unk60c770Anim *animation =
        (Unk60c770Anim *)NuSpecialGetInstAnim(&block->special);
    if (animation != NULL) {
      i32 end_frame = (i32)NuAnimEndFrame_0070b990(
          ((Unk60c770Special *)&block->special)
              ->scene->animations[animation->animation_index]);
      block->anim_count = end_frame;
      block->num_outputs = block->anim_count;
      i32 required = world->position_count + block->anim_count;
      if (required > world->level->max_endpos) {
        if (g_unk00aca780 != 0) {
          g_unk00aca784 += block->anim_count;
        } else {
          g_unk00aca780 = 1;
          g_unk00aca784 += required - world->level->max_endpos;
        }
      }
      if (block->anim_count > 0 && g_unk00aca780 == 0) {
        block->snap_positions = &world->positions[world->position_count];
        f32 frame = 1.0f;
        for (i32 position = 0; position < (i32)block->anim_count;
             ++position, frame += 1.0) {
          EvalAnim(&block->special, frame, &evaluated, 0);
          block->snap_positions[position] = *(nuvec_s *)&evaluated.m30;
          evaluated = *NuSpecialGetMtx(&block->special);
          block->snap_positions[position].x += evaluated.m30;
          block->snap_positions[position].y += evaluated.m31;
          block->snap_positions[position].z += evaluated.m32;
          ++world->position_count;
        }
      }
    }
    PushBlock_ActivateUnk00608c40((WORLDINFO_s *)world, block, index);
  }
  block = world->blocks;
  for (i32 index = 0; index < world->block_count; ++index, ++block) {
    if (block->num_parts > 0) {
      for (i32 part = 0; part < (i32)block->num_parts; ++part) {
        nuhspecial_s *special = &block->parts[part];
        Unk60c770Anim *inst = (Unk60c770Anim *)NuSpecialGetInstAnim(special);
        NUMTX *matrix = NuSpecialGetInstanceMtx(special);
        block->origins[part].x = matrix->m30 - block->position->x;
        block->origins[part].y = matrix->m31 - block->position->y;
        block->origins[part].z = matrix->m32 - block->position->z;
        if (block->c1 == 0 && inst != NULL) {
          inst->flags |= 8;
        }
      }
    }
    centre = *block->position;
    block->velocity = v000;
    block->target_velocity = v000;
    block->snap_origin = centre;
    f32 left = PushblocksFabs(block->bounds.min.x) + g_unk0096307c;
    f32 right = PushblocksFabs(block->bounds.max.x) + g_unk0096307c;
    f32 back = PushblocksFabs(block->bounds.min.z) + g_unk0096307c;
    f32 front = PushblocksFabs(block->bounds.max.z) + g_unk0096307c;
    corners[1] = corners[2] = corners[3] = corners[0] = centre;
    corners[0].y =
        (corners[0].y - PushblocksFabs(block->bounds.min.y)) - g_unk00963078;
    corners[1].y = corners[2].y = corners[3].y = corners[0].y;
    for (i32 corner = 0; corner < 4; ++corner) {
      corners[corner].y += 0.025f;
    }
    corners[0].x -= left;
    corners[0].z -= back;
    corners[1].x += right;
    corners[1].z -= back;
    corners[2].x += right;
    corners[2].z += front;
    corners[3].x -= left;
    corners[3].z += front;
    PlatOnOff(block->platform_id, 0);
    NewTerrPlatformsOff();
    f32 height0 = GameShadow(NULL, &corners[0], 0.1f, -1);
    block->terrain_info[0] = (i8)ShadowInfo();
    block->extra_terrain_info.bytes[0] = (i8)EShadowInfo();
    NewTerrPlatformsOff();
    f32 height1 = GameShadow(NULL, &corners[1], 0.1f, -1);
    block->terrain_info[1] = (i8)ShadowInfo();
    block->extra_terrain_info.bytes[1] = (i8)EShadowInfo();
    NewTerrPlatformsOff();
    f32 height2 = GameShadow(NULL, &corners[2], 0.1f, -1);
    block->terrain_info[2] = (i8)ShadowInfo();
    block->extra_terrain_info.bytes[2] = (i8)EShadowInfo();
    NewTerrPlatformsOff();
    f32 height3 = GameShadow(NULL, &corners[3], 0.1f, -1);
    block->terrain_info[3] = (i8)ShadowInfo();
    block->extra_terrain_info.bytes[3] = (i8)EShadowInfo();
    PlatOnOff(block->platform_id, 1);
    if (height1 == height0 && height0 == height3 && height3 == height2) {
      NewTerrPlatformsOff();
      centre.y = GameShadow(NULL, &centre, g_unk009ca98c, -1);
      if (centre.y == 2000000.0) {
        centre.y = 0.0f;
      }
      block->ground_height = centre.y;
    } else {
      block->ground_height = (height3 + (height1 + height0 + height2)) * 0.25;
    }
    block->previous_extra_terrain_info = block->extra_terrain_info.word;
  }
  for (i32 index = 0; index < world->block_count; ++index) {
    FUN_0060c6f0(world, (Unk60c6f0Obj *)&world->blocks[index], (void *)index);
  }
}
