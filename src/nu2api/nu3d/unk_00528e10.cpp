// nu2api/nu3d/unk_00528e10.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api_types.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00528e10
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00528e10(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stdarg.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintV(VUFNT *font, const char *format, char *arguments);

void NuQFntSetColour(VUFNT *font, u32 colour);

void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);

f32 NuQFntGetHeightScale(void);

f32 NuQFntGetLengthScale(void);

f32 NuQFntPrintLenV(VUFNT *font, const char *format, char *arguments);

extern u32 pc_aspect_mode;
extern f32 pc_aspect_0;
extern f32 pc_aspect_1;
extern f32 pc_aspect_2;
extern f32 pc_aspect_3;

void Unk_006ecc70(void);
void NuRndrReleaseVertexBuffer(void);
void Unk_006ee3d0(void);

struct Unk00528e60Console {
  void Initialize();
};
struct Unk00528e60Core {
  void FUN_0052e2d0();
  void FUN_0052ada0();
};
struct Unk00528e60Obj {
  void FUN_00523ea0(i32 a, i32 b);
};
extern char g_unk_0094c078;
extern i32 g_unk_009d58f4;
extern Unk00528e60Console g_nuConsole;
extern Unk00528e60Core g_d3dCoreGrab;
extern Unk00528e60Obj g_unk_009d0888;
i32 NuThreadCreateCriticalSection(void);
void FUN_006ef490(void);

// FUNCTION: LEGOBATMAN 0x00528e60
void FUN_00528e60(i32 a, i32 b) {
  if (g_unk_0094c078 == 0) {
    g_unk_009d58f4 = NuThreadCreateCriticalSection();
  }
  g_d3dCoreGrab.FUN_0052e2d0();
  g_unk_009d0888.FUN_00523ea0(a, b);
  FUN_006ef490();
  g_nuConsole.Initialize();
}

// FUNCTION: LEGOBATMAN 0x00528ea0
void NuRndrShutdown_00528ea0(void) {
  Unk_006ecc70();
  NuRndrReleaseVertexBuffer();
  Unk_006ee3d0();
}

struct Unk00528eb0Vt {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
};
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern Unk00528eb0Vt *g_unk029f3e18;
struct PC_EFFECT_SURFACE {
  static void ReleaseResources();
};
i32 FUN_0052fee0();
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
void FUN_006ea5f0(void);
void PCFMVReleaseVideoResources();
void FUN_006e5300(void);
void FUN_00401c94(void);
void FUN_006eab50();
void Unk_00560a10(void);
void NuRndrReleaseTextures(void);
void NuTexUnk006e6d80();
void NuGScnReleaseDynamicBuffers(void);
void FUN_006e6320(void);

// FUNCTION: LEGOBATMAN 0x00528eb0
void FUN_00528eb0(void) {
  if (!FUN_0052fee0()) {
    PCDeviceSetTexture(0, 0);
    PCDeviceSetTexture(1, 0);
    PCDeviceSetTexture(2, 0);
    PCDeviceSetTexture(3, 0);
    PCDeviceSetStreamSource(0, 0, 0, 0);
    PCDeviceSetStreamSource(1, 0, 0, 0);
    PCDeviceSetStreamSource(2, 0, 0, 0);
    PCDeviceSetStreamSource(3, 0, 0, 0);
  }
  FUN_006ea5f0();
  if (g_unk029f3e18) {
    g_unk029f3e18->v4();
  }
  g_d3dCoreGrab.FUN_0052ada0();
  PCFMVReleaseVideoResources();
  PC_EFFECT_SURFACE::ReleaseResources();
  FUN_006e5300();
  FUN_00401c94();
  NuRndrReleaseVertexBuffer();
  FUN_006eab50();
  Unk_00560a10();
  NuRndrReleaseTextures();
  NuTexUnk006e6d80();
  NuGScnReleaseDynamicBuffers();
  FUN_006e6320();
}

// FUNCTION: LEGOBATMAN 0x00529050
f32 PcInputAspectRatio(void) {
  volatile f32 r;
  switch (pc_aspect_mode) {
  case 0:
    r = pc_aspect_0;
    break;
  case 1:
    r = pc_aspect_1;
    break;
  case 2:
    r = pc_aspect_2;
    break;
  case 3:
    r = pc_aspect_3;
    break;
  default:
    r = pc_aspect_0;
    break;
  }
  return r;
}

extern u8 pc_flag_009d58f8;

void NuThreadCriticalSectionBegin(i32 cs);
extern i32 g_unk009d58f4;

// FUNCTION: LEGOBATMAN 0x005290c0
void BeginUnk009d58f4Section(void) {
  NuThreadCriticalSectionBegin(g_unk009d58f4);
}

void NuThreadCriticalSectionEnd(i32 cs);

// FUNCTION: LEGOBATMAN 0x005290d0
void EndUnk009d58f4Section(void) { NuThreadCriticalSectionEnd(g_unk009d58f4); }

// FUNCTION: LEGOBATMAN 0x005290f0
void PcSetFlag009d58f8(u8 v) { pc_flag_009d58f8 = v; }

// FUNCTION: LEGOBATMAN 0x00529100
u8 PcGetFlag009d58f8(void) { return pc_flag_009d58f8; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
// FUNCTION: LEGOBATMAN 0x00529110
void PcDrawDebugTextf(u32 colour, f32 x, f32 y, i32 align, const char *format,
                      ...) {
  va_list args;
  f32 width;
  va_start(args, format);
  width = NuQFntPrintLenV(system_qfont, format, args);
  x += NuQFntGetLengthScale();
  y = y - NuQFntGetHeightScale() * 0.5;
  switch (align) {
  case 0x10:
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  case 0x20:
    x -= width;
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  case 0x40:
    x -= width * 0.5;
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  }
  NuQFntSetColour(system_qfont, colour);
  NuQFntPrintV(system_qfont, format, args);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
// FUNCTION: LEGOBATMAN 0x00529240
void PCDebugPrintAligned(u32 colour, f32 x, f32 y, i32 align,
                         const char *format, ...) {
  va_list args;
  f32 width;
  va_start(args, format);
  width = NuQFntPrintLenV(system_qfont, format, args);
  switch (align) {
  case 0x10:
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  case 0x20:
    NuQFntMove(system_qfont, x - width, y, 0.0f);
    break;
  case 0x40:
    NuQFntMove(system_qfont, x - width * 0.5, y, 0.0f);
    break;
  }
  NuQFntSetColour(system_qfont, 0x80000000);
  NuQFntPrintV(system_qfont, format, args);
  x += NuQFntGetLengthScale();
  y = y - NuQFntGetHeightScale() * 0.5;
  switch (align) {
  case 0x10:
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  case 0x20:
    NuQFntMove(system_qfont, x - width, y, 0.0f);
    break;
  case 0x40:
    NuQFntMove(system_qfont, x - width * 0.5, y, 0.0f);
    break;
  }
  NuQFntSetColour(system_qfont, colour);
  NuQFntPrintV(system_qfont, format, args);
}

void PCDeviceSetGammaRamp(const void *ramp);

f32 FUN_0068fd60(f32 base, f32 exponent);

struct UnkD3DMatrix {
  f32 m[16];
  UnkD3DMatrix(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i,
               f32 j, f32 k, f32 l, f32 m2, f32 n, f32 o, f32 p) {
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    m[5] = f;
    m[6] = g;
    m[7] = h;
    m[8] = i;
    m[9] = j;
    m[10] = k;
    m[11] = l;
    m[12] = m2;
    m[13] = n;
    m[14] = o;
    m[15] = p;
  }
};
extern "C" void PCDeviceSetTransform(i32 state, const void *matrix);

// FUNCTION: LEGOBATMAN 0x00529680
extern "C" void PCDeviceSetWorldIdentity(void) {
  static UnkD3DMatrix identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                               0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
  PCDeviceSetTransform(0x100, &identity);
}

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
extern u32 g_unk009d0978;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetTextureStageState(u32 stage, u32 type, u32 value);

// FUNCTION: LEGOBATMAN 0x00529710
void PCDeviceSetDefaultRenderStates(void) {
  PCDeviceSetRenderState(0x89, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x13, 2);
  PCDeviceSetRenderState(0x14, 1);
  PCDeviceSetRenderState(0x18, 0);
  PCDeviceSetRenderState(0x19, 8);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0x34, 0);
  for (i32 stage = 0; stage < 8; stage++) {
    PCDeviceSetSamplerState(stage, 5, 2);
    PCDeviceSetSamplerState(stage, 6, 2);
    PCDeviceSetSamplerState(stage, 7, 2);
  }
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTexture(1, 0);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetTextureStageState(1, 1, 1);
  PCDeviceSetTextureStageState(1, 4, 1);
}

// FUNCTION: LEGOBATMAN 0x005297e0
extern "C" void PCDeviceResetSamplerDefaults(void) {
  u32 stage = 0;
  if (g_unk009d0978 == 0) {
    return;
  }
  do {
    PCDeviceSetSamplerState(stage, 5, 2);
    PCDeviceSetSamplerState(stage, 6, 2);
    PCDeviceSetSamplerState(stage, 7, 2);
    PCDeviceSetSamplerState(stage, 9, 0);
    ++stage;
  } while (stage != g_unk009d0978);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
// FUNCTION: LEGOBATMAN 0x00529830
extern "C" void PcSetGammaPower(f32 gamma) {
  u16 ramp[3][256];
  i32 i;
  for (i = 0; i != 256; ++i) {
    f32 level = i / 255.0;
    i32 value = FUN_0068fd60(level, gamma) * 65535.0;
    if (value >= 0xffff) {
      value = 0xffff;
    }
    value = value <= 0 ? 0 : value;
    ramp[0][i] = value;
    ramp[1][i] = value;
    ramp[2][i] = value;
  }
  PCDeviceSetGammaRamp(ramp);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
// FUNCTION: LEGOBATMAN 0x005298f0
extern "C" void PcSetGammaContrast(f32 gamma) {
  u16 ramp[3][256];
  i32 i;
  for (i = 0; i != 256; ++i) {
    f32 level = i / 255.0;
    i32 value;
    level = (level - 0.5) * gamma + 0.5;
    value = level * 65535.0;
    if (value >= 0xffff) {
      value = 0xffff;
    }
    value = value <= 0 ? 0 : value;
    ramp[0][i] = value;
    ramp[1][i] = value;
    ramp[2][i] = value;
  }
  PCDeviceSetGammaRamp(ramp);
}

extern i32 pc_value_009d5900;

struct KbOwnerView {
  i32 SetMouseCooperative(i32 value);
};
extern KbOwnerView g_unk009d0888;

struct GammaRampView {
  unsigned short red[256];
  unsigned short green[256];
  unsigned short blue[256];
};
extern "C" void PCDeviceSetGammaRamp(const GammaRampView *ramp);
void NuThreadCriticalSectionBegin(i32 cs);
void NuThreadCriticalSectionEnd(i32 cs);
extern i32 g_unk009d58f4;

// FUNCTION: LEGOBATMAN 0x005299b0
void SetGamma_005299b0(f32 gamma) {
  GammaRampView ramp;
  for (i32 i = 0; i != 256; i++) {
    f32 x = (f32)i / 255.0;
    f32 x2 = x * x;
    f32 y = x2 + (x - x2) * gamma;
    i32 v = (i32)(y * 65535.0);
    if (v >= 0xffff) {
      v = 0xffff;
    }
    v &= (v <= 0) - 1;
    ramp.blue[i] = ramp.green[i] = ramp.red[i] = (unsigned short)v;
  }
  NuThreadCriticalSectionBegin(g_unk009d58f4);
  PCDeviceSetGammaRamp(&ramp);
  NuThreadCriticalSectionEnd(g_unk009d58f4);
}

// FUNCTION: LEGOBATMAN 0x00529bc0
extern "C" i32 NudxInput_SetMouseExclusive(i32 value) {
  return g_unk009d0888.SetMouseCooperative(value);
}

// FUNCTION: LEGOBATMAN 0x00529c10
i32 PcGetValue009d5900(void) { return pc_value_009d5900; }

extern i32 pc_value_009d58fc;

// FUNCTION: LEGOBATMAN 0x00529c20
i32 PcGetValue009d58fc(void) { return pc_value_009d58fc; }
