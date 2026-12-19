// gameapi/sfx_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numusic/numusic_types.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

typedef struct WORLDINFO_s {
  unsigned char pad0[0x80];
  char config_file[0x84]; // 0x80
  variptr_u buf104;       // 0x104
  variptr_u bufEnd108;    // 0x108
  unsigned char pad10c[0x140 - 0x10c];
  struct nugscn_s *scn140; // 0x140
  unsigned char pad144[0x52fc - 0x144];
  struct PUZZLE_s *puzzle; // 0x52fc
} WORLDINFO;

i32 NuFileExists(char *name);
void SpecialSfxLoad(char *path, WORLDINFO *world);

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

#include "../nu2api/numath/numtx.h"

void AddVariableShotDebrisEffectTimed5(i32, NUVEC *, NUVEC *, NUVEC *, i32, f32,
                                       NUMTX *, NUMTX *, u16, i8);

extern f32 debris_time_increment;

#include "../nu2api/numath/numtx_inline_unk.h"

struct SfxMtxEntry {
  char pad0[0x40];
  f32 mtx[16];
  char pad80[0xc0 - 0x80];
  f32 mtx2[16];
  char pad100[0x182 - 0x100];
  u16 f182;
  char pad184[0x2f9 - 0x184];
  u8 f2f9;
  char pad2fa[0x300 - 0x2fa];
  f32 f300;
  char pad304[0x330 - 0x304];
};
extern SfxMtxEntry *g_unk00a28cc0;
void DebFreeInstantly(i32 *handle);

void DebrisSetup2(VARIPTR *, VARIPTR, VARIPTR *, VARIPTR, char *, i32, i32, i32,
                  i32);

struct SpVec3 {
  f32 x, y, z;
};
struct SpPart {
  SpVec3 position;
  f32 start;
  SpVec3 momentum;
  f32 inv;
};
struct SpChunk {
  char hdr[0x20];
  SpPart p[32];
};
struct SpKey;
struct SpEff;
struct SpKey {
  char pad0[0x80];
  NUMTX emitter;
  char padc0[0x100 - 0xc0];
  SpChunk *chunks[32];
  char pad180[6];
  i16 count;
  char pad188[2];
  i16 cursor;
  char pad18c[0x19c - 0x18c];
  SpVec3 epos;
  SpVec3 mom;
  char pad1b4[0x1c4 - 0x1b4];
  void (*adjuster)(SpKey *, SpEff *, SpPart *);
  char pad1c8[0x324 - 0x1c8];
  f32 epoch;
};
struct SpEff {
  char pad0[0x2e];
  u8 particle_type;
  char pad2f[0x48 - 0x2f];
  f32 mbase, mrx, rsx, rsy;
  f32 ex, ey, ez;
  char pad64[0xa4 - 0x64];
  f32 lifetime;
  char pada8[0x2a8 - 0xa8];
  i32 native_data;
  char pad2ac[0x410 - 0x2ac];
  i8 trail_count;
  char pad411[3];
  f32 trail_time;
};
extern "C" f32 NuFsqrt(f32);
float NuRandFloatSeeded(unsigned int *seed);
void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m);
void FUN_006eea60(SpEff *);
extern i32 g_unk_0095dedc;

// Full debris layouts (TCS layout; offsets proven by the matches in this file).

struct debris_particle_s { // size 0x20
  NUVEC position;          // 0x00
  f32 start_time;          // 0x0c
  NUVEC momentum;          // 0x10
  f32 inverse_lifetime;    // 0x1c
};
typedef struct debris_particle_s DEBRISPARTICLE;
typedef struct debris_key_s DEBRISKEY;

typedef struct debris_info_s { // size 0x428
  char name[16];               // 0x000
  u8 category;                 // 0x010
  i8 page;                     // 0x011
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

typedef struct debris_chunk_control_s {           // size 0x2c
  struct debris_particle_chunk_s *particle_chunk; // 0x00
  f32 expiry_time;                                // 0x04
  i32 active;                                     // 0x08
  struct debris_key_s *owner;                     // 0x0c
  struct debris_chunk_control_s *next;            // 0x10
  i32 particle_index;                             // 0x14
  f32 collision_time;                             // 0x18
  i16 effect_index;                               // 0x1c
  i16 frame;                                      // 0x1e
  i16 rotation_y;                                 // 0x20
  i16 unknown_022;                                // 0x22
  f32 collision_plane;                            // 0x24
  f32 restitution;                                // 0x28
} DEBRIS_CHUNK_CONTROL;

typedef void (*DEBRISMOMENTUMADJUSTER)(struct debris_key_s *,
                                       struct debris_info_s *,
                                       struct debris_particle_s *);

typedef struct debris_particle_s *(*DEBRISGENERATOR)(struct debris_key_s *,
                                                     struct debris_info_s *,
                                                     f32);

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

struct debris_particle_chunk_s {
  char pad0[0x20];
  DEBRISPARTICLE particles[32];
};

// FUNCTION: LEGOBATMAN 0x005798d0
// from saga-pc gameapi/gameliball.cpp
SpPart *GenDebIndexSpheroid(SpKey *key, SpEff *effect, float time) {
  i32 trail;
  SpPart *particle;
  NUVEC vector;
  i32 angle_y;
  f64 random;
  f32 sine;
  i32 angle_z;
  NUMTX scale;
  SpPart *trail_particle;
  if (key->cursor >= key->count) {
    key->cursor = 0;
  }
  if (effect->particle_type == 7) {
    particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
  } else {
    particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
  }
  ++key->cursor;
  particle->start = time;
  key->epoch = time;
  particle->inv = 64.0f / effect->lifetime;

  vector.x = NuFsqrt(NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc));
  vector.y = vector.z = 0.0f;
  angle_y =
      (i32)(NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 65536.0f);
  random = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc);
  sine = random + random - 1.0f;
  angle_z = (i16)NuASin(sine);
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);

  NuMtxCopyInline((f32 *)&scale, (f32 *)&vumtx_identity);
  scale.m00 = effect->ex;
  scale.m11 = effect->ey;
  scale.m22 = effect->ez;
  FUN_006928c0(&vector, &vector, &scale);
  FUN_006928c0(&vector, &vector, &key->emitter);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  random = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc);
  vector.x = (random + random) * effect->mrx - effect->mrx;
  random = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc);
  vector.y = (random + random) * effect->rsx - effect->rsx + effect->mbase;
  random = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc);
  vector.z = (random + random) * effect->rsy - effect->rsy;
  FUN_006928c0(&vector, &vector, &key->emitter);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->adjuster != 0) {
    key->adjuster(key, effect, particle);
  }
  particle->position.x = key->epos.x + particle->position.x;
  particle->position.y = key->epos.y + particle->position.y;
  particle->position.z = key->epos.z + particle->position.z;
  particle->momentum.x = key->mom.x + particle->momentum.x;
  particle->momentum.y = key->mom.y + particle->momentum.y;
  particle->momentum.z = key->mom.z + particle->momentum.z;

  for (trail = 0; trail < effect->trail_count; ++trail) {
    if (key->cursor >= key->count) {
      key->cursor = 0;
    }
    if (effect->particle_type == 7) {
      trail_particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
    } else {
      trail_particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
    }
    ++key->cursor;
    *trail_particle = *particle;
    trail_particle->start += (f32)(trail + 1) * effect->trail_time;
  }

  if (effect->native_data == 0) {
    FUN_006eea60(effect);
  }
  return particle;
}

void FUN_0055bb40();
// GLOBAL: LEGOBATMAN 0x00a28c74
extern i32 g_unk00a28c74;
// GLOBAL: LEGOBATMAN 0x00a0f7e0
extern i32 freechunkcontrolsptr;
// GLOBAL: LEGOBATMAN 0x009eae88
extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;
// GLOBAL: LEGOBATMAN 0x009f7890
extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];
// GLOBAL: LEGOBATMAN 0x0095dec4
extern i32 debrischunks;
// GLOBAL: LEGOBATMAN 0x0095dec8
extern i32 debrischunksglass;
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control,
                            DEBRIS_CHUNK_CONTROL **stack);

i32 SolveQuadratic(f32 a, f32 b, f32 c, f32 *first, f32 *second);

// STUB: LEGOBATMAN 0x00579bf0
DEBRISPARTICLE *GenDebIndexBounceY(DEBRISKEY *key, DEBRIS_INFO *effect,
                                   float time) {
  f32 second;
  f32 first;
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  debris_particle_chunk_s *chunk =
      key->particle_chunks[key->particle_cursor / 32];
  DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NUVEC vector;
  vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.x -
             effect->emitter_random_extent.x;
  vector.y = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.y -
             effect->emitter_random_extent.y;
  vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.z -
             effect->emitter_random_extent.z;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->momentum_random_x -
             effect->momentum_random_x;
  vector.y = (NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                  effect->rotor_speed_x -
              effect->rotor_speed_x) +
             effect->momentum_base;
  vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->rotor_speed_y -
             effect->rotor_speed_y;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;

  if (SolveQuadratic(effect->gravity, particle->momentum.y,
                     particle->position.y - key->collision_plane, &first,
                     &second)) {
    if ((first > second ? first : second) > 0.0f &&
        (first > second ? first : second) < effect->particle_lifetime) {
      FUN_0055bb40();
      if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
        freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            (first > second ? first : second) + time;
        freechunkcontrols[freechunkcontrolsptr]->active = 5;
        freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
        freechunkcontrols[freechunkcontrolsptr]->effect_index =
            key->effect_index;
        freechunkcontrols[freechunkcontrolsptr]->rotation_y = 0;
        freechunkcontrols[freechunkcontrolsptr]->frame = 0;
        freechunkcontrols[freechunkcontrolsptr]->collision_plane =
            key->collision_plane;
        freechunkcontrols[freechunkcontrolsptr]->restitution =
            key->reflection_scale;
        freechunkcontrols[freechunkcontrolsptr]->particle_index =
            key->particle_cursor % 32;
        freechunkcontrols[freechunkcontrolsptr]->collision_time =
            (first > second ? first : second);
        AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                               &debris_chunk_control_stack[0]);
        ++freechunkcontrolsptr;
      }
      g_unk00a28c74 = 0;
    }
  }
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  ++key->particle_cursor;
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  if (effect->native_data == NULL) {
    FUN_006eea60((SpEff *)effect);
  }
  return particle;
}

// STUB: LEGOBATMAN 0x0057a000
DEBRISPARTICLE *GenDebIndexBounceXZ(DEBRISKEY *key, DEBRIS_INFO *effect,
                                    float time) {
  NUVEC normal = {1.0f, 0.0f, 0.0f};
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  debris_particle_chunk_s *chunk =
      key->particle_chunks[key->particle_cursor / 32];
  DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NUVEC vector;
  vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.x -
             effect->emitter_random_extent.x;
  vector.y = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.y -
             effect->emitter_random_extent.y;
  vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->emitter_random_extent.z -
             effect->emitter_random_extent.z;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->momentum_random_x -
             effect->momentum_random_x;
  vector.y = (NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                  effect->rotor_speed_x -
              effect->rotor_speed_x) +
             effect->momentum_base;
  vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_0095dedc) * 2.0f *
                 effect->rotor_speed_y -
             effect->rotor_speed_y;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;

  NuVecRotateY(&normal, &normal, key->reflection_y);
  NUVEC plane_position;
  NuVecScale(&plane_position, &normal, key->collision_plane);
  NUVEC end_position;
  NUVEC *mom = &particle->momentum;
  NUVEC *pos = &particle->position;
  end_position.x = pos->x + mom->x * effect->particle_lifetime;
  end_position.y = 0.0f;
  end_position.z = pos->z + mom->z * effect->particle_lifetime;
  NUVEC start_delta;
  NUVEC end_delta;
  NuVecSub(&start_delta, &plane_position, &particle->position);
  NuVecSub(&end_delta, &plane_position, &end_position);
  f32 start_distance = start_delta.x * normal.x + start_delta.z * normal.z;
  f32 end_distance = normal.x * end_delta.x + normal.z * end_delta.z;
  if ((start_distance < 0.0f && end_distance > 0.0f) ||
      (start_distance > 0.0f && end_distance < 0.0f)) {
    f32 collision_time = (0.0f - start_distance) /
                         (end_distance - start_distance) *
                         effect->particle_lifetime;
    FUN_0055bb40();
    if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          collision_time + time;
      freechunkcontrols[freechunkcontrolsptr]->active = 6;
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      freechunkcontrols[freechunkcontrolsptr]->effect_index = key->effect_index;
      freechunkcontrols[freechunkcontrolsptr]->rotation_y = key->reflection_y;
      freechunkcontrols[freechunkcontrolsptr]->frame = 0;
      freechunkcontrols[freechunkcontrolsptr]->collision_plane =
          key->collision_plane;
      freechunkcontrols[freechunkcontrolsptr]->restitution =
          key->reflection_scale;
      freechunkcontrols[freechunkcontrolsptr]->particle_index =
          key->particle_cursor % 32;
      freechunkcontrols[freechunkcontrolsptr]->collision_time = collision_time;
      AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                             &debris_chunk_control_stack[0]);
      ++freechunkcontrolsptr;
    }
    g_unk00a28c74 = 0;
  }
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  ++key->particle_cursor;
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  if (effect->native_data == NULL) {
    FUN_006eea60((SpEff *)effect);
  }
  return particle;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057af30
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name,
                 i32 chunk_count, i32 key_count, i32 effect_count) {
  DebrisSetup2(buffer, buffer_end, buffer, buffer_end, texture_name,
               chunk_count, 0x20, key_count, effect_count);
}

extern DEBRIS_INFO **debtab;
struct DebRenderChunk {                           // size 0x64
  struct debris_particle_chunk_s *particle_chunk; // 0x00
  DEBRIS_INFO *effect;                            // 0x04
  DEBRISKEY *key;                                 // 0x08
  NUMTX effect_orientation;                       // 0x0c
  NUVEC position;                                 // 0x4c
  char pad58[0x60 - 0x58];
  u16 render_priority; // 0x60
  u8 pad62[2];
};

// GLOBAL: LEGOBATMAN 0x00a28b14
extern DebRenderChunk *ParticleChunkToRender;
// GLOBAL: LEGOBATMAN 0x009f79a4
extern DebRenderChunk *ParticleChunkRenderStack[];
// GLOBAL: LEGOBATMAN 0x00a0f9c4
extern i32 freedebchkptrg;
// GLOBAL: LEGOBATMAN 0x00a0f9d4
extern i32 freedebchkptr;
// GLOBAL: LEGOBATMAN 0x009e89b0
extern debris_particle_chunk_s **freedebchunksglass;
// GLOBAL: LEGOBATMAN 0x009e89b4
extern debris_particle_chunk_s **freedebchunks;
// GLOBAL: LEGOBATMAN 0x00a28c78
extern f32 globaltime;
// GLOBAL: LEGOBATMAN 0x00a28c7c
extern f32 panelglobaltime;
void FUN_0055d150(DebRenderChunk *chunk, DebRenderChunk **stack);
void LinkDmaParticalSets(debris_particle_chunk_s **chunks, i32 count);

// STUB: LEGOBATMAN 0x0057af60
void DebReAlloc2(DEBRISKEY *key) {
  DEBRIS_INFO *effect = debtab[key->effect_index];
  i32 extra = key->previous_allocated_chunk_count - key->allocated_chunk_count;
  i32 i;
  i32 j;
  i32 panel_time;
  if (extra == 0) {
    return;
  }
  if (extra > 0) {
    if (effect->particle_type == 7) {
      if (freedebchkptrg + extra >= debrischunksglass) {
        return;
      }
      for (i = 0; i < extra; ++i) {
        key->particle_chunks[key->allocated_chunk_count + i] =
            freedebchunksglass[freedebchkptrg + i];
        for (j = 0; j < 12; ++j) {
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
      }
      if (key->allocated_chunk_count == 0) {
        for (i = 0; i < debrischunks + debrischunksglass; ++i) {
          if (ParticleChunkToRender[i].particle_chunk == NULL) {
            ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[i].effect = effect;
            ParticleChunkToRender[i].key = key;
            ParticleChunkToRender[i].render_priority = key->render_priority;
            if (key->visible != 0) {
              FUN_0055d150(&ParticleChunkToRender[i],
                           &ParticleChunkRenderStack[effect->time_group]);
            }
            break;
          }
        }
      }
      key->allocated_chunk_count += extra;
      if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
      } else {
        key->particle_count += 12;
      }
      freedebchkptrg += extra;
      LinkDmaParticalSets(key->particle_chunks, key->allocated_chunk_count);
    } else {
      if (freedebchkptr + extra >= debrischunks) {
        return;
      }
      for (i = 0; i < extra; ++i) {
        key->particle_chunks[key->allocated_chunk_count + i] =
            freedebchunks[freedebchkptr + i];
        for (j = 0; j < 32; ++j) {
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
      }
      if (key->allocated_chunk_count == 0) {
        for (i = 0; i < debrischunksglass + debrischunks; ++i) {
          if (ParticleChunkToRender[i].particle_chunk == NULL) {
            ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[i].effect = effect;
            ParticleChunkToRender[i].key = key;
            ParticleChunkToRender[i].render_priority = key->render_priority;
            if (key->visible != 0) {
              FUN_0055d150(&ParticleChunkToRender[i],
                           &ParticleChunkRenderStack[effect->time_group]);
            }
            break;
          }
        }
      }
      key->allocated_chunk_count += extra;
      if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
      } else {
        key->particle_count += 32;
      }
      freedebchkptr += extra;
      LinkDmaParticalSets(key->particle_chunks, key->allocated_chunk_count);
    }
    return;
  }
  if (freechunkcontrolsptr - extra > (debrischunks + debrischunksglass) * 2) {
    return;
  }
  FUN_0055bb40();
  for (i = extra; i < 0; ++i) {
    freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
        key->particle_chunks[key->allocated_chunk_count + i];
    if (effect->particle_type == 7) {
      freechunkcontrols[freechunkcontrolsptr]->active = 7;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->active = 0;
    }
    if (effect->time_group == 4) {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          debtab[key->effect_index]->trail_count *
              debtab[key->effect_index]->trail_time +
          (debtab[key->effect_index]->particle_lifetime + panelglobaltime);
      panel_time = 1;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          debtab[key->effect_index]->trail_count *
              debtab[key->effect_index]->trail_time +
          (debtab[key->effect_index]->particle_lifetime + globaltime);
      panel_time = 0;
    }
    AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                           &debris_chunk_control_stack[panel_time]);
    ++freechunkcontrolsptr;
  }
  g_unk00a28c74 = 0;
  if (extra == -key->allocated_chunk_count) {
    for (i = 0; i < debrischunksglass + debrischunks; ++i) {
      if (ParticleChunkToRender[i].particle_chunk == key->particle_chunks[0]) {
        ParticleChunkToRender[i].effect = debtab[key->effect_index];
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
        ParticleChunkToRender[i].position.x = key->position.x;
        ParticleChunkToRender[i].position.y = key->position.y;
        ParticleChunkToRender[i].position.z = key->position.z;
        ParticleChunkToRender[i].render_priority = key->render_priority;
        break;
      }
    }
  } else {
    LinkDmaParticalSets(
        &key->particle_chunks[key->allocated_chunk_count + extra], -extra);
    for (i = 0; i < debrischunksglass + debrischunks; ++i) {
      if (ParticleChunkToRender[i].particle_chunk == NULL) {
        ParticleChunkToRender[i].particle_chunk =
            key->particle_chunks[key->allocated_chunk_count + extra];
        ParticleChunkToRender[i].effect = debtab[key->effect_index];
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
        ParticleChunkToRender[i].position.x = key->position.x;
        ParticleChunkToRender[i].position.y = key->position.y;
        ParticleChunkToRender[i].position.z = key->position.z;
        ParticleChunkToRender[i].render_priority = key->render_priority;
        if (key->visible != 0) {
          FUN_0055d150(
              &ParticleChunkToRender[i],
              &ParticleChunkRenderStack[debtab[key->effect_index]->time_group]);
        }
        break;
      }
    }
  }
  for (i = extra; i < 0; ++i) {
    key->particle_chunks[key->allocated_chunk_count + i] = NULL;
  }
  key->allocated_chunk_count = key->previous_allocated_chunk_count;
  key->particle_count = key->previous_particle_count;
  if (key->previous_particle_count != 0) {
    LinkDmaParticalSets(key->particle_chunks,
                        key->previous_allocated_chunk_count);
  }
}

// FUNCTION: LEGOBATMAN 0x0057b880
void DebReAlloc(DEBRISKEY *key, i32 particle_count) {
  DEBRIS_INFO *effect = debtab[key->effect_index];
  key->previous_particle_count = (i16)particle_count;
  if (effect->particle_type == 7) {
    key->previous_allocated_chunk_count = (i16)((particle_count + 11) / 12);
  } else {
    key->previous_allocated_chunk_count = (i16)((particle_count + 31) / 32);
  }
  if (key->previous_allocated_chunk_count > 32) {
    key->previous_allocated_chunk_count = 32;
    key->previous_particle_count = effect->particle_type == 7 ? 0x180 : 0x400;
  }
  if (key->previous_allocated_chunk_count == key->allocated_chunk_count) {
    key->particle_count = key->previous_particle_count;
  } else if (key->previous_allocated_chunk_count != 0 &&
             key->allocated_chunk_count == 0) {
    DebReAlloc2(key);
  }
}

extern DEBRISKEY *debkeydata;
void FUN_0055bb80(i32 index);
void FUN_0055d780(i32 *handle);
void RemoveDebrisEffectFromStack(DEBRISKEY *key);

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
void RemoveAnyChunkControls(debris_particle_chunk_s *chunk);
// GLOBAL: LEGOBATMAN 0x00a28cc4
extern DEBRISKEY *debris_keystack;

static __forceinline void DebGetLockInline() {
  while (*(volatile i32 *)&g_unk00a28c74 != 0)
    Sleep(1);
  g_unk00a28c74 = 1;
}

// STUB: LEGOBATMAN 0x0057b940
void DebFree(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 linked;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  if (*handle == -1) {
    return;
  }
  FUN_0055bb80(*handle);
  for (i = freedebkeyptr; i < maxdebkeys; ++i) {
    if (freedebkeys[i] == *handle) {
      debkeydata[*handle].allocation_locked = 0;
      *handle = -1;
      return;
    }
  }
  if (debkeydata[*handle].effect_index == 0) {
    debkeydata[*handle].allocation_locked = 0;
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  if (debkeydata[*handle].allocated_chunk_count != 0) {
    DebGetLockInline();
    i = 0;
    for (; i < debkeydata[*handle].allocated_chunk_count; ++i) {
      RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
          debkeydata[*handle].particle_chunks[i];
      if (effect->particle_type == 7) {
        freechunkcontrols[freechunkcontrolsptr]->active = 7;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->active = 0;
      }
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      if (effect->time_group == 4) {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            debtab[debkeydata[*handle].effect_index]->trail_count *
                debtab[debkeydata[*handle].effect_index]->trail_time +
            (debtab[debkeydata[*handle].effect_index]->particle_lifetime +
             panelglobaltime);
        panel_time = 1;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            debtab[debkeydata[*handle].effect_index]->trail_count *
                debtab[debkeydata[*handle].effect_index]->trail_time +
            (debtab[debkeydata[*handle].effect_index]->particle_lifetime +
             globaltime);
        panel_time = 0;
      }
      control = freechunkcontrols[freechunkcontrolsptr];
      {
        DEBRIS_CHUNK_CONTROL **stack = &debris_chunk_control_stack[panel_time];
        while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
          stack = &(*stack)->next;
        }
        control->next = *stack;
        *stack = control;
      }
      ++freechunkcontrolsptr;
    }
    g_unk00a28c74 = 0;
    for (i = 0; i < debrischunks + debrischunksglass; ++i) {
      if (ParticleChunkToRender[i].particle_chunk ==
          debkeydata[*handle].particle_chunks[0]) {
        ParticleChunkToRender[i].effect = effect;
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation =
            debkeydata[*handle].effect_orientation;
        ParticleChunkToRender[i].position.x = debkeydata[*handle].position.x;
        ParticleChunkToRender[i].position.y = debkeydata[*handle].position.y;
        ParticleChunkToRender[i].position.z = debkeydata[*handle].position.z;
        break;
      }
    }
  }
  linked = 0;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] == *handle) {
      linked = 1;
      effect->particle_keys[i] = -1;
    }
  }
  if (linked == 0) {
    DEBRISKEY *key = &debkeydata[*handle];
    if (key->next == NULL) {
      debris_keystack = key->previous;
      if (debris_keystack != NULL) {
        debris_keystack->next = NULL;
      }
    } else {
      key->next->previous = key->previous;
      if (key->previous != NULL) {
        key->previous->next = key->next;
      }
    }
    key->next = NULL;
    key->previous = NULL;
  }
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    debkeydata[*handle].particle_chunks[i] = NULL;
  }
  debkeydata[*handle].allocated_chunk_count = 0;
  debkeydata[*handle].effect_index = 0;
  debkeydata[*handle].allocation_index = -1;
  freedebkeys[--freedebkeyptr] = (i16)*handle;
  debkeydata[*handle].allocation_locked = 0;
  *handle = -1;
}

// FUNCTION: LEGOBATMAN 0x0057be20
void DebFreeInstantly(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 linked;
  if (*handle == -1) {
    return;
  }
  FUN_0055bb80(*handle);
  for (i = freedebkeyptr; i < maxdebkeys; ++i) {
    if (freedebkeys[i] == *handle) {
      debkeydata[*handle].allocation_locked = 0;
      *handle = -1;
      return;
    }
  }
  if (debkeydata[*handle].effect_index == 0) {
    debkeydata[*handle].allocation_locked = 0;
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  FUN_0055d780(handle);
  linked = 0;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] == *handle) {
      linked = 1;
      effect->particle_keys[i] = -1;
    }
  }
  if (linked == 0) {
    RemoveDebrisEffectFromStack(&debkeydata[*handle]);
  }
  debkeydata[*handle].effect_index = 0;
  debkeydata[*handle].allocation_index = -1;
  freedebkeys[--freedebkeyptr] = (i16)*handle;
  debkeydata[*handle].allocation_locked = 0;
  *handle = -1;
}

// FUNCTION: LEGOBATMAN 0x0057bf90
void DebFreeAllCreatedEffects(void) {
  i32 i;
  for (i = 0; i < g_unk00a28cb0; ++i) {
    SfxMtxEntry *key = &g_unk00a28cc0[i];
    if (key->f182 != 0 && key->f2f9 != 0) {
      i32 handle = i;
      DebFreeInstantly(&handle);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0057c050
void SfxResetEntryMtx(i32 index, i16 rot_z, i16 rot_y) {
  if (index != -1) {
    NuMtxCopyInline(g_unk00a28cc0[index].mtx, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(g_unk00a28cc0[index].mtx, rot_z);
    NuMtxRotateYInline(g_unk00a28cc0[index].mtx, rot_y);
    g_unk00a28cc0[index].f300 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0057c0b0
void SfxResetEntryMtx3(i32 index, i16 rot_z, i16 rot_y, i16 rot_x) {
  if (index != -1) {
    NuMtxCopyInline((f32 *)((u8 *)&g_unk00a28cc0[index] + 0x80),
                    (f32 *)&vumtx_identity);
    NuMtxRotateZInline((f32 *)((u8 *)&g_unk00a28cc0[index] + 0x80), rot_z);
    NuMtxRotateYInline((f32 *)((u8 *)&g_unk00a28cc0[index] + 0x80), rot_y);
    NuMtxRotateXInline((f32 *)((u8 *)&g_unk00a28cc0[index] + 0x80), rot_x);
    g_unk00a28cc0[index].f300 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0057c130
void SfxSetEntryMtx(i32 index, u8 val, i16 rot_x, i16 rot_y) {
  if (index != -1) {
    *((u8 *)&g_unk00a28cc0[index] + 0x2fa) = val;
    NuMtxCopyInline(g_unk00a28cc0[index].mtx2, (f32 *)&vumtx_identity);
    NuMtxRotateXInline(g_unk00a28cc0[index].mtx2, rot_x);
    NuMtxRotateYInline(g_unk00a28cc0[index].mtx2, rot_y);
  }
}

extern i32 debinf_count_a28cb4;
extern DEBRIS_INFO *g_debrisInfo_a28cbc;

typedef struct DebScale {
  i32 base_effect_index;   // 0x0
  i32 scaled_effect_index; // 0x4
  f32 scale;               // 0x8
} DebScale;

// GLOBAL: LEGOBATMAN 0x00a28cc8
extern DebScale *debscale;
// GLOBAL: LEGOBATMAN 0x0095ded4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOBATMAN 0x00a29558
extern i32 edpp_types_used;
extern "C" void Unk_00557d00(const char *fmt, ...);
void DebrisReScale(i32 effect_index, f32 scale);

// STUB: LEGOBATMAN 0x0057c1a0
i32 CreateScaledEffect(i32 effect_index, f32 requested_scale) {
  i32 i;
  i32 result;
  i32 closest_index;
  f32 ratio;
  f32 distance;
  f32 closest_distance;
  char shortened[16];
  i32 scans;
  result = 0;
  i = 0;
  closest_index = 0;
  if (effect_index < 1) {
    return -1;
  }
  if (effect_index > debinf_count_a28cb4 || debtab[effect_index] == NULL) {
    return -1;
  }
  if (debtab[effect_index]->scale != 1.0f) {
    effect_index = debtab[effect_index]->base_effect_index;
    if (debtab[effect_index] == NULL) {
      return -1;
    }
  }
  if (requested_scale > 0.9 && requested_scale < 1.1f) {
    result = effect_index;
  }
  if (requested_scale < 0.01f) {
    requested_scale = 0.01f;
  }
  if (result == 0) {
    for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
      if (debscale[i].base_effect_index == effect_index &&
          debscale[i].scale == requested_scale) {
        result = debscale[i].scaled_effect_index;
      }
      if (result != 0) {
        if (debtab[result] != NULL && debtab[result]->base_effect_index ==
                                          debscale[i].base_effect_index) {
          break;
        }
        debscale[i].scale = 0.0f;
        result = 0;
      }
      ++scans;
    }
    if (result == 0) {
      ratio = requested_scale / debtab[effect_index]->scale;
      closest_distance = ratio <= 1.0f ? 1.0f - ratio : ratio - 1.0;
      closest_index = effect_index;
      for (i = 1; i < debinf_count_a28cb4; ++i) {
        if (debtab[i] != NULL && debtab[i]->base_effect_index == effect_index) {
          ratio = NuFdiv(requested_scale, debtab[i]->scale);
          distance = ratio <= 1.0f ? 1.0f - ratio : ratio - 1.0;
          if (distance < closest_distance) {
            closest_distance = distance;
            closest_index = i;
          }
        }
      }
      result = closest_index;
      if (result == 0 || !(closest_distance < (f64)0.1f)) {
        for (result = 1; result < debinf_count_a28cb4; ++result) {
          if (debtab[result] == NULL) {
            break;
          }
        }
        if (result < debinf_count_a28cb4) {
          debtab[result] = &g_debrisInfo_a28cbc[result];
          *debtab[result] = *debtab[effect_index];
          debtab[result]->native_data = NULL;
          for (i = 0; i < 8; ++i) {
            debtab[result]->particle_keys[i] = -1;
          }
          DebrisReScale(result, requested_scale);
          debtab[result]->last_render_time =
              debtab[result]->time_group == 4 ? panelglobaltime : globaltime;
          debtab[result]->scale = requested_scale;
          debtab[result]->base_effect_index = effect_index;
          if (strlen(debtab[effect_index]->name) <= 12) {
            sprintf(debtab[result]->name, "%s%03d", debtab[effect_index]->name,
                    result);
          } else {
            sprintf(shortened, "%s", debtab[effect_index]->name);
            shortened[12] = 0;
            sprintf(debtab[result]->name, "%s%03d", shortened, result);
          }
          ++edpp_types_used;
          for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
            if (debscale[i].scale == 0.0f) {
              debscale[i].base_effect_index = effect_index;
              debscale[i].scale = requested_scale;
              debscale[i].scaled_effect_index = result;
              break;
            }
          }
        } else {
          Unk_00557d00((const char *)debtab[effect_index], (f64)requested_scale,
                       scans);
          result = 0;
        }
        if (result == 0) {
          result = closest_index;
        }
      }
    }
  }
  return result;
}

void DebrisReColour(i32 index, i32 r, i32 g, i32 b);

// STUB: LEGOBATMAN 0x0057c640
i32 FUN_0057c640(i32 effect_index, i32 r, i32 g, i32 b) {
  i32 result;
  i32 i;
  char shortened[16];
  DEBRIS_INFO *copy;

  if (effect_index < 1) {
    return -1;
  }
  if (effect_index > debinf_count_a28cb4) {
    return -1;
  }
  if (debtab[effect_index] == NULL) {
    return -1;
  }
  if (debtab[effect_index]->base_effect_index != 0) {
    effect_index = debtab[effect_index]->base_effect_index;
    if (debtab[effect_index] == NULL) {
      return -1;
    }
  }
  result = 0;
  for (i = 1; i < debinf_count_a28cb4; ++i) {
    if (debtab[i] == NULL) {
      result = i;
      debtab[i] = &g_debrisInfo_a28cbc[i];
      *debtab[i] = *debtab[effect_index];
      debtab[i]->native_data = NULL;
      debtab[i]->particle_keys[0] = -1;
      debtab[i]->particle_keys[1] = -1;
      debtab[i]->particle_keys[2] = -1;
      debtab[i]->particle_keys[3] = -1;
      debtab[i]->particle_keys[4] = -1;
      debtab[i]->particle_keys[5] = -1;
      debtab[i]->particle_keys[6] = -1;
      debtab[i]->particle_keys[7] = -1;
      DebrisReColour(i, r, g, b);
      copy = debtab[i];
      copy->last_render_time =
          copy->time_group == 4 ? panelglobaltime : globaltime;
      debtab[i]->base_effect_index = effect_index;
      if (strlen(debtab[effect_index]->name) <= 12) {
        sprintf(debtab[i]->name, "%s%03d", debtab[effect_index]->name, i);
      } else {
        sprintf(shortened, "%s", debtab[effect_index]->name);
        shortened[12] = 0;
        sprintf(debtab[i]->name, "%s%03d", shortened, i);
      }
      ++edpp_types_used;
      break;
    }
  }
  if (result == 0) {
    Unk_00557d00(debtab[effect_index]->name);
    return effect_index;
  }
  return result;
}

// GLOBAL: LEGOBATMAN 0x00a28c6c
extern i32 debris_suspended;
// GLOBAL: LEGOBATMAN 0x0095deb8
extern i32 update_debris_enabled;
// GLOBAL: LEGOBATMAN 0x00a28cd4
extern i32 forced_debris_thinning;
// GLOBAL: LEGOBATMAN 0x0095dee4
extern f32 debris_thinning_level;
// GLOBAL: LEGOBATMAN 0x009e89a4
extern i32 freedebkeyptr;
// GLOBAL: LEGOBATMAN 0x00a28cb0
extern i32 maxdebkeys;
// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX g_mtx_identity_9696f0;
void FUN_0055bbe0(i32 index);
f32 CameraEmitterDistance(NUVEC *position);
f32 NuFmin(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 flag);
void NuVecAddScale(NUVEC *out, NUVEC *a, NUVEC *b, f32 k);
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control,
                                 DEBRIS_CHUNK_CONTROL **stack);
i32 DebAlloc(void);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
extern DEBRISGENERATOR g_gensorttab_95deec[];
extern DEBRISMOMENTUMADJUSTER g_gencodetab_95df20[];

#define DEB5_RETURN()                                                          \
  {                                                                            \
    g_debrisInfo_a28cbc[effect_index].disabled = 0;                            \
    return;                                                                    \
  }

// STUB: LEGOBATMAN 0x0057c890
void AddVariableShotDebrisEffectTimed5(i32 effect_index, NUVEC *position,
                                       NUVEC *momentum, NUVEC *position_delta,
                                       i32 count, f32 duration,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 render_priority, i8 timed_flags) {
  DEBRIS_INFO *effect;
  f32 distance = 1.0f;
  f32 thinning;
  f32 fcount;
  f32 rate;
  f32 emission_interval;
  f32 now;
  f32 end_time;
  f32 emission_epoch;
  f32 emission_time;
  f32 next_emission_time;
  i32 panel_time;
  i32 emission_count;
  i32 particle_count;
  i32 particle_key_slot;
  i32 i;
  i32 j;
  DEBRISKEY *key;
  i32 required_particles;
  i32 required_chunks;
  i32 new_chunk_count;
  DEBRISPARTICLE *generated;
  i32 chunk_index;
  debris_particle_chunk_s *last_chunk;
  DEBRIS_CHUNK_CONTROL *control;

  if (debris_suspended != 0 || update_debris_enabled == 0 ||
      effect_index == -1 || effect_index == 0 ||
      effect_index >= debinf_count_a28cb4) {
    return;
  }
  FUN_0055bbe0(effect_index);
  effect = debtab[effect_index];
  if (effect == NULL) {
    DEB5_RETURN();
  }
  if (count == -1) {
    count = effect->frequency;
  }
  if (count <= 0) {
    DEB5_RETURN();
  }
  if (effect->time_group != 4) {
    distance = CameraEmitterDistance(position);
    if (effect->cut_on > distance ||
        (effect->clip_extent > 0.0f && !(effect->clip_extent > distance))) {
      DEB5_RETURN();
    }
  }
  thinning = debris_thinning_level;
  if (forced_debris_thinning == 0) {
    thinning = NuFmin(effect->thinning, thinning);
  }
  fcount = (f32)count;
  rate = NuFdiv(fcount, thinning);
  if (rate < 4.0f) {
    thinning = NuFmax(1.0f, NuFdiv(fcount, 4.0f));
  }
  rate = NuFdiv(fcount, thinning);
  emission_interval = NuFdiv(1.0f, rate);
  if (emitter_orientation == NULL) {
    emitter_orientation = &g_mtx_identity_9696f0;
  }
  if (particle_orientation == NULL) {
    particle_orientation = &g_mtx_identity_9696f0;
  }
  if (effect->time_group == 4) {
    now = panelglobaltime;
    panel_time = 1;
  } else {
    now = globaltime;
    panel_time = 0;
  }
  end_time = now + duration;
  emission_epoch = (f32)(i32)NuFdiv(now, emission_interval) * emission_interval;
  emission_time = emission_epoch + emission_interval;
  emission_count = 0;
  next_emission_time = emission_time;
  i = 0;
  while (next_emission_time <= end_time) {
    if (++i >= 100) {
      break;
    }
    ++emission_count;
    next_emission_time += emission_interval;
  }
  if (emission_count == 0) {
    DEB5_RETURN();
  }
  particle_count = emission_count * (effect->trail_count + 1);
  particle_key_slot = -1;
  key = NULL;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] != -1) {
      key = &debkeydata[effect->particle_keys[i]];
      if (effect->particle_type == 7) {
        if (key->particle_count + particle_count <= 0x180) {
          particle_key_slot = i;
          break;
        }
      } else if (key->particle_count + particle_count <= 0x400) {
        particle_key_slot = i;
        break;
      }
    } else if (freedebkeyptr < maxdebkeys) {
      effect->particle_keys[i] = (i16)DebAlloc();
      key = &debkeydata[effect->particle_keys[i]];
      key->effect_index = (i16)effect_index;
      key->finite_count = 0;
      key->generator = g_gensorttab_95deec[effect->generator_type];
      key->momentum_adjuster =
          g_gencodetab_95df20[effect->momentum_adjustment_type];
      key->effect_orientation = *particle_orientation;
      key->effect_orientation.m30 = 0.0f;
      key->effect_orientation.m31 = 0.0f;
      key->effect_orientation.m32 = 0.0f;
      DebrisEmitterPos(effect->particle_keys[i], 0.0f, 0.0f, 0.0f);
      key->render_priority = render_priority;
      key->timed_flags = timed_flags;
      particle_key_slot = i;
      break;
    }
  }
  if (key == NULL) {
    DEB5_RETURN();
  }
  key->cutoff_distance = distance;
  required_particles = particle_count + key->particle_count;
  if (effect->particle_type == 7) {
    if (required_particles > key->allocated_chunk_count * 12) {
      if (key->allocated_chunk_count < 0) {
        key->allocated_chunk_count = 0;
      }
      required_chunks = (required_particles + 11) / 12;
      new_chunk_count = required_chunks - key->allocated_chunk_count;
      if (freedebchkptrg + new_chunk_count >= debrischunksglass ||
          required_chunks > 32) {
        DEB5_RETURN();
      }
      for (i = 0; i < new_chunk_count; ++i) {
        key->particle_chunks[key->allocated_chunk_count] =
            freedebchunksglass[freedebchkptrg++];
        for (j = 0; j < 12; ++j) {
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
        ++key->allocated_chunk_count;
      }
      key->allocated_chunk_count = (i16)required_chunks;
      LinkDmaParticalSets(key->particle_chunks, required_chunks);
      if (required_chunks == new_chunk_count) {
        for (j = 0; j < debrischunks + debrischunksglass; ++j) {
          if (ParticleChunkToRender[j].particle_chunk == NULL) {
            ParticleChunkToRender[j].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[j].effect = effect;
            ParticleChunkToRender[j].key = key;
            ParticleChunkToRender[j].render_priority = render_priority;
            FUN_0055d150(&ParticleChunkToRender[j],
                         &ParticleChunkRenderStack[effect->time_group]);
            break;
          }
        }
      }
    }
  } else {
    if (required_particles > key->allocated_chunk_count * 32) {
      if (key->allocated_chunk_count < 0) {
        key->allocated_chunk_count = 0;
      }
      required_chunks = (required_particles + 31) / 32;
      new_chunk_count = required_chunks - key->allocated_chunk_count;
      if (freedebchkptr + new_chunk_count >= debrischunks ||
          required_chunks > 32) {
        DEB5_RETURN();
      }
      for (i = 0; i < new_chunk_count; ++i) {
        key->particle_chunks[key->allocated_chunk_count] =
            freedebchunks[freedebchkptr++];
        for (j = 0; j < 32; ++j) {
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
        ++key->allocated_chunk_count;
      }
      key->allocated_chunk_count = (i16)required_chunks;
      LinkDmaParticalSets(key->particle_chunks, required_chunks);
      if (required_chunks == new_chunk_count) {
        for (j = 0; j < debrischunks + debrischunksglass; ++j) {
          if (ParticleChunkToRender[j].particle_chunk == NULL) {
            ParticleChunkToRender[j].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[j].effect = effect;
            ParticleChunkToRender[j].key = key;
            ParticleChunkToRender[j].render_priority = render_priority;
            FUN_0055d150(&ParticleChunkToRender[j],
                         &ParticleChunkRenderStack[effect->time_group]);
            break;
          }
        }
      }
    }
  }
  key->particle_count += (i16)particle_count;
  if (momentum != NULL) {
    key->momentum.x = momentum->x;
    key->momentum.y = momentum->y;
    key->momentum.z = momentum->z;
  } else {
    key->momentum.x = 0.0f;
    key->momentum.y = 0.0f;
    key->momentum.z = 0.0f;
  }
  DebrisEmitterOrientationMtx(effect->particle_keys[particle_key_slot],
                              emitter_orientation);
  key->emission_epoch = emission_epoch;
  i = 0;
  while (emission_time <= end_time) {
    if (++i >= 100) {
      break;
    }
    if (position_delta != NULL) {
      NuVecAddScale(&key->emission_position, position, position_delta,
                    emission_time - end_time);
    } else {
      key->emission_position.x = position->x;
      key->emission_position.y = position->y;
      key->emission_position.z = position->z;
    }
    key->emission_time = emission_time;
    generated = key->generator(key, effect, emission_time);
    if (effect->process_spheres != 0 && i == 1 && generated != NULL) {
      DebrisProcessSpheres(generated, emission_time, effect, key, 1);
    }
    emission_time = emission_interval + key->emission_epoch;
  }
  FUN_0055bb40();
  if (key->controlled_chunk_count < key->allocated_chunk_count) {
    for (chunk_index = key->controlled_chunk_count;
         chunk_index < key->allocated_chunk_count; ++chunk_index) {
      if (freechunkcontrolsptr < (debrischunks + debrischunksglass) * 2) {
        freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
            key->particle_chunks[chunk_index];
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            now + effect->particle_lifetime +
            (f32)effect->trail_count * effect->trail_time;
        freechunkcontrols[freechunkcontrolsptr]->active = 1;
        freechunkcontrols[freechunkcontrolsptr]->owner = key;
        AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                               &debris_chunk_control_stack[panel_time]);
        ++freechunkcontrolsptr;
        ++key->controlled_chunk_count;
      }
    }
  }
  if (key->controlled_chunk_count == key->allocated_chunk_count) {
    control = debris_chunk_control_stack[panel_time];
    if (control != NULL) {
      last_chunk = key->particle_chunks[key->controlled_chunk_count - 1];
      for (; control != NULL; control = control->next) {
        if (control->particle_chunk == last_chunk) {
          RemoveChunkControlFromStack(control,
                                      &debris_chunk_control_stack[panel_time]);
          control->expiry_time = now + effect->particle_lifetime +
                                 (f32)effect->trail_count * effect->trail_time;
          AddChunkControlToStack(control,
                                 &debris_chunk_control_stack[panel_time]);
          break;
        }
      }
    }
  }
  key->previous_particle_count = key->particle_count;
  key->previous_allocated_chunk_count = key->allocated_chunk_count;
  g_unk00a28c74 = 0;
  DEB5_RETURN();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d450
void AddVariableShotDebrisEffectMtx4(i32 effect, NUVEC *position,
                                     NUVEC *momentum, i32 count,
                                     NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation, u16 priority,
                                     i8 flags) {
  AddVariableShotDebrisEffectTimed5(
      effect, position, momentum, NULL, count * 30, debris_time_increment,
      emitter_orientation, particle_orientation, priority, flags);
}

void AddVariableShotDebrisEffectTimed1(i32, NUVEC *, i32, f32, i16, i16,
                                       NUMTX *);

i32 CreateScaledEffect(i32, f32);

struct DebrisTabEntry {
  char pad0[0x2e];
  i8 particle_type;
};
extern DebrisTabEntry **g_unk00a28cb8;

// FUNCTION: LEGOBATMAN 0x0057d4a0
void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation) {
  u16 priority;
  if (effect < 0 || g_unk00a28cb8[effect] == NULL) {
    return;
  }
  switch (g_unk00a28cb8[effect]->particle_type) {
  case 2:
    priority = 40000;
    break;
  case 3:
    priority = 30000;
    break;
  case 7:
    priority = 10000;
    break;
  default:
    priority = 20000;
    break;
  }
  AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count,
                                    time, emitter_orientation,
                                    particle_orientation, priority, 0);
}

// FUNCTION: LEGOBATMAN 0x0057d520
void AddVariableShotDebrisEffectMtx3(i32 effect, NUVEC *position,
                                     NUVEC *momentum, i32 count,
                                     NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation) {
  u16 priority;
  if (effect < 0 || g_unk00a28cb8[effect] == NULL) {
    return;
  }
  switch (g_unk00a28cb8[effect]->particle_type) {
  case 2:
    priority = 40000;
    break;
  case 3:
    priority = 30000;
    break;
  case 7:
    priority = 10000;
    break;
  default:
    priority = 20000;
    break;
  }
  AddVariableShotDebrisEffectTimed5(
      effect, position, momentum, NULL, count * 30, debris_time_increment,
      emitter_orientation, particle_orientation, priority, 0);
}

extern nuvec_s nuvec_zero;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d5a0
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, z_rotation);
  NuMtxRotateYInline(m, y_rotation);
  AddVariableShotDebrisEffectTimed3(effect, position, (NUVEC *)&nuvec_zero,
                                    count, time, (NUMTX *)m,
                                    particle_orientation);
}

// FUNCTION: LEGOBATMAN 0x0057d600
void AddVariableShotDebrisEffectRot(i32 effect, NUVEC *position, i32 count,
                                    i16 rot_z, i16 rot_y,
                                    NUMTX *particle_orientation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, rot_z);
  NuMtxRotateYInline(m, rot_y);
  AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&nuvec_zero, count,
                                  (NUMTX *)m, particle_orientation);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d660
void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                 i16 z_rotation, i16 y_rotation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, z_rotation);
  NuMtxRotateYInline(m, y_rotation);
  AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&nuvec_zero, count,
                                  (NUMTX *)m, NULL);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d6b0
i32 AddScaledVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                      f32 time, i16 z_rotation, i16 y_rotation,
                                      f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation,
                                      y_rotation, NULL);
  }
  return scaled;
}

void AddVariableShotDebrisEffectTimed3(i32, NUVEC *, NUVEC *, i32, f32, NUMTX *,
                                       NUMTX *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d700
i32 AddScaledVariableShotDebrisEffect1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *orientation, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation,
                                      y_rotation, orientation);
  }
  return scaled;
}

extern nuvec_s nuvec_zero;

// FUNCTION: LEGOBATMAN 0x0057d750
i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count,
                                       f32 time, NUMTX *emitter,
                                       NUMTX *particle, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed3(scaled, position, &nuvec_zero, count,
                                      time, emitter, particle);
  }
  return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d7a0
i32 AddScaledVariableShotDebrisEffect3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed3(scaled, position, momentum, count, time,
                                      emitter_orientation,
                                      particle_orientation);
  }
  return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d850
i32 AddScaledVariableShotDebrisEffect5(i32 effect, NUVEC *position,
                                       NUVEC *momentum, NUVEC *position_delta,
                                       i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 priority, i8 flags, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed5(
        scaled, position, momentum, position_delta, count, time,
        emitter_orientation, particle_orientation, priority, flags);
  }
  return scaled;
}

extern DEBRISGENERATOR g_gensorttab_95deec[];
extern DEBRISMOMENTUMADJUSTER g_gencodetab_95df20[];
extern DEBRISKEY *g_debstack_a28cc4;
extern DEBRISKEY *volatile g_debkey_a28cc0;
void FUN_0055bbe0(i32 index);
void FUN_0055bb80(i32 index);
i32 DebAlloc(void);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisStartOffset(i32 handle, f32 offset);

// STUB: LEGOBATMAN 0x0057d8b0
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z) {
  i32 i;
  DEBRIS_INFO *effect;
  i32 newly_allocated;
  i32 key_index;
  f32 now;
  newly_allocated = 0;
  if (effect_index == -1 || effect_index == 0 ||
      effect_index >= debinf_count_a28cb4) {
    return;
  }
  FUN_0055bbe0(effect_index);
  effect = debtab[effect_index];
  if (effect == NULL) {
    g_debrisInfo_a28cbc[effect_index].disabled = 0;
    return;
  }

  if (*handle == -1) {
    *handle = DebAlloc();
    newly_allocated = 1;
  }
  key_index = *handle;
  if (key_index != -1) {
    now = effect->time_group == 4 ? panelglobaltime : globaltime;
    FUN_0055bb80(key_index);
    g_debkey_a28cc0[key_index].effect_index = (i16)(effect_index);
    g_debkey_a28cc0[key_index].finite = 0;
    DebrisStartOffset(key_index, effect->emission_start_offset);
    g_debkey_a28cc0[key_index].generator =
        g_gensorttab_95deec[effect->generator_type];
    g_debkey_a28cc0[key_index].momentum_adjuster =
        g_gencodetab_95df20[effect->momentum_adjustment_type];
    g_debkey_a28cc0[key_index].finite_count = 0;
    g_debkey_a28cc0[key_index].emitter_rotation_x = 0;
    g_debkey_a28cc0[key_index].emitter_rotation_y = 0;
    g_debkey_a28cc0[key_index].sphere_index = 0;
    g_debkey_a28cc0[key_index].sphere_next_time = 0.0f;
    for (i = 0; i < debtab[effect_index]->process_spheres; ++i) {
      g_debkey_a28cc0[key_index].process_spheres[i].time = -1.0f;
    }
    g_debkey_a28cc0[key_index].emission_position.x = 0.0f;
    g_debkey_a28cc0[key_index].emission_position.y = 0.0f;
    g_debkey_a28cc0[key_index].emission_position.z = 0.0f;
    g_debkey_a28cc0[key_index].momentum.x = 0.0f;
    g_debkey_a28cc0[key_index].momentum.y = 0.0f;
    g_debkey_a28cc0[key_index].momentum.z = 0.0f;
    g_debkey_a28cc0[key_index].emitter_momentum.x = 0.0f;
    g_debkey_a28cc0[key_index].emitter_momentum.y = 0.0f;
    g_debkey_a28cc0[key_index].emitter_momentum.z = 0.0f;
    g_debkey_a28cc0[key_index].portal_room = -1;
    g_debkey_a28cc0[key_index].orientation_flags = 7;
    g_debkey_a28cc0[key_index].gscene = NULL;
    g_debkey_a28cc0[key_index].orientation_dirty = 0.0f;
    g_debkey_a28cc0[key_index].cutoff_distance = 999999.0f;
    g_debkey_a28cc0[key_index].process_collision_sound = 0;
    g_debkey_a28cc0[key_index].last_update_time = now;
    g_debkey_a28cc0[key_index].runtime_created = 1;
    g_debkey_a28cc0[key_index].user_data = NULL;
    g_debkey_a28cc0[key_index].custom_facing = 0;
    if (g_debkey_a28cc0[key_index].emission_end_time < now) {
      g_debkey_a28cc0[key_index].emission_epoch =
          g_debkey_a28cc0[key_index].emission_end_time;
    } else {
      g_debkey_a28cc0[key_index].emission_epoch = now;
    }
    g_debkey_a28cc0[key_index].emission_disabled = 0;

    switch (effect->particle_type) {
    case 2:
      g_debkey_a28cc0[key_index].render_priority = 50000;
      break;
    case 3:
      g_debkey_a28cc0[key_index].render_priority = 40000;
      break;
    case 7:
      g_debkey_a28cc0[key_index].render_priority = 20000;
      break;
    default:
      g_debkey_a28cc0[key_index].render_priority = 30000;
      break;
    }
    for (i = 0; i < 4; ++i) {
      g_debkey_a28cc0[key_index].collision_timers[i] = 9999;
      if (effect->sound_data[i * 3] != -1 &&
          effect->sound_data[i * 3] != 9998) {
        if (effect->sound_data[i * 3 + 1] == 4 ||
            effect->sound_data[i * 3 + 1] == 3) {
          g_debkey_a28cc0[key_index].collision_timers[i] = 1;
        }
        g_debkey_a28cc0[key_index].process_collision_sound = 1;
      }
    }
    DebrisEmitterPos(key_index, x, y, z);
    SfxResetEntryMtx3(key_index, 0, 0, 0);
    SfxResetEntryMtx(key_index, 0, 0);
    g_debkey_a28cc0[key_index].reflection_x = 0;
    g_debkey_a28cc0[key_index].reflection_y = 0;
    g_debkey_a28cc0[key_index].collision_plane = 0.0f;
    g_debkey_a28cc0[key_index].reflection_scale = 0.9f;
    g_debkey_a28cc0[key_index].trigger_first = 0;
    g_debkey_a28cc0[key_index].trigger_second = -1;
    g_debkey_a28cc0[key_index].switch_variable = 0.0f;
    if (newly_allocated) {
      DEBRISKEY *key = g_debkey_a28cc0 + key_index;
      if (g_debstack_a28cc4 != NULL) {
        g_debstack_a28cc4->previous = key;
      }
      key->next = g_debstack_a28cc4;
      g_debstack_a28cc4 = key;
    }
    g_debkey_a28cc0[key_index].emission_disabled = 0;
  }
  g_debrisInfo_a28cbc[effect_index].disabled = 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00674bd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

class ThingManager {
public:
  ThingManager();
  virtual ~ThingManager() {}
  char pad[0x114];
};

class SfxThingManager : public ThingManager {
public:
  SfxThingManager();
  virtual ~SfxThingManager();
};

extern SfxThingManager *g_sfxThingManager;

// FUNCTION: LEGOBATMAN 0x00674bf0
SfxThingManager::SfxThingManager() { g_sfxThingManager = this; }

// FUNCTION: LEGOBATMAN 0x00674c30
void Unk_00674c30(void) {}

// FUNCTION: LEGOBATMAN 0x00674c50
void SfxThingManager_Create(void) { g_sfxThingManager = new SfxThingManager(); }

// SYNTHETIC: LEGOBATMAN 0x00674cd0 SfxThingManager::`scalar deleting destructor'
SfxThingManager::~SfxThingManager() { g_sfxThingManager = 0; }

struct Unk675ab0B {
  char pad0[0x24];
  char *p24;
};
struct Unk675ab0Obj {
  char pad0[0x50];
  int *p50;
  Unk675ab0B *p54;
};

i32 RotDiff(u16 current, u16 target);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
extern f32 FRAMETIME;

// STUB: LEGOBATMAN 0x006756d0
static void Unk_006756d0(char *obj, NUVEC *in, NUVEC *out) {
  NUVEC c;
  NUVEC a;
  NUVEC b;
  i32 d = RotDiff(*(u16 *)(obj + 0x15aa), *(u16 *)(obj + 0x246));
  a = *in;
  NuVecSub(&b, &a, (NUVEC *)(obj + 0x5c));
  NuVecRotateY(&c, &b, -d);
  NuVecAdd(&c, &c, (NUVEC *)(obj + 0x8c));
  NuVecSub(&b, &c, &a);
  NuVecScale(&b, &b, 1.0f / FRAMETIME);
  out->x -= b.x;
  out->z -= b.z;
}

// FUNCTION: LEGOBATMAN 0x00675ab0
int FUN_00675ab0(Unk675ab0Obj *obj, void **out, int *flags, f32 *vals,
                 int count) {
  int n = 0;
  int j = 0;
  int off = 0x38;
  do {
    if (n >= count)
      break;
    char *d = obj->p54->p24;
    int idx = d[j + 0x30];
    if (idx == -1)
      break;
    if (obj->p50[idx + 5] != 0) {
      out[n] = (char *)obj + idx * 64 + 0xbc8;
      if (flags)
        flags[n] = (unsigned char)obj->p54->p24[j + 0x34];
      if (vals)
        vals[n] = *(f32 *)(obj->p54->p24 + off);
      n++;
    }
    j++;
    off += 4;
  } while (off < 0x48);
  return n;
}

// FUNCTION: LEGOBATMAN 0x00676300
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00676320
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006763c0
static f32 NuCosApprox(i32 angle);

void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005797f0
void PlaySfxById(i32 sfx_id, nuvec_s *position) {
  PlaySfxByIdEx(sfx_id, position, 1.0f, 1.0f);
}

// PlaySfxByIdEx with pitch 1 (Mac PlaySfxByIdAndSetVolume)
// FUNCTION: LEGOBATMAN 0x00579810
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume) {
  PlaySfxByIdEx(sfx_id, position, volume, 1.0f);
}

// PlaySfxByIdEx with volume 1 (Mac PlaySfxByIdAndSetPitch)
// FUNCTION: LEGOBATMAN 0x00579840
void PlaySfxByIdAndSetPitch(i32 sfx_id, nuvec_s *position, f32 pitch) {
  PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
}

// FUNCTION: LEGOBATMAN 0x00579870
void PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, nuvec_s *position, f32 volume,
                                     f32 pitch) {
  PlaySfxByIdEx(sfx_id, position, volume, pitch);
}

i32 GetSfxId(const char *name);

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005798a0
void PlaySfx(char *name, struct nuvec_s *position) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxById(sfx_id, position);
  }
}

// FUNCTION: LEGOBATMAN 0x00675430
void LoadSpecialSfxFile(WORLDINFO *world) {
  char path[256];
  sprintf(path, "%s.sfx", world->config_file);
  if (NuFileExists(path)) {
    SpecialSfxLoad(path, world);
  }
}

typedef struct nufpar_s {
  u32 pad0[0x910 / 4];
  char *word_buf; // 0x910
} NUFPAR;

NUFPAR *NuFParCreate(char *file);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 NuStrICmp(const char *a, const char *b);
i32 CharIDFromName(char *name);
i32 ActionFromName(char *name);

typedef struct CHARPIVOT_s {
  i16 action;       // 0x00
  i16 locator;      // 0x02
  f32 start_frame;  // 0x04
  f32 end_frame;    // 0x08
  i16 character_id; // 0x0c
  u16 pad;
} CHARPIVOT;

// GLOBAL: LEGOBATMAN 0x00ad2a54
static CHARPIVOT *CharPivot;

// FUNCTION: LEGOBATMAN 0x006754c0
void CharPivot_Init(char *file, VARIPTR *buf) {
  i32 count = 0;
  CharPivot = 0;
  if (file == 0)
    return;
  NUFPAR *parser = NuFParCreate(file);
  if (parser == 0)
    return;
  buf->addr = (buf->addr + 3) & ~3;
  CharPivot = (CHARPIVOT *)buf->addr;
  while (NuFParGetLine(parser)) {
    CharPivot[count].start_frame = 0.0f;
    CharPivot[count].end_frame = 0.0f;
    CharPivot[count].character_id = -1;
    CharPivot[count].action = -1;
    CharPivot[count].locator = -1;
    while (NuFParGetWord(parser)) {
      if (NuStrICmp(parser->word_buf, "character") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].character_id = CharIDFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "action") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].action = ActionFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "locator") == 0) {
        i32 locator = NuFParGetInt(parser);
        if (locator >= 0 && locator < 20)
          CharPivot[count].locator = locator;
      } else if (NuStrICmp(parser->word_buf, "start_frame") == 0) {
        CharPivot[count].start_frame = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "end_frame") == 0) {
        CharPivot[count].end_frame = NuFParGetFloat(parser);
      }
    }
    if (CharPivot[count].character_id != -1 && CharPivot[count].action != -1)
      count++;
  }
  NuFParDestroy(parser);
  if (count > 0) {
    CharPivot[count].character_id = -1;
    buf->addr += (count + 1) * sizeof(CHARPIVOT);
  } else {
    CharPivot = 0;
  }
}

struct nugscn_s;
struct nuhspecial_s {
  nugscn_s *scene;
  void *special;
  void *display_special;
};

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index);

class InteractiveDisplay {
public:
  void InitializeLevel(WORLDINFO_s *world);
  void InitializePerm(char *name, variptr_u *buffer, variptr_u *buffer_end);

  void **vtable;
  u8 pad4[0x10 - 4];
  char level_name[0x224 - 0x10]; // 0x10
  u8 pad224[0x340 - 0x224];
  i32 i340; // 0x340
  u8 pad344[4];
  i32 i348; // 0x348
  f32 f34c; // 0x34c
  f32 f350; // 0x350
  u8 pad354[0x8b0 - 0x354];
  i32 i8b0; // 0x8b0
  u8 pad8b4[0x8bc - 0x8b4];
  f32 f8bc; // 0x8bc
  f32 f8c0; // 0x8c0
  u8 pad8c4[0x8f4 - 0x8c4];
  f32 f8f4; // 0x8f4
  u8 pad8f8[0x930 - 0x8f8];
  f32 f930; // 0x930
  f32 f934; // 0x934
  f32 f938; // 0x938
  u8 pad93c[0x958 - 0x93c];
};

class WorldMapBase : public InteractiveDisplay {
public:
  void InitializeLevel(WORLDINFO_s *world);
  void InitializePerm(char *name, variptr_u *buffer, variptr_u *buffer_end);

  nugscn_s *pointer_scene; // 0x958
  void *pointer_mtls[3];   // 0x95c
  void *p968[3];           // 0x968
  void *material;          // 0x974
};

class DynamicMaterialManager {
public:
  void *GetMaterial(char const *a, char const *b, int c);
};

// GLOBAL: LEGOBATMAN 0x00ad2af8
extern DynamicMaterialManager g_dynamicMaterialManager;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00968c74
extern f32 g_unk00968c74;

typedef void(__thiscall *WorldMapPermFn)(WorldMapBase *, char *);

struct PUZZLE_s {
  u8 pad0[8];
  nuhspecial_s pieces[9]; // 0x08
};

// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x00ad2a58
extern nuhspecial_s g_puzzleTarget;
// GLOBAL: LEGOBATMAN 0x00ad2a64
extern nuhspecial_s g_puzzleGlow;

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

// FUNCTION: LEGOBATMAN 0x006763f0
void Puzzle_PreLoad(void *world_ptr, void *unused) {
  char name[0x20];
  WORLDINFO *world = (WORLDINFO *)world_ptr;
  if (world != NULL && world->puzzle != NULL) {
    i32 i = 0;
    nuhspecial_s *piece = world->puzzle->pieces;
    for (; i < 9; i++, piece++) {
      sprintf(name, "Ac_%d", i + 1);
      if (NuSpecialFind(world->scn140, piece, name, 1))
        NuSpecialSetVisibility(piece, 0);
    }
    if (!NuSpecialExistsFn(&g_puzzleTarget))
      NuSpecialFind(things_scene, &g_puzzleTarget, "Ac_Target", 0);
    if (!NuSpecialExistsFn(&g_puzzleGlow))
      NuSpecialFind(things_scene, &g_puzzleGlow, "Ac_Glow", 0);
  }
}

extern f32 g_unk00968a6c;

struct Unk6764f0Obj {
  char pad0[0x50];
  f32 f50;
  u16 f54;
  char pad56[0xc];
  u8 b62[9];
};

// FUNCTION: LEGOBATMAN 0x006764f0
void Unk_006764f0(void *unused, Unk6764f0Obj *o) {
  if (o != NULL) {
    for (i32 i = 0; i < 9; i++) {
      o->b62[i] = (u8)i;
    }
  }
  o->f50 = g_unk00968a6c;
  o->f54 |= 4;
}

struct Unk676750Obj {
  char pad0[0x62];
  signed char b62[9];
  char pad6b[0x8a - 0x6b];
  signed char f8a;
  i32 Check();
};

struct Unk676520Obj {
  u8 pad0[0x62];
  u8 grid[9]; // 0x62
  u8 pad6b[0x8a - 0x6b];
  u8 b8a;
  u8 pad8b;
  u8 b8c;
  u8 b8d;
  u8 b8e;
  u8 b8f;
  u8 pad90;
  u8 b91;
};

// STUB: LEGOBATMAN 0x00676520
static void Unk_FindGridEight(Unk676520Obj *o) {
  if (o != NULL) {
    int row, col, idx = 0;
    for (row = 0; row < 3; row++) {
      for (col = 0; col < 3; col++, idx++) {
        if (o->grid[idx] == 8) {
          o->b8d = row;
          o->b8f = row;
          o->b8a = idx;
          o->b8c = col;
          o->b8e = col;
          o->b91 = 0xff;
          return;
        }
      }
    }
  }
}

struct PuzzleItemView0094 {
  char pad0[0x34];
  nuvec_s pos34;
  char pad40[0x54 - 0x40];
  u16 flags54;
  char pad56[0x94 - 0x56];
};
struct PuzzleSysView0094 {
  PuzzleItemView0094 *items;
  i32 count;
};
struct PuzzleWorldInfoView {
  char pad0[0x52fc];
  PuzzleSysView0094 *puzzle;
};
struct PuzzleWorldView {
  char pad0[0x52fc];
  PuzzleSysView0094 *puzzle;
};
struct PuzzleObjView {
  char pad0[0x19c];
  nuvec_s pos19c;
};
extern PuzzleWorldView *WORLD;
WORLDINFO *WorldInfo_CurrentlyActive(void);
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// STUB: LEGOBATMAN 0x00676650
PuzzleItemView0094 *FUN_00676650(char *obj) {
  PuzzleWorldInfoView *info =
      (PuzzleWorldInfoView *)WorldInfo_CurrentlyActive();
  if (info != 0 && info->puzzle != 0 && info->puzzle->items != 0) {
    PuzzleItemView0094 *it = info->puzzle->items;
    if (it != 0) {
      f32 best = *(f32 *)(obj + 0xac) * 2.5;
      i32 found = -1;
      i32 i;
      best = best * best;
      for (i = 0; i < WORLD->puzzle->count; i++) {
        if (!(it->flags54 & 4) && (it->flags54 & 1) && (it->flags54 & 2)) {
          f32 d =
              NuVecXZDistSqr(&((PuzzleObjView *)obj)->pos19c, &it->pos34, 0);
          if (d < best) {
            best = d;
            found = i;
          }
        }
        it++;
      }
      if (found != -1) {
        return &WORLD->puzzle->items[found];
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00676750
i32 Unk676750Obj::Check() {
  if (this == 0) {
    return 0;
  }
  for (i32 i = 0; i < 9; i++) {
    if (i != f8a && b62[i] != i) {
      return 0;
    }
  }
  return 1;
}

struct Unk678170Target {
  char pad0[0x34];
  f32 f34;
  char pad38[4];
  f32 f3c;
};
struct Unk678170Obj {
  char pad0[0x5c];
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x9bc - 0x68];
  Unk678170Target *target;
  char pad9c0[0x1440 - 0x9c0];
  f32 f1440;
  char pad1444[4];
  f32 f1448;
};

struct Unk6768e0Obj {
  u8 pad0[0x62];
  u8 dst[9];
  u8 src[4][9];
};

// STUB: LEGOBATMAN 0x006768e0
static void Unk_CopySlot(Unk6768e0Obj *o, u32 slot) {
  if (o != NULL && slot <= 3) {
    o->dst[0] = o->src[slot][0];
    o->dst[1] = o->src[slot][1];
    o->dst[2] = o->src[slot][2];
    o->dst[3] = o->src[slot][3];
    o->dst[4] = o->src[slot][4];
    o->dst[5] = o->src[slot][5];
    o->dst[6] = o->src[slot][6];
    o->dst[7] = o->src[slot][7];
    o->dst[8] = o->src[slot][8];
  }
}

// FUNCTION: LEGOBATMAN 0x00678170
i32 FUN_00678170(Unk678170Obj *o) {
  Unk678170Target *t = o->target;
  o->f1440 = (t->f34 - o->f5c) * 5.0;
  o->f1448 = (t->f3c - o->f64) * 5.0;
  return 0;
}

// STUB: LEGOBATMAN 0x00679ca0
// close: only the scheduling of the leading int/float member stores and the
// name load differs (3 store orders tried)
void WorldMapBase::InitializePerm(char *name, variptr_u *buffer,
                                  variptr_u *buffer_end) {
  f8c0 = 1.0f;
  f8bc = 1.0f;
  f8f4 = 2.0f;
  f934 = 0.5f;
  f930 = 0.5f;
  f938 = 0.0f;
  i348 = 0;
  i8b0 = 0;
  ((WorldMapPermFn)vtable[18])(this, name);
  InteractiveDisplay::InitializePerm(name, buffer, buffer_end);
  material = g_dynamicMaterialManager.GetMaterial(NULL, NULL, 2);
  f34c = 0.005f;
  if (g_unk009c5a00)
    f350 = g_unk00968c74;
  else
    f350 = g_unk00968c74 * 0.5;
  pointer_scene = NULL;
  memset(pointer_mtls, 0, sizeof(pointer_mtls) + sizeof(p968));
  i340 = 1;
}

// vtable slot 22: name of the i-th pointer special
typedef char *(__thiscall *WorldMapSpecialNameFn)(WorldMapBase *, WORLDINFO_s *,
                                                  i32);

// FUNCTION: LEGOBATMAN 0x00678ef0
void WorldMapBase::InitializeLevel(WORLDINFO_s *world) {
  nuhspecial_s special;
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    pointer_scene = NULL;
    memset(pointer_mtls, 0, sizeof(pointer_mtls));
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    pointer_scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff/interactivedisplay/worldmap/map_pointers/map_pointers.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    for (i32 i = 0; i < 3; i++) {
      NuSpecialFind(pointer_scene, &special,
                    ((WorldMapSpecialNameFn)vtable[22])(this, world, i), 0);
      if (NuSpecialExistsFn(&special))
        pointer_mtls[i] = NuSpecialGetMtl(&special, 0);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_sfx_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
