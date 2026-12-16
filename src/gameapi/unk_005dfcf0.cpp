// gameapi/unk_005dfcf0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x005dfcf0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005dfcf0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's Ledge file (Ledges_Load ..
// Ledges_RegisterGizmo 0x5e0750, then the Ledge_* move code); callbacks
// named by their RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include <stddef.h>
#include <string.h>

struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

typedef struct LEDGETYPE_s {
  char *name; // 0x00
  u8 pad4[0xa - 0x4];
  char code; // 0x0a
  u8 padb;
  nuvec_s v0c; // 0x0c
  nuvec_s v18; // 0x18
  u8 pad24[0x28 - 0x24];
  nuhspecial_s special;     // 0x28
  nuhspecial_s hot_special; // 0x34
} LEDGETYPE;

typedef struct LEDGE_s {
  char name[8];           // 0x00
  nuvec_s position;       // 0x08
  nuvec_s min;            // 0x14
  nuvec_s max;            // 0x20
  nuhspecial_s special;   // 0x2c, the ledge rides on this special
  nuvec_s local_position; // 0x38
  u16 angle;              // 0x44
  char code;              // 0x46
  u8 active : 1;          // 0x47
  u8 visible : 1;         // 0x47 bit 1
  u8 type;                // 0x48
  union {
    struct {
      u8 hot : 1;   // 0x49
      u8 b49_1 : 1; // 0x49 bit 1
      u8 b49_2 : 1; // 0x49 bit 2
    };
    u8 b49; // 0x49
  };
  i16 s4a;         // 0x4a
  i16 s4c;         // 0x4c
  u16 local_angle; // 0x4e
  u16 turn;        // 0x50
  u8 pad52[0x54 - 0x52];
} LEDGE;

typedef struct LEDGEPROGRESS_s {
  u32 active[8];  // 0x00
  u32 visible[8]; // 0x20
} LEDGEPROGRESS;

// GLOBAL: LEGOBATMAN 0x00961398
extern LEDGETYPE LedgeTypes[8];
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *g_unk00ab3960[8];

i32 NuStrLen(const char *s);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
i32 NuAtan2D(f32 dx, f32 dy);
i32 RotDiff(u16 current, u16 target);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk_GameObject1144 {
  u8 pad0[0x14];
  u8 flags14; // 0x14
};

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *dst, const char *src);
extern "C" void NuMemCpy(void *dst, void *src, i32 n);

// GLOBAL: LEGOBATMAN 0x00a958c8
extern nugscn_s *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

// GLOBAL: LEGOBATMAN 0x00961598
static char *Ledge_OutputNames[2] = {"CanUse", "Occupied"};

i32 EdFileReadInt();
char EdFileReadChar();
i16 EdFileReadShort();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
u8 EdFileReadUnsignedChar();
i32 GizmoFileReadName(char *name);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);

// FUNCTION: LEGOBATMAN 0x005dfd10
i32 Ledges_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char name[0x40];
  if (world->ledge_count == 0) {
    i32 version = EdFileReadInt();
    world->ledge_count = EdFileReadInt();
    for (i32 i = 0; i < world->ledge_count; i++) {
      memset(&world->ledges[i], 0, sizeof(LEDGE));
      EdFileRead(world->ledges[i].name, 8);
      EdFileReadNuVec(&world->ledges[i].position);
      world->ledges[i].angle = EdFileReadShort();
      world->ledges[i].code = EdFileReadChar();
      if (version >= 2) {
        world->ledges[i].s4a = EdFileReadShort();
        world->ledges[i].s4c = EdFileReadShort();
      } else {
        world->ledges[i].s4a = -1;
        world->ledges[i].s4c = -1;
      }
      if (version >= 3)
        world->ledges[i].b49 = EdFileReadUnsignedChar();
      else
        world->ledges[i].b49 = 0;
      if (version >= 4 && GizmoFileReadName(name)) {
        NuSpecialFind(world->scn140, &world->ledges[i].special, name, 1);
        EdFileReadNuVec(&world->ledges[i].local_position);
        world->ledges[i].local_angle = EdFileReadShort();
      }
      if (version < 5) {
        world->ledges[i].b49_1 = 1;
        world->ledges[i].b49_2 = 1;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005dfec0
void *Ledges_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->ledges = NULL;
  world->ledge_count = 0;
  if (world->current_level->max_ledges > 0) {
    world->ledges = (LEDGE *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                             world->current_level->max_ledges *
                                                 sizeof(LEDGE));
  }
  return world->ledges;
}

// FUNCTION: LEGOBATMAN 0x005dff10
static void Ledge_Reset(LEDGE *ledge) {
  nuvec_s v;
  i32 i;
  for (i = 0; i < 8; i++) {
    if (ledge->code == LedgeTypes[i].code) {
      ledge->type = i;
      break;
    }
  }
  if (i == 8) {
    ledge->type = 2;
    ledge->code = LedgeTypes[2].code;
  }
  ledge->min.x = ledge->min.y = ledge->min.z = 999.0f;
  ledge->max.x = ledge->max.y = ledge->max.z = -999.0f;
  for (i = 0; i < 2; i++) {
    NuVecRotateY(&v,
                 i == 0 ? &LedgeTypes[ledge->type].v0c
                        : &LedgeTypes[ledge->type].v18,
                 ledge->angle);
    if (v.x < ledge->min.x)
      ledge->min.x = v.x;
    if (v.x > ledge->max.x)
      ledge->max.x = v.x;
    if (v.y < ledge->min.y)
      ledge->min.y = v.y;
    if (v.y > ledge->max.y)
      ledge->max.y = v.y;
    if (v.z < ledge->min.z)
      ledge->min.z = v.z;
    if (v.z > ledge->max.z)
      ledge->max.z = v.z;
  }
  ledge->min.x -= 0.05f;
  ledge->min.y -= 0.05f;
  ledge->min.z -= 0.05f;
  ledge->max.x += 0.05f;
  ledge->max.y += 0.05f;
  ledge->max.z += 0.05f;
  NuVecAdd(&ledge->min, &ledge->min, &ledge->position);
  NuVecAdd(&ledge->max, &ledge->max, &ledge->position);
  ledge->active = 1;
  ledge->visible = 1;
  ledge->turn = 0;
}

// FUNCTION: LEGOBATMAN 0x005e0080
void Ledge_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((LEDGE *)gizmo->object)->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x005e00a0
void Ledge_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((LEDGE *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x005e00c0
void Ledges_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
  char name[64];
  if (world == NULL)
    return;
  for (i32 i = 0; i < 8; i++) {
    LEDGETYPE *type = &LedgeTypes[i];
    memset(&type->special, 0, sizeof(nuhspecial_s));
    if ((world->scn140 == NULL ||
         !NuSpecialFind(world->scn140, &type->special, type->name, 1)) &&
        (area_scene == NULL ||
         !NuSpecialFind(area_scene, &type->special, type->name, 1)) &&
        things_scene != NULL)
      NuSpecialFind(things_scene, &type->special, type->name, 1);
    NuMemCpy(&type->hot_special, &type->special, sizeof(nuhspecial_s));
    NuStrCpy(name, type->name);
    NuStrCat(name, "_hot");
    if ((world->scn140 == NULL ||
         !NuSpecialFind(world->scn140, &type->hot_special, name, 1)) &&
        (area_scene == NULL ||
         !NuSpecialFind(area_scene, &type->hot_special, name, 1)) &&
        things_scene != NULL)
      NuSpecialFind(things_scene, &type->hot_special, name, 1);
  }
  LEDGE *ledge = world->ledges;
  if (ledge != NULL) {
    for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
      Ledge_Reset(ledge);
      if (progress != NULL && i < 256) {
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        ledge->visible = (progress->visible[word] & bit) != 0;
        ledge->active = (progress->active[word] & bit) != 0;
      }
    }
  }
}

// STUB: LEGOBATMAN 0x005e0260
// The original keeps `best` in world's dead home slot and the rounding temp
// in a local; ours swaps the two.
LEDGE *Ledge_FindNearest(WORLDINFO_s *world, nuvec_s *pos, GameObject_s *obj,
                         f32 *dist) {
  LEDGE *nearest = NULL;
  f32 best = 1000000000.0f;
  LEDGE *ledge = world->ledges;
  for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
    f32 d;
    if (obj != NULL) {
      if (!ledge->visible || !ledge->active)
        continue;
      if (ledge->hot && (obj->p1144 == NULL || !(obj->p1144->flags14 & 1)))
        continue;
      d = NuVecDistSqr(pos, &ledge->position, NULL);
    } else {
      d = NuVecDistSqr(pos, &ledge->position, NULL);
    }
    if (d < best) {
      best = d;
      nearest = ledge;
    }
  }
  if (dist != NULL)
    *dist = best;
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x005e0320
void Ledges_Update(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  numtx_s mtx;
  nuvec_s dir;
  if (world->ledges == NULL)
    return;
  LEDGE *ledge = world->ledges;
  for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
    if (NuSpecialExistsFn(&ledge->special)) {
      u16 old_angle = ledge->angle;
      u8 visible = ledge->visible;
      u8 active = ledge->active;
      NuMtxSetRotationY(&mtx, ledge->local_angle);
      NuMtxTranslate(&mtx, &ledge->local_position);
      NuMtxMul(&mtx, &mtx, NuSpecialGetDrawMtx(&ledge->special));
      ledge->position = *(nuvec_s *)&mtx.m30;
      NuVecMtxRotate(&dir, &v001, &mtx);
      ledge->angle = NuAtan2D(dir.x, dir.z);
      Ledge_Reset(ledge);
      ledge->visible = visible;
      ledge->active = active;
      ledge->turn = RotDiff(old_angle, ledge->angle);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e0450
void Ledges_Draw(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  numtx_s mtx;
  LEDGE *ledge = world->ledges;
  if (ledge == NULL)
    return;
  for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
    if (ledge->visible) {
      nuhspecial_s *special;
      if (ledge->hot)
        special = &LedgeTypes[ledge->type].hot_special;
      else
        special = &LedgeTypes[ledge->type].special;
      if (NuSpecialExistsFn(special)) {
        NuMtxSetRotationY(&mtx, ledge->angle);
        NuMtxTranslate(&mtx, &ledge->position);
        if (ledge->hot)
          NuSpecialDrawAt(special, &mtx);
        else
          NuSpecialDrawAt(special, &mtx);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e0500
i32 Ledges_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_ledges;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e0520
void Ledges_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                      void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->ledge_count; i++) {
    if (NuStrLen(world->ledges[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->ledges[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005e0590
char *Ledge_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((LEDGE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005e05a0
i32 Ledge_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x005e05b0
char *Ledge_GetOutputName(GIZMO *gizmo, i32 output) {
  if ((u32)output <= 1)
    return Ledge_OutputNames[output];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005e05d0
i32 Ledge_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  LEDGE *ledge = (LEDGE *)gizmo->object;
  switch (output) {
  case 0:
    if (ledge->visible && ledge->active)
      return 1;
    break;
  case 1:
    if (ledge->visible && ledge->active && g_unk0096048c != -1) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = g_unk00ab3960[i];
        if (obj != NULL && obj->b9db == g_unk0096048c &&
            (LEDGE *)obj->techno == ledge)
          return 1;
      }
    }
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e0640
void *Ledges_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(LEDGEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005e0660
void Ledges_ClearProgress(void *world, void *progress_ptr) {
  LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
  }
}

// FUNCTION: LEGOBATMAN 0x005e06a0
void Ledges_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Ledges_ClearProgress(NULL, progress);
  if (world != NULL && world->ledges != NULL) {
    LEDGE *ledge = world->ledges;
    for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
      if (i >= 256)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!ledge->visible)
        progress->visible[word] &= ~bit;
      if (!ledge->active)
        progress->active[word] &= ~bit;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00961394
i32 ledge_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x005e0750
ADDGIZMOTYPE *Ledges_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00961650
  static char *name = "Ledge";
  // GLOBAL: LEGOBATMAN 0x00ac7470
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(LEDGEPROGRESS);
  addtype.fns.get_max_gizmos_fn = Ledges_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Ledges_AddGizmos;
  addtype.fns.early_update_fn = Ledges_Update;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = Ledges_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Ledge_GetGizmoName;
  addtype.fns.get_output_fn = Ledge_GetOutput;
  addtype.fns.get_output_name_fn = Ledge_GetOutputName;
  addtype.fns.get_num_outputs_fn = Ledge_GetNumOutputs;
  addtype.fns.activate_fn = Ledge_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = Ledge_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Ledges_AllocateProgressData;
  addtype.fns.clear_progress_fn = Ledges_ClearProgress;
  addtype.fns.store_progress_fn = Ledges_StoreProgress;
  addtype.fns.reset_fn = Ledges_Reset;
  addtype.fns.reserve_buffer_space_fn = Ledges_ReserveBufferSpace;
  addtype.fns.load_fn = Ledges_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  ledge_gizmotype_id = type_id;
  return &addtype;
}

struct Unk5e1ed0 {
  char pad0[0x17c];
  f32 f17c;
  char pad1[0x8];
  f32 f188;
  char pad2[0x7cc];
  f32 f958;
  f32 f95c;
  f32 f960;
};

struct Unk5e1e80 {
  char pad0[0x190];
  f32 f190, f194, f198;
  char pad1[0x958 - 0x19c];
  f32 f958, f95c, f960;
  char pad2[0x1440 - 0x964];
  f32 o1440, o1444, o1448;
};

struct Unk5e0970Obj {
  char pad0[0x5c];
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x1dc - 0x68];
  f32 f1dc;
};
struct Unk5e0970Cam {
  char pad0[0x1fc];
  i32 angle;
};
extern Unk5e0970Cam *GameCam;
extern f32 g_unk009615a0;

#include <math.h>

struct Unk5e0870Cam {
  char pad0[8];
  nuvec_s pos;
  char pad14[0x44 - 0x14];
  u16 angle;
};
struct Unk5e0870Obj {
  char pad0[0x5a];
  u16 angle;
  char pad5c[0x1dc - 0x5c];
  f32 f1dc;
  char pad1e0[0x94c - 0x1e0];
  nuvec_s p94c;
  nuvec_s p958;
  nuvec_s p964;
  nuvec_s p970;
  char pad97c[0x9bc - 0x97c];
  Unk5e0870Cam *cam;
};
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x005e0870
void FUN_005e0870(Unk5e0870Obj *o, nuvec_s *pos, u16 angle) {
  o->angle = angle;
  o->p94c = *pos;
  nuvec_s d;
  d.x = -NuSinApprox(angle) * o->f1dc;
  d.z = -NuCosApprox(angle) * o->f1dc;
  o->p958.x = d.x + o->p94c.x;
  o->p958.y = o->p94c.y;
  o->p958.z = o->p94c.z + d.z;
  o->p964.x = o->p958.x - o->cam->pos.x;
  o->p964.y = 0.0f;
  o->p964.z = o->p958.z - o->cam->pos.z;
  NuVecRotateY(&o->p964, &o->p964, -o->cam->angle);
  NuVecSub(&o->p970, &o->p94c, &o->cam->pos);
  NuVecRotateY(&o->p970, &o->p970, -o->cam->angle);
}

// STUB: LEGOBATMAN 0x005e0970
static i32 FUN_005e0970(nuvec_s *pos, Unk5e0970Obj *obj) {
  nuvec_s v;
  v.x = pos->x - obj->f5c;
  v.z = pos->z - obj->f64;
  NuVecRotateY(&v, &v, -GameCam->angle);
  if ((f32)fabs(v.x) > obj->f1dc * g_unk009615a0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e1e80
i32 Unk5e1e80_Calc(Unk5e1e80 *p) {
  p->o1440 = (f32)((p->f958 - p->f190) * 20.0);
  p->o1444 = (f32)((p->f95c - p->f194) * 20.0);
  p->o1448 = (f32)((p->f960 - p->f198) * 20.0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e1ed0
void FUN_005e1ed0(Unk5e1ed0 *p, f32 *out) {
  out[0] = p->f958;
  out[1] = p->f95c - (p->f188 - p->f17c);
  out[2] = p->f960;
}
