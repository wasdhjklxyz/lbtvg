// batman/game_deb_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <string.h>

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct debris_float_key_s { // size 0x8
  f32 time;                         // 0x0
  f32 value;                        // 0x4
} DEBRIS_FLOAT_KEY;

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct debris_colour_key_s { // size 0x8
  f32 time;                          // 0x0
  u8 red;                            // 0x4
  u8 green;                          // 0x5
  u8 blue;                           // 0x6
  u8 alpha_unused;                   // 0x7
} DEBRIS_COLOUR_KEY;

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct debris_particle_s DEBRISPARTICLE;

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct debris_info_s { // size 0x428
  char name[16];               // 0x000
  u8 category;                 // 0x010
  u8 page;                     // 0x011
  u8 cutscene_only;            // 0x012
  u8 disabled;                 // 0x013
  i16 max_particles;           // 0x014
  i16 frequency;               // 0x016
  f32 emission_start_offset;   // 0x018
  f32 emission_period;         // 0x01c
  f32 emission_period_random;  // 0x020
  f32 emission_pause;          // 0x024
  f32 emission_pause_random;   // 0x028
  i8 generator_type;           // 0x02c
  i8 momentum_adjustment_type; // 0x02d
  i8 particle_type;            // 0x02e
  u8 status;                   // 0x02f
  f32 fade_delay;              // 0x030
  f32 cut_on;                  // 0x034
  f32 clip_extent;             // 0x038
  f32 sound_range;             // 0x03c
  f32 sound_range_override;    // 0x040
  f32 camera_cutoff_radius;    // 0x044
  f32 momentum_base;           // 0x048
  f32 momentum_random_x;       // 0x04c
  f32 rotor_speed_x;           // 0x050
  f32 rotor_speed_y;           // 0x054
  NUVEC emitter_random_extent; // 0x058
  NUVEC emitter_velocity;      // 0x064

  f32 file_parameters[12]; // 0x070

  f32 gravity;           // 0x0a0
  f32 particle_lifetime; // 0x0a4
  i16 texture_frames;    // 0x0a8
  i8 texture_rows;       // 0x0aa
  i8 frame_divisor;      // 0x0ab

  union { // size 0x4
    f32 rate;
    u32 packed_rate;
  } animation_rate; // 0x0ac

  f32 jib_x_frequency;                      // 0x0b0
  f32 jib_x_amplitude;                      // 0x0b4
  f32 jib_y_frequency;                      // 0x0b8
  f32 jib_y_amplitude;                      // 0x0bc
  DEBRIS_COLOUR_KEY colour_keys[8];         // 0x0c0
  DEBRIS_FLOAT_KEY alpha_keys[8];           // 0x100
  f32 particle_parameter_a;                 // 0x140
  f32 particle_parameter_b;                 // 0x144
  f32 min_size;                             // 0x148
  f32 max_size;                             // 0x14c
  DEBRIS_FLOAT_KEY width_keys[8];           // 0x150
  DEBRIS_FLOAT_KEY height_keys[8];          // 0x190
  f32 min_rotation;                         // 0x1d0
  f32 max_rotation;                         // 0x1d4
  DEBRIS_FLOAT_KEY rotation_keys[8];        // 0x1d8
  DEBRIS_FLOAT_KEY scale_keys[8];           // 0x218
  DEBRIS_FLOAT_KEY extra_keys[8];           // 0x258
  f32 texture_u0;                           // 0x298
  f32 texture_v0;                           // 0x29c
  f32 texture_u1;                           // 0x2a0
  f32 texture_v1;                           // 0x2a4
  struct debris_part_header_s *native_data; // 0x2a8
  f32 last_render_time;                     // 0x2ac
  DEBRIS_FLOAT_KEY collision_keys[8];       // 0x2b0
  i8 process_spheres;                       // 0x2f0
  i8 time_group;                            // 0x2f1
  u8 collision_flags;                       // 0x2f2
  u8 use_explicit_clip_box;                 // 0x2f3
  f32 thinning;                             // 0x2f4
  NUVEC particle_box;                       // 0x2f8
  f32 torus_radius1;                        // 0x304
  f32 torus_radius2;                        // 0x308
  f32 torus_lifetime;                       // 0x30c
  DEBRIS_FLOAT_KEY torus_keys1[8];          // 0x310
  DEBRIS_FLOAT_KEY torus_keys2[8];          // 0x350
  DEBRIS_FLOAT_KEY torus_keys3[8];          // 0x390
  i16 particle_keys[8];                     // 0x3d0
  i32 sound_data[12];                       // 0x3e0
  i8 trail_count;                           // 0x410
  i8 radial_segments;                       // 0x411
  i8 camera_facing;                         // 0x412
  u8 unknown_413;                           // 0x413
  f32 trail_time;                           // 0x414
  f32 scale_in_time;                        // 0x418
  f32 radial_floor;                         // 0x41c
  f32 scale;                                // 0x420
  i32 base_effect_index;                    // 0x424
} DEBRIS_INFO;
typedef struct debris_info_s debinftype;

i32 LookupDebrisEffectPageIgnore(char *name, i32 page, i32 ignore);

// from saga legoapi/render/fx/game_deb.cpp
// FUNCTION: LEGOBATMAN 0x0055fd40
i32 LookupDebrisEffectPage(char *name, i32 page) {
  return LookupDebrisEffectPageIgnore(name, page, 0);
}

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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055fe40
i32 LookupDebrisEffect(char *name) { return LookupDebrisEffectPage(name, 0); }

// GLOBAL: LEGOBATMAN 0x00a28c9c
extern i32 g_unk_00a28c9c;
// FUNCTION: LEGOBATMAN 0x0055fe60
void Unk_SetGlobal_0055fe60(i32 v) { g_unk_00a28c9c = v; }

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

extern f32 globaltime;
extern NUVEC debris_collide_pt;

f32 NuVecNorm(NUVEC *v, NUVEC *v0);
void NuVecScale(NUVEC *v, NUVEC *v0, f32 k);

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005601b0
i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32 key_index, NUVEC *position,
                                              f32 radius, f32 y_scale,
                                              u8 flags) {
  debinftype *effect;
  debinftype *collision;
  f32 age;
  f32 time;
  f32 ring_radius;
  f32 horizontal_radius;
  f32 vertical_radius;
  f32 dx;
  f32 dy;
  f32 dz;
  if (debkeydata[key_index].effect_index == 0 ||
      debkeydata[key_index].effect_index == -1) {
    return 0;
  }
  effect = debtab[debkeydata[key_index].effect_index];
  if (effect == NULL || (effect->collision_flags & flags) == 0) {
    return 0;
  }
  collision = effect;
  if (collision->torus_lifetime == 0.0f) {
    return 0;
  }
  ring_radius = 0.0f;
  horizontal_radius = 0.0f;
  vertical_radius = 0.0f;
  age = globaltime > debkeydata[key_index].emission_time
            ? globaltime - debkeydata[key_index].emission_time
            : globaltime - debkeydata[key_index].previous_emission_time;
  if (!(age > 0.0f && age < collision->torus_lifetime)) {
    return 0;
  }
  time = age / collision->torus_lifetime;
  {
    i32 segment;
    f32 numerator;
    f32 denominator;
    for (segment = 0; segment < 7; ++segment) {
      if (time >= collision->torus_keys1[segment].time &&
          time <= collision->torus_keys1[segment + 1].time) {
        numerator = time - collision->torus_keys1[segment].time;
        denominator = collision->torus_keys1[segment + 1].time -
                      collision->torus_keys1[segment].time;
        ring_radius = collision->torus_keys1[segment].value +
                      (numerator / denominator) *
                          (collision->torus_keys1[segment + 1].value -
                           collision->torus_keys1[segment].value);
        break;
      }
    }
  }
  {
    i32 segment;
    f32 numerator;
    f32 denominator;
    for (segment = 0; segment < 7; ++segment) {
      if (time >= collision->torus_keys2[segment].time &&
          time <= collision->torus_keys2[segment + 1].time) {
        numerator = time - collision->torus_keys2[segment].time;
        denominator = collision->torus_keys2[segment + 1].time -
                      collision->torus_keys2[segment].time;
        horizontal_radius = collision->torus_keys2[segment].value +
                            (numerator / denominator) *
                                (collision->torus_keys2[segment + 1].value -
                                 collision->torus_keys2[segment].value);
        break;
      }
    }
  }
  {
    i32 segment;
    f32 numerator;
    f32 denominator;
    for (segment = 0; segment < 7; ++segment) {
      if (time >= collision->torus_keys3[segment].time &&
          time <= collision->torus_keys3[segment + 1].time) {
        numerator = time - collision->torus_keys3[segment].time;
        denominator = collision->torus_keys3[segment + 1].time -
                      collision->torus_keys3[segment].time;
        vertical_radius = collision->torus_keys3[segment].value +
                          (numerator / denominator) *
                              (collision->torus_keys3[segment + 1].value -
                               collision->torus_keys3[segment].value);
        break;
      }
    }
  }
  ring_radius *= collision->torus_radius1;
  horizontal_radius *= collision->torus_radius2;
  vertical_radius *= collision->torus_radius2;
  debris_collide_pt.x = position->x - debkeydata[key_index].position.x;
  debris_collide_pt.y = 0.0f;
  debris_collide_pt.z = position->z - debkeydata[key_index].position.z;
  NuVecNorm(&debris_collide_pt, &debris_collide_pt);
  NuVecScale(&debris_collide_pt, &debris_collide_pt, ring_radius);
  debris_collide_pt.x += debkeydata[key_index].position.x;
  debris_collide_pt.y += debkeydata[key_index].position.y;
  debris_collide_pt.z += debkeydata[key_index].position.z;
  dx = position->x - debris_collide_pt.x;
  dy = position->y - debris_collide_pt.y;
  dz = position->z - debris_collide_pt.z;
  if (y_scale != 1.0f || horizontal_radius != vertical_radius) {
    dy *= (radius + horizontal_radius) / (radius * y_scale + vertical_radius);
  }
  return (dy * dy) + (dx * dx) + dz * dz <
         (radius + horizontal_radius) * (radius + horizontal_radius);
}

struct TorusCollData {
  i32 key_index;
  u32 flags;
};
extern i32 numtoruscolldata;
extern TorusCollData *toruscolldata;
// FUNCTION: LEGOBATMAN 0x00560530
// from saga-pc gameapi/gameliball.cpp
i32 DebrisTorusCollisionCheckScaleYFlag(NUVEC *position, f32 radius,
                                        f32 y_scale, u8 flags) {
  i32 i;
  for (i = 0; i < numtoruscolldata; ++i) {
    if ((toruscolldata[i].flags & flags) != 0 &&
        DebrisSingleTorusCollisionCheckScaleYFlag(toruscolldata[i].key_index,
                                                  position, radius, y_scale,
                                                  flags) != 0) {
      return toruscolldata[i].key_index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005605a0
i32 DebrisTorusCollisionCheck3(NUVEC *position, f32 radius, f32 y_scale) {
  return DebrisTorusCollisionCheckScaleYFlag(position, radius, y_scale, 3);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00560620
i32 DebrisSingleCollisionCheckScaleYFlag(i32 key_index, NUVEC *position,
                                         f32 radius, f32 y_scale, u8 flags) {
  debinftype *effect;
  debinftype *collision;
  i32 i;
  if (debkeydata[key_index].effect_index != 0 &&
      debkeydata[key_index].effect_index != -1) {
    effect = debtab[debkeydata[key_index].effect_index];
    if (effect != NULL && (effect->collision_flags & flags) != 0 &&
        effect->process_spheres != 0) {
      collision = effect;
      for (i = 0; i < effect->process_spheres; ++i) {
        DEBRIS_PROCESS_SPHERE *sphere =
            &debkeydata[key_index].process_spheres[i];
        f32 age = globaltime - sphere->time;
        f32 time;
        f32 effect_radius;
        f32 dx;
        f32 dy;
        f32 dz;
        if (!(age >= 0.0f && age <= effect->particle_lifetime)) {
          continue;
        }
        debris_collide_pt.x = sphere->momentum.x * age;
        debris_collide_pt.y = sphere->momentum.y * age;
        debris_collide_pt.z = sphere->momentum.z * age;
        debris_collide_pt.y = age * age * effect->gravity + debris_collide_pt.y;
        debris_collide_pt.x += sphere->position.x;
        debris_collide_pt.y += sphere->position.y;
        debris_collide_pt.z += sphere->position.z;
        time = age / effect->particle_lifetime;
        {
          i32 segment;
          f32 numerator;
          f32 denominator;
          effect_radius = 0.0f;
          for (segment = 0; segment < 7; ++segment) {
            if (time >= collision->collision_keys[segment].time &&
                time <= collision->collision_keys[segment + 1].time) {
              numerator = time - collision->collision_keys[segment].time;
              denominator = collision->collision_keys[segment + 1].time -
                            collision->collision_keys[segment].time;
              effect_radius =
                  collision->collision_keys[segment].value +
                  (numerator / denominator) *
                      (collision->collision_keys[segment + 1].value -
                       collision->collision_keys[segment].value);
              break;
            }
          }
        }
        if (effect_radius <= 0.0f) {
          continue;
        }
        dx = position->x - debris_collide_pt.x;
        dy = position->y - debris_collide_pt.y;
        dz = position->z - debris_collide_pt.z;
        if (y_scale != 1.0f) {
          dy *= (radius + effect_radius) / (radius * y_scale + effect_radius);
        }
        if (dx * dx + dy * dy + dz * dz <
            (radius + effect_radius) * (radius + effect_radius)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct SphereCollEntry {
  i32 key_index;
  u32 flags;
};
extern i32 numspherecolldata;
extern SphereCollEntry *spherecolldata;

// FUNCTION: LEGOBATMAN 0x00560870
i32 DebrisCollisionCheckScaleYFlag(NUVEC *position, f32 radius, f32 y_scale,
                                   u8 flags) {
  i32 i;
  for (i = 0; i < numspherecolldata; ++i) {
    if ((spherecolldata[i].flags & flags) != 0 &&
        DebrisSingleCollisionCheckScaleYFlag(spherecolldata[i].key_index,
                                             position, radius, y_scale,
                                             flags) != 0) {
      return spherecolldata[i].key_index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005608e0
i32 DebrisCollisionCheck3(NUVEC *position, f32 radius, f32 y_scale) {
  return DebrisCollisionCheckScaleYFlag(position, radius, y_scale, 3);
}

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

// FUNCTION: LEGOBATMAN 0x00560a10
void Unk_00560a10(void) {}

// FUNCTION: LEGOBATMAN 0x00560a20
void Unk_00560a20(void) {}

// GLOBAL: LEGOBATMAN 0x0095dedc
extern i32 g_unk_0095dedc;

struct DebrisGlassMtl {
  char pad0[0x40];
  u32 attribs;
  char pad44[0x10];
  f32 r, g, b;
  char pad60[0x10];
  f32 opacity;
  u16 texture_id;
};
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
extern f32 DebrisGlassU1;
extern f32 DebrisGlassV1;
extern DebrisGlassMtl *DebrisGlassCopyMaterial;
extern i32 DebrisGlassInitialized;
i32 NuPower2(i32 value);
DebrisGlassMtl *NuMtlCreateEx(i32 count, u32 plane);
void NuMtlUpdate(DebrisGlassMtl *mtl);

// STUB: LEGOBATMAN 0x00560a30
void DebrisGlassInit(void) {
  DebrisGlassMtl *material;
  f32 size;

  if (DebrisGlassInitialized != 0) {
    return;
  }
  size = (f32)NuPower2(PS2_REZ_W);
  DebrisGlassU1 = (f32)((PS2_REZ_W - 1.0) / size);
  size = (f32)NuPower2(PS2_REZ_H);
  DebrisGlassV1 = (f32)((PS2_REZ_H - 1.0) / size);
  if (DebrisGlassCopyMaterial == 0) {
    material = NuMtlCreateEx(1, 14);
    register u32 a = material->attribs;
    material->r = 1.0f;
    material->g = 1.0f;
    material->b = 1.0f;
    a = (a & 0xfffee5c0) | 0x6e500;
    material->opacity = 0.999f;
    DebrisGlassCopyMaterial = material;
    material->attribs = a;
    material->texture_id = 1;
    NuMtlUpdate(material);
  }
  DebrisGlassInitialized = 1;
}

// FUNCTION: LEGOBATMAN 0x00560b00
void Unk_SetGlobal_00560b00(i32 v) { g_unk_0095dedc = v; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00560b20
void DebrisSetUserData(i32 handle, void *user_data) {
  if (handle != -1) {
    debkeydata[handle].user_data = user_data;
  }
}

extern f32 debris_thinning_level;

// GLOBAL: LEGOBATMAN 0x00a28c68
extern i32 g_unk_00a28c68;
// FUNCTION: LEGOBATMAN 0x00560b50
void Unk_SetGlobal_00560b50(i32 v) { g_unk_00a28c68 = v; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00560b60
void DebrisSetThinningLevel(f32 level) {
  debris_thinning_level = level > 1.0f ? level : 1.0f;
}

// GLOBAL: LEGOBATMAN 0x00a28cd4
extern i32 g_unk_00a28cd4;
// FUNCTION: LEGOBATMAN 0x00560ba0
void Unk_SetGlobal_00560ba0(i32 v) { g_unk_00a28cd4 = v; }

// FUNCTION: LEGOBATMAN 0x00560bb0
void Unk_00560bb0(void) {}

char *NuSpecialGetName(nuhspecial_s *sp);
int NuStrNICmp(const char *a, const char *b, int n);
i32 NuGScnNumSpecials(NUGSCN *);

// FUNCTION: LEGOBATMAN 0x00560bc0
i32 NuGScnFindSpecialByName(char *name, NUGSCN *scene) {
  if (scene != NULL) {
    for (i32 i = 0; i < NuGScnNumSpecials(scene); i++) {
      nuhspecial_s special;
      NuGScnGetSpecial(&special, scene, i);
      if (NuStrNICmp(NuSpecialGetName(&special), name, 0x13) == 0) {
        return i;
      }
    }
  }
  return -1;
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
// FUNCTION: LEGOBATMAN 0x005611c0
void edanimSoundDestroy(i32 parameter_index, i32 sound_index) {
  i32 i;
  for (i = sound_index; i < AnimParams[parameter_index].sound_count - 1; ++i) {
    AnimParams[parameter_index].sound_ids[i] =
        AnimParams[parameter_index].sound_ids[i + 1];
    AnimParams[parameter_index].sound_values[i] =
        AnimParams[parameter_index].sound_values[i + 1];
    memcpy(&AnimParams[parameter_index].sound_positions[i],
           &AnimParams[parameter_index].sound_positions[i + 1], sizeof(NUVEC));
    strcpy(AnimParams[parameter_index].sound_names[i],
           AnimParams[parameter_index].sound_names[i + 1]);
  }
  --AnimParams[parameter_index].sound_count;
}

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

// name is a pairing hint (saga-pc-guess): verify
// from saga legoapi/render/core/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561390
void edanimParticleDestroy(i32 parameter_index, i32 particle_index) {
  for (i32 index = particle_index;
       index < AnimParams[parameter_index].effect_count - 1; ++index) {
    AnimParams[parameter_index].effect_ids[index] =
        AnimParams[parameter_index].effect_ids[index + 1];
    AnimParams[parameter_index].effect_intervals[index] =
        AnimParams[parameter_index].effect_intervals[index + 1];
    AnimParams[parameter_index].effect_flags[index] =
        AnimParams[parameter_index].effect_flags[index + 1];
    memcpy(AnimParams[parameter_index].effect_positions[index],
           AnimParams[parameter_index].effect_positions[index + 1],
           sizeof(NUVEC));
    strcpy(AnimParams[parameter_index].effect_names[index],
           AnimParams[parameter_index].effect_names[index + 1]);
  }
  --AnimParams[parameter_index].effect_count;
}

struct EdSlotAt561450 {
  i32 id;
  char pad4[0x2d4 - 4];
};
extern EdSlotAt561450 g_slots9f7aa0[];
extern i32 g_unk009f78a0[8];
// GLOBAL: LEGOBATMAN 0x00a0f878
extern i32 g_unk00a0f878;
// GLOBAL: LEGOBATMAN 0x00a28cec
extern i32 g_unk00a28cec;

// FUNCTION: LEGOBATMAN 0x00561450
void EdResetPages(void) {
  EdSlotAt561450 *s;
  s = g_slots9f7aa0;
  do {
    s->id = -1;
    s++;
  } while ((int)s < 0xa02fa0);
  g_unk00a0f878 = 0;
  g_unk00a28cec = 0;
  g_unk00a28ab8[0] = 0;
  g_unk009f78a0[0] = -1;
  g_unk009f7a10[0] = 0;
  g_unk00a28ab8[1] = 0;
  g_unk009f78a0[1] = -1;
  g_unk009f7a10[1] = 0;
  g_unk00a28ab8[2] = 0;
  g_unk009f78a0[2] = -1;
  g_unk009f7a10[2] = 0;
  g_unk00a28ab8[3] = 0;
  g_unk009f78a0[3] = -1;
  g_unk009f7a10[3] = 0;
  g_unk00a28ab8[4] = 0;
  g_unk009f78a0[4] = -1;
  g_unk009f7a10[4] = 0;
  g_unk00a28ab8[5] = 0;
  g_unk009f78a0[5] = -1;
  g_unk009f7a10[5] = 0;
  g_unk00a28ab8[6] = 0;
  g_unk009f78a0[6] = -1;
  g_unk009f7a10[6] = 0;
  g_unk00a28ab8[7] = 0;
  g_unk009f78a0[7] = -1;
  g_unk009f7a10[7] = 0;
}

// FUNCTION: LEGOBATMAN 0x00561500
extern "C" void edanimStartPage(i32 page) {
  if (g_unk00a28ab8[page] != 0 && g_unk00a0f8cc[page] != 0 &&
      g_unk009f7a10[page] == 0) {
    g_unk009f7a10[page] = 1;
  }
}
