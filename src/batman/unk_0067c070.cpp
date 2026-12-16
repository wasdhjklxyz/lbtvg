// batman/unk_0067c070.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067c070
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067c110
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067c120
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067c070(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// GLOBAL: LEGOBATMAN 0x00ad3988
extern i32 g_nuWindArg;
// GLOBAL: LEGOBATMAN 0x00ad398c
extern i32 g_nuWindCount;
// GLOBAL: LEGOBATMAN 0x00ad3990
extern u8 *g_nuWindBuf;

// FUNCTION: LEGOBATMAN 0x0067d2a0
void NuWindSetup(u8 **mem, i32 unused, i32 arg, i32 count) {
  g_nuWindCount = count;
  g_nuWindArg = arg;
  *mem = (u8 *)(((u32)*mem + 0xf) & ~0xf);
  g_nuWindBuf = *mem;
  *mem += count * 0x4c;
}
