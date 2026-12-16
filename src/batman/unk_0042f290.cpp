// batman/unk_0042f290.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0042f290
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042f350
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042f370
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0042f290(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk42f3a0Cfg {
  char pad0[0x1ec];
  signed char idxB;
  char pad1ed[3];
  signed char idxA;
};
struct Unk42f3a0Ref {
  char pad0[0x24];
  Unk42f3a0Cfg *cfg;
};
struct Unk42f3a0Tab {
  char pad0[0x14];
  i32 v[1];
};
struct Unk42f3a0 {
  char pad0[0x50];
  Unk42f3a0Tab *tab;
  Unk42f3a0Ref *ref;
  char pad58[0x80 - 0x58];
  char base[0x258 - 0x80];
  char enabled;
};

// FUNCTION: LEGOBATMAN 0x0042f3a0
char *FUN_0042f3a0(Unk42f3a0 *o) {
  if (o->enabled != 0) {
    Unk42f3a0Cfg *c = o->ref->cfg;
    int a = c->idxA;
    if (a == -1 || o->tab->v[a] == 0) {
      a = c->idxB;
      if (a == -1 || o->tab->v[a] == 0) {
        return o->base;
      }
    }
    return (char *)o + 0xbc8 + a * 64;
  }
  return o->base;
}

struct Unk42fe30Cfg {
  char pad0[0x1ec];
  signed char idxC;
  char pad1ed[0x208 - 0x1ed];
  signed char idxA;
  signed char idxB;
};
struct Unk42fe30Ref {
  char pad0[0x24];
  Unk42fe30Cfg *cfg;
};
struct Unk42fe30 {
  char pad0[0x50];
  Unk42f3a0Tab *tab;
  Unk42fe30Ref *ref;
  char pad58[0x80 - 0x58];
  char base[0x258 - 0x80];
  char enabled;
};

struct Unk0042f410Info {
  char pad0[8];
  u64 flags;
};
struct Unk0042f410Ext {
  char pad0[0x104];
  i32 f104;
  i32 f108;
  i32 f10c;
  i32 f110;
};
struct Unk0042f410Inner {
  char pad0[0xc];
  Unk0042f410Ext *ext;
};
struct Unk0042f410Ref {
  char pad0[4];
  u32 flags4;
};
struct Unk0042f410Obj {
  char pad0[0x50];
  Unk0042f410Inner *inner;
  Unk0042f410Ref *ref;
  char pad58[0x1fc - 0x58];
  u32 flags1fc;
  char pad200[0x257 - 0x200];
  char f257;
  char pad258[0x9db - 0x258];
  signed char f9db;
};
extern Unk0042f410Info *CInfo;

// FUNCTION: LEGOBATMAN 0x0042f410
i32 FUN_0042f410(Unk0042f410Obj *o) {
  if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) && o->f257 == 0) {
    Unk0042f410Ext *e = o->inner->ext;
    if (e->f104 != 0) {
      signed char c = o->f9db;
      if ((CInfo[c].flags & 0x8000) == 0) {
        if (o->ref->flags4 & 0x20) {
          if (e->f108 == 0 || e->f10c == 0 || e->f110 == 0)
            return 0;
        }
        if (c != 0x15 && c != 0x41 && c != 0x33 && c != 0x3b && c != 0x39)
          return 1;
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0042fe30
char *FUN_0042fe30(Unk42fe30 *o) {
  if (o->enabled != 0) {
    Unk42fe30Cfg *c = o->ref->cfg;
    int a = c->idxA;
    if (a == -1 || o->tab->v[a] == 0) {
      a = c->idxB;
      if (a == -1 || o->tab->v[a] == 0) {
        a = c->idxC;
        if (a != -1 && o->tab->v[a] != 0) {
          return (char *)o + 0xbc8 + a * 64;
        }
        return o->base;
      }
    }
    return (char *)o + 0xbc8 + a * 64;
  }
  return o->base;
}

struct nuvec_s;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

struct Unk42fec0Target {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
};

struct Unk42fec0Obj {
  char pad0[0x5a];
  u16 f5a;
  f32 f5c;
  char pad60[4];
  f32 f64;
  f32 f68;
  f32 f6c;
  f32 f70;
  char pad74[0x9a8 - 0x74];
  Unk42fec0Target *f9a8;
  char pad9ac[0x1440 - 0x9ac];
  f32 f1440;
  f32 f1444;
  f32 f1448;
};

extern i32 g_unk00936c74;
extern i32 g_unk00936c78;
extern i32 g_unk00936c7c;

// FUNCTION: LEGOBATMAN 0x0042fec0
void FUN_0042fec0(Unk42fec0Obj *obj) {
  Unk42fec0Target *t = obj->f9a8;
  if (t != 0) {
    i32 iv[3];
    iv[0] = g_unk00936c74;
    iv[1] = g_unk00936c78;
    iv[2] = g_unk00936c7c;
    f32 *v = (f32 *)iv;
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, t->f246);
    NuVecAdd((nuvec_s *)v, (nuvec_s *)v, (nuvec_s *)((char *)t + 0x5c));
    obj->f68 = obj->f1440 = (v[0] - obj->f5c) * 10.0;
    obj->f6c = obj->f1444 = 0.0f;
    obj->f70 = obj->f1448 = (v[2] - obj->f64) * 10.0;
    obj->f5a = t->f5a + 0x8000;
  } else {
    obj->f68 = obj->f1440 = 0.0f;
    obj->f6c = obj->f1444 = 0.0f;
    obj->f70 = obj->f1448 = 0.0f;
  }
}
