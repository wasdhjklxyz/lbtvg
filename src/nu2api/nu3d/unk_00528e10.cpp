// nu2api/nu3d/unk_00528e10.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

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

extern VUFNT *system_qfont;

extern u32 pc_aspect_mode;
extern f32 pc_aspect_0;
extern f32 pc_aspect_1;
extern f32 pc_aspect_2;
extern f32 pc_aspect_3;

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

f32 NuPow(f32 base, f32 exponent);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
// FUNCTION: LEGOBATMAN 0x00529830
extern "C" void PcSetGammaPower(f32 gamma) {
  u16 ramp[3][256];
  i32 i;
  for (i = 0; i != 256; ++i) {
    f32 level = i / 255.0;
    i32 value = NuPow(level, gamma) * 65535.0;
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
