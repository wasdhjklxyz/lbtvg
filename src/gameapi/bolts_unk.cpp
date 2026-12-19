// gameapi/bolts_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "sfx_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "../nu2api/numath/numtx.h"
#include "gameapi_types.h"

void FUN_006921e0(NUMTX *m, i32 *a);

// FUNCTION: LEGOBATMAN 0x005e7c20
static inline void BoltsMtxSetRotationXY(NUMTX *m, i32 x, i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005e7c80
static void NuMtxSetRotationYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005e7d20
static void NuMtxRotateXInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005e7df0
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005e7b10
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005e7b30
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005e7c10
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005e7c40
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005e7c60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#if 0
#include "gameobject_unk.h"

#include "../nu2api/numath/numtx.h"

#include "../nu2api/nu3d/nuspecial.h"

struct BOLTSYS {
    BOLTTYPE_s *types;
    i32 count;
    void (*stop_targeting)(GameObject_s *, NUVEC *);
    void (*debris)(BOLT_s *, NUVEC *, i32, NUVEC *, i32);
    void (*shoot_origin)(GameObject_s *, NUVEC *);
    i32 (*shoot_direction)(GameObject_s *, NUVEC *);
    i32 (*hit_part)(BOLT_s *, PART_s *);
    i32 (*alternate_fire)(GameObject_s *, i32);
};

struct BOLT_s {
    BOLTTYPE_s *type;
    GameObject_s *owner;      // 0x04
    NUMTX orientation;        // 0x08, decoded shot matrix
    NUMTX effect_orientation; // 0x48, quarter-turn X composed with shot rotation
    NUVEC position;           // 0x88
    NUVEC previous_position;  // 0x94
    NUVEC velocity;           // 0xa0
    NUVEC field_0xac;
    NUVEC ray_end; // 0xb8, unclipped ray endpoint
    f32 scale;     // 0xc4
    f32 time;      // 0xc8
    f32 speed;
    f32 lifetime;         // 0xd0
    f32 radius;           // 0xd4
    f32 collision_radius; // 0xd8
    f32 ray_time;         // 0xdc
    f32 ray_radius;       // 0xe0
    f32 field_0xe4;
    f32 field_0xe8;
    f32 acceleration_y; // 0xec
    u32 flags;          // 0xf0
    u16 surface_x_rotation;
    u16 surface_z_rotation;
    u16 hit_flags;       // 0xf8, passed to ObjHitObj
    i16 hit_platform;    // 0xfa
    i16 hit_debris;      // 0xfc
    i16 hit_part_debris; // 0xfe
    u8 active;           // 0x100
    u8 type_id;          // 0x101
    u8 field_0x102;
    u8 index; // 0x103
    i8 field_0x104;
    i8 field_0x105;
    u8 pad_0x106[2];
    NUVEC bounds_min;            // 0x108, position minus collision radius
    NUVEC bounds_max;            // 0x114, position plus collision radius
    NUVEC hit_normal;            // 0x120, platform deflection normal
    NUVEC dogfight_hit_position; // 0x12c
};

struct BOLTTYPE_s {
    char name[16];
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1c;
    f32 field_20;
    f32 field_24;
    union {
        i32 field_28;
        i16 object_ids[2];
    };
    union {
        i32 field_2c;
        struct {
            i16 shadow_object_id;
            i16 debris_id;
        };
    };
    union {
        i32 field_30;
        i16 moving_debris[2];
    };
    union {
        i32 field_34;
        i16 moving_debris_counts[2];
    };
    i16 field_38;
    i16 field_3a;
    u8 field_3c;
    u8 field_3d;
    u16 field_3e;
    u32 field_40;
    void (*init_callback)(BOLT_s *);              // 0x44
    void (*update_callback)(BOLT_s *);            // 0x48
    void (*end_callback)(BOLT_s *);               // 0x4c
    void (*ricochet_callback)(BOLT_s *, NUVEC *); // 0x50
    f32 (*scale_callback)(BOLT_s *);              // 0x54
    char *shoot_sfx;
    char *hit_sfx;
    u32 field_60;
    i16 shoot_sfx_id;
    i16 hit_sfx_id;
    union {
        u8 pad_68[0x3c];
        struct {
            nuhspecial_s object_special;
            nuhspecial_s glow_special;
            nuhspecial_s reference_object_special;
            nuhspecial_s reference_glow_special;
            nuhspecial_s shadow_special;
        } specials;
    };
};

i32 GetSfxId(const char *name);

BOLTSYS *BoltSys = &BoltSys_Default;

static __used__ void Bolt_Debris_Default(BOLT_s *bolt, nuvec_s *points, int point, nuvec_s *, int);

static __used__ void Bolt_GetShootOrigin_Default(GameObject_s *object, nuvec_s *position);

static __used__ i32 Bolt_GetShootDirection_Default(GameObject_s *object, nuvec_s *direction);

static BOLTSYS BoltSys_Default = {
    &GlobalBoltType_Default,        1,    NULL, Bolt_Debris_Default, Bolt_GetShootOrigin_Default,
    Bolt_GetShootDirection_Default, NULL, NULL};

BOLTTYPE_s GlobalBoltType_Default = {"null", 4.0f, 2.0f, 0.0f, 0.125f, 1.0f, 0.1f, -1,   -1,   -1,   0, -1, 0,  1,
                                     255,    0,    0,    NULL, NULL,   NULL, NULL, NULL, NULL, NULL, 0, -1, -1, {}};

#endif

#include "../nu2api/numath/numtx.h"

typedef struct nufpar_s NUFPAR;
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);

struct nufpar_s {
  unsigned char pad0[0x910];
  char *word_buf; // 0x910
};
struct nugscn_s;
struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

// The keyword parsers' view of a bolt type (PC layout).
struct BoltTypeKw_s {
  char name[16];                  // 0x00
  f32 speed;                      // 0x10
  f32 duration;                   // 0x14
  f32 gravity;                    // 0x18
  f32 radius;                     // 0x1c
  f32 scale;                      // 0x20
  f32 scaletime;                  // 0x24
  i16 debris_shoot;               // 0x28
  i16 debris_hit[3];              // 0x2a
  i16 debris_moving[2];           // 0x30
  i16 debris_moving_count[2];     // 0x34
  i16 part_hit;                   // 0x38
  u8 damage;                      // 0x3a
  i8 reflect_type;                // 0x3b
  i32 rand_angle;                 // 0x3c
  void (*fn[5])(struct bolt_s *); // 0x40, callbacks (BoltSys_FixUpBoltTypes)
  u8 pad54[0x58 - 0x54];
  unsigned __int64 flags; // 0x58
  i16 sfx_shoot;          // 0x60
  i16 sfx_hit;            // 0x62
  f32 target_dist_near;   // 0x64, squared
  f32 target_dist_mid;    // 0x68, squared
  u16 target_deg_near;    // 0x6c
  u16 target_deg_mid;     // 0x6e
  u16 target_deg_far;     // 0x70
  u8 pad72[0x74 - 0x72];
  nuhspecial_s obj;          // 0x74
  nuhspecial_s glow_obj;     // 0x80
  nuhspecial_s ref_obj;      // 0x8c
  nuhspecial_s ref_glow_obj; // 0x98
  nuhspecial_s shadow_obj;   // 0xa4
};

struct BoltTypeKw_s;
struct BoltObj_s;

typedef struct bolt_s {        // size 0x138
  struct BoltTypeKw_s *type;   // 0x000
  struct BoltObj_s *owner;     // 0x004
  NUMTX orientation;           // 0x008
  NUMTX effect_orientation;    // 0x048
  NUVEC position;              // 0x088
  NUVEC previous_position;     // 0x094
  NUVEC velocity;              // 0x0a0
  NUVEC direction;             // 0x0ac
  NUVEC ray_end;               // 0x0b8
  f32 scale;                   // 0x0c4
  f32 time;                    // 0x0c8
  f32 speed;                   // 0x0cc
  f32 lifetime;                // 0x0d0
  f32 radius;                  // 0x0d4
  f32 collision_radius;        // 0x0d8
  f32 ray_time;                // 0x0dc
  f32 ray_radius;              // 0x0e0
  f32 floor_height;            // 0x0e4
  f32 reflection_height;       // 0x0e8
  f32 acceleration_y;          // 0x0ec
  unsigned __int64 flags;      // 0x0f0
  u32 hit_flags;               // 0x0f8
  u16 surface_x_rotation;      // 0x0fc
  u16 surface_z_rotation;      // 0x0fe
  i16 hit_platform;            // 0x100
  u8 active;                   // 0x102
  u8 type_id;                  // 0x103
  u8 drawn;                    // 0x104
  u8 index;                    // 0x105
  i8 impact_surface;           // 0x106
  i8 owner_surface;            // 0x107
  NUVEC bounds_min;            // 0x108
  NUVEC bounds_max;            // 0x114
  NUVEC hit_normal;            // 0x120
  NUVEC dogfight_hit_position; // 0x12c
} BOLT;

typedef i32 NUANG;

void FindAnglesXY(NUVEC *, u16 *, u16 *);

void NuMtxSetRotationX(NUMTX *matrix, NUANG angle);

void NuMtxRotateY(NUMTX *matrix, NUANG angle);

void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);

i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
i32 TerrainPlatId(void);
i32 NewRayCastGetImpactTerrainType(void);
void NewRayCastGetImpactNormal(NUVEC *normal);
extern "C" void PlatOnOff(i32 index, i32 enabled);

// GLOBAL: LEGOBATMAN 0x00ac75c0
extern BOLT g_unk00ac75c0[32];
// GLOBAL: LEGOBATMAN 0x00ac9cc0
extern i32 g_unk00ac9cc0;
// GLOBAL: LEGOBATMAN 0x00ac9cd8
extern f32 g_unk00ac9cd8;
// GLOBAL: LEGOBATMAN 0x00ac9cdc
extern f32 g_unk00ac9cdc;

// FUNCTION: LEGOBATMAN 0x005e7ec0
extern "C" void Bolts_Reset() {
  memset(g_unk00ac75c0, 0, sizeof(g_unk00ac75c0));
  g_unk00ac9cd8 = 0.0f;
  g_unk00ac9cdc = 0.0f;
  g_unk00ac9cc0 = 0;
}

struct BoltModel_s {
  u8 pad0[0x14];
  void *points_of_interest[1]; // 0x14
};

struct BoltGameChar_s {
  u8 pad0[0x13c];
  u32 flags_13c; // 0x13c
  u8 pad140[0x148 - 0x140];
  u32 flags_148; // 0x148
  u8 pad14c[0x1ec - 0x14c];
  i8 weapon_joints[4];       // 0x1ec
  i8 weapon_shoot_joints[4]; // 0x1f0
};

struct BoltCharData_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  BoltGameChar_s *game_character; // 0x24
};

struct BoltObj_s {
  u8 pad0[0x50 - 0x0];
  BoltModel_s *model;        // 0x50
  BoltCharData_s *char_data; // 0x54
  u8 pad58[0x68 - 0x58];
  NUVEC velocity; // 0x68
  u8 pad74[0x80 - 0x74];
  NUVEC collision_position; // 0x80
  u8 pad8c[0x1dc - 0x8c];
  f32 bounds_radius;      // 0x1dc
  f32 bounds_half_height; // 0x1e0
  u8 pad1e4[0x1f8 - 0x1e4];
  u32 flags_1f8; // 0x1f8
  u32 flags_1fc; // 0x1fc
  u8 pad200[0x24c - 0x200];
  u8 player_index; // 0x24c
  u8 pad24d[0x254 - 0x24d];
  u8 model_draw_result; // 0x254
  u8 pad255[0x257 - 0x255];
  u8 dead; // 0x257
  u8 pad258[0x9d0 - 0x258];
  u16 context_animation; // 0x9d0
  u8 pad9d2[0x9db - 0x9d2];
  u8 character_context; // 0x9db
  u8 pad9dc[0xb2c - 0x9dc];
  NUVEC hand_position; // 0xb2c
  u8 padb38[0xb98 - 0xb38];
  NUMTX locator_matrices[16]; // 0xb98
  u8 padf98[0x1108 - 0xf98];
  NUVEC attack_target_position; // 0x1108
  NUVEC attack_target_velocity; // 0x1114
  u8 pad1120[0x11f4 - 0x1120];
  f32 hit_cooldown[5]; // 0x11f4
  u8 pad1208[0x130c - 0x1208];
  u32 flags_130c; // 0x130c
  u8 pad1310[0x131b - 0x1310];
  u8 shot_flags; // 0x131b
  u8 pad131c[0x1364 - 0x131c];
  NUVEC script_target_position;          // 0x1364
  NUVEC previous_script_target_position; // 0x1370
  u8 pad137c[0x13b8 - 0x137c];
  struct BoltObj_s *aim_target; // 0x13b8
  u8 pad13bc[0x140c - 0x13bc];
  u32 portal_flags; // 0x140c
  u32 flags_1410;   // 0x1410
  u8 pad1414[0x15bc - 0x1414];
  i16 level_object_index; // 0x15bc
  u8 pad15be[0x15c2 - 0x15be];
  u8 movement_mode; // 0x15c2
  u8 pad15c3[0x1648 - 0x15c3];
};

// FUNCTION: LEGOBATMAN 0x005e7ef0
static i32 Bolt_RayCastPrivate(BOLT *bolt, NUVEC *start, NUVEC *movement) {
  NUVEC end;
  NuVecAdd(&end, start, movement);
  BoltObj_s *owner = bolt->owner;
  i32 platform = -1;
  if (owner && owner->level_object_index != -1) {
    platform = owner->level_object_index;
    PlatOnOff(platform, 0);
  }
  i32 hit;
  if (NewRayCastScaleYMask(start, movement, 0.0f, 1.0f, 0, 0) != 0) {
    bolt->hit_platform = (i16)TerrainPlatId();
    bolt->impact_surface = (i8)NewRayCastGetImpactTerrainType();
    NuVecAdd(&bolt->dogfight_hit_position, start, movement);
    NewRayCastGetImpactNormal(&bolt->hit_normal);
    hit = 1;
  } else {
    bolt->hit_platform = -1;
    bolt->impact_surface = -1;
    hit = 0;
  }
  if (platform != -1) {
    PlatOnOff(platform, 1);
  }
  bolt->ray_end = end;
  IgnoreWallSplines = 0;
  return hit;
}

// FUNCTION: LEGOBATMAN 0x005e7fe0
static void Bolt_GeneratePointsPrivate(BOLT *bolt, NUVEC *points) {
  points[1] = bolt->position;
  if (!(bolt->flags & 0x200)) {
    NUVEC offset = {0, 0, bolt->collision_radius + bolt->collision_radius};
    NuVecMtxRotate(&offset, &offset, &bolt->orientation);
    NuVecSub(&points[0], &bolt->position, &offset);
    NuVecAdd(&points[2], &bolt->position, &offset);
  }
}

// FUNCTION: LEGOBATMAN 0x005e8060
static void Bolt_OrientationPrivate(BOLT *bolt) {
  u16 x;
  u16 y;
  FindAnglesXY(&bolt->direction, &x, &y);
  NuMtxSetRotationX(&bolt->effect_orientation, x + 0x4000);
  NuMtxRotateY(&bolt->effect_orientation, y);
  NuMtxSetRotationX(&bolt->orientation, x);
  NuMtxRotateY(&bolt->orientation, y);
}

// FUNCTION: LEGOBATMAN 0x005e80d0
BOLT *Bolt_Alloc() {
  BOLT *bolt = NULL;
  i32 attempts = 0;
  while (g_unk00ac75c0[g_unk00ac9cc0].active != 0 &&
         (g_unk00ac75c0[g_unk00ac9cc0].flags & 8) != 0 && attempts < 32) {
    if (++g_unk00ac9cc0 == 32) {
      g_unk00ac9cc0 = 0;
    }
    ++attempts;
  }
  if (attempts <= 32) {
    bolt = &g_unk00ac75c0[g_unk00ac9cc0];
    g_unk00ac9cc0 = (g_unk00ac9cc0 + 1) % 32;
  }
  return bolt;
}

// temporary same-TU callers so the statics take their register conventions
static i32 Bolt_HitBlowupPrivate(BOLT *bolt, NUVEC *points, NUVEC *minimum,
                                 NUVEC *maximum, f32 radius, u8 *hit_flags);
void BoltsDummy(BOLT *b, NUVEC *p, NUVEC *q) {
  Bolt_RayCastPrivate(b, p, q);
  Bolt_RayCastPrivate(b, q, p);
  Bolt_GeneratePointsPrivate(b, p);
  Bolt_GeneratePointsPrivate(b, q);
  Bolt_OrientationPrivate(b);
  Bolt_OrientationPrivate(b + 1);
  Bolt_HitBlowupPrivate(b, 0, 0, 0, 0.0f, 0);
  Bolt_HitBlowupPrivate(b, p, q, q, 1.0f, 0);
}

// FUNCTION: LEGOBATMAN 0x005e81c0
void Bolt_Reflect(nuvec_s *normal, nuvec_s *dir, nuvec_s *out) {
  f32 d = 2.0f * (normal->x * dir->x + normal->y * dir->y + normal->z * dir->z);
  out->x = dir->x - normal->x * d;
  out->y = dir->y - d * normal->y;
  out->z = dir->z - normal->z * d;
}

// FUNCTION: LEGOBATMAN 0x005e8430
void Bolt_PlayHitSfx(BOLT *bolt) {
  i16 sfx = bolt->type->sfx_hit;
  if (sfx == (i16)0xfffe)
    return;
  if (sfx != (i16)0xffff) {
    GameAudio_PlaySfxById(sfx, &bolt->position, 0, 0);
    return;
  }
  GameAudio_PlaySfx(0x3b, &bolt->position, 0, 0);
}

struct BoltSlotFind {
  char pad0[4];
  void *owner;
  char pad8[0x88 - 8];
  nuvec_s pos;
  char pad94[0x102 - 0x94];
  u8 active;
  u8 type;
  char pad104[0x138 - 0x104];
};
extern f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern "C" i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction,
                                   nuvec_s *center, f32 radius_squared,
                                   f32 *distance_squared);
i32 LineIntersectCircle(nuvec_s *origin, nuvec_s *direction, nuvec_s *center,
                        f32 radius_squared);

// FUNCTION: LEGOBATMAN 0x005e8470
BOLT *FindIncomingBolt(BoltObj_s *object, i32 check_owner, i32 mark_hit) {
  f32 radius;
  f32 nearest;
  BOLT *result;
  BOLT *bolt;
  f32 half_speed;
  f32 limit;
  f32 distance;
  i32 index;
  radius = object->bounds_half_height > object->bounds_radius
               ? object->bounds_half_height
               : object->bounds_radius;
  result = NULL;
  radius = radius * radius;
  nearest = 100000000.0f;
  bolt = g_unk00ac75c0;
  for (index = 0; index < 32; ++index, ++bolt) {
    if (bolt->active == 0) {
      continue;
    }
    if (check_owner != 0 && bolt->owner != NULL &&
        (bolt->owner->flags_1fc & 1) != 0 &&
        (bolt->owner->flags_1fc & 0x1000) != 0 && bolt->owner->dead == 0 &&
        bolt->owner->player_index != 0xff) {
      continue;
    }
    half_speed = (f32)((f64)bolt->speed * 0.5);
    distance = NuVecDistSqr(&bolt->position, &object->collision_position, NULL);
    limit = half_speed * half_speed;
    if (distance < limit &&
        LineIntersectSphere(&bolt->position, &bolt->direction,
                            &object->collision_position, radius, NULL) &&
        distance < nearest) {
      nearest = distance;
      result = bolt;
    }
  }
  if (result != NULL && mark_hit != 0) {
    radius = (f32)((f64)object->bounds_radius * 0.75);
    radius = radius * radius;
    if (LineIntersectCircle(&result->position, &result->direction,
                            &object->collision_position, radius)) {
      object->flags_130c |= 0x4000;
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x005e8620
BoltSlotFind *FUN_005e8620(i32 type, nuvec_s *pos, void *owner) {
  f32 best = 1000000.0f;
  BoltSlotFind *found;
  BoltSlotFind *s;
  i32 i;
  i = 0;
  s = (BoltSlotFind *)g_unk00ac75c0;
  found = 0;
  for (; i < 32; i++, s++) {
    if (s->active != 0 && (type == -1 || s->type == type) &&
        (owner == 0 || s->owner == owner)) {
      if (pos == 0) {
        return s;
      }
      f32 d = NuVecDistSqr(&s->pos, pos, 0);
      if (d < best) {
        best = d;
        found = s;
      }
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005e86d0
void Bolt_End(BOLT *bolt, i32 run_callback) {
  bolt->active = 0;
  if (run_callback != 0 && bolt->type != 0) {
    void (*end_callback)(BOLT *) = bolt->type->fn[2];
    if (end_callback != 0) {
      end_callback(bolt);
    }
  }
}

struct Unk5e9370Inner {
  char pad0[0x24c];
  u8 kind;
};
struct Unk5e9370Obj {
  u32 f0;
  Unk5e9370Inner *inner;
};

// FUNCTION: LEGOBATMAN 0x005e9370
i32 Unk_005e9370(Unk5e9370Obj *o) {
  Unk5e9370Inner *p = o->inner;
  if (p) {
    u8 k = p->kind;
    if (k == 0) {
      return 4;
    }
    if (k == 1) {
      return 5;
    }
  }
  return 3;
}

struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

struct Unk5e95a0Data {
  u8 pad0[0x2a];
  i16 effects[3];
  u8 pad30[0x38 - 0x30];
  u16 part;
};
struct Unk5e95a0 {
  Unk5e95a0Data *data;
  u8 pad4[0x88 - 4];
  nuvec_s partpos;
  u8 pad94[0xf0 - 0x94];
  unsigned __int64 flags;
};

// FUNCTION: LEGOBATMAN 0x005e95a0
void FUN_005e95a0(Unk5e95a0 *obj, nuvec_s *positions, i32 mode) {
  i32 handle;
  i32 i;
  i32 k;
  WorldInfo_CurrentlyActive();
  if (mode == -1) {
    mode = 1;
  }
  for (i = 0; i < 3; i++) {
    if (obj->flags & 0x20000200) {
      if (mode == -1) {
        if (i != 1) {
          continue;
        }
      } else if (mode != i) {
        continue;
      }
    } else if (mode != -1 && mode != i) {
      continue;
    }
    nuvec_s *pos = positions + i;
    for (k = 0; k < 3; k++) {
      handle = -1;
      AddFiniteShotDebrisEffect(&handle, obj->data->effects[k], pos, 1);
    }
  }
  if (obj->data->part != 0xffff) {
    AddFiniteShotPART((i16)obj->data->part, &obj->partpos, 1);
  }
}

#if 0

// from saga legoapi/items/collect/bolts.cpp
// (parked) 0x005e9790 BoltSys_Init
// two-pass bolttype parser with default fn pointers to same-TU statics; not
// attempted
void BoltSys_Init(BOLTSYS *system) {
    for (i32 i = 0; i < system->count; ++i) {
        BOLTTYPE_s *type = &system->types[i];
        type->shoot_sfx_id = -1;
        if (type->shoot_sfx != NULL) {
            type->shoot_sfx_id = GetSfxId(type->shoot_sfx);
            type = &system->types[i];
        }
        type->hit_sfx_id = -1;
        if (type->hit_sfx != NULL)
            type->hit_sfx_id = GetSfxId(type->hit_sfx);
    }
    BoltSys = system;
    if (system->debris == NULL)
        system->debris = Bolt_Debris_Default;
    if (system->shoot_origin == NULL)
        system->shoot_origin = Bolt_GetShootOrigin_Default;
    if (system->shoot_direction == NULL)
        system->shoot_direction = Bolt_GetShootDirection_Default;
}
#endif

// GLOBAL: LEGOBATMAN 0x00ac7598
static BoltTypeKw_s *BT_bolttype;

// FUNCTION: LEGOBATMAN 0x005e8790
void BT_speed(NUFPAR *parser) { BT_bolttype->speed = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x005e87b0
void BT_duration(NUFPAR *parser) {
  BT_bolttype->duration = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x005e87d0
void BT_radius(NUFPAR *parser) { BT_bolttype->radius = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x005e87f0
void BT_scale(NUFPAR *parser) { BT_bolttype->scale = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x005e8810
void BT_scaletime(NUFPAR *parser) {
  BT_bolttype->scaletime = NuFabs(NuFParGetFloat(parser));
}

// FUNCTION: LEGOBATMAN 0x005e8840
void BT_gravity(NUFPAR *parser) {
  BT_bolttype->gravity = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x005e8860
void BT_rand_angle(NUFPAR *parser) {
  BT_bolttype->rand_angle = (i32)(NuFParGetFloat(parser) * 182.04445f);
}

// FUNCTION: LEGOBATMAN 0x005e8ed0
void BT_damage(NUFPAR *parser) { BT_bolttype->damage = NuFParGetInt(parser); }

// FUNCTION: LEGOBATMAN 0x005e8ef0
void BT_nodeflect(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x100ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f10
void BT_converge(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x400ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f30
void BT_canonlyhitplayers(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x80ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f50
void BT_no_terrain(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 4ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f60
void BT_no_collide(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x10000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f80
void BT_trooper_bolt(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x80000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8fa0
void BT_single_debris(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x20000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8fc0
void BT_bolt_water(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x200000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8fd0
void BT_torpedo(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x400000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8fe0
void BT_typea(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x4000000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8ff0
void BT_typeb(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x8000000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e9010
void BT_typec(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x10000000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e9030
void BT_typed(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x20000000000ull;
}

struct BoltFlagName_s {
  char *name;
  u32 pad4;
  unsigned __int64 flag;
};

i32 NuFParGetWord(NUFPAR *parser);
i32 NuStrLen(const char *s);
i32 NuStrCpy(char *dst, const char *src);
int NuStrICmp(const char *a, const char *b);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
i32 GetSfxId(char *name);
i32 PARTLookupType(char *name);
i32 Unk0055fe40(char *name);

struct BTWorld_s {
  u8 pad0[0x138];
  i32 i138; // 0x138
  u8 pad13c[0x140 - 0x13c];
  nugscn_s *current_gscn; // 0x140
  u8 pad144[0x4c28 - 0x144];
  BoltTypeKw_s bolt_types[8]; // 0x4c28
};

// GLOBAL: LEGOBATMAN 0x00ac7590
extern nugscn_s *BT_scene;
// GLOBAL: LEGOBATMAN 0x00ac75a8
extern BTWorld_s *BT_worldinfo;
// GLOBAL: LEGOBATMAN 0x00ac75ac
extern i32 g_unk00ac75ac;
// GLOBAL: LEGOBATMAN 0x00ac75a4
static i32 BT_gdeb_moving_count;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
extern nugscn_s *area_scene;
extern nugscn_s *vehicle_scene;
// GLOBAL: LEGOBATMAN 0x00961d10
extern BoltFlagName_s g_unk00961d10[];

// GLOBAL: LEGOBATMAN 0x00961c60
extern BoltTypeKw_s GlobalBoltType_Default;
// GLOBAL: LEGOBATMAN 0x00961f10
extern u8 BoltType_ConfigKeywords[];

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x005e8700
// Adds a bolt type to the first free world slot (inlined on the Mac); type in
// eax, the world on the stack.
static void Unk005e8700(BoltTypeKw_s *type, BTWorld_s *world) {
  if (type == 0)
    return;
  for (i32 i = 0; i < 8; i++) {
    if (NuStrLen(world->bolt_types[i].name) == 0) {
      world->bolt_types[i] = *type;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e8750
void BT_name(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) <= 15)
    NuStrCpy(BT_bolttype->name, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005e8890
void BT_sceneconfig(NUFPAR *parser) {
  nugscn_s *scene;
  BT_scene = things_scene;
  if (NuFParGetWord(parser) == 0)
    return;
  if (NuStrICmp(parser->word_buf, "level") == 0) {
    if (BT_worldinfo == 0)
      return;
    scene = BT_worldinfo->current_gscn;
  } else if (NuStrICmp(parser->word_buf, "area") == 0) {
    scene = area_scene;
  } else if (NuStrICmp(parser->word_buf, "vehicle") == 0) {
    scene = vehicle_scene;
  } else {
    return;
  }
  if (scene != 0)
    BT_scene = scene;
}

// FUNCTION: LEGOBATMAN 0x005e8920
void BT_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0) {
    if (NuSpecialFind(BT_scene, &BT_bolttype->obj, parser->word_buf, 1) != 0)
      BT_bolttype->ref_obj = BT_bolttype->obj;
  }
}

// FUNCTION: LEGOBATMAN 0x005e89a0
void BT_ref_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0)
    NuSpecialFind(BT_scene, &BT_bolttype->ref_obj, parser->word_buf, 1);
}

// FUNCTION: LEGOBATMAN 0x005e8a00
void BT_glow_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0) {
    if (NuSpecialFind(BT_scene, &BT_bolttype->glow_obj, parser->word_buf, 1) !=
        0)
      BT_bolttype->ref_glow_obj = BT_bolttype->glow_obj;
  }
}

// FUNCTION: LEGOBATMAN 0x005e8a80
void BT_ref_glow_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0)
    NuSpecialFind(BT_scene, &BT_bolttype->ref_glow_obj, parser->word_buf, 1);
}

// FUNCTION: LEGOBATMAN 0x005e8ae0
void BT_shadow_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0)
    NuSpecialFind(BT_scene, &BT_bolttype->shadow_obj, parser->word_buf, 1);
}

// FUNCTION: LEGOBATMAN 0x005e8b40
void BT_debris_shoot(NUFPAR *parser) {
  if (g_unk00ac75ac != 0 && NuFParGetWord(parser) != 0 &&
      NuStrICmp(parser->word_buf, "none") != 0)
    BT_bolttype->debris_shoot = Unk0055fe40(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005e8b90
void BT_debris_hit(NUFPAR *parser) {
  i32 i;
  if (g_unk00ac75ac != 0 && NuFParGetWord(parser) != 0 &&
      NuStrICmp(parser->word_buf, "none") != 0) {
    for (i = 0; i < 3; i++) {
      if (BT_bolttype->debris_hit[i] == -1)
        break;
    }
    if (i < 3)
      BT_bolttype->debris_hit[i] = Unk0055fe40(parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x005e8c10
void BT_debris_moving(NUFPAR *parser) {
  if (g_unk00ac75ac != 0 && BT_gdeb_moving_count < 2 &&
      NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
    BT_bolttype->debris_moving[BT_gdeb_moving_count] =
        Unk0055fe40(parser->word_buf);
    i32 count = (i32)NuFParGetFloat(parser);
    BT_bolttype->debris_moving_count[BT_gdeb_moving_count] = abs(count);
    BT_gdeb_moving_count++;
  }
}

// FUNCTION: LEGOBATMAN 0x005e8ca0
void BT_part_hit(NUFPAR *parser) {
  if (BT_worldinfo != 0 && NuFParGetWord(parser) != 0 &&
      NuStrICmp(parser->word_buf, "none") != 0)
    BT_bolttype->part_hit = PARTLookupType(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005e8cf0
void BT_sfx_shoot(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0)
    BT_bolttype->sfx_shoot = GetSfxId(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005e8d40
void BT_sfx_hit(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "none") != 0)
      BT_bolttype->sfx_hit = GetSfxId(parser->word_buf);
    else
      BT_bolttype->sfx_hit = -2;
  }
}

// FUNCTION: LEGOBATMAN 0x005e8da0
void BT_TargetDist_Near(NUFPAR *parser) {
  f64 d = NuFParGetFloat(parser);
  BT_bolttype->target_dist_near = d * d;
}

// FUNCTION: LEGOBATMAN 0x005e8dc0
void BT_TargetDist_Mid(NUFPAR *parser) {
  f64 d = NuFParGetFloat(parser);
  BT_bolttype->target_dist_mid = d * d;
}

// FUNCTION: LEGOBATMAN 0x005e8de0
void BT_TargetDeg_Near(NUFPAR *parser) {
  BT_bolttype->target_deg_near = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

// FUNCTION: LEGOBATMAN 0x005e8e30
void BT_TargetDeg_Mid(NUFPAR *parser) {
  BT_bolttype->target_deg_mid = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

// FUNCTION: LEGOBATMAN 0x005e8e80
void BT_TargetDeg_Far(NUFPAR *parser) {
  BT_bolttype->target_deg_far = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

// FUNCTION: LEGOBATMAN 0x005e9050
void BT_NoOffscreenCull(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x20ull;
}

// FUNCTION: LEGOBATMAN 0x005e9060
void BT_flags(NUFPAR *parser) {
  while (NuFParGetWord(parser) != 0) {
    for (BoltFlagName_s *f = g_unk00961d10; f->name != 0; f++) {
      if (NuStrICmp(parser->word_buf, f->name) == 0) {
        BoltTypeKw_s *bolt_type = BT_bolttype;
        bolt_type->flags |= f->flag;
        break;
      }
    }
  }
}

// The bolt system's view used by the BoltType lookups.
// One BoltTypeFixUp_* entry: callbacks patched into a named bolt type.
struct BTFixUp_s {
  char *name;                     // 0x00
  i32 *id;                        // 0x04, receives the type id
  void (*fn[5])(struct bolt_s *); // 0x08, copied to the type at 0x40
};

struct BTSys_s {
  BoltTypeKw_s *types; // 0x0
  BTFixUp_s *fixups;   // 0x4
  i32 count;           // 0x8
  u8 pad0c[4];
  void (*debris)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32); // 0x10
  void (*shoot_origin)(struct BoltObj_s *, NUVEC *);           // 0x14
  i32 (*shoot_direction)(struct BoltObj_s *, NUVEC *,
                         struct BoltTypeKw_s *);  // 0x18
  i32 (*hit_part)(struct bolt_s *, void *);       // 0x1c
  i32 (*alternate_fire)(struct BoltObj_s *, i32); // 0x20
};

// Raw view of the per-character runtime data (0x240 bytes).
struct BTCharData_s {
  u8 pad000[0x1c4];
  i16 bolt_type;        // 0x1c4, resolved id
  i16 bolt_type_config; // 0x1c6
  u8 pad1c8[0x240 - 0x1c8];
};

// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern BTCharData_s *g_unk00acb82c;

// GLOBAL: LEGOBATMAN 0x00962094
extern BTSys_s *BoltSys;

struct BTVec_s {
  i32 x, y, z;
};

// Raw view of GameObject_s for the default shoot origin.
struct BTObject_s {
  u8 pad00[0x5a];
  u16 facing_angle; // 0x5a
  u8 pad5c[0x80 - 0x5c];
  BTVec_s collision_position; // 0x80
  u8 pad8c[0xb0 - 0x8c];
  f32 collision_height; // 0xb0
};

i32 qrand();

// FUNCTION: LEGOBATMAN 0x005e90e0
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world) {
  if (id >= 0 && id < BoltSys->count)
    return &BoltSys->types[id];
  if (world != 0 && id >= BoltSys->count && id < BoltSys->count + 8)
    return &world->bolt_types[id - BoltSys->count];
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e9130
BoltTypeKw_s *BoltType_FindByName(char *name, BTWorld_s *world) {
  if (NuStrLen(name) != 0) {
    if (world != 0) {
      for (i32 i = 7; i >= 0; i--) {
        if (NuStrICmp(name, world->bolt_types[i].name) == 0)
          return &world->bolt_types[i];
      }
    }
    for (i32 i = BoltSys->count + 7; i >= 0; i--) {
      if (BoltSys->types == 0)
        return 0;
      if (NuStrICmp(name, BoltSys->types[i].name) == 0)
        return &BoltSys->types[i];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e91f0
i32 BoltType_FindIDByName(char *name, BTWorld_s *world) {
  if (NuStrLen(name) != 0) {
    if (world != 0) {
      for (i32 i = 7; i >= 0; i--) {
        if (NuStrICmp(name, world->bolt_types[i].name) == 0)
          return BoltSys->count + i;
      }
    }
    for (i32 i = BoltSys->count + 7; i >= 0; i--) {
      if (NuStrICmp(name, BoltSys->types[i].name) == 0)
        return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005e92b0
void Bolt_GetShootOrigin_Default(BTObject_s *object, BTVec_s *position) {
  *position = object->collision_position;
}

// Body in nutrig_unk.h: this TU's copy of the static.
// FUNCTION: LEGOBATMAN 0x005e7b70
static f32 NuSinApprox(i32 angle);

struct BOLTTYPE_s;

// FUNCTION: LEGOBATMAN 0x005e92e0
u16 Bolt_GetShootDirection_Default(BTObject_s *object, nuvec_s *direction,
                                   BOLTTYPE_s *type) {
  if (direction != NULL) {
    direction->x = NuSinApprox(object->facing_angle);
    direction->y = 0.0f;
    direction->z = NuSinApprox(object->facing_angle + 0x4000);
  }
  return object->facing_angle;
}

// FUNCTION: LEGOBATMAN 0x005e9670
void BoltSys_FixUpBoltTypes(BTWorld_s *world) {
  if (BoltSys == 0)
    return;
  for (BTFixUp_s *fix = BoltSys->fixups; fix != 0 && fix->name != 0; fix++) {
    BoltTypeKw_s *type = BoltType_FindByName(fix->name, world);
    if (type != 0) {
      if (fix->id != 0)
        *fix->id = BoltType_FindIDByName(fix->name, world);
      type->fn[0] = fix->fn[0];
      type->fn[1] = fix->fn[1];
      type->fn[2] = fix->fn[2];
      type->fn[3] = fix->fn[3];
      type->fn[4] = fix->fn[4];
    }
  }
  for (i32 i = 0; i < CHARCOUNT; i++) {
    g_unk00acb82c[i].bolt_type = g_unk00acb82c[i].bolt_type_config;
    if (world != 0 && g_unk00acb82c[i].bolt_type_config != -1)
      g_unk00acb82c[i].bolt_type = BoltType_FindIDByName(
          BoltType_FindByID(g_unk00acb82c[i].bolt_type_config, world)->name,
          world);
  }
}

// from saga-pc legoapi/bolts.cpp
// FUNCTION: LEGOBATMAN 0x005e9330
f32 Bolt_ObjTargetPosYAdjust(BTObject_s *object) {
  f32 height = object->collision_height;
  f64 random = qrand();
  return (f32)(random * ((height * 2.0f) / 65535.0) - height);
}

void *NuMemCpy(void *dst, const void *src, u32 size);
extern "C" void EdFileSwapEndianess16(void *data);

// One pooled network message buffer; `references` is the use count that
// NETMESSAGE's constructor claims and destructor drops.
struct NETMESSAGE_DATA {
  u8 bytes[0x4b0];
  u32 references; // 0x4b0
};
// GLOBAL: LEGOBATMAN 0x009cb360
extern NETMESSAGE_DATA g_unk009cb360[4];

struct NETMESSAGE {
  char *data; // 0x0, NETMESSAGE_DATA *
  u32 read;   // 0x4
  u32 write;  // 0x8

  NETMESSAGE(u32 offset);
  ~NETMESSAGE();
  __declspec(noinline) void Write16(void *src);
  __declspec(noinline) void Write32(void *src);
  void Read16(void *dst);
  void Read32(void *dst);
  void ReadS16(void *dst);
  void Write(const void *src, i32 size, i32 count);
  void Read(const void *dst, i32 size, i32 count);
};

// FUNCTION: LEGOBATMAN 0x005e99e0
void NETMESSAGE::Write16(void *src) {
  if (data != 0) {
    NuMemCpy(data + write, src, 2);
    EdFileSwapEndianess16(data + write);
    write += 2;
  }
}

extern "C" void EdFileSwapEndianess32(void *data);

// FUNCTION: LEGOBATMAN 0x005e9a20
void NETMESSAGE::Write32(void *src) {
  if (data != 0) {
    NuMemCpy(data + write, src, 4);
    EdFileSwapEndianess32(data + write);
    write += 4;
  }
}

// FUNCTION: LEGOBATMAN 0x005e9a60
void NETMESSAGE::Read16(void *dst) {
  if (data != 0) {
    NuMemCpy(dst, data + read, 2);
    EdFileSwapEndianess16(dst);
    read += 2;
  }
}

// FUNCTION: LEGOBATMAN 0x005e9a90
void NETMESSAGE::Read32(void *dst) {
  if (data != 0) {
    NuMemCpy(dst, data + read, 4);
    EdFileSwapEndianess32(dst);
    read += 4;
  }
}

// FUNCTION: LEGOBATMAN 0x005e9ac0
void NETMESSAGE::ReadS16(void *dst) {
  if (data != 0) {
    NuMemCpy(dst, data + read, 2);
    EdFileSwapEndianess16(dst);
    read += 2;
  }
}

// FUNCTION: LEGOBATMAN 0x005e9b00
void NETMESSAGE::Write(const void *src, i32 size, i32 count) {
  if (data == 0)
    return;
  i32 total = size * count;
  NuMemCpy(data + write, src, total);
  if (size > 1) {
    u8 *p = (u8 *)data + write;
    for (i32 i = 0; i < count; i++) {
      switch (size) {
      case 2:
        EdFileSwapEndianess16(p);
        break;
      case 4:
        EdFileSwapEndianess32(p);
        break;
      }
      p += size;
    }
  }
  write += total;
}

// FUNCTION: LEGOBATMAN 0x005e9b90
void NETMESSAGE::Read(const void *dst, i32 size, i32 count) {
  if (data == 0)
    return;
  i32 total = size * count;
  NuMemCpy((void *)dst, data + read, total);
  if (size > 1) {
    u8 *p = (u8 *)dst;
    for (i32 i = 0; i < count; i++) {
      switch (size) {
      case 2:
        EdFileSwapEndianess16(p);
        break;
      case 4:
        EdFileSwapEndianess32(p);
        break;
      }
      p += size;
    }
  }
  read += total;
}

static NETMESSAGE_DATA *NetMessageAlloc() {
  NETMESSAGE_DATA *p = g_unk009cb360;
  do {
    if (!(p->references > 0u)) {
      p->references = 1;
      return p;
    }
    p++;
  } while (p != g_unk009cb360 + 4);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005eadb0
NETMESSAGE::NETMESSAGE(u32 offset) {
  data = (char *)NetMessageAlloc();
  read = offset;
  write = offset;
}

// FUNCTION: LEGOBATMAN 0x005eae20
NETMESSAGE::~NETMESSAGE() {
  NETMESSAGE_DATA *t = (NETMESSAGE_DATA *)data;
  if (t) {
    if (t->references > 1) {
      t->references = t->references - 1;
    } else {
      t->references = 0;
    }
  }
}

// STUB: LEGOBATMAN 0x005eabf0
// orig keeps reading_type and the parser in stack slots; ours uses edi
void BoltTypes_Configure(BTWorld_s *world, char *config) {
  memset(world->bolt_types, 0, sizeof(world->bolt_types));
  NUFPAR *parser = NuFParCreateMem("bolttypes", config, 0xffff);
  if (parser == 0)
    return;
  NuFParPushCom(parser, BoltType_ConfigKeywords);
  BoltTypeKw_s type;
  i32 reading_type = 0;
  while (NuFParGetLine(parser)) {
    if (NuFParGetWord(parser) == 0)
      continue;
    if (reading_type) {
      if (NuStrICmp(parser->word_buf, "bolttype_end") == 0) {
        reading_type = 0;
        if (type.name[0] != 0)
          Unk005e8700(&type, world);
      } else {
        NuFParInterpretWord(parser);
      }
    } else if (NuStrICmp(parser->word_buf, "bolttype_start") == 0) {
      BT_scene = things_scene;
      BT_bolttype = &type;
      type = GlobalBoltType_Default;
      reading_type = 1;
      BT_worldinfo = world;
      g_unk00ac75ac = world->i138;
      type.name[0] = 0;
      type.debris_moving[0] = -1;
      type.debris_moving[1] = -1;
      BT_gdeb_moving_count = 0;
    }
  }
  NuFParDestroy(parser);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_bolts_unk(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_bolts_unk(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005e7d20(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

struct BoltPart_s {
  u8 pad0[0x30];
  NUVEC position; // 0x30
  u8 pad3c[0x80 - 0x3c];
  NUVEC velocity;      // 0x80
  NUVEC collision_min; // 0x8c
  NUVEC collision_max; // 0x98
  u8 padA4[0xe4 - 0xa4];
  f32 collision_radius; // 0xe4
  u8 pade8[0x10c - 0xe8];
  u32 flags; // 0x10c
  u8 pad110[0x148 - 0x110];
  u8 active; // 0x148
  u8 pad149[0x250 - 0x149];
};

// GLOBAL: LEGOBATMAN 0x00a361b0
extern BoltPart_s *Part;
// GLOBAL: LEGOBATMAN 0x0095e148
extern i32 MAXPARTS;

struct nupad_s;
struct BoltPad_s {
  nupad_s *pad; // 0x00
};
struct BoltPlayerRef_s {
  u8 pad0[0x112c];
  BoltPad_s *pad112c; // 0x112c
};
void KillPart(BoltPart_s *part, i32 reason);
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float scale_a, nuvec_s *position_b,
                              float radius_b, float scale_b);

// FUNCTION: LEGOBATMAN 0x005e93a0
BoltPart_s *Bolt_HitParts(BOLT *bolt, NUVEC *points, NUVEC *minimum,
                          NUVEC *maximum, f32 radius, i32 reason) {
  BoltPart_s *part = Part;
  i32 i;
  i32 point;

  for (i = 0; i < MAXPARTS; ++i, ++part) {
    if (!(part->active & 1)) {
      continue;
    }
    if (!(part->flags & 0x08000000) && (part->flags & 0xa) != 0xa) {
      continue;
    }
    if (part->collision_max.x < minimum->x ||
        part->collision_min.x > maximum->x ||
        part->collision_max.z < minimum->z ||
        part->collision_min.z > maximum->z ||
        part->collision_max.y < minimum->y ||
        part->collision_min.y > maximum->y) {
      continue;
    }
    for (point = 2; point >= 0; --point) {
      if ((bolt->flags & 0x200) && point != 1) {
        continue;
      }
      if (SphereSphereOverlapScaleY(&part->position, part->collision_radius,
                                    part->collision_radius, &points[point],
                                    radius, radius)) {
        BoltSys->debris(bolt, points, point, &part->velocity, 0);
        Bolt_PlayHitSfx(bolt);
        if (bolt->owner && (bolt->owner->flags_1fc & 1)) {
          NewRumble(*(nupad_s **)((BoltPlayerRef_s *)bolt->owner)->pad112c,
                    0.7f, 0);
        }
        bolt->active = 0;
        if (bolt->type) {
          void (*end_callback)(BOLT *) = bolt->type->fn[2];
          if (end_callback) {
            end_callback(bolt);
          }
        }
        if (BoltSys->hit_part && BoltSys->hit_part(bolt, part) == 1) {
          return part;
        }
        KillPart(part, reason);
        return part;
      }
    }
  }
  return NULL;
}

struct BoltTerSurface_s {
  u32 pad0;
  u32 flags; // 0x4
  u32 pad8[5];
};
// GLOBAL: LEGOBATMAN 0x009623c8
extern BoltTerSurface_s TerSurface[32];
// GLOBAL: LEGOBATMAN 0x00aa0558
extern i32 i_temp_xrot;
// GLOBAL: LEGOBATMAN 0x00ab0568
extern u16 temp_yrot;
// GLOBAL: LEGOBATMAN 0x00ac9ccc
extern i32 g_unk00ac9ccc;
i32 qrand();
BOLT *Bolt_Add(BoltObj_s *owner, NUVEC *position, NUMTX *matrix, i32 type_id,
               u32 hit_flags);
f32 NuVecNorm(NUVEC *out, NUVEC *v);

// FUNCTION: LEGOBATMAN 0x005e8210
void Bolt_AddDeflectedBolt(BOLT *bolt, NUVEC *incoming, NUVEC *normal,
                           u8 *processed) {
  BoltTypeKw_s *type = bolt->type;
  NUVEC reflected;
  NUVEC position;
  NUMTX matrix;
  i32 type_id;
  f64 offset;
  if (type->flags & 0x100000) {
    return;
  }
  f32 twice_dot = (normal->x * incoming->x + normal->y * incoming->y +
                   normal->z * incoming->z) *
                  2.0f;
  reflected.x = incoming->x - normal->x * twice_dot;
  reflected.y = incoming->y - normal->y * twice_dot;
  reflected.z = incoming->z - normal->z * twice_dot;
  NuVecNorm(&reflected, &reflected);
  FindAnglesXY(&reflected, NULL, NULL);
  if (bolt->impact_surface < 0 || bolt->impact_surface >= 32 ||
      !(TerSurface[bolt->impact_surface].flags & 0x800)) {
    i_temp_xrot +=
        (i32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 10922.0 - 5461.0);
    temp_yrot +=
        (i16)(u16)((f64)qrand() * (f64)(1.0f / 65535.0f) * 10922.0 - 5461.0);
  }
  BoltsMtxSetRotationXY(&matrix, i_temp_xrot, (u16)temp_yrot);
  if (type->reflect_type < 0 || type->reflect_type >= BoltSys->count) {
    type_id = bolt->type_id;
  } else {
    type_id = type->reflect_type;
  }
  offset = (f64)1.01f * bolt->ray_radius;
  position = bolt->position;
  position.x = (f32)(position.x + reflected.x * offset);
  position.y = (f32)(position.y + reflected.y * offset);
  position.z = (f32)(position.z + reflected.z * offset);
  g_unk00ac9ccc = 1;
  BOLT *created = Bolt_Add(NULL, &position, &matrix, type_id, bolt->hit_flags);
  if (created) {
    created->flags |= 0x10000000;
    if (processed) {
      processed[created->index] = 1;
    }
  }
}

i32 GizmoBlowUp_Hit(BoltObj_s *owner, NUVEC *points, i32 count, f32 radius,
                    NUVEC *minimum, NUVEC *maximum, BOLT *bolt, i32 as_bolt,
                    u8 *hit_flags);

// FUNCTION: LEGOBATMAN 0x005e9e10
static i32 Bolt_HitBlowupPrivate(BOLT *bolt, NUVEC *points, NUVEC *minimum,
                                 NUVEC *maximum, f32 radius, u8 *hit_flags) {
  NUVEC *hit_points;
  i32 count;
  if (bolt->flags & 0x200) {
    hit_points = &points[1];
    count = 1;
  } else {
    hit_points = points;
    count = 3;
  }
  if (GizmoBlowUp_Hit(bolt->owner, hit_points, count, radius, minimum, maximum,
                      bolt, 1, hit_flags)) {
    BoltSys->debris(bolt, points, -1, NULL, 0);
    if (bolt->owner) {
      NewRumble(*(nupad_s **)((BoltPlayerRef_s *)bolt->owner)->pad112c, 0.6f,
                0);
    }
    Bolt_End(bolt, 1);
    Bolt_PlayHitSfx(bolt);
    return 1;
  }
  return 0;
}

struct BoltLevel_s {
  u8 pad0[0xd0];
  f32 reflection_y; // 0xd0
};
struct BoltWorld_s {
  u8 pad0[0x12c];
  BoltLevel_s *level; // 0x12c
};

int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);
void NuMtxPreScale(NUMTX *m, NUVEC *s);
void NuMtxTranslate(NUMTX *m, NUVEC *v);
void NuMtxSetScale(NUMTX *m, NUVEC *s);
i32 MatrixReflectionVU0_AXISY(NUMTX *matrix, f32 plane, f32 reflect_y,
                              NUMTX *out);
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;

// FUNCTION: LEGOBATMAN 0x005ea960
void Bolts_Draw(BoltWorld_s *world) {
  NUVEC scale = {0.0f, 0.0f, 0.0f};
  for (BOLT *bolt = g_unk00ac75c0; bolt != g_unk00ac75c0 + 32; ++bolt) {
    if (bolt->active == 0) {
      continue;
    }
    BoltTypeKw_s *type = bolt->type;
    f32 size = bolt->scale;
    NUMTX matrix = bolt->effect_orientation;
    if (bolt->time < type->scaletime) {
      if ((type->flags & 0x2000000) != 0) {
        scale.y = size;
      } else {
        scale.y = (bolt->time / type->scaletime) * size;
      }
      if ((bolt->flags & 0x200) != 0) {
        scale.x = scale.z = scale.y;
      } else {
        scale.x = scale.z = size;
      }
      NuMtxPreScale(&matrix, &scale);
    } else if (bolt->scale != 1.0f) {
      scale.x = scale.y = scale.z = size;
      NuMtxPreScale(&matrix, &scale);
    }
    NuMtxTranslate(&matrix, &bolt->position);
    i32 drawn[2];
    drawn[0] = NuSpecialExistsFn(&type->obj)
                   ? NuSpecialDrawAt(&type->obj, &matrix)
                   : 0;
    drawn[1] = NuSpecialExistsFn(&type->glow_obj)
                   ? NuSpecialDrawAt(&type->glow_obj, &matrix)
                   : 0;
    if ((f64)bolt->reflection_height != 2000000.0) {
      NUMTX reflection;
      if (MatrixReflectionVU0_AXISY(&matrix, bolt->reflection_height,
                                    world->level->reflection_y, &reflection)) {
        if (NuSpecialExistsFn(&type->ref_obj)) {
          NuSpecialDrawAt(&type->ref_obj, &reflection);
        }
        if (NuSpecialExistsFn(&type->ref_glow_obj)) {
          NuSpecialDrawAt(&type->ref_glow_obj, &reflection);
        }
      }
    }
    if ((f64)bolt->floor_height != 2000000.0) {
      scale.x = scale.z = scale.y;
      NuMtxSetScale(&matrix, &scale);
      NuMtxRotateZInline((f32 *)&matrix, bolt->surface_z_rotation);
      NuMtxRotateXInline((f32 *)&matrix, bolt->surface_x_rotation);
      NUMTX *shadow_matrix = &matrix;
      matrix.m30 = bolt->position.x;
      matrix.m31 = (f32)((f64)bolt->floor_height + (f64)0.005f);
      matrix.m32 = bolt->position.z;
      NuSpecialDrawAt(&type->shadow_obj, shadow_matrix);
    }
    if (drawn[0] != 0 || drawn[1] != 0) {
      bolt->drawn = 1;
    } else if (Paused == 0 && bolt->drawn != 0 && (bolt->flags & 0x20) == 0) {
      bolt->active = 0;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00960894
extern BTWorld_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern BoltObj_s *Obj;
void Bolt_Init(BOLT *bolt, NETMESSAGE &message);

// STUB: LEGOBATMAN 0x005ebf50
BOLT *Bolt_Add(BoltObj_s *owner, NUVEC *position, NUMTX *matrix, i32 type_id,
               u32 hit_flags) {
  BoltTypeKw_s *type = BoltType_FindByID(type_id, WORLD);
  BOLT *bolt = NULL;
  if (type != NULL && NuSpecialExistsFn(&type->obj) != 0) {
    bolt = Bolt_Alloc();
    if (bolt != NULL) {
      u16 owner_index = owner != NULL ? (u16)(owner - Obj) : 0xffff;
      NETMESSAGE message(32);
      message.Write16(&owner_index);
      if (message.data != NULL) {
        char *d = message.data;
        u32 w = message.write;
        u8 *p = (u8 *)d + w;
        NuMemCpy(p, position, 12);
        for (i32 i = 0; i < 3; ++i, p += 4)
          EdFileSwapEndianess32(p);
        w += 12;
        p = (u8 *)d + w;
        NuMemCpy(p, matrix, 64);
        for (i32 i = 0; i < 16; ++i, p += 4)
          EdFileSwapEndianess32(p);
        w += 64;
        message.write = w;
      }
      message.Write32(&type_id);
      message.Write32(&hit_flags);
      Bolt_Init(bolt, message);
    }
  }
  return bolt;
}

struct BoltCtxEntry_s {
  u32 id;
  u32 flags; // 0x4
};
// GLOBAL: LEGOBATMAN 0x00a94780
extern BoltCtxEntry_s *g_unk00a94780;
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x00aa0560
extern u16 g_unk00aa0560;
// GLOBAL: LEGOBATMAN 0x00961c5c
extern f32 BoltShootParameter;
// GLOBAL: LEGOBATMAN 0x00ac7594
extern i32 g_unk00ac7594;
// GLOBAL: LEGOBATMAN 0x00ac75b0
extern NUVEC g_unk00ac75b0;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
f32 NuVecDist(NUVEC *a, NUVEC *b, NUVEC *d);
f32 NuVecXZDist(NUVEC *a, NUVEC *b, NUVEC *d);
i32 NuAtan2D(f32 dx, f32 dz);
void CalculateInterceptVector(NUVEC *origin, NUVEC *target, NUVEC *velocity,
                              f32 speed, NUVEC *out, NUVEC *extra);
void NuMtxPreRotateY(NUMTX *m, i32 a);

// STUB: LEGOBATMAN 0x005ecdc0
void Bolt_Shoot(BoltObj_s *object, i32 type_id, i32 fire_flags) {
  i32 bolts[5];
  i32 bolt_count;
  i32 used_locator;
  u32 used_locators;
  i32 sound_count;
  BoltTypeKw_s *type;
  bolt_count = 0;
  used_locator = 0;
  used_locators = 0;
  type = BoltType_FindByID(type_id, WORLD);
  sound_count = 0;
  unsigned __int64 flags = type->flags;
  f32 speed = type->speed;
  f32 duration = type->duration;
  NUVEC aimed_position;
  NUVEC adjusted_position;
  NUVEC delta;
  NUVEC target_velocity;
  NUVEC origin;
  NUVEC direction;
  NUVEC *target_position;
  NUVEC *intercept_position;
  NUVEC *velocity;
  f32 target_distance;
  i16 sounds[8];
  NUVEC sound_positions[8];
  i32 index;
  i32 heading;

  if (object->flags_1fc & 0x80) {
    flags |= 0x20;
    if (object->player_index == 0)
      flags |= 1;
    else if (object->player_index == 1)
      flags |= 2;
  }
  if (object->flags_1410 & 0x80)
    flags |= 0x40;
  aimed_position = object->attack_target_position;
  BoltSys->shoot_origin(object, &origin);
  heading = (u16)BoltSys->shoot_direction(object, &direction, type);
  if ((i8)object->character_context != -1 &&
      object->context_animation != 0xffff) {
    u32 anim_flags = g_unk00a94780[(i16)object->context_animation].flags;
    if (anim_flags & 0x4000)
      heading += 0x4000;
    else if (anim_flags & 0x2000)
      heading += 0xc000;
    else if (anim_flags & 0x8000)
      heading += 0x8000;
  }
  if (object->flags_130c & 0x800) {
    if ((object->portal_flags & 0x80000) == 0 && object->aim_target == NULL &&
        object->player_index != 0xff &&
        (object->attack_target_velocity.x != 0.0f ||
         object->attack_target_velocity.y != 0.0f ||
         object->attack_target_velocity.z != 0.0f)) {
      target_distance = duration * speed;
      NuVecSub(&adjusted_position, &aimed_position, &origin);
      NuVecNorm(&adjusted_position, &adjusted_position);
      NuVecScale(&adjusted_position, &adjusted_position, target_distance);
      NuVecAdd(&aimed_position, &origin, &adjusted_position);
    } else {
      target_distance = NuVecDist(&origin, &aimed_position, NULL);
    }
  } else {
    target_distance = 0.0f;
  }
  target_position = NULL;
  intercept_position = NULL;
  velocity = NULL;
  if (object->portal_flags & 0x80000) {
    target_position = intercept_position = &object->script_target_position;
    if ((object->portal_flags & 0x100000) == 0 &&
        (object->portal_flags & 0x200000)) {
      NuVecSub(&target_velocity, &object->script_target_position,
               &object->previous_script_target_position);
      NuVecScale(&target_velocity, &target_velocity, 1.0f / FRAMETIME);
      velocity = &target_velocity;
    }
  } else if (object->aim_target != NULL) {
    BoltObj_s *target = object->aim_target;
    intercept_position = &target->collision_position;
    velocity = &target->velocity;
    if ((object->char_data->model_flags & 0x2000) == 0 &&
        (object->flags_1f8 & 1)) {
      adjusted_position = target->collision_position;
      adjusted_position.y += Bolt_ObjTargetPosYAdjust((BTObject_s *)target);
      target_position = &adjusted_position;
    } else {
      target_position = &target->collision_position;
    }
  } else if (object->flags_130c & 0x800) {
    target_position = intercept_position = &aimed_position;
  }
  for (index = 0; index < 5; ++index) {
    NUVEC *shot_position;
    NUMTX matrix;
    BOLT *bolt;
    i32 locator;
    if ((fire_flags == 1 && index == 1) || (fire_flags == 2 && index == 0) ||
        index == -1)
      continue;
    if (BoltSys->alternate_fire != NULL &&
        BoltSys->alternate_fire(object, index) == 0)
      continue;
    locator = -1;
    if (index == 4) {
      if (used_locator != 0)
        break;
      shot_position = &origin;
    } else {
      if (object->model_draw_result == 0)
        continue;
      if (g_unk00962144 != 0 &&
          (object->char_data->game_character->flags_148 & 0x80000000) !=
              0x80000000 &&
          (object->char_data->model_flags & 0x2000) == 0 &&
          (object->char_data->game_character->flags_13c & 0x800) == 0) {
        if (index != 0 && (fire_flags != 2 || used_locator != 0))
          continue;
        shot_position = &object->hand_position;
      } else {
        locator = object->char_data->game_character->weapon_shoot_joints[index];
        if (locator == -1 || object->model->points_of_interest[locator] == NULL)
          locator = object->char_data->game_character->weapon_joints[index];
        if (locator == -1 || object->model->points_of_interest[locator] == NULL)
          continue;
        if (used_locators & (1 << locator))
          continue;
        used_locators |= 1 << locator;
        shot_position = (NUVEC *)&object->locator_matrices[locator].m30;
      }
      used_locator = 1;
      if (shot_position == NULL)
        continue;
    }
    if ((flags & 0x600000) != 0) {
      u16 pitch;
      if ((flags & 0x40000000) != 0 && (object->flags_1fc & 0x80) == 0 &&
          object->aim_target != NULL) {
        f32 distance = NuVecXZDist(&object->aim_target->collision_position,
                                   &object->collision_position, NULL);
        f32 degrees;
        if (distance > 2.0f)
          distance = 2.0f;
        degrees = (flags & 0x200000) != 0 ? -10.0f : -20.0f;
        degrees = degrees * distance * 0.5;
        pitch = (u16)(i32)(((f64)degrees * 65536.0) / 360.0);
      } else {
        pitch = (flags & 0x200000) != 0 ? 0xf8e4 : 0xf1c8;
      }
      if (target_position != NULL)
        heading = (u16)NuAtan2D(target_position->x - shot_position->x,
                                target_position->z - shot_position->z);
      BoltsMtxSetRotationXY(&matrix, pitch, (u16)heading);
    } else if (target_position != NULL) {
      if (velocity != NULL && (object->portal_flags & 0x200000))
        CalculateInterceptVector(shot_position, intercept_position, velocity,
                                 speed, &delta, NULL);
      else
        NuVecSub(&delta, target_position, shot_position);
      FindAnglesXY(&delta, NULL, NULL);
      BoltsMtxSetRotationXY(&matrix, g_unk00aa0560, temp_yrot);
    } else if (flags & 0x800000000ULL) {
      locator = object->char_data->game_character->weapon_shoot_joints[index];
      if (locator != -1 && object->model->points_of_interest[locator] != NULL) {
        matrix = object->locator_matrices[locator];
        NuMtxPreRotateY(&matrix, 0x8000);
      } else {
        NuMtxSetRotationYInline((f32 *)&matrix, heading);
      }
    } else if (object->movement_mode == 4) {
      FindAnglesXY(&direction, NULL, NULL);
      BoltsMtxSetRotationXY(&matrix, g_unk00aa0560, temp_yrot);
    } else {
      NuMtxSetRotationYInline((f32 *)&matrix, heading);
    }
    g_unk00ac9ccc = 1;
    bolt = Bolt_Add(object, shot_position, &matrix, type_id, 0);
    if (bolt != NULL)
      bolts[bolt_count++] = bolt->index;
    if (g_unk00ac7594 != -1 && sound_count < 8) {
      sounds[sound_count] = (i16)g_unk00ac7594;
      sound_positions[sound_count++] = g_unk00ac75b0;
    }
    if ((type->flags & 0x2000000000ULL) != 0 && locator != -1)
      object->hit_cooldown[index] = BoltShootParameter;
  }
  object->shot_flags |= 1;
  if (sound_count > 0) {
    i32 sound = sound_count > 1 ? qrand() / (0xffff / sound_count + 1) : 0;
    GameAudio_PlaySfxById(sounds[sound], &sound_positions[sound], 0, 0);
  }
  if ((object->flags_130c & 0x800) != 0 && bolt_count > 1) {
    for (index = 0; index < bolt_count; ++index) {
      BOLT *bolt = &g_unk00ac75c0[bolts[index]];
      f32 distance = bolt->speed * bolt->lifetime;
      f32 factor = NuFdiv(target_distance, distance);
      f32 lifetime = factor * type->duration;
      if (bolt->lifetime > lifetime)
        bolt->lifetime = lifetime;
    }
  }
}

void Bolt_HitGameObjectRC(NETMESSAGE &message);

// Same layout as NETMESSAGE, but every member inlines (the original inlines
// them here).
struct NetMessageInl {
  char *data;
  u32 read;
  u32 write;
  __forceinline NetMessageInl(u32 offset) {
    data = (char *)NetMessageAlloc();
    read = offset;
    write = offset;
  }
  __forceinline ~NetMessageInl() {
    NETMESSAGE_DATA *t = (NETMESSAGE_DATA *)data;
    if (t) {
      if (t->references > 1) {
        t->references = t->references - 1;
      } else {
        t->references = 0;
      }
    }
  }
  __forceinline void Write16(void *src) {
    if (data != 0) {
      NuMemCpy(data + write, src, 2);
      EdFileSwapEndianess16(data + write);
      write += 2;
    }
  }
  __forceinline void Write32(void *src) {
    if (data != 0) {
      NuMemCpy(data + write, src, 4);
      EdFileSwapEndianess32(data + write);
      write += 4;
    }
  }
  __forceinline void Write(const void *src, i32 size, i32 count) {
    if (data == 0)
      return;
    i32 total = size * count;
    NuMemCpy(data + write, src, total);
    if (size > 1) {
      u8 *p = (u8 *)data + write;
      for (i32 i = 0; i < count; i++) {
        switch (size) {
        case 2:
          EdFileSwapEndianess16(p);
          break;
        case 4:
          EdFileSwapEndianess32(p);
          break;
        }
        p += size;
      }
    }
    write += total;
  }
};

// STUB: LEGOBATMAN 0x005eae50
i32 Bolt_HitGameObject(BOLT *bolt, BoltObj_s *object, NUVEC *points,
                       NUVEC *minimum, NUVEC *maximum, f32 radius,
                       u8 *hit_flags) {
  NUVEC center = object->collision_position;
  i32 hit;
  for (hit = 2; hit >= 0; --hit) {
    NUVEC point;
    if ((bolt->flags & 0x200) != 0 && hit != 1)
      continue;
    point = points[hit];
    if ((bolt->flags & 0x8000000) != 0 && bolt->time >= bolt->type->scaletime) {
      center.y = 0.0f;
      point.y = 0.0f;
    }
    if (SphereSphereOverlapScaleY(&center, object->bounds_radius,
                                  object->bounds_half_height, &point, radius,
                                  radius)) {
      u16 bolt_index = (u16)(bolt - g_unk00ac75c0);
      u16 object_index = (u16)(object - Obj);
      NetMessageInl message(32);
      if (message.data != NULL) {
        char *d = message.data;
        u32 w = message.write;
        NuMemCpy(d + w, &bolt_index, 2);
        EdFileSwapEndianess16(d + w);
        w += 2;
        NuMemCpy(d + w, &object_index, 2);
        EdFileSwapEndianess16(d + w);
        w += 2;
        for (i32 n = 0; n < 3; ++n) {
          u8 *p = (u8 *)d + w;
          NuMemCpy(p, &points[n], 12);
          for (i32 i = 0; i < 3; ++i, p += 4)
            EdFileSwapEndianess32(p);
          w += 12;
        }
        NuMemCpy(d + w, &hit, 4);
        EdFileSwapEndianess32(d + w);
        w += 4;
        NuMemCpy(d + w, &netclient, 4);
        EdFileSwapEndianess32(d + w);
        w += 4;
        message.write = w;
      }
      Bolt_HitGameObjectRC(*(NETMESSAGE *)&message);
      return 1;
    }
  }
  return 0;
}
