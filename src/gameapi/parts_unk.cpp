// gameapi/parts_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

#include "../nu2api/numath/nuvec.h"

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count);

#include "../nu2api/numath/numtx.h"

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

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct edpp_particle_s { // size 0x58
  NUVEC position;                // 0x00
  i32 effect_index;              // 0x0c
  i32 instance_id;               // 0x10
  i16 rotation_z;                // 0x14
  i16 rotation_y;                // 0x16
  i16 emitter_rotation_z;        // 0x18
  i16 emitter_rotation_y;        // 0x1a
  i16 emitter_rotation_x;        // 0x1c
  u8 unknown_01e[2];             // 0x1e
  f32 start_offset;              // 0x20
  char name[16];                 // 0x24
  i32 switch_type;               // 0x34
  i32 switch_id;                 // 0x38
  f32 switch_variable;           // 0x3c
  i16 reflection_rotation_z;     // 0x40
  i16 reflection_rotation_y;     // 0x42
  f32 reflection_offset;         // 0x44
  f32 reflection_bounce;         // 0x48
  i16 render_group;              // 0x4c
  u16 render_priority;           // 0x4e
  i8 dynamic_priority;           // 0x50
  i8 page;                       // 0x51
  i8 detail_levels;              // 0x52
  i8 facing_mode;                // 0x53
  i16 facing_rotation_x;         // 0x54
  i16 facing_rotation_y;         // 0x56
} EDPP_PARTICLE;

void DebrisSetRoomID(i32, struct NUGSCN_s *);

extern struct NUGSCN_s *EdppPageScenes[8];

void DebrisSetFacing(i32, u8, i16, i16);

void DebrisReflectionOrientation(i32, i16, i16, f32, f32);

void DebrisSetTrigger(i32, i32, i32, f32);

void DebrisStartOffsetEx(struct debris_key_s *, f32);

void DebrisEmitterOrientation(i32, i16, i16, i16);

void DebrisOrientation(i32, i16, i16);

extern struct debris_key_s *debkeydata;

void AddDebrisEffect(i32 *, i32, f32, f32, f32);

extern EDPP_PARTICLE edpp_ptls[512];

#include <string.h>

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

void edanimSoundPlace(i32 sound_index, NUVEC *position);

extern i32 edanim_sound_type;

extern i32 edanim_nearest_param_id;

extern EDANIM_PARAM AnimParams[64];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057dd20
void AddRotatedDebrisEffect(i32 *handle, i32 effect, f32 x, f32 y, f32 z,
                            i16 rotation_x, i16 rotation_y) {
  AddDebrisEffect(handle, effect, x, y, z);
  DebrisEmitterOrientation(*handle, rotation_x, rotation_y, 0);
}

struct Unk57faSlot {
  i32 id;
  char pad4[0x2d0 - 4];
  i8 owner;
  char pad2d1[3];
};
extern i32 g_unk009f7a10[8];
extern Unk57faSlot g_slots_009f7aa0[64];
extern i32 g_unk00a28cec;
extern i32 g_unk00a28ab8[8];
extern i32 g_unk009f78a0[8];
extern i32 g_unk00a0f8cc[8];

struct DebrisKeyView {
  char pad0[0x186];
  u16 previous_particle_count;
  char pad188[6];
  u16 particle_count;
  char pad190[0x1c8 - 0x190];
  DebrisKeyView *previous;
};
extern DebrisKeyView *g_unk00a28cc4;
void FUN_0057af60(DebrisKeyView *key);

struct DsKey {
  char pad0[0x40];
  NUMTX effect_orientation;
  char pad80[0x100 - 0x80];
  void *chunks[32];
  char pad180[2];
  u16 effect_index;
  char pad184[4];
  i16 chunk_count;
  char pad18a[6];
  NUVEC position;
  char pad19c[0x300 - 0x19c];
  f32 dirty;
  char pad304[0x330 - 0x304];
};
struct DsCtl {
  void *chunk;
  char pad4[0xc];
  DsCtl *next;
};
struct DsEff {
  char pad0[0x2f1];
  u8 group;
  char pad2f2[0x3d0 - 0x2f2];
  i16 keys[8];
};
struct DsChunk {
  void *chunk;
  char pad4[4];
  void *key;
  NUMTX effect_orientation;
  char pad4c[0x64 - 0x4c];
};
extern i32 g_unk00a28cb0;
extern DsKey *g_unk00a28cc0;
extern DsEff **g_unk00a28cb8;
extern DsCtl *g_unk009f7890[2];
extern i32 g_unk00a0f7e0;
extern DsCtl **g_unk009eae88;
extern DsChunk *g_unk00a28b14;
extern i32 g_unk0095dec4;
extern i32 g_unk0095dec8;
void DebReAlloc(DsKey *key, i32 particle_count);
void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

// FUNCTION: LEGOBATMAN 0x0057dfd0
void DebrisShift(NUMTX *transform) {
  i32 i;
  for (i = 0; i < g_unk00a28cb0; ++i) {
    DsKey *key = &g_unk00a28cc0[i];
    i32 slot;
    i32 found;
    i32 group;
    if (key->effect_index == 0) {
      continue;
    }
    found = 0;
    for (slot = 0; slot < 8; ++slot) {
      if (i == g_unk00a28cb8[(i16)key->effect_index]->keys[slot]) {
        found = 1;
        break;
      }
    }
    group = g_unk00a28cb8[(i16)key->effect_index]->group == 4;
    if (found) {
      if (key->chunk_count != 0) {
        i32 chunk;
        for (chunk = 0; chunk < key->chunk_count; ++chunk) {
          DsCtl *control;
          for (control = g_unk009f7890[group]; control != NULL;
               control = control->next) {
            if (control->chunk == key->chunks[chunk]) {
              DsCtl **pp = &g_unk009f7890[group];
              while (*pp != NULL) {
                if (*pp == control) {
                  *pp = control->next;
                  break;
                }
                pp = &(*pp)->next;
              }
              control->next = NULL;
              g_unk009eae88[--g_unk00a0f7e0] = control;
              break;
            }
          }
        }
        key->chunk_count = 0;
      }
      DebReAlloc(&g_unk00a28cc0[i], 0);
    } else {
      NuMtxMulR(&g_unk00a28cc0[i].effect_orientation, transform,
                &g_unk00a28cc0[i].effect_orientation);
      NuVecMtxTransform(&g_unk00a28cc0[i].position, &g_unk00a28cc0[i].position,
                        transform);
      g_unk00a28cc0[i].dirty = 0.0f;
    }
  }
  for (i = 0; i < g_unk0095dec8 + g_unk0095dec4; ++i) {
    if (g_unk00a28b14[i].chunk != NULL && g_unk00a28b14[i].key == NULL) {
      NuMtxMulR(&g_unk00a28b14[i].effect_orientation, transform,
                &g_unk00a28b14[i].effect_orientation);
      NuVecMtxTransform((NUVEC *)((char *)&g_unk00a28b14[i] + 0x4c),
                        (NUVEC *)((char *)&g_unk00a28b14[i] + 0x4c), transform);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0057e920
void DebrisProcessAllocation(void) {
  DebrisKeyView *key = g_unk00a28cc4;
  while (key != 0) {
    DebrisKeyView *next = key->previous;
    if (key->particle_count != key->previous_particle_count) {
      FUN_0057af60(key);
    }
    key = next;
  }
}

struct DebCollEntry {
  i32 key_index;
  i32 flags;
};
struct DebEffectView {
  char pad0[0x2f2];
  u8 collision_flags;
};
struct DebKeyView2 {
  char pad0[0x182];
  i16 effect_index;
  u8 finite;
  char pad185[0x1c8 - 0x185];
  DebKeyView2 *previous;
  char pad1cc[0x32a - 0x1cc];
  i16 allocation_index;
};
extern DebKeyView2 *debris_keystack;
extern i32 numspherecolldata;
extern i32 numtoruscolldata;
extern DebEffectView **debtab;
extern DebCollEntry *spherecolldata;
extern DebCollEntry *toruscolldata;
void DebFreeInstantly(i32 *);
i32 DebrisSingleCollisionCheckScaleYFlag(i32 key_index, void *position,
                                         f32 radius, f32 scale, i32 flag);
i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32 key_index, void *position,
                                              f32 radius, f32 scale, i32 flag);

// STUB: LEGOBATMAN 0x0057f230
i32 DebrisPreCheckCollisions(void *position, f32 radius) {
  DebKeyView2 *key = debris_keystack;
  numspherecolldata = 0;
  numtoruscolldata = 0;
  while (key != NULL) {
    i32 key_index = key->allocation_index;
    i32 effect_index = key->effect_index;
    DebKeyView2 *previous = key->previous;
    if (debtab[effect_index] == NULL) {
      DebFreeInstantly(&key_index);
      key->allocation_index = -1;
    }
    if (key->finite != 0) {
      if (DebrisSingleCollisionCheckScaleYFlag(key_index, position, radius,
                                               1.0f, 3) != 0) {
        spherecolldata[numspherecolldata].key_index = key_index;
        spherecolldata[numspherecolldata++].flags =
            debtab[effect_index]->collision_flags;
      }
      if (DebrisSingleTorusCollisionCheckScaleYFlag(key_index, position, radius,
                                                    1.0f, 3) != 0) {
        toruscolldata[numtoruscolldata].key_index = key_index;
        toruscolldata[numtoruscolldata++].flags =
            debtab[effect_index]->collision_flags;
      }
    }
    key = previous;
  }
  return numspherecolldata + numtoruscolldata;
}

extern i32 g_unk00a28ce8;
extern i32 g_unk00a28ccc;
extern i32 g_unk0095da8c;
extern i32 g_unk00a0f9c4;
int NuTexUnk006e6220(int a, int b);
int NuTexUnk006e6230(int a);
void NuTexUnk006e6240(int a);
void FUN_00713aa0(int a, int b, int c);
void FUN_0057e1d0(int a, int b);
void Unk_0067dca0(int a);
void NuRndrEndScene(void);

// FUNCTION: LEGOBATMAN 0x0057f3e0
void FUN_0057f3e0(void) {
  if (g_unk00a28ce8 != 0) {
    int h = NuTexUnk006e6230(NuTexUnk006e6220(g_unk00a28ccc, 0));
    g_unk0095da8c = h;
    FUN_00713aa0(1, 2, 1);
    if (g_unk00a0f9c4 > 0) {
      FUN_0057e1d0(0, 2);
    }
    Unk_0067dca0(h);
    NuRndrEndScene();
    NuTexUnk006e6240(g_unk0095da8c);
  }
}

// FUNCTION: LEGOBATMAN 0x0057fa50
void FUN_0057fa50(i32 page) {
  i32 count;
  i32 i;
  if (g_unk009f7a10[page] != 0) {
    g_unk009f7a10[page] = 0;
  }
  count = g_unk00a28cec;
  for (i = 0; i < 64; i++) {
    if (g_slots_009f7aa0[i].owner == page) {
      g_slots_009f7aa0[i].id = -1;
      count--;
    }
  }
  g_unk00a28cec = count;
  g_unk00a28ab8[page] = 0;
  g_unk009f78a0[page] = -1;
  g_unk00a0f8cc[page] = 0;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580290
void edanimSoundCreate(NUVEC *position) {
  i32 index = AnimParams[edanim_nearest_param_id].sound_count;
  if (index != 8 && edanim_sound_type != -1) {
    edanimSoundPlace(index, position);
    AnimParams[edanim_nearest_param_id].sound_ids[index] = edanim_sound_type;
    AnimParams[edanim_nearest_param_id].sound_flags[index] = 1;
    strcpy(AnimParams[edanim_nearest_param_id].sound_names[index], NULL);
    AnimParams[edanim_nearest_param_id].sound_values[index] = 50.0f;
    ++AnimParams[edanim_nearest_param_id].sound_count;
  }
}

void edgraStartPage(i8 page);

extern i32 edgra_page_vectors_valid[8];

extern i32 edgra_page_calculate_done[8];

extern i32 edgra_page_used[8];

extern i32 edgra_page_on[8];

void NuFadeObjInit(void);

void NuWindInit(void);

extern i32 edgra_units_used;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580520
void edgraStopPage(i8 page) {
  i32 i;
  if (edgra_page_on[page]) {
    edgra_page_on[page] = 0;
    edgra_units_used = 0;
    NuWindInit();
    NuFadeObjInit();
    for (i = 0; i < 8; ++i) {
      if (edgra_page_on[i]) {
        edgra_page_on[i] = 0;
        edgraStartPage((i8)i);
      }
    }
  }
}

struct EdgraClumpView {
  char pad0[4];
  i32 element_count;
  char pad1[0x1c];
  u8 page;
  char pad2[2];
  u8 kind;
  char pad3[0x18];
  i16 individual_index;
  char pad4[0x0e];
};
extern i32 EdgraMaxClumps;
extern EdgraClumpView *GrassClumps;
extern i32 *IndGrassClumpsUsed;
extern i32 edgra_ind_clumps_used;
extern i32 edgra_clumps_used;
extern void *edgra_page_scene[8];
extern void *edgra_page_matrix_stack[8];

// FUNCTION: LEGOBATMAN 0x00580580
void edgraClearPage(i8 page) {
  i32 i;
  edgraStopPage(page);
  for (i = 0; i < EdgraMaxClumps; ++i) {
    if (GrassClumps[i].element_count && GrassClumps[i].page == (u8)page) {
      if (GrassClumps[i].kind == 3) {
        IndGrassClumpsUsed[GrassClumps[i].individual_index] = 0;
        --edgra_ind_clumps_used;
      }
      GrassClumps[i].element_count = 0;
      --edgra_clumps_used;
    }
  }
  edgra_page_used[page] = 0;
  edgra_page_scene[page] = NULL;
  edgra_page_matrix_stack[page] = NULL;
  edgra_page_vectors_valid[page] = 0;
  edgra_page_calculate_done[page] = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580620
void edgraInitAllClumps(void) {
  i32 page;
  edgra_units_used = 0;
  NuWindInit();
  NuFadeObjInit();
  for (page = 0; page < 8; ++page) {
    edgra_page_on[page] = 0;
  }
  for (page = 0; page < 8; ++page) {
    if (edgra_page_used[page]) {
      edgra_page_calculate_done[page] = 0;
      edgra_page_vectors_valid[page] = 0;
      edgraStartPage((i8)page);
    }
  }
}

// STUB: LEGOBATMAN 0x00580ce0
// does not compile yet: C2065: 'DEBRIS_INFO' : undeclared identifier
#if 0
// from saga-pc gameapi/gameliball.cpp
void UpdateTotalPtls(DEBRIS_INFO *effect) {
        f32 active = 0.0f;
        f32 elapsed = 0.0f;
        f64 emission;
        f32 ratio;
        i32 i;
        if (effect->particle_lifetime > ActionSnapWeightedRandomZero) {
            emission = (f64)effect->emission_period_random + effect->emission_period;
            do {
                f32 remaining = effect->particle_lifetime - elapsed;
                if (remaining < emission) {
                    active += remaining;
                    elapsed += remaining;
                } else {
                    active += emission;
                    elapsed += emission;
                }
                remaining = effect->particle_lifetime - elapsed;
                if (remaining < effect->emission_pause) {
                    elapsed += remaining;
                } else {
                    elapsed += effect->emission_pause;
                }
            } while (elapsed < effect->particle_lifetime);
        }
        /* Native68d080 spills the ratio to DWORD before multiplying frequency. */
        ratio = active / elapsed;
        effect->max_particles = (i16)(i32)(effect->frequency * ratio * effect->particle_lifetime);
        if (effect->max_particles < 1) {
            effect->max_particles = 1;
        }
        effect->max_particles = (i16)(effect->max_particles * (effect->trail_count + 1));
        for (i = 0; i < 512; ++i) {
            i32 id = edpp_ptls[i].instance_id;
            if (id != -1 && id != EDPP_SHELVED) {
                if (debtab[debkeydata[id].effect_index] == effect) {
                    DebReAlloc(&debkeydata[id], effect->max_particles);
                }
            }
        }
    }
#endif

i32 LookupDebrisEffectPageIgnore(char *name, i32 page, i32 ignore);
extern i32 g_unk00a0fa1c[8];
struct DebKeyView {
  char pad0[0x2d0];
  i32 switch_type;
  i32 switch_id;
  f32 switch_variable;
  i16 refl_z;
  i16 refl_y;
  f32 refl_offset;
  f32 refl_bounce;
  char pad2e8[0x330 - 0x2e8];
};
// STUB: LEGOBATMAN 0x005813b0
void FUN_005813b0(void) {
  for (i32 i = 0; i < 512; i++) {
    i32 *h = &edpp_ptls[i].instance_id;
    if (*h == -1) {
      continue;
    }
    *h = -1;
    edpp_ptls[i].effect_index =
        LookupDebrisEffectPageIgnore(edpp_ptls[i].name, 0, 0);
    AddDebrisEffect(h, edpp_ptls[i].effect_index, edpp_ptls[i].position.x,
                    edpp_ptls[i].position.y, edpp_ptls[i].position.z);
    if (*h != -1) {
      debkeydata[*h].runtime_created = 0;
      DebrisOrientation(*h, edpp_ptls[i].rotation_z, edpp_ptls[i].rotation_y);
      DebrisEmitterOrientation(*h, edpp_ptls[i].emitter_rotation_z,
                               edpp_ptls[i].emitter_rotation_y,
                               edpp_ptls[i].emitter_rotation_x);
      DebrisStartOffsetEx(&debkeydata[*h], edpp_ptls[i].start_offset);
      {
        i32 id = *h;
        f32 sv = edpp_ptls[i].switch_variable;
        if (id != -1) {
          ((DebKeyView *)debkeydata)[id].switch_type = edpp_ptls[i].switch_type;
          ((DebKeyView *)debkeydata)[id].switch_id = edpp_ptls[i].switch_id;
          ((DebKeyView *)debkeydata)[id].switch_variable = sv;
        }
      }
      {
        f32 ro = edpp_ptls[i].reflection_offset;
        f32 rb = edpp_ptls[i].reflection_bounce;
        i16 rz = edpp_ptls[i].reflection_rotation_y;
        i32 id = *h;
        if (id != -1) {
          ((DebKeyView *)debkeydata)[id].refl_z =
              edpp_ptls[i].reflection_rotation_z;
          ((DebKeyView *)debkeydata)[id].refl_y = rz;
          ((DebKeyView *)debkeydata)[id].refl_offset = ro;
          ((DebKeyView *)debkeydata)[id].refl_bounce = rb;
        }
      }
      DebrisSetFacing(*h, edpp_ptls[i].facing_mode,
                      edpp_ptls[i].facing_rotation_x,
                      edpp_ptls[i].facing_rotation_y);
      if (*h != -1) {
        debkeydata[*h].render_group = edpp_ptls[i].render_group;
      }
      DebrisSetRoomID(*h, EdppPageScenes[edpp_ptls[i].page]);
    } else {
      *h = 99999;
    }
    g_unk00a0fa1c[edpp_ptls[i].page] = 1;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581590
void edppStartSingleEffect(i32 index) {
  if (edpp_ptls[index].instance_id != -1) {
    return;
  }
  AddDebrisEffect(&edpp_ptls[index].instance_id, edpp_ptls[index].effect_index,
                  edpp_ptls[index].position.x, edpp_ptls[index].position.y,
                  edpp_ptls[index].position.z);
  if (edpp_ptls[index].instance_id == -1) {
    return;
  }
  debkeydata[edpp_ptls[index].instance_id].runtime_created = 0;
  DebrisOrientation(edpp_ptls[index].instance_id, edpp_ptls[index].rotation_z,
                    edpp_ptls[index].rotation_y);
  DebrisEmitterOrientation(
      edpp_ptls[index].instance_id, edpp_ptls[index].emitter_rotation_z,
      edpp_ptls[index].emitter_rotation_y, edpp_ptls[index].emitter_rotation_x);
  DebrisStartOffsetEx(&debkeydata[edpp_ptls[index].instance_id],
                      edpp_ptls[index].start_offset);
  DebrisSetTrigger(edpp_ptls[index].instance_id, edpp_ptls[index].switch_type,
                   edpp_ptls[index].switch_id,
                   edpp_ptls[index].switch_variable);
  DebrisReflectionOrientation(
      edpp_ptls[index].instance_id, edpp_ptls[index].reflection_rotation_z,
      edpp_ptls[index].reflection_rotation_y,
      edpp_ptls[index].reflection_offset, edpp_ptls[index].reflection_bounce);
  DebrisSetFacing(edpp_ptls[index].instance_id, edpp_ptls[index].facing_mode,
                  edpp_ptls[index].facing_rotation_x,
                  edpp_ptls[index].facing_rotation_y);
  if (edpp_ptls[index].instance_id != -1) {
    debkeydata[edpp_ptls[index].instance_id].render_group =
        edpp_ptls[index].render_group;
  }
  DebrisSetRoomID(edpp_ptls[index].instance_id,
                  EdppPageScenes[edpp_ptls[index].page]);
  debkeydata[edpp_ptls[index].instance_id].orientation_flags =
      (u8)edpp_ptls[index].detail_levels;
}

#define EDPP_SHELVED 99999

void DebFreeInstantly(i32 *);

i32 LookupDebrisEffectPageIgnore(char *name, i32 page, i32 ignore);
void FUN_00581730(i32 a);

// FUNCTION: LEGOBATMAN 0x005818d0
void FUN_005818d0(i32 page) {
  for (i32 i = 0; i < 512; i++) {
    if (edpp_ptls[i].instance_id != -1 && edpp_ptls[i].page == (i8)page) {
      edpp_ptls[i].effect_index =
          LookupDebrisEffectPageIgnore(edpp_ptls[i].name, page, 0);
    }
  }
  g_unk00a0fa1c[(i8)page] = 1;
  FUN_00581730(-1);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581960
void edppPtlShelve(i32 index) {
  if (edpp_ptls[index].instance_id != -1 &&
      edpp_ptls[index].instance_id != EDPP_SHELVED) {
    DebFreeInstantly(&edpp_ptls[index].instance_id);
    edpp_ptls[index].instance_id = EDPP_SHELVED;
  }
}

extern i32 edpp_instances_used;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005819a0
void edppPtlDestroy(i32 index) {
  if (edpp_ptls[index].instance_id != -1) {
    if (edpp_ptls[index].instance_id != EDPP_SHELVED) {
      DebFreeInstantly(&edpp_ptls[index].instance_id);
    }
    --edpp_instances_used;
    edpp_ptls[index].instance_id = -1;
  }
}

void *TerrainInitEx(i32 level_num, void *buf, void *buf_end, i32 options,
                    char *path, void *gscn, i32 scene_id, u32 max_group_indices,
                    u32 max_groups, u32 max_platforms);

extern i32 g_unk009eae90;
extern i32 g_unk00a29558;
void FUN_0055dab0(void *effect);

struct Unk5819e0Eff {
  char pad0[0x11];
  i8 page;
};
extern i32 g_unk009e8954[8];
extern i32 g_unk009e89a8;
extern i32 EDPP_MAX_TYPES;

// FUNCTION: LEGOBATMAN 0x005819e0
void FUN_005819e0(i8 page) {
  g_unk00a0fa1c[page] = 0;
  g_unk009e8954[page] = 0;
  g_unk009e89a8 = 0;
  for (i32 i = 0; i < 8; i++) {
    if (g_unk009e8954[i] != 0) {
      g_unk009e89a8 = 1;
      break;
    }
  }
  for (i32 i = 0; i < 512; i++) {
    if (edpp_ptls[i].instance_id != -1 && edpp_ptls[i].instance_id != 99999) {
      if (edpp_ptls[i].page == page) {
        DebFreeInstantly(&edpp_ptls[i].instance_id);
        edpp_ptls[i].instance_id = 99999;
      } else if (edpp_ptls[i].effect_index > 0 &&
                 ((Unk5819e0Eff **)debtab)[edpp_ptls[i].effect_index] != 0 &&
                 ((Unk5819e0Eff **)debtab)[edpp_ptls[i].effect_index]->page ==
                     page) {
        DebFreeInstantly(&edpp_ptls[i].instance_id);
        edpp_instances_used--;
        edpp_ptls[i].instance_id = -1;
      }
    }
  }
  for (i32 e = 1; e < EDPP_MAX_TYPES; e++) {
    if (((Unk5819e0Eff **)debtab)[e] != 0 &&
        ((Unk5819e0Eff **)debtab)[e]->page == page) {
      for (i32 k = 0; k < g_unk00a28cb0; k++) {
        if (debkeydata[k].effect_index == e) {
          i32 key = k;
          DebFreeInstantly(&key);
        }
      }
      FUN_0055dab0(debtab[e]);
    }
  }
}

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

struct PageFreeLock {
  char pad0[0x13];
  char disabled;
  char pad14[0x428 - 0x14];
};
struct PageFreeEff {
  char pad0[0x11];
  i8 page;
  char pad12[0x2a8 - 0x12];
  i32 slot;
};
struct PageFreeKey {
  char pad0[0x182];
  i16 effect_index;
  char pad184[0x330 - 0x184];
};
extern i32 edpp_page_used[8];
extern i32 g_unk00a28cb4;
extern PageFreeEff **g_pf_debtab;
extern PageFreeLock *g_pf_lock;
extern PageFreeKey *g_pf_keys;
extern i32 g_unk009eaeec;
extern i32 *g_unk00a28cac;
extern i32 g_unk00a29550;

// FUNCTION: LEGOBATMAN 0x00581b20
void FUN_00581b20(i8 page) {
  i32 i;
  i32 k;
  i32 key;
  g_unk00a0fa1c[page] = 0;
  edpp_page_used[page] = 0;
  for (i = 0; i < 512; i++) {
    if (edpp_ptls[i].page == page && edpp_ptls[i].instance_id != -1) {
      if (edpp_ptls[i].instance_id != 99999) {
        DebFreeInstantly(&edpp_ptls[i].instance_id);
      }
      g_unk00a29550--;
      edpp_ptls[i].instance_id = -1;
    }
  }
  for (i = 1; i < g_unk00a28cb4; i++) {
    if (g_pf_debtab[i] != 0 && g_pf_debtab[i]->page == page) {
      if (g_pf_lock[i].disabled != 0) {
        do {
          Sleep(1);
        } while (g_pf_lock[i].disabled != 0);
      }
      g_pf_lock[i].disabled = 1;
      for (k = 0; k < g_unk00a28cb0; k++) {
        if (g_pf_keys[k].effect_index == i) {
          key = k;
          DebFreeInstantly(&key);
        }
      }
      FUN_0055dab0(g_pf_debtab[i]);
      if (g_pf_debtab[i]->slot != 0) {
        g_unk009eaeec--;
        g_unk00a28cac[g_unk009eaeec] = g_pf_debtab[i]->slot;
        g_pf_debtab[i]->slot = 0;
      }
      g_pf_debtab[i] = 0;
      g_unk00a29558--;
      g_pf_lock[i].disabled = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00581ca0
void FUN_00581ca0(i32 a) {
  if (edpp_ptls[g_unk009eae90].effect_index == a) {
    g_unk009eae90 = -1;
  }
  FUN_0055dab0(debtab[a]);
  i32 page = LookupDebrisEffectPageIgnore((char *)debtab[a], 1, a);
  for (i32 i = 0; i < 512; i++) {
    if (edpp_ptls[i].effect_index == a) {
      if (page == -1) {
        if (edpp_ptls[i].instance_id != page) {
          if (edpp_ptls[i].instance_id != EDPP_SHELVED) {
            DebFreeInstantly(&edpp_ptls[i].instance_id);
          }
          edpp_instances_used--;
          edpp_ptls[i].instance_id = -1;
        }
      } else {
        i32 id = edpp_ptls[i].instance_id;
        if (id != -1 && id != EDPP_SHELVED) {
          debkeydata[id].effect_index = (i16)page;
        }
        edpp_ptls[i].effect_index = page;
      }
    }
  }
  for (i32 i = 0; i < g_unk00a28cb0; i++) {
    if (debkeydata[i].effect_index == a) {
      if (page == -1) {
        i32 k = i;
        DebFreeInstantly(&k);
      } else {
        debkeydata[i].effect_index = (i16)page;
      }
    }
  }
  debtab[a] = 0;
  g_unk00a29558--;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581dd0
void *terraininit(i32 level_num, void *buffer, void *buffer_end, i32 options,
                  char *path, void *scene, i32 group) {
  return TerrainInitEx(level_num, buffer, buffer_end, options, path, scene,
                       group, 0x1000, 0xc00, 0x100);
}

void NewTerrainScaleYMask(NUVEC *, NUVEC *, u8 *, i32, f32, f32, f32, i32, i32,
                          i32);

struct TpPlatform {
  NUMTX previous_matrix; // 0x00
  NUMTX *scene_object;   // 0x40
  char pad44[0x6c - 0x44];
};
struct TpTerrain {
  char pad0[0x68];
  TpPlatform *platforms; // 0x68
  char pad6c[0x154 - 0x6c];
  i32 removed_platform_count; // 0x154
  i16 removed_platforms[1];   // 0x158
  char pad15a[0xa48c - 0x15a];
  i32 max_platforms; // 0xa48c
};
extern struct TERRAIN_SET *CurrentTerrain;
#define CT ((TpTerrain *)CurrentTerrain)
extern i32 curPickInst;
extern i32 curSphereter;
i32 DeletePlatinst(i32 index);

// STUB: LEGOBATMAN 0x00581e10
void TerrainPlatformOldUpdate(void) {
  i32 i;
  if (CurrentTerrain == NULL) {
    return;
  }
  i = 0;
  curPickInst = 0;
  for (; i < CT->removed_platform_count; ++i) {
    DeletePlatinst(CT->removed_platforms[i]);
  }
  CT->removed_platform_count = 0;
  i = 0;
  curSphereter = 0;
  for (; i < CT->max_platforms; ++i) {
    if (CT->platforms[i].scene_object != NULL) {
      CT->platforms[i].previous_matrix = *CT->platforms[i].scene_object;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583180
extern "C" void NewTerrainScaleY(NUVEC *position, NUVEC *movement,
                                 u8 *hit_flags, i32 object_index, f32 radius,
                                 f32 collision_radius, f32 object_scale,
                                 i32 embedded_retry, i32 scan_flags) {
  NewTerrainScaleYMask(position, movement, hit_flags, object_index, radius,
                       collision_radius, object_scale, embedded_retry,
                       scan_flags, 0);
}

i32 NewRayCastScaleYMask(NUVEC *, NUVEC *, f32, f32, i32, u32);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005831d0
extern "C" i32 NewRayCastScaleY(NUVEC *position, NUVEC *movement, f32 radius,
                                f32 scale_y, i32 scan_flags) {
  return NewRayCastScaleYMask(position, movement, radius, scale_y, scan_flags,
                              0);
}

struct Fse2Eff {
  char pad0[0x38];
  f32 clip_extent;
  f32 sound_range;
  f32 sound_range_override;
  char pad44[0x2f1 - 0x44];
  u8 time_group;
  char pad2f2[0x3e0 - 0x2f2];
  i32 sound_data[12];
};
struct Fse2Key {
  char pad0[0x184];
  u8 finite;
  char pad185[0x1d4 - 0x185];
  i32 finite_count;
  u16 emission_disabled;
  char pad1da[0x1e0 - 0x1da];
  f32 emission_time;
  f32 emission_end_time;
  char pad1e8[0x2f5 - 0x1e8];
  u8 process_collision_sound;
  char pad2f6[0x31c - 0x2f6];
  f32 cutoff_distance;
  f32 pad320;
  f32 emission_epoch;
  char pad328[0x330 - 0x328];
};
extern i32 debris_suspended;
extern i32 update_debris_enabled;
extern f32 globaltime;
extern f32 panelglobaltime;
extern void *g_unk_00a28c9c;
extern char *g_unk_00a28cc0;
void SetSfxBitOnByIndex(i32 index);
void PlaySfxByIdEx(i32 sfx, NUVEC *pos, f32 volume, f32 pitch);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void DebrisEmitterMomentum(i32 handle, f32 x, f32 y, f32 z);
void DebrisParticleMomentum(i32 handle, f32 x, f32 y, f32 z);

#define KEY(h) (((Fse2Key *)debkeydata)[h])
#define EFF(e) (((Fse2Eff **)debtab)[e])

// STUB: LEGOBATMAN 0x00583200
void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count) {
  i32 sound;
  f32 now;
  f32 offset;
  f32 range;
  f32 volume;
  if (!debris_suspended && update_debris_enabled) {
    f32 y;
    f32 emission_time;
    y = position->y;
    AddDebrisEffect(handle, effect, position->x, y, position->z);
    if (*handle == -1) {
      return;
    }
    KEY(*handle).finite_count = count;
    now = EFF(effect)->time_group == 4 ? panelglobaltime : globaltime;
    KEY(*handle).emission_disabled = 0;
    emission_time = KEY(*handle).emission_time;
    offset = emission_time - now;
    KEY(*handle).emission_time -= offset;
    KEY(*handle).emission_end_time -= offset;
    KEY(*handle).emission_epoch = KEY(*handle).pad320;
    KEY(*handle).finite = 1;
    KEY(*handle).cutoff_distance =
        g_unk_00a28c9c ? NuVecDist(position, (NUVEC *)g_unk_00a28c9c, NULL)
                       : 0.0f;
    if (KEY(*handle).process_collision_sound != 0) {
      volume = 0.0f;
      if (EFF(effect)->sound_range_override == 0.0f) {
        if (EFF(effect)->sound_range == 0.0f) {
          range = EFF(effect)->clip_extent;
        } else {
          range = EFF(effect)->sound_range;
        }
      } else {
        range = EFF(effect)->sound_range_override;
      }
      if (KEY(*handle).cutoff_distance < range) {
        for (sound = 0; sound < 4; ++sound) {
          if (EFF(effect)->sound_data[sound * 3] != -1 &&
              EFF(effect)->sound_data[sound * 3] != 0x270e) {
            SetSfxBitOnByIndex(EFF(effect)->sound_data[sound * 3]);
          }
        }
        volume = (range - KEY(*handle).cutoff_distance) / range;
      }
      if (KEY(*handle).cutoff_distance < range) {
        for (sound = 0; sound < 4; ++sound) {
          if (EFF(effect)->sound_data[sound * 3] != -1 &&
              EFF(effect)->sound_data[sound * 3] != 0x270e &&
              EFF(effect)->sound_data[sound * 3 + 1] == 1) {
            PlaySfxByIdEx(EFF(effect)->sound_data[sound * 3], position, volume,
                          1.0f);
          }
        }
      }
    }
    if (emitter_momentum != NULL) {
      DebrisEmitterMomentum(*handle, emitter_momentum->x, emitter_momentum->y,
                            emitter_momentum->z);
    }
    if (particle_momentum != NULL) {
      DebrisParticleMomentum(*handle, particle_momentum->x,
                             particle_momentum->y, particle_momentum->z);
    }
  }
}

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x005834f0
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, NUVEC *position,
                               i32 count) {
  AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
}

i32 CreateScaledEffect(i32 effect_index, f32 requested_scale);

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x00583520
void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position,
                                     NUVEC *orientation, NUVEC *momentum,
                                     i32 count, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddFiniteShotDebrisEffect2(key, scaled, position, orientation, momentum,
                               count);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583560
void AddFiniteShotDebrisEffectUserData(i32 *handle, i32 effect, NUVEC *position,
                                       i32 count, void *user_data) {
  AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
  if (*handle != -1) {
    debkeydata[*handle].user_data = user_data;
  }
}

extern struct TERRAIN_SET *CurrentTerrain;

extern i32 g_unk009e89a8;
extern i32 g_unk0095deb8, g_unk0095debc;
extern f32 g_unk0095dec0;
extern i32 g_unk00a28c6c, g_unk00a28c88;
extern f32 g_unk00a28c78, g_unk00a28c7c, g_unk00a28c80, g_unk00a28c84;
void FUN_0055e860(i32 a);
void FUN_0057e6a0(void);
void FUN_0057e960(void);
void FUN_005835b0(void);

struct Unk5835b0Eff {
  char pad0[0x2a8];
  i32 slot;
  f32 age;
  char pad2b0[0x2f1 - 0x2b0];
  u8 kind;
  char pad2f2[0x424 - 0x2f2];
  i32 f424;
};
#define DT ((Unk5835b0Eff **)debtab)
extern i32 g_unk0095e060, g_unk009eaeec, g_unk00a2958c, EDPP_MAX_TYPES;
extern i32 *g_unk00a28cac;
void FUN_00581ca0(i32 a);

// STUB: LEGOBATMAN 0x005835b0
void FUN_005835b0(void) {
  g_unk00a2958c++;
  if (g_unk00a2958c > 5) {
    i32 i = g_unk0095e060;
    Unk5835b0Eff *e0 = DT[i];
    g_unk00a2958c = 0;
    if (e0 != 0 && DT[i]->slot != 0) {
      f32 lim = DT[i]->kind == 4 ? g_unk00a28c7c : g_unk00a28c78;
      if (lim > DT[i]->age + 5.0) {
        g_unk009eaeec--;
        g_unk00a28cac[g_unk009eaeec] = DT[i]->slot;
        DT[i]->slot = 0;
        if (DT[i]->f424 != 0) {
          FUN_00581ca0(i);
          i = g_unk0095e060;
        }
      }
    }
    i++;
    g_unk0095e060 = i;
    if (i >= EDPP_MAX_TYPES) {
      g_unk0095e060 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005836a0
void FUN_005836a0(i32 a) {
  if (g_unk0095deb8 && g_unk0095debc && !g_unk00a28c6c) {
    g_unk00a28c7c += g_unk0095dec0;
    g_unk00a28c84 += g_unk0095dec0;
    FUN_0055e860(1);
    if (!a) {
      if (g_unk009e89a8) {
        FUN_00581730(0x10);
      }
      g_unk00a28c78 += g_unk0095dec0;
      g_unk00a28c88++;
      g_unk00a28c80 += g_unk0095dec0;
      FUN_005835b0();
      FUN_0057e6a0();
      DebrisProcessAllocation();
      FUN_0057e960();
      a = 0;
      FUN_0055e860(a);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583760
void NewTerrain(NUVEC *position, NUVEC *movement, u8 *hit_flags,
                i32 object_index, f32 radius, f32 collision_radius,
                i32 scan_flags) {
  if (CurrentTerrain != NULL) {
    NewTerrainScaleYMask(position, movement, hit_flags, object_index, radius,
                         collision_radius, 1.0f, 0, scan_flags, 0);
  }
}
