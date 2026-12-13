// nu2api/nucore/nuerror.cpp (saga): 0x006e2620..0x006e2aa0. The *Print
// functions are inlined into the *Function statics, so they share a TU. Mac
// order: NuErrorPrint, NuSevereWarningPrint, NuWarningPrint, NuDebugMsgPrint,
// (nuonline_pc), NuSet*MsgHandler, NuErrorProlog, NuSevereWarningProlog,
// NuWarningProlog, NuDebugMsgProlog, NuDebugMsgPrologTTY.

#include "../numath/nuinline_unk.h"
#include "common.h"
#include <stdarg.h>
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006e25f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

class CNuConsole {
public:
  void SendError(char *fmt, ...);
  void SendDebugText(char *fmt, ...);
  void SendWarning(char *fmt, ...);
};

extern CNuConsole g_nuConsole;

void NuStrCat(char *dst, const char *src);

typedef void (*NuErrorFunctionPtr)(char *, ...);
typedef void (*NuDebugTTYFunctionPtr)(i32, char *, ...);

// GLOBAL: LEGOBATMAN 0x00b05470
static char *nufile;
// GLOBAL: LEGOBATMAN 0x00b05474
static i32 nuline;
// GLOBAL: LEGOBATMAN 0x00b05070
static char txt[1024];
// GLOBAL: LEGOBATMAN 0x00b054a0
static char captxt[1024];
// GLOBAL: LEGOBATMAN 0x00b05490
void (*nuerror_handler)(char *);
// GLOBAL: LEGOBATMAN 0x00b03c6c
void (*nuwarning_handler)(char *);
// GLOBAL: LEGOBATMAN 0x00b03c64
void (*nusevere_warning_handler)(char *);
// GLOBAL: LEGOBATMAN 0x00b03c60
void (*nudebug_handler)(char *);
// GLOBAL: LEGOBATMAN 0x00b058b8
extern i32 DisableDebugMsg;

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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x006e2610
i32 PC_WINDOW_OPTIONS::GetDeviceWidth() { return device_width; }

// FUNCTION: LEGOBATMAN 0x006e2620
void NuErrorPrint(char *msg) { g_nuConsole.SendError("%s", msg); }

// FUNCTION: LEGOBATMAN 0x006e2640
void NuSevereWarningPrint(char *msg) { g_nuConsole.SendError("%s", msg); }

// FUNCTION: LEGOBATMAN 0x006e2660
void NuWarningPrint(char *msg) { g_nuConsole.SendWarning("%s", msg); }

// FUNCTION: LEGOBATMAN 0x006e2680
void NuDebugMsgPrint(char *msg) { g_nuConsole.SendDebugText("%s", msg); }

// FUNCTION: LEGOBATMAN 0x006e2700
void NuSetErrorMsgHandler(void (*handler)(char *)) {
  nuerror_handler = handler;
}

// FUNCTION: LEGOBATMAN 0x006e2710
void NuSetWarningMsgHandler(void (*handler)(char *)) {
  nuwarning_handler = handler;
}

// FUNCTION: LEGOBATMAN 0x006e2720
void NuSetSevereWarningMsgHandler(void (*handler)(char *)) {
  nusevere_warning_handler = handler;
}

// FUNCTION: LEGOBATMAN 0x006e2730
void NuSetDebugMsgHandler(void (*handler)(char *)) {
  nudebug_handler = handler;
}

// FUNCTION: LEGOBATMAN 0x006e2740
static void NuErrorFunction(char *format, ...) {
  va_list args;

  sprintf(captxt, "NuError - %s(%d) : ", nufile, nuline);
  va_start(args, format);
  vsprintf(txt, format, args);
  va_end(args);
  NuStrCat(captxt, txt);
  NuStrCat(captxt, "\n");
  if (nuerror_handler != 0) {
    nuerror_handler(captxt);
  }
  NuErrorPrint(captxt);
}

// FUNCTION: LEGOBATMAN 0x006e27c0
NuErrorFunctionPtr NuErrorProlog(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuErrorFunction;
}

// FUNCTION: LEGOBATMAN 0x006e27e0
static void NuSevereWarningFunction(char *format, ...) {
  va_list args;

  sprintf(captxt, "NuSevereWarning - %s(%d) : ", nufile, nuline);
  va_start(args, format);
  vsprintf(txt, format, args);
  va_end(args);
  NuStrCat(captxt, txt);
  NuStrCat(captxt, "\n");
  if (nusevere_warning_handler != 0) {
    nusevere_warning_handler(captxt);
  }
  NuSevereWarningPrint(captxt);
}

// FUNCTION: LEGOBATMAN 0x006e2860
NuErrorFunctionPtr NuSevereWarningProlog(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuSevereWarningFunction;
}

// FUNCTION: LEGOBATMAN 0x006e2880
static void NuWarningFunction(char *format, ...) {
  va_list args;

  if (!DisableDebugMsg) {
    sprintf(captxt, "NuWarning - %s(%d) : ", nufile, nuline);
    va_start(args, format);
    vsprintf(txt, format, args);
    va_end(args);
    NuStrCat(captxt, txt);
    NuStrCat(captxt, "\n");
    if (nuwarning_handler != 0) {
      nuwarning_handler(captxt);
    }
    NuWarningPrint(captxt);
  }
}

// FUNCTION: LEGOBATMAN 0x006e2910
NuErrorFunctionPtr NuWarningProlog(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuWarningFunction;
}

// FUNCTION: LEGOBATMAN 0x006e2930
static void NuDebugMsgFunction(char *format, ...) {
  char buf[1024];
  va_list args;

  if (!DisableDebugMsg) {
    sprintf(buf, "NuDebugMsg - %s(%d) :", nufile, nuline);
    va_start(args, format);
    vsprintf(txt, format, args);
    va_end(args);
    NuStrCat(buf, txt);
    NuStrCat(buf, "\n");
    if (nudebug_handler != 0) {
      nudebug_handler(buf);
    }
    NuDebugMsgPrint(buf);
  }
}

// FUNCTION: LEGOBATMAN 0x006e29f0
static void NuDebugMsgFunctionTTY(i32 channel, char *format, ...) {
  va_list args;

  if (!DisableDebugMsg) {
    sprintf(captxt, "NuDebugMsg - %s(%d) :", nufile, nuline);
    va_start(args, format);
    vsprintf(txt, format, args);
    va_end(args);
    NuStrCat(txt, "\n");
    NuDebugMsgPrint(captxt);
    NuDebugMsgPrint(txt);
  }
}

// FUNCTION: LEGOBATMAN 0x006e2a70
NuErrorFunctionPtr NuDebugMsgProlog(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuDebugMsgFunction;
}

// FUNCTION: LEGOBATMAN 0x006e2a90
NuDebugTTYFunctionPtr NuDebugMsgPrologTTY(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuDebugMsgFunctionTTY;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nuerror_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}
