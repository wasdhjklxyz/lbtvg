// batman/unk_0067b780.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067b780
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067b780(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>

extern i16 *NuFadeData;

static i32 NuFadeMaxDataPC;

extern i32 NuFadeObjDataIndex;

// from saga-pc nu2api/nuobject.c
// FUNCTION: LEGOBATMAN 0x0067b8d0
i16 *NuFadeObjAllocData(i32 count) {
  if (NuFadeObjDataIndex + count < NuFadeMaxDataPC) {
    NuFadeObjDataIndex += count;
    return &NuFadeData[NuFadeObjDataIndex - count];
  }
  return NULL;
}
