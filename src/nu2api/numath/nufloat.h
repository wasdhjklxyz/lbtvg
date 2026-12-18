#pragma once
// After ref/saga/src/nu2api/numath/nufloat.h. Declarations only: the inline
// helpers (NuFabs, ...) are header statics in nuinline_unk.h.

#include "../nucore/common.h"

#ifdef __cplusplus
extern "C" f32 NuFsqrt(f32 f);
float NuFmod(float a, float b);
#else
f32 NuFsqrt(f32 f); // C TUs (gamelib/*.c) include this through nuinline_unk.h
#endif
