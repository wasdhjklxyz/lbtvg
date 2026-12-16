// gameapi/sfx_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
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
extern i32 g_unk00a28cb0;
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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057af30
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name,
                 i32 chunk_count, i32 key_count, i32 effect_count) {
  DebrisSetup2(buffer, buffer_end, buffer, buffer_end, texture_name,
               chunk_count, 0x20, key_count, effect_count);
}

struct DEBRISKEY {
  char pad0[0x180];
  u16 allocated_chunk_count;
  i16 effect_index;
  char pad184;
  u8 allocation_locked;
  u16 particle_count;
  char pad188[4];
  i16 previous_allocated_chunk_count;
  i16 previous_particle_count;
  char pad190[0x32a - 0x190];
  i16 allocation_index;
  char pad32c[4];
};
struct DEBRIS_INFO {
  char pad0[0x2e];
  u8 particle_type;
  char pad2f[0x3d0 - 0x2f];
  i16 particle_keys[8];
};
extern DEBRIS_INFO **debtab;
void DebReAlloc2(DEBRISKEY *key);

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
  if ((u16)key->previous_allocated_chunk_count == key->allocated_chunk_count) {
    key->particle_count = key->previous_particle_count;
  } else if (key->previous_allocated_chunk_count != 0 &&
             key->allocated_chunk_count == 0) {
    DebReAlloc2(key);
  }
}

extern DEBRISKEY *debkeydata;
extern i32 freedebkeyptr;
extern i32 maxdebkeys;
extern i16 *freedebkeys;
void FUN_0055bb80(i32 index);
void FUN_0055d780(i32 *handle);
void RemoveDebrisEffectFromStack(DEBRISKEY *key);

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

struct DbgEffView {
  char pad0[0x18];
  f32 start_offset;
  char pad1c[0x2c - 0x1c];
  i8 generator_type;
  i8 momentum_type;
  i8 particle_type;
  char pad2f[0x2f0 - 0x2f];
  i8 process_spheres;
  u8 time_group;
  char pad2f2[0x3e0 - 0x2f2];
  i32 sound_data[12];
};

struct DbgKeyView {
  char pad0[0x182];
  i16 effect_index;
  u8 finite;
  u8 emission_disabled;
  char pad186[0x19c - 0x186];
  f32 f19c[9];
  i32 generator;
  i32 momentum_adjuster;
  DbgKeyView *next;
  DbgKeyView *prev;
  i16 emitter_rot_x;
  i16 emitter_rot_y;
  i32 finite_count;
  i16 f1d8;
  u8 orientation_flags;
  char pad1dc[0x1e4 - 0x1dc];
  f32 emission_end_time;
  char pad1e8[0x200 - 0x1e8];
  struct {
    f32 time;
    char pad[0x18];
  } process_spheres[7];
  char pad2c4[4];
  i16 sphere_index;
  char pad2ca[2];
  f32 sphere_next_time;
  i32 f2d0;
  i32 f2d4;
  f32 f2d8;
  i16 f2dc;
  i16 f2de;
  f32 f2e0;
  f32 f2e4;
  i16 collision_timers[4];
  char pad2f0[2];
  i16 portal_room;
  char pad2f4;
  u8 process_collision_sound;
  char pad2f6[3];
  u8 runtime_created;
  u8 custom_facing;
  char pad2fb;
  i32 gscene;
  f32 orientation_dirty;
  char pad304[0x31c - 0x304];
  f32 cutoff_distance;
  f32 last_update_time;
  f32 emission_epoch;
  i16 render_priority;
  char pad32a[2];
  i32 user_data;
};

struct DbgLockView {
  char pad0[0x13];
  u8 disabled;
  char pad14[0x428 - 0x14];
};

extern i32 debinf_count_a28cb4;
extern DbgEffView **g_debtab_a28cb8;
extern DbgLockView *g_debrisInfo_a28cbc;
extern DbgKeyView *volatile g_debkey_a28cc0;
extern DbgKeyView *g_debstack_a28cc4;
extern f32 g_time_a28c78;
extern f32 g_time_a28c7c;
extern i32 g_gensorttab_95deec[];
extern i32 g_gencodetab_95df20[];
void FUN_0055bbe0(i32 index);
void FUN_0055bb80(i32 index);
i32 DebAlloc(void);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisStartOffset(i32 handle, f32 offset);

// STUB: LEGOBATMAN 0x0057d8b0
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z) {
  i32 i;
  DbgEffView *effect;
  i32 newly_allocated;
  i32 key_index;
  f32 now;
  newly_allocated = 0;
  if (effect_index == -1 || effect_index == 0 ||
      effect_index >= debinf_count_a28cb4) {
    return;
  }
  FUN_0055bbe0(effect_index);
  effect = g_debtab_a28cb8[effect_index];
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
    now = effect->time_group == 4 ? g_time_a28c7c : g_time_a28c78;
    FUN_0055bb80(key_index);
    g_debkey_a28cc0[key_index].effect_index = (i16)(effect_index);
    g_debkey_a28cc0[key_index].finite = 0;
    DebrisStartOffset(key_index, effect->start_offset);
    g_debkey_a28cc0[key_index].generator =
        g_gensorttab_95deec[effect->generator_type];
    g_debkey_a28cc0[key_index].momentum_adjuster =
        g_gencodetab_95df20[effect->momentum_type];
    g_debkey_a28cc0[key_index].finite_count = 0;
    g_debkey_a28cc0[key_index].emitter_rot_x = 0;
    g_debkey_a28cc0[key_index].emitter_rot_y = 0;
    g_debkey_a28cc0[key_index].sphere_index = 0;
    g_debkey_a28cc0[key_index].sphere_next_time = 0.0f;
    for (i = 0; i < g_debtab_a28cb8[effect_index]->process_spheres; ++i) {
      g_debkey_a28cc0[key_index].process_spheres[i].time = -1.0f;
    }
    g_debkey_a28cc0[key_index].f19c[0] = 0.0f;
    g_debkey_a28cc0[key_index].f19c[1] = 0.0f;
    g_debkey_a28cc0[key_index].f19c[2] = 0.0f;
    g_debkey_a28cc0[key_index].f19c[3] = 0.0f;
    g_debkey_a28cc0[key_index].f19c[4] = 0.0f;
    g_debkey_a28cc0[key_index].f19c[5] = 0.0f;
    g_debkey_a28cc0[key_index].f19c[6] = 0.0f;
    g_debkey_a28cc0[key_index].f19c[7] = 0.0f;
    g_debkey_a28cc0[key_index].f19c[8] = 0.0f;
    g_debkey_a28cc0[key_index].portal_room = -1;
    g_debkey_a28cc0[key_index].orientation_flags = 7;
    g_debkey_a28cc0[key_index].gscene = 0;
    g_debkey_a28cc0[key_index].orientation_dirty = 0.0f;
    g_debkey_a28cc0[key_index].cutoff_distance = 999999.0f;
    g_debkey_a28cc0[key_index].process_collision_sound = 0;
    g_debkey_a28cc0[key_index].last_update_time = now;
    g_debkey_a28cc0[key_index].runtime_created = 1;
    g_debkey_a28cc0[key_index].user_data = 0;
    g_debkey_a28cc0[key_index].custom_facing = 0;
    if (g_debkey_a28cc0[key_index].emission_end_time < now) {
      g_debkey_a28cc0[key_index].emission_epoch =
          g_debkey_a28cc0[key_index].emission_end_time;
    } else {
      g_debkey_a28cc0[key_index].emission_epoch = now;
    }
    g_debkey_a28cc0[key_index].f1d8 = 0;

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
    g_debkey_a28cc0[key_index].f2dc = 0;
    g_debkey_a28cc0[key_index].f2de = 0;
    g_debkey_a28cc0[key_index].f2e0 = 0.0f;
    g_debkey_a28cc0[key_index].f2e4 = 0.9f;
    g_debkey_a28cc0[key_index].f2d0 = 0;
    g_debkey_a28cc0[key_index].f2d4 = -1;
    g_debkey_a28cc0[key_index].f2d8 = 0.0f;
    if (newly_allocated) {
      DbgKeyView *key = g_debkey_a28cc0 + key_index;
      if (g_debstack_a28cc4 != NULL) {
        g_debstack_a28cc4->prev = key;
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

// STUB: LEGOBATMAN 0x00674cd0
SfxThingManager::~SfxThingManager() { g_sfxThingManager = 0; }
// write it here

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
  PuzzleItemView0094 *it = 0;
  if (info && info->puzzle && info->puzzle->items) {
    it = info->puzzle->items;
  }
  if (it) {
    f32 best = *(f32 *)(obj + 0xac) * 2.5;
    best = best * best;
    i32 found = -1;
    i32 i;
    for (i = 0; i < WORLD->puzzle->count; i++) {
      if (!(it->flags54 & 4) && (it->flags54 & 1) && (it->flags54 & 2)) {
        f32 d = NuVecXZDistSqr(&((PuzzleObjView *)obj)->pos19c, &it->pos34, 0);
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
