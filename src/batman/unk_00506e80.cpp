// batman/unk_00506e80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005070a0
static void NuVecZeroInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x00506e80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00506ea0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00506ee0
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x005070b0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005070d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00506e80(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00506e80(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_00506ee0(f32 a) { return NuASin(a); }

void FUN_00401a28(void *);

struct nuvec_s;
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);
extern f32 AreaPickupScale;
extern char g_unk00859b84[];
void FUN_005d4220(void);

struct Obj00507460A {
  char pad0[0x130];
  char *p130;
};
struct Obj00507460B {
  char pad0[0x20];
  char *p20;
};

struct Unk507100Cfg {
  char pad0[0x13c];
  u32 f13c;
};
struct Unk507100Inner {
  char pad0[0x24];
  Unk507100Cfg *c;
};
struct Unk507100Obj {
  char pad0[0x54];
  Unk507100Inner *a;
  char pad1[0x1fc - 0x58];
  u8 f1fc;
  char pad2[0x251 - 0x1fd];
  u8 f251;
  char pad3[0x257 - 0x252];
  u8 f257;
  char pad4[0x1648 - 0x258];
};
extern i32 HIGHGAMEOBJECT;
extern Unk507100Obj *GAMEOBJECT_unk;
extern "C" i32 Player_HasInvincibility(void *object);
extern "C" void ObjHitObj(void *a, void *target, i32 damage, i32 b, i32 c,
                          i32 context);

// FUNCTION: LEGOBATMAN 0x00507100
void FUN_00507100(void) {
  Unk507100Obj *o = GAMEOBJECT_unk;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if (o && (o->f1fc & 1) && o->f257 == 0 && o->f251 == 10 &&
        !(o->a->c->f13c & 0x4000000) && Player_HasInvincibility(o) == 0) {
      ObjHitObj(0, o, 4, 1, 0, 1);
    }
  }
}

// STUB: LEGOBATMAN 0x00507460
static void FUN_00507460(Obj00507460B *self, Obj00507460A *o) {
  f32 s;
  if (o->p130 != 0) {
    s = *(f32 *)(o->p130 + 0xb8);
  } else {
    s = AreaPickupScale;
  }
  char *m =
      (char *)AddGameMessage(g_unk00859b84, (nuvec_s *)(self->p20 + 0x5c),
                             s * 2.5, 0, 0.0f, 0xff, 0, 0xff, 0x10c7, 0.0f);
  if (m != 0) {
    m[0x102] = 4;
    *(void **)(m + 0x110) = (void *)FUN_005d4220;
    m[0xf4] = 0xff;
    m[0xf5] = 0x3f;
    m[0xf6] = 0;
  }
}

struct Obj00507520X {
  char pad0[0xe4];
  char *pe4;
  char pad_e8[0x12d - 0xe8];
  i8 b12d;
  char pad_12e[0x13a - 0x12e];
  u16 flags;
};
struct Obj00507520Z {
  char pad0[0x60];
  f32 f60;
};
struct Obj00507520Y {
  char pad0[4];
  u8 b4;
  char pad5[3];
  f32 f8;
  char pad_c[0x40 - 0xc];
  f32 f40;
  char pad_44[0x84 - 0x44];
  char *p84;
};
struct Obj00507520 {
  Obj00507520X *x;
  char pad4[0x1c - 4];
  Obj00507520Y *y;
  char *z;
  void *w;
};
void *FUN_005e8620(i32 type, nuvec_s *pos, void *owner);

// STUB: LEGOBATMAN 0x00507520
static void FUN_00507520(Obj00507520 *self, Obj00507460A *o) {
  if (self->z == 0 || self->z[0x257] != 0)
    return;
  Obj00507520X *x = self->x;
  if ((x->pe4 != 0 && !(x->flags & 0x80)) ||
      (self->w != 0 && *(i16 *)((char *)self->w + 0x100) == 0)) {
    x->flags |= 2;
    self->x->flags &= 0xffef;
    self->y->f8 = 0.0f;
    self->x->flags |= 0x80;
  } else if (x->flags & 0x80) {
    x->flags |= 0x10;
    self->w = FUN_005e8620(self->x->b12d, 0, 0);
  }
  self->x->pe4 = self->z;
  if (self->w != 0)
    self->y->p84 = self->x->pe4;
  if (self->z != 0 && self->y->p84 != 0) {
    self->y->f40 = *(f32 *)(self->z + 0x60);
    self->y->b4 = 4;
  }
  FUN_00507460((Obj00507460B *)self, o);
}

// FUNCTION: LEGOBATMAN 0x00507d50
void FUN_00507d50(void *) {
  FUN_00401a28((void *)0x9ceba4);
  FUN_00401a28((void *)0x9cebcc);
}

// FUNCTION: LEGOBATMAN 0x005086f0
void FUN_005086f0(void *) {
  FUN_00401a28((void *)0x9ceb0c);
  FUN_00401a28((void *)0x9ceb34);
  FUN_00401a28((void *)0x9ceb5c);
}

struct Obj00508720 {
  char pad0[0x13a];
  u8 flags;
};
extern Obj00508720 *g_unk009cebd8;
extern void *g_unk009cebf4;
extern Obj00508720 *g_unk009ceb88;
extern void *g_unk009ceba4;
extern Obj00508720 *g_unk009cebb0;
extern void *g_unk009cebcc;
extern Obj00508720 *g_unk009ceaf0;
extern void *g_unk009ceb0c;
extern Obj00508720 *g_unk009ceb18;
extern void *g_unk009ceb34;
extern Obj00508720 *g_unk009ceb40;
extern void *g_unk009ceb5c;

// FUNCTION: LEGOBATMAN 0x00508720
void *FUN_00508720() {
  if (g_unk009cebd8 != 0 && (g_unk009cebd8->flags & 2) && g_unk009cebf4 != 0) {
    return g_unk009cebf4;
  }
  if (g_unk009ceb88 != 0 && (g_unk009ceb88->flags & 2) && g_unk009ceba4 != 0) {
    return g_unk009ceba4;
  }
  if (g_unk009cebb0 != 0 && (g_unk009cebb0->flags & 2) && g_unk009cebcc != 0) {
    return g_unk009cebcc;
  }
  if (g_unk009ceaf0 != 0 && (g_unk009ceaf0->flags & 2) && g_unk009ceb0c != 0) {
    return g_unk009ceb0c;
  }
  if (g_unk009ceb18 != 0 && (g_unk009ceb18->flags & 2) && g_unk009ceb34 != 0) {
    return g_unk009ceb34;
  }
  if (g_unk009ceb40 != 0 && (g_unk009ceb40->flags & 2) && g_unk009ceb5c != 0) {
    return g_unk009ceb5c;
  }
  return 0;
}

struct Unk508840Table {
  char pad0[0x244];
  char *base244;
};
struct Unk508840Entry {
  char pad0[0x38];
  Unk508840Table *f38;
};
struct Unk508840Cfg {
  char pad0[0xc8];
  u32 fc8;
};
struct Unk508840Player {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x278 - 0x200];
  u64 f278;
};
extern Unk508840Cfg *g_unk009ca128;
extern Unk508840Entry *g_unk009ca160;
extern Unk508840Player *g_unk00ab3960[8];

// FUNCTION: LEGOBATMAN 0x00508840
i32 FUN_00508840() {
  if (g_unk009ca128 != 0 && g_unk009ca160 != 0 && (g_unk009ca128->fc8 & 1)) {
    Unk508840Entry *e = g_unk009ca160;
    for (Unk508840Player **pp = g_unk00ab3960;
         (i32)pp < (i32)(g_unk00ab3960 + 8); pp++) {
      Unk508840Player *p = *pp;
      if (p != 0 && (p->f1fc & 0x1000)) {
        if ((1ULL << (((char *)e - e->f38->base244) >> 6)) & p->f278) {
          return 1;
        }
      }
    }
  }
  return 0;
}
