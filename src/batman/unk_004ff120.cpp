// batman/unk_004ff120.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004ff120
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004ff140
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004ff180
static i32 NuASin(f32 sin);

// STUB: LEGOBATMAN 0x004ff310
short FUN_004ff310(f32 c) {
  i32 r = 0x4000;
  r -= NuASin(c);
  return (short)r;
}

// FUNCTION: LEGOBATMAN 0x004ff340
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004ff400
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004ff420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004ff120(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004ff180(f32 a) { return NuASin(a); }

#include "../gameapi/gameobject_unk.h"
#include <stddef.h>

struct TfGameCharData {
  char pad0[0x13c];
  u32 flags_13c;
};
struct TfCharData {
  char pad0[0x24];
  TfGameCharData *game_character;
};
struct TfObject {
  char pad0[0x54];
  TfCharData *character_data;
  char pad58[0x1fc - 0x58];
  u32 flags_1fc;
  char pad200[0x257 - 0x200];
  char dead;
  char pad258[0xb64 - 0x258];
  void *glow_object;
  f32 glow_radius_unused;
  f32 glow_alpha;
  char pad_tail[0x1648 - 0xb70];
};

struct Unk4fff00Obj {
  char pad0[0xb58];
  nuvec_s v58;
  i32 i64;
  char pad68[0xb6c - 0xb68];
  f32 f6c;
  char pad70[0xb78 - 0xb70];
  f32 f78;
  char pad7c[0xb83 - 0xb7c];
  u8 b83;
};

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

// FUNCTION: LEGOBATMAN 0x004fff00
void Unk_ResetGlowState(Unk4fff00Obj *o) {
  if (o->b83 == 0x25 || o->b83 == 0x24) {
    o->b83 = 0xff;
    o->f6c = 0.0f;
    o->v58 = v000;
    o->f78 = 0.0f;
    o->i64 = 0;
  }
}

struct TdEffects {
  char pad0[0x5b4];
  i32 snow[15];
  i32 leaf[15];
};
struct TdInner {
  char pad0[8];
  TdEffects *effects;
};
struct TdWorld {
  char pad0[0x138];
  TdInner *inner;
};

extern "C" TdWorld *WorldInfo_CurrentlyActive(void);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" f32 NuFloatRand(void *rand);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
extern "C" void AddVariableShotDebrisEffectTimed3(i32 effect, nuvec_s *pos,
                                                  void *momentum, i32 count,
                                                  f32 time, void *emitter,
                                                  void *particle);
extern "C" void *AddGameMessage(char *text, nuvec_s *position, f32 scale,
                                nuvec_s *target, f32 target_scale, u8 r, u8 g,
                                u8 b, u32 flags, f32 f);
extern char *pNuCam;
extern char *GameCam;
extern char GAMERAND[];
extern f32 FRAMETIME;
extern f32 g_unk009451cc;
extern f32 g_unk00ab3708;
extern f32 g_unk00ab370c;
extern signed char g_unk009ce749;
extern signed char g_unk009ce74a;

// STUB: LEGOBATMAN 0x004fff70
void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b) {
  TdWorld *world = WorldInfo_CurrentlyActive();
  f32 d2;
  nuvec_s p;
  nuvec_s dir;
  NuVecSub(&dir, pos, (nuvec_s *)(pNuCam + 0x30));
  d2 = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
  NuFsqrt(d2);
  NuVecNorm(&dir, &dir);
  NuVecScale(&dir, &dir, g_unk009451cc);
  NuVecSub(&p, pos, &dir);
  if (type == g_unk009ce749) {
    if (g_unk00ab3708 < 1.0f) {
      AddVariableShotDebrisEffectTimed1(world->inner->effects->snow[0], &p,
                                        (i32)((1.0f - g_unk00ab3708) * 67.0),
                                        FRAMETIME, 0, 0, 0);
    }
    if (g_unk00ab3708 > 0.0f) {
      if (flag == 0) {
        AddVariableShotDebrisEffectTimed1(world->inner->effects->snow[5], &p,
                                          (i32)(FRAMETIME * 60.0), FRAMETIME, 0,
                                          0, 0);
      } else {
        AddVariableShotDebrisEffectTimed3(world->inner->effects->snow[10], &p,
                                          0, (i32)(FRAMETIME * 120.0),
                                          FRAMETIME, GameCam + 0xb8, 0);
      }
    }
    if (world->inner->effects->snow[0] == -1 &&
        world->inner->effects->snow[5] == -1 &&
        world->inner->effects->snow[10] == -1) {
      p.x = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->x;
      p.y = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->y;
      p.z = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->z;
      AddGameMessage("!!snow!!!", &p, 1.0f, 0, 0.0f, 200, 200, 200, 0x87, 0.0f);
    }
  } else if (type == g_unk009ce74a) {
    if (g_unk00ab370c < 1.0f) {
      AddVariableShotDebrisEffectTimed1(world->inner->effects->leaf[0], &p,
                                        (i32)((1.0f - g_unk00ab370c) * 14.0),
                                        FRAMETIME, 0, 0, 0);
    }
    if (g_unk00ab370c > 0.0f) {
      if (flag == 0) {
        AddVariableShotDebrisEffectTimed1(world->inner->effects->leaf[5], &p,
                                          (i32)(FRAMETIME * 9.0), FRAMETIME, 0,
                                          0, 0);
      } else {
        AddVariableShotDebrisEffectTimed3(world->inner->effects->leaf[10], &p,
                                          0, (i32)(FRAMETIME * 120.0),
                                          FRAMETIME, GameCam + 0xb8, 0);
      }
    }
    if (world->inner->effects->leaf[0] == -1 &&
        world->inner->effects->leaf[5] == -1 &&
        world->inner->effects->leaf[10] == -1) {
      p.x = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->x;
      p.y = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->y;
      p.z = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->z;
      AddGameMessage("!!leaf!!!", &p, 1.0f, 0, 0.0f, 0, 200, 0, 0x87, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005004f0
GameObject_s *Transform_TargettedByObj(void *target) {
  TfObject *object = (TfObject *)Obj;
  i32 count = HIGHGAMEOBJECT;
  i32 index;
  for (index = 0; index < count; ++index, ++object) {
    if ((object->flags_1fc & 1) && (object->flags_1fc & 0x1000) &&
        object->dead == 0 &&
        (object->character_data->game_character->flags_13c & 0x1000000) != 0 &&
        object->glow_alpha > 0.0f && object->glow_object == target) {
      return (GameObject_s *)object;
    }
  }
  return NULL;
}
