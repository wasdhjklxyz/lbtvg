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

  u8 pad0[4];
  IDirect3D9 *d3d; // 0x004
  u8 pad8[0x10 - 8];
  u8 caps[0x130]; // 0x010, D3DCAPS9
  u8 pad140[0x1ac - 0x140];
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
  u8 pad634[0x668 - 0x634];
  i32 next_mode; // 0x668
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

// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x0052abd0
u32 PC_DEVICE_BACKEND::GetMultisampleType() {
  return PCGraphicsMultisampleTypes[multisample_index];
}

// FUNCTION: LEGOBATMAN 0x0052a240
bool PC_DEVICE_BACKEND::SupportsMultisample(i32 type) {
  return multisample_enabled && multisample_quality[type] != -1;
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
