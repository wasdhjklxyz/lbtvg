// batman/game_deb_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

i32 LookupDebrisEffectPageIgnore(char *name, i32 page, i32 ignore);

// from saga legoapi/render/fx/game_deb.cpp
// FUNCTION: LEGOBATMAN 0x0055fd40
i32 LookupDebrisEffectPage(char *name, i32 page) {
  return LookupDebrisEffectPageIgnore(name, page, 0);
}

struct debinftype {
  char name[0x11]; // 0x00
  u8 page;         // 0x11
};

// GLOBAL: LEGOBATMAN 0x00a28cb4
extern i32 EDPP_MAX_TYPES;
// GLOBAL: LEGOBATMAN 0x00a28cb8
extern debinftype **debtab;
// GLOBAL: LEGOBATMAN 0x009eaec4
extern i32 edpp_page_used[8];

i32 NuStrICmp(const char *a, const char *b);

// from saga legoapi/render/fx/game_deb.cpp
// FUNCTION: LEGOBATMAN 0x0055fd60
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page) {
  if (name == NULL)
    return -1;
  if ((u8)page <= 7 && edpp_page_used[page] != 0) {
    for (i32 i = 1; i < EDPP_MAX_TYPES; ++i) {
      if (debtab[i] != NULL && debtab[i]->page == (u8)page &&
          NuStrICmp(debtab[i]->name, name) == 0)
        return i;
    }
  }
  for (i32 i = 1; i < EDPP_MAX_TYPES; ++i) {
    if (debtab[i] != NULL &&
        ((debtab[i]->page == 0 && edpp_page_used[0] != 0) ||
         (debtab[i]->page == 1 && edpp_page_used[1] != 0)) &&
        NuStrICmp(debtab[i]->name, name) == 0)
      return i;
  }
  return -1;
}

#include "../nu2api/numath/nuvec4.h"

#include "../gameapi/gameobject_unk.h"

#include "../nu2api/nu3d/nuspecial.h"

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nuvisibilityresult_s {                 // size 0x2c
  i32 instance_count;                                 // 0x00
  struct nuvisioctree_s *octree;                      // 0x04
  struct NUGSCN_s *source_scene;                      // 0x08
  struct visibility_occlusion_grid_s *occlusion_data; // 0x0c
  u8 unknown_10[4];                                   // 0x10
  struct visibility_instance_tree_s *instance_tree;   // 0x14
  void *portal_marker;                                // 0x18
  u8 *portal_bits;                                    // 0x1c
  u8 *clip_results;                                   // 0x20
  u8 *instance_tree_bits;                             // 0x24
  u32 flags;                                          // 0x28
} NUVISIBILITYRESULT;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nugscn_instance_bounds_s { // size 0x20
  NUVEC4 center;                          // 0x00
  NUVEC4 extent;                          // 0x10
} NUGSCN_INSTANCE_BOUNDS;

// TCS layout, from saga-pc gameapi/edtools/edanim_internal.h
typedef struct edanim_param_s { // size 0x2d4
  i32 instance_id;              // 0x000
  i32 effect_count;             // 0x004
  i32 sound_count;              // 0x008
  i32 control_mode;             // 0x00c
  i32 control_switch;           // 0x010
  f32 control_distance;         // 0x014
  f32 switch_delay;             // 0x018
  char effect_names[8][16];     // 0x01c
  i32 effect_ids[8];            // 0x09c
  i32 effect_intervals[8];      // 0x0bc
  i32 effect_flags[8];          // 0x0dc
  f32 effect_positions[8][3];   // 0x0fc
  i16 effect_angles[8];         // 0x15c
  i16 effect_angle_ranges[8];   // 0x16c
  f32 previous_time;            // 0x17c
  char sound_names[8][16];      // 0x180
  i32 sound_ids[8];             // 0x200
  i32 sound_flags[8];           // 0x220
  f32 sound_values[8];          // 0x240
  NUVEC sound_positions[8];     // 0x260
  i32 platform_id;              // 0x2c0
  f32 bounce_impulse;           // 0x2c4
  f32 bounce_spring;            // 0x2c8
  f32 bounce_damping;           // 0x2cc
  i8 page;                      // 0x2d0
  u8 unknown_2d1[3];            // 0x2d1
} EDANIM_PARAM;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct NUGSCN_s {                                    // size 0x20c
  i32 *texture_ids;                                          // 0x000
  i32 texture_count;                                         // 0x004
  struct nutexdim_s **textures;                              // 0x008
  struct numtl_s **materials;                                // 0x00c
  i32 material_count;                                        // 0x010
  i32 num_objects;                                           // 0x014
  struct nugobj_s **objects;                                 // 0x018
  i32 num_instances;                                         // 0x01c
  struct nuinstance_s *instances;                            // 0x020
  i32 special_count;                                         // 0x024
  struct nuspecial_legacy_s *specials;                       // 0x028
  u32 unknown_002c;                                          // 0x02c
  i32 spline_count;                                          // 0x030
  struct nugspline_s *splines;                               // 0x034
  u32 unknown_0038[2];                                       // 0x038
  struct NUGSCN_s **additional_scenes;                       // 0x040
  i32 frame_reset_marker;                                    // 0x044
  i16 num_instance_animations;                               // 0x048
  i16 num_instance_animation_data;                           // 0x04a
  struct nuinstanim_s *instance_animations;                  // 0x04c
  struct numtx_s *instance_animation_matrices;               // 0x050
  void **instance_animation_data;                            // 0x054
  i32 num_instance_ids;                                      // 0x058
  void *instance_ids;                                        // 0x05c
  i32 num_texture_anims;                                     // 0x060
  struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x064
  u16 *texture_anim_ids;                                     // 0x068
  i32 max_portals;                                           // 0x06c
  struct NUPORTAL *portals;                                  // 0x070
  i32 num_rooms;                                             // 0x074
  struct NUGSCNROOM_s *rooms;                                // 0x078
  u32 unknown_007c[8];                                       // 0x07c
  struct NUPORTAL_FRUSTUM *portal_frusta[16];                // 0x09c
  i32 num_portal_frusta;                                     // 0x0dc
  i32 camera_room;                                           // 0x0e0
  i32 portal_depth;                                          // 0x0e4
  u32 unknown_e8[2];                                         // 0x0e8
  i32 sphere_count;                                          // 0x0f0
  i32 portal_instance_count;                                 // 0x0f4
  struct NUPORTALSPHERE *portal_spheres;                     // 0x0f8
  NUGSCN_INSTANCE_BOUNDS *portal_boxes;                      // 0x0fc
  u32 unknown_100[4];                                        // 0x100
  struct nudisplay_list_s *display_list;                     // 0x110
  u32 unknown_0114[3];                                       // 0x114
  NUVISIBILITYRESULT visibility;                             // 0x120
  u32 unknown_014c[3];                                       // 0x14c
  i32 shader_texture_animation_enabled;                      // 0x158
  u32 unknown_015c[3];                                       // 0x15c
  i32 character_version_selector;                            // 0x168
  u32 unknown_016c[0x19];                                    // 0x16c
  struct SCENE_FIXUP_NATIVE *native_scene;                   // 0x1d0

  struct {                                       // size 0xc
    u8 *data;                                    // 0x1d4
    u32 size;                                    // 0x1d8
    u32 unknown_08;                              // 0x1dc
  } ingest;                                      // 0x1d4
  struct nugscn_anim_lookup_s *end_frame_lookup; // 0x1e0
  u32 unknown_01e4[4];                           // 0x1e4
  u32 legacy_format;                             // 0x1f4
  u32 unknown_01f8[5];                           // 0x1f8
} NUGSCN;

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);

extern EDANIM_PARAM AnimParams[64];

extern NUGSCN *edanim_page_scene[8];

NUVEC *edmainQueryLocVec(void);

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct debris_process_sphere_s { // size 0x1c
  NUVEC position;                        // 0x00
  NUVEC momentum;                        // 0x0c
  f32 time;                              // 0x18
} DEBRIS_PROCESS_SPHERE;

// TCS layout, from saga-pc gameapi/edptl.h
typedef struct debris_key_s DEBRISKEY;

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef void (*DEBRISMOMENTUMADJUSTER)(struct debris_key_s *,
                                       struct debris_info_s *,
                                       struct debris_particle_s *);

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct debris_particle_s *(*DEBRISGENERATOR)(struct debris_key_s *,
                                                     struct debris_info_s *,
                                                     f32);

// TCS layout, from saga-pc gameapi/edptl.h
struct debris_key_s {                                  // size 0x330
  NUMTX clip_matrix;                                   // 0x000
  NUMTX effect_orientation;                            // 0x040
  NUMTX emitter_orientation;                           // 0x080
  NUMTX particle_orientation;                          // 0x0c0
  struct debris_particle_chunk_s *particle_chunks[32]; // 0x100
  i16 allocated_chunk_count;                           // 0x180
  i16 effect_index;                                    // 0x182
  u8 finite;                                           // 0x184
  u8 allocation_locked;                                // 0x185
  i16 particle_count;                                  // 0x186
  i16 controlled_chunk_count;                          // 0x188
  i16 particle_cursor;                                 // 0x18a
  i16 previous_allocated_chunk_count;                  // 0x18c
  i16 previous_particle_count;                         // 0x18e
  NUVEC position;                                      // 0x190
  NUVEC emission_position;                             // 0x19c
  NUVEC momentum;                                      // 0x1a8
  NUVEC emitter_momentum;                              // 0x1b4
  DEBRISGENERATOR generator;                           // 0x1c0
  DEBRISMOMENTUMADJUSTER momentum_adjuster;            // 0x1c4
  DEBRISKEY *previous;                                 // 0x1c8
  DEBRISKEY *next;                                     // 0x1cc
  i16 emitter_rotation_x;                              // 0x1d0
  i16 emitter_rotation_y;                              // 0x1d2
  i32 finite_count;                                    // 0x1d4
  i16 emission_disabled;                               // 0x1d8
  u8 orientation_flags;                                // 0x1da
  u8 unknown_1db;                                      // 0x1db
  f32 previous_emission_time;                          // 0x1dc
  f32 emission_time;                                   // 0x1e0
  f32 emission_end_time;                               // 0x1e4
  DEBRIS_PROCESS_SPHERE process_spheres[8];            // 0x1e8
  i16 sphere_index;                                    // 0x2c8
  i16 sphere_skip_count;                               // 0x2ca
  f32 sphere_next_time;                                // 0x2cc
  i32 trigger_first;                                   // 0x2d0
  i32 trigger_second;                                  // 0x2d4
  f32 switch_variable;                                 // 0x2d8
  i16 reflection_x;                                    // 0x2dc
  i16 reflection_y;                                    // 0x2de
  f32 collision_plane;                                 // 0x2e0
  f32 reflection_scale;                                // 0x2e4
  i16 collision_timers[4];                             // 0x2e8
  i16 render_group;                                    // 0x2f0
  i16 portal_room;                                     // 0x2f2
  u8 status;                                           // 0x2f4
  u8 process_collision_sound;                          // 0x2f5
  u8 visible;                                          // 0x2f6
  u8 draw_enabled;                                     // 0x2f7
  i8 timed_flags;                                      // 0x2f8
  u8 runtime_created;                                  // 0x2f9
  u8 custom_facing;                                    // 0x2fa
  u8 unknown_2fb;                                      // 0x2fb
  struct NUGSCN_s *gscene;                             // 0x2fc

  union { // size 0x4
    f32 orientation_dirty;
    f32 clip_radius;
  }; // 0x300

  NUVEC clip_min;       // 0x304
  NUVEC clip_max;       // 0x310
  f32 cutoff_distance;  // 0x31c
  f32 last_update_time; // 0x320
  f32 emission_epoch;   // 0x324
  u16 render_priority;  // 0x328
  i16 allocation_index; // 0x32a
  void *user_data;      // 0x32c
};

extern struct debris_key_s *debkeydata;

extern i32 maxdebkeys;

extern nuvec_s *g_cameraEmitterPos;
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x0055fe70
f32 CameraEmitterDistance(nuvec_s *pos) {
  if (g_cameraEmitterPos == NULL)
    return 0.0f;
  return NuVecDist(pos, g_cameraEmitterPos, NULL);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055fe90
i32 DebrisFindAllOfType(i32 effect_index, NUVEC *positions, i32 *handles,
                        i32 capacity, i32 skip, i32 active_only) {
  i32 count = 0;
  i32 i;
  for (i = 0; i < maxdebkeys; ++i) {
    if (debkeydata[i].effect_index == effect_index &&
        (active_only == 0 || debkeydata[i].allocated_chunk_count != 0)) {
      if (count - skip >= 0 && count - skip < capacity) {
        if (positions != NULL) {
          positions[count - skip].x = debkeydata[i].position.x;
          positions[count - skip].y = debkeydata[i].position.y;
          positions[count - skip].z = debkeydata[i].position.z;
        }
        if (handles != NULL) {
          handles[count - skip] = i;
        }
      }
      ++count;
    }
  }
  return count - skip;
}

i32 DebrisTorusCollisionCheckScaleYFlag(NUVEC *, f32, f32, u8);

i32 DebrisCollisionCheckScaleYFlag(NUVEC *, f32, f32, u8);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00560960
i32 DebrisAllCollisionCheckScaleYFlag(NUVEC *p, f32 r, f32 y, u8 f) {
  i32 result = DebrisCollisionCheckScaleYFlag(p, r, y, f);
  if (result == -1) {
    DebrisTorusCollisionCheckScaleYFlag(p, r, y, f);
    return -1;
  }
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00560b20
void DebrisSetUserData(i32 handle, void *user_data) {
  if (handle != -1) {
    debkeydata[handle].user_data = user_data;
  }
}

extern f32 debris_thinning_level;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00560b60
void DebrisSetThinningLevel(f32 level) {
  debris_thinning_level = level > 1.0f ? level : 1.0f;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00560c40
float edanimPlayerAnimDistance(i32 parameter_index) {
  if (edmainQueryLocVec() != NULL) {
    nuhspecial_s special;
    NuGScnGetSpecial(&special,
                     edanim_page_scene[AnimParams[parameter_index].page],
                     AnimParams[parameter_index].instance_id);
    return NuVecDist(NuSpecialGetPos(&special), edmainQueryLocVec(), NULL);
  }
  return 0.0f;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern i32 edanim_nearest_param_id;

extern i32 edanim_nearest;

extern NUGSCN *edbits_base_scene;

i32 NuGScnNumSpecials(NUGSCN *);

extern NUVEC edanim_cam_pos;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00560cb0
void edanimDetermineNearestAnim(f32 distance) {
  nuhspecial_s special;
  NUVEC delta;
  f32 candidate;
  i32 i;
  if (edbits_base_scene == NULL) {
    return;
  }
  if (edanim_nearest != -1) {
    NuGScnGetSpecial(&special, edbits_base_scene, edanim_nearest);
    NuVecSub(&delta, &edanim_cam_pos, NuSpecialGetPos(&special));
    candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (candidate == 0.0f) {
      return;
    }
  }
  edanim_nearest = -1;
  edanim_nearest_param_id = -1;
  for (i = 0; i < NuGScnNumSpecials(edbits_base_scene); ++i) {
    NuGScnGetSpecial(&special, edbits_base_scene, i);
    NuVecSub(&delta, &edanim_cam_pos, NuSpecialGetPos(&special));
    candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (distance < 0.0f || candidate < distance) {
      distance = candidate;
      edanim_nearest = i;
    }
  }
  if (edanim_nearest != -1) {
    for (i = 0; i < 64; ++i) {
      if (AnimParams[i].instance_id == edanim_nearest) {
        edanim_nearest_param_id = i;
        return;
      }
    }
  }
}

extern i32 edanim_params_used;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561140
void edanimFreeParam(i32 index) {
  if (AnimParams[index].instance_id != -1) {
    AnimParams[index].instance_id = -1;
  }
  --edanim_params_used;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561170
void edanimSoundPlace(i32 sound_index, NUVEC *position) {
  nuhspecial_s special;
  NuGScnGetSpecial(&special, edbits_base_scene, edanim_nearest);
  NuVecSub(&AnimParams[edanim_nearest_param_id].sound_positions[sound_index],
           position, NuSpecialGetPos(&special));
}

extern i32 edanim_emitroty;

extern i32 edanim_emitrotz;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561270
void edanimParticlePlace(i32 particle_index, NUVEC *position) {
  nuhspecial_s special;
  NuGScnGetSpecial(&special, edbits_base_scene, edanim_nearest);
  NuVecSub((NUVEC *)AnimParams[edanim_nearest_param_id]
               .effect_positions[particle_index],
           position, NuSpecialGetPos(&special));
  AnimParams[edanim_nearest_param_id].effect_angles[particle_index] =
      edanim_emitrotz;
  AnimParams[edanim_nearest_param_id].effect_angle_ranges[particle_index] =
      edanim_emitroty;
}

#include <string.h>

extern i32 edanim_particle_type;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005612f0
void edanimParticleCreate(NUVEC *position) {
  i32 index = AnimParams[edanim_nearest_param_id].effect_count;
  if (index != 8 && edanim_particle_type != -1) {
    edanimParticlePlace(index, position);
    AnimParams[edanim_nearest_param_id].effect_ids[index] =
        edanim_particle_type;
    strcpy(AnimParams[edanim_nearest_param_id].effect_names[index],
           debtab[edanim_particle_type]->name);
    AnimParams[edanim_nearest_param_id].effect_intervals[index] = 60;
    AnimParams[edanim_nearest_param_id].effect_flags[index] = 0;
    ++AnimParams[edanim_nearest_param_id].effect_count;
  }
}

// FUNCTION: LEGOBATMAN 0x00560c30
extern "C" void edanimStopPage(i32 page) { ((i32 *)0x9f7a10)[page] = 0; }

// GLOBAL: LEGOBATMAN 0x00a28ab8
extern i32 g_unk00a28ab8[8];
// GLOBAL: LEGOBATMAN 0x00a0f8cc
extern i32 g_unk00a0f8cc[8];
// GLOBAL: LEGOBATMAN 0x009f7a10
extern i32 g_unk009f7a10[8];

// FUNCTION: LEGOBATMAN 0x00561500
extern "C" void edanimStartPage(i32 page) {
  if (g_unk00a28ab8[page] != 0 && g_unk00a0f8cc[page] != 0 &&
      g_unk009f7a10[page] == 0) {
    g_unk009f7a10[page] = 1;
  }
}
