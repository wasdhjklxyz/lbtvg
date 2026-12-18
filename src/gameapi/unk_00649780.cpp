// gameapi/unk_00649780.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00649850
static void NuVecZeroInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x00649780
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006497a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00649840
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00649860
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00649780(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's TightRope file (TightRopes_Load ..
// TightRopes_RegisterGizmo 0x64ac10); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>

typedef struct TIGHTROPE_s {
  nuvec_s position; // 0x00
  nuvec_s end;      // 0x0c
  nuvec_s v18;      // 0x18
  nuvec_s v24;      // 0x24
  nuvec_s dir;      // 0x30
  char name[0x10];  // 0x3c
  u16 s4c;          // 0x4c
  u16 s4e;          // 0x4e
  u16 s50;          // 0x50
  u16 s52;          // 0x52
  u8 b54;           // 0x54
  u8 b55;           // 0x55
  i8 b56;           // 0x56
  u8 pad57;
  f32 length;     // 0x58
  u16 angle;      // 0x5c
  u8 visible : 1; // 0x5e
  u8 active : 1;  // 0x5e bit 1
  u8 steep : 1;   // 0x5e bit 2
  u8 users;       // 0x5f
  f32 appear;     // 0x60
} TIGHTROPE;

typedef struct TIGHTROPEPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
} TIGHTROPEPROGRESS;

// GLOBAL: LEGOBATMAN 0x009604ec
extern i32 g_unk009604ec; // tightrope special moves
// GLOBAL: LEGOBATMAN 0x009604f0
extern i32 g_unk009604f0;
// GLOBAL: LEGOBATMAN 0x009604f4
extern i32 g_unk009604f4;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void PlaySfx(char *name, nuvec_s *position);
void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count,
                         i32 max_sfx);
i32 EdFileReadInt();
char EdFileReadChar();
u16 EdFileReadUnsignedShort();
u8 EdFileReadUnsignedChar();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x00649880
i32 TightRopes_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->tightrope_count == 0) {
    i32 version = EdFileReadInt();
    world->tightrope_count = EdFileReadInt();
    for (i32 i = 0; i < world->tightrope_count; i++) {
      EdFileRead(world->tightropes[i].name, 0x10);
      EdFileReadNuVec(&world->tightropes[i].position);
      EdFileReadNuVec(&world->tightropes[i].end);
      if (version >= 4) {
        EdFileReadNuVec(&world->tightropes[i].v18);
        EdFileReadNuVec(&world->tightropes[i].v24);
      } else {
        NuVecZeroInline((f32 *)&world->tightropes[i].v18);
        NuVecZeroInline((f32 *)&world->tightropes[i].v24);
      }
      if (version >= 2) {
        world->tightropes[i].s4c = EdFileReadUnsignedShort();
        world->tightropes[i].s4e = EdFileReadUnsignedShort();
        world->tightropes[i].s50 = EdFileReadUnsignedShort();
        world->tightropes[i].s52 = EdFileReadUnsignedShort();
        world->tightropes[i].b54 = EdFileReadUnsignedChar();
        world->tightropes[i].b55 = EdFileReadUnsignedChar();
        if (version >= 3)
          world->tightropes[i].b56 = EdFileReadChar();
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006499d0
void *TightRopes_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->tightropes = NULL;
  world->tightrope_count = 0;
  if (world->current_level->max_tightropes > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->tightropes = (TIGHTROPE *)world->buf104.void_ptr;
    world->buf104.addr +=
        world->current_level->max_tightropes * sizeof(TIGHTROPE);
  }
  return world->tightropes;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecMag(nuvec_s *v);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

// FUNCTION: LEGOBATMAN 0x00649a20
static void TightRope_Reset(TIGHTROPE *rope) {
  NuVecSub(&rope->dir, &rope->end, &rope->position);
  rope->angle = NuAtan2D(rope->dir.x, rope->dir.z);
  f32 len = NuVecMag(&rope->dir);
  rope->length = len;
  NuVecScale(&rope->dir, &rope->dir, 1.0f / len);
  rope->visible = 1;
  rope->active = 1;
  rope->appear = 0.0f;
  rope->users = 0;
  if (NuFabs(rope->dir.y) > 0.3f)
    rope->steep = 1;
  else
    rope->steep = 0;
}

// FUNCTION: LEGOBATMAN 0x00649ac0
void TightRope_Release(GameObject_s *obj) {
  if (obj->b9db != -1 &&
      (obj->b9db == g_unk009604ec || obj->b9db == g_unk009604f0 ||
       obj->b9db == g_unk009604f4)) {
    if (obj->techno != NULL && ((TIGHTROPE *)obj->techno)->users > 0)
      ((TIGHTROPE *)obj->techno)->users--;
  }
}

// FUNCTION: LEGOBATMAN 0x00649b00
void TightRopes_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  TIGHTROPE *rope = world->tightropes;
  if (rope == NULL)
    return;
  TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
  for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
    TightRope_Reset(rope);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      rope->visible = (progress->visible[word] & bit) != 0;
      rope->active = (progress->active[word] & bit) != 0;
    }
  }
}

struct Unk649b90World {
  char pad0[0x51cc];
  char *ropes;
  i32 rope_count;
};
extern f32 g_unk00851344;
extern "C" f32 NuVecDistSqr(void *a, void *b, void *d);

// FUNCTION: LEGOBATMAN 0x00649b90
char *FUN_00649b90(void *pos, Unk649b90World *world, i32 *out_j, f32 *out_d) {
  f32 best_d = g_unk00851344;
  char *rope = world->ropes;
  char *best = 0;
  i32 best_j = -1;
  for (i32 i = 0; i < world->rope_count; i++, rope += 0x64) {
    for (i32 j = 0; j < 2; j++) {
      f32 d = NuVecDistSqr(pos, rope + j * 0xc, 0);
      if (d < best_d) {
        best_d = d;
        best = rope;
        best_j = j;
      }
    }
  }
  if (out_j != 0) {
    *out_j = best_j;
  }
  if (out_d != 0) {
    *out_d = best_d;
  }
  return best;
}

struct Unk649e40Mtl {
  char pad0[0x40];
  u32 attrib;
  char pad44[0x70 - 0x44];
  f32 f70;
  u16 tex_id;
};
extern "C" Unk649e40Mtl *NuMtlCreate3D(i32 count);
void NuMtlUpdate(Unk649e40Mtl *mtl);
i32 FUN_006e6060(void *a, u32 *cursor, i32 c);
extern Unk649e40Mtl *g_unk00ad11d4;

// STUB: LEGOBATMAN 0x00649e40
void FUN_00649e40(void *a, u32 *cursor, i32 *c) {
  g_unk00ad11d4 = 0;
  if (a != 0) {
    *cursor = (*cursor + 15) & ~15;
    i32 tex = FUN_006e6060(a, cursor, *c);
    if (tex == 0) {
      g_unk00ad11d4 = 0;
      return;
    }
    Unk649e40Mtl *m = NuMtlCreate3D(1);
    m->f70 = 1.0f;
    u32 v = m->attrib;
    v = (v & 0xfffe20d0) | 0x22010;
    m->attrib = v;
    m->tex_id = (u16)tex;
    NuMtlUpdate(g_unk00ad11d4 = m);
  }
}

// FUNCTION: LEGOBATMAN 0x0064a000
void TightRopes_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TIGHTROPE *rope = world->tightropes;
  if (rope == NULL)
    return;
  for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
    if (rope->active && rope->appear > 0.0f) {
      rope->appear = rope->appear - FRAMETIME * 1.5;
      if (rope->appear < 0.0f)
        rope->appear = 0.0f;
    }
  }
}

void TightRopes_LateUpdate(void *world, void *unused, f32 dt);
void TightRopes_Draw(void *world, void *unused, f32 dt);

struct Unk64a070Obj {
  char pad0[0x1fc];
  u32 f1fc;
  char pad1[0x257 - 0x200];
  u8 b257;
  char pad2[0x9bc - 0x258];
  void *techno;
  char pad3[0x9db - 0x9c0];
  char b9db;
  char pad4[0x1648 - 0x9dc];
};
struct Unk64a070World {
  char pad0[0x51cc];
  TIGHTROPE *ropes;
  i32 count;
};
extern i32 HIGHGAMEOBJECT;
extern Unk64a070Obj *g_unk00ab364c;

// FUNCTION: LEGOBATMAN 0x0064a070
void FUN_0064a070(Unk64a070World *w) {
  TIGHTROPE *rope = w->ropes;
  if (rope == NULL)
    return;
  for (i32 i = 0; i < w->count; i++, rope++) {
    rope->users = 0;
    if (rope->active) {
      Unk64a070Obj *o = g_unk00ab364c;
      for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
        if ((o->f1fc & 1) && (o->f1fc & 0x1000) && o->b257 == 0 &&
            o->b9db != -1 &&
            (o->b9db == g_unk009604ec || o->b9db == g_unk009604f0 ||
             o->b9db == g_unk009604f4) &&
            o->techno == rope) {
          rope->users += 1;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0064a9d0
void TightRope_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL && gizmo->object != NULL) {
    TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
    rope->active = active != 0;
    if (active) {
      rope->appear = 1.0f;
      PlaySfx("TightRope_App", &rope->position);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0064aa10
void TightRope_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((TIGHTROPE *)gizmo->object)->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x0064aa30
i32 TightRopes_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_tightropes;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0064aa50
void TightRopes_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                          void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->tightrope_count; i++) {
    if (NuStrLen(world->tightropes[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->tightropes[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0064aac0
char *TightRope_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((TIGHTROPE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0064aae0
i32 TightRope_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
  if (rope->visible && rope->active)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0064ab00
char *TightRope_GetOutputName(GIZMO *gizmo, i32 output) { return "Active"; }

// FUNCTION: LEGOBATMAN 0x0064ab10
i32 TightRope_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x0064ab20
void *TightRopes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TIGHTROPEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0064ab40
void TightRopes_ClearProgress(void *world, void *progress_ptr) {
  TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x0064ab60
void TightRopes_StoreProgress(void *world_ptr, void *unused,
                              void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  TightRopes_ClearProgress(NULL, progress);
  if (world != NULL && world->tightropes != NULL) {
    TIGHTROPE *rope = world->tightropes;
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!rope->visible)
        progress->visible[word] &= ~bit;
      if (!rope->active)
        progress->active[word] &= ~bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0064abe0
void TightRopes_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids,
                            i32 *sfx_count, i32 max_sfx) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->tightrope_count != 0)
    AddLevelSfxFromName("TightRope_App", sfx_ids, sfx_count, max_sfx);
}

// FUNCTION: LEGOBATMAN 0x0064ac10
ADDGIZMOTYPE *TightRopes_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00966b30
  static char *name = "TightRope";
  // GLOBAL: LEGOBATMAN 0x00ad11d8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(TIGHTROPEPROGRESS);
  addtype.fns.get_max_gizmos_fn = TightRopes_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = TightRopes_AddGizmos;
  addtype.fns.early_update_fn = TightRopes_EarlyUpdate;
  addtype.fns.late_update_fn = TightRopes_LateUpdate;
  addtype.fns.draw_fn = TightRopes_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = TightRope_GetGizmoName;
  addtype.fns.get_output_fn = TightRope_GetOutput;
  addtype.fns.get_output_name_fn = TightRope_GetOutputName;
  addtype.fns.get_num_outputs_fn = TightRope_GetNumOutputs;
  addtype.fns.activate_fn = TightRope_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = TightRope_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = TightRopes_AllocateProgressData;
  addtype.fns.clear_progress_fn = TightRopes_ClearProgress;
  addtype.fns.store_progress_fn = TightRopes_StoreProgress;
  addtype.fns.reset_fn = TightRopes_Reset;
  addtype.fns.reserve_buffer_space_fn = TightRopes_ReserveBufferSpace;
  addtype.fns.load_fn = TightRopes_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = TightRopes_AddLevelSfx;
  return &addtype;
}

struct SfxObj_s {
  u8 pad0[0x80];
  f32 pos[3]; // 0x80
  u8 pad8c[0x19c - 0x8c];
  f32 pos19c[3]; // 0x19c
  u8 pad1a8[0x1fc - 0x1a8];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x254 - 0x200];
  u8 b254; // 0x254
};

void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, void *position, f32 volume);

// STUB: LEGOBATMAN 0x0064ae80
static void TightRope_PlaySfx(SfxObj_s *obj) {
  if (obj->flags1fc & 0x80) {
    GameAudio_PlaySfx(0x1d, obj->pos, 0, 0);
    return;
  }
  if (obj->b254 != 0)
    GameAudio_PlaySfxAndSetVolume(0x1d, obj->pos19c, 0.5f);
}

struct Unk64b500World {
  i32 FUN_0064b1f0(i32 a);
};
extern Unk64b500World *WORLD;
void GameObjectOrigin(void *);

struct Unk64b500V3 {
  f32 x, y, z;
};
// STUB: LEGOBATMAN 0x0064b500
i32 FUN_0064b500(char *o, Unk64b500V3 *v) {
  f32 off = *(f32 *)(o + 0x1e0);
  *(Unk64b500V3 *)(o + 0x19c) = *v;
  *(Unk64b500V3 *)(o + 0x190) = *v;
  *(f32 *)(o + 0x194) = off + *(f32 *)(o + 0x194);
  *(Unk64b500V3 *)(o + 0x80) = *v;
  *(f32 *)(o + 0x1a0) = *(f32 *)(o + 0x1a0) - *(f32 *)(o + 0x1e0);
  if (WORLD->FUN_0064b1f0(0) == 0) {
    return 0;
  }
  *(f32 *)(o + 0x5c) = *(f32 *)(o + 0x80);
  *(f32 *)(o + 0x64) = *(f32 *)(o + 0x88);
  f32 a, b;
  if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x13c) & 0x80000) ==
          0 &&
      (*(u8 *)(*(char **)(o + 0x9bc) + 0x5e) & 4) == 0) {
    a = *(f32 *)(o + 0x95c);
    b = *(f32 *)(o + 0x1528);
  } else {
    a = *(f32 *)(o + 0x95c);
    b = *(f32 *)(o + 0x1524);
  }
  *(f32 *)(o + 0x60) = a - b * *(f32 *)(o + 0xa8);
  u32 bit = (*(u32 *)(o + 0x1310) >> 5) & 1;
  *(u32 *)(o + 0x1310) &= ~0x20u;
  GameObjectOrigin(o);
  *(u32 *)(o + 0x1310) ^= ((bit << 5) ^ *(u32 *)(o + 0x1310)) & 0x20;
  return 1;
}
