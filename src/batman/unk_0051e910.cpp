#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include <stddef.h>
#include <wchar.h>
#include <windows.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0051c6c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0051c6e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0051c780
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0051c790
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// batman/, file unknown (between pcbatman.cpp and pcapi.cpp by link order).

// +0 and +8 are zeroed via fldz/fst (float), +4 and +0xc via eax (int).
struct Unk0051e910 {
  float f0;
  int i4;
  float f8;
  int ic;

  void Reset();
  void Set(float a, int b);
};

#include <stddef.h>

extern i8 PcInputActionOrder[20];
// GLOBAL: LEGOBATMAN 0x009cff64
extern i32 (*PcInputCommandFilter)(i32, i32);

struct PC_INPUT_HASHBIND {
  u8 kind;
  u8 pad1;
  i16 value;
};
struct PC_INPUT_RUNTIME_HASHVIEW {
  char pad0[0x6358];
  PC_INPUT_HASHBIND auxiliary_bindings[4][32];
  i32 HashAuxiliaryBindings();
};

struct ThresholdView {
  char pad0[0x6568];
  i32 axis_threshold;
  i32 motion_threshold;
  f32 ramp_seconds;
  void SetThresholds(f32 threshold, i32 motion, f32 ramp);
};

// FUNCTION: LEGOBATMAN 0x0051c830
void ThresholdView::SetThresholds(f32 threshold, i32 motion, f32 ramp) {
  if (threshold >= 0.0f && threshold <= 1.0f) {
    axis_threshold = (i32)(threshold * 32767.0);
  }
  if (motion > 0) {
    motion_threshold = motion;
  }
  if (ramp >= 0.0f) {
    ramp_seconds = ramp;
  }
}

// FUNCTION: LEGOBATMAN 0x0051c9d0
i32 PC_INPUT_RUNTIME_HASHVIEW::HashAuxiliaryBindings() {
  i32 hash = 0;
  for (i32 bank = 0; bank < 4; ++bank) {
    for (i32 action = 0; action < 32; ++action) {
      hash = ((hash & 0x80000000) ? hash * 2 + 1 : hash * 2) ^
             auxiliary_bindings[bank][action].value ^ 0x12345678;
      hash = ((hash & 0x80000000) ? hash * 2 + 1 : hash * 2) ^
             auxiliary_bindings[bank][action].kind ^ 0x12345678;
    }
  }
  return hash;
}

struct PC_INPUT_CMD {
  i8 active;
  i8 axis;
  i8 button;
  i8 pad3;
  u16 value;
};
struct PC_INPUT_RUNTIME_CMDVIEW {
  char pad0[0x67f0];
  PC_INPUT_CMD commands[32];
  i32 GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value);
  void InsertInputRecord(i32 index, i32 unknown_00, i32 field_01,
                         i32 unknown_02, u16 unknown_04);
};

struct XICapsView {
  char pad0[4];
  u16 buttons;
  char pad1[10];
  u16 motor_left;
  u16 motor_right;
};
struct XIRecordView {
  char pad0[8];
  u32 Data1;
  char pad1[0x18 - 0xc];
  i16 button_count;
  u8 axis_count;
  u8 pov_count;
  char pad2[4];
  u32 left_trigger;
  u32 right_trigger;
};
struct XIRuntimeView {
  void InitXInputCaps(const XICapsView *caps, XIRecordView *record);
};

void NuMemCpy(void *destination, const void *source, u32 count);

struct Rec9c {
  char pad0[0x40];
  i32 f40;
  char pad44[0x5e - 0x44];
  u16 f5e;
  char pad60[0x9c - 0x60];
};

// FUNCTION: LEGOBATMAN 0x0051caf0
void __stdcall FUN_0051caf0(Rec9c *arr, i32 count, Rec9c *entry) {
  i32 i = 0;
  for (; i < count; i++) {
    if (entry->f40 == arr[i].f40 && entry->f5e == arr[i].f5e) {
      break;
    }
  }
  if (i == count) {
    i = count - 1;
  }
  if (i > 0) {
    NuMemCpy(&arr[1], arr, i * 0x9c);
  }
  NuMemCpy(arr, entry, 0x9c);
}

extern "C" char *PcGetUserFolder(const char *unused_company,
                                 const char *unused_product);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void *FUN_0073cb80(void *p, int v, u32 n);

struct Unk0051ccb0 {
  void FUN_0051cb90(void *dest, const char *path);
  void FUN_0051ccb0();
};

extern "C" void *PcOpenPlatformFile(const char *name, const char *prefix, int a,
                                    const char *mode);
extern "C" int fclose(void *);
extern "C" int fseek(void *, long, int);
extern "C" long ftell(void *);
extern "C" size_t FUN_0073dae0(void *, size_t, size_t, void *);
extern char g_unk00851479[];
extern u8 g_unk0094c048;

// FUNCTION: LEGOBATMAN 0x0051cb90
void Unk0051ccb0::FUN_0051cb90(void *dest, const char *path) {
  char name[0x400];
  int magic;
  int version = 0;
  if (g_unk0094c048 == 0) {
    NuStrCpy(name, path);
    NuStrCat(name, "Mappings.dat");
    FUN_0073cb80(dest, 0, 0x2700);
    void *f = PcOpenPlatformFile(name, g_unk00851479, 0, "rb");
    if (f != NULL) {
      int size;
      fseek(f, 0, 2);
      size = ftell(f);
      fseek(f, 0, 0);
      FUN_0073dae0(&magic, 4, 1, f);
      if (magic == 0x4d415056) {
        FUN_0073dae0(&version, 4, 1, f);
        size -= 8;
      } else {
        fseek(f, 0, 0);
      }
      if (version == 0x13) {
        FUN_0073dae0(dest, size, 1, f);
      }
      fclose(f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0051ccb0
void Unk0051ccb0::FUN_0051ccb0() {
  char buf[0x400];
  sprintf(buf, "%s\\%s\\%s\\",
          PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
  FUN_0073cb80(this, 0, 0x2700);
  FUN_0051cb90(this, buf);
}

// FUNCTION: LEGOBATMAN 0x0051cd40
void __stdcall FUN_0051cd40(const char *src, char *dst) {
  char *out;
  char *in;
  NuMemCpy(dst, src, 0x3f);
  dst[0x3f] = 0;
  out = dst;
  for (in = dst; *in != 0; in++) {
    char c = *in;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '_') {
      *out++ = c;
    }
  }
  *out = 0;
}

// FUNCTION: LEGOBATMAN 0x0051d9b0
void XIRuntimeView::InitXInputCaps(const XICapsView *caps,
                                   XIRecordView *record) {
  record->pov_count = 0;
  record->button_count = 0;
  record->axis_count = 5;
  if (record->Data1 == 0x028e045e || record->Data1 == 0x0719045e) {
    record->button_count = 10;
    record->pov_count = 1;
    record->left_trigger = 0xffff;
    record->right_trigger = 0xffff;
  } else {
    record->left_trigger = caps->motor_left;
    record->right_trigger = caps->motor_right;
    for (i32 bit = 0; bit < 32; ++bit) {
      if (caps->buttons & (1 << bit)) {
        ++record->button_count;
      }
    }
    if ((caps->buttons & 15) == 15) {
      record->button_count -= 4;
      record->pov_count = 1;
    }
  }
}

struct PC_CAPTURE_REC {
  u8 kind[3];
  u8 rest[7];
};
struct PC_INPUT_RUNTIME_CAPVIEW {
  char pad0[0x4e0c];
  i32 completed_mask;
  char pad1[0x6345 - 0x4e10];
  u8 port_activity[14];
  char pad2[0x6576 - 0x6353];
  PC_CAPTURE_REC staged_capture[14];
  char pad3[10];
  PC_CAPTURE_REC captures[14];
  void AdvanceCaptureRecords();
};

struct Unk0051ddb0View {
  void CopyCapture(i32 idx, i32 flag, i32 slot);
};

extern "C" f32 NuFsqrt(f32 f);
i32 FUN_0073c990(f32 v);

// STUB: LEGOBATMAN 0x0051da90
void __stdcall FUN_0051da90(i16 *px, i16 *py) {
  f32 fx = (f32)*px;
  f32 fy = (f32)*py;
  u32 bx = *(u32 *)&fx & 0x7fffffff;
  u32 by = *(u32 *)&fy & 0x7fffffff;
  f32 ax = *(f32 *)&bx;
  f32 ay = *(f32 *)&by;
  f32 len = NuFsqrt(ax * ax + ay * ay);
  f32 scale;
  if (ay >= ax) {
    scale = (ay != 0.0f) ? 32767.0f / ay : 1.0f;
  } else {
    scale = 32767.0f / ax;
  }
  len = scale * len;
  f32 k = len * 3.0517578125e-05;
  fx *= k;
  fy *= k;
  if (fx < -32767.0f)
    fx = -32767.0f;
  if (fx > 32767.0f)
    fx = 32767.0f;
  if (fy > 32767.0f)
    fy = 32767.0f;
  if (fy < -32767.0f)
    fy = -32767.0f;
  *px = (i16)FUN_0073c990(fx);
  *py = (i16)FUN_0073c990(fy);
}

// STUB: LEGOBATMAN 0x0051ddb0
void Unk0051ddb0View::CopyCapture(i32 idx, i32 flag, i32 slot) {
  char *base = (char *)this;
  if (idx >= 0) {
    i32 s = slot;
    if (flag != 0) {
      *(i32 *)(base + s * 4 + 0x6558) = idx;
      NuMemCpy(base + s * 0x80 + 0x6358, base + idx * 0x17c + 0x4ea2, 0x80);
      return;
    }
    NuMemCpy(base + s * 0x80 + 0x6358, base + idx * 0x17c + 0x4ea2, 0x80);
  }
}

// FUNCTION: LEGOBATMAN 0x0051de20
void PC_INPUT_RUNTIME_CAPVIEW::AdvanceCaptureRecords() {
  for (i32 port = 0; port < 14; ++port) {
    staged_capture[port] = captures[port];
    captures[port].kind[2] = 0;
    captures[port].kind[0] = 0;
    captures[port].kind[1] = 0;
    if (port_activity[port]) {
      --port_activity[port];
      if (staged_capture[port].kind[2] || staged_capture[port].kind[0] ||
          staged_capture[port].kind[1]) {
        port_activity[port] = 5;
      }
    }
  }
  completed_mask = 0;
}

extern i32 g_PcInputValue_009cff88;
// FUNCTION: LEGOBATMAN 0x0051dfd0
extern "C" i32 PcInput_SetValue_0051dfd0(i32 value) {
  g_PcInputValue_009cff88 = value;
  return value;
}

// FUNCTION: LEGOBATMAN 0x0051e060
// from saga-pc nu2api/PCInput.cpp
void PC_INPUT_RUNTIME_CMDVIEW::InsertInputRecord(i32 index, i32 unknown_00,
                                                 i32 field_01, i32 unknown_02,
                                                 u16 unknown_04) {
  if ((u32)index > 31) {
    return;
  }
  for (i32 i = 0; i < 32; ++i) {
    if (unknown_00 == commands[i].active) {
      if (field_01 >= 0 && field_01 == commands[i].axis) {
        return;
      }
      if (unknown_02 >= 0 && unknown_02 == commands[i].button) {
        return;
      }
    }
  }
  commands[index].active = (i8)unknown_00;
  commands[index].axis = (i8)field_01;
  commands[index].button = (i8)unknown_02;
  commands[index].value = unknown_04;
}

// FUNCTION: LEGOBATMAN 0x0051e0f0
// from saga-pc nu2api/PCInput.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::GetCommand(i32 action, i32 *active, i32 *axis,
                                         i32 *button, i32 *value) {
  if (action < 0 || action >= 32) {
    return 0;
  }
  if (active != NULL) {
    *active = commands[action].active;
  }
  if (axis != NULL) {
    *axis = commands[action].axis;
  }
  if (button != NULL) {
    *button = commands[action].button;
  }
  if (value != NULL) {
    *value = commands[action].value;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0051e240
extern "C" i32 PcInput_GetFirstKeyboardPort(void) { return 10; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e250
extern "C" void PcInputSetActionOrder(const i8 *order) {
  i8 *destination;
  i32 value;
  PcInputActionOrder[0] = -1;
  if (order != NULL) {
    destination = PcInputActionOrder;
    do {
      value = *order++;
      *destination++ = value;
    } while (value >= 0);
  }
}

struct CjrGuid;
struct CjrHeader {
  unsigned long size;
  unsigned long header_size;
  unsigned long object;
  unsigned long how;
};
struct CjrRange {
  CjrHeader header;
  long minimum;
  long maximum;
};
struct CjrDevice {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual long __stdcall SetProperty(const CjrGuid &guid, CjrHeader *header);
};

struct IWbemClassObject {
  virtual long __stdcall v0(const GUID &, void **);
  virtual unsigned long __stdcall v1();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall v3();
  virtual long __stdcall Get(const WCHAR *name, long flags, VARIANT *value,
                             long *type, long *flavor);
};
struct IEnumWbemClassObject {
  virtual long __stdcall v0(const GUID &, void **);
  virtual unsigned long __stdcall v1();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall v3();
  virtual long __stdcall Next(long timeout, unsigned long count,
                              IWbemClassObject **objects,
                              unsigned long *returned);
};
struct IWbemServices {
  virtual long __stdcall v0(const GUID &, void **);
  virtual unsigned long __stdcall v1();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall v3();
  virtual long __stdcall v4();
  virtual long __stdcall v5();
  virtual long __stdcall v6();
  virtual long __stdcall v7();
  virtual long __stdcall v8();
  virtual long __stdcall v9();
  virtual long __stdcall v10();
  virtual long __stdcall v11();
  virtual long __stdcall v12();
  virtual long __stdcall v13();
  virtual long __stdcall v14();
  virtual long __stdcall v15();
  virtual long __stdcall v16();
  virtual long __stdcall v17();
  virtual long __stdcall CreateInstanceEnum(BSTR cls, long flags, void *ctx,
                                            IEnumWbemClassObject **out);
};
struct IWbemLocator {
  virtual long __stdcall v0(const GUID &, void **);
  virtual unsigned long __stdcall v1();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall ConnectServer(BSTR ns, BSTR user, BSTR pass,
                                       BSTR locale, long flags, BSTR authority,
                                       void *ctx, IWbemServices **out);
};
extern const GUID PcWbemClassId;
extern const GUID PcWbemInterfaceId;

// FUNCTION: LEGOBATMAN 0x0051e280
// from saga-pc nu2api/PCInput.cpp
extern "C" BOOL IsXInputProduct(const GUID *product) {
  IWbemLocator *locator = NULL;
  IEnumWbemClassObject *enumerator = NULL;
  IWbemClassObject *devices[20] = {NULL};
  IWbemServices *services = NULL;
  BSTR namespace_name = NULL;
  BSTR device_id = NULL;
  BSTR class_name = NULL;
  DWORD returned = 0;
  bool is_xinput = false;
  UINT index = 0;
  VARIANT value;
  HRESULT hr;

  hr = CoInitialize(NULL);
  bool cleanup_com = SUCCEEDED(hr);

  hr = CoCreateInstance(PcWbemClassId, NULL, CLSCTX_INPROC_SERVER,
                        PcWbemInterfaceId, (LPVOID *)&locator);
  if (FAILED(hr) || locator == NULL) {
    goto cleanup;
  }

  namespace_name = SysAllocString(L"\\\\.\\root\\cimv2");
  if (namespace_name == NULL) {
    goto cleanup;
  }
  class_name = SysAllocString(L"Win32_PNPEntity");
  if (class_name == NULL) {
    goto cleanup;
  }
  device_id = SysAllocString(L"DeviceID");
  if (device_id == NULL) {
    goto cleanup;
  }

  hr = locator->ConnectServer(namespace_name, NULL, NULL, 0L, 0L, NULL, NULL,
                              &services);
  if (FAILED(hr) || services == NULL) {
    goto cleanup;
  }

  CoSetProxyBlanket((IUnknown *)services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE,
                    NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE,
                    NULL, EOAC_NONE);

  hr = services->CreateInstanceEnum(class_name, 0, NULL, &enumerator);
  if (FAILED(hr) || enumerator == NULL) {
    goto cleanup;
  }

  for (;;) {
    hr = enumerator->Next(10000, 20, devices, &returned);
    if (FAILED(hr)) {
      goto cleanup;
    }
    if (returned == 0) {
      break;
    }

    for (index = 0; index < returned; index++) {
      hr = devices[index]->Get(device_id, 0L, &value, NULL, NULL);
      if (SUCCEEDED(hr) && value.vt == VT_BSTR && value.bstrVal != NULL) {
        if (wcsstr(value.bstrVal, L"IG_")) {
          DWORD pid = 0;
          DWORD vid = 0;
          WCHAR *vid_text = wcsstr(value.bstrVal, L"VID_");
          if (vid_text && swscanf(vid_text, L"VID_%4X", &vid) != 1) {
            vid = 0;
          }
          WCHAR *pid_text = wcsstr(value.bstrVal, L"PID_");
          if (pid_text && swscanf(pid_text, L"PID_%4X", &pid) != 1) {
            pid = 0;
          }

          DWORD vid_pid = MAKELONG(vid, pid);
          if (vid_pid == product->Data1) {
            is_xinput = true;
            goto cleanup;
          }
        }
      }
      if (devices[index]) {
        devices[index]->Release();
        devices[index] = NULL;
      }
    }
  }

cleanup:
  if (namespace_name) {
    SysFreeString(namespace_name);
  }
  if (device_id) {
    SysFreeString(device_id);
  }
  if (class_name) {
    SysFreeString(class_name);
  }
  for (index = 0; index < sizeof(devices) / sizeof(devices[0]); index++) {
    if (devices[index]) {
      devices[index]->Release();
      devices[index] = NULL;
    }
  }
  if (enumerator) {
    enumerator->Release();
    enumerator = NULL;
  }
  if (locator) {
    locator->Release();
    locator = NULL;
  }
  if (services) {
    services->Release();
    services = NULL;
  }

  if (cleanup_com) {
    CoUninitialize();
  }

  return is_xinput;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e590
extern "C" void ConfigureJoystickRanges(void *device) {
  if (device == NULL) {
    return;
  }
  CjrRange range;
  // MATCH-EXCEPTION: retail calls SetProperty through the C++ interface (method
  // loaded before the arguments).
  CjrDevice *input = (CjrDevice *)device;
  range.header.size = 24;
  range.header.header_size = 16;
  range.header.how = 1;
  range.minimum = -32768;
  range.maximum = 32767;
  range.header.object = 0;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 4;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 8;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 12;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 16;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 20;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 24;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 28;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 176;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 180;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 184;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 188;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 192;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 196;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 200;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 204;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 208;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 212;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 216;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 220;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 224;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 228;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 232;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 236;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 240;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 244;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 248;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 252;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 256;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 260;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 264;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
  range.header.object = 268;
  input->SetProperty(*(const CjrGuid *)4, &range.header);
}

extern "C" void *memset(void *, int, unsigned int);
extern u8 g_nuKeyboardPages[0x200];
extern i8 g_nuKeyboardPageIndex;

struct Unk0051e8b0Obj {
  f32 f0;
  i32 i4;
  f32 f8;
  i32 ic;
  char p0[0x24 - 0x10];
  i32 i24;
  i32 i28;
  char p1[0x3c - 0x2c];
  i32 i3c;
  u8 b40;
  Unk0051e8b0Obj *Init();
};

// STUB: LEGOBATMAN 0x0051e8b0
Unk0051e8b0Obj *Unk0051e8b0Obj::Init() {
  f0 = 0.0f;
  f8 = 0.0f;
  b40 = 1;
  i4 = 0;
  ic = 0;
  i3c = 1;
  i28 = 0;
  i24 = 0;
  g_nuKeyboardPageIndex = 0;
  memset(g_nuKeyboardPages, 0, 0x100);
  memset(g_nuKeyboardPages + 0x100, 0, 0x100);
  return this;
}

// FUNCTION: LEGOBATMAN 0x0051e910
void Unk0051e910::Reset() {
  f0 = 0.0f;
  i4 = 0;
  f8 = 0.0f;
  ic = 0;
}

// GLOBAL: LEGOBATMAN 0x009d02a9
extern signed char g_pcInputUnk009d02a9;

i32 NuPadGetPort(i32 player);

// from saga-pc nu2api/PCInput.cpp; mouse.position[0] at 0x62fc+0x30 (PCInput.h)
class InputRemapClass;
extern InputRemapClass *g_inputRemap; // 0x009cfaf4, declared again further down

struct Unk0051ee50MouseRuntime {
  u8 pad[0x632c];
  f32 position_x;
  f32 position_y;
};

struct MouseDevice;
struct MouseDeviceVtbl {
  char pad00[8];
  void(__stdcall *release)(MouseDevice *);
  char pad0[0x1c - 0xc];
  i32(__stdcall *acquire)(MouseDevice *);
  i32(__stdcall *unacquire)(MouseDevice *);
  i32(__stdcall *get_state)(MouseDevice *, u32, void *);
  char pad1[0x34 - 0x28];
  i32(__stdcall *set_cooperative_level)(MouseDevice *, void *, u32);
  char pad2[0x64 - 0x38];
  i32(__stdcall *poll)(MouseDevice *);
};
struct MouseDevice {
  MouseDeviceVtbl *methods;
};
extern void *g_hwnd_0ad31c4;

struct ShutCom;
struct NuKeyboardOwner {
  char pad0[0x20];
  MouseDevice *mouse;
  ShutCom *keyboard;
  char padk[0x30 - 0x28];
  ShutCom *factory;
  char pad1[0x3c - 0x34];
  i32 mouse_cooperative;
  u8 mouse_enabled;
  i32 SetMouseCooperative(i32 value);
  struct PC_DI_MOUSE_STATE *PollMouse();
  void Shutdown();
};

// FUNCTION: LEGOBATMAN 0x0051e960
i32 NuKeyboardOwner::SetMouseCooperative(i32 value) {
  i32 previous = mouse_cooperative;
  if (previous == value) {
    return value;
  }
  mouse_cooperative = value;
  if (mouse != 0) {
    mouse->methods->unacquire(mouse);
    if (value) {
      mouse->methods->set_cooperative_level(mouse, g_hwnd_0ad31c4, 5);
    } else {
      mouse->methods->set_cooperative_level(mouse, g_hwnd_0ad31c4, 6);
    }
    mouse->methods->acquire(mouse);
  }
  return previous;
}

extern u8 nu_keyboard_device_flags;
struct PC_DI_MOUSE_STATE {
  i32 axes[3];
  u8 buttons[8];
};
extern i8 PcMouseSampleIndex;
extern PC_DI_MOUSE_STATE PcMouseSamples[2];
// FUNCTION: LEGOBATMAN 0x0051e9d0
PC_DI_MOUSE_STATE *NuKeyboardOwner::PollMouse() {
  if ((nu_keyboard_device_flags & 1) || mouse == 0 || !mouse_enabled) {
    return 0;
  }
  if (mouse->methods->poll(mouse) < 0) {
    mouse->methods->acquire(mouse);
    i32 old = mouse_cooperative;
    mouse_cooperative = old == 0;
    SetMouseCooperative(old);
    return 0;
  }
  PcMouseSampleIndex ^= 1;
  mouse->methods->get_state(mouse, 20, &PcMouseSamples[PcMouseSampleIndex]);
  return &PcMouseSamples[PcMouseSampleIndex];
}

// FUNCTION: LEGOBATMAN 0x0051eaa0
void Unk_0051eaa0(void) {}

// FUNCTION: LEGOBATMAN 0x0051eb50
void Unk0051e910::Set(float a, int b) {
  f0 = a;
  i4 = b;
  f8 = a;
}

struct MouseSmoothView {
  char pad[0x6314];
  f32 delta[3];
  f32 smoothed[3];
};

extern u8 g_unk009cff58;
extern i8 g_unk009cff51;
extern i32 g_unk009cff5c;
extern i32 g_unk009cff60;
extern i32 g_unk009cff90;
extern i32 g_unk009cff94;
extern i32 *g_unk009d08b4;
extern u8 g_nuKeyboardPages[0x200];

struct RsKeyboardVt {
  char p0[0x1c];
  i32(__stdcall *fn1c)(void *);
  char p1c[0x24 - 0x20];
  i32(__stdcall *fn24)(void *, i32, i32);
  char p28[0x64 - 0x28];
  i32(__stdcall *fn64)(void *);
};
struct RsKeyboard {
  RsKeyboardVt *methods;
};

struct Unk009d0888Obj {
  char p0[0x24];
  i32 i24;
  i32 i28;
  i32 Fn51eb90();
};

// STUB: LEGOBATMAN 0x0051eb90
i32 Unk009d0888Obj::Fn51eb90() {
  this->i28 = 0;
  if (g_unk009cff58 & 2) {
    return *g_unk009d08b4;
  }
  if (!this->i24) {
    memset(g_nuKeyboardPages + ((i32)g_unk009cff51 << 8), 0, *g_unk009d08b4);
    return ((i32)g_unk009cff51 << 8) + (i32)g_nuKeyboardPages;
  }
  this->i28 = 1;
  RsKeyboard *k = (RsKeyboard *)this->i24;
  i32 result;
  if (k->methods->fn64(k) < 0) {
    if (k->methods->fn1c(k) < 0) {
      result = *g_unk009d08b4;
    } else {
      result = k->methods->fn64(k);
    }
  } else {
    result = 0;
  }
  u8 page = g_unk009cff51;
  u8 newpage = page ^ 1;
  i32 idx = (i32)newpage << 8;
  g_unk009cff51 = (i8)newpage;
  if (k->methods->fn24(k, idx + (i32)g_nuKeyboardPages, 0x100)) {
    return result;
  }
  i32 count = *g_unk009d08b4;
  i32 i = 0;
  i32 found = 0;
  g_unk009cff90 = g_unk009cff5c;
  if (count > 0) {
    i32 base = (i32)newpage << 8;
    do {
      if (g_nuKeyboardPages[base + i] == page) {
        if (g_unk009cff5c == i) {
          found = i + 1;
          break;
        }
      } else if (g_unk009cff5c == i) {
        found = i;
        break;
      }
      i++;
    } while (i < count);
  }
  if (g_unk009cff60) {
    g_unk009cff60 -= 1;
    if (found) {
      g_unk009cff60 = 6;
    }
    memset(g_nuKeyboardPages + ((i32)newpage << 8), 0, count);
    if (g_unk009cff5c) {
      if (!g_nuKeyboardPages[g_unk009cff5c + ((i32)newpage << 8)]) {
        g_unk009cff5c = 0;
      }
    }
  } else {
    if (found) {
      g_unk009cff5c = found;
    }
  }
  if (!g_unk009cff5c) {
    g_unk009cff94 = 0;
  }
  return ((i32)newpage << 8) + (i32)g_nuKeyboardPages;
}

// FUNCTION: LEGOBATMAN 0x0051ed30
extern "C" f32 NuMouseSmoothAxis(i32 axis) {
  MouseSmoothView *m = (MouseSmoothView *)g_inputRemap;
  f32 value = m->delta[axis] - m->smoothed[axis];
  value = value * 0.125 + m->smoothed[axis];
  m->smoothed[axis] = value;
  value = value * 4.0;
  if (NuFabs(value) < 0.01f) {
    value = 0.0f;
  }
  return value;
}

// FUNCTION: LEGOBATMAN 0x0051ee50
extern "C" f32 PcInputMouseX(void) {
  return ((Unk0051ee50MouseRuntime *)g_inputRemap)->position_x;
}

// FUNCTION: LEGOBATMAN 0x0051ee60
extern "C" f32 PcInputMouseY(void) {
  return ((Unk0051ee50MouseRuntime *)g_inputRemap)->position_y;
}

struct Unk0051efb0MouseRuntime {
  u8 pad[0x6308];
  f32 motion_x;
  f32 motion_y;
  f32 motion_z;
};

// FUNCTION: LEGOBATMAN 0x0051ef90
void PcInputCopyCapture(i32 idx, i32 flag, i32 slot) {
  ((Unk0051ddb0View *)g_inputRemap)->CopyCapture(idx, flag, slot);
}

// FUNCTION: LEGOBATMAN 0x0051efb0
extern "C" void PcInputResetMouseMotion(void) {
  Unk0051efb0MouseRuntime *runtime = (Unk0051efb0MouseRuntime *)g_inputRemap;
  runtime->motion_z = 0.0f;
  runtime->motion_y = 0.0f;
  runtime->motion_x = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f010
extern "C" i32 PcInputPlayerOnKeyboardPort(i32 player) {
  i32 port = NuPadGetPort(player);
  return port >= 10 && port <= 13;
}

struct PC_INPUT_CONFIG {
  char pad0[0x40];
  u32 product_id;
  char pad44[0x5e - 0x44];
  i16 key;
  char pad60[0x64 - 0x60];
  u8 axes[4][3];
  u8 axis_bindings[4][3];
  u8 buttons[16][2];
};
extern PC_INPUT_CONFIG PcStaticInputConfigs[24];

struct FindCfgRuntime {
  PC_INPUT_CONFIG primary[64];
  PC_INPUT_CONFIG secondary[64];
  char pad2[0x4e3c - 0x4e00];
  struct {
    u32 d;
    char p[0x17c - 4];
  } devices[14];
  PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
};

// FUNCTION: LEGOBATMAN 0x0051d5f0
PC_INPUT_CONFIG *FindCfgRuntime::FindConfig(u8 mask, i32 port, i32 key) {
  if (port < 0) {
    return NULL;
  }
  if (mask & 4) {
    for (i32 i = 0; i < 64; ++i) {
      if (secondary[i].product_id == devices[port].d &&
          (key < 0 || secondary[i].key == key)) {
        return &secondary[i];
      }
    }
  }
  if (mask & 2) {
    for (i32 i = 0; i < 64; ++i) {
      if (primary[i].product_id == devices[port].d &&
          (key < 0 || primary[i].key == key)) {
        return &primary[i];
      }
    }
  }
  if (mask & 1) {
    for (u32 i = 0;
         i < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]);
         ++i) {
      if (PcStaticInputConfigs[i].product_id == devices[port].d &&
          (key < 0 || PcStaticInputConfigs[i].key == key)) {
        return &PcStaticInputConfigs[i];
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0051f120
extern "C" i32 PcInputFindActionForMasks(u32 buttons, u32 axes) {
  i32 action;
  i32 active;
  i32 axis;
  i32 button;
  i32 value;
  if (buttons == 0 && axes == 0) {
    return -2;
  }
  if (buttons != 0 && axes != 0) {
    return -3;
  }
  if (buttons != 0) {
    for (action = 0; action < 32; ++action) {
      if (((PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap)
              ->GetCommand(action, &active, &axis, &button, &value) &&
          button >= 0 && (buttons & (1 << button))) {
        if (buttons & ~(1 << button)) {
          return -4;
        }
        return action;
      }
    }
  } else {
    for (action = 0; action < 32; ++action) {
      i32 a = -1;
      if ((u32)action <= 0x1f) {
        a = *((i8 *)g_inputRemap + 0x67f1 + action * 6);
      }
      if (a >= 0 && (axes & (1 << a))) {
        if (axes & ~(1 << a)) {
          return -5;
        }
        return action;
      }
    }
  }
  return -1;
}

struct nupad_s;
int NuPadRead(struct nupad_s *pad);
// STUB: LEGOBATMAN 0x0051f220
int NuPadRead(void *pad) { return NuPadRead((struct nupad_s *)pad); }

// FUNCTION: LEGOBATMAN 0x0051f2e0
void Unk_0051f2e0(void) {}

// FUNCTION: LEGOBATMAN 0x0051f3a0
extern "C" void SetPadDescriptor(i32 product_id, const u16 *descriptor) {
  if (descriptor == 0) {
    return;
  }
  PC_INPUT_CONFIG *config = 0;
  /* Scans 24 table slots although the static table holds 15 configs. */
  for (u32 index = 0;
       index < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]);
       ++index) {
    if (PcStaticInputConfigs[index].product_id == (u32)product_id) {
      config = &PcStaticInputConfigs[index];
      break;
    }
  }
  if (config == 0) {
    return;
  }
  for (i32 index = 0; index < 4; ++index) {
    config->axes[index][0] = 10;
    config->axes[index][1] = (u8)descriptor[0];
    config->axes[index][2] = (u8)descriptor[1];
    descriptor += 2;
  }
  for (i32 index = 0; index < 4; ++index) {
    config->axis_bindings[index][0] = 0;
    config->axis_bindings[index][1] = 0;
    config->axis_bindings[index][2] = 0;
  }
  for (i32 index = 0; index < 16; ++index) {
    if ((i16)*descriptor != -1) {
      config->buttons[index][0] = 7;
      config->buttons[index][1] = (u8)*descriptor;
    } else {
      config->buttons[index][0] = 0;
      config->buttons[index][1] = 0;
    }
    ++descriptor;
  }
  while ((i16)*descriptor != -1) {
    config->buttons[(i16)descriptor[0]][0] = (u8)descriptor[1];
    config->buttons[(i16)descriptor[0]][1] = (u8)descriptor[2];
    descriptor += 3;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f490
extern "C" void InitPadDescriptors(const u16 *first, const u16 *second,
                                   const u16 *third, const u16 *fourth,
                                   const i8 *order) {
  SetPadDescriptor(3, first);
  SetPadDescriptor(1, second);
  SetPadDescriptor(4, third);
  SetPadDescriptor(2, fourth);
  PcInputActionOrder[0] = -1;
  if (order != NULL) {
    i32 index = 0;
    i32 value;
    do {
      value = *order++;
      PcInputActionOrder[index++] = value;
    } while (value >= 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0051f4f0
extern "C" char *PcInputDeviceName(i32 port) {
  return (char *)g_inputRemap + port * 0x17c + 0x4e62;
}

// FUNCTION: LEGOBATMAN 0x0051f510
extern "C" void PcInputSuppressKeyOne(u8 key) {
  ((u8 *)g_inputRemap)[0x4e12] = key;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f260
extern "C" PC_DI_MOUSE_STATE *PcMouseCurrentSample(void) {
  return &PcMouseSamples[PcMouseSampleIndex];
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f280
extern "C" PC_DI_MOUSE_STATE *PcMousePreviousSample(void) {
  return &PcMouseSamples[PcMouseSampleIndex ^ 1];
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2a0
extern "C" i32 NuPad_Interface_GetMaxDevices(void) { return 14; }

// TCS layout, from saga-pc gameapi/edtools/edui.h

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2b0
extern "C" void NuPadOpenPS(FRAME_PAD *pad) { pad->flags |= 4; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2d0
extern "C" void NuPadClosePS(FRAME_PAD *pad) { pad->flags &= ~4; }

// FUNCTION: LEGOBATMAN 0x0051f530
void PcInput_SetCtrlStringPlayer(signed char v) { g_pcInputUnk009d02a9 = v; }

// FUNCTION: LEGOBATMAN 0x0051f540
int PcInput_GetCtrlStringPlayer() { return g_pcInputUnk009d02a9; }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0051e910(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include <stddef.h>

extern volatile u8 PcKeyQueueModifiers[256];

extern volatile u8 PcKeyQueueScanCodes[256];

extern volatile u8 PcKeyQueueHead;

extern volatile u8 PcKeyQueueTail;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f590
extern "C" void PcInputSeekInt(i32 *value, i32 target, f32 rate) {
  i32 current = *value;
  f32 step = (target - current) * rate;
  step += current;
  *value = step;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f5d0
extern "C" void PcInputSeekFloat(f32 *value, f32 target, f32 rate) {
  target -= *value;
  target *= rate;
  *value += target;
}

// FUNCTION: LEGOBATMAN 0x0051f8b0
extern "C" void PcInputSetMouseField(i32 value) {
  *(i32 *)((u8 *)g_inputRemap + 0x6354) = value;
}

// FUNCTION: LEGOBATMAN 0x0051f8d0
extern "C" void PcInputSetCapturedPort(i32 port) {
  *(i32 *)((u8 *)g_inputRemap + 0x6608) = port;
}

// from saga-pc nu2api/PCInput.cpp; captured_port at runtime offset 0x6608
// (PCInput.h)
// FUNCTION: LEGOBATMAN 0x0051f8f0
extern "C" i32 PcInputCapturedPort(void) {
  return *(i32 *)((u8 *)g_inputRemap + 0x6608);
}

// FUNCTION: LEGOBATMAN 0x0051f980
extern "C" i32 PcInput_PortIsKeyboard(i32 port) {
  return (u32)(port - 10) <= 3;
}

// FUNCTION: LEGOBATMAN 0x0051f9a0
extern "C" i32 PcInputIsMouseDevice(i32 port) {
  return port == 10 || port == 12;
}

// FUNCTION: LEGOBATMAN 0x0051f9c0
extern "C" i32 PcInputIsJoystickDevice(i32 port) { return (u32)port <= 9; }

// FUNCTION: LEGOBATMAN 0x0051f9d0
extern "C" i32 PcInput_PortIsUC(i32 port) { return (u32)port <= 3; }

struct PcBindView {
  u8 kind;
  u8 pad[3];
};
struct PcInputView {
  char pad0[0x4ea2];
  PcBindView dev[1];
};

// FUNCTION: LEGOBATMAN 0x0051f9e0
i32 PcInput_HashAuxiliaryBindings() {
  return ((PC_INPUT_RUNTIME_HASHVIEW *)g_inputRemap)->HashAuxiliaryBindings();
}

struct InstallConfigView {
  void InstallConfig(void *config, i32 port, i32 key, i32 auxiliary, i32 bank);
};

// FUNCTION: LEGOBATMAN 0x0051fa20
extern "C" void PcInputInstallConfig(void *config, i32 port, i32 key,
                                     i32 auxiliary, i32 bank) {
  ((InstallConfigView *)g_inputRemap)
      ->InstallConfig(config, port, key, auxiliary, bank);
}

struct StageCfgRuntime {
  PC_INPUT_CONFIG primary[64];
  void ExportConfig(i32 port, PC_INPUT_CONFIG *out, i32 a, i32 bank, i32 key);
  void PromoteConfig(PC_INPUT_CONFIG *arr, i32 count, PC_INPUT_CONFIG *entry);
};

// STUB: LEGOBATMAN 0x0051fa50
extern "C" void PcInputStageAuxiliaryConfig(i32 port, i32 bank, i32 key) {
  PC_INPUT_CONFIG config;
  StageCfgRuntime *runtime;
  (runtime = (StageCfgRuntime *)g_inputRemap)
      ->ExportConfig(port, &config, 1, bank, key);
  runtime->PromoteConfig(runtime->primary, 64, &config);
}

// FUNCTION: LEGOBATMAN 0x0051fac0
extern "C" i32 PcInputBindingPresent(i32 port, i32 action, i32 auxiliary,
                                     i32 bank) {
  if (auxiliary) {
    if (*(u8 *)((u8 *)g_inputRemap + (bank * 32 + action) * 4 + 0x6358))
      return 1;
    return 0;
  }
  if (*(u8 *)((u8 *)g_inputRemap + (port * 0x5f + action) * 4 + 0x4ea2))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051fb00
extern "C" PC_INPUT_CONFIG *PcInput_FindConfig(u8 mask, i32 port, i32 key) {
  return ((FindCfgRuntime *)g_inputRemap)->FindConfig(mask, port, key);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fb20
extern "C" i32 NuKeyGet(u32 *modifiers) {
  i32 scan_code;
  if (PcKeyQueueTail != PcKeyQueueHead) {
    scan_code = PcKeyQueueScanCodes[PcKeyQueueHead];
    if (modifiers != NULL) {
      *modifiers = PcKeyQueueModifiers[PcKeyQueueHead];
    }
    PcKeyQueueHead = PcKeyQueueHead + 1;
    return scan_code;
  }
  return -1;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fb80
extern "C" void NuKeyFlush(void) { PcKeyQueueHead = PcKeyQueueTail; }

// GLOBAL: LEGOBATMAN 0x009cfb50
extern u8 g_nuKeyboardPages[0x200];
// GLOBAL: LEGOBATMAN 0x009cff51
extern i8 g_nuKeyboardPageIndex;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fb90
extern "C" i32 QueueKeyPress(i32 scan_code, i32 modifiers) {
  if ((u8)(PcKeyQueueTail + 1) != PcKeyQueueHead) {
    PcKeyQueueScanCodes[PcKeyQueueTail] = (u8)scan_code;
    PcKeyQueueModifiers[PcKeyQueueTail] = (u8)modifiers;
    PcKeyQueueTail = PcKeyQueueTail + 1;
    return 1;
  }
  return 0;
}

extern i32 nu_keyboard_key_index;
extern i32 nu_keyboard_no_key_state;
extern f32 FmvOverlayTimer;
f32 NuTimeGetFrameTime(void);

// STUB: LEGOBATMAN 0x0051fbf0
extern u8 PcPressedScanCodes[256];

extern "C" void PcKeyDown(i32 scan_code) {
  PcPressedScanCodes[scan_code] = 1;
  i32 modifiers = 0;
  if (PcPressedScanCodes[42] || PcPressedScanCodes[54]) {
    modifiers = 1;
  }
  if (PcPressedScanCodes[29] || PcPressedScanCodes[157]) {
    modifiers |= 2;
  }
  if (PcPressedScanCodes[184]) {
    modifiers |= 4;
  }
  switch (scan_code) {
  case 0x1d:
  case 0x2a:
  case 0x36:
  case 0x38:
  case 0x9d:
  case 0xb8:
    return;
  }
  QueueKeyPress(scan_code, modifiers);
}

// FUNCTION: LEGOBATMAN 0x0051fd10
void Unk_0051fd10(void) {}

// FUNCTION: LEGOBATMAN 0x0051fd20
void Unk_0051fd20(void) {}

// FUNCTION: LEGOBATMAN 0x0051fd50
// from saga-pc nu2api/PCInput.cpp
extern "C" i32 PcKeyboardKeyAutoRepeat(i32 key) {
  if (nu_keyboard_key_index == 0 || key != nu_keyboard_key_index) {
    return 0;
  }
  if (nu_keyboard_no_key_state == 0) {
    FmvOverlayTimer = 0.5f;
    nu_keyboard_no_key_state = 1;
    return 1;
  }
  FmvOverlayTimer = FmvOverlayTimer - NuTimeGetFrameTime();
  if (FmvOverlayTimer <= 0.0f) {
    FmvOverlayTimer += 0.125;
    if (FmvOverlayTimer <= 0.0f) {
      FmvOverlayTimer = 0.0f;
    }
    return 1;
  }
  return 0;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fe00
extern "C" i32 NuKeyboard(i32 key) {
  return (i8)g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + key];
}

// from saga-pc nu2api/PCInput.cpp
class InputRemapClass;
extern InputRemapClass
    *g_inputRemap; // defined in pcsettingsmanager_unk.cpp, 0x009cfaf4

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fe20
i32 NuKeyboard_db(i32 key) {
  i32 page = g_nuKeyboardPageIndex;
  u8 current = g_nuKeyboardPages[(page << 8) + key];
  if (current != 0 &&
      (current ^ g_nuKeyboardPages[((page ^ 1) << 8) + key]) != 0) {
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x009d01a8
extern u8 PcPressedScanCodes[256];

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051ff50
extern "C" void PcKeyUp(i32 scan_code) { PcPressedScanCodes[scan_code] = 0; }

struct PC_INPUT_AVAILBIND {
  u8 kind;
  u8 pad1;
  i16 value;
};
struct PC_INPUT_RUNTIME_AVAILVIEW {
  char pad0[0x4e13];
  char blocked_keys[0x6358 - 0x4e13];
  PC_INPUT_AVAILBIND auxiliary_bindings[4][32];
  i32 auxiliary_ports[4];
  i32 BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value);
};

extern i32 g_PcInputValue_0094aa98;
// FUNCTION: LEGOBATMAN 0x0051ff60
extern "C" i32 PcInput_GetValue_0051ff60() { return g_PcInputValue_0094aa98; }

extern i32 g_PcInputValue_009cff64;

// FUNCTION: LEGOBATMAN 0x0051ff70
void PcInput_SetValue_0051ff70(i32 v) { g_PcInputValue_009cff64 = v; }

// FUNCTION: LEGOBATMAN 0x0051ff80
extern "C" i32 PcInput_GetValue_0051ff80() { return g_PcInputValue_009cff64; }

struct KNOWNJOYPADMAPPINGS;
extern "C" int sprintf(char *, const char *, ...);
extern "C" void *PcOpenPlatformFile(const char *name, const char *prefix,
                                    i32 use_user_folder, const char *mode);
i32 NuStrLen(const char *s);
extern "C" u32 fwrite(const void *, u32, u32, void *);
extern "C" int fclose(void *);
struct KNOWNJOYPADMAPPINGS {
  char name[0x5e];
  i16 version;
};

// FUNCTION: LEGOBATMAN 0x0051ffc0
void InputRemapClass::DebugSaveMappingAsText(char *dir,
                                             KNOWNJOYPADMAPPINGS *m) {
  char name[0x40];
  char path[0x400];
  char text[0x800];
  if (m->name[0] != 0) {
    void *f;
    FUN_0051cd40(m->name, name);
    sprintf(path, "%s%s_v%d.txt", dir, name, m->version);
    f = PcOpenPlatformFile(path, (const char *)0x851479, 0,
                           (const char *)0x864eb4);
    if (f != 0) {
      DebugGenMappingText(text, m);
      i32 len = NuStrLen(text);
      fwrite(text, len, 1, f);
      fclose(f);
    }
  }
}

// STUB: LEGOBATMAN 0x00520120
i32 PC_INPUT_RUNTIME_AVAILVIEW::BindingAvailable(i32 bank, i32 bank_count,
                                                 i32 kind, i32 value) {
  i32 port;
  const char *key;
  i32 blocked;
  const i8 *order;
  PC_INPUT_AVAILBIND *bindings;
  i32 other;
  i32 action;

  port = auxiliary_ports[bank];
  if (!(port >= 10 && port <= 13)) {
    return 1;
  }
  if (kind == 7) {
    key = blocked_keys;
    while ((blocked = *key++) != 0) {
      if (value == blocked) {
        return 0;
      }
    }
  }
  for (other = 0; other < bank_count; ++other) {
    port = auxiliary_ports[other];
    if (other != bank) {
      if (port != -1 && port >= 10 && port <= 13) {
        bindings = auxiliary_bindings[other];
        if (PcInputActionOrder[0] >= 0) {
          order = PcInputActionOrder;
          while ((action = *order++) >= 0) {
            if (value == bindings[action].value &&
                kind == bindings[action].kind) {
              return 0;
            }
          }
        } else {
          for (action = 0; action < 32; ++action) {
            if (value == bindings[action].value &&
                kind == bindings[action].kind) {
              return 0;
            }
          }
        }
      }
    }
  }
  return 1;
}

struct PC_INPUT_BANKBIND {
  u8 kind;
  u8 pad1;
  u16 value;
};
struct PC_INPUT_RUNTIME_BANKVIEW {
  char pad0[0x6358];
  PC_INPUT_BANKBIND auxiliary_bindings[4][32];
  i32 auxiliary_ports[4];
  void ClearOtherBankConflicts(i32 bank, i32 bank_count);
};

struct SelectCfgView {
  PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
  void InstallConfig(void *config, i32 port, i32 key, i32 auxiliary, i32 bank);
  i32 ResolveAuxiliaryConflicts(i32 bank, i32 bank_count);
  i32 SelectConfiguration(i32 port, i32 key, i32 auxiliary_index);
};
int NuPadUnk006d5df0(int i);

// FUNCTION: LEGOBATMAN 0x00520480
i32 SelectCfgView::SelectConfiguration(i32 port, i32 key, i32 auxiliary_index) {
  PC_INPUT_CONFIG *config = NULL;
  i32 search_key = key;
  for (i32 attempt = 0; attempt < 3; ++attempt) {
    config = FindConfig(3, port, search_key);
    if (config != NULL) {
      break;
    }
    if (++search_key == 3) {
      search_key = 0;
    }
  }
  InstallConfig(config, port, key, auxiliary_index >= 0, auxiliary_index);
  if (auxiliary_index >= 0 && (u32)(port - 10) <= 3) {
    i32 ports[4];
    for (i32 device = 0; device < 3; ++device) {
      ports[device] = NuPadUnk006d5df0(device);
    }
    if (ResolveAuxiliaryConflicts(auxiliary_index, 4)) {
      config = NULL;
    }
  }
  return config != NULL;
}

struct Unk00520530View {
  bool Fn(i32 a, i32 b);
};

// STUB: LEGOBATMAN 0x00520530
bool Unk00520530View::Fn(i32 a, i32 b) {
  char *base = (char *)this;
  i32 ports[4];
  i32 i;
  for (i = 0; i < 3; i++) {
    if (i != b) {
      int port = NuPadUnk006d5df0(i);
      ports[i] = port;
      if (port >= 0) {
        *(i32 *)(base + 0x6558 + i * 4) = port;
        NuMemCpy(base + 0x6358 + i * 0x80, base + 0x4ea2 + port * 0x17c, 0x80);
      }
    }
  }
  SelectCfgView *v = (SelectCfgView *)this;
  PC_INPUT_CONFIG *config;
  i32 bank = b;
  i32 key = bank;
  i32 port2 = a;
  for (i32 attempt = 0; attempt < 3; attempt++) {
    config = v->FindConfig(3, port2, key);
    if (config != NULL) {
      v->InstallConfig(config, port2, bank, 1, bank);
      return v->ResolveAuxiliaryConflicts(bank, 3) == 0;
    }
    if (++key == 3) {
      key = 0;
    }
  }
  return false;
}

// FUNCTION: LEGOBATMAN 0x00520610
void PC_INPUT_RUNTIME_BANKVIEW::ClearOtherBankConflicts(i32 bank,
                                                        i32 bank_count) {
  PC_INPUT_BANKBIND *source;
  PC_INPUT_BANKBIND *target;
  i32 port;
  i32 other;
  i32 action;

  port = auxiliary_ports[bank];
  if (port < 10 || port > 13) {
    return;
  }
  source = auxiliary_bindings[bank];
  for (other = 0; other < bank_count; ++other) {
    if (other != bank) {
      port = auxiliary_ports[other];
      if (port >= 10 && port <= 13) {
        target = auxiliary_bindings[other];
        for (action = 0; action < 32; ++action) {
          if (source[action].value == target[action].value &&
              source[action].kind == target[action].kind) {
            target[action].value = 0;
            target[action].kind = 0;
          }
        }
      }
    }
  }
}

struct ShutCom;
struct ShutComVt {
  char p0[8];
  void(__stdcall *release)(ShutCom *);
  char p1[0x20 - 0xc];
  void(__stdcall *unacquire)(ShutCom *);
};
struct ShutCom {
  ShutComVt *methods;
};
struct ShutDevice {
  i32 kind;
  ShutCom *device;
  char p[0x2d - 8];
  u8 capabilities_valid;
  char p2[0x17c - 0x2e];
};
struct ShutRuntime {
  char p0[0x4e34];
  ShutDevice devices[14];
  char p1[0x67e4 - 0x4e34 - 14 * 0x17c];
  i32 shutdown_state;
};
extern ShutRuntime *g_shutRuntime; // 0x009cfaf4

extern u8 g_unk009cfb00[];

struct Unk00521550Obj {
  char p0[0x4e12];
  u8 b4e12;
  char p1[0x631c - 0x4e13];
  f32 f631c;
  char p2[0x6334 - 0x6320];
  u8 b6334;
  u8 b6335;
  u8 b6336;
  u32 Fn(i32 a, u32 b);
};

extern Unk009d0888Obj g_unk009d0888;
struct Unk00520b40Obj {
  char p0[0x4e10];
  u8 b4e10;
  char p1[0x68b0 - 0x4e11];
  i32 i68b0;
  i32 Poll();
};

// FUNCTION: LEGOBATMAN 0x00520b40
i32 Unk00520b40Obj::Poll() {
  if (!b4e10) {
    b4e10 = 1;
    i68b0 = g_unk009d0888.Fn51eb90();
  }
  return 1;
}

// Full PC_INPUT_RUNTIME view (saga-pc nu2api/PCInput.h; LB1 offsets confirmed
// against the disassembly of the members below). Kept in its own namespace
// because the file's older partial views reuse the same names.
namespace pcfull {

struct PC_INPUT_SAMPLE {
  u8 analog[8];
  u32 buttons;
};

struct PC_INPUT_RAW_SAMPLE {
  i16 axes[32];
  u8 buttons[132];
};

struct PC_INPUT_CAPTURE {
  i8 kind[3];
  u8 unknown_03;
  i16 value[3];
};

struct PC_INPUT_MOUSE_RUNTIME {
  i16 current[3];
  i16 previous[3];
  f32 accumulated[3];
  f32 delta[3];
  f32 smoothed[3];
  f32 position[2];
  u8 buttons[16];
  u8 clear_end;
  u8 port_activity[14];
  u8 unknown_57;
  i32 custom_bindings_active;
};

#pragma pack(push, 2)
struct PC_INPUT_CONFIG {
  char name[64];
  u32 product_id;
  union {
    u8 unknown_44[0x16];
    struct {
      u32 guid_data2;
      u32 guid_data3;
      u8 guid_data4[8];
      i16 button_count;
      i16 pov_count;
      i16 axis_count;
    };
  };
  i16 deadzone;
  i16 alternate_deadzone;
  i16 key;
  u8 unknown_60[4];
  union {
    struct {
      u8 axes[4][3];
      u8 axis_bindings[4][3];
    };
    u8 all_axes[8][3];
  };
  u8 buttons[16][2];
};
#pragma pack(pop)

struct PC_INPUT_COMMAND {
  i8 active;
  i8 axis;
  i8 button;
  u8 unknown_03;
  u16 value;
};

struct PC_INPUT_BINDING {
  u8 kind;
  u8 unknown_01;
  i16 value;
};

#define PC_BINDING_NONE 0
#define PC_BINDING_JOYSTICK_BUTTON 1
#define PC_BINDING_JOYSTICK_AXIS 2
#define PC_BINDING_JOYSTICK_AXIS_REVERSED 3
#define PC_BINDING_MOUSE_BUTTON 4
#define PC_BINDING_MOUSE_AXIS 5
#define PC_BINDING_MOUSE_AXIS_REVERSED 6
#define PC_BINDING_KEY 7
#define PC_INPUT_DEVICE_NONE 0
#define PC_INPUT_DEVICE_KEYBOARD_MOUSE1 1
#define PC_INPUT_DEVICE_KEYBOARD_MOUSE2 2
#define PC_INPUT_DEVICE_KEYBOARD1 3
#define PC_INPUT_DEVICE_KEYBOARD2 4
#define PC_INPUT_DEVICE_DIRECTINPUT 5
#define PC_INPUT_DEVICE_XINPUT 6

struct PC_INPUT_DEVICE {
  i32 kind;
  void *device;
  GUID product;
  i16 button_count;
  i8 axis_count;
  i8 pov_count;
  u8 deadzone;
  u8 alternate_deadzone;
  u8 unknown_1e[2];
  i32 left_trigger;
  i32 right_trigger;
  u8 action_keys_active;
  u8 back_pressed;
  u8 config_dirty;
  u8 config_installed;
  u8 config_present;
  u8 capabilities_valid;
  char name[64];
  PC_INPUT_BINDING bindings[32];
  struct {
    u16 first;
    u16 second;
  } reset_pairs[32];
  u8 unknown_16e[2];
  PC_INPUT_SAMPLE sample;
};

struct KbOwner {
  char pad0[0xc];
  i32 device_count;
  char pad0b[0x24 - 0x10];
  void *device;
  i32 poll_status;
  i32 key_count;
  void *factory;
  i32 mouse_axes;
  i32 mouse_buttons;
};

struct PC_XINPUT_GAMEPAD {
  u16 buttons;
  u8 left_trigger;
  u8 right_trigger;
  i16 thumb_lx;
  i16 thumb_ly;
  i16 thumb_rx;
  i16 thumb_ry;
};

struct PC_XINPUT_STATE {
  u32 packet_number;
  PC_XINPUT_GAMEPAD gamepad;
};

struct PC_XINPUT_CAPABILITIES {
  u8 type;
  u8 subtype;
  u16 flags;
  PC_XINPUT_GAMEPAD gamepad;
  u16 motor_left;
  u16 motor_right;
};

struct PC_DI_JOYSTICK_STATE {
  i32 axes[8];
  i32 pov[4];
  u8 buttons[128];
  i32 extended_axes[24];
};

struct PC_INPUT_RUNTIME {
  PC_INPUT_CONFIG primary[64];
  PC_INPUT_CONFIG secondary[64];
  i32 pending_binding;
  u32 read_mask;
  u32 action_mask;
  u32 completed_mask;
  u8 keyboard_polled;
  u8 mouse_polled;
  u8 suppress_key_1;
  char blocked_keys[33];
  PC_INPUT_DEVICE devices[14];
  PC_INPUT_MOUSE_RUNTIME mouse;
  PC_INPUT_BINDING auxiliary_bindings[4][32];
  i32 auxiliary_ports[4];
  i32 axis_threshold;
  i32 motion_threshold;
  f32 ramp_seconds;
  u8 capture_available;
  u8 unknown_6575;
  PC_INPUT_CAPTURE staged_capture[14];
  u8 unknown_6602[2];
  i32 preferred_key;
  i32 captured_port;
  PC_INPUT_CAPTURE captures[14];
  u8 unknown_6698[0x82];
  u8 first_mouse;
  u8 unknown_671b;
  PC_INPUT_RAW_SAMPLE raw_sample;
  i8 keyboard_ui_override;
  u8 mouse_ui_override;
  u8 unknown_67e2[2];
  i32 shutdown_state;
  i32 replay_frame;
  i32 replay_length;
  PC_INPUT_COMMAND commands[32];
  u8 *keyboard_state;

  i32 UpdateMouse();
  i32 ResolveAuxiliaryConflicts(i32 auxiliary_index, i32 bank_count);
  void FormatConfigText(char *destination, PC_INPUT_CONFIG *config);
  void InitKeyboardProfiles();
  void InstallConfig(PC_INPUT_CONFIG *config, i32 port, i32 key, i32 auxiliary,
                     i32 auxiliary_port);
  void ExportConfig(i32 port, PC_INPUT_CONFIG *config, i32 auxiliary, i32 bank,
                    i32 key);
  void CaptureBinding(i32 port);
  void ApplyMouseAxis(PC_INPUT_SAMPLE *sample);
  i32 TranslateBindings(i32 port, PC_INPUT_SAMPLE *out, i32 valid,
                        PC_INPUT_RAW_SAMPLE *raw,
                        PC_INPUT_MOUSE_RUNTIME *motion, u8 **keys);
  i32 SampleDevice(i32 port, PC_INPUT_RAW_SAMPLE *sample);
};

} // namespace pcfull

// GLOBAL: LEGOBATMAN 0x009cfb20
f32 PcInputAspectRatio(void);
static u32 mbuttons = 0;
// GLOBAL: LEGOBATMAN 0x009cfb4c
static u32 PcMousePressedMask = 0;
// GLOBAL: LEGOBATMAN 0x0094ba00
extern const char *PcInputBindingKindNames[14];
// GLOBAL: LEGOBATMAN 0x0094ba38
extern u8 PcInputPovBits[];
extern "C" i32 __stdcall XInputGetState(u32 port, void *state);
// GLOBAL: LEGOBATMAN 0x009d0888
extern pcfull::KbOwner nu_keyboard_owner;

// GLOBAL: LEGOBATMAN 0x009cfaec
extern u8 PcMouseAxisModes[8];
// GLOBAL: LEGOBATMAN 0x009cff68
extern f32 PcMouseAxisIdle[3];
// GLOBAL: LEGOBATMAN 0x009cff9c
static i32 PcMouseCurrentAngle;
// GLOBAL: LEGOBATMAN 0x009cffa0
static i32 PcMouseTargetAngle;
// GLOBAL: LEGOBATMAN 0x009cffa4
static f32 PcMouseRadius;
// GLOBAL: LEGOBATMAN 0x009d02ac
static f32 PcMouseInterpolation;
i32 NuAtan2D(f32 dx, f32 dy);
f32 NuPowCached(f32 x, f32 y);
// FUNCTION: LEGOBATMAN 0x00520b70
i32 pcfull::PC_INPUT_RUNTIME::UpdateMouse() {
  if (!(nu_keyboard_device_flags & 1) && !mouse_polled) {
    i32 button_count =
        nu_keyboard_owner.mouse_axes && nu_keyboard_owner.mouse_buttons
            ? nu_keyboard_owner.mouse_buttons
            : 0;
    mouse_polled = 1;
    const PC_DI_MOUSE_STATE *state =
        ((::NuKeyboardOwner *)&nu_keyboard_owner)->PollMouse();
    mouse.previous[0] = mouse.current[0];
    mouse.previous[1] = mouse.current[1];
    mouse.previous[2] = mouse.current[2];
    if (state != NULL) {
      f32 multiplier = (f32)devices[10].alternate_deadzone * 2.0f;
      multiplier *= multiplier;
      mouse.current[0] = state->axes[0];
      mouse.current[1] = state->axes[1];
      mouse.current[2] = state->axes[2];
      if (first_mouse) {
        first_mouse = 0;
        mouse.accumulated[0] = 0;
        mouse.previous[0] = mouse.current[0];
        mouse.accumulated[1] = 0;
        mouse.previous[1] = mouse.current[1];
        mouse.accumulated[2] = 0;
        mouse.previous[2] = mouse.current[2];
        mouse.position[0] = 0.5f;
        mouse.position[1] = 0.5f;
      }
      f32 change = mouse.current[0] - mouse.previous[0];
      if (change > 32767.0) {
        change -= 65536.0;
      }
      if (change < -32768.0f) {
        change += 65536.0;
      }
      mouse.delta[0] = multiplier * change;
      change = mouse.current[1] - mouse.previous[1];
      if (change > 32767.0) {
        change -= 65536.0;
      }
      if (change < -32768.0f) {
        change += 65536.0;
      }
      mouse.delta[1] = multiplier * change;
      change = mouse.current[2] - mouse.previous[2];
      if (change > 32767.0) {
        change -= 65536.0;
      }
      if (change < -32768.0f) {
        change += 65536.0;
      }
      mouse.delta[2] = change;
      mouse.accumulated[0] += mouse.delta[0] * 0.00390625;
      mouse.accumulated[1] += mouse.delta[1] * 0.00390625;
      mouse.accumulated[2] += mouse.delta[2];
      f32 reciprocal = 1.0f / PcInputAspectRatio();
      mouse.position[0] += mouse.delta[0] * reciprocal * 7.62939453125e-6;
      mouse.position[1] += mouse.delta[1] * 7.62939453125e-6;
      if (mouse.position[0] < 0.0f) {
        mouse.position[0] = 0.0f;
      } else if (mouse.position[0] > 1.0f) {
        mouse.position[0] = 1.0f;
      }
      if (mouse.position[1] < 0.0f) {
        mouse.position[1] = 0.0f;
      } else if (mouse.position[1] > 1.0f) {
        mouse.position[1] = 1.0f;
      }
      u32 previous = mbuttons;
      mbuttons = 0;
      for (i32 button = 0; button < button_count; ++button) {
        if (mouse.buttons[button]) {
          mbuttons |= 1u << button;
        }
      }
      PcMousePressedMask = (mbuttons ^ previous) & mbuttons;
      memset(mouse.buttons, 0, 8);
      NuMemCpy(mouse.buttons, state->buttons, button_count);
      return 1;
    }
    memset(mouse.buttons, 0, sizeof(mouse.buttons));
    mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] =
        mouse.delta[0] = mouse.delta[1] = mouse.delta[2] = 0.0f;
    mouse.previous[0] = mouse.current[0];
    mouse.previous[1] = mouse.current[1];
    mouse.previous[2] = mouse.current[2];
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00521550
u32 Unk00521550Obj::Fn(i32 a, u32 b) {
  u32 r;
  i32 p;
  if ((u32)(a - 10) > 3) {
    r = b;
  } else {
    r = 0;
  }
  p = g_nuKeyboardPageIndex << 8;
  if (g_unk009cfb00[p + 0x6c])
    r |= 0x40;
  if (b6334)
    r |= 0x40;
  if (g_unk009cfb00[p + 0xec])
    r |= 0x40;
  if (g_unk009cfb00[p + 0x89])
    r |= 0x40;
  if (b6336)
    r |= 0x40;
  if (!b4e12) {
    if ((u32)(a - 10) <= 3)
      r &= ~0x800;
    if (g_unk009cfb00[p + 0x51])
      r |= 0x20;
  }
  if (g_unk009cfb00[p + 0x5e])
    r |= 0x20;
  if (b6335)
    r |= 0x20;
  if (g_unk009cfb00[p + 0x8b])
    r |= 0x80;
  if (g_unk009cfb00[p + 0x8c])
    r |= 0x10;
  if (g_unk009cfb00[p + 0x11d])
    r |= 0x2000;
  if (g_unk009cfb00[p + 0x11b])
    r |= 0x8000;
  if (g_unk009cfb00[p + 0x120])
    r |= 0x4000;
  if (f631c < 0.0f)
    r |= 0x4000;
  if (g_unk009cfb00[p + 0x118])
    r |= 0x1000;
  if (f631c > 0.0f)
    r |= 0x1000;
  return r;
}

struct SvcCaptureView {
  char p0[0x4e04];
  u32 read_mask;
  u32 action_mask;
  char p1[0x4e10 - 0x4e0c];
  u8 keyboard_polled;
  char p2[0x671c - 0x4e11];
  char raw_sample[0x68b0 - 0x671c];
  i32 keyboard_state;
  void UpdateMouse();
  i32 SampleDevice(i32 port, void *sample);
  void CaptureBinding(i32 port);
  void ServicePendingCapture();
};

// FUNCTION: LEGOBATMAN 0x00521940
void SvcCaptureView::ServicePendingCapture() {
  if (action_mask == 0) {
    return;
  }
  if (!keyboard_polled) {
    keyboard_polled = 1;
    keyboard_state = g_unk009d0888.Fn51eb90();
  }
  UpdateMouse();
  for (i32 port = 0; port < 14; ++port) {
    if (!(action_mask & (1u << port))) {
      u32 mask = 1u << port;
      read_mask |= mask;
      action_mask &= ~mask;
      i32 valid = SampleDevice(port, raw_sample);
      if (valid || (u32)(port - 10) <= 3) {
        CaptureBinding(port);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522220
void NuKeyboardOwner::Shutdown() {
  if ((ShutRuntime *)g_inputRemap == NULL) {
    return;
  }
  ShutDevice *devices = ((ShutRuntime *)g_inputRemap)->devices;
  if (keyboard != NULL) {
    keyboard->methods->unacquire(keyboard);
    if (keyboard != NULL) {
      keyboard->methods->release(keyboard);
      keyboard = NULL;
    }
  }
  for (u16 index = 10; index < 14; ++index) {
    devices[index].device = NULL;
  }
  for (i32 index = 4; index < 14; ++index) {
    if (devices[index].device != NULL) {
      devices[index].device->methods->unacquire(devices[index].device);
      if (devices[index].device != NULL) {
        devices[index].device->methods->release(devices[index].device);
        devices[index].device = NULL;
      }
    }
    devices[index].kind = 0;
    devices[index].capabilities_valid = 0;
  }
  if (mouse != NULL) {
    mouse->methods->unacquire(mouse);
    mouse->methods->release(mouse);
    mouse = NULL;
  }
  if (factory != NULL) {
    factory->methods->release(factory);
    factory = NULL;
  }
  ShutRuntime *released = (ShutRuntime *)g_inputRemap;
  if (released != NULL) {
    released->shutdown_state = 0;
    ::operator delete(released);
  }
}

struct Unk522300Entry {
  i8 b0, b1, b2, pad3;
  i16 s0, s1, s2;
};
struct Unk522300View {
  char pad0[0x4e08];
  i32 f4e08;
  char pad4e0c[0x6345 - 0x4e0c];
  u8 skip[14];
  char pad6353[0x6576 - 0x6353];
  Unk522300Entry e[14];
};

// STUB: LEGOBATMAN 0x00522300
i32 Unk_00522300(u32 mask, u8 flags, i32 *out1, i32 *out2, i32 check) {
  Unk522300View *r = (Unk522300View *)g_inputRemap;
  r->f4e08 = -1;
  for (i32 i = 0; i < 14; i++) {
    if (check != 0 && r->skip[i] != 0)
      continue;
    if (mask & (1 << i))
      continue;
    i32 v;
    i32 w;
    if ((u32)(i - 10) <= 3) {
      if ((flags & 0x10) && r->e[i].b0) {
        v = r->e[i].b0;
        w = r->e[i].s0;
      } else if ((flags & 8) && r->e[i].b1) {
        v = r->e[i].b1;
        w = r->e[i].s1;
      } else if ((flags & 4) && r->e[i].b2) {
        v = r->e[i].b2;
        w = r->e[i].s2;
      } else
        continue;
    } else {
      if ((flags & 2) && r->e[i].b0) {
        v = r->e[i].b0;
        w = r->e[i].s0;
      } else if ((flags & 1) && r->e[i].b2) {
        v = r->e[i].b2;
        w = r->e[i].s2;
      } else
        continue;
    }
    if (v == 0)
      return -1;
    if (out1)
      *out1 = v;
    if (out2)
      *out2 = w;
    return i;
  }
  return -1;
}

struct Fwd521f40View {
  void Fn(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f, i32 g, i32 h);
};

// FUNCTION: LEGOBATMAN 0x005223f0
void PcInputForward521f40(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f, i32 g,
                          i32 h) {
  ((Fwd521f40View *)g_inputRemap)->Fn(a, b, c, d, e, f, g, h);
}

// FUNCTION: LEGOBATMAN 0x00522520
extern "C" void NuKeyboardRead(void) {
  ((Unk00520b40Obj *)g_inputRemap)->Poll();
}

// FUNCTION: LEGOBATMAN 0x00522550
extern "C" i32 NuPadGetDeadzoneByPortPS(i32 port) {
  if ((u32)(port - 10) <= 3) {
    return 0;
  }
  // g_inputRemap points at the PC_INPUT_RUNTIME (saga-pc nu2api/PCInput.h):
  // devices[14] at 0x4e34, stride 0x17c, deadzone (u8) at 0x1c => 0x4e50.
  return ((u8 *)g_inputRemap)[(u32)port * 0x17c + 0x4e50];
}

struct PadMotorView {
  char pad[0x20];
  i32 left_trigger;
  i16 right_trigger;
};
struct XVIB {
  u16 left;
  u16 right;
};
extern "C" u32 __stdcall XInputSetState(u32 user, XVIB *vibration);

// FUNCTION: LEGOBATMAN 0x00522610
extern "C" void NuPadSetMotorsPS(i32 port, i32 motor0, i32 motor1) {
  PadMotorView *device =
      (PadMotorView *)((u8 *)g_inputRemap + 0x4e34) + 0 * port;
  device = (PadMotorView *)((u8 *)g_inputRemap + (u32)port * 0x17c + 0x4e34);
  if (port >= 0 && port < 4) {
    XVIB vibration;
    vibration.left = device->left_trigger * motor1 / 256;
    if (motor0 != 0) {
      motor0 = 1;
    }
    vibration.right = device->right_trigger * motor0;
    XInputSetState(port, &vibration);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x00522670
extern "C" i32 PcInputPlayerOnPadPort(i32 player) {
  i32 port = NuPadGetPort(player);
  return port >= 0 && port <= 3;
}

// FUNCTION: LEGOBATMAN 0x0051f900
extern "C" void PcInput_DisableAllKeyboards(void) {
  u8 *keyboard = (u8 *)g_inputRemap + 0x5d34;
  for (i32 i = 4; i != 0; i--) {
    *keyboard = 0;
    keyboard += 0x17c;
  }
}

// FUNCTION: LEGOBATMAN 0x0051f920
extern "C" void PcInputSetBlockedKeys(const char *keys) {
  char *blocked = (char *)g_inputRemap + 0x4e13;
  *blocked = 0;
  if (keys != NULL) {
    NuStrCpy(blocked, keys);
  }
}

// FUNCTION: LEGOBATMAN 0x0051f9f0
extern "C" i32 PcInputMixConfigurationHash(i32 a, i32 b) {
  return ((a & 0x80000000 ? a * 2 + 1 : a * 2) ^ b) ^ 0x12345678;
}

// FUNCTION: LEGOBATMAN 0x00522580
extern "C" i32 PcInputAlternateDeadzone(i32 port) {
  if ((u32)(port - 10) > 3) {
    return 0;
  }
  return ((u8 *)g_inputRemap)[(u32)port * 0x17c + 0x4e51];
}

// GLOBAL: LEGOBATMAN 0x009cff60
extern i32 g_unk009cff60;

// STUB: LEGOBATMAN 0x0051f370
extern "C" void TextInputSetKeyboardOverride(i32 value) {
  i8 *slot = (i8 *)g_inputRemap + 0x67e0;
  i32 previous = *slot;
  if (value != previous) {
    *slot = (i8)value;
    g_unk009cff60 = 6;
  }
}

// FUNCTION: LEGOBATMAN 0x005226d0
extern "C" void FUN_005226d0(i32 bank, i32 bank_count) {
  ((PC_INPUT_RUNTIME_BANKVIEW *)g_inputRemap)
      ->ClearOtherBankConflicts(bank, bank_count);
}

// FUNCTION: LEGOBATMAN 0x005226f0
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot) {
  if (port < 10) {
    return port;
  }
  if (port >= 14) {
    return port;
  }
  if (slot != *(i32 *)((u8 *)g_inputRemap + 0x6608)) {
    port++;
  }
  if (slot >= 0) {
    port += slot * 2;
  }
  return port;
}

struct PC_INPUT_BINDING {
  u8 kind;
  u8 pad;
  i16 value;
};

struct PC_INPUT_DEVICE { // size 0x17c
  u8 pad[0x1c];
  u8 deadzone;
  u8 alternate_deadzone;
  u8 pad2[0x6e - 0x1e];
  PC_INPUT_BINDING bindings[32];
  u8 pad3[0x17c - 0xee];
};

static inline PC_INPUT_DEVICE *PcInputDevice(i32 port) {
  return (PC_INPUT_DEVICE *)((u8 *)g_inputRemap + 0x4e34) + port;
}

// FUNCTION: LEGOBATMAN 0x005225b0
extern "C" void PcInputSetDeadzone(i32 port, i32 value) {
  PC_INPUT_DEVICE *device = PcInputDevice(port);
  if ((u32)(port - 10) > 3) {
    device->deadzone = value;
  } else {
    device->deadzone = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005225e0
extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value) {
  PC_INPUT_DEVICE *device = PcInputDevice(port);
  if ((u32)(port - 10) <= 3) {
    device->alternate_deadzone = value;
  } else {
    device->alternate_deadzone = 0;
  }
}

struct PC_INPUT_RECORD { // size 0x6
  u8 state;
  i8 key_a;
  i8 key_b;
  u8 pad;
  u16 value;
};

struct PC_INPUT_RUNTIME {
  u8 pad0[0x4e34];
  PC_INPUT_DEVICE devices[3];
  u8 pad[0x67e4 - 0x4e34 - 3 * 0x17c];
  i32 record_count;
  u8 pad2[8];
  PC_INPUT_RECORD records[32];
  void ResetInputRecords();
  void AddInputRecord(i32 a, i32 b, i32 c, i32 d);
  void InitializeDefaultRecords();
  i32 HasBinding(i32 port, i32 kind, i32 value);
};

// FUNCTION: LEGOBATMAN 0x0051e1e0
i32 PC_INPUT_RUNTIME::HasBinding(i32 port, i32 kind, i32 value) {
  for (i32 action = 0; action < 32; ++action) {
    if (devices[port].bindings[action].kind == kind &&
        devices[port].bindings[action].value == value) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051df90
void PC_INPUT_RUNTIME::ResetInputRecords() {
  for (i32 i = 0; i < 32; i++) {
    records[i].state = 0;
    records[i].key_b = -1;
    records[i].key_a = -1;
    records[i].value = 0;
  }
  record_count = 0;
}

struct NuKbRecView {
  u8 active;
  char pad[0x17b];
};
struct NuKeyboardActionState {
  char pad0[0x4e5c];
  NuKbRecView records[14];
  char pad1[0x6608 - 0x4e5c - 14 * 0x17c];
  i32 fallback_action;
};
// STUB: LEGOBATMAN 0x00522720
void PcInput_EnableKeyboards(const i16 *keys, i32 count) {
  i32 recognized;
  i32 i;
  NuKeyboardActionState *state;

  recognized = 0;
  state = (NuKeyboardActionState *)g_inputRemap;
  for (i = 0; i < count; ++i) {
    i32 key;
    key = keys[i];
    if ((u32)(key - 10) <= 3) {
      recognized = 1;
      state->records[key].active = recognized;
    }
  }
  if (!recognized) {
    i32 key = 10;
    if (state->fallback_action != 0) {
      key = 11;
    }
    state->records[key].active = 1;
  }
}

struct RsCom;
struct RsVt {
  char p0[8];
  void(__stdcall *release)(RsCom *);
  char p1[0x10 - 0xc];
  void(__stdcall *enum_devices)(RsCom *, u32, void *, void *, u32);
  char p2[0x20 - 0x14];
  void(__stdcall *unacquire)(RsCom *);
};
struct RsCom {
  RsVt *methods;
};
struct RsDevice {
  i32 kind;
  RsCom *device;
  char p[0x2a - 8];
  u8 config_dirty;
  char p3[2];
  u8 capabilities_valid;
  char p2[0x17c - 0x2e];
};
struct RsRuntime {
  char p0[0x4e34];
  RsDevice devices[14];
};
struct RsRuntimeFn {
  void InitXInputCaps(const XICapsView *caps, XIRecordView *record);
};
struct RsOwner {
  char p0[0xc];
  i32 device_count;
  char p1[0x30 - 0x10];
  RsCom *factory;
  void RescanDevices();
};
extern "C" i32 __stdcall XInputGetCapabilities(u32 port, u32 flags, void *caps);
struct DiInstance;
extern i32 __stdcall InputEnumDevices(const DiInstance *instance, void *unused);
// GLOBAL: LEGOBATMAN 0x009cff8c
extern i32 PcXInputDeviceCount;
extern RsCom *g_nuKeyboardDevice;

void PC_INPUT_RUNTIME::AddInputRecord(i32 a, i32 b, i32 c, i32 d) {
  if (record_count < 32) {
    ((PC_INPUT_RUNTIME_CMDVIEW *)this)
        ->InsertInputRecord(record_count, a, b, c, d);
    record_count++;
  }
}

// FUNCTION: LEGOBATMAN 0x005227b0
void PcInput_Call520530(i32 a, i32 b) {
  ((Unk00520530View *)g_inputRemap)->Fn(a, b);
}

struct Unk00520480View {
  void SelectConfiguration(i32 a, i32 b, i32 c);
};

// FUNCTION: LEGOBATMAN 0x00522790
void PcInput_SelectConfiguration(i32 a, i32 b, i32 c) {
  ((Unk00520480View *)g_inputRemap)->SelectConfiguration(a, b, c);
}

// FUNCTION: LEGOBATMAN 0x005227d0
i32 PcInput_BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value) {
  return ((PC_INPUT_RUNTIME_AVAILVIEW *)g_inputRemap)
      ->BindingAvailable(bank, bank_count, kind, value);
}

struct EndFrameView {
  char p0[0x4e04];
  i32 i4e04;
  char p1[0x4e10 - 0x4e08];
  u8 b4e10;
  u8 b4e11;
  char p2[0x6574 - 0x4e12];
  u8 b6574;
  void ServicePendingCapture();
  void AdvanceCaptureRecords();
};
// STUB: LEGOBATMAN 0x005227f0
extern "C" void PcInputEndFrame(void) {
  EndFrameView *a = (EndFrameView *)g_inputRemap;
  EndFrameView *s = a;
  a->ServicePendingCapture();
  s->AdvanceCaptureRecords();
  s->i4e04 = 0;
  s->b4e10 = 0;
  s->b4e11 = 0;
  s->b6574 = 0;
}

struct Unk00520220View {
  void Fn(i32 a, i32 b);
};

// FUNCTION: LEGOBATMAN 0x00522830
void PcInput_Call520220(i32 a, i32 b) {
  ((Unk00520220View *)g_inputRemap)->Fn(a, b);
}

struct Fwd5219d0View {
  i32 Fn(i32 a, i32 b, char *c, i32 d, i32 e, i32 f, i32 g, char *h);
};

// FUNCTION: LEGOBATMAN 0x00522850
i32 PcInputForward5219d0(i32 a, i32 b, char *c, i32 d, i32 e, i32 f, i32 g,
                         char *h) {
  return ((Fwd5219d0View *)g_inputRemap)->Fn(a, b, c, d, e, f, g, h);
}

// FUNCTION: LEGOBATMAN 0x00522890
void PC_INPUT_RUNTIME::InitializeDefaultRecords() {
  ResetInputRecords();
  AddInputRecord(1, 0, -1, 0);
  AddInputRecord(2, 0, -1, 0);
  AddInputRecord(1, 1, -1, 0);
  AddInputRecord(2, 1, -1, 0);
  AddInputRecord(1, 2, -1, 0);
  AddInputRecord(2, 2, -1, 0);
  AddInputRecord(1, 3, -1, 0);
  AddInputRecord(2, 3, -1, 0);
  AddInputRecord(3, -1, 12, 0);
  AddInputRecord(3, -1, 13, 0);
  AddInputRecord(3, -1, 14, 0);
  AddInputRecord(3, -1, 15, 0);
  AddInputRecord(3, -1, 4, 0);
  AddInputRecord(3, -1, 5, 0);
  AddInputRecord(3, -1, 6, 0);
  AddInputRecord(3, -1, 7, 0);
  AddInputRecord(2, 4, 2, 0);
  AddInputRecord(2, 5, 0, 0);
  AddInputRecord(2, 6, 3, 0);
  AddInputRecord(2, 7, 1, 0);
  AddInputRecord(3, -1, 9, 0);
  AddInputRecord(3, -1, 10, 0);
  AddInputRecord(3, -1, 8, 0);
  AddInputRecord(3, -1, 11, 0);
}

struct BindCfgView {
  char pad[0x6604];
  i32 preferred_key;
  PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
  void InstallConfig(void *config, i32 port, i32 key, i32 auxiliary, i32 bank);
  void BindPreferredConfig(i32 mask, i32 port);
};

extern "C" char *PcGetUserFolder(const char *unused_company,
                                 const char *unused_game);
extern i32 g_unk0094d3a8, g_unk0094d3ac;
extern "C" int sprintf(char *, const char *, ...);

struct Unk522d00View {
  void FUN_00522be0(Unk522d00View *self, i32 n, char *buf);
  void FUN_00522d00();
};

extern u8 g_unk0094c048;
extern u8 g_unk009cff50;

// STUB: LEGOBATMAN 0x00522be0
void Unk522d00View::FUN_00522be0(Unk522d00View *self, i32 n, char *buf) {
  char path[0x400];
  void *f;
  i32 i;
  if (g_unk0094c048 == 0) {
    NuStrCpy(path, buf);
    NuStrCat(path, "Mappings.dat");
    f = PcOpenPlatformFile(path, (const char *)0x851479, 0, "wb");
    if (f != 0) {
      i = 0x4d415056;
      fwrite(&i, 4, 1, f);
      i = 0x13;
      fwrite(&i, 4, 1, f);
      fwrite(self, n * 0x9c, 1, f);
      fclose(f);
    }
    for (i = 0; i < n; i++) {
      KNOWNJOYPADMAPPINGS *m = (KNOWNJOYPADMAPPINGS *)((char *)self + i * 0x9c);
      if (m->name[0] != 0 && g_unk009cff50 != 0) {
        ((InputRemapClass *)this)->DebugSaveMappingAsText(buf, m);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522d00
void Unk522d00View::FUN_00522d00() {
  char buf[0x400];
  sprintf(buf, "%s\\%s\\%s\\",
          PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
  FUN_00522be0(this, 0x40, buf);
}

// FUNCTION: LEGOBATMAN 0x00522d70
void BindCfgView::BindPreferredConfig(i32 mask, i32 port) {
  PC_INPUT_CONFIG *config = FindConfig((u8)mask, port, preferred_key);
  if (!config) {
    config = FindConfig((u8)mask, port, -1);
  }
  if (config) {
    InstallConfig(config, port, config->key, 0, 0);
  }
}

// STUB: LEGOBATMAN 0x005233f0
void RsOwner::RescanDevices() {
  RsDevice *devices = ((RsRuntime *)g_inputRemap)->devices;
  RsRuntime *runtime = (RsRuntime *)g_inputRemap;
  device_count = 0;
  PcXInputDeviceCount = 0;
  for (i32 port = 0; port < 4; ++port) {
    u32 caps[5];
    RsDevice *record = &devices[port];
    if (XInputGetCapabilities(port, 1, caps) == 0) {
      record->capabilities_valid = 1;
      ((RsRuntimeFn *)runtime)
          ->InitXInputCaps((XICapsView *)caps, (XIRecordView *)record);
      record->config_dirty = 1;
      ++device_count;
    } else {
      record->kind = 0;
      record->capabilities_valid = 0;
      record->device = NULL;
    }
  }
  for (i32 port = 4; port < 10; ++port) {
    RsDevice *record = &devices[port];
    if (record->device != NULL) {
      record->device->methods->unacquire(record->device);
      if (record->device != NULL) {
        record->device->methods->release(record->device);
        record->device = NULL;
      }
    }
    record->kind = 0;
    record->capabilities_valid = 0;
  }
  if (g_nuKeyboardDevice != NULL) {
    g_nuKeyboardDevice->methods->unacquire(g_nuKeyboardDevice);
    if (g_nuKeyboardDevice != NULL) {
      g_nuKeyboardDevice->methods->release(g_nuKeyboardDevice);
      g_nuKeyboardDevice = NULL;
    }
    for (i32 port = 10; port < 14; ++port) {
      devices[port].device = NULL;
      devices[port].kind = 0;
      devices[port].capabilities_valid = 0;
    }
  }
  RsCom *f = factory;
  device_count = 0;
  PcXInputDeviceCount = 0;
  f->methods->enum_devices(f, 3, InputEnumDevices, NULL, 1);
  f = factory;
  f->methods->enum_devices(f, 2, InputEnumDevices, NULL, 1);
  f = factory;
  f->methods->enum_devices(f, 4, InputEnumDevices, NULL, 1);
}

// STUB: LEGOBATMAN 0x005206c0
i32 pcfull::PC_INPUT_RUNTIME::SampleDevice(i32 port,
                                           PC_INPUT_RAW_SAMPLE *sample) {
  memset(sample->axes, 0, sizeof(sample->axes));
  memset(sample->buttons, 0, sizeof(sample->buttons));
  if (port >= 0) {
    if ((u32)(port - 10) <= 3) {
      if (nu_keyboard_owner.poll_status != 0) {
        return (i8)devices[port].action_keys_active;
      }
    } else if (port < 4) {
      devices[port].back_pressed = 0;
      if (devices[port].kind == PC_INPUT_DEVICE_XINPUT) {
        PC_XINPUT_STATE state;
        if (XInputGetState(port, &state) == 0) {
          if (!devices[port].capabilities_valid) {
            PC_XINPUT_CAPABILITIES caps;
            devices[port].capabilities_valid =
                XInputGetCapabilities(port, 1, &caps) == 0;
            if (devices[port].capabilities_valid) {
              ((XIRuntimeView *)this)
                  ->InitXInputCaps((const XICapsView *)&caps,
                                   (XIRecordView *)&devices[port]);
            }
          }
          sample->buttons[7] = (u8)((state.gamepad.buttons >> 4) & 1);
          sample->buttons[6] = (u8)((state.gamepad.buttons >> 5) & 1);
          devices[port].back_pressed = sample->buttons[6];
          sample->buttons[128] = (u8)(state.gamepad.buttons & 1);
          sample->buttons[130] = (u8)((state.gamepad.buttons >> 1) & 1);
          sample->buttons[131] = (u8)((state.gamepad.buttons >> 2) & 1);
          sample->buttons[129] = (u8)((state.gamepad.buttons >> 3) & 1);
          sample->buttons[3] = (u8)((state.gamepad.buttons >> 15) & 1);
          sample->buttons[1] = (u8)((state.gamepad.buttons >> 13) & 1);
          sample->buttons[0] = (u8)((state.gamepad.buttons >> 12) & 1);
          sample->buttons[5] = (u8)((state.gamepad.buttons >> 9) & 1);
          sample->buttons[2] = (u8)((state.gamepad.buttons >> 14) & 1);
          sample->buttons[4] = (u8)((state.gamepad.buttons >> 8) & 1);
          sample->buttons[8] = (u8)((state.gamepad.buttons >> 6) & 1);
          sample->buttons[9] = (u8)((state.gamepad.buttons >> 7) & 1);
          sample->axes[0] = state.gamepad.thumb_lx;
          if (state.gamepad.thumb_ly == -32768) {
            state.gamepad.thumb_ly = -32767;
          }
          sample->axes[1] = (i16)-state.gamepad.thumb_ly;
          sample->axes[3] = state.gamepad.thumb_rx;
          if (state.gamepad.thumb_ry == -32768) {
            state.gamepad.thumb_ry = -32767;
          }
          sample->axes[4] = (i16)-state.gamepad.thumb_ry;
          sample->axes[6] = (i16)((u16)state.gamepad.left_trigger << 7);
          sample->axes[7] = (i16)((u16)state.gamepad.right_trigger << 7);
          FUN_0051da90(&sample->axes[0], &sample->axes[1]);
          FUN_0051da90(&sample->axes[3], &sample->axes[4]);
          return 1;
        }
      }
    } else {
      void *device = devices[port].device;
      if (device != NULL) {
        if (((MouseDevice *)device)->methods->poll((MouseDevice *)device) < 0) {
          ((MouseDevice *)device)->methods->acquire((MouseDevice *)device);
        } else {
          PC_DI_JOYSTICK_STATE state;
          if (((MouseDevice *)device)
                  ->methods->get_state((MouseDevice *)device, 0x110, &state) ==
              0) {
            sample->axes[0] = state.axes[0];
            sample->axes[1] = state.axes[1];
            sample->axes[2] = state.axes[2];
            sample->axes[3] = state.axes[3];
            sample->axes[4] = state.axes[4];
            sample->axes[5] = state.axes[5];
            sample->axes[6] = state.axes[6];
            sample->axes[7] = state.axes[7];
            sample->axes[8] = state.extended_axes[0];
            sample->axes[9] = state.extended_axes[1];
            sample->axes[10] = state.extended_axes[2];
            sample->axes[11] = state.extended_axes[3];
            sample->axes[12] = state.extended_axes[4];
            sample->axes[13] = state.extended_axes[5];
            sample->axes[14] = state.extended_axes[6];
            sample->axes[15] = state.extended_axes[7];
            sample->axes[16] = state.extended_axes[8];
            sample->axes[17] = state.extended_axes[9];
            sample->axes[18] = state.extended_axes[10];
            sample->axes[19] = state.extended_axes[11];
            sample->axes[20] = state.extended_axes[12];
            sample->axes[21] = state.extended_axes[13];
            sample->axes[22] = state.extended_axes[14];
            sample->axes[23] = state.extended_axes[15];
            sample->axes[24] = state.extended_axes[16];
            sample->axes[25] = state.extended_axes[17];
            sample->axes[26] = state.extended_axes[18];
            sample->axes[27] = state.extended_axes[19];
            sample->axes[28] = state.extended_axes[20];
            sample->axes[29] = state.extended_axes[21];
            sample->axes[30] = state.extended_axes[22];
            sample->axes[31] = state.extended_axes[23];
            NuMemCpy(sample->buttons, state.buttons,
                     devices[port].button_count);
            if (state.pov[3] >= 0) {
              i32 direction = state.pov[3] / 4500;
              sample->buttons[128] = PcInputPovBits[direction] & 1;
              sample->buttons[129] = (PcInputPovBits[direction] >> 1) & 1;
              sample->buttons[130] = (PcInputPovBits[direction] >> 2) & 1;
              sample->buttons[131] = (PcInputPovBits[direction] >> 3) & 1;
            } else {
              sample->buttons[131] = 0;
              sample->buttons[130] = 0;
              sample->buttons[129] = 0;
              sample->buttons[128] = 0;
            }
            return 1;
          }
        }
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00520f60
i32 pcfull::PC_INPUT_RUNTIME::TranslateBindings(i32 port, PC_INPUT_SAMPLE *out,
                                                i32 valid,
                                                PC_INPUT_RAW_SAMPLE *raw,
                                                PC_INPUT_MOUSE_RUNTIME *motion,
                                                u8 **keys) {
  u8 *key_state = *keys;
  i32 step;
  if (ramp_seconds == 0.0f) {
    step = 32768;
  } else {
    step = (i32)(NuTimeGetFrameTime() * (32768.0 / ramp_seconds));
    if (step == 0) {
      step = 1;
    }
  }
  if (port >= 10 && port < 14 && keyboard_ui_override) {
    step = 32768;
  }
  i16 sums[8];
  memset(sums, 0, sizeof(sums));
  u32 buttons = 0;
  for (i32 n = 0; n < shutdown_state; ++n) {
    PC_INPUT_BINDING *binding = &devices[port].bindings[n];
    PC_INPUT_COMMAND *command = &commands[n];
    i16 *retained = (i16 *)&devices[port].reset_pairs[n].first;
    i32 index = binding->value;
    u8 pressed = 0;
    u8 digital = 1;
    if (index >= 0) {
      i32 value;
      switch (binding->kind) {
      case PC_BINDING_MOUSE_BUTTON:
        pressed = motion->buttons[index];
        break;
      case PC_BINDING_MOUSE_AXIS:
      case PC_BINDING_MOUSE_AXIS_REVERSED:
        if (valid) {
          if (PcMouseAxisModes[index] == 0) {
            value = (i32)motion->delta[index];
            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
              value = -value;
            }
            pressed = value > 0;
            value *= 8;
          } else {
            if (PcMouseAxisModes[index] == 2) {
              if (motion->accumulated[index] > 256.0f) {
                motion->accumulated[index] = 256.0f;
              }
              if (motion->accumulated[index] < -256.0f) {
                motion->accumulated[index] = -256.0f;
              }
              i32 moved = (i32)motion->delta[index];
              if (abs(moved) < 5) {
                PcMouseAxisIdle[index] += NuTimeGetFrameTime();
              } else {
                PcMouseAxisIdle[index] = 0.0f;
              }
              if (PcMouseAxisIdle[index] > 0.5f) {
                f32 accumulated = motion->accumulated[index];
                if (accumulated != 0.0f) {
                  if (accumulated > 0.0f && accumulated < 128.0f) {
                    accumulated -= 1.0f;
                  } else if (accumulated < 0.0f && accumulated > -128.0f) {
                    accumulated += 1.0f;
                  } else {
                    accumulated = (f32)(accumulated - accumulated * 0.0078125);
                  }
                  motion->accumulated[index] = accumulated;
                }
              }
            }
            value = (i32)motion->accumulated[index];
            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
              value = -value;
            }
            if (value >= 32) {
              value = ((value - 31) * 32512) / 96;
            } else if (value < -32) {
              value = ((value + 32) * 32512) / 96;
            } else {
              value = 0;
            }
          }
          if (value > 32767) {
            value = 32767;
          }
          if (value < -32767) {
            value = -32767;
          }
          if (command->active == 2 || command->active == 3) {
            *retained = value > 0 ? (i16)value : 0;
          } else {
            *retained = value < 0 ? (i16)value : 0;
          }
          digital = 0;
        }
        break;
      case PC_BINDING_KEY:
        if (!suppress_key_1 || index != 1) {
          pressed = key_state[index];
        }
        break;
      case PC_BINDING_JOYSTICK_BUTTON:
        if (valid) {
          pressed = raw->buttons[index];
        }
        break;
      case PC_BINDING_JOYSTICK_AXIS:
      case PC_BINDING_JOYSTICK_AXIS_REVERSED:
        if (valid) {
          value = raw->axes[index];
          if (binding->kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
            value = -value;
          }
          if (value > 32767) {
            value = 32767;
          }
          if (command->active == 2 || command->active == 3) {
            *retained = value > 0 ? (i16)value : 0;
          } else {
            *retained = value < 0 ? (i16)value : 0;
          }
          i32 magnitude = abs(*retained);
          pressed = magnitude > axis_threshold;
          digital = 0;
        }
        break;
      }
      if (command->button >= 0) {
        if (pressed || (!digital && (*retained > axis_threshold ||
                                     *retained < -axis_threshold))) {
          buttons |= 1u << command->button;
        }
      }
    }
    if (command->axis >= 0) {
      if (digital) {
        i32 value = *retained;
        if (pressed) {
          if (command->active == 2 || command->active == 3) {
            value += step;
            if (value > 32767) {
              value = 32767;
            }
          } else {
            value -= step;
            if (value < -32768) {
              value = -32768;
            }
          }
        } else if (value < 0) {
          value += step;
          if (value > 0) {
            value = 0;
          }
        } else {
          value -= step;
          if (value < 0) {
            value = 0;
          }
        }
        *retained = (i16)value;
      }
      sums[command->axis] = (i16)((u16)sums[command->axis] + (u16)*retained);
    }
  }
  for (i32 axis = 0; axis < 4; ++axis) {
    out->analog[axis] = (u8)((sums[axis] + 32768) >> 8);
  }
  for (i32 axis = 4; axis < 8; ++axis) {
    out->analog[axis] = (u8)(sums[axis] >> 7);
  }
  out->buttons = buttons;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0051f650
void pcfull::PC_INPUT_RUNTIME::ApplyMouseAxis(PC_INPUT_SAMPLE *sample) {
  (void)NuTimeGetFrameTime();
  f32 goal = 0.0f;
  PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)g_inputRemap;
  f32 x = (f32)(runtime->mouse.delta[0] * -4.0);
  f32 y = (f32)(runtime->mouse.delta[1] * -4.0);
  f32 square = x * x + y * y;
  if (square > 100000.0f) {
    PcMouseTargetAngle = NuAtan2D(x, y);
    i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
    if (difference > 32768) {
      PcMouseCurrentAngle += 65536;
    } else if (difference < -32768) {
      PcMouseCurrentAngle -= 65536;
    }
  }
  f32 frame_time = NuTimeGetFrameTime();
  PcMouseInterpolation = 1.0f - 1.0f / NuPowCached(2.0f, frame_time * 4.0);
  i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
  f32 movement = PcMouseInterpolation * (f32)difference;
  f32 angle = movement + (f32)PcMouseCurrentAngle;
  PcMouseCurrentAngle = (i32)angle;
  difference = PcMouseTargetAngle - PcMouseCurrentAngle;
  if (difference > 32768) {
    difference -= 65536;
  } else if (difference < -32768) {
    difference += 65536;
  }
  if (abs(difference) > 100) {
    goal = 0.3f;
  }
  if (sample->analog[1] < 112) {
    goal = 0.7f;
  }
  if (sample->analog[1] > 144) {
    goal = 1.0f;
  }
  f32 radius_delta = goal - PcMouseRadius;
  radius_delta *= PcMouseInterpolation;
  PcMouseRadius += radius_delta;
  i32 cosine_angle = PcMouseCurrentAngle + 16384;
  i32 sine_angle = PcMouseCurrentAngle;
  f32 fx = -NuSinApprox(cosine_angle) * PcMouseRadius;
  fx += 1.0;
  f32 scaled_x;
  f32 *px = &scaled_x;
  *px = (f32)(fx * 127.5);
  f32 fy = -NuSinApprox(sine_angle) * PcMouseRadius;
  fy += 1.0;
  f32 scaled_y = (f32)(fy * 127.5);
  sample->analog[0] = (u8)(i32)scaled_y;
  sample->analog[1] = (u8)(i32)scaled_x;
}

// STUB: LEGOBATMAN 0x00521670
void pcfull::PC_INPUT_RUNTIME::CaptureBinding(i32 port) {
  u32 mask = 1u << port;
  if (!(action_mask & mask) || (completed_mask & mask)) {
    return;
  }
  completed_mask |= mask;
  action_mask &= ~mask;
  if ((u32)(port - 10) <= 3) {
    if (capture_available) {
      captures[port] = captures[10];
      return;
    }
    capture_available = 1;
    i32 key_count = nu_keyboard_owner.key_count;
    i32 groups = (key_count + 3) / 4;
    for (i32 group = 0; group < groups; ++group) {
      if (((const u32 *)keyboard_state)[group] != 0) {
        i32 key = group * 4;
        for (i32 lane = 0; lane < 4; ++lane, ++key) {
          if (key >= key_count) {
            break;
          }
          if (keyboard_state[key]) {
            captures[10].kind[0] = PC_BINDING_KEY;
            captures[10].value[0] = (i16)key;
            break;
          }
        }
        break;
      }
    }
    if (nu_keyboard_owner.mouse_axes && nu_keyboard_owner.mouse_buttons &&
        nu_keyboard_owner.mouse_axes >= 2 &&
        nu_keyboard_owner.mouse_buttons >= 2) {
      for (i32 button = 0; button < 8; ++button) {
        if (mouse.buttons[button]) {
          captures[10].kind[1] = PC_BINDING_MOUSE_BUTTON;
          captures[10].value[1] = (i16)button;
          break;
        }
      }
      i32 x = (i32)mouse.accumulated[0];
      i32 y = (i32)mouse.accumulated[1];
      i32 z = (i32)mouse.accumulated[2];
      if (abs(x) > abs(y)) {
        if (abs(x) > motion_threshold) {
          if (x > 0) {
            captures[10].kind[2] = PC_BINDING_MOUSE_AXIS;
            captures[10].value[2] = 0;
          } else {
            captures[10].kind[2] = PC_BINDING_MOUSE_AXIS_REVERSED;
            captures[10].value[2] = 0;
          }
        }
      } else if (abs(y) > motion_threshold) {
        if (y > 0) {
          captures[10].kind[2] = PC_BINDING_MOUSE_AXIS;
        } else {
          captures[10].kind[2] = PC_BINDING_MOUSE_AXIS_REVERSED;
        }
        captures[10].value[2] = 1;
      }
      if (z) {
        if (z > 0) {
          captures[10].kind[2] = PC_BINDING_MOUSE_AXIS;
          captures[10].value[2] = 2;
        } else {
          captures[10].kind[2] = PC_BINDING_MOUSE_AXIS_REVERSED;
          captures[10].value[2] = 2;
        }
      }
    }
    return;
  }
  for (i32 axis = 0; axis < 32; ++axis) {
    if (raw_sample.axes[axis] > 16384) {
      captures[port].kind[2] = PC_BINDING_JOYSTICK_AXIS;
      captures[port].value[2] = (i16)axis;
      break;
    }
    if (raw_sample.axes[axis] < -16384) {
      captures[port].kind[2] = PC_BINDING_JOYSTICK_AXIS_REVERSED;
      captures[port].value[2] = (i16)axis;
      break;
    }
  }
  for (i32 button = 0; button < devices[port].button_count; ++button) {
    if (raw_sample.buttons[button]) {
      captures[port].kind[0] = PC_BINDING_JOYSTICK_BUTTON;
      captures[port].value[0] = (i16)button;
      break;
    }
  }
  for (i32 button = 128; button <= 131; ++button) {
    if (raw_sample.buttons[button]) {
      captures[port].kind[0] = PC_BINDING_JOYSTICK_BUTTON;
      captures[port].value[0] = (i16)button;
      break;
    }
  }
}

// STUB: LEGOBATMAN 0x0051d280
void pcfull::PC_INPUT_RUNTIME::ExportConfig(i32 port, PC_INPUT_CONFIG *config,
                                            i32 auxiliary, i32 bank, i32 key) {
  PC_INPUT_BINDING *bindings =
      auxiliary ? auxiliary_bindings[bank] : devices[port].bindings;
  for (i32 i = 0; i < 8; ++i) {
    config->all_axes[i][0] = 0;
    config->all_axes[i][1] = 255;
    config->all_axes[i][2] = 255;
  }
  for (i32 i = 0; i < 16; ++i) {
    config->buttons[i][0] = 0;
    config->buttons[i][1] = 0;
  }
  for (i32 action = 0; action < shutdown_state; ++action) {
    i32 button = commands[action].button;
    i32 active = commands[action].active;
    i32 axis = commands[action].axis;
    i32 kind = bindings[action].kind;
    if (!kind) {
      continue;
    }
    if (axis >= 0) {
      if (kind == 12 || kind == 13) {
        config->all_axes[axis][0] = (u8)kind;
        u8 value = (u8)bindings[action].value;
        config->all_axes[axis][1] = value;
        config->all_axes[axis][2] = value;
      } else if (kind == PC_BINDING_JOYSTICK_AXIS ||
                 kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
        config->all_axes[axis][1] = (u8)bindings[action].value;
        config->all_axes[axis][2] = (u8)bindings[action].value;
        if (active == 3) {
          config->all_axes[axis][0] = kind == PC_BINDING_JOYSTICK_AXIS ? 2 : 3;
        } else if ((active == 2 && kind == PC_BINDING_JOYSTICK_AXIS) ||
                   (active == 1 && kind == PC_BINDING_JOYSTICK_AXIS_REVERSED)) {
          config->all_axes[axis][0] = 2;
        } else {
          config->all_axes[axis][0] = 3;
        }
      } else if (kind == PC_BINDING_MOUSE_AXIS ||
                 kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
        config->all_axes[axis][1] = (u8)bindings[action].value;
        config->all_axes[axis][2] = (u8)bindings[action].value;
        if (active == 3) {
          config->all_axes[axis][0] = kind == PC_BINDING_MOUSE_AXIS ? 5 : 6;
        } else if ((active == 2 && kind == PC_BINDING_MOUSE_AXIS) ||
                   (active == 1 && kind == PC_BINDING_MOUSE_AXIS_REVERSED)) {
          config->all_axes[axis][0] = 5;
        } else {
          config->all_axes[axis][0] = 6;
        }
      } else if (kind == PC_BINDING_JOYSTICK_BUTTON) {
        config->all_axes[axis][0] = 11;
        if (active == 2 || active == 3) {
          config->all_axes[axis][2] = (u8)bindings[action].value;
        } else {
          config->all_axes[axis][1] = (u8)bindings[action].value;
        }
      } else if (kind == PC_BINDING_KEY) {
        config->all_axes[axis][0] = 10;
        if (active == 2 || active == 3) {
          config->all_axes[axis][2] = (u8)bindings[action].value;
        } else {
          config->all_axes[axis][1] = (u8)bindings[action].value;
        }
      }
    }

    if (button >= 0 &&
        (kind == PC_BINDING_JOYSTICK_AXIS ||
         kind == PC_BINDING_JOYSTICK_AXIS_REVERSED ||
         kind == PC_BINDING_JOYSTICK_BUTTON || kind == PC_BINDING_KEY ||
         kind == 4 || kind == PC_BINDING_MOUSE_AXIS ||
         kind == PC_BINDING_MOUSE_AXIS_REVERSED || kind == 12 || kind == 13)) {
      config->buttons[button][0] = (u8)kind;
      config->buttons[button][1] = (u8)bindings[action].value;
    }
  }
  for (i32 i = 0; i < 8; ++i) {
    if (config->all_axes[i][1] == 255 || config->all_axes[i][2] == 255) {
      config->all_axes[i][0] = 0;
      config->all_axes[i][2] = 0;
      config->all_axes[i][1] = 0;
    }
  }
  memset(config->name, 0, sizeof(config->name));
  NuMemCpy(config->name, devices[port].name, NuStrLen(devices[port].name));
  config->product_id = devices[port].product.Data1;
  config->guid_data2 = devices[port].product.Data2;
  config->guid_data3 = devices[port].product.Data3;
  for (i32 i = 0; i < 8; ++i) {
    config->guid_data4[i] = devices[port].product.Data4[i];
  }
  config->button_count = devices[port].button_count;
  config->pov_count = devices[port].pov_count;
  config->axis_count = devices[port].axis_count;
  u16 deadzone = devices[port].deadzone;
  i16 saved_key = (i16)key;
  config->deadzone = deadzone;
  config->alternate_deadzone = devices[port].alternate_deadzone;
  config->key = saved_key;
}

// STUB: LEGOBATMAN 0x0051d800
void pcfull::PC_INPUT_RUNTIME::InstallConfig(PC_INPUT_CONFIG *config, i32 port,
                                             i32 key, i32 auxiliary,
                                             i32 auxiliary_port) {
  PC_INPUT_BINDING *bindings;
  if (auxiliary) {
    auxiliary_ports[auxiliary_port] = port;
    bindings = auxiliary_bindings[auxiliary_port];
  } else {
    bindings = devices[port].bindings;
  }
  devices[port].config_present = config ? 1 : 0;
  devices[port].config_dirty = 0;
  for (i32 i = 0; i < 32; ++i) {
    bindings[i].value = 0;
    bindings[i].kind = PC_BINDING_NONE;
  }
  if (config != NULL) {
    devices[port].config_installed = 1;
    if (!auxiliary) {
      devices[port].deadzone = config->deadzone;
      devices[port].alternate_deadzone = config->alternate_deadzone;
    }
    PC_INPUT_BINDING *binding = bindings;
    for (i32 i = 0; i < 32; ++i, ++binding) {
      if (commands[i].active) {
        i32 axis = commands[i].axis;
        i32 button = commands[i].button;
        if (axis >= 0) {
          i32 kind = config->axes[axis][0];
          i32 primary = config->axes[axis][1];
          i32 secondary = config->axes[axis][2];
          switch (kind) {
          case 10:
            binding->kind = PC_BINDING_KEY;
            if (commands[i].active == 2) {
              binding->value = secondary;
            } else {
              binding->value = primary;
            }
            break;
          case 11:
            binding->kind = PC_BINDING_JOYSTICK_BUTTON;
            if (commands[i].active == 2) {
              binding->value = secondary;
            } else {
              binding->value = primary;
            }
            break;
          case PC_BINDING_JOYSTICK_AXIS:
          case PC_BINDING_JOYSTICK_AXIS_REVERSED:
          case PC_BINDING_MOUSE_AXIS:
          case PC_BINDING_MOUSE_AXIS_REVERSED:
          case 12:
          case 13:
            binding->kind = kind;
            binding->value = secondary;
            break;
          }
        }
        if ((u32)button <= 15 && binding->kind == PC_BINDING_NONE) {
          u8 kind = config->buttons[button][0];
          u8 value = config->buttons[button][1];
          switch (kind) {
          case PC_BINDING_JOYSTICK_BUTTON:
          case PC_BINDING_JOYSTICK_AXIS:
          case PC_BINDING_JOYSTICK_AXIS_REVERSED:
          case PC_BINDING_MOUSE_AXIS:
          case PC_BINDING_MOUSE_AXIS_REVERSED:
          case PC_BINDING_KEY:
            binding->kind = kind;
            binding->value = value;
            break;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522dc0
void pcfull::PC_INPUT_RUNTIME::InitKeyboardProfiles() {
  PC_INPUT_CONFIG *config;
  NuStrCpy(devices[10].name, "KeyboardMouse1");
  devices[10].kind = PC_INPUT_DEVICE_KEYBOARD_MOUSE1;
  devices[10].product.Data1 = 1;
  devices[10].config_dirty = 1;
  devices[10].capabilities_valid = 1;
  devices[10].button_count = 255;
  config = (PC_INPUT_CONFIG *)((::FindCfgRuntime *)this)
               ->FindConfig(3, 10, preferred_key);
  if (!config) {
    config =
        (PC_INPUT_CONFIG *)((::FindCfgRuntime *)this)->FindConfig(3, 10, -1);
  }
  if (config) {
    InstallConfig(config, 10, config->key, 0, 0);
  }
  devices[11].device = nu_keyboard_owner.device;
  NuStrCpy(devices[11].name, "Keyboard1");
  devices[11].kind = PC_INPUT_DEVICE_KEYBOARD1;
  devices[11].product.Data1 = 3;
  devices[11].config_dirty = 1;
  devices[11].capabilities_valid = 1;
  devices[11].button_count = 255;
  config = (PC_INPUT_CONFIG *)((::FindCfgRuntime *)this)
               ->FindConfig(3, 11, preferred_key);
  if (!config) {
    config =
        (PC_INPUT_CONFIG *)((::FindCfgRuntime *)this)->FindConfig(3, 11, -1);
  }
  if (config) {
    InstallConfig(config, 11, config->key, 0, 0);
  }
  NuStrCpy(devices[12].name, "KeyboardMouse2");
  devices[12].kind = PC_INPUT_DEVICE_KEYBOARD_MOUSE2;
  devices[12].product.Data1 = 2;
  devices[12].config_dirty = 1;
  devices[12].capabilities_valid = 1;
  devices[12].button_count = 255;
  config = (PC_INPUT_CONFIG *)((::FindCfgRuntime *)this)
               ->FindConfig(3, 12, preferred_key);
  if (!config) {
    config =
        (PC_INPUT_CONFIG *)((::FindCfgRuntime *)this)->FindConfig(3, 12, -1);
  }
  if (config) {
    InstallConfig(config, 12, config->key, 0, 0);
  }
  devices[13].device = nu_keyboard_owner.device;
  NuStrCpy(devices[13].name, "Keyboard2");
  devices[13].kind = PC_INPUT_DEVICE_KEYBOARD2;
  devices[13].product.Data1 = 4;
  devices[13].config_dirty = 1;
  devices[13].capabilities_valid = 1;
  devices[13].button_count = 255;
  config = (PC_INPUT_CONFIG *)((::FindCfgRuntime *)this)
               ->FindConfig(3, 13, preferred_key);
  if (!config) {
    config =
        (PC_INPUT_CONFIG *)((::FindCfgRuntime *)this)->FindConfig(3, 13, -1);
  }
  if (config) {
    InstallConfig(config, 13, config->key, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0051cda0
void pcfull::PC_INPUT_RUNTIME::FormatConfigText(char *destination,
                                                PC_INPUT_CONFIG *config) {
  char text[256];
  char part[256];
  char character[2];
  sprintf(text, "\t\"%s\",\t0x%x,%d,%d, {", config->name, config->product_id,
          config->guid_data2, config->guid_data3);
  for (i32 i = 0; i < 8; ++i) {
    i32 c = config->guid_data4[i];
    if (c < 32) {
      sprintf(part, "%d", c);
      strcat(text, part);
    } else {
      character[0] = (char)c;
      character[1] = 0;
      sprintf(part, "'%s'", character);
      strcat(text, part);
    }
    if (i < 7) {
      strcat(text, ",");
    } else {
      strcat(text, "}, //Guid stuff\n");
    }
  }
  NuStrCpy(destination, text);
  sprintf(text, "\t%d,%d,%d,%d,%d,%d,0,0,\t//NumButtons etc.\n",
          config->button_count, config->pov_count, config->axis_count,
          config->deadzone, config->alternate_deadzone, config->key);
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 0; i < 4; ++i) {
    sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axes[i][0]],
            config->axes[i][1], config->axes[i][2]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//analogue thumb sticks\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 0; i < 4; ++i) {
    sprintf(part, "%s,%d,%d, ",
            PcInputBindingKindNames[config->axis_bindings[i][0]],
            config->axis_bindings[i][1], config->axis_bindings[i][2]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//analogue shoulder buttons\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 0; i < 4; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//l2,r2,l1,r1\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 4; i < 8; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//rup,rright,rdown,rleft\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 8; i < 12; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//select,l3,r3,start\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 12; i < 16; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//lup,lright,ldown,lleft\n");
  NuStrCat(destination, text);
}

struct DiCom;
struct InitKbView {
  void InitKeyboardProfiles();
};
struct DiInstance {
  u32 size;
  GUID instance;
  GUID product;
  u32 device_type;
  char instance_name[260];
  char product_name[260];
};
struct DiCaps {
  u32 size;
  u32 flags;
  u32 device_type;
  u32 axes;
  u32 buttons;
  u32 povs;
  u32 rest[5];
};
struct DiVt {
  char p0[0xc];
  i32(__stdcall *get_caps_or_create)(DiCom *, const void *, void *, void *);
  char p1[0x1c - 0x10];
  i32(__stdcall *acquire)(DiCom *);
  char p2[0x2c - 0x20];
  i32(__stdcall *set_format)(DiCom *, const void *);
  char p3[0x34 - 0x30];
  i32(__stdcall *set_cooperative_level)(DiCom *, void *, u32);
};
struct DiCom {
  DiVt *methods;
};
// GLOBAL: LEGOBATMAN 0x0094aa9c
extern i32 PcInputSelectedPort;
// GLOBAL: LEGOBATMAN 0x009d02d0
extern DiCaps PcKeyboardCapabilities;
// GLOBAL: LEGOBATMAN 0x00909eb4
extern u8 PcJoystickDataFormat[];
// GLOBAL: LEGOBATMAN 0x00909cac
extern u8 PcKeyboardDataFormat[];
// GLOBAL: LEGOBATMAN 0x008a6f64
extern GUID PcSystemKeyboardId;
extern "C" i32 __stdcall XInputGetCapabilities(u32 port, u32 flags, void *caps);

// STUB: LEGOBATMAN 0x00522fe0
i32 __stdcall InputEnumDevices(const DiInstance *instance, void *unused) {
  pcfull::PC_INPUT_RUNTIME *state = (pcfull::PC_INPUT_RUNTIME *)g_inputRemap;
  pcfull::PC_INPUT_DEVICE *devices = state->devices;
  if (IsXInputProduct(&instance->product)) {
    i32 port = PcXInputDeviceCount;
    PcInputSelectedPort = port;
    devices[port].product = instance->product;
    i32 length = (i32)strlen(instance->product_name);
    if (length > 63) {
      length = 63;
    }
    memset(devices[port].name, 0, 63);
    NuMemCpy(devices[port].name, instance->product_name, length);
    devices[port].kind = PC_INPUT_DEVICE_XINPUT;
    devices[port].capabilities_valid = 0;
    devices[port].deadzone = 64;
    pcfull::PC_XINPUT_CAPABILITIES capabilities;
    if (XInputGetCapabilities(port, 1, &capabilities) == 0) {
      ((XIRuntimeView *)state)
          ->InitXInputCaps((XICapsView *)&capabilities,
                           (XIRecordView *)&devices[port]);
      if (devices[port].button_count == 10 && devices[port].axis_count == 5 &&
          devices[port].pov_count == 1) {
        devices[port].product.Data1 = 0x028e045e;
      }
    }
    PC_INPUT_CONFIG *config =
        ((BindCfgView *)state)->FindConfig(7, port, state->preferred_key);
    if (!config) {
      config = ((BindCfgView *)state)->FindConfig(7, port, -1);
    }
    if (config) {
      state->InstallConfig((pcfull::PC_INPUT_CONFIG *)config, port, config->key,
                           0, 0);
    }
    ++PcXInputDeviceCount;
    return 1;
  }
  u32 type = (u8)instance->device_type;
  DiCom *keyboard_factory = (DiCom *)nu_keyboard_owner.factory;
  if (type == 19) {
    if (keyboard_factory->methods->get_caps_or_create(
            keyboard_factory, &PcSystemKeyboardId, &nu_keyboard_owner.device,
            NULL) != 0) {
      return 1;
    }
    DiCom *device = (DiCom *)nu_keyboard_owner.device;
    PcKeyboardCapabilities.size = sizeof(PcKeyboardCapabilities);
    device->methods->set_cooperative_level(device, g_hwnd_0ad31c4, 22);
    ((DiCom *)nu_keyboard_owner.device)
        ->methods->set_format((DiCom *)nu_keyboard_owner.device,
                              PcKeyboardDataFormat);
    ((DiCom *)nu_keyboard_owner.device)
        ->methods->acquire((DiCom *)nu_keyboard_owner.device);
    ((DiCom *)nu_keyboard_owner.device)
        ->methods->get_caps_or_create((DiCom *)nu_keyboard_owner.device,
                                      &PcKeyboardCapabilities, NULL, NULL);
    state->InitKeyboardProfiles();
    *(void **)((u8 *)devices + 0xedc) = nu_keyboard_owner.device;
    *(i16 *)((u8 *)devices + 0xef0) = (i16)PcKeyboardCapabilities.buttons;
    *(void **)((u8 *)devices + 0x11d4) = nu_keyboard_owner.device;
    *(i16 *)((u8 *)devices + 0x11e8) = (i16)PcKeyboardCapabilities.buttons;
    *(void **)((u8 *)devices + 0x1058) = nu_keyboard_owner.device;
    *(i16 *)((u8 *)devices + 0x106c) = (i16)PcKeyboardCapabilities.buttons;
    *(void **)((u8 *)devices + 0x1350) = nu_keyboard_owner.device;
    *(i16 *)((u8 *)devices + 0x1364) = (i16)PcKeyboardCapabilities.buttons;
    nu_keyboard_owner.key_count = 256;
    return 1;
  }
  if (type != 19) {
    if (type - 20 > 1) {
      return 1;
    }
    DiCom *device;
    DiCom *factory = (DiCom *)nu_keyboard_owner.factory;
    if (factory->methods->get_caps_or_create(factory, &instance->instance,
                                             &device, NULL) < 0) {
      return 1;
    }
    i32 port;
    for (port = 4; port < 10; ++port) {
      if (devices[port].kind == PC_INPUT_DEVICE_NONE) {
        break;
      }
    }
    if (port >= 10) {
      return 1;
    }
    pcfull::PC_INPUT_DEVICE *record = &devices[port];
    if (PcInputSelectedPort == -1) {
      PcInputSelectedPort = port;
    }
    DiCaps caps;
    caps.size = sizeof(caps);
    i32 result = device->methods->get_caps_or_create(device, &caps, NULL, NULL);
    record->button_count = (i8)caps.buttons;
    record->capabilities_valid = result == 0;
    record->pov_count = (u8)caps.povs;
    record->device = device;
    record->axis_count = (u8)caps.axes;
    record->deadzone = 32;
    record->kind = PC_INPUT_DEVICE_DIRECTINPUT;
    record->config_dirty = 1;
    record->product = instance->product;
    i32 length = (i32)strlen(instance->product_name);
    if (length > 63) {
      length = 63;
    }
    memset(record->name, 0, 63);
    NuMemCpy(record->name, instance->product_name, length);
    if (NuStrIStr((char *)instance->product_name, "Saitek") != NULL &&
        (NuStrIStr((char *)instance->product_name, "P2600") != NULL ||
         NuStrIStr((char *)instance->product_name, "P2900") != NULL)) {
      record->button_count -= 2;
    }
    device->methods->set_format(device, PcJoystickDataFormat);
    device->methods->set_cooperative_level(device, g_hwnd_0ad31c4, 9);
    device->methods->acquire(device);
    ConfigureJoystickRanges(device);
    ((BindCfgView *)state)->BindPreferredConfig(7, port);
    ++nu_keyboard_owner.device_count;
    return 1;
  }
  return 1;
}

// STUB: LEGOBATMAN 0x00520220
i32 pcfull::PC_INPUT_RUNTIME::ResolveAuxiliaryConflicts(i32 auxiliary_index,
                                                        i32 bank_count) {
  if ((u32)(auxiliary_ports[auxiliary_index] - 10) > 3) {
    return 0;
  }
  PC_INPUT_BINDING *bindings = auxiliary_bindings[auxiliary_index];
  i32 missing = 0;
  PC_INPUT_BINDING *peer_bindings = auxiliary_bindings[0];
  i32 *peer_port = auxiliary_ports;
  for (i32 bank = 0; bank < bank_count;
       ++bank, peer_bindings += 32, ++peer_port) {
    if (bank == auxiliary_index || (u32)(*peer_port - 10) > 3) {
      continue;
    }
    if (PcInputActionOrder[0] >= 0) {
      i8 *first_order = PcInputActionOrder;
      for (i32 first = *first_order; first >= 0; first = *++first_order) {
        PC_INPUT_BINDING *first_binding = &bindings[first];
        if (!first_binding->kind) {
          continue;
        }
        i8 *second_order = PcInputActionOrder;
        for (i32 second = *second_order; second >= 0;
             second = *++second_order) {
          PC_INPUT_BINDING *selected_binding = &bindings[second];
          PC_INPUT_BINDING *peer_binding = &peer_bindings[second];
          if (selected_binding->kind && selected_binding->value != 255 &&
              first_binding->value == peer_binding->value &&
              first_binding->kind == peer_binding->kind) {
            first_binding->value = 0;
            first_binding->kind = PC_BINDING_NONE;
          }
        }
      }
    } else {
      PC_INPUT_BINDING *first_binding = bindings;
      for (i32 first = 0; first < 32; ++first, ++first_binding) {
        if (!first_binding->kind) {
          continue;
        }
        PC_INPUT_BINDING *selected_binding = bindings;
        PC_INPUT_BINDING *peer_binding = peer_bindings;
        for (i32 second = 0; second < 32;
             ++second, ++selected_binding, ++peer_binding) {
          if (selected_binding->kind &&
              first_binding->value == peer_binding->value &&
              first_binding->kind == peer_binding->kind) {
            first_binding->value = 0;
            first_binding->kind = PC_BINDING_NONE;
          }
        }
      }
    }
  }
  for (i32 index = 0; PcInputActionOrder[index] >= 0; ++index) {
    i32 command = PcInputActionOrder[index];
    if ((PcInputCommandFilter == NULL ||
         PcInputCommandFilter(auxiliary_ports[auxiliary_index], command)) &&
        bindings[command].kind == PC_BINDING_NONE) {
      missing = 1;
      break;
    }
  }
  return missing;
}
