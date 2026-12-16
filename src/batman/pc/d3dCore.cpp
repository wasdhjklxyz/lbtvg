// batman/pc/d3dCore.cpp (leaked __FILE__ anchor 0x0052bbf0). CNuConsole
// lives in another TU: PreInitialize does not know ExitNow never returns.

#include "../../nu2api/nucore/common.h"
#include <math.h>
#include <stddef.h>
#include <windows.h>

#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include <d3d9.h>

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
extern void *g_unk009d58fc;
extern int g_unk009d5900;
struct CD3DCoreGrabView {
  int Unk0052bbf0(int width, int height, void **bitmap);
};
extern CD3DCoreGrabView g_d3dCoreGrab;

// FUNCTION: LEGOBATMAN 0x00529d40
void FUN_00529d40(int width, int height) {
  if (g_unk009d58fc != 0) {
    NuMemFreeFn(g_unk009d58fc, ".\\d3dApiCalls.cpp", 0x339);
  }
  g_unk009d58fc = 0;
  g_unk009d5900 = 0;
  g_unk009d5900 = g_d3dCoreGrab.Unk0052bbf0(width, height, &g_unk009d58fc);
}

// FUNCTION: LEGOBATMAN 0x00529dd0
void Unk_00529dd0(void) {}

// FUNCTION: LEGOBATMAN 0x00529de0
void Unk_00529de0(void) {}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00529f00
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00529f60
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00529df0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00529e90
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00529ea0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00529ec0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00529ee0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

class CNuConsole {
public:
  void ExitNow(char *fmt, ...);
};

class CD3DCore {
public:
  i32 FindNearestMode(unsigned int width, unsigned int height,
                      unsigned int depth) const;
  void SetNextDisplayMode(unsigned int width, unsigned int height,
                          unsigned int depth);
  i32 DetermineNominalAspectRatio(unsigned int width,
                                  unsigned int height) const;
  void PreInitialize();
  void FUN_0052c160();
  void FUN_0052ac00();
  void FUN_0052ada0();
  void FUN_0052af60();
  i32 FUN_0052afb0();
  void SetDepthSurfaceFrom(struct D3DSurfaceHolder *holder);
  i32 FUN_0052b020();
  void FUN_0052b070(char flag);
  void FUN_0052b0e0(char flag);
  void FUN_0052b1c0();
  void FUN_0052b200();
  void DrawGrid();
  void FUN_0052b2f0(char flag);
  void FUN_0052b370(char flag);
  void FUN_0052b3f0(char flag);
  void FUN_0052bb00(char a, char b, i32 mode);
  void SetViewport(const D3DVIEWPORT9 *vp);
  i32 FUN_0052bac0();
  void FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter);
  void FUN_0052ab90();
  void FUN_0052a9a0();
  i32 FUN_0052bae0();
  void FUN_0052d040();
  void FUN_0052b7b0();
  void FUN_0052d130(struct RtView *rt, i32 index);
  void FUN_0052bb90(i32 index, IDirect3DSurface9 *surface);
  i32 FUN_0052be50();
  void FUN_0052ddc0(char skip);

  u8 pad0[4];
  IDirect3D9 *d3d;          // 0x004
  IDirect3DDevice9 *device; // 0x008
  u8 padc[0x10 - 0xc];
  u8 caps[0x130]; // 0x010, D3DCAPS9
  u8 pad140[0x178 - 0x140];
  D3DVIEWPORT9 viewport; // 0x178
  u8 pad190[0x1ac - 0x190];
  u8 identifier[0x450]; // 0x1ac, D3DADAPTER_IDENTIFIER9
  u8 pad5fc[0x608 - 0x5fc];
  D3DDISPLAYMODE desktop_mode; // 0x608
  i32 mode_count;              // 0x618
  u8 pad61c[4];
  i32 current_mode;    // 0x620
  i32 nominal_aspect;  // 0x624
  f32 aspect;          // 0x628
  i32 nominal_aspect2; // 0x62c
  f32 aspect2;         // 0x630
  u8 pad634[0x65c - 0x634];
  u8 flags65c; // 0x65c
  u8 pad65d[0x668 - 0x65d];
  i32 next_mode; // 0x668
  u8 pad66c[0x68c - 0x66c];
  void *position_uv_declaration; // 0x68c
  void *vb690;
  void *vb694;
  void *grid_vertex_buffer; // 0x698
  void *grid_index_buffer;  // 0x69c
  void *vb6a0;
  void *ib6a4;
  void *vb6a8;
  void *ib6ac;
  void *vb6b0;
  void *ib6b4;
  u8 pad6b8[0x6c4 - 0x6b8];
  u32 grid_vertex_count;   // 0x6c4
  u32 grid_triangle_count; // 0x6c8
  u32 f6cc;
  u32 f6d0;
  u32 f6d4;
  u32 f6d8;
  u32 f6dc;
  u32 f6e0;
  u8 pad6e4[0x6ec - 0x6e4];
  u32 f6ec;
  u8 pad6f0[4];
  u32 f6f4;
  u8 pad6f8[4];
  u32 f6fc;
  u8 pad700[4];
  u32 f704;
  u8 pad708[0x724 - 0x708];
  IDirect3DSurface9 *depth_surface_724; // 0x724
  u8 pad728[4];
  IDirect3DSurface9 *depth_surface_72c; // 0x72c
  u8 pad730[0x10];
  IDirect3DSurface9 *depth_surface_740; // 0x740
};

// GLOBAL: LEGOBATMAN 0x009d0380
extern CNuConsole g_nuConsole;

// TCS layout, from saga-pc nu2api/nuwin32/pcapi.h
typedef struct PC_WINDOW_OPTIONS { // size 0x460
  i32 context;                     // 0x000
  char file_name[1024];            // 0x004
  i32 device_width;                // 0x404
  i32 device_height;               // 0x408
  i32 client_width;                // 0x40c
  i32 client_height;               // 0x410
  i32 window_x;                    // 0x414
  i32 window_y;                    // 0x418
  i32 refresh_rate;                // 0x41c
  i32 multisample;                 // 0x420
  i32 aspect_mode;                 // 0x424
  i32 sfxvolume;                   // 0x428
  i32 musicvolume;                 // 0x42c
  i32 mastervolume;                // 0x430
  u8 musicenabled;                 // 0x434
  u8 unknown_435[3];               // 0x435
  i32 mousesensitivity;            // 0x438
  u8 inverty;                      // 0x43c
  u8 vibration;                    // 0x43d
  u8 unknown_43e[2];               // 0x43e
  i32 bloommethod;                 // 0x440
  i32 desiredbloommethod;          // 0x444
  u8 bloomenabled;                 // 0x448
  u8 unknown_449[3];               // 0x449
  i32 shadowmethod;                // 0x44c
  i32 desiredshadowmethod;         // 0x450
  u8 shadowsenabled;               // 0x454
  u8 speedblursupported;           // 0x455
  u8 speedblurenabled;             // 0x456
  u8 usehires;                     // 0x457
  u8 usehirespending;              // 0x458
  u8 option459;                    // 0x459
  u8 unknown_45a[2];               // 0x45a
  i32 forceshadermodel;            // 0x45c
#ifdef __cplusplus
  PC_WINDOW_OPTIONS();
  void SetWidth(i32 value);
  void SetHeight(i32 value);
  void SetDeviceWidth(i32 value);
  void SetDeviceHeight(i32 value);
  void SetRefresh(i32 value);
  void SetMultisample(i32 value);
  void SetSfxVolume(i32 value);
  void SetMusicVolume(i32 value);
  void SetMasterVolume(i32 value);

  i32 GetSfxVolume() { return sfxvolume; }

  i32 GetMusicVolume() { return musicvolume; }

  i32 GetMasterVolume() { return mastervolume; }

  i32 GetAspectMode() { return aspect_mode; }

  void SetMusicEnabled(u8 value);
  void SetBloomMethod(i32 value);
  void SetShadowMethod(i32 value);

  i32 GetShadowMethod() { return shadowmethod; }

  i32 GetForceShaderModel() { return forceshadermodel; }

  void SetSpeedBlurSupported(u8 value);
  void Save();
  void Defaults();
  void Validate();
  void InitializePath();
  void Load();
  void SetDesiredBloomMethod(i32 value);
  void SetDesiredShadowMethod(i32 value);
  void SetSpeedBlurEnabled(u8 value);
  void SetUseHires(u8 value);
  void SetOption459(u8 value);
  void SetWindowX(i32 value);
  void SetWindowY(i32 value);
  i32 GetDeviceWidth();
  i32 GetDeviceHeight();
  i32 GetRefresh();
  i32 GetMultisample();
  i32 GetBloomMethod();
  i32 GetDesiredBloomMethod();
  i32 GetDesiredShadowMethod();
  u8 GetSpeedBlurSupported();
  i32 GetClientWidth();
  i32 GetClientHeight();
  i32 GetWindowX();
  i32 GetWindowY();
  void SetMouseSensitivity(i32 value);
  void SetInvertY(u8 value);
  void SetVibration(u8 value);
  void SetForceShaderModel(i32 value);

  void SetAspectMode(i32);
  void SetShadowsEnabled(u8);
  void SetBloomEnabled(u8);
  void SetUseHiresPending(u8);
  u8 IsBloomEnabled();
  u8 AreShadowsEnabled();
  u8 IsSpeedBlurEnabled();
  u8 IsHiresEnabled();
  u8 IsHiresPending();
  u8 fun_00509080();
#endif
} PC_WINDOW_OPTIONS;

struct NUVEC4 {
  f32 x, y, z, w;
  void SetXYZW(f32 nx, f32 ny, f32 nz, f32 nw);
};

// FUNCTION: LEGOBATMAN 0x00529f70
void NUVEC4::SetXYZW(f32 nx, f32 ny, f32 nz, f32 nw) {
  x = nx;
  y = ny;
  z = nz;
  w = nw;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00529fd0
i32 PC_WINDOW_OPTIONS::GetClientWidth() { return client_width; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00529fe0
i32 PC_WINDOW_OPTIONS::GetClientHeight() { return client_height; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x0052a030
u8 PC_WINDOW_OPTIONS::IsSpeedBlurEnabled() { return speedblurenabled; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x0052a040
u8 PC_WINDOW_OPTIONS::fun_00509080() { return option459; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a130
void PC_WINDOW_OPTIONS::SetWidth(i32 value) { client_width = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a140
void PC_WINDOW_OPTIONS::SetHeight(i32 value) { client_height = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a150
void PC_WINDOW_OPTIONS::SetAspectMode(i32 value) { aspect_mode = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a170
void PC_WINDOW_OPTIONS::SetMusicVolume(i32 value) { musicvolume = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a190
void PC_WINDOW_OPTIONS::SetUseHiresPending(u8 value) {
  usehirespending = value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a1a0
void PC_WINDOW_OPTIONS::SetOption459(u8 value) { option459 = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a1b0
void PC_WINDOW_OPTIONS::SetForceShaderModel(i32 value) {
  forceshadermodel = value;
}

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h
struct PC_EFFECT_SURFACE {                 // size 0x1c
  struct GRAPHICS_RENDER_TEXTURE *texture; // 0x00
  u8 owns_texture; /* 0x05..0x07 alignment padding; no char arrays, so locals carry no /GS cookie */ // 0x04
  struct PC_TEXTURE_RESOURCE *surface;                   // 0x08
  u16 level;                                             // 0x0c
  u16 unknown_0e;                                        // 0x0e
  u32 face;                                              // 0x10
  u16 width;                                             // 0x14
  u16 height;                                            // 0x16
  i16 registry_index; /* 0x1a..0x1b alignment padding */ // 0x18
#ifdef __cplusplus
  PC_EFFECT_SURFACE();
  ~PC_EFFECT_SURFACE();
  void Reset();
  void Attach(struct GRAPHICS_RENDER_TEXTURE *, i32, bool);
  static void ReleaseResources();
  static void RestoreResources();
  struct GRAPHICS_RENDER_TEXTURE *GetTexture();
  u16 GetLevel();
  u32 GetFace();
  u16 GetWidth();
  u16 GetHeight();
  void CopyFrom(PC_EFFECT_SURFACE *source);
#endif
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x0052a300
u16 PC_EFFECT_SURFACE::GetWidth() { return width; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x0052a310
u16 PC_EFFECT_SURFACE::GetHeight() { return height; }

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the field the
// getter below reads is kept (full struct starts the CD3DCore globals).
typedef struct PC_DEVICE_BACKEND { // size 0x700
  u8 pad00[0x638];                 // 0x000
  i32 multisample_index;           // 0x638
  u8 multisample_enabled;          // 0x63c
  u8 pad3d[3];
  i32 multisample_quality[5]; // 0x640

  u32 GetMultisampleType();
  bool SupportsMultisample(i32 type);
} PC_DEVICE_BACKEND;

// GLOBAL: LEGOBATMAN 0x0094e040
extern u32 PCGraphicsMultisampleTypes[5];

typedef struct GRAPHICS_DISPLAY_MODE { // size 0x10
  u32 width;                           // 0x0
  u32 height;                          // 0x4
  u32 refresh_rate;                    // 0x8
  i32 format;                          // 0xc
} GRAPHICS_DISPLAY_MODE;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x0052a5b0
i32 PCGraphicsModeCompare(const void *left_ptr, const void *right_ptr) {
  const GRAPHICS_DISPLAY_MODE *left =
      static_cast<const GRAPHICS_DISPLAY_MODE *>(left_ptr);
  const GRAPHICS_DISPLAY_MODE *right =
      static_cast<const GRAPHICS_DISPLAY_MODE *>(right_ptr);
  if (left->width == 0 && left->height == 0 && left->refresh_rate == 0) {
    return 1;
  }
  if (right->width == 0 && right->height == 0 && right->refresh_rate == 0) {
    return -1;
  }
  if (left->width < right->width) {
    return -1;
  }
  if (left->width > right->width) {
    return 1;
  }
  if (left->height < right->height) {
    return -1;
  }
  if (left->height > right->height) {
    return 1;
  }
  if (left->refresh_rate < right->refresh_rate) {
    return -1;
  }
  return left->refresh_rate > right->refresh_rate;
}

// STUB: LEGOBATMAN 0x0052a610
i32 CD3DCore::FindNearestMode(unsigned int width, unsigned int height,
                              unsigned int depth) const {
  struct M {
    int w, h, d, r;
  };
  char *p = (char *)this;
  i32 bw = 10000;
  i32 bh = 10000;
  i32 bd = 10000;
  i32 best = 0;
  i32 count = *(i32 *)(p + 0x618);
  i32 i;
  M *m = 0;
  i = 0;
  if (count) {
    m = *(M **)(p + 0x61c);
  }
  for (; i < count; i++, m++) {
    int v = m->w;
    if (abs(v - (int)width) <= abs(bw - (int)width)) {
      best = i;
      bw = v;
    }
  }
  for (i = 0, m = *(M **)(p + 0x61c); i < count; i++, m++) {
    if (m->w == bw) {
      int v = m->h;
      if (abs(v - (int)height) <= abs(bh - (int)height)) {
        best = i;
        bh = v;
      }
    }
  }
  if (depth) {
    for (i = 0, m = *(M **)(p + 0x61c); i < count; i++, m++) {
      if (m->w == bw && m->h == bh) {
        int v = m->d;
        if (abs(v - (int)depth) <= abs(bd - (int)depth)) {
          best = i;
          bd = v;
        }
      }
    }
  }
  if (*(char *)(p + 0x664)) {
    M *e = *(M **)(p + 0x61c) + best;
    if (e->w != (int)width) {
      e->w = width;
    }
    e = *(M **)(p + 0x61c) + best;
    if (e->h != (int)height) {
      e->h = height;
    }
    return best;
  }
  return best;
}

// STUB: LEGOBATMAN 0x0052a9a0
void CD3DCore::FUN_0052a9a0() {
  char *p = (char *)this;
  i32 count = *(i32 *)(p + 0x618);
  i32 idx = *(i32 *)(p + 0x668);
  i32 i = 0;
  i32 best;
  i32 diff;
  if (count > 0) {
    char *modes = *(char **)(p + 0x61c);
    char *start = modes + idx * 16;
    i32 w = *(i32 *)start;
    do {
      char *cur = modes + idx * 16;
      if (*(i32 *)cur != w) {
        break;
      }
      if (*(i32 *)(cur + 4) != *(i32 *)(start + 4)) {
        break;
      }
      idx--;
      if (idx < 0) {
        idx = count - 1;
      }
      i++;
    } while (i < count);
  }
  best = idx;
  diff = 1000;
  if (idx >= 0) {
    char *modes = *(char **)(p + 0x61c);
    char *bestp = modes + idx * 16;
    i32 j = idx;
    do {
      char *cur = modes + j * 16;
      if (*(i32 *)cur != *(i32 *)(modes + idx * 16)) {
        break;
      }
      if (*(i32 *)(cur + 4) != *(i32 *)(modes + idx * 16 + 4)) {
        break;
      }
      if (*(i32 *)(cur + 8) == *(i32 *)(modes + *(i32 *)(p + 0x668) * 16 + 8)) {
        *(i32 *)(p + 0x668) = j;
        return;
      }
      {
        i32 d = *(i32 *)(cur + 8) - *(i32 *)(bestp + 8);
        if (d < 0) {
          d = -d;
        }
        if (d < diff) {
          diff = d;
          best = j;
          bestp = cur;
        }
      }
      j--;
    } while (j >= 0);
  }
  *(i32 *)(p + 0x668) = best;
}

// FUNCTION: LEGOBATMAN 0x0052ab90
void CD3DCore::FUN_0052ab90() {
  char *p = (char *)this;
  *(u8 *)(p + 0x664) = *(i32 *)(p + 0x160) == 1;
  *(i32 *)(p + 0x668) = *(i32 *)(p + 0x620);
  *(u8 *)(p + 0x66c) = *(u8 *)(p + 0x634);
  *(i32 *)(p + 0x670) = *(i32 *)(p + 0x638);
}

// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x0052abd0
u32 PC_DEVICE_BACKEND::GetMultisampleType() {
  return PCGraphicsMultisampleTypes[multisample_index];
}

// FUNCTION: LEGOBATMAN 0x0052a240
bool PC_DEVICE_BACKEND::SupportsMultisample(i32 type) {
  return multisample_enabled && multisample_quality[type] != -1;
}

extern i32 g_unk02996110;
extern i32 g_unk00b10a10;
extern i32 g_unk009a1960;
extern i32 g_unk0094c07c;
void FUN_006f6e20();

extern u8 g_unk0094c0ba;
extern u8 g_unk0094c0bb;

// FUNCTION: LEGOBATMAN 0x0052ac00
void CD3DCore::FUN_0052ac00() {
  struct V {
    u8 p0[4];
    IDirect3D9 *d3d;
    u8 p8[0x1a8 - 8];
    u32 adapter;
    u8 p1ac[0x5d4 - 0x1ac];
    u32 vendor;
    u8 p5d8[0x5f8 - 0x5d8];
    u32 devtype;
    u8 p5fc[0x638 - 0x5fc];
    i32 f638;
    u8 p63c[0x744 - 0x63c];
    u32 f744;
    u32 f748;
    u32 f74c;
    u8 f750;
    u8 f751;
  };
  V *v = (V *)this;
  v->f744 = 0;
  v->f748 = 0x15;
  v->f74c = 0x4b;
  v->f750 = 1;
  v->f751 = 0;
  if (v->f638 == 0 && g_unk0094c0ba && g_unk0094c0bb) {
    if (v->vendor == 0x10de) {
      u32 fmts[2] = {0x5a544e49, 0x5a574152};
      for (u32 i = 0; i < 2; i++) {
        if (v->d3d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)v->devtype,
                                      (D3DFORMAT)0x16, 2, (D3DRESOURCETYPE)3,
                                      (D3DFORMAT)fmts[i]) >= 0) {
          v->f744 = fmts[i];
          v->f74c = fmts[i];
          v->f750 = 0;
          v->f751 = (i == 0);
          break;
        }
      }
      if (v->f750 == 0) {
        if (v->d3d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)v->devtype,
                                      (D3DFORMAT)0x16, 1, (D3DRESOURCETYPE)3,
                                      (D3DFORMAT)0x4c4c554e) >= 0) {
          v->f748 = 0x4c4c554e;
          return;
        }
      } else {
        return;
      }
    } else if (v->vendor == 0x1002) {
      IDirect3D9 *d = v->d3d;
      u32 dt = v->devtype;
      v->f744 = 0;
      if (d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)dt, (D3DFORMAT)0x16, 2,
                               (D3DRESOURCETYPE)3, (D3DFORMAT)0x34324644) < 0) {
        return;
      }
      v->f74c = 0x34324644;
      v->f750 = 0;
    } else {
      return;
    }
    i32 ok = v->d3d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)v->devtype,
                                       (D3DFORMAT)0x16, 1, (D3DRESOURCETYPE)3,
                                       (D3DFORMAT)0x17) >= 0;
    v->f748 = ok ? 0x17 : 0x15;
  }
}

extern void FUN_006e47f0(void *p);

#define D3DC_REL(o)                                                            \
  if (*(IUnknown **)((char *)this + o) != 0) {                                 \
    (*(IUnknown **)((char *)this + o))->Release();                             \
    *(IUnknown **)((char *)this + o) = 0;                                      \
  }

// FUNCTION: LEGOBATMAN 0x0052ada0
void CD3DCore::FUN_0052ada0() {
  D3DC_REL(0x6e8);
  D3DC_REL(0x724);
  D3DC_REL(0x690);
  D3DC_REL(0x694);
  D3DC_REL(0x698);
  D3DC_REL(0x69c);
  D3DC_REL(0x6a0);
  D3DC_REL(0x6a4);
  D3DC_REL(0x6b0);
  D3DC_REL(0x6b4);
  D3DC_REL(0x6a8);
  D3DC_REL(0x6ac);
  D3DC_REL(0x6b8);
  for (int i = 0; i < 4; i++) {
    D3DC_REL(0x6fc + i * 4);
    FUN_006e47f0(*(void **)((char *)this + 0x6ec + i * 4));
    *(void **)((char *)this + 0x6ec + i * 4) = 0;
    *(int *)((char *)this + 0x730 + i * 4) = 0;
  }
  *(int *)((char *)this + 0x740) = -1;
  D3DC_REL(0x72c);
  FUN_006e47f0(*(void **)((char *)this + 0x728));
  *(void **)((char *)this + 0x728) = 0;
}

// FUNCTION: LEGOBATMAN 0x0052af60
void CD3DCore::FUN_0052af60() {
  g_unk02996110 = 0;
  g_unk00b10a10 = -1;
  g_unk009a1960 = -1;
  device->BeginScene();
  if (((D3DADAPTER_IDENTIFIER9 *)identifier)->VendorId == 0x10de &&
      g_unk0094c07c > 1) {
    FUN_006f6e20();
  }
}

// FUNCTION: LEGOBATMAN 0x0052afb0
i32 CD3DCore::FUN_0052afb0() { return device->EndScene(); }

extern "C" void PCDeviceSetVertexDeclaration(void *declaration);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
extern "C" void PCDeviceSetIndices(void *indices);
extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex,
                                             u32 minimum_vertex,
                                             u32 vertex_count, u32 start_index,
                                             u32 primitive_count);

struct D3DSurfaceHolder {
  u8 pad0[8];
  IDirect3DSurface9 *surface;
};

// FUNCTION: LEGOBATMAN 0x0052afc0
void CD3DCore::SetDepthSurfaceFrom(D3DSurfaceHolder *holder) {
  if (holder != 0 && holder->surface != 0) {
    if (depth_surface_740 != holder->surface) {
      device->SetDepthStencilSurface(holder->surface);
      depth_surface_740 = holder->surface;
    }
  } else if (depth_surface_740 != 0) {
    device->SetDepthStencilSurface(0);
    depth_surface_740 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0052b020
i32 CD3DCore::FUN_0052b020() {
  if (depth_surface_72c != 0) {
    return device->SetDepthStencilSurface(depth_surface_72c);
  }
  return device->SetDepthStencilSurface(depth_surface_724);
}

struct Unk6e5270View;
void SetUnk6e5270Value(Unk6e5270View *p);

// FUNCTION: LEGOBATMAN 0x0052b070
void CD3DCore::FUN_0052b070(char flag) {
  char *p = (char *)this;
  if (*(i32 *)(p + 0x6fc) != 0)
    SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6ec));
  if (flag == 0) {
    if (*(i32 *)(p + 0x700) != 0)
      SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f0));
    if (*(i32 *)(p + 0x704) != 0)
      SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f4));
    if (*(i32 *)(p + 0x708) != 0)
      SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f8));
  }
}

void SetUnk6e5290Value(Unk6e5270View *p);

// FUNCTION: LEGOBATMAN 0x0052b0e0
void CD3DCore::FUN_0052b0e0(char flag) {
  char *p = (char *)this;
  if (*(i32 *)(p + 0x6fc) != 0)
    SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6ec));
  if (flag == 0) {
    if (*(i32 *)(p + 0x700) != 0)
      SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f0));
    if (*(i32 *)(p + 0x704) != 0)
      SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f4));
    if (*(i32 *)(p + 0x708) != 0)
      SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f8));
  }
}

// FUNCTION: LEGOBATMAN 0x0052b150
void CD3DCore::FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter) {
  char *p = (char *)this;
  IDirect3DSurface9 *src = *(IDirect3DSurface9 **)(p + 0x6fc);
  if (*(i32 *)(p + 0x638) != 0 || src == 0)
    src = *(IDirect3DSurface9 **)(p + 0x6e8);
  device->StretchRect(src, 0, *(IDirect3DSurface9 **)(target + 8), 0, filter);
}

// FUNCTION: LEGOBATMAN 0x0052b1c0
void CD3DCore::FUN_0052b1c0() {
  u32 t = f6ec;
  f6ec = f6f4;
  f6f4 = t;
  t = f6fc;
  f6fc = f704;
  f704 = t;
}

extern "C" void PCDeviceDrawPrimitive(D3DPRIMITIVETYPE type, u32 start,
                                      u32 count);
void Unk_006ea580(i32 *width, i32 *height);

// FUNCTION: LEGOBATMAN 0x0052b200
void CD3DCore::FUN_0052b200() {
  i32 width;
  i32 height;
  PCDeviceSetVertexDeclaration(position_uv_declaration);
  Unk_006ea580(&width, &height);
  if (width == height) {
    u32 size = 0x800;
    i32 level = 0;
    do {
      if (size <= (u32)width)
        break;
      level++;
      size >>= 1;
    } while (level != 12);
    PCDeviceSetStreamSource(0, vb694, 0, 0x18);
    PCDeviceDrawPrimitive((D3DPRIMITIVETYPE)4, level * 3, 1);
  } else {
    PCDeviceSetStreamSource(0, vb690, 0, 0x18);
    PCDeviceDrawPrimitive((D3DPRIMITIVETYPE)4, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x0052b2a0
void CD3DCore::DrawGrid() {
  PCDeviceSetVertexDeclaration(position_uv_declaration);
  PCDeviceSetStreamSource(0, grid_vertex_buffer, 0, 0x18);
  PCDeviceSetIndices(grid_index_buffer);
  PCDeviceDrawIndexedPrimitive(4, 0, 0, grid_vertex_count, 0,
                               grid_triangle_count);
}

extern "C" void PCDeviceSetFVFPc(u32 fvf);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// FUNCTION: LEGOBATMAN 0x0052b2f0
void CD3DCore::FUN_0052b2f0(char flag) {
  PCDeviceSetFVFPc(2);
  if (flag) {
    PCDeviceSetRenderState(8, 2);
  }
  PCDeviceSetStreamSource(0, vb6a8, 0, 0xc);
  PCDeviceSetIndices(ib6ac);
  PCDeviceDrawIndexedPrimitive(4, 0, 0, f6d4, 0, f6d8);
  if (flag) {
    PCDeviceSetRenderState(8, 3);
  }
}

// FUNCTION: LEGOBATMAN 0x0052b370
void CD3DCore::FUN_0052b370(char flag) {
  PCDeviceSetFVFPc(2);
  if (flag) {
    PCDeviceSetRenderState(8, 2);
  }
  PCDeviceSetStreamSource(0, vb6b0, 0, 0xc);
  PCDeviceSetIndices(ib6b4);
  PCDeviceDrawIndexedPrimitive(4, 0, 0, f6dc, 0, f6e0);
  if (flag) {
    PCDeviceSetRenderState(8, 3);
  }
}

// FUNCTION: LEGOBATMAN 0x0052b3f0
void CD3DCore::FUN_0052b3f0(char flag) {
  PCDeviceSetFVFPc(2);
  if (flag) {
    PCDeviceSetRenderState(8, 2);
  }
  PCDeviceSetStreamSource(0, vb6a0, 0, 0xc);
  PCDeviceSetIndices(ib6a4);
  PCDeviceDrawIndexedPrimitive(4, 0, 0, f6cc, 0, f6d0);
  if (flag) {
    PCDeviceSetRenderState(8, 3);
  }
}

// FUNCTION: LEGOBATMAN 0x0052b750
void CD3DCore::SetViewport(const D3DVIEWPORT9 *vp) {
  device->SetViewport(vp);
  viewport = *vp;
}

extern i32 g_unk029f3f74, g_unk029f3f78;
void Unk_0071a200(f32 a, f32 b);
void NuVpSetPosition(f32 x, f32 y);
void NuVpSetSize2(f32 width, f32 height);
void FUN_006ed9a0(void);
extern "C" void NuVpSubmit(const void *viewport);

// FUNCTION: LEGOBATMAN 0x0052b7b0
void CD3DCore::FUN_0052b7b0() {
  viewport.X = 0;
  viewport.Y = 0;
  viewport.Width = g_unk029f3f74;
  viewport.Height = g_unk029f3f78;
  viewport.MinZ = 0.0f;
  viewport.MaxZ = 1.0f;
  Unk_0071a200(0.0f, 1.0f);
  f32 y = (f32)viewport.Y * 16.0;
  NuVpSetPosition((f32)viewport.X * 16.0, y);
  NuVpSetSize2(640.0f, 224.0f);
  FUN_006ed9a0();
  viewport.X = 0;
  viewport.Y = 0;
  viewport.Width = g_unk029f3f74;
  viewport.Height = g_unk029f3f78;
  viewport.MinZ = 0.0f;
  viewport.MaxZ = 1.0f;
  NuVpSubmit(&viewport);
}

// FUNCTION: LEGOBATMAN 0x0052bac0
i32 CD3DCore::FUN_0052bac0() {
  i32 r = 0;
  if (flags65c & 0x20)
    r = 0x10;
  return r;
}

// FUNCTION: LEGOBATMAN 0x0052bae0
i32 CD3DCore::FUN_0052bae0() {
  i32 r = 0;
  if (flags65c & 0x20)
    r = 1;
  return r;
}

extern i32 g_unk009d10c4;

// FUNCTION: LEGOBATMAN 0x0052bb00
void CD3DCore::FUN_0052bb00(char a, char b, i32 mode) {
  if (mode == 0 || *(u16 *)((u8 *)this + 0x71c) != 1) {
    u32 v = 0;
    if (a == 0) {
      v = 7;
    }
    if (b == 0) {
      v |= 8;
    }
    switch (mode) {
    case 0:
      PCDeviceSetRenderState(0xa8, v);
      break;
    case 1:
      PCDeviceSetRenderState(0xbe, v);
      break;
    case 3:
      PCDeviceSetRenderState(0xbf, v);
      break;
    case 4:
      PCDeviceSetRenderState(0xc0, v);
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0052bb90
void CD3DCore::FUN_0052bb90(i32 index, IDirect3DSurface9 *surface) {
  u16 count;
  if (*(i32 *)((u8 *)this + 0x638) == 0 && g_unk009d10c4 >= 2) {
    count = *(u16 *)((u8 *)this + 0x100);
  } else {
    count = 1;
  }
  if (index <= (i32)count - 1) {
    IDirect3DSurface9 **slots = (IDirect3DSurface9 **)((u8 *)this + 0x730);
    if (slots[index] != surface) {
      slots[index] = surface;
      device->SetRenderTarget(index, surface);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0052be50
i32 CD3DCore::FUN_0052be50() {
  u8 *p = (u8 *)this;
  if (p[0x664] == (*(i32 *)(p + 0x160) == 1) &&
      *(i32 *)(p + 0x668) == *(i32 *)(p + 0x620) && p[0x66c] == p[0x634] &&
      *(i32 *)(p + 0x670) == *(i32 *)(p + 0x638) &&
      *(u16 *)(p + 0x674) == *(u16 *)(p + 0x71c)) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0052c0a0
void CD3DCore::PreInitialize() {
  d3d = Direct3DCreate9(D3D_SDK_VERSION);
  if (d3d == NULL)
    g_nuConsole.ExitNow("Failed to initialize DirectX");
  d3d->GetDeviceCaps(0, D3DDEVTYPE_HAL, (D3DCAPS9 *)caps);
  d3d->GetAdapterIdentifier(0, 0, (D3DADAPTER_IDENTIFIER9 *)identifier);
  d3d->GetAdapterDisplayMode(0, &desktop_mode);
  u32 width = desktop_mode.Width;
  u32 height = desktop_mode.Height;
  nominal_aspect = DetermineNominalAspectRatio(width, height);
  f32 ratio = (f32)width / (f32)height;
  nominal_aspect2 = nominal_aspect;
  aspect = ratio;
  aspect2 = ratio;
}

extern void FUN_005328b6();
extern "C" void FUN_0073d2ca(void *p);

// FUNCTION: LEGOBATMAN 0x0052c160
void CD3DCore::FUN_0052c160() {
  char *p = (char *)this;
  if (*(i32 *)(p + 0x5d4) == 0x10de)
    FUN_005328b6();
  if (*(void **)(p + 0x61c) != 0) {
    FUN_0073d2ca(*(void **)(p + 0x61c));
    *(void **)(p + 0x61c) = 0;
  }
  FUN_0052ada0();
  if (*(IUnknown **)(p + 0x68c) != 0) {
    (*(IUnknown **)(p + 0x68c))->Release();
    *(IUnknown **)(p + 0x68c) = 0;
  }
  if (*(IUnknown **)(p + 0x6e4) != 0) {
    (*(IUnknown **)(p + 0x6e4))->Release();
    *(IUnknown **)(p + 0x6e4) = 0;
  }
  if (*(IUnknown **)(p + 8) != 0) {
    (*(IUnknown **)(p + 8))->Release();
    *(IUnknown **)(p + 8) = 0;
  }
  if (*(IUnknown **)(p + 4) != 0) {
    (*(IUnknown **)(p + 4))->Release();
    *(IUnknown **)(p + 4) = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0052c1f0
void CD3DCore::SetNextDisplayMode(unsigned int width, unsigned int height,
                                  unsigned int depth) {
  i32 mode = FindNearestMode(width, height, depth);
  if (mode >= mode_count)
    mode = current_mode;
  next_mode = mode;
}

// 0: 4:3, 1: 16:9, 2: 16:10, whichever the desktop is closest to.
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x0052a7a0
i32 CD3DCore::DetermineNominalAspectRatio(unsigned int width,
                                          unsigned int height) const {
  i32 result = 0;
  f32 ratio = (f32)width / (f32)height;
  f32 best = 1000.0f;
  f32 diff;
  diff = ratio - 1.3333334f;
  diff = (f32)fabs((f64)diff);
  if (diff < best) {
    best = diff;
    result = 0;
  }
  diff = ratio - 1.7777778f;
  diff = (f32)fabs((f64)diff);
  if (diff < best) {
    best = diff;
    result = 1;
  }
  diff = ratio - 1.6f;
  diff = (f32)fabs((f64)diff);
  if (diff < best) {
    best = diff;
    result = 2;
  }
  return result;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_d3dCore(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_d3dCore(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00529f60(f32 *v) {
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

struct PCSettingsView3 {
  void SetV(i32 v);
  void FUN_00524330();
};
extern PCSettingsView3 g_PCSettings;
extern i32 g_unk0094c070;
extern i32 g_unkadf658;

struct CD3DCoreRes {
  char pad0[0x618];
  i32 f618;
  char pad1[4];
  i32 f620;
  char pad2[0x62c - 0x624];
  i32 f62c;
  char pad3[0x664 - 0x630];
  u8 f664;
  char pad4[3];
  i32 f668;
  u8 f66c;
  char pad5[3];
  i32 f670;
  u16 f674;
  u8 f676;
  char pad6;
  i32 f678;
  u8 f67c;
  char pad7[3];
  i32 f680;
  u16 f684;
  char pad8[2];
  i32 f688;
  void BuildDeviceFromResolution(int, int);
  void FUN_0052e230();
};

struct CD3DCoreStretch2 {
  char pad0[8];
  IDirect3DDevice9 *dev;
  char pad1[0x638 - 0xc];
  i32 f638;
  char pad2[0x6e8 - 0x63c];
  IDirect3DSurface9 *src;
  char pad3[0x6fc - 0x6ec];
  IDirect3DSurface9 *src2;
  void FUN_0052d240(struct GRAPHICS_RENDER_TEXTURE *texture);
};
i32 PCGraphicsEffectTextureWidth(struct GRAPHICS_RENDER_TEXTURE *texture);
i32 PCGraphicsEffectTextureHeight(struct GRAPHICS_RENDER_TEXTURE *texture);
extern i32 g_unk029f3f74, g_unk029f3f78;
extern i32 g_unk0968f60, g_unk0968f64;

// FUNCTION: LEGOBATMAN 0x0052d040
void CD3DCore::FUN_0052d040() {
  u8 *p = (u8 *)this;
  FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6e8));
  *(IDirect3DSurface9 **)(p + 0x720) = *(IDirect3DSurface9 **)(p + 0x6e8);
  for (i32 i = 1; i != 4; i++) {
    u16 count;
    if (*(i32 *)(p + 0x638) == 0 && g_unk009d10c4 >= 2) {
      count = *(u16 *)(p + 0x100);
    } else {
      count = 1;
    }
    IDirect3DSurface9 **slot = (IDirect3DSurface9 **)(p + 0x730) + i;
    if (i <= (i32)count - 1 && *slot) {
      *slot = 0;
      device->SetRenderTarget(i, 0);
    }
  }
  if (depth_surface_72c && *(i32 *)(p + 0x638) == 0) {
    device->SetDepthStencilSurface(depth_surface_72c);
  } else {
    device->SetDepthStencilSurface(depth_surface_724);
  }
  i32 w = *(i32 *)(p + 0x140);
  g_unk029f3f74 = w;
  i32 h = *(i32 *)(p + 0x144);
  g_unk0968f60 = w / 2;
  g_unk029f3f78 = h;
  g_unk0968f64 = h / 2;
  FUN_0052b7b0();
}

struct RtView {
  Unk6e5270View *p0;
  u8 pad4[4];
  IDirect3DSurface9 *surface;
  u8 padc[8];
  u16 w;
  u16 h;
};

// STUB: LEGOBATMAN 0x0052d130
void CD3DCore::FUN_0052d130(RtView *rt, i32 index) {
  i32 w;
  i32 h;
  char *p = (char *)this;
  IDirect3DSurface9 *s;
  if (rt && rt->surface) {
    if (rt->p0) {
      SetUnk6e5270Value(rt->p0);
    }
    FUN_0052bb90(index, rt->surface);
    if (index == 0) {
      PCDeviceSetRenderState(0xa8, 0xf);
      w = rt->w;
      g_unk029f3f74 = w;
      h = rt->h;
    tail:
      g_unk0968f60 = w / 2;
      g_unk029f3f78 = h;
      g_unk0968f64 = h / 2;
      FUN_0052b7b0();
    }
    return;
  }
  if (index != 0) {
    FUN_0052bb90(index, 0);
    return;
  }
  if (*(i32 *)(p + 0x638) != 0) {
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6e8));
    PCDeviceSetRenderState(0xa8, 0);
    s = *(IDirect3DSurface9 **)(p + 0x6e8);
  } else {
    SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6ec));
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6fc));
    PCDeviceSetRenderState(0xa8, 0);
    s = *(IDirect3DSurface9 **)(p + 0x6fc);
  }
  *(IDirect3DSurface9 **)(p + 0x720) = s;
  w = *(i32 *)(p + 0x140);
  g_unk029f3f74 = w;
  h = *(i32 *)(p + 0x144);
  goto tail;
}

// FUNCTION: LEGOBATMAN 0x0052d240
void CD3DCoreStretch2::FUN_0052d240(struct GRAPHICS_RENDER_TEXTURE *texture) {
  PC_EFFECT_SURFACE surf;
  surf.Attach(texture, 0, 0);
  bool diff;
  if (PCGraphicsEffectTextureWidth(texture) == g_unk029f3f74 &&
      PCGraphicsEffectTextureHeight(texture) == g_unk029f3f78) {
    diff = false;
  } else {
    diff = true;
  }
  IDirect3DSurface9 *s = src2;
  if (f638 != 0 || s == 0) {
    s = src;
  }
  dev->StretchRect(s, NULL, (IDirect3DSurface9 *)surf.surface, NULL,
                   (D3DTEXTUREFILTERTYPE)((diff != 0) + 1));
}

extern u8 g_unk0094c0c8;
extern i32 g_unk0094c0cc;
extern HWND g_hwnd_0ad31c4;
extern i32(__stdcall *g_unk02a17b80)(HWND, i32, i32, i32);
void FUN_00533400();
extern "C" i32 PCDeviceTestCooperativeLevel();
struct CD3DCorePresent {
  i32 f0;
  char pad4[4];
  IDirect3DDevice9 *dev;
  char pad1[0x604 - 0xc];
  i32 f604;
  char pad2[0x730 - 0x608];
  i32 f730, f734, f738, f73c, f740;
  void BuildDeviceFromResolution(int);
  void FUN_0052e170(const RECT *a, const RECT *b, HWND c, const RGNDATA *d);
};

extern i32 g_shadowMethod;
extern i32 g_unk0094c0a8;
extern u8 g_unk0094c099, g_unk0094c09a;

// FUNCTION: LEGOBATMAN 0x0052ddc0
void CD3DCore::FUN_0052ddc0(char skip) {
  char *p = (char *)this;
  if (*(i32 *)(p + 0x638) != 0) {
    FUN_0052d040();
    return;
  }
  bool shadow = g_shadowMethod == 2 || g_unk0094c0a8 == 2;
  if (*(i32 *)(p + 0x6fc) != 0) {
    SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6ec));
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6fc));
    *(i32 *)(p + 0x720) = *(i32 *)(p + 0x6fc);
  } else {
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6e8));
    *(i32 *)(p + 0x720) = *(i32 *)(p + 0x6e8);
  }
  if (shadow && skip == 0) {
    SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f0));
    FUN_0052bb90(1, *(IDirect3DSurface9 **)(p + 0x700));
  } else {
    FUN_0052bb90(1, 0);
  }
  if (shadow && skip == 0) {
    SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f4));
    FUN_0052bb90(2, *(IDirect3DSurface9 **)(p + 0x704));
  } else {
    FUN_0052bb90(2, 0);
  }
  if (shadow || (g_unk0094c09a != 0 && g_unk0094c099 != 0)) {
    if (skip == 0) {
      SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f8));
      FUN_0052bb90(3, *(IDirect3DSurface9 **)(p + 0x708));
    } else {
      FUN_0052bb90(3, 0);
    }
  } else {
    FUN_0052bb90(3, 0);
  }
  if (*(IDirect3DSurface9 **)(p + 0x72c) != 0) {
    device->SetDepthStencilSurface(*(IDirect3DSurface9 **)(p + 0x72c));
  } else {
    device->SetDepthStencilSurface(*(IDirect3DSurface9 **)(p + 0x724));
  }
  i32 w = *(i32 *)(p + 0x140);
  g_unk029f3f74 = w;
  i32 h = *(i32 *)(p + 0x144);
  g_unk0968f60 = w / 2;
  g_unk029f3f78 = h;
  g_unk0968f64 = h / 2;
  FUN_0052b7b0();
}

// STUB: LEGOBATMAN 0x0052e170
void CD3DCorePresent::FUN_0052e170(const RECT *a, const RECT *b, HWND c,
                                   const RGNDATA *d) {
  if (g_unk0094c0c8 != 0 && g_unk0094c0cc != 0) {
    FUN_00533400();
  }
  i32 hr = dev->Present(a, b, c, d);
  f604 = hr;
  if (hr < 0) {
    if (hr == (i32)0x88760868) {
      if (PCDeviceTestCooperativeLevel() == (i32)0x88760869) {
        BuildDeviceFromResolution(1);
      }
    } else {
      i32 r = ((i32 (*)())Unk_00529dd0)();
      if (r != (i32)0x88760827) {
        g_unk02a17b80(g_hwnd_0ad31c4, 0x10, 0, 0);
      } else {
        g_unk02a17b80(g_hwnd_0ad31c4, 0x10, 0, 0);
      }
    }
  }
  f730 = -1;
  f734 = -1;
  f738 = -1;
  f73c = -1;
  f740 = -1;
  f0++;
}

// STUB: LEGOBATMAN 0x0052e230
void CD3DCoreRes::FUN_0052e230() {
  f664 = f676;
  if (f678 < f618) {
    f668 = f678;
  } else {
    f668 = f620;
  }
  f66c = f67c;
  f670 = f680;
  f674 = f684;
  g_PCSettings.SetV(f688);
  g_PCSettings.FUN_00524330();
  i32 v = g_unk0094c070;
  if (v == 3) {
    v = f62c;
  }
  g_unkadf658 = v;
  BuildDeviceFromResolution(v, 1);
}

i32 PCGraphicsEffectTextureWidth(struct GRAPHICS_RENDER_TEXTURE *texture);
i32 PCGraphicsEffectTextureHeight(struct GRAPHICS_RENDER_TEXTURE *texture);
extern i32 g_unk029f3f74, g_unk029f3f78;

struct CD3DCoreStretch {
  char pad0[8];
  IDirect3DDevice9 *dev;
  char pad1[0x6e8 - 0xc];
  IDirect3DSurface9 *src;
  void FUN_0052d320(struct GRAPHICS_RENDER_TEXTURE *texture);
};

// FUNCTION: LEGOBATMAN 0x0052d320
void CD3DCoreStretch::FUN_0052d320(struct GRAPHICS_RENDER_TEXTURE *texture) {
  PC_EFFECT_SURFACE surf;
  surf.Attach(texture, 0, 0);
  bool diff;
  if (PCGraphicsEffectTextureWidth(texture) == g_unk029f3f74 &&
      PCGraphicsEffectTextureHeight(texture) == g_unk029f3f78) {
    diff = false;
  } else {
    diff = true;
  }
  dev->StretchRect(src, NULL, (IDirect3DSurface9 *)surf.surface, NULL,
                   (D3DTEXTUREFILTERTYPE)((diff != 0) + 1));
}

// FUNCTION: LEGOBATMAN 0x0052e500
void Unk_0052e500(void) {}
