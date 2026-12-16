#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00404330
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004043f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004044f0
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x00404580
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x004045a0
static void NuPrimPopCoordSystemInline(void);
// pcbatman.cpp: first object linked; 0x00401000..0x00408900 by link order.

struct Unk00404420 {
  float f0;
  float f4;
  float f8;
  float fc;

  Unk00404420 *Set(float a, float b, float c, float d);
};

// `return this` is what produces the `mov eax, ecx` before the stores.
// FUNCTION: LEGOBATMAN 0x00404420
Unk00404420 *Unk00404420::Set(float a, float b, float c, float d) {
  f0 = a;
  f4 = b;
  f8 = c;
  fc = d;
  return this;
}

struct Unk00404450 {
  float f0;
  float f4;
  float f8;
  float fc;
  float f10;
  float f14;
  float f18;
  float f1c;
  float f20;
  float f24;
  float f28;
  float f2c;
  float f30;
  float f34;
  float f38;
  float f3c;

  Unk00404450 *Set(float a, float b, float c, float d, float e, float f,
                   float g, float h, float i, float j, float k, float l,
                   float m, float n, float o, float p);
};

// FUNCTION: LEGOBATMAN 0x00404450
Unk00404450 *Unk00404450::Set(float a, float b, float c, float d, float e,
                              float f, float g, float h, float i, float j,
                              float k, float l, float m, float n, float o,
                              float p) {
  f0 = a;
  f4 = b;
  f8 = c;
  fc = d;
  f10 = e;
  f14 = f;
  f18 = g;
  f1c = h;
  f20 = i;
  f24 = j;
  f28 = k;
  f2c = l;
  f30 = m;
  f34 = n;
  f38 = o;
  f3c = p;
  return this;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_pcbatman(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004044f0(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00404580(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_ITEM { // size 0x8
  u8 kind;               // 0x0
  u8 command;            // 0x1
  u8 label;              // 0x2

  union { // size 0x1
    u8 flags;

    struct {                   // size 0x1
      u8 port_mode : 3;        // 0x3:0
      u8 flag_08 : 1;          // 0x3:3
      u8 flag_10 : 1;          // 0x3:4
      u8 unbound_player1 : 1;  // 0x3:5
      u8 unbound_player2 : 1;  // 0x3:6
      u8 unbound_selected : 1; // 0x3:7
    };
  }; // 0x3

  f32 pulse; // 0x4
};

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_CONFIG {                // size 0x14
  struct vufnt_s *font;                   // 0x00
  void (*draw_background)(f32, f32, f32); // 0x04
  PC_CONTROL_ITEM **rows;                 // 0x08
  void (*play_sound)(i32);                // 0x0c
  const char *blocked_keys;               // 0x10
};

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_TEXT { // size 0x128
  char text[0x100];      // 0x000
  f32 fade;              // 0x100
  f32 x;                 // 0x104
  f32 y;                 // 0x108
  f32 z;                 // 0x10c
  f32 x_scale;           // 0x110
  f32 y_scale;           // 0x114
  f32 wrap_width;        // 0x118
  u32 colour;            // 0x11c
  u32 key;               // 0x120
  i8 alignment;          // 0x124
  u8 refreshed;          // 0x125
  u8 unknown_126[2];     // 0x126
};

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_ROW {   // size 0xc
  i32 count;              // 0x0
  i32 selected;           // 0x4
  PC_CONTROL_ITEM *items; // 0x8
};

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_SCREEN {                // size 0xec4
  i32 result;                             // 0x000
  i32 player_count;                       // 0x004
  u8 drop_in;                             // 0x008
  u8 active;                              // 0x009
  u8 initialized;                         // 0x00a
  u8 unknown_0b;                          // 0x00b
  f32 opacity;                            // 0x00c
  f32 pulse_level;                        // 0x010
  f32 fade;                               // 0x014
  i32 phase;                              // 0x018
  i32 row_count;                          // 0x01c
  i32 selected_row;                       // 0x020
  i32 capture_state;                      // 0x024
  i32 release_frames;                     // 0x028
  i32 release_reset;                      // 0x02c
  f32 x_scale;                            // 0x030
  f32 y_scale;                            // 0x034
  i32 selected_player;                    // 0x038
  i32 ports[4];                           // 0x03c
  i32 original_ports[4];                  // 0x04c
  i32 saved_ports[4];                     // 0x05c
  u32 config_hash;                        // 0x06c
  u8 missing_binding;                     // 0x070
  u8 unknown_71[3];                       // 0x071
  void (*draw_background)(f32, f32, f32); // 0x074
  f32 deadzone[4];                        // 0x078
  f32 saved_deadzone[4];                  // 0x088
  f32 keyboard_deadzone;                  // 0x098
  f32 saved_keyboard_deadzone;            // 0x09c
  struct vufnt_s *font;                   // 0x0a0
  PC_CONTROL_ROW rows[4];                 // 0x0a4
  u8 unknown_d4[4];                       // 0x0d4
  PC_CONTROL_TEXT text[12];               // 0x0d8
  f32 elapsed;                            // 0xeb8
  struct numtl_s *material;               // 0xebc
  void (*play_sound)(i32);                // 0xec0
  i32 ItemAllowsBinding(PC_CONTROL_ROW *, i32, i32);
  void AdvanceSelection(PC_CONTROL_ROW *);
  i32 CountPlayerRows(PC_CONTROL_ROW *);
  u32 ScaleAlpha(f32, u32);
  u32 ScaleColour(f32, f32, u32);
  u32 HashString(const char *);
  u8 PortAllowed(i32, i32, i32);
  u8 HasMissingBindings(void);
  void RefreshItems(void);
  void Register(PC_CONTROL_CONFIG *, VARIPTR *, VARIPTR *);
  void Initialize(i32, i32, i32, u8);
  i32 HashConfiguration(void);
  void SaveConfiguration(void);
  i32 WaitForRelease(void);
  i32 Update(struct FRAME_PAD *, struct FRAME_PAD *, f32);
  void DrawDeadzone(f32, f32, f32, f32, f32, f32, f32, f32);
  void QueueText(char *, f32, f32, f32, i32, f32, f32, u32, f32, f32, u32);
  f32 DrawText(char *, f32, f32, f32, i32, f32, f32, u32, i32, f32);
  void DrawQueuedText(f32);
  i32 IsScreenActive(void);
  i32 GetSavedPort(i32);
  void SetPlaySoundFn(void (*)(i32));
  PC_CONTROL_SCREEN *InitDefaults(void);
  void BeginFadeOut(i32);
  void PlaySoundCallback(i32);
  void ResetReleaseFrames(void);
  void DrawBarMeter(f32, f32, f32, f32, f32, f32, f32, f32);
  void ClearTextKeys(void);

  void Draw(void);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004045d0
i32 PC_CONTROL_SCREEN::IsScreenActive(void) { return active; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004045e0
i32 PC_CONTROL_SCREEN::GetSavedPort(i32 player) { return saved_ports[player]; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004045f0
void PC_CONTROL_SCREEN::SetPlaySoundFn(void (*callback)(i32)) {
  play_sound = callback;
}

#define PC_CONTROL_FADE_OUT 3

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004047d0
void PC_CONTROL_SCREEN::BeginFadeOut(i32) { phase = PC_CONTROL_FADE_OUT; }

extern "C" void PcInputResetMouseMotion();

// FUNCTION: LEGOBATMAN 0x00404910
void PC_CONTROL_SCREEN::PlaySoundCallback(i32 sound_id) {
  if (play_sound != 0)
    play_sound(sound_id);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x00404930
void PC_CONTROL_SCREEN::ResetReleaseFrames(void) {
  release_frames = release_reset = 3;
  PcInputResetMouseMotion();
}

// FUNCTION: LEGOBATMAN 0x00404bb0
i32 PC_CONTROL_SCREEN::ItemAllowsBinding(PC_CONTROL_ROW *row, i32 index,
                                         i32 device) {
  PC_CONTROL_ITEM *item = &row->items[index];
  i32 kind = item->kind;
  u8 flags = item->flags;
  if (!(flags & 0x10) && (kind == 0 || kind == 2)) {
    if ((device == 0 && (flags & 0x20)) || (device == 1 && (flags & 0x40))) {
      return 0;
    }
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004057c0
void PC_CONTROL_SCREEN::ClearTextKeys(void) {
  for (i32 i = 0; i < 12; ++i) {
    text[i].key = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00405b10
i32 PC_CONTROL_SCREEN::CountPlayerRows(PC_CONTROL_ROW *row) {
  i32 count = 0;
  PC_CONTROL_ITEM *item = row->items;
  i32 n = row->count;
  for (i32 i = 0; i < n; i++, item++) {
    if (item->kind == 2 || item->kind == 0) {
      u8 flags = item->flags;
      if (!(flags & 0x20) || !(flags & 0x40)) {
        count++;
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00405c80
i32 PC_CtrlConfigGetPlayerPort(i32 player) {
  if (player < 0)
    return -1;
  extern i32 pc_ctrl_port[];
  return pc_ctrl_port[player];
}
