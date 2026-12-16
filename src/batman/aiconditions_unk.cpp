// batman/, file unknown: AI script Condition_* parsers
// (0x0044da30..0x00452120).

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

static i32 AtOnce_maxAttackers = 1;

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
  i16 model_id;                          // 0x0
  i16 count;                             // 0x2
} APICHARACTERMODELLIST;

extern struct apicharactermodellist_s *CurrentStoryCList;

struct UnkAIArea {
  u8 pad[0x10];
  NUVEC position;
  f32 half_width;
  f32 height;
  f32 half_depth;
  i16 rotation;
};
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

extern "C++" i32 Unk_0065c4c0(char *obj);

// STUB: LEGOBATMAN 0x00443cb0
static i32 FUN_00443cb0(char *obj) {
  if (obj != NULL && *(f32 *)(obj + 0x127c) > 0.0f && Unk_0065c4c0(obj) != 0) {
    return 1;
  }
  return 0;
}

struct AiMaskEntry {
  u32 cur0;
  u32 cur1;
  u32 src0;
  u32 src1;
  char pad10[0x28 - 0x10];
};
struct AiMaskGroup {
  char pad0[0x12];
  u16 count;
  char pad14[0x80 - 0x14];
  AiMaskEntry *entries;
};
struct AiMaskList {
  u8 count;
  AiMaskGroup **groups;
};
struct AiMaskOwner {
  char pad0[0x21c];
  AiMaskList *list;
};
extern u32 g_aiMask;

struct AiAlertObj {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    struct {
      char pad0[0x13c];
      u32 flags;
    } *p;
  } *p54;
  char pad58[0x1f8 - 0x58];
  u32 flags1f8;
  u32 flags1fc;
};
extern f32 g_alertConstA;
extern f32 g_alertConstB;
extern nuvec_s g_unk009c5fc8;
extern AiAlertObj *g_alertObjA;
extern f32 g_unk009c5ffc;
extern nuvec_s g_alertPosB;
extern AiAlertObj *g_alertObjB;
extern f32 g_alertTimerB;

struct Unk443cf0Obj {
  struct Inner {
    char pad0[0x140c];
    u32 f140c;
    char pad1410[0x1464 - 0x1410];
    f32 f1464;
    char pad1468[4];
    f32 f146c;
  };
  struct Mid {
    char pad0[0x24];
    struct {
      char pad0[0x14c];
      u32 f14c;
    } *p24;
  };
  Inner *p0;
  char pad4[0x54 - 4];
  Mid *p54;
  char pad58[0x1f8 - 0x58];
  u32 f1f8;
  u32 f1fc;
  char pad200[0x234 - 0x200];
  f32 f234;
  char pad238[0x259 - 0x238];
  u8 f259;
};
struct Unk443cf0World {
  char pad0[0x29d0];
  struct {
    u32 a;
    u32 b;
    u64 mask;
  } *f29d0;
};
extern i32 party_under_cover;
extern f32 g_unk00850fb4;

// FUNCTION: LEGOBATMAN 0x00443cf0
i32 FUN_00443cf0(Unk443cf0Obj *a, Unk443cf0Obj *b, f32 dist, u64 mask, f32 dx,
                 f32 dz) {
  if (party_under_cover != 0 && !(a->p54->p24->f14c & 0x400) &&
      !(b->p54->p24->f14c & 0x400) && !(a->p0->f140c & 0x80000000) &&
      !(b->p0->f140c & 0x80000000) &&
      (!(a->f1f8 & 0x400) || !(b->f1f8 & 0x400))) {
    return 0;
  }
  if (((1ULL << b->f259) & mask) != 0)
    return 1;
  if ((((u64 *)((Unk443cf0World *)g_unk00960894)->f29d0)[a->f259 + 1] &
       (1ULL << b->f259)) == 0)
    return 0;
  if (a->f1fc & 0x800)
    return 1;
  f32 dot = a->p0->f1464 * dx + a->p0->f146c * dz;
  if (dot >= 0.0f)
    return 1;
  if (dist < a->f234 && (b->p0->f140c & 0x8000))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00443e60
void AiSetAlert(AiAlertObj *obj, nuvec_s *pos, int flag) {
  if (obj != 0) {
    if (!(obj->flags1fc & 1) || !(obj->flags1fc & 0x1000) ||
        (obj->p54->p->flags & 0x8000)) {
      return;
    }
    if (flag != 0) {
      g_alertObjB = obj;
      g_alertPosB = *pos;
      g_alertTimerB = g_alertConstB;
    }
    if (obj->flags1f8 & 5) {
      return;
    }
  }
  g_alertObjA = obj;
  g_unk009c5fc8 = *pos;
  g_unk009c5ffc = g_alertConstA;
}

struct Ai445Entry {
  char pad0[0xe];
  u8 b0e;
};
struct Ai445Obj {
  char pad0[0x190];
  f32 x190;
  f32 y194;
  f32 z198;
  char pad19c[0x246 - 0x19c];
  u16 u246;
  char pad248[0x3a4 - 0x248];
  f32 x3a4;
  f32 y3a8;
  f32 z3ac;
  char pad3b0[0x3ec - 0x3b0];
  i32 f3ec;
  u8 f3f0;
  char pad3f1[0x15d0 - 0x3f1];
  Ai445Entry *p15d0;
};
struct Ai445World {
  char pad0[0x4784];
  void *tbl;
};
extern "C++" void GameObjectSetCanUse(Ai445Obj *obj, void *target, u8 action,
                                      u8 b, f32 time);
extern "C++" Ai445Entry *FUN_005e2220(void *t, Ai445Obj *p, i32 id, u8 a, u8 b,
                                      void *cb);
extern "C++" i32 FUN_005e22c0(Ai445Obj *p, u8 v);

// STUB: LEGOBATMAN 0x00445f00
i32 FUN_00445f00(Ai445Obj *o) {
  GameObjectSetCanUse(o, 0, 6, 0, 1.0f);
  NUVEC d;
  d.x = o->x3a4 - o->x190;
  d.y = 0.0f;
  d.z = o->z3ac - o->z198;
  f32 mag = NuVecMag(&d);
  if (o->p15d0 != 0) {
    i32 r = FUN_005e22c0(o, 2);
    if (r == 0) {
      o->p15d0 = 0;
    }
  }
  if (o->p15d0 == 0) {
    o->p15d0 = FUN_005e2220(((Ai445World *)g_unk00960894)->tbl, o, o->f3ec,
                            o->f3f0, 2, 0);
  }
  i32 c;
  if (o->p15d0 != 0 && o->p15d0->b0e != 0) {
    c = o->f3f0;
  } else {
    c = o->f3f0 == 0;
  }
  NUVEC v;
  v.x = c ? mag : -mag;
  v.y = 0.0f;
  v.z = 0.0f;
  NUVEC r;
  NuVecRotateY(&r, &v, o->u246);
  o->x3a4 = r.x + o->x190;
  o->y3a8 = o->y194;
  o->z3ac = r.z + o->z198;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00446710
void AiApplyMask(AiMaskOwner *owner) {
  AiMaskList *list = owner->list;
  if (list == 0) {
    return;
  }
  for (i32 i = 0; i < list->count; i++) {
    AiMaskGroup *g = list->groups[i];
    for (i32 j = 0; j < g->count; j++) {
      AiMaskEntry *e = &g->entries[j];
      e->cur0 = e->src0;
      if (g_aiMask != 0) {
        e->cur0 = ~g_aiMask & e->src0;
      }
      u32 v = e->src1;
      e->cur1 = v;
      if (g_aiMask != 0) {
        e->cur1 = ~g_aiMask & v;
      }
    }
    list = owner->list;
  }
}

struct Unk4467c0Obj {
  char pad0[0x5c];
  NUVEC pos;
  char pad68[0x1f8 - 0x68];
  u32 f1f8;
  u32 f1fc;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x278 - 0x258];
  u64 mask;
  char pad280[0x1544 - 0x280];
  f32 f1544;
  char pad1548[0x1648 - 0x1548];
};
struct Unk4467c0Area {
  char pad0[0x10];
  NUVEC pos;
  f32 w;
  f32 h;
  f32 d;
  i16 rot;
  u8 flags;
  char pad2b[0x40 - 0x2b];
};
struct Unk4467c0Sub {
  char pad0[0x244];
  Unk4467c0Area *areas;
};
struct Unk4467c0World {
  char pad0[0x2bf8];
  Unk4467c0Sub *sub;
};
struct Unk449f70Obj;
extern struct Unk449f70Obj *g_unk00ab364c;
extern i32 HIGHGAMEOBJECT;
extern Unk4467c0World *WORLD;

// STUB: LEGOBATMAN 0x004467c0
void FUN_004467c0(Unk4467c0Area *area) {
  i32 idx = area - WORLD->sub->areas;
  area->flags &= 0xf8;
  Unk4467c0Obj *o = (Unk4467c0Obj *)g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->f1fc & 1) && (o->f1fc & 0x1000)) {
      if (o->b257 != 0 && !(0.0f < o->f1544) && !(o->f1fc & 0x80)) {
        continue;
      }
      NUVEC d;
      NuVecSub(&d, &o->pos, &area->pos);
      NuVecRotateY(&d, &d, -area->rot);
      if (-area->w <= d.x && d.y >= -0.1 && -area->d <= d.z && d.x <= area->w &&
          d.y <= area->h && d.z <= area->d) {
        o->mask |= (u64)1 << idx;
        if (o->f1fc & 0x80) {
          area->flags |= 1;
        }
        if (o->f1f8 & 1) {
          area->flags |= 4;
        } else if (!(o->f1f8 & 4)) {
          area->flags |= 2;
        }
      } else {
        o->mask &= ~((u64)1 << idx);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00446c30
i32 CheckPosAIArea(UnkAIArea *area, NUVEC *position, float tolerance) {
  NUVEC local_position;
  if (area == NULL || position == NULL) {
    return 0;
  }

  NuVecSub(&local_position, position, &area->position);
  NuVecRotateY(&local_position, &local_position, -area->rotation);

  return local_position.x + tolerance >= -area->half_width &&
         local_position.y + tolerance >= -0.1f &&
         local_position.z + tolerance >= -area->half_depth &&
         local_position.x - tolerance <= area->half_width &&
         local_position.y - tolerance <= area->height &&
         local_position.z - tolerance <= area->half_depth;
}

struct CharNameView {
  char pad0[0xc];
  char *name;
  char pad10[0x48 - 0x10];
};
struct CharSysNameView {
  char pad0[0x20];
  CharNameView *chars;
};
extern CharSysNameView *apicharsys;

// FUNCTION: LEGOBATMAN 0x00446d50
char FindStoryCharByName(char *name) {
  if (NuStrICmp(name, "Everyone") == 0) {
    return 0x40;
  }
  if (CurrentStoryCList != NULL) {
    i32 i = 0;
    while (CurrentStoryCList[i].model_id != -1 && i < 0x40) {
      if (NuStrICmp(name,
                    apicharsys->chars[CurrentStoryCList[i].model_id].name) ==
          0) {
        return (char)i;
      }
      i++;
    }
  }
  return -1;
}
// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00447150
extern "C" i32 LevelCharacterGlobalID(u8 index) {
  if (index != 0xff && CurrentStoryCList != NULL) {
    return CurrentStoryCList[index].model_id;
  }
  return -1;
}

struct GameObject_s;
extern GameObject_s *Player[8];

struct UnkPlayerSlotView {
  u8 pad0[0x1416];
  u8 flags1416; // 0x1416
  u8 pad1417[0x15c8 - 0x1417];
  u8 player_index; // 0x15c8
};
struct UnkTargetView {
  u8 pad0[0x24c];
  u8 b24c; // 0x24c
};

extern i32 g_unkac74ec;
void Batman_GameAISysInit(void);

struct CharItemsView {
  char pad0[0x1cc];
  i16 items[5];
};
struct CharItemsEntry {
  char pad0[0x24];
  CharItemsView *data;
  char pad28[0x48 - 0x28];
};
struct CharItemsSys {
  char pad0[0x20];
  CharItemsEntry *chars;
};
extern "C" const char *PlayerItemType_FindFromIx(i32 ix);
extern i32 CHARCOUNT;

// STUB: LEGOBATMAN 0x004471f0
i16 FindCharItemByName(i32 charidx, const char *name) {
  if (NuStrICmp("NONE", name) == 0) {
    return -1;
  }
  if (charidx < CHARCOUNT && name != NULL) {
    i16 i = 0;
    do {
      CharItemsView *d = ((CharItemsSys *)apicharsys)->chars[charidx].data;
      i32 ix = d->items[i];
      if (NuStrICmp(name, PlayerItemType_FindFromIx(ix)) == 0) {
        return i;
      }
      i++;
    } while (i < 5);
  }
  return 0;
}

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);

// FUNCTION: LEGOBATMAN 0x00447740
NUVEC *FUN_00447740(char *ctx, char *obj) {
  if (ctx == NULL || obj == NULL)
    return NULL;
  u8 idx = *(u8 *)(obj + 0x138);
  if (idx == 0xff)
    return NULL;
  if ((*(u32 *)(obj + 0x1f4) & 8) == 0) {
    char *e = *(char **)(ctx + 0x224) + idx * 0xa8;
    u8 b = *(u8 *)(obj + 0x149);
    NUVEC v;
    v.x = (f32)((b + 1) / 2) * *(f32 *)(e + 0x5c);
    if (b & 1)
      v.x = -v.x;
    v.y = 0.0f;
    v.z = (f32) * (u8 *)(obj + 0x14a) * -*(f32 *)(e + 0x60);
    NuVecRotateY(&v, &v, *(i32 *)(e + 0x2c));
    NuVecAdd((NUVEC *)(obj + 0xf8), &v, (NUVEC *)(e + 0x20));
    *(u32 *)(obj + 0x1f4) |= 8;
  }
  return (NUVEC *)(obj + 0xf8);
}

i32 EdFileReadInt();
char EdFileReadChar();
void EdFileRead(void *buf, i32 len);
void *AISysBufferAlloc(VARIPTR *cursor, VARIPTR *end, u32 size);

// FUNCTION: LEGOBATMAN 0x00447850
void FUN_00447850(char *obj, i32 version) {
  char tag[8];
  VARIPTR cursor;
  i32 i, j, k;
  if (version <= 11 && *(u8 **)(obj + 0x21c) != NULL) {
    for (i = 0; i < **(u8 **)(obj + 0x21c); i++) {
      char *ent = (*(char ***)(*(char **)(obj + 0x21c) + 4))[i];
      for (j = 0; j < *(u16 *)(ent + 0x12); j++) {
        i32 *slot = (i32 *)(*(char **)(ent + 0x80) + j * 0x28);
        for (k = 0; k < 2; k++) {
          slot[k] = 0;
          slot[k + 2] = 0;
        }
      }
    }
  }
  i32 len = EdFileReadChar();
  if (len != 0 && len <= 8) {
    EdFileRead(tag, len);
    if (NuStrICmp(tag, "LEGO") == 0) {
      EdFileReadInt();
      *(void **)(obj + 0x1694) =
          AISysBufferAlloc(&cursor, (VARIPTR *)(obj + 4), 4);
    }
  }
}

struct GameObject_s;
struct nuvec_s;
extern "C++" i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32,
                              i32);
extern "C++" u32 Techno_GetFlag25(void *t);
extern "C++" void FUN_00426fd0(void *o);
extern f32 g_851120;
extern f32 g_8510a4;
extern u32 g_ab056c, g_ab0570, g_ab0574;

// STUB: LEGOBATMAN 0x00447990
i32 FUN_00447990(char *ai) {
  char *&o = *(char **)ai;
  if (*(u8 *)(ai + 0x257) == 0 && !(*(u8 *)(*(char **)(ai + 4) + 0x166) & 1) &&
      (*(u32 *)(ai + 0x1fc) & 0x2000) &&
      !(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x400000) &&
      !Techno_GetFlag25(*(void **)ai)) {
    if (*(u8 *)(o + 0x9db) != 0x2b && *(u32 *)(o + 0x1158) == 0 &&
        (*(f32 *)(ai + 0x1d8) > g_851120) && (*(u32 *)(ai + 0x1fc) & 0x2000)) {
      if (!(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x200000)) {
        StartBigJump((GameObject_s *)o, (nuvec_s *)(ai + 0x1cc), 0, g_8510a4,
                     1.0f, 0, 0);
        return 0;
      }
      *(u32 *)(ai + 0x8c) = *(u32 *)(ai + 0x1cc);
      *(u32 *)(ai + 0x90) = *(u32 *)(ai + 0x1d0);
      *(u32 *)(ai + 0x94) = *(u32 *)(ai + 0x1d4);
      *(u32 *)(ai + 0x5c) = *(u32 *)(ai + 0x1cc);
      *(u32 *)(ai + 0x60) = *(u32 *)(ai + 0x1d0);
      *(u32 *)(ai + 0x64) = *(u32 *)(ai + 0x1d4);
      *(u32 *)(ai + 0x68) = g_ab056c;
      *(u32 *)(ai + 0x6c) = g_ab0570;
      *(u32 *)(ai + 0x70) = g_ab0574;
      FUN_00426fd0(o);
      *(f32 *)(ai + 0x1d8) = 0.0f;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00447ce0
void ResetAndInitGameAISys(void) {
  g_unkac74ec = 0;
  Batman_GameAISysInit();
}

struct UnkAIResetView {
  char pad0[0x418];
  u32 f418;
  char pad41c[0x15ca - 0x41c];
  u8 b15ca;
  u8 b15cb;
  char pad15cc[8];
  f32 f15d4;
  u32 f15d8;
};

void FUN_00446e30();
void FUN_00446fd0();
void FUN_00447020();
void FUN_004472a0();
void FUN_00447300();
void FUN_00447330();
void FUN_00447400();
void FUN_004474a0();
void FUN_004474d0();
void FUN_00447500();
void FUN_00447530();
void FUN_00447c50();
void FUN_00401884();
void FUN_0040180c();
void FUN_00401ffa();
void FUN_004012b7();
void FUN_00447180();
struct GameObject_s;
struct AISYS_s;
GameObject_s *GetNamedAPIObject(AISYS_s *, char *);
void FUN_00447b20();
i32 GameAIActionParseSpeed(char *, u8 *);
struct AIACTIONENTRY_s;
struct AICONDITIONENTRY_s;
struct SECURITYDOORTYPE_s;
extern AIACTIONENTRY_s g_unk0093bb98[];
extern AICONDITIONENTRY_s g_unk0093b148[];
extern SECURITYDOORTYPE_s g_unk00937be0[];
extern void *g_unk00ad6948;
extern void *g_unk00ad694c;
extern const f32 g_unk00851af4;
extern f32 g_unk0099e280;
extern u8 g_unk0099e284;
extern u8 g_unk00ad52cc;
extern u8 g_unk00ad52cd;
extern f32 g_unk00ad68d0;
extern f32 g_unk00ad68d4;
extern i32 g_unk00962144;
extern i32 g_unkac74ec;
void RegisterAIScriptActions(AIACTIONENTRY_s *);
void FUN_006a1940(AICONDITIONENTRY_s *);
void FUN_006a6130(u8 (*)(char *));
void FUN_006a6140(void *);
void FUN_006a6150(void *);
void FUN_006a6160(void *);
void FUN_006a6170(void *);
void FUN_006a6180(void *);
void FUN_006a6190(void *);
void FUN_006a61b0(void *);
void FUN_006a61c0(void *);
void FUN_006a61d0(void *);
void FUN_006a61e0(void *);
void FUN_006a61f0(void *);
void FUN_006a6200(void *);
void FUN_006a6230(void *);
void FUN_006a6240(void *);
void FUN_006a6250(void *);
void FUN_006a6260(void *);
void FUN_006a6270(void *);
void FUN_006a6280(void *);
void FUN_006a6290(void *);
void SetUnk00ad695c(i32);
void SetUnk00ad6960(i32);
extern "C" void SetScriptErrorLevel(u32);
void SecurityDoorType_SetTable(SECURITYDOORTYPE_s *);

// FUNCTION: LEGOBATMAN 0x00447d00
void FUN_00447d00() {
  RegisterAIScriptActions(g_unk0093bb98);
  FUN_006a1940(g_unk0093b148);
  FUN_006a6130((u8 (*)(char *))FindStoryCharByName);
  FUN_006a6140((void *)FUN_00446e30);
  FUN_006a6150((void *)FUN_00446fd0);
  FUN_006a6160((void *)FUN_00447020);
  FUN_006a6170((void *)LevelCharacterGlobalID);
  FUN_006a6180((void *)FUN_004472a0);
  FUN_006a6190((void *)FUN_00447300);
  FUN_006a61b0((void *)FUN_00447330);
  FUN_006a61c0((void *)FUN_0040180c);
  FUN_006a61d0((void *)FUN_00447400);
  FUN_006a6260((void *)FUN_004474a0);
  FUN_006a6270((void *)FUN_004474d0);
  FUN_006a6280((void *)FUN_00447500);
  FUN_006a6290((void *)FUN_00447530);
  FUN_006a6200((void *)FUN_00447850);
  FUN_006a6230((void *)GameAIActionParseSpeed);
  FUN_006a6240((void *)FUN_00447990);
  FUN_006a6250((void *)FUN_00447b20);
  FUN_006a61e0((void *)FUN_00447c50);
  FUN_006a61f0((void *)FUN_00401ffa);
  SetUnk00ad695c((i32)GetNamedAPIObject);
  SetUnk00ad6960((i32)FUN_004012b7);
  if (g_unk00962144 != 0) {
    g_unk00ad6948 = (void *)FUN_00447180;
    g_unk00ad694c = (void *)FindCharItemByName;
  }
  g_unk0099e280 = g_unk00851af4;
  g_unk0099e284 = 1;
  g_unk00ad52cc = 0;
  g_unk00ad68d0 = 0.0f;
  g_unk00ad52cd = 0;
  g_unk00ad68d4 = 0.0f;
  SetScriptErrorLevel(1);
  g_unkac74ec = 0;
  FUN_00401884();
  SecurityDoorType_SetTable(g_unk00937be0);
}

// FUNCTION: LEGOBATMAN 0x00447ec0
void UnkAISet(UnkAIResetView *o, u32 a, u32 b, u8 c) {
  o->f15d4 = 0.0f;
  o->f418 = a;
  o->b15ca = c;
  o->b15cb = 0;
  o->f15d8 = b;
}

// FUNCTION: LEGOBATMAN 0x00447f00
void UnkAIReset(UnkAIResetView *o) {
  o->f15d4 = 1.0f;
  o->f418 = 0;
  o->b15ca = 0;
  o->b15cb = 0;
  o->f15d8 = 0;
}

struct NuListHdrView;
struct NuListLnkView;
void NuListAppend(NuListHdrView *list, NuListLnkView *node);
void NuListRemove(NuListHdrView *list, NuListLnkView *node);

struct Unk447f30View {
  i32 count;
  char *items;
  i32 list[4];
};

// STUB: LEGOBATMAN 0x00447f30
void FUN_00447f30(Unk447f30View *o) {
  if (o != NULL) {
    o->list[0] = o->list[1] = 0;
    o->list[2] = o->list[3] = 0;
    memset(o->items, 0, o->count * 0xa8);
    for (i32 i = 0; i < o->count; i++) {
      NuListAppend((NuListHdrView *)o->list,
                   (NuListLnkView *)(o->items + i * 0xa8));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00448390
void FUN_00448390(char *owner, char *node) {
  if (owner != NULL && node != NULL) {
    NuListRemove((NuListHdrView *)(owner + 0x10), (NuListLnkView *)node);
    memset(node, 0, 0xa8);
    NuListAppend((NuListHdrView *)(owner + 8), (NuListLnkView *)node);
  }
}

struct Unk4483e0Special {
  u8 pad0[0x54];
  void **anims;
  void *p58;
};
struct Unk4483e0Anim {
  u8 pad0[0x5c];
  u16 index;
};
extern "C++" void *NuSpecialGetInstAnim(void *sp);
extern "C" float NuAnimEndFrame_0070b990(void *animation_data);
extern float g_unk009c5b50[];

// STUB: LEGOBATMAN 0x004483e0
void FUN_004483e0(char *o, i32 first, i32 last) {
  if (o == NULL) {
    return;
  }
  i32 n = 1;
  switch (*(u8 *)(o + 0xa4)) {
  case 2:
  case 3:
  case 4:
  case 6:
    return;
  case 7:
  case 8:
  case 9:
  case 10:
    break;
  case 11:
  case 0: {
    Unk4483e0Special **sp = (Unk4483e0Special **)(o + 0xc);
    Unk4483e0Anim *anim = (Unk4483e0Anim *)NuSpecialGetInstAnim(sp);
    if (anim != NULL) {
      void *data = (*sp)->anims[anim->index];
      if (data != NULL) {
        n = (i32)NuAnimEndFrame_0070b990(data);
        if (n > 0x400) {
          n = 0x400;
        }
      }
    }
    break;
  }
  case 1:
    n = (i32) * (float *)((char *)(*(Unk4483e0Special **)(o + 0xc))->p58 + 8);
    if (n > 0x400) {
      n = 0x400;
    }
    break;
  case 5:
    n = (i32)g_unk009c5b50[*(i32 *)(o + 0xc)];
    if (n > 0x400) {
      n = 0x400;
    }
    break;
  }
  if (first == -1) {
    first = n;
  } else if (first == -2) {
    first = n - 1;
  }
  if (last == -1) {
    last = n;
  } else if (last == -2) {
    last = n - 1;
  }
  if (first < 1) {
    first = 1;
  }
  if (last > n) {
    last = n;
  }
  last--;
  for (i32 i = first - 1; i <= last; i++) {
    ((u32 *)(o + 0x24))[i / 32] |= 1 << (i % 32);
  }
}

// FUNCTION: LEGOBATMAN 0x004489b0
i32 Unk_IsPlayerSlotTarget(UnkPlayerSlotView *obj, UnkTargetView *target) {
  if (obj == NULL) {
    return 0;
  }
  if ((obj->flags1416 & 1) == 0) {
    return 1;
  }
  if (target != NULL && target->b24c == 0xff) {
    return 1;
  }
  if (obj->player_index == 0xff) {
    return 0;
  }
  return (void *)Player[obj->player_index] == (void *)target;
}

struct Unk448a10Obj {
  char pad0[0x15c8];
  u8 slot;
};
struct Unk448a10Inner {
  char pad0[0x24c];
  i8 group;
};
struct Unk448a10Owner {
  char pad0[0x374];
  Unk448a10Inner *inner;
};
struct Unk448a10Ent {
  Unk448a10Obj *obj;
  i32 extra;
};
struct Unk448a10Row {
  Unk448a10Ent ents[17];
};
extern Unk448a10Row g_unk009c5b68[9];
extern i32 g_unk0093af7c;
extern f32 g_unk0093af80;
extern f32 g_unk0093af84;

// STUB: LEGOBATMAN 0x00448a10
f32 FUN_00448a10(Unk448a10Owner *owner) {
  i32 group = owner->inner->group;
  i32 n = 0;
  i32 row = 0;
  i32 tmp;
  f32 r;
  if ((u32)group <= 8) {
    i32 j = 0;
    Unk448a10Obj *o = g_unk009c5b68[group].ents[0].obj;
    while (o != 0 && j < 17) {
      if ((void *)o == (void *)owner) {
        tmp = row;
        r = (f32)tmp * g_unk0093af80 + g_unk0093af84;
        return r;
      }
      if (o->slot == 0xff) {
        n++;
      }
      if (n >= g_unk0093af7c) {
        row++;
        n = 0;
      }
      j++;
      o = g_unk009c5b68[group].ents[j].obj;
    }
    return g_unk0093af84;
  }
  return 0.75f;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00448af0
void oneAtOnce_SetNumAttackers(i32 attackers) {
  if (attackers < 0) {
    attackers = 0;
  }
  if (attackers > 4) {
    attackers = 4;
  }
  AtOnce_maxAttackers = attackers;
}

static i32 AtOnce_attackersPerRow = 32;

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00448b20
void oneAtOnce_SetAttackersPerRow(i32 attackers) {
  if (attackers < 0) {
    attackers = 0;
  }
  AtOnce_attackersPerRow = attackers;
}

// TCS layout, from saga-pc nu2api/nucore/nulist.h
typedef struct ai_control_slot_s { // size 0xa8
  NULISTLNK links;                 // 0x00
  u8 unknown_08[0xa0];             // 0x08
} AI_CONTROL_SLOT;

// TCS layout, from saga-pc legoapi/ai/core/gameai.h
typedef struct ai_control_system_s { // size 0x18
  i32 capacity;                      // 0x00
  AI_CONTROL_SLOT *controllers;      // 0x04
  NULISTHDR available;               // 0x08
  NULISTHDR active;                  // 0x10
} AI_CONTROL_SYSTEM;

void *AISysBufferAlloc(VARIPTR *cursor, VARIPTR *end, u32 size);

void AIPathCnxControlSysReset(AI_CONTROL_SYSTEM *);

extern f32 g_unk0093af80;

// FUNCTION: LEGOBATMAN 0x00448b40
void UnkSetClampedF32(f32 x) {
  if (x < 0.0f) {
    x = 0.0f;
  }
  g_unk0093af80 = x;
}

extern f32 g_unk0093af84;

// FUNCTION: LEGOBATMAN 0x00448b80
void UnkSetClampedF32B(f32 x) {
  if (x < 0.0f) {
    x = 0.0f;
  }
  g_unk0093af84 = x;
}

struct Unk449f70Inner {
  char pad0[0x13c];
  u8 f13c;
  char pad13d[0x1d8 - 0x13d];
  u16 f1d8;
};

struct Unk449f70Mid {
  char pad0[0x24];
  Unk449f70Inner *inner;
};

struct Unk449f70Obj {
  char pad0[0x54];
  Unk449f70Mid *mid;
  char pad58[0x1f8 - 0x58];
  u32 f1f8;
  u8 f1fc;
  char pad1fd[0x3c8 - 0x1fd];
  u8 f3c8;
  char pad3c9[0x1648 - 0x3c9];
};

extern i32 HIGHGAMEOBJECT;
extern Unk449f70Obj *g_unk00ab364c;

// FUNCTION: LEGOBATMAN 0x00449f70
i32 FUN_00449f70() {
  i32 sum = 0;
  Unk449f70Obj *o = g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->f1fc & 1) && (o->f1f8 & 0x400) && o->f3c8 != 0xff &&
        (o->mid->inner->f13c & 0x40) == 0) {
      sum += o->mid->inner->f1d8;
    }
  }
  return sum;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x0044c4d0
void *AIPathCnxControlSysCreate(VARIPTR *buffer, VARIPTR *end, i32 count) {
  AI_CONTROL_SYSTEM *system =
      (AI_CONTROL_SYSTEM *)AISysBufferAlloc(buffer, end, sizeof(*system));
  if (system != NULL) {
    memset(system, 0, sizeof(*system));
    system->controllers = (AI_CONTROL_SLOT *)AISysBufferAlloc(
        buffer, end, (u32)count * sizeof(AI_CONTROL_SLOT));
    if (system->controllers != NULL) {
      system->capacity = count;
      AIPathCnxControlSysReset(system);
    }
  }
  return system;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0044c560
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00443ba0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00443c60
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00443c80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0044c580
static f32 NuFdiv(f32 a, f32 b);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 NuAtan2D(f32 dx, f32 dy);
i32 NuAngSub(i32 a, i32 b);

// 0x44-byte AI locators (AISYS_s +0x234).
struct AILocator44_s {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x44 - 0x1c];
};

// FUNCTION: LEGOBATMAN 0x00447370
i32 GameAIActionParseSpeed(char *str, u8 *out) {
  if (!NuStrICmp(str, "RUN")) {
    *out = 0;
    return 1;
  }
  if (!NuStrICmp(str, "WALK")) {
    *out = 1;
    return 1;
  }
  if (!NuStrICmp(str, "TIPTOE")) {
    *out = 2;
    return 1;
  }
  return 0;
}

struct GetNamedAICreature_s {
  char name[0xa8];
};

struct GetNamedAISys_s {
  u8 pad0[0x224];
  GetNamedAICreature_s *creatures; // 0x224
};

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

int sprintf(char *buf, const char *fmt, ...);

// from saga gameapi/ai/aisys/aisys.cpp
// STUB: LEGOBATMAN 0x00447560
// logic right; orig funnels every found path into one /GS epilogue (with a
// degenerate "test eax; jne +0"), ours duplicates epilogues; params land in
// swapped registers.
GameObject_s *GetNamedAPIObject(AISYS_s *sys, char *name) {
  GetNamedAISys_s *system = (GetNamedAISys_s *)sys;
  if (system != NULL) {
    for (i32 index = 0; index < HIGHGAMEOBJECT; ++index) {
      if ((Obj[index].flags1fc & 1) == 0)
        continue;

      if ((Obj[index].flags1f8 & 0x400) != 0 && Obj[index].b3c8 != 0xff) {
        GetNamedAICreature_s *creature = &system->creatures[Obj[index].b3c8];
        if (creature != NULL && NuStrICmp(creature->name, name) == 0) {
          GameObject_s *result = &Obj[index];
          if (result == NULL)
            break;
          return result;
        }
      }
      if (NuStrICmp(Obj[index].p54->file, name) == 0) {
        GameObject_s *result = &Obj[index];
        if (result == NULL)
          break;
        return result;
      }
    }
  }

  GameObject_s *obj;
  if (NuStrICmp(name, "player") == 0) {
    obj = player;
  } else if (NuStrICmp(name, "player_2") == 0) {
    obj = Player[0] == player ? Player[1] : Player[0];
  } else {
    for (i32 index = 0; index < 8; ++index) {
      if (Player[index] == NULL)
        continue;
      char player_name[64];
      sprintf(player_name, "Player%d", index);
      if (NuStrICmp(player_name, name) == 0) {
        obj = Player[index];
        goto found;
      }
    }
    return NULL;
  }
found:
  return obj != NULL ? obj : NULL;
}

struct LEVELSCRIPTPROCESS_s {
  char name[0x10];           // 0x00
  u8 processor[0xdc - 0x10]; // 0x10, AISCRIPTPROCESS
};

void AISysSetLevelPath(AISYS_s *sys, void *path);
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a,
                       i32 b);
void AIScriptProcessorInit(AISYS_s *sys, void *ai, void *process, void *a,
                           char *name, void *c, i32 d, void *script,
                           void *state);
void LevelScriptReStoreProgress(WORLDINFO_s *world,
                                LEVELSCRIPTPROCESS_s *process);
void AISysResetPathCnxs(AISYS_s *sys);
void AIPathCnxControlSysReset(void *sys);
void AIPathCnxHelperSysReset(WORLDINFO_s *world, void *sys);
void InitAICreatures(AISYS_s *sys);
void ResetAICreatures(AISYS_s *sys);
void GizmoSysUnk005bd480(GIZMOSYS_s *gizmo_sys, void *p, WORLDINFO_s *world);

// GLOBAL: LEGOBATMAN 0x0093b104
extern i32 g_unk0093b104;
// GLOBAL: LEGOBATMAN 0x0093b108
extern i32 g_unk0093b108;

// AIProcessor gizmo callbacks (RegisterGizmo 0x449e50, prefix "ai_"): one
// gizmo per level script processor.

typedef struct AIPROCESSORGIZMO_s {
  u8 pad0[0x60];
  u32 b0 : 1;
  u32 disabled : 1; // 0x60 bit 1
} AIPROCESSORGIZMO;

// GLOBAL: LEGOBATMAN 0x0093b0a8
extern char AIProcessor_OutputName[];

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);

// FUNCTION: LEGOBATMAN 0x00449ba0
static i32 AIProcessor_GetMaxGizmos(void *world) { return 0x20; }

// STUB: LEGOBATMAN 0x00449bb0
// esi/edi swapped between the loop counter and the process pointer.
static void AIProcessor_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id,
                                  void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 i;
  LEVELSCRIPTPROCESS_s *process = (LEVELSCRIPTPROCESS_s *)world->processors;
  if (process != NULL) {
    for (i = 0; i < world->processor_count; i++, process++)
      AddGizmo(gizmo_sys, type_id, NULL, process);
  }
}

char *AIProcessor_GetGizmoName(GIZMO_s *gizmo);

// FUNCTION: LEGOBATMAN 0x00449dd0
static i32 AIProcessor_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL)
    return !((AIPROCESSORGIZMO *)gizmo->object)->disabled;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00449e00
static i32 AIProcessor_GetNumOutputs(GIZMO_s *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x00449e10
char *AIProcessor_GetOutputName(GIZMO_s *gizmo, i32 output) {
  return AIProcessor_OutputName;
}

// FUNCTION: LEGOBATMAN 0x00449e20
void AIProcessor_Activate(GIZMO_s *gizmo, i32 active) {
  if (gizmo != NULL && gizmo->object != NULL)
    ((AIPROCESSORGIZMO *)gizmo->object)->disabled = active == 0;
}

// FUNCTION: LEGOBATMAN 0x00449e50
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x009c6130
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.progress_size = 0;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = NULL;
  addtype.fns.clear_progress_fn = NULL;
  addtype.fns.store_progress_fn = NULL;
  addtype.fns.reset_fn = NULL;
  addtype.fns.reserve_buffer_space_fn = NULL;
  addtype.fns.load_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  addtype.name = "AIProcessor";
  addtype.prefix = "ai_";
  addtype.fns.get_max_gizmos_fn = AIProcessor_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = AIProcessor_AddGizmos;
  addtype.fns.get_gizmo_name_fn = AIProcessor_GetGizmoName;
  addtype.fns.get_output_fn = AIProcessor_GetOutput;
  addtype.fns.get_output_name_fn = AIProcessor_GetOutputName;
  addtype.fns.get_num_outputs_fn = AIProcessor_GetNumOutputs;
  addtype.fns.activate_fn = AIProcessor_Activate;
  return &addtype;
}

// from saga legoapi/items/objects/gameobjects.cpp
// FUNCTION: LEGOBATMAN 0x0044bf50
void GameAISysReset(AISYS_s *system) {
  if (system == NULL)
    return;

  AISysSetLevelPath(system, NULL);

  g_unk00960894->processor_count = 0;
  for (i32 script_index = 0; script_index < 32; ++script_index) {
    char script_name[32];
    if (script_index != 0)
      sprintf(script_name, "Level%d", script_index);
    else
      sprintf(script_name, "Level");

    if (AIScriptFind(g_unk00960894->aiSys2bf8, script_name, 0, 1, 0) == NULL)
      continue;

    AIScriptProcessorInit(system, NULL,
                          ((LEVELSCRIPTPROCESS_s *)g_unk00960894
                               ->processors)[g_unk00960894->processor_count]
                              .processor,
                          NULL, script_name, NULL, 0, NULL, NULL);
    NuStrCpy(((LEVELSCRIPTPROCESS_s *)
                  g_unk00960894->processors)[g_unk00960894->processor_count]
                 .name,
             script_name);
    LevelScriptReStoreProgress(
        g_unk00960894, &((LEVELSCRIPTPROCESS_s *)g_unk00960894
                             ->processors)[g_unk00960894->processor_count]);
    ++g_unk00960894->processor_count;
  }

  AISysResetPathCnxs(system);
  AIPathCnxControlSysReset(g_unk00960894->ai_path_cnx_control_sys);
  AIPathCnxHelperSysReset(g_unk00960894, g_unk00960894->ai_path_cnx_helper_sys);
  InitAICreatures(system);
  ResetAICreatures(system);
  if (g_unk00960894->processor_count != 0)
    GizmoSysUnk005bd480(g_unk00960894->gizmoSys2b0c, g_unk00960894->p2b10,
                        g_unk00960894);
  g_unk0093b108 = g_unk0093b104 = -1;
}

f32 NuVecDistSqr(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern "C" f32 NuFsqrt(f32 f);
void NuVecScale(nuvec_s *v, nuvec_s *v0, f32 k);
i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center,
                        f32 radius_squared, f32 *distance_squared);

// FUNCTION: LEGOBATMAN 0x0044c930
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name) {
  Unk_AIPacketObj *api;
  if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name)))
    return api->obj;
  return 0;
}

// STUB: LEGOBATMAN 0x0044c960
// close: opponent load is hoisted above the flags early-out in orig, and the
// target-distance/length locals land in swapped stack slots
i32 PartyMemberInWay(GameObject_s *object, GameObject_s *opponent) {
  nuvec_s difference, direction;
  f32 length;
  f32 target_distance;
  if (object->flags1f8 & 5)
    return 0;
  target_distance = NuVecDistSqr(&opponent->v80, &object->v80, &difference);
  length = NuFsqrt(target_distance);
  NuVecScale(&direction, &difference, length != 0.0f ? 1.0f / length : 0.0f);
  for (i32 index = 0; index < 8; index++) {
    GameObject_s *member = Player[index];
    if (member == 0 || !(member->flags1fc & 1) ||
        !(member->flags1fc & 0x1000) || member == object || member == opponent)
      continue;
    if (NuVecDistSqr(&object->v80, &member->v80, &difference) <
        target_distance) {
      member = Player[index];
      f32 radius = 0.125f + member->radius;
      if (LineIntersectSphere(&object->v80, &direction, &member->v80,
                              radius * radius, 0))
        return 1;
    }
  }
  return 0;
}

struct Unk44cf80A {
  char pad0[0x10];
  char f10;
  char pad11[3];
  u8 *f14;
};
struct Unk44cf80B {
  char pad0[0x234];
  char *f234;
};

i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);
extern const f32 g_unk00851344;
struct AILOCATOR {
  char pad0[0x10];
  nuvec_s position;
};

// STUB: LEGOBATMAN 0x0044cd40
AILOCATOR *LocalGetNearestLocator(AILOCATOR **locators, i32 count,
                                  f32 clip_radius, nuvec_s *position,
                                  f32 max_distance, i32 outside_camera,
                                  f32 max_delta_y, f32 min_delta_y) {
  f32 nearest_distance;
  i32 candidates[64];
  i32 candidate_count;
  i32 i;
  i32 nearest;
  AILOCATOR *result = NULL;
  nuvec_s delta;
  f32 distance;
  nearest = -1;
  candidate_count = 0;
  if (max_distance == 1000000000.0) {
    nearest_distance = g_unk00851344;
  } else {
    nearest_distance = max_distance * max_distance;
  }
  if (count > 64) {
    count = 64;
  }
  for (i = 0; i < count; ++i) {
    if (locators[i] != NULL) {
      if (outside_camera != 0) {
        if (NuCameraClipTestSphere(&locators[i]->position, 0.0f,
                                   &numtx_identity) == 0) {
          candidates[candidate_count++] = i;
        }
      } else if (clip_radius > 0.0f) {
        if (NuCameraClipTestSphere(&locators[i]->position, clip_radius,
                                   &numtx_identity) != 0) {
          candidates[candidate_count++] = i;
        }
      } else {
        candidates[candidate_count++] = i;
      }
    }
  }
  if (candidate_count != 0) {
    for (i = 0; i < candidate_count; ++i) {
      distance =
          NuVecDistSqr(position, &locators[candidates[i]]->position, &delta);
      if ((min_delta_y == 1000000000.0 || !(delta.y < min_delta_y)) &&
          (max_delta_y == 1000000000.0 || !(delta.y > max_delta_y)) &&
          distance < nearest_distance) {
        nearest_distance = distance;
        nearest = i;
      }
    }
    if (nearest != -1) {
      result = locators[candidates[nearest]];
      locators[candidates[nearest]] = NULL;
    }
  }
  return result;
}

// STUB: LEGOBATMAN 0x0044cf80
static char *Unk44cf80(Unk44cf80A *a, Unk44cf80B *b) {
  if (a && a->f10) {
    u32 i = *a->f14;
    return b->f234 + i * 0x44;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0044da30
i32 Condition_BeenHitByInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
  if (!str || !sys)
    return 0;
  i32 result = 0;
  if (!NuStrICmp(str, "PLAYER"))
    result = 4;
  else if (!NuStrICmp(str, "AI"))
    result = 2;
  else if (!NuStrICmp(str, "BADDY"))
    result = 0x10;
  else if (!NuStrICmp(str, "GOODY"))
    result = 8;
  else if (!NuStrICmp(str, "NEUTRAL"))
    result = 0x20;
  return result;
}

// AISYS_s is opaque here; only player_1 is evidenced.
struct AISysPlayer1_s {
  u8 pad0[0x1698];
  GameObject_s *player_1; // 0x1698
  GameObject_s *player_2; // 0x169c
};

i32 ObjHitObj_Flags(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0044db10
f32 Condition_BeenHitBy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj = packet->pd0->obj;
  if (obj != NULL && (obj->flags140c & 1) && obj->last_attacker != NULL &&
      ((i32)data & ObjHitObj_Flags(obj->last_attacker)) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044db60
void *Condition_BeenHitByNamedObjInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script) {
  return name != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, name)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044db90
f32 Condition_BeenHitByNamedObj(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj = packet->pd0->obj;
  if (obj != NULL && data != NULL && (obj->flags140c & 1) &&
      obj->last_attacker != NULL && obj->last_attacker == data)
    return 1.0f;
  return 0.0f;
}

// The packet's owner is the object itself (GameObject_s view of pd0).
#define OWNER(packet) ((GameObject_s *)(packet)->pd0)

// FUNCTION: LEGOBATMAN 0x0044dbe0
f32 Condition_IAmAGoody(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  if (packet == NULL || packet->pd0 == NULL)
    return 0.0f;
  if (OWNER(packet)->flags1f8 & 5)
    return 0.0f;
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dc10
f32 Condition_IAmABaddy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL &&
      (OWNER(packet)->flags1f8 & 0x10001) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dc40
f32 Condition_IAmANeutral(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL &&
      (OWNER(packet)->flags1f8 & 4) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dc70
f32 Condition_IAmAGoodieBaddie(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL &&
      (OWNER(packet)->flags1f8 & 0x10000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dca0
void *Condition_EitherPlayerIsInit(AISYS_s *sys, char *arg,
                                   AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044dcd0
f32 Condition_EitherPlayerIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (sys != NULL && argument != NULL &&
      (((AISysPlayer1_s *)sys)->player_1 == argument ||
       ((AISysPlayer1_s *)sys)->player_2 == argument))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dd00
f32 Condition_Player1Is(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (sys != NULL && argument != NULL &&
      ((AISysPlayer1_s *)sys)->player_1 == argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dd30
f32 Condition_Player2Is(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (sys != NULL && argument != NULL &&
      ((AISysPlayer1_s *)sys)->player_2 == argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dd60
f32 Condition_IAmPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    if (player == Player[0]) {
      if (packet->pd0->obj == Player[1])
        return 1.0f;
    } else if (player == Player[1]) {
      if (packet->pd0->obj == Player[0])
        return 1.0f;
    }
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0093e144
extern i32 force_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

struct GIZFORCE_s {
  u8 pad0[0xa0];
  u32 runtime_flags; // 0xa0
};

i32 GizForce_GameObjUsingForce(GameObject_s *object, GIZFORCE_s *force);

// FUNCTION: LEGOBATMAN 0x0044ddc0
void *Condition_UsingForceInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, force_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044de00
f32 Condition_UsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (GizForce_GameObjUsingForce(packet->pd0->obj, (GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044de30
f32 Condition_PlayerUsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (GizForce_GameObjUsingForce(player, (GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044de60
f32 Condition_EitherPlayerUsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  GIZFORCE_s *force = (GIZFORCE_s *)argument;
  if (GizForce_GameObjUsingForce(player, force) != 0)
    return 1.0f;
  if (GizForce_GameObjUsingForce(player2, force) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044deb0
void *Condition_OnForcePlatformInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, force_gizmotype_id, name);
  if (gizmo != NULL) {
    GIZFORCE_s *force = *(GIZFORCE_s **)gizmo;
    if (force != NULL && (force->runtime_flags & 0x100) != 0)
      return force;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e190
f32 Condition_ForceBeingUsed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  GIZFORCE_s *force = (GIZFORCE_s *)argument;
  // 0x3c: current user.
  if (force != NULL && ((force->runtime_flags & 0x200000) != 0 ||
                        ((void **)force)[0x3c / 4] != 0))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e1c0
f32 Condition_PlayerDeflectingPart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  // 0x1140: the part being deflected.
  if (player != NULL && ((void **)player)[0x1140 / 4] != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f390
f32 Condition_Colliding(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  // 0x1f0: 64-bit mask of objects being collided with.
  if (packet != NULL && packet->pd0 != NULL &&
      *(unsigned __int64 *)((char *)packet->pd0 + 0x1f0) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f400
f32 Condition_XPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  if (object != NULL)
    return object->v80.x;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f440
f32 Condition_YPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  if (object != NULL)
    return object->v80.y;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f480
f32 Condition_ZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  if (object != NULL)
    return object->v80.z;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f4c0
f32 Condition_PlayerXPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (player != NULL)
    return player->v80.x;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f4e0
f32 Condition_PlayerYPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (player != NULL)
    return player->v80.y;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f500
f32 Condition_PlayerZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (player != NULL)
    return player->v80.z;
  return 0.0f;
}

int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x0044f520
void *Condition_IsSetAliveInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  if (arg != NULL) {
    if (NuStrICmp(arg, "myset") == 0)
      return (void *)-1;
    i32 set = NuAToI(arg);
    if (set >= 1 && set <= 16)
      return (void *)set;
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x009c5b58
extern u8 aicreature_sets_alive[16];

// FUNCTION: LEGOBATMAN 0x0044f570
f32 Condition_IsSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  i32 set = (i32)argument;
  if (set == -1)
    set = ((u8 *)process)[0xb4];
  if (set != 0 && aicreature_sets_alive[set - 1] != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f5a0
f32 Condition_NumInSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  i32 set = (i32)argument;
  if (set == -1)
    set = ((u8 *)process)[0xb4];
  if (set != 0)
    return aicreature_sets_alive[set - 1];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f5e0
f32 Condition_Context(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    return packet->pd0->obj->b9db;
  return -1.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f8c0
f32 Condition_InContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      packet->pd0->obj->b9db == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f900
f32 Condition_OpponentContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj != NULL &&
      packet->pe4->obj->b9db == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f940
f32 Condition_EitherPlayerInContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  if (player != NULL && player->b9db == (i32)argument)
    return 1.0f;
  if (player2 != NULL && player2->b9db == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f9e0
f32 Condition_InLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL &&
      (i8)OWNER(packet)->b24f == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fa10
f32 Condition_OpponentInLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL &&
      (i8)((GameObject_s *)packet->pe4)->b24f == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fa80
f32 Condition_OnDynamicGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->pd0 == NULL ||
        (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  if (object->b9db == 0x46 || object->b9db == 0x6b || object->b9db == 0x6c) {
    u8 *grapple = (u8 *)object->techno;
    if (grapple != NULL && grapple[0x1c] != 0)
      return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0095fc30
extern i32 g_unk0095fc30;
// GLOBAL: LEGOBATMAN 0x00961394
extern i32 g_unk00961394;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;

// FUNCTION: LEGOBATMAN 0x0044fae0
void *Condition_OnGrappleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  if (name != NULL && sys != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk0095fc30, name);
    if (gizmo != NULL)
      return *(void **)gizmo;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044fb30
f32 Condition_OnGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    if (object->b9db == 0x46 || object->b9db == 0x6b || object->b9db == 0x6c) {
      void *grapple = object->techno;
      if (grapple != NULL && (argument == NULL || argument == grapple))
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fb90
void *Condition_EitherPlayerOnLedgeInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script) {
  if (name != NULL && sys != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk00961394, name);
    if (gizmo != NULL)
      return *(void **)gizmo;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044fbe0
f32 Condition_EitherPlayerOnLedge(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *object = Player[i];
      if (object != NULL && (object->flags1fc & 0x1000) && object->b257 == 0 &&
          object->b9db == g_unk0096048c) {
        void *ledge = object->techno;
        if (ledge != NULL && (argument == NULL || argument == ledge))
          return 1.0f;
      }
    }
  }
  return 0.0f;
}
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
void *AIPathFindLocatorSet(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x0044d1d0
f32 Condition_GlynTest(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *data) {
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d1e0
f32 Condition_Debug(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d1f0
f32 Condition_Active(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char *str, void *data) {
  // 0x13e: the packet's reset mode.
  if (packet != NULL && ((u8 *)packet)[0x13e] == 2)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d2d0
f32 Condition_PrefersBrawling(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    u32 flags = OWNER(packet)->p54->model_flags;
    if (flags & 0x80000000)
      return 1.0f;
    if (!(flags & 0x80))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d300
f32 Condition_LocatorExist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (g_unk00960894->aiSys2bf8 != NULL && str != NULL &&
      AIPathFindLocator(g_unk00960894->aiSys2bf8, str) != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d340
f32 Condition_LocatorSetExist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  if (g_unk00960894->aiSys2bf8 != NULL && str != NULL &&
      AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, str) != NULL)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 gizspecial_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x0044d380
void *Condition_ObstacleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, obstacle_gizmotype_id,
                         name);
}

// FUNCTION: LEGOBATMAN 0x0044d3b0
void *Condition_GizSpecialInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, gizspecial_gizmotype_id,
                         name);
}

// FUNCTION: LEGOBATMAN 0x0044d3e0
f32 Condition_ObstacleAtStart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 1, 1) == 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d420
f32 Condition_ObstacleAtEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 0, 1) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d460
void *Condition_ObstaclePlayingInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, obstacle_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

struct GIZOBSTACLE_s {
  u8 pad0[0x34];
  u8 *anim;                        // 0x34, byte 0x0a bit 0: playing
  GameObject_s *triggering_object; // 0x38
  u8 pad3c[0xc8 - 0x3c];
  u32 runtime_flags; // 0xc8
};

// FUNCTION: LEGOBATMAN 0x0044d4a0
f32 Condition_ObstaclePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
  if (obstacle != NULL && (obstacle->runtime_flags & 1) &&
      (obstacle->runtime_flags & 2) && (obstacle->anim[0xa] & 1))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d4d0
f32 Condition_ObstacleLockedShut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if ((((GIZOBSTACLE_s *)argument)->runtime_flags & 0x4000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d4f0
f32 Condition_ObstacleLockedOpen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if ((((GIZOBSTACLE_s *)argument)->runtime_flags & 0x2000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d510
void *Condition_ObstacleOpenedByPlayerInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, obstacle_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044d550
f32 Condition_ObstacleOpenedByPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
  if (obstacle != NULL && player != NULL &&
      obstacle->triggering_object == player)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d580
f32 Condition_ObstacleOpenedByEitherPlayer(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *argument) {
  GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
  if (obstacle != NULL) {
    if (player != NULL && obstacle->triggering_object == player)
      return 1.0f;
    if (player2 != NULL && obstacle->triggering_object == player2)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d5c0
void *Condition_ForceInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, force_gizmotype_id, name);
}

// FUNCTION: LEGOBATMAN 0x0044d5f0
f32 Condition_ForceAtStart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 1, 1) == 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d630
f32 Condition_ForceAtEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 0, 1) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d670
void *Condition_IsVisibleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name;
}

i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
i32 NuSpecialExistsFn(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x0044d680
f32 Condition_IsVisible(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  nuhspecial_s special = {0};
  NuSpecialFind(g_unk00960894->scn140, &special, (char *)argument, 1);
  if (NuSpecialExistsFn(&special) != 0)
    return (f32)NuSpecialGetVisibilityFn(&special);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d700
f32 Condition_MySet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char *str, void *data) {
  return (f32)((u8 *)process)[0xb4];
}

// FUNCTION: LEGOBATMAN 0x0044d720
void *Condition_ForcePushingInit(AISYS_s *system, char *name,
                                 AISCRIPT_s *script) {
  return name != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(system, name)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044d750
f32 Condition_ForcePushing(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL ||
        (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  if (object->b9db == 0x1b)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x0044d7a0
void *Condition_TurretAliveInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, turret_gizmotype_id, name);
  if (gizmo != NULL) {
    void *turret = *(void **)gizmo;
    if (turret != NULL)
      return turret;
  }
  return NULL;
}

struct GIZTURRET_s {
  u8 pad0[0x13a];
  u16 flags; // 0x13a, bits 4-5: dead
};

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOBATMAN 0x0044d7e0
f32 Condition_TurretAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  GIZTURRET_s *turret = (GIZTURRET_s *)argument;
  u16 flags;
  if (turret != NULL) {
    memcpy(&flags, &turret->flags, sizeof(flags));
    if ((flags & 0x30) == 0) {
      return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d800
f32 Condition_IAmAPartyCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && OWNER(packet)->b24c != -1)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 g_unk0096052c;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;

// FUNCTION: LEGOBATMAN 0x0044f620
i32 Condition_InContextInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  if (NuStrICmp(name, "DEACTIVATED") == 0)
    return 0x17;
  if (NuStrICmp(name, "FORCEDBACK") == 0)
    return 0x22;
  if (NuStrICmp(name, "GRAB") == 0)
    return 0x38;
  if (NuStrICmp(name, "EAT") == 0)
    return 0x3f;
  if (NuStrICmp(name, "FORCEPUSHED") == 0)
    return 0x1c;
  if (NuStrICmp(name, "FORCEPUSH") == 0)
    return 0x1b;
  if (NuStrICmp(name, "GETIN") == 0)
    return 0x3c;
  if (NuStrICmp(name, "BALLOONING") == 0)
    return 0x5d;
  if (NuStrICmp(name, "STUNNED") == 0)
    return 0x5a;
  if (NuStrICmp(name, "FLOAT") == 0)
    return 0x4b;
  if (NuStrICmp(name, "GRAPPLE") == 0)
    return 0x46;
  if (NuStrICmp(name, "GRAPPLEBATARANG") == 0)
    return 0x6b;
  if (NuStrICmp(name, "GRAPPLECATCH") == 0)
    return 0x6c;
  if (NuStrICmp(name, "BIGJUMP") == 0)
    return 0x1f;
  if (NuStrICmp(name, "FLOAT") == 0)
    return 0x4b;
  if (NuStrICmp(name, "SHOOT") == 0)
    return 0xa;
  if (NuStrICmp(name, "LEDGE") == 0)
    return 0x5b;
  if (NuStrICmp(name, "ZAP") == 0)
    return 0x16;
  if (NuStrICmp(name, "ElectricZap") == 0)
    return 0x7b;
  if (NuStrICmp(name, "SpecialMove_Victim") == 0)
    return g_unk0096052c;
  if (NuStrICmp(name, "SpecialMove_Attacker") == 0)
    return g_unk00960528;
  return 0x7c;
}
// FUNCTION: LEGOBATMAN 0x0044f980
i32 Condition_InLayerInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
  if (!NuStrICmp(str, "WATER"))
    return 1;
  if (!NuStrICmp(str, "MUDKILL") || !NuStrICmp(str, "HAZARD"))
    return 6;
  return 0;
}

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOBATMAN 0x00451980
i32 Condition_SideInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
  if (str != NULL) {
    if (NuStrICmp(str, "baddy") == 0 || NuStrICmp(str, "baddie") == 0)
      return -1;
    if (NuStrICmp(str, "goody") == 0 || NuStrICmp(str, "goodie") == 0)
      return 1;
    if (NuStrICmp(str, "goodybaddy") == 0 ||
        NuStrICmp(str, "goodiebaddie") == 0)
      return 2;
  }
  return 0;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00451da0
f32 Condition_OpponentToPlayerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL &&
      sys != NULL && ((AISysPlayer1_s *)sys)->player_1 != NULL) {
    nuvec_s difference;
    return NuVecDist(&((AISysPlayer1_s *)sys)->player_1->position,
                     &packet->pe4->pos5c, &difference);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00451e10
f32 Condition_OpponentPathPosRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  AISCRIPTPROCESS_s *ai;
  if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL &&
      (ai = packet->pe4->ai) != NULL) {
    nuvec_s difference;
    return NuVecDist(&packet->pd0->pos5c, (nuvec_s *)((char *)ai + 0x174),
                     &difference);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00451e70
f32 Condition_OpponentRangeY(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pe4 != NULL)
    return NuFabs(packet->pe4->pos5c.y - packet->pd0->pos5c.y);
  return 1.0e9f;
}

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
i32 GizmoGetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo);
void *FlowBoxFindByName(void *flow, char *name);

// FUNCTION: LEGOBATMAN 0x00451ec0
void *Condition_GizmoOutputInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name != NULL ? GizmoFindByName(g_unk00960894->gizmoSys2b0c, -1, name)
                      : NULL;
}

// FUNCTION: LEGOBATMAN 0x00451f00
f32 Condition_GizmoOutput0(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                    (GIZMO_s *)argument, 0, 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451f50
f32 Condition_GizmoOutput1(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                    (GIZMO_s *)argument, 1, 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451fa0
f32 Condition_GizmoOutput2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                    (GIZMO_s *)argument, 2, 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451ff0
f32 Condition_GizmoOutput3(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                    (GIZMO_s *)argument, 3, 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452040
void *Condition_GizmoVisibilityInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return name != NULL ? GizmoFindByName(g_unk00960894->gizmoSys2b0c, -1, name)
                      : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452080
f32 Condition_GizmoVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)GizmoGetVisibility(g_unk00960894->gizmoSys2b0c,
                                   (GIZMO_s *)argument);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004520c0
void *Condition_FlowBoxCompleteInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return name != NULL ? FlowBoxFindByName(g_unk00960894->p2b10, name) : NULL;
}

struct FLOWBOX_s {
  u8 pad0[0xa];
  u8 state_flags_low; // 0x0a
};

// FUNCTION: LEGOBATMAN 0x004520f0
f32 Condition_FlowBoxComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  FLOWBOX_s *box = (FLOWBOX_s *)argument;
  if (box != NULL)
    return (box->state_flags_low & 2) != 0 ? 1.0 : 0.0;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452120
i32 Condition_AngleAboutMyLocatorToPlayerInit(AISYS_s *sys, char *str,
                                              AISCRIPT_s *script) {
  if (str) {
    if (!NuStrICmp(str, "player1"))
      return 0;
    if (!NuStrICmp(str, "player2"))
      return 1;
    if (!NuStrICmp(str, "nearest"))
      return 2;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00452190
f32 Condition_AngleAboutMyLocatorToPlayer(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
#define MY_LOCATOR ((AILocator44_s *)process->locator)
  if (MY_LOCATOR != NULL && packet != NULL && packet->pd0 != NULL) {
    GameObject_s *target;
    if ((i32)data == -1)
      target = player;
    else if ((i32)data == 0)
      target = Player[0];
    else if ((i32)data == 1)
      target = Player[1];
    else if ((i32)data == 2) {
      target = player;
      if (player2 != NULL &&
          NuVecDistSqr(&player2->position, &OWNER(packet)->position, NULL) <
              NuVecDistSqr(&player->position, &OWNER(packet)->position, NULL))
        target = player2;
    } else
      return 0.0f;
    if (target != NULL) {
      i32 object_angle =
          NuAtan2D(OWNER(packet)->position.x - MY_LOCATOR->pos.x,
                   OWNER(packet)->position.z - MY_LOCATOR->pos.z);
      i32 player_angle = NuAtan2D(target->position.x - MY_LOCATOR->pos.x,
                                  target->position.z - MY_LOCATOR->pos.z);
      return NuAngSub(player_angle, object_angle) * 0.005493164f;
    }
  }
  return 0.0f;
#undef MY_LOCATOR
}

// FUNCTION: LEGOBATMAN 0x00452340
f32 Condition_AnimSpeedMul(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    return packet->pd0->obj->anim_speed_mul;
  return 1.0f;
}

void *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);
i32 GizmoPickup_BeenTurnedOn(void *pickup);

// FUNCTION: LEGOBATMAN 0x00452370
void *Condition_PickupBeenTurnedOnInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  return name != NULL ? GizmoPickup_FindByName(g_unk00960894, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x004523a0
f32 Condition_PickupBeenTurnedOn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (argument != NULL)
    return (f32)GizmoPickup_BeenTurnedOn(argument);
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009ccb00
extern i32 radios_playing;

// FUNCTION: LEGOBATMAN 0x004523d0
f32 Condition_CanHearRadio(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (radios_playing != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004523f0
f32 Condition_BeingTowed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && (packet->pd0->obj->flags1414 & 0x1000) != 0)
    return 1.0f;
  return 0.0f;
}

// Only the fields the conditions read are evidenced.
struct GAMESAVE_s {
  u8 pad0[0xb];
  u8 music_enabled; // 0x0b
  u8 pad0c[0x77d0 - 0xc];
  struct {
    u8 pad0[0xb];
    u8 area_complete; // 0x0b
  } area_save[1];     // 0x77d0, 12 bytes each
};

// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *g_unk009c59cc;

// FUNCTION: LEGOBATMAN 0x00452420
f32 Condition_MusicOn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *data) {
  if (g_unk009c59cc->music_enabled != 0)
    return 1.0f;
  return 0.0f;
}

void *CharIDFromName(char *name);
void *APICharacterLoaded(i32 id);

// FUNCTION: LEGOBATMAN 0x00452440
void *Condition_CharacterLoadedInit(AISYS_s *sys, char *argument,
                                    AISCRIPT_s *script) {
  return argument != NULL ? CharIDFromName(argument) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452460
f32 Condition_CharacterLoaded(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if ((i32)argument > -1 && APICharacterLoaded((i32)argument) != NULL)
    return 1.0f;
  return 0.0f;
}

void *Area_FindByName(char *name, void *unk);

// FUNCTION: LEGOBATMAN 0x00452530
void *Condition_AreaCompleteInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name != NULL ? Area_FindByName(name, NULL) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452550
f32 Condition_AreaComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  AREADATA_s *area = (AREADATA_s *)argument;
  if (area != NULL && g_unk009c59cc->area_save[area->index].area_complete == 1)
    return 1.0f;
  return 0.0f;
}

// Fields of the AI process embedded at GameObject_s 0x290 (+0xe4 opponent,
// +0xe8 opponent metric) and the 0x480 flag word.
struct GameObjectAIView_s {
  u8 pad0[0x374];
  Unk_AIPacketObj *opponent; // 0x374
  f32 opponent_metric;       // 0x378
  u8 pad37c[0x480 - 0x37c];
  u32 flags480; // 0x480
};

// GLOBAL: LEGOBATMAN 0x00936468
extern i16 id_BAT;

// FUNCTION: LEGOBATMAN 0x00452590
f32 Condition_ShouldAttackOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObjectAIView_s *object = (GameObjectAIView_s *)packet->pd0->obj;
    if (object->opponent != NULL && object->opponent->obj != NULL &&
        (object->flags480 & 0x800) != 0 && object->opponent_metric < 1.0f &&
        object->opponent->obj->type15b0 == id_BAT)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452600
f32 Condition_InSwamp(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      packet->pd0->obj->b24f == 9)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452640
f32 Condition_InSameTriggerAreaAsNearestPlayer(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *data) {
  f32 distance = 1.0e9f;
  GameObject_s *nearest = NULL;
  if (packet != NULL && packet->pd0 != NULL) {
    if (player != NULL) {
      distance =
          NuVecXZDistSqr(&player->position, &OWNER(packet)->position, NULL);
      nearest = player;
    }
    if (player2 != NULL &&
        NuVecXZDistSqr(&player2->position, &OWNER(packet)->position, NULL) <
            distance)
      nearest = player2;
    if (nearest != NULL && (OWNER(packet)->area_mask & nearest->area_mask) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452730
f32 Condition_NetworkGameOnGoing(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  return 0;
}

char *NuStrIStr(char *str, const char *sub);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void *GizmoBlowUpTypeFind005dbcb0(char *name, WORLDINFO_s *world);

// FUNCTION: LEGOBATMAN 0x00452740
void *Condition_EitherPlayerSuperCarryingInit(AISYS_s *sys, char *name,
                                              AISCRIPT_s *script) {
  char *type;
  if (name != NULL && (type = NuStrIStr(name, "type=")) != NULL)
    return GizmoBlowUpTypeFind005dbcb0(type + 5, WorldInfo_CurrentlyActive());
  return NULL;
}

void *SuperCarry_CarryingType(GameObject_s *object, void *type);
i32 SuperCarry_Carrying(GameObject_s *object);

// GLOBAL: LEGOBATMAN 0x00960500
extern i32 g_unk00960500;

// FUNCTION: LEGOBATMAN 0x00452790
f32 Condition_EitherPlayerSuperCarrying(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  for (i32 i = 0; i < 2; i++) {
    if (Player[i] != NULL && (Player[i]->flags1fc & 0x80) &&
        (data != NULL ? (i32)SuperCarry_CarryingType(Player[i], data)
                      : SuperCarry_Carrying(Player[i])) != 0 &&
        g_unk00960500 != -1 && Player[i]->b9d9 != g_unk00960500)
      return 1.0f;
  }
  return 0.0f;
}

// STUB: LEGOBATMAN 0x00452820
// close: orig keeps a 0.0 result on the x87 stack across the checks and
// fcom-s it against 0x98c; ours spills or reloads.
f32 Condition_IsContextAnimationFinished(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    return packet->pd0->obj->f98c <= 0.0f;
  return 0.0f;
}

f32 *ContextAnimFrame0059b3c0(void *anim, i32 context, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00452860
f32 Condition_ContextAnimationFrame(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObject_s *object = packet->pd0->obj;
    f32 *frame =
        ContextAnimFrame0059b3c0((char *)object + 8, object->s9d0, 1, 0);
    if (frame != NULL)
      return *frame;
  }
  return 0.0f;
}

i32 RideObject_On00663df0(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x004528b0
f32 Condition_OnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      RideObject_On00663df0(packet->pd0->obj) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004528f0
f32 Condition_AnyPartyOnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && RideObject_On00663df0(Player[i]) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009ccafd
extern u8 g_unk009ccafd;

// FUNCTION: LEGOBATMAN 0x00452930
f32 Condition_NumberOfActiveSwords(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  return g_unk009ccafd;
}

i16 PlayerItemType_FindIndex005ee0f0(char *name);
void *PlayerItemType_Get005ee1a0(i32 index);

// FUNCTION: LEGOBATMAN 0x00452950
void *Condition_IsCarryingPlayerItemInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script) {
  if (name != NULL) {
    i32 index = PlayerItemType_FindIndex005ee0f0(name);
    if (index != -1)
      return PlayerItemType_Get005ee1a0(index);
  }
  return NULL;
}

// STUB: LEGOBATMAN 0x00452980
// close: register choice only (obj in eax, lea esi vs mov esi; add).
f32 Condition_IsCarryingPlayerItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    // 0xb18: list of carried player items, item type at node + 8.
    NULISTHDR *items;
    NULISTLNK *node =
        NuListGetHead(items = (NULISTHDR *)((char *)packet->pd0->obj + 0xb18));
    while (node != NULL) {
      if (data == NULL || data == ((void **)node)[2])
        return 1.0f;
      node = NuListGetNext(items, node);
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004529f0
f32 Condition_IAmWoozy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      (packet->pd0->obj->flags1418 & 0x20000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452a30
f32 Condition_ImAGirl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    return (f32)((packet->pd0->obj->flags1414 >> 14) & 1);
  return 0.0f;
}

struct AIPATHNODE_s {
  u8 pad0[0x10];
  u8 index; // 0x10
  u8 pad11[0x5c - 0x11];
};

struct AIPATHSET_s {
  u8 pad0[0x7c];
  AIPATHNODE_s *nodes; // 0x7c
  u8 pad80[4];
  i8 **reachable; // 0x84, [from][to] != -1 when a route exists
};

struct AIPATHFIND_s {
  u8 pad0[8];
  AIPATHSET_s *set; // 0x08
};

// AISYS_s is opaque here; only the path finder is evidenced.
struct AISysPathFind_s {
  u8 pad0[0x21c];
  AIPATHFIND_s *pathfind; // 0x21c
};

AIPATHNODE_s *AIPathFindNode(AISYS_s *sys, AIPATHSET_s *set, char *name);

// FUNCTION: LEGOBATMAN 0x00452a80
void *Condition_CanGetToNodeInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  AIPATHNODE_s *node;
  if (sys != NULL && ((AISysPathFind_s *)sys)->pathfind != NULL &&
      ((AISysPathFind_s *)sys)->pathfind->set != NULL &&
      (node = AIPathFindNode(sys, ((AISysPathFind_s *)sys)->pathfind->set,
                             name)) != NULL)
    return (void *)(node - ((AISysPathFind_s *)sys)->pathfind->set->nodes);
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x00452af0
f32 Condition_CanGetToNode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  i32 target = (i32)data;
  if (target >= 0 && packet != NULL && packet->path_node != NULL &&
      packet->path_set == ((AISysPathFind_s *)sys)->pathfind->set) {
    i32 from = packet->path_node->index;
    if (target == from)
      return 1.0f;
    if (packet->path_set->reachable[from][target] != -1)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452b60
f32 Condition_PlayerCanGetToNode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  // The object's AI packet sits at 0x290.
#define PLAYER_PACKET ((AIPACKET_s *)((char *)player + 0x290))
  i32 target = (i32)data;
  if (target >= 0 && player != NULL && PLAYER_PACKET->path_node != NULL &&
      PLAYER_PACKET->path_set == ((AISysPathFind_s *)sys)->pathfind->set) {
    if (target == PLAYER_PACKET->path_node->index)
      return 1.0f;
    if (PLAYER_PACKET->path_set
            ->reachable[PLAYER_PACKET->path_node->index][target] != -1)
      return 1.0f;
  }
  return 0.0f;
#undef PLAYER_PACKET
}

// FUNCTION: LEGOBATMAN 0x00452bd0
f32 Condition_GotCnxCapability(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && data != NULL &&
      (packet->cnx_capabilities & (u32)data) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452c70
f32 Condition_HasAbility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (obj != NULL) {
      if (!NuStrICmp(str, "Hazard") &&
          (obj->p54->p24->flags13c & 0x4000000) != 0)
        return 1.0f;
      if (!NuStrICmp(str, "Security") &&
          (obj->p54->p24->flags13c & 0x2000000) != 0)
        return 1.0f;
      if (!NuStrICmp(str, "HighJump") &&
          (obj->p54->p24->flags13c & 0x400000) != 0)
        return 1.0f;
      if (!NuStrICmp(str, "Glide") && (obj->p54->p24->flags144 & 0x40000) != 0)
        return 1.0f;
    }
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009c5fc8
extern nuvec_s g_unk009c5fc8; // alert position
// GLOBAL: LEGOBATMAN 0x009c5ffc
extern f32 g_unk009c5ffc; // alert timer

// FUNCTION: LEGOBATMAN 0x00452d70
f32 Condition_AlertRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  f32 range = 1.0e9f;
  if (packet != NULL && packet->pd0 != NULL && sys != NULL &&
      g_unk009c5ffc > 0.0f)
    range = NuVecDist(&g_unk009c5fc8, &packet->pd0->pos5c, NULL);
  return range;
}

void *AIPathFindLocatorSet(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00452de0
void *Condition_LocatorSetIsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name != NULL ? AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, name)
                      : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452e10
f32 Condition_LocatorSetIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  // 0xac: the process's current locator set.
  if (data != NULL && ((void **)process)[0xac / 4] == data)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452e80
f32 Condition_OpponentInSpecialMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj->b9db == 0x30)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452eb0
f32 Condition_IAmInSpecialMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (obj->b9db == 0x30 || obj->b9db == 0x74)
      return 1.0f;
  }
  return 0.0f;
}

extern nuvec_s v001;

// FUNCTION: LEGOBATMAN 0x00452ee0
f32 Condition_OpponentAngle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pe4 != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    GameObject_s *opponent = packet->pe4->obj;
    nuvec_s v[2]; // facing, to opponent: two named locals swap frame slots
    NuVecRotateY(&v[0], &v001, obj->u246);
    NuVecSub(&v[1], &opponent->v80, &obj->v80);
    v[1].y = 0.0f;
    NuVecNorm(&v[1], &v[1]);
    return NuVecDot(&v[0], &v[1]);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452f90
f32 Condition_OpponentIsAVehicle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj != NULL &&
      (packet->pe4->character->model_flags & 0x2000) != 0)
    return 1.0f;
  return 0.0f;
}

void *AISysFindArea(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00452fd0
void *Condition_NeutralInTriggerAreaInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

struct AIAREA_s {
  u8 pad0[0x38];
  struct AIAreaOwner_s *owner; // 0x38
  u8 pad3c[0x40 - 0x3c];
};

struct AIAreaOwner_s {
  u8 pad0[0x244];
  AIAREA_s *areas; // 0x244
};

// STUB: LEGOBATMAN 0x00452ff0
// close: orig copies data through eax into ebp and keeps the object count in
// ebx; ours allocates edi/ebp the other way round.
f32 Condition_NeutralInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  // 0xa4: the process's current trigger area.
  AIAREA_s *area;
  if (data == NULL)
    area = ((AIAREA_s **)process)[0xa4 / 4];
  else
    area = (AIAREA_s *)data;
  if (area != NULL) {
    for (i32 index = 0; index < HIGHGAMEOBJECT; index++) {
      GameObject_s *obj = &Obj[index];
      if ((obj->flags1fc & 1) && (obj->flags1fc & 0x1000) && obj->b257 == 0 &&
          !(obj->flags1fc & 0x80) && (obj->flags1f8 & 4) &&
          (obj->area_mask & (1 << (area - area->owner->areas))) != 0)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fc70
f32 Condition_Player2Active(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  if (player2 != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fc90
void *Condition_NumBaddiesInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044fca0
f32 Condition_NumBaddies(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  i32 count = 0;
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
        (object->flags1f8 & 1))
      ++count;
  }
  return (f32)count;
}

// FUNCTION: LEGOBATMAN 0x0044fd00
void *Condition_NumForceObjectsInit(AISYS_s *system, char *name,
                                    AISCRIPT_s *script) {
  i32 flags = 0;
  if (name != NULL && system != NULL) {
    if (NuStrIStr(name, "throwable") != NULL)
      flags = 1;
    if (NuStrIStr(name, "inrange") != NULL)
      flags |= 2;
  }
  return (void *)flags;
}

struct LEVELDATA_s {
  u8 pad0[0x40];
  char name[0x22]; // 0x40
  i16 idx;         // 0x62
  u8 pad64[0x150 - 0x64];
};

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca898
extern LEVELDATA_s *LastLData;

// FUNCTION: LEGOBATMAN 0x0044fd70
void *Condition_BeenToLevelInit(AISYS_s *system, char *arg,
                                AISCRIPT_s *script) {
  if (arg != NULL && system != NULL && g_unk00960894->area != NULL) {
    for (i32 area_level = 0; area_level < g_unk00960894->area->level_count;
         ++area_level) {
      if (NuStrICmp(arg,
                    LDataList[g_unk00960894->area->levels[area_level]].name) ==
          0)
        return (void *)area_level;
    }
  }
  return (void *)-1;
}

// GLOBAL: LEGOBATMAN 0x009ca958
extern u8 *LevelProgressData;

// FUNCTION: LEGOBATMAN 0x0044fe20
f32 Condition_BeenToLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *void_arg) {
  i32 area_level = (i32)void_arg;
  if (area_level != -1)
    return (f32)(*(u32 *)(LevelProgressData + area_level * 0x2e90 + 0x2800) &
                 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fe70
void *Condition_LastLevelInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
  if (name != NULL && system != NULL && g_unk00960894->area != NULL) {
    for (i32 index = 0; index < LEVELCOUNT; ++index) {
      if (NuStrICmp(name, LDataList[index].name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044fef0
f32 Condition_LastLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (LastLData != NULL && LastLData->idx == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOBATMAN 0x0044ff10
void *Condition_MessageInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
  void *message = NULL;
  if (name != NULL && system != NULL && gizaimessagesys != NULL) {
    message = CheckGizAIMessage(gizaimessagesys, name, NULL);
  }
  return message;
}

// FUNCTION: LEGOBATMAN 0x0044ff50
f32 Condition_Message(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return ((f32 *)argument)[0x28 / 4];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ff70
void *Condition_ScriptParamInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  if (name != NULL) {
    for (i32 index = 0; index < 4; ++index) {
      if (script->params[index].name != NULL &&
          NuStrICmp(script->params[index].name, name) == 0)
        return (void *)index;
    }
    return (void *)NuAToI(name);
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044ffd0
f32 Condition_ScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  i32 index = (i32)argument;
  if (index >= 0)
    return process->params[index];
  return 0.0f;
}

i32 NuSpecialExistsFn(nuhspecial_s *special);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x0044fff0
void *Condition_AnimationFinishedInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script) {
  nuhspecial_s special;
  NuSpecialFind(g_unk00960894->scn140, &special, name, 1);
  return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special)
                                          : NULL;
}

float NuAnimEndFrameOld(void *data);

// FUNCTION: LEGOBATMAN 0x00450050
f32 Condition_AnimationFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  nuinstanim_s *animation = (nuinstanim_s *)argument;
  if (animation != NULL && !(animation->flags50 & 1)) {
    void *data =
        g_unk00960894->scn140->instance_animation_data[animation->anim_ix];
    if (data != NULL && animation->ltime >= NuAnimEndFrameOld(data))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004500c0
void *Condition_RigidAnimFrameInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  nuhspecial_s special;
  NuSpecialFind(g_unk00960894->scn140, &special, name, 1);
  return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special)
                                          : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450120
f32 Condition_RigidAnimFrame(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  nuinstanim_s *animation = (nuinstanim_s *)argument;
  if (animation != NULL)
    return animation->ltime;
  return 1.0f;
}

void *CutScene_Find(void *cutscene_sys, char *name);
i32 instNuGCutSceneIsFinished(void *instance);

struct CUTINFO_s {
  u8 pad0[4];
  u8 *instance; // 0x04, byte 0x88 bit 1: started
};

// FUNCTION: LEGOBATMAN 0x00450140
void *Condition_CutSceneStartedInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return CutScene_Find(g_unk00960894->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x00450170
f32 Condition_CutSceneStarted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  CUTINFO_s *cut = (CUTINFO_s *)argument;
  if (cut != NULL && cut->instance != NULL && (cut->instance[0x88] & 2) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004501a0
void *Condition_CutSceneFinishedInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  return CutScene_Find(g_unk00960894->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x004501d0
f32 Condition_CutSceneFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  CUTINFO_s *cut = (CUTINFO_s *)argument;
  if (cut != NULL && cut->instance != NULL &&
      instNuGCutSceneIsFinished(cut->instance) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450200
void *Condition_CutSceneExistsInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  return CutScene_Find(g_unk00960894->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x00450230
f32 Condition_CutSceneExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450240
void *Condition_CutScenePlayingInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return CutScene_Find(g_unk00960894->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x00450270
f32 Condition_CutScenePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  return 0.0f;
}

struct SOCK184_s {
  u8 pad0[0x184];
};

struct SOCKSYS_s {
  SOCK184_s *sock; // 0x00
};

void *FindSock(SOCKSYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00450280
void *Condition_PlayerInSockInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return FindSock(g_unk00960894->sock_sys, name);
}

// FUNCTION: LEGOBATMAN 0x004502b0
f32 Condition_PlayerInSock(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && g_unk00960894->sock_sys != NULL &&
      &g_unk00960894->sock_sys->sock[player->sock_id] == argument)
    return 1.0f;
  return 0.0f;
}

f32 MidDistanceFromSockStart(struct SOCKSYS_s *sys, u8 *pos);

// FUNCTION: LEGOBATMAN 0x00450300
f32 Condition_SockDistanceToPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && player != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (player->sock_id != -1 && player->sock_id == obj->sock_id)
      return MidDistanceFromSockStart(g_unk00960894->sock_sys,
                                      &player->sock_pos870) -
             MidDistanceFromSockStart(g_unk00960894->sock_sys,
                                      &obj->sock_pos870);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004503b0
f32 Condition_SockDistanceToOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    GameObject_s *opponent = packet->pe4->obj;
    if (obj != NULL && opponent != NULL && opponent->sock_id != -1 &&
        opponent->sock_id == obj->sock_id)
      return MidDistanceFromSockStart(g_unk00960894->sock_sys,
                                      &opponent->sock_pos870) -
             MidDistanceFromSockStart(g_unk00960894->sock_sys,
                                      &obj->sock_pos870);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450470
f32 Condition_SockXDistanceToPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  nuvec_s player_offset;
  nuvec_s object_offset;
  if (packet != NULL && packet->pd0 != NULL && player != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (player->sock_id != -1 && player->sock_id == obj->sock_id) {
      NuVecSub(&player_offset, &player->position, &player->sock_mid);
      NuVecRotateY(&player_offset, &player_offset, -player->sock_mid_rot_y);
      NuVecSub(&object_offset, &obj->position, &obj->sock_mid);
      NuVecRotateY(&object_offset, &object_offset, -obj->sock_mid_rot_y);
      return player_offset.x - object_offset.x;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450560
f32 Condition_PlayerDistanceAlongSock(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data) {
  if (player != NULL)
    return player->sock_distance;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450580
f32 Condition_FurthestPlayerDistanceAlongSock(AISYS_s *sys,
                                              AISCRIPTPROCESS_s *process,
                                              AIPACKET_s *packet, char *str,
                                              void *data) {
  if (player != NULL) {
    if (player2 != NULL && player2->sock_distance > player->sock_distance)
      return player2->sock_distance;
    return player->sock_distance;
  }
  return 0.0f;
}

// STUB: LEGOBATMAN 0x004505d0
// close: block order of the 1.0/0.0 returns differs (4 spellings tried).
f32 Condition_FinishedSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObject_s *object = packet->pd0->obj;
    if (object->movement_spline == NULL)
      return 1.0f;
    if (object->movement_spline_finished == 0)
      return 0.0f;
    return 1.0f;
  }
  return -1.0f;
}

i32 Hint_CurrentId(void);
i32 Hint_Available(i32 id);
i32 Hint_Complete(i32 id);

// FUNCTION: LEGOBATMAN 0x00450620
f32 Condition_CurrentHintId(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  return Hint_CurrentId();
}

// FUNCTION: LEGOBATMAN 0x00450640
void *Condition_HintAvailableInit(AISYS_s *sys, char *argument,
                                  AISCRIPT_s *script) {
  return argument != NULL ? (void *)NuAToI(argument) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450660
f32 Condition_HintAvailable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && Hint_Available((i32)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450690
f32 Condition_HintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && Hint_Complete((i32)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x004506c0
f32 Condition_Freeplay(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *data) {
  return (f32)FreePlay;
}

void *Mission_Active(void *mission);

// FUNCTION: LEGOBATMAN 0x004506d0
f32 Condition_MissionMode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *data) {
  if (Mission_Active(NULL) != NULL)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00acd7f8
extern u8 *MissionSys;

// FUNCTION: LEGOBATMAN 0x004506f0
f32 Condition_MissionWon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (MissionSys != NULL && MissionSys[0x1d] == 2)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;

// FUNCTION: LEGOBATMAN 0x00450710
f32 Condition_ChallengeMode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  if (ChallengeMode != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450730
f32 Condition_PSP(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450740
f32 Condition_PS2(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450750
f32 Condition_BoltsDontGetDeflectedBack(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  if (packet != NULL && packet->pd0 != NULL &&
      (((u8 *)packet->pd0->obj)[0x1410] & 0x80) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450780
f32 Condition_CheatProgress(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450790
f32 Condition_BigJumpComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj->b9db == 0x1f)
    return 0.0f;
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004507c0
void *Condition_RespawnLocatorIsInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  return name != NULL ? AIPathFindLocator(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x004507e0
f32 Condition_RespawnLocatorIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  // 0x1b4: the packet's respawn locator.
  if (argument != NULL && packet != NULL &&
      ((void **)packet)[0x1b4 / 4] == argument)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00acb114
extern void *ObstacleCamSpl;

// FUNCTION: LEGOBATMAN 0x00450810
f32 Condition_InMiniCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *arg, void *data) {
  if (data != NULL) {
    if (((u8 *)data)[0x18] >= 3)
      return 1.0f;
  } else if (MiniCutCam != 0 || (arg != NULL && ObstacleCamSpl != NULL)) {
    return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009c600c
extern f32 drop_back_in_timer;
// GLOBAL: LEGOBATMAN 0x009c5fe4
extern i32 party_under_cover;
// GLOBAL: LEGOBATMAN 0x009c5b48
extern i32 nbaddies_can_see_players;

// FUNCTION: LEGOBATMAN 0x004509a0
f32 Condition_DropBackInTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  return drop_back_in_timer;
}

// FUNCTION: LEGOBATMAN 0x004509b0
f32 Condition_PartyUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  if (party_under_cover != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004509d0
f32 Condition_NumBaddiesThatCanSeePlayers(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  return (f32)nbaddies_can_see_players;
}

// FUNCTION: LEGOBATMAN 0x00450ab0
f32 Condition_PartyContainsDroids(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  for (i32 index = 0; index < 8; ++index) {
    GameObject_s *object = Player[index];
    if (object != NULL && (object->flags1fc & 1) &&
        (object->flags1fc & 0x1000) &&
        (*(u32 *)((u8 *)object + 0x1410) & 0x10000000) == 0 &&
        (object->p54->model_flags & 0x10) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450b10
f32 Condition_CannotReachDestination(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  // 0x1f0: packet runtime flags.
  if (packet != NULL && (((u32 *)packet)[0x1f0 / 4] & 0x400000) != 0)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0095fe74
extern i32 spinner_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x00450b30
void *Condition_EitherPlayerPushingSpinnerInit(AISYS_s *sys, char *name,
                                               AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, spinner_gizmotype_id,
                         name);
}

// FUNCTION: LEGOBATMAN 0x00450b60
f32 Condition_EitherPlayerPushingSpinner(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument) {
  void *spinner = *(void **)argument;
  if (spinner != NULL) {
    if (player != NULL && player->b9db == 0x28 &&
        (void *)player->techno == spinner)
      return 1.0f;
    if (player2 != NULL && player2->b9db == 0x28 &&
        (void *)player2->techno == spinner)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450c00
f32 Condition_CharacterRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (packet != NULL && packet->pd0 != NULL && object != NULL) {
    nuvec_s difference;
    return NuVecDist(&object->position, &packet->pd0->pos5c, &difference);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00450c50
f32 Condition_BeenSpawned(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *data) {
  // 0x138: the packet's spawn slot, -1 when not spawned.
  if (packet != NULL && packet->pd0 != NULL && OWNER(packet)->b24c == -1 &&
      ((u8 *)packet)[0x138] == 0xff)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450c90
void *Condition_TakeOverTargetInTriggerAreaInit(AISYS_s *sys, char *name,
                                                AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450e20
void *Condition_AnyPartyInTriggerAreaInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450ed0
void *Condition_AllPartyInTriggerAreaInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x004512b0
f32 Condition_BeenTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL && packet->pd0 != NULL)
    object = packet->pd0->obj;
  if (object != NULL && object->p1158 != NULL && object->b9db == 0x3b)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451340
f32 Condition_OnSpeederBike(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451390
f32 Condition_UnderPlayerControl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object != NULL && (object->flags1fc & 0x80) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004513f0
f32 Condition_CharacterExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return 1.0f;
  return 0.0f;
}

struct CDATA48_s {
  u8 pad0[0xc];
  char *file; // 0x0c
  u8 pad10[0x48 - 0x10];
};

// GLOBAL: LEGOBATMAN 0x00acb81c
extern CDATA48_s *CDataList;
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;

// FUNCTION: LEGOBATMAN 0x00451400
void *Condition_CharacterTypeExistsInit(AISYS_s *system, char *name,
                                        AISCRIPT_s *script) {
  if (name != NULL && system != NULL) {
    for (i32 index = 0; index < CHARCOUNT; ++index) {
      if (NuStrICmp(CDataList[index].file, name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

i32 Hub_GetRandomCharType(void);

// FUNCTION: LEGOBATMAN 0x00451470
f32 Condition_CharacterTypeExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  i32 i;
  if (!NuStrICmp(str, "RandomMap"))
    return Hub_GetRandomCharType() > -1 ? 0.0f : 1.0f;
  if ((i32)data < 0)
    return 0.0f;
  for (i = 0; i < HIGHGAMEOBJECT; i++)
    if (Obj[i].type15b0 == (i32)data)
      return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00960048
extern i32 g_unk00960048;
// GLOBAL: LEGOBATMAN 0x00960a3c
extern i32 g_unk00960a3c;
// GLOBAL: LEGOBATMAN 0x009656d8
extern i32 g_unk009656d8;
extern i32 blowup_gizmotype_id;

i32 GizForce_Complete(GIZFORCE_s *force);
i32 GizForce_AnimComplete(GIZFORCE_s *force);

// FUNCTION: LEGOBATMAN 0x0044e480
void *Condition_LeverActiveInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  void *lever = NULL;
  if (name != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk00960048, name);
    if (gizmo != NULL && *(void **)gizmo != NULL)
      lever = *(void **)gizmo;
  }
  return lever;
}

// FUNCTION: LEGOBATMAN 0x0044e4d0
f32 Condition_LeverActive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && (((u8 *)argument)[0x94] & 0x80))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e4f0
f32 Condition_EitherPlayerWearingHelmet(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e500
void *Condition_ForceCompleteInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, force_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e540
f32 Condition_ForceComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizForce_Complete((GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e570
f32 Condition_ForceFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizForce_AnimComplete((GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e5a0
void *Condition_BuildItCompleteInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk00960a3c, name);
}

// FUNCTION: LEGOBATMAN 0x0044e5d0
f32 Condition_BuildItComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL) {
    u8 *build = *(u8 **)argument;
    if (build != NULL && build[0x71] == 2)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e5f0
void *Condition_DigCompleteInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk009656d8, name);
}

// FUNCTION: LEGOBATMAN 0x0044e620
f32 Condition_DigComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL) {
    u8 *dig = *(u8 **)argument;
    if (dig != NULL && *(i16 *)(dig + 0x70) == 1)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e650
void *Condition_BlowupInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, blowup_gizmotype_id,
                         name);
}

// FUNCTION: LEGOBATMAN 0x0044e680
f32 Condition_BlowupBlownup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 0, 1) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e6c0
void *Condition_BlowupBeenPickedUpInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, blowup_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e700
f32 Condition_BlowupBeenPickedUp(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (argument != NULL && (((u8 *)argument)[0x122] & 1))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e720
void *Condition_IsAliveInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

struct AIGroupUnk_s {
  u8 pad0[7];
  u8 count; // 0x07
  u8 pad8[0xc - 8];
  GameObject_s *members[1]; // 0x0c
};

// STUB: LEGOBATMAN 0x0044e750
// close: orig tests members[i] in memory then reloads it, and allocates
// esi/ecx/edx where ours picks edx/esi/eax
f32 Condition_IsAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object != NULL) {
    // +4: the AI, whose +0x144 is its group.
    AIGroupUnk_s *group =
        *(AIGroupUnk_s **)(*(u8 **)((u8 *)object + 4) + 0x144);
    if (group != NULL) {
      for (i32 i = 0; i < group->count; i++) {
        if (group->members[i] != NULL) {
          GameObject_s *member = group->members[i];
          if ((member->flags1fc & 1) && (member->flags1fc & 0x1000) &&
              member->b257 == 0)
            return 1.0f;
        }
      }
    } else if ((object->flags1fc & 0x1000) && object->b257 == 0) {
      return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e7e0
void *Condition_AIOverrideControlInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e810
f32 Condition_AIOverrideControl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || (object = (GameObject_s *)packet->pd0) == NULL)
      return 0.0f;
  }
  if (object->flags1fc & 0x100)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e850
void *Condition_IsOnScreenInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e880
f32 Condition_IsOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  u8 *object = (u8 *)argument;
  if (object == NULL) {
    if (packet == NULL || (object = (u8 *)packet->pd0) == NULL)
      return 0.0f;
  }
  // 0x254: the model's draw result.
  if (object[0x254] != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e8f0
f32 Condition_OffScreenTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  }
  if (object != NULL)
    return *(f32 *)((u8 *)object + 0x1438);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e930
f32 Condition_PlayerOnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (player != NULL &&
      (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e960
f32 Condition_OnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    u8 *object = (u8 *)packet->pd0->obj;
    if (object != NULL && (object[0x24d] != 0 || object[0x24e] != 0))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e9a0
f32 Condition_InMud(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    if (object != NULL && object->b24f == 6)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ea70
f32 Condition_BeenAlerted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    // 0x13d8: alert target.
    if (object != NULL && *(void **)((u8 *)object + 0x13d8) != NULL)
      return 1.0f;
  }
  return 0.0f;
}

static inline f32 NuFmin(f32 a, f32 b) { return a < b ? a : b; }

// FUNCTION: LEGOBATMAN 0x0044ec20
f32 Condition_EitherPlayerLocatorRangeXZ(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data) {
  nuvec_s difference;
  AILocator44_s *locator = (AILocator44_s *)data;
  if (locator == NULL && process != NULL)
    locator = (AILocator44_s *)process->locator;
  if (locator != NULL) {
    f32 first = 1.0e9f;
    f32 second = 1.0e9f;
    if (player != NULL)
      first = NuVecXZDist(&player->position, &locator->pos, &difference);
    if (player2 != NULL)
      second = NuVecXZDist(&player2->position, &locator->pos, &difference);
    return NuFmin(first, second);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x0044ec00
void *Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044ea10
f32 Condition_PlayerOnElephantInWater(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet->pd0 == NULL || (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  GameObject_s *rider = object->p1158;
  if (rider != NULL && object->b9db == 0x3b &&
      *(i16 *)((u8 *)rider + 0x15b0) == 0x2c && rider->b24f == 1)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009f78f4
extern void *CurTerr;

i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);

// FUNCTION: LEGOBATMAN 0x0044eaa0
void *Condition_OnObjectInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  nuhspecial_s special;
  if (CurTerr != NULL &&
      NuSpecialFind(g_unk00960894->scn140, &special, name, 1) != 0)
    return (void *)FindPlatInst(NuSpecialGetInstanceix(&special));
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044eb10
f32 Condition_PlayerOnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  i32 platform = (i32)argument;
  if (player != NULL && platform != -1 &&
      (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) &&
      *(i16 *)((u8 *)player + 0x24a) == platform &&
      *(i16 *)((u8 *)player + 0x15b8) == platform)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044eb60
f32 Condition_EitherPlayerOnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  i32 platform = (i32)argument;
  if (player != NULL && platform != -1 &&
      (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) &&
      *(i16 *)((u8 *)player + 0x24a) == platform &&
      *(i16 *)((u8 *)player + 0x15b8) == platform)
    return 1.0f;
  if (player2 != NULL && platform != -1 &&
      (((u8 *)player2)[0x24d] != 0 || ((u8 *)player2)[0x24e] != 0) &&
      *(i16 *)((u8 *)player2 + 0x24a) == platform &&
      *(i16 *)((u8 *)player2 + 0x15b8) == platform)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ed00
f32 Condition_OnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    u8 *object = (u8 *)packet->pd0->obj;
    i32 platform = (i32)argument;
    if (object != NULL && platform != -1 &&
        (object[0x24d] != 0 || object[0x24e] != 0) &&
        *(i16 *)(object + 0x24a) == platform &&
        *(i16 *)(object + 0x15b8) == platform)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ed70
f32 Condition_OnSameObjectAsPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (packet != NULL && packet->pd0 != NULL && player != NULL) {
    u8 *object = (u8 *)packet->pd0->obj;
    u8 *other = (u8 *)player;
    if ((object[0x24d] != 0 || object[0x24e] != 0) &&
        (other[0x24d] != 0 || other[0x24e] != 0) &&
        *(i16 *)(object + 0x24a) != -1 &&
        *(i16 *)(object + 0x24a) == *(i16 *)(other + 0x24a) &&
        *(i16 *)(object + 0x15b8) == *(i16 *)(other + 0x15b8))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ee00
f32 Condition_SpawnCount(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  // 0x204: respawn count.
  if (packet != NULL)
    return (f32) * (u32 *)((u8 *)packet + 0x204);
  return 0.0f;
}

struct GAMECAMERA_s {
  u8 pad0[0x110];
  nuvec_s dir; // 0x110
  nuvec_s pos; // 0x11c
};

// FUNCTION: LEGOBATMAN 0x0044ee30
f32 Condition_BehindCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (obj != NULL) {
      nuvec_s delta;
      NuVecSub(&delta, &obj->v80, &g_unk0095f624->pos);
      if (delta.x * g_unk0095f624->dir.x + delta.y * g_unk0095f624->dir.y +
              delta.z * g_unk0095f624->dir.z <
          0.0f)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044eed0
void *Condition_LocatorOnScreenInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return AIPathFindLocator(sys, name);
}

i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

// FUNCTION: LEGOBATMAN 0x0044eef0
f32 Condition_LocatorOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  u8 *locator = (u8 *)argument;
  if (locator == NULL)
    locator = (u8 *)process->locator;
  if (locator != NULL && NuCameraClipTestSphere((nuvec_s *)(locator + 0x10),
                                                0.0f, &numtx_identity) == 0)
    return 1.0f;
  return 0.0f;
}

i32 ObjBlocking(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0044ef40
f32 Condition_Blocking(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    if (object != NULL && ObjBlocking(object) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044efb0
f32 Condition_BeenHit(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  if (object != NULL &&
      (object->flicker_time > 0.0f || (object->flags140c & 1)))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f030
f32 Condition_BeenHitByBatarang(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->pd0 == NULL ||
        (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  if (object->flags140c & 2)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f0a0
f32 Condition_BeenHitByWhip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->pd0 == NULL ||
        (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  if (object->flags140c & 4)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f0e0
f32 Condition_HoverPhase(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL)
    return (f32)((u8 *)packet->pd0->obj)[0x131c];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f150
f32 Condition_HitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  }
  if (object != NULL)
    return (f32)((i8 *)object)[0x15c7];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f190
f32 Condition_CollidingWithOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  // 0x1f0: colliding-objects mask; 0x1e8: collision identity mask.
  if (packet != NULL && packet->pe4 != NULL && packet->pd0 != NULL &&
      (*(unsigned __int64 *)((u8 *)packet->pd0 + 0x1f0) &
       *(unsigned __int64 *)((u8 *)packet->pe4 + 0x1e8)) != 0)
    return 1.0f;
  return 0.0f;
}

struct ForcePlatAnimData_s {
  u8 pad0[2];
  i16 platform_id; // 0x02
};

struct ForcePlatAnimObj_s {
  ForcePlatAnimObj_s *next; // 0x00
  u8 pad4[0x24 - 4];
  ForcePlatAnimData_s *data; // 0x24
};

struct ForcePlatAnimSet_s {
  u8 pad0[0x24];
  ForcePlatAnimObj_s *objects; // 0x24
};

struct ForcePlatGizmo_s {
  u8 pad0[0x28];
  ForcePlatAnimSet_s *anim_set; // 0x28
};

struct TerrPlatform_s {
  u8 pad0[0x40];
  numtx_s *mtx; // 0x40
  u8 pad44[0x6c - 0x44];
};

struct TerrPlatforms_s {
  u8 pad0[0x68];
  TerrPlatform_s *platforms; // 0x68
};

// FUNCTION: LEGOBATMAN 0x0044df00
f32 Condition_OnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
  if (force != NULL && packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    if (object != NULL &&
        (((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
      i16 platform = *(i16 *)((u8 *)object + 0x24a);
      if (platform == -1)
        return 0.0f;
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[platform].mtx;
      if (object->position.y >= mtx->m31) {
        for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL;
             anim = anim->next) {
          if (platform == anim->data->platform_id)
            return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dfb0
f32 Condition_PlayerOnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
  if (force != NULL && player != NULL) {
    GameObject_s *object = player;
    if ((((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
      i16 platform = *(i16 *)((u8 *)object + 0x24a);
      if (platform == -1)
        return 0.0f;
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[platform].mtx;
      if (object->position.y >= mtx->m31) {
        for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL;
             anim = anim->next) {
          if (platform == anim->data->platform_id)
            return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e050
f32 Condition_EitherPlayerOnForcePlatform(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *argument) {
  ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
  if (force != NULL && player != NULL) {
    i32 players = 0;
    if ((((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) &&
        *(i16 *)((u8 *)player + 0x24a) != -1) {
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)
                         ->platforms[*(i16 *)((u8 *)player + 0x24a)]
                         .mtx;
      if (player->position.y >= mtx->m31)
        players |= 1;
    }
    if (player2 != NULL &&
        (((u8 *)player2)[0x24d] != 0 || ((u8 *)player2)[0x24e] != 0) &&
        *(i16 *)((u8 *)player2 + 0x24a) != -1) {
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)
                         ->platforms[*(i16 *)((u8 *)player2 + 0x24a)]
                         .mtx;
      if (player2->position.y >= mtx->m31)
        players |= 2;
    }
    if (players != 0) {
      for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL;
           anim = anim->next) {
        if ((players & 1) &&
            *(i16 *)((u8 *)player + 0x24a) == anim->data->platform_id)
          return 1.0f;
        if ((players & 2) &&
            *(i16 *)((u8 *)player2 + 0x24a) == anim->data->platform_id)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d830
void *Condition_IAmAInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
  if (name != NULL && system != NULL) {
    for (i32 index = 0; index < CHARCOUNT; ++index) {
      if (NuStrICmp(CDataList[index].file, name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044d8a0
f32 Condition_IAmA(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *argument) {
  // 0x15b0: character type.
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      *(i16 *)((u8 *)packet->pd0->obj + 0x15b0) == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d8e0
void *Condition_OpponentIsAInit(AISYS_s *system, char *name,
                                AISCRIPT_s *script) {
  if (name != NULL && system != NULL) {
    for (i32 index = 0; index < CHARCOUNT; ++index) {
      if (NuStrICmp(CDataList[index].file, name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044d950
f32 Condition_OpponentIsA(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj != NULL &&
      *(i16 *)((u8 *)packet->pe4->obj + 0x15b0) == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d990
f32 Condition_OpponentIsAThreat(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL) {
    if (packet->pd0 != NULL && packet->pd0->obj != NULL &&
        *(f32 *)((u8 *)packet->pd0->obj + 0x135c) > 0.0f)
      return 1.0f;
    // 0x1f0 bit 11: opponent is a threat.
    return (f32)((*(u32 *)((u8 *)packet + 0x1f0) >> 11) & 1);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d9f0
f32 Condition_OpponentJustPickedUpWeapon(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj != NULL &&
      *(f32 *)((u8 *)packet->pe4->obj + 0xb84) > 0.0f)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e2d0
f32 Condition_EitherPlayerPullingLever(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument) {
  if (player != NULL && player->b9db == 0x4a) {
    char *techno = (char *)player->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x58, str) == 0))
      return 1.0f;
  }
  if (player2 != NULL && player2->b9db == 0x4a) {
    char *techno = (char *)player2->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x58, str) == 0))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e360
f32 Condition_EitherPlayerUsingPanel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if (player != NULL && player->b9db == 0xb) {
    char *techno = (char *)player->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  if (player2 != NULL && player2->b9db == 0xb) {
    char *techno = (char *)player2->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e3f0
f32 Condition_EitherPlayerUsingTechno(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument) {
  if (player != NULL && player->b9db == 0x51) {
    char *techno = (char *)player->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  if (player2 != NULL && player2->b9db == 0x51) {
    char *techno = (char *)player2->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  return 0.0f;
}

i32 GetMenuID();

// FUNCTION: LEGOBATMAN 0x00451960
f32 Condition_ShopActive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (GetMenuID() == 0xd)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;

// FUNCTION: LEGOBATMAN 0x004518f0
f32 Condition_ScreenWipe(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (g_unk00a97d70 > 0.0f)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452510
f32 Condition_NotTaggableSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && (((u8 *)argument)[0x9ed] & 2))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004510a0
f32 Condition_PlayerTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (player != NULL && player->p1158 != NULL && player->b9db != 0x3b)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451120
f32 Condition_Player2TakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (player2 != NULL && player2->p1158 != NULL && player2->b9db != 0x3b)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451720
f32 Condition_EmptyTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *name, void *data) {
  i32 character = -1;
  if (name != NULL && sys != NULL) {
    for (i32 index = 0; index < CHARCOUNT && character == -1; ++index) {
      if (NuStrICmp(CDataList[index].file, name) == 0)
        character = index;
    }
    for (i32 i = 0; i < HIGHGAMEOBJECT; ++i) {
      GameObject_s *object = &Obj[i];
      if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
          (object->flags1f8 & 0x400) && object->type15b0 == character) {
        if (object->takeover_target == NULL || object->p1158 == NULL ||
            object->p1158->b9db != 0x3b)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004518c0
f32 Condition_GotVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL &&
      (((u8 *)packet->pd0)[0x1310] & 4))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451570
f32 Condition_LastAttackerIsActivePlayer(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    // 0x15ec: last attacker.
    u8 *attacker = *(u8 **)((u8 *)packet->pd0->obj + 0x15ec);
    if (attacker != NULL && (attacker[0x1fc] & 0x80))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452e30
f32 Condition_MindControlled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (str != NULL && GetNamedAPIObjectFn != NULL) {
    Unk_AIPacketObj *api = GetNamedAPIObjectFn(sys, str);
    if (api != NULL && api->obj != NULL &&
        (*(u32 *)((u8 *)api->obj + 0x1418) & 0x800))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452490
f32 Condition_GoopVehicle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (player != NULL && (player->p54->p24->flags13c & 0x4000000))
    return 1.0f;
  if (player2 != NULL && (player2->p54->p24->flags13c & 0x4000000))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451910
f32 Condition_HeadTurnRestricted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    return (f32)((*(u32 *)((u8 *)packet->pd0->obj + 0x1410) >> 20) & 1);
  return 0.0f;
}

f32 NuVecDist(nuvec_s *a, nuvec_s *b, nuvec_s *diff);

// FUNCTION: LEGOBATMAN 0x00451870
f32 Condition_TakeOverRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    // 0x13bc: the take-over target.
    GameObject_s *target = *(GameObject_s **)((u8 *)packet->pd0->obj + 0x13bc);
    if (target != NULL)
      return NuVecDist(&target->position, &packet->pd0->pos5c, NULL);
  }
  return 1e9f;
}

struct AILocatorSetIds_s {
  u8 pad0[0x10];
  i8 count; // 0x10
  u8 pad11[0x14 - 0x11];
  u8 *ids; // 0x14
};

// FUNCTION: LEGOBATMAN 0x00451640
f32 Condition_LocatorIsFirstInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  // process +0xa8/+0xac: current locator and set; sys +0x234: locators.
#define PROC_LOCATOR(p) (*(AILocator44_s **)((u8 *)(p) + 0xa8))
#define PROC_SET(p) (*(AILocatorSetIds_s **)((u8 *)(p) + 0xac))
  if (PROC_LOCATOR(process) != NULL && PROC_SET(process) != NULL &&
      PROC_LOCATOR(process) ==
          &(*(AILocator44_s **)((u8 *)sys + 0x234))[PROC_SET(process)->ids[0]])
    return 1.0f;
  return 0.0f;
}

struct Unk_WorldApiObjSys {
  u8 pad0[8];
  unsigned __int64 line_of_sight[64]; // 0x8, bit per object index
};

// STUB: LEGOBATMAN 0x00451690
// original pushes esi before the first test and moves the packet->pe4 arm
// out of line; ternary, if/else and index locals all shrink-wrap (4 tries)
f32 Condition_GotOpponentLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    GameObject_s *opponent =
        obj->b9db == 0x1b ? obj->force_target : (GameObject_s *)packet->pe4;
    if (opponent != NULL) {
      u32 me = OWNER(packet)->b259;
      u32 them = opponent->b259;
      if ((g_unk00960894->api_object_sys->line_of_sight[me] &
           ((unsigned __int64)1 << them)) != 0)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004515d0
f32 Condition_GotLocatorInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  AILocatorSetIds_s *set = (AILocatorSetIds_s *)argument;
  if (set != NULL) {
    AILocator44_s *locator = (AILocator44_s *)process->locator;
    if (locator != NULL) {
      u8 index = locator - *(AILocator44_s **)((u8 *)sys + 0x234);
      for (i32 i = 0; i < set->count; i++) {
        if (index == set->ids[i])
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452c00
f32 Condition_CheckCoupled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = NULL;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    object = packet->pd0->obj;
  if (str != NULL) {
    Unk_AIPacketObj *api;
    if (GetNamedAPIObjectFn == NULL ||
        (api = GetNamedAPIObjectFn(sys, str)) == NULL)
      return 0.0f;
    object = api->obj;
  }
  // 0x1160: coupled partner.
  if (object != NULL && *(void **)((u8 *)object + 0x1160) != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f1e0
f32 Condition_CollidingWithObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  char *name;
  if (NuStrICmp(str, "Player") == 0) {
    if (((AISysPlayer1_s *)sys)->player_1 != NULL &&
        (OWNER(packet)->collide_with & player->collide_mask) != 0)
      return 1.0f;
    if (((AISysPlayer1_s *)sys)->player_2 != NULL &&
        (OWNER(packet)->collide_with & player2->collide_mask) != 0)
      return 1.0f;
  } else if ((name = NuStrIStr(str, "PlayerTakenOver=")) != NULL) {
    name += 16;
    for (i32 i = 0; i < 8; i++) {
      if (Player[i] != NULL && (Player[i]->flags1fc & 0x80) &&
          NuStrICmp(Player[i]->p54->file, name) == 0 &&
          (OWNER(packet)->collide_with & Player[i]->collide_mask) != 0)
        return 1.0f;
    }
  } else {
    GameObject_s *obj = GetNamedGameObject(sys, str);
    if (obj != NULL && (OWNER(packet)->collide_with & obj->collide_mask) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e8c0
void *Condition_OffScreenTimerInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e9d0
void *Condition_RidingElephantInWaterInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044f000
void *Condition_BeenHitByBatarangInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044f070
void *Condition_BeenHitByWhipInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044f110
void *Condition_HitPointsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044f3c0
void *Condition_XYZPosInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044fa40
void *Condition_OnDynamicGrappleInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044ef80
void *Condition_BeenHitInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// STUB: LEGOBATMAN 0x0044fd60
// original loads `packet` into eax before the fldz (a dead load VC8 only
// keeps for some construct not found yet)
f32 Condition_NumForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450bc0
void *Condition_CharacterRangeInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00451270
void *Condition_BeenTakenOverInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00451300
void *Condition_OnSpeederBikeInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00451350
void *Condition_UnderPlayerControlInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x004513b0
void *Condition_CharacterExistsInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x004515b0
void *Condition_GotLocatorInSetInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return AIPathFindLocatorSet(sys, name);
}

// FUNCTION: LEGOBATMAN 0x00451830
f32 Condition_HasTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      packet->pd0->obj->takeover_target != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004524e0
void *Condition_NotTaggableSetInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  return GetNamedGameObject(sys, name);
}

// STUB: LEGOBATMAN 0x004510d0
// original copies the trailer pointer (mov eax, ecx) before its p1158 test
f32 Condition_HelpWithCoupledTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data) {
  GameObject_s *trailer = player->coupled_trailer;
  if (trailer != NULL) {
    GameObject_s *obj = trailer;
    if (obj->p1158 == NULL)
      return 1.0f;
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj == trailer)
      return 1.0f;
  }
  return 0.0f;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00451510
f32 Condition_LastAttackerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (obj->last_attacker != NULL) {
      nuvec_s d;
      return NuVecDist(&obj->position, &obj->last_attacker->position, &d);
    }
  }
  return 1000000000.0f;
}

// 0x254-byte trigger sets, then per-object set indices.
struct AITRIGGERSETSYS_s {
  struct {
    u8 pad[0x24e];
    i16 active; // 0x24e
    u8 pad250[0x254 - 0x250];
  } sets[32];          // 0x0
  i8 set_index[0x40];  // 0x4a80
  i8 area_index[0x40]; // 0x4ac0
};

// FUNCTION: LEGOBATMAN 0x00450850
f32 Condition_MaulShouldRunAway(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  nuvec_s d;
  if (packet->pd0 != NULL) {
    i32 angle;
    d.x = OWNER(packet)->v80.x - 5.5f;
    d.z = OWNER(packet)->v80.z - 3.65f;
    angle = NuAtan2D(d.x, d.z);
    for (i32 i = 0; i < 2; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        d.x = obj->v80.x - 5.5f;
        d.z = obj->v80.z - 3.65f;
        if (d.x * d.x + d.z * d.z < 25.0f) {
          i32 a = NuAtan2D(d.x, d.z);
          if (NuAngSub(a, angle) < 0xe38)
            return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004509e0
f32 Condition_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (g_unk00960894->ai_trigger_set_sys == NULL)
    return 0.0f;
  if (packet != NULL && packet->pd0 != NULL) {
    u8 index = OWNER(packet)->b259;
    if (g_unk00960894->ai_trigger_set_sys->area_index[index] != -1 &&
        g_unk00960894->ai_trigger_set_sys
                ->sets[g_unk00960894->ai_trigger_set_sys->set_index[index]]
                .active != 0)
      return 1.0f;
  }
  return 0.0f;
}

extern GameObject_s *Player[8];
i32 Unk00642b00(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00450a50
f32 Condition_HelpWithCarry(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj;
  if (packet != NULL && packet->pd0 != NULL &&
      ((obj = packet->pd0->obj) == Player[0] || obj == Player[1])) {
    GameObject_s *other = Obj;
    if (packet->pd0->obj == other)
      other++;
    if (Unk00642b00(other) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451a30
f32 Condition_Side(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    i32 side = (i32)data;
    if (side == 2) {
      if (packet->pd0->flags1f8 & 0x10000)
        return 1.0f;
    } else if (side == 1) {
      if ((packet->pd0->flags1f8 & 5) == 0)
        return 1.0f;
    } else if (side == -1) {
      if (packet->pd0->flags1f8 & 1)
        return 1.0f;
    } else if (side == 0) {
      if (packet->pd0->flags1f8 & 4)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451ab0
f32 Condition_NearestPartyRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  f32 nearest = 1.0e9f;
  if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
    nuvec_s difference;
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        f32 distance =
            NuVecDistSqr(&obj->position, &OWNER(packet)->position, &difference);
        if (distance < nearest)
          nearest = distance;
      }
    }
    if (nearest != 1.0e9f)
      nearest = NuFsqrt(nearest);
  }
  return nearest;
}

// 0xa8-byte entries at AISYS_s +0x224, picked by AIPACKET_s::origin_index.
struct AIORIGIN_s {
  u8 pad0[0x20];
  nuvec_s pos; // 0x20
  u8 pad2c[0xa8 - 0x2c];
};

// FUNCTION: LEGOBATMAN 0x00451ba0
f32 Condition_NearestPartyRangeToOrigin(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  f32 nearest = 1.0e9f;
  if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
    AIORIGIN_s *origin =
        &(*(AIORIGIN_s **)((u8 *)sys + 0x224))[packet->origin_index];
    nuvec_s difference;
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        f32 distance = NuVecDistSqr(&obj->position, &origin->pos, &difference);
        if (distance < nearest)
          nearest = distance;
      }
    }
    if (nearest != 1.0e9f)
      nearest = NuFsqrt(nearest);
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x00451cb0
f32 Condition_NearestPartyXZRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  f32 nearest = 1.0e9f;
  if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
    nuvec_s difference;
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        f32 distance = NuVecXZDistSqr(&obj->position, &OWNER(packet)->position,
                                      &difference);
        if (distance < nearest)
          nearest = distance;
      }
    }
    if (nearest != 1.0e9f)
      nearest = NuFsqrt(nearest);
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x00450cb0
f32 Condition_TakeOverTargetInTriggerArea(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    AIAREA_s *area = (AIAREA_s *)data;
    GameObject_s *target = NULL;
    i32 index;
    if (area == NULL)
      area = ((AIAREA_s **)process)[0xa4 / 4];
    index = area - ((AIAreaOwner_s *)g_unk00960894->aiSys2bf8)->areas;
    if (packet->pd0->obj != NULL)
      target = packet->pd0->obj->takeover_target;
    if (((AISysPlayer1_s *)sys)->player_1 != NULL && target != NULL &&
        (target->area_mask & ((unsigned __int64)1 << index)) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450d50
f32 Condition_EitherPlayerInMyTriggerArea(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
#define AREA (((AIAREA_s **)process)[0xa4 / 4])
  AISysPlayer1_s *system = (AISysPlayer1_s *)sys;
  if (system != NULL && AREA != NULL) {
    if (system->player_1 != NULL && AREA->owner != NULL &&
        (system->player_1->area_mask &
         ((unsigned __int64)1 << (AREA - AREA->owner->areas))) != 0)
      return 1.0f;
    if (system->player_2 != NULL && AREA->owner != NULL &&
        (system->player_2->area_mask &
         ((unsigned __int64)1 << (AREA - AREA->owner->areas))) != 0)
      return 1.0f;
  }
  return 0.0f;
#undef AREA
}

// FUNCTION: LEGOBATMAN 0x00450e40
f32 Condition_AnyPartyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (sys != NULL) {
    AIAREA_s *area = (AIAREA_s *)data;
    if (area == NULL)
      area = ((AIAREA_s **)process)[0xa4 / 4];
    if (area != NULL) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = Player[i];
        if (obj != NULL && area->owner != NULL &&
            (obj->area_mask &
             ((unsigned __int64)1 << (area - area->owner->areas))) != 0)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450ef0
f32 Condition_AllPartyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (sys != NULL) {
    AIAREA_s *area = (AIAREA_s *)data;
    if (area == NULL)
      area = ((AIAREA_s **)process)[0xa4 / 4];
    if (area != NULL && area->owner != NULL) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = Player[i];
        if (obj != NULL &&
            (obj->area_mask &
             ((unsigned __int64)1 << (area - area->owner->areas))) == 0)
          return 0.0f;
      }
      return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450f90
void *Condition_TakenOverInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// STUB: LEGOBATMAN 0x00451150
// original loads the named object into eax before testing it (ours folds it
// into cmp [eax], 0) and gives the second string-branch return its own tail
// (4 tries: if-chains, ||, goto)
f32 Condition_EitherPlayerTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (str != NULL) {
    if (GetNamedGameObject(sys, str) == NULL)
      return 0.0f;
    if (player != NULL && player->p1158 != NULL &&
        NuStrICmp(player->p54->file, str) == 0 && player->b9db != 0x3b)
      return 1.0f;
    if (player2 != NULL && player2->p1158 != NULL &&
        NuStrICmp(player2->p54->file, str) == 0 && player2->b9db != 0x3b)
      return 1.0f;
  } else {
    if (player != NULL && player->p1158 != NULL && player->b9db != 0x3b)
      return 1.0f;
    if (player2 != NULL && player2->p1158 != NULL && player2->b9db != 0x3b)
      return 1.0f;
  }
  return 0.0f;
}

// STUB: LEGOBATMAN 0x00450fd0
// block layout: original places the return-0 tail after the TakeoverTarget
// branch and the object test after the no-string branch (2 tries)
f32 Condition_TakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj = (GameObject_s *)data;
  if (obj == NULL) {
    if (str != NULL) {
      if (NuStrICmp(str, "Opponent") == 0) {
        Unk_AIPacketObj *opp =
            *(Unk_AIPacketObj **)(packet->pd0->obj->process290 + 0xe4);
        if (opp == NULL)
          return 0.0f;
        obj = opp->obj;
      } else if (NuStrICmp(str, "TakeoverTarget") == 0) {
        GameObject_s *self = packet->pd0->obj;
        if (self == NULL)
          return 0.0f;
        obj = self->takeover_target;
      } else {
        return 0.0f;
      }
    } else {
      if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
        return 0.0f;
      obj = packet->pd0->obj;
    }
    if (obj == NULL)
      return 0.0f;
  }
  if (obj->p1158 != NULL && obj->b9db != 0x3b)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;

unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);

// STUB: LEGOBATMAN 0x0044d210
// second PlayerItems_GetAllCarriedItemFlags argument goes through ecx/edx in
// the original, eax/ecx here (2 tries)
f32 Condition_GotGun(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (g_unk00962144 != 0) {
      if ((PlayerItems_GetAllCarriedItemFlags(obj) & 1) != 0 ||
          ((PlayerItems_GetAllCarriedItemFlags(packet->pd0->obj) &
            0x10000000) != 0 &&
           packet->pd0->obj->ub48 == 0))
        return 1.0f;
    } else if ((obj->flags140c & 0x40) != 0 &&
               (obj->p54->p24->flags14c & 0x10000000) == 0) {
      return 1.0f;
    }
  }
  return 0.0f;
}

i32 Unk00461220(char *name);

f32 NuVecMagSqr(nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x004530b0
i32 Action_SetTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 dt) {
  f32 nearest = 1000000000.0f;
  GameObject_s *target = NULL;
  GameObject_s *object = NULL;
  i32 type = -1;
  i32 check_takeover = 0;
  char *type_name = NULL;
  if (first_time) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
      object = packet->pd0->obj;
    for (i32 index = 0; index < param_count; index++) {
      char *value = NuStrIStr(params[index], "type=");
      if (value != NULL)
        type_name = value + 5;
      else if ((value = NuStrIStr(params[index], "opponent=")) != NULL) {
        Unk_AIPacketObj *api;
        if (GetNamedAPIObjectFn != NULL &&
            (api = GetNamedAPIObjectFn(sys, value + 9)) != NULL)
          target = api->obj;
        else
          target = NULL;
      } else if ((value = NuStrIStr(params[index], "maxrange=")) != NULL) {
        f32 range = AIParamToFloat(process, value + 9);
        nearest = range * range;
      } else if (NuStrICmp(params[index], "ifCanTakeover") == 0)
        check_takeover = 1;
    }
    if (type_name == NULL && target == NULL)
      return 1;
    for (i32 index = 0; index < CHARCOUNT && type == -1; index++) {
      if (NuStrICmp(CDataList[index].file, type_name) == 0)
        type = index;
    }
    for (i32 index = 0; index < HIGHGAMEOBJECT; index++) {
      GameObject_s *candidate = &Obj[index];
      if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) ||
          candidate->type15b0 != type)
        continue;
      if (candidate->takeover_target != NULL &&
          candidate->takeover_target != object)
        continue;
      if (candidate->p1158 != NULL &&
          (candidate->p1158->b9db == 0x3b || candidate->b9db != 0x3b))
        continue;
      nuvec_s difference;
      NuVecSub(&difference, &candidate->v80,
               &((GameObject_s *)packet->pd0)->v80);
      f32 distance = NuVecMagSqr(&difference);
      if (distance < nearest) {
        nearest = distance;
        target = candidate;
      }
    }
    if (target == NULL) {
      if (object != NULL)
        object->takeover_target = NULL;
      return 1;
    }
    if (object == NULL)
      return 1;
    if (check_takeover &&
        (target->p1158 != NULL || !(target->p54->p24->flags13c & 0x40) ||
         (object->p54->model_flags & 0x10)))
      return 1;
    GameObject_s *previous = object->takeover_target;
    if (previous != NULL && previous->takeover_target != NULL &&
        previous->takeover_target == object)
      previous->takeover_target = NULL;
    object->takeover_target = target;
    target->takeover_target = object;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475e20
void *Condition_GotCnxCapabilityInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  if (name != NULL)
    return (void *)Unk00461220(name);
  return NULL;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_aiconditions_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  v[3] = NuFdiv(a, v[4]);
}
