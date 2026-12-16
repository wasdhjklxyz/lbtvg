// nu2api/nu3d/unk_00693bf0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00693bf0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00693bf0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x006940b0
i32 PC_SHADER_PARAMETER_LOCAL::IsBound() { return register_index >= 0; }

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// FUNCTION: LEGOBATMAN 0x006940c0
void PC_SHADER_PARAMETER_LOCAL::SetValues(i32 first_element, i32 count,
                                          const f32 *values) {
  if ((metadata & 0xf0000000u) == 0x10000000u) {
    PCDeviceSetVertexShaderConstantsF(register_index + first_element, values,
                                      count);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + first_element, values,
                                     count);
  }
}

// FUNCTION: LEGOBATMAN 0x00694100
void PC_SHADER_PARAMETER_LOCAL::SetClassValues(i32 first_element, i32 count,
                                               const f32 *values) {
  if ((metadata & 0xf0000000u) == 0x10000000u) {
    PCDeviceSetVertexShaderConstantsF(register_index + first_element, values,
                                      count);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + first_element, values,
                                     count);
  }
}

struct numtx_s;
extern "C" void NuMtxTranspose(numtx_s *m, numtx_s *m0);

// STUB: LEGOBATMAN 0x00694140
void PC_SHADER_PARAMETER_LOCAL::SetMatrixValues(i32 first_element, i32 count,
                                                const f32 *values) {
  f32 transposed[0x200];
  if (count > 0) {
    f32 *dst = transposed;
    i32 n = count;
    do {
      NuMtxTranspose((numtx_s *)dst, (numtx_s *)(dst + (values - transposed)));
      dst += 16;
      n--;
    } while (n != 0);
  }
  i32 vector_count = (i8)register_count - first_element * 4;
  if (count * 4 < vector_count) {
    vector_count = count * 4;
  }
  if ((metadata & 0xf0000000u) == 0x10000000u) {
    PCDeviceSetVertexShaderConstantsF(register_index + first_element * 4,
                                      transposed, vector_count);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + first_element * 4,
                                     transposed, vector_count);
  }
}

// FUNCTION: LEGOBATMAN 0x00694200
// from saga-pc nu2api/nushaderobjectbase.cpp
void PC_SHADER_PARAMETER_LOCAL::SetTransposedMatrixValues(i32 first_element,
                                                          i32 count,
                                                          const f32 *values) {
  i32 vector_count = (i8)register_count - first_element * 4;
  if (count * 4 < vector_count) {
    vector_count = count * 4;
  }
  if ((metadata & 0xf0000000u) == 0x10000000u) {
    PCDeviceSetVertexShaderConstantsF(register_index + first_element * 4,
                                      values, vector_count);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + first_element * 4, values,
                                     vector_count);
  }
}

struct NUSHADEROBJECT;
void NuShaderObjectCreate(NUSHADEROBJECT *shader);

// FUNCTION: LEGOBATMAN 0x00694260
void NuShaderObjectInit(char *shader) {
  NuShaderObjectCreate((NUSHADEROBJECT *)shader);
  *(int *)(shader + 0x5a4) = 0;
  *(int *)(shader + 0x5a8) = 0;
  for (int i = 0; i < 0x76; i++) {
    *(char *)(shader + 0x22 + i * 0xc) = (char)i;
  }
}

// FUNCTION: LEGOBATMAN 0x006942a0
extern "C" PC_SHADER_PARAMETER_LOCAL *
PCShaderAllocateParameter(PC_SHADER_PARAMETER_LOCAL *base, i32 index) {
  return (PC_SHADER_PARAMETER_LOCAL *)((u8 *)base + index * 0xc + 0x1c);
}
