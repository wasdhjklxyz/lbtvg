// nu2api/nu3d/unk_0069c950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0069c950
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069c950(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern const f64 TerrainScanMargin10;

extern f32 PCShaderWaterThetaStep;

struct nushaderobjectbase_s {
  i32 field0;
  i32 field1;
  u32 key;
  i32 field3;
};
typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;

// from saga nu2api/nu3d/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x0069c9a0
void NuShaderObjectBaseCreate(NUSHADEROBJECTBASE *shader) {
  shader->field0 = -1;
  shader->field1 = 0;
  shader->field3 = 0;
  shader->key = 0;
}

// from saga nu2api/nu3d/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x0069c9c0
void NuShaderObjectBaseDestroy(NUSHADEROBJECTBASE *shader) {
  shader->field1 = 0;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x0069c9d0
void NuShaderObjectBaseInit(NUSHADEROBJECTBASE *shader, const u32 *key,
                            i32 index) {
  shader->key = *key;
  shader->field0 = index;
}

struct ShaderObjView0069c9f0 {
  i32 a;
  i32 b;
  union {
    i32 d;
    struct {
      u16 lo;
      u16 hi;
    } w;
  } c;
};

// FUNCTION: LEGOBATMAN 0x0069c9f0
void NuShaderObjectBaseReset(ShaderObjView0069c9f0 *s) {
  s->c.d = 0;
  s->c.w.hi = 0;
  s->c.w.lo = 0;
  s->b = 0;
  s->a = -1;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x0069ca10
extern "C" void NuShaderObjectBaseSetWaterSpeed(f32 speed) {
  PCShaderWaterThetaStep = (f32)((f64)speed * TerrainScanMargin10);
}
