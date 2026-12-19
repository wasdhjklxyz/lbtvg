// nu2api/nu3d: NuMainFilterGen (RTTI vtable 0x8982bc; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"

#include <string.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void PCDeviceCreateVertexDeclaration(const void *elements,
                                                void **out);
struct NUNATIVETEX;
i32 Unk_AddNativeTex(NUNATIVETEX *tex);
i32 Unk006fc310(i32 count, ...);

struct Nu360DistortTex {
  char pad0[0x74];
  const void *image;
  i32 size;
  char pad1[0x80 - 0x7c];
};

extern i32 g_unk009d10c4;
extern u8 g_unk00895b70[], g_unk00895ca0[], g_unk00895d50[], g_unk00895eb8[];
extern u8 g_unk008960a8[], g_unk00896208[], g_unk008962e0[], g_unk00896708[];
extern u8 g_unk00896838[], g_unk008969a8[], g_unk00896a58[], g_unk00896b08[];
extern u8 g_unk00896b98[], g_unk00896c48[], g_unk00896db8[], g_unk00896fd8[];
extern u8 g_unk00897090[], g_unk008971b8[], g_unk008972b0[], g_unk008974f0[];
extern u8 g_unk00897590[], g_unk008731b8[], g_unk008733b0[], g_unk00873458[];
extern u8 g_unk009a1df8[], g_unk009a1dd8[], g_unk009a1db8[], g_unk009a1a80[];
extern i32 g_unk029dcd58, g_unk029dcd5c, g_unk029dcd60, g_unk029dcd64;
extern i32 g_unk029dcd68, g_unk029dcd6c, g_unk029dcd70, g_unk029dcd74;
extern i32 g_unk029dcd78, g_unk029dcd7c, g_unk029dcd80, g_unk029dcd84;
extern void *g_unk029dcd88, *g_unk029dcd8c, *g_unk029dcd90;
extern i32 g_unk029dcd94;

// FUNCTION: LEGOBATMAN 0x006fcc80
extern "C" void Nu360MtlInit(void) {
  g_unk029dcd58 = Unk006fc310(2, g_unk00895b70, g_unk00895ca0);
  if (g_unk009d10c4 > 1) {
    g_unk029dcd5c = Unk006fc310(2, g_unk00895d50, g_unk00895eb8);
  } else {
    g_unk029dcd5c = Unk006fc310(2, g_unk008960a8, g_unk00896208);
  }
  if (g_unk009d10c4 > 1) {
    g_unk029dcd60 = Unk006fc310(2, g_unk008962e0, g_unk00896838);
  }
  g_unk029dcd64 = Unk006fc310(2, g_unk008962e0, g_unk00896708);
  if (g_unk009d10c4 >= 4) {
    g_unk029dcd6c = Unk006fc310(2, g_unk00896b98, g_unk00896db8);
    g_unk029dcd68 = Unk006fc310(2, g_unk00896c48, g_unk00896db8);
  } else {
    g_unk029dcd6c = Unk006fc310(2, g_unk00896b98, g_unk00896fd8);
    g_unk029dcd68 = Unk006fc310(2, g_unk00896c48, g_unk00896fd8);
  }
  g_unk029dcd70 = Unk006fc310(2, g_unk008969a8, g_unk00896a58);
  g_unk029dcd74 = Unk006fc310(2, g_unk00873458, g_unk00896b08);
  g_unk029dcd78 = Unk006fc310(2, g_unk00897090, g_unk008971b8);
  if (g_unk009d10c4 >= 4) {
    g_unk029dcd7c = Unk006fc310(2, g_unk008731b8, g_unk008972b0);
    g_unk029dcd80 = Unk006fc310(2, g_unk008731b8, g_unk008733b0);
  }
  g_unk029dcd84 = Unk006fc310(2, g_unk008974f0, g_unk00897590);
  PCDeviceCreateVertexDeclaration(g_unk009a1df8, &g_unk029dcd8c);
  PCDeviceCreateVertexDeclaration(g_unk009a1dd8, &g_unk029dcd88);
  PCDeviceCreateVertexDeclaration(g_unk009a1db8, &g_unk029dcd90);
  Nu360DistortTex *tex = (Nu360DistortTex *)NuMemAllocFn(
      0x80,
      "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\pc\\numtl_dlist."
      "cpp",
      0x14d);
  memset(tex, 0, 0x80);
  tex->image = g_unk009a1a80;
  tex->size = 0x338;
  g_unk029dcd94 = Unk_AddNativeTex((NUNATIVETEX *)tex);
}

// FUNCTION: LEGOBATMAN 0x006fcea0
void Unk_006fcea0(void) {}

// FUNCTION: LEGOBATMAN 0x006fceb0
void Unk_006fceb0(void) {}

// FUNCTION: LEGOBATMAN 0x006fcec0
void Unk_006fcec0(void) {}

// FUNCTION: LEGOBATMAN 0x006fced0
void Unk_006fced0(void) {}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd1d0
static void NuVecZeroInline(f32 *v);

struct V3_6d {
  f32 x, y, z;
};
void FUN_006eaf90(V3_6d *a0, V3_6d *a1, V3_6d *a2, V3_6d *a3, V3_6d *a4,
                  V3_6d *a5);
extern V3_6d g_29f1b4c[6];

// STUB: LEGOBATMAN 0x006fd220
static void SetGlobalsAndCall(V3_6d *a0, V3_6d *a1, V3_6d *a2, V3_6d *a3,
                              V3_6d *a4, V3_6d *a5) {
  g_29f1b4c[0] = *a0;
  g_29f1b4c[1] = *a1;
  g_29f1b4c[2] = *a2;
  g_29f1b4c[3] = *a3;
  g_29f1b4c[4] = *a4;
  g_29f1b4c[5] = *a5;
  FUN_006eaf90(a0, a1, a2, a3, a4, a5);
}

// FUNCTION: LEGOBATMAN 0x006fd500
static void AnimQuatNegate(f32 *q) {
  _mm_store_ps(q, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(q)));
}

// FUNCTION: LEGOBATMAN 0x006fd520
static f32 Vec4Dot(const f32 *a, const f32 *o) {
  __m128 b = _mm_mul_ps(_mm_load_ps(o), _mm_load_ps(a));
  __m128 t = _mm_add_ps(_mm_shuffle_ps(b, b, 0x4e), b);
  t = _mm_add_ss(_mm_shuffle_ps(t, t, 0xb1), t);
  return t.m128_f32[0];
}

// FUNCTION: LEGOBATMAN 0x006fd560
// from saga-pc nu2api/nu3d_includes.cpp
static void AnimQuatAlign(f32 *quat, const f32 *reference) {
  if (Vec4Dot(reference, quat) < 0.0f) {
    AnimQuatNegate(quat);
  }
}

// Keeps AnimQuatAlign (and Vec4Dot) alive, emitted out-of-line with the
// original's convention, until its real caller is matched.
void Unk_InlineUser_006fd560(f32 *quat, const f32 *reference) {
  AnimQuatAlign(quat, reference);
}

// FUNCTION: LEGOBATMAN 0x006fd5b0
// from saga-pc nu2api/nu3d_includes.cpp (AnimQuatLerp)
static void AnimQuatLerp(f32 *out, const f32 *a, const f32 *b, f32 fraction) {
  _mm_store_ps(out,
               _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(b), _mm_load_ps(a)),
                                     _mm_set1_ps(fraction)),
                          _mm_load_ps(a)));
}

// Keeps AnimQuatLerp alive, emitted out-of-line with the original's
// convention, until its real caller is matched.
void Unk_InlineUser_006fd5b0(f32 *out, const f32 *a, const f32 *b,
                             f32 fraction) {
  AnimQuatLerp(out, a, b, fraction);
}

// FUNCTION: LEGOBATMAN 0x006fd5e0
static void VuVecNormaliseSse(f32 *out, f32 *src_) {
  __m128 v = _mm_load_ps(src_);
  __m128 sq = _mm_mul_ps(v, v);
  __m128 t = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x4e), sq);
  t = _mm_add_ps(_mm_shuffle_ps(t, t, 0xb1), t);
  __m128 inv = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity), _mm_sqrt_ss(t));
  _mm_store_ps(out, _mm_mul_ps(_mm_shuffle_ps(inv, inv, 0), v));
}

// Keeps VuVecNormaliseSse alive, emitted out-of-line with the original's
// convention, until its real caller is matched.
void Unk_InlineUser_006fd5e0(f32 *out, f32 *src_) {
  VuVecNormaliseSse(out, src_);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd700
static f32 NuVecMagInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x006fd790
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd7a0
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x006fd7b0
static void NuMtxCopyRaw(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

// Keeps NuMtxCopyRaw alive, emitted out-of-line with the original's convention,
// until its real caller is matched.
void Unk_InlineUser_006fd7b0(f32 *dst, f32 *src) { NuMtxCopyRaw(dst, src); }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd810
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006fd870
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

#include "../numath/nuvec4.h"

#include "../numath/nuvec.h"

#include "../numath/numtx.h"

struct VuVec { // size 0x10

  union { // size 0xc

    struct { // size 0xc
      f32 x; // 0x0
      f32 y; // 0x4
      f32 z; // 0x8
    };

    NUVEC xyz;
  }; // 0x0

  f32 w; // 0xc
#ifdef __cplusplus
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  VuVec DividedBy(f32 value) const;
  f32 Dot(const VuVec &other) const;
#endif
};

/* Unit-length copy of a direction, as a point (w = 1). */
static inline void VuVecNormalise(VuVec &destination, VuVec &source);

struct Vec3Scale {
  f32 x, y, z;
  void scale(f32 *out, int n);
};

// STUB: LEGOBATMAN 0x006fda00
void Vec3Scale::scale(f32 *out, int n) {
  f32 s = (f32)n;
  out[0] = x * s;
  out[1] = y * s;
  out[2] = z * s;
}

struct Vec4Copy {
  f32 v[4];
  Vec4Copy *assign(const Vec4Copy *o);
};

// FUNCTION: LEGOBATMAN 0x006fd970
Vec4Copy *Vec4Copy::assign(const Vec4Copy *o) {
  f32 y = o->v[1];
  f32 z = o->v[2];
  f32 w = o->v[3];
  v[0] = o->v[0];
  v[1] = y;
  v[2] = z;
  v[3] = w;
  return this;
}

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

struct Unk006fdb90Obj {
  int pad0[2];
  int field8;
  Unk006fdb90Obj *Clear();
};
// FUNCTION: LEGOBATMAN 0x006fdb90
Unk006fdb90Obj *Unk006fdb90Obj::Clear() {
  field8 = 0;
  return this;
}

// FUNCTION: LEGOBATMAN 0x006fdba0
void Unk_006fdba0(void) {}

// FUNCTION: LEGOBATMAN 0x006fdc90
void NuPostFilterGen::releaseAllResources() {
  destroyTextureResources();
  destroyResources();
}

struct UnkGraphicsRenderTexture;
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage);
extern u32 PCDeviceSamplerInvalidation[][2];
// FUNCTION: LEGOBATMAN 0x006fde60
// from saga-pc nu2api/nu3d_includes.cpp
static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture,
                                          u32 stage) {
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)PCDeviceSamplerInvalidation[stage][0] != sampler_tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[stage][1] != sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture(texture, stage);
}

// Keeps Nu3dIncludesBindEffectTexture alive (emitted out-of-line with its
// custom convention) until its real caller is matched.
void Unk_InlineUser_006fde60(UnkGraphicsRenderTexture *texture, u32 stage) {
  Nu3dIncludesBindEffectTexture(texture, stage);
}

struct Unk006fe540Shaders {
  void *vertex;
  void *pixel;
};
extern "C" void PCDeviceSetPixelShader(void *shader);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// FUNCTION: LEGOBATMAN 0x006fe540
static void Nu3dSetShaders(Unk006fe540Shaders *shaders) {
  if (shaders != 0) {
    if (g_nutex_029dcbec != shaders->vertex) {
      PCDeviceSetVertexShader(shaders->vertex);
      g_nutex_029dcbec = shaders->vertex;
    }
    if (g_nutex_029dcbf0 != shaders->pixel) {
      PCDeviceSetPixelShader(shaders->pixel);
      g_nutex_029dcbf0 = shaders->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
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

struct PC_POST_BUFFER_PROXY {
  char pad0[4];
  i32 kind;
  u8 enabled;
  u8 resolved;
  void Resolve();
};

void Unk_006e5f60(i32, u8);

// FUNCTION: LEGOBATMAN 0x006feb90
void PC_POST_BUFFER_PROXY::Resolve() {
  Unk_006e5f60(kind, enabled);
  resolved = 1;
}

// FUNCTION: LEGOBATMAN 0x006fec50
void Unk_006fec50(void) {}

extern char NuPostFilterGen_vtable[];

struct NuPostFilterParams_fee10 {
  char pad0[0x160];
  f32 f160, f164, f168, f16c, f170, f174;
  char pad178[0x240 - 0x178];
  f32 f240;
  char pad244[0x250 - 0x244];
  f32 f250;
  char pad254[0x514 - 0x254];
  f32 f514;
  char pad518[0x520 - 0x518];
  f32 f520;
  f32 Get(i32 which);
};

// FUNCTION: LEGOBATMAN 0x006fee10
f32 NuPostFilterParams_fee10::Get(i32 which) {
  switch (which) {
  case 0:
    return f160;
  case 1:
    return f164;
  case 2:
    return f168;
  case 3:
    return f16c;
  case 6:
  case 7:
    return f250;
  case 8:
    return f520;
  case 9:
  case 10:
  case 11:
  case 15:
  case 16:
    return f514;
  case 12:
  case 13:
  case 14:
  case 17:
  case 18:
    return f240;
  case 19:
    return f170;
  case 20:
    return f174;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006ff0e0
void __fastcall Unk_006ff0e0(void **self) { *self = NuPostFilterGen_vtable; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff130
void NuPostEffectReset(void) {
  NuPostEffectsRan = 0;
  NuPostLastFrameEffect = 0;
}

extern u32 NuPostEffectInitialisedFlags;

extern NuPostFilterGen *g_unk029f3e04;
extern NuPostFilterGen *g_unk029f3e08;
extern NuPostFilterGen *g_unk029f3e0c;
extern NuPostFilterGen *g_unk029f3e10;

// FUNCTION: LEGOBATMAN 0x006ff140
void NuPostFiltersResetAll(void) {
  if (g_unk029f3e08) {
    g_unk029f3e08->resetAll();
  }
  if (g_unk029f3e04) {
    g_unk029f3e04->resetAll();
  }
  if (g_unk029f3e0c) {
    g_unk029f3e0c->resetAll();
  }
  if (g_unk029f3e10) {
    g_unk029f3e10->resetAll();
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff190
i32 NuPostEffectIsInitialised(u32 mask) {
  return (NuPostEffectInitialisedFlags & mask) != 0;
}

#include <math.h>

struct Blk28 {
  i32 d[7];
};

struct FilterParamsSrc {
  char pad0[4];
  f32 a, b, c;
  u32 d, e;
};
struct FilterParamsDst {
  char pad0[0x80];
  f32 a, b, c;
  f32 pad1;
  u32 d, e;
};
extern FilterParamsDst *g_filterParams_29f3e04;

extern u32 g_unk029f1960;
extern char *g_unk029f3e14;
extern char *g_unk029f3e18;
extern char *g_unk029f3e1c;
extern char *g_unk029f3e20;

// STUB: LEGOBATMAN 0x006ff1a0
void FUN_006ff1a0(i32 flag) {
  char *base;
  char *b;
  if ((g_unk029f1960 & flag) == 0) {
    return;
  }
  switch (flag) {
  case 8:
    base = (char *)g_unk029f3e04;
    b = base + 0x54;
    goto common;
  case 4:
    base = (char *)g_unk029f3e04;
    b = base + 0x55;
  common:
    if (*b == 0) {
      *(i32 *)(base + 0x58) += 1;
      *b = 1;
    }
    return;
  case 0x10:
    g_unk029f3e08->enabled = true;
    break;
  case 0x20:
    g_unk029f3e0c->enabled = true;
    break;
  case 0x40:
    g_unk029f3e10->enabled = true;
    break;
  case 0x80:
    g_unk029f3e14[4] = 1;
    break;
  case 0x100:
    g_unk029f3e20[4] = 1;
    break;
  case 0x200:
    g_unk029f3e18[4] = 1;
    break;
  case 0x400:
    g_unk029f3e1c[4] = 1;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006ff4c0
void FilterParamsSet(FilterParamsSrc *s) {
  FilterParamsDst *p = g_filterParams_29f3e04;
  if (p != 0) {
    p->a = s->a;
    p->b = s->b;
    p->c = s->c;
    p->e = s->e;
    p->d = s->d;
  }
}

// FUNCTION: LEGOBATMAN 0x006ff500
void Unk_006ff500(Blk28 *src) {
  if (g_unk029f3e08 != 0)
    *(Blk28 *)((char *)g_unk029f3e08 + 0x38) = *src;
}

// FUNCTION: LEGOBATMAN 0x006ff520
i32 Unk_006ff520(void) {
  if (g_unk029f3e08 != 0)
    return *(i32 *)((char *)g_unk029f3e08 + 0x50);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ff530
i32 Unk_006ff530(void) {
  if (g_unk029f3e08 != 0)
    return *(i32 *)((char *)g_unk029f3e08 + 0x4c);
  return 0;
}

struct Unk_006ff540Arg {
  char pad0[0x1c];
  f32 v;
};

// STUB: LEGOBATMAN 0x006ff540
void Unk_006ff540(Unk_006ff540Arg *a) {
  char *g = (char *)g_unk029f3e04;
  if (g) {
    Unk_006ff540Arg **slot = (Unk_006ff540Arg **)(g + 0x7c);
    *slot = a;
    if (a->v <= 1.0f) {
      a->v = 1.0f;
    }
  }
}

struct View6ff600A {
  char pad0[0x124];
  i32 f124;
  f32 f128;
  f32 f12c;
  i32 f130;
};

struct View6ff600B {
  char pad0[0x10];
  i32 f10;
  f32 f14;
  f32 f18;
  i32 f1c;
  i32 f20;
};

extern View6ff600A *g_v6ff600A;
extern View6ff600B *g_v6ff600B;

// STUB: LEGOBATMAN 0x006ff600
void FUN_006ff600(i32 a, f32 b, f32 c, i32 d) {
  View6ff600A *p = g_v6ff600A;
  if (p != 0) {
    p->f128 = b;
    p->f12c = c;
    p->f124 = a;
    p->f130 = d;
    View6ff600B *q = g_v6ff600B;
    if (q != 0) {
      q->f18 = c;
      q->f14 = b;
      i32 *r = &q->f10;
      *r = a;
      i32 a2 = a;
      if (d < 1) {
        d = 1;
      }
      q->f1c = d;
      q->f20 = a;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ff660
extern char *g_unk029f3e14;
void Unk_006ff660(i32 v) {
  if (g_unk029f3e14 != 0)
    *(i32 *)(g_unk029f3e14 + 0x18) = v;
}

struct nueffecttex_s;
nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                   i32 format, i32 usage);
extern i32 g_unk009a18ec;
extern i32 g_unk009a18e8;
extern nueffecttex_s *g_unk029f3e5c;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
extern "C" void PCDisplayHandlerSetZModeHook(i32 mode);
void FUN_006e84a0();
extern Unk006fe540Shaders *g_unk029f3e38;

struct Unk6ff9c0Obj {
  void m8570(i32 a, i32 b);
  void m8ca0(i32 a, i32 b);
  void m8ce0(i32 a, i32 b);
  void m8810(i32 a, i32 b);
};
extern i32 g_unk029f3f74;
extern i32 g_unk029f3f78;
void FUN_006e83b0(i32 a, i32 b);

struct Unk6ff680Params {
  f32 f0, f4, f8, fc, f10, f14, f18, f1c;
  i32 f20;
};
struct Unk6ff680Obj {
  char pad0[0xc];
  void *ptr;
  char pad1[0x14 - 0x10];
  u8 flag;
};
struct Unk6ff680Dst {
  f32 f0, f4, f8, fc, f10, f14, f18, f1c;
  i32 f20;
};
extern Unk6ff680Dst g_unk02a109b0;
f32 FUN_00742370(f32 x);

// STUB: LEGOBATMAN 0x006ff680
void FUN_006ff680(Unk6ff680Params *p) {
  u8 ok = 0;
  if (p->f20 != 0) {
    if (1.0f == p->f0 && 1.0f == p->f4 && 1.0f == p->f8 && 1.0f == p->fc &&
        0.5f == p->f10 && 0.5f == p->f14 && 0.5f == p->f18) {
      ok = 1;
    }
  }
  Unk6ff680Obj *o = (Unk6ff680Obj *)g_unk029f3e18;
  if (o != 0) {
    o->flag = ok;
    if (!ok) {
      g_unk02a109b0.f0 = p->f0 - 1.0;
      g_unk02a109b0.f4 = p->f4;
      g_unk02a109b0.f8 = p->f8;
      f32 v = p->fc > 0.25 ? p->fc : 0.25f;
      v = FUN_00742370(v);
      g_unk02a109b0.fc = v * 0.3606737554073334 + 0.50390625;
      g_unk02a109b0.f10 = p->f10;
      g_unk02a109b0.f14 = p->f14;
      g_unk02a109b0.f18 = p->f18;
      g_unk02a109b0.f1c = p->f1c;
      g_unk02a109b0.f20 = p->f20;
      o->ptr = &g_unk02a109b0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ff9c0
void FUN_006ff9c0() {
  i32 a = g_unk029f3f74;
  i32 b = g_unk029f3f78;
  if (g_unk029f3e04) {
    ((Unk6ff9c0Obj *)g_unk029f3e04)->m8570(a, b);
  }
  if (g_unk029f3e14) {
    ((Unk6ff9c0Obj *)g_unk029f3e14)->m8ca0(a, b);
  }
  if (g_unk029f3e18) {
    ((Unk6ff9c0Obj *)g_unk029f3e18)->m8ce0(a, b);
  }
  if (g_unk029f3e08) {
    ((Unk6ff9c0Obj *)g_unk029f3e08)->m8810(a, b);
  }
  FUN_006e83b0(a, b);
}

// FUNCTION: LEGOBATMAN 0x006ffa60
void FUN_006ffa60(UnkGraphicsRenderTexture *texture, f32 x, f32 y) {
  f32 v[4];
  PCDeviceSetRenderState(0xa8, 0);
  Nu3dSetShaders(g_unk029f3e38);
  v[0] = x;
  v[1] = y;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)PCDeviceSamplerInvalidation[5][0] != sampler_tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[5][1] != sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture(texture, 5);
  PCDisplayHandlerSetZModeHook(2);
  FUN_006e84a0();
  PCDeviceSetRenderState(0xa8, -1);
}

// FUNCTION: LEGOBATMAN 0x006ffb10
void Unk_006ffb10(void) {
  i32 w = g_unk009a18e8;
  i32 h = g_unk009a18ec;
  g_unk029f3e5c = NuEffectTexCreate2D(w, h, 1, 0x11, 2);
}

// FUNCTION: LEGOBATMAN 0x006ffb40
void Unk_006ffb40(void) {}

struct UnkRenderTexFilter;
i32 PCGraphicsEffectTextureWidth(UnkGraphicsRenderTexture *texture);
i32 PCGraphicsEffectTextureHeight(UnkGraphicsRenderTexture *texture);
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture,
                                            i32 first, i32 second, i32 third);
void FUN_006e5fc0(void *p);
i32 FUN_006e5ec0(void *p);
i32 FUN_006e5ed0(void *p);
extern Unk006fe540Shaders *g_unk029f3e2c;

void FUN_006e47f0(nueffecttex_s *p);
// FUNCTION: LEGOBATMAN 0x006ffb50
void FUN_006ffb50() {
  if (g_unk029f3e5c != 0) {
    FUN_006e47f0(g_unk029f3e5c);
    g_unk029f3e5c = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ffb80
void FUN_006ffb80(UnkGraphicsRenderTexture *texture, void *src) {
  FUN_006e5fc0(src);
  i32 w = FUN_006e5ec0(src);
  i32 h = FUN_006e5ed0(src);
  i32 tw = PCGraphicsEffectTextureWidth(texture);
  i32 th = PCGraphicsEffectTextureHeight(texture);
  i32 filter;
  if (tw == w && th == h) {
    filter = 1;
  } else {
    filter = 2;
  }
  Nu3dSetShaders(g_unk029f3e2c);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)texture, filter,
                                         filter, 0);
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)PCDeviceSamplerInvalidation[0][0] != sampler_tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[0][1] != sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture(texture, 0);
  FUN_006e84a0();
  PCGraphicsBindEffectTexture(0, 0);
}

void FUN_006e5ef0(void *p, i32 a, i32 *b);

// FUNCTION: LEGOBATMAN 0x006ffc40
void FUN_006ffc40(UnkGraphicsRenderTexture *texture, void *src) {
  i32 d[2];
  f32 v[4];
  d[0] = 4;
  FUN_006e5ef0(src, 1, d);
  FUN_006e5fc0(src);
  i32 w = FUN_006e5ec0(src);
  d[1] = FUN_006e5ed0(src);
  i32 tw = PCGraphicsEffectTextureWidth(texture);
  i32 th = PCGraphicsEffectTextureHeight(texture);
  i32 filter;
  if (tw == w && th == d[1]) {
    filter = 1;
  } else {
    filter = 2;
  }
  Nu3dSetShaders(g_unk029f3e38);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)texture, filter,
                                         filter, 0);
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)PCDeviceSamplerInvalidation[5][0] != sampler_tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[5][1] != sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture(texture, 5);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  FUN_006e84a0();
  FUN_006e5ef0(src, 0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

extern "C" void PCGraphicsEffectTextureDimensions(void *info, void *tex, i32 *a,
                                                  i32 *b);
void FUN_006f4a80(void *info, i32 zero, void *tex);
void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture,
                                          i32 a, i32 b);
extern u32 g_unk00b09808[2];
extern u32 g_unk00b09810[2];
void Unk_006e5f60(i32, u8);

extern Unk006fe540Shaders *g_unk029f3e30;
extern u32 g_unk00b09830[2];

// FUNCTION: LEGOBATMAN 0x006ffd40
void FUN_006ffd40(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1, void *src) {
  f32 v[4];
  FUN_006e5fc0(src);
  Nu3dSetShaders(g_unk029f3e30);
  i32 tw = PCGraphicsEffectTextureWidth(tex0);
  i32 th = PCGraphicsEffectTextureHeight(tex0);
  i32 filter;
  if (FUN_006e5ec0(src) == tw && FUN_006e5ed0(src) == th) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex0, filter,
                                         filter, 0);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex1, filter,
                                         filter, 0);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (g_unk00b09808[0] != t[0] || g_unk00b09808[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture(tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (g_unk00b09830[0] != t[0] || g_unk00b09830[1] != t[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(tex1));
    }
  }
  PCGraphicsBindEffectTexture(tex1, 5);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0x17, 8);
  FUN_006e84a0();
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

extern u32 g_unk00b09818[2];

// FUNCTION: LEGOBATMAN 0x006ffee0
void FUN_006ffee0(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1,
                  UnkGraphicsRenderTexture *tex2, void *src) {
  f32 v[4];
  FUN_006e5fc0(src);
  Nu3dSetShaders(g_unk029f3e30);
  i32 tw = PCGraphicsEffectTextureWidth(tex0);
  i32 th = PCGraphicsEffectTextureHeight(tex0);
  i32 filter;
  if (FUN_006e5ec0(src) == tw && FUN_006e5ed0(src) == th) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex0, filter,
                                         filter, 0);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex1, filter,
                                         filter, 0);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex2, filter,
                                         filter, 0);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (g_unk00b09808[0] != t[0] || g_unk00b09808[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture(tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (g_unk00b09818[0] != t[0] || g_unk00b09818[1] != t[1]) {
      PCGraphicsSetSamplerTuple(2, PCGraphicsEffectTextureSampler(tex1));
    }
  }
  PCGraphicsBindEffectTexture(tex1, 2);
  if (tex2 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex2);
    if (g_unk00b09830[0] != t[0] || g_unk00b09830[1] != t[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(tex2));
    }
  }
  PCGraphicsBindEffectTexture(tex2, 5);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0x17, 8);
  FUN_006e84a0();
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 5);
}

// FUNCTION: LEGOBATMAN 0x007000d0
void FUN_007000d0(void *info, void *src, UnkGraphicsRenderTexture *tex0,
                  i32 nib, Unk006fe540Shaders *shaders,
                  UnkGraphicsRenderTexture *tex1) {
  i32 w, h;
  PCGraphicsEffectTextureDimensions(info, src, &w, &h);
  FUN_006f4a80(info, 0, src);
  Nu3dSetShaders(shaders);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex0, 2, 2, 1);
  PCGraphicsEffectTextureSetLowNibbles(tex0, nib, nib);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (g_unk00b09808[0] != t[0] || g_unk00b09808[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture(tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (g_unk00b09810[0] != t[0] || g_unk00b09810[1] != t[1]) {
      PCGraphicsSetSamplerTuple(1, PCGraphicsEffectTextureSampler(tex1));
    }
    PCGraphicsBindEffectTexture(tex1, 1);
  }
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e84a0();
  Unk_006e5f60(0, 1);
  PCGraphicsBindEffectTexture(0, 0);
  if (tex1 != 0) {
    PCGraphicsBindEffectTexture(0, 1);
  }
}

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

// FUNCTION: LEGOBATMAN 0x007012a0
void Unk_007012a0(void) {}

// FUNCTION: LEGOBATMAN 0x007012b0
void Unk_007012b0(void) {}

// FUNCTION: LEGOBATMAN 0x007012c0
void Unk_007012c0(void) {}

// FUNCTION: LEGOBATMAN 0x007012d0
void Unk_007012d0(void) {}

// FUNCTION: LEGOBATMAN 0x007012e0
void __stdcall Unk_007012e0(i32 a) {}

// FUNCTION: LEGOBATMAN 0x007012f0
void Unk_007012f0(void) {}
