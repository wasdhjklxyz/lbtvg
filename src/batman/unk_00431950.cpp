// batman/unk_00431950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00431950
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00431a10
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00431a30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00431950(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Get4_00431a60 {
  int pad0;
  int v;
  int Get();
};

// FUNCTION: LEGOBATMAN 0x00431a60
int Get4_00431a60::Get() { return v; }

struct EpisodeCheckGame {
  char pad0[0x7bd4];
  u16 v;
  char pad1[0x7be1 - 0x7bd6];
  u8 flag;
};
extern EpisodeCheckGame *g_unk009c59cc;

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00937260;
extern i32 BonusArea;
extern i32 GAMEDEMO;
struct Unk431ac0Ctr {
  i32 i;
  f32 f;
  f32 g;
};

// FUNCTION: LEGOBATMAN 0x00431ac0
f32 FUN_00431ac0(Unk431ac0Ctr *c, f32 delta) {
  if (c) {
    if (Cheat_IsOn(&g_unk00937260) && BonusArea == 0 && GAMEDEMO == 0) {
      f32 v = delta + c->f;
      c->f = v;
      if (v >= 1.0f) {
        if (c->i < 4) {
          c->i++;
          c->f = 0.5f;
          c->g = 0.0f;
        }
      } else if (v <= 0.0f) {
        if (c->i > -4) {
          c->i--;
          c->f = 0.5f;
          c->g = 0.0f;
        }
      }
    }
    return c->f;
  }
  return 0.0f;
}

extern f32 g_unk0093a4a8;
extern f32 g_unk0093a4a4;
extern f32 FRAMETIME;

// STUB: LEGOBATMAN 0x00431b90
f32 FUN_00431b90(Unk431ac0Ctr *c) {
  if (c == 0) {
    return 1.0f;
  }
  if (Cheat_IsOn(&g_unk00937260) && BonusArea == 0 && GAMEDEMO == 0) {
    i32 inc;
    if (1.0f > c->f && c->f > 1.0f - g_unk0093a4a8) {
      inc = 1;
    } else {
      inc = 0;
      if (!(c->f > 0.0f && g_unk0093a4a8 + 0.0 > c->f)) {
        return c->f;
      }
    }
    f32 t = c->g + FRAMETIME;
    c->g = t;
    if (g_unk0093a4a4 < t) {
      c->f = 0.5f;
      if (inc) {
        c->i += 1;
      } else {
        c->i += -1;
      }
      c->g = 0.0f;
      return c->f;
    }
  }
  return c->f;
}

// FUNCTION: LEGOBATMAN 0x00431d70
i32 GetGameU16_00431d70() { return g_unk009c59cc->v; }

struct AnimSfxObj {
  char pad0[0x50];
  void *model;
  char pad1[0x80 - 0x54];
  char position[0x9d0 - 0x80];
  i16 anim;
};
u32 AnimFlags(void *model, i32 animation);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

struct CHEAT_s;
struct Unk432380Obj {
  char pad0[0x24c];
  u8 b24c;
};
// GLOBAL: LEGOBATMAN 0x009370c0
extern CHEAT_s g_unk009370c0;
// GLOBAL: LEGOBATMAN 0x00941774
extern i16 g_unk00941774;
// GLOBAL: LEGOBATMAN 0x00941784
extern i16 g_unk00941784;
// GLOBAL: LEGOBATMAN 0x009417a4
extern i16 g_unk009417a4;
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_00426f80(Unk432380Obj *obj);

extern i32 g_unk00a96070;
extern char g_unk009cabdc[];
extern f32 g_unk00a95fe0, g_unk00a95fe4;
int NuStrCpy(char *dst, const char *src);
// STUB: LEGOBATMAN 0x00431d80
void InitGameBeforeConfig(void) {
  if (g_unk00a96070 != 0) {
    NuStrCpy(g_unk009cabdc, "BESLES-55135");
    g_unk00a95fe4 = 0.02f;
  } else {
    NuStrCpy(g_unk009cabdc, "BASLUS-21785");
    g_unk00a95fe4 = 1.0f / 60.0f;
  }
  g_unk00a95fe0 = g_unk00a95fe4;
}

// FUNCTION: LEGOBATMAN 0x00432380
i32 Unk_GetDefaultSfx(Unk432380Obj *obj, i32 sfx) {
  if (obj->b24c != 0xff) {
    if (Cheat_IsOn(&g_unk009370c0))
      return g_unk00941774;
    if (obj->b24c != 0xff && FUN_00426f80(obj))
      return g_unk009417a4;
  }
  if (sfx == -1)
    return g_unk00941784;
  return sfx;
}

struct GameObject_s;
void ReleaseTakeOver(GameObject_s *obj, i32 a);
void FUN_004b63a0(GameObject_s *obj);
void TightRope_Release(GameObject_s *obj);
void Obj00490af0ClearFlag(GameObject_s *obj);
void FUN_004fff00(GameObject_s *obj);
void FUN_00505aa0(GameObject_s *obj);
void FUN_004c6fa0(GameObject_s *obj, i32 arg);

// FUNCTION: LEGOBATMAN 0x00432420
void GameObject_Release_00432420(GameObject_s *obj, i32 flag) {
  FUN_004c6fa0(obj, 0);
  FUN_004b63a0(obj);
  TightRope_Release(obj);
  Obj00490af0ClearFlag(obj);
  FUN_004fff00(obj);
  if (flag != 0) {
    FUN_00505aa0(obj);
    ReleaseTakeOver(obj, 1);
  }
}

extern i32 VehicleArea;
extern i32 g_unk00aca57c;
extern f32 g_unk009652c8;
extern f32 g_unk00ab0848;
extern f32 AreaPickupScale;
extern char *WORLD;
i32 qrand(void);
i32 FUN_006338d0(char *world);
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);

struct Unk00432860Obj {
  char pad0[0x7c];
  f32 pos[3];
  char pad88[0x94 - 0x88];
  f32 f94;
  f32 f98;
  f32 f9c;
  char pada0[0xdc - 0xa0];
  u32 cdc;
  char pade0[0xfd - 0xe0];
  u8 bfd;
  char padfe[0x102 - 0xfe];
  u8 b102;
};

// FUNCTION: LEGOBATMAN 0x00432860
void FUN_00432860(Unk00432860Obj *obj) {
  if (obj->cdc > 0) {
    i32 area = VehicleArea;
    if (area != 0) {
      if (FUN_006338d0(WORLD) == 0) {
        g_unk00ab0848 = g_unk009652c8 + 1.0;
        return;
      }
      area = VehicleArea;
    }
    if (obj->b102 != 1) {
      if (area == 0)
        return;
    } else if (area == 0) {
      AddGameDebris(*(void **)(WORLD + 0x138), 0x16, (nuvec_s *)obj->pos);
      if (VehicleArea == 0 && g_unk00aca57c == 0)
        return;
    }
    obj->f94 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f98 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f9c += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->bfd = 0;
  }
}

struct Unk432c60Blk {
  u32 w[7];
};

struct Unk432c60Obj {
  char pad0[0x3cc];
  u8 b3cc;
  char b3cd;
  char pad3ce[0x3e8 - 0x3ce];
  Unk432c60Blk blk;
  char pad404[0x490 - 0x404];
  u32 c490;
  char pad494[0x1144 - 0x494];
  char *item;
  char pad1148[0x1410 - 0x1148];
  u32 fpad : 25;
  u32 fbit : 1;
  char pad1414[0x1428 - 0x1414];
  u32 c1428;
  char pad142c[0x143c - 0x142c];
  u32 c143c;
  char pad1440[0x15b0 - 0x1440];
  i16 id;
};
char *Unk_FindItemByIds(i32 id);
char *Unk_FindItemByIdReverse(i32 id, i32 useMask);
void FUN_00427150(Unk432c60Obj *obj);

// STUB: LEGOBATMAN 0x00432c60
void FUN_00432c60(Unk432c60Obj *obj, i32 flag) {
  char *old = obj->item;
  if (old) {
    if (flag) {
      obj->item = Unk_FindItemByIdReverse(obj->id, 1);
      if (obj->item == 0) {
        obj->item = Unk_FindItemByIds(obj->id);
      }
    } else {
      obj->item = Unk_FindItemByIds(obj->id);
    }
  } else {
    obj->item = 0;
  }
  if (old != obj->item) {
    u32 c = obj->c143c;
    u8 a = obj->b3cc;
    char b = obj->b3cd;
    u32 bit = obj->fbit;
    Unk432c60Blk blk = obj->blk;
    u32 d = obj->c1428;
    u32 e = obj->c490;
    FUN_00427150(obj);
    obj->b3cd = b;
    obj->fbit = bit;
    obj->c143c = c;
    obj->b3cc = a;
    obj->blk = blk;
    obj->c1428 = d;
    obj->c490 = e;
  }
}

// FUNCTION: LEGOBATMAN 0x00432df0
void AnimSfxPlay_00432df0(AnimSfxObj *obj, void *position) {
  if (AnimFlags(obj->model, obj->anim) & 0x1000000) {
    if (position != 0) {
      GameAudio_PlaySfx(0x70, position, 0, 0);
    } else {
      GameAudio_PlaySfx(0x71, obj->position, 0, 0);
    }
  }
}

extern void *g_unk009ca7a4;
extern void *g_unk009ca874;
extern void *g_unk009ca8a0;
extern void *g_unk009ca838;
i32 FUN_00503f10(void);
i32 FUN_00508840();
i32 FUN_0050c0f0();
struct Unk432eb0World {
  char pad0[0x12c];
  void *level;
};
extern "C" i32 Players_AveragePos(f32 *position, void *socket_position);
Unk432eb0World *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x00432eb0
i32 NearbyPlayerCheck_00432eb0() {
  Unk432eb0World *w = WorldInfo_CurrentlyActive();
  struct {
    i32 a[14];
  } sock;
  struct {
    f32 x, y, z;
  } pos;
  if (Players_AveragePos((f32 *)&pos, &sock)) {
    if (w->level == g_unk009ca7a4 && pos.z < -20.0f) {
      return 1;
    }
    if (w->level == g_unk009ca874 && FUN_0050c0f0() == 1) {
      return 1;
    }
    if (w->level == g_unk009ca8a0 && FUN_00503f10() == 1) {
      return 1;
    }
    if (w->level == g_unk009ca838 && FUN_00508840() == 1) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00433140
int ReturnZero_00433140() { return 0; }

struct EpisodeCheckEntry {
  char pad0[4];
  u16 id;
};

struct EpisodeCheckObj {
  char pad0[0xc9];
  u8 active;
  char pad1[0x128 - 0xca];
  u16 id;
};

extern i32 g_unk009c5a00;
extern EpisodeCheckEntry *EDataList;
extern i32 EPISODECOUNT;

struct CharDataView {
  char pad0[4];
  u32 flags;
};

struct CharDataBlock {
  char pad0[0x13c];
  u32 f13c;
  u32 out;
  u32 f144;
  u32 f148;
  char pad1[0x150 - 0x14c];
  u8 f150;
  char pad2[0x235 - 0x151];
  i8 f235;
  char pad3;
  i8 f237;
  char pad4[0x240 - 0x238];
};

extern "C" i32 SecurityDoorType_Find(char *name);
extern "C" i32 FUN_00641230(i32 a, i32 b);
extern CharDataView *CDataList;
extern CharDataBlock *GCDataList;
extern i32 CHARCOUNT;
extern u32 g_unk00acb834;
extern i8 g_unk009ce749;
extern i8 g_unk009ce74a;
extern i16 g_unk00936438;

// FUNCTION: LEGOBATMAN 0x00433600
void CharFlagsUpdate_00433600() {
  CharDataBlock *g = GCDataList;
  CharDataView *c = CDataList;
  i32 noDoor = SecurityDoorType_Find("NoDoor");
  i32 loveHearts = SecurityDoorType_Find("LoveHearts");
  i32 i;

  g_unk00acb834 |= 0x3ffff;
  for (i = 0; i < CHARCOUNT; i++, c = (CharDataView *)((char *)c + 0x48), g++) {
    u32 f;
    u32 h;
    if (c->flags & 0x2000) {
      continue;
    }
    if (FUN_00641230(i, 2))
      g->out |= 1;
    if (FUN_00641230(i, 4))
      g->out |= 2;
    if (FUN_00641230(i, 8))
      g->out |= 4;
    if (FUN_00641230(i, 1))
      g->out |= 8;
    if (FUN_00641230(i, 0x80))
      g->out |= 0x10;
    if (FUN_00641230(i, 0x40))
      g->out |= 0x20;
    if (FUN_00641230(i, 0x20))
      g->out |= 0x40;
    if (FUN_00641230(i, 0x10))
      g->out |= 0x80;
    f = g->f13c;
    if (f & 0x400000)
      g->out |= 0x100;
    if (f & 0x4000000)
      g->out |= 0x200;
    if (f & 0x800000)
      g->out |= 0x400;
    h = g->f148;
    if (h & 0x4000000)
      g->out |= 0x800;
    if (f & 0x1000000) {
      u8 v = g->f237;
      if (v == g_unk009ce749)
        g->out |= 0x1000;
      if (v == g_unk009ce74a)
        g->out |= 0x2000;
    }
    if (g->f150 & 1)
      g->out |= 0x4000;
    if (h & 0x40000000)
      g->out |= 0x80;
    if (g->f144 & 0x40000)
      g->out |= 1;
    if (g->f235 == noDoor)
      g->out |= 0x20000;
    if (g->f235 == loveHearts)
      g->out |= 0x10000;
    if (i == g_unk00936438)
      g->out |= 0x8000;
  }
}

// FUNCTION: LEGOBATMAN 0x004338a0
i32 EpisodeObjMatchesFirst(EpisodeCheckObj *obj) {
  if (g_unk009c5a00 != 0 && g_unk009c59cc->flag == 0 && obj->active != 0 &&
      EPISODECOUNT > 0 && obj->id == EDataList->id) {
    return 1;
  }
  return 0;
}

extern char **TTab;
extern char *g_unk00acb7f0;
extern i16 g_unk009cd6f8;
i32 NuStrCpy(char *dst, const char *src);

struct Vec433c40 {
  f32 x, y, z;
};
void NuVecRotateY(Vec433c40 *v, Vec433c40 *v0, i32 a);
i32 AddGameDebris(void *system, i32 type, Vec433c40 *position);

// FUNCTION: LEGOBATMAN 0x00433c40
void FUN_00433c40(char *obj) {
  if ((*(u8 *)(obj + 0x1fc) & 0x80) && VehicleArea == 0) {
    char *p54 = *(char **)(obj + 0x54);
    u32 flags = *(u32 *)(*(char **)(p54 + 0x24) + 0x13c);
    if ((flags & 0x4000000) && (*(u8 *)(obj + 0x1310) & 0x20) &&
        *(u8 *)(obj + 0x9db) == 0xff && !(*(u32 *)(p54 + 4) & 0x40002000) &&
        !(flags & 0x101000)) {
      f32 best = -100.0f;
      Vec433c40 pos;
      pos.x = *(f32 *)(obj + 0x5c);
      pos.y = *(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8) +
              *(f32 *)(obj + 0x60) + 0.05f;
      pos.z = *(f32 *)(obj + 0x64);
      i32 i = 0;
      f32 *p = (f32 *)(obj + 0xbd0);
      for (; i < 20; i++, p += 16) {
        if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x174) &
            (1 << i)) {
          Vec433c40 tmp;
          tmp.x = p[-2] - *(f32 *)(obj + 0x5c);
          tmp.z = p[0] - *(f32 *)(obj + 0x64);
          NuVecRotateY(&tmp, &tmp, -(i32) * (u16 *)(obj + 0x246));
          if (tmp.z > best) {
            best = tmp.z;
            pos.x = p[-2];
            pos.z = p[0];
          }
        }
      }
      AddGameDebris(*(void **)(WORLD + 0x138), 0x85, &pos);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00434090
void FUN_00434090(char *dst) {
  char *s = g_unk00acb7f0;
  if (s == 0)
    s = TTab[g_unk009cd6f8];
  NuStrCpy(dst, s);
}

struct CheatSysView434e90 {
  char **entries;
  i32 count;
};
extern CheatSysView434e90 *CheatSystem;

void UnlockCheat(i32 cheat);
void FUN_004eced0(i32 n);
i32 Cheat_SetOn(void *cheat, i32 on, i32 unused);

void FUN_004ecea0(i32 n);

// STUB: LEGOBATMAN 0x00434da0
void FUN_00434da0() {
  i32 i = 0;
  i32 n = 0;
  CheatSysView434e90 *cs = CheatSystem;
  for (; i < cs->count; i++) {
    char *c = *(char **)((char *)cs->entries + i * 0x1c);
    if (c && !((*(u64 *)(c + 8)) & 0x1000000)) {
      UnlockCheat(i);
      FUN_004ecea0(n);
      cs = CheatSystem;
      char *e = (char *)cs->entries + i * 0x1c + 0xf;
      if (*e != -1) {
        i32 k = *e * 3;
        if (!(((char *)g_unk009c59cc)[k * 4 + 0x77df] & 1)) {
          ((char *)g_unk009c59cc)[*e * 3 * 4 + 0x77df] |= 1;
          cs = CheatSystem;
        }
      }
      n++;
    }
  }
  i32 m1 = -1;
  *(i32 *)((char *)g_unk009c59cc + 0x7b98) = m1;
  *(i32 *)((char *)g_unk009c59cc + 0x7b9c) = m1;
  *(i32 *)((char *)g_unk009c59cc + 0x7ba0) = m1;
}

// STUB: LEGOBATMAN 0x00434e90
void Cheats_UnlockFlagged_00434e90() {
  i32 n = 0;
  i32 i = 0;
  CheatSysView434e90 *cs = CheatSystem;
  for (; i < cs->count; i++) {
    char *c = *(char **)((char *)cs->entries + i * 0x1c);
    if (c && ((*(u64 *)(c + 8)) & 0x2000000)) {
      UnlockCheat(i);
      FUN_004eced0(n);
      cs = CheatSystem;
      c = *(char **)((char *)cs->entries + i * 0x1c);
      if ((*(u64 *)(c + 8)) & 0x2000000) {
        Cheat_SetOn(c, 1, 1);
        cs = CheatSystem;
      }
      n++;
    }
  }
  *(i32 *)((char *)g_unk009c59cc + 0x7ba8) = -1;
  *(i32 *)((char *)g_unk009c59cc + 0x7bac) = -1;
  *(i32 *)((char *)g_unk009c59cc + 0x7bb0) = -1;
}

extern char *g_unk00ab3960;
extern char *g_unk00ab3964;
extern const f32 g_unk00851af4;
extern const f32 g_unk00850fa4;
void NewBuzz(void *pad, f32 duration, i32 a);
void NewRumble(void *pad, f32 strength, i32 a);

// FUNCTION: LEGOBATMAN 0x00436ad0
void FUN_00436ad0(char *obj, i32 mode) {
  if (mode == 1) {
    u8 flags = obj[0x216];
    if (flags != 0xff) {
      if (flags & 1) {
        if (g_unk00ab3960 != 0) {
          NewBuzz(**(void ***)(g_unk00ab3960 + 0x112c), g_unk00851af4, 0);
          NewRumble(**(void ***)(g_unk00ab3960 + 0x112c), g_unk00850fa4, 0);
        }
      }
      if (obj[0x216] & 2) {
        if (g_unk00ab3964 != 0) {
          NewBuzz(**(void ***)(g_unk00ab3964 + 0x112c), g_unk00851af4, 0);
          NewRumble(**(void ***)(g_unk00ab3964 + 0x112c), g_unk00850fa4, 0);
        }
      }
    }
  }
}

extern "C" char *ADataList;
extern "C" i32 AREACOUNT;
extern "C" void FUN_00434630(char *world);
extern "C" void FUN_00496420(void);

// FUNCTION: LEGOBATMAN 0x00436c80
void FUN_00436c80(i32 flag) {
  i32 i;
  for (i = 0; i < AREACOUNT; i++) {
    if (flag == 0 || *(u16 *)(ADataList + i * 0xbc + 0x8c) != 0) {
      ((char *)g_unk009c59cc)[i * 12 + 0x77da] = 1;
      ((char *)g_unk009c59cc)[i * 12 + 0x77db] = 1;
      u16 n = *(u16 *)(ADataList + i * 0xbc + 0x8c);
      if (n > 0) {
        *(f32 *)((char *)g_unk009c59cc + i * 12 + 0x77e0) = (f32)((f64)n - 0.5);
      }
      if (flag != 0) {
        ((char *)g_unk009c59cc)[i * 12 + 0x77df] |= 2;
      }
    }
  }
  ((char *)g_unk009c59cc)[3] = 1;
  if (WORLD != 0 && *(i32 *)(WORLD + 0x12c) != 0 &&
      (*(u32 *)(*(char **)(WORLD + 0x12c) + 0x64) & 0x1000000) != 0) {
    FUN_00434630(WORLD);
  }
  FUN_00496420();
}
