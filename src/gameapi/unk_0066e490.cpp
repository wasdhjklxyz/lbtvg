// gameapi/unk_0066e490.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x0066e490
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0066e490(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's Plugs file (saga
// legoapi/gizmos/door/plugs.cpp, Plugs_Load .. Plugs_RegisterGizmo
// 0x66f020); Batman's plugs have seven outputs and a bigger progress block.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct PLUG_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  u16 s1c;          // 0x1c
  u16 s1e;          // 0x1e
  u16 s20;          // 0x20
  u16 s22;          // 0x22
  u16 s24;          // 0x24
  u8 active : 1;    // 0x26
  u8 visible : 1;   // 0x26 bit 1
  u8 plugged : 1;   // 0x26 bit 2
  u8 b3 : 1;        // 0x26 bit 3
  u8 pad27;
  i32 i28; // 0x28
  u16 w2c; // 0x2c
  u8 pad2e[0x40 - 0x2e];
  f32 f40; // 0x40
} PLUG;

typedef struct PLUGSYS_s {
  PLUG *plugs; // 0x00
  i32 count;   // 0x04
} PLUGSYS;

typedef struct PLUGPROGRESS_s {
  u32 visible_mask; // 0x00
  u32 active_mask;  // 0x04
  u8 b08[0x40];     // 0x08
  u8 b48[0x80];     // 0x48
} PLUGPROGRESS;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// GLOBAL: LEGOBATMAN 0x00967ff4
i32 plug_gizmotype_id = -1;
// GLOBAL: LEGOBATMAN 0x00967ff8
static char *Plug_OutputNames[7] = {"Plugged", "ID1", "ID2",       "ID3",
                                    "ID4",     "ID5", "NotPlugged"};
// GLOBAL: LEGOBATMAN 0x009680c0
static char *Plug_Name = "Plug";

i32 EdFileReadInt();
char EdFileReadChar();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
u16 EdFileReadUnsignedShort();
u8 EdFileReadUnsignedChar();

// STUB: LEGOBATMAN 0x0066e4b0
// loop head register swap: orig zero in ecx and plug_sys in eax, ours swapped.
i32 Plugs_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL || world->plug_sys == NULL || world->plug_sys->count != 0)
    return 0;
  i32 version = EdFileReadInt();
  world->plug_sys->count = EdFileReadInt();
  PLUG *plug = world->plug_sys->plugs;
  for (i32 i = 0; i < world->plug_sys->count; i++, plug++) {
    plug->b3 = 0;
    plug->s20 = 0;
    plug->s24 = 0;
    u8 c;
    switch (version) {
    case 1:
      EdFileRead(plug->name, 0x10);
      EdFileReadNuVec(&plug->position);
      plug->s1c = EdFileReadUnsignedShort();
      plug->s1e = EdFileReadUnsignedShort();
      c = EdFileReadUnsignedChar();
      if ((i8)c <= 0)
        plug->s22 = 0;
      else
        plug->s22 = 1 << (c - 1);
      plug->f40 = 0.5f;
      break;
    case 2:
      EdFileRead(plug->name, 0x10);
      EdFileReadNuVec(&plug->position);
      plug->s1c = EdFileReadUnsignedShort();
      plug->s1e = EdFileReadUnsignedShort();
      c = EdFileReadUnsignedChar();
      if ((i8)c <= 0)
        plug->s22 = 0;
      else
        plug->s22 = 1 << (c - 1);
      plug->s20 = EdFileReadUnsignedShort();
      plug->f40 = 0.5f;
      break;
    case 3:
      EdFileRead(plug->name, 0x10);
      EdFileReadNuVec(&plug->position);
      plug->s1c = EdFileReadUnsignedShort();
      plug->s1e = EdFileReadUnsignedShort();
      plug->s22 = EdFileReadUnsignedShort();
      plug->s20 = EdFileReadUnsignedShort();
      plug->f40 = 0.5f;
      break;
    case 4:
      EdFileRead(plug->name, 0x10);
      EdFileReadNuVec(&plug->position);
      plug->s1c = EdFileReadUnsignedShort();
      plug->s1e = EdFileReadUnsignedShort();
      plug->s22 = EdFileReadUnsignedShort();
      plug->s20 = EdFileReadUnsignedShort();
      plug->b3 = EdFileReadChar();
      plug->f40 = 0.5f;
      break;
    case 5:
      EdFileRead(plug->name, 0x10);
      EdFileReadNuVec(&plug->position);
      plug->s1c = EdFileReadUnsignedShort();
      plug->s1e = EdFileReadUnsignedShort();
      plug->s22 = EdFileReadUnsignedShort();
      plug->s24 = EdFileReadUnsignedShort();
      plug->s20 = EdFileReadUnsignedShort();
      plug->b3 = EdFileReadChar();
      plug->f40 = 0.5f;
      break;
    case 6:
      EdFileRead(plug->name, 0x10);
      EdFileReadNuVec(&plug->position);
      plug->s1c = EdFileReadUnsignedShort();
      plug->s1e = EdFileReadUnsignedShort();
      plug->s22 = EdFileReadUnsignedShort();
      plug->s24 = EdFileReadUnsignedShort();
      plug->s20 = EdFileReadUnsignedShort();
      plug->b3 = EdFileReadChar();
      plug->f40 = EdFileReadFloat();
      break;
    }
  }
  return 1;
}

// STUB: LEGOBATMAN 0x0066e780
// the original keeps an 8-byte stack local (a dead store of the count after
// the pops) and uses edi for the size; the local PLUGSYS copy is a guess.
void *Plugs_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->plug_sys = NULL;
  if (world->current_level->max_plugs > 0) {
    PLUGSYS sys;
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    sys.plugs = (PLUG *)world->buf104.void_ptr;
    world->buf104.addr = (world->buf104.addr +
                          world->current_level->max_plugs * sizeof(PLUG) + 3) &
                         ~3;
    world->plug_sys = (PLUGSYS *)world->buf104.void_ptr;
    world->buf104.addr += sizeof(PLUGSYS);
    sys.count = 0;
    *world->plug_sys = sys;
  }
  return world->plug_sys;
}

// FUNCTION: LEGOBATMAN 0x0066e800
void Plug_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo == NULL)
    return;
  PLUG *plug = (PLUG *)gizmo->object;
  if (!plug->active && active != 0)
    plug->w2c = 0;
  plug->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x0066e830
void Plug_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo == NULL)
    return;
  PLUG *plug = (PLUG *)gizmo->object;
  plug->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x0066e850
i32 Plug_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo != NULL) {
    PLUG *plug = (PLUG *)gizmo->object;
    if (plug != NULL) {
      if (query & 1) {
        if (plug->active)
          return value;
        return value == 0;
      }
      plug->active = value == 0;
    }
  }
  return 1;
}

#include "../nu2api/numath/numtx.h"

// TCS layout, from saga-pc legoapi/gizmos/door/plugs.h
typedef struct carry_plug_s { // size 0x34
  char name[16];              // 0x00
  NUVEC position;             // 0x10
  u16 rotation_x;             // 0x1c
  u16 rotation_y;             // 0x1e
  u16 rotation_z;             // 0x20
  u8 enabled;                 // 0x22
  u8 active : 1;              // 0x23:0
  u8 visible : 1;             // 0x23:1
  u8 plugged : 1;             // 0x23:2
  u8 unknown_23 : 5;          // 0x23:3
  u8 unknown_24[0x10];        // 0x24
} CARRY_PLUG;

void NuMtxTranslate(numtx_s *m, nuvec_s *v);

void NuMtxRotateX(numtx_s *m, i32 a);

void NuMtxRotateZ(numtx_s *m, i32 a);

void NuMtxSetRotationY(numtx_s *m, i32 a);

struct Unk66e8b0Ent {
  char pad0[0x10];
  nuvec_s pos;
  char pad1c[0x22 - 0x1c];
  u16 mask;
  char pad24[2];
  u8 flags;
  char pad27[5];
  u16 f2c;
  char pad2e[0x44 - 0x2e];
};
struct Unk66e8b0List {
  Unk66e8b0Ent *items;
  i32 count;
};
extern "C++" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x00851344
extern f32 g_unk00851344;

// STUB: LEGOBATMAN 0x0066e8b0
Unk66e8b0Ent *Unk_0066e8b0(Unk66e8b0List *list, nuvec_s *pos, f32 *out_dist,
                           i32 filter, u32 mask, Unk66e8b0Ent *only) {
  f32 best = g_unk00851344;
  Unk66e8b0Ent *result = 0;
  if (list != 0) {
    Unk66e8b0Ent *p = list->items;
    i32 i = 0;
    if (list->count > 0) {
      if (only != 0) {
        p = only;
        i = list->count;
      }
      do {
        if (filter) {
          if (p->f2c != 0)
            goto next;
          if (!(p->flags & 1))
            goto next;
          if (!(p->flags & 2))
            goto next;
          if (p->mask != 0xffff && (u16)(p->mask & mask) == 0)
            goto next;
        }
        {
          f32 d = NuVecDistSqr(pos, &p->pos, 0);
          if (d < best) {
            best = d;
            result = p;
          }
        }
      next:
        i++;
        p++;
      } while (i < list->count);
    }
  }
  if (out_dist)
    *out_dist = best;
  return result;
}

// from saga-pc legoapi/plugs.cpp
// FUNCTION: LEGOBATMAN 0x0066e980
void Plug_MakeDrawMtx(CARRY_PLUG *plug, NUMTX *matrix) {
  NuMtxSetRotationY(matrix, plug->rotation_y);
  NuMtxRotateZ(matrix, plug->rotation_z);
  NuMtxRotateX(matrix, plug->rotation_x);
  NuMtxTranslate(matrix, &plug->position);
}

struct Unk66ebf0 {
  char pad0[0x22];
  u16 f22;
  char pad1[8];
  u16 f2c;
};
extern void (*lbl_00ad2698)(Unk66ebf0 *, i32, i32);

// FUNCTION: LEGOBATMAN 0x0066ebf0
i32 FUN_0066ebf0(Unk66ebf0 *p, i32 a, i32 b) {
  if (p != 0) {
    p->f2c |= p->f22 & b;
    if (lbl_00ad2698 != 0) {
      lbl_00ad2698(p, a, b);
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0066ec30
void Plugs_Draw(void *world, void *unused, f32 dt) {}

// FUNCTION: LEGOBATMAN 0x0066ec40
i32 Plugs_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  return world != NULL ? world->current_level->max_plugs : 0;
}

// FUNCTION: LEGOBATMAN 0x0066ec60
void Plugs_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                     void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL || world->plug_sys == NULL)
    return;
  for (i32 i = 0; i < world->plug_sys->count; i++) {
    if (NuStrLen(world->plug_sys->plugs[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->plug_sys->plugs[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0066ecd0
char *Plug_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((PLUG *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0066ece0
i32 Plug_GetNumOutputs(GIZMO *gizmo) { return 7; }

// FUNCTION: LEGOBATMAN 0x0066ecf0
char *Plug_GetOutputName(GIZMO *gizmo, i32 output_index) {
  if ((u32)output_index <= 6)
    return Plug_OutputNames[output_index];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0066eda0
void *Plugs_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(PLUGPROGRESS));
}

// STUB: LEGOBATMAN 0x0066edc0
// the two mask stores are scheduled around the first memset's pushes
// differently (stores first, stores after, memset form tried).
void Plugs_ClearProgress(void *world, void *progress_ptr) {
  PLUGPROGRESS *progress = (PLUGPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  progress->visible_mask = 0xffffffff;
  progress->active_mask = 0xffffffff;
  memset(progress->b48, -1, sizeof(progress->b48));
  memset(progress->b08, 0, sizeof(progress->b08));
}

// FUNCTION: LEGOBATMAN 0x0066eef0
nuvec_s *Plug_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((PLUG *)gizmo->object)->position;
}

i32 Plugs_Load(void *world, void *unused);
void Plugs_Update(void *world, void *unused, f32 dt);
i32 Plug_GetOutput(GIZMO *gizmo, i32 output_index, i32 b);
void Plugs_StoreProgress(void *world, void *unused, void *progress);
void Plugs_Reset(void *world, void *unused, void *progress);

// FUNCTION: LEGOBATMAN 0x0066f020
ADDGIZMOTYPE *Plugs_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad26a0
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = Plug_Name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(PLUGPROGRESS);
  addtype.fns.get_max_gizmos_fn = Plugs_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Plugs_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = Plugs_Update;
  addtype.fns.draw_fn = Plugs_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Plug_GetGizmoName;
  addtype.fns.get_output_fn = Plug_GetOutput;
  addtype.fns.get_output_name_fn = Plug_GetOutputName;
  addtype.fns.get_num_outputs_fn = Plug_GetNumOutputs;
  addtype.fns.activate_fn = Plug_Activate;
  addtype.fns.activate_rev_fn = Plug_ActivateRev;
  addtype.fns.set_visibility_fn = Plug_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Plug_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Plugs_AllocateProgressData;
  addtype.fns.clear_progress_fn = Plugs_ClearProgress;
  addtype.fns.store_progress_fn = Plugs_StoreProgress;
  addtype.fns.reset_fn = Plugs_Reset;
  addtype.fns.reserve_buffer_space_fn = Plugs_ReserveBufferSpace;
  addtype.fns.load_fn = Plugs_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  plug_gizmotype_id = type_id;
  return &addtype;
}
