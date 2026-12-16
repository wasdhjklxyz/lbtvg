// batman/pc/windows.cpp (leaked __FILE__ ".\windows.cpp", anchor 0x00527d60).

#include "../../nu2api/nucore/common.h"
#include <string.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

struct CURSORTEX_s {
  u8 pad0[0x74];
  void *bits; // 0x74
  i32 size;   // 0x78
  u8 pad7c[0x80 - 0x7c];
};

struct CURSORMTL_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 13;
  u8 pad44[0x54 - 0x44];
  f32 f54; // 0x54
  f32 f58; // 0x58
  f32 f5c; // 0x5c
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
};

// GLOBAL: LEGOBATMAN 0x0094d3c8
extern i32 g_mouseCursorTid; // -1 until created
// GLOBAL: LEGOBATMAN 0x0094c320
extern u8 g_mouseCursorBits[0x1080];
// GLOBAL: LEGOBATMAN 0x009d1368
extern CURSORMTL_s *g_mouseCursorMtl;

i32 Unk00728220(CURSORTEX_s *tex);
CURSORMTL_s *NuMtlCreate(i32 count);
void NuMtlUpdate(CURSORMTL_s *mtl);

// FUNCTION: LEGOBATMAN 0x00527d60
void PCCreateMouseCursorMaterial() {
  if (g_mouseCursorTid == -1) {
    CURSORTEX_s *tex = (CURSORTEX_s *)NuMemAllocFn(0x80, __FILE__, 0x679);
    memset(tex, 0, 0x80);
    tex->bits = g_mouseCursorBits;
    tex->size = 0x1080;
    g_mouseCursorTid = Unk00728220(tex);
  }
  g_mouseCursorMtl = NuMtlCreate(1);
  g_mouseCursorMtl->f54 = 1.0f;
  g_mouseCursorMtl->f58 = 1.0f;
  g_mouseCursorMtl->f5c = 1.0f;
  g_mouseCursorMtl->attrib12 = 2;
  g_mouseCursorMtl->z_mode = 3;
  g_mouseCursorMtl->f70 = 1.0f;
  g_mouseCursorMtl->filter_mode = 1;
  g_mouseCursorMtl->attrib18 = 1;
  g_mouseCursorMtl->tid = g_mouseCursorTid;
  NuMtlUpdate(g_mouseCursorMtl);
}

extern "C" f32 PcInputMouseX(void);
extern "C" f32 PcInputMouseY(void);
f32 PcInputAspectRatio(void);
void Unk006ef3d0(i32 cs);
void NuRndrRectUV2dNoScale(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u0, f32 v0,
                           f32 u1, f32 v1, i32 col, CURSORMTL_s *mtl);
extern f32 NuTimeBarSlotWidth;
extern i32 NuPrimCSPos;
extern i32 NuPrimCoordSystemStack[];

// FUNCTION: LEGOBATMAN 0x00527e40
extern "C" void PcDrawMouseCursor(f32 size) {
  f32 x = PcInputMouseX();
  f32 y = PcInputMouseY();
  f32 width;
  size = (f32)(size * (f64)0.025f);
  width = size / PcInputAspectRatio();
  ++NuPrimCSPos;
  Unk006ef3d0(2);
  NuRndrRectUV2dNoScale(x, y, 0.0f, width, size, 0.0f, 0.0f, 1.0f, 1.0f, -1,
                        g_mouseCursorMtl);
  Unk006ef3d0(NuPrimCoordSystemStack[--NuPrimCSPos]);
}

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00527ef0
const char *GetPCStartupMessage(void) { return NULL; }

struct PcSettingsSaveView {
  void FUN_00524330();
};
// GLOBAL: LEGOBATMAN 0x0094bc40
extern PcSettingsSaveView g_PCSettings;
// GLOBAL: LEGOBATMAN 0x00ad31c4
extern void *g_hwnd_0ad31c4;
// GLOBAL: LEGOBATMAN 0x009d1380
extern u32 g_pcScreenSaverEnabled;
struct PC_STICKYKEYS_V {
  u32 cbSize;
  u32 dwFlags;
};
struct PC_FILTERKEYS_V {
  u32 cbSize;
  u32 dwFlags;
  u32 iWaitMSec;
  u32 iDelayMSec;
  u32 iRepeatMSec;
  u32 iBounceMSec;
};
extern PC_STICKYKEYS_V PcStickyKeys;
extern PC_STICKYKEYS_V PcToggleKeys;
extern PC_FILTERKEYS_V PcFilterKeys;
__declspec(dllimport) i32 __stdcall DestroyWindow(void *hwnd);
__declspec(dllimport) void __stdcall CoUninitialize(void);
__declspec(dllimport) i32 __stdcall
SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);
__declspec(dllimport) u32 __stdcall SetThreadExecutionState(u32 flags);
void FUN_00529c30();
void NuRndrShutdown_00528ea0(void);
void PcDestroyPlatform(void);
void RelaunchMediaCenterIfNecessary();

// FUNCTION: LEGOBATMAN 0x00527f00
extern "C" void FUN_00527f00(void) {
  g_PCSettings.FUN_00524330();
  DestroyWindow(g_hwnd_0ad31c4);
  FUN_00529c30();
  NuRndrShutdown_00528ea0();
  PcDestroyPlatform();
  CoUninitialize();
  SystemParametersInfoA(0x11, g_pcScreenSaverEnabled, 0, 2);
  SystemParametersInfoA(0x3b, 8, &PcStickyKeys, 0);
  SystemParametersInfoA(0x35, 8, &PcToggleKeys, 0);
  SystemParametersInfoA(0x33, 0x18, &PcFilterKeys, 0);
  RelaunchMediaCenterIfNecessary();
  SetThreadExecutionState(0x80000000);
}

extern void *g_hinst_00ad31c0;
extern i32 g_ncmdshow_00ad31c8;
extern void *g_0094d3f4;
extern char g_009d11a0[];
extern "C" void SetAccessibility(u8 restore);
extern "C" void NuPCProcessCommandLineArguments(char *);
extern "C" i32 PcPlatformPolicy(u8 report_error);
extern "C" void CpuDetectFeatures(void);
extern "C" void NuLanguageSet(int value);
extern "C" void FUN_00401668(void *, void *);
extern "C" void Hub_ResetPanel(void);
extern void *(__stdcall *g_fn_02a17908)(i32);
extern void(__stdcall *g_fn_02a17904)(void *);
extern void(__stdcall *g_fn_02a17d80)(i32, i32);

// FUNCTION: LEGOBATMAN 0x00527f80
extern "C" i32 __stdcall FUN_00527f80(void *hinst, void *prev, char *cmdline,
                                      i32 ncmdshow) {
  g_hinst_00ad31c0 = hinst;
  g_ncmdshow_00ad31c8 = ncmdshow;
  SystemParametersInfoA(0x3a, 8, &PcStickyKeys, 0);
  SystemParametersInfoA(0x34, 8, &PcToggleKeys, 0);
  SystemParametersInfoA(0x32, 0x18, &PcFilterKeys, 0);
  SetAccessibility(0);
  SystemParametersInfoA(0x10, 0, &g_pcScreenSaverEnabled, 2);
  SystemParametersInfoA(0x11, 0, 0, 2);
  SetThreadExecutionState(0x80000003);
  CpuDetectFeatures();
  g_fn_02a17d80(0, 2);
  NuLanguageSet(2);
  NuPCProcessCommandLineArguments(cmdline);
  if ((u8)PcPlatformPolicy(1)) {
    g_fn_02a17904(g_fn_02a17908(1));
    FUN_00401668(g_0094d3f4, g_009d11a0);
  }
  FUN_00527f00();
  return 0;
}

// STUB: LEGOBATMAN 0x00528050
extern "C" void FUN_00527f00(void);
extern "C" void exit(int);
// from saga-pc nu2api/pc_window.cpp
extern "C" void PcQuitToWindows(void) {
  FUN_00527f00();
  exit(0);
}
