// nu2api/nu3d/unk_0069e110.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0069e110
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069e110(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

i32 ShaderConditionPrecedence(const char *token);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069e370
extern "C" bool ShaderConditionHigherPrecedence(const char *left,
                                                const char *right) {
  return ShaderConditionPrecedence(left) > ShaderConditionPrecedence(right);
}
