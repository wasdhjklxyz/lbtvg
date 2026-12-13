// nu2api/nu3d/unk_0069d2f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0069d2f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069d2f0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d450
extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel) {
  return (shared ? 0x4000u : 0u) | (vertex ? 0x2000u : 0u) |
         (pixel ? 0x1000u : 0u) | 0x20u;
}

#include <string.h>

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d7c0
i32 ShaderConditionPrecedence(const char *token) {
  if (strcmp(token, "&&") == 0) {
    return 1;
  }
  if (strcmp(token, "||") == 0) {
    return 1;
  }
  if (strcmp(token, "==") == 0) {
    return 2;
  }
  if (strcmp(token, "<=") == 0) {
    return 2;
  }
  if (strcmp(token, ">=") == 0) {
    return 2;
  }
  if (strcmp(token, "<") == 0) {
    return 2;
  }
  if (strcmp(token, ">") == 0) {
    return 2;
  }
  if (strcmp(token, "!=") == 0) {
    return 2;
  }
  if (strcmp(token, "!") == 0) {
    return 3;
  }
  if (strcmp(token, "defined") == 0) {
    return 4;
  }
  if (strcmp(token, "\x80") == 0) {
    return 10;
  }
  return 1000;
}
