// batman/unk_0041d1c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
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

void FUN_006921e0(NUMTX *m, i32 *a);

// FUNCTION: LEGOBATMAN 0x0041d2c0
static __declspec(noinline) void MtxSetRotationXY_0041d2c0(NUMTX *m, i32 x,
                                                           i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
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

template <class T> static inline T &At(void *base, int off) {
  return *(T *)((char *)base + off);
}

typedef struct CHARACTER_SHADOW_PACKET CHARACTER_SHADOW_PACKET;
struct Unk0062bf20;
void Player_ResetContexts(GameObject_s *object);
void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet);
void Unk0062bf20_Init(Unk0062bf20 *p);
i32 qrand(void);
extern nuvec_s g_unk0095fd20;

// Batman's version of saga legoapi/characters/core/creature.cpp
// ResetPlayerPacket (the original's character argument is unused).
// STUB: LEGOBATMAN 0x0041db30
// bytes identical except the 0x1128 store of the g_unk0095fd20 copy, which cl
// sinks two fst slots below the original's position.
void FUN_0041db30(GameObject_s *obj) {
  i32 i;
  obj->b9ed_lo = 0;
  obj->f11c0 = 0.0f;
  At<f32>(obj, 0x11e4) = 0.0f;
  At<i16>(obj, 0x1304) = 0;
  At<i16>(obj, 0x132e) = 0;
  At<i16>(obj, 0x1306) = 0;
  At<i16>(obj, 0x1308) = 0;
  Player_ResetContexts(obj);
  void *pad = obj->p112c;
  At<u32>(obj->p112c, 4) = 0;
  At<u32>(obj->p112c, 8) = 0;
  At<u32>(obj->p112c, 0xc) = 0;
  At<u32>(obj->p112c, 0x10) = 0;
  At<u32>(obj->p112c, 0x14) = 0;
  At<u32>(obj->p112c, 0x18) = 0;
  At<u32>(obj->p112c, 0x1c) = 0;
  At<u32>(obj->p112c, 0x20) = 0;
  At<f32>(obj->p112c, 0x40) = 0.0f;
  At<f32>(obj->p112c, 0x44) = 0.0f;
  At<f32>(obj->p112c, 0x48) = 0.0f;
  At<f32>(obj->p112c, 0x4c) = 0.0f;
  obj->p112c->flags5a &= (u16)~2;
  obj->p112c->flags5a &= (u16)~4;
  obj->p112c->flags5a &= (u16)~0x10;
  obj->flags130c &= ~0x400u;
  At<u32>(obj, 0x11bc) = 0;
  obj->p112c->operator_data = NULL;
  At<f32>(obj, 0x1280) = 0.0f;
  CharShadows_Reset((CHARACTER_SHADOW_PACKET *)((char *)obj + 0x8c8));
  for (i = 0; i < 4; ++i) {
    At<u32>(obj, 0x117c + i * 8) = 0;
    At<u32>(obj, 0x1180 + i * 8) = 0;
    At<i8>(obj, 0x1334 + i) = -1;
  }
  obj->terrain_origin_floor_offset = 0.0f;
  obj->fall_recovery_timer = 0.0f;
  Unk0062bf20_Init((Unk0062bf20 *)((char *)obj + 0xb58));
  At<f32>(obj, 0x1230) = 2000000.0f;
  obj->flags130c &= ~1u;
  At<f32>(obj, 0x1284) = 0.0f;
  At<i16>(obj, 0xb80) = -1;
  At<f32>(obj, 0x1240) = 0.0f;
  At<i16>(obj, 0x12fc) = -1;
  At<i16>(obj, 0x12fe) = qrand() < 0x8000 ? 0x26 : 0x4f;
  At<f32>(obj, 0x1258) = 0.0f;
  for (i = 0; i < 4; ++i) {
    At<u8>(obj, 0x1314 + i) = (u8)(qrand() >> 8);
  }
  obj->flags1310 &= 0xffff9ffbu;
  At<f32>(obj, 0x125c) = 0.0f;
  At<u32>(obj, 0x1150) = 0;
  At<f32>(obj, 0x1260) = 0.0f;
  At<f32>(obj, 0x1268) = 0.0f;
  At<nuvec_s>(obj, 0x1120) = g_unk0095fd20;
  At<f32>(obj, 0x11f4) = 0.0f;
  At<f32>(obj, 0x11f8) = 0.0f;
  At<f32>(obj, 0x11fc) = 0.0f;
  At<f32>(obj, 0x1200) = 0.0f;
  At<u32>(obj, 0x1310) &= 0xfe3fffffu;
  At<f32>(obj, 0x11e8) = 0.0f;
  At<i16>(obj, 0x130a) = -1;
  At<f32>(obj, 0x1338) = 0.0f;
  At<u32>(obj, 0x1344) = 0;
  At<f32>(obj, 0x127c) = 0.0f;
  At<u32>(obj, 0x1348) = 0;
  At<u32>(obj, 0x1350) = 0;
  for (i = 0; i < 2; ++i) {
    if (obj->lights[i].light != NULL) {
      NuDynamicLight::destroy(obj->lights[i].light);
      obj->lights[i].light = NULL;
    }
  }
}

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
  obj->s3b6 = -1;
  obj->s3b8 = -1;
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
void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void FUN_004c52d0(GameObject_s *obj);

// Batman's version of saga legoapi/characters/core/players.cpp
// DeactivateGameObject (called with 0x41e050 below).
// FUNCTION: LEGOBATMAN 0x0041df70
void FUN_0041df70(GameObject_s *obj) {
  if (obj == NULL)
    return;
  if (obj->p1158 != NULL) {
    if ((obj->flags1f8 & 0x4000) != 0) {
      ReleaseTakeOver(obj, 1);
    } else {
      KillGameObject(obj->p1158, 4, 0);
    }
  }
  FUN_004c52d0(obj);
  obj->flags1fc &= ~0x1000u;
  if (obj->b3c8 != 0xff &&
      AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)obj->process290,
                                       "InActive") != 0) {
    obj->b3ce = 0;
    *(u8 *)(*(char **)((char *)g_unk00960894->aiSys2bf8 + 0x224) +
            obj->b3c8 * 0xa8 + 0x87) = 2;
  } else {
    obj->b3ce = 4;
  }
}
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

// The original calls this out of line from InitCreature (other file of the
// same unit); the register convention needs a same-TU caller.
// FUNCTION: LEGOBATMAN 0x0041e110
static __declspec(noinline) void InitCreatureModelFlags(GameObject_s *obj) {
  if ((obj->p54->p24->flags13c & 0x8000) != 0) {
    obj->flags1f8 |= 0x20000;
  } else {
    obj->flags1f8 &= ~0x20000u;
  }
}

struct Unk0041e150Rec {
  u32 a;
  u16 b;
  u8 c, d, e, f, g;
  u8 pad;
  f32 h;
  u32 i;
};
// GLOBAL: LEGOBATMAN 0x009c5974
extern i32 g_unk009c5974;
// GLOBAL: LEGOBATMAN 0x009ca018
extern u8 g_unk009ca018[];
// GLOBAL: LEGOBATMAN 0x00ab3658
extern Unk0041e150Rec g_unk00ab3658[8];
// GLOBAL: LEGOBATMAN 0x00ab3960
extern char *g_unk00ab3960[8];
// GLOBAL: LEGOBATMAN 0x00ab36f8
extern u16 g_unk00ab36f8[8];
// GLOBAL: LEGOBATMAN 0x009c5880
extern u32 g_unk009c5880[8];
// GLOBAL: LEGOBATMAN 0x009cdd08
extern u8 g_unk009cdd08[8];

// FUNCTION: LEGOBATMAN 0x0041e150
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
    if (p[0x9db] != 6 && p[0x131d] != 2 &&
        ((*(u32 *)(p + 0x130c) & 0x80000) != 0 || p[0x131d] != 0)) {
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

i32 qrand(void);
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
  i32 i;
  if (out == 0) {
    return;
  }
  if (count == 0) {
    return;
  }
  *count = 0;
  for (i = 0; i < 0x1a3; i++) {
    u32 fl;
    if (set->present[i] == 0) {
      continue;
    }
    fl = set->items[i]->flags;
    if ((fl & 0x10) == 0) {
      continue;
    }
    if (a == b) {
      if ((fl & 0x200000) == 0) {
        continue;
      }
    } else if ((fl & 0x200000) != 0) {
      continue;
    }
    out[(*count)++] = i;
  }
}

// STUB: LEGOBATMAN 0x0041e790
static __declspec(noinline) void FUN_0041e790(char *obj, i32 arg) {
  i32 candidates[0x1a3];
  i32 count;
  i32 repetitions;
  i32 minimum;
  i32 maximum;
  Set41e6f0 *model = *(Set41e6f0 **)(obj + 0x50);
  u8 *info;
  i32 pick;
  FUN_0041e6f0(candidates, &count, arg, 0x19, model);
  if (count > 0) {
    do {
      pick = count > 1 ? qrand() / (0xffff / count + 1) : 0;
      *(i16 *)(obj + 0x28c) = (i16)candidates[pick];
    } while (count > 1 && (i16)candidates[pick] == *(i16 *)(obj + 0x28e));
    info = (*(AnimTabs **)(obj + 0x50))->a[*(i16 *)(obj + 0x28c)];
    minimum = info[0xc];
    repetitions = 1;
    if (minimum > 0) {
      maximum = info[0xd];
      repetitions = minimum;
      if (maximum > 0 && maximum > minimum) {
        repetitions += qrand() / (0xffff / (maximum - minimum) + 1);
      }
    }
    *(i16 *)(obj + 0x28e) = *(i16 *)(obj + 0x28c);
    if (repetitions > 1 &&
        (*(u32 *)((*(AnimTabs **)(obj + 0x50))->a[*(i16 *)(obj + 0x28c)] + 4) &
         2) == 0) {
      repetitions = 1;
    }
    *(f32 *)(obj + 0x284) = 0.0f;
    *(f32 *)(obj + 0x288) =
        _AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x28c), 0.0f, 0.0f,
                      0) *
            repetitions -
        g_unk02a14db0;
  } else {
    FUN_0041e5a0(obj, 0, arg);
  }
}

struct CharAnimEnt41e930 {
  i32 f0;
  u32 flags;
};
// GLOBAL: LEGOBATMAN 0x00942cb0
extern CharAnimEnt41e930 *g_unk00942cb0;

// STUB: LEGOBATMAN 0x0041e930
// UpdateCharacterIdle; LB1 has no weapon-idle special case, 0x162c holds the
// forced default idle (-1 when none).
void FUN_0041e930(char *obj) {
  i32 alternate = 0x19;
  i32 default_idle;
  i16 requested;
  if (*(i32 *)(obj + 0x50) == 0) {
    return;
  }
  requested = *(i16 *)(obj + 0x42);
  if ((u16)requested != 1 && requested != alternate) {
    default_idle = *(i16 *)(obj + 0x162c);
  } else if ((u16)requested == 1 && *(i16 *)(obj + 0x40) == alternate) {
    default_idle = 1;
  } else if (requested == alternate && *(i16 *)(obj + 0x40) == 1) {
    default_idle = alternate;
  } else {
    default_idle = -1;
  }
  if (default_idle != -1) {
    FUN_0041e5a0(obj, 1, default_idle);
    return;
  }
  if ((u16)requested == 1) {
    *(f32 *)(obj + 0x280) = *(f32 *)(obj + 0x280) + FRAMETIME;
    *(f32 *)(obj + 0x284) = *(f32 *)(obj + 0x284) + FRAMETIME;
    if (*(f32 *)(obj + 0x284) >= *(f32 *)(obj + 0x288) ||
        ((g_unk00942cb0[*(i16 *)(obj + 0x28c)].flags & 0x20000) != 0 &&
         *(i16 *)(obj + 0x162c) != *(i16 *)(obj + 0x28c))) {
      if (*(i16 *)(obj + 0x28c) == requested) {
        FUN_0041e790(obj, 1);
      } else {
        FUN_0041e5a0(obj, 1, 1);
      }
    }
    *(i16 *)(obj + 0x42) = *(i16 *)(obj + 0x28c);
    return;
  }
  if (requested == alternate) {
    *(f32 *)(obj + 0x280) = *(f32 *)(obj + 0x280) + FRAMETIME;
    *(f32 *)(obj + 0x284) = *(f32 *)(obj + 0x284) + FRAMETIME;
    if (*(f32 *)(obj + 0x284) >= *(f32 *)(obj + 0x288)) {
      if (*(i16 *)(obj + 0x28c) == alternate) {
        FUN_0041e790(obj, alternate);
      } else {
        FUN_0041e5a0(obj, 1, alternate);
      }
    }
    *(i16 *)(obj + 0x42) = *(i16 *)(obj + 0x28c);
    return;
  }
  FUN_0041e5a0(obj, 1, *(i16 *)(obj + 0x162c));
}

struct Unk41eb50Plane {
  nuvec_s point;
  nuvec_s normal;
};
// GLOBAL: LEGOBATMAN 0x00a96098
extern Unk41eb50Plane PlayPlane[6];
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x009cae58
extern i32 g_unk009cae58;
// GLOBAL: LEGOBATMAN 0x009c582c
extern i32 g_unk009c582c;
i32 GetMenuID();
i32 RotDiff(u16 current, u16 target);
i32 OnOrInsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *plane_normal,
                    nuvec_s *corrected_point, float normal_offset,
                    float *distance_out);
void FUN_005f9110(nuvec_s *a, nuvec_s *b, nuvec_s *out, i32 mode);
void FUN_0062fce0(char *obj);

// KeepOnScreen
// FUNCTION: LEGOBATMAN 0x0041eb50
void FUN_0041eb50(GameObject_s *obj) {
  f32 previous_keep_time = At<f32>(obj, 0x1238);
  i32 controlled = 0;
  i32 index;
  i32 two_players;
  i32 constrained;
  f32 push_distance;
  nuvec_s movement;
  At<f32>(obj, 0x1238) = 0.0f;
  if (g_unk009cae58 != 0 || (At<u32>(obj, 0x1414) & 0x40000000) != 0) {
    return;
  }
  for (index = 0; index < 8; ++index) {
    char *controller = g_unk00ab3960[index];
    if (controller != 0 && At<u8>(controller, 0x9db) == 0x51 &&
        At<char *>(controller, 0x9bc) != 0 &&
        At<void *>(At<char *>(controller, 0x9bc), 0xb8) == obj) {
      controlled = 1;
    }
  }
  if (!(At<u8>(obj, 0x1fc) & 0x80) && !controlled) {
    return;
  }
  if (At<u8>(obj, 0x257) != 0 || At<u8>(obj, 0x9db) == 0x2b) {
    return;
  }
  if (!(At<u32>(obj, 0x1410) & 0x400000)) {
    return;
  }
  if (At<u8>(obj, 0x9db) == 0xf || At<u8>(obj, 0x9db) == 0x68 ||
      At<u8>(obj, 0x9db) == 0x47 || At<u8>(obj, 0x9db) == 0x1f ||
      At<u8>(obj, 0x9db) == 0x46 || At<u8>(obj, 0x9db) == 0x6b ||
      At<u8>(obj, 0x9db) == 0x6c || At<u8>(obj, 0x9db) == 0x51) {
    return;
  }
  if (MiniCutCam != 0 || GetMenuID() != -1) {
    return;
  }
  if (VehicleArea == 0) {
    if (obj == (GameObject_s *)g_unk00ab3960[0] && g_unk00ab3960[1] != 0 &&
        (!(At<u8>(g_unk00ab3960[1], 0x1fc) & 0x80) ||
         At<u8>(g_unk00ab3960[1], 0x9db) == 0x2b)) {
      return;
    }
    if (obj == (GameObject_s *)g_unk00ab3960[1] && g_unk00ab3960[0] != 0 &&
        (!(At<u8>(g_unk00ab3960[0], 0x1fc) & 0x80) ||
         At<u8>(g_unk00ab3960[0], 0x9db) == 0x2b)) {
      return;
    }
  }
  two_players =
      g_unk00ab3960[0] != 0 && (At<u8>(g_unk00ab3960[0], 0x1fc) & 0x80) &&
      g_unk00ab3960[1] != 0 && (At<u8>(g_unk00ab3960[1], 0x1fc) & 0x80);
  push_distance = VehicleArea != 0 ? At<f32>(obj->p54->p24, 0xac)
                                   : At<f32>(obj->p54->p24, 0xb0);
  movement = At<nuvec_s>(obj, 0x68);
  constrained = 0;
  if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[0].point,
                      &PlayPlane[0].normal, 0, 0.0f, 0)) {
    FUN_005f9110(&PlayPlane[0].normal, &movement, &movement, 0);
    movement.x += PlayPlane[0].normal.x * push_distance;
    movement.z += PlayPlane[0].normal.z * push_distance;
    constrained = 1;
  }
  if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[2].point,
                      &PlayPlane[2].normal, 0, -At<f32>(obj, 0x1dc), 0)) {
    FUN_005f9110(&PlayPlane[2].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
    movement.x += PlayPlane[2].normal.x * push_distance;
    movement.z += PlayPlane[2].normal.z * push_distance;
    constrained = 1;
  } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[1].point,
                             &PlayPlane[1].normal, 0, -At<f32>(obj, 0x1dc),
                             0)) {
    FUN_005f9110(&PlayPlane[1].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
    movement.x += PlayPlane[1].normal.x * push_distance;
    movement.z += PlayPlane[1].normal.z * push_distance;
    constrained = 1;
  }
  if (VehicleArea != 0 || g_unk009c582c == 0 ||
      (two_players && abs(RotDiff(0, At<u16>(GameCam, 0x1f8))) > 0x2000)) {
    if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[4].point,
                        &PlayPlane[4].normal, 0, -At<f32>(obj, 0x1e0), 0)) {
      index = At<f32>(GameCam, 0x114) <= 0.0f ? 0 : 5;
    } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[3].point,
                               &PlayPlane[3].normal, 0, -At<f32>(obj, 0x1e0),
                               0)) {
      index = At<f32>(GameCam, 0x114) <= 0.0f ? 5 : 0;
    } else {
      index = -1;
    }
    if (index != -1) {
      FUN_005f9110(&PlayPlane[index].normal, &At<nuvec_s>(obj, 0x68), &movement,
                   0);
      movement.x += PlayPlane[index].normal.x * push_distance;
      movement.z += PlayPlane[index].normal.z * push_distance;
      constrained = 1;
    }
  }
  if (constrained) {
    At<f32>(obj, 0x200) = movement.x;
    At<f32>(obj, 0x208) = movement.z;
    At<f32>(obj, 0x1238) = previous_keep_time + FRAMETIME;
    FUN_0062fce0((char *)obj);
  } else {
    At<f32>(obj, 0x1238) = 0.0f;
  }
}

// GLOBAL: LEGOBATMAN 0x00936908
extern f32 g_unk00936908; // spline_seek_pos
// GLOBAL: LEGOBATMAN 0x0093690c
extern f32 g_unk0093690c; // spline_seek_ang
// GLOBAL: LEGOBATMAN 0x00936910
extern f32 g_unk00936910; // spline_xoffset_speed_seek
// GLOBAL: LEGOBATMAN 0x00936914
extern f32 g_unk00936914; // spline_xoffset_speed_roll
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
void MoveSplinePosition(void *position, f32 distance);
void PointAlongSpline(void *spline, f32 along, nuvec_s *position, u16 *angle,
                      u16 *pitch, i32 looping);
f32 FUN_004b8940(GameObject_s *obj, void *a);
f32 GameShadow(void *object, nuvec_s *position, f32 probe_height, i32 mask);
void APIObjectVelocities(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// MovePlayerSpline
// STUB: LEGOBATMAN 0x0041f150
void FUN_0041f150(GameObject_s *obj) {
  char *pad = At<char *>(obj, 0x112c);
  f32 speed;
  f32 distance;
  f32 hover;
  nuvec_s position;
  nuvec_s offset;
  u32 pitch;
  u32 angle;
  i32 diff;
  i32 roll;
  f32 lateral;
  f32 offx;
  f32 fd;
  f32 *pbank;

  At<f32>(obj, 0x218) = At<f32>(obj, 0x21c);
  At<nuvec_s>(obj, 0x8c) = At<nuvec_s>(obj, 0x5c);
  At<nuvec_s>(obj, 0x98) = At<nuvec_s>(obj, 0x80);
  At<u8>(obj, 0x24e) = At<u8>(obj, 0x24d);
  At<u16>(pad, 0x58) = At<u16>(pad, 0x26);
  At<f32>(pad, 0x38) = At<f32>(pad, 0x28);
  At<u16>(obj, 0x15aa) = At<u16>(obj, 0x246);
  At<u32>(obj, 0x1410) &= ~0x40000;
  if (At<u8>(obj, 0x254) != 0) {
    At<f32>(obj, 0x1438) = 0.0f;
  } else {
    At<f32>(obj, 0x1438) += FRAMETIME;
  }
  if (At<u8>(obj, 0x9db) == 0x2b) {
    At<f32>(obj, 0x98c) += FRAMETIME;
  }
  if ((f64)At<f32>(obj, 0x13ec) != 1000000000.0) {
    speed = At<f32>(obj, 0x13ec);
  } else {
    speed = At<f32>(obj->p54->p24, 0xb0);
  }
  distance = FRAMETIME * speed;
  MoveSplinePosition((char *)obj + 0x137c, distance);
  PointAlongSpline(At<void *>(obj, 0x137c), At<f32>(obj, 0x1398), &position,
                   (u16 *)&angle, (u16 *)&pitch, At<i8>(obj, 0x1382));
  if (distance < 0.0f) {
    angle += 0x8000;
    pitch = (u16) - (i32)pitch;
  }
  At<u16>(obj, 0x5a) = angle;
  At<u16>(obj, 0x246) = At<u16>(obj, 0x58) =
      SeekRot(At<u16>(obj, 0x58), angle, g_unk0093690c);
  At<u16>(obj, 0x244) =
      SeekRot(At<u16>(obj, 0x244), -(i32)pitch, g_unk0093690c);
  lateral =
      SeekValF(At<f32>(obj, 0x13a8), -At<f32>(obj, 0x139c), g_unk00936910);
  At<f32>(obj, 0x13a8) = lateral;
  offx = lateral * FRAMETIME + At<f32>(obj, 0x139c);
  At<f32>(obj, 0x139c) = offx;
  if (offx != 0.0f || At<f32>(obj, 0x13a0) != 0.0f ||
      At<f32>(obj, 0x13a4) != 0.0f) {
    NuVecRotateX(&offset, &At<nuvec_s>(obj, 0x139c), At<u16>(obj, 0x244));
    NuVecRotateY(&offset, &offset, At<u16>(obj, 0x246));
    NuVecAdd(&position, &position, &offset);
  }
  if ((At<u32>(obj, 0x1414) & 0x8000) != 0) {
    hover = FUN_004b8940(obj, 0);
    hover += At<f32>(obj, 0x84) - At<f32>(obj, 0x1a0);
    At<f32>(obj, 0x21c) = GameShadow(obj, &position, g_unk009ca98c, 0x1f);
    if (At<f32>(obj, 0x21c) == 2000000.0) {
      position.y = SeekValF(At<f32>(obj, 0x60), hover, 5.0f);
    } else {
      hover += At<f32>(obj, 0x21c);
      position.y = SeekValF(At<f32>(obj, 0x60), hover, 5.0f);
      if (position.y < At<f32>(obj, 0x21c)) {
        position.y = At<f32>(obj, 0x21c);
      }
    }
  }
  if (At<f32>(obj, 0x11e4) > 0.0f && FUN_00631c30((Unk631c30Obj *)obj) == 0 &&
      At<u8>(obj, 0x9db) != 0x36 && At<u8>(obj, 0x9db) != 0x3a) {
    At<f32>(obj, 0x11e4) -= FRAMETIME;
  }
  SeekVec(&At<nuvec_s>(obj, 0x5c), &At<nuvec_s>(obj, 0x5c), &position,
          g_unk00936908);
  NuVecSub(&At<nuvec_s>(obj, 0x68), &At<nuvec_s>(obj, 0x5c),
           &At<nuvec_s>(obj, 0x8c));
  NuVecScale(&At<nuvec_s>(obj, 0x68), &At<nuvec_s>(obj, 0x68),
             1.0f / FRAMETIME);
  At<u8>(obj, 0x15c2) = 0;
  if (At<f32>(obj->p54->p24, 0x130) > 0.0f) {
    if (At<u8>(obj, 0x9db) != 0x2a && At<u8>(obj, 0x9db) != 0x36 &&
        At<u8>(obj, 0x9db) != 0x3a) {
      diff = RotDiff(At<u16>(obj, 0x15aa), At<u16>(obj, 0x246));
      pbank = &At<f32>(obj->p54->p24, 0x130);
      fd = diff * *pbank;
      roll = (i32)(fd / FRAMETIME);
      roll += (i32)(At<f32>(obj, 0x13a8) * g_unk00936914);
    } else {
      roll = 0;
    }
    At<u16>(obj, 0x1304) = SeekRot(At<u16>(obj, 0x1304), roll, 5.0f);
  }
  APIObjectVelocities(obj);
  GameObjectOrigin(obj);
}

// FUNCTION: LEGOBATMAN 0x00420680
static __declspec(noinline) void FUN_00420680(char *obj) {
  obj[0x251] = 0;
  obj[0x132c] = 0;
  *(nuvec_s *)(obj + 0x144c) = g_unk0095fd20;
  *(f32 *)(obj + 0x220) = 2000000.0f;
  *(f32 *)(obj + 0x224) = 2000000.0f;
  obj[0x24f] = -1;
  obj[0x250] = -1;
  *(i16 *)(obj + 0x15b8) = -1;
}

// FUNCTION: LEGOBATMAN 0x00420700
static __declspec(noinline) void FUN_00420700(char *obj) {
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
static __declspec(noinline) i32 FUN_00420770(i32 idx, char *obj, f32 *p) {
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
    if (*(u8 *)(obj + 0x24c) != 0xff && !(0.0f < p[1]))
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
static __declspec(noinline) void FUN_00424630(i32 *out, i32 a, i32 b, i32 c,
                                              char *obj, i32 d, i32 *out2) {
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
struct Unk424bf0LevelObj {
  char pad0[0xe];
  u8 active;
  char padf;
};
struct Unk424a20World {
  char pad0[0x12c];
  Unk424a20Pw *f12c;
  char pad130[0x2b04 - 0x130];
  Unk424bf0LevelObj *f2b04;
};
extern u32 PickupFlickerFrame;
void NuMtxSetScale(Unk424a20Mtx *m, nuvec_s *s);
void NuMtxTranslate(Unk424a20Mtx *m, nuvec_s *v);
i32 Draw3DObjectMtx(void *world, i32 object_index, Unk424a20Mtx *mtx);
i32 MatrixReflection(Unk424a20Mtx *matrix, i32 axis, f32 plane,
                     f32 override_plane, Unk424a20Mtx *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

// FUNCTION: LEGOBATMAN 0x00424a20
static __declspec(noinline) void FUN_00424a20(Unk424a20Obj *obj, i32 reflect) {
  Unk424a20Ch *ch = obj->f54->f24;
  i32 idx = ch->f213;
  nuvec_s s;
  if (obj->f1321 == 0 && ch->f227 > 0 && obj->f11d0 > 0.0f) {
    if ((PickupFlickerFrame & 3) >= 2)
      return;
    s.x = 1.0f;
  } else {
    if (obj->f11cc <= 0.0f)
      return;
    s.x = obj->f11cc;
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

struct Unk424bf0Noise {
  char pad0[0x1314];
  u8 noise[4];
};
void NuMtxPreScale(void *m, nuvec_s *s);
i32 LevelObject_GetReflection(i32 index);

// ParaphernaliaThrust
// FUNCTION: LEGOBATMAN 0x00424bf0
void FUN_00424bf0(GameObject_s *obj, i32 reflect) {
  f32 *noise_scale = &At<f32>(obj, 0x1258);
  i32 locator;
  i32 effect_index;
  if (((Unk424a20World *)WORLD)->f2b04[0x66].active != 0 &&
      ((Unk424a20World *)WORLD)->f2b04[0x67].active != 0) {
    effect_index = 0;
    for (locator = 0; locator < 20; ++locator) {
      f32 ratio;
      nuvec_s scaling;
      Unk424a20Mtx matrix;
      Unk424a20Mtx reflected;
      i32 first;
      i32 second;
      if ((At<u32>(obj->p54->p24, 0x178) & (1u << locator)) == 0 ||
          *(i32 *)(At<char *>(obj, 0x50) + 0x14 + locator * 4) == 0) {
        continue;
      }
      ratio =
          (f32)((f64)((Unk424bf0Noise *)obj)->noise[effect_index++] / 255.0);
      scaling.x = (f32)(((f64)ratio - 0.5) * 0.5 * *noise_scale + *noise_scale);
      if (scaling.x <= 0.0f) {
        continue;
      }
      scaling.x *= At<f32>(obj->p54->p24, 0x138);
      scaling.y = scaling.z = scaling.x;
      matrix = At<Unk424a20Mtx>(obj, 0xb98 + locator * 0x40);
      NuMtxPreScale(&matrix, &scaling);
      Draw3DObjectMtx(0, 0x66, &matrix);
      Draw3DObjectMtx(0, 0x67, &matrix);
      if (reflect != 0 &&
          MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                           ((Unk424a20World *)WORLD)->f12c->fd0,
                           &reflected) != 0) {
        first = LevelObject_GetReflection(0x66);
        if (((Unk424a20World *)WORLD)->f2b04[first].active == 0) {
          first = 0x66;
        }
        second = LevelObject_GetReflection(0x67);
        if (((Unk424a20World *)WORLD)->f2b04[second].active == 0) {
          second = 0x66;
        }
        NuRndrStartReflectionRender(0);
        Draw3DObjectMtx(0, first, &matrix);
        Draw3DObjectMtx(0, second, &matrix);
        NuRndrEndReflectionRender();
      }
    }
  }
}

i32 NuSpecialDrawAt(void *sp, Unk424a20Mtx *mtx);
void NuMtxPreRotateY(void *m, i32 a);

nuvec_s NuMtxGetScale(Unk424a20Mtx *m);
// GLOBAL: LEGOBATMAN 0x009363f8
extern u16 g_unk009363f8;
// GLOBAL: LEGOBATMAN 0x009364e4
extern u16 g_unk009364e4;

// ParaphernaliaCommunicate
// FUNCTION: LEGOBATMAN 0x00424e90
void FUN_00424e90(GameObject_s *obj, i32 reflect) {
  char *ch = At<char *>(At<char *>(obj, 0x54), 0x24);
  i32 locator = At<i8>(ch, 0x216);
  i32 model;
  i32 reflection_model;
  Unk424a20Mtx matrix;
  Unk424a20Mtx reflected;
  nuvec_s scaling;
  nuvec_s blend_scaling;
  u16 angle;
  char *other;

  if (locator == -1) {
    if (At<i32>(obj, 0x1144) == 0 || At<u8>(ch, 0x208) == 0xff) {
      return;
    }
    locator = At<i8>(ch, 0x208);
    if (locator == -1) {
      return;
    }
  }
  if (At<i32>(At<char *>(obj, 0x50), 0x14 + locator * 4) == 0) {
    return;
  }
  model = -1;
  if ((At<u32>(ch, 0x144) & 0x80000) != 0) {
    model = 0xb;
  } else {
    angle = At<u16>(obj, 0x15b0);
    if (angle == g_unk009363f8) {
      model = 0x4c;
    } else {
      other = At<char *>(obj, 0x1144);
      if (other != 0) {
        if (At<u8>(other, 0x4c) == 3) {
          model = 0x48;
        } else if (At<u8>(other, 0x4c) == 4) {
          model = 0x49;
        } else if (At<u8>(other, 0x4c) == 9) {
          model = (angle == g_unk009364e4) + 0x4a;
        }
      }
    }
  }
  matrix = At<Unk424a20Mtx>(obj, 0xb98 + locator * 0x40);
  if (At<f32>(obj, 0x11d4) != 1.0f) {
    blend_scaling.z = At<f32>(obj, 0x11d4);
    blend_scaling.x = blend_scaling.y = blend_scaling.z;
    NuMtxPreScale(&matrix, &blend_scaling);
  } else {
    scaling = NuMtxGetScale(&matrix);
    if (scaling.x != 1.0f && scaling.y != 1.0f && scaling.z != 1.0f) {
      scaling.x = 1.0f / scaling.x;
      scaling.y = 1.0f / scaling.y;
      scaling.z = 1.0f / scaling.z;
      NuMtxPreScale(&matrix, &scaling);
    }
  }
  if (model == -1) {
    return;
  }
  if (((Unk424a20World *)WORLD)->f2b04[model].active == 0) {
    return;
  }
  angle = At<u16>(obj, 0x1644);
  if (angle != 0) {
    NuMtxPreRotateY(&matrix, angle);
  }
  NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[model], &matrix);
  reflection_model = LevelObject_GetReflection(model);
  if (reflection_model != -1 &&
      ((Unk424a20World *)WORLD)->f2b04[reflection_model].active != 0 &&
      reflect != 0 &&
      MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                       ((Unk424a20World *)WORLD)->f12c->fd0, &reflected) != 0) {
    NuRndrStartReflectionRender(0);
    NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[reflection_model],
                    &reflected);
    NuRndrEndReflectionRender();
  }
}

// ParaphernaliaPlace
// FUNCTION: LEGOBATMAN 0x004251d0
static __declspec(noinline) void FUN_004251d0(i32 locator, GameObject_s *obj,
                                              i32 model, i32 extra_model,
                                              i32 reflect, i32 normalise) {
  nuvec_s scaling;
  Unk424a20Mtx matrix;
  Unk424a20Mtx reflected;
  f32 *frame;
  f32 end;
  f32 start;
  f32 marker;
  if (((Unk424a20World *)WORLD)->f2b04[model].active == 0 || locator == -1 ||
      *(i32 *)(At<char *>(obj, 0x50) + 0x14 + locator * 4) == 0) {
    return;
  }
  frame = AnimPlaying((char *)obj + 8, At<i16>(obj, 0x9d0), 1, 0);
  if (frame == 0) {
    return;
  }
  end = NuAnimEndFrame(
      (*(void ***)(At<char *>(obj, 0x50) + 0xc))[At<i16>(obj, 0x9d0)]);
  start = AnimListFrame(At<AnimModelView *>(obj, 0x50), At<i16>(obj, 0x9d0), 0);
  if (start >= end) {
    return;
  }
  if (start < 1.0f) {
    start = 1.0f;
  }
  if (*frame < start) {
    return;
  }
  marker =
      AnimListFrame(At<AnimModelView *>(obj, 0x50), At<i16>(obj, 0x9d0), 1);
  if (marker <= start) {
    return;
  }
  if (end < marker) {
    marker = end;
  }
  if (*frame < marker) {
    scaling.x = (*frame - start) / (marker - start);
  } else {
    scaling.x = 1.0f;
  }
  scaling.y = scaling.z = scaling.x;
  matrix = At<Unk424a20Mtx>(obj, 0xb98 + locator * 0x40);
  if (normalise != 0) {
    NuVecNorm((nuvec_s *)&matrix.m[0], (nuvec_s *)&matrix.m[0]);
    NuVecNorm((nuvec_s *)&matrix.m[4], (nuvec_s *)&matrix.m[4]);
    NuVecNorm((nuvec_s *)&matrix.m[8], (nuvec_s *)&matrix.m[8]);
  }
  if (model == 0xd3) {
    NuMtxPreRotateY(&matrix, At<u16>(obj, 0x9ca));
  }
  NuMtxPreScale(&matrix, &scaling);
  NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[model], &matrix);
  if (extra_model != -1 &&
      ((Unk424a20World *)WORLD)->f2b04[extra_model].active != 0) {
    NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[extra_model], &matrix);
  }
  if (reflect != 0 &&
      MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                       ((Unk424a20World *)WORLD)->f12c->fd0, &reflected) != 0) {
    NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[model], &reflected);
    if (extra_model != -1 &&
        ((Unk424a20World *)WORLD)->f2b04[extra_model].active != 0) {
      NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[extra_model], &matrix);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00425560
static __declspec(noinline) i32 AnimFrameFraction_00425560(AnimObjView *obj,
                                                           i32 anim, f32 *out) {
  f32 *cur = AnimPlaying((char *)obj + 8, anim, 1, 1);
  f32 end;
  f32 start;
  f32 last;
  if (cur == 0) {
    return 0;
  }
  end = NuAnimEndFrame(obj->model->anims[anim]);
  start = AnimListFrame(obj->model, anim, 0);
  if (start < 1.0f) {
    return 0;
  }
  last = AnimListFrame(obj->model, anim, 1);
  if (last < 1.0f) {
    return 0;
  }
  if (start > end) {
    start = end;
  }
  if (last > end) {
    last = end;
  }
  if (start >= last) {
    return 0;
  }
  if (*cur <= start) {
    *out = 0.0f;
    return 1;
  }
  if (*cur <= last) {
    *out = (*cur - start) / (last - start);
    return 1;
  }
  *out = 1.0f;
  return 1;
}

// ParaphernaliaRemove
// FUNCTION: LEGOBATMAN 0x004256d0
static __declspec(noinline) void FUN_004256d0(i32 locator, GameObject_s *obj,
                                              i32 model, i32 extra_model,
                                              i32 reflect, i32 normalise) {
  nuvec_s scaling;
  Unk424a20Mtx matrix;
  Unk424a20Mtx reflected;
  f32 *frame;
  f32 end;
  f32 start;
  f32 fade_start;
  f32 fade_end;
  if (((Unk424a20World *)WORLD)->f2b04[model].active == 0 || locator == -1 ||
      *(i32 *)(At<char *>(obj, 0x50) + 0x14 + locator * 4) == 0) {
    return;
  }
  frame = AnimPlaying((char *)obj + 8, At<i16>(obj, 0x9d0), 1, 0);
  if (frame == 0) {
    return;
  }
  end = NuAnimEndFrame(
      (*(void ***)(At<char *>(obj, 0x50) + 0xc))[At<i16>(obj, 0x9d0)]);
  start = AnimListFrame(At<AnimModelView *>(obj, 0x50), At<i16>(obj, 0x9d0), 0);
  if (start >= end) {
    return;
  }
  if (start < 1.0f) {
    start = 1.0f;
  }
  if (*frame < start) {
    return;
  }
  fade_start =
      AnimListFrame(At<AnimModelView *>(obj, 0x50), At<i16>(obj, 0x9d0), 1);
  if (fade_start <= start) {
    return;
  }
  fade_end =
      AnimListFrame(At<AnimModelView *>(obj, 0x50), At<i16>(obj, 0x9d0), 2);
  if (fade_end < fade_start) {
    fade_end = fade_start;
  }
  if (end < fade_start) {
    fade_start = end;
  }
  if (end < fade_end) {
    fade_end = end;
  }
  if (*frame <= fade_start) {
    scaling.x = 1.0f;
  } else {
    if (!(*frame < fade_end) || !(fade_start < fade_end)) {
      return;
    }
    scaling.x = 1.0f - (*frame - fade_start) / (fade_end - fade_start);
  }
  scaling.y = scaling.z = scaling.x;
  matrix = At<Unk424a20Mtx>(obj, 0xb98 + locator * 0x40);
  if (normalise != 0) {
    NuVecNorm((nuvec_s *)&matrix.m[0], (nuvec_s *)&matrix.m[0]);
    NuVecNorm((nuvec_s *)&matrix.m[4], (nuvec_s *)&matrix.m[4]);
    NuVecNorm((nuvec_s *)&matrix.m[8], (nuvec_s *)&matrix.m[8]);
  }
  if (model == 0xd3) {
    NuMtxPreRotateY(&matrix, At<u16>(obj, 0x9ca));
  }
  NuMtxPreScale(&matrix, &scaling);
  NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[model], &matrix);
  if (extra_model != -1 &&
      ((Unk424a20World *)WORLD)->f2b04[extra_model].active != 0) {
    NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[extra_model], &matrix);
  }
  if (reflect != 0 &&
      MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                       ((Unk424a20World *)WORLD)->f12c->fd0, &reflected) != 0) {
    NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[model], &reflected);
    if (extra_model != -1 &&
        ((Unk424a20World *)WORLD)->f2b04[extra_model].active != 0) {
      NuSpecialDrawAt(&((Unk424a20World *)WORLD)->f2b04[extra_model], &matrix);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00425af0
static __declspec(noinline) i32 AnimFrameFraction_00425af0(AnimObjView *obj,
                                                           i32 anim, f32 *out) {
  f32 *cur = AnimPlaying((char *)obj + 8, anim, 1, 1);
  f32 end;
  f32 start;
  f32 last;
  if (cur == 0) {
    return 0;
  }
  end = NuAnimEndFrame(obj->model->anims[anim]);
  start = AnimListFrame(obj->model, anim, 0);
  if (start < 1.0f) {
    return 0;
  }
  last = AnimListFrame(obj->model, anim, 1);
  if (last < 1.0f) {
    return 0;
  }
  if (start > end) {
    start = end;
  }
  if (last > end) {
    last = end;
  }
  if (start >= last) {
    return 0;
  }
  if (*cur <= start) {
    *out = 1.0f;
    return 1;
  }
  if (*cur <= last) {
    *out = 1.0f - (*cur - start) / (last - start);
    return 1;
  }
  *out = 0.0f;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
f32 NuFmod(f32 a, f32 b);
void NuMtxSetTranslation(Unk424a20Mtx *m, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x00425c60
static __declspec(noinline) void FUN_00425c60(GameObject_s *obj, i32 reflect) {
  f32 scale;
  nuvec_s scaling;
  Unk424a20Mtx matrix;
  Unk424a20Mtx reflected;
  u16 angle;
  i32 model;
  i32 locator;

  scale = At<f32>(obj, 0x998);
  scaling.x = scaling.y = scaling.z = scale;
  model = At<i16>(obj, 0x9d2);
  angle = 0;
  if (((Unk424a20World *)WORLD)->f2b04[0xd7].active != 0) {
    angle =
        (u16)((f64)NuFmod(g_unk00a96020, 0.4f) / 0.4000000059604645 * 65536.0);
  } else if (((Unk424a20World *)WORLD)->f2b04[0xd8].active == 0 &&
             ((Unk424a20World *)WORLD)->f2b04[0xd9].active != 0) {
    angle = (u16)((f64)NuFmod(g_unk00a96020, 3.0f) / 3.0 * 65536.0);
  }
  locator = At<i8>(At<char *>(At<char *>(obj, 0x54), 0x24), 0x208);
  if (At<u8>(obj, 0x9db) == 0x5d &&
      ((Unk424a20World *)WORLD)->f2b04[model].active != 0 && locator != -1 &&
      At<i32>(At<char *>(obj, 0x50), 0x14 + locator * 4) != 0) {
    NuMtxSetTranslation(&matrix, &At<nuvec_s>(obj, 0xbc8 + locator * 0x40));
    NuMtxPreRotateY(&matrix, angle);
    NuMtxPreScale(&matrix, &scaling);
    Draw3DObjectMtx(0, model, &matrix);
    if (reflect != 0 &&
        MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                         ((Unk424a20World *)WORLD)->f12c->fd0,
                         &reflected) != 0) {
      NuRndrStartReflectionRender(0);
      Draw3DObjectMtx(0, model, &reflected);
      NuRndrEndReflectionRender();
    }
  }
}

// Keeps the register-convention statics above alive until their real callers
// are matched.
void Unk_Caller_0041d2c0(NUMTX *m, i32 x, i32 y) {
  MtxSetRotationXY_0041d2c0(m, x, y);
}
i32 Unk_Caller_00425560(AnimObjView *o, i32 a, f32 *out) {
  return AnimFrameFraction_00425560(o, a, out);
}
i32 Unk_Caller_00425af0(AnimObjView *o, i32 a, f32 *out) {
  return AnimFrameFraction_00425af0(o, a, out);
}
void Unk_Caller_00420700(char *o) { FUN_00420700(o); }
i32 Unk_Caller_00420770(i32 i, char *o, f32 *p) {
  return FUN_00420770(i, o, p);
}
void Unk_Caller_00424630(i32 *out, i32 a, i32 b, i32 c, char *obj, i32 d,
                         i32 *out2) {
  FUN_00424630(out, a, b, c, obj, d, out2);
}
void Unk_Caller_00425c60(GameObject_s *o, i32 r) { FUN_00425c60(o, r); }
void Unk_Caller_00420680(char *obj) { FUN_00420680(obj); }
void Unk_Caller_0041e110(GameObject_s *obj) { InitCreatureModelFlags(obj); }
void Unk_Caller_0041e790(char *obj, i32 arg) { FUN_0041e790(obj, arg); }
void Unk_Caller_00424a20(Unk424a20Obj *obj, i32 reflect) {
  FUN_00424a20(obj, reflect);
}
void Unk_Caller_004251d0(i32 l, GameObject_s *o, i32 m, i32 e, i32 r, i32 n) {
  FUN_004251d0(l, o, m, e, r, n);
}
void Unk_Caller_004256d0(i32 l, GameObject_s *o, i32 m, i32 e, i32 r, i32 n) {
  FUN_004256d0(l, o, m, e, r, n);
}
