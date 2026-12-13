// nu2api/nu3d/unk_0069c950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0069c950
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069c950(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern const f64 TerrainScanMargin10;

extern f32 PCShaderWaterThetaStep;

// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x0069ca10
extern "C" void NuShaderObjectBaseSetWaterSpeed(f32 speed) {
  PCShaderWaterThetaStep = (f32)((f64)speed * TerrainScanMargin10);
}
