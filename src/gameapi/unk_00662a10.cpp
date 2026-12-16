// gameapi/unk_00662a10.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x00662a10
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00662a10(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's GizSpecial file (saga
// legoapi/gizmos/trigger/gizspecial.cpp, GizSpecial_GetMaxGizmos ..
// GizSpecial_RegisterGizmo 0x6631c0).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZSPECIAL_s {
  char name[0x20];    // 0x00
  void *anim_set;     // 0x20
  u8 is_reversed : 1; // 0x24
  u8 is_active : 1;   // 0x24 bit 1
  u8 pad25[3];
} GIZSPECIAL;

typedef struct GIZSPECIALSYS_s {
  GIZSPECIAL *specials; // 0x00
  i32 count;            // 0x04
  void *pool;           // 0x08
} GIZSPECIALSYS;

typedef struct GIZSPECIALPROGRESS_s {
  u32 active[8];   // 0x00
  u32 reversed[8]; // 0x20
} GIZSPECIALPROGRESS;

i32 NuStrLen(const char *s);
i32 NuStrICmp(const char *a, const char *b);
GIZMO_s *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void GameAnimSet_JumpToStart(void *anim_set);
void GameAnimSet_Play(void *anim_set, f32 speed, i32 a);
void GameAnimSet_Stop(void *anim_set);
void GameAnimSet_SetVisibility(void *anim_set, i32 visible);

// GLOBAL: LEGOBATMAN 0x00967ae4
static char gizSpec_prefix[] = "qaz_";
// GLOBAL: LEGOBATMAN 0x00967aec
i32 gizspecial_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x00662a30
i32 GizSpecial_GetMaxGizmos(void *special) {
  WORLDINFO_s *world = (WORLDINFO_s *)special;
  return world->current_level->max_gizspecials;
}

// FUNCTION: LEGOBATMAN 0x00662a50
void GizSpecial_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                          void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL) {
    for (i32 i = 0; i < world->giz_special_sys->count; i++) {
      if (NuStrLen(world->giz_special_sys->specials[i].name) != 0)
        AddGizmo(gizmo_sys, type_id, NULL,
                 &world->giz_special_sys->specials[i]);
    }
  }
}

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
i32 NuStrNCat(char *dst, const char *src, i32 n);
i32 NuStrCpy(char *dst, const char *src);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern f32 g_unk00851344;
void Unk00603f10(void *anim_set, nuhspecial_s *special, f32 a, f32 b, i32 c,
                 i32 d);

// FUNCTION: LEGOBATMAN 0x00662ac0
GIZMO_s *GizSpecial_AddByName(void *unused, char *name) {
  WORLDINFO_s *world = WorldInfo_CurrentlyLoading();
  nuhspecial_s special;
  char gizmo_name[0x20];
  if (world != NULL && name != NULL) {
    NuSpecialFind(world->scn140, &special, name, 0);
    NuStrCpy(gizmo_name, gizSpec_prefix);
    NuStrNCat(gizmo_name, name, 0x20 - NuStrLen(gizSpec_prefix));
    if (NuSpecialExistsFn(&special)) {
      GIZMO_s *gizmo = GizmoFindByName(world->gizmoSys2b0c,
                                       gizspecial_gizmotype_id, gizmo_name);
      if (gizmo != NULL) {
        return gizmo;
      }
      if (world->giz_special_sys->count <
          world->current_level->max_gizspecials) {
        GIZSPECIAL *entry =
            &world->giz_special_sys->specials[world->giz_special_sys->count];
        Unk00603f10(entry->anim_set, &special, 1.0f, g_unk00851344, 0, 1);
        world->giz_special_sys->count++;
        NuStrCpy(entry->name, gizSpec_prefix);
        NuStrNCat(entry->name, name, 0x20 - NuStrLen(gizSpec_prefix));
        return AddGizmo(world->gizmoSys2b0c, gizspecial_gizmotype_id, NULL,
                        entry);
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00662c20
char *GizSpecial_GetName(GIZSPECIAL *special) { return special->name; }

// STUB: LEGOBATMAN 0x00662c30
// found path: ecx/edx/eax swapped in the final address computation (return
// in loop, goto found, pointer add tried).
GIZSPECIAL *GizSpecial_FindByName(char *name, WORLDINFO_s *world) {
  for (i32 i = 0; i < world->giz_special_sys->count; i++) {
    if (NuStrICmp(world->giz_special_sys->specials[i].name, name) == 0)
      return &world->giz_special_sys->specials[i];
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00662c90
char *GizSpecial_GetGizmoName(GIZMO *gizmo) {
  if (gizmo != NULL)
    return GizSpecial_GetName((GIZSPECIAL *)gizmo->object);
  return NULL;
}

typedef struct GAMEANIMSETSPECIAL_s {
  u8 pad0[4];
  nuhspecial_s special; // 0x04
} GAMEANIMSETSPECIAL;

typedef struct GAMEANIMSET_s {
  u8 pad0[8];
  u8 loaded; // 0x08
  u8 pad9;
  u8 flags; // 0x0a
  u8 padb[0x18 - 0xb];
  i32 state; // 0x18
  u8 pad1c[0x24 - 0x1c];
  GAMEANIMSETSPECIAL *anim; // 0x24
} GAMEANIMSET;

int NuSpecialExistsFn(nuhspecial_s *sp);
void GameAnimSet_EvaluateState(GAMEANIMSET *set);

// FUNCTION: LEGOBATMAN 0x00662ca0
i32 GizSpecial_GetOutput(GIZMO *gizmo, i32 output, i32 query) {
  if (gizmo != NULL) {
    GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
    if (special != NULL) {
      GAMEANIMSET *set = (GAMEANIMSET *)special->anim_set;
      if (set->loaded && NuSpecialExistsFn(&set->anim->special) &&
          (special->is_active || query != 0)) {
        if (!(((GAMEANIMSET *)special->anim_set)->flags & 4))
          GameAnimSet_EvaluateState((GAMEANIMSET *)special->anim_set);
        switch (output) {
        case 0:
          return ((GAMEANIMSET *)special->anim_set)->state == 2;
        case 1:
          return ((GAMEANIMSET *)special->anim_set)->state != 0;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00662d20
char *GizSpecial_GetOutputName(GIZMO *gizmo, i32 output_index) {
  switch (output_index) {
  case 0:
    return "AtEnd";
  case 1:
    return "NotAtStart";
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00662d40
i32 GizSpecial_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x00662d50
void GizSpecial_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo == NULL)
    return;
  GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
  if (special == NULL)
    return;
  if (active != 0) {
    GameAnimSet_JumpToStart(special->anim_set);
    GameAnimSet_Play(special->anim_set, 1.0f, 1);
    special->is_active = 1;
    return;
  }
  GameAnimSet_Stop(special->anim_set);
  special->is_active = 0;
}

// FUNCTION: LEGOBATMAN 0x00662da0
i32 GizSpecial_ActivateRev(GIZMO *gizmo, i32 reversed, i32 test_only) {
  if (gizmo == NULL)
    return 0;
  GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
  if (special == NULL)
    return 0;
  if ((test_only & 1) != 0)
    return special->is_reversed != reversed;
  if (reversed != 0) {
    GameAnimSet_Play(special->anim_set, -1.0f, 1);
    special->is_reversed = 1;
    return 1;
  }
  GameAnimSet_Play(special->anim_set, 1.0f, 1);
  special->is_reversed = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00662e20
void GizSpecial_SetVisibility(GIZMO *gizmo, i32 visibility) {
  if (gizmo != NULL) {
    GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
    if (special != NULL)
      GameAnimSet_SetVisibility(special->anim_set, visibility);
  }
}

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
GIZMO *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);

// FUNCTION: LEGOBATMAN 0x00662e40
nuvec_s *GizSpecial_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL) {
    GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
    if (special != NULL && ((GAMEANIMSET *)special->anim_set)->loaded &&
        NuSpecialExistsFn(&((GAMEANIMSET *)special->anim_set)->anim->special))
      return NuSpecialGetPos(
          &((GAMEANIMSET *)special->anim_set)->anim->special);
    return NULL;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00662e90
i32 GizSpecial_UsingSpecial(GIZMO **out, void *world_ptr, i32 max, char *name) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 count = 0;
  if (world == NULL || world->giz_special_sys->specials == NULL)
    return 0;
  for (i32 i = 0; i < world->giz_special_sys->count; i++) {
    if (world->giz_special_sys->specials[i].anim_set != NULL) {
      GIZSPECIAL *special = &world->giz_special_sys->specials[i];
      if (NuStrICmp(name, special->name) == 0) {
        out[count++] = GizmoFindByName(world->gizmoSys2b0c, -1, special->name);
        if (count == max)
          return -1;
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00662f20
void GizSpecial_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZSPECIALPROGRESS *progress = (GIZSPECIALPROGRESS *)progress_ptr;
  if (world == NULL || world->giz_special_sys == NULL ||
      world->giz_special_sys->count == 0)
    return;
  GIZSPECIAL *special = world->giz_special_sys->specials;
  for (i32 i = 0; i < world->giz_special_sys->count; i++, special++) {
    special->is_active = 1;
    special->is_reversed = 0;
    if (progress != NULL && i < 256) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      special->is_active = (progress->active[word] & bit) != 0;
      special->is_reversed = (progress->reversed[word] & bit) != 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00662fc0
void *GizSpecial_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZSPECIALPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x00662fe0
void GizSpecial_ClearProgress(void *world, void *progress_ptr) {
  GIZSPECIALPROGRESS *progress = (GIZSPECIALPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->reversed, 0, sizeof(progress->reversed));
  }
}

// FUNCTION: LEGOBATMAN 0x00663020
void GizSpecial_StoreProgress(void *world_ptr, void *unused,
                              void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZSPECIALPROGRESS *progress = (GIZSPECIALPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  GizSpecial_ClearProgress(NULL, progress);
  if (world != NULL && world->giz_special_sys != NULL &&
      world->giz_special_sys->count != 0) {
    GIZSPECIAL *special = world->giz_special_sys->specials;
    for (i32 i = 0; i < world->giz_special_sys->count; i++, special++) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!special->is_active)
        progress->active[word] &= ~bit;
      if (special->is_reversed)
        progress->reversed[word] |= bit;
    }
  }
}

i32 GizSpecial_UsingSpecial(GIZMO **result, void *world_ptr, i32 capacity,
                            char *name);
void *GameBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void *GameAnimSet_CreateObjectPool(VARIPTR *buf, VARIPTR *buf_end, i32 a,
                                   i32 count);
void *GameAnimSet_Create(VARIPTR *buf, VARIPTR *buf_end, void *pool,
                         struct GAMEANIMSYS_s *sys);

// FUNCTION: LEGOBATMAN 0x006630d0
void *GizSpecial_ReserveBuffer(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->current_level->max_gizspecials != 0) {
    VARIPTR *buf = &world->buf104;
    VARIPTR *buf_end = &world->bufEnd108;
    GIZSPECIALSYS *sys =
        (GIZSPECIALSYS *)GameBufferAlloc(buf, buf_end, sizeof(GIZSPECIALSYS));
    world->giz_special_sys = sys;
    sys->pool = GameAnimSet_CreateObjectPool(
        buf, buf_end, 0, world->current_level->max_gizspecials);
    sys->specials = (GIZSPECIAL *)GameBufferAlloc(
        buf, buf_end,
        world->current_level->max_gizspecials * sizeof(GIZSPECIAL));
    for (i32 i = 0; i < world->current_level->max_gizspecials; i++)
      sys->specials[i].anim_set =
          GameAnimSet_Create(buf, buf_end, sys->pool, world->game_anim_sys);
    buf->addr = (buf->addr + 3) & ~3;
  }
  return world->giz_special_sys;
}

// FUNCTION: LEGOBATMAN 0x006631c0
ADDGIZMOTYPE *GizSpecial_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2090
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "NuSpecial";
  addtype.prefix = gizSpec_prefix;
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = GizSpecial_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizSpecial_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizSpecial_GetGizmoName;
  addtype.fns.get_output_fn = GizSpecial_GetOutput;
  addtype.fns.get_output_name_fn = GizSpecial_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizSpecial_GetNumOutputs;
  addtype.fns.activate_fn = GizSpecial_Activate;
  addtype.fns.activate_rev_fn = GizSpecial_ActivateRev;
  addtype.fns.set_visibility_fn = GizSpecial_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizSpecial_GetPos;
  addtype.fns.using_special_fn = (GIZMOUSINGSPECIALFN)GizSpecial_UsingSpecial;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = GizSpecial_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizSpecial_ClearProgress;
  addtype.fns.store_progress_fn = GizSpecial_StoreProgress;
  addtype.fns.reset_fn = GizSpecial_Reset;
  addtype.fns.reserve_buffer_space_fn = GizSpecial_ReserveBuffer;
  addtype.fns.load_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  gizspecial_gizmotype_id = type_id;
  return &addtype;
}
