// gameapi/unk_005e23d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x005e23d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005e23d0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "../nu2api/numath/nuvec.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/actions/movement/climbing.h
typedef struct climb_slot_s {   // size 0x20
  NUVEC normal;                 // 0x00
  f32 impact_x;                 // 0x0c
  f32 impact_z;                 // 0x10
  struct AIPATHCNX *connection; // 0x14
  struct AIPATH *path;          // 0x18
  u32 flags;                    // 0x1c
} CLIMB_SLOT;

// TCS layout, from saga-pc gameapi/ai/aisys/gameaiscript.h
typedef struct climb_system_s { // size 0x8
  struct climb_slot_s *objects; // 0x0
  u16 count;                    // 0x4
  u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct ClimbInfo_s {
  u8 pad0[0x28];
  f32 f28;
};

struct ClimbObj_s {
  u8 pad0[0x9d0];
  i16 s9d0;
  u8 pad9d2[0x112c - 0x9d2];
  ClimbInfo_s *info; // 0x112c
};

// GLOBAL: LEGOBATMAN 0x009618a4
extern i16 ClimbDefault;
// GLOBAL: LEGOBATMAN 0x009618a8
extern i16 ClimbAlt;
// GLOBAL: LEGOBATMAN 0x009619a4
extern i16 ClimbOverride;

extern f32 g_unk0096171c;

struct Unk005e2c60Obj {
  char pad0[0x5a];
  u16 angle;
  char pad5c[0x190 - 0x5c];
  f32 f190, f194, f198;
  char pad19c[0x94c - 0x19c];
  f32 f94c, f950, f954;
  char pad958[0x1440 - 0x958];
  f32 f1440, f1444, f1448;
};

// STUB: LEGOBATMAN 0x005e2c60
static i32 FUN_005e2c60(Unk005e2c60Obj *o) {
  o->f1440 = (NuSinApprox(o->angle) * g_unk0096171c + o->f94c - o->f190) * 10.0;
  o->f1448 =
      (NuSinApprox(o->angle + 0x4000) * g_unk0096171c + o->f954 - o->f198) *
      10.0;
  o->f1444 = (o->f950 - o->f194) * 10.0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e2d30
void ClimbObj_SelectAnim(ClimbObj_s *obj) {
  i16 v;
  obj->s9d0 = ClimbDefault;
  if (obj->info->f28 > 0.0f) {
    v = ClimbOverride;
    if (v == -1) {
      v = ClimbAlt;
      if (v == -1)
        return;
    }
    obj->s9d0 = v;
  }
}

void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern f32 g_unk00ac74f8;

u16 SeekRot(u16 current, u16 target, f32 rate);

struct RotSeekView {
  char pad0[0x244];
  u16 r244;
  u16 r246;
  u16 r248;
  char pad24a[0x9c8 - 0x24a];
  u16 f9c8;
  char pad9ca[0x15c2 - 0x9ca];
  u8 b15c2;
};

// FUNCTION: LEGOBATMAN 0x005e2d80
void SeekRotToFacing(RotSeekView *o) {
  o->b15c2 = 0;
  o->r244 = SeekRot(o->r244, 0xc000 - o->f9c8, 6.0f);
  o->r248 = SeekRot(o->r248, 0, 10.0f);
}

extern f32 FRAMETIME;
extern i32 g_unk00966648;
extern "C" f32 NuRandFloat(void);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);

struct Unk5e2de0Inner {
  char pad0[0x174];
  u32 mask;
};
struct Unk5e2de0Mid {
  char pad0[0x24];
  Unk5e2de0Inner *inner;
};
struct Unk5e2de0P138 {
  char pad0[8];
  i32 *effects;
};
struct Unk5e2de0A {
  char pad0[0x138];
  Unk5e2de0P138 *p138;
};
struct Unk5e2de0B {
  char pad0[0x50];
  i32 *flags;
  Unk5e2de0Mid *mid;
  char pad58[0xbc8 - 0x58];
  f32 pos[20][16];
};

// FUNCTION: LEGOBATMAN 0x005e2de0
void FUN_005e2de0(Unk5e2de0A *a, Unk5e2de0B *b, f32 rate) {
  f32 t = FRAMETIME / (f64)(1.0f / 60.0f);
  if (NuRandFloat() < t * rate) {
    for (i32 i = 0; i < 20; i++) {
      if ((b->mid->inner->mask & (1 << i)) && b->flags[i + 5] != 0) {
        AddVariableShotDebrisEffectTimed1(a->p138->effects[g_unk00966648 * 5],
                                          b->pos[i], 0x5f, FRAMETIME, 0, 0, 0);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e36d0
void SeekRotToBack(RotSeekView *o) {
  o->b15c2 = 0;
  o->r244 = SeekRot(o->r244, 0x8000 - o->f9c8, 6.0f);
  o->r248 = SeekRot(o->r248, 0, 10.0f);
}

// FUNCTION: LEGOBATMAN 0x005e3730
void Unk_AdjustVec_005e3730(char *obj, nuvec_s *vec) {
  NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac74f8);
  NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
  NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

extern f32 g_unk00ad0c08;

// FUNCTION: LEGOBATMAN 0x005e3770
void Unk_AdjustVec_005e3770(char *obj, nuvec_s *vec) {
  NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ad0c08);
  NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
  NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

extern u32 g_unk009623b4;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);
i32 NewRayCastGetImpactTerrainType(void);

// STUB: LEGOBATMAN 0x005e37b0
i32 Climb_RayCheck_005e37b0(char *obj, i32 type) {
  f32 *temp9;
  nuvec_s a;
  u16 *temp18;
  i32 type_local2;
  f32 temp3;
  char *temp12;
  char *obj_local;
  f32 *temp15;
  double temp17;
  nuvec_s b;
  i32 type_local = type_local2;
  char *temp6;
  double temp22;
  type_local2 = type;
  obj_local = obj;
  a.x = *(f32 *)(obj_local + 0x5c);
  temp6 = obj_local + 0x60;
  temp9 = (f32 *)(obj_local + 0x1528);
  temp3 = (*(f32 *)(temp6)) + ((*temp9 * *(f32 *)(obj_local + 0xa8)));
  a.y = temp3;
  temp12 = obj_local + 0x64;
  a.z = *(f32 *)(temp12);
  b.y = b.x = 0.0f;
  temp15 = (f32 *)(0x1dc + obj_local);
  temp22 = 0.05 + (*temp15);
  temp17 = temp22;
  b.z = (f32)(temp17);
  temp18 = (u16 *)(0x5a + obj_local);
  NuVecRotateY(&b, &b, *temp18);
  if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, 0,
                           0x5f | (g_unk009623b4 | g_unk00aca1f0)) &&
      NewRayCastGetImpactTerrainType() == type_local)
    return 1;
  return 0;
}

// from saga-pc legoapi/climbing.cpp
// FUNCTION: LEGOBATMAN 0x005e4980
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count) {
  CLIMB_SYSTEM *system = NULL;
  if (count != 0) {
    system = (CLIMB_SYSTEM *)GameBufferAlloc(buffer, end, sizeof(*system));
    if (system != NULL) {
      system->capacity = (u16)count;
      system->objects = (CLIMB_SLOT *)GameBufferAlloc(
          buffer, end, system->capacity * sizeof(CLIMB_SLOT));
    }
  }
  return system;
}

void ClimbObject_FindNormal(CLIMB_SLOT *object);

extern NUVEC v001;

struct ClimbInfo005e4c60 {
  char pad0[0x10];
  f32 f10;
  char pad14[4];
  f32 f18;
  i32 f1c;
  struct AIPATH *f20;
};

struct World005e4c60 {
  char pad0[0x2bf8];
  i32 f2bf8;
  char pad1[0x478c - 0x2bfc];
  CLIMB_SYSTEM *climb;
};

static __forceinline CLIMB_SLOT *ClimbFind005e4c60(CLIMB_SYSTEM *s,
                                                   AIPATHCNX *connection) {
  i32 i;
  CLIMB_SLOT *p = s->objects;
  for (i = 0; i < s->count; i++, p++) {
    if (p->connection == connection) {
      return p;
    }
  }
  return 0;
}

static __forceinline CLIMB_SLOT *ClimbAlloc005e4c60(CLIMB_SYSTEM *s) {
  if (s->count < s->capacity) {
    return &s->objects[s->count++];
  }
  return 0;
}

struct ClimbType_s {
  u32 flags; // 0x00
  u8 pad4[0x1c - 4];
};
extern ClimbType_s ClimbTypes[32];
extern i32 g_unk00961730;
extern nuvec_s ShadNorm;

// FUNCTION: LEGOBATMAN 0x005e49d0
void FUN_005e49d0(char *p) {
  u8 *info = *(u8 **)(p + 0x14);
  char *tab = *(char **)(*(char **)(p + 0x18) + 0x7c);
  char *e0 = tab + info[0x10] * 0x5c;
  char *e1 = tab + info[0x11] * 0x5c;
  char *s = e1;
  if (*(f32 *)(e0 + 8) < *(f32 *)(e1 + 8))
    s = e0;
  for (i32 i = 0; i < g_unk00961730; i++) {
    nuvec_s v;
    nuvec_s w;
    nuvec_s o;
    v.x = (f32)(*(f32 *)(s + 0x10) + 0.5);
    v.y = 0.0f;
    v.z = 0.0f;
    NuVecRotateY(&v, &v, (i * 0x10000) / g_unk00961730);
    w.x = *(f32 *)(s + 4);
    w.y = (f32)((*(f32 *)(s + 0x20) + *(f32 *)(s + 0x18)) * 0.5);
    w.z = *(f32 *)(s + 0xc);
    NuVecAdd(&o, &v, &w);
    if (NewRayCastScaleYMask(&w, &v, 0.0f, 1.0f, 0,
                             g_unk00aca1f0 | g_unk009623b4 | 0x5f)) {
      i32 t = (i8)NewRayCastGetImpactTerrainType();
      if (ClimbTypes[t].flags & 0x10000) {
        *(u32 *)(p + 0x1c) |= 1;
        *(nuvec_s *)p = ShadNorm;
        *(f32 *)(p + 0xc) = w.x + v.x;
        *(f32 *)(p + 0x10) = w.z + v.z;
        return;
      }
    }
  }
}

struct Unk5e4b30Buf {
  char *data;
  u16 count;
  u16 cap;
};
struct Unk5e4b30Item {
  char pad0[0x12];
  u16 count;
  char pad14[0x80 - 0x14];
  u32 *entries;
};
struct Unk5e4b30List {
  u8 n;
  char pad1[3];
  Unk5e4b30Item **items;
};
struct Unk5e4b30Sys {
  char pad0[0x21c];
  Unk5e4b30List *list;
};
struct Unk5e4b30World {
  char pad0[0x2bf8];
  Unk5e4b30Sys *sys;
  char pad2bfc[0x478c - 0x2bfc];
  Unk5e4b30Buf *buf;
};
extern "C" void *memset(void *, int, unsigned int);
extern u32 g_unk00ab07f8;
extern u32 g_unk00ab07fc;

// FUNCTION: LEGOBATMAN 0x005e4b30
void FUN_005e4b30(Unk5e4b30World *w) {
  if (w && w->sys && w->sys->list && w->buf) {
    w->buf->count = 0;
    memset(w->buf->data, 0, w->buf->cap << 5);
    for (i32 i = 0; i < w->sys->list->n; i++) {
      Unk5e4b30Item *it = w->sys->list->items[i];
      if (it) {
        u32 *e = it->entries;
        for (i32 j = 0; j < it->count; j++, e += 10) {
          if (w->buf->count < w->buf->cap &&
              ((g_unk00ab07fc | g_unk00ab07f8) & (e[1] | e[0]))) {
            char *slot = w->buf->data + (w->buf->count << 5);
            w->buf->count++;
            *(u32 **)(slot + 0x14) = e;
            *(Unk5e4b30Item **)(slot + 0x18) = it;
            FUN_005e49d0(slot);
          }
        }
      }
    }
  }
}

// STUB: LEGOBATMAN 0x005e4c60
void FUN_005e4c60(World005e4c60 *world, AIPATHCNX *connection,
                  ClimbInfo005e4c60 *info) {
  if (world != 0 && world->f2bf8 != 0 && world->climb != 0) {
    if (connection != 0 && info != 0) {
      CLIMB_SLOT *object = ClimbFind005e4c60(world->climb, connection);
      if (object == 0) {
        object = ClimbAlloc005e4c60(world->climb);
      }
      if (object != 0) {
        object->flags = (object->flags & ~2) | 1;
        object->connection = connection;
        object->path = info->f20;
        object->impact_x = info->f10;
        object->impact_z = info->f18;
        object->normal = v001;
        NuVecRotateY(&object->normal, &object->normal, info->f1c + 0x8000);
      }
    }
  }
}

// from saga-pc legoapi/climbing.cpp
// FUNCTION: LEGOBATMAN 0x005e4d50
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX *connection) {
  i32 index;
  CLIMB_SLOT *object;
  if (system != NULL) {
    object = system->objects;
    for (index = 0; index < system->count; ++index, ++object) {
      if (object->connection != connection) {
        continue;
      }
      if (object->flags & 2) {
        return NULL;
      }
      if (object->flags & 1) {
        return object;
      }
      ClimbObject_FindNormal(object);
      if (object->flags & 1) {
        return object;
      }
      object->flags |= 2;
    }
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x009623cc
// GLOBAL: LEGOBATMAN 0x00ac74f4
extern i32 (*ClimbCheckFn)(void *obj);

// FUNCTION: LEGOBATMAN 0x005e2ce0
i32 ClimbType_Allowed(void *obj, u32 type) {
  if (type <= 0x1f && (ClimbTypes[type].flags & 0x10000)) {
    if (type == 5) {
      if (ClimbCheckFn == NULL)
        return 0;
      if (ClimbCheckFn(obj) == 0)
        return 0;
    }
    return 1;
  }
  return 0;
}
