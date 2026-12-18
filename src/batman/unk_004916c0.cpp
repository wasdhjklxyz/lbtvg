// batman/unk_004916c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004916c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004916c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is saga legoapi/gizmo/object/giztorpedo.cpp; PC order
// = Mac order (GizTorp_Load .. GizTorpMachine_RegisterGizmo).

#include <stddef.h>
#include <string.h>

typedef struct GIZTORPMACHINE_s {
  char name[0x10];     // 0x00
  f32 position[3];     // 0x10
  f32 activation_time; // 0x1c
  i16 s20;             // 0x20
  u8 pad22[0x28 - 0x22];
  i16 s28; // 0x28
  u8 pad2a[0x2d - 0x2a];
  u8 active : 1;  // 0x2d bit 0
  u8 visible : 1; // 0x2d bit 1
  u8 b2 : 1;      // 0x2d bit 2
  u8 pad2e[2];
} GIZTORPMACHINE;

typedef struct GIZTORPMACHINESYS_s {
  GIZTORPMACHINE *machines; // 0x00
  i32 count;                // 0x04
  f32 f8;                   // 0x08
} GIZTORPMACHINESYS;

typedef struct GTLEVEL_s {
  u8 pad0[0x116];
  u8 max_torp_machines; // 0x116
} GTLEVEL;

typedef struct GTWORLD_s {
  u8 pad0[0x12c];
  GTLEVEL *current_level; // 0x12c
  u8 pad130[0x5274 - 0x130];
  GIZTORPMACHINESYS *giz_torp_machine_sys; // 0x5274
} GTWORLD;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

i32 EdFileReadInt();
i16 EdFileReadShort();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(f32 *v);
u8 EdFileReadUnsignedChar();

// FUNCTION: LEGOBATMAN 0x004916f0
i32 GizTorp_Load(void *world_ptr, void *unused) {
  GTWORLD *world = (GTWORLD *)world_ptr;
  GIZTORPMACHINESYS *sys;
  if (world == NULL || (sys = world->giz_torp_machine_sys) == NULL ||
      sys->count != 0)
    return 0;
  i32 version = EdFileReadInt();
  sys->count = EdFileReadInt();
  if (version >= 3)
    sys->f8 = EdFileReadFloat();
  else
    sys->f8 = 1.0f;
  for (i32 i = 0; i < sys->count; i++) {
    EdFileRead(sys->machines[i].name, EdFileReadInt());
    EdFileReadNuVec(sys->machines[i].position);
    sys->machines[i].s20 = EdFileReadShort();
    if (version >= 2)
      sys->machines[i].b2 = EdFileReadUnsignedChar() != 0;
    else
      sys->machines[i].b2 = 0;
    if (version >= 4)
      sys->machines[i].s28 = EdFileReadShort();
    else
      sys->machines[i].s28 = 0;
  }
  return 1;
}

struct GTBufWorld {
  u8 pad0[0x104];
  union {
    u32 addr;
    void *p;
  } giz_buffer;
  u8 pad108[0x12c - 0x108];
  GTLEVEL *current_level;
  u8 pad130[0x5274 - 0x130];
  GIZTORPMACHINESYS *sys;
};

// FUNCTION: LEGOBATMAN 0x00491810
void *GizTorps_ReserveBufferSpace(void *pointer) {
  GTBufWorld *world = (GTBufWorld *)pointer;
  world->sys = NULL;
  if (world->current_level->max_torp_machines > 0) {
    world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3u;
    world->sys = (GIZTORPMACHINESYS *)world->giz_buffer.p;
    world->giz_buffer.addr += sizeof(GIZTORPMACHINESYS);
    memset(world->sys, 0, sizeof(GIZTORPMACHINESYS));
    world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3u;
    world->sys->machines = (GIZTORPMACHINE *)world->giz_buffer.p;
    world->giz_buffer.addr +=
        world->current_level->max_torp_machines * sizeof(GIZTORPMACHINE);
    memset(world->sys->machines, 0,
           world->current_level->max_torp_machines * sizeof(GIZTORPMACHINE));
    world->sys->f8 = 1.0f;
  }
  return world->sys;
}

// from saga giztorpedo.cpp
// FUNCTION: LEGOBATMAN 0x00491900
void GizTorp_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL) {
    GIZTORPMACHINE *machine = (GIZTORPMACHINE *)gizmo->object;
    machine->visible = visible != 0;
  }
}

// from saga giztorpedo.cpp
// FUNCTION: LEGOBATMAN 0x00491930
void GizTorp_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    GIZTORPMACHINE *machine = (GIZTORPMACHINE *)gizmo->object;
    machine->active = active != 0;
  }
}

#include "../nu2api/numath/nuvec.h"
struct Entry004919b0 {
  char pad0[0x10];
  nuvec_s pos;
  char pad1c[0x2d - 0x1c];
  u8 flags;
  char pad2e[2];
};
struct List004919b0 {
  Entry004919b0 *data;
  i32 count;
};
struct Owner004919b0 {
  char pad0[0x5274];
  List004919b0 *list;
};
extern f32 g_unk00851344;
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x004919b0
Entry004919b0 *FUN_004919b0(Owner004919b0 *owner, nuvec_s *pos, f32 *out_dist) {
  Entry004919b0 *best = NULL;
  f32 best_dist = g_unk00851344;
  if (owner != NULL && owner->list != NULL) {
    for (i32 i = 0; i < owner->list->count; i++) {
      Entry004919b0 *e = &owner->list->data[i];
      if ((e->flags & 1) && (e->flags & 2)) {
        f32 d = NuVecDistSqr(pos, &e->pos, NULL);
        if (d < best_dist) {
          best_dist = d;
          best = e;
        }
      }
    }
    if (out_dist != NULL)
      *out_dist = best_dist;
    return best;
  }
  return NULL;
}

// Batman's form of saga giztorpedo.cpp's GizTorp_Update
// FUNCTION: LEGOBATMAN 0x00491a90
// `t < 0.5f` / `t > 0.5f` (constant on the right) keep 0.5 as one dword in
// st(0) for the whole loop; `0.5f > t` loads a qword 0.5 each time.
void GizTorp_Update(void *world_ptr, void *unused, f32 dt) {
  GIZTORPMACHINESYS *system = ((GTWORLD *)world_ptr)->giz_torp_machine_sys;
  if (system == NULL)
    return;
  for (i32 i = 0; i < system->count; i++) {
    GIZTORPMACHINE *machine = &system->machines[i];
    if (machine->activation_time < 0.5f) {
      machine->activation_time = FRAMETIME + machine->activation_time;
      if (machine->activation_time > 0.5f)
        machine->activation_time = 0.5f;
    }
  }
}

struct GTDrawWorld {
  u8 pad0[0x2b04];
  u8 *p2b04; // 0x2b04
  u8 pad2b08[0x5274 - 0x2b08];
  GIZTORPMACHINESYS *sys; // 0x5274
};
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
extern i32 Draw3DObject(void *world, i32 idx, f32 *pos, i32 a, i32 b, i32 c,
                        f32 x, f32 y, f32 z, i32 d);
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering();
struct numtx_s {
  f32 m[16];
};
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, f32 *v);
void NuMtxPreScaleU(numtx_s *m, f32 s);
i32 NuSpecialDrawAt(void *sp, numtx_s *mtx);
// GLOBAL: LEGOBATMAN 0x00aca584
extern i32 g_unk00aca584;

// FUNCTION: LEGOBATMAN 0x00491b10
void GizTorp_Draw(void *world_ptr, void *unused, f32 elapsed) {
  GTDrawWorld *world = (GTDrawWorld *)world_ptr;
  GIZTORPMACHINESYS *system;
  numtx_s matrix;
  i32 index;
  if (world == NULL)
    return;
  system = world->sys;
  if (system == NULL || system->count == 0)
    return;
  EnableShadowMapRendering(0);
  for (index = 0; index < system->count; ++index) {
    GIZTORPMACHINE *machine = &system->machines[index];
    if (machine->visible && g_unk009cabf4 != 0) {
      NuMtxSetRotationY(&matrix, (u16)machine->s20);
      NuMtxTranslate(&matrix, machine->position);
      NuMtxPreScaleU(&matrix, system->f8);
      if (!machine->b2 && world->p2b04[0xe8e] != 0)
        NuSpecialDrawAt(world->p2b04 + 0xe80, &matrix);
      else if (machine->b2 == 1 && world->p2b04[0xe9e] != 0)
        NuSpecialDrawAt(world->p2b04 + 0xe90, &matrix);
    }
    if (machine->active && machine->activation_time > 0.0f &&
        g_unk00aca584 != 0) {
      if (machine->s28 == 2) {
        Draw3DObject(world, 0x6b, machine->position, 0, 0, 0, 1.0f, 1.0f, 1.0f,
                     2);
        Draw3DObject(world, 0x6f, machine->position, 0, 0, 0, 1.0f, 1.0f, 1.0f,
                     2);
      }
      if (machine->s28 == 1) {
        Draw3DObject(world, 0x68, machine->position, 0, 0, 0, 1.0f, 1.0f, 1.0f,
                     2);
        Draw3DObject(world, 0x6d, machine->position, 0, 0, 0, 1.0f, 1.0f, 1.0f,
                     2);
      }
    }
  }
  ResetShadowMapRendering();
}

// from saga giztorpedo.cpp
// FUNCTION: LEGOBATMAN 0x00491d70
i32 GizTorp_GetMaxGizmos(void *world_ptr) {
  GTWORLD *world = (GTWORLD *)world_ptr;
  return world != NULL ? world->current_level->max_torp_machines : 0;
}

typedef struct GIZMOSYS_s GIZMOSYS;
void AddGizmo(GIZMOSYS *gizmo_sys, i32 type_id, void *a, void *object);

// Batman's form of saga giztorpedo.cpp's GizTorp_AddGizmos
// FUNCTION: LEGOBATMAN 0x00491d90
void GizTorp_AddGizmos(GIZMOSYS *gizmo_sys, i32 type_id, void *world_ptr,
                       void *unused) {
  GTWORLD *world = (GTWORLD *)world_ptr;
  if (world != NULL && world->giz_torp_machine_sys != NULL) {
    for (i32 i = 0; i < world->giz_torp_machine_sys->count; i++) {
      if (NuStrLen(world->giz_torp_machine_sys->machines[i].name) != 0)
        AddGizmo(gizmo_sys, type_id, NULL,
                 &world->giz_torp_machine_sys->machines[i]);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00491e10
char *GizTorp_GetGizmoName(GIZMO *gizmo) {
  GIZTORPMACHINE *machine;
  if (gizmo != NULL && (machine = (GIZTORPMACHINE *)gizmo->object) != NULL)
    return machine->name;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00491e30
i32 GizTorp_GetOutput(GIZMO *gizmo, i32 a, i32 b) { return 0; }

// from saga giztorpedo.cpp
// FUNCTION: LEGOBATMAN 0x00491e40
char *GizTorp_GetOutputName(GIZMO *gizmo, i32 output_index) {
  return output_index == 0 ? "Ready" : NULL;
}

// FUNCTION: LEGOBATMAN 0x00491e60
i32 GizTorp_GetNumOutputs(GIZMO *gizmo) { return 1; }

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// FUNCTION: LEGOBATMAN 0x00491e70
void *GizTorpedo_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, 0x18);
}

// FUNCTION: LEGOBATMAN 0x00491e90
void GizTorpedo_ClearProgress(void *world, void *progress) {
  if (progress != NULL) {
    memset(progress, 0xff, 0xc);
    memset((u8 *)progress + 0xc, 0xff, 0xc);
  }
}

typedef struct GIZTORPPROGRESS_s {
  u32 active[3];  // 0x00
  u32 visible[3]; // 0x0c
} GIZTORPPROGRESS;

// FUNCTION: LEGOBATMAN 0x00491ec0
void GizTorpedo_StoreProgress(void *world, void *system_ptr,
                              void *progress_ptr) {
  GIZTORPMACHINESYS *system = (GIZTORPMACHINESYS *)system_ptr;
  GIZTORPPROGRESS *progress = (GIZTORPPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    GIZTORPMACHINE *machine = system->machines;
    for (i32 i = 0; i < system->count; i++, machine++) {
      if (i >= 3)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!machine->visible)
        progress->visible[word] &= ~bit;
      if (!machine->active)
        progress->active[word] &= ~bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00491f60
void GizTorpedoes_SetReset(void *world, void *system_ptr, void *progress_ptr) {
  GIZTORPMACHINESYS *system = (GIZTORPMACHINESYS *)system_ptr;
  GIZTORPPROGRESS *progress = (GIZTORPPROGRESS *)progress_ptr;
  GIZTORPMACHINE *machine = system->machines;
  for (i32 i = 0; i < system->count; i++, machine++) {
    if (i >= 3)
      break;
    machine->visible = progress->visible[i / 32];
    machine->active = progress->active[i / 32];
  }
}

// GLOBAL: LEGOBATMAN 0x009c8fe4
i32 giztorpmachine_gizmotype_id;

void GizTorp_ActivateRev(GIZMO *gizmo, i32 a, i32 b);
void GizTorp_Draw(void *world, void *unused, f32 dt);
i32 GizTorp_Load(void *world, void *unused);
void *GizTorps_ReserveBufferSpace(void *world);

// saga giztorpedo.cpp's GizTorpMachine_RegisterGizmo with Batman's callbacks
// FUNCTION: LEGOBATMAN 0x00491fd0
ADDGIZMOTYPE *GizTorpMachine_RegisterGizmo(i32 type_id) {
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "Torp Machine";
  addtype.prefix = "";
  addtype.progress_size = 0x18;
  addtype.fns.get_max_gizmos_fn = GizTorp_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizTorp_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = GizTorp_Update;
  addtype.fns.draw_fn = GizTorp_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizTorp_GetGizmoName;
  addtype.fns.get_output_fn = GizTorp_GetOutput;
  addtype.fns.get_output_name_fn = GizTorp_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizTorp_GetNumOutputs;
  addtype.fns.activate_fn = GizTorp_Activate;
  addtype.fns.activate_rev_fn = (GIZMOACTIVATEREVFN)GizTorp_ActivateRev;
  addtype.fns.set_visibility_fn = GizTorp_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = GizTorpedo_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizTorpedo_ClearProgress;
  addtype.fns.store_progress_fn = GizTorpedo_StoreProgress;
  addtype.fns.reset_fn = GizTorpedoes_SetReset;
  addtype.fns.reserve_buffer_space_fn = GizTorps_ReserveBufferSpace;
  addtype.fns.load_fn = GizTorp_Load;
  giztorpmachine_gizmotype_id = type_id;
  return &addtype;
}
