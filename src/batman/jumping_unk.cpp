// batman/jumping_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <stddef.h>

static i32 NuASin(f32 sin);

// STUB: LEGOBATMAN 0x004b7cf0
i16 Jumping_AcosFromSin(f32 s) { return -NuASin(s) + 0x4000; }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004b7f00
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x004b7f40
static void NuMtxSetRotationXInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004b8000
static void NuMtxRotateXInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004b8100
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004b8200
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004b7b00
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004b7b20
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004b7b60
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x004b7d20
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004b7de0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004b7e00
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004b7e20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004b7e50
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x004b7e80
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x004b7eb0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x004b7ed0
static f32 NuVecDotInline(f32 *a, f32 *b);

char DefinedLocators_FindIX(char *name);

struct Unk4b8340Vec {
  f32 x, y, z;
  f32 Dot(Unk4b8340Vec *o);
  void Scale(Unk4b8340Vec *out, f32 s);
};

// STUB: LEGOBATMAN 0x004b8300
void Unk4b8340Vec::Scale(Unk4b8340Vec *out, f32 s) {
  __declspec(align(16)) Unk4b8340Vec unused;
  out->x = x * s + unused.x * 0.0f;
  out->y = y * s;
  out->z = z * s;
}

// FUNCTION: LEGOBATMAN 0x004b8340
f32 Unk4b8340Vec::Dot(Unk4b8340Vec *o) {
  return o->y * y + o->x * x + o->z * z;
}
struct ThisRet {
  void *Self();
};
// FUNCTION: LEGOBATMAN 0x004b8370
void *ThisRet::Self() { return this; }

// FUNCTION: LEGOBATMAN 0x004b83c0
f32 InverseLerpFactor(f32 a, f32 b, f32 c) {
  if (b != c) {
    return (a - b) / (c - b);
  }
  if (c > 0.0f) {
    return a / c;
  }
  return 1.0f;
}

struct JumpLinkView {
  char pad0[0x1160];
  i32 f1160;
  i32 f1164;
  i32 f1168;
  i32 f116c;
};

struct TurnView;
extern TurnView *Player[];
extern f32 g_9cb05c;
struct AvgView {
  char pad0[0x1fc];
  u8 b1fc;
  char pad1fd[0x10d8 - 0x1fd];
  f32 f10d8;
};

struct JumpScaleInner {
  char pad0[0xa8];
  f32 fa8;
  f32 fac;
  f32 fb0;
};
struct JumpScaleMid {
  char pad0[0x24];
  JumpScaleInner *f24;
};
struct JumpScaleAux {
  char pad0[0x28];
  f32 f28;
};
struct JumpScalePlayer {
  char pad0[0x54];
  JumpScaleMid *f54;
  char pad58[0x112c - 0x58];
  JumpScaleAux *f112c;
};

struct Unk4b8690Inner {
  char pad0[0x11c];
  f32 f11c;
};
struct Unk4b8690Mid {
  char pad0[0x24];
  Unk4b8690Inner *f24;
};
struct Unk4b8690Obj {
  char pad0[0x54];
  Unk4b8690Mid *f54;
  char pad58[0x98c - 0x58];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9db - 0x99c];
  u8 b9db;
};

struct Unk4b8420Inner {
  char pad0[0x28];
  f32 f28;
};
struct Unk4b8420Mid {
  char pad0[0xc4];
  f32 fc4;
};
struct Unk4b8420Mid2 {
  char pad0[0x24];
  Unk4b8420Mid *f24;
};
struct Unk4b8420Obj {
  char pad0[0x54];
  Unk4b8420Mid2 *f54;
  u16 s58;
  u16 s5a;
  f32 f5c;
  char pad60[4];
  f32 f64;
  f32 f68;
  char pad6c[4];
  f32 f70;
  char pad74[0x17c - 0x74];
  f32 f17c;
  char pad180[0x1e0 - 0x180];
  f32 f1e0;
  char pad1e4[0x1fc - 0x1e4];
  u32 f1fc;
  char pad200[0x21c - 0x200];
  f32 f21c;
  char pad220[0x24d - 0x220];
  u8 b24d;
  char pad24e[0x8a8 - 0x24e];
  f32 f8a8;
  char pad8ac[4];
  f32 f8b0;
  char pad8b4[4];
  f32 f8b8;
  char pad8bc[0x98c - 0x8bc];
  f32 f98c;
  char pad990[0x9db - 0x990];
  u8 b9db;
  char pad9dc[0x112c - 0x9dc];
  Unk4b8420Inner *f112c;
  char pad1130[0x15c0 - 0x1130];
  u8 b15c0;
};
extern int VehicleArea;
extern nuvec_s v001;
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// STUB: LEGOBATMAN 0x004b8420
int FUN_004b8420(Unk4b8420Obj *o) {
  nuvec_s vec;
  if (VehicleArea != 0 || !(o->f1fc & 0x80) || o->b9db == 0x33)
    return 0;
  if (o->b9db == 0 && o->f54->f24->fc4 * 0.5 > o->f98c)
    return 0;
  if (!(0.0f < o->f112c->f28) && o->f68 == 0.0f && o->f70 == 0.0f)
    return 0;
  if (o->b24d & 2)
    return 0;
  if (o->b15c0 == 0)
    return 0;
  if (NuSinApprox(0x8000) > (double)o->f8b8)
    return 0;
  if (NuSinApprox(0x6000) <= (double)o->f8b8)
    return 0;
  f32 a = o->f17c - o->f21c;
  f32 b = o->f1e0 / 0.21;
  if (b * 0.035 > a)
    return 0;
  if (0.0f < o->f112c->f28) {
    NuVecRotateY(&vec, &v001, o->s5a);
  } else {
    vec.x = o->f68;
    vec.y = 0.0f;
    vec.z = o->f70;
    NuVecNorm(&vec, &vec);
  }
  f32 c = o->f8b0 - o->f64;
  f32 d = o->f8a8 - o->f5c;
  if (c * vec.z + d * vec.x <= 0.0)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004b8690
f32 FUN_004b8690(Unk4b8690Obj *o) {
  if (o->b9db == 0x2a) {
    f32 v;
    Unk4b8690Inner *in = o->f54->f24;
    if (*(u32 *)((char *)in + 0x14c) & 0x8000) {
      v = NuSinApprox(0x4000 - (i32)((1.0f - o->f98c / o->f998) * -16384.0));
    } else {
      f32 t = 1.0f - o->f98c / o->f998;
      f32 s = NuSinApprox(0x4000 - (i32)(t * -65536.0));
      f32 w = 1.0f - s;
      v = w * 0.5;
    }
    return in->f11c * v * 0.5;
  }
  if (o->b9db == 0x36) {
    f32 t = 1.0f - o->f98c / o->f998;
    f32 s = NuSinApprox(0x4000 - (i32)(t * -65536.0));
    f32 w = 1.0f - s;
    f32 w2 = w * 0.5;
    return w2 * o->f54->f24->f11c;
  }
  return 0.0f;
}

struct Unk4b9810Obj {
  char pad0[0x58];
  u16 s58;
  u16 s5a;
  nuvec_s pos;
  nuvec_s vel;
  char pad74[0x246 - 0x74];
  u16 s246;
  char pad248[0x11e4 - 0x248];
  f32 f11e4;
  char pad11e8[0x1268 - 0x11e8];
  f32 f1268;
  char pad126c[0x1440 - 0x126c];
  nuvec_s dir;
};
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern Unk4b9810Obj *Player2[];
extern nuvec_s g_unkab056c;
extern "C" void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target,
                        f32 rate);

// FUNCTION: LEGOBATMAN 0x004b9810
void FUN_004b9810(Unk4b9810Obj *o, i32 unused, Unk4b9810Obj **out) {
  nuvec_s v;
  f32 n;
  Unk4b9810Obj *p;
  o->dir.z = 0.0f;
  o->dir.y = 0.0f;
  o->dir.x = 0.0f;
  p = Player2[0];
  if (o == p) {
    p = Player2[1];
    v = p->pos;
  } else if (o == Player2[1]) {
    v = p->pos;
  } else {
    n = 0.0f;
    v = g_unkab056c;
    if (p != 0) {
      NuVecAdd(&v, &v, &p->pos);
      n = n + 1.0;
    }
    p = Player2[1];
    if (p != 0) {
      NuVecAdd(&v, &v, &p->pos);
      n = n + 1.0;
    }
    if (n > 0.0f) {
      NuVecScale(&v, &v, 1.0f / n);
    }
    p = 0;
  }
  SeekVec(&o->pos, &o->pos, &v, 10.0f);
  o->vel = o->dir;
  if (p != 0) {
    o->s58 = o->s5a = o->s246 = p->s246;
  }
  if (out != 0) {
    *out = p;
  }
  o->f11e4 = 0.0f;
  o->f1268 = 0.0f;
}

// STUB: LEGOBATMAN 0x004b9c60
static f32 Jump_ScaleValue(JumpScalePlayer *p, f32 x) {
  x = x * p->f54->f24->fb0 / 3.0;
  if (p->f112c->f28 <= (p->f54->f24->fac + p->f54->f24->fa8) * 0.5)
    return x;
  if (p->f112c->f28 <= (p->f54->f24->fb0 + p->f54->f24->fac) * 0.5)
    return x + x;
  return 3.0 * x;
}

struct Unk4b9f70Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x1254 - 0x200];
  f32 f1254;
};
extern i32 VehicleArea;
extern f32 g_unk008510d4;

struct Inner4b9d10 {
  char pad0[0xb0];
  f32 fb0;
};
struct Mid4b9d10 {
  char pad0[0x24];
  Inner4b9d10 *f24;
};
struct Pad4b9d10 {
  u32 *pad;
};
struct Obj4b9d10 {
  char pad0[0x54];
  Mid4b9d10 *f54;
  char pad1[0x1e0 - 0x58];
  f32 f1e0;
  char pad2[0x1fc - 0x1e4];
  u8 f1fc;
  char pad3[0x24c - 0x1fd];
  u8 f24c;
  char pad4[0x8a8 - 0x24d];
  nuvec_s f8a8;
  nuvec_s f8b4;
  char pad5[0x9db - 0x8c0];
  u8 f9db;
  char pad6[0x112c - 0x9dc];
  u32 **f112c;
  char pad7[0x128c - 0x1130];
  f32 f128c;
  char pad8[0x1294 - 0x1290];
  f32 f1294;
  char pad9[0x15c0 - 0x1298];
  u8 f15c0;
};
extern f32 g_unk00a95fa4;
extern f32 g_unk0085ca18;
extern f32 g_unk0085ca14;
extern const f64 g_unk00851098;
extern const f64 g_unk008569b0;
extern const f64 g_unk00851b98;
extern const f64 g_unk00858a78;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
void NewBuzzFrames(u32 *pad, i32 frames, i32 unused);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

// STUB: LEGOBATMAN 0x004b9d10
static void FUN_004b9d10(Obj4b9d10 *p) {
  if (p->f9db != 0xff && p->f9db != 0x3a)
    return;
  if (!(1.0f <= g_unk00a95fa4))
    return;
  if (p->f24c == 0xff)
    return;
  if ((p->f1fc & 0x80) == 0)
    return;
  if (p->f15c0 == 0)
    return;
  nuvec_s pos = p->f8a8;
  nuvec_s *v = &p->f8b4;
  f32 r = (f32)qrand() * (p->f1e0 / g_unk00851098);
  pos.y = (p->f8a8.y - p->f1e0 * 0.5) + r;
  if (g_unk0085ca18 < v->y)
    return;
  if (!(g_unk0085ca14 <= v->y))
    return;
  nuvec_s n;
  NuVecNorm(&n, v);
  f32 dot = p->f1294 * n.z + p->f128c * n.x;
  f32 a = dot < 0 ? -dot : dot;
  Inner4b9d10 *in = p->f54->f24;
  f32 lim = in->fb0 * g_unk008569b0;
  if (a <= lim) {
    f32 t = (a - lim) / (in->fb0 - lim);
    if (t > 1.0f)
      t = 1.0f;
    GameAudio_PlaySfxAndSetVolume(0xbc, &pos, t);
  }
  if (in->fb0 * g_unk00851b98 <= a) {
    NewBuzzFrames(*p->f112c, 2, 0);
  } else if (!(in->fb0 * g_unk00858a78 > a)) {
    NewBuzzFrames(*p->f112c, 1, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x004b9f70
f32 FUN_004b9f70(void) {
  f32 sum = 0.0f;
  if (VehicleArea != 0) {
    f32 w = 0.0f;
    if (((Unk4b9f70Player *)Player[0]) != 0 &&
        (((Unk4b9f70Player *)Player[0])->flags & 0x80) != 0) {
      sum += ((Unk4b9f70Player *)Player[0])->f1254;
      w += 1.0f;
    }
    if (((Unk4b9f70Player *)Player[1]) != 0 &&
        (((Unk4b9f70Player *)Player[1])->flags & 0x80) != 0) {
      sum += ((Unk4b9f70Player *)Player[1])->f1254;
      w += 1.0f;
    }
    if (w > 1.0f) {
      sum = sum / w;
    }
    if (g_unk008510d4 > sum) {
      sum = g_unk008510d4;
    }
  }
  return sum;
}

struct Unk4ba060Lim {
  char pad0[0xa4];
  f32 fa4;
  char pada8[0xb0 - 0xa8];
  f32 fb0;
};
struct Unk4ba060Mid {
  char pad0[0x24];
  Unk4ba060Lim *p24;
};
struct Unk4ba060Obj {
  char pad0[0x54];
  Unk4ba060Mid *p54;
  char pad58[0x1fc - 0x58];
  u32 f1fc;
  char pad200[0x9db - 0x200];
  i8 b9db;
  char pad9dc[0x1325 - 0x9dc];
  char b1325;
  char pad1326[0x1414 - 0x1326];
  u32 f1414;
};
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
extern i32 g_unk00acb850;

// STUB: LEGOBATMAN 0x004ba060
f32 FUN_004ba060(Unk4ba060Obj *obj, f32 x) {
  if (FUN_00631c30((Unk631c30Obj *)obj) == 0 && obj->b9db != 0x36 &&
      obj->b9db != 0x3a) {
    if ((obj->f1fc & 0x80) != 0 && (g_unk00acb850 == 0 || obj->b1325 != 0) &&
        (obj->f1414 & 0x8000000) == 0) {
      if (x < obj->p54->p24->fa4) {
        x = obj->p54->p24->fa4;
      }
    } else {
      x = InverseLerpFactor(x, obj->p54->p24->fa4, obj->p54->p24->fb0) *
          obj->p54->p24->fb0;
    }
  } else {
    x = obj->p54->p24->fb0;
  }
  if (x < 0.0f) {
    x = 0.0f;
  }
  return x / obj->p54->p24->fb0;
}

// STUB: LEGOBATMAN 0x004bc3b0
void Jump_AvgPlayerValue() {
  i32 n;
  AvgView *p;
  g_9cb05c = 0.0f;
  p = (AvgView *)Player[0];
  n = 0;
  if (p != 0 && (p->b1fc & 0x80)) {
    n = 1;
    g_9cb05c = 0.0 + p->f10d8;
  }
  p = (AvgView *)Player[1];
  if (p != 0 && (p->b1fc & 0x80)) {
    n++;
    g_9cb05c = p->f10d8 + g_9cb05c;
  }
  if (n > 1) {
    g_9cb05c = 1.0f / n * g_9cb05c;
  }
}

struct Unk4bc450Obj {
  char pad0[0x871];
  u8 b871;
  char pad872[0x894 - 0x872];
  u16 s894;
  u16 s896;
  char pad898[0x10dc - 0x898];
  f32 f10dc;
  char pad10e0[0x1440 - 0x10e0];
  nuvec_s pos;
};
extern f32 g_unk00942e38;
extern f32 g_unk009cb05c;
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

static inline void Unk4bc450Set(nuvec_s *v, f32 x, f32 y, f32 z) {
  v->x = x;
  v->y = y;
  v->z = z;
}

// STUB: LEGOBATMAN 0x004bc450
f32 FUN_004bc450(Unk4bc450Obj *o) {
  f32 zero = 0.0f;
  nuvec_s v;
  if (o->b871 != 0xff && g_unk00942e38 != zero) {
    f32 t = g_unk00942e38 * g_unk009cb05c;
    Unk4bc450Set(&v, zero, zero, (o->f10dc + 1.0) * t);
    NuVecRotateX(&v, &v, o->s894);
    NuVecRotateY(&v, &v, o->s896);
    NuVecAdd(&o->pos, &o->pos, &v);
  }
  return zero;
}

struct Unk4bc530Obj {
  char pad0[0x68];
  nuvec_s v68;
  char pad74[0x246 - 0x74];
  u16 s246;
  char pad248[0x480 - 0x248];
  u32 f480;
  char pad484[0x871 - 0x484];
  i8 b871;
  char pad872[0x894 - 0x872];
  u16 s894;
  u16 s896;
  char pad898[0x10d8 - 0x898];
  f32 f10d8;
  char pad10dc[0x10e0 - 0x10dc];
  f32 f10e0;
  char pad10e4[0x13e0 - 0x10e4];
  f32 f13e0;
  char pad13e4[0x1414 - 0x13e4];
  u32 f1414;
  char pad1418[0x1440 - 0x1418];
  nuvec_s pos;
};
struct Unk4bc530Ent {
  char pad0[0x70];
  f32 f70;
  char pad74[0x184 - 0x74];
};
struct Unk4bc530Tab {
  Unk4bc530Ent *ents;
};
struct Unk4bc530World {
  char pad0[0x29cc];
  Unk4bc530Tab *p29cc;
};

// STUB: LEGOBATMAN 0x004bc530
void FUN_004bc530(Unk4bc530Obj *o, i32 a, i32 b) {
  void *w = (void *)WorldInfo_CurrentlyActive();
  f32 zero = 0.0f;
  o->f10e0 = zero;
  i32 idx = o->b871;
  if (idx != -1) {
    Unk4bc530Tab *tab = ((Unk4bc530World *)(void *)w)->p29cc;
    if (tab != 0) {
      if (tab->ents[idx].f70 != zero && a != 0) {
        nuvec_s v;
        o->f10e0 = tab->ents[idx].f70;
        v.y = zero;
        v.x = zero;
        v.z = (o->f1414 & 0x800000 ? o->f13e0 : o->f10d8) * o->f10e0;
        if (b != 0) {
          NuVecRotateX(&o->v68, &v, o->s894);
          NuVecRotateY(&o->v68, &o->v68, o->s896);
        } else {
          NuVecRotateY(&o->v68, &o->v68, o->s246);
        }
        o->f480 &= 0xfffbffff;
        o->pos = o->v68;
      }
    }
  }
}

struct JumpSlotTab {
  char pad0[0x14];
  i32 slots[20];
};
struct JumpLinkA {
  char pad0[0x50];
  JumpSlotTab *tab;
  char pad54[0x1160 - 0x54];
  void *link;
  i32 state;
  i32 f1168;
};
struct JumpLinkB {
  char pad0[0x58];
  i16 s58;
  char pad5a[0x80 - 0x5a];
  nuvec_s pos80;
  char pad8c[0x246 - 0x8c];
  i16 s246;
  char pad248[0xb98 - 0x248];
  char mtx[0x1160 - 0xb98];
  void *link;
  i32 state;
  i32 f1168;
  i32 f116c;
  nuvec_s v1170;
  char pad117c[0x15b0 - 0x117c];
  i16 s15b0;
};
extern i16 g_936500;
extern nuvec_s v000;
extern "C" void NuMtxGetTranslation(void *m, nuvec_s *t);
extern "C" f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x004bd190
void FUN_004bd190(JumpLinkA *a, JumpLinkB *b, u16 i, i16 j) {
  if (a == 0)
    return;
  if (b == 0 || a->state != 0 || b->state != 0 || i > 0x13)
    return;
  if (a->tab->slots[(i16)i] == 0)
    return;
  if (j >= 0x14 || a->tab->slots[j] == 0)
    return;
  i16 c = b->s15b0;
  if (c == g_936500) {
    b->s246 = 0;
    b->s58 = 0;
  }
  a->state = 1;
  a->link = b;
  i32 m = -1;
  a->f1168 = m;
  b->state = 2;
  b->link = a;
  b->f1168 = (i16)i;
  b->v1170 = v000;
  b->f116c = m;
  if (j > (i16)m) {
    nuvec_s d;
    nuvec_s p;
    b->f116c = j;
    NuMtxGetTranslation(b->mtx + j * 64, &p);
    NuVecXZDistSqr(&b->pos80, &p, &d);
    b->v1170 = d;
  }
}

// FUNCTION: LEGOBATMAN 0x004bd330
void JumpLinkClear(JumpLinkView *a, JumpLinkView *b) {
  if (a != 0 && b != 0 && a->f1164 == 1 && b->f1164 == 2) {
    a->f1164 = 0;
    a->f1160 = 0;
    a->f1168 = -1;
    b->f1164 = 0;
    b->f1160 = 0;
    b->f1168 = -1;
    b->f116c = -1;
  }
}

struct V3I {
  i32 x, y, z;
};
struct SetupView {
  char pad0[0x5c];
  V3I pos;
  char pad68[0x958 - 0x68];
  V3I v958;
  char pad964[0x9d9 - 0x964];
  u8 b9d9;
  char pad9da;
  u8 b9db;
  char pad9dc[0x1608 - 0x9dc];
  V3I v1608;
};

void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

struct SfxView {
  char pad0[0x80];
  f32 pos[3];
  char pad8c[0x98c - 0x8c];
  f32 f98c;
  f32 f990;
  char pad994[0x998 - 0x994];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 s9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 b9db;
  char pad9dc[0x162c - 0x9dc];
  i16 s162c;
};
extern f32 g_942e40;
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
void FUN_005a2f40(GameObject_s *object);

// STUB: LEGOBATMAN 0x004bd3b0
static void Jump_StartSfx(SfxView *o) {
  o->s9d0 = o->s162c;
  o->b9db = 0x2a;
  o->f998 = g_942e40;
  o->f98c = g_942e40;
  o->f990 = o->f98c;
  GameAudio_PlaySfx(0xbb, o->pos, 0, 0);
  FUN_005a2f40((GameObject_s *)o);
}

struct TurnView {
  char pad0[0x246];
  u16 u246;
  char pad248[0x9db - 0x248];
  u8 b9db;
  char pad9dc[0x112c - 0x9dc];
  f32 *p112c;
  char pad1130[0x1310 - 0x1130];
  u32 f1310;
};
extern TurnView *Player[];
i32 RotDiff(u16 current, u16 target);

// STUB: LEGOBATMAN 0x004bdb80
void Jump_TurnCheck(TurnView *o, i32 *out, i32 flag) {
  if (o == Player[0] || o == Player[1]) {
    if (!(NuFabs(o->p112c[0x3c / 4]) > 0.25f)) {
      return;
    }
  }
  i32 d = RotDiff(o->u246, 0);
  if (d < 0) {
    d = -d;
  }
  if (d >= 0x71c7) {
    *out = 1;
    if (o->b9db == 0x36) {
      if (flag == 0) {
        *out = 0;
      }
      o->f1310 |= 0x10;
    }
  }
}

f32 SeekValF(f32 current, f32 target, f32 rate);

struct Unk4be500Obj {
  char pad0[0x9db];
  i8 b9db;
  char pad9dc[0x112c - 0x9dc];
  f32 **p112c;
  char pad1130[0x1258 - 0x1130];
  f32 f1258;
  char pad125c[0x1314 - 0x125c];
  u8 b1314[4];
};

// STUB: LEGOBATMAN 0x004be500
void FUN_004be500(Unk4be500Obj *o) {
  f32 a;
  if (o->b9db == 0x70) {
    a = 1.0f;
  } else {
    f32 t = FUN_004ba060((Unk4ba060Obj *)o, ((f32 *)o->p112c)[0x28 / 4]);
    a = 1.0f;
    if (1.0f >= t) {
      a = t;
    }
  }
  a = a + a * 0.75;
  if (o->b9db == 0x70) {
    a = a * 1.75;
  }
  f32 target;
  if (a > o->f1258) {
    target = 8.0f;
  } else {
    target = 3.0f;
  }
  o->f1258 = SeekValF(o->f1258, target, a);
  for (i32 i = 0; i < 4; i++) {
    o->b1314[i] = (u8)(qrand() >> 8);
  }
}

// STUB: LEGOBATMAN 0x004be600
void SetupPlayerState2c(SetupView *o) {
  if (o->b9db != 0x2c) {
    Player_ClearContext((GameObject_s *)o, 1);
    Player_ResetContexts((GameObject_s *)o);
    V3I p = o->pos;
    o->v958 = p;
    o->v1608 = p;
    o->b9db = 0x2c;
    o->b9d9 = 0;
  }
}

struct Unk004bf280Ref {
  char pad0[0x24];
  struct Unk004bf280Ext *ext;
};
struct Unk004bf280Ext {
  char pad0[0x13c];
  u32 f13c;
};
struct Obj005dfb50;
struct Unk004bf280View {
  char pad0[0x54];
  Unk004bf280Ref *p54;
  char pad58[0x24c - 0x58];
  u8 b24c;
  char pad24d[0x9db - 0x24d];
  signed char b9db;
  char pad9dc[0x140c - 0x9dc];
  u32 f140c;
};
struct Unk0042f410Obj;
i32 FUN_0042f410(Unk0042f410Obj *o);
i32 FUN_005dfb50(struct Obj005dfb50 *obj);

struct CInfoEntry {
  char pad0[8];
  u64 flags;
};
extern CInfoEntry *CInfo;
struct Unk4bf140Lim {
  char pad0[0x13c];
  u32 f13c;
  char pad140[4];
  u32 f144;
};
struct Unk4bf140Mid {
  char pad0[4];
  u8 f4;
  char pad5[0x24 - 5];
  Unk4bf140Lim *p24;
};
struct Unk4bf140Obj {
  char pad0[0x50];
  char *p50;
  Unk4bf140Mid *p54;
  char pad58[0x1fc - 0x58];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  u8 b24d;
  char pad24e[0x257 - 0x24e];
  u8 b257;
  char pad258[0x9db - 0x258];
  u8 b9db;
  char pad9dc[0x140c - 0x9dc];
  u32 f140c;
};

// STUB: LEGOBATMAN 0x004bf140
static u32 FUN_004bf140(Unk4bf140Obj *o, Unk4bf140Obj *other) {
  u8 t;
  if ((o->f1fc & 1) && (o->f1fc & 0x1000) && o->b257 == 0 && o->b24d != 0 &&
      (other == NULL || o != other) && o->b24c == 0xff &&
      (o->f140c & 0x80000000) == 0 &&
      FUN_005dfb50((struct Obj005dfb50 *)o) == 0 &&
      *(i32 *)(*(char **)(o->p50 + 0xc) + 0x104) != 0) {
    t = o->b9db;
    if (t != 0x39 && t != 0x3c && t != 0x3b && t != 0x17 && t != 0x41 &&
        t != 0xf && t != 0x68 && t != 0x47 && t != 0x46 && t != 0x6b &&
        t != 0x6c) {
      Unk4bf140Mid *m = o->p54;
      if ((m->f4 & 0x10) == 0) {
        Unk4bf140Lim *l = m->p24;
        if ((l->f13c & 0x8000) == 0 && (CInfo[(i8)t].flags & 0x8000) == 0) {
          return ~(l->f144 >> 0x15) & 1;
        }
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x004bf280
static i32 Unk_004bf280(Unk004bf280View *o, Unk004bf280View *other) {
  if (!FUN_0042f410((Unk0042f410Obj *)o)) {
    return 0;
  }
  if (other && o == other) {
    return 0;
  }
  if (o->b24c != 0xff) {
    return 0;
  }
  if (o->f140c & 0x80000000) {
    return 0;
  }
  if (FUN_005dfb50((Obj005dfb50 *)o)) {
    return 0;
  }
  u32 f = o->p54->ext->f13c;
  if (f & 0x40) {
    return 0;
  }
  u8 c = o->b9db;
  if (c == 0x3c || c == 0xf || c == 0x68 || c == 0x47 || c == 0x46 ||
      c == 0x6b || c == 0x6c) {
    return 0;
  }
  return ~(f >> 15) & 1;
}

struct Unk4bf8c0Obj {
  char pad0[0x9a8];
  void *f9a8;
  char pad1[0x9db - 0x9ac];
  u8 b9db;
  char pad2[0x1310 - 0x9dc];
  u32 f1310;
};
i32 KillGameObject(void *obj, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x004bf8c0
void FUN_004bf8c0(Unk4bf8c0Obj *o) {
  if (o->f9a8 && (o->f1310 & 4)) {
    KillGameObject(o->f9a8, 2, 0);
    o->f9a8 = 0;
  }
  u8 c = o->b9db;
  if (c == 0x39 || c == 0x38) {
    o->f9a8 = 0;
    o->b9db = 0xff;
  }
  o->f1310 &= ~4;
}

struct Unk4bfe50Cls {
  char pad0[0x138];
  i32 f138;
};
struct Unk4bfe50Mid {
  char pad0[0xc];
  Unk4bfe50Cls *p0c;
};
struct Unk4bfe50Obj {
  char pad0[0x50];
  Unk4bfe50Mid *p50;
  char pad1[0x98c - 0x54];
  f32 f98c;
  char pad2[0x9a8 - 0x990];
  void *f9a8;
  char pad3[0x9d0 - 0x9ac];
  i16 s9d0;
  char pad4[0x9db - 0x9d2];
  u8 b9db;
  char pad5[0x9e4 - 0x9dc];
  u32 f9e4;
  char pad6[0x1310 - 0x9e8];
  u32 f1310;
  char pad7[0x15b0 - 0x1314];
  i16 s15b0;
};
extern f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);

extern "C" f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x004bf930
void FUN_004bf930(char *o, i32 v) {
  if (*(u8 *)(o + 0x9db) != 0xff)
    return;
  *(u8 *)(o + 0x9db) = 0x38;
  *(u16 *)(o + 0x9d0) = 0x64;
  if (*(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) + 0x190) != 0) {
    *(f32 *)(o + 0x998) =
        AnimDuration(*(i16 *)(o + 0x15b0), 0x64, 0.0f, 0.0f, 1);
  } else {
    *(f32 *)(o + 0x998) = g_unk00851120;
  }
  *(f32 *)(o + 0x98c) = 0.0f;
  *(u32 *)(o + 0x1310) &= ~4u;
  *(u32 *)(o + 0x9e4) &= ~0x40u;
  *(i32 *)(o + 0x9a8) = v;
  *(i32 *)(o + 0x9ac) = 0;
  *(i32 *)(o + 0x9b0) = 0;
  *(i32 *)(o + 0x11b4) = 0;
}

extern f32 *_AnimPlaying(void *packet, i32 anim, i32 target, i32 source);
extern f32 _AnimListFrame(void *model, i32 anim, i32 frame);
extern f32 FRAMETIME;

// STUB: LEGOBATMAN 0x004bfd50
static void FUN_004bfd50(Unk4bfe50Obj *o) {
  if (o->b9db != 0x3f) {
    return;
  }
  f32 t = o->f98c - FRAMETIME;
  o->f98c = t;
  if (t >= 0.0f) {
    bool c = (o->f9e4 & 0x40) != 0;
    o->b9db = 0xff;
    if (c) {
      return;
    }
  } else {
    f32 *a = _AnimPlaying((char *)o + 8, o->s9d0, 1, 0);
    if (a == NULL) {
      return;
    }
    f32 fr = _AnimListFrame(o->p50, o->s9d0, 0);
    if (fr < 1.0f) {
      return;
    }
    if (*a < fr) {
      return;
    }
  }
  if (o->f9a8) {
    KillGameObject(o->f9a8, 2, 0);
  }
  o->f1310 &= ~4;
  o->f9e4 |= 0x40;
}

// FUNCTION: LEGOBATMAN 0x004bfe50
void FUN_004bfe50(Unk4bfe50Obj *o) {
  o->b9db = 0xff;
  if (o->f9a8 && (o->f1310 & 4)) {
    o->s9d0 = 0x4e;
    if (o->p50->p0c->f138) {
      o->b9db = 0x3f;
      o->f98c = _AnimDuration(o->s15b0, 0x4e, 0.0f, 0.0f, 1);
      o->f9e4 &= ~0x40;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004c0cb0
void StartBallooning(GameObject_s *object, i32 movement_state) {
  object->b9db = 0x5d;
  object->b9d9 = movement_state;
  if (object->p50->p0c->i2c8 != 0) {
    object->s9d0 = 0xb2;
  } else {
    object->s9d0 = object->s162c;
  }
  object->f988 = 1000000000.0f;
  object->b9da = DefinedLocators_FindIX("right_backpack");
  object->b9da = object->p54->p24->b1dc[object->b9da];
  object->f998 = 1.0f;
  object->b9d9 = 1;
  if (g_unk00960894->p2b04->bd7e) {
    object->s9d2 = 0xd7;
  } else if (g_unk00960894->p2b04->bd8e) {
    object->s9d2 = 0xd8;
  } else {
    object->s9d2 = g_unk00960894->p2b04->bd9e ? 0xd9 : -1;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_jumping_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_jumping_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_jumping_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004b7b60(f32 a) { return NuASin(a); }

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_004b7e50(f32 *v) { NuVecSubInline(v, v + 4, v + 8); }

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_004b7ed0(f32 *v) { v[12] = NuVecDotInline(v, v + 4); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_004b7eb0(f32 *v) { NuVec4NormInline(v, v + 4); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004b8000(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004b7f40(f32 *v, i32 i) {
  NuMtxSetRotationXInline(v + 64, i);
}

struct JumpAnimData {
  char pad0[0xc0];
  f32 jump_speed;
  char pad1[0x22b - 0xc4];
  u8 mode;
};

struct JumpAnim {
  char pad0[0x24];
  JumpAnimData *data;
};

struct JumpObj {
  char pad0[0x54];
  JumpAnim *anim;
  char pad1[0x6c - 0x58];
  f32 speed;
  char pad2[0x9db - 0x70];
  u8 state;
  char pad3[0x1210 - 0x9dc];
  f32 timer;
  char pad4[0x131c - 0x1214];
  u8 jumping;
};

void PlayJumpSfx(void *object_, i32 type);
void FastWeaponOut(void *object, i32 force_sound);

struct Unk4c0dc0View {
  char pad0[0x988];
  f32 f988;
  char pad98c[0x9db - 0x98c];
  u8 b9db;
};

// FUNCTION: LEGOBATMAN 0x004c0dc0
void SetUnk4c0dc0F988(Unk4c0dc0View *p, f32 v) {
  if (p->b9db == 0x5d)
    p->f988 = v;
}

// FUNCTION: LEGOBATMAN 0x004c1190
static void JumpStart(JumpObj *obj) {
  JumpAnim *anim;
  obj->jumping = 1;
  PlayJumpSfx(obj, 0);
  anim = obj->anim;
  obj->speed = anim->data->jump_speed;
  if (anim->data->mode == 2 && obj->state != 7) {
    FastWeaponOut(obj, 1);
  }
  obj->timer = 0.0f;
}

void Unk_JumpStartUser(JumpObj *obj) { JumpStart(obj); }

struct FlagView {
  char pad0[0x9db];
  i8 b9db;
  char pad9dc[0x9e4 - 0x9dc];
  u32 f9e4;
  char pad9e8[0x1418 - 0x9e8];
  u32 f1418;
};
i32 FUN_0062f3e0(char *obj);

struct Unk4c11f0B {
  char pad0[0x124];
  i32 f124;
};
struct Unk4c11f0A {
  char pad0[0xc];
  Unk4c11f0B *b;
};
struct Unk4c11f0C {
  char pad0[0xc0];
  f32 f0c0;
  char pad1[0x22b - 0xc4];
  u8 f22b;
};
struct Unk4c11f0D {
  char pad0[0x24];
  Unk4c11f0C *c;
};
struct Unk4c11f0 {
  char pad0[0x50];
  Unk4c11f0A *a;
  Unk4c11f0D *d;
  char pad58[0x6c - 0x58];
  f32 f6c;
  char pad70[0x978 - 0x70];
  f32 f978;
  char pad97c[0x98c - 0x97c];
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  u16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 f9db;
  char pad9dc[0x9df - 0x9dc];
  u8 f9df;
  u8 f9e0;
  char pad9e1[0x9e4 - 0x9e1];
  u32 f9e4;
  char pad9e8[0x11b8 - 0x9e8];
  i32 f11b8;
  char pad11bc[0x131c - 0x11bc];
  u8 f131c;
  char pad131d[0x1640 - 0x131d];
  u16 f1640;
};

// STUB: LEGOBATMAN 0x004c11f0
void FUN_004c11f0(Unk4c11f0 *p, i32 flag) {
  u16 v = p->f1640;
  p->f98c = 0.0f;
  p->f9e4 &= 0xfff6afff;
  p->f978 = 0.0f;
  p->f9d0 = v;
  p->f131c = 0;
  p->f9db = 0;
  p->f9df = 0;
  p->f9e0 = 2;
  p->f11b8 = 0;
  if (flag == 0 && p->a->b->f124 != 0) {
    p->f9e4 &= 0xffff7fff;
    p->f6c = p->d->c->f0c0;
    p->f9d0 = 0x49;
    PlayJumpSfx(p, 0);
  } else {
    p->f9db = 0xff;
  }
  if (p->d->c->f22b == 2) {
    PlayJumpSfx(p, 1);
  }
}

void ResetAnimPacket(void *packet, i32 animation);

struct Unk4c1990C {
  char pad0[0xcc];
  f32 fcc;
};
struct Unk4c1990B {
  char pad0[0x24];
  Unk4c1990C *c;
};
struct Unk4c1990 {
  char pad0[0x54];
  Unk4c1990B *a;
  char pad58[0x6c - 0x58];
  f32 f6c;
  char pad70[0x978 - 0x70];
  f32 f978;
  char pad97c[0x98c - 0x97c];
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  i16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 f9db;
  char pad9dc[0x9df - 0x9dc];
  u8 f9df;
  char pad9e0[0x9e4 - 0x9e0];
  u32 f9e4;
  char pad9e8[0x11b8 - 0x9e8];
  i32 f11b8;
  char pad11bc[0x11c8 - 0x11bc];
  f32 f11c8;
  char pad11cc[0x11e4 - 0x11cc];
  f32 f11e4;
  char pad11e8[0x130c - 0x11e8];
  u32 f130c;
  char pad1310[0x140c - 0x1310];
  u32 f140c;
  char pad1410[0x159c - 0x1410];
  u16 f159c;
};

struct Unk4c1650Obj {
  char pad0[0x58];
  u16 f58;
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
  char pad248[0x98c - 0x248];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9ca - 0x99c];
  u16 f9ca;
  char pad9cc[0x9d5 - 0x9cc];
  u8 b9d5;
  char pad9d6[0x9db - 0x9d6];
  u8 b9db;
};
extern f32 FRAMETIME;
void FUN_0063a620(char *obj);

// STUB: LEGOBATMAN 0x004c1650
void FUN_004c1650(Unk4c1650Obj *o, i32 flag) {
  f32 r;
  if (o->b9db == 9) {
    f32 t = FRAMETIME + o->f98c;
    o->f98c = t;
    if (t >= o->f98c) {
      if (flag != 0) {
        FUN_0063a620((char *)o);
      } else {
        o->b9db = 0xff;
      }
      r = 1.0f;
    } else {
      r = o->f98c / o->f998;
    }
    if (o->b9d5 == 1) {
      u16 d = (u16)(r * -32768.0);
      i16 v = o->f9ca - d;
      o->f246 = v;
      o->f5a = (u16)v;
      o->f58 = (u16)v;
    } else {
      u16 d = (u16)(r * 32768.0);
      i16 v = o->f9ca - d;
      o->f246 = v;
      o->f5a = (u16)v;
      o->f58 = (u16)v;
    }
  }
}
// write it here

struct Unk4c1900Cfg {
  char pad0[0x68];
  i32 f68;
  i32 f6c;
  i32 f70;
};
struct Unk4c1900A {
  char pad0[0xc];
  Unk4c1900Cfg *c;
};
struct Unk4c1900 {
  char pad0[0x50];
  Unk4c1900A *a;
  char pad1[0x80 - 0x54];
  char f80[0x1dc - 0x80];
  f32 f1dc;
  f32 f1e0;
  char pad2[0x24c - 0x1e4];
  u8 f24c;
  i32 run();
};
extern "C" void FUN_005f7d90(void *, void *, f32, i32, f32);

// FUNCTION: LEGOBATMAN 0x004c1900
i32 Unk4c1900::run() {
  Unk4c1900 *p = this;
  if (p->f24c == 0xff)
    return 0;
  Unk4c1900Cfg *c = p->a->c;
  if (c->f68 == 0 && c->f6c == 0 && c->f70 == 0)
    return 0;
  f32 m = p->f1e0 > p->f1dc ? p->f1e0 : p->f1dc;
  FUN_005f7d90(p, p->f80, m, 10, 0.0f);
}

// STUB: LEGOBATMAN 0x004c1990
static void FUN_004c1990(Unk4c1990 *p, i32 flag) {
  p->f6c = p->a->c->fcc;
  p->f9e4 &= 0xfffeffff;
  p->f9db = 0;
  p->f9df = 2;
  if (flag) {
    p->f9d0 = 0xc;
    p->f9e4 |= 0x2000;
  } else {
    p->f9d0 = 0x12;
    p->f9e4 &= 0xffffdfff;
  }
  p->f130c |= 0x400000;
  p->f98c = 0.0f;
  p->f11e4 = 0.0f;
  p->f9e4 &= 0xfff76fff;
  p->f11c8 = 0.0f;
  *((u8 *)p + 0x24d) = 0;
  p->f159c = 0;
  p->f11b8 = 0;
  PlayJumpSfx(p, 2);
  ResetAnimPacket((u8 *)p + 8, p->f9d0);
  p->f978 = 0.0f;
  if (*((u8 *)p + 0x1fc) & 0x80)
    p->f140c |= 0x8000;
}

struct Unk4c1a90Obj {
  char pad0[0x98c];
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  u8 b9d0;
  char pad9d1[0x9d8 - 0x9d1];
  u8 b9d8;
  char pad9d9[0x9db - 0x9d9];
  u8 b9db;
  char pad9dc[0x1138 - 0x9dc];
  Unk4c1a90Obj *p1138;
  Unk4c1a90Obj *p113c;
  char pad1140[0x119c - 0x1140];
  Unk4c1a90Obj *p119c;
  Unk4c1a90Obj *p11a0;
  Unk4c1a90Obj *p11a4;
  Unk4c1a90Obj *p11a8;
  Unk4c1a90Obj *p11ac;
  char pad11b0[0x130c - 0x11b0];
  u32 f130c;
  char pad1310[0x1318 - 0x1310];
  u8 b1318;
  u8 b1319;
};
struct Unk63a200Obj;
i32 FUN_0063a200(Unk63a200Obj *obj);
extern f32 g_unk008514cc;

// STUB: LEGOBATMAN 0x004c1a90
i32 FUN_004c1a90(Unk4c1a90Obj *o) {
  Unk4c1a90Obj *p;
  if (FUN_0063a200((Unk63a200Obj *)o) != 0) {
    p = o->p11a8;
    o->b9db = 0xc;
    o->b1319 = 0;
    if (p != NULL) {
      o->p11ac = p;
      o->p113c = NULL;
    } else {
      o->p11ac = NULL;
      p = o->p1138;
      if (p != NULL) {
        o->p113c = p;
      } else {
        p = o->p11a4;
        if (p != NULL) {
          o->p113c = NULL;
          o->f130c |= 0x80000000;
          o->f98c = g_unk008514cc;
          o->p119c = p;
          o->b1318 = p->b9d0;
          return 1;
        }
        p = o->p11a0;
        if (p != NULL) {
          o->f98c = g_unk008514cc;
          o->p119c = p;
          o->p113c = NULL;
          o->b1318 = p->b9d8 + 1;
          return 1;
        }
        o->p113c = NULL;
      }
    }
    o->f98c = g_unk00851124;
    o->p119c = NULL;
    o->b1318 = 0;
    return 1;
  }
  o->b9db = 0xff;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004c1bd0
u32 Jump_CheckFlags(FlagView *o) {
  u64 f = CInfo[o->b9db].flags;
  if ((f & 0x4000000) != 0 || ((f & 0x8000000) != 0 && (o->f9e4 & 0x20000)) ||
      FUN_0062f3e0((char *)o) != 0) {
    return 1;
  }
  return (o->f1418 >> 10) & 1;
}

struct HighObjView {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x9a8 - 0x258];
  void *f9a8;
  char pad9ac[0x9db - 0x9ac];
  u8 b9db;
  char pad9dc[0x9e4 - 0x9dc];
  u8 b9e4;
  char pad9e5[0x1648 - 0x9e5];
};
struct JumpTgtInner {
  char pad0[0x68];
  i32 f68, f6c, f70;
};
struct JumpTgtView {
  char pad0[0x50];
  struct {
    char pad0[0xc];
    JumpTgtInner *p;
  } *f50;
};
extern i32 HIGHGAMEOBJECT;
extern HighObjView *g_ab364c;

// STUB: LEGOBATMAN 0x004c17e0
static HighObjView *FindGrabber(JumpTgtView *self) {
  JumpTgtInner *in = self->f50->p;
  if (in->f68 != 0 || in->f6c != 0 || in->f70 != 0) {
    HighObjView *o = g_ab364c;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((void *)o != (void *)self && (o->f1fc & 0x1000) && o->b257 == 0 &&
          o->b9db == 5 && !(o->b9e4 & 0xc) && o->f9a8 == self) {
        return o;
      }
    }
  }
  return 0;
}

struct JumpAnimView {
  char pad0[0x50];
  struct {
    char pad0[0x14];
    i32 f14[1];
  } *f50;
  struct {
    char pad0[0x24];
    struct {
      char pad0[0x1f8];
      i8 a[1];
    } *p24;
  } *f54;
  char pad58[0x258 - 0x58];
  u8 b258;
  char pad259[0x130c - 0x259];
  u32 f130c;
};

struct SpdView {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    struct {
      char pad0[0x13c];
      u32 f13c;
    } *p24;
  } *p54;
  char pad58[0x15b0 - 0x58];
  u16 s15b0;
};
extern u16 g_9364dc;
extern u16 g_93654c;
extern u16 g_9364e0;
extern u16 g_9363fc;
extern f32 g_965604;
extern f32 g_965608;

// STUB: LEGOBATMAN 0x004c22a0
void Jump_GetSpeeds(f32 *pa, f32 *pc, SpdView *o) {
  if (o->p54->p24->f13c & 0x1000) {
    u16 s = o->s15b0;
    if (s == g_9364dc) {
      *pa = *pc = 1.5f;
    } else if (s == g_93654c) {
      *pa = *pc = 1.2f;
    } else if (s == g_9364e0 || s == g_9363fc) {
      *pa = *pc = 1.0f;
    } else {
      *pa = *pc = 0.6f;
    }
  } else {
    *pc = g_965604;
    *pa = g_965608;
  }
}

extern "C" {
void NuVecSub(f32 *out, f32 *a, f32 *b);
void NuVecAddScale(f32 *v, f32 *v0, f32 *v1, f32 k);
f32 NuVecXZDist(f32 *v0, f32 *v1, f32 *d);
}
extern f32 FRAMETIME;
extern double g_unk00851018;

// STUB: LEGOBATMAN 0x004c36a0
void Jump_CalcLaunchVel(f32 *out, f32 *p, f32 *q, f32 *r, f32 spd, f32 grav) {
  nuvec_s cur;
  f32 t[3];
  f32 d[3];
  f32 m, v, dist, dy;
  volatile f32 raw;
  i32 a;
  i32 i;
  cur = *(nuvec_s *)q;
  for (i = 3; i != 0; i--) {
    t[0] = p[0];
    t[1] = 0.0f;
    t[2] = p[2];
    NuVecSub(d, (f32 *)&cur, t);
    m = NuVecMag((nuvec_s *)d) / spd;
    NuVecAddScale((f32 *)&cur, q, r, m);
  }
  raw = NuVecXZDist((f32 *)&cur, p, 0);
  dist = raw / spd;
  dy = cur.y - p[1];
  v = dy / (dist + FRAMETIME) - dist * (grav * 0.5);
  a = (u16)NuAtan2D(cur.x - p[0], cur.z - p[2]);
  out[0] = NuSinApprox((u16)a) * spd;
  out[1] = v;
  out[2] = NuSinApprox((u16)a + 0x4000) * spd;
}

// STUB: LEGOBATMAN 0x004c3830
static i32 FUN_004c3830(JumpAnimView *self, i32 id, i32 *idp, i32 *out) {
  if (self->b258 == 0 || (self->f130c & 0x20000000) == 0) {
    return 0;
  }
  if (idp == 0) {
    idp = &id;
  }
  *idp = id;
  out[0] = self->f54->p24->a[id * 2];
  if (out[0] != -1 && self->f50->f14[out[0]] != 0) {
    out[1] = self->f54->p24->a[*idp * 2 + 1];
    if (out[1] != -1 && self->f50->f14[out[1]] != 0) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004c38c0
i32 Unk_JumpSlotFromId(i32 id, i32 *next_out) {
  i32 slot = -1;
  i32 next = -1;
  if (id == 0x5a) {
    slot = 0;
    next = id + 1;
  } else if (id == 0x5c) {
    slot = 1;
    next = id + 1;
  } else if (id == 0x5e) {
    slot = 2;
    next = id + 1;
  } else if (id == 0x60) {
    slot = 3;
    next = id + 1;
  }
  if (next_out != 0) {
    *next_out = next;
  }
  return slot;
}

struct Unk4c51b0 {
  char pad0[0x129c];
  i32 a;
  char pad12a0[0x12c4 - 0x12a0];
  i32 b;
  i32 c;
  char pad12cc[0x12f0 - 0x12cc];
  i32 d;
};

extern "C" void FUN_004c3ab0(i32 a, i32 b);

struct Unk4c4d10 {
  char pad0[0x9db];
  u8 f9db;
  char pad9dc[3];
  u8 f9df;
  char pad9e0[0x131e - 0x9e0];
  u8 f131e;
};

extern "C" i16 g_unk00941774[][8];
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" i32 AddGameDebris(void *system, i32 type, nuvec_s *position);
struct Unk4c3920World {
  char pad0[0x12c];
  char *p12c;
  char pad130[0x138 - 0x130];
  void *p138;
};
extern Unk4c3920World *WORLD;
extern const f64 g_unk00851338;
extern const f32 g_unk00852224;
extern "C" f32 FUN_004b8690(void *p);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x004b87f0
f32 FUN_004b87f0(char *p) {
  if ((*(u32 *)(*(char **)(p + 0x54) + 4) & 0x2000) &&
      !(*(u32 *)(*(char **)((char *)WorldInfo_CurrentlyActive() + 0x12c) +
                 0x64) &
        0x40000)) {
    f32 v = FUN_004b8690(p);
    u8 t = *(u8 *)(p + 0x24f);
    if (t != 7 && t != 0x10) {
      f32 lo = *(f32 *)(p + 0x21c);
      if (lo != g_unk00851338) {
        if (*(f32 *)(p + 0x220) != g_unk00851338 && *(f32 *)(p + 0x220) > lo)
          lo = *(f32 *)(p + 0x220);
        char *w = WORLD->p12c;
        if (*(f32 *)(w + 0xb0) != 0.0f)
          return lo + *(f32 *)(w + 0xb0) + v;
        return lo + *(f32 *)(*(char **)(*(char **)(p + 0x54) + 0x24) + 0xbc) +
               v;
      }
      return g_unk00852224;
    }
    return *(f32 *)(p + 0x220) + v;
  }
  return g_unk00852224;
}

// STUB: LEGOBATMAN 0x004c3920
void FUN_004c3920(char *p) {
  i8 s = p[0x1334];
  nuvec_s v[3];
  i32 idx = s != -1 ? g_unk00941774[s][0] : -1;
  if (idx != -1 && p[0x258] != 0 && (*(u32 *)(p + 0x130c) & 0x20000000) != 0) {
    char *q = *(char **)(*(char **)(p + 0x54) + 0x24);
    i32 a = (i8)q[0x1f8];
    if (a != -1) {
      char *t = *(char **)(p + 0x50);
      if (*(i32 *)(t + a * 4 + 0x14) != 0) {
        i32 b = (i8)q[0x1f9];
        if (b != -1 && *(i32 *)(t + b * 4 + 0x14) != 0) {
          nuvec_s *pa = (nuvec_s *)(p + 0xbc8 + a * 0x40);
          nuvec_s *pb = (nuvec_s *)(p + 0xbc8 + b * 0x40);
          v[0] = *pa;
          v[2] = *pb;
          NuVecAdd(&v[1], &v[0], &v[2]);
          NuVecScale(&v[1], &v[1], 0.5f);
          for (i32 i = 0; i < 3; i++) {
            AddGameDebris(WORLD->p138, idx, &v[i]);
          }
        }
      }
    }
  }
}

// STUB: LEGOBATMAN 0x004c4d10
static void FUN_004c4d10(Unk4c4d10 *p, i32 x) {
  if (p->f9db == 0 && p->f9df == 3) {
    p->f131e |= 2;
  }
  FUN_004c3ab0(0, x);
}

// FUNCTION: LEGOBATMAN 0x004c51b0
void Unk4c51b0_Clear(Unk4c51b0 *p) {
  if (p != 0) {
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
  }
}

struct Unk4c52d0Sub {
  char pad0[4];
  u8 flag;
};
struct Unk4c52d0 {
  char pad0[0x129c];
  Unk4c52d0Sub *a;
  char pad1[0x12c8 - 0x12a0];
  Unk4c52d0Sub *b;
};

struct Unk4c51e0Src {
  char pad0[0x4c];
  i32 a, b, c;
  f32 d, e, f;
  char pad1[4];
  i32 g;
  u16 h;
  u8 i;
};
struct Unk4c51e0Dst {
  i32 a, b, c;
  f32 d, e, f;
  u16 g;
  char pad0[2];
  i32 h;
  u16 i;
  u8 j;
  char pad1;
  i32 k;
};
struct Unk4c51e0Inner {
  char pad0[0x24];
  char *src;
};
struct Unk4c51e0 {
  char pad0[0x54];
  Unk4c51e0Inner *inner;
  char pad1[0x12a0 - 0x58];
  Unk4c51e0Dst dst[2];
};

// STUB: LEGOBATMAN 0x004c51e0
void FUN_004c51e0(Unk4c51e0 *p) {
  i32 i;
  for (i = 0; i < 2; i++) {
    Unk4c51e0Src *s = (Unk4c51e0Src *)(p->inner->src + i * 0x2c);
    p->dst[i].a = s->a;
    p->dst[i].b = s->b;
    p->dst[i].c = s->c;
    p->dst[i].d = s->d;
    p->dst[i].e = s->e;
    p->dst[i].f = s->f;
    p->dst[i].g = 0;
    p->dst[i].h = s->g;
    p->dst[i].i = s->h;
    p->dst[i].j = s->i;
    p->dst[i].k = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004c52d0
void FUN_004c52d0(Unk4c52d0 *p) {
  if (p != 0) {
    if (p->a != 0) {
      p->a->flag = 0;
    }
    if (p->b != 0) {
      p->b->flag = 0;
    }
  }
}

struct Unk4c6980Obj {
  u8 pad0[0x1f8];
  u32 flags1f8;
  u8 pad1fc[0x9db - 0x1fc];
  u8 b9db;
  u8 pad9dc[0xb64 - 0x9dc];
  i32 ib64;
  i32 ib68;
  u8 padb6c[0x130c - 0xb6c];
  u32 flags130c;
};

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;

struct nuvec_s;
i32 GameAudio_GetSfxId(i32 sfx);
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);

void FUN_004c0900(f32 a, i32 b, i32 c);

#define JF(T, o) (*(T *)(obj + (o)))

// FUNCTION: LEGOBATMAN 0x004c56e0
i32 FUN_004c56e0(char *obj) {
  char *q = *(char **)(*(char **)(obj + 0x50) + 0xc);
  if (*(i32 *)(q + 0xb8) == 0 && *(i32 *)(q + 0xd4) == 0) {
    return 0;
  }
  FUN_004c0900(1.0f, 1, 0);
  JF(f32, 0x11e8) = 0.0f;
  JF(u8, 0x9db) = 5;
  JF(u8, 0x9d8) = 0;
  q = *(char **)(*(char **)(obj + 0x50) + 0xc);
  if (*(i32 *)(q + 0xd4) == 0) {
    JF(u8, 0x132b) = 1;
  } else if (*(i32 *)(q + 0xb8) == 0) {
    JF(u8, 0x132b) = 0;
  }
  if (JF(u8, 0x132b) == 0) {
    JF(u8, 0x132b) = 1;
    JF(i16, 0x9d2) = 0x35;
  } else {
    JF(u8, 0x132b) = 0;
    JF(i16, 0x9d2) = 0x2e;
  }
  JF(u32, 0x130c) |= 0x80040;
  JF(f32, 0x11d8) = 1.0f;
  JF(u32, 0x9e4) &= 0xffffffa3;
  JF(f32, 0x6c) = 0.0f;
  JF(u8, 0x9d4) = 0;
  JF(i16, 0x9d0) = JF(i16, 0x9d2);
  JF(u8, 0x131d) = 0;
  JF(u8, 0x9d6) = 0;
  FUN_005a0300(-1, obj, 0, 1);
  if (*(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + JF(i16, 0x9d0) * 4) ==
      0) {
    JF(u8, 0x9db) = 0xff;
    return 0;
  }
  return 1;
}
#undef JF

// STUB: LEGOBATMAN 0x004c5830
static void Unk_PlaySfx59(char *obj) {
  FUN_005a0300(GameAudio_GetSfxId(0x59), obj, (nuvec_s *)(obj + 0x80), 0);
}

// FUNCTION: LEGOBATMAN 0x004c6980
void Unk_ResetJumpCamera(Unk4c6980Obj *obj) {
  if (obj != NULL && (obj->flags1f8 & 0x40000) == 0) {
    obj->flags130c &= 0xffefffff;
    obj->ib64 = 0;
    obj->ib68 = 0;
    obj->b9db = 0xff;
  }
  GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
}

struct Unk4c6e90Pos {
  f32 x, y, z, w;
};
struct Unk4c6e90Slot {
  char pad0[0x14];
  i32 v14[1];
};
struct Unk4c6e90Info {
  char pad0[0x208];
  char i208;
  char i209;
};
struct Unk4c6e90Mid {
  char pad0[0x24];
  Unk4c6e90Info *p24;
};
struct Unk4c6e90Obj {
  char pad0[0x50];
  i32 *p50;
  Unk4c6e90Mid *p54;
  char pad58[0x28];
  Unk4c6e90Pos v80;
  char pad8c[0xbc8 - 0x8c];
  Unk4c6e90Pos tab[1];
};
extern f32 g_unk00851344;

struct Unk4c6e90V3 {
  i32 a, b, c;
};
// FUNCTION: LEGOBATMAN 0x004c6e90
void FUN_004c6e90(Unk4c6e90Obj *obj, f32 *out, f32 *p) {
  char *o = (char *)obj;
  *(Unk4c6e90V3 *)out = *(Unk4c6e90V3 *)(o + 0x80);
  if (p != NULL) {
    p[1] = g_unk00851344;
  }
  if (*(char *)(o + 0x258) != 0) {
    i32 i = obj->p54->p24->i208;
    if (i != -1) {
      if (obj->p50[i + 5] != 0) {
        f32 *s = (f32 *)(o + 0xbc8 + i * 0x40);
        *(Unk4c6e90V3 *)out = *(Unk4c6e90V3 *)s;
        if (p != NULL) {
          if (*(f32 *)(o + 0x11d8) == 0.0f || *(char *)(o + 0x131d) == 2) {
            i = obj->p54->p24->i209;
            if (i != -1) {
              if (obj->p50[i + 5] != 0) {
                f32 *s2 = (f32 *)(o + 0xbc8 + i * 0x40);
                *(Unk4c6e90V3 *)p = *(Unk4c6e90V3 *)s2;
              }
            }
          }
        }
      }
    }
  }
}

extern f32 ForceThrowGravity;
struct Unk4c6fa0Tgt {
  char pad0[0xe8];
  f32 fe8;
  char padec[0x216 - 0xec];
  u8 b216;
};
struct Unk4c6fa0Obj {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  char pad24d[0x9a8 - 0x24d];
  Unk4c6fa0Obj *p9a8;
  char pad9ac[0x9db - 0x9ac];
  i8 b9db;
  char pad9dc[0x1140 - 0x9dc];
  Unk4c6fa0Tgt *p1140;
};
void FUN_0040147e(Unk4c6fa0Obj *obj, i32 arg);

// FUNCTION: LEGOBATMAN 0x004c6fa0
void FUN_004c6fa0(Unk4c6fa0Obj *obj, i32 arg) {
  Unk4c6fa0Obj *t;
  switch (obj->b9db) {
  case 8:
    if (obj->f1fc & 0x80) {
      GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    }
    FUN_0040147e(obj, arg);
    break;
  case 0x1b:
    t = obj->p9a8;
    if (t != NULL) {
      if (t->b9db == 0x1c) {
        t->b9db = (i8)0xff;
        t->p9a8 = NULL;
      }
      obj->p9a8 = NULL;
    }
    FUN_0040147e(obj, arg);
    break;
  case 0x1d:
    if (obj->p1140 != NULL) {
      obj->p1140->b216 &= ~(u8)(1 << obj->b24c);
      if (obj->p1140->b216 == 0) {
        obj->p1140->b216 = 0xff;
      }
      obj->p1140->fe8 = ForceThrowGravity;
      obj->p1140 = NULL;
    }
    obj->b9db = (i8)0xff;
    FUN_0040147e(obj, arg);
    break;
  }
}
