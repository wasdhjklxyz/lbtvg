// batman/unk_00427d30.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nuvec.h"

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void ResetPlayer(struct gameobject_s *arg0, i32 arg1, struct nuvec_s *arg2,
                 i32 arg3);

extern struct gameobject_s *Player[8];

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern i32 PLAYERCOUNT;

struct UnkShadowObj {
  char pad0[0x84];
  f32 y;
  char pad1[0x21c - 0x88];
  f32 floor_height;
};
extern f32 ComplexShadowBase;
extern i32 VehicleArea;
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance,
                        f32 far_distance);

// FUNCTION: LEGOBATMAN 0x004261c0
void ConfigureComplexShadow(UnkShadowObj *object) {
  NUVEC direction;
  f32 distance;
  if (object != NULL) {
    direction.x = 65536.0f;
    direction.y = object->y;
    direction.z = object->floor_height - 0.1f;
  } else {
    direction.x = 0.0f;
    direction.y = -ComplexShadowBase * 0.25;
    direction.z = 0.0f;
  }
  distance = VehicleArea != 0 ? 150.0f : 30.0f;
  NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009370f0;
struct Unk426f80Obj {
  char pad0[0x1278];
  f32 f1278;
};

struct CharSysView2 {
  char pad0[0x10];
  i32 count;
  char pad14[4];
  char *chars;
};
struct GCDataView2 {
  char pad0[4];
  char *layers;
  char pad8[0x234];
  u8 layer_count;
  char pad23d[3];
};
extern CharSysView2 *apicharsys;
extern GCDataView2 *GCDataList;
i32 NuHGobjGetLayerIndex(const char *name, void *object);

extern u8 g_unk00936b4c[];
extern u8 g_unk00936b50[];
extern u8 g_unk00936b54[];

// FUNCTION: LEGOBATMAN 0x00426960
struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object) {
  struct gameobject_s *other = 0;
  if (object == Player[0]) {
    other = Player[1];
  } else if (object == Player[1]) {
    other = Player[0];
  } else {
    return 0;
  }
  if (other != 0) {
    if (((unsigned char *)other)[0x1fc] & 0x80) {
      return other;
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00426c50
static void FUN_00426c50(char *obj) {
  *(u32 *)(obj + 0x1584) = 0x81;
  *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b54[qrand() / 21846];
  *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b50[qrand() / 21846];
  *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b4c[qrand() / 21846];
}

extern u8 g_unk00936b58[];
extern u8 g_unk00936b5c[];
extern u8 g_unk00936b60[];
extern u8 g_unk00936b64[];
extern u8 g_unk00936b68[];
extern u8 g_unk00936b6c[];

// STUB: LEGOBATMAN 0x00426d10
static void FUN_00426d10(char *obj) {
  if ((f64)qrand() * (1.0 / 65536.0) < 0.5) {
    *(u32 *)(obj + 0x1584) = 0x4001;
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b6c[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b68[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b64[qrand() / 21846];
    *(u32 *)(obj + 0x1414) &= 0xffffbfff;
  } else {
    *(u32 *)(obj + 0x1584) = 3;
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b60[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b5c[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b58[qrand() / 21846];
    *(u32 *)(obj + 0x1414) |= 0x4000;
  }
}

// FUNCTION: LEGOBATMAN 0x00426ec0
void FUN_00426ec0(void) {
  i32 i = 0;
  if (apicharsys->count > 0) {
    char *c = 0;
    do {
      char *ch = apicharsys->chars + (i32)c;
      GCDataView2 *d = &GCDataList[*(i16 *)ch];
      i32 j;
      for (j = 0; j < d->layer_count; j++) {
        *(i16 *)(d->layers + j * 0x1c + 0x1a) =
            (i16)NuHGobjGetLayerIndex(d->layers + j * 0x1c, *(void **)(ch + 4));
      }
      i++;
      c += 0x6c;
    } while (i < apicharsys->count);
  }
}

// FUNCTION: LEGOBATMAN 0x00426f80
i32 FUN_00426f80(Unk426f80Obj *obj) {
  if (Cheat_IsOn(&g_unk009370f0)) {
    return 1;
  }
  if (obj != NULL && obj->f1278 > 0.0f) {
    return 1;
  }
  return 0;
}

// from saga-pc legogame/creature.cpp
// FUNCTION: LEGOBATMAN 0x00427d30
extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
  i32 i;
  NUVEC offset = {0.0f, 0.0f, 0.2f};
  for (i = 0; i < PLAYERCOUNT; i++) {
    NUVEC position = {x, y, z};
    NuVecAdd(&position, &position, &offset);
    ResetPlayer(Player[i], 1, &position, 1);
    NuVecRotateY(&offset, &offset, 0x2000);
  }
}

struct Unk42a990Obj {
  char pad0[0x50];
  char *f50;
  char pad54[0x1548 - 0x54];
  f32 f1548;
  char pad154c[0x15c3 - 0x154c];
  u8 f15c3;
  u8 f15c4;
};
struct Unk42a990CharSys {
  char pad0[0x18];
  char *f18;
  u16 *f1c;
};
struct Unk42a990WorldPlayer {
  char padd[0xd0];
  f32 fd0;
};
struct Unk42a990World {
  char pad0[0x12c];
  Unk42a990WorldPlayer *f12c;
};
struct Unk42a990Mtx {
  f32 m[16];
};

extern Unk42a990World *WORLD;
i32 MatrixReflection(void *matrix, i32 axis, f32 plane, f32 override_plane,
                     void *out);
void FUN_00401c58(void *a, i32 b, void *c, i32 d, void *e, i32 f, i32 g, i32 h,
                  i32 i);

// STUB: LEGOBATMAN 0x0042a990
static void FUN_0042a990(i32 idx, Unk42a990Mtx *mtx, Unk42a990Obj *obj, i32 ci,
                         Unk42a990Mtx *base, i32 a4, i32 reflect, i32 a6,
                         i32 a7) {
  if (mtx == 0) {
    if (idx == -1)
      return;
    if (*(i32 *)(obj->f50 + idx * 4 + 0x14) == 0)
      return;
  }
  Unk42a990CharSys *cs = (Unk42a990CharSys *)apicharsys;
  u16 v = cs->f1c[ci];
  if (v == 0xffff)
    return;
  char *ch = cs->f18 + (i16)v * 0x6c;
  Unk42a990Mtx local;
  if (mtx != 0)
    local = *mtx;
  else
    local = base[idx];
  Unk42a990Mtx out;
  Unk42a990Mtx *rm = 0;
  if (reflect != 0 && obj->f15c4 != 0 && obj->f1548 != 2000000.0) {
    if (MatrixReflection(&local, obj->f15c3, obj->f1548, WORLD->f12c->fd0,
                         &out) != 0)
      rm = &out;
  }
  FUN_00401c58(ch, a6, &local, 0, rm, a4, 0, a7, 0);
}

// STUB: LEGOBATMAN 0x0042aaf0
void FUN_0042aaf0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8) {
  FUN_0042a990(-1, (Unk42a990Mtx *)a1, (Unk42a990Obj *)a2, a3,
               (Unk42a990Mtx *)a4, a5, a6, a7, a8);
}

// STUB: LEGOBATMAN 0x0042ab30
void FUN_0042ab30(Unk42a990Obj *obj, i32 a2, i32 a3) {
  FUN_0042a990(-1, 0, obj, 0, 0, 0, 0, 0, 0);
}
