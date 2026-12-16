// gameapi/area_unk.cpp: placed by tools/new.py; file name unproven.

#include "area_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005f6d00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f6da0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f6db0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;

// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *ADataList;

typedef struct nugscn_s NUGSCN;

void NuGScnRemove(NUGSCN *scene);
i32 Unk0060fef0(void);
void Unk00611070(i32 a);
void Unk00612c20(i32 a);
void Unk0061f890(void);
void Unk0061f5e0(void);
void Unk0059a080(i32 mode);
void Unk00642490(void);

// GLOBAL: LEGOBATMAN 0x00a958cc
extern NUGSCN *big_icon_scene;
// GLOBAL: LEGOBATMAN 0x00a958c8
extern NUGSCN *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958c4
extern NUGSCN *vehicle_scene;

typedef struct LEVELDATA_s {
  u32 pad0[0x64 / 4];
  u32 flags; // 0x64
  u8 pad68[0xab - 0x68];
  i8 area_index; // 0xab
  u8 padac[0xd8 - 0xac];
  i8 area_level_index; // 0xd8
  u8 padd9[0x150 - 0xd9];
} LEVELDATA;

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;

struct PART_s {
  u32 pad0[0x100 / 4];
  f32 f100; // 0x100
  u8 pad104[0x21a - 0x104];
  u8 b21a; // 0x21a
  u8 pad21b[0x22c - 0x21b];
  f32 f22c;
};

struct GameObject_s;

struct EXPLOSION {
  i32 field_0x00;
  i32 field_0x04;
  GameObject_s *object;
  nuvec_s position;
  f32 field_0x18;
  f32 field_0x1c;
  f32 field_0x20;
  i32 field_0x24;
  i32 field_0x28;
  u16 field_0x2c;
  u16 field_0x2e;
  u16 field_0x30;
  u8 field_0x32;
  u8 field_0x33;
  u8 field_0x34;
  u8 pad35[3];
};

// GLOBAL: LEGOBATMAN 0x00aca018
extern EXPLOSION Explosion[8];
// GLOBAL: LEGOBATMAN 0x00aca1d8
extern i32 i_explosion;

i32 qrand(void);
i32 ObjHitObj_Flags(GameObject_s *object);

#include <string.h>

extern EXPLOSION Explosions[8];

// from saga-pc legoapi/explosions.cpp
// FUNCTION: LEGOBATMAN 0x005f6dd0
void ResetExplosions(void) {
  memset(Explosions, 0, sizeof(Explosions));
  i_explosion = 0;
}

// FUNCTION: LEGOBATMAN 0x005f6df0
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b) {
  EXPLOSION *explosion = &Explosion[i_explosion];
  explosion->position = *position;
  explosion->field_0x18 = radius;
  explosion->field_0x1c = 0;
  explosion->field_0x20 = strength;
  explosion->object = object;
  explosion->field_0x00 = 0;
  explosion->field_0x04 = 0;
  explosion->field_0x2c = qrand();
  explosion->field_0x2e = effect;
  explosion->field_0x24 = flags;
  explosion->field_0x28 = ObjHitObj_Flags(object);
  explosion->field_0x34 = b;
  explosion->field_0x30 = 0;
  explosion->field_0x32 = 1;
  explosion->field_0x33 = 0xff;
  if (++i_explosion == 8) {
    i_explosion = 0;
  }
  return explosion;
}

struct WORLDINFO_s {
  u8 pad0[0x80];
  char config_file[0x84]; // 0x80
  variptr_u giz_buffer;   // 0x104
  variptr_u giz_end;      // 0x108
  u8 pad10c[0x12c - 0x10c];
  LEVELDATA *current_level; // 0x12c
  u8 pad130[0x13c - 0x130];
  void *part_debris_sys; // 0x13c
  void *current_gscn;    // 0x140
  u8 pad144[0x2adc - 0x144];
  i32 page_pp;   // 0x2adc
  i32 page_part; // 0x2ae0
};

// GLOBAL: LEGOBATMAN 0x00aca1dc
extern i32 PDEBCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca1e0
extern char **PDebNameList;

void edpartSetParticlePage(i32 page);
i32 NuFileExists(char *name);
i32 edpartLoadPage(char *path, i32 a, void *scene);
void *InitPartDebris(variptr_u *buffer, variptr_u *buffer_end, i32 max,
                     i32 count, char **names, i32 page);

// FUNCTION: LEGOBATMAN 0x005f6ea0
void Unk_005f6ea0(void) {}

struct Unk5f6eb0Player {
  void *pad;
};
struct Unk5f6eb0Inner {
  char pad0[0x112c];
  Unk5f6eb0Player *player;
};
struct Unk5f6eb0Obj {
  char pad0[8];
  Unk5f6eb0Inner *inner;
  char pad0c[0x24 - 0xc];
  u32 flags;
};
void NewBuzz(void *pad, f32 duration, i32 frames);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
void GameCam_HitJudder(void);

// STUB: LEGOBATMAN 0x005f6eb0
static void FUN_005f6eb0(Unk5f6eb0Obj *o) {
  if (o->flags & 0x40) {
    NewRumbleAllPlayers(0.5f, 0.1f, 0, 0);
    GameCam_HitJudder();
  } else if (o->inner != 0) {
    NewBuzz(o->inner->player->pad, 0.1f, 0);
  }
}

extern f32 FRAMETIME;
struct ExplOwner5f7710 {
  char pad0[0x1fc];
  u32 flags_1fc;
};
void UpdateExplosion_Generic(EXPLOSION *e);

// FUNCTION: LEGOBATMAN 0x005f7710
void UpdateExplosions(void) {
  i32 i;
  EXPLOSION *explosion = Explosions;
  f32 time;
  for (i = 0; i < 8; ++i, ++explosion) {
    if (explosion->field_0x1c < explosion->field_0x20) {
      time = FRAMETIME + explosion->field_0x1c;
      explosion->field_0x1c = time;
      if (explosion->field_0x1c >= explosion->field_0x20) {
        explosion->field_0x1c = explosion->field_0x20;
      } else {
        if (explosion->object != 0 &&
            (((ExplOwner5f7710 *)explosion->object)->flags_1fc & 1) == 0) {
          explosion->object = 0;
        }
        UpdateExplosion_Generic(explosion);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f7a60
void LoadPartFile(WORLDINFO_s *world) {
  char path[256];
  world->page_part = -1;
  edpartSetParticlePage(world->page_pp);

  if ((world->current_level->flags & 0xe0) == 0) {
    sprintf(path, "%s.par", world->config_file);
    if (NuFileExists(path) > 0) {
      world->page_part = edpartLoadPage(path, 1, world->current_gscn);
    }
    world->part_debris_sys =
        InitPartDebris(&world->giz_buffer, &world->giz_end, 0x40, PDEBCOUNT,
                       PDebNameList, world->page_part);
  }
}

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct partdebrisentry_s { // size 0x14
  i32 id;                          // 0x00
  char name[16];                   // 0x04
} PARTDEBRISENTRY;

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct partdebrissys_s { // size 0xc
  i32 named_count;               // 0x0
  i32 capacity;                  // 0x4
  PARTDEBRISENTRY *entries;      // 0x8
} PARTDEBRISSYS;

i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

extern i32 part_debris_count;

void edpartStartPage(char page);

struct Unk005f7b30View {
  char pad0[0x2ae0];
  i32 page;
};

// FUNCTION: LEGOBATMAN 0x005f7b30
void FUN_005f7b30(Unk005f7b30View *a) {
  if (a->page != -1) {
    edpartStartPage((char)a->page);
  }
}

void edpartStopPage(char page);

// FUNCTION: LEGOBATMAN 0x005f7b50
void FUN_005f7b50(Unk005f7b30View *a) {
  if (a->page != -1) {
    edpartStopPage((char)a->page);
  }
}

// from saga-pc legoapi/parts.c
// FUNCTION: LEGOBATMAN 0x005f7b70
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position) {
  i32 effect;

  if (sys == NULL || index < 0 || index >= part_debris_count) {
    return;
  }
  effect = sys->entries[index].id;
  if (effect == -1) {
    return;
  }
  AddFiniteShotPART(effect, position, 1);
}

extern nuvec_s g_unk009c59e4;
extern f32 g_unk009622fc;
extern f32 brickimpactwait;
extern f32 g_unk008514cc;
extern "C" f32 NuVecMagSqr(nuvec_s *v);
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void KillPart(PART_s *part, i32 reason);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
i32 FUN_0073c990(f32 v);

// FUNCTION: LEGOBATMAN 0x005f7bb0
void FUN_005f7bb0(PART_s *part) {
  f32 t = NuVecMagSqr(&g_unk009c59e4);
  nuvec_s *v80;
  if (t > 0.0f) {
    part->f22c = part->f22c + 1.0;
    if (g_unk009622fc < part->f22c)
      KillPart(part, 0);
  }
  v80 = (nuvec_s *)((char *)part + 0x80);
  if (NuVecMagSqr(v80) < t)
    NuVecAdd(v80, &g_unk009c59e4, v80);
  if (brickimpactwait <= 0.0f) {
    f32 m = NuVecMag(v80);
    if (m > 0.0f) {
      if (m > 1.0f)
        m = 1.0f;
      GameAudio_PlaySfxAndSetVolume(
          0x50, (nuvec_s *)((char *)part + 0x30),
          NuSinApprox(0x4000 - (i32)((1.0f - m) * -16384.0)));
      brickimpactwait = g_unk008514cc;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f7cc0
void PartStop_Flickerer(PART_s *part) {
  part->f100 = 5.0f;
  if ((part->b21a & 1) != 0)
    part->f100 = 2.5f;
  else if ((part->b21a & 2) != 0)
    part->f100 = 10.0f;
}

i32 NuStrICmp(const char *a, const char *b);

struct nuhspecial_s;
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern i32 MAXPARTS;

struct Part8380 {
  char pad0[0x148];
  u8 flags148;
  char pad149[7];
  char special150[0x250 - 0x150];
};
extern Part8380 *Part;

extern u32 PickupFlickerFrame;

// STUB: LEGOBATMAN 0x005f7d00
i32 FUN_005f7d00(PART_s *part) {
  i32 result = 1;
  if (part->f100 > 0.0f && PickupFlickerFrame % 6 >= 3) {
    u8 b = part->b21a;
    if (b & 0x40) {
      if (((Part8380 *)part)->flags148 & 2) {
        return 0;
      }
    } else {
      f32 limit = 2.0f;
      if (b & 1) {
        limit = 1.0f;
      } else if (b & 2) {
        limit = 4.0f;
      }
      if (!(part->f100 <= limit)) {
        return 0;
      }
    }
  }
  return result;
}

extern nuvec_s g_unk0095fd20;
extern i32 g_unk009623a0;
extern u16 temp_zrot;
extern u16 g_unkaa0560;
extern f32 AreaPickupScale;
extern f32 AreaPickupGravity;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
void NuVecRotateY(nuvec_s *out, nuvec_s *v, i32 angle);
void NuVecRotateX(nuvec_s *out, nuvec_s *v, i32 angle);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

// STUB: LEGOBATMAN 0x005f7f40
void FUN_005f7f40(nuvec_s *out, nuvec_s *normal, f32 scale) {
  if (normal != 0) {
    FindAnglesZX(normal, 0, 0);
    *out = g_unk0095fd20;
    i32 t = g_unk009623a0 * 2 + 1;
    i32 range = 0xffff / ((t << 16) / 360) + 1;
    u16 a = (u16)(qrand() / range - ((g_unk009623a0 << 16) / 360));
    u16 b = (u16)(qrand() / range - ((g_unk009623a0 << 16) / 360));
    NuVecRotateY(out, out, (u16)(temp_zrot + a));
    NuVecRotateX(out, out, (u16)(g_unkaa0560 + b));
    NuVecScale(out, out, scale);
  } else {
    out->x = qrand() * (1.0f / 65535.0f) * 2.0f - 1.0f;
    out->y =
        (0.0f == AreaPickupGravity) ? qrand() * (1.0f / 65535.0f) + 1.0f : 0.0f;
    out->z = qrand() * (1.0f / 65535.0f) * 2.0f - 1.0f;
    NuVecScale(out, out, AreaPickupScale);
  }
}

// FUNCTION: LEGOBATMAN 0x005f8380
Part8380 *FindPartBySpecial(nuhspecial_s *special) {
  if (special == 0) {
    return 0;
  }
  Part8380 *p = Part;
  for (i32 i = 0; i < MAXPARTS; i++, p++) {
    if ((p->flags148 & 1) &&
        NuSpecialCompare((nuhspecial_s *)p->special150, special) != 0) {
      return p;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005fb060
AREADATA *Area_FindByName(char *name, i32 *indexDest) {
  if (name != 0) {
    for (i32 i = 0; i < AREACOUNT; i++) {
      if (NuStrICmp(ADataList[i].file, name) == 0) {
        if (indexDest != 0) {
          *indexDest = i;
        }
        return &ADataList[i];
      }
    }
  }

  if (indexDest != 0) {
    *indexDest = -1;
  }

  return 0;
}

typedef struct AREAFIXUP {
  char *name;
  AREADATA **area;
} AREAFIXUP;

// FUNCTION: LEGOBATMAN 0x005fb0e0
void Areas_FixUp(AREAFIXUP *fixup) {
  if (fixup != 0) {
    char *name = fixup->name;
    while (name != 0) {
      if (fixup->area != 0) {
        *fixup->area = Area_FindByName(name, 0);
      }
      fixup++;
      name = fixup->name;
    }
  }
  for (i32 i = 0; i < AREACOUNT; i++) {
    if (ADataList[i].flags & 0x40) {
      for (i32 j = 0; j < ADataList[i].level_count; j++) {
        LDataList[ADataList[i].levels[j]].flags |= 0x1000000;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005fb1e0
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest) {
  if (indexDest != 0) {
    *indexDest = -1;
  }

  if (area != 0) {
    for (i32 i = 0; i < area->level_count; i++) {
      if (LDataList[area->levels[i]].flags & 0x400) {
        if (indexDest != 0) {
          *indexDest = area->levels[i];
        }
        return &LDataList[area->levels[i]];
      }
    }
  }

  return 0;
}

// FUNCTION: LEGOBATMAN 0x005fb260
// close: orig keeps `level` in ebx (spilled) and the 0xe0 mask in bl;
// this recomputes level from levelIdx*0x150 and tests with an immediate.
LEVELDATA *Area_FindNextPlayLevel(i32 levelIdx) {
  LEVELDATA *list = LDataList;
  LEVELDATA *level = &list[levelIdx];
  i32 areaIdx = list[levelIdx].area_index;
  i32 i = list[levelIdx].area_level_index;
  const u8 mask = 0xe0;

  if (areaIdx != -1) {
    for (; i < ADataList[areaIdx].level_count - 1; i++) {
      i32 idx = ADataList[areaIdx].levels[i];
      if ((list[idx].flags & mask) == 0) {
        return &list[idx];
      }
    }
  }
  return level;
}

// FUNCTION: LEGOBATMAN 0x005fc2b0
void DumpAreaData(i32 mode, i32) {
  if (big_icon_scene != 0) {
    NuGScnRemove(big_icon_scene);
  }
  big_icon_scene = 0;
  if (area_scene != 0) {
    NuGScnRemove(area_scene);
  }
  area_scene = 0;
  if (vehicle_scene != 0) {
    NuGScnRemove(vehicle_scene);
  }
  vehicle_scene = 0;
  if (Unk0060fef0() & 1) {
    Unk00611070(0);
  }
  if (Unk0060fef0() & 2) {
    Unk00612c20(0);
  }
  Unk0061f890();
  Unk0061f5e0();
  Unk0059a080(mode);
  Unk00642490();
}

// FUNCTION: LEGOBATMAN 0x005fc350
i32 AreaFromMiniKitID(i32 minikitId) {
  i32 i;

  for (i = 0; i < AREACOUNT; i++) {
    if (ADataList[i].minikit_id == minikitId) {
      return i;
    }
  }

  return -1;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_area_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
  i16 model_id;                          // 0x0
  i16 count;                             // 0x2
} APICHARACTERMODELLIST;

extern struct apicharactermodellist_s *CurrentStoryCList;

extern struct apicharactermodellist_s *CurrentCList;

// from saga-pc legoapi/areas.cpp
// FUNCTION: LEGOBATMAN 0x005fc3c0
extern "C" i8 Area_CharIDInCurrentList(i32 character_id) {
  i32 index;
  if (CurrentCList != NULL) {
    for (index = 0; CurrentStoryCList[index].model_id != -1; ++index) {
      if (index >= 64) {
        break;
      }
      if (CurrentStoryCList[index].model_id == character_id) {
        return (i8)index;
      }
    }
  }
  return -1;
}

extern i16 *g_AreaIdList_aca5a8;
extern i32 g_AreaIdCount_aca5ac;

// FUNCTION: LEGOBATMAN 0x005fc400
void FUN_005fc400(u32 *cursor) {
  i32 i;
  *cursor = (*cursor + 3) & ~3;
  g_AreaIdList_aca5a8 = (i16 *)*cursor;
  g_AreaIdCount_aca5ac = 0;
  for (i = 0; i < AREACOUNT; i++) {
    if (*((char *)ADataList + i * 0xbc + 0x8e) == -1) {
      g_AreaIdList_aca5a8[g_AreaIdCount_aca5ac] = (i16)i;
      g_AreaIdCount_aca5ac++;
    }
  }
  if (g_AreaIdCount_aca5ac > 0) {
    *cursor = ((u32)(g_AreaIdList_aca5a8 + g_AreaIdCount_aca5ac) + 3) & ~3;
  } else {
    g_AreaIdList_aca5a8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005fc490
i32 Area_FindIdInList(i32 id) {
  if (g_AreaIdList_aca5a8 == NULL) {
    return -1;
  }
  for (i32 i = 0; i < g_AreaIdCount_aca5ac; i++) {
    if (g_AreaIdList_aca5a8[i] == id) {
      return i;
    }
  }
  return -1;
}

struct AreaView5fcbd0 {
  char pad0[0x7a];
  u8 req7a;
  char pad7b[0xbc - 0x7b];
};

struct AreaSaveView5fcbd0 {
  char pad0[2];
  u8 f2;
  char pad3[9];
};

extern AreaSaveView5fcbd0 *Game_AreaSave;

struct AreaPosView5fc4d0 {
  char pad0[8];
  i16 s8;
  i16 sa;
  i16 sc;
  i16 se;
  i16 s10;
  i16 s12;
  char pad14[0xdc - 0x14];
  i32 fdc;
};
struct AreaEntView5fc4d0 {
  char pad0[0x60];
  i16 s60[1];
  char pad62[0x85 - 0x62];
  u8 b85;
  char pad86[0xbc - 0x86];
};
struct AreaWorldInner5fc4d0 {
  char pad0[0xab];
  i8 bab;
};
struct AreaWorld5fc4d0 {
  char pad0[0x120];
  i32 f120;
  char pad124[8];
  AreaWorldInner5fc4d0 *p12c;
};
extern AreaWorld5fc4d0 *WORLD;

// STUB: LEGOBATMAN 0x005fc4d0
static void FUN_005fc4d0(AreaPosView5fc4d0 *v, i32 flag) {
  i32 id;
  v->fdc = 1;
  v->s12 = 0xb;
  id = WORLD->p12c->bab;
  if (flag != 0 && g_AreaIdList_aca5a8 != 0) {
    v->s10 = (i16)(g_AreaIdCount_aca5ac - 1);
    if (id != -1) {
      i32 r = Area_FindIdInList(id);
      if (r != -1) {
        v->s8 = v->sc + r;
        goto found;
      }
    }
  } else {
    v->s10 = (i16)(AREACOUNT - 1);
    if (id != -1) {
      v->s8 = v->sc + id;
      goto found;
    }
  }
  goto done;
found: {
  AreaEntView5fc4d0 *a = (AreaEntView5fc4d0 *)ADataList + id;
  i32 n = a->b85;
  i32 i;
  for (i = 0; i < n; i++) {
    if (a->s60[i] == WORLD->f120) {
      v->sa = v->se + i;
      return;
    }
  }
}
done:
  v->s8 = v->sc;
  v->sa = v->se;
}

struct AreaMenuView5fc600 {
  char pad0[8];
  i16 s8;
  i16 sa;
  u16 sc;
  u16 se;
  char pad10[0x34 - 0x10];
  i32 f34;
  i32 f38;
  char pad3c[0x64 - 0x3c];
  i32 f64;
  i32 f68;
};
extern i32 g_unk009629c4;
extern i32 ChallengeMode;
extern void *MissionSys;
extern LEVELDATA *LDataList;
void *Mission_Active(void *ms);
void Mission_Clear(void *ms);
void BackupMenu(void);
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d);

// STUB: LEGOBATMAN 0x005fc600
static void FUN_005fc600(AreaMenuView5fc600 *v, i32 flag) {
  i32 x = v->s8 - (i16)v->sc;
  i32 y = v->sa - (i16)v->se;
  i32 id;
  v->f34 = x;
  v->f38 = y;
  if (flag != 0 && g_AreaIdList_aca5a8 != 0) {
    id = g_AreaIdList_aca5a8[x];
  } else {
    id = x;
  }
  i32 n = ((AreaEntView5fc4d0 *)ADataList)[id].b85;
  if (y >= n) {
    v->f38 = n - 1;
  }
  v->s8 = (i16)(v->f34 + v->sc);
  v->sa = (i16)(v->f38 + v->se);
  if (v->f64 != 0) {
    if (Mission_Active(MissionSys) != 0) {
      g_unk009629c4 = -1;
      Mission_Clear(MissionSys);
    }
    ChallengeMode = 0;
    FUN_0060f100(&LDataList[((AreaEntView5fc4d0 *)ADataList)[id].s60[v->f38]],
                 -1, -1, 1);
  } else if (v->f68 != 0) {
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x005fcbd0
void FUN_005fcbd0(i32 v) {
  AreaSaveView5fcbd0 *save = Game_AreaSave;
  if (save != NULL) {
    for (i32 i = 0; i < AREACOUNT; i++) {
      u8 r = ((AreaView5fcbd0 *)ADataList)[i].req7a;
      if (r != 0 && v >= r && save[i].f2 == 0) {
        save[i].f2 = 1;
        save = Game_AreaSave;
      }
    }
  }
}
