// batman/unk_00492480.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00492500
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00492580
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// FUNCTION: LEGOBATMAN 0x00492480
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004924b0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x004924e0
static void NuVec4NormInline(f32 *out, f32 *v);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00492480(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00492480(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_004924b0(f32 *v) { NuVecAddInline(v, v + 4, v + 8); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_004924e0(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}
