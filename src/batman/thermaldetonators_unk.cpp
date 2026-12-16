// batman/thermaldetonators_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004f9c20
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f9ce0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f9d00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Both tables are 0x1c-byte entries tested at +0x9623cc / +0x96274c, 0x380
// (32 entries) apart; the +4 flags offset (and so both bases) is assumed.
struct TERRSURFACE_s {
  f32 f0;
  u32 flags; // 0x04
  u32 pad8[5];
};

// GLOBAL: LEGOBATMAN 0x009623c8
extern TERRSURFACE_s TerSurface[32];
// GLOBAL: LEGOBATMAN 0x00962748
extern TERRSURFACE_s TerLayer[17];
// GLOBAL: LEGOBATMAN 0x009e81c4
extern "C" f32 EShadY; // C data in terrain.c (Mac: _EShadY)
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;

extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
void KillPart(PART_s *part, i32 unk);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PartImpact_Brick(PART_s *part);
void AddGameDebris(void *page, i32 id, nuvec_s *pos);

// GLOBAL: LEGOBATMAN 0x00aca1e4
extern f32 brickimpactwait;

// STUB: LEGOBATMAN 0x004f9d30
// close: orig lays the KillPart early-out inline and the (tail-merged)
// attach block at the very end with `stuck = 2` scheduled before the call;
// ours puts KillPart at the end and the attach block inline.
void PartImpact_ThermalDetonator(PART_s *part) {
  if ((part->flags148 & 0x8000) || part->surface219 == 0x1c) {
    KillPart(part, 0);
    return;
  }

  i32 stuck = 0;
  if ((i8)part->surface219 >= 0 && (i8)part->surface219 < 32 &&
      (TerSurface[(i8)part->surface219].flags & 0x1000)) {
    PlaySfx("imp_thermalDet_attach", &part->pos);
    stuck = 2;
  } else {
    GameShadow(0, &part->pos, g_unk009ca98c, -1);
    i32 shadow = ShadowInfo();
    if (shadow >= 0 && shadow < 32) {
      if (TerSurface[shadow].flags & 0x1000) {
        PlaySfx("imp_thermalDet_attach", &part->pos);
        stuck = 2;
      } else {
        f32 water = EShadY;
        if (water != 2000000.0) {
          i32 layer = EShadowInfo();
          if ((layer == 9 ||
               ((u32)layer <= 16 && (TerLayer[layer].flags & 9))) &&
              part->pos.y < water) {
            stuck = 1;
            GameAudio_PlaySfx(0x61, &part->pos, 0, 0);
          }
        }
      }
    }
  }
  if (stuck != 0) {
    void (*stop_callback)(PART_s *) = part->stop_callback;
    part->flags148 |= 2;
    if (stop_callback != 0)
      stop_callback(part);
  }
  if (stuck != 2 && brickimpactwait <= 0.0f) {
    PartImpact_Brick(part);
    PlaySfx("ThermalDet_Bnce", &part->pos);
  }
  if ((part->flags148 & 1) && !(part->flags148 & 2)) {
    nuvec_s trail;
    trail.x = part->impact_position.x - part->impact_normal.x * part->radius;
    trail.y = part->impact_position.y - part->impact_normal.y * part->radius;
    trail.z = part->impact_position.z - part->impact_normal.z * part->radius;
    AddGameDebris(g_unk00960894->p138, 0, &trail);
  }
}

// FUNCTION: LEGOBATMAN 0x004f9f70
void PartUpdate_ThermalDetonator(PART_s *part) {
  if (!(part->flags148 & 0x4000) && (part->flags148 & 2)) {
    if (part->f100 > 0.0f && part->f100 < 1.0f) {
      PlaySfx("ThermalDet_Beep", &part->pos);
      part->flags148 |= 0x4000;
      return;
    }
  }
  if (part->flags148 & 2)
    return;

  part->flags148 &= ~0x20000;
  NewTerrPlatformsOff();
  f32 height = GameShadow(0, &part->pos, g_unk009ca98c, -1);
  if (height == 2000000.0)
    return;
  if (part->pos.y > height) {
    i32 surface = ShadowInfo();
    if (surface >= -1 && surface <= 16 && (TerSurface[surface].flags & 2)) {
      part->reflection_height = height;
      part->flags148 |= 0x20000;
    }
  }
  f32 water = EShadY;
  if (water == 2000000.0)
    return;
  i32 layer = EShadowInfo();
  if ((u32)layer > 16)
    return;
  if (!(part->flags148 & 0x8000) && part->radius + part->pos.y < water &&
      ((TerLayer[layer].flags & 9) || layer == 9))
    part->flags148 |= 0x8000;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_thermaldetonators_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#define TAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct TdPad {
  char pad0[0x28];
  f32 f28;
};
extern u8 *CInfo;
extern i32 DAT_00965618;
extern nuvec_s v001;
u16 GamePad_InputAngle(GameObject_s *object, void *pad);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 NuAtan2D(f32 dx, f32 dy);
i32 RotDiff(u16 current, u16 target);

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009370a0;
extern f32 g_unk0085158c;
extern i32 g_unk009ca868;
void FUN_004013ca(void *a, void *b, i32 c);
u8 *FUN_00402496(void *a, i32 b, f32 c);
void FUN_004028f1(void *a, i32 b);
struct WorldInfoView {
  char pad0[0x12c];
  i32 f12c;
};
extern WorldInfoView *WORLD;
// FUNCTION: LEGOBATMAN 0x004fa2b0
void FUN_004fa2b0(u8 *obj, i32 arg) {
  if (obj != NULL) {
    if (*(u8 **)(obj + 0xd4) != NULL) {
      FUN_004013ca(*(u8 **)(obj + 0xd4), obj + 0x30, 1);
    }
    u8 *p = *(u8 **)(obj + 0xd4);
    i32 id = 0x227;
    if (p != NULL && (p[0x1fc] & 0x80) && Cheat_IsOn(&g_unk009370a0)) {
      id = 0x1227;
    }
    u8 *r = FUN_00402496(obj + 0x30, id, g_unk0085158c);
    if (r != NULL) {
      u8 *q = *(u8 **)(obj + 0xd4);
      if (q != NULL) {
        u8 c = q[0x24c];
        if (c == 0 || c == 1) {
          r[0x33] = c;
        }
      }
    }
    if (WORLD->f12c == g_unk009ca868) {
      FUN_004028f1(obj, arg);
    }
  }
}

struct TdAddPart {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  GameObject_s *owner;
  u32 pad10;
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void (*impact_fn)(PART_s *);
  void (*collide)(PART_s *);
  void (*kill_fn)(PART_s *, i32);
  u32 pad48[2];
  void (*stop_fn)(PART_s *);
  u32 pad54;
  void (*draw_fn)(PART_s *);
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8[(0xd4 - 0xb8) / 4];
  u8 flicker;
  u8 padd5;
  u16 padd6;
};
extern TdAddPart Default_ADDPART;
extern u32 g_unk009623b4;
extern f32 FRAMETIME;
void PartStop_Flickerer(PART_s *part);
void PartCollide_3D(PART_s *part);
void PartDraw_ThermalDetonator(PART_s *part);
void PartKill_ThermalDetonator(PART_s *part, i32 reason);
PART_s *AddPart(TdAddPart *part);
u32 ObjHitObj_Flags(GameObject_s *obj);
void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c,
                          u32 mask);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
void NewBuzzFrames(void *pad, i32 frames, i32 c);
struct WorldInfoView2 {
  char pad0[0x2b04];
  char *f2b04;
};

// FUNCTION: LEGOBATMAN 0x004fafb0
void ThermalDetonator_ThrowMom(GameObject_s *object, nuvec_s *velocity) {
  nuvec_s movement;
  nuvec_s origin;
  nuvec_s centre;
  TdAddPart params = Default_ADDPART;
  numtx_s matrix;
  i32 locator;
  PART_s *part;
  if (((WorldInfoView2 *)WORLD)->f2b04[0xd0e] == 0) {
    return;
  }
  locator = TAT(TAT(TAT(object, 0x54, char *), 0x24, char *), 0x219, i8);
  if (locator != -1 &&
      TAT(TAT(object, 0x50, char *), 0x14 + locator * 4, i32) != 0) {
    matrix = *(numtx_s *)((char *)object + 0xb98 + locator * 0x40);
    NuVecNorm((nuvec_s *)&matrix.m00, (nuvec_s *)&matrix.m00);
    NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
    NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
    origin.x = TAT(object, 0x80, f32);
    origin.y = (TAT(object, 0x188, f32) - TAT(object, 0x17c, f32)) * 0.75 +
               TAT(object, 0x17c, f32);
    origin.z = TAT(object, 0x88, f32);
    NuVecSub(&movement, (nuvec_s *)&matrix.m30, &origin);
    NewRayCastScaleYMask(&origin, &movement, 0.0f, 1.0f, 0,
                         g_unk009623b4 | 0x1f);
  } else {
    NuMtxSetTranslation(&matrix, (nuvec_s *)((char *)object + 0x80));
  }
  params.matrix = &matrix;
  params.velocity = velocity;
  NuSpecialGetRadius((nuhspecial_s *)(((WorldInfoView2 *)WORLD)->f2b04 + 0xd00),
                     &centre, &params.start_radius);
  params.end_radius = params.start_radius;
  params.start_radius *= 0.75;
  params.gravity = -5.0f;
  params.special = (nuhspecial_s *)(((WorldInfoView2 *)WORLD)->f2b04 + 0xd00);
  params.time_step = FRAMETIME;
  params.flags = 0x08000292;
  params.fade_time = 10.0f;
  params.owner = object;
  params.flicker = 1;
  params.stop_fn = PartStop_Flickerer;
  params.draw_fn = PartDraw_ThermalDetonator;
  params.impact_fn = PartImpact_ThermalDetonator;
  params.kill_fn = PartKill_ThermalDetonator;
  params.collide = PartCollide_3D;
  part = AddPart(&params);
  if (part != NULL) {
    TAT(part, 0x228, u32) = ObjHitObj_Flags(object);
    TAT(part, 0x216, u8) = 0;
    TAT(part, 0x1cc, void *) = (void *)PartUpdate_ThermalDetonator;
    TAT(part, 0x22c, f32) = 2000000.0f;
    TAT(part, 0x148, u32) &= ~0x38000;
  }
  PlaySfx("ThrowDet", (nuvec_s *)((char *)object + 0x80));
  NewBuzzFrames(*TAT(object, 0x112c, void **), 2, 0);
}

// STUB: LEGOBATMAN 0x004fb9c0
GameObject_s *FindNearestTarget(GameObject_s *object, f32 range, i32 arc) {
  f32 range_sq = range * range;
  nuvec_s d;
  nuvec_s facing;
  if (!(TAT(object, 0x112c, TdPad *)->f28 <= 0.0f)) {
    NuVecRotateY(&facing, &v001,
                 GamePad_InputAngle(object, TAT(object, 0x112c, void *)));
  }
  f32 best_dist = 100000000.0f;
  GameObject_s *best = NULL;
  GameObject_s *other = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT;
       i++, other = (GameObject_s *)((char *)other + 0x1648)) {
    if (other == object)
      continue;
    u32 f1fc = TAT(other, 0x1fc, u32);
    if (!(f1fc & 1) || !(f1fc & 0x1000))
      continue;
    if (TAT(other, 0x257, u8) != 0)
      continue;
    if (TAT(other, 0x1f8, u8) & 1)
      continue;
    signed char slot = TAT(other, 0x9db, signed char);
    if (slot == 0x3b || slot == 0x39 || slot == 0x3c)
      continue;
    if (TAT(TAT(TAT(other, 0x54, void *), 0x24, void *), 0x13c, u32) & 0x8000)
      continue;
    if ((u64)TAT(CInfo, slot * 16 + 8, u32) & 0x8000)
      continue;
    GameObject_s *lock = TAT(object, 0x1158, GameObject_s *);
    if (lock != 0 && other == lock)
      continue;
    if (DAT_00965618 == 0 && !(TAT(object, 0x1414, u32) & 0x4000) &&
        (TAT(other, 0x1414, u32) & 0x4000))
      continue;
    f32 dist = NuVecDistSqr((nuvec_s *)((char *)other + 0x5c),
                            (nuvec_s *)((char *)object + 0x5c), &d);
    if (!(dist < range_sq))
      continue;
    if (!(TAT(object, 0x112c, TdPad *)->f28 <= 0.0f)) {
      if (!(d.z * facing.z + d.x * facing.x < 0.0))
        continue;
    }
    if (arc != 0) {
      i32 ang = NuAtan2D(TAT(other, 0x5c, f32) - TAT(object, 0x5c, f32),
                         TAT(other, 0x64, f32) - TAT(object, 0x64, f32));
      i32 diff = RotDiff(TAT(object, 0x5a, u16), (u16)ang);
      if (diff < -arc || diff > arc)
        continue;
    }
    if (best_dist > dist) {
      best_dist = dist;
      best = other;
    }
  }
  return best;
}
