// gameapi/unk_005a2950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005a2950
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005a2a20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005a2950(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

#include "../nu2api/numath/nuvec.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

  union { // size 0x4
    u8 unknown_00[4];
    f32 intensity;
  }; // 0x00

  f32 amount; // 0x04

  union { // size 0x4
    u8 unknown_08[4];
    f32 decay_duration;
  }; // 0x08

  f32 duration; // 0x0c
  u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

// TCS layout, from saga-pc legoapi/characters/motion/move.h
typedef struct GAMEPAD {         // size 0x60
  struct FRAME_PAD *bound_pad;   // 0x00
  u32 buttons_held;              // 0x04
  u32 buttons_pressed;           // 0x08
  u32 left_held;                 // 0x0c
  u32 left_pressed;              // 0x10
  u32 left_previous;             // 0x14
  u32 right_held;                // 0x18
  u32 right_pressed;             // 0x1c
  u32 right_previous;            // 0x20
  u8 input_ready;                // 0x24
  u8 input_mode;                 // 0x25
  u16 input_angle;               // 0x26
  f32 input_magnitude;           // 0x28
  f32 input_direction_z;         // 0x2c
  f32 input_direction_x;         // 0x30
  f32 animation_input_magnitude; // 0x34
  f32 previous_input_magnitude;  // 0x38
  f32 waggle_magnitude;          // 0x3c

  RUMBLE_PACKET_RESOURCE rumble; // 0x40

  NUVEC *operator_data;     // 0x54
  u16 previous_input_angle; // 0x58

  union { // size 0x2
    u16 runtime_flags;

    struct {             // size 0x2
      u16 allocated : 1; // 0x5a:0 (GamePad_Allocate)
      u16 : 2;           // 0x5a:1
      u16 waggle : 1;    // 0x5a:3 (GAMEPAD_WAGGLE)
      u16 : 12;          // 0x5a:4
    };
  }; // 0x5a

  u8 pad_5c[4]; // 0x5c
} GAMEPAD;

extern GAMEPAD GamePadStorage[64];

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2a40
GAMEPAD *GamePad_Allocate(void) {
  i32 index;
  for (index = 0; index < 64; ++index) {
    if ((GamePadStorage[index].runtime_flags & 1) == 0) {
      GamePadStorage[index].runtime_flags |= 1;
      return &GamePadStorage[index];
    }
  }
  return NULL;
}

#include <string.h>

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

extern struct FRAME_PAD **Game_NuPad;

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2a80
void GamePads_Init(void) {
  i32 i;

  memset(GamePadStorage, 0, sizeof(GamePadStorage));
  GamePadStorage[0].bound_pad = Game_NuPad[0];
  if (GamePadStorage[0].bound_pad != NULL) {
    GamePadStorage[0].bound_pad->deadzone = 0x2a;
    GamePadStorage[0].bound_pad->deadzone_max = 0x60;
    GamePadStorage[0].bound_pad->button_threshold = 0x38;
  }

  GamePadStorage[1].bound_pad = Game_NuPad[1];
  if (GamePadStorage[1].bound_pad != NULL) {
    GamePadStorage[1].bound_pad->deadzone = 0x2a;
    GamePadStorage[1].bound_pad->deadzone_max = 0x60;
    GamePadStorage[1].bound_pad->button_threshold = 0x38;
  }
}

#include <stdlib.h>

i32 RotDiff(u16 current, u16 target);

struct PlayerData005a2b30 {
  char pad0[0x25];
  u8 b25;
  u16 s26;
  f32 f28;
};
struct PlayerObj005a2b30 {
  char pad0[0x112c];
  PlayerData005a2b30 *data;
};
extern PlayerObj005a2b30 *Player[2];
extern f32 FRAMETIME;
extern f32 g_unk00a97b9c[2];
extern f32 g_unk00a97b90[2];
extern u16 g_unk00a96380[2];
extern u16 g_unk00a97b98[2];

// STUB: LEGOBATMAN 0x005a2b30
f32 FUN_005a2b30(PlayerObj005a2b30 *player) {
  i32 idx, d1, d2;
  if (player == Player[0]) {
    idx = 0;
  } else if (player == Player[1]) {
    idx = 1;
  } else {
    return 0.0f;
  }
  PlayerData005a2b30 *p = player->data;
  if (p->f28 == 0.0f || g_unk00a97b9c[idx] == 0.0f ||
      g_unk00a97b90[idx] == 0.0f)
    return 0.0f;
  d1 = RotDiff(g_unk00a96380[idx], p->s26);
  d2 = RotDiff(g_unk00a97b98[idx], g_unk00a96380[idx]);
  i32 thr = p->b25 == 1 ? 0x6aaa : 0x2000;
  if ((d1 < 0 && d2 < 0 && d1 > -thr && d2 > -thr) ||
      (d1 > 0 && d2 > 0 && d1 < thr && d2 < thr)) {
    return (f32)((f64)d1 * 1.52587890625e-05 / FRAMETIME);
  }
  return 0.0f;
}

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2c30
i32 GamePad_Waggle(GAMEPAD *pad) {
  if (pad->input_magnitude != 0.0f &&
      abs(RotDiff(pad->previous_input_angle, pad->input_angle)) > 0x2000) {
    return 1;
  }
  if (pad->input_magnitude != 0.0f && pad->previous_input_magnitude == 0.0f) {
    return 1;
  }
  if (pad->input_magnitude == 0.0f && pad->previous_input_magnitude != 0.0f) {
    return 1;
  }
  return 0;
}

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2cb0
void ResetRumble(RUMBLE_PACKET_RESOURCE *packet) {
  packet->duration = 0.0f;
  packet->amount = 0.0f;
  packet->active = 0;
}

extern f32 FRAMETIME;

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2cd0
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet) {
  if (packet->duration > 0.0f) {
    packet->duration -= FRAMETIME;
  }
  if (packet->amount > 0.0f) {
    packet->amount -= FRAMETIME;
  }
  if (packet->active > 0) {
    --packet->active;
  }
}
