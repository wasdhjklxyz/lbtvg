// nu2api/nu3d/unk_006935c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x006935c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006935c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// TCS layout, from saga-pc nu2api/nu3d/ShaderObjectKey.h
struct PC_SHADER_KEY_VERTEX {
  u8 bytes[4];
  PC_SHADER_KEY_VERTEX(i32 vertex_flags);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOBATMAN 0x00693ac0
PC_SHADER_KEY_VERTEX::PC_SHADER_KEY_VERTEX(i32 vertex_flags) {
  bytes[0] = vertex_flags;
  bytes[1] = vertex_flags >> 8;
  bytes[2] = vertex_flags >> 16;
  bytes[3] = vertex_flags >> 24;
}

#include <string.h>

// TCS layout, from saga-pc nu2api/nu3d/ShaderObjectKey.h
class PC_SHADER_KEY_BYTES {
public:
  u8 bytes[104];
  PC_SHADER_KEY_BYTES();
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOBATMAN 0x00693af0
PC_SHADER_KEY_BYTES::PC_SHADER_KEY_BYTES() { memset(this, 0, sizeof(*this)); }

extern u32 ShaderProgramHashPC[4];

extern "C" u8 NuShaderKeyHash[16];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOBATMAN 0x00693bb0
extern "C" void NuShaderObjectKeySetUberShaderHash(const u8 *hash) {
  if (hash == NULL) {
    hash = NuShaderKeyHash;
  }
  for (i32 i = 0; i < 16; i++) {
    reinterpret_cast<u8 *>(ShaderProgramHashPC)[i] = hash[i];
  }
}
