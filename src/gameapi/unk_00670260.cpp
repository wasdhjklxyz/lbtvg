// gameapi/unk_00670260.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x00670260
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00670260(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's GizMiniCut file (saga
// legoapi/gizmos/trigger/gizminicut.cpp, GizMiniCut_Load ..
// MiniCut_RegisterGizmo 0x670b20).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct MINICUTPART_s {
  char name[0x20];            // 0x00
  nuvec_s *resolved_position; // 0x20
  f32 f24;                    // 0x24
  f32 f28;                    // 0x28
  f32 f2c;                    // 0x2c
  f32 f30;                    // 0x30
  i16 s34;                    // 0x34
  i16 s36;                    // 0x36
  i16 s38;                    // 0x38
  u8 pad3a[0x3c - 0x3a];
  f32 f3c; // 0x3c
  f32 f40; // 0x40
} MINICUTPART;

typedef struct MINICUT_s {
  char name[0x10];    // 0x00
  MINICUTPART *parts; // 0x10
  i32 part_count;     // 0x14
  u8 state;           // 0x18
  u8 pad19;
  u16 guid; // 0x1a
  f32 f1c;  // 0x1c
  f32 f20;  // 0x20
  f32 f24;  // 0x24
  f32 f28;  // 0x28
  f32 f2c;  // 0x2c
} MINICUT;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
int sprintf(char *buf, const char *fmt, ...);
void GizMiniCut_Reset(MINICUT *minicut, WORLDINFO_s *world);

i32 EdFileReadInt();
char EdFileReadChar();
i16 EdFileReadShort();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);

// STUB: LEGOBATMAN 0x00670280
// one register: orig movsx eax, al for the first EdFileRead length, ours edx.
i32 GizMiniCut_Load(void *world_ptr, void *unused) {
  EdFileReadInt();
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->minicut_count = EdFileReadInt();
  if (world->minicut_count > world->current_level->max_minicuts)
    world->minicut_count = world->current_level->max_minicuts;
  for (i32 i = 0; i < world->minicut_count; i++) {
    MINICUT *cut = &world->minicuts[i];
    EdFileRead(cut->name, EdFileReadChar());
    cut->f1c = EdFileReadFloat();
    cut->f20 = EdFileReadFloat();
    cut->f24 = EdFileReadFloat();
    cut->f28 = EdFileReadFloat();
    cut->f2c = EdFileReadFloat();
    cut->part_count = EdFileReadChar();
    for (i32 j = 0; j < cut->part_count; j++) {
      MINICUTPART *part = &cut->parts[j];
      EdFileRead(part->name, EdFileReadChar());
      part->f24 = EdFileReadFloat();
      part->f28 = EdFileReadFloat();
      part->f2c = EdFileReadFloat();
      part->f30 = EdFileReadFloat();
      part->s34 = EdFileReadShort();
      part->s36 = EdFileReadShort();
      part->s38 = EdFileReadShort();
      part->f3c = EdFileReadFloat();
      part->f40 = EdFileReadFloat();
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006703d0
char *GizMiniCut_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? (char *)gizmo->object : NULL;
}

// FUNCTION: LEGOBATMAN 0x006703e0
i32 GizMiniCut_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  return world->current_level->max_minicuts;
}

// FUNCTION: LEGOBATMAN 0x00670400
i32 GizMiniCut_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  MINICUT *minicut = (MINICUT *)gizmo->object;
  switch (output_index) {
  case 0:
    return minicut->state == 4;
  case 1:
    return minicut->state >= 3;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00670440
void GizMiniCut_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                          void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->minicuts == NULL)
    return;
  for (i32 i = 0; i < world->minicut_count; i++)
    AddGizmo(gizmo_sys, type_id, NULL, &world->minicuts[i]);
}

// FUNCTION: LEGOBATMAN 0x00670490
i32 GizMiniCut_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x006704a0
nuvec_s *GizMiniCut_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return NULL;
  MINICUT *minicut = (MINICUT *)gizmo->object;
  if (minicut->part_count == 0)
    return NULL;
  return minicut->parts[0].resolved_position;
}

struct Item006704c0 {
  char pad0[0x10];
  char *names;
  i32 count;
  char pad18[0x30 - 0x18];
};
struct World006704c0 {
  char pad0[0x2b0c];
  void *gizmo_sys;
  char pad2b10[0x5260 - 0x2b10];
  Item006704c0 *items;
  char pad5264[4];
  i32 item_count;
};
int NuStrICmp(const char *a, const char *b);
GIZMO *GizmoFindByName(void *gizmo_sys, i32 type_id, void *name);

// FUNCTION: LEGOBATMAN 0x006704c0
i32 FUN_006704c0(GIZMO **out, World006704c0 *world, i32 max, char *name) {
  i32 found = 0;
  i32 i, j;
  if (world == NULL)
    return 0;
  for (i = 0; i < world->item_count; i++) {
    Item006704c0 *item = &world->items[i];
    for (j = 0; j < item->count; j++) {
      if (NuStrICmp(item->names + j * 0x44, name) == 0) {
        out[found] = GizmoFindByName(world->gizmo_sys, -1, item);
        found++;
        if (found >= max)
          return -1;
      }
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x00670580
char *GizMiniCut_GetOutputName(GIZMO *gizmo, i32 output_index) {
  switch (output_index) {
  case 0:
    return "Played";
  case 1:
    return "Playing";
  }
  return "Unknown!";
}

// FUNCTION: LEGOBATMAN 0x006705a0
void *GizMiniCut_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->minicuts = NULL;
  world->minicut_count = 0;
  if (world->current_level->max_minicuts != 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->minicuts = (MINICUT *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_minicuts * sizeof(MINICUT);
    memset(world->minicuts, 0,
           world->current_level->max_minicuts * sizeof(MINICUT));
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->minicut_parts = (MINICUTPART *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_minicutParts *
                          world->current_level->max_minicuts *
                          sizeof(MINICUTPART);
    memset(world->minicut_parts, 0,
           world->current_level->max_minicutParts *
               world->current_level->max_minicuts * sizeof(MINICUTPART));
    for (i32 i = 0; i < world->current_level->max_minicuts; i++) {
      world->minicuts[i].parts =
          &world->minicut_parts[world->current_level->max_minicutParts * i];
      world->minicuts[i].f24 = 2.5f;
      world->minicuts[i].f28 = 2.5f;
      world->minicuts[i].f20 = 10.0f;
      world->minicuts[i].f2c = 10.0f;
      world->minicuts[i].f1c = 0.0f;
      world->minicuts[i].part_count = 0;
      sprintf(world->minicuts[i].name, "Minicut %i", i + 1);
    }
  }
  return world->minicuts;
}

extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void FUN_00617a60(i32 flags, f32 f30, i32 s34, i32 s36, i32 s38,
                  nuvec_s *position, i32 zero, nuvec_s *offset, f32 f1c,
                  f32 f24, f32 f20, f32 f28, f32 f3c, f32 f40, f32 f2c, i32 a,
                  i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x00670760
static void MiniCut_StartParts(MINICUT *cut) {
  if (g_unk009cabf4 == 0 && MiniCutCam != 0) {
    cut->state = 1;
    return;
  }
  for (i32 i = 0; i < cut->part_count; i++) {
    nuvec_s v;
    MINICUTPART *p = &cut->parts[i];
    i32 flags;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = p->f30;
    NuVecRotateX(&v, &v, (u16)p->s34);
    NuVecRotateY(&v, &v, (u16)p->s36);
    NuVecAdd(&v, &v, p->resolved_position);
    flags = 0x8f;
    if (i == 0) {
      flags = 0x28f;
    }
    if (i == cut->part_count - 1) {
      flags |= 0x400;
    }
    if (p->f3c >= 0.0f) {
      flags |= 0x800;
    }
    if (p->f40 > 0.0f) {
      flags |= 0x1000;
    }
    FUN_00617a60(flags, p->f30, (u16)p->s34, (u16)p->s36, (u16)p->s38,
                 p->resolved_position, 0, &v, cut->f1c, cut->f24, cut->f20,
                 cut->f28, p->f3c, p->f40, cut->f2c, 0, 0, -1, 2);
    if (g_unk009cabf4 == 0) {
      cut->state = 2;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006708b0
i32 GizMiniCut_GetGuid(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return -1;
  return ((MINICUT *)gizmo->object)->guid;
}

struct Special006708d0 {
  int a, b, c;
};
void *GetNamedGameObject(AISYS_s *sys, char *name);
int NuSpecialFind(nugscn_s *scene, Special006708d0 *out, char *name, i32 flags);
int NuSpecialExistsFn(Special006708d0 *sp);
nuvec_s *NuSpecialGetDrawPos(Special006708d0 *sp);

// STUB: LEGOBATMAN 0x006708d0
void GizMiniCut_Reset(MINICUT *minicut, WORLDINFO_s *world) {
  Special006708d0 special = {0, 0, 0};
  if (minicut == NULL)
    return;
  minicut->state = 0;
  i32 off = 0;
  for (i32 i = 0; i < minicut->part_count; i++, off += 0x44) {
    MINICUTPART *part = (MINICUTPART *)((char *)minicut->parts + off);
    char *object = (char *)GetNamedGameObject(world->aiSys2bf8, part->name);
    if (object == NULL) {
      NuSpecialFind(world->scn140, &special, part->name, 0);
      if (NuSpecialExistsFn(&special) == 0) {
        char *locator = (char *)AIPathFindLocator(world->aiSys2bf8, part->name);
        if (locator != NULL)
          part->resolved_position = (nuvec_s *)(locator + 0x10);
      } else {
        part->resolved_position = NuSpecialGetDrawPos(&special);
      }
    } else {
      part->resolved_position = (nuvec_s *)(object + 0x80);
    }
    if (part->resolved_position == NULL)
      part->resolved_position = (nuvec_s *)&part->f24;
  }
}

// FUNCTION: LEGOBATMAN 0x006709b0
void GizMiniCut_ResetAll(void *world_ptr, void *a, void *b) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->minicut_count; i++)
    GizMiniCut_Reset(&world->minicuts[i], world);
}

i32 GizMiniCut_Load(void *world, void *unused);
void GizMiniCut_Update(void *world, void *unused, f32 dt);
void GizMiniCut_Activate(GIZMO *gizmo, i32 active);
i32 GizMiniCut_ActivateRev(GIZMO *gizmo, i32 value, i32 query);
i32 GizMiniCut_UsingSpecial(void);

// GLOBAL: LEGOBATMAN 0x009683e4
i32 minicut_gizmotype_id = -1;

extern i32 MiniCutCam;
struct MiniCutEntry {
  char pad0[0x18];
  u8 state;
  char pad19[0x17];
};
struct MiniCutWorld {
  char pad0[0x5260];
  MiniCutEntry *entries;
  char pad5264[4];
  i32 count;
};

// STUB: LEGOBATMAN 0x006709f0
void MiniCut_UpdateStates(MiniCutWorld *world) {
  MiniCutEntry *e = world->entries;
  if (e == 0) {
    return;
  }
  for (i32 i = 0; i < world->count; i++, e++) {
    switch (e->state) {
    case 0:
    case 4:
      break;
    case 1:
      if (MiniCutCam == 0) {
        MiniCut_StartParts((MINICUT *)e);
      }
      break;
    case 2:
      if (MiniCutCam != 0) {
        e->state = 3;
      }
      break;
    case 3:
      if (MiniCutCam == 0) {
        e->state = 4;
      }
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00670b20
ADDGIZMOTYPE *GizMiniCut_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2970
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.progress_size = 0;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = NULL;
  addtype.fns.clear_progress_fn = NULL;
  addtype.fns.store_progress_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  minicut_gizmotype_id = type_id;
  addtype.name = "MiniCut";
  addtype.prefix = "";
  addtype.fns.get_max_gizmos_fn = GizMiniCut_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizMiniCut_AddGizmos;
  addtype.fns.late_update_fn = GizMiniCut_Update;
  addtype.fns.get_gizmo_name_fn = GizMiniCut_GetGizmoName;
  addtype.fns.get_output_fn = GizMiniCut_GetOutput;
  addtype.fns.get_output_name_fn = GizMiniCut_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizMiniCut_GetNumOutputs;
  addtype.fns.activate_fn = GizMiniCut_Activate;
  addtype.fns.activate_rev_fn = GizMiniCut_ActivateRev;
  addtype.fns.get_pos_fn = GizMiniCut_GetPos;
  addtype.fns.using_special_fn = (GIZMOUSINGSPECIALFN)GizMiniCut_UsingSpecial;
  addtype.fns.reset_fn = GizMiniCut_ResetAll;
  addtype.fns.reserve_buffer_space_fn = GizMiniCut_ReserveBufferSpace;
  addtype.fns.load_fn = GizMiniCut_Load;
  return &addtype;
}
