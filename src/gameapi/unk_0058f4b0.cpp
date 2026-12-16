// gameapi/unk_0058f4b0.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"
#include <stddef.h>

struct RTL_LIGHT;
struct Unk58f350Light;
void rtlFree(RTL_LIGHT *light);

struct Unk0058f4b0Set {
  char pad0[0xc];
  RTL_LIGHT *slots[1];
  Unk58f350Light *Create(i32 a, i32 b, i32 c);
  void Release(char *light, int unused);
};

extern RTL_LIGHT *g_Unk00a37420;

struct Unk58f350ChainOwner {
  char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
};
extern Unk58f350ChainOwner *g_unk02a125cc;
extern signed char g_unk02a125bf;
extern f32 g_unk0095e228;
extern f32 g_unk008510a4;
extern f32 g_unk008514cc;
struct Unk58f350IV3 {
  i32 a, b, c;
};
extern Unk58f350IV3 nuvec_zero;
extern Unk58f350IV3 g_unk00969610;
extern i32 g_unk00a37464;
extern "C" void NuVecRotateX(void *v, void *v0, i32 a);
extern "C" void NuVecRotateY(void *v, void *v0, i32 a);

struct Unk58f350Light {
  Unk58f350IV3 pos;
  Unk58f350IV3 dir;
  char pad18[0xc];
  f32 f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50, f54;
  u8 type;
  u8 flags;
  i16 w5a;
  i16 w5c;
  i16 w5e;
  i16 w60;
  char pad62[2];
  f32 f64;
  char pad68[0x79 - 0x68];
  u8 b79, b7a, b7b;
  void *chain;
  u8 slot;
  char pad81[0x8c - 0x81 - 0xb + 0xb];
};

// STUB: LEGOBATMAN 0x0058f350
Unk58f350Light *Unk0058f4b0Set::Create(i32 a, i32 b, i32 c) {
  i32 slot = g_unk02a125bf;
  if (slots[slot] == 0) {
    slots[slot] = (RTL_LIGHT *)g_unk02a125cc->Alloc(
        0x6fac, 1,
        (i32) "c:\\tt\\legobatman1_clean\\batman_"
              "resub2\\gameapi\\rtl\\rtleditor.cpp",
        0x16d);
    *(i32 *)((char *)slots[slot] + 0x4f84) = 0;
  }
  char *owner = (char *)slots[slot];
  g_Unk00a37420 = (RTL_LIGHT *)owner;
  if (owner != 0) {
    i32 i = 0;
    char *q = owner + 0x5c;
    do {
      if (*q == 0) {
        Unk58f350Light *e = (Unk58f350Light *)(owner + i * 0x8c + 4);
        if (e != 0) {
          g_unk00a37464 = 0;
          e->pos = nuvec_zero;
          e->f3c = g_unk0095e22c;
          e->f40 = g_unk0095e228;
          e->flags &= 0xfe;
          e->type = 2;
          e->f2c = e->f28 = e->f24 = 1.0f;
          e->w5e = 0;
          e->w60 = 0;
          e->w5a = 0;
          e->w5c = 0;
          *(f32 *)((char *)e + 0x38) = *(f32 *)((char *)e + 0x34) =
              *(f32 *)((char *)e + 0x30) = g_unk008510a4;
          *(f32 *)((char *)e + 0x50) = *(f32 *)((char *)e + 0x4c) =
              *(f32 *)((char *)e + 0x48) = *(f32 *)((char *)e + 0x44) =
                  g_unk008514cc;
          e->f64 = e->f54 = 0.0f;
          e->dir = g_unk00969610;
          NuVecRotateX(&e->dir, &e->dir, 0);
          NuVecRotateY(&e->dir, &e->dir, e->w5c);
          e->b79 = 0xff;
          e->b7a = 0xff;
          e->b7b = 0;
          e->chain = (char *)g_Unk00a37420 + 4;
          e->slot = g_unk02a125bf;
        }
        return e;
      }
      i++;
      q += 0x8c;
    } while (i < 0x80);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058f4b0
void Unk0058f4b0Set::Release(char *light, int unused) {
  char c = light[0x80];
  g_Unk00a37420 = slots[c];
  if (g_Unk00a37420) {
    rtlFree((RTL_LIGHT *)light);
  }
}
