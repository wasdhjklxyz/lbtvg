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
  void SetValuesByType(i32 first_element, i32 count, const f32 *values);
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

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// FUNCTION: LEGOBATMAN 0x00696260
// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetScalar(f32 value) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index, &value, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index, &value, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00696290
void PC_SHADER_PARAMETER_LOCAL::SetVector(const f32 *values) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x006962c0
// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetVectorElement(i32 index, const f32 *values) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index + index, values, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + index, values, 1);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x00696320
void PC_SHADER_PARAMETER_LOCAL::SetMatrixValue(i32 first_element,
                                               const f32 *values) {
  SetMatrixValues(first_element, 1, values);
}

struct NuShaderObject {                         // size 0x4d8
  i32 marker;                                   // 0x000
  i32 ref_count;                                // 0x004
  u32 key;                                      // 0x008
  u32 base_state;                               // 0x00c
  PC_SHADER_PARAMETER_LOCAL *active_parameters; // 0x010
  i32 version;                                  // 0x014
  u32 compiled_state;                           // 0x018
  PC_SHADER_PARAMETER_LOCAL parameters[100];    // 0x01c
  struct PC_TEXTURE_RESOURCE *vertex_shader;    // 0x4cc
  struct PC_TEXTURE_RESOURCE *pixel_shader;     // 0x4d0
  u32 stage_flags;                              // 0x4d4
};

void NuShaderObjectBaseUnInit(NuShaderObject *);

void NuShaderObjectBaseDestroy(NuShaderObject *);

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
extern i32 g_unk00adf6ec;
extern i32 g_unk00adf6f0;
extern i32 g_unk009d094c;

// STUB: LEGOBATMAN 0x00696340
static void SetSamplerAnisotropy(i32 **textures, i32 index, i16 *stage,
                                 f32 bias) {
  i32 *tex = textures[index];
  i32 value;
  i32 level;
  if (tex) {
    value = *tex;
  } else {
    value = g_unk00adf6f0;
  }
  if (bias >= 0.0f && (f32)value <= 1.0f) {
    level = g_unk00adf6f0;
  } else {
    level = g_unk00adf6ec;
  }
  if (level < 1) {
    level = 1;
  } else if (level > g_unk009d094c) {
    level = g_unk009d094c;
  }
  PCDeviceSetSamplerState(*stage, 10, level);
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x006963c0
void NuShaderObjectDestroy(NuShaderObject *shader) {
  NuShaderObjectBaseUnInit(shader);
  NuShaderObjectBaseDestroy(shader);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x006963e0
void PC_SHADER_PARAMETER_LOCAL::SetElementValues(i32 index, const f32 *values) {
  switch ((i32)(metadata << 4) >> 28) {
  case 1:
    SetValuesByType(index, 1, values);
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

extern "C" void ShaderLexicalClassesInit(void);
struct ShaderLexicalClassesHolder {
  ShaderLexicalClassesHolder();
};

// FUNCTION: LEGOBATMAN 0x00696440
void PC_SHADER_PARAMETER_LOCAL::SetFloat2(const f32 *values) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00696470
void PC_SHADER_PARAMETER_LOCAL::SetFloat3(const f32 *values) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
  }
}
// FUNCTION: LEGOBATMAN 0x00697ad0
ShaderLexicalClassesHolder::ShaderLexicalClassesHolder() {
  ShaderLexicalClassesInit();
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

struct ShaderCompilerState {
  char pad0[0xa64];
  i32 type;
  i32 value_a68;
  i32 pada6c;
  i32 arg_a70;
  i32 arg_a74;
  const char *suffix;
  void SetTypeArgs(i32 new_type, i32 a, i32 b);
};

struct ShaderCompilerBufferAllocator {
  char *data;
  i32 length;
  i32 capacity;
  char pad[4];
  ~ShaderCompilerBufferAllocator();
  void Resize(i32 n);
  void AppendChar(char value);
  char *TerminatedText();
  void Append(const char *str);
  ShaderCompilerBufferAllocator &AppendStr(const char *str);
};

// FUNCTION: LEGOBATMAN 0x00697b00
void ShaderCompilerBufferAllocator::AppendChar(char value) {
  if (length + 1 > capacity) {
    Resize((3 * (length + 1)) / 2);
  }
  data[length] = value;
  ++length;
}

// FUNCTION: LEGOBATMAN 0x00697b40
char *ShaderCompilerBufferAllocator::TerminatedText() {
  if (length > 0 && data[length - 1] != 0) {
    AppendChar(0);
  }
  return data;
}

// FUNCTION: LEGOBATMAN 0x00697b90
ShaderCompilerBufferAllocator &
ShaderCompilerBufferAllocator::AppendStr(const char *str) {
  Append(str);
  return *this;
}

struct NuPadUnk006d7400 {
  char pad[0x10];
  ~NuPadUnk006d7400();
};

struct ShaderCompilerOwner_97e40 {
  char pad0[0xa34];
  NuPadUnk006d7400 a34;
  NuPadUnk006d7400 a44;
  char pada54[0xa7c - 0xa54];
  ShaderCompilerBufferAllocator a7c;
  ~ShaderCompilerOwner_97e40();
};

// FUNCTION: LEGOBATMAN 0x00697e40
ShaderCompilerOwner_97e40::~ShaderCompilerOwner_97e40() {}

// FUNCTION: LEGOBATMAN 0x00697eb0
void ShaderCompilerState::SetTypeArgs(i32 new_type, i32 a, i32 b) {
  type = new_type;
  arg_a70 = a;
  arg_a74 = b;
  if (value_a68 == 0) {
    if (new_type == 2 || new_type == 3 || new_type == 4) {
      suffix = (const char *)0x86fb08;
    } else {
      suffix = (const char *)0x851479;
    }
  }
}

void NuMemCpy(void *dst, const void *src, u32 size);
i32 NuStrLen(const char *str);

struct UnkNameList {
  char pad0[0x990];
  char entries[0xa30 - 0x990];
  i32 count;
  void FUN_00697f00(const char *name, i32 value);
  i32 FUN_00697f40(const char *name);
};

// FUNCTION: LEGOBATMAN 0x00697f00
void UnkNameList::FUN_00697f00(const char *name, i32 value) {
  char *e = entries + count * 20;
  count++;
  NuMemCpy(e, name, NuStrLen(name) + 1);
  *(i32 *)(e + 0x10) = value;
}

// FUNCTION: LEGOBATMAN 0x00697f40
i32 UnkNameList::FUN_00697f40(const char *name) {
  char *e = entries;
  char *end = entries + count * 20;
  for (; e < end; e += 20) {
    if (strcmp(name, e) == 0) {
      return *(i32 *)(e + 0x10);
    }
  }
  return 0;
}

struct Unk_00699f20 {
  char pad0[0x10];
  void FUN_00699f20(const char *s);
};

struct Unk00697fb0Entry {
  const char *name;
  const char *value;
  char enabled;
};

struct Unk00697fb0List {
  Unk00697fb0Entry *items[0x15e];
  i32 count;
  void FUN_00697fb0(Unk_00699f20 *out);
};

extern const char g_str00851479[];
extern const char g_str0086fb18[];
extern const char g_str00859b14[];
extern const char g_str0086fb14[];

// STUB: LEGOBATMAN 0x00697fb0
void Unk00697fb0List::FUN_00697fb0(Unk_00699f20 *out) {
  Unk00697fb0Entry **it = items;
  Unk00697fb0Entry **end = it + count;
  for (; it != end; it++) {
    const char *v;
    Unk00697fb0Entry *e = *it;
    if (e->enabled) {
      v = e->value;
      if (!v) {
        v = g_str00851479;
      }
      out->FUN_00699f20(g_str0086fb18);
      out->FUN_00699f20(e->name);
      out->FUN_00699f20(g_str00859b14);
      out->FUN_00699f20(v);
      out->FUN_00699f20(g_str0086fb14);
    }
  }
}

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

// GLOBAL: LEGOBATMAN 0x00ad4248
struct CharClassBits {
  u8 b0 : 1;
  u8 b1 : 1;
  u8 rest : 6;
};
extern CharClassBits g_charClassTable[];

// STUB: LEGOBATMAN 0x006980a0
u8 __stdcall Unk_IsAllClassChars(const u8 *s) {
  if (!g_charClassTable[*s].b1) {
    return 0;
  }
  for (s++; *s != 0; s++) {
    if (!g_charClassTable[*s].b1) {
      return 0;
    }
  }
  return 1;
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

struct Named698350 {
  char *name;
};

struct Table698350 {
  Named698350 *items[0x15e];
  i32 count;
  Named698350 *Find(const char *name);
};

class PreInterpretor {
public:
  struct Variable {
    i32 type;
    char pad4[8];
    const char *name;
  };
  char pad0[0xa7c];
  ShaderCompilerBufferAllocator a7c;
  const char *getDefineMarker(const Variable &v);
};

// FUNCTION: LEGOBATMAN 0x006981a0
const char *PreInterpretor::getDefineMarker(const Variable &v) {
  a7c.length = 0;
  switch (v.type) {
  case 0x1004:
    ((Unk_00699f20 *)&a7c)->FUN_00699f20("USE_");
    a7c.AppendStr(v.name);
    break;
  case 0x2002:
    ((Unk_00699f20 *)&a7c)->FUN_00699f20("USE_");
    ((Unk_00699f20 *)&a7c)->FUN_00699f20(v.name);
    break;
  case 0x2010:
    ((Unk_00699f20 *)&a7c)->FUN_00699f20("USE_attribute_");
    ((Unk_00699f20 *)&a7c)->FUN_00699f20(v.name);
    break;
  case 0x3008:
    ((Unk_00699f20 *)&a7c)->FUN_00699f20("USE_");
    ((Unk_00699f20 *)&a7c)->FUN_00699f20(v.name);
    break;
  case 0x1020:
  case 0x2020:
  case 0x3020:
  case 0x5020:
  case 0x6020:
  case 0x7020:
    ((Unk_00699f20 *)&a7c)->FUN_00699f20("USE_uniform_");
    ((Unk_00699f20 *)&a7c)->FUN_00699f20(v.name);
    break;
  }
  return a7c.TerminatedText();
}

// FUNCTION: LEGOBATMAN 0x00698350
Named698350 *Table698350::Find(const char *name) {
  for (i32 i = 0; i < count; i++) {
    if (strcmp(items[i]->name, name) == 0) {
      return items[i];
    }
  }
  return 0;
}

struct Unk00698450Entry {
  i32 key;
  char pad4[8];
  const char *name;
};

struct Unk00698450Table {
  char pad0[0x57c];
  Unk00698450Entry *entries[0x104];
  i32 count;
  Unk00698450Entry *Find(const char *name, i32 key);
  Unk00698450Entry *FindFlagged(const char *name);
  void InsertSorted(Unk00698450Entry *entry);
};

extern i32 g_unk0086f9d0[];

struct Unk006983c0Entry {
  char pad0[4];
  i32 key;
};

// FUNCTION: LEGOBATMAN 0x006983c0
void Unk00698450Table::InsertSorted(Unk00698450Entry *entry) {
  i32 i;
  i32 j;
  for (i = 0; i < count; i++) {
    if (g_unk0086f9d0[((Unk006983c0Entry *)entries[i])->key] <
        g_unk0086f9d0[((Unk006983c0Entry *)entry)->key]) {
      for (j = count; j > i; j--) {
        entries[j] = entries[j - 1];
      }
      entries[i] = entry;
      count++;
      return;
    }
  }
  entries[count] = entry;
  count++;
}

// FUNCTION: LEGOBATMAN 0x00698450
Unk00698450Entry *Unk00698450Table::Find(const char *name, i32 key) {
  for (i32 i = 0; i < count; i++) {
    Unk00698450Entry *e = entries[i];
    if (e->key == key && strcmp(e->name, name) == 0) {
      return e;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006984c0
Unk00698450Entry *Unk00698450Table::FindFlagged(const char *name) {
  for (i32 i = 0; i < count; i++) {
    Unk00698450Entry *e = entries[i];
    if ((e->key & 0x4020) == 0x4020 && strcmp(e->name, name) == 0) {
      return e;
    }
  }
  return 0;
}
