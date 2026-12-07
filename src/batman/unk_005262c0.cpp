// batman/unk_005262c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005262c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005262e0
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x005262f0
static void NuPrimPopCoordSystemInline(void);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005262c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005262e0(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}
