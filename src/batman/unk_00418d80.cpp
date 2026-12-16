// batman/unk_00418d80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00418d80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00418da0
static i32 NuAngSubInline(i32 a, i32 b);
// FUNCTION: LEGOBATMAN 0x00418dc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00418e80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00418ea0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00418d80(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00418da0(f32 *v, i32 i) {
  v[1] = (f32)NuAngSubInline(i, (i32)v[0]);
}

struct Unk00419830Vec {
  f32 x, y, z;
};

struct Unk00419830Player {
  u8 pad0[0x80];
  Unk00419830Vec pos;
};

// GLOBAL: LEGOBATMAN 0x00ab3980
extern Unk00419830Player *g_unk00ab3980;
// GLOBAL: LEGOBATMAN 0x00936168
extern void *g_unk00936168;
// GLOBAL: LEGOBATMAN 0x0093616c
extern Unk00419830Vec g_unk0093616c;
// GLOBAL: LEGOBATMAN 0x0093618c
extern i32 g_unk0093618c;

// FUNCTION: LEGOBATMAN 0x00419830
void ViewCamSetActive(void *cam, i32 flag) {
  if (g_unk00ab3980 == 0)
    return;
  g_unk00936168 = cam;
  if (cam != 0) {
    g_unk0093618c = flag;
    g_unk0093616c = g_unk00ab3980->pos;
  } else {
    g_unk0093618c = 0;
  }
}
