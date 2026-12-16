// nu2api/nu3d/unk_00593480.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00593480
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00593480(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

i32 NuThreadCreateCriticalSection(void);
void NuThreadCriticalSectionBegin(i32 cs);
void NuThreadCriticalSectionEnd(i32 cs);

// GLOBAL: LEGOBATMAN 0x0095e610
static i32 g_unk0095e610[3] = {-1, -1, -1};

struct Unk5934Mtl {
  char pad0[0x40];
  u32 word;
  char pad44[0x70 - 0x44];
  f32 opacity;
};
struct Unk5934Slot {
  Unk5934Mtl *mtl;
  u8 flag;
  char pad[11];
};
extern Unk5934Mtl *g_unk00a94000;
extern Unk5934Slot g_unk00a94004[2];
Unk5934Mtl *NuMtlCreateEx(i32 count, u32 plane);
Unk5934Mtl *NuMtlCreateEx3D(i32 count, u32 plane);
void NuMtlUpdate(Unk5934Mtl *mtl);

// FUNCTION: LEGOBATMAN 0x005934c0
void FUN_005934c0(void) {
  g_unk00a94004[0].flag = 0;
  g_unk00a94004[1].flag = 0;
  g_unk00a94000 = NuMtlCreateEx(1, 10);
  g_unk00a94004[0].mtl = NuMtlCreateEx3D(1, 10);
  g_unk00a94004[1].mtl = NuMtlCreateEx3D(1, 10);
  for (i32 i = 0; i < 3; i++) {
    Unk5934Mtl *g = g_unk00a94000;
    Unk5934Mtl *m;
    if (i == 2) {
      m = g;
    } else {
      m = g_unk00a94004[i].mtl;
    }
    u32 w = m->word;
    m->opacity = 1.0f;
    w = (w & 0xff9ff5f0) | (u32)(i != 2 ? 1 : 0) & 0xf | 0x14c500;
    m->word = w;
    if (m != g) {
      m->word = w & 0xffff3fff;
    }
    NuMtlUpdate(m);
  }
}

// FUNCTION: LEGOBATMAN 0x00593570
void NuFmvLock(i32 index, i32 lock) {
  if (g_unk0095e610[0] == -1) {
    for (i32 i = 0; i < 3; i++)
      g_unk0095e610[i] = NuThreadCreateCriticalSection();
  }
  if (index == -1) {
    for (i32 i = 0; i < 3; i++) {
      if (lock)
        NuThreadCriticalSectionBegin(g_unk0095e610[i]);
      else
        NuThreadCriticalSectionEnd(g_unk0095e610[i]);
    }
  } else if (lock)
    NuThreadCriticalSectionBegin(g_unk0095e610[index]);
  else
    NuThreadCriticalSectionEnd(g_unk0095e610[index]);
}
