#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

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

// FUNCTION: LEGOBATMAN 0x0051eb50
void Unk0051e910::Set(float a, int b) {
  f0 = a;
  i4 = b;
  f8 = a;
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

// FUNCTION: LEGOBATMAN 0x0051f4f0
extern "C" char *PcInputDeviceName(i32 port) {
  return (char *)g_inputRemap + port * 0x17c + 0x4e62;
}

// FUNCTION: LEGOBATMAN 0x0051f510
extern "C" void PcInputSuppressKeyOne(u8 key) {
  ((u8 *)g_inputRemap)[0x4e12] = key;
}

// TCS layout, from saga-pc nu2api/PCInput.h
struct PC_DI_MOUSE_STATE { // size 0x14
  i32 axes[3];             // 0x00
  u8 buttons[8];           // 0x0c
};

extern i8 PcMouseSampleIndex;

extern PC_DI_MOUSE_STATE PcMouseSamples[2];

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
typedef struct FRAME_PAD {      // size 0xa4
  i32 device;                   // 0x00
  i32 slot;                     // 0x04
  i32 stage;                    // 0x08
  i32 id;                       // 0x0c
  i32 digital_left_x;           // 0x10
  i32 digital_left_y;           // 0x14
  i32 digital_right_x;          // 0x18
  i32 digital_right_y;          // 0x1c
  f32 left_x_normal;            // 0x20
  f32 left_y_normal;            // 0x24
  f32 left_x_unknown;           // 0x28
  f32 left_y_unknown;           // 0x2c
  f32 left_x_unknown2;          // 0x30
  f32 left_y_unknown2;          // 0x34
  f32 right_x_normal;           // 0x38
  f32 right_y_normal;           // 0x3c
  f32 right_x_unknown;          // 0x40
  f32 right_y_unknown;          // 0x44
  f32 right_x_unknown2;         // 0x48
  f32 right_y_unknown2;         // 0x4c
  u8 reserved_50[0x20];         // 0x50
  u32 digital_buttons;          // 0x70
  u32 digital_buttons_prev;     // 0x74
  u32 digital_buttons_pressed;  // 0x78
  u32 digital_buttons_released; // 0x7c

  union { // size 0x4
    u32 flags;

    struct {                           // size 0x4
      i32 has_analog_sticks : 1;       // 0x80:0
      i32 has_analog_buttons : 1;      // 0x80:1
      i32 is_valid : 1;                // 0x80:2
      i32 must_have_analog_sticks : 1; // 0x80:3
    };
  }; // 0x80

  u8 reserved_84[4];        // 0x84
  u8 deadzone;              // 0x88
  u8 deadzone_max;          // 0x89
  u8 button_threshold;      // 0x8a
  u8 reserved_8b[5];        // 0x8b
  u8 analog_right_x;        // 0x90
  u8 analog_right_y;        // 0x91
  u8 analog_left_x;         // 0x92
  u8 analog_left_y;         // 0x93
  u8 analog_left_pad_right; // 0x94
  u8 analog_left_pad_left;  // 0x95
  u8 analog_left_pad_up;    // 0x96
  u8 analog_left_pad_down;  // 0x97
  u8 analog_triangle;       // 0x98
  u8 analog_circle;         // 0x99
  u8 analog_cross;          // 0x9a
  u8 analog_square;         // 0x9b
  u8 analog_l1;             // 0x9c
  u8 analog_r1;             // 0x9d
  u8 analog_l2;             // 0x9e
  u8 analog_r2;             // 0x9f
  u8 extra_axis_x;          // 0xa0
  u8 extra_axis_y;          // 0xa1
  u8 reserved_a2[2];        // 0xa2
} FRAME_PAD;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2b0
extern "C" void NuPadOpenPS(FRAME_PAD *pad) { pad->flags |= 4; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2d0
extern "C" void NuPadClosePS(FRAME_PAD *pad) { pad->flags &= ~4; }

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

// FUNCTION: LEGOBATMAN 0x00522550
extern "C" i32 NuPadGetDeadzoneByPortPS(i32 port) {
  if ((u32)(port - 10) <= 3) {
    return 0;
  }
  // g_inputRemap points at the PC_INPUT_RUNTIME (saga-pc nu2api/PCInput.h):
  // devices[14] at 0x4e34, stride 0x17c, deadzone (u8) at 0x1c => 0x4e50.
  return ((u8 *)g_inputRemap)[(u32)port * 0x17c + 0x4e50];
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
  *slot = (i8)value;
  if (value != previous) {
    g_unk009cff60 = 6;
  }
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

struct PC_INPUT_DEVICE { // size 0x17c
  u8 pad[0x1c];
  u8 deadzone;
  u8 alternate_deadzone;
  u8 pad2[0x17c - 0x1e];
};

static inline PC_INPUT_DEVICE *PcInputDevice(i32 port) {
  return (PC_INPUT_DEVICE *)((u8 *)g_inputRemap + 0x4e34) + port;
}

// STUB: LEGOBATMAN 0x005225b0
extern "C" void PcInputSetDeadzone(i32 port, i32 value) {
  PC_INPUT_DEVICE *device = PcInputDevice(port);
  device->deadzone = (u32)(port - 10) > 3 ? value : 0;
}

// STUB: LEGOBATMAN 0x005225e0
extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value) {
  PC_INPUT_DEVICE *device = PcInputDevice(port);
  device->alternate_deadzone = (u32)(port - 10) <= 3 ? 0 : value;
}

struct PC_INPUT_RECORD { // size 0x6
  u8 state;
  i8 key_a;
  i8 key_b;
  u8 pad;
  u16 value;
};

struct PC_INPUT_RUNTIME {
  u8 pad[0x67e4];
  i32 record_count;
  u8 pad2[8];
  PC_INPUT_RECORD records[32];
  void ResetInputRecords();
};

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
