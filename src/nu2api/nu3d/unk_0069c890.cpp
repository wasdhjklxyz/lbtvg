// nu2api/nu3d/unk_0069c890.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0069c890
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include <string.h>

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nushader.h
typedef struct shader_uniform_record_s { // size 0x5c
  const char *vertex_name;               // 0x00
  const char *fragment_name;             // 0x04
  i32 value_count;                       // 0x08
  i32 register_count;                    // 0x0c
  i32 stage_mask;                        // 0x10
  i32 register_index;                    // 0x14
  i32 binding_scope;                     // 0x18
  f32 values[16];                        // 0x1c
#ifdef __cplusplus
  bool HasRegister() const { return register_index >= 0; }
#endif
} ShaderUniformRecord;

extern ShaderUniformRecord ShaderUniformRecords[100];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shaderSemantics.cpp
// FUNCTION: LEGOBATMAN 0x0069c8b0
ShaderUniformRecord *NuShaderUniformGetByString(const char *name) {
  i32 i;
  for (i = 0; i < 100; ++i) {
    if ((ShaderUniformRecords[i].fragment_name != NULL &&
         strcmp(ShaderUniformRecords[i].fragment_name, name) == 0) ||
        (ShaderUniformRecords[i].vertex_name != NULL &&
         strcmp(ShaderUniformRecords[i].vertex_name, name) == 0)) {
      return &ShaderUniformRecords[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0069ca30
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0069cad0
static f32 NuCosApprox(i32 angle);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069c890(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
