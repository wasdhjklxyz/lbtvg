// nu2api/nu3d/nuscratch_android_unk.cpp: placed by tools/new.py; file name
// unproven.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00528690
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x009d17b0
u8 PS2_SCRATCH_BASE[0x8000];

// GLOBAL: LEGOBATMAN 0x0094d4a0
static u8 *ps2_scratch_free;

// FUNCTION: LEGOBATMAN 0x005288a0
void NuScratchReset(void) { ps2_scratch_free = PS2_SCRATCH_BASE; }

// FUNCTION: LEGOBATMAN 0x005288b0
extern "C" void *NuScratchAlloc32(i32 size) {
  u8 *previous = ps2_scratch_free;
  u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 3) & ~3);
  ps2_scratch_free = allocation + ((size + 3) & ~3);
  *(u8 **)ps2_scratch_free = previous;
  ps2_scratch_free += sizeof(previous);
  return allocation;
}

// FUNCTION: LEGOBATMAN 0x005288e0
void *NuScratchAlloc64(i32 size) {
  u8 *previous = ps2_scratch_free;
  u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 7) & ~7);
  ps2_scratch_free = allocation + ((size + 3) & ~3);
  *(u8 **)ps2_scratch_free = previous;
  ps2_scratch_free += sizeof(previous);
  return allocation;
}

// FUNCTION: LEGOBATMAN 0x00528910
void *NuScratchAlloc128(i32 size) {
  u8 *previous = ps2_scratch_free;
  u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 15) & ~15);
  ps2_scratch_free = allocation + ((size + 3) & ~3);
  *(u8 **)ps2_scratch_free = previous;
  ps2_scratch_free += sizeof(previous);
  return allocation;
}

// FUNCTION: LEGOBATMAN 0x00528940
extern "C" void NuScratchRelease(void) {
  ps2_scratch_free = *(u8 **)((u32)ps2_scratch_free - sizeof(ps2_scratch_free));
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nuscratch_android_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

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

i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOBATMAN 0x005289b0
i32 NuDebugPadRead(FRAME_PAD *pad) { return GamePadReadBackend(pad, -1); }

// FUNCTION: LEGOBATMAN 0x00528a10
void Unk_00528a10(void) {}

// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOBATMAN 0x00528bc0
i32 NuPs2ApplyDeadZone(i32 v, i32 deadrng) {
  i32 dx;

  v -= 128;
  if (v > deadrng) {
    dx = (v - deadrng) * 127 / (127 - deadrng);
  } else if (v < -deadrng) {
    dx = (v + deadrng) * 127 / (127 - deadrng);
  } else {
    dx = 0;
  }
  return dx;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOBATMAN 0x00528ca0
extern "C" i32 fun_006decf0(i32 *value) {
  *value = 0;
  return 0;
}
