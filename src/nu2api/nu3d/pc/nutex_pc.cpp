// nu2api/nu3d/pc/nutex_pc.cpp: certain range 0x006e6060..0x006e7bf0.

#include "../../numath/nuinline_unk.h"
#include "../../numath/numtx_inline_unk.h"
#include "../../numath/nutrig_unk.h"
#include "../nu3d_types.h"
#include "pc_types.h"
#include <d3d9.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006e42b0
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006e4310
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006e4100
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006e4120
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006e41c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006e41d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006e41f0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006e4210
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006e4230
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x006e4250
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x006e4270
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006e4280
static f32 NuVecMagSqrInline(f32 *v);

// d3dCalls.cpp / d3dApiCalls.cpp wrappers (batman/), not yet named.
extern "C" void D3DUnk005290c0();
extern "C" void D3DUnk005290d0();
extern "C" void D3DUnk00531350(int a, int b, IDirect3DTexture9 **out);
extern "C" void D3DUnk005314d0(IDirect3DTexture9 **tex);
extern "C" void D3DUnk00531110(D3DVIEWPORT9 *vp);
extern "C" void D3DUnk00531060(void *p);
extern "C" void D3DUnk00530bf0(void *p);
extern "C" void NuUnk0069ca10(float f);

struct NuTex {
  int width;
  int height;
  unsigned char pad[0x74 - 8];
  int unk74;
  int unk78;
  IDirect3DTexture9 *d3dtex;
};

// GLOBAL: LEGOBATMAN 0x029dcbd4
int g_nutex_029dcbd4;
// GLOBAL: LEGOBATMAN 0x029dcbdc
int g_nutex_029dcbdc;
// GLOBAL: LEGOBATMAN 0x029dcbe8
IUnknown *g_nutex_029dcbe8;
// GLOBAL: LEGOBATMAN 0x029dcbec
void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
void *g_nutex_029dcbf0;
// GLOBAL: LEGOBATMAN 0x00b0ba90
D3DVIEWPORT9 g_nutex_viewport;

// NuPostFilterGen's inline members (saga NuPostFilterGen.h), emitted in this
// TU in class order.
struct NuPostFilterGen {
  NuPostFilterGen() : enabled(false) {}
  virtual ~NuPostFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(int width, int height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  int program;  // 0x08
};

#include "../../numath/numtx.h"

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e4320
static void PCSpecialTransposeMatrix(NUMTX *out, NUMTX *matrix) {
  f32 saved;
  out->m00 = matrix->m00;
  saved = matrix->m01;
  out->m01 = matrix->m10;
  out->m10 = saved;
  saved = matrix->m02;
  out->m02 = matrix->m20;
  out->m20 = saved;
  saved = matrix->m03;
  out->m03 = matrix->m30;
  out->m30 = saved;
  out->m11 = matrix->m11;
  saved = matrix->m12;
  out->m12 = matrix->m21;
  out->m21 = saved;
  saved = matrix->m13;
  out->m13 = matrix->m31;
  out->m31 = saved;
  out->m22 = matrix->m22;
  saved = matrix->m23;
  out->m23 = matrix->m32;
  out->m32 = saved;
  out->m33 = matrix->m33;
}

// Keeps PCSpecialTransposeMatrix alive, emitted out-of-line with the original's
// convention (out->ecx, matrix->eax). Its real caller (0x6f1720) is matched in
// unk_006f3b70.cpp against a second static copy; this stand-in goes when the
// two files become the one translation unit they were.
void Unk_InlineUser_006e4320(NUMTX *out, NUMTX *matrix) {
  PCSpecialTransposeMatrix(out, matrix);
}

extern i32 g_unk009d1018;

// STUB: LEGOBATMAN 0x006e45b0
static i32 PCGraphicsFormatToD3d(i32 format) {
  switch (format) {
  case 2:
    return 21;
  case 1:
    return 22;
  case 4:
    return 75;
  case 10:
    return 114;
  case 5:
  case 13:
    return g_unk009d1014;
  case 6:
    return g_unk009d1018;
  case 7:
  case 15:
    return g_unk009d101c;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e46b0
NuPostFilterGen::~NuPostFilterGen() {}

// FUNCTION: LEGOBATMAN 0x006e46c0
void NuPostFilterGen::initTextureResources(int width, int height) {}

// FUNCTION: LEGOBATMAN 0x006e46d0
void NuPostFilterGen::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e46e0
void NuPostFilterGen::render() {}

// SYNTHETIC: LEGOBATMAN 0x006e46f0 NuPostFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x006e4710
void NuPostFilterGen::reset() { enabled = false; }

// FUNCTION: LEGOBATMAN 0x006e4720
void NuPostFilterGen::resetAll() {}

// FUNCTION: LEGOBATMAN 0x006e4730
bool NuPostFilterGen::isEnabled() { return enabled; }

// Minimal GRAPHICS_RENDER_TEXTURE view (saga-pc nu3d_includes.h): u16
// width/height/mip_count near the top, flags union at 0x20 (verified by match).
struct UnkGraphicsRenderTexture {
  void *resource;    // 0x00
  u16 width;         // 0x04
  u16 height;        // 0x06
  u16 depth;         // 0x08
  u16 mip_count;     // 0x0a
  u8 pad0c[0x14];    // 0x0c
  u32 flags;         // 0x20
  u32 sampler_extra; // 0x24
};

// FUNCTION: LEGOBATMAN 0x006e4790
void Unk_006e4790(void) {}

// FUNCTION: LEGOBATMAN 0x006e47a0
i32 Unk_006e47a0(void) { return 0; }

struct Unk6e47f0Tex {
  IUnknown *a;
  u16 w;
  u16 h;
  u16 pad8;
  u16 fmt;
  char padc[0x28 - 0xc];
  IUnknown *b;
  i32 f2c;
  char pad30[0x38 - 0x30];
};
extern Unk6e47f0Tex g_unk00b10ad8_v[32];
extern i32 g_unk029dcbb8;

// STUB: LEGOBATMAN 0x006e47f0
void FUN_006e47f0(Unk6e47f0Tex *t) {
  if (t == 0) {
    return;
  }
  i32 i = 0;
  for (; i < 32; i++) {
    if (&g_unk00b10ad8_v[i] == t) {
      break;
    }
  }
  if (i == 32) {
    return;
  }
  if (t->f2c == -1) {
    Unk6e47f0Tex *e = &g_unk00b10ad8_v[i];
    if (e->a != 0) {
      e->a->Release();
      e->a = 0;
    }
    if (e->b != 0) {
      e->b->Release();
      e->b = 0;
    }
  }
  f32 m = t->fmt == 1 ? 1.0f : g_unk008510f4;
  i32 sz = -(t->w * t->h) * 4;
  g_unk029dcbb8 += (i32)(sz * m);
  memset(&g_unk00b10ad8_v[i], 0, 0x38);
  g_unk0299656c[i] = 0;
}

// from saga-pc nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e4900
i32 PCGraphicsEffectTextureWidth(UnkGraphicsRenderTexture *texture) {
  return texture->width;
}

// FUNCTION: LEGOBATMAN 0x006e4910
i32 PCGraphicsEffectTextureHeight(UnkGraphicsRenderTexture *texture) {
  return texture->height;
}

// FUNCTION: LEGOBATMAN 0x006e4950
i32 PCGraphicsEffectTextureMipCount(UnkGraphicsRenderTexture *texture) {
  return texture->mip_count;
}

// FUNCTION: LEGOBATMAN 0x006e4980
void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture,
                                          u32 low, u32 high) {
  texture->flags =
      (texture->flags & 0xffffff00) | ((high & 0xf) << 4) | (low & 0xf);
}

// from saga-pc nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e49b0
void PCGraphicsEffectTextureSetSamplerExtra(UnkGraphicsRenderTexture *texture,
                                            i32 value) {
  texture->sampler_extra = (u32)value;
}

struct UnkRenderTexFilter {
  u8 pad00[0x20];
  u32 low : 17;
  u32 min_filter : 3;
  u32 mag_filter : 3;
  u32 mip_filter : 3;
};

static i32 PCGraphicsFilterMode(i32 mode) {
  switch (mode) {
  case 0:
    return 0;
  case 1:
    return 1;
  case 2:
    return 2;
  case 3:
    return 3;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e49c0
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture,
                                            i32 first, i32 second, i32 third) {
  texture->min_filter = PCGraphicsFilterMode(first);
  texture->mag_filter = PCGraphicsFilterMode(second);
  texture->mip_filter = PCGraphicsFilterMode(third);
}

struct UnkRenderTexWrap {
  u8 pad00[0x20];
  u32 low : 8;
  u32 address_u : 3;
  u32 address_v : 3;
};

static i32 PCGraphicsAddressMode(i32 mode) {
  switch (mode) {
  case 0:
    return 1;
  case 1:
    return 2;
  case 2:
    return 3;
  case 3:
    return 4;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e4b90
void PCGraphicsEffectTextureSetWrapFields(UnkRenderTexWrap *texture, i32 first,
                                          i32 second) {
  texture->address_u = PCGraphicsAddressMode(first);
  texture->address_v = PCGraphicsAddressMode(second);
}

struct Unk6e4dd0Tex {
  IUnknown *a;
  u16 w;
  u16 h;
  u16 f8;
  u16 fmt;
  u16 fc;
  char pade[0x10 - 0xe];
  i32 f10;
  i32 f14;
  i32 f18;
  i32 f1c;
  void *f20;
  i32 f24;
  IUnknown *b;
  i32 f2c;
  i32 f30;
  i32 f34;
};
extern char g_unk012449d0[];
extern i32 g_unk029dcbb8;

// STUB: LEGOBATMAN 0x006e4dd0
void FUN_006e4dd0(Unk6e4dd0Tex *t) {
  f32 m = t->fmt == 1 ? 1.0f : g_unk008510f4;
  i32 sz = -(t->w * t->h) * 4;
  g_unk029dcbb8 += (i32)(sz * m);
  if (t->f2c == -1 && t->a != 0) {
    t->a->Release();
    t->a = 0;
  }
  t->w = 0;
  t->h = 0;
  t->f8 = 0;
  t->fmt = 0;
  t->fc = 0;
  t->f10 = 1;
  t->f14 = 0;
  t->f18 = 0;
  t->f1c = 0;
  t->a = 0;
  t->f2c = -1;
  t->f30 = 0;
  t->f34 = 0;
  t->f24 = 0;
  t->f20 = g_unk012449d0;
  if (t->b != 0) {
    t->b->Release();
    t->b = 0;
  }
}

struct Unk6e5060Out {
  IDirect3DTexture9 *tex;
  u16 w;
  u16 h;
  u16 f8;
  u16 fa;
  u16 fc;
  char pade[0x10 - 0xe];
  i32 f10;
  i32 f14;
  i32 f18;
  i32 f1c;
  void *f20;
  i32 f24;
  char pad28[4];
  i32 f2c;
  i32 f30;
  i32 f34;
};

struct Unk6e5060Src {
  char pad0[0x7c];
  IDirect3DTexture9 *d3dtex;
};
struct NuTexUnk006e6880Tex;
NuTexUnk006e6880Tex *NuTextureGetDimensions(i32 tex_id);

struct Unk6e4eb0Backend {
  u32 GetMultisampleType();
};
extern Unk6e4eb0Backend g_d3dCoreGrab;
extern i32 g_menuMultisampleMode;
extern i32 g_menuMultisampleLevels[5];
extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format,
                                           i32 multisample, u32 quality,
                                           BOOL discard, void **surface,
                                           HANDLE *shared_handle);
extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels,
                                      u32 usage, i32 format, i32 pool,
                                      void **texture);

// STUB: LEGOBATMAN 0x006e4eb0
void FUN_006e4eb0(Unk6e4dd0Tex *t, i32 w, i32 h, i32 levels, i32 a, i32 b,
                  i32 format) {
  t->w = (u16)w;
  t->h = (u16)h;
  t->fmt = (u16)levels;
  t->fc = (u16)levels;
  t->f18 = a;
  t->f1c = b;
  t->f8 = 0;
  t->f10 = 1;
  t->f14 = format;
  t->f2c = -1;
  t->b = NULL;
  t->f30 = 0;
  t->f34 = 0;
  t->f24 = 0;
  t->f20 = g_unk012449d0;
  i32 fmt = PCGraphicsFormatToD3d(format);
  if (fmt == 0x4b) {
    t->f1c = 0;
    t->fmt = 1;
    PCDeviceCreateDepthSurface(t->w, t->h, PCGraphicsFormatToD3d(format),
                               g_d3dCoreGrab.GetMultisampleType(),
                               g_menuMultisampleLevels[g_menuMultisampleMode],
                               1, (void **)&t->b, 0);
    g_unk029dcbb8 += t->h * t->w * 4;
    return;
  }
  i32 usage = 0;
  if (*(volatile i32 *)&t->f18 == 1) {
    usage = 1;
    if (format == 4 || format == 5 || format == 6 || format == 7 ||
        format == 13 || format == 15) {
      usage = 2;
    }
  }
  PCDeviceCreateTexture(t->w, t->h, t->fmt, usage, fmt, t->f1c, (void **)t);
  t->fmt = (u16)((IDirect3DTexture9 *)t->a)->GetLevelCount();
  f32 m = t->fmt == 1 ? 1.0f : g_unk008510f4;
  i32 sz = t->h * t->w * 4;
  g_unk029dcbb8 += (u32)(sz * m);
}

// STUB: LEGOBATMAN 0x006e5060
void FUN_006e5060(Unk6e5060Out *out, i32 tex_id) {
  IDirect3DTexture9 *tex =
      ((Unk6e5060Src *)NuTextureGetDimensions(tex_id))->d3dtex;
  out->tex = tex;
  if (tex == 0) {
    memset(out, 0, 0x38);
    return;
  }
  D3DSURFACE_DESC desc;
  tex->GetLevelDesc(0, &desc);
  out->w = (u16)desc.Width;
  out->h = (u16)desc.Height;
  out->f8 = 0;
  out->fa = (u16)out->tex->GetLevelCount();
  out->fc = out->fa;
  out->f10 = 1;
  i32 fmt = desc.Format;
  i32 r;
  if (fmt == g_unk009d1014) {
    r = 13;
  } else if (fmt == g_unk009d101c) {
    r = 15;
  } else if (fmt >= 0x15 &&
             (fmt <= 0x16 ? (r = 2, 1) : (fmt == 0x4b ? (r = 4, 1) : 0))) {
  } else {
    r = 0;
  }
  out->f14 = r;
  out->f2c = tex_id;
  out->f30 = 0;
  out->f34 = 0;
  out->f18 = desc.Usage & 1;
  out->f1c = desc.Pool;
  out->f24 = 0;
  out->f20 = g_unk012449d0;
}

// FUNCTION: LEGOBATMAN 0x006e5160
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture) {
  return &texture->flags;
}

extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
struct PCEffectTexView {
  void *resource;
};

struct Unk6e5270View {
  char pad0[0x30];
  i32 value;
};
extern i32 g_unk00adf68c;

extern void FUN_006e4eb0(Unk6e4dd0Tex *t, i32 w, i32 h, i32 levels, i32 a,
                         i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x006e5190
void PCGraphicsResizeEffectTexture(Unk6e4dd0Tex *texture, i32 width, i32 height,
                                   i32 levels) {
  if (texture == NULL) {
    return;
  }
  f32 m = texture->fmt != 1 ? g_unk008510f4 : 1.0f;
  i32 sz = (i32)((0u - (u32)texture->w * texture->h) * 4u);
  g_unk029dcbb8 += (u32)(sz * m);
  if (texture->f2c == -1 && texture->a != NULL) {
    texture->a->Release();
    texture->a = NULL;
  }
  if (texture->b != NULL) {
    texture->b->Release();
    texture->b = NULL;
  }
  FUN_006e4eb0(texture, width > 0 ? width : texture->w,
               height > 0 ? height : texture->h,
               levels > 0 ? levels : texture->fc, texture->f18, texture->f1c,
               texture->f14);
}

// FUNCTION: LEGOBATMAN 0x006e5270
void SetUnk6e5270Value(Unk6e5270View *p) {
  if (p != NULL) {
    p->value = g_unk00adf68c;
  }
}

// FUNCTION: LEGOBATMAN 0x006e5290
void SetUnk6e5290Value(Unk6e5270View *p) {
  if (p != NULL) {
    *(i32 *)((char *)p + 0x34) = g_unk00adf68c;
  }
}

// FUNCTION: LEGOBATMAN 0x006e52b0
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage) {
  if (texture != NULL) {
    PCDeviceSetTexture(stage, texture->resource);
  } else {
    PCDeviceSetTexture(stage, NULL);
  }
}

extern i32 dat_00b10a48;
extern i32 dat_00b10a4c;
extern i32 dat_00b10a50;
extern i32 dat_00b10a54;
extern i32 dat_00b10a58;
extern i32 dat_00b10a5c;
extern i32 dat_00b10a60;
extern i32 dat_00b10a64;
extern i32 dat_00b10a68;
extern i32 dat_00b10a6c;
extern i32 dat_00b10a70;
extern i32 dat_00b10a74;

struct Unk6e5300Entry {
  IUnknown *a;
  u16 w;
  u16 h;
  u16 pad8;
  u16 fmt;
  char padc[0x28 - 0xc];
  IUnknown *b;
  i32 f2c;
  char pad30[0x38 - 0x30];
};
extern Unk6e5300Entry g_unk00b10ad8[32];
extern i32 g_unk029dcbb8;

// STUB: LEGOBATMAN 0x006e5300
void FUN_006e5300(void) {
  for (i32 i = 0; i < 32; i++) {
    Unk6e5300Entry *e = &g_unk00b10ad8[i];
    if (g_unk0299656c[i] != 0 && e->f2c == -1) {
      if (e->a != 0) {
        e->a->Release();
        e->a = 0;
      }
      if (e->b != 0) {
        e->b->Release();
        e->b = 0;
      }
      f32 m = e->fmt == 1 ? 1.0f : 1.5f;
      i32 sz = -(e->w * e->h) * 4;
      g_unk029dcbb8 += (i32)(sz * m);
    }
  }
}

extern Unk6e4dd0Tex g_unk00b10ad8_tex[32];

// FUNCTION: LEGOBATMAN 0x006e53d0
void FUN_006e53d0(void) {
  for (i32 i = 0; i != 32; i++) {
    Unk6e4dd0Tex *e = &g_unk00b10ad8_tex[i];
    if (g_unk0299656c[i] != 0 && e->f10 - 1 == 0 && e->f2c == -1 && e->a == 0 &&
        e->b == 0) {
      FUN_006e4eb0(e, e->w, e->h, e->fmt, e->f18, e->f1c, e->f14);
    }
  }
}

// STUB: LEGOBATMAN 0x006e5520
void FUN_006e5520(i32 *s) {
  dat_00b10a48 = s[0];
  dat_00b10a4c = s[1];
  dat_00b10a50 = s[2];
  dat_00b10a54 = s[3];
  dat_00b10a58 = s[4];
  dat_00b10a5c = s[5];
  dat_00b10a60 = s[6];
  dat_00b10a64 = s[7];
  dat_00b10a68 = s[8];
  dat_00b10a6c = s[9];
  dat_00b10a70 = s[10];
  dat_00b10a74 = s[11];
}

extern i32 dat_00b10a18;
extern i32 dat_00b10a1c;
extern i32 dat_00b10a20;
extern i32 dat_00b10a24;
extern i32 dat_00b10a28;
extern i32 dat_00b10a2c;
extern i32 dat_00b10a30;
extern i32 dat_00b10a34;
extern i32 dat_00b10a38;
extern i32 dat_00b10a3c;
extern i32 dat_00b10a40;
extern i32 dat_00b10a44;

// STUB: LEGOBATMAN 0x006e5590
void FUN_006e5590(i32 *s) {
  dat_00b10a18 = s[0];
  dat_00b10a1c = s[1];
  dat_00b10a20 = s[2];
  dat_00b10a24 = s[3];
  dat_00b10a28 = s[4];
  dat_00b10a2c = s[5];
  dat_00b10a30 = s[6];
  dat_00b10a34 = s[7];
  dat_00b10a38 = s[8];
  dat_00b10a3c = s[9];
  dat_00b10a40 = s[10];
  dat_00b10a44 = s[11];
}

extern i32 dat_00b10aa8;
extern i32 dat_00b10aac;
extern i32 dat_00b10ab0;
extern i32 dat_00b10ab4;
extern i32 dat_00b10ab8;
extern i32 dat_00b10abc;
extern i32 dat_00b10ac0;
extern i32 dat_00b10ac4;
extern i32 dat_00b10ac8;
extern i32 dat_00b10acc;
extern i32 dat_00b10ad0;
extern i32 dat_00b10ad4;

// STUB: LEGOBATMAN 0x006e5600
void FUN_006e5600(i32 *s) {
  dat_00b10aa8 = s[0];
  dat_00b10aac = s[1];
  dat_00b10ab0 = s[2];
  dat_00b10ab4 = s[3];
  dat_00b10ab8 = s[4];
  dat_00b10abc = s[5];
  dat_00b10ac0 = s[6];
  dat_00b10ac4 = s[7];
  dat_00b10ac8 = s[8];
  dat_00b10acc = s[9];
  dat_00b10ad0 = s[10];
  dat_00b10ad4 = s[11];
}

extern i32 dat_00b10a78;
extern i32 dat_00b10a7c;
extern i32 dat_00b10a80;
extern i32 dat_00b10a84;
extern i32 dat_00b10a88;
extern i32 dat_00b10a8c;
extern i32 dat_00b10a90;
extern i32 dat_00b10a94;
extern i32 dat_00b10a98;
extern i32 dat_00b10a9c;
extern i32 dat_00b10aa0;
extern i32 dat_00b10aa4;

// STUB: LEGOBATMAN 0x006e5670
void FUN_006e5670(i32 *s) {
  dat_00b10a78 = s[0];
  dat_00b10a7c = s[1];
  dat_00b10a80 = s[2];
  dat_00b10a84 = s[3];
  dat_00b10a88 = s[4];
  dat_00b10a8c = s[5];
  dat_00b10a90 = s[6];
  dat_00b10a94 = s[7];
  dat_00b10a98 = s[8];
  dat_00b10a9c = s[9];
  dat_00b10aa0 = s[10];
  dat_00b10aa4 = s[11];
}

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern i32 g_rndr_9a1a7c;

// STUB: LEGOBATMAN 0x006e5b20
static void SetDepthMode(i32 mode) {
  g_rndr_9a1a7c = mode;
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 1:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 2:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    break;
  case 3:
    PCDeviceSetRenderState(7, 0);
    break;
  }
}

struct Unk6e5cf0 {
  i32 enabled;
  i32 color;
  f32 f8, fc, f10, f14;
};
extern "C" void FUN_00692d10(i32 a, i32 b);

// STUB: LEGOBATMAN 0x006e5cf0
static void FUN_006e5cf0(Unk6e5cf0 *t, i32 zero) {
  f32 black[4];
  f32 col[4];
  f32 v[4];
  if (t->enabled == 0) {
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    FUN_00692d10(0x44, (i32)v);
    return;
  }
  col[0] = (t->color & 0xff) / 255.0;
  col[1] = ((t->color >> 8) & 0xff) / 255.0;
  col[2] = ((t->color >> 16) & 0xff) / 255.0;
  col[3] = ((t->color >> 24) & 0xff) / 255.0;
  v[0] = t->f8;
  v[1] = t->fc;
  v[2] = t->f14;
  v[3] = t->f10;
  black[0] = 0.0f;
  black[1] = 0.0f;
  black[2] = 0.0f;
  black[3] = 1.0f;
  FUN_00692d10(0x43, (i32)(zero != 0 ? black : col));
  FUN_00692d10(0x44, (i32)v);
}

// FUNCTION: LEGOBATMAN 0x006e5eb0
i32 Unk_006e5eb0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ec0
i32 Unk_006e5ec0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ed0
i32 Unk_006e5ed0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ef0
void Unk_006e5ef0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f60
void Unk_006e5f60(void) {}

// FUNCTION: LEGOBATMAN 0x006e5fc0
void Unk_006e5fc0(void) {}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
extern "C" int NuStrFixExt(char *dst, char *src, char *ext, int dst_size);
extern "C" int NuFileOpen(char *path, int mode);
extern "C" __int64 NuFileOpenSize(int id);
extern "C" int NuFileRead(int file, void *buf, int size);
extern "C" void NuFileClose(int file);
void Unk_006e40e0(void);
int Unk_AddNativeTex(void *tex);
struct Unk6e6060Tex {
  u8 pad0[0x74];
  void *data;
  int size;
  u8 pad7c[4];
};

// FUNCTION: LEGOBATMAN 0x006e6060
int FUN_006e6060(char *path, Unk6e6060Tex **cursor) {
  char buf[0x400];
  if (*path == 0) {
    return 0;
  }
  if (NuStrFixExt(buf, path, "dds", 0x400) == 0) {
    Unk_006e40e0();
    return 0;
  }
  int file = NuFileOpen(buf, 0);
  if (file == 0) {
    return 0;
  }
  int size = (int)NuFileOpenSize(file);
  void *data = NuMemAllocFn(size, __FILE__, 0x45);
  NuFileRead(file, data, size);
  NuFileClose(file);
  Unk6e6060Tex *tex = *cursor;
  *cursor = tex + 1;
  memset(tex, 0, 0x80);
  tex->data = data;
  tex->size = size;
  int id = Unk_AddNativeTex(tex);
  NuMemFreeFn(data, __FILE__, 0x5c);
  return id;
}

// FUNCTION: LEGOBATMAN 0x006e6170
void NuTexUpdateSize(NuTex *tex) {
  D3DSURFACE_DESC desc;
  if (tex && tex->unk74 && tex->unk78) {
    D3DUnk005290c0();
    D3DUnk00531350(tex->unk74, tex->unk78, &tex->d3dtex);
    tex->d3dtex->GetLevelDesc(0, &desc);
    D3DUnk005290d0();
    tex->width = desc.Width;
    tex->height = desc.Height;
  }
}

// FUNCTION: LEGOBATMAN 0x006e61e0
void NuTexUnk006e61e0(NuTex *tex) {
  if (tex && tex->unk74 && tex->unk78) {
    D3DUnk005290c0();
    D3DUnk005314d0(&tex->d3dtex);
    D3DUnk005290d0();
  }
}

// FUNCTION: LEGOBATMAN 0x006e6220
int NuTexUnk006e6220() { return 0; }

// FUNCTION: LEGOBATMAN 0x006e6230
int NuTexUnk006e6230() { return -1; }

// FUNCTION: LEGOBATMAN 0x006e6240
void NuTexUnk006e6240() {}

extern "C" void D3DUnk00531410(const char *path, IDirect3DBaseTexture9 **out);
extern "C" void D3DUnk00531230(const char *path, IDirect3DTexture9 **out);

// GLOBAL: LEGOBATMAN 0x029dcbbc
extern IDirect3DBaseTexture9 *g_LegoEnvTexture;
// GLOBAL: LEGOBATMAN 0x029dcbc0
extern IDirect3DBaseTexture9 *g_PhongEnvTexture;
// GLOBAL: LEGOBATMAN 0x00b0988c
extern IDirect3DTexture9 *g_permTexture2d;
// GLOBAL: LEGOBATMAN 0x02996568
extern IDirect3DTexture9 *g_permGradTexture;

// FUNCTION: LEGOBATMAN 0x006e6290
void NuTexInitExPS() {
  D3DUnk00531410("pc\\stuff\\LegoCubeMap.dds", &g_LegoEnvTexture);
  D3DUnk00531410("pc\\stuff\\PhongMap.dds", &g_PhongEnvTexture);
  D3DUnk00531230("c:\\cutviewer\\permTexture2d.dds", &g_permTexture2d);
  if (g_permTexture2d == 0) {
    D3DUnk00531230("c:\\_PC GSCs\\permTexture2d.dds", &g_permTexture2d);
  }
  D3DUnk00531230("c:\\cutviewer\\permGradTexture.dds", &g_permGradTexture);
  if (g_permGradTexture == 0) {
    D3DUnk00531230("c:\\_PC GSCs\\permGradTexture.dds", &g_permGradTexture);
  }
}

// FUNCTION: LEGOBATMAN 0x006e6310
void NuTexUnk006e6310() {}

// FUNCTION: LEGOBATMAN 0x006e6330
void NuTexUnk006e6330() {}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
int NuTexCreate(NuTex *tex);

// GLOBAL: LEGOBATMAN 0x009a2190
extern int g_nutex_unresolved_tid; // initialised to -1
// GLOBAL: LEGOBATMAN 0x0099f830
extern unsigned char g_nutex_unresolved_bits[];

// FUNCTION: LEGOBATMAN 0x006e6340
int NuTexGetUnresolvedTextureTIDPS() {
  if (g_nutex_unresolved_tid == -1) {
    NuTex *tex = (NuTex *)NuMemAllocFn(0x80, __FILE__, 0x107);
    memset(tex, 0, 0x80);
    tex->unk74 = (int)g_nutex_unresolved_bits;
    tex->unk78 = 0x2080;
    g_nutex_unresolved_tid = NuTexCreate(tex);
  }
  return g_nutex_unresolved_tid;
}

// Bits per pixel by texture format; case bodies are in source order, the
// jump table is by case value.
// FUNCTION: LEGOBATMAN 0x006e6390
int NuTexFormatBpp(int format) {
  switch (format) {
  case 0:
  case 1:
    return 16;
  case 2:
    return 24;
  case 3:
    return 32;
  case 5:
  case 20:
    return 8;
  case 4:
    return 4;
  default:
    return 0;
  }
}

i32 NuTexPixelBits(i32 type);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e6400
i32 NuTexImageSize(i32 type, i32 width, i32 height) {
  return NuTexPixelBits(type) * width * height / 8;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e6430
i32 NuTexImageSizeMips(i32 type, i32 width, i32 height, i32 mips) {
  i32 bits = NuTexPixelBits(type);
  i32 size = (bits * width * height) >> 3;
  i32 level;

  for (level = 0; level < mips;) {
    level++;
    size += ((width >> level) * (height >> level) * bits) >> 3;
  }
  return size;
}

struct NuTexUnk006e6880Tex {
  char pad0[0x7c];
  IDirect3DTexture9 *d3dtex;
};
NuTexUnk006e6880Tex *NuTextureGetDimensions(i32 tex_id);

// STUB: LEGOBATMAN 0x006e6880
u32 NuTexUnk006e6880(u32 *offset, i32 unused, i32 tex_id, i32 w, i32 h,
                     i32 mode) {
  u32 ret = 0;
  IDirect3DTexture9 *tex = NuTextureGetDimensions(tex_id)->d3dtex;
  D3DLOCKED_RECT lr;
  tex->LockRect(0, &lr, 0, 0x10);
  switch (mode) {
  case 0: {
    ret = *offset + 0x7f;
    u32 size = w * h * 4;
    *offset = (ret & 0xffffff80) + size;
    memcpy((void *)(ret & 0xffffff80), lr.pBits, size);
    break;
  }
  case 1: {
    u32 size = w * h * 16;
    ret = *offset + 0x7f;
    *offset = size + (ret & 0xffffff80);
    memcpy((void *)(ret & 0xffffff80), lr.pBits, size);
    break;
  }
  }
  tex->UnlockRect(0);
  return ret;
}

// FUNCTION: LEGOBATMAN 0x006e6ba0
void NuTexUnk006e6ba0() {
  g_nutex_029dcbd4 = 1;
  g_nutex_029dcbdc = 0;
}

// FUNCTION: LEGOBATMAN 0x006e6d80
void NuTexUnk006e6d80() {
  if (g_nutex_029dcbe8) {
    g_nutex_029dcbe8->Release();
    g_nutex_029dcbe8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006e6fa0
void NuTexUnk006e6fa0(float f) { NuUnk0069ca10(f); }

// STUB: LEGOBATMAN 0x006e7020
static void FUN_006e7020(void **pair) {
  if (pair) {
    if (g_nutex_029dcbec != pair[0]) {
      D3DUnk00531060(pair[0]);
      g_nutex_029dcbec = pair[0];
    }
    if (g_nutex_029dcbf0 != pair[1]) {
      D3DUnk00530bf0(pair[1]);
      g_nutex_029dcbf0 = pair[1];
    }
  } else {
    D3DUnk00531060(0);
    D3DUnk00530bf0(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

struct NuTexMat16 {
  u32 d[16];
};
extern NuTexMat16 g_unk00b109d0;
extern NuTexMat16 g_unk029965b0;
extern NuTexMat16 g_unk00b08080;
extern NuTexMat16 g_unk029965f8;
extern NuTexMat16 g_unk02996118;
extern u32 g_unk00ad3b80;
extern u32 g_unk00ad3b84;
extern u32 g_unk00ad3b88;
extern u32 g_unk00ad3b8c;
extern u32 g_unk0299659c;
extern u32 g_unk029965a0;
extern u32 g_unk029965a4;
extern u32 g_unk029965a8;
extern struct {
  void *p;
  i32 v;
} g_unk00b09808[16];
extern char g_unk00b10a18[];
extern u8 g_unk02993f74;
extern char g_unk012449d0[];

// FUNCTION: LEGOBATMAN 0x006e7120
void NuTexResetState(void) {
  u32 a = g_unk00ad3b80;
  u32 c = g_unk00ad3b88;
  g_unk00b109d0 = *(NuTexMat16 *)&numtx_identity;
  g_unk029965b0 = *(NuTexMat16 *)&numtx_identity;
  g_unk00b08080 = *(NuTexMat16 *)&numtx_identity;
  g_unk029965f8 = *(NuTexMat16 *)&numtx_identity;
  g_unk02996118 = *(NuTexMat16 *)&numtx_identity;
  u32 b = g_unk00ad3b84;
  g_unk0299659c = a;
  g_unk029965a8 = g_unk00ad3b8c;
  g_unk029965a0 = b;
  g_unk029965a4 = c;
  for (i32 i = 0; i != 16; i++) {
    g_unk00b09808[i].v = 0;
    g_unk00b09808[i].p = g_unk012449d0;
  }
  memset(g_unk00b09808, 0xff, 0x80);
  memset(g_unk00b10a18, 0, 0xc0);
  g_unk02993f74 = 0;
}

// The six dwords at 0x00b0ba90 are a D3DVIEWPORT9 (MinZ 0, MaxZ 1).
// FUNCTION: LEGOBATMAN 0x006e7200
void NuTexSetViewport(int x, int y, int w, int h) {
  g_nutex_viewport.X = x;
  g_nutex_viewport.Y = y;
  g_nutex_viewport.Width = w;
  g_nutex_viewport.Height = h;
  g_nutex_viewport.MinZ = 0.0f;
  g_nutex_viewport.MaxZ = 1.0f;
  D3DUnk00531110(&g_nutex_viewport);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nutex_pc(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_nutex_pc(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_006e41f0(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_006e4280(f32 *v) { v[13] = NuVecMagSqrInline(v); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_006e4250(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

extern i32 PCDeviceSamplerInvalidation[16][2];

void PCDeviceSetSamplerState(u32, i32, u32);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7490
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple) {
  union {
    f32 value;
    u32 bits;
  } bias;

  PCDeviceSetSamplerState(stage, D3DSAMP_MAXMIPLEVEL, tuple[0] & 15);
  if ((((tuple[0] >> 4) ^ tuple[0]) & 15) == 0) {
    bias.value = -10.0f;
    PCDeviceSetSamplerState(stage, D3DSAMP_MIPMAPLODBIAS, bias.bits);
  } else {
    bias.value = 0.0f;
    PCDeviceSetSamplerState(stage, D3DSAMP_MIPMAPLODBIAS, bias.bits);
  }
  PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSU, (tuple[0] >> 8) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSV, (tuple[0] >> 11) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSW, (tuple[0] >> 14) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_MAGFILTER, (tuple[0] >> 17) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_MINFILTER, (tuple[0] >> 20) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_MIPFILTER, (tuple[0] >> 23) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_BORDERCOLOR, tuple[1]);
  PCDeviceSamplerInvalidation[stage][0] = tuple[0];
  PCDeviceSamplerInvalidation[stage][1] = tuple[1];
}

#define NUMTL_ZMODE_OFF 3 /* no z buffer */

#define NUMTL_ZMODE_ALWAYS 2 /* z write without a z test */

#define NUMTL_ZMODE_READ_ONLY 1 /* z test, no z write */

#define NUMTL_ZMODE_NORMAL 0 /* z test (less or equal) and z write */

void PCDeviceSetRenderState(i32, u32);

extern i32 NuDisplayHandlerZMode;

static void PCDisplayHandlerSetZMode(i32 mode) {
  NuDisplayHandlerZMode = mode;
  switch (mode) {
  case NUMTL_ZMODE_NORMAL:
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
    break;
  case NUMTL_ZMODE_READ_ONLY:
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
    break;
  case NUMTL_ZMODE_ALWAYS:
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 8);
    break;
  case NUMTL_ZMODE_OFF:
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    break;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7570
extern "C" void PCDisplayHandlerSetZModeHook(i32 mode) {
  PCDisplayHandlerSetZMode(mode);
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct nutexbmp_s { // size 0x24
  i32 type;                 // 0x00
  i32 width;                // 0x04
  i32 height;               // 0x08
  i32 mips;                 // 0x0c
  u8 *data;                 // 0x10
  u8 *palette;              // 0x14
  u32 unknown_18[3];        // 0x18
} NUTEXBMP;

static i32 NuQFntColumnDiffers8(NUTEXBMP *bitmap, i32 x, i32 y, i32 count,
                                i32 value) {
  i32 width = bitmap->width;
  u8 *texel = bitmap->data + width * y + x;
  i32 i;

  for (i = 0; i < count; i++) {
    if (*texel != value) {
      return 1;
    }
    texel += width;
  }
  return 0;
}

static i32 NuQFntFindGlyphEnd8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y,
                               i32 value) {
  while (1) {
    if (!NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

static i32 NuQFntFindGlyphStart8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y,
                                 i32 value) {
  while (1) {
    if (NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

extern i32 NuQFntScanY;

extern i32 NuQFntScanX;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
struct vufnt_s {                              // size 0x4c
  u8 unknown_0000[6];                         // 0x00
  u16 flags;                                  // 0x06
  i32 size;                                   // 0x08
  i32 glyph_count;                            // 0x0c
  i32 unicode_count;                          // 0x10
  f32 height;                                 // 0x14
  f32 baseline;                               // 0x18
  f32 space_width;                            // 0x1c
  i32 mode;                                   // 0x20
  f32 ic_gap;                                 // 0x24
  void *legacy_font;                          // 0x28
  f32 *x_scale;                               // 0x2c
  f32 *y_scale;                               // 0x30
  VUFNTCHAR *glyphs;                          // 0x34
  VUCHARIDX *unicode_map;                     // 0x38
  void *hdr;                                  // 0x3c
  struct numtl_s *material;                   // 0x40
  u32 *color_abgr;                            // 0x44
  struct nuqfnt_render_data_s *platform_data; // 0x48
};

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e75b0
void NuQFntAsciiToQCode(VUFNT *font, u16 *encoded, const char *text) {
  while (*text != '\0') {
    *encoded = UnicodeToIndexFast(font->unicode_map, font->unicode_count,
                                  (u16)(i16)*text);
    text++;
    encoded++;
  }
  *encoded = 0;
}

// FUNCTION: LEGOBATMAN 0x006e7690
// does not compile yet: C2084: function 'i32 NuQFntFindGlyphStart8(NUTEXBMP
// *,i32,i32 *,i32 *,i32)' already has a body
#if 0
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntFindGlyphStart8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y, i32 value) {
        while (1) {
            if (NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
                return 1;
            }
            (*x)++;
            if (*x >= bitmap->width) {
                *x = 0;
                *y += count;
                if (*y + count >= bitmap->height) {
                    return 0;
                }
            }
        }
    }
#endif

// FUNCTION: LEGOBATMAN 0x006e7700
// does not compile yet: C2084: function 'i32 NuQFntFindGlyphEnd8(NUTEXBMP
// *,i32,i32 *,i32 *,i32)' already has a body
#if 0
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntFindGlyphEnd8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y, i32 value) {
        while (1) {
            if (!NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
                return 1;
            }
            (*x)++;
            if (*x >= bitmap->width) {
                *x = 0;
                *y += count;
                if (*y + count >= bitmap->height) {
                    return 0;
                }
            }
        }
    }
#endif

// FUNCTION: LEGOBATMAN 0x006e7770
// does not compile yet: C3861: 'NuQFntColumnOpaque32': identifier not found
#if 0
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntFindGlyphStart32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
        while (1) {
            if (NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
                return 1;
            }
            (*x)++;
            if (*x >= bitmap->width) {
                *x = 0;
                *y += count;
                if (*y + count >= bitmap->height) {
                    return 0;
                }
            }
        }
    }
#endif

// FUNCTION: LEGOBATMAN 0x006e77f0
// does not compile yet: C3861: 'NuQFntColumnOpaque32': identifier not found
#if 0
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntFindGlyphEnd32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
        while (1) {
            if (!NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
                return 1;
            }
            (*x)++;
            if (*x >= bitmap->width) {
                *x = 0;
                *y += count;
                if (*y + count >= bitmap->height) {
                    return 0;
                }
            }
        }
    }
#endif

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7890
i32 NuQFntNextGlyph8(NUTEXBMP *bitmap, i32 count, i32 value, f32 *x, f32 *y,
                     f32 *width) {
  i32 exhausted = 0;
  i32 start;

  if (!NuQFntFindGlyphStart8(bitmap, count, &NuQFntScanX, &NuQFntScanY,
                             value)) {
    exhausted = 1;
    NuQFntScanX = 0;
    NuQFntScanY = 0;
  }
  *x = (f32)NuQFntScanX;
  *y = (f32)NuQFntScanY;
  start = NuQFntScanX;
  if (!NuQFntFindGlyphEnd8(bitmap, count, &NuQFntScanX, &NuQFntScanY, value)) {
    exhausted = 1;
    NuQFntScanX = bitmap->width;
    NuQFntScanY = bitmap->height;
  }
  *width = (f32)(NuQFntScanX - start);
  return exhausted;
}

static i32 NuQFntColumnOpaque32(NUTEXBMP *bitmap, i32 x, i32 y, i32 count) {
  i32 width = bitmap->width;
  u8 *alpha = bitmap->data + (width * y + x) * 4 + 3;
  i32 i;

  for (i = 0; i < count && y + i < bitmap->height; i++) {
    if (*alpha != 0) {
      return 1;
    }
    alpha += width * 4;
  }
  return 0;
}

static i32 NuQFntFindGlyphEnd32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
  while (1) {
    if (!NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

static i32 NuQFntFindGlyphStart32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
  while (1) {
    if (NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7950
i32 NuQFntNextGlyph32(NUTEXBMP *bitmap, i32 count, f32 *x, f32 *y, f32 *width) {
  i32 exhausted = 0;
  i32 start;

  if (!NuQFntFindGlyphStart32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
    exhausted = 1;
    NuQFntScanY = 0;
    NuQFntScanX = 0;
  }
  *x = (f32)NuQFntScanX;
  *y = (f32)NuQFntScanY;
  start = NuQFntScanX;
  if (!NuQFntFindGlyphEnd32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
    exhausted = 1;
    NuQFntScanX = bitmap->width;
    NuQFntScanY = bitmap->height;
  }
  *width = (f32)(NuQFntScanX - start);
  return exhausted;
}

// saga-pc nu3d_pc_includes.cpp: the print is compiled out; the store through
// a pointer to its own local emits nothing but keeps the call, and lets the
// compiler see the callee clobbers no registers.
static void PCGraphicsError(...) {
  i32 length;
  i32 *out = &length;
  *out = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7a30
static i32 NuQFntMapAdd(VUCHARIDX *map, i32 slot, u16 unicode, u16 index) {
  if (slot > 808 || slot < 0) {
    PCGraphicsError();
  }
  map[slot].unicode = unicode;
  map[slot].index = index;
  return slot + 1;
}

// Keeps NuQFntMapAdd alive (emitted out-of-line) until 0x6e7bf0 is matched.
i32 Unk_InlineUser_006e7a30(VUCHARIDX *map, i32 slot, u16 c, u16 g) {
  slot = NuQFntMapAdd(map, slot, c, g);
  return NuQFntMapAdd(map, slot, g, c);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7bc0
int NuQFntMapCompare(const void *a, const void *b) {
  u16 left = ((const VUCHARIDX *)a)->unicode;
  u16 right = ((const VUCHARIDX *)b)->unicode;

  if (left < right) {
    return -1;
  }
  return left != right;
}

struct PcEffectTextureInfo {
  u8 pad00[4];
  u16 width;  // 0x4
  u16 height; // 0x6
};

// FUNCTION: LEGOBATMAN 0x006e4920
extern "C" void PCGraphicsEffectTextureDimensions(PcEffectTextureInfo *info,
                                                  u16 shift, i32 *width,
                                                  i32 *height) {
  *width = (info->width >> shift) & ~1;
  *height = (info->height >> shift) & ~1;
}
