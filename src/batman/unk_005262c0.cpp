// batman/unk_005262c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include <windows.h>

// FUNCTION: LEGOBATMAN 0x005262c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005262e0
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x005262f0
static void NuPrimPopCoordSystemInline(void);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005262c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005262e0(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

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
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00526310
i32 PC_WINDOW_OPTIONS::GetWindowX() { return window_x; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00526320
i32 PC_WINDOW_OPTIONS::GetWindowY() { return window_y; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00526330
i32 PC_WINDOW_OPTIONS::GetRefresh() { return refresh_rate; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00526340
i32 PC_WINDOW_OPTIONS::GetMultisample() { return multisample; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x00526350
void PC_WINDOW_OPTIONS::SetWindowX(i32 value) { window_x = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x00526360
void PC_WINDOW_OPTIONS::SetWindowY(i32 value) { window_y = value; }

struct PC_STICKYKEYS { // size 0x8
  u32 cbSize;
  u32 dwFlags;
};

struct PC_FILTERKEYS { // size 0x18
  u32 cbSize;
  u32 dwFlags;
  u32 iWaitMSec;
  u32 iDelayMSec;
  u32 iRepeatMSec;
  u32 iBounceMSec;
};

__declspec(dllimport) i32 __stdcall
SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);

// GLOBAL: LEGOBATMAN 0x0094d3cc
PC_STICKYKEYS PcStickyKeys;
// GLOBAL: LEGOBATMAN 0x0094d3d4
PC_STICKYKEYS PcToggleKeys;
// GLOBAL: LEGOBATMAN 0x0094d3dc
PC_FILTERKEYS PcFilterKeys;

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x005263d0
extern "C" void SetAccessibility(u8 restore) {
  if (restore) {
    SystemParametersInfoA(0x3b, sizeof(PcStickyKeys), &PcStickyKeys, 0);
    SystemParametersInfoA(0x35, sizeof(PcToggleKeys), &PcToggleKeys, 0);
    SystemParametersInfoA(0x33, sizeof(PcFilterKeys), &PcFilterKeys, 0);
  } else {
    PC_STICKYKEYS sticky = PcStickyKeys;
    if (!(sticky.dwFlags & 1)) {
      sticky.dwFlags &= ~12;
      SystemParametersInfoA(0x3b, sizeof(sticky), &sticky, 0);
    }
    PC_STICKYKEYS toggle = PcToggleKeys;
    if (!(toggle.dwFlags & 1)) {
      toggle.dwFlags &= ~12;
      SystemParametersInfoA(0x35, sizeof(toggle), &toggle, 0);
    }
    PC_FILTERKEYS filter = PcFilterKeys;
    if (!(filter.dwFlags & 1)) {
      filter.dwFlags &= ~12;
      SystemParametersInfoA(0x33, sizeof(filter), &filter, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00526ad0
const char *SkipArgumentSpaces(const char *p) {
  while (*p == ' ')
    p++;
  return p;
}

// FUNCTION: LEGOBATMAN 0x00526af0
char *ParseArgumentToken(char *p, char delim, char **out) {
  int n = 0;
  if (*p == delim)
    p++;
  *out = p;
  if (*p) {
    do {
      if (*p == delim) {
        *p = 0;
        p++;
        break;
      }
      p++;
      n++;
    } while (*p);
  }
  if (!n)
    *out = 0;
  return p;
}

extern const GUID PcPlatformPolicyClassId;
extern const GUID PcPlatformPolicyInterfaceId;
extern char PcExecutableFilename[];
extern HWND g_hwnd_0ad31c4;
int NuLanguageGet(void);

struct PC_PLATFORM_POLICY;
struct PC_PLATFORM_POLICY_METHODS {
  void *query_interface;
  void *add_ref;
  ULONG(__stdcall *release)(PC_PLATFORM_POLICY *self);
  void *pad0c;
  void *pad10;
  void *pad14;
  HRESULT(__stdcall *check)(PC_PLATFORM_POLICY *self, BSTR name, BOOL *out);
};
struct PC_PLATFORM_POLICY {
  PC_PLATFORM_POLICY_METHODS *methods;
};

// FUNCTION: LEGOBATMAN 0x00526ec0
extern "C" i32 PcPlatformPolicy(u8 report_error) {
  BOOL allowed = TRUE;
  PC_PLATFORM_POLICY *policy = NULL;
  u8 initialized_com = CoInitialize(NULL) >= 0;
  HRESULT result =
      CoCreateInstance(PcPlatformPolicyClassId, NULL, 1,
                       PcPlatformPolicyInterfaceId, (void **)&policy);
  if (result >= 0 && policy != NULL) {
    WCHAR executable[260] = {0};
    MultiByteToWideChar(0, 0, PcExecutableFilename, 260, executable, 260);
    BSTR name = SysAllocString(executable);
    HRESULT check_result = policy->methods->check(policy, name, &allowed);
    if (name != NULL) {
      SysFreeString(name);
    }
    if (check_result < 0) {
      allowed = FALSE;
    }
  } else {
    allowed = TRUE;
  }
  if (policy != NULL) {
    policy->methods->release(policy);
  }
  if (initialized_com) {
    CoUninitialize();
  }
  if (!allowed && report_error) {
    NuLanguageGet();
    MessageBoxA(g_hwnd_0ad31c4,
                "You do not have sufficient permissions to play this game.",
                "Insufficient Permissions", MB_ICONERROR);
  }
  return allowed == TRUE;
}
