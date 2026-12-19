// gameapi/unk_00584780.cpp: particle kill/lookup (saga parts.cpp); a separate
// TU from parts_unk.cpp: KillPart calls AddScaledFiniteShotDebrisEffect
// instead of inlining it. File name unproven.

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "gameobject_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

// Layouts follow saga-pc legoapi/items/objects/{game_obj,objectsall}.h with
// the offsets the LB1 disassembly uses (LB1 PART is 0x250 B, saga-pc 0x220).
struct PartX;
typedef void (*PART_ACTION)(PartX *);
typedef void (*PART_MOVE)(PartX *, f32);
typedef i32 (*PART_DRAW)(PartX *);
typedef void (*PART_KILL)(PartX *, i32);

#define PART_IN_USE 0x1
#define PART_STATE_IMPACT_PENDING 0x4
#define PART_STATE_LIT 0x8
#define PART_STATE_SCALING_UP 0x20
#define PART_STATE_SCALING_DOWN 0x40
#define PART_STATE_BELOW_CUTOFF 0x100
#define PART_STATE_DRAWN 0x200
#define PART_STATE_LIGHT_SCALE 0x2000
#define PART_FLAG_KEEP_OFF_SCREEN 0x10
#define PART_FLAG_DISABLE_DRAW 0x1000

struct PartX { // size 0x250
  union {
    NUMTX transform; // 0x00
    struct {
      u8 transform_prefix[0x30];
      NUVEC position; // 0x30
      f32 transform_m33;
    };
  };
  NUMTX previous_transform;       // 0x40
  NUVEC velocity;                 // 0x80
  NUVEC collision_min;            // 0x8c
  NUVEC collision_max;            // 0x98
  NUVEC impact_position;          // 0xa4
  NUVEC impact_normal;            // 0xb0
  NUVEC guided_target;            // 0xbc
  NUVEC previous_position;        // 0xc8
  struct GameObject_s *owner;     // 0xd4
  struct GameObject_s *recipient; // 0xd8
  f32 radius;                     // 0xdc
  f32 glow_radius;                // 0xe0
  f32 collision_radius;           // 0xe4
  f32 gravity;                    // 0xe8
  f32 bounce;                     // 0xec
  f32 cutoff_height;              // 0xf0
  f32 time_of_impact;             // 0xf4
  f32 time_step;                  // 0xf8
  f32 scale_time;                 // 0xfc
  f32 time_remaining;             // 0x100
  f32 initial_time;               // 0x104
  f32 float_108;                  // 0x108
  u32 flags;                      // 0x10c
  union {
    u32 pickup_data[6];
    i32 rotation_parameters[6];
  }; // 0x110
  i32 spin_rates[5];   // 0x128
  u16 rotation_x;      // 0x13c
  u16 rotation_y;      // 0x13e
  u16 rotation_z;      // 0x140
  i16 part_id;         // 0x142
  u16 unknown_144;     // 0x144
  u8 rotation_axes[2]; // 0x146
  union {
    u32 active; // 0x148
    struct {
      u32 : 4;
      u32 impact_on_platform : 1; // 0x148:4
      u32 : 27;
    };
  };
  nuhspecial_s *source_special; // 0x14c
  nuhspecial_s special;         // 0x150
  NUVEC lighting[7];            // 0x15c
  PART_ACTION callback_1b0;     // 0x1b0
  PART_MOVE move_fn;            // 0x1b4
  PART_ACTION deflect_fn;       // 0x1b8
  PART_ACTION impact_fn;        // 0x1bc
  PART_ACTION collision_fn;     // 0x1c0
  PART_KILL kill_fn;            // 0x1c4
  PART_ACTION unknown_fn_1c8;   // 0x1c8
  PART_ACTION update_fn;        // 0x1cc
  PART_ACTION stop_fn;          // 0x1d0
  PART_ACTION destroy_fn;       // 0x1d4
  PART_DRAW draw_fn;            // 0x1d8
  i32 inline_debris_handle;     // 0x1dc
  i32 *debris_handle;           // 0x1e0
  i32 *lighting_handle;         // 0x1e4
  i32 trail_effect_a;           // 0x1e8
  i32 trail_effect_b;           // 0x1ec
  f32 trail_rate_a;             // 0x1f0
  f32 trail_rate_b;             // 0x1f4
  i32 impact_effect;            // 0x1f8
  i32 kill_effect;              // 0x1fc
  i32 impact_part;              // 0x200
  i32 word_204;                 // 0x204
  i32 word_208;                 // 0x208
  f32 effect_scale;             // 0x20c
  u32 platform_id;              // 0x210
  i16 damage;                   // 0x214
  i8 player_mask;               // 0x216
  u8 hostility_group;           // 0x217
  u8 first_frame;               // 0x218
  i8 surface_type;              // 0x219
  u8 flicker_flags;             // 0x21a
  i8 effect_slot;               // 0x21b
  u8 pad21c[4];
  u32 unk_220;         // 0x220
  f32 particle_scale;  // 0x224
  u32 cleared_228[10]; // 0x228
};

struct PARTTYPE_s {           // size 0x198
  char name[16];              // 0x000
  char object_names[8][16];   // 0x010
  i16 effect_ids[8];          // 0x090
  i8 effect_pages[8];         // 0x0a0
  i8 scene_indices[8];        // 0x0a8
  i8 variant_count;           // 0x0b0
  u8 variant_mode;            // 0x0b1
  i8 page;                    // 0x0b2
  u8 effect_list;             // 0x0b3
  f32 particle_scale;         // 0x0b4
  f32 effect_scale;           // 0x0b8
  f32 lifetime;               // 0x0bc
  f32 lifetime_random;        // 0x0c0
  f32 speed;                  // 0x0c4
  f32 gravity;                // 0x0c8
  f32 emission_rate;          // 0x0cc
  f32 bounce;                 // 0x0d0
  NUVEC position_random;      // 0x0d4
  NUVEC velocity_random;      // 0x0e0
  f32 emission_period;        // 0x0ec
  f32 emission_period_random; // 0x0f0
  f32 emission_pause;         // 0x0f4
  f32 emission_pause_random;  // 0x0f8
  i32 rotation[3];            // 0x0fc
  i32 rotation_random[3];     // 0x108
  u32 flags;                  // 0x114
  i32 trail_effects[2];       // 0x118
  f32 trail_rates[2];         // 0x120
  i32 attached_effect;        // 0x128
  i32 impact_effect;          // 0x12c
  i32 impact_part;            // 0x130
  char impact_part_name[16];  // 0x134
  i32 kill_effect;            // 0x144
  i32 sounds[4];              // 0x148
  u8 sound_modes[4];          // 0x158
  f32 maximum_distance;       // 0x15c
  NUVEC lighting_scale;       // 0x160
  f32 last_used_time;         // 0x16c
  f32 scale;                  // 0x170
  u32 source_type;            // 0x174
  i32 unk178;                 // 0x178
  f32 unk17c;                 // 0x17c
  i32 debris180;              // 0x180
  i32 part184;                // 0x184
  char name188[16];           // 0x188
};

struct PART_EMIT {             // size 0x6c
  NUVEC position;              // 0x00
  i32 effect_id;               // 0x0c
  char name[16];               // 0x10
  f32 time_20;                 // 0x20
  f32 time_24;                 // 0x24
  f32 time_28;                 // 0x28
  i16 rotation_2c;             // 0x2c
  i16 rotation_2e;             // 0x2e
  i16 rotation_30;             // 0x30
  i8 page;                     // 0x32
  u8 variant;                  // 0x33
  i32 shots_remaining;         // 0x34
  f32 time_38;                 // 0x38
  u8 enabled;                  // 0x3c
  u8 state;                    // 0x3d
  u8 unknown_3e;               // 0x3e
  u8 unknown_3f;               // 0x3f
  f32 camera_distance;         // 0x40
  i16 trigger_type;            // 0x44
  i16 trigger_id;              // 0x46
  i32 instance_id;             // 0x48
  i32 trailing_state_words[8]; // 0x4c
};

struct PcGlobalLightingState {
  NUVEC ambient;
  NUVEC direction[3];
  NUVEC intensity[3];
};
// GLOBAL: LEGOBATMAN 0x029f1b40
extern PcGlobalLightingState PCGlobalLightingState;

i32 NuRndrSetDirectionalLightsPS(const NUVEC *, const NUVEC *, const NUVEC *,
                                 const NUVEC *, const NUVEC *, const NUVEC *);

// from saga gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00583800
static void
PartRuntimeDirectionalLightsPrivate(NUVEC *direction0, NUVEC *colour0,
                                    NUVEC *direction1, NUVEC *colour1,
                                    NUVEC *direction2, NUVEC *colour2) {
  PCGlobalLightingState.direction[0] = *direction0;
  PCGlobalLightingState.direction[1] = *direction1;
  PCGlobalLightingState.direction[2] = *direction2;
  PCGlobalLightingState.intensity[0] = *colour0;
  PCGlobalLightingState.intensity[1] = *colour1;
  PCGlobalLightingState.intensity[2] = *colour2;
  NuRndrSetDirectionalLightsPS(direction0, colour0, direction1, colour1,
                               direction2, colour2);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00583910
static void NuMtxCopyInline(f32 *dst, f32 *src);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005837c0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005838f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position,
                                     NUVEC *orientation, NUVEC *momentum,
                                     i32 count, f32 scale);
void DebFreeInstantly(i32 *key);
extern "C" void rtlDynamicFree(i32 handle);

extern "C" i32 NewRayCast(NUVEC *position, NUVEC *movement, f32 radius,
                          i32 scan_flags);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);
extern NUVEC PartImpactNormalPrivate;

// FUNCTION: LEGOBATMAN 0x00583980
i32 PartRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 flags) {
  i32 hit = NewRayCast(position, movement, radius, flags);
  NewRayCastGetImpactNormal(&PartImpactNormalPrivate);
  return hit;
}

extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" f32 NewRayCastGetTOFI(void);
extern "C" i32 NewRayCastHitWallSpline(void);
extern "C" f32 NewRayCastGetEmbedDist(void);
i32 TerrainPlatId(void);
f32 NuVecMagSqr(NUVEC *v);

// GLOBAL: LEGOBATMAN 0x0095e158
extern f32 PARTSCALEUPTIME;

// from saga gameapi/objectsall.cpp
// STUB: LEGOBATMAN 0x005839c0
void CastPart(PartX *part, f32 time) {
  i32 hit;
  f32 distance;
  f32 radius;
  NUVEC movement;
  NUVEC cast_movement;
  part->active &= ~PART_STATE_IMPACT_PENDING;
  part->time_of_impact = time;
  movement.x = part->velocity.x * time;
  movement.y = (0.5 * part->gravity) * time * time + time * part->velocity.y;
  movement.z = part->velocity.z * time;
  if (part->velocity.y > 0.0f && movement.y <= 0.0f) {
    time = -part->velocity.y / part->gravity;
    part->time_of_impact = time;
    movement.x = time * part->velocity.x;
    movement.y = (0.5 * part->gravity) * time * time + time * part->velocity.y;
    movement.z = time * part->velocity.z;
  }
  distance = NuVecMagSqr(&movement);
  if (distance < 0.001f || distance > 10000.0f || !_finite(distance) ||
      _isnan(distance)) {
    part->surface_type = -1;
    return;
  }
  if ((part->active & (PART_STATE_SCALING_UP | PART_STATE_SCALING_DOWN)) ==
      PART_STATE_SCALING_UP) {
    radius = (part->time_step + time) / PARTSCALEUPTIME * part->radius;
    if (radius > part->radius) {
      radius = part->radius;
    }
    cast_movement = movement;
    hit = PartRayCast(&part->position, &cast_movement, radius, 0);
    if (hit == 0) {
      part->surface_type = -1;
      return;
    }
    part->surface_type = NewRayCastGetImpactTerrainType();
    if ((NewRayCastGetTOFI() > 0.0f || PartImpactNormalPrivate.y > 0.5f) &&
        ((part->flags & 0x10000000) == 0 || NewRayCastHitWallSpline() != 4)) {
      part->active |= PART_STATE_IMPACT_PENDING;
      part->platform_id = TerrainPlatId();
      part->impact_on_platform = part->platform_id != -1;
      part->time_of_impact *= NewRayCastGetTOFI();
      part->impact_position.x = part->position.x + cast_movement.x;
      part->impact_position.y = part->position.y + cast_movement.y;
      part->impact_position.z = part->position.z + cast_movement.z;
      part->impact_normal = PartImpactNormalPrivate;
      return;
    }
    if (hit > 0x10) {
      part->position.x -=
          PartImpactNormalPrivate.x * NewRayCastGetEmbedDist() * 1.05f;
      part->position.y -=
          PartImpactNormalPrivate.y * NewRayCastGetEmbedDist() * 1.05f;
      part->position.z -=
          PartImpactNormalPrivate.z * NewRayCastGetEmbedDist() * 1.05f;
    }
  }
  part->active &= ~(PART_STATE_SCALING_UP | PART_STATE_SCALING_DOWN);
  cast_movement = movement;
  hit = PartRayCast(&part->position, &cast_movement, part->glow_radius, 0);
  if (hit == 0) {
    part->surface_type = -1;
    return;
  }
  part->surface_type = NewRayCastGetImpactTerrainType();
  if ((NewRayCastGetTOFI() > 0.0f || PartImpactNormalPrivate.y > 0.5f) &&
      ((part->flags & 0x10000000) == 0 || NewRayCastHitWallSpline() != 4)) {
    part->active |= PART_STATE_IMPACT_PENDING;
    part->platform_id = TerrainPlatId();
    part->impact_on_platform = part->platform_id != -1;
    part->time_of_impact *= NewRayCastGetTOFI();
    part->impact_position.x = part->position.x + cast_movement.x;
    part->impact_position.y = part->position.y + cast_movement.y;
    part->impact_position.z = part->position.z + cast_movement.z;
    part->impact_normal = PartImpactNormalPrivate;
    return;
  }
  if (hit > 0x10) {
    part->position.x -=
        PartImpactNormalPrivate.x * NewRayCastGetEmbedDist() * 1.05f;
    part->position.y -=
        PartImpactNormalPrivate.y * NewRayCastGetEmbedDist() * 1.05f;
    part->position.z -=
        PartImpactNormalPrivate.z * NewRayCastGetEmbedDist() * 1.05f;
  }
  radius = (part->time_step - time) / PARTSCALEUPTIME * part->radius;
  if (!(radius > 0.0f)) {
    return;
  }
  part->active =
      (part->active & ~(PART_STATE_SCALING_UP | PART_STATE_SCALING_DOWN)) |
      PART_STATE_SCALING_DOWN;
  cast_movement = movement;
  if (PartRayCast(&part->position, &cast_movement, radius, 0) == 0) {
    part->surface_type = -1;
    return;
  }
  part->surface_type = NewRayCastGetImpactTerrainType();
  if ((part->flags & 0x10000000) != 0 && NewRayCastHitWallSpline() == 4) {
    return;
  }
  part->active |= PART_STATE_IMPACT_PENDING;
  part->platform_id = TerrainPlatId();
  part->impact_on_platform = part->platform_id != -1;
  part->time_of_impact *= NewRayCastGetTOFI();
  part->impact_position.x = part->position.x + cast_movement.x;
  part->impact_position.y = part->position.y + cast_movement.y;
  part->impact_position.z = part->position.z + cast_movement.z;
  part->impact_normal = PartImpactNormalPrivate;
}

extern u32 partseed;
// FUNCTION: LEGOBATMAN 0x00583f00
void PartSetSeed(u32 seed) { partseed = seed; }

extern PART_s *Part;
extern i32 MAXPARTS;

extern i32 g_unk0095e14c;

// FUNCTION: LEGOBATMAN 0x00583f30
void PartsClear(void) {
  if (Part != NULL) {
    memset(Part, 0, MAXPARTS * 0x250);
  }
  g_unk0095e14c = 0;
}

union PartVariPtr {
  u32 addr;
  void *void_ptr;
};

// GLOBAL: LEGOBATMAN 0x00a295b0
extern PARTTYPE_s part_types[128];
// GLOBAL: LEGOBATMAN 0x00a36280
extern PART_EMIT part_emits[40];
// GLOBAL: LEGOBATMAN 0x00a37410
extern i32 g_unk00a37410; // part_types_used
// GLOBAL: LEGOBATMAN 0x00a37414
extern i32 g_unk00a37414; // part_emits_used
// GLOBAL: LEGOBATMAN 0x00a37360
extern i32 g_unk00a37360[8]; // part_page_used
// GLOBAL: LEGOBATMAN 0x00a29590
extern i32 g_unk00a29590[8]; // part_page_on
// GLOBAL: LEGOBATMAN 0x00a361c0
extern i32 g_unk00a361c0[32]; // part_scene_pageid
// GLOBAL: LEGOBATMAN 0x00a37380
extern i32 g_unk00a37380[32]; // part_scene
// GLOBAL: LEGOBATMAN 0x00a36278
extern i32 g_unk00a36278; // part_platimpactcnt

// from saga gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00583f60
void InitParts(i32 count, PartVariPtr *buffer, PartVariPtr end) {
  i32 i;
  i32 j;
  MAXPARTS = count;
  buffer->addr = (buffer->addr + 15) & ~(u32)15;
  Part = (PART_s *)buffer->void_ptr;
  buffer->addr += MAXPARTS * sizeof(PartX);
  if (Part != NULL) {
    memset(Part, 0, MAXPARTS * sizeof(PartX));
  }
  g_unk0095e14c = 0;
  memset(part_types, 0, sizeof(part_types));
  for (i = 0; i < 128; ++i) {
    for (j = 0; j < 8; ++j) {
      part_types[i].effect_ids[j] = -1;
      part_types[i].effect_pages[j] = -1;
    }
  }
  g_unk00a37410 = 0;
  memset(part_emits, 0, sizeof(part_emits));
  for (i = 0; i < 40; ++i) {
    part_emits[i].effect_id = -1;
  }
  for (i = 0; i < 32; ++i) {
    g_unk00a361c0[i] = -1;
  }
  g_unk00a37414 = 0;
  for (i = 0; i < 8; ++i) {
    g_unk00a37360[i] = 0;
    g_unk00a29590[i] = 0;
  }
  for (i = 0; i < 32; ++i) {
    g_unk00a37380[i] = 0;
  }
  g_unk00a36278 = 0;
}

u32 NuRandIntSeeded(u32 *seed);
f32 NuRandFloatSeeded(u32 *seed);

// FUNCTION: LEGOBATMAN 0x005841f0
void PartRandomizeSeedsUnk(char *p) {
  for (i32 i = 0; i < 2; i++) {
    do {
      p[i + 0x146] = (char)(NuRandIntSeeded(&partseed) % 0xffff / 21845 + 1);
    } while (i == 1 && p[0x147] == p[0x146]);
    *(i32 *)(p + i * 4 + 0x134) =
        (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * 65536.0);
  }
}

// FUNCTION: LEGOBATMAN 0x00584270
void FUN_00584270(char *p) {
  *(i32 *)(p + 0x128) =
      (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * *(i32 *)(p + 0x11c)) +
      *(i32 *)(p + 0x110);
  *(i32 *)(p + 0x12c) =
      (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * *(i32 *)(p + 0x120)) +
      *(i32 *)(p + 0x114);
  *(i32 *)(p + 0x130) =
      (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * *(i32 *)(p + 0x124)) +
      *(i32 *)(p + 0x118);
}

// GLOBAL: LEGOBATMAN 0x00a3740c
extern f32 partglobaltime;

// from saga gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00584300
void PartTimeSlip(void) {
  i32 i;
  PARTTYPE_s *types = part_types;
  for (i = 0; i < 40; ++i) {
    if (part_emits[i].effect_id != -1) {
      part_emits[i].time_20 -= 800.0f;
      part_emits[i].time_24 -= 800.0f;
      part_emits[i].time_28 -= 800.0f;
    }
  }
  for (i = 0; i < 128; ++i) {
    if (types[i].effect_ids[0] != -1) {
      types[i].last_used_time -= 800.0f;
    }
  }
  partglobaltime -= 800.0f;
}

// FUNCTION: LEGOBATMAN 0x005845c0
void PartsRunCallback_005845c0(void) {
  PART_s *part = Part;
  for (i32 i = 0; i < MAXPARTS; i++, part++) {
    if ((part->flags148 & 1) != 0) {
      void (*fn)(PART_s *) = *(void (**)(PART_s *))((char *)part + 0x1c8);
      if (fn != NULL) {
        fn(part);
      }
    }
  }
}

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);

// from saga gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00584600
PART_s *HitParts(GameObject_s *excluded_owner, NUVEC *points, i32 point_count,
                 f32 radius, NUVEC *minimum, NUVEC *maximum, u32 flags) {
  PartX *part = (PartX *)Part;
  i32 index;

  for (index = 0; index < MAXPARTS; ++index, ++part) {
    i32 point;
    if ((part->active & PART_IN_USE) == 0 || part->owner == excluded_owner ||
        (part->flags & flags) == 0) {
      continue;
    }
    if (maximum->x < part->collision_min.x ||
        minimum->x > part->collision_max.x ||
        maximum->z < part->collision_min.z ||
        minimum->z > part->collision_max.z ||
        maximum->y < part->collision_min.y ||
        minimum->y > part->collision_max.y) {
      continue;
    }
    for (point = point_count - 1; point >= 0; --point) {
      NUVEC difference;
      f32 combined_radius;
      NuVecSub(&difference, &points[point], &part->position);
      combined_radius = radius + part->radius;
      if (difference.x * difference.x + difference.y * difference.y +
              difference.z * difference.z <=
          combined_radius * combined_radius) {
        return (PART_s *)part;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00584780
void KillPart(PART_s *part, i32 reason) {
  if ((part->flags148 & 1) == 0)
    return;
  part->flags148 &= ~1;
  if ((part->flags10c & 0x20000) != 0 && part->debris_key != NULL)
    DebFreeInstantly((i32 *)part->debris_key);
  if (part->lighting_template != NULL) {
    rtlDynamicFree(*part->lighting_template);
    *part->lighting_template = -1;
  }
  if (part->kill_callback != NULL)
    part->kill_callback(part, reason);
  if (reason != 6 && part->kill_effect != -1) {
    i32 key = -1;
    AddScaledFiniteShotDebrisEffect(&key, part->kill_effect, &part->pos, 0, 0,
                                    1, part->kill_effect_scale);
  }
}

// GLOBAL: LEGOBATMAN 0x00a295b0
extern PARTTYPE_s part_types[128];

// GLOBAL: LEGOBATMAN 0x00a361b0
extern PART_s *Part;

// GLOBAL: LEGOBATMAN 0x0095e148
extern i32 MAXPARTS;

// FUNCTION: LEGOBATMAN 0x00584830
void KillAllParts(void) {
  PART_s *part = Part;
  if (part != NULL) {
    for (i32 i = 0; i < MAXPARTS; i++, part++) {
      if ((part->flags148 & 1) != 0)
        KillPart(part, 0);
    }
  }
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00584870
PART_s *FindPart(nuvec_s *position, i32 player, void *owner) {
  if (Part == NULL)
    return NULL;
  PART_s *result = NULL;
  f32 nearest = 1000000.0f;
  PART_s *part = Part;
  for (i32 i = 0; i < MAXPARTS; ++i, ++part) {
    if ((part->flags148 & 1) != 0 &&
        (player == -1 || part->force_player_mask == player) &&
        (owner == NULL || part->objd4 == owner)) {
      if (position == NULL)
        return part;
      f32 distance = NuVecDistSqr(position, &part->pos, NULL);
      if (distance < nearest) {
        nearest = distance;
        result = part;
      }
    }
  }
  return result;
}

i32 NuStrNICmp(const char *a, const char *b, i32 n);

// GLOBAL: LEGOBATMAN 0x00a37408
void *PartRTL;

// FUNCTION: LEGOBATMAN 0x00584930
void SetPartRTLSet(u32 rtl_set) { PartRTL = (void *)rtl_set; }

extern i32 g_unk00a37414;
// GLOBAL: LEGOBATMAN 0x00a36280
extern PART_EMIT part_emits[40];
// GLOBAL: LEGOBATMAN 0x00a3740c
extern f32 partglobaltime;
// GLOBAL: LEGOBATMAN 0x0095e15c
extern u32 partseed;
f32 NuRandFloatSeeded(u32 *seed);
i32 FUN_0073c990(f32 v);

// FUNCTION: LEGOBATMAN 0x00584940
void FUN_00584940(i32 index, f32 offset) {
  if (index == -1)
    return;
  PART_EMIT *e = &part_emits[index];
  if (e->effect_id == -1)
    return;
  PARTTYPE_s *t = &part_types[e->effect_id];
  if (t->emission_period_random == 0.0f && t->emission_pause_random == 0.0f) {
    f32 total = t->emission_pause + t->emission_period;
    f32 s = total * (i32)(partglobaltime / total);
    s = s + offset;
    e->time_24 = s;
    e->time_28 = e->time_24 + t->emission_period;
    while (e->time_24 < partglobaltime && e->time_28 < partglobaltime) {
      if (e->time_24 >= e->time_28)
        e->time_28 = t->emission_period + e->time_24;
      else
        e->time_24 = t->emission_pause + e->time_28;
    }
  } else {
    e->time_24 = partglobaltime;
    e->time_28 = NuRandFloatSeeded(&partseed) * t->emission_period_random +
                 (t->emission_period + e->time_24);
  }
  f32 inv = 1.0f / t->emission_rate;
  if (e->time_28 < partglobaltime) {
    e->time_20 = e->time_24 - inv;
    e->time_38 = partglobaltime;
  } else {
    e->time_20 = inv * (i32)(partglobaltime / inv);
    e->time_38 = partglobaltime;
  }
}

// FUNCTION: LEGOBATMAN 0x00584ac0
i32 PARTLookupType(char *name) {
  if (name == NULL || name[0] == 0)
    return -1;
  for (i32 i = 0; i < 128; ++i) {
    if (NuStrNICmp(name, part_types[i].name, 16) == 0)
      return i;
  }
  return -1;
}

struct PARTEMIT_s {
  i32 effect_id; // 0x00
  u8 pad04[0x14 - 0x04];
  f32 time_20; // 0x14
  f32 time_24; // 0x18
  f32 time_28; // 0x1c
  u8 pad20[0x26 - 0x20];
  char page; // 0x26
  u8 pad27[1];
  i32 shots_remaining; // 0x28
  u8 pad2c[0x34 - 0x2c];
  f32 time_34; // 0x34
  u8 pad38[0x6c - 0x38];
};

// GLOBAL: LEGOBATMAN 0x00a3628c
extern PARTEMIT_s part_slots[40];

i32 NuStrNCmp(const char *a, const char *b, i32 n);

// FUNCTION: LEGOBATMAN 0x00584b10
i32 PARTLookupTypePageOnly(char *name, i32 page) {
  if (name == NULL || name[0] == 0)
    return -1;
  if ((u32)(page - 1) <= 6) {
    for (i32 i = 0; i < 128; ++i) {
      if (part_types[i].page == page &&
          NuStrNICmp(name, part_types[i].name, 16) == 0)
        return i;
    }
  }
  for (i32 i = 0; i < 128; ++i) {
    if (part_types[i].page == 0 && NuStrNCmp(name, part_types[i].name, 16) == 0)
      return i;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00584bc0
i32 GetPartCount(void) {
  i32 count = 0;
  for (i32 i = 0; i < 40; ++i) {
    if (part_slots[i].effect_id != -1)
      ++count;
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00584c10
i32 GetMaxPartTypes(void) { return 0x80; }

// FUNCTION: LEGOBATMAN 0x00584c20
char *GetPartName(i32 index) {
  if (part_types[index].name[0] == 0)
    return NULL;
  return part_types[index].name;
}

// FUNCTION: LEGOBATMAN 0x00584c50
f32 PARTGetTotalOnTime(i32 index) {
  if (index >= 0)
    return part_types[index].emission_period +
           part_types[index].emission_period_random;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00584c80
f32 PARTGetTotalOffTime(i32 index) {
  if (index >= 0)
    return part_types[index].emission_pause +
           part_types[index].emission_pause_random;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00a3740c
extern f32 partglobaltime;
// GLOBAL: LEGOBATMAN 0x0095e15c
extern u32 partseed;

i32 AddPARTEffect(i32 effect, nuvec_s *position);
f32 NuRandFloatSeeded(u32 *seed);

i32 NuStrNCpy(char *dst, const char *src, i32 n);
void FUN_00584940(i32 index, f32 offset);

// FUNCTION: LEGOBATMAN 0x00584cb0
i32 AddPARTEffect(i32 effect, nuvec_s *position) {
  if (g_unk00a37414 >= 40)
    return -1;
  if (part_types[effect].effect_ids[0] == -1)
    return -1;
  for (i32 i = 0; i < 40; ++i) {
    if (part_emits[i].effect_id == -1) {
      part_emits[i].position = *(NUVEC *)position;
      part_emits[i].effect_id = effect;
      NuStrNCpy(part_emits[i].name, part_types[effect].name, 16);
      FUN_00584940(i, 0.0f);
      part_emits[i].camera_distance = 9999.9f;
      ++g_unk00a37414;
      part_emits[i].rotation_30 = 0;
      part_emits[i].rotation_2e = 0;
      part_emits[i].rotation_2c = 0;
      part_emits[i].page = part_types[effect].page;
      part_emits[i].shots_remaining = 0;
      part_emits[i].variant = 0;
      part_emits[i].trigger_type = 0;
      part_emits[i].trigger_id = 0;
      part_emits[i].state = 1;
      return i;
    }
  }
  return -1;
}

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x00584e60
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count) {
  if (effect == -1)
    return effect;
  if (part_types[effect].effect_ids[0] == -1)
    return -1;
  i32 index = AddPARTEffect(effect, position);
  if (index != -1) {
    part_slots[index].shots_remaining = count;
    part_slots[index].time_24 = partglobaltime;
    part_slots[index].time_28 = partglobaltime +
                                part_types[effect].emission_period +
                                NuRandFloatSeeded(&partseed) *
                                    part_types[effect].emission_period_random;
    part_slots[index].time_20 =
        partglobaltime - 1.0f / part_types[effect].emission_rate;
  }
  return index;
}

// from saga gameapi/objectsall.cpp; close, see brain/fn/00584f00.md
// STUB: LEGOBATMAN 0x00584f00
void KillPartsByScene(void *scene) {
  PartX *part = (PartX *)Part;
  i32 index;
  for (index = 0; index < MAXPARTS; ++index, ++part) {
    if ((part->active & PART_IN_USE) != 0 && part->source_special != NULL &&
        part->special.scene == scene) {
      nuhspecial_s *special = &part->special;
      special->scene = NULL;
      special->special = NULL;
      special->display_special = NULL;
      part->active &= ~PART_IN_USE;
      part->source_special = NULL;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0095e164
extern i32 edpart_load_particle_page;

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

char *NuSpecialGetName(nuhspecial_s *sp);

int NuSpecialExistsFn(nuhspecial_s *sp);

void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);

i32 NuGScnNumSpecials(NUGSCN *);

extern char PartNullInstanceName[14];

// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00584f60
i32 edpartLookupObjectInScene(char *name, NUGSCN *scene) {
  nuhspecial_s special;
  i32 count;
  i32 i;
  char *special_name;
  if (name[0] == 0) {
    return -1;
  }
  if (NuStrNCmp(name, PartNullInstanceName, 16) == 0) {
    return 9999;
  }
  if (scene == NULL) {
    return -1;
  }
  count = NuGScnNumSpecials(scene);
  for (i = 0; i < count; ++i) {
    NuGScnGetSpecial(&special, scene, i);
    if (NuSpecialExistsFn(&special)) {
      special_name = NuSpecialGetName(&special);
      if (NuStrNCmp(name, special_name, 16) == 0) {
        return i;
      }
    }
  }
  return -1;
}

extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);

i32 LookupDebrisEffect(char *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00585020
i32 LookupDebrisEffectOnLoadPage(char *name) {
  if (edpart_load_particle_page == -1) {
    return LookupDebrisEffect(name);
  }
  return LookupDebrisEffectPageOnly(name, edpart_load_particle_page);
}

// FUNCTION: LEGOBATMAN 0x00585040
void edpartSetParticlePage(i32 page) { edpart_load_particle_page = page; }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00584780(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_00584780(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

extern NUGSCN *edbits_base_scene;

// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00585050
i32 edpartLookupObject(char *name) {
  if (edbits_base_scene == NULL) {
    return -1;
  }
  return edpartLookupObjectInScene(name, edbits_base_scene);
}

extern "C" void EdFileRead(void *buf, i32 len);
extern "C" char EdFileReadChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
extern "C" u32 EdFileReadUnsignedInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileSetReadWrongEndianess(i32 value);
extern "C" i32 EdFileClose(void);
i32 FindSfxByName(const char *name, i32 n);

#define EDPART_LOOKUP_DEBRIS(name)                                             \
  (edpart_load_particle_page == -1                                             \
       ? LookupDebrisEffect(name)                                              \
       : LookupDebrisEffectPageOnly(name, (i8)edpart_load_particle_page))

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00585070
void edpartLoadSingleType(PARTTYPE_s *type, i32 version, i32 page) {
  char name[16];
  i32 i;
  i32 scene;
  char mode;
  EdFileRead(type->name, 16);
  if (version >= 6) {
    for (i = 0; i < 8; ++i) {
      type->effect_pages[i] = EdFileReadChar();
    }
  } else {
    if (version >= 2) {
      type->effect_pages[0] = EdFileReadChar();
    } else {
      type->effect_pages[0] = 0;
    }
    for (i = 1; i < 8; ++i) {
      type->effect_pages[i] = -1;
    }
  }
  if (version >= 6) {
    for (i = 0; i < 8; ++i) {
      EdFileRead(type->object_names[i], 16);
      type->effect_ids[i] = -1;
      if (type->effect_pages[i] == 0) {
        for (scene = 0; scene < 32; ++scene) {
          if (g_unk00a361c0[scene] == page) {
            type->effect_ids[i] = edpartLookupObjectInScene(
                type->object_names[i], (NUGSCN *)g_unk00a37380[scene]);
          }
          if (type->effect_ids[i] != -1) {
            type->scene_indices[i] = scene;
            break;
          }
        }
      } else if (type->effect_pages[i] == 1) {
        for (scene = 0; scene < 32; ++scene) {
          if (g_unk00a361c0[scene] == 0) {
            type->effect_ids[i] = edpartLookupObjectInScene(
                type->object_names[i], (NUGSCN *)g_unk00a37380[scene]);
          }
          if (type->effect_ids[i] != -1) {
            type->scene_indices[i] = scene;
            break;
          }
        }
      }
      if (type->effect_ids[i] == -1 && type->object_names[i][0] != 0) {
        type->effect_ids[i] = 9998;
      }
    }
  } else {
    EdFileRead(type->object_names[0], 16);
    type->effect_ids[0] = -1;
    if (type->effect_pages[0] == 0) {
      for (scene = 0; scene < 32; ++scene) {
        if (g_unk00a361c0[scene] == page) {
          type->effect_ids[0] = edpartLookupObjectInScene(
              type->object_names[0], (NUGSCN *)g_unk00a37380[scene]);
        }
        if (type->effect_ids[0] != -1) {
          type->scene_indices[0] = scene;
          break;
        }
      }
    } else if (type->effect_pages[0] == 1) {
      for (scene = 0; scene < 32; ++scene) {
        if (g_unk00a361c0[scene] == 0) {
          type->effect_ids[0] = edpartLookupObjectInScene(
              type->object_names[0], (NUGSCN *)g_unk00a37380[scene]);
        }
        if (type->effect_ids[0] != -1) {
          type->scene_indices[0] = scene;
          break;
        }
      }
    }
    if (type->effect_ids[0] == -1 && type->object_names[0][0] != 0) {
      type->effect_ids[0] = 9998;
    }
  }
  type->variant_count = 0;
  for (i = 0; i < 8; ++i) {
    if (type->effect_ids[i] != -1 && type->effect_ids[i] != 9999) {
      ++type->variant_count;
    }
  }
  if (version >= 6) {
    type->variant_mode = EdFileReadChar();
  } else {
    type->variant_mode = 0;
  }
  if (version >= 16) {
    type->particle_scale = EdFileReadFloat();
    type->effect_scale = EdFileReadFloat();
  } else {
    type->particle_scale = 1.0f;
    type->effect_scale = 1.0f;
  }
  type->lifetime = EdFileReadFloat();
  if (version >= 14) {
    type->lifetime_random = EdFileReadFloat();
  } else {
    type->lifetime_random = 0.0f;
  }
  type->speed = EdFileReadFloat();
  type->gravity = EdFileReadFloat();
  type->emission_rate = EdFileReadFloat();
  if (version >= 8) {
    type->bounce = EdFileReadFloat();
  } else {
    type->bounce = 0.75f;
  }
  type->position_random.x = EdFileReadFloat();
  type->position_random.y = EdFileReadFloat();
  type->position_random.z = EdFileReadFloat();
  type->velocity_random.x = EdFileReadFloat();
  type->velocity_random.y = EdFileReadFloat();
  type->velocity_random.z = EdFileReadFloat();
  type->emission_period = EdFileReadFloat();
  type->emission_period_random = EdFileReadFloat();
  type->emission_pause = EdFileReadFloat();
  type->emission_pause_random = EdFileReadFloat();
  if (version >= 13) {
    type->rotation[0] = EdFileReadInt();
    type->rotation[1] = EdFileReadInt();
    type->rotation[2] = EdFileReadInt();
    type->rotation_random[0] = EdFileReadInt();
    type->rotation_random[1] = EdFileReadInt();
    type->rotation_random[2] = EdFileReadInt();
  } else {
    type->rotation[0] = EdFileReadShort();
    type->rotation[1] = EdFileReadShort();
    type->rotation[2] = EdFileReadShort();
    type->rotation_random[0] = EdFileReadShort();
    type->rotation_random[1] = EdFileReadShort();
    type->rotation_random[2] = EdFileReadShort();
  }
  type->flags = EdFileReadUnsignedInt();
  if (type->effect_ids[0] == 9999) {
    type->flags |= 0x10;
  }
  if (version >= 9) {
    EdFileRead(name, 16);
    type->trail_effects[0] = EDPART_LOOKUP_DEBRIS(name);
    EdFileRead(name, 16);
    type->trail_effects[1] = EDPART_LOOKUP_DEBRIS(name);
    EdFileRead(name, 16);
    type->attached_effect = EDPART_LOOKUP_DEBRIS(name);
    type->trail_rates[0] = EdFileReadFloat();
    type->trail_rates[1] = EdFileReadFloat();
  } else if (version >= 5) {
    EdFileRead(name, 16);
    type->trail_effects[0] = EDPART_LOOKUP_DEBRIS(name);
    type->trail_effects[1] = -1;
    EdFileRead(name, 16);
    type->attached_effect = EDPART_LOOKUP_DEBRIS(name);
    type->trail_rates[0] = EdFileReadFloat();
    type->trail_rates[1] = 60.0f;
  } else if (version >= 3) {
    type->trail_effects[0] = -1;
    type->trail_effects[1] = -1;
    type->attached_effect = -1;
    mode = EdFileReadChar();
    EdFileRead(name, 16);
    if (mode == 0) {
      type->trail_effects[0] = EDPART_LOOKUP_DEBRIS(name);
    } else if (mode == 1) {
      type->attached_effect = EDPART_LOOKUP_DEBRIS(name);
    }
    type->trail_rates[0] = EdFileReadFloat();
    type->trail_rates[1] = 60.0f;
  } else {
    type->trail_effects[0] = -1;
    type->trail_effects[1] = -1;
    type->attached_effect = -1;
    type->trail_rates[0] = 60.0f;
    type->trail_rates[1] = 60.0f;
  }
  if (version >= 4) {
    EdFileRead(name, 16);
    type->kill_effect = EDPART_LOOKUP_DEBRIS(name);
    EdFileRead(name, 16);
    type->impact_effect = EDPART_LOOKUP_DEBRIS(name);
  } else {
    type->impact_effect = -1;
    type->kill_effect = -1;
  }
  if (version >= 12) {
    EdFileRead(type->impact_part_name, 16);
    type->impact_part = PARTLookupType(type->impact_part_name);
  } else {
    type->impact_part_name[0] = 0;
    type->impact_part = -1;
  }
  if (version >= 7) {
    for (i = 0; i < 4; ++i) {
      EdFileRead(name, 16);
      if (name[0] != 0) {
        type->sounds[i] = FindSfxByName(name, 16);
      }
    }
    for (i = 0; i < 4; ++i) {
      type->sound_modes[i] = EdFileReadChar();
    }
  } else {
    for (i = 0; i < 4; ++i) {
      type->sounds[i] = -1;
      type->sound_modes[i] = 0;
    }
  }
  if (version >= 10) {
    type->maximum_distance = EdFileReadFloat();
  } else {
    type->maximum_distance = 25.0f;
  }
  if (version >= 15) {
    type->lighting_scale.x = EdFileReadFloat();
    type->lighting_scale.y = EdFileReadFloat();
    type->lighting_scale.z = EdFileReadFloat();
  } else {
    type->lighting_scale.x = 1.0f;
    type->lighting_scale.y = 1.0f;
    type->lighting_scale.z = 1.0f;
  }
  type->scale = 1.0f;
  type->source_type = 0;
  if (version >= 17) {
    type->unk178 = EdFileReadInt();
    type->unk17c = EdFileReadFloat();
    EdFileRead(name, 16);
    type->debris180 = LookupDebrisEffect(name);
    EdFileRead(type->name188, 16);
    type->part184 = PARTLookupType(type->name188);
  } else {
    type->unk17c = 0.0f;
    type->unk178 = 0;
    type->debris180 = -1;
    type->part184 = -1;
    type->name188[0] = 0;
  }
}

extern i32 part_emits_used;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00585a10
i32 edpartLoadPageEx(char *path, i8 mode, struct NUGSCN_s **scenes,
                     i32 scene_count) {
  i32 page;
  i32 scene_slot;
  i32 i;
  i32 version;
  i32 type_count;
  i32 skipped_types;
  i32 type_slot;
  i32 emitter_count;
  i32 emitter_slot;
  i32 sound;
  PARTTYPE_s discarded_type;
  if (mode == 0) {
    page = 0;
  } else {
    page = -1;
    for (i = 1; i < 8; ++i) {
      if (g_unk00a37360[i] == 0) {
        page = i;
        break;
      }
    }
    if (page == -1) {
      return -1;
    }
  }
  scene_slot = 0;
  for (i = 0; i < scene_count; ++i) {
    if (scenes[i] != NULL) {
      while (g_unk00a37380[scene_slot] != 0 && scene_slot < 32) {
        ++scene_slot;
      }
      if (scene_slot < 32) {
        g_unk00a37380[scene_slot] = (i32)scenes[i];
        g_unk00a361c0[scene_slot] = page;
      }
    }
  }
  EdFileSetMedia(1);
  if (EdFileOpen(path, 0) != 0) {
    EdFileSetReadWrongEndianess(1);
    version = EdFileReadInt();
    if (version < 1) {
      EdFileClose();
      return -1;
    }
    if (version <= 17) {
      type_count = EdFileReadInt();
      type_slot = 0;
      skipped_types = 0;
      if (type_count + g_unk00a37410 > 128) {
        skipped_types = type_count + g_unk00a37410 - 128;
        type_count -= skipped_types;
      }
      for (i = 0; i < type_count; ++i) {
        while (part_types[type_slot].name[0] != 0) {
          ++type_slot;
        }
        edpartLoadSingleType(&part_types[type_slot], version, page);
        if (part_types[type_slot].name[0] != 0) {
          part_types[type_slot].page = page;
          part_types[type_slot].effect_list = mode;
          ++g_unk00a37410;
        }
      }
      for (i = 0; i < skipped_types; ++i) {
        edpartLoadSingleType(&discarded_type, version, page);
      }
      emitter_count = EdFileReadInt();
      emitter_slot = 0;
      if (emitter_count + g_unk00a37414 > 40) {
        emitter_count = 40 - g_unk00a37414;
      }
      for (i = 0; i < emitter_count; ++i) {
        while (part_emits[emitter_slot].effect_id != -1) {
          ++emitter_slot;
        }
        part_emits[emitter_slot].position.x = EdFileReadFloat();
        part_emits[emitter_slot].position.y = EdFileReadFloat();
        part_emits[emitter_slot].position.z = EdFileReadFloat();
        EdFileRead(part_emits[emitter_slot].name, 16);
        part_emits[emitter_slot].effect_id =
            PARTLookupTypePageOnly(part_emits[emitter_slot].name, page);
        part_emits[emitter_slot].rotation_30 = EdFileReadShort();
        part_emits[emitter_slot].rotation_2e = EdFileReadShort();
        part_emits[emitter_slot].rotation_2c = EdFileReadShort();
        if (version >= 11) {
          part_emits[emitter_slot].trigger_type = EdFileReadShort();
          part_emits[emitter_slot].trigger_id = EdFileReadShort();
        } else {
          part_emits[emitter_slot].trigger_type = 0;
          part_emits[emitter_slot].trigger_id = 0;
        }
        part_emits[emitter_slot].page = page;
        part_emits[emitter_slot].enabled = 0;
        for (sound = 0; sound < 4; ++sound) {
          if (part_types[part_emits[emitter_slot].effect_id].sounds[sound] !=
                  -1 &&
              part_types[part_emits[emitter_slot].effect_id]
                      .sound_modes[sound] != 0) {
            part_emits[emitter_slot].enabled = 1;
            break;
          }
        }
        if (part_emits[emitter_slot].effect_id != -1) {
          ++g_unk00a37414;
          FUN_00584940(emitter_slot, 0.0f);
          part_emits[emitter_slot].state = 1;
        }
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      g_unk00a37360[page] = 1;
      if (page == 0) {
        g_unk00a29590[0] = 1;
      }
      return page;
    }
    EdFileClose();
  }
  return -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00585da0
i32 edpartLoadPage(char *path, i8 mode, NUGSCN *scene) {
  return edpartLoadPageEx(path, mode, &scene, 1);
}

// FUNCTION: LEGOBATMAN 0x00585dc0
void edpartStartPage(char page) {
  extern i32 edpart_page_stop[];
  for (i32 i = 0; i < 40; i++) {
    if (part_slots[i].effect_id != -1 && part_slots[i].page == page) {
      part_slots[i].time_34 = 9999.9f;
    }
  }
  edpart_page_stop[page] = 1;
}

// FUNCTION: LEGOBATMAN 0x00585e00
void edpartStopPage(char page) {
  extern i32 edpart_page_stop[];
  edpart_page_stop[page] = 0;
}

extern i32 g_unk00a29590[];
extern i32 g_unk00a37410;
extern i32 g_unk00a37414;
extern i32 g_unk00a37360[];
extern i32 g_unk00a361c0[];
extern i32 g_unk00a37380[];
void FUN_00584f00(i32 a);

// FUNCTION: LEGOBATMAN 0x00585e20
void FUN_00585e20(char page) {
  i32 pg = page;
  if (g_unk00a29590[pg] != 0) {
    g_unk00a29590[pg] = 0;
  }
  char *p = (char *)part_types;
  while ((i32)p < (i32)&part_types[128]) {
    if (p[0xb2] == page && p[0] != 0) {
      p[0] = 0;
      *(i16 *)(p + 0x90) = -1;
      g_unk00a37410--;
    }
    p += 0x198;
  }
  char *s = (char *)part_slots;
  while ((i32)s < (i32)&part_slots[40]) {
    if (s[0x26] == page && *(i32 *)s != -1) {
      *(i32 *)s = -1;
      g_unk00a37414--;
    }
    s += 0x6c;
  }
  for (i32 i = 0; i < 32; i++) {
    if (g_unk00a361c0[i] == pg) {
      FUN_00584f00(g_unk00a37380[i]);
      g_unk00a37380[i] = 0;
      g_unk00a361c0[i] = -1;
    }
  }
  g_unk00a37360[pg] = 0;
}

// FUNCTION: LEGOBATMAN 0x00585ee0
void FUN_00585ee0(i32 index, f32 scale) {
  char *p = (char *)&part_types[index];
  *(f32 *)(p + 0xb4) *= scale;
  *(f32 *)(p + 0xb8) *= scale;
  *(f32 *)(p + 0xc4) *= scale;
  *(f32 *)(p + 0xc8) *= scale;
  *(f32 *)(p + 0xd4) *= scale;
  *(f32 *)(p + 0xd8) *= scale;
  *(f32 *)(p + 0xdc) *= scale;
  *(f32 *)(p + 0xe0) *= scale;
  *(f32 *)(p + 0xe4) *= scale;
  *(f32 *)(p + 0xe8) *= scale;
  *(f32 *)(p + 0x15c) *= scale;
}

struct AddPartLightData {
  u8 pad00[0xb0];
  NUVEC intensity_vectors[3]; // 0xb0
  NUVEC direction[3];         // 0xd4
  NUVEC ambient;              // 0xf8
};

struct AddPartParams {             // size 0xd8
  NUMTX *matrix;                   // 0x00
  NUVEC *position;                 // 0x04
  NUVEC *velocity;                 // 0x08
  struct GameObject_s *owner;      // 0x0c
  struct GameObject_s *recipient;  // 0x10
  f32 start_radius;                // 0x14
  f32 end_radius;                  // 0x18
  f32 gravity;                     // 0x1c
  f32 bounce;                      // 0x20
  nuhspecial_s *special;           // 0x24
  i32 part_id;                     // 0x28
  u32 flags;                       // 0x2c
  PART_ACTION callback_30;         // 0x30
  PART_MOVE move_fn;               // 0x34
  PART_ACTION deflect_fn;          // 0x38
  PART_ACTION impact_fn;           // 0x3c
  PART_ACTION collision_fn;        // 0x40
  PART_KILL kill_fn;               // 0x44
  PART_ACTION unknown_fn_48;       // 0x48
  PART_ACTION update_fn;           // 0x4c
  PART_ACTION stop_fn;             // 0x50
  PART_ACTION destroy_fn;          // 0x54
  PART_DRAW draw_fn;               // 0x58
  i32 effect_id_5c;                // 0x5c
  i32 *debris_handle;              // 0x60
  i32 trail_effect_a;              // 0x64
  i32 trail_effect_b;              // 0x68
  f32 trail_rate_a;                // 0x6c
  f32 trail_rate_b;                // 0x70
  i32 impact_effect;               // 0x74
  i32 impact_part;                 // 0x78
  i32 kill_effect;                 // 0x7c
  f32 effect_scale;                // 0x80
  i32 word_84;                     // 0x84
  i32 word_88;                     // 0x88
  f32 float_8c;                    // 0x8c
  i32 *lighting_handle;            // 0x90
  i32 lighting_id;                 // 0x94
  f32 lifetime;                    // 0x98
  f32 time_step;                   // 0x9c
  u32 hostility_group;             // 0xa0
  AddPartLightData *lighting_data; // 0xa4
  f32 lighting_scale_x;            // 0xa8
  f32 lighting_scale_y;            // 0xac
  f32 lighting_scale_z;            // 0xb0
  f32 fade_time;                   // 0xb4
  u32 rotation_parameters[6];      // 0xb8
  f32 model_scale;                 // 0xd0
  u8 flicker_flags;                // 0xd4
};

extern "C" i32 NuAtan2D(f32 dx, f32 dy);
void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecRotateY(NUVEC *out, NUVEC *v, i32 a);
void NuMtxSetTranslation(NUMTX *m, NUVEC *v);
i32 FUN_0057c1a0(i32 effect, f32 scale);
void AddDebrisEffect(i32 *key, i32 effect, f32 x, f32 y, f32 z);
void FUN_0057dd70(i32 handle, f32 value);
i32 rtlDynamicAllocTemplate(void *set, i32 user_id);
extern f32 PARTSCALEUPTIME;

// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00585fa0
PART_s *AddPart(AddPartParams *parameters) {
  NUVEC forward = {0.0f, 0.0f, -1.0f};
  PartX *part;
  i32 scanned;
  u8 hostility_group;

  if (parameters->special == NULL && parameters->part_id != -1 &&
      parameters->part_id != 9999) {
    return NULL;
  }
  if (parameters->special != NULL &&
      NuSpecialExistsFn(parameters->special) == 0) {
    return NULL;
  }
  scanned = 0;
  while ((((PartX *)Part)[g_unk0095e14c].active & PART_IN_USE) != 0 &&
         (((PartX *)Part)[g_unk0095e14c].flags & 0x200) != 0 &&
         scanned < MAXPARTS) {
    if (++g_unk0095e14c == MAXPARTS) {
      g_unk0095e14c = 0;
    }
    ++scanned;
  }
  if (scanned == MAXPARTS) {
    return NULL;
  }
  part = &((PartX *)Part)[g_unk0095e14c];
  if ((part->active & PART_IN_USE) != 0) {
    if (part->destroy_fn != NULL) {
      part->destroy_fn(part);
    }
    KillPart((PART_s *)part, 0);
  }
  if (parameters->matrix != NULL) {
    NUMTX matrix;
    part->transform = *parameters->matrix;
    matrix = *parameters->matrix;
    NuVecMtxRotate(&forward, &forward, &matrix);
    part->rotation_y = (u16)NuAtan2D(forward.x, forward.z);
    NuVecRotateY(&forward, &forward, -part->rotation_y);
    part->rotation_x = (u16)-NuAtan2D(forward.y, forward.z);
  } else if (parameters->position != NULL) {
    NuMtxSetTranslation(&part->transform, parameters->position);
  } else {
    return NULL;
  }
  part->previous_position = part->position;
  part->owner = parameters->owner;
  part->recipient = parameters->recipient;
  part->velocity = *parameters->velocity;
  part->time_remaining = part->initial_time = parameters->fade_time;
  part->player_mask = -1;
  part->effect_slot = -1;
  part->scale_time = 0.0f;
  part->time_step = parameters->time_step;
  part->active =
      (part->active & ~PART_STATE_SCALING_DOWN) | PART_STATE_SCALING_UP;
  part->radius = parameters->start_radius;
  part->glow_radius = (part->time_step / PARTSCALEUPTIME) * part->radius;
  part->collision_radius = parameters->end_radius;
  part->particle_scale = parameters->model_scale;
  part->gravity = parameters->gravity;
  part->bounce = parameters->bounce;
  part->cutoff_height = parameters->lifetime;
  part->part_id = (i16)parameters->part_id;
  part->active = (part->active & ~0x2) | PART_IN_USE;
  part->flags = parameters->flags;
  part->flicker_flags = parameters->flicker_flags;
  part->active &= ~0x4000;
  if (parameters->lighting_data != NULL) {
    part->lighting[0] = parameters->lighting_data->intensity_vectors[0];
    part->lighting[3] = parameters->lighting_data->direction[0];
    part->lighting[1] = parameters->lighting_data->intensity_vectors[1];
    part->lighting[4] = parameters->lighting_data->direction[1];
    part->lighting[2] = parameters->lighting_data->intensity_vectors[2];
    part->lighting[5] = parameters->lighting_data->direction[2];
    part->lighting[6] = parameters->lighting_data->ambient;
    part->active |= PART_STATE_LIT;
  } else {
    part->active &= ~PART_STATE_LIT;
    if (parameters->lighting_scale_x != 1.0f ||
        parameters->lighting_scale_y != 1.0f ||
        parameters->lighting_scale_z != 1.0f) {
      part->lighting[6] = *(NUVEC *)&parameters->lighting_scale_x;
      part->active |= PART_STATE_LIGHT_SCALE;
    } else {
      part->active &= ~PART_STATE_LIGHT_SCALE;
    }
  }
  part->source_special = parameters->special;
  if (part->source_special != NULL) {
    part->special = *part->source_special;
  } else {
    memset(&part->special, 0, sizeof(part->special));
  }
  part->active &= ~0x14u;
  part->time_of_impact = 0.0f;
  part->collision_min.x = part->position.x - part->radius;
  part->collision_max.x = part->position.x + part->radius;
  part->collision_min.y = part->position.y - part->radius;
  part->collision_max.y = part->position.y + part->radius;
  part->collision_min.z = part->position.z - part->radius;
  part->collision_max.z = part->position.z + part->radius;
  part->callback_1b0 = parameters->callback_30;
  part->move_fn = parameters->move_fn;
  part->deflect_fn = parameters->deflect_fn;
  part->impact_fn = parameters->impact_fn;
  part->collision_fn = parameters->collision_fn;
  part->kill_fn = parameters->kill_fn;
  part->unknown_fn_1c8 = parameters->unknown_fn_48;
  part->update_fn = parameters->update_fn;
  part->stop_fn = parameters->stop_fn;
  part->destroy_fn = parameters->destroy_fn;
  part->draw_fn = parameters->draw_fn;
  memcpy(part->pickup_data, parameters->rotation_parameters,
         sizeof(part->pickup_data));
  part->spin_rates[0] = 0;
  part->spin_rates[1] = 0;
  part->spin_rates[2] = 0;
  part->spin_rates[3] = 0;
  part->spin_rates[4] = 0;
  if ((part->flags & 0x80) != 0) {
    PartRandomizeSeedsUnk((char *)part);
  }
  if ((part->flags & 0x100000) != 0) {
    FUN_00584270((char *)part);
  }
  if (parameters->effect_id_5c != -1) {
    i32 effect;
    part->inline_debris_handle = -1;
    part->debris_handle = &part->inline_debris_handle;
    if (parameters->effect_scale != 1.0f) {
      effect = FUN_0057c1a0(parameters->effect_id_5c, parameters->effect_scale);
    } else {
      effect = parameters->effect_id_5c;
    }
    AddDebrisEffect(part->debris_handle, effect, part->position.x,
                    part->position.y, part->position.z);
    FUN_0057dd70(*part->debris_handle, 0.0f);
  } else {
    part->debris_handle = parameters->debris_handle;
  }
  part->trail_effect_a = parameters->trail_effect_a;
  part->trail_rate_a = parameters->trail_rate_a;
  part->trail_effect_b = parameters->trail_effect_b;
  part->trail_rate_b = parameters->trail_rate_b;
  part->impact_effect = parameters->impact_effect;
  part->impact_part = parameters->impact_part;
  part->word_204 = parameters->word_84;
  part->word_208 = parameters->word_88;
  part->float_108 = parameters->float_8c;
  part->kill_effect = parameters->kill_effect;
  part->effect_scale = parameters->effect_scale;
  part->previous_transform = part->transform;
  part->unk_220 = 0;
  part->first_frame = 1;
  memset(part->cleared_228, 0, sizeof(part->cleared_228));
  hostility_group = (u8)parameters->hostility_group;
  part->hostility_group = hostility_group;
  part->active |= 0x1800;
  part->damage = 1;
  if ((part->flags & 0x2000) != 0 && parameters->lighting_handle != NULL &&
      PartRTL != NULL) {
    part->lighting_handle = parameters->lighting_handle;
    *parameters->lighting_handle =
        rtlDynamicAllocTemplate(PartRTL, parameters->lighting_id);
  }
  if (++g_unk0095e14c == MAXPARTS) {
    g_unk0095e14c = 0;
  }
  return (PART_s *)part;
}

// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00586770
void edpartDestroy(i32 index) {
  if (part_slots[index].effect_id != -1) {
    --part_emits_used;
    part_slots[index].effect_id = -1;
  }
}

void AddVariableShotPARTEffect(i32, NUVEC *, f32, f32, NUMTX *);

i32 CreateScaledPARTEffect(i32, f32);

extern i32 g_unk00a37418;
extern i32 g_unk00a3741c;

// FUNCTION: LEGOBATMAN 0x005867a0
void FUN_005867a0(void) {
  g_unk00a3741c++;
  if (g_unk00a3741c > 5) {
    i32 idx = g_unk00a37418;
    g_unk00a3741c = 0;
    if (part_types[idx].effect_ids[0] != -1) {
      if (partglobaltime > part_types[idx].last_used_time + 5.0) {
        if (part_types[idx].scale != 1.0f) {
          i32 used = g_unk00a37414;
          char *s = (char *)part_slots;
          while ((i32)s < (i32)&part_slots[40]) {
            i32 e = *(i32 *)s;
            if (e == idx && e != -1) {
              *(i32 *)s = -1;
              used--;
            }
            s += 0x6c;
          }
          g_unk00a37410--;
          g_unk00a37414 = used;
          part_types[idx].name[0] = 0;
          part_types[idx].effect_ids[0] = -1;
        }
      }
    }
    idx++;
    g_unk00a37418 = idx;
    if (idx >= 0x80) {
      g_unk00a37418 = 0;
    }
  }
}

i32 NuRndrSetAmbientLightPS(NUVEC *colour);
void NuMtxPreScale(NUMTX *matrix, NUVEC *scale);
i32 NuSpecialDrawAt(nuhspecial_s *, NUMTX *);

extern AddPartParams Default_ADDPART;
void NuMtxRotateX(NUMTX *m, i32 a);
void NuMtxRotateY(NUMTX *m, i32 a);
void NuMtxRotateZ(NUMTX *m, i32 a);
void NuMtxSetIdentity(NUMTX *m);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecRotateX(NUVEC *out, NUVEC *v, i32 a);
void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);
void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m);
void PlaySfxById(i32 sfx_id, NUVEC *position);
void SetSfxBitOnByIndex(i32 index);
f32 CameraEmitterDistance(NUVEC *pos);
extern NUMTX numtx_identity;
// GLOBAL: LEGOBATMAN 0x009f7808
extern u8 g_unk009f7808[0x80]; // debris_object_switches

// from saga-pc gameapi/objectsall.cpp
// STUB: LEGOBATMAN 0x00586870
void UpdatePartEmits(f32 time) {
  i32 switch_changes[32][2];
  i32 i;
  i32 sound;
  i32 axis;
  i32 remaining;
  i32 variant;
  PARTTYPE_s *type;
  AddPartParams params;
  NUVEC position;
  NUVEC velocity;
  NUMTX matrix;
  nuhspecial_s special;
  f32 interval;
  f32 shift;
  f32 previous_distance;
  f32 emission_time;
  f32 pause;
  f32 range;
  i16 angle_x;
  i16 angle_y;
  i16 angle_z;
  i32 last_switch_change = -1;
  for (i = 0; i < 40; ++i) {
    if (g_unk00a29590[part_emits[i].page] == 0 ||
        part_emits[i].effect_id == -1) {
      continue;
    }
    type = &part_types[part_emits[i].effect_id];
    if (type->effect_ids[0] == -1) {
      continue;
    }
    interval = 1.0f / type->emission_rate;
    if (part_emits[i].trigger_type == 1 && part_emits[i].state != 2) {
      if (part_emits[i].trigger_id != -1) {
        switch (g_unk009f7808[part_emits[i].trigger_id]) {
        case 0:
          part_emits[i].state = 0;
          break;
        case 1:
          part_emits[i].state = 1;
          break;
        case 2:
          last_switch_change = (last_switch_change + 1) & 31;
          part_emits[i].state = 2;
          switch_changes[last_switch_change][1] = 4;
          switch_changes[last_switch_change][0] = part_emits[i].trigger_id;
          break;
        case 3:
          part_emits[i].state = 2;
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          switch_changes[last_switch_change][0] = part_emits[i].trigger_id;
          break;
        case 4:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          switch_changes[last_switch_change][0] = part_emits[i].trigger_id;
          break;
        }
      }
      if (part_emits[i].state == 2) {
        FUN_00584940(i, 0.0f);
        shift = part_emits[i].time_24 - partglobaltime;
        part_emits[i].time_24 -= shift;
        part_emits[i].time_28 -= shift;
        part_emits[i].time_20 = partglobaltime - interval;
      }
    }
    previous_distance = part_emits[i].camera_distance;
    part_emits[i].camera_distance =
        CameraEmitterDistance(&part_emits[i].position);
    if (part_emits[i].enabled != 0) {
      for (sound = 0; sound < 4; ++sound) {
        if (type->sounds[sound] != -1) {
          SetSfxBitOnByIndex(type->sounds[sound]);
          if (type->sound_modes[sound] == 4) {
            PlaySfxById(type->sounds[sound], &part_emits[i].position);
          }
        }
      }
    }
    remaining = 0;
    if ((type->flags & 0x400000) != 0) {
      if (part_emits[i].camera_distance < type->maximum_distance &&
          previous_distance >= type->maximum_distance) {
        part_emits[i].time_20 = partglobaltime - interval + 0.001f;
        part_emits[i].time_24 = partglobaltime;
        part_emits[i].time_28 = part_emits[i].time_24 - 1.0f;
      } else if (part_emits[i].time_24 > part_emits[i].time_28) {
        part_emits[i].time_28 += time;
        part_emits[i].time_24 += time;
        part_emits[i].time_20 += time;
      }
    }
    emission_time = part_emits[i].time_20 + interval;
    while (partglobaltime + time > emission_time && remaining++ < 100) {
      while (emission_time >= part_emits[i].time_28 &&
             emission_time > part_emits[i].time_24 &&
             partglobaltime + time > emission_time) {
        if (part_emits[i].time_24 >= part_emits[i].time_28) {
          part_emits[i].time_28 =
              NuRandFloatSeeded(&partseed) * type->emission_period_random +
              (type->emission_period + part_emits[i].time_24);
          if (part_emits[i].enabled != 0 && part_emits[i].state != 0) {
            for (sound = 0; sound < 4; ++sound) {
              if (type->sounds[sound] != -1 && type->sound_modes[sound] == 1) {
                PlaySfxById(type->sounds[sound], &part_emits[i].position);
              }
            }
          }
          if (part_emits[i].shots_remaining != 0 &&
              --part_emits[i].shots_remaining == 0) {
            if (i != -1 && i < 40 && part_emits[i].effect_id != -1) {
              --g_unk00a37414;
              part_emits[i].effect_id = -1;
            }
            emission_time = partglobaltime + 99999.9f;
          }
        } else {
          pause = NuRandFloatSeeded(&partseed) * type->emission_pause_random +
                  type->emission_pause;
          part_emits[i].time_24 = part_emits[i].time_28 + pause;
          emission_time = part_emits[i].time_24 + 0.001f;
          part_emits[i].time_20 = emission_time - interval + 0.001f;
          if (part_emits[i].state == 2) {
            part_emits[i].state = 0;
          }
          if (part_emits[i].enabled != 0 && part_emits[i].state != 0) {
            for (sound = 0; sound < 4; ++sound) {
              if (type->sounds[sound] != -1 && type->sound_modes[sound] == 2) {
                PlaySfxById(type->sounds[sound], &part_emits[i].position);
              }
            }
          }
        }
      }
      if (partglobaltime + time <= emission_time) {
        continue;
      }
      if (part_emits[i].state != 0 &&
          (type->maximum_distance == 0.0f ||
           type->maximum_distance > part_emits[i].camera_distance)) {
        params = Default_ADDPART;
        params.model_scale = type->particle_scale;
        position.x =
            NuRandFloatSeeded(&partseed) * 2.0f * type->position_random.x -
            type->position_random.x;
        position.y =
            NuRandFloatSeeded(&partseed) * 2.0f * type->position_random.y -
            type->position_random.y;
        position.z =
            NuRandFloatSeeded(&partseed) * 2.0f * type->position_random.z -
            type->position_random.z;
        NuVecRotateZ(&position, &position, part_emits[i].rotation_2c);
        NuVecRotateY(&position, &position, part_emits[i].rotation_2e);
        NuVecRotateX(&position, &position, part_emits[i].rotation_30);
        NuVecAdd(&position, &position, &part_emits[i].position);
        params.position = &position;
        velocity.x = 0.0f;
        velocity.y = type->speed;
        velocity.z = 0.0f;
        velocity.x +=
            NuRandFloatSeeded(&partseed) * 2.0f * type->velocity_random.x -
            type->velocity_random.x;
        velocity.y +=
            NuRandFloatSeeded(&partseed) * 2.0f * type->velocity_random.y -
            type->velocity_random.y;
        velocity.z +=
            NuRandFloatSeeded(&partseed) * 2.0f * type->velocity_random.z -
            type->velocity_random.z;
        NuVecRotateZ(&velocity, &velocity, part_emits[i].rotation_2c);
        NuVecRotateY(&velocity, &velocity, part_emits[i].rotation_2e);
        NuVecRotateX(&velocity, &velocity, part_emits[i].rotation_30);
        params.velocity = &velocity;
        params.gravity = type->gravity;
        params.bounce = type->bounce;
        variant = 0;
        if (type->variant_count != 0) {
          if (type->variant_mode == 0) {
            variant = (i32)(NuRandFloatSeeded(&partseed) * 65535.0f) %
                      type->variant_count;
          } else if (type->variant_mode == 1) {
            if (++*(i8 *)&part_emits[i].variant >= type->variant_count) {
              part_emits[i].variant = 0;
            }
            variant = *(i8 *)&part_emits[i].variant;
          }
        }
        params.part_id = type->effect_ids[variant];
        if (type->effect_ids[variant] == 9999 ||
            type->effect_ids[variant] == 9998) {
          params.special = NULL;
        } else if (type->effect_ids[variant] != -1) {
          params.special = &special;
          NuGScnGetSpecial(
              &special, (NUGSCN *)g_unk00a37380[type->scene_indices[variant]],
              params.part_id);
        }
        params.fade_time = type->lifetime +
                           NuRandFloatSeeded(&partseed) * type->lifetime_random;
        NuMtxSetIdentity(&matrix);
        range = (f32)type->rotation_random[0];
        angle_x = (i16)(i32)(NuRandFloatSeeded(&partseed) * 2.0f * range +
                             type->rotation[0] - range);
        range = (f32)type->rotation_random[1];
        angle_y = (i16)(i32)(NuRandFloatSeeded(&partseed) * 2.0f * range +
                             type->rotation[1] - range);
        range = (f32)type->rotation_random[2];
        angle_z = (i16)(i32)(NuRandFloatSeeded(&partseed) * 2.0f * range +
                             type->rotation[2] - range);
        for (axis = 0; axis < 3; ++axis) {
          params.rotation_parameters[axis] = type->rotation[axis];
          params.rotation_parameters[axis + 3] = type->rotation_random[axis];
        }
        NuMtxRotateX(&matrix, angle_x);
        NuMtxRotateY(&matrix, angle_y);
        NuMtxRotateZ(&matrix, angle_z);
        matrix.m30 = position.x;
        matrix.m31 = position.y;
        matrix.m32 = position.z;
        params.matrix = &matrix;
        params.flags = type->flags & ~0x60000;
        if (type->trail_effects[0] != -1) {
          params.trail_effect_a = type->trail_effects[0];
          params.flags |= 0x40000;
        }
        if (type->trail_effects[1] != -1) {
          params.trail_effect_b = type->trail_effects[1];
          params.flags |= 0x40000;
        }
        if (type->attached_effect != -1) {
          params.effect_id_5c = type->attached_effect;
          params.flags |= 0x20000;
        }
        params.trail_rate_a = type->trail_rates[0];
        params.trail_rate_b = type->trail_rates[1];
        params.impact_effect = type->impact_effect;
        if (type->impact_part == -1 && type->impact_part_name[0] != 0) {
          type->impact_part = PARTLookupType(type->impact_part_name);
        }
        params.impact_part = type->impact_part;
        params.effect_scale = type->effect_scale;
        params.lighting_scale_x = type->lighting_scale.x;
        params.lighting_scale_y = type->lighting_scale.y;
        params.lighting_scale_z = type->lighting_scale.z;
        params.kill_effect = type->kill_effect;
        AddPart(&params);
        if (part_emits[i].enabled != 0) {
          for (sound = 0; sound < 4; ++sound) {
            if (type->sounds[sound] != -1 && type->sound_modes[sound] == 3) {
              PlaySfxById(type->sounds[sound], &part_emits[i].position);
            }
          }
        }
        type->last_used_time = emission_time;
      }
      part_emits[i].time_20 = emission_time;
      emission_time += interval;
    }
  }
  for (i = 0; i <= last_switch_change; ++i) {
    g_unk009f7808[switch_changes[i][0]] = switch_changes[i][1];
  }
}

// from saga-pc gameapi/objectsall.cpp
// STUB: LEGOBATMAN 0x005873a0
void AddVariableShotPARTEffect(i32 effect_index, NUVEC *position, f32 rate,
                               f32 duration, NUMTX *orientation) {
  PARTTYPE_s *type = &part_types[effect_index];
  f32 interval;
  f32 aligned_time;
  f32 emission_time;
  f32 end_time;
  i32 count;
  if (type->name[0] == 0 || type->emission_rate <= 0.0f) {
    return;
  }
  if (rate <= 0.0f) {
    rate = type->emission_rate;
  }
  if (orientation == NULL) {
    orientation = &numtx_identity;
  }
  if (rate != 0.0f) {
    interval = 1.0f / rate;
  } else {
    interval = 0.0f;
  }
  end_time = partglobaltime + duration;
  emission_time = NuFdiv(partglobaltime, interval);
  count = 0;
  aligned_time = (i32)emission_time * interval;
  emission_time = aligned_time + interval;
  for (; end_time >= emission_time && ++count < 100;) {
    AddPartParams params = Default_ADDPART;
    NUVEC part_position;
    NUVEC velocity;
    nuhspecial_s special;
    NUMTX matrix;
    f32 range;
    i16 angle_x;
    i16 angle_y;
    i16 angle_z;
    i32 variant;
    i32 axis;
    i32 sound;
    part_position.x =
        NuRandFloatSeeded(&partseed) * 2.0f * type->position_random.x -
        type->position_random.x;
    part_position.y =
        NuRandFloatSeeded(&partseed) * 2.0f * type->position_random.y -
        type->position_random.y;
    part_position.z =
        NuRandFloatSeeded(&partseed) * 2.0f * type->position_random.z -
        type->position_random.z;
    FUN_006928c0(&part_position, &part_position, orientation);
    NuVecAdd(&part_position, &part_position, position);
    velocity.x = velocity.z = 0.0f;
    velocity.y = type->speed;
    velocity.x +=
        NuRandFloatSeeded(&partseed) * 2.0f * type->velocity_random.x -
        type->velocity_random.x;
    velocity.y +=
        NuRandFloatSeeded(&partseed) * 2.0f * type->velocity_random.y -
        type->velocity_random.y;
    velocity.z +=
        NuRandFloatSeeded(&partseed) * 2.0f * type->velocity_random.z -
        type->velocity_random.z;
    FUN_006928c0(&velocity, &velocity, orientation);
    params.gravity = type->gravity;
    params.position = &part_position;
    params.velocity = &velocity;
    params.bounce = type->bounce;
    if (type->variant_count == 0) {
      variant = 0;
    } else if (type->variant_mode == 0 || type->variant_mode == 1) {
      variant = (i32)((f64)NuRandFloatSeeded(&partseed) * 65535.0) %
                type->variant_count;
    } else {
      variant = 0;
    }
    params.part_id = type->effect_ids[variant];
    if (type->effect_ids[variant] == 9999) {
      params.special = NULL;
    } else if (type->effect_ids[variant] != -1) {
      params.special = &special;
      NuGScnGetSpecial(&special,
                       (NUGSCN *)g_unk00a37380[type->scene_indices[variant]],
                       params.part_id);
    }
    params.fade_time =
        type->lifetime + NuRandFloatSeeded(&partseed) * type->lifetime_random;
    NuMtxSetIdentity(&matrix);
    range = (f32)type->rotation_random[0];
    angle_x = (i16)(i32)(NuRandFloatSeeded(&partseed) * 2.0f * range +
                         type->rotation[0] - range);
    range = (f32)type->rotation_random[1];
    angle_y = (i16)(i32)(NuRandFloatSeeded(&partseed) * 2.0f * range +
                         type->rotation[1] - range);
    range = (f32)type->rotation_random[2];
    angle_z = (i16)(i32)(NuRandFloatSeeded(&partseed) * 2.0f * range +
                         type->rotation[2] - range);
    for (axis = 0; axis < 3; ++axis) {
      params.rotation_parameters[axis] = type->rotation[axis];
      params.rotation_parameters[axis + 3] = type->rotation_random[axis];
    }
    NuMtxRotateX(&matrix, angle_x);
    NuMtxRotateY(&matrix, angle_y);
    NuMtxRotateZ(&matrix, angle_z);
    matrix.m30 = part_position.x;
    matrix.m31 = part_position.y;
    matrix.m32 = part_position.z;
    params.matrix = &matrix;
    params.flags = type->flags & ~0x60000;
    if (type->trail_effects[0] != -1) {
      params.trail_effect_a = type->trail_effects[0];
      params.flags |= 0x40000;
    }
    if (type->trail_effects[1] != -1) {
      params.trail_effect_b = type->trail_effects[1];
      params.flags |= 0x40000;
    }
    if (type->attached_effect != -1) {
      params.effect_id_5c = type->attached_effect;
      params.flags |= 0x20000;
    }
    params.trail_rate_a = type->trail_rates[0];
    params.trail_rate_b = type->trail_rates[1];
    params.impact_effect = type->impact_effect;
    if (type->impact_part == -1 && type->impact_part_name[0] != 0) {
      type->impact_part = PARTLookupType(type->impact_part_name);
    }
    params.impact_part = type->impact_part;
    params.kill_effect = type->kill_effect;
    params.lighting_scale_x = type->lighting_scale.x;
    params.lighting_scale_y = type->lighting_scale.y;
    params.lighting_scale_z = type->lighting_scale.z;
    AddPart(&params);
    for (sound = 0; sound < 4; ++sound) {
      if (type->sounds[sound] != -1 && type->sound_modes[sound] == 3) {
        PlaySfxById(type->sounds[sound], &part_position);
      }
    }
    type->last_used_time = emission_time;
    emission_time += interval;
  }
}

// UpdateParts callees (declared locally; callees proven by address in the
// FUNCTION annotations of their own files).
void DebrisStatusAlwaysOff(i32 *handle);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisOrientationMtx(i32 handle, NUMTX *source);
void FullReflect(NUVEC *normal, NUVEC *movement, NUVEC *result);
i32 AddScaledVariableShotDebrisEffect1(i32 effect, NUVEC *position, i32 rate,
                                       f32 time, i32 a, i32 b, void *c,
                                       f32 scale);
i32 rtlDynamicSetPos(i32 id, NUVEC *position);
void NuVecAddScale(NUVEC *out, NUVEC *a, NUVEC *b, f32 k);
void NuMtxAlignY(NUMTX *m, NUVEC *v);
void NuMtxLookAtY(NUMTX *m, NUVEC *v);
void NuMtxLookAtZ(NUMTX *m, NUVEC *v);
void NuMtxPreRotateX(NUMTX *m, i32 a);
void NuMtxPreRotateY(NUMTX *m, i32 a);
void NuMtxPreRotateZ(NUMTX *m, i32 a);
void NuMemCpy(void *dst, const void *src, u32 count);

// GLOBAL: LEGOBATMAN 0x00a37400
extern i16 g_unk00a37400[4]; // PartPlatformImpactList
// GLOBAL: LEGOBATMAN 0x0095e150
extern f32 g_unk0095e150; // PartCollisionInterval
// GLOBAL: LEGOBATMAN 0x0095e154
extern f32 g_unk0095e154; // PartStopSpeedSquared
// GLOBAL: LEGOBATMAN 0x0095e160
extern i32 g_unk0095e160; // PartRaycastsEnabledPrivate

#define UPDATEPARTS_SET_IDENTITY(m)                                            \
  do {                                                                         \
    f32 *d_ = (f32 *)(m);                                                      \
    f32 *s_ = (f32 *)&vumtx_identity;                                          \
    d_[0] = s_[0];                                                             \
    d_[1] = s_[1];                                                             \
    d_[2] = s_[2];                                                             \
    d_[3] = s_[3];                                                             \
    d_[4] = s_[4];                                                             \
    d_[5] = s_[5];                                                             \
    d_[6] = s_[6];                                                             \
    d_[7] = s_[7];                                                             \
    d_[8] = s_[8];                                                             \
    d_[9] = s_[9];                                                             \
    d_[10] = s_[10];                                                           \
    d_[11] = s_[11];                                                           \
    d_[12] = s_[12];                                                           \
    d_[13] = s_[13];                                                           \
    d_[14] = s_[14];                                                           \
    d_[15] = s_[15];                                                           \
  } while (0)

// from saga gameapi/objectsall.cpp
// STUB: LEGOBATMAN 0x00587950
void UpdateParts(f32 time) {
  i32 i;
  i32 axis;
  i32 angle;
  PartX *part;
  NUVEC velocity;
  NUVEC direction;
  NUMTX mtx;
  partglobaltime += time;
  if (partglobaltime > 900.0) {
    PartTimeSlip();
  }
  FUN_005867a0();
  g_unk00a36278 = 0;
  UpdatePartEmits(time);
  part = (PartX *)Part;
  for (i = 0; i < MAXPARTS; ++i, ++part) {
    if ((part->active & PART_IN_USE) == 0) {
      continue;
    }
    NuMtxCopyInline((f32 *)&part->previous_transform, (f32 *)&part->transform);
    part->scale_time += time;
    if ((part->active & 2) == 0) {
      f32 movement_time = time;
      NUVEC previous_position;
      if ((part->flags & 0x400) == 0) {
        if (time >= part->time_of_impact) {
          if (part->glow_radius < part->radius) {
            part->active = (part->active & ~PART_STATE_SCALING_DOWN) |
                           PART_STATE_SCALING_UP;
          } else {
            part->active &= ~(PART_STATE_SCALING_UP | PART_STATE_SCALING_DOWN);
          }
          if ((part->active & PART_STATE_IMPACT_PENDING) != 0) {
            if ((part->flags & 0x80000) != 0 && (part->active & 0x10) != 0 &&
                g_unk00a36278 < 4) {
              g_unk00a37400[g_unk00a36278++] = part->platform_id;
            }
            if ((part->flags & 0x100) != 0) {
              part->active |= 2;
              if (part->stop_fn != NULL) {
                part->stop_fn(part);
              }
              if ((part->flags & 1) != 0 || (part->active & 0x10) != 0) {
                KillPart((PART_s *)part, 0);
              }
            } else {
              movement_time -= part->time_of_impact;
              part->position.x = part->impact_position.x;
              part->position.y = part->impact_position.y;
              part->position.z = part->impact_position.z;
              FullReflect(&part->impact_normal, &part->velocity,
                          &part->velocity);
              if ((part->flags & 0x80) != 0) {
                PartRandomizeSeedsUnk((char *)part);
              }
              if ((part->flags & 0x100000) != 0) {
                FUN_00584270((char *)part);
              }
              part->velocity.x *= part->bounce;
              part->velocity.z *= part->bounce;
              if (part->impact_normal.y > 0.5f) {
                part->velocity.y *= part->bounce;
                if (part->velocity.x * part->velocity.x +
                        part->velocity.y * part->velocity.y +
                        part->velocity.z * part->velocity.z <
                    g_unk0095e154) {
                  part->active |= 2;
                  if (part->stop_fn != NULL) {
                    part->stop_fn(part);
                  }
                  if ((part->flags & 1) != 0 || (part->active & 0x10) != 0 ||
                      (part->active & PART_STATE_BELOW_CUTOFF) != 0) {
                    KillPart((PART_s *)part, 0);
                  }
                }
              }
            }
            if (part->impact_effect != -1) {
              i32 key = -1;
              NuMtxCopyInline((f32 *)&mtx, (f32 *)&vumtx_identity);
              NuMtxAlignY(&mtx, &part->impact_normal);
              AddScaledFiniteShotDebrisEffect(&key, part->impact_effect,
                                              &part->impact_position, NULL,
                                              NULL, 1, part->effect_scale);
              DebrisOrientationMtx(key, &mtx);
            }
            if (part->impact_part != -1) {
              AddFiniteShotPART(part->impact_part, &part->impact_position, 1);
            }
            if (part->impact_fn != NULL) {
              part->impact_fn(part);
            }
          }
          if (g_unk0095e160 != 0) {
            CastPart(part, g_unk0095e150);
          }
          if ((part->active & PART_STATE_IMPACT_PENDING) != 0 &&
              part->time_of_impact <= movement_time) {
            movement_time = 0.0f;
          }
        }
        part->time_of_impact -= movement_time;
      }
      previous_position.x = part->position.x;
      previous_position.y = part->position.y;
      previous_position.z = part->position.z;
      if (movement_time > 0.0f) {
        if (part->move_fn != NULL) {
          part->move_fn(part, movement_time);
        } else {
          part->position.x += part->velocity.x * movement_time;
          part->position.y += part->velocity.y * movement_time;
          part->velocity.y += part->gravity * movement_time;
          part->position.z += part->velocity.z * movement_time;
        }
      }
      if (part->float_108 != 2000000.0 &&
          ((previous_position.y < part->float_108 &&
            part->position.y >= part->float_108) ||
           (previous_position.y > part->float_108 &&
            part->position.y <= part->float_108))) {
        NUVEC delta;
        NUVEC hit;
        f32 fraction;
        NuVecSub(&delta, &part->position, &previous_position);
        fraction = (part->float_108 - previous_position.y) / delta.y;
        NuVecAddScale(&hit, &previous_position, &delta, fraction);
        if (part->word_204 != -1) {
          i32 key = -1;
          AddScaledFiniteShotDebrisEffect(&key, part->word_204, &hit, NULL,
                                          NULL, 1, part->effect_scale);
        }
        if (part->word_208 != -1) {
          AddFiniteShotPART(part->word_208, &hit, 1);
        }
        if ((part->flags & 0x20000000) != 0) {
          f32 negated_bounce = -part->bounce;
          f32 velocity_y;
          delta.y *= negated_bounce;
          part->velocity.x *= part->bounce;
          velocity_y = part->velocity.y -
                       part->gravity * (1.0 - fraction) * movement_time;
          part->velocity.y = velocity_y * negated_bounce;
          part->velocity.z *= part->bounce;
          NuVecAddScale(&part->position, &hit, &delta, (1.0 - fraction));
          if (part->velocity.x * part->velocity.x +
                  part->velocity.y * part->velocity.y +
                  part->velocity.z * part->velocity.z <
              g_unk0095e154) {
            part->active |= 2;
            if (part->stop_fn != NULL) {
              part->stop_fn(part);
            }
            if ((part->flags & 1) != 0 || (part->active & 0x10) != 0 ||
                (part->active & PART_STATE_BELOW_CUTOFF) != 0) {
              KillPart((PART_s *)part, 0);
            }
          } else {
            part->velocity.y +=
                part->gravity * (1.0 - fraction) * movement_time;
          }
        }
      }
      if ((part->active & PART_STATE_BELOW_CUTOFF) == 0 &&
          part->cutoff_height != 2000000.0 &&
          part->position.y < part->cutoff_height) {
        part->active |= PART_STATE_BELOW_CUTOFF;
      }
      part->collision_min.x = part->position.x - part->radius;
      part->collision_max.x = part->position.x + part->radius;
      part->collision_min.y = part->position.y - part->radius;
      part->collision_max.y = part->position.y + part->radius;
      part->collision_min.z = part->position.z - part->radius;
      part->collision_max.z = part->position.z + part->radius;
      if (((part->active >> 5) & 3) == 1) {
        part->time_step += time;
        part->glow_radius = part->time_step / PARTSCALEUPTIME * part->radius;
        if (part->glow_radius > part->radius) {
          part->glow_radius = part->radius;
          part->active &= ~(PART_STATE_SCALING_UP | PART_STATE_SCALING_DOWN);
        }
      } else if (((part->active >> 5) & 3) == 2) {
        part->time_step -= time;
        if (part->time_step <= 0.0f) {
          KillPart((PART_s *)part, 0);
        } else {
          part->glow_radius = part->time_step / PARTSCALEUPTIME * part->radius;
        }
      }
      if ((part->flags & 0x80) != 0) {
        for (axis = 0; axis < 2; ++axis) {
          angle = (i32)((f32)part->spin_rates[3 + axis] * time);
          switch (part->rotation_axes[axis]) {
          case 1:
            NuMtxPreRotateX(&part->transform, angle);
            break;
          case 2:
            NuMtxPreRotateY(&part->transform, angle);
            break;
          case 3:
            NuMtxPreRotateZ(&part->transform, angle);
            break;
          }
        }
      }
      if ((part->flags & 0x100000) != 0) {
        if (part->spin_rates[0] != 0) {
          NuMtxPreRotateX(&part->transform,
                          (i32)((f32)part->spin_rates[0] * time));
        }
        if (part->spin_rates[1] != 0) {
          NuMtxPreRotateY(&part->transform,
                          (i32)((f32)part->spin_rates[1] * time));
        }
        if (part->spin_rates[2] != 0) {
          NuMtxPreRotateZ(&part->transform,
                          (i32)((f32)part->spin_rates[2] * time));
        }
      }
      if ((part->flags & 0x800) != 0) {
        direction.x = -part->velocity.x;
        direction.y = -part->velocity.y;
        direction.z = -part->velocity.z;
        UPDATEPARTS_SET_IDENTITY(&mtx);
        NuMtxLookAtZ(&mtx, &direction);
        NuMemCpy(&part->transform, &mtx, 0x30);
      }
    }
    if ((part->active & PART_IN_USE) != 0) {
      if ((part->flags & 2) != 0 && part->collision_fn != NULL) {
        part->collision_fn(part);
      }
      if ((part->active & PART_IN_USE) != 0) {
        if (part->update_fn != NULL) {
          part->update_fn(part);
        }
        if (part->time_remaining > 0.0f) {
          part->time_remaining -= time;
          if (part->time_remaining <= 0.0f) {
            KillPart((PART_s *)part, 0);
          }
        }
      }
    }
    if ((part->flags & 0x20000) != 0 && part->debris_handle != NULL) {
      velocity = part->velocity;
      UPDATEPARTS_SET_IDENTITY(&mtx);
      velocity.x = -velocity.x;
      velocity.y = -velocity.y;
      velocity.z = -velocity.z;
      NuMtxLookAtY(&mtx, &velocity);
      DebrisOrientationMtx(*part->debris_handle, &mtx);
      DebrisEmitterPos(*part->debris_handle, part->position.x, part->position.y,
                       part->position.z);
      if (((part->flags & 0x200000) != 0 && (part->active & 2) != 0) ||
          (part->flags & PART_FLAG_DISABLE_DRAW) != 0) {
        DebrisStatusAlwaysOff(part->debris_handle);
      }
    }
    if (time != 0.0f) {
      if ((part->flags & 0x40000) != 0 && part->trail_effect_a != -1 &&
          !((part->flags & 0x200000) != 0 && (part->active & 2) != 0) &&
          (part->flags & PART_FLAG_DISABLE_DRAW) == 0) {
        AddScaledVariableShotDebrisEffect1(
            part->trail_effect_a, &part->position, (i32)(part->trail_rate_a),
            time, 0, 0, NULL, part->effect_scale);
      }
      if ((part->flags & 0x40000) != 0 && part->trail_effect_b != -1 &&
          !((part->flags & 0x200000) != 0 && (part->active & 2) != 0) &&
          (part->flags & PART_FLAG_DISABLE_DRAW) == 0) {
        AddScaledVariableShotDebrisEffect1(
            part->trail_effect_b, &part->position, (i32)(part->trail_rate_b),
            time, 0, 0, NULL, part->effect_scale);
      }
    }
    if (part->lighting_handle != NULL) {
      if ((part->flags & PART_FLAG_DISABLE_DRAW) == 0) {
        rtlDynamicSetPos(*part->lighting_handle, &part->position);
      } else {
        NUVEC offscreen;
        offscreen.x = 10000.0f;
        offscreen.y = 10000.0f;
        offscreen.z = 10000.0f;
        rtlDynamicSetPos(*part->lighting_handle, &offscreen);
      }
    }
    if (part->callback_1b0 != NULL) {
      part->callback_1b0(part);
    }
    part->first_frame = 0;
    if ((part->active & PART_IN_USE) == 0) {
      KillPart((PART_s *)part, 0);
      memset(part, 0, sizeof(PartX));
    }
  }
}

// from saga gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x005886a0
void DrawParts(i32 keep_offscreen) {
  PartX *part = (PartX *)Part;
  i32 i;
  NUMTX scaled;
  NUMTX *matrix;
  NUVEC scale;
  for (i = 0; i < MAXPARTS; ++i, ++part) {
    if ((part->active & PART_IN_USE) == 0 ||
        (part->flags & PART_FLAG_DISABLE_DRAW) != 0) {
      continue;
    }
    if (part->draw_fn != NULL && part->draw_fn(part) == 0) {
      continue;
    }
    if ((part->active & PART_STATE_LIT) != 0) {
      PartRuntimeDirectionalLightsPrivate(
          &part->lighting[3], &part->lighting[0], &part->lighting[4],
          &part->lighting[1], &part->lighting[5], &part->lighting[2]);
      PCGlobalLightingState.ambient = part->lighting[6];
      NuRndrSetAmbientLightPS(&part->lighting[6]);
    } else if ((part->active & PART_STATE_LIGHT_SCALE) != 0) {
      PCGlobalLightingState.ambient = part->lighting[6];
      NuRndrSetAmbientLightPS(&part->lighting[6]);
    }
    part->active &= ~PART_STATE_DRAWN;
    matrix = &part->transform;
    if (part->particle_scale != 1.0f) {
      NuMtxCopyInline((f32 *)&scaled, (f32 *)matrix);
      matrix = &scaled;
      scale.z = part->particle_scale;
      scale.x = scale.y = scale.z;
      NuMtxPreScale(matrix, &scale);
    }
    if (part->source_special != NULL &&
        NuSpecialDrawAt(&part->special, matrix) != 0) {
      part->active |= 0x600;
    } else if (keep_offscreen == 0 &&
               ((part->flags & PART_FLAG_KEEP_OFF_SCREEN) == 0 ||
                (part->active & PART_STATE_BELOW_CUTOFF) != 0)) {
      KillPart((PART_s *)part, 0);
    }
  }
}

// from saga gameapi/objectsall.cpp; close, see brain/fn/00588850.md
// STUB: LEGOBATMAN 0x00588850
i32 CreateScaledPARTEffect(i32 effect_index, f32 requested_scale) {
  i32 closest_index;
  i32 i;
  i32 result = 0;
  f32 ratio;
  f32 closest_distance;
  if (effect_index < 0) {
    return -1;
  }
  if (effect_index >= 128) {
    return -1;
  }
  if (part_types[effect_index].effect_ids[0] == -1) {
    return -1;
  }
  if (part_types[effect_index].scale != 1.0f) {
    effect_index = part_types[effect_index].source_type;
    if (part_types[effect_index].effect_ids[0] == -1) {
      return -1;
    }
  }
  if (requested_scale == 1.0f) {
    result = effect_index;
  }
  if (requested_scale < 0.01f) {
    requested_scale = 0.01f;
  }

  if (result == 0) {
    ratio = requested_scale / part_types[effect_index].scale;
    if (ratio <= 1.0f) {
      ratio = 1.0f - ratio;
    } else {
      ratio = ratio - 1.0f;
    }
    closest_index = effect_index;
    closest_distance = ratio;
    for (i = 0; i < 128; ++i) {
      if (part_types[i].effect_ids[0] != -1 &&
          part_types[i].source_type == (u32)effect_index) {
        ratio = requested_scale / part_types[i].scale;
        ratio = ratio <= 1.0f ? 1.0f - ratio : ratio - 1.0f;
        if (ratio < closest_distance) {
          closest_index = i;
          closest_distance = ratio;
        }
      }
    }
    if (closest_index != 0 && closest_distance < 1.1f) {
      return closest_index;
    }
    for (i = 0; i < 128; ++i) {
      PARTTYPE_s *scaled;
      PARTTYPE_s *source;
      if (part_types[i].effect_ids[0] != -1) {
        continue;
      }
      scaled = &part_types[i];
      source = &part_types[effect_index];
      *scaled = *source;
      FUN_00585ee0(i, requested_scale);
      scaled->last_used_time = partglobaltime;
      scaled->scale = requested_scale;
      scaled->source_type = effect_index;
      if (strlen(source->name) > 12) {
        char shortened[16];
        sprintf(shortened, "%s", source->name);
        shortened[12] = '\0';
        sprintf(scaled->name, "%s%03d", shortened, i);
      } else {
        sprintf(scaled->name, "%s%03d", source->name, i);
      }
      ++g_unk00a37410;
      result = i;
      break;
    }
    if (result == 0) {
      result = closest_index;
    }
  }
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00588c30
void AddScaledVariableShotPARTEffect(i32 effect, NUVEC *position, f32 rate,
                                     f32 time, NUMTX *orientation, f32 scale) {
  i32 scaled = CreateScaledPARTEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotPARTEffect(scaled, position, rate, time, orientation);
  }
}

// FUNCTION: LEGOBATMAN 0x00588c70
void Unk_00588c70(void) {}
