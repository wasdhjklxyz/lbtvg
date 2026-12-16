// gameapi/unk_005caa40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x005caa40
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005caa60
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005caaa0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005cab40
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005cab50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005caa40(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's GizBuildIt file (saga
// legoapi/gizmo/object/gizbuildit.cpp, .. GizBuildIts_RegisterGizmo
// 0x5ce220); callbacks named by their RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZBUILDIT_s {
  char name[0x10]; // 0x00
  void *parts;     // 0x10
  void *p14;       // 0x14
  void *p18;       // 0x18
  nuvec_s v1c;     // 0x1c
  u8 pad28[0x34 - 0x28];
  nuvec_s position; // 0x34
  u8 pad40[0x44 - 0x40];
  f32 step_timer;        // 0x44
  f32 step_duration;     // 0x48
  f32 f4c;               // 0x4c
  f32 f50;               // 0x50
  f32 f54;               // 0x54
  i16 s58;               // 0x58
  u16 completion_score;  // 0x5a
  i16 s5c;               // 0x5c
  i16 s5e;               // 0x5e
  nuvec_s v60;           // 0x60
  f32 f6c;               // 0x6c
  u8 anim_object_count;  // 0x70
  u8 build_state;        // 0x71, 2 = complete
  u8 b72;                // 0x72
  u8 built_object_count; // 0x73
  u8 b74;                // 0x74
  u8 b75;                // 0x75
  union {
    struct {
      u8 b76_0 : 1;
      u8 turn_off_when_complete : 1; // 0x76 bit 1
    };
    i16 flags76; // 0x76
  };
  i16 s78; // 0x78
  u8 pad7a[0x7c - 0x7a];
  i16 s7c;         // 0x7c
  u16 active : 1;  // 0x7e
  u16 visible : 1; // 0x7e bit 1
  u16 b2 : 1;      // 0x7e bit 2
  u16 b3 : 1;
  u16 b4 : 1;
  u16 b5 : 1;
  u16 b6 : 1;
  u16 b7 : 1; // 0x7e bit 7, s7c needs resolving in PostLoad
  u16 b8 : 1;
  u16 b9 : 1; // 0x7e bit 9
} GIZBUILDIT;

typedef struct GIZBUILDITSYS_s {
  GIZBUILDIT *buildits; // 0x00
  u16 count;            // 0x04
  u16 max;              // 0x06
  u16 max_parts;        // 0x08
  void *p0c;            // 0x0c
  void *p10;            // 0x10
} GIZBUILDITSYS;

typedef struct GIZBUILDITPROGRESS_s {
  u32 complete[2]; // 0x00
  u32 active[2];   // 0x08
  u32 visible[2];  // 0x10
  u32 b9[2];       // 0x18
  u8 built[0x40];  // 0x20
} GIZBUILDITPROGRESS;

// GLOBAL: LEGOBATMAN 0x009604c8
extern i32 g_unk009604c8; // the build-it special move
// GLOBAL: LEGOBATMAN 0x00abe218
extern void (*GizBuildIt_FinishFn)(GIZBUILDIT *buildit);

i32 NuStrLen(const char *s);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
i32 Player_HasFastBuild(GameObject_s *player);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void Unk00604f10(void *parts, i32 visible);
void *Unk00603df0(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
void *Unk00603bc0(variptr_u *buf, variptr_u *buf_end, void *pool,
                  struct GAMEANIMSYS_s *anim_sys);
i16 Unk005de820(void *world, i32 id);

struct Byte71View {
  char pad0[0x71];
  char v;
};

struct Unk005cabd0Player {
  char pad0[0x1fc];
  u8 flags1fc;
  char pad1fd[0x9bc - 0x1fd];
  i32 f9bc;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
};
extern Unk005cabd0Player *Player[8];

struct Unk005cab70Table {
  char *entries;
  u16 count;
};
struct Unk005cab70Obj {
  char pad0[0x47b8];
  Unk005cab70Table *table;
};
int NuStrICmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x005cab70
char *FUN_005cab70(Unk005cab70Obj *obj, const char *name) {
  Unk005cab70Table *t = obj->table;
  if (t != NULL) {
    char *p = t->entries;
    i32 i;
    for (i = 0; i < t->count; i++) {
      if (!NuStrICmp(p, name)) {
        return p;
      }
      t = obj->table;
      p += 0x80;
    }
  }
  return NULL;
}

// STUB: LEGOBATMAN 0x005cabd0
Unk005cabd0Player *FindBuildItPlayer(i32 key) {
  if (g_unk009604c8 == -1) {
    return 0;
  }
  for (Unk005cabd0Player **pp = Player; pp < Player + 8; pp++) {
    Unk005cabd0Player *p = *pp;
    if (p && (p->flags1fc & 0x80) && p->b9db == g_unk009604c8 &&
        p->f9bc == key) {
      return p;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005caef0
int IsByte71Two(Byte71View *p) {
  if (p && p->v == 2)
    return 1;
  return 0;
}

struct Unk5caf40Entry {
  char pad0[0x24];
  char *p24;
};

struct Unk5caf40Obj {
  char pad0[0x14];
  Unk5caf40Entry **entries;
  char pad18[0x70 - 0x18];
  u8 count;
  char pad71[2];
  u8 index;
};

extern void FUN_005e6150(void *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                         f32 a6);

// FUNCTION: LEGOBATMAN 0x005caf40
void FUN_005caf40(Unk5caf40Obj *self, void *o) {
  if (self->count != 0) {
    i32 i = self->index;
    if (i >= (i32)self->count)
      i = self->count - 1;
    FUN_005e6150(o, (nuvec_s *)(self->entries[i]->p24 + 0x30), 0, 2.0f, 1.0f,
                 2.0f);
  }
}

// STUB: LEGOBATMAN 0x005cc110
// Register swap: the original keeps player in edi and build_amount in esi.
f32 GizBuildItMul(GameObject_s *player) {
  if ((player->b1fc & 0x80) && Player_HasFastBuild(player))
    return 3.0f;
  GIZBUILDIT *buildit = (GIZBUILDIT *)player->techno;
  i32 build_amount = player->b9da;
  i32 left = buildit->built_object_count - build_amount;
  if (left + build_amount >= (buildit->anim_object_count + left) / 2)
    build_amount = buildit->anim_object_count - left - build_amount;
  if (build_amount > 10)
    build_amount = 10;
  else if (build_amount < 0)
    build_amount = 0;
  return build_amount / 10.0 + 1.0;
}

// FUNCTION: LEGOBATMAN 0x005cc1a0
void ReleaseBuildIt(GameObject_s *player, i32 blend) {
  if (g_unk009604c8 != -1 && player->b9db == g_unk009604c8) {
    player->b9db = -1;
    GameCam_Blend(g_unk0095f624, 0.5f, blend ? 0.6f : 0.0f, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x005cc200
void GizBuildIts_PostLoad(void *world, void *sys_ptr) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZBUILDIT *buildit = sys->buildits;
  for (i32 i = 0; i < sys->count; i++, buildit++) {
    if (buildit->b7) {
      buildit->s7c = Unk005de820(world, buildit->s7c);
      buildit->b7 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005cc260
void *GizBuildIts_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sizeof(GIZBUILDITSYS));
  sys->max = world->current_level->max_buildits;
  sys->max_parts = world->current_level->max_buildit_objects;
  sys->buildits = (GIZBUILDIT *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sys->max * sizeof(GIZBUILDIT));
  sys->p0c =
      Unk00603df0(&world->buf104, &world->bufEnd108, 200, sys->max_parts);
  sys->p10 =
      GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max_parts * 4);
  for (i32 i = 0; i < sys->max; i++)
    sys->buildits[i].parts = Unk00603bc0(&world->buf104, &world->bufEnd108,
                                         sys->p0c, world->game_anim_sys);
  world->giz_buildit_sys = sys;
  return sys;
}

// FUNCTION: LEGOBATMAN 0x005cc340
void GizBuildit_SetVisibility(GIZBUILDIT *buildit, i32 visible) {
  if (buildit != NULL) {
    Unk00604f10(buildit->parts, visible);
    buildit->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005cc380
void GizmoBuildit_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    GizBuildit_SetVisibility((GIZBUILDIT *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x005cc3c0
nuvec_s *GizmoBuildit_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZBUILDIT *)gizmo->object)->position;
  return NULL;
}

void GizBuildit_Reset(GIZBUILDIT *buildit, void *world);

// FUNCTION: LEGOBATMAN 0x005cc7e0
void GizBuildIts_Reset(void *world, void *sys_ptr, void *progress_ptr) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  GIZBUILDITPROGRESS *progress = (GIZBUILDITPROGRESS *)progress_ptr;
  GIZBUILDIT *buildit = sys->buildits;
  for (i32 i = 0; i < sys->count; i++, buildit++) {
    GizBuildit_Reset(buildit, world);
    if (progress != NULL && i < 64) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      buildit->build_state = (progress->complete[word] & bit) ? 2 : 0;
      buildit->visible = (progress->visible[word] & bit) != 0;
      buildit->active = (progress->active[word] & bit) != 0;
      buildit->b9 = (progress->b9[word] & bit) != 0;
      buildit->built_object_count = progress->built[i];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005cc8c0
void GizBuildIts_EarlyUpdate(void *world, void *sys_ptr, f32 dt) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZBUILDIT *buildit = sys->buildits;
  for (i32 i = 0; i < sys->count; i++, buildit++) {
    buildit->b2 = 0;
    buildit->b72 = 0;
  }
}

void GizBuildIts_Draw(void *world, void *sys, f32 dt);

struct KPMtx {
  f32 m[16];
};
struct KPAnimData {
  char pad0[0x40];
  KPMtx end_mtx;
};
struct KPObj {
  KPObj *next;
  u32 special;
  char pad8[0x24 - 8];
  KPAnimData *data;
};
struct KPAnimSet {
  char pad0[0x24];
  KPObj *objects;
};
struct KPAddPart {
  KPMtx *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc[2];
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  void *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void *impact_fn;
  u32 pad40[(0x50 - 0x40) / 4];
  void *stop_fn;
  u32 pad54;
  void *draw_fn;
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;
  u32 pada0[(0xd4 - 0xa0) / 4];
  u8 flicker_flags;
  u8 padd5a;
  u8 padd5b;
  u8 padd5c;
};
struct KPPart {
  char pad0[0x100];
  f32 time_remaining;
};
extern KPAddPart Default_ADDPART;
extern nuvec_s v000;
extern f32 FRAMETIME;
KPPart *AddPart(KPAddPart *part);
i32 qrand(void);
extern "C" void PartStop_Flickerer(void);
extern "C" void PartDraw_Flickerer(void);
extern "C" void PartImpact_Brick(void);

// FUNCTION: LEGOBATMAN 0x005cc940
void GizBuildIt_KillParts(GIZBUILDIT *buildit) {
  nuvec_s velocity;
  KPObj *object;
  if (buildit == NULL) {
    return;
  }
  velocity = v000;
  if (buildit->parts == NULL) {
    return;
  }
  object = ((KPAnimSet *)buildit->parts)->objects;
  while (object != NULL) {
    KPPart *part;
    KPMtx matrix;
    KPAddPart params = Default_ADDPART;
    KPAnimData *data = object->data;
    matrix = data->end_mtx;
    params.matrix = &matrix;
    params.velocity = &velocity;
    params.special = &object->special;
    params.start_radius = 0.2f;
    params.end_radius = 0.2f;
    params.gravity = -4.0f;
    params.flags = 0x90;
    params.flicker_flags = 1;
    params.stop_fn = (void *)PartStop_Flickerer;
    params.draw_fn = (void *)PartDraw_Flickerer;
    params.impact_fn = (void *)PartImpact_Brick;
    params.time_step = FRAMETIME;
    part = AddPart(&params);
    if (part != NULL) {
      part->time_remaining = qrand() * 1.5259021893143654e-05 * 2.0 + 7.0;
    }
    object = object->next;
  }
}

// FUNCTION: LEGOBATMAN 0x005ccc30
i32 GizBuildIts_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_buildits;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ccc50
void GizBuildIts_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                           void *sys_ptr) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->buildits[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->buildits[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005cccb0
char *GizmoBuildit_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZBUILDIT *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005cccc0
i32 GizmoBuildit_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  GIZBUILDIT *buildit = (GIZBUILDIT *)gizmo->object;
  if (((buildit->visible && buildit->active) || b != 0) &&
      buildit->build_state == 2)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005cccf0
char *GizmoBuildit_GetOutputName(GIZMO *gizmo, i32 output) {
  return "Finished";
}

// FUNCTION: LEGOBATMAN 0x005ccd00
i32 GizmoBuildit_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x005ccd10
void *GizBuildIts_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZBUILDITPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005ccd30
void GizBuildIts_ClearProgress(void *world, void *progress_ptr) {
  GIZBUILDITPROGRESS *progress = (GIZBUILDITPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->complete, 0, sizeof(progress->complete));
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->b9, 0, sizeof(progress->b9));
    memset(progress->built, 0, sizeof(progress->built));
  }
}

// FUNCTION: LEGOBATMAN 0x005ccd70
void GizBuildIts_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  GIZBUILDITPROGRESS *progress = (GIZBUILDITPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  GizBuildIts_ClearProgress(NULL, progress);
  GIZBUILDIT *buildit = sys->buildits;
  for (i32 i = 0; i < sys->count; i++, buildit++) {
    if (i >= 64)
      break;
    i32 word = i / 32;
    u32 bit = 1 << (i & 31);
    if (buildit->build_state != 0)
      progress->complete[word] |= bit;
    if (!buildit->visible)
      progress->visible[word] &= ~bit;
    if (!buildit->active)
      progress->active[word] &= ~bit;
    if (buildit->b9)
      progress->b9[word] |= bit;
    progress->built[i] = buildit->built_object_count;
  }
}

// FUNCTION: LEGOBATMAN 0x005cce30
u32 GizBuildIts_TotalScore(void *world) {
  u32 total = 0;
  GIZBUILDITSYS *sys = ((WORLDINFO_s *)world)->giz_buildit_sys;
  if (sys != NULL) {
    GIZBUILDIT *buildit = sys->buildits;
    if (buildit != NULL) {
      for (i32 i = 0; i < sys->count; i++, buildit++)
        total += buildit->completion_score;
    }
  }
  return total;
}

// FUNCTION: LEGOBATMAN 0x005cce70
void GizBuildIt_Finish(GIZBUILDIT *buildit) {
  buildit->build_state = 2;
  if (buildit->turn_off_when_complete) {
    if (buildit->p18 == NULL)
      Unk00604f10(buildit->parts, 0);
    buildit->visible = 0;
  }
  if (GizBuildIt_FinishFn != NULL)
    GizBuildIt_FinishFn(buildit);
}

// FUNCTION: LEGOBATMAN 0x005cceb0
void GizBuildIt_SetStepTime(GIZBUILDIT *buildit, GameObject_s *player) {
  buildit->step_duration = 0.3f;
  if (player != NULL)
    buildit->step_duration /= GizBuildItMul(player);
  buildit->step_timer = buildit->step_duration;
}

i32 EdFileReadInt();
char EdFileReadChar();
i16 EdFileReadShort();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
void GizmoFileReadGameAnimSet(void *set, void *world, void *fn, u8 version,
                              char *type_name, char *name);
i32 GizmoBlowupGetNameTableId(char *name);
int NuStrICmp(const char *a, const char *b);
void Unk_GizBuildIt005cc3e0(GIZBUILDIT *buildit, WORLDINFO_s *world);

typedef struct BUILDITANIMOBJ_s {
  struct BUILDITANIMOBJ_s *next; // 0x00
  u8 pad4[0x10 - 4];
  void *p10; // 0x10
  void *p14; // 0x14
} BUILDITANIMOBJ;

typedef struct BUILDITANIMSET_s {
  u8 pad0[0x24];
  BUILDITANIMOBJ *objects; // 0x24
} BUILDITANIMSET;

struct Unk5cd0b0Mat {
  u8 b[0x40];
};
struct Unk5cd0b0Obj {
  u8 pad0[0x24];
  Unk5cd0b0Mat *mat;
};
i32 GameAnimSet_JumpToEnd(void *set);
void GameAnimSet_SetVisibility(void *set, i32 visibility);

struct Unk5ccee0Part {
  u8 pad0[0x24];
  u8 *p24;
};
struct Unk5ccee0Obj {
  u8 pad0[0x10];
  void *set;
  Unk5ccee0Part **parts;
  u32 p18;
  u8 pad1c[0x44 - 0x1c];
  f32 f44;
  f32 f48;
  u8 pad4c[0x70 - 0x4c];
  u8 count;
  u8 b71;
  u8 b72;
  u8 cur;
  u8 pad74[0x7e - 0x74];
  u16 flags;
};
struct Unk5ccee0World {
  u8 pad0[0x138];
  void *p138;
};
extern Unk5ccee0World *WORLD;
extern i32 g_unk00960a28;
extern i16 g_unk00960a2c[];
extern f32 g_unk008510d4;
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);

// STUB: LEGOBATMAN 0x005ccee0
void Unk_005ccee0(Unk5ccee0Obj *obj, i32 a, i32 b) {
  i32 start;
  i32 i;
  if (obj == NULL || obj->set == NULL) {
    return;
  }
  f32 r;
  if (b != 0 && obj->count != 0 &&
      (r = (f32)(i32)obj->cur / (i32)obj->count) > 0.25f) {
    i32 count = obj->count;
    if (r < 0.5f) {
      start = (u32)count >> 2;
    } else if (r > 0.75f) {
      start = count * 3 / 4;
    } else {
      start = count * 2 / 4;
    }
  } else {
    start = 0;
  }
  obj->flags |= 2;
  for (i = 0; i < obj->count; i++) {
    if (a != 0 && i < obj->cur) {
      u8 *pos = obj->parts[i]->p24 + 0x70;
      AddGameDebris(WORLD->p138,
                    g_unk00960a2c[qrand() % (0xffff / g_unk00960a28 + 1)],
                    (nuvec_s *)pos);
    }
  }
  if (obj->p18 != 0) {
    for (i = start; i < obj->count; i++) {
      memcpy(obj->parts[i]->p24 + 0x80, obj->parts[i]->p24, 0x40);
    }
  } else {
    GameAnimSet_SetVisibility(obj->set, 1);
    for (i = start; i < obj->count; i++) {
      u8 *q = (u8 *)obj->parts[i];
      *(u32 *)(*(u8 **)(q + 0x10) + 0x50) &= 0xfffffffe;
      *(f32 *)(*(u8 **)(q + 0x10) + 0x4c) = *(f32 *)(q + 0x18);
    }
    obj->f44 = obj->f48 = 0.3f;
  }
  obj->flags &= 0xfffb;
  obj->cur = start;
  obj->b72 = 0;
  obj->b71 = 0;
}

// FUNCTION: LEGOBATMAN 0x005cd0b0
void FUN_005cd0b0(GIZBUILDIT *buildit) {
  if (buildit == NULL)
    return;
  buildit->visible = 1;
  if (buildit->p18 != NULL) {
    for (i32 i = 0; i < buildit->anim_object_count; i++) {
      Unk5cd0b0Mat *m = ((Unk5cd0b0Obj **)buildit->p14)[i]->mat;
      *(Unk5cd0b0Mat *)((u8 *)m + 0x80) = *m;
    }
  } else {
    GameAnimSet_SetVisibility(buildit->parts, 1);
    GameAnimSet_JumpToEnd(buildit->parts);
    buildit->step_timer = buildit->step_duration = 0.3f;
  }
  buildit->built_object_count = 0;
  if (buildit->parts != NULL)
    buildit->built_object_count = buildit->anim_object_count;
  buildit->b2 = 0;
  buildit->b72 = 0;
  buildit->build_state = 2;
  if (buildit->turn_off_when_complete) {
    if (buildit->p18 == NULL)
      GameAnimSet_SetVisibility(buildit->parts, 0);
    buildit->visible = 0;
  }
  if (GizBuildIt_FinishFn != NULL)
    GizBuildIt_FinishFn(buildit);
}

// FUNCTION: LEGOBATMAN 0x005cd170
i32 GizBuildIts_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZBUILDITSYS *sys = (GIZBUILDITSYS *)sys_ptr;
  char name[0x10];
  char blowup_name[32];
  i32 total = 0;
  u8 version = EdFileReadChar();
  sys->count = EdFileReadShort();
  if (sys->count != 0) {
    GIZBUILDIT *b = sys->buildits;
    for (i32 i = 0; i < sys->count; i++, b++) {
      EdFileRead(b->name, 0x10);
      EdFileReadNuVec(&b->v1c);
      GizmoFileReadGameAnimSet(b->parts, world, NULL, version, "GizBuildit",
                               b->name);
      b->f4c = EdFileReadFloat();
      if (version <= 6)
        EdFileReadFloat();
      b->completion_score = EdFileReadShort();
      b->s58 = EdFileReadShort();
      b->b74 = EdFileReadChar();
      b->b75 = EdFileReadChar();
      if (version > 9)
        b->f54 = EdFileReadFloat();
      else
        b->f54 = 1.0f;
      if (version >= 6)
        b->f50 = EdFileReadFloat();
      b->s7c = -1;
      if (version >= 7) {
        if (version >= 8) {
          i32 len = EdFileReadChar();
          if (len != 0) {
            EdFileRead(blowup_name, len);
            b->s7c = GizmoBlowupGetNameTableId(blowup_name);
            if (b->s7c != -1)
              b->b7 = 1;
          }
        } else {
          b->s7c = EdFileReadShort();
        }
        b->s5c = EdFileReadShort();
        b->s5e = EdFileReadShort();
        EdFileReadNuVec(&b->v60);
      }
      if (version >= 9)
        b->f6c = EdFileReadFloat();
      else if (world->area != NULL && (world->area->flags & 1))
        b->f6c = 12.0f;
      else
        b->f6c = 1.75f;
      if (version < 4) {
        b->flags76 = EdFileReadChar();
        if (version >= 2) {
          if (EdFileReadChar())
            b->flags76 |= 0x40;
          if (version >= 3 && EdFileReadChar())
            b->flags76 |= 0x80;
        }
      } else {
        b->flags76 = EdFileReadShort();
      }
      if (version > 4) {
        b->s78 = EdFileReadShort();
        if (EdFileReadChar()) {
          EdFileRead(name, 0x10);
          for (i32 j = 0; j < sys->count; j++) {
            if (!NuStrICmp(sys->buildits[j].name, name)) {
              b->p18 = &sys->buildits[j];
              b->active = 1;
              b->visible = 1;
              break;
            }
          }
        }
      }
      b->anim_object_count = 0;
      b->p14 = &((void **)sys->p10)[total];
      for (BUILDITANIMOBJ *obj = ((BUILDITANIMSET *)b->parts)->objects;
           obj != NULL; obj = obj->next) {
        if ((obj->p14 != NULL && obj->p10 != NULL) || (b->flags76 & 0x40)) {
          ((void **)b->p14)[b->anim_object_count] = obj;
          b->anim_object_count++;
          total++;
        }
      }
      Unk_GizBuildIt005cc3e0(b, world);
    }
  }
  return 1;
}
void GizmoBuildit_Activate(GIZMO *gizmo, i32 active);
void GizBuildIts_LateUpdate(void *world, void *sys, f32 dt);

// GLOBAL: LEGOBATMAN 0x00960a3c
i32 buildit_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x005ce220
ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00960ae4
  static char *name = "GizBuildit";
  // GLOBAL: LEGOBATMAN 0x00abe220
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZBUILDITPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizBuildIts_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizBuildIts_AddGizmos;
  addtype.fns.early_update_fn = GizBuildIts_EarlyUpdate;
  addtype.fns.late_update_fn = GizBuildIts_LateUpdate;
  addtype.fns.draw_fn = GizBuildIts_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoBuildit_GetGizmoName;
  addtype.fns.get_output_fn = GizmoBuildit_GetOutput;
  addtype.fns.get_output_name_fn = GizmoBuildit_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoBuildit_GetNumOutputs;
  addtype.fns.activate_fn = GizmoBuildit_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = GizmoBuildit_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoBuildit_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = GizBuildIts_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizBuildIts_ClearProgress;
  addtype.fns.store_progress_fn = GizBuildIts_StoreProgress;
  addtype.fns.reset_fn = GizBuildIts_Reset;
  addtype.fns.reserve_buffer_space_fn = GizBuildIts_ReserveBufferSpace;
  addtype.fns.load_fn = GizBuildIts_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizBuildIts_PostLoad;
  addtype.fns.add_level_sfx_fn = NULL;
  buildit_gizmotype_id = type_id;
  return &addtype;
}
