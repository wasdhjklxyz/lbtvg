// gameapi/unk_005a63c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005a63c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005a63e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a6480
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a6490
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005a63c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk5a6520Inner {
  char pad0[0x12];
  u16 f12;
};
struct Unk5a6520Obj {
  char pad0[0x78];
  Unk5a6520Inner *inner;
};
extern i32 g_unk0095fb48;

struct Unk5a64b0Entry {
  i32 f0;
  char pad4[0x94 - 4];
  i32 name1;
  i32 name2;
  i16 sfx1;
  i16 sfx2;
};
struct Unk5a64b0Block {
  Unk5a64b0Entry *entries;
};
i32 GetSfxId(i32 name);

// FUNCTION: LEGOBATMAN 0x005a64b0
void FUN_005a64b0(Unk5a64b0Block *b) {
  if (b != 0 && b->entries != 0 && b->entries->f0 != 0) {
    g_unk0095fb48 = (i32)b;
    Unk5a64b0Entry *e = b->entries;
    while (e != 0 && e->f0 != 0) {
      e->sfx1 = e->name1 ? GetSfxId(e->name1) : -1;
      e->sfx2 = e->name2 ? GetSfxId(e->name2) : -1;
      e++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a6520
u8 Unk5a6520_TestBits(Unk5a6520Obj *obj, u8 mask) {
  if (g_unk0095fb48 != 0 && obj != 0)
    return obj->inner->f12 & mask;
  return 0;
}
