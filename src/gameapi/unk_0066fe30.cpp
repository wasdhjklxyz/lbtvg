// gameapi/unk_0066fe30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x0066fe30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0066fe30(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's GizTimer file (saga
// legoapi/gizmos/trigger/giztimers.cpp, GizTimer_GetMaxGizmos ..
// GizTimer_RegisterGizmo 0x670150).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>

typedef struct GIZTIMER_s {
  f32 time_remaining; // 0x00
  f32 start_time;     // 0x04
  u8 pad8[2];
  u8 active : 1;      // 0x0a
  u8 random_time : 1; // 0x0a bit 1
  u8 padb;
  char name[0x10]; // 0x0c
} GIZTIMER;

i32 NuStrLen(const char *s);
void NuStrNCpy(char *dst, const char *src, i32 n);
GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
i32 qrand();
i32 EdFileReadInt();
f32 EdFileReadFloat();
u16 EdFileReadUnsignedShort();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
WORLDINFO_s *WorldInfo_CurrentlyLoading(void);

// GLOBAL: LEGOBATMAN 0x00968338
i32 giztimer_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x0066fe50
i32 GizTimer_GetMaxGizmos(void *world_info) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  if (world == NULL || world->current_level == NULL)
    return 0;
  return world->current_level->max_timers;
}

// FUNCTION: LEGOBATMAN 0x0066fe70
void GizTimer_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_info,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->giz_timer_count; i++) {
    if (NuStrLen(world->giz_timers[i].name) == 0)
      continue;
    AddGizmo(gizmo_sys, type_id, NULL, &world->giz_timers[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0066fee0
void GizTimer_Update(void *world_info, void *unused, f32 delta_time) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->giz_timer_count; i++) {
    GIZTIMER *timer = &world->giz_timers[i];
    if (timer->time_remaining >= 0.0f)
      timer->time_remaining -= delta_time;
  }
}

// FUNCTION: LEGOBATMAN 0x0066ff30
char *GizTimer_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZTIMER *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0066ff50
i32 GizTimer_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  GIZTIMER *timer = (GIZTIMER *)gizmo->object;
  if (timer->active)
    return timer->time_remaining <= 0.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0066ff70
char *GizTimer_GetOutputName(GIZMO *gizmo, i32 output_index) { return "Ping"; }

// FUNCTION: LEGOBATMAN 0x0066ff80
i32 GizTimer_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x0066ff90
void GizTimer_Activate(GIZMO *gizmo, i32 active) {
  GIZTIMER *timer = (GIZTIMER *)gizmo->object;
  if (timer->random_time)
    timer->time_remaining = qrand() * (1.0f / 65535.0f) * timer->start_time;
  else
    timer->time_remaining = timer->start_time;
  if (active)
    timer->active = 1;
  else
    timer->active = 0;
}

// FUNCTION: LEGOBATMAN 0x0066ffd0
void *GizTimer_ReserveBufferSpace(void *world_info) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  world->giz_timers = NULL;
  world->giz_timer_count = 0;
  if (world->current_level->max_timers > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->giz_timers = (GIZTIMER *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_timers * sizeof(GIZTIMER);
  }
  return world->giz_timers;
}

// FUNCTION: LEGOBATMAN 0x00670030
GIZMO *createGizTimer(void *unused, f32 time, i32 random_time, char *name) {
  WORLDINFO_s *world = WorldInfo_CurrentlyLoading();
  if (world == NULL || world->giz_timers == NULL ||
      world->giz_timer_count == world->current_level->max_timers)
    return NULL;
  GIZTIMER *timer = &world->giz_timers[world->giz_timer_count];
  timer->start_time = time;
  timer->random_time = random_time;
  NuStrNCpy(timer->name, name, sizeof(timer->name));
  world->giz_timer_count++;
  return AddGizmo(world->gizmoSys2b0c, giztimer_gizmotype_id, NULL, timer);
}

// FUNCTION: LEGOBATMAN 0x006700c0
i32 GizTimer_Load(void *world_info, void *unused) {
  nuvec_s vec;
  char buffer[16];
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  if (world->giz_timer_count == 0) {
    EdFileReadInt();
    i32 count = EdFileReadInt();
    for (i32 i = 0; i < count; i++) {
      i32 length = EdFileReadInt();
      EdFileRead(buffer, length);
      EdFileReadFloat();
      EdFileReadUnsignedShort();
      EdFileReadNuVec(&vec);
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00670150
ADDGIZMOTYPE *GizTimer_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad28f0
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "GizTimer";
  addtype.prefix = "";
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = GizTimer_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizTimer_AddGizmos;
  addtype.fns.early_update_fn = GizTimer_Update;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizTimer_GetGizmoName;
  addtype.fns.get_output_fn = GizTimer_GetOutput;
  addtype.fns.get_output_name_fn = GizTimer_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizTimer_GetNumOutputs;
  addtype.fns.activate_fn = GizTimer_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = NULL;
  addtype.fns.clear_progress_fn = NULL;
  addtype.fns.store_progress_fn = NULL;
  addtype.fns.reset_fn = NULL;
  addtype.fns.reserve_buffer_space_fn = GizTimer_ReserveBufferSpace;
  addtype.fns.load_fn = GizTimer_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  giztimer_gizmotype_id = type_id;
  return &addtype;
}
