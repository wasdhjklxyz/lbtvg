// gameapi/unk_00629750.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x00629750
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006297f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00629750(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's SecurityDoor file (SecurityDoors_Load ..
// SecurityDoors_RegisterGizmo 0x62bd30); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct SECURITYDOOR_s {
  u8 pad0[0x140];
  char name[0x10];  // 0x140
  nuvec_s position; // 0x150
  u8 pad15c[0x160 - 0x15c];
  i16 plats[5];    // 0x160, -1 = none
  i16 s16a;        // 0x16a
  u16 active : 1;  // 0x16c
  u16 visible : 1; // 0x16c bit 1
  u16 open : 1;    // 0x16c bit 2
  u16 b3 : 1;
  u16 b4 : 1;
  u16 b5 : 1;
  u16 b6 : 1;
  u16 b7 : 1; // 0x16c bit 7, cleared every frame
  u16 b8 : 1; // 0x16c bit 8, cleared every frame
  u16 state;  // 0x16e, 8 = fully open
  u8 pad170[0x1ba - 0x170];
  char type; // 0x1ba
  u8 pad1bb[0x1c4 - 0x1bb];
  u32 special1c4[3]; // 0x1c4, nuhspecial_s
} SECURITYDOOR;

typedef struct SECURITYDOORSYS_s {
  SECURITYDOOR *doors; // 0x00
  i32 count;           // 0x04
} SECURITYDOORSYS;

typedef struct SECURITYDOORPROGRESS_s {
  u32 visible[1]; // 0x00
  u32 active[1];  // 0x04
  u32 open[1];    // 0x08
} SECURITYDOORPROGRESS;

// GLOBAL: LEGOBATMAN 0x00964b08
extern char *SecurityDoor_OutputName;

i32 NuStrLen(const char *s);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
extern "C" void PlatOnOff(i32 index, i32 enabled);

typedef struct SECURITYDOORTYPE_s {
  char *name;
  u8 pad4[0x8c - 4];
} SECURITYDOORTYPE;

i32 NuStrICmp(const char *a, const char *b);

// GLOBAL: LEGOBATMAN 0x00acd774
extern SECURITYDOORTYPE *SecurityDoorTypes;

extern i32 g_unk00964b04;

// FUNCTION: LEGOBATMAN 0x00629810
void SecurityDoorType_SetTable(SECURITYDOORTYPE *types) {
  SecurityDoorTypes = types;
  g_unk00964b04 = -1;
  if (types != 0) {
    i32 i = 0;
    if (types->name != 0) {
      do {
        if (types[i].pad4[0x44 - 4] & 2) {
          g_unk00964b04 = i;
          return;
        }
        i++;
      } while (types[i].name != 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00629850
i32 SecurityDoorType_Find(char *name) {
  SECURITYDOORTYPE *t = SecurityDoorTypes;
  if (t != 0) {
    i32 i = 0;
    if (t->name != 0) {
      do {
        if (NuStrICmp(name, t->name) == 0)
          return i;
        t++;
        i++;
      } while (t->name != 0);
    }
  }
  return -1;
}

extern "C" i16 NewPlatPickupInst(void *object, i32 type);

struct PosRotView {
  char pad0[0x150];
  f32 pos[3];
  char pad15c[0x16a - 0x15c];
  i16 rot;
  char pad16c[0x1c4 - 0x16c];
  u32 special[3];
};
struct DrawMtxView {
  char pad0[0x20];
  f32 f20;
  char pad24[4];
  f32 f28;
  char pad2c[4];
  f32 pos[3];
};
int NuSpecialExistsFn(void *sp);
DrawMtxView *NuSpecialGetDrawMtx(void *sp);
i32 NuAtan2D(f32 dx, f32 dy);

// STUB: LEGOBATMAN 0x006298d0
static void GetObjPosRot(PosRotView *o, f32 *pos, i16 *rot) {
  pos[0] = o->pos[0];
  pos[1] = o->pos[1];
  pos[2] = o->pos[2];
  *rot = o->rot;
  if (NuSpecialExistsFn(o->special)) {
    DrawMtxView *m = NuSpecialGetDrawMtx(o->special);
    *rot = (i16)NuAtan2D(m->f20, m->f28);
    pos[0] = m->pos[0];
    pos[1] = m->pos[1];
    pos[2] = m->pos[2];
  }
}

// STUB: LEGOBATMAN 0x00629e10
void SecurityDoor_CreatePlats(SECURITYDOOR *door) {
  i32 i = 0;
  char *obj = (char *)door;
  i16 *plat = door->plats;
  do {
    struct E {
      u16 v;
      u16 p;
    };
    struct T {
      char pad[8];
      E e[1];
      char pad2[0x8c - 12];
    };
    u16 t;
    T *types;
    *plat = -1;
    types = (T *)SecurityDoorTypes;
    t = types[door->type].e[i].v;
    if (t != 0xffff)
      *plat = NewPlatPickupInst(obj, (i16)t);
    i++;
    plat++;
    obj += 0x40;
  } while (i < 5);
}

// FUNCTION: LEGOBATMAN 0x00629e70
static void SecurityDoor_PlatsOnOff(SECURITYDOOR *door, i32 on) {
  i16 *plat = door->plats;
  i32 n = 5;
  do {
    if (*plat != -1)
      PlatOnOff(*plat, on);
    plat++;
  } while (--n);
}

i32 EdFileReadInt();
i16 EdFileReadShort();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
i32 GizmoFileReadName(char *name);
char SecurityDoor_FindTypeUnk00629850(char *name);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);

// FUNCTION: LEGOBATMAN 0x00629ce0
i32 SecurityDoors_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  char name[0x40];
  if (world != NULL && sys != NULL && sys->count == 0) {
    i32 version = EdFileReadInt();
    i32 count = EdFileReadInt();
    SECURITYDOOR *door = sys->doors;
    for (i32 i = 0; i < count; i++) {
      EdFileRead(door->name, 0x10);
      EdFileReadNuVec(&door->position);
      door->s16a = EdFileReadShort();
      door->type = 0;
      if (version >= 2 && GizmoFileReadName(name))
        door->type = SecurityDoor_FindTypeUnk00629850(name);
      memset(door->special1c4, 0, sizeof(door->special1c4));
      if (version >= 3 && GizmoFileReadName(name))
        NuSpecialFind(world->scn140, (nuhspecial_s *)door->special1c4, name, 1);
      if (door->type != -1) {
        sys->count++;
        door++;
      }
    }
    return 1;
  }
  return 0;
}

struct Unk629eb0List {
  char *data;
  i32 count;
};
struct Unk629eb0Obj {
  char pad0[0x521c];
  Unk629eb0List *list;
};

// FUNCTION: LEGOBATMAN 0x00629eb0
void Unk_00629eb0(Unk629eb0Obj *obj) {
  if (obj) {
    Unk629eb0List *l = obj->list;
    if (l) {
      for (i32 i = 0; i < l->count; i++) {
        SecurityDoor_CreatePlats((SECURITYDOOR *)(l->data + i * 0x1d0));
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00629ef0
void *SecurityDoors_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SECURITYDOORSYS *sys = NULL;
  if (world->current_level->max_securitydoors > 0) {
    sys = (SECURITYDOORSYS *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                             sizeof(SECURITYDOORSYS));
    if (sys != NULL) {
      world->securitydoor_sys = sys;
      sys->doors = (SECURITYDOOR *)GameBufferAlloc(
          &world->buf104, &world->bufEnd108,
          world->current_level->max_securitydoors * sizeof(SECURITYDOOR));
    }
  }
  return sys;
}

// FUNCTION: LEGOBATMAN 0x00629f60
void SecurityDoor_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL && gizmo->object != NULL) {
    SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
    door->visible = visible != 0;
    SecurityDoor_PlatsOnOff(door, door->visible);
  }
}

void SecurityDoors_Reset(void *world, void *sys, void *progress);

// FUNCTION: LEGOBATMAN 0x0062a5c0
void SecurityDoors_EarlyUpdate(void *world, void *sys_ptr, f32 dt) {
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (world != NULL && sys != NULL) {
    SECURITYDOOR *door = sys->doors;
    if (door != NULL) {
      for (i32 i = 0; i < sys->count; i++, door++) {
        door->b7 = 0;
        door->b8 = 0;
      }
    }
  }
}

void SecurityDoors_LateUpdate(void *world, void *sys, f32 dt);
void SecurityDoors_Draw(void *world, void *sys, f32 dt);

struct Unk62acf0Entry {
  char pad0[0x150];
  nuvec_s pos150;
  nuvec_s pos15c_pad;
  char pad168[4];
  u16 flags16c;
  char pad16e[6];
  nuvec_s pos174;
  char pad180[0x1ba - 0x180];
  i8 f1ba;
  char pad1bb[0x1d0 - 0x1bb];
};
struct Unk62acf0List {
  Unk62acf0Entry *entries;
  i32 count;
};
struct Unk62acf0World {
  char pad0[0x521c];
  Unk62acf0List *list;
};
extern const f32 g_unk00851344;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// STUB: LEGOBATMAN 0x0062acf0
Unk62acf0Entry *FUN_0062acf0(Unk62acf0World *world, nuvec_s *pos, i32 mode,
                             f32 *out, i32 id1, i32 id2) {
  f32 best = g_unk00851344;
  Unk62acf0Entry *result;
  Unk62acf0Entry *e;
  Unk62acf0List *list;
  i32 i;
  i = 0;
  result = 0;
  if (world == 0)
    return 0;
  list = world->list;
  if (list == 0)
    return 0;
  e = list->entries;
  for (; i < list->count; i++, e++) {
    f32 d;
    if (id1 != -1 && e->f1ba != id1)
      continue;
    if (id2 != -1 && e->f1ba == id2)
      continue;
    if (mode != 0) {
      if (!(e->flags16c & 2) || !(e->flags16c & 1) || (e->flags16c & 4))
        continue;
      d = NuVecDistSqr(pos, &e->pos174, 0);
    } else {
      d = NuVecDistSqr(pos, &e->pos150, 0);
    }
    if (d < best) {
      best = d;
      result = e;
    }
  }
  if (out != 0)
    *out = best;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0062b240
i32 SecurityDoors_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_securitydoors;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062b260
void SecurityDoors_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                             void *sys_ptr) {
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->doors[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->doors[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0062b2c0
char *SecurityDoor_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((SECURITYDOOR *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0062b2e0
i32 SecurityDoor_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
  if (door->open && door->state == 8)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062b310
char *SecurityDoor_GetOutputName(GIZMO *gizmo, i32 output) {
  return SecurityDoor_OutputName;
}

// FUNCTION: LEGOBATMAN 0x0062b320
i32 SecurityDoor_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x0062b330
void *SecurityDoors_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(SECURITYDOORPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0062b350
void SecurityDoors_ClearProgress(void *world, void *progress_ptr) {
  SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
    progress->open[0] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0062b370
void SecurityDoors_StoreProgress(void *world, void *sys_ptr,
                                 void *progress_ptr) {
  SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  SecurityDoors_ClearProgress(NULL, progress);
  if (sys != NULL && progress != NULL) {
    SECURITYDOOR *door = sys->doors;
    for (i32 i = 0; i < sys->count; i++, door++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!door->visible)
        progress->visible[word] &= ~bit;
      if (!door->active)
        progress->active[word] &= ~bit;
      if (door->open)
        progress->open[word] |= bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062b400
nuvec_s *SecurityDoor_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((SECURITYDOOR *)gizmo->object)->position;
}

void SecurityDoors_AddLevelSfx(void *world, void *sys);
void SecurityDoor_Activate(GIZMO *gizmo, i32 active);

struct SteerTarget {
  char pad0[0x174];
  f32 x;
  char pad1[4];
  f32 z;
};

struct SteerObj {
  char pad0[0x5c];
  f32 px;
  char pad1[4];
  f32 pz;
  char pad2[0x9bc - 0x68];
  SteerTarget *target;
  char pad3[0x1440 - 0x9c0];
  f32 outx;
  char pad4[4];
  f32 outz;
};

struct SecDoorView_0062b680 {
  char pad0[0x1ba];
  signed char type;
};
struct SecChar_0062b680 {
  char pad0[0x13c];
  u32 flags;
  char pad1[0x235 - 0x140];
  signed char c235;
};
struct SecLink_0062b680 {
  char pad0[0x24];
  SecChar_0062b680 *ch;
};
struct SecPlayer_0062b680 {
  char pad0[0x54];
  SecLink_0062b680 *l54;
  char pad1[0x1574 - 0x58];
  SecLink_0062b680 *l1574;
};

struct SecCharEnt_0062b540 {
  char pad0[0xc];
  i32 *tab;
  char pad1[0x6c - 0x10];
};
struct SecCharSys_0062b540 {
  char pad0[0x18];
  SecCharEnt_0062b540 *ents;
  i16 *map;
};
struct SecDoorView_0062b540 {
  char pad0[0x1b8];
  i16 c1b8;
  signed char type;
};
struct SecObj_0062b540 {
  char pad0[0x50];
  SecCharEnt_0062b540 *ent;
};
extern SecCharSys_0062b540 *apicharsys;
extern i16 DAT_00961ae0;
extern i16 DAT_00961ae4;
extern i16 DAT_00961af8;
extern i16 DAT_00961b00;
extern char DAT_00853230[];
extern char DAT_00853264[];

// STUB: LEGOBATMAN 0x0062b540
static i32 FUN_0062b540(SecDoorView_0062b540 *door, i32 a, SecObj_0062b540 *b,
                        i16 *out2, i16 *out1) {
  if (a == 0 || door == 0 || b == 0 || out1 == 0) {
    return 0;
  }
  *out1 = -1;
  *(u16 *)b = 0xffff;
  i16 v;
  if (door->type == SecurityDoorType_Find(DAT_00853230)) {
    v = DAT_00961b00;
  } else if (door->type == SecurityDoorType_Find(DAT_00853264)) {
    v = DAT_00961af8;
  } else {
    goto next;
  }
  if (v != -1 && door->c1b8 >= 0 &&
      apicharsys->ents[apicharsys->map[door->c1b8]].tab[v] != 0) {
    *out1 = v;
  }
next:
  if (*out1 == -1 && DAT_00961ae4 != -1 && door->c1b8 >= 0 &&
      apicharsys->ents[apicharsys->map[door->c1b8]].tab[DAT_00961ae4] != 0) {
    *out1 = DAT_00961ae4;
  }
  if (DAT_00961ae0 != -1 && b->ent->tab[DAT_00961ae0] != 0) {
    *out2 = DAT_00961ae0;
  }
  if (*out1 == -1 || *out2 == -1) {
    return 0;
  }
  return 1;
}

// STUB: LEGOBATMAN 0x0062b680
static i32 FUN_0062b680(SecDoorView_0062b680 *door, SecPlayer_0062b680 *pl) {
  signed char t = door->type;
  if (SecurityDoorTypes[t].pad4[0] != 0) {
    SecChar_0062b680 *c = pl->l54->ch;
    if ((c->flags & 0x2000000) == 0 && c->c235 != t) {
      SecLink_0062b680 *l = pl->l1574;
      if (l == 0 || l->ch->c235 != t) {
        return 0;
      }
    }
  }
  return 1;
}

struct Unk62b910Obj {
  char pad0[0x19c];
  nuvec_s pos19c;
  char pad1a8[0x1dc - 0x1a8];
  f32 f1dc;
};
extern void *g_unk00ac739c;
void *SuperCarry_CarryingType(void *object, void *type);

// STUB: LEGOBATMAN 0x0062b910
i32 FUN_0062b910(Unk62acf0World *world, Unk62b910Obj *obj) {
  f32 y;
  f32 d;
  if (SuperCarry_CarryingType(obj, g_unk00ac739c) != 0) {
    y = obj->f1dc + 0.25;
    if (FUN_0062acf0(world, &obj->pos19c, (i32)obj, &d, g_unk00964b04, -1) !=
        0) {
      f32 o = d;
      d = y * y;
      if (d > o) {
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062bbc0
i32 SteerTowardsTarget(SteerObj *o) {
  SteerTarget *t = o->target;
  o->outx = (t->x - o->px) * 5.0;
  o->outz = (t->z - o->pz) * 5.0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062bd30
ADDGIZMOTYPE *SecurityDoors_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00964bb0
  static char *name = "SecurityDoor";
  // GLOBAL: LEGOBATMAN 0x00acd778
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(SECURITYDOORPROGRESS);
  addtype.fns.get_max_gizmos_fn = SecurityDoors_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = SecurityDoors_AddGizmos;
  addtype.fns.early_update_fn = SecurityDoors_EarlyUpdate;
  addtype.fns.late_update_fn = SecurityDoors_LateUpdate;
  addtype.fns.draw_fn = SecurityDoors_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = SecurityDoor_GetGizmoName;
  addtype.fns.get_output_fn = SecurityDoor_GetOutput;
  addtype.fns.get_output_name_fn = SecurityDoor_GetOutputName;
  addtype.fns.get_num_outputs_fn = SecurityDoor_GetNumOutputs;
  addtype.fns.activate_fn = SecurityDoor_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = SecurityDoor_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = SecurityDoor_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = SecurityDoors_AllocateProgressData;
  addtype.fns.clear_progress_fn = SecurityDoors_ClearProgress;
  addtype.fns.store_progress_fn = SecurityDoors_StoreProgress;
  addtype.fns.reset_fn = SecurityDoors_Reset;
  addtype.fns.reserve_buffer_space_fn = SecurityDoors_ReserveBufferSpace;
  addtype.fns.load_fn = SecurityDoors_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = (GIZMOADDLEVELSFXFN)SecurityDoors_AddLevelSfx;
  return &addtype;
}
