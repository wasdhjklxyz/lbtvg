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

// TCS layout, from saga-pc nu2api/nu3d/nushaderobject.h
struct PC_SHADER_PARAMETER_LOCAL { // size 0xc
  i16 register_index;              // 0x0
  u16 unknown_02;                  // 0x2

  union { // size 0x4
    u32 metadata;

    struct {             // size 0x4
      u8 register_count; // 0x4
      u8 array_count;    // 0x5
      u8 semantic;       // 0x6
      u8 type_stage;     // 0x7
    };
  }; // 0x4

  PC_SHADER_PARAMETER_LOCAL *next; // 0x8
#ifdef __cplusplus
  void SetScalarValues(i32 first_element, i32 count, const f32 *values);
  void SetVectorValues(i32 first_element, i32 count, const f32 *values);
  void SetMatrixValues(i32 first_element, i32 count, const f32 *values);
  void SetTransposedMatrixValues(i32 first_element, i32 count,
                                 const f32 *values);
  void SetScalar(f32 value);
  void SetVector(const f32 *values);
  void SetVectorElement(i32 index, const f32 *values);
  void SetFloat2(const f32 *values);
  void SetFloat3(const f32 *values);
  void SetValues(i32 first_element, i32 count, const f32 *values);
  i32 GetRegisterIndex();
  PC_SHADER_PARAMETER_LOCAL *GetNext();
  void SetNext(PC_SHADER_PARAMETER_LOCAL *parameter);
  PC_SHADER_PARAMETER_LOCAL *fun_007421b0();
  void SetMatrixValue(i32 first_element, const f32 *values);
  void SetElementValues(i32 index, const f32 *values);
  i32 IsBound();
  void SetClassValues(i32 first_element, i32 count, const f32 *values);
#endif
};

void SetMatrixValues(i32 first_element, i32 count, const f32 *values);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x00696320
void PC_SHADER_PARAMETER_LOCAL::SetMatrixValue(i32 first_element,
                                               const f32 *values) {
  SetMatrixValues(first_element, 1, values);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x006963e0
void PC_SHADER_PARAMETER_LOCAL::SetElementValues(i32 index, const f32 *values) {
  switch ((i32)(metadata << 4) >> 28) {
  case 1:
    SetValues(index, 1, values);
    break;
  case 2:
    SetVectorElement(index, values);
    break;
  case 3:
    SetMatrixValues(index, 1, values);
    break;
  case 4:
    return;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697bd0
extern "C" i32 fun_00746520(u32 flags) { return (flags >> 5) & 1; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697be0
extern "C" bool fun_00746530(u32 flags) { return (flags & 0x4020) == 0x4020; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697c00
extern "C" i32 fun_00746550(u32 flags) { return (flags >> 13) & 1; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697c10
extern "C" i32 fun_00746560(u32 flags) { return (flags >> 12) & 1; }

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

struct ShaderConditionNode {
  ShaderConditionNode *first; // 0x00
  ShaderConditionNode *next;  // 0x04
  const char *text;           // 0x08
};

struct ShaderCompilerDictionary {
  void AppendConditionText(ShaderConditionNode *node, char *buffer);
};

// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00698030
void ShaderCompilerDictionary::AppendConditionText(ShaderConditionNode *node,
                                                   char *buffer) {
  while (true) {
    if (node->first != NULL) {
      AppendConditionText(node->first, buffer);
    }
    strcat(buffer, node->text);
    if (node->next == NULL) {
      break;
    }
    node = node->next;
  }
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
