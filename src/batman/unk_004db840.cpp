// batman/unk_004db840.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

struct Unk4d9290Cfg {
  char pad0[0x1ae];
  i16 f1ae;
  char pad1[0x233 - 0x1b0];
  u8 f233;
};
struct Unk4d9290Inner {
  char pad0[0x18];
  i32 f18;
  char pad1[4];
  Unk4d9290Cfg *f1c_;
};
struct Unk4d9290A {
  char pad0[0x18];
  i32 f18;
  char pad1[0x24 - 0x1c];
  Unk4d9290Cfg *c;
};
struct Unk4d9290 {
  char pad0[0x54];
  Unk4d9290A *a;
  char pad1[0x1308 - 0x58];
  u16 f1308;
  char pad2[0x1312 - 0x130a];
  u8 f1312;
  char pad3[0x15c9 - 0x1313];
  u8 f15c9;
};
extern void FUN_0062c8e0(void *);
extern void ChatterSfx(void *g, i32 a, f32 b);

// STUB: LEGOBATMAN 0x004d9290
void FUN_004d9290(Unk4d9290 *o) {
  FUN_0062c8e0(o);
  o->f15c9 = 0;
  Unk4d9290Cfg *c = o->a->c;
  if (*(volatile i16 *)&c->f1ae != -1) {
    ChatterSfx(o, c->f1ae, (f32)c->f233);
  }
  if (o->a->f18 != 0x401212 && o->f1308 != 0 && !(o->f1312 & 1)) {
    o->f1308 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004db840
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004db840(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }
