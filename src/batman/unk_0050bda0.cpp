// batman/unk_0050bda0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0050bda0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0050bdc0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x0050be00
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x0050bfc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0050c080
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0050c0a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0050c0c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0050bda0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_0050be00(f32 a) { return NuASin(a); }

extern i32 g_unk009cf408;

extern char g_unk009cf404;
// FUNCTION: LEGOBATMAN 0x0050c0f0
bool FUN_0050c0f0() { return g_unk009cf404 != 0; }

extern char g_unk009cf3bc[];
extern char g_unk009cf3cc;
i32 NuRand(void *rand);

// STUB: LEGOBATMAN 0x0050c8d0
static i32 FUN_0050c8d0(i32 exclude, i32 value) {
  i32 list[16];
  i32 count = 0;
  i32 i;
  for (i = 0; i < g_unk009cf3cc; i++) {
    if (i != exclude && g_unk009cf3bc[i] == value) {
      list[count++] = i;
    }
  }
  if (count != 0) {
    return list[NuRand(0) % count];
  }
  return -1;
}

struct Unk0050d330Sp {
  char pad[0xc];
};
struct Unk0050d330Mtx {
  f32 m[16];
};
extern Unk0050d330Sp g_unk009cf23c[][16];
extern i16 g_unk009cf3f8;
extern i16 g_unk009cf3fa;
extern i16 g_unk009cf3fc;
extern i16 g_unk009cf3fe;
extern i16 g_unk009cf400;
Unk0050d330Mtx *NuSpecialGetDrawMtx(Unk0050d330Sp *sp);
i32 NuSpecialDrawAt(Unk0050d330Sp *sp, Unk0050d330Mtx *mtx);

// STUB: LEGOBATMAN 0x0050d330
void FUN_0050d330(void) {
  for (i32 i = 0; i < g_unk009cf3cc; i++) {
    Unk0050d330Mtx m = *NuSpecialGetDrawMtx(&g_unk009cf23c[0][i]);
    i32 bit = 1 << i;
    if (bit & g_unk009cf3fe) {
      if (i != 5 && i != 6 && i != 9 && i != 10)
        NuSpecialDrawAt(&g_unk009cf23c[0][i], &m);
    } else if (bit & g_unk009cf400) {
      NuSpecialDrawAt(&g_unk009cf23c[1][i], &m);
    } else if (bit & g_unk009cf3fc) {
      NuSpecialDrawAt(&g_unk009cf23c[-1][i], &m);
    } else if (bit & g_unk009cf3fa) {
      NuSpecialDrawAt(&g_unk009cf23c[-2][i], &m);
    } else if (bit & g_unk009cf3f8) {
      NuSpecialDrawAt(&g_unk009cf23c[-3][i], &m);
    }
  }
}

struct WORLDINFO_s;
struct Unk0050d450World {
  char pad0[0x2bf8];
  void *aiSys;
};
struct Unk0050d450Owner {
  char pad0[0x244];
  char *f244;
};
struct Unk0050d450Area {
  char pad0[0x38];
  Unk0050d450Owner *f38;
};
struct Unk0050d450Boss {
  char pad0[0x278];
  i32 lo;
  i32 hi;
};
struct Unk0050d450Msg {
  char pad0[0x28];
  f32 f28;
};
struct Unk0050db90Obj;
struct Unk0050db90Tgt;
extern Unk0050db90Obj *g_unk009c9fd0;
extern Unk0050db90Tgt *g_unk009ca264;
extern Unk0050d450Area *g_unk009ca160;
extern Unk0050d450Area *g_unk009ca164;
extern Unk0050d450Area *g_unk009ca168;
extern void *gizaimessagesys;
extern f32 g_unk00851120;
Unk0050db90Obj *GetNamedGameObject(void *sys, char *name);
Unk0050db90Tgt *CheckGizAIMessage(void *sys, const char *name, void *msg);
Unk0050d450Area *AISysFindArea(void *sys, char *name);

// STUB: LEGOBATMAN 0x0050d450
void SlumsD_Update(WORLDINFO_s *world_) {
  Unk0050d450World *world = (Unk0050d450World *)world_;
  if (g_unk009c9fd0 == 0) {
    g_unk009c9fd0 = GetNamedGameObject(world->aiSys, "killermoth_BOSS");
  }
  if (g_unk009ca264 == 0) {
    g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "BossPhase", 0);
  }
  if (g_unk009ca160 == 0) {
    g_unk009ca160 = AISysFindArea(world->aiSys, "AREA_HOVERHACK");
  }
  if (g_unk009ca164 == 0) {
    g_unk009ca164 = AISysFindArea(world->aiSys, "AREA_HOVERHACKR");
  }
  if (g_unk009ca168 == 0) {
    g_unk009ca168 = AISysFindArea(world->aiSys, "AREA_HOVERHACKL");
  }
  Unk0050d450Msg *msg = (Unk0050d450Msg *)g_unk009ca264;
  if (msg != 0 && msg->f28 == g_unk00851120) {
    Unk0050d450Boss *boss = (Unk0050d450Boss *)g_unk009c9fd0;
    if (boss != 0 && g_unk009ca160 != 0 && g_unk009ca160->f38 != 0 &&
        g_unk009ca164 != 0 && g_unk009ca164->f38 != 0 && g_unk009ca168 != 0 &&
        g_unk009ca168->f38 != 0) {
      i32 lo = boss->lo;
      i32 hi = boss->hi;
      g_unk009cf408 = 0;
      if (((__int64)(1 << (((char *)g_unk009ca160 - g_unk009ca160->f38->f244) >>
                           6)) &
           (((__int64)hi << 32) | (u32)lo)) != 0) {
        g_unk009cf408 = 1;
      }
      if (((__int64)(1 << (((char *)g_unk009ca164 - g_unk009ca164->f38->f244) >>
                           6)) &
           (((__int64)hi << 32) | (u32)lo)) != 0) {
        g_unk009cf408 = 1;
      }
      if (((__int64)(1 << (((char *)g_unk009ca168 - g_unk009ca168->f38->f244) >>
                           6)) &
           (((__int64)hi << 32) | (u32)lo)) != 0) {
        g_unk009cf408 = 1;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050d6a0
i32 GetUnk009cf408(void) { return g_unk009cf408; }

struct Unk0050db90Inner {
  char pad0[0xc];
  char *p0c;
};
struct Unk0050db90Mid {
  char pad0[8];
  Unk0050db90Inner *p08;
  Unk0050db90Inner *p0c;
};
struct Unk0050db90Obj {
  char pad0[0x50];
  Unk0050db90Mid *p50;
};
struct Unk0050db90Out {
  char pad0[0x10];
  f32 f10;
  f32 f14;
  char pad18[0x22];
  i16 s3a;
  char pad3c[6];
  i16 s42;
  f32 f44;
};
struct Unk0050db90Tgt {
  char pad0[0x28];
  f32 f28;
};
extern f32 g_unk009cf564;
extern f32 g_unk00945724;
extern f32 FRAMETIME;

// STUB: LEGOBATMAN 0x0050db90
void FUN_0050db90(Unk0050db90Obj *obj, Unk0050db90Out *out) {
  f32 t = 0.0f;
  if (g_unk009c9fd0 == 0 || obj == g_unk009c9fd0) {
    f32 x = FRAMETIME * 30.0;
    Unk0050db90Mid *p = obj->p50;
    if (*(i32 *)((char *)p->p0c + 0xc) != 0) {
      x *= (f32) * (char *)(*(char **)((char *)p->p08 + 0xc) + 0xe) / 30.0;
    }
    g_unk009cf564 += x;
    if (g_unk009cf564 >= g_unk00945724) {
      g_unk009cf564 = g_unk009cf564 - (g_unk00945724 - 1.0);
    }
    if (g_unk009ca264 != 0) {
      t = g_unk009ca264->f28 / 47.0;
    }
    out->f14 = out->f10 = g_unk009cf564;
    out->s42 = 6;
    out->s3a = 3;
    out->f44 = t;
  }
}

struct nuvec_s;
struct GameObject_s;
struct Unk0050dcd0Obj {
  char pad0[0x30];
  f32 x30;
  f32 y34;
  char pad38[0x48];
  char vel80[0x28];
  f32 fa8;
  char pada8[0x148 - 0xac];
  u32 flags148;
  char pad14c[0x22c - 0x14c];
  f32 f22c;
};
extern char g_unk009c59e4[];
extern f32 brickimpactwait;
f32 NuVecMagSqr(nuvec_s *v);
f32 NuVecMag(nuvec_s *v);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

// FUNCTION: LEGOBATMAN 0x0050dcd0
void FUN_0050dcd0(Unk0050dcd0Obj *obj) {
  f32 grav = NuVecMagSqr((nuvec_s *)g_unk009c59e4);
  f32 t = obj->f22c + 1.0;
  obj->f22c = t;
  if (t > 3.0f) {
    obj->flags148 |= 2;
    f32 h = GameShadow(0, (nuvec_s *)&obj->x30, 2.0f, 0);
    obj->y34 = h;
    obj->fa8 = h;
  }
  nuvec_s *vel = (nuvec_s *)obj->vel80;
  if (NuVecMagSqr(vel) < grav) {
    NuVecAdd(vel, (nuvec_s *)g_unk009c59e4, vel);
  }
  if (brickimpactwait <= 0.0f) {
    f32 mag = NuVecMag(vel);
    if (mag > 0.0f) {
      if (mag > 1.0f) {
        mag = 1.0f;
      }
      GameAudio_PlaySfxAndSetVolume(
          0x50, (nuvec_s *)&obj->x30,
          NuSinApprox(0x4000 - (i32)((1.0f - mag) * -16384.0)));
    }
  }
}
