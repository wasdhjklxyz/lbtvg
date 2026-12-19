// gameapi/parts_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_types.h"
#include "gameapi_types.h"

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count);

#include "../nu2api/numath/numtx.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h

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

void edanimSoundPlace(i32 sound_index, NUVEC *position);

extern i32 edanim_sound_type;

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
extern DebEffectView **debtab;
struct PtEff {
  char pad0[0x38];
  f32 clip_extent;
  f32 sound_range;
  f32 sound_range_override;
  char pad44[0x3e0 - 0x44];
  i32 sound_data[12];
};
extern u8 debris_object_switches[];
extern NUVEC *Unk_a28c9c_camera;
void SetSfxBitOnByIndex(i32 index);
void PlaySfxByIdEx(i32 sfx, NUVEC *pos, f32 volume, f32 pitch);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

#include "../nu2api/numath/numtx_inline_unk.h"

struct DdChunk {            // size 0x64
  void *particle_chunk;     // 0x00
  struct DdEffect *effect;  // 0x04
  DEBRISKEY *key;           // 0x08
  NUMTX effect_orientation; // 0x0c
  NUVEC position;           // 0x4c
  char pad58[0x5c - 0x58];
  DdChunk *next; // 0x5c
  char pad60[4];
};
struct DdEffect {
  char name[16];
  u8 unused10;
  i8 unused11;
  u8 cutscene_only; // 0x12
  char pad13[0x2c - 0x13];
  u8 generator_type; // 0x2c
  char pad2d;
  i8 particle_type; // 0x2e
  char pad2f[0x38 - 0x2f];
  f32 clip_extent; // 0x38
  f32 sound_range; // 0x3c
  f32 pad40;
  f32 camera_cutoff_radius; // 0x44
  char pad48[0x140 - 0x48];
  f32 particle_parameter_a; // 0x140
  f32 particle_parameter_b; // 0x144
  char pad148[0x2a8 - 0x148];
  void *native_data;    // 0x2a8
  f32 last_render_time; // 0x2ac
  char pad2b0[0x2f3 - 0x2b0];
  u8 use_explicit_clip_box; // 0x2f3
  char pad2f4[0x2f8 - 0x2f4];
  NUVEC particle_box; // 0x2f8
  char pad304[0x3d0 - 0x304];
  i16 particle_keys[8]; // 0x3d0
  char pad3e0[0x412 - 0x3e0];
  u8 camera_facing; // 0x412
};
struct DdMaterial {
  char pad0[0x74];
  i16 texture_id;
};

extern i32 debris_suspended;
extern DdMaterial *DebMat[];
extern i16 debris_rt;
extern DdChunk *ParticleChunkRenderStack[];
extern i32 DebrisCutSceneMode;
extern i32 DebrisSuspendDrawObjectSwitch;
extern i32 freeDmaDebType;
extern i32 EDPP_MAX_DMADEBTYPES;
extern i32 *edbits_editor_enabled;
extern i32 edbits_editmode;
extern i32 g_renderingDebris;
extern f32 debris_render_scale;
extern f32 debris_render_global_time;
extern f32 debris_render_panel_time;
extern NUMTX xzfacingmtx;
extern NUVEC *Unk_a28c9c_camera;
void DebrisFreeOldestDmaDebTypeTable(void);
void FUN_006eea60(DdEffect *effect);
void DebrisDrawCalculateClipBoxes(DdEffect *, DEBRISKEY *);
i32 NuPortalClipTest(struct NUGSCN_s *, NUVEC *, f32, i16);
i32 FUN_006f2490(NUVEC *, NUVEC *, NUMTX *, f32, i32);
void NuMtxTranslate(NUMTX *matrix, NUVEC *translation);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
NUMTX *NuCameraGetAxes2(void);
void FUN_006ee540(NUMTX *);
void NuMtxPreScaleX(NUMTX *matrix, f32 scale_x);
void FUN_006fb1e0(void *, void *, DdMaterial *, f32, NUMTX *, i32, f32, f32,
                  f32, f32);
void NuRndrSetDebBox(NUVEC *);
void NuTimeBarSlotBegin(i32 bar, i32 slot, const char *name);
void NuTimeBarSlotEnd(i32 bar, i32 slot);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

// STUB: LEGOBATMAN 0x0057e1d0
void DebrisDraw(i32 unused, i32 pass) {
  DdChunk *chunk;
  NUMTX matrix;
  NUVEC position;
  i32 drawn = 0;
  if (debris_suspended != 0) {
    return;
  }
  NuTimeBarSlotBegin(0, 12, "deb");
  DebMat[7]->texture_id = debris_rt;
  for (chunk = ParticleChunkRenderStack[pass]; chunk != NULL;
       chunk = chunk->next) {
    DdEffect *effect;
    DEBRISKEY *key;
    f32 render_time;
    if (chunk->particle_chunk == NULL) {
      continue;
    }
    effect = chunk->effect;
    key = chunk->key;
    if (DebrisCutSceneMode != 0 && effect->cutscene_only != 0) {
      continue;
    }
    if (DebrisSuspendDrawObjectSwitch != -1 && key != NULL &&
        key->trigger_second == DebrisSuspendDrawObjectSwitch) {
      continue;
    }
    if (effect->native_data == NULL) {
      if (freeDmaDebType == EDPP_MAX_DMADEBTYPES) {
        DebrisFreeOldestDmaDebTypeTable();
      }
      FUN_006eea60(effect);
      if (effect->native_data == NULL) {
        continue;
      }
    }
    if (key != NULL) {
      i32 assigned = 0;
      i32 visible = 1;
      i32 i;
      for (i = 0; i < 8; ++i) {
        if (effect->particle_keys[i] != -1 &&
            &debkeydata[effect->particle_keys[i]] == key) {
          assigned = 1;
          break;
        }
      }
      if (!assigned && effect->sound_range > 0.0f &&
          effect->use_explicit_clip_box == 0 &&
          key->cutoff_distance > effect->sound_range) {
        visible = 0;
      }
      if (key->draw_enabled == 0) {
        visible = 0;
      }
      if (pass != 4 && visible && effect->generator_type == 0 &&
          effect->use_explicit_clip_box == 0 && !assigned) {
        NUVEC minimum;
        NUVEC maximum;
        if (key->clip_radius == 0.0f || *edbits_editor_enabled != 0) {
          DebrisDrawCalculateClipBoxes(effect, key);
        }
        if (edbits_editmode == 0 && key->gscene != NULL &&
            key->portal_room != -1) {
          if (NuPortalClipTest(key->gscene, &key->position, key->clip_radius,
                               key->portal_room) == 0) {
            visible = 0;
          }
        }
        minimum = key->clip_min;
        maximum = key->clip_max;
        if (FUN_006f2490(&minimum, &maximum, &key->clip_matrix, 0.0f, 0) == 0) {
          continue;
        }
      }
      if (!visible) {
        continue;
      }
      NuMtxCopyInline((f32 *)&matrix, (f32 *)&key->effect_orientation);
      position.x = key->position.x;
      position.y = key->position.y;
      position.z = key->position.z;
    } else {
      f32 distance = Unk_a28c9c_camera
                         ? NuVecDist(&chunk->position, Unk_a28c9c_camera, NULL)
                         : 0.0f;
      if (effect->sound_range > 0.0f && effect->use_explicit_clip_box == 0 &&
          distance > effect->sound_range) {
        continue;
      }
      matrix = chunk->effect_orientation;
      position.x = chunk->position.x;
      position.y = chunk->position.y;
      position.z = chunk->position.z;
    }
    drawn = 1;
    NuMtxTranslate(&matrix, &position);
    if (pass == 4) {
      NuMtxMulVU0(&matrix, &matrix, NuCameraGetAxes2());
      render_time = debris_render_panel_time;
      effect->last_render_time = panelglobaltime;
    } else {
      render_time = debris_render_global_time;
      effect->last_render_time = globaltime;
    }
    if (key != NULL && key->custom_facing != 0) {
      FUN_006ee540(&key->particle_orientation);
    } else if (effect->camera_facing != 0) {
      FUN_006ee540(&xzfacingmtx);
    } else {
      FUN_006ee540(NULL);
    }
    NuMtxPreScaleX(&matrix, debris_render_scale);
    if (effect->particle_type == 7) {
      FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                   DebMat[chunk->effect->particle_type], render_time, &matrix,
                   4, effect->particle_parameter_a,
                   effect->particle_parameter_b, effect->clip_extent,
                   effect->camera_cutoff_radius);
    } else if (effect->use_explicit_clip_box != 0) {
      NuRndrSetDebBox(&effect->particle_box);
      FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                   DebMat[chunk->effect->particle_type], render_time, &matrix,
                   6, effect->particle_parameter_a,
                   effect->particle_parameter_b, effect->clip_extent,
                   effect->camera_cutoff_radius);
    } else {
      FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                   DebMat[chunk->effect->particle_type], render_time, &matrix,
                   0, effect->particle_parameter_a,
                   effect->particle_parameter_b, effect->clip_extent,
                   effect->camera_cutoff_radius);
    }
  }
  if (drawn != 0) {
    g_renderingDebris = g_renderingDebris == 0;
  }
  NuTimeBarSlotEnd(0, 12);
}

// from saga gameapi/gameliball.cpp
// STUB: LEGOBATMAN 0x0057e6a0
void DebrisProcessTriggers(void) {
  i32 last_switch_change;
  PtEff *effect;
  DEBRISKEY *next;
  f32 shift;
  f32 range;
  f32 volume;
  DEBRISKEY *key;
  i32 i;
  i32 switch_changes[32][2];
  last_switch_change = -1;
  for (key = (DEBRISKEY *)debris_keystack; key != NULL; key = next) {
    next = key->previous;
    effect = ((PtEff **)debtab)[key->effect_index];
    switch (key->trigger_first) {
    case 1:
      if (key->finite == 2) {
        continue;
      }
      if (key->trigger_second != -1) {
        switch (debris_object_switches[key->trigger_second]) {
        case 0:
          key->finite = 0;
          break;
        case 1:
          key->finite = 1;
          break;
        case 2:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 3;
          key->finite = 2;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        case 3:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        case 4:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          key->finite = 2;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        }
      }
      if (key->finite != 2) {
        continue;
      }
      DebrisStartOffsetEx(key, 0.0f);
      key->emission_disabled = 0;
      shift = key->emission_time - globaltime;
      key->emission_time -= shift;
      key->emission_end_time -= shift;
      key->emission_epoch = globaltime;
      if (key->process_collision_sound == 0) {
        continue;
      }
      volume = 0.0f;
      key->cutoff_distance =
          Unk_a28c9c_camera ? NuVecDist(&key->position, Unk_a28c9c_camera, NULL)
                            : 0.0f;
      range = effect->sound_range_override == 0.0f
                  ? (effect->sound_range == 0.0f ? effect->clip_extent
                                                 : effect->sound_range)
                  : effect->sound_range_override;
      if (range > key->cutoff_distance) {
        for (i = 0; i < 4; ++i) {
          if (effect->sound_data[i * 3] != -1 &&
              effect->sound_data[i * 3] != 0x270e) {
            SetSfxBitOnByIndex(effect->sound_data[i * 3]);
          }
        }
        volume = (range - key->cutoff_distance) / range;
      }
      if (range > key->cutoff_distance) {
        for (i = 0; i < 4; ++i) {
          if (effect->sound_data[i * 3] != -1 &&
              effect->sound_data[i * 3] != 0x270e &&
              effect->sound_data[i * 3 + 1] == 1) {
            PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                          1.0f);
          }
        }
      }
      break;
    }
  }
  for (i = 0; i <= last_switch_change; ++i) {
    debris_object_switches[switch_changes[i][0]] = (u8)switch_changes[i][1];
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

#include "../nu2api/nu3d/nuspecial.h"
struct PortalRefOut;
struct RiaScene;
struct LpPlatform {
  char pad0[0x40];
  void *scene_object; // 0x40
  char pad44[6];
  i16 instance_index; // 0x4a
  char pad4c[8];
  f32 bounce_impulse;  // 0x54
  f32 bounce_offset;   // 0x58
  f32 bounce_velocity; // 0x5c
  f32 bounce_spring;   // 0x60
  f32 bounce_damping;  // 0x64
  char pad68[4];
};
struct LpTerrain {
  char pad0[0x68];
  LpPlatform *platforms; // 0x68
  char pad6c[0xa48c - 0x6c];
  i32 max_platforms; // 0xa48c
};
extern struct TERRAIN_SET *CurrentTerrain;
#define CurrentTerrain_x ((LpTerrain *)CurrentTerrain)
void Unk_00719c90(PortalRefOut *out, RiaScene *scene, i32 idx);
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
i32 NuGScnFindSpecialByName(char *name, struct NUGSCN_s *scene);
extern i32 edanim_params_used;
extern i32 edanim_next_param;
extern i32 edbits_anim_page;
extern i32 edanim_page_on[8];
extern RiaScene *edanim_page_scene[8];
extern void *edanim_page_terrain[8];
extern i32 edanim_nearest;
extern i32 edanim_nearest_param_id;
extern i32 edanim_particle_mode;
extern "C" void EdFileReadNuVec(NUVEC *out);
extern "C" i16 EdFileReadShort(void);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileSetReadWrongEndianess(i32 value);
extern "C" i32 EdFileClose(void);

static i32 EdAnimFindFreePage(void) {
  i32 i;
  for (i = 0; i < 8; ++i) {
    if (!edanim_page_on[i]) {
      return i;
    }
  }
  return -1;
}

static __inline i32 LpFindPlat(i32 instance) {
  i32 i;
  i32 found;
  if (instance == -1) {
    return -1;
  }
  found = -1;
  for (i = 0; i < CurrentTerrain_x->max_platforms; i++) {
    LpPlatform *platform = &CurrentTerrain_x->platforms[i];
    if (platform->scene_object != NULL &&
        platform->instance_index == instance) {
      found = i;
      break;
    }
  }
  return found;
}

// STUB: LEGOBATMAN 0x0057f450
i32 edanimLoadPage(char *path, struct NUGSCN_s *scene, void *terrain) {
  i32 page;
  i32 version;
  i32 count;
  i32 slot;
  i32 index;
  i32 item;
  i32 extra;
  i32 interval;
  i32 instance;
  f32 impulse;
  f32 spring;
  f32 damping;
  char name[20];
  char discarded_name[16];
  NUVEC discarded_position;
  nuhspecial_s special;
  i32 found;
  if (scene == NULL) {
    return -1;
  }
  page = EdAnimFindFreePage();
  if (page != -1) {
    EdFileSetMedia(1);
    if (EdFileOpen(path, 0)) {
      EdFileSetReadWrongEndianess(1);
      version = EdFileReadInt();
      if (version > 6) {
        EdFileSetReadWrongEndianess(0);
        EdFileClose();
        return -1;
      }
      count = EdFileReadInt();
      if (count + edanim_params_used > 64) {
        count = 64 - edanim_params_used;
      }
      slot = 0;
      for (index = 0; index < count; ++index) {
        while (AnimParams[slot].instance_id != -1 && slot < 64) {
          ++slot;
        }
        if (slot >= 64) {
          continue;
        }
        EdFileRead(name, 20);
        AnimParams[slot].instance_id = NuGScnFindSpecialByName(name, scene);
        AnimParams[slot].effect_count = EdFileReadInt();
        if (version >= 2) {
          AnimParams[slot].sound_count = EdFileReadInt();
        } else {
          AnimParams[slot].sound_count = 0;
        }
        AnimParams[slot].control_mode = EdFileReadInt();
        AnimParams[slot].control_switch = EdFileReadInt();
        AnimParams[slot].control_distance = EdFileReadFloat();
        AnimParams[slot].switch_delay = EdFileReadFloat();
        extra = 0;
        if (AnimParams[slot].effect_count > 8) {
          extra = 8 - AnimParams[slot].effect_count;
          AnimParams[slot].effect_count = 8;
        }
        for (item = 0; item < AnimParams[slot].effect_count; ++item) {
          EdFileRead(AnimParams[slot].effect_names[item], 16);
          AnimParams[slot].effect_ids[item] = -1;
          if (version < 5) {
            interval = EdFileReadInt();
            if (interval > 0) {
              AnimParams[slot].effect_intervals[item] = interval * 60;
            } else if (interval < 0) {
              AnimParams[slot].effect_intervals[item] = -60 / interval;
            } else {
              AnimParams[slot].effect_intervals[item] = 0;
            }
          } else {
            AnimParams[slot].effect_intervals[item] =
                version == 5 ? (i32)EdFileReadFloat() : EdFileReadInt();
          }
          AnimParams[slot].effect_flags[item] = EdFileReadInt();
          EdFileReadNuVec((NUVEC *)AnimParams[slot].effect_positions[item]);
          if (version >= 3) {
            AnimParams[slot].effect_angles[item] = EdFileReadShort();
            AnimParams[slot].effect_angle_ranges[item] = EdFileReadShort();
          } else {
            AnimParams[slot].effect_angles[item] = 0;
            AnimParams[slot].effect_angle_ranges[item] = 0;
          }
        }
        for (item = 0; item < extra; ++item) {
          EdFileRead(discarded_name, 16);
          EdFileReadInt();
          EdFileReadInt();
          EdFileReadNuVec(&discarded_position);
          if (version >= 3) {
            EdFileReadShort();
            EdFileReadShort();
          }
        }
        AnimParams[slot].previous_time = 0.99f;
        if (version >= 2) {
          extra = 0;
          if (AnimParams[slot].sound_count > 8) {
            extra = 8 - AnimParams[slot].sound_count;
            AnimParams[slot].sound_count = 8;
          }
          for (item = 0; item < AnimParams[slot].sound_count; ++item) {
            EdFileRead(AnimParams[slot].sound_names[item], 16);
            AnimParams[slot].sound_ids[item] = -1;
            AnimParams[slot].sound_flags[item] = EdFileReadInt();
            AnimParams[slot].sound_values[item] = EdFileReadFloat();
            EdFileReadNuVec(&AnimParams[slot].sound_positions[item]);
          }
          for (item = 0; item < extra; ++item) {
            EdFileRead(discarded_name, 16);
            EdFileReadInt();
            EdFileReadFloat();
            EdFileReadNuVec(&discarded_position);
          }
        }
        Unk_00719c90((PortalRefOut *)&special, (RiaScene *)scene,
                     AnimParams[slot].instance_id);
        instance = NuSpecialGetInstanceix(&special);
        AnimParams[slot].platform_id = LpFindPlat(instance);
        if (version >= 4) {
          AnimParams[slot].bounce_impulse = EdFileReadFloat();
          AnimParams[slot].bounce_spring = EdFileReadFloat();
          AnimParams[slot].bounce_damping = EdFileReadFloat();
        } else {
          AnimParams[slot].bounce_impulse = 0;
          AnimParams[slot].bounce_spring = 0;
          AnimParams[slot].bounce_damping = 0;
        }
        if (AnimParams[slot].platform_id != -1) {
          item = AnimParams[slot].platform_id;
          impulse = AnimParams[slot].bounce_impulse;
          spring = AnimParams[slot].bounce_spring;
          damping = AnimParams[slot].bounce_damping;
          if (item >= 0 && item < CurrentTerrain_x->max_platforms) {
            if (CurrentTerrain_x->platforms[item].bounce_impulse == 0.0f) {
              CurrentTerrain_x->platforms[item].bounce_offset = 0.0f;
              CurrentTerrain_x->platforms[item].bounce_velocity = 0.0f;
            }
            CurrentTerrain_x->platforms[item].bounce_impulse = impulse;
            CurrentTerrain_x->platforms[item].bounce_spring = spring;
            CurrentTerrain_x->platforms[item].bounce_damping = damping;
          }
        }
        AnimParams[slot].page = (i8)page;
        ++edanim_params_used;
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      g_unk009f78a0[page] = (i32)terrain;
      edanim_particle_mode = 0;
      g_unk009f78a0[page] = (i32)terrain;
      g_unk009f78a0[page] = (i32)terrain;
      edanim_next_param = count;
      edanim_page_scene[page] = (RiaScene *)scene;
      edanim_nearest = -1;
      edanim_nearest_param_id = -1;
      edanim_page_on[page] = 1;
      edbits_anim_page = page;
      edanim_particle_mode = 0;
      return page;
    }
  }
  return -1;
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

#include "../nu2api/nu3d/nuspecial.h"

struct PortalRefOut;
struct RiaScene;
void Unk_00719c90(PortalRefOut *out, RiaScene *scene, i32 idx);
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" void PlatInstBounce(i32 index, f32 impulse, f32 spring, f32 damping);
extern i32 edanim_params_used;
extern i32 edanim_next_param;
extern RiaScene *edbits_base_scene;
extern i32 edbits_anim_page;
extern i32 edanim_page_used[8];
extern i32 edanim_page_on[8];
extern RiaScene *edanim_page_scene[8];

// STUB: LEGOBATMAN 0x0057fac0
// does not compile yet: C2011: 'nuinstanim_s' : 'struct' type redefinition
#if 0
// from saga gameapi/gameliball.cpp
void edanimUpdateObjects(f32 elapsed) {
        NUINSTANIM *animation;
        nuhspecial_s special;
        f32 seconds;
        NUMTX orientation;
        i32 index;
        i32 particle_index;
        i32 sound_index;
        i32 play;
        seconds = NuVideoGetMode() == 3 ? elapsed / 50.0f : elapsed / 60.0f;
        for (index = 0; index < 64; ++index) {
            if (AnimParams[index].instance_id == -1 || edanim_page_on[AnimParams[index].page] == 0) {
                continue;
            }
            animation = NULL;
            if (edanim_page_scene[AnimParams[index].page] != NULL) {
                NuGScnGetSpecial(&special, edanim_page_scene[AnimParams[index].page], AnimParams[index].instance_id);
                animation = (NUINSTANIM *)NuSpecialGetInstAnim(&special);
                NuSpecialGetInstanceix(&special);
            }
            if (animation != NULL) {
                switch (AnimParams[index].control_mode) {
                    case EDANIM_CONTROL_SWITCH:
                        animation->flags &= ~NUINSTANIM_FLAG_PLAYING;
                        if (AnimParams[index].control_switch != -1 && debris_object_switches[AnimParams[index].control_switch] != 0) {
                            animation->flags |= NUINSTANIM_FLAG_PLAYING;
                        }
                        break;
                    case EDANIM_CONTROL_SWITCH_ONE_CYCLE:
                        animation->flags &= ~NUINSTANIM_FLAG_REPEATING;
                        if (AnimParams[index].control_switch != -1 && debris_object_switches[AnimParams[index].control_switch] != 0 &&
                            (animation->flags & NUINSTANIM_FLAG_PLAYING) == 0) {
                            animation->ltime = 1.0f;
                            animation->flags = (animation->flags & ~6U) | NUINSTANIM_FLAG_PLAYING;
                        }
                        break;
                    case EDANIM_CONTROL_SWITCH_CONTINUOUS:
                        animation->flags |= NUINSTANIM_FLAG_REPEATING;
                        if (AnimParams[index].control_switch != -1 && debris_object_switches[AnimParams[index].control_switch] != 0) {
                            animation->flags |= NUINSTANIM_FLAG_PLAYING;
                        }
                        break;
                    case EDANIM_CONTROL_PROXIMITY:
                        if (edanimPlayerAnimDistance(index) < AnimParams[index].control_distance) {
                            animation->flags |= NUINSTANIM_FLAG_PLAYING;
                        } else {
                            animation->flags &= ~NUINSTANIM_FLAG_PLAYING;
                        }
                        break;
                    case EDANIM_CONTROL_PROXIMITY_ONE_CYCLE:
                        animation->flags &= ~NUINSTANIM_FLAG_REPEATING;
                        if (edanimPlayerAnimDistance(index) < AnimParams[index].control_distance &&
                            (animation->flags & NUINSTANIM_FLAG_PLAYING) == 0) {
                            animation->ltime = 1.0f;
                            animation->flags = (animation->flags & ~6U) | NUINSTANIM_FLAG_PLAYING;
                        }
                        break;
                    case EDANIM_CONTROL_PROXIMITY_CONTINUOUS:
                        animation->flags |= NUINSTANIM_FLAG_REPEATING;
                        if (edanimPlayerAnimDistance(index) < AnimParams[index].control_distance) {
                            animation->flags |= NUINSTANIM_FLAG_PLAYING;
                        }
                        break;
                    case EDANIM_CONTROL_OVERRIDE_NO_ANIM:
                        animation->ltime = 1.0f;
                        animation->flags &= ~NUINSTANIM_FLAG_PLAYING;
                        break;
                    case EDANIM_CONTROL_OVERRIDE_PLAY:
                        animation->flags |= NUINSTANIM_FLAG_PLAYING;
                        break;
                    case EDANIM_CONTROL_OVERRIDE_PLAY_CONTINUOUS:
                        animation->flags |= NUINSTANIM_FLAG_PLAYING | NUINSTANIM_FLAG_REPEATING;
                        break;
                }
                if (index == edanim_nearest_param_id && (edanim_particle_mode != 0 || edanim_sound_mode != 0)) {
                    animation->ltime = 1.0f;
                }
            }
            if (NuSpecialGetVisibilityFn(&special) != 0) {
                for (particle_index = 0; particle_index < AnimParams[index].effect_count; ++particle_index) {
                    if (AnimParams[index].effect_ids[particle_index] != -1 &&
                        debtab[AnimParams[index].effect_ids[particle_index]] != NULL) {
                        if (AnimParams[index].effect_flags[particle_index] == 0 ||
                            (animation != NULL && (animation->flags & NUINSTANIM_FLAG_PLAYING) != 0)) {
                            NUMTX matrix;
                            NUVEC position;
                            NuMtxInvRSS(&matrix, NuSpecialGetMtx(&special));
                            NuMtxMul(&matrix, &matrix, NuSpecialGetDrawMtx(&special));
                            position = *(NUVEC *)AnimParams[index].effect_positions[particle_index];
                            NuVecMtxTransform(&position, &position, &matrix);
                            orientation = NuMtxSetIdentityTemplate;
                            NuMtxRotateZ(&orientation, AnimParams[index].effect_angles[particle_index]);
                            NuMtxRotateY(&orientation, AnimParams[index].effect_angle_ranges[particle_index]);
                            NuMtxMul(&matrix, &orientation, &matrix);
                            AddVariableShotDebrisEffectTimed3(AnimParams[index].effect_ids[particle_index], &position,
                                                              &APIObjectZeroMomentumPC, AnimParams[index].effect_intervals[particle_index],
                                                              seconds, &matrix, &NuMtxSetIdentityTemplate);
                        }
                    } else if (AnimParams[index].effect_names[particle_index][0] != 0) {
                        AnimParams[index].effect_ids[particle_index] =
                            LookupDebrisEffectPageIgnore(AnimParams[index].effect_names[particle_index], 0, 0);
                        if (AnimParams[index].effect_ids[particle_index] == -1) {
                            edanimParticleDestroy(index, particle_index);
                            --particle_index;
                        }
                    }
                }
                for (sound_index = 0; sound_index < AnimParams[index].sound_count; ++sound_index) {
                    if (AnimParams[index].sound_ids[sound_index] != -1) {
                        play = -1;
                        if (AnimParams[index].sound_flags[sound_index] == 1) {
                            if ((i32)((f64)EdAnimLocalFrameCount + (f64)elapsed) / (i32)AnimParams[index].sound_values[sound_index] >
                                EdAnimLocalFrameCount / (i32)AnimParams[index].sound_values[sound_index]) {
                                play = AnimParams[index].sound_ids[sound_index];
                            }
                        } else if (animation != NULL) {
                            if (animation->ltime >= AnimParams[index].sound_values[sound_index] &&
                                AnimParams[index].sound_values[sound_index] > AnimParams[index].previous_time) {
                                play = AnimParams[index].sound_ids[sound_index];
                            }
                            if ((animation->flags & 0x10) != 0 && animation->ltime <= AnimParams[index].sound_values[sound_index] &&
                                AnimParams[index].sound_values[sound_index] < EdAnimFabs(AnimParams[index].previous_time)) {
                                play = AnimParams[index].sound_ids[sound_index];
                            }
                        }
                        if (play != -1) {
                            NUMTX matrix;
                            NUVEC position;
                            NuMtxInvRSS(&matrix, NuSpecialGetMtx(&special));
                            NuMtxMul(&matrix, &matrix, NuSpecialGetDrawMtx(&special));
                            /* Uses the completed particle-loop index here. */
                            position = AnimParams[index].sound_positions[particle_index];
                            NuVecMtxTransform(&position, &position, &matrix);
                        }
                    } else if (AnimParams[index].sound_names[sound_index][0] != 0) {
                        AnimParams[index].sound_ids[sound_index] = -1;
                        edanimSoundDestroy(index, sound_index);
                        --sound_index;
                    }
                }
            }
            if (animation != NULL) {
                if ((animation->flags & 0x10) != 0) {
                    AnimParams[index].previous_time = -animation->ltime;
                } else {
                    AnimParams[index].previous_time = animation->ltime;
                }
            }
        }
        EdAnimLocalFrameCount += (i32)elapsed;
    }
#endif

// from saga-pc gameapi/gameliball.cpp
// STUB: LEGOBATMAN 0x00580130
i32 edanimParamCreate(i32 instance_id) {
  i32 start;
  i32 index;
  nuhspecial_s special;
  if (edanim_params_used != 64) {
    index = edanim_next_param;
    start = index;
    if (AnimParams[index].instance_id != -1) {
      do {
        if (++index > 64) {
          index = 0;
        }
        if (index == start) {
          break;
        }
      } while (AnimParams[index].instance_id != -1);
      edanim_next_param = index;
      if (index == start) {
        return -1;
      }
    }
    AnimParams[index].instance_id = instance_id;
    AnimParams[index].effect_count = 0;
    Unk_00719c90((PortalRefOut *)&special, edbits_base_scene, instance_id);
    AnimParams[edanim_next_param].platform_id =
        FindPlatInst(NuSpecialGetInstanceix(&special));
    AnimParams[edanim_next_param].bounce_impulse = 0.0f;
    AnimParams[edanim_next_param].bounce_spring = 0.0f;
    AnimParams[edanim_next_param].bounce_damping = 0.0f;
    if (AnimParams[edanim_next_param].platform_id != -1) {
      PlatInstBounce(AnimParams[edanim_next_param].platform_id,
                     AnimParams[edanim_next_param].bounce_impulse,
                     AnimParams[edanim_next_param].bounce_spring,
                     AnimParams[edanim_next_param].bounce_damping);
    }
    AnimParams[edanim_next_param].page = (i8)edbits_anim_page;
    edanim_page_used[edbits_anim_page] = 1;
    edanim_page_on[edbits_anim_page] = 1;
    if (!edanim_page_scene[edbits_anim_page]) {
      edanim_page_scene[edbits_anim_page] = edbits_base_scene;
    }
    index = edanim_next_param++;
    ++edanim_params_used;
    return index;
  }
  return -1;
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

void NuFadeObjInit(void);

void NuWindInit(void);

extern i32 edgra_units_used;

struct EdgraClumpView { // size 0x50
  i32 special_index;    // 0x00
  i32 element_count;    // 0x04
  NUVEC position;       // 0x08
  f32 size;             // 0x14
  f32 wind;             // 0x18
  i32 flags;            // 0x1c
  f32 bend_height;      // 0x20
  u8 page;              // 0x24
  u8 area_shape;        // 0x25
  u8 distribution;      // 0x26
  u8 kind;              // 0x27
  i32 seed;             // 0x28
  f32 min_model_size;   // 0x2c
  f32 max_model_size;   // 0x30
  i16 rotation_z;       // 0x34
  i16 rotation_y;       // 0x36
  f32 near_distance;    // 0x38
  f32 far_distance;     // 0x3c
  i16 individual_index; // 0x40
  u8 follow_terrain;    // 0x42
  u8 follow_slope;      // 0x43
  f32 terrain_offset;   // 0x44
  void *matrices;       // 0x48
  NUVEC *vector_buffer; // 0x4c
};
struct EdgraIndividualView { // size 0x20
  NUVEC position;            // 0x00
  f32 scale;                 // 0x0c
  i16 rotation_z;            // 0x10
  i16 rotation_y;            // 0x12
  u8 unknown_14[0xc];        // 0x14
};
extern EdgraClumpView *GrassClumps;
extern void *CurTerr;

struct FadeSource;
struct FadeMtx;
struct FadeGrpFull;
struct NuWSrc;
struct NuWMtx;
struct NuWNewGrp;
FadeGrpFull *NuFadeObjCreateMtx(FadeSource *source, FadeMtx *matrices,
                                i16 count, f32 near_distance, f32 far_distance,
                                i32 flags);
NuWNewGrp *NuWindCreateMtx(NuWSrc *source, NuWMtx *matrices, i16 count,
                           f32 value20, f32 value24, i32 flags,
                           f32 near_distance, f32 far_distance);
void FUN_00561840(i8 page, i32 arg);
extern void *edgra_page_terrain[8];

// from saga-pc gameapi/gameliball.cpp
// STUB: LEGOBATMAN 0x00580330
void edgraStartPage(i8 page) {
  i32 i;
  void *saved_terrain;
  nugscn_s *scene;
  nuhspecial_s special;
  if (!edgra_page_used[page] || !edgra_page_scene[page] ||
      edgra_page_on[page]) {
    return;
  }
  saved_terrain = CurTerr;
  CurTerr = edgra_page_terrain[page];
  if (!edgra_page_calculate_done[page]) {
    if (edgra_page_vectors_valid[page] == 0) {
      FUN_00561840(page, 1);
      edgra_page_vectors_valid[page] = 1;
    } else {
      FUN_00561840(page, 0);
    }
    edgra_page_calculate_done[page] = 1;
  }
  for (i = 0; i < EdgraMaxClumps; ++i) {
    if (GrassClumps[i].element_count && GrassClumps[i].page == (u8)page) {
      i32 count = GrassClumps[i].element_count;
      if (edgra_units_used + count > 0x3000) {
        count = 0x3000 - edgra_units_used;
      }
      if (count > 0) {
        scene = (nugscn_s *)edgra_page_scene[page];
        special.scene = scene;
        if (scene->display_list == NULL) {
          special.special = &scene->specials[GrassClumps[i].special_index];
          special.display_special = NULL;
        } else {
          special.special = NULL;
          special.display_special =
              &scene->display_list->specials[GrassClumps[i].special_index];
        }
        if (GrassClumps[i].kind == 2 || GrassClumps[i].kind == 3) {
          NuFadeObjCreateMtx((FadeSource *)&special,
                             (FadeMtx *)GrassClumps[i].matrices, (i16)count,
                             GrassClumps[i].near_distance,
                             GrassClumps[i].far_distance, GrassClumps[i].flags);
        } else {
          NuWindCreateMtx((NuWSrc *)&special, (NuWMtx *)GrassClumps[i].matrices,
                          (i16)count, GrassClumps[i].wind,
                          GrassClumps[i].bend_height, GrassClumps[i].flags,
                          GrassClumps[i].near_distance,
                          GrassClumps[i].far_distance);
        }
        edgra_units_used += count;
      }
    }
  }
  edgra_page_on[page] = 1;
  CurTerr = saved_terrain;
}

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

extern i32 edbits_editmode;
extern void *edgra_mtxbuffer;
extern void *edgra_vecbuffer;
extern void *edgra_free_vecbuffer;
extern f32 edgra_global_fadein;
extern f32 edgra_global_fadeout;
extern i32 edgra_last_clump_in_buffer;
extern i32 edgra_clumpthin;
extern i32 edgra_elementthin;
extern i32 EdgraMaxIndividualClumps;
extern i32 EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
extern EdgraIndividualView *IndGrassClumps;

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileSetReadWrongEndianess(i32 value);
extern "C" i32 EdFileReadInt(void);
extern "C" i32 EdFileClose(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
i32 edbitsFindSpecialByName(char *name, struct nugscn_s *scene);

static inline EdgraIndividualView *GetIndGrassClumpInline(i32 clump,
                                                          i32 element) {
  return &IndGrassClumps[clump * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                         element];
}

// STUB: LEGOBATMAN 0x00580690
i32 edgraLoadPage(char *path, struct nugscn_s *scene, void *terrain,
                  VARIPTR *buffer) {
  i32 page;
  i32 version;
  i32 clump_count;
  i32 matrix_count;
  i32 slot;
  i32 file_index;
  u32 matrix_base;
  u32 vector_cursor;
  page = -1;
  for (slot = 0; slot < 8; ++slot) {
    if (edgra_page_used[slot] == 0) {
      page = slot;
      break;
    }
  }
  if (page == -1) {
    return -1;
  }
  matrix_base = edbits_editmode == 1 && edgra_mtxbuffer != NULL
                    ? (u32)edgra_mtxbuffer
                    : buffer->addr;
  matrix_base = (matrix_base + 15) & ~15u;
  edgra_page_matrix_stack[page] = (void *)matrix_base;
  EdFileSetMedia(1);
  if (EdFileOpen(path, 0)) {
    EdFileSetReadWrongEndianess(1);
    version = EdFileReadInt();
    do {
      if (version < 1 || version > 9)
        break;
      {
        if (version >= 9) {
          edgra_global_fadein = EdFileReadFloat();
          edgra_global_fadeout = EdFileReadFloat();
        } else {
          edgra_global_fadein = 15.0f;
          edgra_global_fadeout = 25.0f;
        }
        clump_count = EdFileReadInt();
        if (clump_count + edgra_clumps_used > EdgraMaxClumps) {
          clump_count = EdgraMaxClumps - edgra_clumps_used;
        }
        matrix_count = version >= 8 ? EdFileReadInt() : 0x3000;
        vector_cursor = edbits_editmode == 1 && edgra_vecbuffer != NULL
                            ? (u32)edgra_vecbuffer
                            : matrix_base + matrix_count * 64;
        slot = 0;
        for (file_index = 0; file_index < clump_count; ++file_index) {
          EdgraClumpView *clump;
          char name[20];
          i32 skipped_individuals;
          i32 individual;
          i32 element;
          while (GrassClumps[slot].element_count != 0 &&
                 slot < EdgraMaxClumps) {
            ++slot;
          }
          clump = &GrassClumps[slot];
          EdFileRead(name, sizeof(name));
          clump->special_index = edbitsFindSpecialByName(name, scene);
          clump->element_count = EdFileReadInt();
          clump->position.x = EdFileReadFloat();
          clump->position.y = EdFileReadFloat();
          clump->position.z = EdFileReadFloat();
          clump->size = EdFileReadFloat();
          clump->wind = EdFileReadFloat();
          if (version >= 2) {
            clump->flags = EdFileReadInt();
          } else {
            clump->flags = 1;
          }
          if (version >= 3) {
            clump->bend_height = EdFileReadFloat();
          } else {
            clump->bend_height = 1.0f;
          }
          clump->page = (u8)page;
          if (version >= 5) {
            clump->area_shape = (u8)EdFileReadChar();
            clump->distribution = (u8)EdFileReadChar();
          } else {
            clump->area_shape = 1;
            clump->distribution = 1;
          }
          if (version >= 6) {
            clump->kind = (u8)EdFileReadChar();
          } else {
            clump->kind = 1;
          }
          if (version >= 4) {
            clump->seed = EdFileReadInt();
            clump->min_model_size = EdFileReadFloat();
            clump->max_model_size = EdFileReadFloat();
          } else {
            clump->seed = 0;
            clump->min_model_size = 0.2f;
            clump->max_model_size = 1.7625f;
          }
          if (version >= 5) {
            clump->rotation_z = EdFileReadShort();
            clump->rotation_y = EdFileReadShort();
          } else {
            clump->rotation_z = 0;
            clump->rotation_y = 0;
          }
          if (version >= 6) {
            clump->near_distance = EdFileReadFloat();
            clump->far_distance = EdFileReadFloat();
          } else {
            clump->near_distance = 15.0f;
            clump->far_distance = 25.0f;
          }
          if (version >= 7) {
            clump->follow_terrain = (u8)EdFileReadChar();
            clump->follow_slope = (u8)EdFileReadChar();
            clump->terrain_offset = EdFileReadFloat();
          } else if (clump->kind == 1) {
            clump->follow_terrain = 0;
            clump->terrain_offset = 0.0f;
            clump->follow_slope = 0;
            clump->far_distance = clump->near_distance = 20.0f;
          } else if (clump->kind == 2) {
            clump->follow_terrain = 1;
            clump->follow_slope = 1;
            clump->terrain_offset = 0.05f;
          } else if (clump->kind == 3) {
            clump->follow_terrain = 0;
            clump->follow_slope = 0;
            clump->terrain_offset = 0.0f;
          }
          if (version >= 6 && clump->kind == 3) {
            individual = 0;
            skipped_individuals = 0;
            if (edgra_ind_clumps_used == EdgraMaxIndividualClumps) {
              skipped_individuals = clump->element_count;
              clump->element_count = 0;
            } else {
              while (IndGrassClumpsUsed[individual] != 0) {
                ++individual;
              }
              clump->individual_index = (i16)individual;
              IndGrassClumpsUsed[individual] = 1;
              if (clump->element_count > EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP) {
                skipped_individuals =
                    clump->element_count - EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
                clump->element_count = EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
              }
              for (element = 0; element < clump->element_count; ++element) {
                GetIndGrassClumpInline(individual, element)->position.x =
                    EdFileReadFloat();
                GetIndGrassClumpInline(individual, element)->position.y =
                    EdFileReadFloat();
                GetIndGrassClumpInline(individual, element)->position.z =
                    EdFileReadFloat();
                GetIndGrassClumpInline(individual, element)->scale =
                    EdFileReadFloat();
                GetIndGrassClumpInline(individual, element)->rotation_z =
                    EdFileReadShort();
                GetIndGrassClumpInline(individual, element)->rotation_y =
                    EdFileReadShort();
              }
            }
            for (element = 0; element < skipped_individuals; ++element) {
              EdFileReadFloat();
              EdFileReadFloat();
              EdFileReadFloat();
              EdFileReadFloat();
              EdFileReadShort();
              EdFileReadShort();
            }
          }
          clump->vector_buffer = (NUVEC *)vector_cursor;
          if (version >= 8) {
            edgra_page_vectors_valid[page] = 1;
            for (element = 0; element < clump->element_count; ++element) {
              clump->vector_buffer[element].x = EdFileReadFloat();
              clump->vector_buffer[element].y = EdFileReadFloat();
              clump->vector_buffer[element].z = EdFileReadFloat();
            }
          } else {
            edgra_page_vectors_valid[page] = 0;
          }
          if (clump->element_count < 4) {
            clump->element_count = 4;
          }
          if (clump->special_index == -1) {
            clump->element_count = 0;
          }
          if (file_index % edgra_clumpthin != 0 && edbits_editmode == 0) {
            clump->element_count = 0;
          } else if (edgra_elementthin != 1 && edbits_editmode == 0) {
            clump->element_count =
                (edgra_elementthin - 1 + clump->element_count) /
                edgra_elementthin;
          }
          if (clump->element_count > 0) {
            ++edgra_clumps_used;
            vector_cursor += clump->element_count * sizeof(NUVEC);
            edgra_last_clump_in_buffer = slot;
            edgra_free_vecbuffer = (void *)vector_cursor;
          }
        }
        EdFileSetReadWrongEndianess(0);
        EdFileClose();
        {
          void *saved_terrain = CurTerr;
          if (edgra_page_vectors_valid[page]) {
            CurTerr = terrain;
            FUN_00561840(page, 0);
            CurTerr = saved_terrain;
          }
        }
        if (edbits_editmode != 1 || edgra_vecbuffer == NULL) {
          buffer->addr = vector_cursor;
        }
        return page;
      }
    } while (0);
    EdFileSetReadWrongEndianess(0);
    EdFileClose();
    return -1;
  }
  return -1;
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
  i32 j;
  if (CurrentTerrain == NULL) {
    return;
  }
  i = 0;
  curPickInst = 0;
  for (; i < CT->removed_platform_count; ++i) {
    DeletePlatinst(CT->removed_platforms[i]);
  }
  CT->removed_platform_count = 0;
  j = 0;
  curSphereter = 0;
  for (; j < CT->max_platforms; ++j) {
    if (CT->platforms[j].scene_object != NULL) {
      CT->platforms[j].previous_matrix = *CT->platforms[j].scene_object;
    }
  }
}

// STUB: LEGOBATMAN 0x00581ec0
// does not compile yet: C2146: syntax error : missing ';' before identifier
// 'scan_words'
#if 0
// from saga gameapi/gameliball.cpp
i32 PlatformChecks(i32 count, NUVEC *movement) {
        TerrainQuery_s *old_query = TerI;
        if (old_query->scan_list == NULL || *static_cast<i16 *>(old_query->scan_list) == 0 || CurTrackInfo == NULL ||
            CurTrackInfo->platform_contact_state == 0 || TerConTol == 0.0f) {
            return count;
        }
        TerrainQuery_s *query = static_cast<TerrainQuery_s *>(NuScratchAlloc32(sizeof(TerrainQuery_s)));
        i16 *input = static_cast<i16 *>(old_query->scan_list);
        TerI = query;
        i16 *output = reinterpret_cast<i16 *>(TerI->scan_list_storage);
        while (*input > 0) {
            output[0] = input[0];
            i32 remaining = input[0];
            output[1] = input[1];
            output += 2;
            input += 2;
            for (; remaining > 0; --remaining) {
                *output++ = *input++;
                *output++ = *input++;
            }
        }
        output[0] = 0;
        output[1] = 0;
        TerI->collision_radius = old_query->collision_radius;
        TerI->object_scale = old_query->object_scale;
        TerI->inverse_object_scale_sq = old_query->inverse_object_scale_sq;
        TerI->inverse_collision_radius = old_query->inverse_collision_radius;
        TerI->separation_epsilon = old_query->separation_epsilon;
        TerI->inverse_object_scale = old_query->inverse_object_scale;
        TerI->compare_epsilon = old_query->compare_epsilon;
        TerI->collision_radius_sq = old_query->collision_radius_sq;
        TerI->object_scale_sq = old_query->object_scale_sq;
        TerI->platform_position = old_query->position;
        if (CurTrackInfo != NULL && (CurTrackInfo->flags & TERRAIN_TRACK_FLAG_CONNECTED)) {
            TERRAIN_PLATFORM *platform = &CurrentTerrain->platforms[CurTrackInfo->platform_index];
            if (platform->flags & TERRAIN_PLATFORM_FLAG_ROTATING) {
                NuMtxInvRSS(&tertempmat, reinterpret_cast<NUMTX *>(platform));
                tertempvec4.x = old_query->position.x - CurrentTerrain->platforms[CurTrackInfo->platform_index].previous_matrix.m30;
                tertempvec4.y = (old_query->position.y - TerI->collision_radius) * TerI->object_scale -
                                CurrentTerrain->platforms[CurTrackInfo->platform_index].previous_matrix.m31;
                tertempvec4.z = old_query->position.z - CurrentTerrain->platforms[CurTrackInfo->platform_index].previous_matrix.m32;
                tertempvec4.w = 1.0f;
                NuVec4MtxTransformVU0(&tertempvec4, &tertempvec4, &tertempmat);
                NuVec4MtxTransformVU0(&tertempvec4, &tertempvec4, CurrentTerrain->platforms[CurTrackInfo->platform_index].scene_object);
                TerI->platform_position.x = tertempvec4.x;
                TerI->platform_position.y = TerI->inverse_object_scale * tertempvec4.y + TerI->collision_radius;
                TerI->platform_position.z = tertempvec4.z;
            } else {
                TerI->platform_position.x += CurrentTerrain->platforms[CurTrackInfo->platform_index].scene_object->m30 -
                                             CurrentTerrain->platforms[CurTrackInfo->platform_index].previous_matrix.m30;
                TerI->platform_position.y += (CurrentTerrain->platforms[CurTrackInfo->platform_index].scene_object->m31 -
                                              CurrentTerrain->platforms[CurTrackInfo->platform_index].previous_matrix.m31) *
                                             old_query->inverse_object_scale;
                TerI->platform_position.z += CurrentTerrain->platforms[CurTrackInfo->platform_index].scene_object->m32 -
                                             CurrentTerrain->platforms[CurTrackInfo->platform_index].previous_matrix.m32;
            }
        }
        TerI->platform_normal = TerI->platform_position;
        TerI->movement.x = 0.0f;
        TerI->movement.z = 0.0f;
        TerI->position = TerI->platform_position;
        const f32 tolerance = TerConTol;
        TerI->position.y += tolerance;
        TerI->movement.y = tolerance * -2.0;
        DerotateMovementVector();
        f32 saved_epsilon = TerI->separation_epsilon;
        TerI->separation_epsilon = 0.0f;
        HitTerrain();
        StorePlatImpact();
        TerI->separation_epsilon = saved_epsilon;
        TerrainImpactNorm();
        u8 flags[2];
        TerrainImpactPlatform(flags);
        if (TerI->hit_type != 0) {
            ShadNorm = TerI->impact_normal;
        }
        TerI->platform_position.y = TerI->position.y - TerI->collision_radius;
        TerI = old_query;
        if (query->hit_type == 0 ||
            DebrisFabs(query->platform_normal.y - query->platform_position.y - old_query->collision_radius) > TerConTol * 0.5 ||
            query->movement_normal.y < 0.707f) {
            NuScratchRelease();
            return count;
        }
        {
            TERRAIN_GROUP *group = &CurrentTerrain->groups[query->terrain_group_index];
            i32 platform_index = group->scene_index;
            if (movement->y > TerConTol * 0.5) {
                TERRAIN_PLATFORM *platform = &CurrentTerrain->platforms[platform_index];
                if (movement->y > TerConTol * 0.5 + platform->scene_object->m31 - platform->previous_matrix.m31) {
                    NuScratchRelease();
                    TerI = old_query;
                    return count;
                }
            }
            if (query->movement_normal.y >= 0.707f && query->terrain_group_index >= 0 && group->chunk_type == 1) {
                CurrentTerrain->platforms[group->scene_index].flags |= TERRAIN_PLATFORM_FLAG_COLLIDED;
            }
            old_query->platform_position.x = query->platform_position.x;
            if (CurrentTerrain->platforms[CurTrackInfo->platform_index].flags & TERRAIN_PLATFORM_FLAG_ROTATING) {
                old_query->platform_position.y = old_query->collision_radius + query->platform_position.y;
            } else {
                old_query->platform_position.y = old_query->collision_radius + query->platform_position.y + (f64)0.0025f;
            }
            const f32 platform_z = query->platform_position.z;
            old_query->platform_position.z = platform_z;
            NUVEC direction;
            direction.x = old_query->platform_position.x - old_query->position.x;
            direction.y = old_query->platform_position.y - old_query->position.y;
            direction.z = platform_z - old_query->position.z;
            f32 distance = NuFsqrt(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
            direction.x = TerrainDivideNonzeroPC(direction.x, distance);
            direction.y = TerrainDivideNonzeroPC(direction.y, distance);
            direction.z = TerrainDivideNonzeroPC(direction.z, distance);
            NUVEC previous_position = TerI->position;
            i32 clear = TerrainPlatformMoveCheck(&TerI->platform_position, &TerI->platform_normal, platform_index, 1, 0);
            if (TerI->hit_type != 0 && TerI->terrain_group_index >= 0) {
                TERRAIN_GROUP *hit_group = &CurrentTerrain->groups[TerI->terrain_group_index];
                if (hit_group->chunk_type == 1) {
                    CurTrackInfo->platform_index = hit_group->scene_index;
                }
                if (TerI->platform_normal.y * direction.y + TerI->platform_normal.x * direction.x + TerI->platform_normal.z * direction.z <
                    TerrainOpposingContactThreshold) {
                    clear = 1;
                }
            }
            --count;
            if (clear == 0) {
                if (count > 0) {
                    const f32 travelled = (TerI->position.x - previous_position.x) * direction.x +
                                          (TerI->position.y - previous_position.y) * direction.y +
                                          (TerI->position.z - previous_position.z) * direction.z;
                    if (distance > travelled && FullDeflectTest(&TerI->platform_normal, &direction, &TerI->platform_position)) {
                        const f32 dot = TerI->platform_position.y * direction.y + TerI->platform_position.x * direction.x +
                                        TerI->platform_position.z * direction.z;
                        if (dot > 0.0f) {
                            const f32 fraction = (distance - travelled) / dot;
                            if (fraction < (f64)0.8f) {
                                TerI->platform_position.x = TerI->platform_position.x * fraction + TerI->position.x;
                                TerI->platform_position.y = TerI->platform_position.y * fraction + TerI->position.y;
                                TerI->platform_position.z = TerI->platform_position.z * fraction + TerI->position.z;
                            }
                        }
                    }
                }
            } else {
                TerrPoly = query->surface;
                TerI->position = TerI->platform_position;
                if (movement->y < 0.0f) {
                    FullDeflect(&ShadNorm, &TerI->movement, &TerI->movement);
                    FullDeflect(&ShadNorm, movement, movement);
                } else {
                    TerI->movement.y *= (f64)0.75f;
                }
                TerI->hit_flags[1] = 1;
                PlatformConnect(reinterpret_cast<char *>(old_query->hit_flags), &old_query->movement, movement,
                                CurrentTerrain->groups[query->terrain_group_index].scene_index);
            }
            NuScratchRelease();
            TerI = old_query;
            return count;
        }
    }
#endif

// STUB: LEGOBATMAN 0x005829c0
// does not compile yet: C2146: syntax error : missing ';' before identifier
// 'scan_words'
#if 0
// from saga gameapi/gameliball.cpp
extern "C" void NewTerrainScaleYMask(NUVEC *position, NUVEC *movement, u8 *hit_flags, i32 object_index, f32 radius, f32 collision_radius,
                                     f32 object_scale, i32 embedded_retry, i32 scan_flags, i32 terrain_mask) {
    TerrPolyInfo.material[0] = 0;
    TerrPolyInfo.material[1] = 0;
    TerrPolyInfo.flags = 0;
    TerrPolyInfo.normal_flags = 0;
    TerrImpact = 0;
    plathitid = -1;
    TerrPolyObj = -1;
    TerrPoly = 0;
    TerrWallInfo = 0;
    PlatCrush = 0;
    terrhitflags = 0;
    castnum = -1;

    if (CurrentTerrain == NULL) {
        TerImpactData = 0;
        return;
    }

    TerrLastImpact.hit_type = 0.0f;
    CurTrackInfo = ScanTerrId(hit_flags);
    TerrOverRideScan = 0;

    TerI = static_cast<TerrainQuery_s *>(NuScratchAlloc32(sizeof(TerrainQuery_s)));
    TerI->object_scale = object_scale;
    TerI->object_scale_sq = object_scale * object_scale;
    f32 inverse = TerrainDivideNonzeroPC(1.0f, object_scale);
    TerI->inverse_object_scale = inverse;
    TerI->inverse_object_scale_sq = inverse * inverse;
    TerI->collision_radius = collision_radius;
    inverse = TerrainDivideNonzeroPC(1.0f, collision_radius);
    TerI->inverse_collision_radius = inverse;
    TerI->collision_radius_sq = collision_radius * collision_radius;
    castnum = -1;

    TERRAIN_FLOAT_BITS value;
    value.value = position->x;
    TerI->position.x = value.value;
    TerI->start_position.x = value.value;
    value.value = collision_radius * object_scale + position->y;
    TerI->position.y = value.value;
    TerI->start_position.y = value.value;
    value.value = position->z;
    TerI->position.z = value.value;
    TerI->start_position.z = value.value;
    value.value = movement->x;
    TerI->movement.x = value.value;
    TerI->start_movement.x = value.value;
    value.value = movement->y;
    TerI->movement.y = value.value;
    TerI->start_movement.y = value.value;
    value.value = movement->z;
    TerI->movement.z = value.value;
    TerI->start_movement.z = value.value;
    TerI->flags &= ~1u;
    TerI->radius = radius;
    TerI->separation_epsilon = 0.005f;
    TerI->object_index = static_cast<i16>(object_index);
    TerI->hit_flags = hit_flags;
    TerI->compare_epsilon = 0.000005f;
    TerI->scan_result = 0;
    ScanTerrain(1, terrain_mask, scan_flags != 0 ? 0x40 : 0);

    if (hit_flags[1] != 0) {
        f32 absolute_x;
        NU_FABS_STORE(absolute_x, movement->x);
        if (absolute_x < radius) {
            f32 absolute_y;
            NU_FABS_STORE(absolute_y, movement->y);
            if (absolute_y < radius) {
                f32 absolute_z;
                NU_FABS_STORE(absolute_z, movement->z);
                if (absolute_z < radius && platinrange == 0) {
                    NuScratchRelease();
                    terrhitflags |= 2;
                    ShadNorm.x = 0.0f;
                    ShadNorm.y = 1.0f;
                    ShadNorm.z = 0.0f;
                    TerrShapeAdjCnt = 0;
                    TerImpactData = 0;
                    return;
                }
            }
        }
    }

    TerI->position.y = TerI->inverse_object_scale * TerI->position.y;
    TerI->movement.y = TerI->inverse_object_scale * TerI->movement.y;
    hit_flags[0] = 0;
    hit_flags[1] = 0;

    i32 resolved;
    i32 scan_count = PlatformChecks(6, movement);
    do {
        DerotateMovementVector();
        HitTerrain();
        TerrainImpactNorm();
        StorePlatImpact();

        resolved = 0;
        if (TerI->hit_type > TERRAIN_HIT_TYPE_SECOND_NORMAL && TerI->terrain_group_index != -1 &&
            CurrentTerrain->groups[TerI->terrain_group_index].chunk_type == TERRAIN_CHUNK_GROUP_SECONDARY) {
            --scan_count;
            NewTerrStoreAnyInfo();
            NUVEC before = TerI->position;
            i32 embedded = TerrainPlatformEmbedded(movement);
            if (embedded == 0 && (before.x != TerI->position.x || before.y != TerI->position.y || before.z != TerI->position.z)) {
                resolved = 1;
            }
        }

        if (resolved == 0) {
            --scan_count;
            if (TerI->hit_type != TERRAIN_HIT_TYPE_NONE && TerI->terrain_group_index >= 0) {
                ShadNorm = TerI->impact_normal;

                TERRAIN_POLYGON_INFO *surface = TerI->surface;
                f32 wall_limit;
                if (surface != NULL) {
                    wall_limit = surface->normals[0].y * TerI->movement_normal.y + surface->normals[0].x * TerI->movement_normal.x +
                                 surface->normals[0].z * TerI->movement_normal.z;
                } else {
                    wall_limit = 0.707f;
                }

                TERRAIN_GROUP *group = &CurrentTerrain->groups[TerI->terrain_group_index];
                if (group->chunk_type == TERRAIN_CHUNK_GROUP_SECONDARY) {
                    wall_limit =
                        (TerI->hit_type & TERRAIN_HIT_TYPE_CLASS_MASK) > TERRAIN_HIT_TYPE_FACE && (f64)0.95f > wall_limit ? 0.98f : 0.707f;
                } else {
                    wall_limit = TerI->shape_adjusted != 0 ? 1.1f : -1.1f;
                }

                if (wallover != 0.0f) {
                    wall_limit = wallover;
                }
                if ((TerI->hit_type & TERRAIN_HIT_TYPE_CLASS_MASK) != TERRAIN_HIT_TYPE_FACE) {
                    wall_limit = 0.707f;
                }
                if (surface != NULL && TerI->terrain_group_index >= 0 &&
                    (surface->normal_flags & TERRAIN_SURFACE_CLASS_MASK) == TERRAIN_SURFACE_CLASS_WALL_OVERRIDE) {
                    TerI->position.x += TerI->movement_normal.x * (f64)0.001f;
                    TerI->position.z += TerI->movement_normal.z * (f64)0.001f;
                    wall_limit = 1.1f;
                }

                if (TerI->impact_normal.y >= wall_limit && group->chunk_type == TERRAIN_CHUNK_GROUP_SECONDARY) {
                    CurrentTerrain->platforms[group->scene_index].flags |= TERRAIN_PLATFORM_FLAG_COLLIDED;
                }
            }

            if (TerrShapeAdjCnt != 0) {
                if (TerrShapeSideStep(position, movement, hit_flags) != 0) {
                    TerrainImpact(position, movement, hit_flags);
                }
            } else {
                TerrainImpact(position, movement, hit_flags);
            }

            TerrLastImpact.position.x = TerI->position.x - TerI->movement_normal.x * TerI->collision_radius;
            TerrLastImpact.position.y = (TerI->position.y - TerI->movement_normal.y * TerI->collision_radius) * TerI->object_scale;
            TerrLastImpact.position.z = TerI->position.z - TerI->movement_normal.z * TerI->collision_radius;
            TerrLastImpact.hit_type = static_cast<f32>(static_cast<i32>(TerI->hit_type));
        }

        if (TerI->hit_type != TERRAIN_HIT_TYPE_NONE) {
            TerrImpact = TerI->surface == NULL ? 2 : 1;
            TerrImpactPos.x = TerI->position.x - TerI->movement_normal.x * TerI->collision_radius;
            TerrImpactPos.y = (TerI->position.y - TerI->movement_normal.y * TerI->collision_radius) * TerI->object_scale;
            TerrImpactPos.z = TerI->position.z - TerI->movement_normal.z * TerI->collision_radius;
            TerrImpactNormal = TerI->impact_normal;
        }
    } while (TerI->hit_type != TERRAIN_HIT_TYPE_NONE && scan_count > 0 &&
             TerI->movement_normal.y * TerI->movement_normal.y + TerI->movement_normal.x * TerI->movement_normal.x +
                     TerI->movement_normal.z * TerI->movement_normal.z <=
                 1.5);

    if (TerI->hit_type != TERRAIN_HIT_TYPE_NONE) {
        position->x = TerI->position.x;
        position->y = TerI->position.y * TerI->object_scale - TerI->collision_radius * TerI->object_scale;
        position->z = TerI->position.z;
    } else if (scan_count > 3 && hit_flags[0] == 0 && hit_flags[1] == 0 && embedded_retry != 0) {
        TerI->position.x = position->x;
        TerI->position.y = TerI->inverse_object_scale * position->y + TerI->collision_radius + (f64)0.003f;
        TerI->position.z = position->z;
        TerI->movement.x = 0.0f;
        TerI->movement.y = -0.007f;
        TerI->movement.z = 0.0f;
        DerotateMovementVector();
        HitTerrain();
        if (TerI->hit_type != TERRAIN_HIT_TYPE_NONE &&
            (TerI->terrain_group_index < 0 ||
             (TerI->surface->normal_flags & TERRAIN_SURFACE_CLASS_MASK) != TERRAIN_SURFACE_CLASS_WALL_OVERRIDE)) {
            TerrainImpactNorm();
            ShadNorm = TerI->impact_normal;
            TerI->start_movement.x = movement->x;
            TerI->start_movement.y = movement->y;
            TerI->start_movement.z = movement->z;
            TerrainImpact(position, movement, hit_flags);
            position->x = TerI->position.x;
            position->y = TerI->position.y * TerI->object_scale - TerI->collision_radius * TerI->object_scale;
            position->z = TerI->position.z;
            movement->x = TerI->start_movement.x;
            movement->y = TerI->start_movement.y;
            movement->z = TerI->start_movement.z;
        }
    }

    NuScratchRelease();
    TerrShapeAdjCnt = 0;
    TerImpactData = 0;
}
#endif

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

// FUNCTION: LEGOBATMAN 0x005835b0
void FUN_005835b0(void) {
  g_unk00a2958c++;
  if (g_unk00a2958c > 5) {
    i32 i = g_unk0095e060;
    if ((DT[i] != 0 ? (g_unk00a2958c = 0, 1) : (g_unk00a2958c = 0, 0)) &&
        DT[i]->slot != 0) {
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
