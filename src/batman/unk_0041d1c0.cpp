// batman/unk_0041d1c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/area_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0041d3c0
static void NuMtxSetRotationYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x0041d480
static void NuMtxRotateXInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0041d340
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0041d580
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x0041d680
static void NuMtxRotateZInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x0041d1c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0041d1e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0041d2a0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0041d2f0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0041d310
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0041d1c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0041d1c0(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_0041d1c0(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// Mac order: Collection_CheckDrivingVehicleFn, ..Floating.., ..Flying..,
// VehicleArea_GetCollection, FixUpCharacters (after InitDefaultGame).

typedef struct GCDATA_s {
  u8 pad0[0x14c];
  u32 flags_lo : 13; // 0x14c
  u32 floating : 1;
  u32 flying : 1;
  u32 flags_hi : 17;
  u8 pad150[0x240 - 0x150];
} GCDATA;

extern GCDATA *g_unk00acb82c;

// GLOBAL: LEGOBATMAN 0x00a958c0
extern i32 g_unk00a958c0;
// GLOBAL: LEGOBATMAN 0x00a958b8
extern i32 g_unk00a958b8;

// FUNCTION: LEGOBATMAN 0x0041d780
i32 Unk0041d780(void) { return g_unk00a958c0 - g_unk00a958b8; }

// Collection check callback (address taken), no Mac counterpart.
// FUNCTION: LEGOBATMAN 0x0041d790
i32 CollectionCheckUnk0041d790(i32 id) { return id == 2; }

// FUNCTION: LEGOBATMAN 0x0041d7a0
i32 Collection_CheckDrivingVehicleFn(i32 id) {
  if (g_unk00acb82c[id].floating || g_unk00acb82c[id].flying)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0041d7d0
i32 Collection_CheckFloatingVehicleFn(i32 id) {
  return g_unk00acb82c[id].floating;
}

// FUNCTION: LEGOBATMAN 0x0041d800
i32 Collection_CheckFlyingVehicleFn(i32 id) { return g_unk00acb82c[id].flying; }

typedef struct COLLECTION_s COLLECTION;

// GLOBAL: LEGOBATMAN 0x009c591c
extern COLLECTION g_unk009c591c;
// GLOBAL: LEGOBATMAN 0x009c5904
extern COLLECTION g_unk009c5904;
// GLOBAL: LEGOBATMAN 0x009c5934
extern COLLECTION g_unk009c5934;
// GLOBAL: LEGOBATMAN 0x009c58a0
extern COLLECTION g_unk009c58a0;

// FUNCTION: LEGOBATMAN 0x0041d830
COLLECTION *VehicleArea_GetCollection(AREADATA *area) {
  if (area->flags & 4)
    return &g_unk009c591c;
  if ((area->flags & 0x180001) == 0x80001)
    return &g_unk009c5904;
  if ((area->flags & 0x180001) == 0x100001)
    return &g_unk009c5934;
  return &g_unk009c58a0;
}

typedef struct CHARACTERDATA_s {
  i32 type; // 0x00
  u8 pad04[0x14];
  void *move_fn;    // 0x18
  void *animate_fn; // 0x1c
  u8 pad20[0x48 - 0x20];
} CHARACTERDATA;

typedef struct CHARFIXUP_s {
  char *name;
  i16 *id;
} CHARFIXUP;

extern CHARACTERDATA *g_unk00acb81c;
extern i32 g_unk00acb820;
// GLOBAL: LEGOBATMAN 0x00963cd0
extern GCDATA g_unk00963cd0;
// GLOBAL: LEGOBATMAN 0x009cd6c8
extern i16 g_unk009cd6c8;

i32 CharIDFromName(char *name);
void Move_CHARACTER(void);
void Animate_CHARACTER(void);

// from saga legoapi/characters/core/characters.cpp
// FUNCTION: LEGOBATMAN 0x0041d880
void FixUpCharacters(CHARFIXUP *fixup) {
  i32 i;

  for (i = 0; i < g_unk00acb820; i++) {
    g_unk00acb82c[i] = g_unk00963cd0;
    if (g_unk00acb81c[i].type == -1)
      g_unk00acb81c[i].type = g_unk009cd6c8;
    if (g_unk00acb81c[i].move_fn == NULL)
      g_unk00acb81c[i].move_fn = (void *)Move_CHARACTER;
    if (g_unk00acb81c[i].animate_fn == NULL)
      g_unk00acb81c[i].animate_fn = (void *)Animate_CHARACTER;
  }

  if (fixup != NULL) {
    while (fixup->name != NULL) {
      if (fixup->id != NULL)
        *fixup->id = (i16)CharIDFromName(fixup->name);
      fixup++;
    }
  }
}

void SetMoveAndAnimateFunctions(u32 a, u32 b, u32 c, u32 d, i32 type,
                                void *move, void *animate, void *postanimate);
void Move_JEDI(void);
void Animate_JEDI(void);
void Move_CANNON(void);
void Animate_CANNON(void);
void Move_VEHICLE(void);
void Animate_VEHICLE(void);
void Move_BEAST(void);
void Animate_BEAST(void);
void Move_CRITTER(void);
void Animate_CRITTER(void);
void Move_DRAGBOMB(void);

// GLOBAL: LEGOBATMAN 0x009364a4
extern i16 id_DRAGBOMBGROUND;
// GLOBAL: LEGOBATMAN 0x009364a8
extern i16 id_DRAGBOMBAIR;
// GLOBAL: LEGOBATMAN 0x009364ac
extern i16 id_DRAGBOMBWATER;
// GLOBAL: LEGOBATMAN 0x009364b0
extern i16 id_DRAGBOMBBONUS;
// GLOBAL: LEGOBATMAN 0x009364b4
extern i16 id_DRAGBOMBBONUS2;

// Batman's version of saga legoapi/characters/core/charconfig.cpp; the
// function names come from the Mac build (same calls, same order).
// FUNCTION: LEGOBATMAN 0x0041d960
void ExtraCharacterFixUpAfterConfig(void) {
  SetMoveAndAnimateFunctions(8, 8, 0, 0, -1, (void *)Move_JEDI,
                             (void *)Animate_JEDI, NULL);
  SetMoveAndAnimateFunctions(0, 0, 0x800, 0x800, -1, (void *)Move_CANNON,
                             (void *)Animate_CANNON, NULL);
  SetMoveAndAnimateFunctions(0x2000, 0x2000, 0, 0, -1, (void *)Move_VEHICLE,
                             (void *)Animate_VEHICLE, NULL);
  SetMoveAndAnimateFunctions(0x40000000, 0x40000000, 0, 0, -1,
                             (void *)Move_BEAST, (void *)Animate_BEAST, NULL);
  SetMoveAndAnimateFunctions(0, 0, 0, 0, 7, (void *)Move_CRITTER,
                             (void *)Animate_CRITTER, NULL);
  SetMoveAndAnimateFunctions(0, 0, 0, 0, 7, (void *)Move_CRITTER,
                             (void *)Animate_CRITTER, NULL);
  SetMoveAndAnimateFunctions(0, 0, 0, 0, 13, (void *)Move_VEHICLE,
                             (void *)Animate_VEHICLE, NULL);
  if (id_DRAGBOMBGROUND != -1)
    g_unk00acb81c[id_DRAGBOMBGROUND].move_fn = (void *)Move_DRAGBOMB;
  if (id_DRAGBOMBAIR != -1)
    g_unk00acb81c[id_DRAGBOMBAIR].move_fn = (void *)Move_DRAGBOMB;
  if (id_DRAGBOMBWATER != -1)
    g_unk00acb81c[id_DRAGBOMBWATER].move_fn = (void *)Move_DRAGBOMB;
  if (id_DRAGBOMBBONUS != -1)
    g_unk00acb81c[id_DRAGBOMBBONUS].move_fn = (void *)Move_DRAGBOMB;
  if (id_DRAGBOMBBONUS2 != -1)
    g_unk00acb81c[id_DRAGBOMBBONUS2].move_fn = (void *)Move_DRAGBOMB;
}

void AISysGetCharacterPathPos(AISYS_s *sys, GameObject_s *obj, void *ai, i32 a,
                              i32 b);

// Batman's version of saga legoapi/characters/core/players.cpp; Mac order
// after ExtraCharacterFixUpAfterConfig and ResetPlayerPacket.
// STUB: LEGOBATMAN 0x0041de50
// all stores right but the 0x3b6/0x3b8 -1 pair: cl sinks them below the
// 0x141c..0x1428 zero stores wherever they sit in the source.
void ResetPlayerAI(GameObject_s *obj) {
  obj->f15d4 = 0.0f;
  obj->b480_5 = 0;
  obj->b480_6 = 0;
  obj->b1410_25 = 0;
  obj->b480_9 = 0;
  obj->p424 = NULL;
  obj->p428 = NULL;
  obj->s3b6 = -1;
  obj->s3b8 = -1;
  obj->u418 = 0;
  obj->b15ca = 0;
  obj->b15cb = 0;
  obj->u15d0 = 0;
  obj->b15cc = 0;
  obj->u141c = 0;
  obj->u1420 = 0;
  obj->u1424 = 0;
  obj->u490 = 0;
  obj->u1428 = 0;
  memset((u8 *)obj + 0x3e8, 0, 0x1c);
  obj->b3cd = 0;
  obj->s3b4 = -1;
  obj->b3cc = 0xff;
  AISysGetCharacterPathPos(g_unk00960894->aiSys2bf8, obj, obj->process290, 0xff,
                           1);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_0041d480(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

void FUN_005bea10(char *obj);

struct MISSIONSYS;
void *Mission_Active(MISSIONSYS *ms);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
void FUN_0041df70(GameObject_s *obj);
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x0041e050
void FUN_0041e050(char *name) {
  if (Mission_Active(NULL) == NULL && name != NULL) {
    GameObject_s *obj = GetNamedGameObject(g_unk00960894->aiSys2bf8, name);
    if (obj != NULL) {
      if (FreePlay == 0 || (*(u32 *)((char *)obj + 0x1f8) & 0x400) != 0) {
        FUN_0041df70(obj);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0041e0c0
void FUN_0041e0c0(char *obj) {
  char *src = *(char **)(obj + 0x54);
  *(f32 *)(obj + 0xa8) = *(f32 *)(src + 0x3c);
  *(f32 *)(obj + 0x1530) = *(f32 *)(src + 0x30);
  *(f32 *)(obj + 0x1524) = *(f32 *)(src + 0x34);
  *(f32 *)(obj + 0x1528) = *(f32 *)(src + 0x38);
  FUN_005bea10(obj);
}

extern i32 HIGHGAMEOBJECT;
extern char *g_unk00ab364c;
void FreeTorpedoPacket(void **packet);
void RemoveGameObject(char *object, i32 unused);

struct Unk0041e150Rec {
  u32 a;
  u16 b;
  u8 c, d, e, f, g;
  u8 pad;
  f32 h;
  u32 i;
};
extern i32 g_unk009c5974;
extern u8 g_unk009ca018[];
extern Unk0041e150Rec g_unk00ab3658[8];
extern char *g_unk00ab3960[8];
extern u16 g_unk00ab36f8[8];
extern u32 g_unk009c5880[8];
extern u8 g_unk009cdd08[8];

// STUB: LEGOBATMAN 0x0041e150
i32 FUN_0041e150(i32 count) {
  i32 n = 0;
  for (i32 i = 0; i < count; i++) {
    if (g_unk009c5974 == 1 && g_unk009ca018[i * 4 + 3] != 4)
      continue;
    char *p = g_unk00ab3960[n];
    if (p == 0)
      break;
    if (g_unk009c5974 == 1) {
      g_unk00ab36f8[n] = *(u16 *)(g_unk009ca018 + i * 4);
    } else if (g_unk009c5974 != 2) {
      g_unk00ab36f8[n] = *(u16 *)(p + 0x15b0);
    }
    Unk0041e150Rec *r = &g_unk00ab3658[n];
    *(u8 *)((char *)r + 6) = (*(u32 *)(p + 0x1fc) >> 7) & 1;
    if (p[0x9db] == 6 || p[0x131d] == 2) {
      r->d = 0;
    } else if ((*(u32 *)(p + 0x130c) & 0x80000) || p[0x131d] != 0) {
      r->d = 1;
    } else {
      r->d = 0;
    }
    u32 *q = *(u32 **)(p + 0xb88);
    if (q)
      r->a = *q;
    else
      r->a = 0;
    r->g = p[0x131c] == 1;
    if (p[0x257] != 0) {
      r->e = p[0x15c6];
      r->f = 4;
    } else {
      r->e = p[0x15c7];
      r->f = p[0x1322];
    }
    r->i = *(u32 *)(p + 0x1574);
    r->b = *(u16 *)(p + 0x15ac);
    r->h = *(f32 *)(p + 0x1278);
    g_unk009c5880[n] = *(u32 *)(p + 0x1144);
    u8 *t = *(u8 **)(p + 0x114c);
    if (t)
      g_unk009cdd08[n] = *t;
    else
      g_unk009cdd08[n] = 0;
    n++;
  }
  g_unk009c5974 = 0;
  for (i32 j = n; j < 8; j++)
    g_unk00ab36f8[j] = 0xffff;
  return n;
}

// FUNCTION: LEGOBATMAN 0x0041e3e0
void FUN_0041e3e0() {
  char *obj = g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
    if ((*(u8 *)(obj + 0x1fc) & 1) && (*(u32 *)(obj + 0x1f8) & 0x400)) {
      FreeTorpedoPacket((void **)(obj + 0x114c));
      RemoveGameObject(obj, 1);
    }
  }
}

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void NewBuzzFrames(void *pad, i32 frames, i32 unused);
void FUN_005d52f0(i32 id);
extern f32 FRAMETIME;
extern i32 g_unk00960e48;

extern nuvec_s g_unk0095fd20;

struct Item41e6f0 {
  i32 f0;
  u32 flags;
};
struct Set41e6f0 {
  char pad0[8];
  Item41e6f0 **items;
  i32 *present;
};

// FUNCTION: LEGOBATMAN 0x0041e450
void FUN_0041e450(char *out) {
  if (out) {
    char *obj = g_unk00ab364c;
    *(u64 *)(out + 0x2808) = 0;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
      if ((*(u8 *)(obj + 0x1fc) & 1) && (*(u32 *)(obj + 0x1f8) & 0x400) &&
          *(u8 *)(obj + 0x3ce) == 4) {
        *(u64 *)(out + 0x2808) |= (u64)1 << i;
      }
    }
  }
}

struct World0041e4f0 {
  char pad0[0x2bf8];
  void *ai;
};
extern World0041e4f0 *WORLD;
extern "C" char DAT_00852228[];
void _AIScriptProcessorInit(void *, void *, void *, int, int, int, int, void *,
                            int);

// FUNCTION: LEGOBATMAN 0x0041e4f0
void FUN_0041e4f0(char *obj) {
  void **slot = (void **)(obj + 0x290);
  void *p = *slot;
  if (p != 0) {
    if (*(unsigned *)(obj + 0x1fc) & 0x1000) {
      _AIScriptProcessorInit(WORLD->ai, slot, slot, 0, 0, 0, 0, p,
                             *(int *)((char *)p + 0x3c));
    } else {
      _AIScriptProcessorInit(WORLD->ai, slot, slot, 0, 0, (int)DAT_00852228, 0,
                             p, 0);
    }
    *(int *)(obj + 0x2f4) = 0;
  }
}
// write it here

f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
extern f32 g_unk02a14db0;
struct AnimTabs {
  char pad0[8];
  u8 **a;
  i32 *b;
};
// FUNCTION: LEGOBATMAN 0x0041e5a0
void FUN_0041e5a0(char *obj, i32 mode, i32 anim) {
  if (anim == 0x97 || anim == 0x15f || anim == 0x164)
    return;
  f32 d;
  *(f32 *)(obj + 0x284) = 0.0f;
  AnimTabs *t = *(AnimTabs **)(obj + 0x50);
  *(i16 *)(obj + 0x28c) = (i16)anim;
  i32 lo = 0;
  if (t->b[(i16)anim] != 0)
    lo = t->a[(i16)anim][0xc];
  if (lo > 0) {
    i32 hi = t->a[(i16)anim][0xd];
    if (hi > lo)
      lo += qrand() / (0xffff / (hi - lo) + 1);
    *(f32 *)(obj + 0x288) =
        _AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x28c), 0.0f, 0.0f,
                      0) *
            lo -
        g_unk02a14db0;
  } else {
    *(f32 *)(obj + 0x288) = qrand() * (f64)(1.0f / 65535.0f) * 7.0 + 8.0;
  }
  if (mode > 0) {
    *(f32 *)(obj + 0x280) = 0.0f;
    if (mode > 1)
      *(i16 *)(obj + 0x28e) = -1;
  }
}

// STUB: LEGOBATMAN 0x0041e6f0
void FUN_0041e6f0(i32 *out, i32 *count, i32 a, i32 b, Set41e6f0 *set) {
  if (!out || !count) {
    return;
  }
  {
    *count = 0;
    for (i32 i = 0; i < 0x1a3; i++) {
      if (set->present[i] && (set->items[i]->flags & 0x10)) {
        u32 fl = set->items[i]->flags;
        if (a == b) {
          if (!(fl & 0x200000)) {
            continue;
          }
        } else if (fl & 0x200000) {
          continue;
        }
        out[*count] = i;
        (*count)++;
      }
    }
  }
}

// STUB: LEGOBATMAN 0x0041e790
static void FUN_0041e790(char *obj, i32 arg) {
  i32 count;
  i32 buf[0x1a3];
  FUN_0041e6f0(buf, &count, arg, 0x19, *(Set41e6f0 **)(obj + 0x50));
  if (count > 0) {
    do {
      i32 idx = 0;
      if (count > 1) {
        idx = qrand() / (0xffff / count + 1);
      }
      *(i16 *)(obj + 0x28c) = (i16)buf[idx];
    } while (count > 1 && *(i16 *)(obj + 0x28c) == *(i16 *)(obj + 0x28e));
    AnimTabs *t = *(AnimTabs **)(obj + 0x50);
    u8 *e = t->a[*(i16 *)(obj + 0x28c)];
    i32 lo = e[0xc];
    i32 n = 1;
    if (lo > 0) {
      i32 hi = e[0xd];
      n = lo;
      if (hi > 0 && hi > lo) {
        n = lo + qrand() / (0xffff / (hi - lo) + 1);
      }
    }
    *(i16 *)(obj + 0x28e) = *(i16 *)(obj + 0x28c);
    if (n > 1 && !(*(u32 *)(t->a[*(i16 *)(obj + 0x28c)] + 4) & 2)) {
      n = 1;
    }
    *(f32 *)(obj + 0x284) = 0.0f;
    *(f32 *)(obj + 0x288) =
        _AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x28c), 0.0f, 0.0f,
                      0) *
            n -
        g_unk02a14db0;
  } else {
    FUN_0041e5a0(obj, 0, arg);
  }
}

// STUB: LEGOBATMAN 0x00420680
static void FUN_00420680(char *obj) {
  obj[0x251] = 0;
  obj[0x132c] = 0;
  *(nuvec_s *)(obj + 0x144c) = g_unk0095fd20;
  *(f32 *)(obj + 0x220) = 2000000.0f;
  *(f32 *)(obj + 0x224) = 2000000.0f;
  obj[0x24f] = -1;
  obj[0x250] = -1;
  *(i16 *)(obj + 0x15b8) = -1;
}

// STUB: LEGOBATMAN 0x00420700
static void FUN_00420700(char *obj) {
  if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
    NewBuzzFrames(**(void ***)(obj + 0x112c), 1, 0);
  }
  if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x148) & 0x1000) {
    FUN_005d52f0(g_unk00960e48);
  }
}

extern struct {
  u32 flags;
  char pad[24];
} ClimbTypes[];
extern f32 g_unk00852224;
extern f32 DAT_00851120;
i32 FUN_006370f0(void *a, void *b);
void FUN_0043eab0(void *o, int a, f32 f);
u32 FUN_0048df00(void *o, i32 type);
i32 KillPlayer(void *obj, i32 a, i32 force, nuvec_s *pos);
void AddPickups(i32 a, i32 b, i32 c, i32 d, nuvec_s *pos, nuvec_s *dir, f32 e,
                i32 f, f32 g, f32 h, void *obj, i32 i, i32 j);

// STUB: LEGOBATMAN 0x00420770
static i32 FUN_00420770(i32 idx, char *obj, f32 *p) {
  i32 ebp = 0;
  u32 flags = ClimbTypes[idx].flags;
  if (flags & 0x80000) {
    if (FUN_006370f0(obj + 0x5c, obj) == 0)
      ebp = 1;
  }
  flags = ClimbTypes[idx].flags;
  if (!(flags & 1)) {
    if (flags & 0x20) {
      char *h = *(char **)(obj + 0x1144);
      if (!h || !(h[0x14] & 1))
        goto cont;
    }
    if (ebp)
      goto cont;
    if (flags & 0x4000) {
      char *o = *(char **)(obj + 0x54);
      if (!(o[4] & 0x10) && !(*(u32 *)(*(char **)(o + 0x24) + 0x13c) & 0x8000))
        goto cont;
    }
    if (!(flags & 0x8000))
      return 0;
    if (*(u8 *)(obj + 0x24c) != 0xff && 0.0f > p[1])
      return 0;
  }
cont:
  if (*(u8 *)(obj + 0x24f) == 6 &&
      (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x13c) & 0x4000000))
    return 0;
  FUN_0043eab0(obj, 1, 0.0f);
  if ((*(u8 *)(obj + 0x1fc) & 0x80) && BonusWinner == -1) {
    u32 t = FUN_0048df00(obj, 1);
    AddPickups(t, 0, 0, 0, (nuvec_s *)(obj + 0x80), 0, DAT_00851120, -1, 1.0f,
               g_unk00852224, obj, 1, 0);
  }
  KillPlayer(obj, 2, 1, 0);
  return 1;
}

// STUB: LEGOBATMAN 0x00424630
static void FUN_00424630(i32 *out, i32 a, i32 b, i32 c, char *obj, i32 d,
                         i32 *out2) {
  if (a == 0 && b == 0 && c == 0 && d == 0)
    return;
  *out2 = 0xc;
  *out = 0xc;
  i32 v;
  if (a != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    out[1] = 0x5a;
    v = 0x5b;
  } else if (b != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    out[1] = 0x5c;
    v = 0x5d;
  } else if (c != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    out[1] = 0x5e;
    v = 0x5f;
  } else {
    if (d == 0 || *(u8 *)(obj + 0x257) != 0)
      return;
    out[1] = 0x60;
    v = 0x61;
  }
  out[2] = v;
  if (*(u32 *)(obj + 0x130c) & 0x200000)
    out[3] = v;
}

struct AnimModelView {
  char pad0[0xc];
  void **anims;
};
struct AnimObjView {
  char pad0[0x50];
  AnimModelView *model;
};
extern "C" f32 *AnimPlaying(void *packet, i32 animation, i32 target,
                            i32 source);
extern "C" f32 AnimListFrame(AnimModelView *model, i32 animation, i32 frame);
extern "C" float NuAnimEndFrame(void *animation_data);

struct Unk424a20Mtx {
  f32 m[16];
};
struct Unk424a20Ch {
  char pad0[0x213];
  signed char f213;
  char pad214[0x227 - 0x214];
  u8 f227;
};
struct Unk424a20Pl {
  char pad0[0x24];
  Unk424a20Ch *f24;
};
struct Unk424a20Obj {
  char pad0[0x50];
  char *f50;
  Unk424a20Pl *f54;
  char pad58[0x80 - 0x58];
  nuvec_s f80;
  char pad8c[0xbc8 - 0x8c];
  Unk424a20Mtx fbc8[1];
  char pad_after[0x11cc - 0xbc8 - sizeof(Unk424a20Mtx)];
  f32 f11cc;
  f32 f11d0;
  char pad11d4[0x1321 - 0x11d4];
  u8 f1321;
  char pad1322[0x1548 - 0x1322];
  f32 f1548;
  char pad154c[0x15c3 - 0x154c];
  u8 f15c3;
};
struct Unk424a20Pw {
  char pad0[0xd0];
  f32 fd0;
};
struct Unk424a20World {
  char pad0[0x12c];
  Unk424a20Pw *f12c;
};
extern u32 PickupFlickerFrame;
void NuMtxSetScale(Unk424a20Mtx *m, nuvec_s *s);
void NuMtxTranslate(Unk424a20Mtx *m, nuvec_s *v);
i32 Draw3DObjectMtx(void *world, i32 object_index, Unk424a20Mtx *mtx);
i32 MatrixReflection(Unk424a20Mtx *matrix, i32 axis, f32 plane,
                     f32 override_plane, Unk424a20Mtx *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

// STUB: LEGOBATMAN 0x00424a20
static void FUN_00424a20(Unk424a20Obj *obj, i32 reflect) {
  Unk424a20Ch *ch = obj->f54->f24;
  i32 idx = ch->f213;
  nuvec_s s;
  if (obj->f1321 == 0 && ch->f227 > 0 && obj->f11d0 > 0.0f) {
    if ((PickupFlickerFrame & 3) >= 2)
      return;
    s.x = 1.0f;
  } else if (0.0f < obj->f11cc) {
    s.x = obj->f11cc;
  } else {
    return;
  }
  Unk424a20Mtx m;
  s.y = s.z = s.x;
  NuMtxSetScale(&m, &s);
  if (idx != -1 && *(i32 *)(obj->f50 + idx * 4 + 0x14) != 0)
    NuMtxTranslate(&m, (nuvec_s *)&obj->fbc8[idx]);
  else
    NuMtxTranslate(&m, &obj->f80);
  Draw3DObjectMtx(0, obj->f11d0 > 0.0f ? 0x65 : 0x64, &m);
  if (reflect != 0) {
    Unk424a20Mtx r;
    if (MatrixReflection(&m, obj->f15c3, obj->f1548,
                         ((Unk424a20World *)WORLD)->f12c->fd0, &r) != 0) {
      NuRndrStartReflectionRender(0);
      Draw3DObjectMtx(0, obj->f11d0 > 0.0f ? 0x7b : 0x7a, &r);
      NuRndrEndReflectionRender();
    }
  }
}

// STUB: LEGOBATMAN 0x00425af0
static i32 AnimFrameFraction_00425af0(AnimObjView *obj, i32 anim, f32 *out) {
  f32 *cur = AnimPlaying((char *)obj + 8, anim, 1, 1);
  if (cur != 0) {
    f32 end = NuAnimEndFrame(obj->model->anims[anim]);
    f32 start = AnimListFrame(obj->model, anim, 0);
    if (!(1.0f > start)) {
      f32 last = AnimListFrame(obj->model, anim, 1);
      if (last == 1.0f) {
        return 0;
      }
      if (end > start) {
        end = start;
      }
      if (last < end) {
        last = end;
      }
      if (*cur > last) {
        *out = 1.0f;
        return 1;
      }
      if (*cur != last) {
        *out = (*cur - last) / (end - last) - 1.0f;
        return 1;
      }
      *out = 0.0f;
      return 1;
    }
  }
  return 0;
}
