// nu2api/nu3d/unk_00698530.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00698530
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00698530(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>
#include <stdlib.h>

class ShaderCompilerBufferAllocator {
public:
  ShaderCompilerBufferAllocator(i32 size, bool owns);
  ~ShaderCompilerBufferAllocator();

  void *buffer;   // 0x0
  i32 length;     // 0x4
  i32 capacity;   // 0x8
  u8 owns_buffer; // 0xc
};

// FUNCTION: LEGOBATMAN 0x00699d00
ShaderCompilerBufferAllocator::~ShaderCompilerBufferAllocator() {
  if (buffer != NULL && owns_buffer) {
    free(buffer);
    buffer = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00699c90
ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(i32 size,
                                                             bool owns) {
  buffer = malloc(size);
  capacity = size;
  owns_buffer = owns;
  length = 0;
}
