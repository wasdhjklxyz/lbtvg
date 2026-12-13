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
};

// FUNCTION: LEGOBATMAN 0x0051e910
void Unk0051e910::Reset() {
  f0 = 0.0f;
  i4 = 0;
  f8 = 0.0f;
  ic = 0;
}

// GLOBAL: LEGOBATMAN 0x009d02a9
extern signed char g_pcInputUnk009d02a9;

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
