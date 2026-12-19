// batman/unk_00427d30.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <string.h>

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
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

i32 qrand(void);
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

// FUNCTION: LEGOBATMAN 0x00426c50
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

// FUNCTION: LEGOBATMAN 0x00426d10
static void FUN_00426d10(char *obj) {
  if ((f64)qrand() * (f64)(1.0f / 65535.0f) < 0.5) {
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

#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x0096069c
extern f32 TOGGLEHOLDTIME;
void FUN_004021bc(char *object, i32 a);
void FUN_0040228e(char *object, void *character_data);
void FUN_004027b1(char *object, i32 a, i32 idle);
void FUN_0040100a(char *object, i32 a);
void ResetAnimPacket(void *packet, i32 anim);
void SetAnimTimeRandom(void *model, void *packet);
void ScaleGameObject(char *object);
void SetFlicker(char *object, f32 duration);
void ResetCoinPacket(void *packet);

// FUNCTION: LEGOBATMAN 0x00426fd0
void ResetPlayerMoves(char *object) {
  char *character_data;
  FUN_004021bc(object, 1);
  FUN_0040228e(object, OF(char *, object, 0x54));
  OF(f32, object, 0x1570) = 0.0f;
  OF(nuvec_s, object, 0x200) = v000;
  OF(f32, object, 0x120c) = 0.0f;
  OF(f32, object, 0x1234) = TOGGLEHOLDTIME;
  OF(u32, object, 0x1410) |= 0x800;
  FUN_004027b1(object, 2, OF(i16, object, 0x162c));
  if (OF(void *, OF(char *, OF(char *, object, 0x50), 0xc),
         OF(i16, object, 0x162c) * 4) != NULL) {
    ResetAnimPacket(object + 8, OF(i16, object, 0x162c));
    SetAnimTimeRandom(OF(void *, object, 0x50), object + 8);
  } else {
    ResetAnimPacket(object + 8, -1);
  }
  character_data = OF(char *, object, 0x54);
  OF(u8, object, 0x24e) = 0;
  OF(u8, object, 0x24d) = 0;
  OF(f32, object, 0xa8) = OF(f32, character_data, 0x3c);
  OF(f32, object, 0x1530) = OF(f32, character_data, 0x30);
  OF(f32, object, 0x1524) = OF(f32, character_data, 0x34);
  OF(f32, object, 0x1528) = OF(f32, character_data, 0x38);
  ScaleGameObject(object);
  OF(f32, object, 0x1534) = 0.0f;
  SetFlicker(object, 0.0f);
  ResetCoinPacket(OF(void *, object, 0xb88));
  OF(u32, object, 0x1fc) &= ~0x2000u;
  OF(f32, object, 0x1d8) = 0.0f;
  FUN_0040100a(object, 1);
  OF(u32, object, 0x1598) = 0;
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

struct AISYS_s;
struct GameObject_s;
i32 NuStrICmp(const char *a, const char *b);
void AIScriptProcessorInit(AISYS_s *sys, void *ai, void *process, void *a,
                           void *b, void *c, i32 d, void *script, void *state);
void ResetAICreature(GameObject_s *obj, AISYS_s *sys);
// GLOBAL: LEGOBATMAN 0x00ab364c
extern char *Obj;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00960894
extern char *WORLD_;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern char *Game_;

struct AICreatureView {
  u32 pad0[0x24];
  f32 start_stagger;
};

struct AIObjView {
  u32 pad0[0x3d8 / 4];
  u8 member;
  u8 pad3d9[3];
  u32 pad3dc[(0x498 - 0x3dc) / 4];
  f32 spawn_delay;
};

struct Unk4283a0PathInfo {
  u32 d[7];
};
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
void FUN_0040235b(GameObject_s *object);
void FUN_004019b0(GameObject_s *object);
void FUN_00401e88(GameObject_s *object);
void FUN_00402716(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void FUN_005f3670(GameObject_s *object, i32 a, i32 b, i32 c, i32 d, i32 e);
struct PLAYERITEMTYPE_s;
struct PLAYERITEM_s;
struct GIZMOBLOWUP_s;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);
void FUN_005f9f20(GameObject_s *obj);
i32 Unk_005f8e80(struct Unk5f8e80View *o, i32 mode);
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
void FUN_006a9670(void *packet, void *path);
void AISysCharacterSetPathCnx(void *packet, NUVEC *position, void *connection,
                              i32 direction);
void FUN_006b6c40(AISYS_s *system, void *object, void *packet, i32 checks,
                  i32 ground);
void ResetAnimPacket(void *packet, i32 anim);
void SetAnimTimeRandom(void *model, void *packet);
void PortalGameObject(GameObject_s *object, i32 enabled, i32 update_room,
                      i16 room, void *scene);

struct Unk427150Bits {
  u32 lo : 10;
  u32 b10 : 1;
  u32 mid : 16;
  u32 b27 : 1;
  u32 hi : 4;
};
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ad68f0
extern u8 (*SpecialRouteCharacterTypeIDFn)(char *name);
// GLOBAL: LEGOBATMAN 0x0095fd48
extern u64 CharacterMaskAll;
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x009c596c
extern f32 DEFAULT_MOVE_RANGE;
void FUN_004024b9(char *object);
void FUN_00401fb4(char *object);
i32 CanPullLevers(i32 character_id);
i32 NuSpecialExistsFn(void *special);

// STUB: LEGOBATMAN 0x00427150
void InitPlayerAI(char *object) {
  char *character;
  u8 type;
  char *name;
  u64 route_mask;
  i32 can_pull_levers;
  char *suit;
  FUN_004024b9(object);
  OF(char *, object, 0x1574) = NULL;
  if (NuSpecialExistsFn(OF(char *, OF(char *, object, 0x54), 0x24) + 0x14)) {
    OF(char *, object, 0x1574) = OF(char *, object, 0x54);
  }
  OF(Unk427150Bits, object, 0x1418).b10 =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x148) >> 24;
  can_pull_levers = CanPullLevers(OF(i16, object, 0x15b0));
  OF(u32, object, 0x480) &= ~0x10000u;
  OF(Unk427150Bits, object, 0x1410).b27 = can_pull_levers;
  OF(u32, object, 0x3c0) = 0;
  OF(u32, object, 0x3c4) = 0;
  if (FreePlay != 0 && (OF(u32, object, 0x1f8) & 0x400) == 0) {
    OF(u32, object, 0x3c0) = (u32)CharacterMaskAll;
    OF(u32, object, 0x3c4) = (u32)(CharacterMaskAll >> 32);
  } else if (SpecialRouteCharacterTypeIDFn != NULL) {
    suit = OF(char *, object, 0x1144);
    name = suit != NULL ? OF(char *, suit, 8)
                        : OF(char *, OF(char *, object, 0x54), 0xc);
    type = SpecialRouteCharacterTypeIDFn(name);
    if (type != 0xff) {
      if (type < 64) {
        route_mask = (u64)1 << type;
        OF(u32, object, 0x3c0) = (u32)route_mask;
        OF(u32, object, 0x3c4) = (u32)(route_mask >> 32);
      } else {
        OF(u32, object, 0x3c0) = (u32)CharacterMaskAll;
        OF(u32, object, 0x3c4) = (u32)(CharacterMaskAll >> 32);
      }
    }
  }
  OF(f32, object, 0x13ec) = 1000000000.0f;
  OF(f32, object, 0x13f0) = 1000000000.0f;
  character = OF(char *, object, 0x54);
  OF(u8, object, 0x344) = 0;
  OF(f32, object, 0x1404) = 0.0f;
  OF(u32, object, 0x140c) |= 0x20;
  if (g_unk00962144 == 0 && (OF(u32, character, 4) & 0x80) != 0) {
    OF(u32, object, 0x140c) |= 0x40;
  } else {
    OF(u32, object, 0x140c) &= ~0x40u;
  }
  OF(u32, object, 0x143c) = 0;
  OF(u32, object, 0x140c) = (OF(u32, object, 0x140c) & 0x5fffc27f) | 0x80;
  OF(u32, object, 0x1410) &= 0x7ffe6c02;
  OF(f32, object, 0x155c) = 1000000000.0f;
  OF(u32, object, 0x1414) &= 0xc7df4ae4;
  OF(f32, object, 0x1560) = 1000000000.0f;
  OF(u32, object, 0x1418) &= 0xfffffee8;
  if ((OF(u32, object, 0x1f8) & 0x400) != 0) {
    OF(u32, object, 0x1414) &= ~0x100000u;
  } else {
    OF(u32, object, 0x1414) |= 0x100000;
  }
  OF(u32, object, 0x1588) = 0;
  OF(u32, object, 0x158c) = 0;
  OF(f32, object, 0x488) = DEFAULT_MOVE_RANGE;
  OF(u32, object, 0x480) &= ~0x10000000u;
  if (OF(f32, object, 0x488) > 0.0f) {
    OF(u32, object, 0x480) = (OF(u32, object, 0x480) & ~0x8000000u) | 0x4000000;
  } else {
    OF(u32, object, 0x480) &= ~0xc000000u;
  }
  OF(f32, object, 0x13e0) = 1.0f;
  OF(u32, object, 0x1414) &= 0xf97fffff;
  OF(u32, object, 0x1fc) &= 0xfffdffff;
  OF(u32, object, 0x140c) &= 0xff3fffff;
  if ((OF(u32, OF(char *, object, 0x54), 4) & 0x8000000) != 0) {
    OF(u32, object, 0x140c) |= 0x1000000;
  } else {
    OF(u32, object, 0x140c) &= ~0x1000000u;
  }
  OF(u8, object, 0x9ed) &= ~2;
  OF(f32, object, 0x13dc) = 0.0f;
  OF(u32, object, 0x480) &= 0xffffafff;
  OF(f32, object, 0x370) = 1000000000.0f;
  OF(f32, object, 0x380) = 1000000000.0f;
  OF(u32, object, 0x140c) &= 0xadff7fe0;
  OF(f32, object, 0x420) = 0.0f;
  OF(f32, object, 0x13e4) = 0.0f;
  OF(u32, object, 0x1410) &= ~0x10000000u;
  OF(u32, object, 0x13d8) = 0;
  OF(u32, object, 0x364) = 0;
  OF(u32, object, 0x36c) = 0;
  OF(u32, object, 0x374) = 0;
  OF(u32, object, 0x37c) = 0;
  OF(u32, object, 0x270) = 0;
  OF(u32, object, 0x274) = 0;
  OF(u32, object, 0x13c8) = 0;
  OF(u32, object, 0x13cc) = 0;
  OF(u32, object, 0x15e8) = 0;
  OF(u32, object, 0x15ec) = 0;
  OF(u32, object, 0x13d0) = 0;
  OF(u32, object, 0x13d4) = 0;
  OF(u32, object, 0x1418) &= 0xff3fffff;
  memset(object + 0x1470, 0, 0x68);
  OF(u8, object, 0x15c5) = 0;
  OF(u32, object, 0x150c) = 0;
  OF(u32, object, 0x384) = 0;
  OF(u32, object, 0x264) = 0;
  OF(u32, object, 0x268) = 0;
  OF(u32, object, 0x26c) = 0;
  if ((OF(u32, OF(char *, object, 0x54), 4) & 0x4000) != 0 &&
      (OF(i8, object, 0x24c) == -1 || OF(u32, object, 0x1158) != 0)) {
    OF(u32, object, 0x1fc) |= 2;
  } else {
    OF(u32, object, 0x1fc) &= ~2u;
  }
  if ((OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) & 0x2000) !=
      0) {
    OF(u32, object, 0x1414) |= 4;
  } else {
    OF(u32, object, 0x1414) &= ~4u;
  }
  OF(u32, object, 0x1fc) &= 0xffe7f7ff;
  OF(u32, object, 0x1414) &= ~0x20u;
  OF(f32, object, 0x1568) = 1.0f;
  OF(u32, object, 0x1410) &= 0xbbffffff;
  OF(u32, object, 0x1418) &= 0xffe43f9f;
  OF(f32, object, 0x156c) = 0.0f;
  OF(u32, object, 0x142c) = 0;
  OF(u32, object, 0x1430) = 0;
  OF(u32, object, 0x15f8) = 0;
  OF(u8, object, 0x1593) = 0;
  OF(u32, object, 0x1618) = 0;
  OF(u32, object, 0x1408) = 0;
  OF(i16, object, 0x15ce) = -1;
  if ((OF(u32, OF(char *, object, 0x54), 4) & 0x20000000) != 0) {
    OF(u32, object, 0x1580) |= 0x10;
  } else {
    OF(u32, object, 0x1580) &= ~0x10u;
  }
  OF(u32, object, 0x15fc) = 0;
  OF(i16, object, 0x1600) = -1;
  FUN_00401fb4(object);
}

char *Player_StartPos(char *object);
void GetTopBot(char *object);
void GameObjectDimensions(char *object);
void FUN_0063e260(void *position, void *lighting, void *rtl);
void GameObjectOrigin(char *object);
// GLOBAL: LEGOBATMAN 0x00963654
extern i32 Door_NextSock;
// GLOBAL: LEGOBATMAN 0x009693f0
extern i32 complexsockposition_forcesock;
// GLOBAL: LEGOBATMAN 0x00936160
extern i32 movegamecamera_forcesock;
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u8 ResetBits;
// GLOBAL: LEGOBATMAN 0x00ab371c
extern u8 g_unk00ab371c[];
// GLOBAL: LEGOBATMAN 0x00ab3661
extern u8 g_unk00ab3661[];
void ResetRumble(void *packet);
void ResetMiniAnimPacket(void *packet, i32 anim);
void ComplexSockPosition(void *sock_sys, void *position, i32 sock_index,
                         i32 segment, void *out);
void ComplexSockAngles(void *angles);
void FUN_004017a3(GameObject_s *object, i32 a, i32 b);
f32 FUN_00402892(GameObject_s *object);
void FUN_00401d43(GameObject_s *object);
void FUN_00402162(GameObject_s *object);
i32 GetMaxHitPoints(GameObject_s *object);
void SetHitPoints(GameObject_s *object, i32 hp);
i32 FUN_005a2640(GameObject_s *object, void *sock_sys, i32 level);
f32 FUN_00402702(GameObject_s *object, f32 a);
f32 FUN_0041d1e0(i32 angle);

// FUNCTION: LEGOBATMAN 0x00427660
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface) {
  GameObject_s *object_ = (GameObject_s *)object;
  i32 restore_hitpoints;
  i32 player_index;
  f32 surface_y;
  u16 facing;
  if (object == NULL) {
    return;
  }
  restore_hitpoints =
      OF(i8, object, 0x24c) != -1 && OF(u8, object, 0x9db) == 0x2b;
  if (reset_moves != 0) {
    if (position == NULL) {
      position = (nuvec_s *)Player_StartPos(object);
    }
    if (position != NULL) {
      OF(nuvec_s, object, 0x5c) = *position;
    }
    if (OF(i8, object, 0x24c) != -1) {
      OF(u32, object, 0x1414) |= 0x200;
    }
    FUN_00402716(object_);
    OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
    OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
    plr_lastpos = OF(nuvec_s, object, 0x80);
    OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
    OF(nuvec_s, object, 0x128c) = v000;
    OF(nuvec_s, object, 0x68) = OF(nuvec_s, object, 0x128c);
    GetTopBot(object);
    GameObjectDimensions(object);
    OF(u32, object, 0x130c) &= ~0x20000000u;
    OF(u8, object, 0x15c1) = 0;
    OF(u8, object, 0x258) = 0;
    GameObjectOrigin(object);
    ResetRumble(OF(char *, object, 0x112c) + 0x40);
    FUN_0063e260(object + 0x5c, object + 0x530, OF(void *, WORLD_, 0x2af4));
    ResetMiniAnimPacket(object + 0x9f8, -1);
    OF(i8, object, 0x871) = -1;
    OF(i16, object, 0x872) = -1;
    if (OF(char *, WORLD_, 0x29cc) != NULL) {
      if (Door_NextSock != -1 &&
          OF(u8,
             OF(char *, OF(char *, WORLD_, 0x29cc), 0) + Door_NextSock * 0x184,
             0x32) != 0) {
        complexsockposition_forcesock = Door_NextSock;
        movegamecamera_forcesock = Door_NextSock;
      }
      ComplexSockPosition(OF(char *, WORLD_, 0x29cc), object + 0x5c,
                          OF(i8, object, 0x871), OF(i16, object, 0x872),
                          object + 0x870);
      ComplexSockAngles(object + 0x9f4);
    }
    if (OF(i8, object, 0x24c) >= 0 && OF(i8, object, 0x24c) < 8) {
      player_index = OF(i8, object, 0x24c);
    } else {
      player_index = OF(u8, object, 0x259);
    }
    OF(u16, object, 0x244) = 0;
    facing = OF(u16, g_unk00ab371c, player_index * 16);
    OF(u16, object, 0x5a) = facing;
    OF(u16, object, 0x58) = facing;
    OF(u16, object, 0x246) = facing;
    OF(u16, object, 0x248) = 0;
    NuVecSinCosScale(&OF(f32, object, 0x1464), 1.0f, facing);
    OF(f32, object, 0x10d8) = 1.0f;
    OF(f32, object, 0x10dc) = 0.0f;
    FUN_004017a3(object_, 0, 1);
    OF(u32, object, 0x130c) &= ~0x20000000u;
    OF(u32, object, 0x1410) &= 0xdfbfffff;
    OF(u8, object, 0x254) = 1;
    OF(u8, object, 0x15c1) = 0;
    OF(u8, object, 0x258) = 0;
    OF(u8, object, 0x15c0) = 0;
    FUN_005f9f20(object_);
    surface_y = FUN_00402892(object_);
    if (snap_to_surface != 0 &&
        (OF(u32, OF(char *, object, 0x54), 4) & 0x2000) == 0) {
      Unk_005f8e80((Unk5f8e80View *)object, 0);
    } else if ((f64)surface_y != 2000000.0) {
      OF(f32, object, 0x60) = surface_y;
      OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
      OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
      plr_lastpos = OF(nuvec_s, object, 0x80);
      OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
    }
    FUN_00401d43(object_);
    FUN_00402162(object_);
    PortalGameObject(object_, 1, 1, -1, OF(void *, WORLD_, 0x140));
    if ((ResetBits & 2) != 0 || OF(u8, object, 0x257) != 0 ||
        restore_hitpoints != 0) {
      SetHitPoints(object_, GetMaxHitPoints(object_));
      OF(u8, object, 0x1322) = 4;
    }
    if ((ResetBits & 8) != 0) {
      player_index = OF(i8, object, 0x24c);
      if (g_unk00ab3661[player_index * 20 + 1] != 0) {
        OF(u8, object, 0x131c) = 1;
      }
      OF(u8, object, 0x1322) = g_unk00ab3661[player_index * 20];
    }
    FUN_00401fb4(object);
    OF(nuvec_s, object, 0x1b4) = OF(nuvec_s, object, 0x5c);
    OF(nuvec_s, object, 0x1608) = OF(nuvec_s, object, 0x5c);
    if ((OF(u32, OF(char *, object, 0x54), 4) & 0x2000) != 0) {
      OF(u8, object, 0x1325) = (u8)FUN_005a2640(
          object_, OF(void *, WORLD_, 0x29cc), OF(i32, WORLD_, 0x120));
      OF(f32, object, 0x1254) = FUN_00402702(object_, 0.0f);
    } else {
      OF(f32, object, 0x1254) = 0.0f;
    }
    if (OF(f32, object, 0x1254) > 0.0f) {
      OF(f32, object, 0x68) =
          FUN_0041d1e0(OF(u16, object, 0x58)) * OF(f32, object, 0x1254);
      OF(f32, object, 0x70) = FUN_0041d1e0(OF(u16, object, 0x58) + 0x4000) *
                              OF(f32, object, 0x1254);
    }
  } else {
    OF(f32, object, 0x1254) = 0.0f;
  }
  OF(u32, object, 0x1fc) &= 0xfffdfa83;
  OF(f32, object, 0x152c) = 1.0f;
  OF(u32, object, 0x1410) |= 0x800;
  OF(u32, object, 0x130c) |= 0x20000;
  OF(f32, object, 0x1544) = 0.0f;
  OF(f32, object, 0x1238) = 0.0f;
  OF(f32, object, 0x1220) = 1.0f;
  OF(u8, object, 0x257) = 0;
  OF(f32, object, 0x218) = 2000000.0f;
  OF(u8, object, 0x255) = 0;
  OF(u32, object, 0x1f8) |= 0x100;
  OF(u32, object, 0x1f8) ^= 0x100;
  OF(u32, object, 0x1418) &= 0xffffbfff;
  OF(i16, object, 0x15ce) = -1;
  OF(f32, object, 0x124c) = 0.0f;
  OF(f32, object, 0x1438) = 0.0f;
  OF(f32, object, 0x10f8) = -1.0f;
  OF(f32, object, 0x126c) = 0.0f;
  OF(f32, object, 0xb84) = 0.0f;
  OF(f32, object, 0x133c) = 0.0f;
  OF(f32, object, 0x1340) = 0.0f;
}

struct Unk428c70Bits {
  u32 lo : 14;
  u32 b14 : 1;
  u32 hi : 17;
};
struct Unk427de0Flags {
  u32 lo : 25;
  u32 b25 : 1;
  u32 hi : 6;
};
// GLOBAL: LEGOBATMAN 0x00936400
extern i16 g_unk00936400;
char *Unk_FindItemByIds(i32 id);
struct Unk427de0F1fc {
  u32 lo : 13;
  u32 b13 : 1;
  u32 hi : 18;
};
struct Unk427de0Path {
  u32 d[7];
};
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;
void Shards_HandleLostObj(char *world, char *object);
i32 AddGameDebris(void *system, i32 type, void *position);
void FUN_00641ad0(char *object);
void FUN_0040149c(char *object, i32 a);
void FUN_005f52c0(GameObject_s *object, i32 current);
i32 FUN_005f9990(GameObject_s *object, i32 a);
void FUN_00401799(char *object);
void FUN_0040206d(char *object);
void InitCreatureModelFlags(char *object);

// STUB: LEGOBATMAN 0x00427de0
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused) {
  GameObject_s *object_ = (GameObject_s *)object;
  nuvec_s velocity;
  Unk427de0Path path;
  u32 saved_locator;
  u32 saved_frame_state;
  u32 saved_ai_flag;
  u32 lean_enabled;
  i32 saved_flag;
  i32 lean;
  i32 context;
  i32 health;
  i32 hitpoints;
  u8 route;
  u8 next_route;
  i32 on_surface;
  i32 saved_frame;
  i32 saved_sprite;
  if (id == old_id || id < 0 || id >= CHARCOUNT ||
      OF(i16, OF(char *, apicharsys, 0x1c), id * 2) == -1) {
    return 0;
  }
  Shards_HandleLostObj(WORLD_, object);
  if (VehicleArea == 0) {
    AddGameDebris(OF(void *, WORLD_, 0x138), g_unk00966620, object + 0x80);
  }
  context = OF(i8, object, 0x9db);
  lean = OF(i16, object, 0x1304);
  lean_enabled = OF(u32, OF(char *, object, 0x54), 4) & 0x2000;
  FUN_00641ad0(object);
  OF(i16, object, 0x15b0) = (i16)id;
  saved_flag = (OF(u32, object, 0x1fc) >> 13) & 1;
  OF(char *, object, 0x50) =
      OF(char *, apicharsys, 0x18) +
      OF(i16, OF(char *, apicharsys, 0x1c), id * 2) * 0x6c;
  OF(char *, object, 0x54) = OF(char *, apicharsys, 0x20) + id * 0x48;
  velocity = OF(nuvec_s, object, 0x68);
  health = OF(i8, object, 0x15c7);
  hitpoints = OF(u8, object, 0x15c6);
  saved_sprite = OF(i16, object, 0x15ce);
  OF(u32, object, 0x115c) = 0;
  OF(char *, object, 0x1144) = Unk_FindItemByIds(id);
  OF(Unk428c70Bits, object, 0x1414).b14 =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) >> 17;
  FUN_0040206d(object);
  saved_ai_flag = (OF(u32, object, 0x1410) >> 25) & 1;
  saved_locator = OF(u32, object, 0x143c);
  route = OF(u8, object, 0x3cc);
  next_route = OF(u8, object, 0x3cd);
  path = OF(Unk427de0Path, object, 0x3e8);
  saved_frame = OF(u32, object, 0x490);
  saved_frame_state = OF(u32, object, 0x1428);
  FUN_00401e88(object_);
  FUN_0040149c(object, 1);
  FUN_005f3670(object_, 1, 0, 1, 0, 0);
  FUN_005f52c0(object_, 0);
  if (saved_sprite != -1) {
    OF(i16, object, 0x15ce) = (i16)saved_sprite;
  }
  OF(f32, object, 0x152c) = 1.0f;
  OF(u8, object, 0x3cc) = route;
  OF(Unk427de0Flags, object, 0x1410).b25 = saved_ai_flag;
  OF(u32, object, 0x143c) = saved_locator;
  OF(u32, object, 0x1428) = saved_frame_state;
  OF(Unk427de0Path, object, 0x3e8) = path;
  OF(u8, object, 0x3cd) = next_route;
  OF(u32, object, 0x490) = saved_frame;
  OF(u32, object, 0x1584) =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x158);
  OF(u8, object, 0x1321) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x227);
  OF(u8, object, 0x1322) = 4;
  Player_ClearContext(object_, 1);
  FUN_00402716(object_);
  FUN_00401799(object);
  ResetAnimPacket(object + 8, -1);
  Player_ResetContexts(object_);
  GetTopBot(object);
  GameObjectDimensions(object);
  OF(f32, object, 0x120c) = 2.0f;
  OF(f32, object, 0x1234) = TOGGLEHOLDTIME;
  OF(u32, object, 0x1410) |= 0x800;
  FUN_005f9f20(object_);
  on_surface = Unk_005f8e80((Unk5f8e80View *)object, 1);
  FUN_00401d43(object_);
  FUN_00402162(object_);
  OF(f32, object, 0x13fc) = 0.0f;
  OF(f32, object, 0x1400) = 0.0f;
  OF(u32, object, 0x1410) &= 0xff7fffff;
  OF(Unk427de0F1fc, object, 0x1fc).b13 = saved_flag;
  OF(u8, object, 0x15c7) = (u8)health;
  OF(u8, object, 0x15c6) = (u8)hitpoints;
  ResetMiniAnimPacket(object + 0x9f8, -1);
  if (OF(char *, object, 0x114c) != NULL) {
    OF(u8, OF(char *, object, 0x114c), 0) = 0;
  }
  OF(f32, object, 0x11d8) =
      (OF(u32, object, 0x130c) & 0x80000) != 0 ? 1.0f : 0.0f;
  OF(u8, object, 0x131d) = 0;
  if (on_surface == 0) {
    OF(f32, object, 0x6c) = velocity.y;
  } else {
    OF(f32, object, 0x11c0) = 0.2f;
  }
  if (context == 0x33 && FUN_005f9990(object_, 0) != 0) {
    OF(f32, object, 0x68) = velocity.x;
    OF(f32, object, 0x70) = velocity.z;
  }
  if (OF(f32, object, 0x6c) == 0.0f) {
    OF(f32, object, 0x6c) = -0.1f;
  }
  if (lean_enabled != 0 &&
      (OF(u32, OF(char *, object, 0x54), 4) & 0x2000) != 0) {
    OF(u16, object, 0x1304) = (u16)lean;
  }
  OF(f32, object, 0x230) = OF(
      f32,
      OF(char *, OF(char *, apicharsys, 0x20) + OF(i16, object, 0x15b0) * 0x48,
         0x24),
      0xf8);
  OF(f32, object, 0x234) = OF(
      f32,
      OF(char *, OF(char *, apicharsys, 0x20) + OF(i16, object, 0x15b0) * 0x48,
         0x24),
      0xfc);
  OF(f32, object, 0x238) = OF(
      f32,
      OF(char *, OF(char *, apicharsys, 0x20) + OF(i16, object, 0x15b0) * 0x48,
         0x24),
      0x100);
  OF(f32, object, 0x23c) = OF(
      f32,
      OF(char *, OF(char *, apicharsys, 0x20) + OF(i16, object, 0x15b0) * 0x48,
         0x24),
      0x104);
  if (OF(i16, object, 0x15b0) == g_unk00936400) {
    FUN_00426d10(object);
  } else if ((OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x146) & 1) !=
             0) {
    FUN_00426c50(object);
  }
  InitCreatureModelFlags(object);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004283a0
void ResetAICreature(GameObject_s *object_, AISYS_s *system) {
  char *object = (char *)object_;
  char *creature;
  char *path_info;
  char *row;
  char *group;
  NUVEC offset;
  i32 angle;
  PLAYERITEMTYPE_s *item;
  if (object == NULL) {
    return;
  }
  FUN_0040235b(object_);
  FUN_004019b0(object_);
  OF(i16, object, 0x15ce) = -1;
  if (system == NULL) {
    return;
  }
  FUN_00401e88(object_);
  FUN_00402716(object_);
  Player_ClearContext(object_, 1);
  Player_ResetContexts(object_);
  OF(u8, object, 0x15c7) = OF(u8, object, 0x15c6) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x226);
  OF(u8, object, 0x1321) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x227);
  OF(u8, object, 0x1322) = 4;
  creature = OF(char *, system, 0x224) + OF(u8, object, 0x3c8) * 0xa8;
  FUN_005f3670(object_, 1, 1, 1, 0, 0);
  if (OF(i16, creature, 0x52) >= 0 && OF(i16, creature, 0x52) < 5) {
    {
      item = PlayerItemType_FindFromIx(
          OF(i16, OF(char *, OF(char *, object, 0x54), 0x24),
             0x1cc + OF(i16, creature, 0x52) * 2));
      if (item != NULL) {
        PlayerItems_AddItem(object_, item, NULL, 1, 1, 1, OF(f32, item, 0x40));
      }
    }
  }
  OF(u8, object, 0x344) = OF(u8, creature, 0x56);
  if ((OF(u8, creature, 0x4c) & 1) != 0) {
    OF(u32, object, 0x480) |= 0x80;
  } else {
    OF(u32, object, 0x480) &= ~0x80;
  }
  OF(u32, object, 0x480) &= ~0x40000;
  OF(f32, object, 0x230) = OF(f32, creature, 0x94);
  OF(f32, object, 0x234) = OF(f32, creature, 0x98);
  OF(f32, object, 0x238) = OF(f32, creature, 0x9c);
  OF(f32, object, 0x23c) = OF(f32, creature, 0xa0);
  offset.x = (f32)((OF(u8, object, 0x3d9) + 1) / 2) * OF(f32, creature, 0x5c);
  if ((OF(u8, object, 0x3d9) & 1) != 0) {
    offset.x = -offset.x;
  }
  offset.y = 0.0f;
  offset.z = -OF(f32, creature, 0x60) * (f32)OF(u8, object, 0x3da);
  if (OF(u32, object, 0x494) != 0 && OF(char *, object, 0x444) != NULL) {
    angle = OF(i32, OF(char *, object, 0x444), 0x1c);
    NuVecRotateY(&offset, &offset, angle);
    NuVecAdd(&OF(NUVEC, object, 0x5c), &offset,
             &OF(NUVEC, OF(char *, object, 0x444), 0x10));
    path_info = OF(char *, object, 0x444) + 0x20;
    OF(char *, object, 0x444) = NULL;
  } else {
    angle = OF(i32, creature, 0x2c);
    NuVecRotateY(&offset, &offset, angle);
    NuVecAdd(&OF(NUVEC, object, 0x5c), &offset, &OF(NUVEC, creature, 0x20));
    path_info = creature + 0x30;
  }
  OF(NUVEC, object, 0x80) = OF(NUVEC, object, 0x5c);
  OF(NUVEC, object, 0x98) = OF(NUVEC, object, 0x80);
  plr_lastpos = OF(NUVEC, object, 0x80);
  OF(NUVEC, object, 0x8c) = OF(NUVEC, object, 0x80);
  OF(NUVEC, object, 0x128c) = v000;
  OF(NUVEC, object, 0x68) = OF(NUVEC, object, 0x128c);
  FUN_005f9f20(object_);
  if (VehicleArea != 0 &&
      (OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x14c) & 0x6000) !=
          0) {
    Unk_005f8e80((struct Unk5f8e80View *)object, 1);
  } else {
    Unk_005f8e80((struct Unk5f8e80View *)object, 0);
  }
  OF(u16, object, 0x5a) = OF(u16, object, 0x58) = OF(u16, object, 0x246) =
      (u16)angle;
  NuVecSinCosScale(&OF(f32, object, 0x1464), 1.0f, (u16)angle);
  FUN_006a9670(object + 0x290, OF(void *, path_info, 0));
  AISysCharacterSetPathCnx(object + 0x290, &OF(NUVEC, object, 0x5c),
                           OF(void *, path_info, 4), OF(u8, path_info, 8));
  OF(u8, object, 0x257) = 0;
  AIScriptProcessorInit(OF(AISYS_s *, WORLD_, 0x2bf8), object + 0x290,
                        object + 0x290, creature, creature + 0x10, 0, 1, 0, 0);
  OF(i16, object, 0x3b4) = -1;
  OF(u8, object, 0x3cc) = 0xff;
  OF(u8, object, 0x3cd) = 0;
  FUN_006b6c40(OF(AISYS_s *, WORLD_, 0x2bf8), object, object + 0x290, 0xff,
               OF(i8, object, 0x24d));
  ResetAnimPacket(object + 8, OF(i16, object, 0x162c));
  SetAnimTimeRandom(OF(void *, object, 0x50), object + 8);
  OF(NUVEC, object, 0x394) = OF(NUVEC, object, 0x5c);
  OF(f32, object, 0x3a0) = 0.0f;
  OF(f32, object, 0x15d4) = 0.0f;
  OF(u32, object, 0x480) &= ~0x1000000;
  OF(u32, object, 0x418) = 0;
  OF(u8, object, 0x15ca) = 0;
  OF(u8, object, 0x15cb) = 0;
  PortalGameObject(object_, 1, 1, -1, OF(void *, WORLD_, 0x140));
  OF(u32, object, 0x1fc) |= 0x1000;
  ++OF(u32, object, 0x494);
  OF(u8, object, 0x3ce) = 2;
  group = OF(char *, object, 0x3d4);
  if (group != NULL) {
    OF(u32, group, 0x4c) |= (u32)((u64)1 << OF(u8, object, 0x3d8));
    row = OF(char *, object, 0x3d4) + 0x54 + OF(u8, object, 0x3da) * 56;
    OF(u8, row, 0x31) |=
        (u8)((u64)1 << (OF(u8, object, 0x3d8) -
                        OF(u8, creature, 0x55) * OF(u8, object, 0x3da)));
    if (OF(u8, object, 0x3d9) == 0) {
      OF(NUVEC, row, 0x1c) = OF(NUVEC, object, 0x5c);
      OF(Unk4283a0PathInfo, row, 0) = OF(Unk4283a0PathInfo, object, 0x3e8);
      OF(u32, row, 0x28) = OF(u16, object, 0x246);
      OF(u32, row, 0x34) &= ~2u;
      OF(u32, row, 0x2c) = 0;
    }
  }
  OF(NUVEC, object, 0x1b4) = OF(NUVEC, object, 0x5c);
  OF(NUVEC, object, 0x1608) = OF(NUVEC, object, 0x5c);
  if ((OF(u8, object, 0x1580) & 0x10) != 0 &&
      OF(u32, OF(char *, OF(char *, object, 0x50), 0xc), 0x104) != 0) {
    OF(f32, object, 0x98c) = 1000000000.0f;
    OF(u8, object, 0x9db) = 0x17;
    OF(u16, object, 0x9d0) = 0x41;
    ResetAnimPacket(object + 8, 0x41);
  }
}

// STUB: LEGOBATMAN 0x00428a60
void ResetAICreatures(AISYS_s *system) {
  char *object;
  char *creature;
  char *state;
  char *name;
  i32 index;
  if (system == 0 || (OF(u16, system, 0x1692) & 1) != 0) {
    return;
  }
  OF(u16, system, 0x1692) |= 1;
  object = Obj;
  for (index = 0; index < HIGHGAMEOBJECT; ++index, object += 0x1648) {
    if ((OF(u32, object, 0x1fc) & 1) == 0 ||
        (OF(u32, object, 0x1f8) & 0x400) == 0) {
      continue;
    }
    OF(u32, object, 0x1fc) &= ~0x1000u;
    if (OF(char *, WORLD_, 0x134) != 0 &&
        (((u64)1 << index) & OF(u64, OF(char *, WORLD_, 0x134), 0x2808)) != 0) {
      OF(u8, object, 0x257) = 1;
    } else {
      creature = OF(char *, system, 0x224) + OF(u8, object, 0x3c8) * 0xa8;
      OF(u32, object, 0x494) = 0;
      OF(u8, object, 0x3ce) = 0;
      AIScriptProcessorInit(OF(AISYS_s *, WORLD_, 0x2bf8), object + 0x290,
                            object + 0x290, creature, creature + 0x10,
                            (void *)"InActive", 1, 0, 0);
      state = OF(char *, object, 0x298);
      if (state != 0 && (name = OF(char *, state, 0x18)) != 0 &&
          NuStrICmp(name, "InActive") == 0) {
        OF(u8, creature, 0x87) = 2;
      }
      if (OF(u8, creature, 0x87) != 0) {
        continue;
      }
      if (OF(u8, Game_, 1) >= OF(u8, creature, 0x84)) {
        if (OF(u8, creature, 0x54) > 1 && OF(f32, creature, 0x90) > 0.0f &&
            OF(u8, object, 0x3d8) != 0) {
          ((AIObjView *)object)->spawn_delay =
              (f32)((AIObjView *)object)->member *
              ((AICreatureView *)creature)->start_stagger;
          OF(u8, object, 0x3ce) = 1;
        } else {
          ResetAICreature((GameObject_s *)object, system);
        }
        continue;
      }
    }
    OF(u8, object, 0x3ce) = 4;
  }
}

struct Unk429060Mtx {
  f32 m[16];
};
struct Unk429060LevObj {
  char pad0[0xe];
  u8 active;
  u8 pad0f;
};
struct Unk429060Out {
  u32 d[0x400];
};
struct Unk429060TerLayer {
  u32 flags;
  u32 pad4[6];
};
// GLOBAL: LEGOBATMAN 0x00936f60
extern CHEAT_s g_unk00936f60;
// GLOBAL: LEGOBATMAN 0x0096323c
extern i32 g_unk0096323c;
// GLOBAL: LEGOBATMAN 0x009c5980
extern i32 g_unk009c5980;
// GLOBAL: LEGOBATMAN 0x00a9476c
extern i32 drawcharactermodel_keepmergeaction;
// GLOBAL: LEGOBATMAN 0x0095ea64
extern void *g_unk0095ea64;
// GLOBAL: LEGOBATMAN 0x00961b30
extern i32 g_unk00961b30;
// GLOBAL: LEGOBATMAN 0x00964e54
extern i32 g_unk00964e54;
// GLOBAL: LEGOBATMAN 0x0096274c
extern Unk429060TerLayer g_unk0096274c[];
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 NuSpecialDrawAt(void *special, void *matrix);
void NuRndrStartReflectionRender(i32 value);
void NuRndrEndReflectionRender(void);
void NuMtxPreScale(void *m, nuvec_s *s);
void FUN_004023fb(void);
f32 FUN_0040238d(void *object);
i32 FUN_0059b990(void *model, void *character_data, void *animation,
                 void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints,
                 i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);
void FUN_007328a0(void *position, f32 radius, i32 alpha, u16 pitch, u16 zero,
                  u16 roll);

// GLOBAL: LEGOBATMAN 0x009c5978
extern i32 addcreature_override_id_check;
// GLOBAL: LEGOBATMAN 0x009368f8
extern f32 default_mover_extra;
char *GamePad_Allocate(void);
void FUN_0040298c(char *object);
void FUN_005f1380(char *o);

// STUB: LEGOBATMAN 0x00428c70
i32 InitCreature(char *object, i32 id, i32 parameter) {
  char *character;
  nuvec_s start;
  char **animations;
  char *pad;
  i32 animation;
  addcreature_override_id_check = 0;
  if (id < 0) {
    return 0;
  }
  if (id >= 0x148) {
    return 0;
  }
  if (OF(i16, OF(char *, apicharsys, 0x1c), id * 2) == -1) {
    return 0;
  }
  OF(char *, object, 0x54) = OF(char *, apicharsys, 0x20) + id * 0x48;
  OF(u32, object, 0x1584) =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x158);
  OF(u32, object, 0x1f8) = 0;
  OF(i16, object, 0x15bc) = -1;
  memset(object + 0x8c8, 0, 0xa90);
  OF(i8, object, 0x24c) = -1;
  OF(i8, object, 0x9ef) = -1;
  start = *(nuvec_s *)Player_StartPos(object);
  OF(u32, object, 0x1f8) |= 2;
  if (parameter != 0) {
    OF(u32, object, 0x1f8) |= 0x4000;
  }
  if ((OF(u32, OF(char *, WORLD_, 0x12c), 0x64) & 0x40000) == 0) {
    OF(u32, object, 0x1f8) |= 0x40;
  }
  pad = GamePad_Allocate();
  OF(char *, object, 0x112c) = pad;
  OF(u8, pad, 0x25) = 1;
  OF(u8, object, 0x15c7) = OF(u8, object, 0x15c6) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x226);
  FUN_0040298c(object);
  FUN_0040228e(object, OF(char *, object, 0x54));
  OF(nuvec_s, object, 0x200) = v000;
  OF(u8, object, 0x1321) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x227);
  OF(u8, object, 0x1322) = 4;
  OF(i16, object, 0x15b0) = (i16)id;
  OF(char *, object, 0x50) =
      OF(char *, apicharsys, 0x18) +
      OF(i16, OF(char *, apicharsys, 0x1c), id * 2) * 0x6c;
  OF(char *, object, 0x1144) = Unk_FindItemByIds((i16)id);
  OF(u8, object, 0x3c8) = 0xff;
  FUN_00401799(object);
  OF(f32, object, 0x1540) = 0.5f;
  OF(nuvec_s, object, 0x8c) = start;
  OF(nuvec_s, object, 0x5c) = start;
  OF(nuvec_s, object, 0x98) = start;
  OF(nuvec_s, object, 0x80) = start;
  GetTopBot(object);
  GameObjectDimensions(object);
  FUN_004021bc(object, 1);
  OF(i16, object, 0x3e) = OF(u16, object, 0x162c);
  if (OF(char *, object, 0x50) != NULL) {
    animations = OF(char **, OF(char *, object, 0x50), 0xc);
    if (animations[OF(i16, object, 0x3e)] == NULL) {
      for (animation = 0; animation < 0x1a3; ++animation, ++animations) {
        if (*animations != NULL) {
          break;
        }
      }
      if (animation < 0x1a3) {
        OF(i16, object, 0x3e) = (i16)animation;
      }
    }
  }
  ResetAnimPacket(object + 8, OF(i16, object, 0x3e));
  FUN_004027b1(object, 2, OF(i16, object, 0x162c));
  FUN_0063e260(object + 0x5c, object + 0x530, OF(void *, WORLD_, 0x2af4));
  OF(f32, object, 0x3b0) = OF(f32, object, 0x1dc) + default_mover_extra;
  GameObjectOrigin(object);
  OF(nuvec_s, object, 0x1b4) = OF(nuvec_s, object, 0x5c);
  OF(nuvec_s, object, 0x1608) = OF(nuvec_s, object, 0x5c);
  OF(Unk428c70Bits, object, 0x1414).b14 =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) >> 17;
  FUN_0040206d(object);
  if (OF(i16, object, 0x15b0) == g_unk00936400) {
    FUN_00426d10(object);
  } else if ((OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x146) & 1) !=
             0) {
    FUN_00426c50(object);
  }
  InitCreatureModelFlags(object);
  FUN_005f1380(object + 0xa20);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00429060
i32 GameDrawCharacterModel(char *model, void *animation, Unk429060Mtx *matrix,
                           Unk429060Mtx *secondary, Unk429060Mtx *reflection,
                           Unk429060Mtx *auxiliary, char *object, u32 flags,
                           void *character_data) {
  Unk429060Mtx special_matrix;
  Unk429060Mtx scaled_matrix;
  Unk429060Mtx scaled_reflection;
  Unk429060Out output_matrices;
  i32 drag_bomb;
  i32 complex_shadow;
  i32 result;
  i32 i;
  i32 alpha;
  f32 radius;
  u8 level_alpha;
  char *config;
  drag_bomb = 0;
  if (object != NULL &&
      (OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x144) & 8) != 0 &&
      Cheat_IsOn(&g_unk00936f60) && g_unk0096323c != -1 &&
      ((Unk429060LevObj *)OF(char *, WORLD_, 0x2b04))[g_unk0096323c].active !=
          0) {
    ResetShadowMapRendering();
    special_matrix = *matrix;
    drag_bomb = 1;
    NuSpecialDrawAt(
        &((Unk429060LevObj *)OF(char *, WORLD_, 0x2b04))[g_unk0096323c],
        &special_matrix);
    if (reflection != NULL) {
      special_matrix = *reflection;
      NuRndrStartReflectionRender(1);
      NuSpecialDrawAt(
          &((Unk429060LevObj *)OF(char *, WORLD_, 0x2b04))[g_unk0096323c],
          &special_matrix);
      NuRndrEndReflectionRender();
    }
    nuvec_s half_scale;
    half_scale.x = half_scale.y = half_scale.z = 0.5f;
    scaled_matrix = *matrix;
    matrix = &scaled_matrix;
    NuMtxPreScale(matrix, &half_scale);
    if (reflection != NULL) {
      scaled_reflection = *reflection;
      reflection = &scaled_reflection;
      NuMtxPreScale(reflection, &half_scale);
    }
  }
  complex_shadow = 0;
  if (object != NULL && (OF(u32, OF(char *, object, 0x54), 4) & 0x10000) != 0) {
    OF(u8, OF(char *, model, 4), 0x1a0) = 0;
    if (reflection != NULL) {
      ConfigureComplexShadow((UnkShadowObj *)object);
      complex_shadow = 1;
    }
  } else {
    OF(u8, OF(char *, model, 4), 0x1a0) = 1;
  }
  drawcharactermodel_keepmergeaction = g_unk009c5980;
  g_unk0095ea64 = OF(void *, GCDataList, OF(i16, model, 0) * 0x240);
  if (character_data == NULL && object != NULL) {
    character_data = OF(void *, object, 0x54);
  }
  result = FUN_0059b990(
      model, character_data, animation, matrix, secondary, reflection, NULL,
      auxiliary, object, flags,
      object != NULL && g_unk00961b30 != 0 ? object + 0x1470 : NULL,
      object != NULL && g_unk00961b30 != 0 ? OF(u8, object, 0x15c5) : 0, Paused,
      g_unk00a95fe0, &output_matrices, (void *)FUN_004023fb,
      OF(void *, WORLD_, 0x138));
  if (result == 0) {
    if (object != NULL && auxiliary != NULL && OF(i32, object, 0x1164) == 0) {
      for (i = 0; i < 20; i++) {
        if (OF(void *, model, 0x14 + i * 4) != NULL) {
          auxiliary[i] = OF(Unk429060Mtx, object, 0xb8);
          OF(nuvec_s, &auxiliary[i], 0x30) = OF(nuvec_s, object, 0x80);
          auxiliary[i].m[13] =
              auxiliary[i].m[13] -
              (OF(f32, object, 0x1528) + OF(f32, object, 0x1524)) *
                  OF(f32, object, 0xa8) * 0.5;
        }
      }
    }
  } else if (object == NULL ||
             ((OF(u32, object, 0x1410) & 0x40000000) == 0 &&
              (OF(u32, OF(char *, object, 0x54), 4) & 0x10000) == 0)) {
    if (secondary != NULL && object != NULL) {
      level_alpha = OF(u8, OF(char *, WORLD_, 0x12c), 0xa9);
      if (level_alpha > 0 && OF(f32, object, 0x1554) > 0.0f &&
          OF(f32, object, 0x1450) > 0.0f &&
          (OF(f32, object, 0x220) == -1.0f ||
           (g_unk0096274c[OF(i8, object, 0x24f)].flags & 1) == 0) &&
          g_unk00964e54 != 0) {
        config = OF(char *, OF(char *, object, 0x54), 0x24);
        if (OF(u8, config, 0x1da) < 0xff) {
          alpha = OF(u8, config, 0x1da);
        } else {
          alpha = level_alpha;
        }
        if (alpha > 0) {
          if (OF(f32, config, 0x120) < 99.0f) {
            radius = OF(f32, config, 0x120);
          } else {
            radius = OF(f32, OF(char *, object, 0x54), 0x30);
          }
          if (radius > 0.0f) {
            radius = FUN_0040238d(object) * radius;
            FUN_007328a0(&secondary->m[12], OF(f32, object, 0xa8) * radius,
                         (i32)(alpha * OF(f32, object, 0x1554) *
                               OF(f32, object, 0x1450)),
                         OF(u16, object, 0x159e), 0, OF(u16, object, 0x15a0));
          }
        }
      }
    }
  }
  if (complex_shadow != 0) {
    ConfigureComplexShadow(NULL);
  }
  if (drag_bomb != 0) {
    EnableShadowMapRendering(0);
  }
  return result;
}

struct Unk429ab0Bits {
  u32 lo : 11;
  u32 b11 : 1;
  u32 mid : 17;
  u32 b29 : 1;
  u32 hi : 2;
};
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00969630
extern numtx_s g_unk00969630;
// GLOBAL: LEGOBATMAN 0x009364fc
extern u16 g_unk009364fc;
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
void FUN_005e1ed0(char *object, nuvec_s *out);
void FUN_005adeb0(char *object, nuvec_s *out);
void FUN_00606d60(char *object, nuvec_s *out);
void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxMulVU0(numtx_s *result, numtx_s *left, numtx_s *right);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void FUN_00686340(numtx_s *m, i32 a);
void FUN_004021b2(char *object, numtx_s *m);
void FUN_006928c0(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 MatrixReflection(void *matrix, i32 axis, f32 plane, f32 override_plane,
                     void *out);

// FUNCTION: LEGOBATMAN 0x00429ab0
i32 DrawGameObjectsProcess(void) {
  char *object;
  i32 index;
  nuvec_s position;
  nuvec_s scale;
  f32 drop_scale;
  numtx_s matrix;
  numtx_s orientation;
  numtx_s reflected;
  numtx_s shadow;
  nuvec_s displacement;
  f32 offset;
  i32 angle;
  object = Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, object += 0x1648) {
    OF(u32, object, 0x1f8) |= 0x800;
    if ((OF(u32, object, 0x1fc) & 1) == 0 ||
        (OF(u32, object, 0x1fc) & 0x1000) == 0) {
      continue;
    }
    if (OF(u8, object, 0x15bf) != 0) {
      OF(u8, object, 0x15bf)--;
      continue;
    }
    OF(u32, object, 0x1310) &= ~0x20u;
    OF(Unk429ab0Bits, object, 0x130c).b29 = OF(u8, object, 0x258);
    OF(u8, object, 0x258) = 0;
    OF(u32, object, 0x1fc) &= ~0x200000u;
    if (OF(u8, object, 0x257) != 0 &&
        (OF(f32, object, 0x1544) > 0.0f || OF(f32, object, 0x1540) == 0.0f)) {
      continue;
    }
    if ((OF(u32, object, 0x130c) & 0x20) != 0 &&
        OF(u8, object, 0x9db) != 0x23 && OF(u8, object, 0x9db) != 0x24) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0xf && OF(u8, object, 0x9d9) == 1 &&
        OF(char *, object, 0x9bc) != NULL &&
        (OF(u8, OF(char *, object, 0x9bc), 0xae) & 4) == 0) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x68 && OF(u8, object, 0x9d9) == 1) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x3b) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x39) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x71 && (OF(u8, object, 0x9e4) & 1) != 0) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x5b) {
      FUN_005e1ed0(object, &position);
    } else if (OF(u8, object, 0x9db) == 0x46 || OF(u8, object, 0x9db) == 0x6b ||
               OF(u8, object, 0x9db) == 0x6c) {
      FUN_005adeb0(object, &position);
    } else if (OF(u8, object, 0x9db) == 0x62) {
      FUN_00606d60(object, &position);
    } else {
      position = OF(nuvec_s, object, 0x5c);
    }
    if ((OF(u32, object, 0x1f8) & 0x100) != 0) {
      position.y = OF(f32, object, 0x1524) * OF(f32, object, 0xa8) + position.y;
    }
    NuVecAdd(&position, &position, &OF(nuvec_s, object, 0x13ac));
    OF(Unk429ab0Bits, object, 0x1414).b11 = OF(u8, object, 0x254);
    OF(u8, object, 0x254) = 1;
    scale.x = OF(f32, object, 0xa8);
    drop_scale = FUN_0040238d(object);
    scale.x = drop_scale * scale.x;
    scale.y = scale.z = scale.x;
    NuMtxSetScale(&matrix, &scale);
    switch (OF(u8, object, 0x15c2)) {
    case 0:
      NuMtxSetRotationYInline(&orientation.m00, 0x8000);
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      angle = OF(u16, object, 0x246);
      if (angle != 0) {
        NuMtxRotateYInline(&orientation.m00, angle);
      }
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 1:
      NuMtxSetRotationYInline(&orientation.m00,
                              OF(u16, object, 0x246) + 0x8000);
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 3:
      NuMtxSetRotationYInline(&orientation.m00, 0x8000);
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      angle = OF(u16, object, 0x246);
      if (angle != 0) {
        NuMtxRotateYInline(&orientation.m00, angle);
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 4:
      matrix = OF(numtx_s, object, 0x1098);
      NuMtxPreScale(&matrix, &scale);
      NuMtxPreRotateY(&matrix, 0x8000);
      NuMtxTranslate(&matrix, &position);
      break;
    case 5:
      matrix = OF(numtx_s, object, 0x1098);
      NuMtxPreScale(&matrix, &scale);
      NuMtxPreRotateY(&matrix, 0x8000);
      break;
    default:
      NuMtxSetRotationYInline(&orientation.m00,
                              OF(u16, object, 0x246) + 0x8000);
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    }
    if (OF(i16, object, 0x1304) != 0) {
      FUN_00686340(&matrix, OF(i16, object, 0x1304));
    }
    if (OF(i16, object, 0x1306) != 0) {
      NuMtxPreRotateX(&matrix, OF(i16, object, 0x1306));
    }
    if (OF(i16, object, 0x1308) != 0) {
      NuMtxPreRotateY(&matrix, OF(i16, object, 0x1308));
    }
    FUN_004021b2(object, &matrix);
    if (OF(u8, object, 0x15c2) != 4 &&
        (OF(u8, object, 0x9db) == 0x23 || OF(u8, object, 0x9db) == 0x24)) {
      offset = OF(f32, OF(char *, object, 0x54), 0x3c) *
               OF(f32, OF(char *, object, 0x54), 0x30) * 7.5;
      if (OF(u8, object, 0x9db) == 0x23) {
        offset = (1.0f - drop_scale) * offset;
      } else {
        offset = -((1.0f - drop_scale) * offset);
      }
      FUN_006928c0(&displacement, &v001, &orientation);
      NuVecScale(&displacement, &displacement, offset);
      NuVecAdd((nuvec_s *)&matrix.m30, (nuvec_s *)&matrix.m30, &displacement);
    }
    OF(numtx_s, object, 0xb8) = matrix;
    if (scale.x == 0.0f && scale.y == 0.0f && scale.z == 0.0f) {
      OF(u8, object, 0x254) = 0;
      continue;
    }
    if (OF(i32, object, 0x1164) == 1 || OF(i32, object, 0x1164) == 2 ||
        (OF(u16, object, 0x15b0) == g_unk009364fc && g_unk00aca580 != 0)) {
      OF(u32, object, 0x1fc) |= 0x200000;
    }
    OF(u32, object, 0x1f8) ^= 0x800;
    OF(u32, object, 0x1410) &= ~0x200000u;
    OF(u8, object, 0x15c4) = 0;
    if (OF(u8, object, 0x15c3) != 0 && OF(f32, object, 0x1548) != 2000000.0 &&
        OF(f32, object, 0x1550) <
            (f32)OF(u8, OF(char *, WORLD_, 0x12c), 0xdd)) {
      OF(u8, object, 0x15c4) = (u8)MatrixReflection(
          &matrix, OF(u8, object, 0x15c3), OF(f32, object, 0x1548),
          OF(f32, OF(char *, WORLD_, 0x12c), 0xd0), &reflected);
      OF(numtx_s, object, 0x138) = reflected;
    }
    if (OF(u8, object, 0x257) == 0 && OF(f32, object, 0x21c) != 2000000.0 &&
        (OF(u32, object, 0x1f8) & 0x40) != 0 &&
        OF(i32, OF(char *, OF(char *, object, 0x54), 0x24), 0x174) == 0) {
      NuMtxCopyInline(&shadow.m00, &g_unk00969630.m00);
      NuMtxRotateYInline(&shadow.m00, OF(u16, object, 0x246) + 0x8000);
      if (OF(u16, object, 0x15a0) != 0) {
        NuMtxRotateZInline(&shadow.m00, OF(u16, object, 0x15a0));
      }
      if (OF(u16, object, 0x159e) != 0) {
        NuMtxRotateXInline(&shadow.m00, OF(u16, object, 0x159e));
      }
      shadow.m30 = OF(f32, object, 0x5c);
      OF(u32, object, 0x1410) |= 0x200000;
      shadow.m31 = OF(f32, object, 0x21c) + (f64)0.005f;
      shadow.m32 = OF(f32, object, 0x64);
      OF(numtx_s, object, 0xf8) = shadow;
    }
  }
  return 0;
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

// FUNCTION: LEGOBATMAN 0x0042a990
static void FUN_0042a990(i32 locator, Unk42a990Mtx *override_matrix,
                         Unk42a990Obj *obj, i32 ci, Unk42a990Mtx *joints,
                         i32 a4, i32 reflect, i32 a6, i32 a7) {
  i16 model_index;
  char *model;
  Unk42a990Mtx matrix;
  Unk42a990Mtx reflected;
  Unk42a990Mtx *reflection;
  if (override_matrix == 0 &&
      (locator == -1 || *(i32 *)(obj->f50 + locator * 4 + 0x14) == 0)) {
    return;
  }
  model_index = ((Unk42a990CharSys *)apicharsys)->f1c[ci];
  if (model_index == -1) {
    return;
  }
  model = ((Unk42a990CharSys *)apicharsys)->f18 + model_index * 0x6c;
  if (override_matrix != 0) {
    matrix = *override_matrix;
  } else {
    matrix = joints[locator];
  }
  if (reflect != 0 && obj->f15c4 != 0 && obj->f1548 != 2000000.0 &&
      MatrixReflection(&matrix, obj->f15c3, obj->f1548, WORLD->f12c->fd0,
                       &reflected) != 0) {
    reflection = &reflected;
  } else {
    reflection = 0;
  }
  FUN_00401c58(model, a6, &matrix, 0, reflection, a4, 0, a7, 0);
}

// FUNCTION: LEGOBATMAN 0x0042aaf0
void FUN_0042aaf0(Unk42a990Obj *obj, i32 a2, i32 locator, Unk42a990Mtx *a4,
                  i32 a5, Unk42a990Mtx *mtx, i32 a7, i32 a8) {
  FUN_0042a990(locator, mtx, obj, a2, a4, a5, a7, a8, -1);
}

// STUB: LEGOBATMAN 0x0042ab30
void FUN_0042ab30(Unk42a990Obj *obj, i32 a2, i32 a3) {
  FUN_0042a990(-1, 0, obj, 0, 0, 0, 0, 0, 0);
}

typedef void (*PostAnimateFn)(char *);
struct Unk42cbd0Locators {
  u32 unknown_0 : 5;
  u32 locators_updated : 1;
};

// GLOBAL: LEGOBATMAN 0x00a94770
extern i32 drawcharactermodel_locatorsupdated;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00964bc4
extern f32 ForceGlowTime;
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 SetUnk0095e230(i32 value);
u8 FUN_00401c58(void *model, void *anim, void *matrix, void *secondary,
                void *tertiary, void *locators, void *object, u32 mask,
                i32 extra);
void FUN_00401bae(void *position, f32 radius, i32 model, f32 alpha,
                  void *object);
void FUN_00641da0(void *object);
void FUN_0042ad10(void *object);

// FUNCTION: LEGOBATMAN 0x0042cbd0
extern "C" void DrawGameObjectsDraw(i32 pass) {
  char *object;
  i32 index;
  u8 drawn;
  void *model;
  PostAnimateFn post_animate;
  EnableShadowMapRendering(0);
  SetUnk0095e230(0);
  object = Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, object += 0x1648) {
    if ((OF(u32, object, 0x1f8) & 0x800) != 0) {
      if (OF(char *, object, 0x1158) != 0 && OF(u8, object, 0x9db) == 0x3b) {
        OF(u8, object, 0x254) = OF(u8, OF(char *, object, 0x1158), 0x254);
      }
      continue;
    }
    model = OF(void *, object, 0x50);
    drawn = FUN_00401c58(
        model, object + 8, object + 0xb8,
        (OF(u32, object, 0x1410) & 0x200000) != 0 ? object + 0xf8 : 0,
        OF(u8, object, 0x15c4) != 0 ? object + 0x138 : 0, object + 0xb98,
        object, OF(u32, object, 0x1584), 0);
    OF(u8, object, 0x254) = drawn;
    ((Unk42cbd0Locators *)(object + 0x1310))->locators_updated =
        drawcharactermodel_locatorsupdated;
    if (drawn != 0) {
      FUN_0042ad10(object);
    } else if (((OF(u32, object, 0x130c) & 0x400) != 0 ||
                OF(u8, object, 0x9db) == 8) &&
               OF(f32, object, 0xb6c) > 0.0f && OF(f32, object, 0xb78) > 0.0f &&
               OF(u8, OF(char *, WORLD_, 0x2b04),
                  OF(i16, object, 0xb80) * 16 + 0xe) != 0 &&
               (OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) &
                0x400) == 0) {
      FUN_00401bae(object + 0xb58, OF(f32, object, 0xb78),
                   OF(i16, object, 0xb80),
                   OF(f32, object, 0xb6c) / ForceGlowTime, object);
    }
    if (OF(u32, object, 0x15f0) != 0) {
      FUN_00641da0(object);
    }
    OF(u8, object, 0x258) = 1;
    if (OF(u8, object, 0x254) != 0) {
      OF(u32, object, 0x1410) |= 0x400000;
    }
    if (Paused == 0 &&
        (post_animate = OF(PostAnimateFn, OF(char *, object, 0x54), 0x20)) !=
            0) {
      post_animate(object);
    }
  }
  ResetShadowMapRendering();
  SetUnk0095e230(1);
}
