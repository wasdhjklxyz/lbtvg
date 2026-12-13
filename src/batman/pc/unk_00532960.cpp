// batman/pc/unk_00532960.cpp: TU of unknown name, the game-side OpenAutomate
// glue (OpenAutomate::SetOptions 0x532ee0 is in it), found by its
// header-static copy. The oa* SDK client after it (openautomate_unk.cpp) is a
// separate TU: it passes an argument in ebx, impossible with common.h.

#include "../../nu2api/numath/nuinline_unk.h"

extern u8 PCDeviceStateCacheEnabled;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOBATMAN 0x00531660
extern "C" void PCDeviceToggleStateCache(void) {
  PCDeviceStateCacheEnabled = PCDeviceStateCacheEnabled == 0;
}

// FUNCTION: LEGOBATMAN 0x00532960
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copy above alive until its real callers are
// matched.
void Unk_InlineUser_00532960(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }
