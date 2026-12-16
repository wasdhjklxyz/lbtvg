// batman/unk_00608b00.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gizmo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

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

typedef struct PUSHBLOCK_s {
  u8 pad0[0x24];
  nuhspecial_s special; // 0x24
  u8 pad30[0x40 - 0x30];
  f32 f40;         // 0x40
  char name[0x10]; // 0x44
  u8 pad54[0x5c - 0x54];
  nuhspecial_s parts[1]; // 0x5c, num_parts of them
  u8 pad68[0xe0 - 0x68];
  f32 fe0; // 0xe0
  u32 flags_lo : 18;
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
Unk609660Obj *FUN_00608fc0(WORLDINFO_s *world, void *src, f32 f);
void FUN_004013ca(void *a, void *b, i32 c);

// FUNCTION: LEGOBATMAN 0x00609660
i32 FUN_00609660(Unk609660Src *src) {
  Unk609660Obj *o = FUN_00608fc0(g_unk00960894, src, 2.0f);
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

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

// STUB: LEGOBATMAN 0x0060a190
i32 FUN_0060a190(Unk60a2f0Ctx *ctx, char *obj, f32 *pos, i32 skip) {
  nuvec_s center;
  nuvec_s bmin, bmax;
  f32 radius;
  i32 off;
  i32 i;
  NuSpecialGetRadius((nuhspecial_s *)(obj + 0x24), &center, (f32 *)&obj);
  *(f32 *)&obj = *(f32 *)&obj * *(f32 *)&obj;
  off = 0;
  for (i = 0; i < ctx->count; i++) {
    if (i != skip) {
      char *e = (char *)ctx->ents + off;
      u32 fl = *(u32 *)(e + 0xe4);
      if ((fl & 0x40000) && (fl & 0x1000000) && !(fl & 0x4000000)) {
        nuhspecial_s *sp = (nuhspecial_s *)(e + 0x24);
        if (NuSpecialGetVisibilityFn(sp)) {
          NuSpecialGetBounds(sp, &bmin, &bmax);
          NuSpecialGetRadius(sp, &center, &radius);
          f32 *p = *(f32 **)(e + 0x58);
          *(Unk608c40Vec *)&center = *(Unk608c40Vec *)p;
          f32 dx = center.x - pos[0];
          f32 dz = center.z - pos[2];
          f32 d = dx * dx + dz * dz;
          f32 r = d - radius * radius;
          if (!(*(f32 *)&obj < r && 0.0f < r)) {
            return 1;
          }
        }
      }
    }
    off += 0xf4;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0060a2f0
i32 FUN_0060a2f0(Unk60a2f0Ctx *ctx, void *unused, f32 *pos, i32 skip) {
  for (i32 i = 0; i < ctx->count; i++) {
    if (i != skip && (ctx->ents[i].flags & 0x2000300) != 0) {
      f32 *p = ctx->ents[i].pos;
      f32 dx, dz, dy;
      dx = p[0] - pos[0];
      dy = p[1] - pos[1];
      dz = p[2] - pos[2];
      if (dx * dx + dy * dy + dz * dz < 0.0025) {
        return 1;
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

// STUB: LEGOBATMAN 0x0060a3a0
void FUN_0060a3a0(Unk60a3a0 *o, i32 bit) {
  o->flags &= ~0x200;
  o->bits |= 1 << bit;
  if ((o->flags & 0x20000000) == 0) {
    o->flags |= 0x2000100;
  }
  if (o->player) {
    GameCam_RandomJudder();
    f32 d = 0.1f;
    NewBuzz(o->player->p112c->pad0, d, 0);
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
NearBoxEnt *FUN_0060b890(NearBoxWorld *world, f32 *pos, f32 range) {
  f32 max[3], min[3];
  NearBoxEnt *best;
  NearBoxEnt *e;
  f32 bestd;
  i32 i;

  if (world == 0 || pos == 0) {
    return 0;
  }
  e = world->ents;
  best = 0;
  min[0] = pos[0] - range;
  min[1] = pos[1] - range;
  min[2] = pos[2] - range;
  max[0] = pos[0] + range;
  max[1] = max[0] + pos[1];
  max[2] = max[1] + pos[2];
  bestd = g_unk00851344;
  for (i = 0; i < world->count; i++, e++) {
    if ((e->flagse4 & 0x40000) && (e->flagse4 & 0x1000000) &&
        !(e->flagse4 & 0x100)) {
      f32 *q = e->p58;
      if (!(min[0] > q[0]) && !(q[0] > max[0]) && !(min[2] > q[2]) &&
          !(q[2] > max[2]) && !(min[1] > q[1]) && !(q[1] > max[1])) {
        f32 d = NuVecDistSqr((nuvec_s *)pos, (nuvec_s *)q, 0);
        if (d < bestd) {
          bestd = d;
          best = e;
        }
      }
    }
  }
  return best;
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
void PushBlock_BoltHitPlat(void);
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
extern "C" i32 qrand(void);
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// STUB: LEGOBATMAN 0x0060c430
i32 PushBlocks_PickNudge(char *world, PushBlockPickView *ctx) {
  char *blk = world;
  if (world != NULL) {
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
                v.x = -(qrand() * 1.52590218966964e-05);
                v.z = -(qrand() * 1.52590218966964e-05);
              } else {
                v.x = qrand() * 1.52590218966964e-05;
                v.z = qrand() * 1.52590218966964e-05;
              }
            }
            if (NuFabs(v.x) > NuFabs(v.z)) {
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
extern f32 g_unk00962f84;
void FUN_006096c0(void *a, Unk60c6f0Obj *b, void *c, Unk60c6f0Obj **d);

// FUNCTION: LEGOBATMAN 0x0060c6f0
void FUN_0060c6f0(void *a, Unk60c6f0Obj *o, void *c) {
  FUN_006096c0(a, o, c, &o->p1c);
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
