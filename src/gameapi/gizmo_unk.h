#pragma once
// gameapi/gizmo_unk.h: gizmo records and the callbacks a gizmo type
// registers. GIZMO is 8 bytes (players_unk.cpp's sizeof(GIZMO)
// allocations); names from saga-pc's legoapi/gizmo/base/gizmo.h, same
// offsets. GIZMOFNS is Batman's: one slot more than TCS (pre_load_fn at
// 0x64, gizmoblowup_PreLoad) and no leading options word; ADDGIZMOTYPE
// has progress_size there instead.

#include "../nu2api/nucore/common.h"

struct BOLT_s;
struct GIZMOSYS_s;
struct nuvec_s;

typedef struct GIZMO_s {
  void *object;   // 0x00, the type's own record (TECHNO_s, GIZOBSTACLE_s, ...)
  i16 user_index; // 0x04
  u8 type_id;     // 0x06
  u8 pad7;
} GIZMO;

typedef i32 (*GIZMOGETMAXGIZMOSFN)(void *world);
typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id,
                                 void *world, void *data);
typedef void (*GIZMOUPDATEFN)(void *world, void *data, f32 delta_time);
typedef char *(*GIZMOGETGIZMONAMEFN)(GIZMO *gizmo);
typedef i32 (*GIZMOGETOUTPUTFN)(GIZMO *gizmo, i32 output, i32 mode);
typedef char *(*GIZMOGETOUTPUTNAMEFN)(GIZMO *gizmo, i32 output);
typedef i32 (*GIZMOGETNUMOUTPUTSFN)(GIZMO *gizmo);
typedef void (*GIZMOACTIVATEFN)(GIZMO *gizmo, i32 active);
typedef i32 (*GIZMOACTIVATEREVFN)(GIZMO *gizmo, i32 reverse, i32 query);
typedef void (*GIZMOSETVISIBILITYFN)(GIZMO *gizmo, i32 visible);
typedef i32 (*GIZMOGETVISIBILITYFN)(GIZMO *gizmo);
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);
typedef i32 (*GIZMOBOLTHITPLATFN)(void *world, void *data, struct BOLT_s *bolt,
                                  u8 *hit_flags);
typedef void *(*GIZMOALLOCATEPROGRESSDATAFN)(VARIPTR *buffer,
                                             VARIPTR *buffer_end);
typedef void (*GIZMOCLEARPROGRESSFN)(void *world, void *progress);
typedef void (*GIZMOPROGRESSFN)(void *world, void *data, void *progress);
typedef void *(*GIZMORESERVEBUFFERSPACEFN)(void *world);
typedef i32 (*GIZMOLOADFN)(void *world, void *data);
typedef void (*GIZMOPOSTLOADFN)(void *world, void *data);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids,
                                   i32 *count, i32 capacity);

typedef struct GIZMOFNS_s {
  GIZMOGETMAXGIZMOSFN get_max_gizmos_fn;                 // 0x00
  GIZMOADDGIZMOSFN add_gizmos_fn;                        // 0x04
  GIZMOUPDATEFN early_update_fn;                         // 0x08
  GIZMOUPDATEFN late_update_fn;                          // 0x0c
  GIZMOUPDATEFN draw_fn;                                 // 0x10
  GIZMOUPDATEFN panel_draw_fn;                           // 0x14
  GIZMOGETGIZMONAMEFN get_gizmo_name_fn;                 // 0x18
  GIZMOGETOUTPUTFN get_output_fn;                        // 0x1c
  GIZMOGETOUTPUTNAMEFN get_output_name_fn;               // 0x20
  GIZMOGETNUMOUTPUTSFN get_num_outputs_fn;               // 0x24
  GIZMOACTIVATEFN activate_fn;                           // 0x28
  GIZMOACTIVATEREVFN activate_rev_fn;                    // 0x2c
  GIZMOSETVISIBILITYFN set_visibility_fn;                // 0x30
  GIZMOGETVISIBILITYFN get_visibility_fn;                // 0x34
  GIZMOGETPOSFN get_pos_fn;                              // 0x38
  GIZMOUSINGSPECIALFN using_special_fn;                  // 0x3c
  GIZMOBOLTHITPLATFN bolt_hit_plat_fn;                   // 0x40
  void *get_best_bolt_target_fn;                         // 0x44
  void *bolt_hit_fn;                                     // 0x48
  GIZMOALLOCATEPROGRESSDATAFN allocate_progress_data_fn; // 0x4c
  GIZMOCLEARPROGRESSFN clear_progress_fn;                // 0x50
  GIZMOPROGRESSFN store_progress_fn;                     // 0x54
  GIZMOPROGRESSFN reset_fn;                              // 0x58
  GIZMORESERVEBUFFERSPACEFN reserve_buffer_space_fn;     // 0x5c
  GIZMOLOADFN load_fn;                                   // 0x60
  GIZMOPOSTLOADFN pre_load_fn;                           // 0x64
  GIZMOPOSTLOADFN post_load_fn;                          // 0x68
  GIZMOADDLEVELSFXFN add_level_sfx_fn;                   // 0x6c
} GIZMOFNS;

// What a gizmo type's Register function hands RegisterGizmoTypes.
typedef struct ADDGIZMOTYPE_s {
  char *name;        // 0x00
  char *prefix;      // 0x04
  i16 progress_size; // 0x08
  GIZMOFNS fns;      // 0x0c
} ADDGIZMOTYPE;

// Defined in batman/players_unk.cpp.
extern ADDGIZMOTYPE Default_ADDGIZMOTYPE;
