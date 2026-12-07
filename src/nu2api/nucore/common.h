#pragma once
// The game's TUs see <xmmintrin.h>: its inline _mm_cvtpi8_ps references
// _mm_cvtpi16_ps (an aligned __m128 local), which keeps ebx out of every
// custom-convention static in the TU. Proven by 25
// stubs (CC_ParseLayer*, AIScriptCopyString, make_code, ...).
#include <xmmintrin.h>
// Basic typedefs after ref/saga/src/nu2api/nucore/common.h (VC8 has no
// stdint.h).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef signed char i8;
typedef short i16;
typedef int i32;
typedef __int64 i64;
typedef float f32;
typedef double f64;

typedef union variptr_u {
  void *void_ptr;
  char *char_ptr;
  i16 *i16_ptr;
  u8 *u8_ptr;
  u32 *u32_ptr;
  f32 *f32_ptr;
  struct numtx_s *mtx_ptr;
  unsigned int addr;
} VARIPTR;
