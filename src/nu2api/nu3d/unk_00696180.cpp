// nu2api/nu3d/unk_00696180.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00696180
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00696220
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00696180(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include <string.h>

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
struct VirtualStackAllocator { // size 0x10
  u8 owns_memory;              // 0x0
  u8 *cursor;                  // 0x4
  u8 *end;                     // 0x8
  u8 *base;                    // 0xc
  VirtualStackAllocator();
  VirtualStackAllocator(i32);
  VirtualStackAllocator(void *, u32);
  VirtualStackAllocator(VirtualStackAllocator &, u32);
  ~VirtualStackAllocator();
  void setExternalMemoryPool(void *, u32);
  void TakeFrom(VirtualStackAllocator &parent, u32 size);
  i32 GetUsed2() const;
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697c20
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena) {
  i32 length = (i32)strlen(source);
  char *result = reinterpret_cast<char *>(arena->cursor);
  arena->cursor += length + 1;
  memcpy(result, source, length + 1);
  return result;
}

// TCS layout, from saga-pc gamelib/util/CRC16.h
struct ShaderSourceNode {      // size 0x24
  u32 flags;                   // 0x00
  i32 type;                    // 0x04
  i32 array_count;             // 0x08
  const char *name;            // 0x0c
  i32 semantic;                // 0x10
  const char *custom_semantic; // 0x14
  i32 vertex_register;         // 0x18
  i32 pixel_register;          // 0x1c
  i32 expansion_state;         // 0x20
  ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32, i32);
  const char *SemanticName();
  i32 GetComponentCount();
  const char *GetTypeName();
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697c80
ShaderSourceNode::ShaderSourceNode(u32 input_flags, i32 input_type,
                                   i32 input_array_count,
                                   const char *input_name, i32 input_semantic,
                                   const char *input_custom_semantic,
                                   i32 input_vertex_register,
                                   i32 input_pixel_register) {
  flags = input_flags;
  type = input_type;
  array_count = input_array_count;
  name = input_name;
  semantic = input_semantic;
  custom_semantic = input_custom_semantic;
  vertex_register = input_vertex_register;
  pixel_register = input_pixel_register;
  expansion_state = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x006980f0
const char *ShaderRegisterComponents(i32 first, i32 count) {
  switch (first) {
  case 0:
    if (count == 1) {
      return ".x";
    }
    if (count == 2) {
      return ".xy";
    }
    if (count == 3) {
      return ".xyz";
    }
    if (count == 4) {
      return ".xyzw";
    }
    return "????";
  case 1:
    if (count == 1) {
      return ".y";
    }
    if (count == 2) {
      return ".yz";
    }
    if (count == 3) {
      return ".yzw";
    }
    return "????";
  case 2:
    if (count == 1) {
      return ".z";
    }
    if (count == 2) {
      return ".zw";
    }
    return "????";
  case 3:
    if (count == 1) {
      return ".w";
    }
    return "????";
  default:
    return "??????";
  }
}
