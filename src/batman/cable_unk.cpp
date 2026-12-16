// batman/, file unknown: tow cable (0x00416460).

#include "../gameapi/sfx_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00415fe0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00416030
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004160f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// CABLE_s after ref/saga/src/legoapi/legoapi_types.h; Batman's layout is
// wider (points at +0x14, velocities at +0xd8, byte flags at +0x1f9).
struct CABLE_s {
  GameObject_s *source; // 0x00
  GameObject_s *target; // 0x04
  u8 pad0[0x0c - 0x08];
  GameObject_s *target2; // 0x0c
  u8 pad0b[0x14 - 0x10];
  nuvec_s points[1]; // 0x14
  u8 pad1[0xd8 - 0x20];
  nuvec_s velocities[1]; // 0xd8
  u8 pad2[0x1f7 - 0xe4];
  u8 point_count; // 0x1f7
  u8 pad3[1];
  u8 flags1f9; // 0x1f9
  u8 flags1fa; // 0x1fa
  u8 pad4[1];
};

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

void GameCam_Blend(GAMECAMERA_s *cam, f32 time, f32 delay, i32 flags);

// GLOBAL: LEGOBATMAN 0x009c44c0
extern CABLE_s g_unk009c44c0[8];

struct CableWorldView {
  char pad[0x130];
  struct CableWorldInner *inner;
};
struct CableWorldInner {
  char pad[0x7c];
  u32 flags;
};
struct Unk418870World;
extern CableWorldInner *g_unk009ca900;
extern f32 g_unk009c54ac;
extern f32 g_unk00936028, g_unk0093602c, g_unk00936030, g_unk00936034;
extern f32 g_unk00936038, g_unk0093603c, g_unk00936040, g_unk00936044;

// FUNCTION: LEGOBATMAN 0x004161e0
CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx,
                     u8 flags) {
  if (source && target) {
    CABLE_s *cable = g_unk009c44c0;
    i32 i = 0;
    do {
      if (!(cable->flags1fa & 1)) {
        cable->flags1fa |= 1;
        cable->source = source;
        cable->target = target;
        if (source == player || source == player2)
          GameCam_Blend(g_unk0095f624, 1.0f, 0.0f, 1);
        if (sfx)
          PlaySfx("TowCable_Fire", &source->v80);
        cable->flags1f9 = flags;
        return cable;
      }
      i++;
      cable++;
    } while (i < 8);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004162b0
CABLE_s *CreateCable2(GameObject_s *source, GameObject_s *target, i32 sfx,
                      u8 flags) {
  if (source && target) {
    CABLE_s *cable = g_unk009c44c0;
    i32 i = 0;
    do {
      if (!(cable->flags1fa & 1)) {
        cable->flags1fa |= 1;
        cable->source = source;
        cable->target2 = target;
        if (source == player || source == player2)
          GameCam_Blend(g_unk0095f624, 1.0f, 0.0f, 1);
        if (sfx)
          PlaySfx("TowCable_Fire", &source->v80);
        cable->flags1f9 = flags;
        return cable;
      }
      i++;
      cable++;
    } while (i < 8);
  }
  return 0;
}

struct CableObjView {
  u8 pad0[0x50];
  u8 *p50;
  u8 *p54;
  u8 pad1[0x80 - 0x58];
  nuvec_s pos;
  u8 pad2[0xbc8 - 0x8c];
  struct {
    nuvec_s v;
    u8 pad[0x40 - 0xc];
  } slots[1];
};

struct Unk416380Obj {
  char pad0[0x1414];
  u32 flags1414;
  char pad1[0x157c - 0x1418];
  CABLE_s *cable;
};

// FUNCTION: LEGOBATMAN 0x00416380
void FUN_00416380(CABLE_s *c) {
  if (c == 0) {
    return;
  }
  if (c->target != 0) {
    ((Unk416380Obj *)c->target)->flags1414 &= ~0x1000;
  }
  Unk416380Obj *s = (Unk416380Obj *)c->source;
  if (s != 0 && s->cable == c) {
    s->cable = 0;
  }
  memset(c, 0, 0x1fc);
}

// STUB: LEGOBATMAN 0x004163e0
static void GetCableObjPos(CableObjView *o, nuvec_s *out) {
  if (o) {
    if (o->p54) {
      i32 idx = *(char *)(*(u8 **)(o->p54 + 0x24) + 0x223);
      if (idx != -1 && *(i32 *)(o->p50 + idx * 4 + 0x14) != 0 &&
          (*(u8 *)((u8 *)o + 0x1310) & 0x20)) {
        *out = *(nuvec_s *)((u8 *)o + 0xbc8 + idx * 0x40);
        return;
      }
    }
    *out = o->pos;
  }
}

// FUNCTION: LEGOBATMAN 0x00416460
void ReleaseCable(CABLE_s *cable, int snap) {
  i32 i;
  if (cable->flags1f9 & 4)
    cable->flags1fa |= 8;
  else
    cable->flags1fa |= 4;
  if (cable->target) {
    cable->target->flags1414 &= ~0x100;
    cable->target->flags1414 &= ~0x1000;
  }
  if (snap)
    GameAudio_PlaySfxById(GetSfxId("TowCable_Snap"), &cable->points[0], 1, 0);
  else
    GameAudio_PlaySfxById(GetSfxId("TowCable_Detach"), &cable->points[0], 1, 0);
  if (cable->source && (cable->source == player || cable->source == player2))
    GameCam_Blend(g_unk0095f624, 1.0f, 0.0f, 1);
  if ((cable->flags1fa & 4) && cable->source &&
      cable->source->cable157c == cable) {
    cable->source->cable157c = 0;
    cable->source = 0;
  }
  cable->target = 0;
  for (i = 0; i < cable->point_count; i++)
    cable->velocities[i].x = 0.0f;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_cable_unk(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

extern f32 g_cableUnk009c54a4;

// FUNCTION: LEGOBATMAN 0x00418860
f32 CableUnkGet009c54a4(void) { return g_cableUnk009c54a4; }

struct Unk418870Slot {
  char pad0[0x10];
  nuvec_s pos;
  char pad1c[0x34 - 0x1c];
  struct {
    char pad0[0x18];
    i32 f18;
  } *f34;
  char pad38[0x94 - 0x38];
  u32 f94;
  char pad98[0xc8 - 0x98];
  u8 fc8;
  char padc9[0xcc - 0xc9];
};
struct Unk418870Table {
  Unk418870Slot *slots;
  char pad4[4];
  u16 count;
};
struct Unk418870World {
  char pad0[0x47b4];
  Unk418870Table *table;
};
extern Unk418870World *WORLD;
// STUB: LEGOBATMAN 0x00416120
void CableInitScale(void) {
  memset(g_unk009c44c0, 0, 0xfe0);
  CableWorldView *w = (CableWorldView *)WORLD;
  if (w && w->inner != 0 && (w->inner->flags & 4)) {
    g_unk009c54ac = 0.15f;
  } else if (w->inner == g_unk009ca900) {
    g_unk009c54ac = 0.7f;
  } else {
    g_unk009c54ac = 1.0f;
  }
  g_unk00936038 = g_unk00936028 * g_unk009c54ac;
  g_unk0093603c = g_unk0093602c * g_unk009c54ac;
  g_unk00936040 = g_unk00936030 * g_unk009c54ac;
  g_unk00936044 = g_unk00936034 * g_unk009c54ac;
}

extern "C++" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x009c54a0
extern f32 g_cableUnk009c54a0;

// FUNCTION: LEGOBATMAN 0x00418870
Unk418870Slot *Unk_00418870(char *obj, i32 unused, f32 radius) {
  f32 r2 = radius * radius;
  Unk418870Slot *s = WORLD->table->slots;
  Unk418870Slot *result = 0;
  f32 best = 100000000.0f;
  nuvec_s tmp;
  for (i32 i = 0; i < WORLD->table->count; i++, s++) {
    if (s && (s->f94 & 0x10) && s->f34->f18 != 2 && (s->fc8 & 1)) {
      f32 d = NuVecDistSqr(&s->pos, (nuvec_s *)(obj + 0x5c), &tmp);
      if (d < r2 && d < best) {
        best = d;
        result = s;
        g_cableUnk009c54a0 = d;
      }
    }
  }
  return result;
}
