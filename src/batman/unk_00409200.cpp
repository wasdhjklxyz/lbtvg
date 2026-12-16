// batman/unk_00409200.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00409200
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00409200(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Obj004099f0 {
  u8 pad0[0x9bc];
  i32 f9bc;
  u8 pad9c0[0x9db - 0x9c0];
  u8 f9db;
};

extern "C" void *memset(void *, int, unsigned int);

// STUB: LEGOBATMAN 0x00409230
void FUN_00409230(char *p) {
  if (p) {
    memset(p, 0, 0x4b04);
    char *a = p + 0x4ac0;
    for (i32 i = 0x40; i != 0; i--) {
      a[-0x40] = -1;
      *a = -1;
      a++;
    }
    i32 *b = (i32 *)(p + 0x244);
    for (i32 j = 0x20; j != 0; j--) {
      b[0] = -1;
      b[1] = -1;
      b = (i32 *)((char *)b + 0x254);
    }
  }
}

extern u32 g_unk00960048, obstacle_gizmotype_id, spinner_gizmotype_id,
    force_gizmotype_id, grapple_gizmotype_id, g_unk0095fb5c;
char *FindGameObjectByOwner(char *a, char *skip, i32 c);
i32 FUN_005a7b30(char *obj);

// STUB: LEGOBATMAN 0x004098e0
i32 FUN_004098e0(char **o) {
  u32 t = *((u8 *)o + 6);
  char *p;
  if (t == g_unk00960048) {
    u16 w = *(u16 *)(*o + 0x94);
    if ((w & 0x80) && !(w & 2))
      return 1;
  } else if (t == obstacle_gizmotype_id) {
    p = *o;
    if ((p[0xc8] & 1) && *(i32 *)(*(char **)(p + 0x34) + 0x18) != 2)
      return 1;
  } else if (t == spinner_gizmotype_id) {
    if ((u8)(*o)[0x89] == 0xff)
      return 1;
  } else if (t == force_gizmotype_id) {
    p = *o;
    if ((p[0xa0] & 1) && *(i32 *)(p + 0x38) == 0 && *(i32 *)(p + 0x3c) == 0)
      return 1;
  } else if (t == grapple_gizmotype_id) {
    if (!FindGameObjectByOwner(*o, 0, 0))
      return 1;
  } else if (t == g_unk0095fb5c) {
    if (FUN_005a7b30(*o))
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004099f0
i32 Obj004099f0Check(Obj004099f0 *o, i32 v) {
  if (o->f9db == 0x4a && o->f9bc == v) {
    return 1;
  }
  return 0;
}

extern "C" void *AISysBufferAlloc(void *a, void *b, u32 size);
extern "C" void FUN_004016d1(void *p);

extern "C" void FUN_00401253(void *a, void *b, i32 c);

// STUB: LEGOBATMAN 0x0040a6b0
void FUN_0040a6b0(char *a, char *objs) {
  char *tbl[32] = {0};
  char *mgr;
  i32 i;
  if (a != 0 && (mgr = *(char **)(a + 0x2b10)) != 0) {
    char *e = *(char **)(mgr + 8) + 4;
    for (i = 0; i < *(i32 *)(mgr + 4); i++, e += 0x20) {
      u8 b;
      if (e[-1] == 0 && (b = e[0]) != 0 && b <= 0x20) {
        i32 *sub = *(i32 **)(e + 8);
        u32 idx = b - 1;
        if (idx <= 0x1f) {
          char **slot = &tbl[idx];
          if (*slot == 0) {
            char *o = 0;
            if (objs != 0) {
              o = objs + idx * 0x254;
              if (!(*(u16 *)(o + 0x250) & 1)) {
                *(u16 *)(o + 0x250) |= 1;
                *(i32 *)o = 0;
              }
            }
            *slot = o;
          }
          if (*slot != 0) {
            for (i32 j = 0; j < *sub; j++) {
              FUN_00401253(*(void **)(a + 0x2bf8), *slot,
                           **(i32 **)(sub[2] + j * 4));
            }
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040a820
void *FUN_0040a820(void *a, void *b) {
  void *p = AISysBufferAlloc(a, b, 0x4b04);
  FUN_004016d1(p);
  return p;
}
