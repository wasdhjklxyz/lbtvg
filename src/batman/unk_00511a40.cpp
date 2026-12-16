// batman/unk_00511a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00511a40
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00511a40(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk00511aa0Arena {
  char pad0[0x104];
  u32 cur;
};

extern const f32 g_unk00945924;

struct Unk00511aa0 {
  u32 *vals;
  i32 count;
  f32 f8;
  f32 fc;
  f32 *fvals;
  char pad14[4];
  f32 f18;
  f32 f1c;
  i32 f20;
  void Init(Unk00511aa0Arena *arena, i32 n, u32 value);
};

// STUB: LEGOBATMAN 0x00511aa0
void Unk00511aa0::Init(Unk00511aa0Arena *arena, i32 n, u32 value) {
  i32 i;
  arena->cur = (arena->cur + 0xf) & 0xfffffff0;
  vals = (u32 *)arena->cur;
  arena->cur = (arena->cur + n * 4 + 0xf) & 0xfffffff0;
  fvals = (f32 *)arena->cur;
  arena->cur += n * 4;
  fc = 0.0f;
  f8 = 0.0f;
  f18 = 0.0f;
  f1c = 0.0f;
  count = n;
  f20 = 0;
  f32 c = g_unk00945924;
  for (i = f20; i < count; i++) {
    fvals[i] = c;
    vals[i] = value;
  }
}
