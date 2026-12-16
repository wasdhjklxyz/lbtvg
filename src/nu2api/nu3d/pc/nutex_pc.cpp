// nu2api/nu3d/pc/nutex_pc.cpp: certain range 0x006e6060..0x006e7bf0.

#include "../../numath/nuinline_unk.h"
#include "../../numath/numtx_inline_unk.h"
#include "../../numath/nutrig_unk.h"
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

// FUNCTION: LEGOBATMAN 0x006e5160
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture) {
  return &texture->flags;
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
void NuTexUnk006e7020(void **pair) {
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
typedef struct vucharidx_s { // size 0x4
  u16 unicode;               // 0x0
  u16 index;                 // 0x2
} VUCHARIDX;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufntchar_s { // size 0xc
  f32 x;                     // 0x0
  f32 y;                     // 0x4
  f32 width;                 // 0x8
} VUFNTCHAR;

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
