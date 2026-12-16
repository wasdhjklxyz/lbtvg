// gameapi/unk_0065c4a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0065c4a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0065c4a0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern i32 g_unk00960574;

// FUNCTION: LEGOBATMAN 0x0065c4c0
i32 Unk_0065c4c0(char *obj) {
  char *p = *(char **)(obj + 0x1144);
  if (p != 0 && (*(u8 *)(p + 0x14) & 0x10) != 0) {
    return 1;
  }
  char *a = *(char **)(*(char **)(obj + 0x54) + 0x24);
  if ((*(u32 *)(a + 0x148) & 0x40000000) != 0) {
    return 1;
  }
  return (*(u8 *)(a + 0x144) >> 4) & 1;
}

// FUNCTION: LEGOBATMAN 0x0065c500
i32 Unk_0065c500(char *obj) {
  if (g_unk00960574 != -1 && *(signed char *)(obj + 0x9db) == g_unk00960574 &&
      *(char *)(obj + 0x9d9) == 0) {
    return 1;
  }
  return 0;
}

extern f32 g_unk009677fc;
extern f32 g_unk00967800;

struct nuvec_s;
struct GameObject_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void FUN_005a2f40(GameObject_s *object);
struct Obj0065c530 {
  char pad0[0x80];
  char pos[0x908];
  f32 f988;
  char pad98c[0x4d];
  char b9d9;
};

// FUNCTION: LEGOBATMAN 0x0065c530
void FUN_0065c530(Obj0065c530 *obj) {
  obj->f988 = 1.0f;
  obj->b9d9 = 2;
  GameAudio_PlaySfx(0xbb, (nuvec_s *)obj->pos, 0, 0);
  FUN_005a2f40((GameObject_s *)obj);
}

extern f32 FRAMETIME;
struct Obj631c70;
void FUN_00631c70(Obj631c70 *obj);
struct Obj0065c570 {
  char pad0[0x988];
  f32 f988;
  char pad98c[0x4d];
  char b9d9;
  void Tick();
};

// FUNCTION: LEGOBATMAN 0x0065c570
void Obj0065c570::Tick() {
  f32 t = f988 - FRAMETIME;
  f988 = t;
  if (t <= 0.0f) {
    b9d9 = 0;
    FUN_00631c70((Obj631c70 *)this);
  }
}

// FUNCTION: LEGOBATMAN 0x0065c5b0
f32 Unk_0065c5b0(char *obj) {
  char *a = *(char **)(obj + 0x54);
  if ((*(u32 *)(a + 4) & 0x2000) == 0 &&
      (*(u32 *)(*(char **)(a + 0x24) + 0x148) & 0x10000000) == 0)
    return g_unk009677fc;
  return g_unk00967800;
}

// GLOBAL: LEGOBATMAN 0x00869f28
extern const f64 g_unk00869f28;

struct Obj0065c5e0 {
  u8 pad0[0x60];
  f32 f60;
  u8 pad64[0xa8 - 0x64];
  f32 fa8;
  u8 padac[0x220 - 0xac];
  f32 f220;
  u8 pad224[0x1524 - 0x224];
  f32 f1524;
  f32 f1528;
  i32 Check();
};

// FUNCTION: LEGOBATMAN 0x0065c5e0
i32 Obj0065c5e0::Check() {
  f32 x = f1524 * fa8 + f60;
  f32 y = f1528 * fa8 + f60;
  f32 d = f220 - x;
  if (d > 0.0f) {
    f32 s = Unk_0065c5b0((char *)this);
    y = (y - x) * s;
    y = y + g_unk00869f28;
    return y < d;
  }
  return 0;
}

extern "C" f32 *AnimPlaying(void *packet, i32 animation, i32 target,
                            i32 source);
extern f32 FRAMETIME;
extern i16 ClimbDefault;
extern i16 g_unk009618d0;
extern i16 g_unk00961a94;
extern i16 g_unk00961a98;
extern i16 g_unk00961aa0;
extern i16 (*g_unk00ad1dc4)(void *);
extern f32 g_unk00851124;
extern f32 g_unk00851af4;
struct Obj65c720Tab {
  char pad0[0xc];
  i32 *tbl;
};
struct Obj65c720Aux {
  char pad0[0x28];
  f32 f28;
};
struct Obj65c720 {
  char pad0[8];
  char pkt[0x48];
  Obj65c720Tab *p50;
  char pad54[0x964 - 0x54];
  f32 f964;
  char pad968[0x998 - 0x968];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 f9d0;
  char pad9d2[0x112c - 0x9d2];
  Obj65c720Aux *p112c;
};

// STUB: LEGOBATMAN 0x0065c720
void FUN_0065c720(Obj65c720 *p) {
  if (p->f964 > 0.0f) {
    p->f998 = 0.0f;
    i16 a = g_unk00961aa0;
    if (a != -1 && p->p50->tbl[a] != 0) {
    } else {
      a = g_unk00961a98;
      if (a != -1 && p->p50->tbl[a] != 0) {
      } else {
        a = g_unk00961a94;
      }
    }
    p->f9d0 = a;
  } else {
    if (p->f998 > 0.0f) {
      if (AnimPlaying(p->pkt, p->f9d0, 0, 0))
        p->f998 = p->f998 - FRAMETIME;
    } else {
      i16 a = g_unk00961a98;
      if (p->p112c->f28 > 0.0f && a != -1 && p->p50->tbl[a] != 0) {
        p->f9d0 = a;
        p->f998 = g_unk00851124;
      } else {
        p->f9d0 = g_unk00961a94;
        p->f998 = g_unk00851af4;
      }
    }
    if (p->p50->tbl[p->f9d0] == 0) {
      if (g_unk00ad1dc4)
        p->f9d0 = g_unk00ad1dc4(p);
      if ((u16)p->f9d0 == 0xffff || p->p50->tbl[p->f9d0] == 0) {
        p->f9d0 = g_unk009618d0;
        if ((u16)g_unk009618d0 == 0xffff || p->p50->tbl[g_unk009618d0] == 0)
          p->f9d0 = ClimbDefault;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0065c880
i32 FUN_0065c880(char *obj) {
  if ((*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x2000) == 0 &&
      *(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x9db) == 0xff &&
      (*(u8 *)(obj + 0x253) != 0 ||
       (*(u8 *)(obj + 0x24f) == 4 &&
        *(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220)))) {
    if (*(f32 *)(obj + 0x220) - (*(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8) +
                                 *(f32 *)(obj + 0x60)) >
        *(f32 *)(obj + 0x1e0) * 0.5) {
      return 1;
    }
  }
  return 0;
}

struct Pad0065c900 {
  int x;
};
struct Stats0065c900 {
  char pad0[0xb0];
  f32 fb0;
};
struct Info0065c900 {
  char pad0[0x24];
  Stats0065c900 *p24;
};
struct Obj0065c900 {
  char pad0[0x54];
  Info0065c900 *p54;
  char pad1[0x6c - 0x58];
  f32 f6c;
  char pad2[0x1fc - 0x70];
  u32 flags;
  char pad3[0x112c - 0x200];
  Pad0065c900 **pads;
};
void NewRumble(Pad0065c900 *pad, f32 strength, i32 b);
void NewBuzzFrames(Pad0065c900 *pad, i32 frames, i32 b);

// FUNCTION: LEGOBATMAN 0x0065c900
void FUN_0065c900(Obj0065c900 *o) {
  if (o != 0 && (o->flags & 0x80) != 0) {
    f32 t = o->f6c;
    f32 a;
    *(u32 *)&a = *(u32 *)&t & 0x7fffffff;
    f32 v = (f32)(a / o->p54->p24->fb0 * 0.15f + 0.25);
    if (v > 1.0f) {
      v = 1.0f;
    }
    NewRumble(*o->pads, v, 0);
    NewBuzzFrames(*o->pads, 1, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0065ca80
i32 Unk0065ca80(char *obj, f32 *out) {
  f32 z;
  out[0] = *(f32 *)(obj + 0x1458);
  z = *(f32 *)(obj + 0x1460);
  out[2] = z;
  if (out[0] == 0.0f && z == 0.0f) {
    return 0;
  }
  return 1;
}

struct AnimInfo0065cc10 {
  char pad0[0xb0];
  f32 speed;
};

struct AnimSet0065cc10 {
  char pad0[0x24];
  AnimInfo0065cc10 *info;
};

struct Obj0065cc10 {
  char pad0[0x50];
  void *model;
  AnimSet0065cc10 *anims;
};

extern i16 g_anim0065cc10;
f32 AnimSpeedZ(void *model, i32 animation);

extern u8 g_unk0096274c[];
struct Vec0065cad0 {
  f32 x, y, z;
};
extern Vec0065cad0 v000;
extern i32 (*g_unk00967808)(char *obj, Vec0065cad0 *v);
i32 NuAtan2D(f32 dx, f32 dy);

// STUB: LEGOBATMAN 0x0065cad0
i32 FUN_0065cad0(char *obj) {
  Vec0065cad0 v;
  if ((*(u8 *)(obj + 0x1fc) & 0x80) != 0 && g_unk00960574 != -1 &&
      *(signed char *)(obj + 0x9db) == g_unk00960574) {
    signed char idx = *(signed char *)(obj + 0x24f);
    if (idx >= 0) {
      if (idx < 0x11 && (g_unk0096274c[idx * 28] & 8) != 0) {
        v = v000;
        if (g_unk00967808 != 0 && g_unk00967808(obj, &v) != 0) {
          u32 ang = (u16)NuAtan2D(v.x, v.z);
          f32 d = NuFsqrt(v.x * v.x + v.z * v.z);
          u16 a = (u16)ang;
          char *p = *(char **)(obj + 0x54);
          *(f32 *)(obj + 0x1440) +=
              NuSinApprox(a) * d * *(f32 *)(*(char **)(p + 0x24) + 0xb0);
          *(f32 *)(obj + 0x1448) += NuSinApprox(a + 0x4000) * d *
                                    *(f32 *)(*(char **)(p + 0x24) + 0xb0);
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0065cc10
f32 Obj_GetAnimSpeed(Obj0065cc10 *obj) {
  f32 speed = AnimSpeedZ(obj->model, g_anim0065cc10);
  if (!(speed <= 0.0f)) {
    return speed;
  }
  return (f32)(obj->anims->info->speed * 0.6666666865348816);
}
