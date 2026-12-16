// gameapi/unk_0066c280.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x0066c280
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0066c2a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0066c280(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's Teleport file (saga
// legoapi/gizmos/transport/teleport.cpp, Teleports_Load ..
// Teleport_RegisterGizmo 0x66dcb0).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include <stddef.h>

typedef struct TELEPORT_s {
  char name[0x10]; // 0x00
  u8 pad10[0x40 - 0x10];
  nuvec_s v40; // 0x40
  u8 pad4c[0x64 - 0x4c];
  nuvec_s v64; // 0x64
  nuvec_s v70; // 0x70
  nuvec_s v7c; // 0x7c
  f32 f88;     // 0x88
  f32 f8c;     // 0x8c
  f32 f90;     // 0x90
  f32 f94;     // 0x94
  f32 f98;     // 0x98
  f32 f9c;     // 0x9c
  u8 pada0[0xaa - 0xa0];
  u16 saa;        // 0xaa
  u16 sac;        // 0xac
  u16 sae;        // 0xae
  u8 visible : 1; // 0xb0
  u8 enabled : 1; // 0xb0 bit 1
  u8 active : 1;  // 0xb0 bit 2, occupied
  u8 padb1[0xc0 - 0xb1];
  nuhspecial_s special_c0; // 0xc0
  nuhspecial_s special_cc; // 0xcc
  nuhspecial_s special_d8; // 0xd8
  u8 pade4[0x178 - 0xe4];
} TELEPORT;

typedef struct TELEPORTPROGRESS_s {
  u32 enabled[1]; // 0x00
  u32 visible[1]; // 0x04
} TELEPORTPROGRESS;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// GLOBAL: LEGOBATMAN 0x00967e74
static char *Teleport_Prefix = "TLT_";
// GLOBAL: LEGOBATMAN 0x00967e78
i32 g_unk00967e78 = 2;
// GLOBAL: LEGOBATMAN 0x00967e7c
static char *Teleport_OutputNames[2] = {"Occupied", "Not Occupied"};
// GLOBAL: LEGOBATMAN 0x00967e84
i32 teleport_gizmotype_id = -1;

// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

i32 EdFileReadInt();
char EdFileReadChar();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
u16 EdFileReadUnsignedShort();
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);

extern f32 g_unk00851344;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

static inline f32 TeleMin(f32 a, f32 b) {
  if (a <= b) {
    return a;
  }
  return b;
}

// STUB: LEGOBATMAN 0x0066c2c0
TELEPORT *Teleport_FindNearest(char *world, nuvec_s *pos, f32 *out_dist,
                               nuvec_s *out_pos) {
  f32 best = g_unk00851344;
  TELEPORT *found = NULL;
  TELEPORT *t = *(TELEPORT **)(world + 0x4790);
  i32 i;
  for (i = 0; i < *(i32 *)(world + 0x4794); i++) {
    f32 d1 = NuVecDistSqr(pos, &t->v70, 0);
    f32 d2 = NuVecDistSqr(pos, &t->v7c, 0);
    if (d1 > d2) {
      d1 = d2;
    }
    f32 d = d1;
    if (d < best) {
      best = d;
      found = t;
    }
    t++;
  }
  if (out_dist) {
    *out_dist = best;
  }
  if (out_pos && found) {
    f32 a = NuVecDistSqr(pos, &found->v70, 0);
    f32 b = NuVecDistSqr(pos, &found->v7c, 0);
    if (a <= b) {
      *out_pos = found->v70;
    } else {
      *out_pos = found->v7c;
    }
  }
  return found;
}

// STUB: LEGOBATMAN 0x0066c3e0
// register rotation from the second EdFileRead on (orig movsx eax, ours ecx).
i32 Teleports_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char name[0x40];
  if (world->teleport_count == 0) {
    EdFileReadInt();
    i32 count = EdFileReadInt();
    TELEPORT *t = world->teleports;
    world->teleport_count = 0;
    for (i32 i = 0; i < count; i++) {
      i32 failed = 0;
      EdFileRead(t->name, EdFileReadChar());
      EdFileRead(name, EdFileReadChar());
      if (!NuSpecialFind(things_scene, &t->special_c0, name, 0))
        failed = 1;
      EdFileRead(name, EdFileReadChar());
      if (!NuSpecialFind(things_scene, &t->special_cc, name, 0))
        failed = 1;
      EdFileRead(name, EdFileReadChar());
      if (!NuSpecialFind(things_scene, &t->special_d8, name, 0))
        failed = 1;
      EdFileReadNuVec(&t->v40);
      EdFileReadNuVec(&t->v64);
      t->f88 = EdFileReadFloat();
      t->f8c = EdFileReadFloat();
      t->f90 = EdFileReadFloat();
      t->f94 = EdFileReadFloat();
      t->f98 = EdFileReadFloat();
      t->f9c = EdFileReadFloat();
      t->saa = EdFileReadUnsignedShort();
      t->sac = EdFileReadUnsignedShort();
      t->sae = EdFileReadUnsignedShort();
      if (g_unk00967e78 >= 2) {
        EdFileReadNuVec(&t->v70);
        EdFileReadNuVec(&t->v7c);
      } else {
        t->v70 = t->v40;
        t->v7c = t->v64;
      }
      if (!failed) {
        world->teleport_count++;
        t++;
      }
    }
    for (i32 j = 0; j < world->teleport_count; j++) {
      TELEPORT *p = world->teleports;
      p->visible = 1;
      if (p->f90 > 0.0f)
        p->sae |= 2;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0066c640
void *Teleports_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->teleports = NULL;
  world->teleport_count = 0;
  if (world->current_level->max_teleports > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->teleports = (TELEPORT *)world->buf104.void_ptr;
    world->buf104.addr +=
        world->current_level->max_teleports * sizeof(TELEPORT);
  }
  return world->teleports;
}

// FUNCTION: LEGOBATMAN 0x0066c690
void *Teleports_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TELEPORTPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0066c6b0
void Teleports_ClearProgress(void *world, void *progress_ptr) {
  TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->enabled[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x0066c6d0
void Teleports_StoreProgress(void *world_ptr, void *unused,
                             void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Teleports_ClearProgress(NULL, progress);
  if (world != NULL && world->teleports != NULL) {
    TELEPORT *teleport = world->teleports;
    for (i32 i = 0; i < world->teleport_count; i++, teleport++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i % 32);
      if (!teleport->visible)
        progress->visible[word] &= ~bit;
      if (!teleport->enabled)
        progress->enabled[word] &= ~bit;
    }
  }
}

extern WORLDINFO_s *WORLD;

struct TeleportE8 {
  char pad0[0xe8];
  i32 f_e8;
  char pad1[0x178 - 0xec];
};

struct Obj0066ce30Inner {
  char pad0[0xae];
  u8 fae;
};
struct Obj0066ce30 {
  char pad0[0x9bc];
  Obj0066ce30Inner *p9bc;
  char pad1[0x9da - 0x9c0];
  u8 f9da;
  char pad2[0x9e4 - 0x9db];
  u32 f9e4;
};

// STUB: LEGOBATMAN 0x0066ce30
static void FUN_0066ce30(Obj0066ce30 *o, i32 *a, i32 *b) {
  if (o->p9bc->fae & 4) {
    if (o->f9e4 & 0x400) {
      *a = 0;
      *b = 3;
    } else {
      *a = 3;
      *b = 0;
    }
  } else if (o->f9e4 & 0x400) {
    if (o->f9da > 0) {
      *a = 2;
      *b = 3;
    } else {
      *a = 0;
      *b = 1;
    }
  } else {
    if (o->f9da > 0) {
      *a = 1;
      *b = 0;
    } else {
      *a = 3;
      *b = 2;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0066cf70
void Teleports_ClearE8(WORLDINFO_s *world) {
  TeleportE8 *t = (TeleportE8 *)world->teleports;
  if (t != NULL) {
    for (i32 i = 0; i < WORLD->teleport_count; i++, t++) {
      t->f_e8 = 0;
    }
  }
}

struct TpSpecial {
  char d[0xc];
};
struct TpView {
  u8 flags;
  char pad1[0x1c - 1];
  TpSpecial sp[2];
  u16 rot[4];
  numtx_s mtx[2];
  char padbc[0xc4 - 0xbc];
  f32 blend;
  char pad_end[0x178 - 0xc8];
};
struct TpWorld {
  char pad0[0x4790];
  char *tps;
  i32 count;
};
struct TpObj {
  char pad0[0x1648 * 0 + 0x1c];
  u8 f;
};
extern i32 g_unk00960544;
extern i32 g_unk009cabf4;
extern f32 FRAMETIME;
extern i32 HIGHGAMEOBJECT;
extern char *GAMEOBJECTS_unk;
extern "C++" u16 SeekRot(u16 cur, u16 tgt, f32 rate);
extern f32 SeekLinearF(f32 cur, f32 tgt, f32 step);
extern i32 NuSpecialExistsFn(void *sp);
extern numtx_s *NuSpecialGetDrawMtx(void *sp);
extern void NuMtxPreRotateX(numtx_s *m, i32 a);

// STUB: LEGOBATMAN 0x0066cfc0
void FUN_0066cfc0(TpWorld *w) {
  TpView *t;
  i32 i;
  if (!w->tps)
    return;
  t = (TpView *)((char *)w->tps + 0xb0);
  for (i = 0; i < WORLD->teleport_count; i++, t++) {
    TpSpecial *sp = t->sp;
    u16 *r = t->rot;
    numtx_s *m = t->mtx;
    i32 j;
    for (j = 2; j != 0; j--) {
      *r = SeekRot(r[0], r[2], 5.0f);
      if (NuSpecialExistsFn(sp)) {
        *m = *NuSpecialGetDrawMtx(sp);
        NuMtxPreRotateX(m, *r);
      }
      sp++;
      r++;
      m++;
    }
    if (g_unk00960544 != -1 && (t->flags & 4)) {
      i32 k;
      for (k = 0; k < HIGHGAMEOBJECT; k++) {
        char *o = GAMEOBJECTS_unk + k * 0x1648;
        if ((o[0x1fc] & 1) && o[0x9db] == g_unk00960544)
          break;
      }
      if (k == HIGHGAMEOBJECT)
        t->flags &= ~4;
    }
    f32 target;
    if (g_unk009cabf4)
      target = 1.0f;
    else if ((t->flags & 1) && (t->flags & 2) && !(t->flags & 4))
      target = 1.0f;
    else
      target = 0.0f;
    if (t->blend != target)
      t->blend = SeekLinearF(t->blend, target, (f32)(FRAMETIME * 4.0));
  }
}

// FUNCTION: LEGOBATMAN 0x0066d180
void Unk_0066d180(void) {}

extern i32 g_unk00960544;

struct ClearFlagInner {
  char pad0[0xb0];
  u8 low : 2;
  u8 bit2 : 1;
};

struct ClearFlagObj {
  char pad0[0x9bc];
  ClearFlagInner *inner;
  char pad1[0x9db - 0x9c0];
  char id;
};

// STUB: LEGOBATMAN 0x0066d9c0
void ClearInnerFlag4(ClearFlagObj *o) {
  if (g_unk00960544 != -1 && o->id == g_unk00960544) {
    ClearFlagInner *in = o->inner;
    if (in && in->bit2) {
      ClearFlagInner *q = in;
      q->bit2 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0066dad0
i32 Teleport_ActivateRev(GIZMO *gizmo, i32 activate, i32 flags) {
  if (gizmo == NULL)
    return 0;
  TELEPORT *teleport = (TELEPORT *)gizmo->object;
  if (teleport == NULL)
    return 0;
  if ((flags & 1) != 0 && teleport->enabled != activate)
    return 0;
  if (activate != 0)
    teleport->enabled = 0;
  else if (teleport->enabled == 0)
    teleport->enabled = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0066db30
void Teleport_Activate(GIZMO *gizmo, i32 activate) {
  TELEPORT *teleport = (TELEPORT *)gizmo->object;
  if (activate != 0) {
    teleport->active = 0;
    teleport->enabled = 1;
  } else {
    teleport->enabled = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0066db60
i32 Teleport_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  return world != NULL ? world->current_level->max_teleports : 0;
}

// FUNCTION: LEGOBATMAN 0x0066db80
void Teleport_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL && world->teleports != NULL) {
    for (i32 i = 0; i < world->teleport_count; i++)
      AddGizmo(gizmo_sys, type_id, NULL, &world->teleports[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0066dbe0
char *Teleport_GetGizmoName(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return (char *)gizmo->object;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0066dc00
i32 Teleport_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL) {
    TELEPORT *teleport = (TELEPORT *)gizmo->object;
    switch (output_index) {
    case 0:
      if (teleport->active)
        return 1;
      break;
    case 1:
      if (!teleport->active)
        return 1;
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0066dc40
char *Teleport_GetOutputName(GIZMO *gizmo, i32 output_index) {
  if ((u32)output_index <= 1)
    return Teleport_OutputNames[output_index];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0066dc60
i32 Teleport_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x0066dc70
void Teleport_SetVisibility(GIZMO *gizmo, i32 visible) {
  ((TELEPORT *)gizmo->object)->visible = visible;
}

// FUNCTION: LEGOBATMAN 0x0066dc90
i32 Teleport_GetVisibility(GIZMO *gizmo) {
  if (gizmo != NULL && ((TELEPORT *)gizmo->object)->visible)
    return 1;
  return 0;
}

void Teleports_Draw(void *world, void *unused, f32 dt);
void Teleports_Reset(void *world, void *unused, void *progress);
i32 Teleports_Load(void *world, void *unused);

// FUNCTION: LEGOBATMAN 0x0066dcb0
ADDGIZMOTYPE *Teleport_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2618
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "Teleport";
  addtype.prefix = Teleport_Prefix;
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = Teleport_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Teleport_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = Teleports_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Teleport_GetGizmoName;
  addtype.fns.get_output_fn = Teleport_GetOutput;
  addtype.fns.get_output_name_fn = Teleport_GetOutputName;
  addtype.fns.get_num_outputs_fn = Teleport_GetNumOutputs;
  addtype.fns.activate_fn = Teleport_Activate;
  addtype.fns.activate_rev_fn = Teleport_ActivateRev;
  addtype.fns.set_visibility_fn = Teleport_SetVisibility;
  addtype.fns.get_visibility_fn = Teleport_GetVisibility;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Teleports_AllocateProgressData;
  addtype.fns.clear_progress_fn = Teleports_ClearProgress;
  addtype.fns.store_progress_fn = Teleports_StoreProgress;
  addtype.fns.reset_fn = Teleports_Reset;
  addtype.fns.reserve_buffer_space_fn = Teleports_ReserveBufferSpace;
  addtype.fns.load_fn = Teleports_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  teleport_gizmotype_id = type_id;
  return &addtype;
}
