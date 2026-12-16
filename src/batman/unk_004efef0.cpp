// batman/unk_004efef0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gizmo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004efef0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004effb0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004effd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004f0000
static void NuMtxRotateZInline(f32 *m, i32 a);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004efef0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's Signal file (saga
// legoapi/props/objects/signal.cpp, .. Signals_RegisterGizmo 0x4f2170);
// callbacks named by their RegisterGizmo slot.

#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct SIGNAL_s {
  u8 pad0[0x40];
  char name[0x10];  // 0x40
  nuvec_s position; // 0x50
  u32 special5c[3]; // 0x5c, nuhspecial_s
  i16 s68;          // 0x68
  u8 pad6a[0x74 - 0x6a];
  char b74; // 0x74
  char b75; // 0x75
  u8 pad76;
  u8 visible : 1;      // 0x77
  u8 active : 1;       // 0x77 bit 1
  u8 b77_2 : 1;        // 0x77 bit 2
  u8 has_platform : 1; // 0x77 bit 3
  u8 pad78[0x9c - 0x78];
  nuvec_s v9c;     // 0x9c
  i16 platform_id; // 0xa8
  u16 saa;         // 0xaa
  u8 padac[0xb0 - 0xac];
  struct GIZMOBLOWUP_s *blowups[(0x3d0 - 0xb0) / 4]; // 0xb0
  f32 f3d0;                                          // 0x3d0
  u8 pad3d4[0x3d8 - 0x3d4];
} SIGNAL;

typedef struct SIGNALPROGRESS_s {
  u8 suit_letters[0x20]; // 0x00
  u32 active_mask;       // 0x20
  u32 visible_mask;      // 0x24
} SIGNALPROGRESS;

i32 NuStrLen(const char *s);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 EdFileReadInt();
char EdFileReadChar();
i16 EdFileReadShort();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
u8 EdFileReadUnsignedChar();
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);
int NuSpecialExistsFn(nuhspecial_s *sp);
struct GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);

// FUNCTION: LEGOBATMAN 0x004f0100
i32 Signals_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char special_name[0x100];
  char blowup_name[0x100];
  i32 i = 0;
  if (world->signal_count == 0) {
    i32 version = EdFileReadInt();
    world->signal_count = EdFileReadInt();
    for (i = 0; i < world->signal_count; i++) {
      SIGNAL *sig = &world->signals[i];
      EdFileRead(world->signals[i].name, 0x10);
      EdFileReadNuVec(&world->signals[i].position);
      world->signals[i].b74 = EdFileReadChar();
      if (version >= 2) {
        world->signals[i].b75 = EdFileReadChar();
        world->signals[i].s68 = EdFileReadShort();
      } else {
        world->signals[i].b75 = 'b';
        world->signals[i].s68 = 0;
      }
      if (version >= 4) {
        world->signals[i].saa = EdFileReadShort();
        EdFileReadNuVec(&world->signals[i].v9c);
        if (version < 6 && !(world->signals[i].saa & 1)) {
          world->signals[i].saa |= 1;
          world->signals[i].v9c = world->signals[i].position;
        }
      } else {
        world->signals[i].saa = 0;
        world->signals[i].v9c = world->signals[i].position;
      }
      if (version >= 5) {
        i32 len = EdFileReadChar();
        if (len != 0) {
          memset(special_name, 0, sizeof(special_name));
          EdFileRead(special_name, len);
          NuSpecialFind(world->scn140,
                        (nuhspecial_s *)world->signals[i].special5c,
                        special_name, 0);
          if (!NuSpecialExistsFn((nuhspecial_s *)world->signals[i].special5c))
            memset(world->signals[i].special5c, 0,
                   sizeof(world->signals[i].special5c));
        }
      }
      if (version >= 7) {
        i32 n = EdFileReadUnsignedChar();
        i32 k = 0;
        for (i32 j = 0; j < n; j++) {
          i32 len = EdFileReadChar();
          if (len != 0) {
            EdFileRead(blowup_name, len);
            blowup_name[len] = 0;
            struct GIZMOBLOWUP_s *b =
                GizmoBlowUp_FindByName(world, blowup_name);
            if (b != NULL) {
              world->signals[i].blowups[k] = b;
              k++;
            }
          }
        }
      }
    }
    return 1;
  }
  return 0;
}

i32 NuStrICmp(const char *a, const char *b);
struct PickupHolder_s {
  char pad0[0x51d4];
  char *items;
  i32 count;
};
extern "C" i16 NewPlatPickupInst(void *object, i32 type);

// FUNCTION: LEGOBATMAN 0x004f0440
void InitPlatPickups(PickupHolder_s *w) {
  i32 i;
  for (i = 0; i < w->count; i++) {
    *(i16 *)(w->items + i * 0x3d8 + 0xa8) =
        NewPlatPickupInst(w->items + i * 0x3d8, 2);
  }
}

// FUNCTION: LEGOBATMAN 0x004f04a0
void *Signals_ReserveBufferSpace(void *world_info) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  world->signals = NULL;
  world->signal_count = 0;
  if (world->current_level->max_signals > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->signals = (SIGNAL *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_signals * sizeof(SIGNAL);
  }
  return world->signals;
}

// FUNCTION: LEGOBATMAN 0x004f0510
void Signal_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((SIGNAL *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x004f0540
i32 Signal_ActivateRev(GIZMO *gizmo, i32 active, i32 reverse) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  SIGNAL *signal = (SIGNAL *)gizmo->object;
  if ((reverse & 1) != 0)
    return active == signal->active;
  signal->active = active == 0;
  return 1;
}

extern "C" i16 NewPlatPickupInst(void *m, i32 type);
extern "C" void DeletePlatinst(i32 id);

// FUNCTION: LEGOBATMAN 0x004f05a0
static void Signal_SetVisibility(SIGNAL *signal, i32 visible) {
  u8 was_visible = signal->visible;
  signal->visible = visible != 0;
  if (signal->visible && !was_visible) {
    signal->platform_id = NewPlatPickupInst(signal, 2);
    signal->has_platform = 1;
  } else if (!signal->visible && was_visible) {
    DeletePlatinst(signal->platform_id);
  }
}

// FUNCTION: LEGOBATMAN 0x004f0610
void Signal_SetGizmoVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    Signal_SetVisibility((SIGNAL *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x004f0630
nuvec_s *Signal_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((SIGNAL *)gizmo->object)->position;
  return NULL;
}

struct Unk4f0c80Cam {
  char pad0[0x11c];
  f32 x, y, z;
};
struct Unk4f0c80Sig {
  char pad0[0x50];
  f32 x, y, z;
  char pad1[0x76 - 0x5c];
  u8 b76;
};
extern Unk4f0c80Cam *GameCam;
extern u32 PickupFlickerFrame;
extern "C" f32 NuFsqrt(f32 f);
extern const f32 g_unk0085d324;
extern const f32 g_unk0085d328;

extern char *Unk_FindItemByByte19(char key);
extern void FUN_004f0700(void);

struct Unk4f0970Sig {
  char pad0[0x77];
  u8 b0 : 1;
  u8 b1 : 1;
};

// FUNCTION: LEGOBATMAN 0x004f0970
void FUN_004f0970(PickupHolder_s *w, i32 unused, char *data) {
  char *s;
  i32 i;
  if (w == NULL) {
    return;
  }
  s = w->items;
  if (s == NULL) {
    return;
  }
  for (i = 0; i < w->count; i++, s += 0x3d8) {
    FUN_004f0700();
    if (data != NULL && i < 32) {
      i32 idx = i / 32;
      u32 mask = 1 << (i & 0x1f);
      if (*(u8 *)(data + i) != 0) {
        *(char **)(s + 0x8c) = Unk_FindItemByByte19(*(u8 *)(data + i));
      }
      Signal_SetVisibility((SIGNAL *)s,
                           (*(u32 *)(data + idx * 4 + 0x24) & mask) != 0);
      ((Unk4f0970Sig *)s)->b1 = (*(u32 *)(data + idx * 4 + 0x20) & mask) != 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004f0c80
void FUN_004f0c80(Unk4f0c80Sig *s) {
  f32 dx = GameCam->x - s->x;
  f32 dy = GameCam->y - s->y;
  f32 dz = GameCam->z - s->z;
  f32 d = NuFsqrt(dx * dx + dy * dy + dz * dz);
  if (PickupFlickerFrame > 0) {
    if (d > 5.5f) {
      s->b76 = 3;
    } else if (d > 2.75f) {
      s->b76 = 2;
    } else {
      s->b76 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004f0d60
void Signals_EarlyUpdate(void *world_info, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->signal_count; i++)
    world->signals[i].f3d0 = 1.0f;
}

struct MINIANIMPACKET_s;
struct CHARACTERMODEL_s;
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);
void SetMiniAnimTimeRandom(CHARACTERMODEL_s *model, MINIANIMPACKET_s *packet);
struct SignalCharModelInner {
  char pad0[0x550];
  i32 f550;
};
struct SignalCharModel {
  char pad0[0xc];
  SignalCharModelInner *inner;
  char pad10[0x6c - 0x10];
};
struct SignalCharSys {
  char pad0[0x18];
  SignalCharModel *models;
  i16 *model_ids;
};
extern SignalCharSys *apicharsys;
struct SignalAnimView {
  char pad0[0xae];
  i16 char_index;
};

// STUB: LEGOBATMAN 0x004f0690
static void Signal_ResetAnim(SignalAnimView *signal) {
  SignalCharSys *sys = apicharsys;
  i16 *ids = sys->model_ids;
  SignalCharModel *model = NULL;
  i32 anim = 0x154;
  i32 id = ids[signal->char_index];
  if (id != -1) {
    model = &sys->models[id];
    if (model->inner->f550 == 0)
      anim = 1;
  }
  ResetMiniAnimPacket((MINIANIMPACKET_s *)((char *)signal + 0x3ac), anim);
  SetMiniAnimTimeRandom((CHARACTERMODEL_s *)model,
                        (MINIANIMPACKET_s *)((char *)signal + 0x3ac));
}

extern f32 g_unk00851344;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// STUB: LEGOBATMAN 0x004f11a0
char *FUN_004f11a0(char *w, nuvec_s *pos, char *p, f32 *out, i32 flag) {
  char *best = NULL;
  f32 best_dist = g_unk00851344;
  char *e = *(char **)(w + 0x51d4);
  for (i32 i = 0; i < *(i32 *)(w + 0x51d8); i++, e += 0x3d8) {
    f32 d;
    if (p != NULL) {
      u8 f = *(u8 *)(e + 0x77);
      if (!(f & 1) || !(f & 2) || (f & 4))
        continue;
      if (flag != 0) {
        char *q = *(char **)(e + 0x8c);
        u16 v = *(u16 *)(p + 0x15b0);
        if (*(u16 *)(q + 0x48) != v || *(u16 *)(q + 0x4a) != v)
          continue;
      }
      d = NuVecDistSqr(pos, (nuvec_s *)(e + 0x90), NULL);
    } else {
      d = NuVecDistSqr(pos, (nuvec_s *)(e + 0x50), NULL);
    }
    if (d < best_dist) {
      best_dist = d;
      best = e;
    }
  }
  if (out != NULL)
    *out = best_dist;
  return best;
}

// FUNCTION: LEGOBATMAN 0x004f12c0
char *FindPickupByName(PickupHolder_s *w, char *name) {
  char *item = w->items;
  for (i32 i = 0; i < w->count; i++) {
    if (NuStrICmp(item + 0x40, name) == 0)
      return item;
    item += 0x3d8;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x004f1f10
i32 Signals_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_signals;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f1f30
void Signals_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_info,
                       void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->signal_count; i++) {
    if (NuStrLen(world->signals[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->signals[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x004f1fb0
char *Signal_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((SIGNAL *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x004f1fd0
i32 Signal_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  SIGNAL *signal = (SIGNAL *)gizmo->object;
  if (signal->visible && signal->active)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f1ff0
char *Signal_GetOutputName(GIZMO *gizmo, i32 output) { return "Active"; }

// FUNCTION: LEGOBATMAN 0x004f2000
i32 Signal_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x004f2010
void *Signals_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(SIGNALPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x004f2030
void Signals_ClearProgress(void *world, void *progress_data) {
  SIGNALPROGRESS *progress = (SIGNALPROGRESS *)progress_data;
  if (progress != NULL) {
    memset(progress->suit_letters, 0, sizeof(progress->suit_letters));
    progress->active_mask = 0xffffffff;
    progress->visible_mask = 0xffffffff;
  }
}

void Signals_LateUpdate(void *world, void *unused, f32 dt);
void Signals_Draw(void *world, void *unused, f32 dt);
void Signals_StoreProgress(void *world, void *unused, void *progress);
void Signals_Reset(void *world, void *unused, void *progress);
i32 Signals_Load(void *world, void *unused);

struct SignalWorldView {
  char pad0[0x51d4];
  char *signals;
  i32 signal_count;
};

// STUB: LEGOBATMAN 0x004f2070
void Signals_StoreProgress(void *world, void *unused, void *progress) {
  SignalWorldView *w = (SignalWorldView *)world;
  char *p = (char *)progress;
  if (p == NULL)
    return;
  memset(p, 0, 0x20);
  *(i32 *)(p + 0x20) = -1;
  *(i32 *)(p + 0x24) = -1;
  if (w == NULL || w->signals == NULL)
    return;
  char *flags = w->signals + 0x77;
  i32 off = 0;
  for (i32 i = 0; i < w->signal_count; i++) {
    if (off >= 0x7b00)
      break;
    i32 bit = 1 << (i & 0x1f);
    i32 word = i / 32;
    p[i] = *(*(char **)(w->signals + off + 0x8c) + 0x19);
    if ((*flags & 1) == 0)
      *(i32 *)(p + 0x24 + word * 4) &= ~bit;
    if ((*flags & 2) == 0)
      *(i32 *)(p + 0x20 + word * 4) &= ~bit;
    off += 0x3d8;
    flags += 0x3d8;
  }
}

// FUNCTION: LEGOBATMAN 0x004f2170
ADDGIZMOTYPE *Signals_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00943f64
  static char *name = "Signal";
  // GLOBAL: LEGOBATMAN 0x009ccdb8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(SIGNALPROGRESS);
  addtype.fns.get_max_gizmos_fn = Signals_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Signals_AddGizmos;
  addtype.fns.early_update_fn = Signals_EarlyUpdate;
  addtype.fns.late_update_fn = Signals_LateUpdate;
  addtype.fns.draw_fn = Signals_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Signal_GetGizmoName;
  addtype.fns.get_output_fn = Signal_GetOutput;
  addtype.fns.get_output_name_fn = Signal_GetOutputName;
  addtype.fns.get_num_outputs_fn = Signal_GetNumOutputs;
  addtype.fns.activate_fn = Signal_Activate;
  addtype.fns.activate_rev_fn = Signal_ActivateRev;
  addtype.fns.set_visibility_fn = Signal_SetGizmoVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Signal_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Signals_AllocateProgressData;
  addtype.fns.clear_progress_fn = Signals_ClearProgress;
  addtype.fns.store_progress_fn = Signals_StoreProgress;
  addtype.fns.reset_fn = Signals_Reset;
  addtype.fns.reserve_buffer_space_fn = Signals_ReserveBufferSpace;
  addtype.fns.load_fn = Signals_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  return &addtype;
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004f0000(f32 *v, i32 i) {
  NuMtxRotateZInline(v + 16, i);
}

struct PlayerCheckInfo {
  char pad0[0x48];
  u16 id_a;
  u16 id_b;
};

struct PlayerCheckA {
  char pad0[0x1fc];
  u32 flags;
  char pad1[0x1144 - 0x200];
  void *target;
  char pad2[0x15b0 - 0x1148];
  u16 id;
};

struct PlayerCheckB {
  char pad0[0x7c];
  f32 value;
  char pad1[0x8c - 0x80];
  PlayerCheckInfo *info;
};

// STUB: LEGOBATMAN 0x004f22e0
i32 PlayerTargetCheck(PlayerCheckA *a, PlayerCheckB *b) {
  void *target;
  PlayerCheckInfo *info;
  if ((a->flags & 0x80) == 0) {
    return 0;
  }
  target = a->target;
  if (target == NULL) {
    return 0;
  }
  info = b->info;
  if (a->id != info->id_a && a->id != info->id_b) {
    return 0;
  }
  if (target == info) {
    return 0;
  }
  return b->value < 0.25f;
}

struct Unk004f2810Target {
  char pad0[0x90];
  f32 x;
  f32 y;
  f32 z;
};
struct Unk004f2810 {
  char pad0[0x80];
  f32 px;
  f32 py;
  f32 pz;
  char pad1[0x9bc - 0x8c];
  Unk004f2810Target *target;
  char pad2[0x1440 - 0x9c0];
  f32 vx;
  f32 vy;
  f32 vz;
};

// FUNCTION: LEGOBATMAN 0x004f2810
i32 FUN_004f2810(Unk004f2810 *p) {
  Unk004f2810Target *t = p->target;
  p->vx = (t->x - p->px) * 5.0;
  p->vy = (t->y - p->py) * 5.0;
  p->vz = (t->z - p->pz) * 5.0;
  return 1;
}
