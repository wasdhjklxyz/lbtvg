// batman/unk_00430b90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00430b90
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00430c50
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00430c70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00430b90(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Item00430f30 {
  u8 pad0[0x44];
  u8 flags;
  u8 pad45[0x48 - 0x45];
};

struct List00430f30 {
  i32 count;
  Item00430f30 *items;
};

// FUNCTION: LEGOBATMAN 0x00430f30
void List00430f30ClearFlag(List00430f30 *l) {
  if (l) {
    Item00430f30 *p = l->items;
    for (i32 i = 0; i < l->count; i++) {
      p->flags &= 0xfe;
      p++;
    }
  }
}

#include "../gameapi/gameobject_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

union variptr_u;
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct Sys004316f0 {
  i32 count;
  void *items;
};

struct Owner004316f0 {
  char pad0[0x5300];
  Sys004316f0 *sys;
};

struct Slot00430f60 {
  u8 pad0[0x40];
  f32 f40;
  u8 flags;
  u8 pad45[0x48 - 0x45];
};
struct List00430f60 {
  i32 count;
  Slot00430f60 *items;
};
struct Src00430f60 {
  f32 m[12];
  f32 pos[3];
  f32 pad3c;
};
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x00430f60
i32 List00430f60Add(List00430f60 *l, Src00430f60 *src) {
  if (l && src) {
    Slot00430f60 *p = l->items;
    for (i32 i = 0; i < l->count; i++, p++) {
      if (!(p->flags & 1)) {
        p->flags = (p->flags & 0xfd) | 1;
        *(Src00430f60 *)p = *src;
        p->f40 = 0.0f;
        GameAudio_PlaySfx(0xb9, src->pos, 0, 0);
        return 1;
      }
    }
  }
  return 0;
}

struct Vec00430ff0 {
  f32 x, y, z;
};
struct Mtx00430ff0 {
  f32 m[16];
};
struct World00430ff0 {
  char pad0[0x13c];
  void *debris;
};
extern World00430ff0 *WORLD;
extern f32 g_unk0085241c;
void NuVecMtxRotate(Vec00430ff0 *out, Vec00430ff0 *v, Slot00430f60 *m);
void FUN_00686340(Mtx00430ff0 *m, i32 angle);
void NuMtxTranslate(Mtx00430ff0 *m, Vec00430ff0 *v);
void AddPartDebris(void *sys, i32 index, f32 *position);

// STUB: LEGOBATMAN 0x00430ff0
void FUN_00430ff0(List00430f60 *l, f32 dt) {
  if (l) {
    Slot00430f60 *p = l->items;
    for (i32 i = 0; i < l->count; i++, p++) {
      if (p->flags & 1) {
        f32 t = p->f40;
        t += dt;
        p->f40 = t;
        if (t > 2.0f) {
          Vec00430ff0 v;
          Mtx00430ff0 m;
          p->flags &= 0xfe;
          v.x = -1.0f;
          v.y = g_unk0085241c;
          v.z = 0.0f;
          NuVecMtxRotate(&v, &v, p);
          m = *(Mtx00430ff0 *)p;
          FUN_00686340(&m, 0x4000);
          NuMtxTranslate(&m, &v);
          AddPartDebris(WORLD->debris, 3, &m.m[12]);
          v.x = 1.0f;
          v.y = g_unk0085241c;
          v.z = 0.0f;
          NuVecMtxRotate(&v, &v, p);
          m = *(Mtx00430ff0 *)p;
          FUN_00686340(&m, -0x4000);
          NuMtxTranslate(&m, &v);
          AddPartDebris(WORLD->debris, 3, &m.m[12]);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004316f0
Sys004316f0 *Unk004316f0(Owner004316f0 *o, variptr_u *buf, variptr_u *buf_end,
                         u32 count) {
  if (o && buf && buf_end && count > 0) {
    o->sys = (Sys004316f0 *)GameBufferAlloc(buf, buf_end, 8);
    o->sys->items = GameBufferAlloc(buf, buf_end, count * 0x48);
    o->sys->count = count;
  }
  return o->sys;
}

// FUNCTION: LEGOBATMAN 0x00431770
i32 Unk_PlayerHasPickupType(void) {
  WorldInfo_CurrentlyActive();
  i32 type = g_unk00960578;
  if (type != -1) {
    if ((player != NULL &&
         (player->b9db == type || (player->flags1418 & 0x4000))) ||
        (player2 != NULL &&
         (player2->b9db == type || (player2->flags1418 & 0x4000))))
      return 1;
  }
  return 0;
}

extern i32 g_unk00960578;
extern f32 FRAMETIME;
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
void Unk_005d52f0(i32 id);
void FUN_004022b1(i32 a, void *b);

// FUNCTION: LEGOBATMAN 0x004317e0
void FUN_004317e0(char *obj, f32 dt) {
  if (obj == 0)
    return;
  if (g_unk00960578 == -1)
    return;
  if (obj[0x9db] != g_unk00960578 && (*(u32 *)(obj + 0x1418) & 0x4000) == 0)
    return;
  char *pad = *(char **)(obj + 0x112c);
  if (pad[0x5a] & 8) {
    *(f32 *)(obj + 0x988) = *(f32 *)(obj + 0x988) - dt * 20.0;
    Unk_005d52f0(0x1bd);
  } else {
    *(f32 *)(obj + 0x988) = *(f32 *)(obj + 0x988) - dt;
  }
  f32 *pos = (f32 *)(obj + 0x80);
  AddVariableShotDebrisEffectTimed1(
      *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x640), pos,
      0x39, FRAMETIME, 0, 0, 0);
  if (*(f32 *)(obj + 0x988) < 0.0f) {
    if (obj[0x9db] == 0x1e)
      obj[0x9db] = (char)0xff;
    *(u32 *)(obj + 0x1418) &= 0xffffbfff;
    FUN_004022b1(*(i32 *)((char *)WORLD + 0x5300), obj + 0xb8);
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x62c),
        pos, 0x43, FRAMETIME, 0, 0, 0);
  }
}
