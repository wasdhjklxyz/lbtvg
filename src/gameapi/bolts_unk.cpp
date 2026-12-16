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

void FUN_006921e0(NUMTX *m, i32 *a);

// STUB: LEGOBATMAN 0x005e7c20
void FUN_005e7c20(i32 x, i32 y, NUMTX *m) {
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

typedef struct bolt_s {       // size 0x138
  struct BOLTTYPE_s *type;    // 0x000
  struct gameobject_s *owner; // 0x004
  NUMTX orientation;          // 0x008
  NUMTX effect_orientation;   // 0x048
  NUVEC position;             // 0x088
  NUVEC previous_position;    // 0x094
  NUVEC velocity;             // 0x0a0
  NUVEC direction;            // 0x0ac
  NUVEC ray_end;              // 0x0b8
  f32 scale;                  // 0x0c4
  f32 time;                   // 0x0c8
  f32 speed;                  // 0x0cc
  f32 lifetime;               // 0x0d0
  f32 radius;                 // 0x0d4
  f32 collision_radius;       // 0x0d8
  f32 ray_time;               // 0x0dc
  f32 ray_radius;             // 0x0e0
  f32 floor_height;           // 0x0e4
  f32 reflection_height;      // 0x0e8
  f32 acceleration_y;         // 0x0ec
  u32 flags;                  // 0x0f0
  u16 surface_x_rotation;     // 0x0f4
  u16 surface_z_rotation;     // 0x0f6
  u16 hit_flags;              // 0x0f8

  union { // size 0x2
    i16 hit_platform;
    u16 hit_platform_id;
  }; // 0x0fa

  i16 hit_debris;              // 0x0fc
  i16 hit_part_debris;         // 0x0fe
  u8 active;                   // 0x100
  u8 type_id;                  // 0x101
  u8 drawn;                    // 0x102
  u8 index;                    // 0x103
  i8 impact_surface;           // 0x104
  i8 owner_surface;            // 0x105
  u16 unknown_106;             // 0x106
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
extern i32 IgnoreWallSplines;

extern char g_unk00ac75c0[0x2700];
extern i32 g_unk00ac9cc0;
extern f32 g_unk00ac9cd8;
extern f32 g_unk00ac9cdc;

// FUNCTION: LEGOBATMAN 0x005e7ec0
extern "C" void Bolts_Reset() {
  memset(g_unk00ac75c0, 0, sizeof(g_unk00ac75c0));
  g_unk00ac9cd8 = 0.0f;
  g_unk00ac9cdc = 0.0f;
  g_unk00ac9cc0 = 0;
}

// STUB: LEGOBATMAN 0x005e7ef0
static i32 Bolt_RayCastMove(char *obj, NUVEC *a, NUVEC *b) {
  NUVEC sum;
  NuVecAdd(&sum, b, a);
  i32 plat = -1;
  char *p4 = *(char **)(obj + 4);
  if (p4 != 0) {
    u16 pl = *(u16 *)(p4 + 0x15bc);
    if ((i16)pl != -1) {
      plat = (i16)pl;
      PlatOnOff(plat, 0);
    }
  }
  i32 hit;
  if (NewRayCastScaleYMask(b, a, 0.0f, 1.0f, 0, 0) != 0) {
    *(i16 *)(obj + 0x100) = (i16)TerrainPlatId();
    *(u8 *)(obj + 0x106) = (u8)NewRayCastGetImpactTerrainType();
    NuVecAdd((NUVEC *)(obj + 0x12c), b, a);
    NewRayCastGetImpactNormal((NUVEC *)(obj + 0x120));
    hit = 1;
  } else {
    *(i16 *)(obj + 0x100) = -1;
    *(u8 *)(obj + 0x106) = 0xff;
    hit = 0;
  }
  if (plat != -1)
    PlatOnOff(plat, 1);
  *(f32 *)(obj + 0xb8) = sum.x;
  *(f32 *)(obj + 0xbc) = sum.y;
  *(f32 *)(obj + 0xc0) = sum.z;
  IgnoreWallSplines = 0;
  return hit;
}

// STUB: LEGOBATMAN 0x005e7fe0
static void Bolt_FillEnds(char *obj, NUVEC *out) {
  NUVEC *pos = (NUVEC *)(obj + 0x88);
  NUVEC half;
  NUVEC rot;
  out[1] = *pos;
  if ((*(u32 *)(obj + 0xf0) & 0x200) == 0) {
    half.x = 0.0f;
    half.y = 0.0f;
    half.z = *(f32 *)(obj + 0xd0) * 2.0f;
    NuVecMtxRotate(&rot, &half, (NUMTX *)(obj + 8));
    NuVecSub(&out[0], pos, &rot);
    NuVecAdd(&out[2], pos, &rot);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/bolts.cpp
// STUB: LEGOBATMAN 0x005e8060
void Bolt_OrientationPrivate(BOLT *bolt) {
  u16 x;
  u16 y;
  FindAnglesXY(&bolt->direction, &x, &y);
  NuMtxSetRotationX(&bolt->effect_orientation, x + 0x4000);
  NuMtxRotateY(&bolt->effect_orientation, y);
  NuMtxSetRotationX(&bolt->orientation, x);
  NuMtxRotateY(&bolt->orientation, y);
}

struct BoltSlot138 {
  char pad0[0xf0];
  u64 flags;
  char padf8[0x102 - 0xf8];
  u8 active;
  char pad103[0x138 - 0x103];
};
extern BoltSlot138 g_ac75c0[32];
extern i32 g_ac9cc0;

// STUB: LEGOBATMAN 0x005e80d0
BoltSlot138 *FUN_005e80d0() {
  i32 idx = g_ac9cc0;
  BoltSlot138 *r = 0;
  i32 n = 0;
  if (g_ac75c0[idx].active != 0) {
    do {
      if ((g_ac75c0[idx].flags & 8) == 0 || n >= 32) {
        break;
      }
      idx++;
      if (idx == 32) {
        idx = 0;
      }
      n++;
    } while (g_ac75c0[idx].active != 0);
    g_ac9cc0 = idx;
    if (n > 32) {
      return r;
    }
  }
  r = &g_ac75c0[idx];
  g_ac9cc0 = (idx + 1) % 32;
  return r;
}

// FUNCTION: LEGOBATMAN 0x005e81c0
void Bolt_Reflect(nuvec_s *normal, nuvec_s *dir, nuvec_s *out) {
  f32 d = 2.0f * (normal->x * dir->x + normal->y * dir->y + normal->z * dir->z);
  out->x = dir->x - normal->x * d;
  out->y = dir->y - d * normal->y;
  out->z = dir->z - normal->z * d;
}

struct Unk005e86d0Vt {
  char pad[0x48];
  void (*f48)(void *);
};
struct Unk005e86d0Obj {
  Unk005e86d0Vt *vt;
  char pad[0xfe];
  u8 f102;
};

// FUNCTION: LEGOBATMAN 0x005e8430
void FUN_005e8430(char *obj) {
  i16 sfx = *(i16 *)(*(char **)obj + 0x62);
  if (sfx == (i16)0xfffe)
    return;
  if (sfx != (i16)0xffff) {
    GameAudio_PlaySfxById(sfx, (nuvec_s *)(obj + 0x88), 0, 0);
    return;
  }
  GameAudio_PlaySfx(0x3b, (nuvec_s *)(obj + 0x88), 0, 0);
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

struct BoltHitOwner {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x24c - 0x200];
  u8 f24c;
  char pad24d[0x257 - 0x24d];
  u8 f257;
};
struct BoltHitSlot {
  char pad0[4];
  BoltHitOwner *owner;
  char pad8[0x88 - 8];
  nuvec_s pos;
  char pad94[0xac - 0x94];
  nuvec_s dir;
  char padb8[0xcc - 0xb8];
  f32 radius;
  char padd0[0x102 - 0xd0];
  u8 active;
  char pad103[0x138 - 0x103];
};
struct BoltHitTarget {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x1dc - 0x8c];
  f32 f1dc;
  f32 f1e0;
  char pad1e4[0x130c - 0x1e4];
  u32 flags;
};
extern BoltHitSlot g_unk00ac75c0_hit[32];
extern "C" i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction,
                                   nuvec_s *center, f32 radius_squared,
                                   f32 *distance_squared);
i32 LineIntersectCircle(nuvec_s *origin, nuvec_s *direction, nuvec_s *center,
                        f32 radius_squared);

// STUB: LEGOBATMAN 0x005e8470
BoltHitSlot *Bolt_FindHitSlot(BoltHitTarget *t, i32 flag) {
  f32 m = (t->f1e0 > t->f1dc) ? t->f1e0 : t->f1dc;
  f32 msq = m * m;
  BoltHitSlot *found = 0;
  f32 best = 100000000.0f;
  BoltHitSlot *s = g_unk00ac75c0_hit;
  i32 i;
  for (i = 32; i != 0; i--, s++) {
    if (s->active == 0)
      continue;
    if (flag && s->owner && (s->owner->flags & 1) &&
        (s->owner->flags & 0x1000) && s->owner->f257 == 0 &&
        s->owner->f24c != 0xff)
      continue;
    f32 r = s->radius * 0.5;
    f32 d = NuVecDistSqr(&s->pos, &t->pos, 0);
    f32 rr = r * r;
    if (d < rr && LineIntersectSphere(&s->pos, &s->dir, &t->pos, msq, 0)) {
      if (d < best) {
        best = d;
        found = s;
      }
    }
  }
  if (found && flag) {
    f32 c = t->f1dc * 0.75;
    f32 csq = c * c;
    if (LineIntersectCircle(&found->pos, &found->dir, &t->pos, csq)) {
      t->flags |= 0x4000;
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005e8620
BoltSlotFind *FUN_005e8620(i32 type, nuvec_s *pos, void *owner) {
  f32 best = 1000000.0f;
  BoltSlotFind *found;
  BoltSlotFind *s;
  i32 i;
  i = 0;
  s = (BoltSlotFind *)g_ac75c0;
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
void Unk_005e86d0(Unk005e86d0Obj *obj, i32 flag) {
  obj->f102 = 0;
  if (flag != 0 && obj->vt != 0 && obj->vt->f48 != 0) {
    obj->vt->f48(obj);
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
// STUB: LEGOBATMAN 0x005e9790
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
  char name[16];              // 0x00
  f32 speed;                  // 0x10
  f32 duration;               // 0x14
  f32 gravity;                // 0x18
  f32 radius;                 // 0x1c
  f32 scale;                  // 0x20
  f32 scaletime;              // 0x24
  i16 debris_shoot;           // 0x28
  i16 debris_hit[3];          // 0x2a
  i16 debris_moving[2];       // 0x30
  i16 debris_moving_count[2]; // 0x34
  i16 part_hit;               // 0x38
  u8 damage;                  // 0x3a
  u8 pad3b[0x3c - 0x3b];
  i32 rand_angle; // 0x3c
  void *fn[5];    // 0x40, callbacks (BoltSys_FixUpBoltTypes)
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
  char *name;  // 0x00
  i32 *id;     // 0x04, receives the type id
  void *fn[5]; // 0x08, copied to the type at 0x40
};

struct BTSys_s {
  BoltTypeKw_s *types; // 0x0
  BTFixUp_s *fixups;   // 0x4
  i32 count;           // 0x8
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

struct Unk5e9a60Reader {
  char *data;
  u32 pos;
  void ReadU16(void *dst);
};

struct Unk5e99e0Writer {
  char *data;
  u32 pad4;
  u32 pos;
  void WriteU16(void *src);
  void WriteU32(void *src);
};

// FUNCTION: LEGOBATMAN 0x005e99e0
void Unk5e99e0Writer::WriteU16(void *src) {
  if (data != 0) {
    NuMemCpy(data + pos, src, 2);
    EdFileSwapEndianess16(data + pos);
    pos += 2;
  }
}

extern "C" void EdFileSwapEndianess32(void *data);

// FUNCTION: LEGOBATMAN 0x005e9a20
void Unk5e99e0Writer::WriteU32(void *src) {
  if (data != 0) {
    NuMemCpy(data + pos, src, 4);
    EdFileSwapEndianess32(data + pos);
    pos += 4;
  }
}

// FUNCTION: LEGOBATMAN 0x005e9a60
void Unk5e9a60Reader::ReadU16(void *dst) {
  if (data != 0) {
    NuMemCpy(dst, data + pos, 2);
    EdFileSwapEndianess16(dst);
    pos += 2;
  }
}

extern "C" void EdFileSwapEndianess32(void *data);

struct Unk5e9a90Reader {
  char *data;
  u32 pos;
  void ReadU32(void *dst);
};

// FUNCTION: LEGOBATMAN 0x005e9a90
void Unk5e9a90Reader::ReadU32(void *dst) {
  if (data != 0) {
    NuMemCpy(dst, data + pos, 4);
    EdFileSwapEndianess32(dst);
    pos += 4;
  }
}

struct Unk5e9ac0Reader {
  char *data;
  u32 pos;
  void ReadS16(void *dst);
};

// FUNCTION: LEGOBATMAN 0x005e9ac0
void Unk5e9ac0Reader::ReadS16(void *dst) {
  if (data != 0) {
    NuMemCpy(dst, data + pos, 2);
    EdFileSwapEndianess16(dst);
    pos += 2;
  }
}

extern i32 FUN_005dd5a0(char *obj, f32 *vec, i32 a, f32 f, char *p0, char *p1,
                        i32 b, i32 c, i32 d);
void NewRumble(void *pad, f32 strength, i32 frames);

// STUB: LEGOBATMAN 0x005e9e10
static i32 BoltSlot_Fire(char *self, char *vec, i32 d, char *p0, char *p1,
                         f32 f) {
  i32 a;
  char *v;
  if (*(u32 *)(self + 0xf0) & 0x200) {
    v = vec + 0xc;
    a = 1;
  } else {
    v = vec;
    a = 3;
  }
  if (!FUN_005dd5a0(*(char **)(self + 4), (f32 *)v, a, f, p0, p1, (i32)self, 1,
                    d)) {
    return 0;
  }
  ((void (*)(char *, char *, i32, i32, i32))(
      *(void **)((char *)BoltSys + 0x10)))(self, vec, -1, 0, 0);
  if (*(char **)(self + 4)) {
    NewRumble(**(void ***)(*(char **)(self + 4) + 0x112c), 0.6f, 0);
  }
  Unk005e86d0Obj *o = (Unk005e86d0Obj *)self;
  o->f102 = 0;
  if (o->vt && o->vt->f48) {
    o->vt->f48(self);
  }
  FUN_005e8430(self);
  return 1;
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

void *NuMemCpy(void *dst, const void *src, u32 size);
void Unk0059cb90(void *p); // swaps 2 bytes in place
void Unk0059cba0(void *p); // swaps 4 bytes in place

// Mac: NetMessage (only the buffer and the two cursors are evidenced).
struct NetMessage {
  void PopFront(const void *dst, i32 size, i32 count);
  void PushBack(const void *src, i32 size, i32 count);

  u8 *data;  // 0x0
  i32 read;  // 0x4
  i32 write; // 0x8
};

// FUNCTION: LEGOBATMAN 0x005e9b00
void NetMessage::PushBack(const void *src, i32 size, i32 count) {
  if (data == 0)
    return;
  i32 total = size * count;
  NuMemCpy(data + write, src, total);
  if (size > 1) {
    u8 *p = data + write;
    for (i32 i = 0; i < count; i++) {
      switch (size) {
      case 2:
        Unk0059cb90(p);
        break;
      case 4:
        Unk0059cba0(p);
        break;
      }
      p += size;
    }
  }
  write += total;
}

// FUNCTION: LEGOBATMAN 0x005e9b90
void NetMessage::PopFront(const void *dst, i32 size, i32 count) {
  if (data == 0)
    return;
  i32 total = size * count;
  NuMemCpy((void *)dst, data + read, total);
  if (size > 1) {
    u8 *p = (u8 *)dst;
    for (i32 i = 0; i < count; i++) {
      switch (size) {
      case 2:
        Unk0059cb90(p);
        break;
      case 4:
        Unk0059cba0(p);
        break;
      }
      p += size;
    }
  }
  read += total;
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

struct BoltSlot005eadb0 {
  char pad0[0x4b0];
  u32 used;
};
extern BoltSlot005eadb0 g_boltSlots005eadb0[4];

struct BoltHandle005eadb0 {
  BoltSlot005eadb0 *slot;
  u32 a;
  u32 b;

  BoltHandle005eadb0 *Alloc(u32 v);
};

// STUB: LEGOBATMAN 0x005eadb0
BoltHandle005eadb0 *BoltHandle005eadb0::Alloc(u32 v) {
  BoltSlot005eadb0 *p = g_boltSlots005eadb0;
  do {
    if (!(p->used > 0u)) {
      p->used = 1;
      slot = p;
      b = v;
      a = v;
      return this;
    }
    p++;
  } while (p != g_boltSlots005eadb0 + 4);
  p = 0;
  slot = p;
  u32 w = v;
  b = w;
  a = w;
  return this;
}

struct BoltHandle005eae20Target {
  char pad0[0x4b0];
  u32 count;
};

struct BoltHandle005eae20 {
  BoltHandle005eae20Target *target;
  void Decrement();
};

// FUNCTION: LEGOBATMAN 0x005eae20
void BoltHandle005eae20::Decrement() {
  BoltHandle005eae20Target *t = target;
  if (t) {
    if (t->count > 1) {
      t->count = t->count - 1;
    } else {
      t->count = 0;
    }
  }
}
