// batman/unk_004d5280.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
// FUNCTION: LEGOBATMAN 0x004d5280
int Unk_004d5280(void) {
  WorldInfo_CurrentlyActive();
  return 0;
}

struct nuvec_s {
  f32 x, y, z;
};
struct GameObject_s;
struct DragWorld {
  char pad0[0x130];
  char *area;
};
extern DragWorld *WORLD;
extern f32 FRAMETIME;
extern char *AREA_9ca8e8, *AREA_9ca928, *AREA_9ca900, *AREA_9ca938;
void DropInOutCode(GameObject_s *o);
void ApplyGravity(GameObject_s *o, void *a, f32 b, f32 c, void *d);
i32 KillGameObject(void *obj, i32 a, i32 b);
void Unk_00401438(GameObject_s *o);
f32 Unk_0065c5b0(char *obj);
f32 SeekValF(f32 current, f32 target, f32 rate);
char *FUN_005de890(WORLDINFO_s *w, nuvec_s *pos, f32 r, i32 flags);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x004d87c0
void Move_DRAGBOMB(GameObject_s *object) {
  char *o = (char *)object;
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  DropInOutCode(object);
  if (*(u32 *)(o + 0x130c) & 0x20) {
    return;
  }
  if (WORLD->area == AREA_9ca8e8 || WORLD->area == AREA_9ca928 ||
      WORLD->area == AREA_9ca900 ||
      (WORLD->area == AREA_9ca938 && *(u8 *)(o + 0x9db) == 0xff)) {
    f32 a;
    f32 b;
    a = (*(f32 *)(o + 0x188) - *(f32 *)(o + 0x17c)) * Unk_0065c5b0(o) +
        *(f32 *)(o + 0x17c);
    a = *(f32 *)(o + 0x968) + a;
    if (WORLD->area != AREA_9ca938) {
      b = *(f32 *)(o + 0x220);
    } else {
      b = 0.5f;
    }
    if (b < 200.0) {
      *(f32 *)(o + 0x1444) = (b - a) * 3.0;
    }
    *(f32 *)(o + 0x6c) =
        SeekValF(*(f32 *)(o + 0x6c), *(f32 *)(o + 0x1444), 10.0f);
  } else {
    ApplyGravity(object, 0, 0.0f, 0.0f, 0);
  }
  if (!(*(u32 *)(o + 0x1414) & 0x1000)) {
    char *p = FUN_005de890(wi, (nuvec_s *)(o + 0x5c), 5.99f, 0);
    if (p && (*(u32 *)(p + 0xa4) & 0x4000000)) {
      nuvec_s d;
      nuvec_s t;
      t = *(nuvec_s *)(p + 0x58);
      NuVecSub(&d, &t, (nuvec_s *)(o + 0x5c));
      NuVecNorm(&d, &d);
      NuVecScale(&d, &d, 50.0f);
      *(f32 *)(o + 0x68) =
          SeekValF(*(f32 *)(o + 0x68), d.x,
                   *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xd8));
      *(f32 *)(o + 0x70) =
          SeekValF(*(f32 *)(o + 0x70), d.z,
                   *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xd8));
      if (NuVecDistSqr(&t, (nuvec_s *)(o + 0x80), 0) < 0.5f) {
        KillGameObject(object, 2, 0);
      }
    }
  }
  if (*(i16 *)(o + 0x24a) != -1 && *(u8 *)(o + 0x9db) != 0xff) {
    KillGameObject(object, 2, 0);
  }
  if (WORLD && WORLD->area && (*(u8 *)(WORLD->area + 0x7c) & 4)) {
    Unk_00401438(object);
  }
  if (*(u8 *)(o + 0x9db) == 0x34) {
    f32 timer = *(f32 *)(o + 0x98c) + FRAMETIME;
    *(f32 *)(o + 0x98c) = timer;
    if (timer > 10.0f) {
      KillGameObject(object, 2, 1);
    }
  }
}
