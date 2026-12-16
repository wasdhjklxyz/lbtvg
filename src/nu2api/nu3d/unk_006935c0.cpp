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

class PC_SHADER_MATERIAL_FILTER {
public:
  struct Desc {
    u8 pad0[0x13c];
    u32 flags13c;
    u8 pad140[0x74];
    u8 flags1b4;
  };
  Desc *desc;
  u32 pad4;
  i32 count;
  u32 padc;
  u8 filtered;

  bool UnfilteredHasLayer(i32 layer);
  __declspec(noinline) bool HasLayer(i32 layer);
  i32 HasEnoughLayers(i32 layer);
};

// STUB: LEGOBATMAN 0x00693610
bool PC_SHADER_MATERIAL_FILTER::HasLayer(i32 layer) {
  if (layer == 0 || count > 1) {
    bool r = UnfilteredHasLayer(layer);
    if (filtered) {
      if (r && layer == 0) {
        u32 f = desc->flags1b4;
        if (f & 1)
          return true;
      }
      return false;
    }
    return r;
  }
  return false;
}

// FUNCTION: LEGOBATMAN 0x00693660
i32 PC_SHADER_MATERIAL_FILTER::HasEnoughLayers(i32 layer) {
  if (filtered && (desc->flags1b4 & 0xf) == 0) {
    return 0;
  }
  if (HasLayer(layer) && (i32)((desc->flags13c >> 9) & 3) >= layer) {
    return 1;
  }
  return 0;
}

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

class CRC16 {
public:
  static u32 hash(const unsigned char *, i32);
  static u32 hashInverse(const unsigned char *, i32);
};
void NuMemCpy(void *destination, const void *source, u32 count);
extern u32 g_unk0099a98c;
extern u32 g_unk0099a990;

struct Unk693b10Key {
  u32 w0;
  u8 b4[8];
  u32 wc;
  u32 w10;
  u8 b14;
  u8 pad15[0x68 - 0x15];
};

// STUB: LEGOBATMAN 0x00693b10
void FUN_00693b10(u32 *out, u32 a, u32 b) {
  u32 tmp[2];
  Unk693b10Key key;
  memset(&key, 0, sizeof(key));
  key.w10 = g_unk0099a990;
  tmp[0] = a;
  key.wc = g_unk0099a98c;
  key.b14 = 1;
  tmp[1] = b;
  NuMemCpy(key.b4, tmp, 8);
  *out = (i16)CRC16::hashInverse((const unsigned char *)&key, 0x68) << 16;
  *out |= (u16)CRC16::hash((const unsigned char *)&key, 0x68);
}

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
