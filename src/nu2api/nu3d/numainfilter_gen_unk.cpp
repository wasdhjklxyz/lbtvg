// nu2api/nu3d: NuMainFilterGen (RTTI vtable 0x8982bc; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd1d0
static void NuVecZeroInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x006fd500
void AnimQuatNegate(f32 *q) {
  _mm_store_ps(q, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(q)));
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd700
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x006fd790
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd7a0
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd810
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006fd870
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);
// FUNCTION: LEGOBATMAN 0x006fda90
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x006fdb00
static void NuPrim2DAddUVInline(f32 u, f32 v);
// FUNCTION: LEGOBATMAN 0x006fdb20
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);
// FUNCTION: LEGOBATMAN 0x006fdb60
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x006fdb70
static void NuPrimPopCoordSystemInline(void);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fcf30
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006fcf50
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x006fcf90
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x006fcfc0
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x006fd120
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006fd1c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006fd400
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006fd420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006fd440
static void NuVec4ZeroW1Inline(f32 *v);
// FUNCTION: LEGOBATMAN 0x006fd450
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd470
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd490
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x006fd4d0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x006fd4f0
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd6b0
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd6d0
static f32 NuVecMagSqrInline(f32 *v);

struct nueffecttex_s;

extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
u32 Unk006e4950(nueffecttex_s *tex);  // NuEffectTexGetLevels
void Unk006e47f0(nueffecttex_s *tex); // releases the effect texture

struct NuPostFilterGen {
  NuPostFilterGen() : enabled(false) {}
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();
  void releaseAllResources();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct NuMainFilterGen : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void reset();

  u8 pad0c[0x54 - 0xc];
  u16 u54; // 0x54, saga's dof_enabled/bloom_enabled (one word store here)
  bool motion_blur_enabled;          // 0x56
  u8 u57;                            // 0x57
  i32 active_filter_count;           // 0x58
  nueffecttex_s *blur_texture;       // 0x5c
  nueffecttex_s *downsample_texture; // 0x60
  nueffecttex_s *texture64;          // 0x64
  i32 texture64_size;                // 0x68
  u32 texture64_levels;              // 0x6c
  f32 blur_gain;                     // 0x70
  u32 downsample_lod;                // 0x74
  f32 blur_radius;                   // 0x78
  u8 pad7c[0x8c - 0x7c];
  f32 dof_blur; // 0x8c
};

struct NuPostFilter : NuPostFilterGen {
  NuPostFilter();
};

// FUNCTION: LEGOBATMAN 0x006fdc90
void NuPostFilterGen::releaseAllResources() {
  destroyTextureResources();
  destroyResources();
}

// FUNCTION: LEGOBATMAN 0x006fe5d0
NuPostFilter::NuPostFilter() {}

// SYNTHETIC: LEGOBATMAN 0x006fe5e0 NuPostFilter::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x006fe600
void NuMainFilterGen::initTextureResources(i32 width, i32 height) {
  texture64_size = 0x200;
  texture64_levels = 4;
  blur_texture = NuEffectTexCreate2D(0x200, 0x200, 2, 0x21, 2);
  downsample_lod = 0;
  i32 w = width, h = height;
  for (i32 i = 0; i < 3; ++i) {
    if (w < 128 || h < 128)
      break;
    ++downsample_lod;
    w /= 2;
    h /= 2;
  }
  downsample_texture = NuEffectTexCreate2D(w, h, 1, 0x21, 2);
  texture64 = NuEffectTexCreate2D(texture64_size, texture64_size,
                                  texture64_levels, 0x21, 2);
  texture64_levels = Unk006e4950(texture64);
  if (downsample_lod >= texture64_levels)
    downsample_lod = texture64_levels - 1;
  if (height < 704) {
    dof_blur -= 1.0f;
    blur_radius -= 0.85f;
    blur_gain -= 0.5f;
  }
}

// FUNCTION: LEGOBATMAN 0x006fe6f0
void NuMainFilterGen::destroyTextureResources() {
  Unk006e47f0(blur_texture);
  Unk006e47f0(downsample_texture);
  Unk006e47f0(texture64);
}

// FUNCTION: LEGOBATMAN 0x006fe720
void NuMainFilterGen::reset() {
  enabled = false;
  u54 = 0;
  motion_blur_enabled = false;
  active_filter_count = 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_4_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_006fcfc0(f32 a) { return NuASin(a); }

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_006fd450(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_006fd6b0(f32 *v) {
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_006fd4d0(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMinInline(v, v + 4, v + 8);
  NuVecMaxInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006fd440(f32 *v, i32 i) { NuVec4ZeroW1Inline(v + 12); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006fda90(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006fdb00(f32 *v, i32 i) {
  NuPrim2DAddUVInline(v[0], v[1]);
  NuPrim2DAddXYZInline(v[0], v[1], v[2]);
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

extern u8 NuPostLastFrameEffect;

extern i32 NuPostEffectsRan;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff130
void NuPostEffectReset(void) {
  NuPostEffectsRan = 0;
  NuPostLastFrameEffect = 0;
}

extern u32 NuPostEffectInitialisedFlags;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff190
i32 NuPostEffectIsInitialised(u32 mask) {
  return (NuPostEffectInitialisedFlags & mask) != 0;
}

#include <math.h>

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00701000
extern "C" f32 PostGaussianWeight(f32 x, f32 y, f32 sigma) {
  f32 exponent = -(x * x + y * y) / (2.0f * sigma * sigma);
  f32 numerator = (f32)exp((f64)exponent);
  f32 variance = 6.2831855f * sigma * sigma;
  f32 denominator = (f32)sqrt((f64)variance);
  return numerator / denominator;
}
