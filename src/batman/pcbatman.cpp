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

// FUNCTION: LEGOBATMAN 0x00404600
// does not compile yet: C2065: '0' : undeclared identifier
// from saga-pc legoapi/control_setup.cpp
PC_CONTROL_SCREEN *PC_CONTROL_SCREEN::InitDefaults(void) {
  fade = 0.0f;
  deadzone[3] = 32.0f;
  active = 0;
  deadzone[2] = 32.0f;
  initialized = 0;
  deadzone[1] = 32.0f;
  row_count = 0;
  deadzone[0] = 32.0f;
  selected_row = 0;
  keyboard_deadzone = 5.0f;
  capture_state = 0;
  release_reset = 0;
  x_scale = 0.9f;
  release_frames = 0;
  selected_player = 0;
  y_scale = 0.8f;
  missing_binding = 0;
  phase = 0;
  for (i32 i = 3; i >= 0; --i) {
    saved_ports[i] = -1;
  }
  play_sound = 0;
  return this;
}

struct numtl_s {
  char pad0[0x40];
  u32 flags40;
};
extern "C" void PcInputSetBlockedKeys(const char *keys);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 plane);
numtl_s *NuMtlCreate(i32 count);
void NuMtlUpdate(numtl_s *mtl);

// FUNCTION: LEGOBATMAN 0x004046a0
void PC_CONTROL_SCREEN::Register(PC_CONTROL_CONFIG *config, VARIPTR *,
                                 VARIPTR *) {
  PC_CONTROL_ITEM **list = config->rows;
  draw_background = config->draw_background;
  play_sound = config->play_sound;
  initialized = 1;
  font = config->font;
  PcInputSetBlockedKeys(config->blocked_keys);
  i32 plane = NuMtlSetCurrentRenderPlane(2);
  material = NuMtlCreate(1);
  material->flags40 = (material->flags40 & 0xfffffff1) | 1;
  material->flags40 &= 0xffffcfff;
  material->flags40 |= 0xc000;
  NuMtlUpdate(material);
  NuMtlSetCurrentRenderPlane(plane);
  row_count = 0;
  PC_CONTROL_ITEM *item;
  while ((item = list[row_count]) != 0) {
    rows[row_count].items = item;
    i32 count = 0;
    while (item[count].label != 255) {
      item[count].pulse = 0.0f;
      ++count;
    }
    rows[row_count].count = count;
    rows[row_count].selected = 0;
    ++row_count;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004047d0
void PC_CONTROL_SCREEN::BeginFadeOut(i32) { phase = PC_CONTROL_FADE_OUT; }

extern "C" void PcInputResetMouseMotion();

extern "C" i32 PcInputHashAuxiliaryBindings();

extern "C" i32 PcInputMixConfigurationHash(i32 previous, i32 value);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004047e0
i32 PC_CONTROL_SCREEN::HashConfiguration(void) {
  i32 hash = PcInputHashAuxiliaryBindings();
  hash = PcInputMixConfigurationHash(hash, (u32)keyboard_deadzone);
  for (i32 i = 0; i < 4; ++i) {
    hash = PcInputMixConfigurationHash(hash, (u32)deadzone[i]);
  }
  return hash;
}

i32 PcInput_ScanForAnyInput(u32 excluded, u8 kinds, i32 *kind, i32 *value,
                            i32 skip_active);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004048a0
i32 PC_CONTROL_SCREEN::WaitForRelease(void) {
  if (release_frames == 0) {
    return 1;
  }
  PcInputResetMouseMotion();
  i32 kind;
  i32 value;
  if (PcInput_ScanForAnyInput(0, 0x1a, &kind, &value, 0) < 0) {
    release_frames -= 1;
  } else {
    release_frames = release_reset;
  }
  return release_frames == 0;
}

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

i32 PcInput_PortIsKeyboard(i32);

extern "C" void PcInputSetDeadzone(i32 port, i32 value);

extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value);

extern "C" void PcInputCopyBindings(i32 port, i32 to_auxiliary, i32 bank);

extern "C" void PcInputStageAuxiliaryConfig(i32 port, i32 bank, i32 key);

extern "C" void PcInputSaveConfiguration();

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x00404950
void PC_CONTROL_SCREEN::SaveConfiguration(void) {
  i32 changed = 0;
  for (i32 i = 0; i < player_count; ++i) {
    if (ports[i] < 0) {
      continue;
    }
    i32 port = ports[i];
    changed = 1;
    PcInputSetDeadzone(port, (i32)deadzone[i]);
    if (PcInput_PortIsKeyboard(port)) {
      PcInputSetAlternateDeadzone(port, (i32)keyboard_deadzone);
    }
    PcInputCopyBindings(port, 0, i);
    PcInputStageAuxiliaryConfig(port, i, i);
  }
  if (changed) {
    PcInputSaveConfiguration();
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x00404a00
u8 PC_CONTROL_SCREEN::PortAllowed(i32 player, i32 port,
                                  i32 allow_keyboard_sharing) {
  i32 keyboard_used = 0;
  if (port == ports[player]) {
    return 1;
  }
  for (i32 i = 0; i < player_count; ++i) {
    if (i != player) {
      if (PcInput_PortIsKeyboard(ports[i])) {
        keyboard_used = 1;
      }
      if (port == ports[i]) {
        return 0;
      }
    }
  }
  if (!allow_keyboard_sharing && keyboard_used &&
      PcInput_PortIsKeyboard(port)) {
    return 0;
  }
  return 1;
}

i32 PcInputBindingPresent(i32 port, i32 action, i32 auxiliary, i32 player);

// FUNCTION: LEGOBATMAN 0x00404ab0
// from saga-pc legoapi/control_setup.cpp
u8 PC_CONTROL_SCREEN::HasMissingBindings(void) {
  for (i32 player = 0; player < player_count; ++player) {
    if (ports[player] < 0 || original_ports[player] < 0) {
      continue;
    }
    for (i32 row = 0; row < row_count; ++row) {
      PC_CONTROL_ITEM *item = rows[row].items;
      for (i32 index = 0; index < rows[row].count; ++index, ++item) {
        if (item->kind != 0) {
          continue;
        }
        i32 blocked = 0;
        if (player == 0) {
          if (item->flags & 0x20) {
            blocked = 1;
          }
        } else if (player == 1) {
          if (item->flags & 0x40) {
            blocked = 1;
          }
        } else {
          blocked = 1;
        }
        if (blocked) {
          continue;
        }
        if (item->flags & 8) {
          continue;
        }
        if (!PcInputBindingPresent(0, item->command, 1, player)) {
          return 1;
        }
      }
    }
  }
  return 0;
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

// FUNCTION: LEGOBATMAN 0x00404c10
// does not compile yet: C2065: 'PC_CONTROL_ITEM_UNBOUND_PLAYER1' : undeclared
// identifier from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::AdvanceSelection(PC_CONTROL_ROW *row) {
  PC_CONTROL_ITEM *items = row->items;
  for (;;) {
    if (!(drop_in && items[row->selected].label != 0) &&
        !(selected_player == 0 && (items[row->selected].flags & 0x20)) &&
        !(selected_player == 1 && (items[row->selected].flags & 0x40)) &&
        !(items[row->selected].flags & 0x80)) {
      return;
    }
    if (++row->selected >= row->count) {
      row->selected = 0;
    }
  }
}

struct VUFNT;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);
extern VUFNT *g_unk029f3f30;
struct PcFontGlyph {
  u32 a;
  u32 b;
  f32 width;
};
struct PcFontView {
  char pad0[0x14];
  f32 height;
  char pad1[0x1c];
  PcFontGlyph *glyphs;
};
// FUNCTION: LEGOBATMAN 0x00404c90
extern "C" void PcControlFontScale(VUFNT *fontp, f32 width, f32 height, f32 *sx,
                                   f32 *sy) {
  if (!fontp) {
    fontp = g_unk029f3f30;
  }
  if (!fontp) {
    return;
  }
  PcFontView *font = (PcFontView *)fontp;
  u16 glyph = NuQFntEncodeUnicodeChar(fontp, 'M');
  if (glyph != 0xffff) {
    *sx = (f32)(width * 7.0 / font->glyphs[glyph].width);
    *sy = (f32)(height * 18.0 / font->height);
  } else {
    f32 scale = (f32)(height * 18.0 / font->height);
    *sy = scale;
    *sx = scale / height;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x00404d30
u32 PC_CONTROL_SCREEN::ScaleColour(f32 brightness, f32 alpha, u32 colour) {
  f32 a = (colour >> 24) * alpha;
  if (a > 255.0) {
    a = 255.0f;
  }
  f32 r = (colour & 0xff) * brightness;
  if (r > 255.0) {
    r = 255.0f;
  }
  f32 g = ((colour >> 8) & 0xff) * brightness;
  if (g > 255.0) {
    g = 255.0f;
  }
  f32 b = ((colour >> 16) & 0xff) * brightness;
  if (b > 255.0) {
    b = 255.0f;
  }
  return (((i32)b & 0xff) << 16) | ((i32)a << 24) | (((i32)g & 0xff) << 8) |
         ((i32)r & 0xff);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x00404e90
u32 PC_CONTROL_SCREEN::ScaleAlpha(f32 alpha, u32 colour) {
  f32 scaled = (colour >> 24) * alpha;
  if (scaled > 255.0) {
    scaled = 255.0f;
  }
  return ((u32)scaled << 24) | (colour & 0xffffff);
}

void FUN_006f5b20(i32 a, i32 b, void *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

// STUB: LEGOBATMAN 0x00404f30
void PC_CONTROL_SCREEN::DrawDeadzone(f32 x, f32 y, f32 z, f32 width, f32 height,
                                     f32 brightness, f32 alpha,
                                     f32 deadzone_value) {
  f32 xmw, xpw, ymh, ypn;
  u32 colour = ScaleAlpha(alpha * opacity, 0x40c88080);
  FUN_006f5b20(13, 5, material);
  NuPrim2DAddCLR(colour);
  ymh = y - height;
  xmw = x - width;
  NuPrim2DAddXYZ(xmw, ymh, z);
  NuPrim2DAddCLR(colour);
  ypn = y + height;
  NuPrim2DAddXYZ(xmw, ypn, z);
  NuPrim2DAddCLR(colour);
  xpw = x + width;
  NuPrim2DAddXYZ(xpw, ymh, z);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(xpw, ypn, z);
  NuPrimFlushCount();
  f32 step = (f32)(width / 20.0);
  f32 half_height = (f32)(height * 0.5);
  f32 offset = 0.0f;
  i32 a = (i32)(alpha * 96.0);
  FUN_006f5b20(14, 5, material);
  colour = ScaleAlpha(opacity, (a << 24) | 0xc8c8c8);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x, y, z);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x, y, z);
  u32 major = ScaleAlpha(opacity, (a << 24) | 0xffc864);
  u32 minor = ScaleAlpha(opacity, (a << 24) | 0xff9678);
  height = (f32)(height * 0.800000011920929);
  for (i32 i = 0; i < 20; ++i) {
    f32 tick = height;
    colour = major;
    if (i & 3) {
      tick = half_height;
      colour = minor;
    }
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x + offset, y + tick, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x + offset, y - tick, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x - offset, y + tick, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x - offset, y - tick, z);
    offset += step;
  }
  NuPrimFlushCount();
  f32 radius = (f32)(width * deadzone_value / 100.0);
  colour = ScaleColour(brightness, opacity, 0x400000c8);
  FUN_006f5b20(13, 5, material);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x - radius, y - half_height, z);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x - radius, y + half_height, z);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x + radius, y - half_height, z);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x + radius, y + half_height, z);
  NuPrimFlushCount();
}

void FUN_006f5b20(i32 a, i32 b, void *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

// FUNCTION: LEGOBATMAN 0x00405430
void PC_CONTROL_SCREEN::DrawBarMeter(f32 x, f32 y, f32 z, f32 width, f32 height,
                                     f32 brightness, f32 bars, f32 level) {
  f32 base = height * 0.5f;
  u32 colour = ScaleAlpha(opacity * brightness, 0x40c88080);
  FUN_006f5b20(13, 5, material);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x - width, y - base, z);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x - width, y + base, z);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x + width, y - height, z);
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x + width, y + height, z);
  NuPrimFlushCount();
  f32 step = (width + width) / bars;
  i32 i = 0;
  f32 rise = (f32)(height - base) / bars;
  f32 left = x - width;
  step += 0.20000000298023224 * step / bars;
  i32 count = level;
  for (; i < count; ++i) {
    colour = ScaleColour((i * 0.05000000074505806 + brightness), opacity,
                         0x804040c8);
    FUN_006f5b20(13, 5, material);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(left, y - base, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(left, y + base, z);
    NuPrim2DAddCLR(colour);
    f32 right = left + step * 0.800000011920929;
    f32 top = base + rise * 0.800000011920929;
    NuPrim2DAddXYZ(right, y - top, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(right, y + top, z);
    NuPrimFlushCount();
    base += rise;
    left += step;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004057c0
void PC_CONTROL_SCREEN::ClearTextKeys(void) {
  for (i32 i = 0; i < 12; ++i) {
    text[i].key = 0;
  }
}

i32 NuStrLen(const char *text);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004057f0
u32 PC_CONTROL_SCREEN::HashString(const char *string) {
  i32 count = NuStrLen(string);
  if (!count) {
    return 0;
  }
  i32 prefix = (u32)string & 3;
  if (prefix > count) {
    prefix = count;
  }
  u32 hash = 0;
  for (i32 i = 0; i < prefix; ++i) {
    hash = (hash << 8) | (i8)*string++;
  }
  count -= prefix;
  i32 tail = count & 3;
  count -= tail;
  for (i32 i = 0; i < count; i += 4) {
    hash = (hash & 0x80000000) ? (hash << 1) | 1 : hash << 1;
    hash ^= *(const u32 *)string;
    string += 4;
  }
  if (tail) {
    u32 value = 0;
    for (i32 i = 0; i < tail; ++i) {
      value = (value << 8) | (i8)*string++;
    }
    hash = ((hash & 0x80000000) ? (hash << 1) | 1 : hash << 1) ^ value;
  }
  return hash;
}

void TextDecode(char *source, u8 *destination);

i32 NuStrCpy(char *dst, const char *src);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
// FUNCTION: LEGOBATMAN 0x004058c0
void PC_CONTROL_SCREEN::QueueText(char *string, f32 x, f32 y, f32 z,
                                  i32 alignment, f32 sx, f32 sy, u32 colour,
                                  f32 brightness, f32 wrap, u32 key) {
  char decoded[0x400];
  if (!string || !*string) {
    return;
  }
  TextDecode(string, (u8 *)decoded);
  if (!key) {
    key = HashString(decoded);
    key = PcInputMixConfigurationHash(key, *(i32 *)&x);
    key = PcInputMixConfigurationHash(key, *(i32 *)&y);
  }
  i32 index;
  for (index = 0; index < 12; ++index) {
    if (text[index].key == key) {
      break;
    }
  }
  if (index == 12) {
    for (index = 0; index < 12; ++index) {
      if (!text[index].key) {
        text[index].fade = 0;
        text[index].key = key;
        break;
      }
    }
    if (index == 12) {
      return;
    }
  }
  NuStrCpy(text[index].text, decoded);
  text[index].colour = ScaleColour(brightness, 1.0f, colour);
  text[index].x = x;
  text[index].y = y;
  text[index].z = z;
  text[index].alignment = (i8)alignment;
  text[index].refreshed = 1;
  text[index].x_scale = sx;
  text[index].y_scale = sy;
  text[index].wrap_width = wrap;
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

extern PC_CONTROL_ITEM *PcControlRows[];
extern const char *PcControlText[];
extern i16 *PcControlTextIds[];
extern char **TTab;
extern PC_CONTROL_SCREEN PcControlScreen;
// FUNCTION: LEGOBATMAN 0x00405b60
void PcControlRegister(PC_CONTROL_CONFIG *config, VARIPTR *buffer,
                       VARIPTR *end) {
  if (!config->rows) {
    config->rows = PcControlRows;
  }
  for (i32 i = 0; i < 45; ++i) {
    PcControlText[i] = TTab[*PcControlTextIds[i]];
    if (!PcControlText[i]) {
      PcControlText[i] = "????";
    }
  }
  PcControlScreen.Register(config, buffer, end);
}

// FUNCTION: LEGOBATMAN 0x00405c80
i32 PC_CtrlConfigGetPlayerPort(i32 player) {
  if (player < 0)
    return -1;
  extern i32 pc_ctrl_port[];
  return pc_ctrl_port[player];
}

extern "C" void *PcInput_FindConfig(u8 mask, i32 port, i32 key);
extern "C" i32 PcInput_GetValue_0051ff80();
extern "C" i32 PcInputIsMouseDevice(i32 port);
extern "C" i32 PcInputIsJoystickDevice(i32 port);

// FUNCTION: LEGOBATMAN 0x00405ca0
void PC_CONTROL_SCREEN::RefreshItems(void) {
  void *configuration = 0;
  for (i32 i = 0; i < 2; ++i) {
    configuration = PcInput_FindConfig(1, ports[selected_player], i);
    if (configuration) {
      break;
    }
  }
  PC_CONTROL_ROW *row;
  for (i32 r = 0; r < row_count; ++r) {
    row = &rows[r];
    PC_CONTROL_ITEM *item = row->items;
    for (i32 i = 0; i < row->count; ++i, ++item) {
      item->flags &= 0x1f;
      if (item->kind == 4) {
        if (ports[selected_player] < 0 &&
            (item->label == 0x28 || item->label == 0x2b)) {
          item->flags |= 0x80;
        }
        if (item->label == 0x28 && !configuration) {
          item->flags |= 0x80;
        }
        if (item->label == 0x2b &&
            !PcInput_PortIsKeyboard(ports[selected_player])) {
          item->flags |= 0x80;
        }
      }
      if (drop_in && item->kind == 4 && item->label != 0) {
        item->flags |= 0x20 | 0x40 | 0x80;
      }
      if (item->kind == 2) {
        if (!PcInputIsJoystickDevice(ports[0])) {
          item->flags |= 0x20;
        }
        if (!PcInputIsJoystickDevice(ports[1])) {
          item->flags |= 0x40;
        }
      }
      if (item->kind == 0) {
        item->unbound_player1 = ports[0] < 0;
        item->unbound_player2 = ports[1] < 0;
        item->unbound_selected = ports[selected_player] < 0;
        if ((item->flags & 7) == 1) {
          item->label = 7;
        }
        if ((item->flags & 7) == 2) {
          item->label = 8;
        }
        if ((item->flags & 7) == 3) {
          item->label = 9;
        }
        if ((item->flags & 7) == 4) {
          item->label = 10;
        }
        if ((item->flags & 7) == 1 || (item->flags & 7) == 2) {
          if (PcInputIsMouseDevice(ports[0])) {
            item->flags |= 0x20;
          }
          if (PcInputIsMouseDevice(ports[1])) {
            item->flags |= 0x40;
          }
        }
        if (PcInputIsMouseDevice(ports[selected_player])) {
          if ((item->flags & 7) == 3) {
            item->label = 0x29;
          }
          if ((item->flags & 7) == 4) {
            item->label = 0x2a;
          }
        }
        i32 (*filter)(i32, i32) =
            (i32 (*)(i32, i32))PcInput_GetValue_0051ff80();
        if (filter) {
          if (!filter(ports[0], item->command)) {
            item->flags |= 0x20;
          }
          if (!filter(ports[1], item->command)) {
            item->flags |= 0x40;
          }
        }
        if (item->flags & 8) {
          if (PcInput_PortIsKeyboard(ports[0])) {
            item->flags |= 0x20;
          }
          if (PcInput_PortIsKeyboard(ports[1])) {
            item->flags |= 0x40;
          }
        }
      }
      if (item->kind == 2) {
        i32 player = selected_player;
        if (!player) {
          if (item->flags & 0x20) {
            player = 1;
          }
        } else if (item->flags & 0x40) {
          --player;
        }
        item->label = 0x22;
        if (PcInput_PortIsKeyboard(ports[player])) {
          item->label = 0x23;
        }
      }
      if (((item->flags & 0x20) && selected_player == 0) ||
          ((item->flags & 0x40) && selected_player != 0)) {
        item->flags |= 0x80;
      }
    }
  }
  AdvanceSelection(row);
}

struct FRAME_PAD {
  char pad0[0x70];
  u32 digital_buttons; // 0x70
  char pad74[0x92 - 0x74];
  u8 analog_left_x; // 0x92
  u8 analog_left_y; // 0x93
};

extern "C" {
// GLOBAL: LEGOBATMAN 0x009be458
extern u32 PcControlButtons;
// GLOBAL: LEGOBATMAN 0x009be45c
extern i32 PcControlPulseAngle;
// GLOBAL: LEGOBATMAN 0x009be460
extern f32 PcControlRepeat[2];
// GLOBAL: LEGOBATMAN 0x009be46c
extern u32 PcControlHeld[2];
// GLOBAL: LEGOBATMAN 0x009be478
extern u32 PcControlPressed[2];
}
extern "C" i32 PcInput_GetCtrlStringPlayer(void);
extern "C" i32 NuKeyboard(i32 key);
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot);
void PcInput_SelectConfiguration(i32 a, i32 b, i32 c);
i32 PcInput_BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value);
void PcInputForward521f40(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f, i32 g,
                          i32 h);
extern "C" void FUN_005226d0(i32 bank, i32 bank_count);
extern "C" void PcInputInstallConfig(void *config, i32 port, i32 key, i32 a,
                                     i32 b);
extern "C" i32 PcInputCapturedPort(void);
extern "C" void PcInputSetCapturedPort(i32 port);
extern "C" void PcInputSuppressKeyOne(u8 key);
extern "C" void PcInputResetMouseMotion(void);
extern "C" i32 NuPadGetDeadzoneByPortPS(i32 port);
extern "C" i32 PcInputAlternateDeadzone(i32 port);
void PcInput_Call520220(i32 a, i32 b);
void NuPadMapPlayerToPort(i32 player, i32 port);

// STUB: LEGOBATMAN 0x00406050
i32 PC_CONTROL_SCREEN::Update(FRAME_PAD *first, FRAME_PAD *second, f32 dt) {
  i32 device = PcInput_GetCtrlStringPlayer();
  if (device < 0) {
    device = 0;
  }
  elapsed = dt;
  active = 1;
  switch (phase) {
  case 0:
    active = 0;
    return 0;
  case 1:
    fade = fade + dt;
    if (fade > 1.0f) {
      fade = 1.0f;
      phase = 2;
    }
    opacity = fade;
    break;
  case 4:
    phase = 3;
    return 4;
  case 3:
    fade = fade - dt;
    if (fade < 0.0f) {
      PcInputSuppressKeyOne(0);
      fade = 0.0f;
      phase = 0;
      active = 0;
      for (i32 i = 0; i < player_count; ++i) {
        saved_ports[i] = ports[i];
      }
      if (result == 3) {
        if (config_hash != (u32)HashConfiguration()) {
          SaveConfiguration();
        }
        for (i32 i = 0; i < player_count; ++i) {
          if (original_ports[i] >= 0) {
            NuPadMapPlayerToPort(i, ports[i]);
          }
        }
      }
      return result;
    }
    opacity = fade;
    break;
  case 2: {
    FRAME_PAD *pads[2] = {first, second};
    u32 buttons[2];
    i32 escape = NuKeyboard(1);
    for (i32 i = 0; i < player_count; ++i) {
      FRAME_PAD *pad = pads[i];
      PcControlPressed[i] = 0;
      if (pad) {
        buttons[i] = pad->digital_buttons;
        if (pad->analog_left_y > 0xe0) {
          buttons[i] |= 0x4000;
        }
        if (pad->analog_left_y < 0x20) {
          buttons[i] |= 0x1000;
        }
        if (pad->analog_left_x > 0xe0) {
          buttons[i] |= 0x2000;
        }
        if (pad->analog_left_x < 0x20) {
          buttons[i] |= 0x8000;
        }
        if (buttons[i] == PcControlHeld[i] && buttons[i]) {
          PcControlRepeat[i] = PcControlRepeat[i] - elapsed;
          if (PcControlRepeat[i] <= 0.0f) {
            PcControlPressed[i] = PcControlHeld[i];
            PcControlRepeat[i] =
                (f32)(PcControlRepeat[i] + 0.10000000149011612);
          }
        } else {
          PcControlHeld[i] = buttons[i];
          PcControlRepeat[i] = 0.5f;
          PcControlPressed[i] = buttons[i];
        }
      }
    }
    PcControlPulseAngle += (i32)(elapsed * 65535.0);
    pulse_level = (f32)((f32)(NuSinApprox(PcControlPulseAngle) + 1.0) * 0.5);
    PcControlButtons = PcControlPressed[device];
    if (!WaitForRelease()) {
      return active;
    }
    PC_CONTROL_ROW *row = &rows[selected_row];
    switch (capture_state) {
    case 2:
      if (escape) {
        if (play_sound) {
          play_sound(0);
        }
        capture_state = 0;
        release_frames = release_reset = 3;
        PcInputResetMouseMotion();
      } else {
        i32 kind;
        i32 value;
        i32 port = PcInput_ScanForAnyInput(0, 0x1a, &kind, &value, 1);
        port = PcInput_RemapVirtualKeyboard(port, selected_player);
        if (port >= 0) {
          release_frames = release_reset = 3;
          PcInputResetMouseMotion();
          if (PortAllowed(selected_player, port, 1)) {
            if (play_sound) {
              play_sound(2);
            }
            ports[selected_player] = port;
            PcInput_SelectConfiguration(port, selected_player, selected_player);
            if (PcInput_PortIsKeyboard(port)) {
              PcInput_Call520220(selected_player, player_count);
            }
            capture_state = 0;
            if (!HasMissingBindings()) {
              missing_binding = 0;
            }
            deadzone[selected_player] = (f32)NuPadGetDeadzoneByPortPS(port);
            if (PcInput_PortIsKeyboard(port)) {
              keyboard_deadzone = (f32)PcInputAlternateDeadzone(port);
            }
            RefreshItems();
          } else if (play_sound) {
            play_sound(6);
          }
        }
      }
      break;
    case 1:
      if (escape) {
        if (play_sound) {
          play_sound(0);
        }
        capture_state = 0;
        release_frames = release_reset = 3;
        PcInputResetMouseMotion();
      } else {
        i32 kind;
        i32 value;
        i32 port = PcInput_ScanForAnyInput(0, 0x13, &kind, &value, 1);
        port = PcInput_RemapVirtualKeyboard(port, selected_player);
        if (port >= 0 && port == ports[selected_player]) {
          if (PcInput_BindingAvailable(selected_player, player_count, kind,
                                       value)) {
            PcInputForward521f40(row->items[row->selected].command, port, kind,
                                 value, 1, 1, selected_player, 0);
            PcInput_Call520220(selected_player, player_count);
            FUN_005226d0(selected_player, player_count);
          }
          capture_state = 0;
          release_frames = release_reset = 3;
          PcInputResetMouseMotion();
          if (!HasMissingBindings()) {
            missing_binding = 0;
          }
        }
      }
      break;
    case 4:
      if (PcControlButtons & 0x3000) {
        keyboard_deadzone = (f32)(keyboard_deadzone + 1.0);
        i32 sound = 5;
        if (keyboard_deadzone > 10.0f) {
          keyboard_deadzone = 10.0f;
          sound = 6;
        }
        if (play_sound) {
          play_sound(sound);
        }
      }
      if (PcControlButtons & 0xc000) {
        keyboard_deadzone = (f32)(keyboard_deadzone - 1.0);
        i32 sound = 5;
        if (keyboard_deadzone < 1.0f) {
          keyboard_deadzone = 1.0f;
          sound = 6;
        }
        if (play_sound) {
          play_sound(sound);
        }
      }
      if (escape) {
        if (play_sound) {
          play_sound(0);
        }
        keyboard_deadzone = saved_keyboard_deadzone;
        capture_state = 0;
        release_frames = release_reset = 3;
        PcInputResetMouseMotion();
      }
      if (PcControlButtons & 0x40) {
        if (play_sound) {
          play_sound(1);
        }
        capture_state = 0;
        release_frames = release_reset = 3;
        PcInputResetMouseMotion();
      }
      break;
    case 3:
      if (PcControlButtons & 0x3000) {
        deadzone[selected_player] = (f32)(deadzone[selected_player] + 5.0);
        i32 sound = 4;
        if (deadzone[selected_player] > 100.0) {
          deadzone[selected_player] = 100.0f;
          sound = 6;
        }
        if (play_sound) {
          play_sound(sound);
        }
      }
      if (PcControlButtons & 0xc000) {
        deadzone[selected_player] = (f32)(deadzone[selected_player] - 5.0);
        i32 sound = 4;
        if (deadzone[selected_player] < 16.0f) {
          deadzone[selected_player] = 16.0f;
          sound = 6;
        }
        if (play_sound) {
          play_sound(sound);
        }
      }
      if (escape) {
        if (play_sound) {
          play_sound(0);
        }
        deadzone[selected_player] = saved_deadzone[selected_player];
        capture_state = 0;
        release_frames = release_reset = 3;
        PcInputResetMouseMotion();
      }
      if (PcControlButtons & 0x40) {
        if (play_sound) {
          play_sound(1);
        }
        capture_state = 0;
        release_frames = release_reset = 3;
        PcInputResetMouseMotion();
      }
      break;
    case 0: {
      if (!drop_in) {
        if (PcControlButtons & 0x2000) {
          if (play_sound) {
            play_sound(3);
          }
          if (++selected_player >= player_count) {
            selected_player = 0;
          }
          RefreshItems();
          AdvanceSelection(row);
        }
        if (PcControlButtons & 0x8000) {
          if (play_sound) {
            play_sound(3);
          }
          if (--selected_player < 0) {
            selected_player = player_count - 1;
          }
          RefreshItems();
          AdvanceSelection(row);
        }
        if (PcControlButtons & 0x4000) {
          if (play_sound) {
            play_sound(3);
          }
          if (++row->selected >= row->count) {
            row->selected = 0;
          }
          AdvanceSelection(row);
        }
        if (PcControlButtons & 0x1000) {
          if (play_sound) {
            play_sound(3);
          }
          do {
            if (--row->selected < 0) {
              row->selected = row->count - 1;
            }
          } while ((selected_player == 0 &&
                    (row->items[row->selected].flags & 0x20)) ||
                   (selected_player == 1 &&
                    (row->items[row->selected].flags & 0x40)) ||
                   (row->items[row->selected].flags & 0x80));
        }
      }
      if ((PcControlButtons & 0x20) || escape) {
        if (play_sound) {
          play_sound(0);
        }
        phase = 3;
        result = 2;
      } else if (PcControlButtons & 0x40) {
        PC_CONTROL_ITEM *item = &row->items[row->selected];
        switch (item->kind) {
        case 4:
          if (play_sound) {
            play_sound(2);
          }
          switch (item->label) {
          case 43: {
            i32 player = PcInputCapturedPort();
            if (player >= 0 && PcInputIsMouseDevice(ports[player])) {
              ++ports[player];
              PcInput_SelectConfiguration(ports[player], player, player);
            }
            ++player;
            if (player >= player_count) {
              player = -1;
            } else {
              i32 found = 1;
              if (!PcInput_PortIsKeyboard(ports[player])) {
                ++player;
                if (player >= player_count) {
                  player = -1;
                  found = 0;
                } else if (!PcInput_PortIsKeyboard(ports[player])) {
                  found = 0;
                }
              }
              if (found) {
                if (!PcInputIsMouseDevice(ports[player])) {
                  --ports[player];
                }
                PcInput_SelectConfiguration(ports[player], player, player);
              }
            }
            PcInputSetCapturedPort(player);
            RefreshItems();
            break;
          }
          case 40: {
            i32 key = selected_player;
            for (i32 attempt = 0; attempt < 2; ++attempt) {
              void *config = PcInput_FindConfig(1, ports[selected_player], key);
              if (config) {
                PcInputInstallConfig(config, ports[selected_player],
                                     selected_player, 1, selected_player);
                PcInput_Call520220(selected_player, player_count);
                deadzone[selected_player] =
                    (f32)NuPadGetDeadzoneByPortPS(ports[selected_player]);
                break;
              }
              if (++key == 2) {
                key = 0;
              }
            }
            break;
          }
          case 3:
            release_frames = release_reset = 3;
            PcInputResetMouseMotion();
            capture_state = 2;
            break;
          case 1:
            if (play_sound) {
              play_sound(0);
            }
            phase = 3;
            result = 2;
            break;
          case 0:
            if (ports[selected_player] == -1) {
              if (play_sound) {
                play_sound(1);
              }
              phase = 3;
            }
            missing_binding = HasMissingBindings();
            if (!missing_binding) {
              result = 3;
              phase = 3;
              if (play_sound) {
                play_sound(1);
              }
            } else if (play_sound) {
              play_sound(6);
            }
            break;
          }
          break;
        case 2:
          if (!ItemAllowsBinding(row, row->selected, selected_player)) {
            if (play_sound) {
              play_sound(6);
            }
            break;
          }
          if (play_sound) {
            play_sound(2);
          }
          release_frames = release_reset = 3;
          PcInputResetMouseMotion();
          if (PcInput_PortIsKeyboard(ports[selected_player])) {
            capture_state = 4;
            saved_keyboard_deadzone = keyboard_deadzone;
          } else {
            saved_deadzone[selected_player] = deadzone[selected_player];
            capture_state = 3;
          }
          break;
        case 0:
          if (!ItemAllowsBinding(row, row->selected, selected_player)) {
            if (play_sound) {
              play_sound(6);
            }
            break;
          }
          if (play_sound) {
            play_sound(2);
          }
          release_frames = release_reset = 3;
          PcInputResetMouseMotion();
          capture_state = 1;
          break;
        }
      }
      break;
    }
    }
    break;
  }
  }
  for (i32 r = 0; r < row_count; ++r) {
    for (i32 i = 0; i < rows[r].count; ++i) {
      PC_CONTROL_ITEM *item = &rows[r].items[i];
      if (r == selected_row && i == rows[r].selected) {
        item->pulse = (f32)(item->pulse + elapsed * 8.0);
        if (item->pulse > 1.0f) {
          item->pulse = 1.0f;
        }
      } else if (item->pulse > 0.0f) {
        item->pulse = (f32)(item->pulse - elapsed * 8.0);
        if (item->pulse < 0.0f) {
          item->pulse = 0.0f;
        }
      }
    }
  }
  return active;
}

extern "C" void NuQFntSetPointSize(struct vufnt_s *font, f32 w, f32 h);
extern "C" f32 NuQFntHeight(struct vufnt_s *font);
extern "C" void NuQFntSet(struct vufnt_s *font);
extern "C" void NuQFntSetScale(struct vufnt_s *font, f32 x, f32 y);
extern "C" void NuQFntSetScale2d(struct vufnt_s *font, f32 x, f32 y);
extern "C" f32 NuQFntBaseline(struct vufnt_s *font);
f32 FUN_007106b0(struct vufnt_s *font, char *string);
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern "C" i32 PcControlWrapText(char *string, f32 max_width);

// FUNCTION: LEGOBATMAN 0x00406f60
f32 PC_CONTROL_SCREEN::DrawText(char *string, f32 x, f32 y, f32 z,
                                i32 alignment, f32 sx, f32 sy, u32 colour,
                                i32 mode, f32 wrap) {
  f32 scale_x;
  f32 scale_y;
  NuQFntSet(font);
  PcControlFontScale((VUFNT *)font, x_scale * sx, y_scale * sy, &scale_x,
                     &scale_y);
  NuQFntSetScale(font, scale_x, scale_y);
  NuQFntSetScale2d(font, scale_x, scale_y);
  f32 height = NuQFntHeight(font);
  f32 baseline = NuQFntBaseline(font);
  y += baseline;
  if (wrap != 0.0f) {
    f32 length = FUN_007106b0(font, string);
    if (length > wrap) {
      scale_x = wrap * scale_x / length;
    }
  }
  colour = ScaleAlpha(opacity, colour);
  FUN_006c2fd0(string, x, y, z, scale_x, scale_y, 1.0f, alignment, colour,
               colour >> 8, colour >> 16, colour >> 24);
  return height;
}
extern "C" char *NuStrChr(char *s, char c);

// FUNCTION: LEGOBATMAN 0x00407130
// from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::DrawQueuedText(f32 delta) {
  delta += delta;
  PC_CONTROL_TEXT *entry = text;
  for (i32 i = 0; i < 12; ++i, ++entry) {
    if (!entry->key) {
      continue;
    }
    f32 x = entry->x;
    f32 y = entry->y;
    u32 colour = entry->colour;
    f32 sx = entry->x_scale;
    f32 sy = entry->y_scale;
    i32 alignment = entry->alignment;
    if (!entry->refreshed) {
      entry->fade -= delta;
      if (entry->fade < 0.0f) {
        entry->key = 0;
        continue;
      }
    } else {
      entry->refreshed = 0;
      entry->fade += delta;
      if (entry->fade > 1.0f) {
        entry->fade = 1.0f;
      }
    }
    colour = ScaleAlpha(entry->fade, colour);
    if (entry->wrap_width > 0.0f) {
      NuQFntSetPointSize(font, x_scale * sx, y_scale * sy);
      f32 spacing = (f32)(NuQFntHeight(font) * 0.800000011920929);
      i32 lines = PcControlWrapText(entry->text, entry->wrap_width);
      f32 line_y = (f32)(y - lines * spacing * 0.5);
      char *line = entry->text;
      for (i32 j = 0; j < lines; ++j) {
        char *end = NuStrChr(line, '\n');
        if (end) {
          *end = 0;
        }
        DrawText(line, x, line_y, 0.0f, alignment, sx, sy, colour, 1, 0.0f);
        if (end) {
          *end = ' ';
          line_y += spacing;
          line = end + 1;
        }
      }
    } else {
      DrawText(entry->text, x, y, 0.0f, alignment, sx, sy, colour, 1, 0.0f);
    }
  }
}

extern "C" void NuQFntPushPrintMode(u32 mode);
extern "C" void NuQFntPopPrintMode(void);
extern "C" void NuQFntPushCoordinateSystem(i32 mode);
extern "C" void NuQFntPopCoordinateSystem(void);
void SetUnk00ad7470(i32 v);
// GLOBAL: LEGOBATMAN 0x0099efe4
extern f32 TextScaleX;
// GLOBAL: LEGOBATMAN 0x0099efe8
extern f32 TextScaleY;
extern "C" char *PcInputDeviceName(i32 port);
extern "C" void PcInputSetMouseField(i32 value);
extern "C" i32 PcInputCapturedPort(void);
extern "C" i32 PcInputForward5219d0(i32 port, i32 command, char *buffer, i32 a,
                                    i32 b, i32 c, i32 d, i32 e);
extern "C" i32 NuSPrintf(char *buf, char *fmt, ...);

// STUB: LEGOBATMAN 0x00407430
// from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::Draw(void) {
  u32 missing_colour = 0;
  if (!active) {
    return;
  }
  f32 left = 0.0f;
  f32 right = 0.0f;
  f32 old_x = TextScaleX;
  f32 old_y = TextScaleY;
  TextScaleX = TextScaleY = 1.0f;
  SetUnk00ad7470(2);
  if (draw_background) {
    draw_background(0.0f, 0.0f, fade);
  }
  f32 label_x = 0.0f;
  f32 brightness = 1.0f;
  if (player_count > 1) {
    left = (f32)(label_x - 0.6499999761581421);
    right = (f32)(label_x + 0.6499999761581421);
  }
  f32 primary;
  f32 secondary;
  if (selected_player == 0) {
    primary = -0.65f;
    secondary = 0.65f;
  } else {
    primary = 0.65f;
    secondary = -0.65f;
  }
  NuQFntPushPrintMode(2);
  NuQFntPushCoordinateSystem(3);
  NuPrimPushCoordSystemInline(1);
  i32 port0 = ports[0];
  i32 port1 = ports[1];
  if (player_count == 1) {
    label_x = 0.3f;
  }
  DrawText((char *)PcControlText[2], 0.0f, 0.97f, 0.0f, 0x40, 2.0f, 2.0f,
           0x80ff2080, 2, 0.0f);
  f32 pulse = (f32)(pulse_level * 0.5 + 0.5);
  if (missing_binding) {
    missing_colour = ScaleColour(pulse, pulse, 0x800000ff);
  }
  u32 selected_colour = ScaleColour(pulse, pulse, 0x80c0c0c0);
  u32 capture_colour = ScaleColour(pulse, pulse, 0x80c0c000);
  for (i32 r = 0; r < row_count; ++r) {
    PC_CONTROL_ROW *row = &rows[r];
    PC_CONTROL_ITEM *item = row->items;
    i32 previous_kind = -1;
    u32 player0_colour;
    u32 player1_colour;
    if (selected_player == 0) {
      player0_colour = 0x80a0a0a0;
      player1_colour = 0x80303030;
    } else {
      player0_colour = 0x80303030;
      player1_colour = 0x80a0a0a0;
    }
    if (drop_in) {
      player0_colour = player1_colour = 0x80a0a0a0;
    }
    if (capture_state == 2) {
      if (selected_player == 0) {
        player0_colour = capture_colour;
      } else {
        player1_colour = capture_colour;
      }
    }
    u32 heading0 = 0x80808020;
    u32 heading1 = 0x80808020;
    if (!drop_in) {
      if (selected_player == 0) {
        heading0 = ScaleColour(pulse, pulse, heading0);
      } else {
        heading1 = ScaleColour(pulse, pulse, heading1);
      }
    }
    f32 sx;
    f32 sy;
    PcControlFontScale((VUFNT *)font, x_scale, y_scale, &sx, &sy);
    NuQFntSetScale((struct vufnt_s *)font, sx, sy);
    NuQFntSetScale2d((struct vufnt_s *)font, sx, sy);
    f32 line_height = NuQFntHeight((struct vufnt_s *)font);
    f32 y =
        (f32)(0.10000000149011612 - CountPlayerRows(row) * line_height * 0.5);
    f32 device_y = (f32)(y - line_height * 0.699999988079071);
    if (port0 >= 0 || port1 >= 0) {
      if (port0 >= 0) {
        QueueText(PcInputDeviceName(port0), left, device_y, 0.0f, 0x40, 1.4f,
                  0.8f, 0x80208020, 1.0f, 0.6f, 0);
      }
      if (port1 >= 0 && player_count > 1) {
        QueueText(PcInputDeviceName(port1), label_x + 0.65f, device_y, 0.0f,
                  0x40, 1.4f, 0.8f, 0x80208020, 1.0f, 0.6f, 0);
      }
      device_y -= line_height * 2.299999952316284;
    }
    if (player_count > 1) {
      DrawText((char *)PcControlText[23], left, device_y, 0.0f, 0x40, 2.0f,
               1.5f, heading0, 2, 0.0f);
      DrawText((char *)PcControlText[24], label_x + 0.65f, device_y, 0.0f, 0x40,
               2.0f, 1.5f, heading1, 2, 0.0f);
    }
    PcInputSetMouseField(1);
    i32 show_empty0 = 1;
    i32 show_empty1 = 1;
    for (i32 index = 0; index < row->count; ++index, ++item) {
      if ((((item->flags >> 6) & 1) & ((item->flags >> 5) & 1)) != 0) {
        continue;
      }
      u32 binding0 = player0_colour;
      u32 binding1 = player1_colour;
      u32 label_colour = item->kind == 4 ? 0x80408040 : 0x80408080;
      i32 capturing = 0;
      if (capture_state != 2) {
        brightness = (f32)(1.0 + item->pulse * 0.5);
        if (r == selected_row && index == row->selected) {
          if (selected_player == 0) {
            binding0 = selected_colour;
          } else {
            binding1 = selected_colour;
          }
          label_colour = selected_colour;
          if (capture_state == 1) {
            binding0 = player0_colour;
            binding1 = player1_colour;
            if (selected_player == 0) {
              binding0 = capture_colour;
            } else {
              binding1 = capture_colour;
            }
            label_colour = capture_colour;
            capturing = 1;
          }
        }
      }
      if (item->kind == 2) {
        if (capture_state == 3 || capture_state == 4) {
          label_colour = capture_colour;
        }
        for (i32 p = 0; p < player_count; ++p) {
          i32 excluded =
              p == 0 ? (item->flags >> 5) & 1 : (item->flags >> 6) & 1;
          if (ports[p] < 0 || excluded) {
            continue;
          }
          f32 intensity = 1.0f;
          if (p == selected_player && r == selected_row &&
              index == row->selected) {
            intensity = pulse;
          }
          if ((item->flags & 0x80) || p != selected_player) {
            intensity = (f32)(intensity * 0.4000000059604645);
          }
          f32 x = player_count == 2 ? (p == 0 ? left : right)
                                    : (f32)(label_x - 0.6499999761581421);
          if (!PcInput_PortIsKeyboard(ports[p])) {
            DrawDeadzone(
                x, (f32)(y + line_height * 0.699999988079071 * brightness),
                0.0f, 0.25f, (f32)(brightness * 0.019999999552965164),
                intensity, intensity, deadzone[p]);
          }
        }
      }
      if (item->kind == 0) {
        if (missing_binding && !capturing) {
          if (!PcInputBindingPresent(0, item->command, 1, 0)) {
            binding0 = missing_colour;
          }
          if (!PcInputBindingPresent(0, item->command, 1, 1)) {
            binding1 = missing_colour;
          }
        }
        char button[0x40];
        if (port0 >= 0) {
          if (!(item->flags & 0x20)) {
            PcInputForward5219d0(port0, item->command, button, 1, 0, 1, 0, 0);
            DrawText(button, (f32)(label_x - 0.6499999761581421), y, 0.0f, 0x40,
                     2.5f, brightness, binding0, 1, 0.45f);
          }
        } else if (show_empty0) {
          show_empty0 = 0;
          DrawText((char *)PcControlText[6],
                   (f32)(label_x - 0.6499999761581421), 0.0f, 0.0f, 0x40, 2.5f,
                   1.0f, player0_colour, 1, 0.45f);
        }
        if (player_count == 2) {
          if (port1 >= 0) {
            if (!(item->flags & 0x40)) {
              PcInputForward5219d0(port1, item->command, button, 1, 1, 1, 0, 0);
              DrawText(button, (f32)(label_x + 0.6499999761581421), y, 0.0f,
                       0x40, 2.5f, brightness, binding1, 1, 0.45f);
            }
          } else if (show_empty1) {
            show_empty1 = 0;
            DrawText((char *)PcControlText[6],
                     (f32)(label_x + 0.6499999761581421), 0.0f, 0.0f, 0x40,
                     2.5f, 1.0f, player1_colour, 1, 0.45f);
          }
        }
      }
      if (previous_kind != 4 && item->kind == 4) {
        label_x = 0.0f;
        y = -0.65f;
      }
      char formatted[0x70];
      char *label = (char *)PcControlText[item->label];
      f32 width = 0.7f;
      if (item->label == 43) {
        i32 player = PcInputCapturedPort();
        char *who = (char *)PcControlText[44];
        if (player == 0) {
          who = (char *)PcControlText[23];
        } else if (player == 1) {
          who = (char *)PcControlText[24];
        }
        NuSPrintf(formatted, "%s (%s)", label, who);
        label = formatted;
        width = 0.6f;
      }
      if (item->flags & 0x80) {
        label_colour = ScaleAlpha(0.4f, label_colour);
      }
      y += DrawText(label, label_x, y, 0.0f, 0x40, 2.5f, brightness,
                    label_colour, 1, width);
      previous_kind = item->kind;
    }
    PcInputSetMouseField(0);
    char *prompt_left = 0;
    char *prompt_right = 0;
    switch (capture_state) {
    case 0:
      if (!drop_in) {
        prompt_right = (char *)PcControlText[33];
      }
      if (ports[selected_player] >= 0) {
        PC_CONTROL_ITEM *sel = &row->items[row->selected];
        if (sel->kind == 0) {
          if (ItemAllowsBinding(row, row->selected, selected_player)) {
            prompt_left = (char *)PcControlText[25];
          }
        } else if (sel->kind == 2) {
          prompt_left = (char *)PcControlText[32];
        } else {
          prompt_left = (char *)PcControlText[26];
        }
      }
      break;
    case 1:
      prompt_left = (char *)PcControlText[4];
      break;
    case 2:
      prompt_left = (char *)PcControlText[5];
      break;
    case 3:
      prompt_left = (char *)PcControlText[28];
      prompt_right = (char *)PcControlText[29];
      break;
    case 4:
      prompt_left = (char *)PcControlText[30];
      prompt_right = (char *)PcControlText[31];
      break;
    }
    if (prompt_left) {
      QueueText(prompt_left, primary, -0.8f, 0.0f, 0x40, 2.0f, 1.0f, 0x80c0c0c0,
                1.0f, 0.6f, 0);
    }
    if (prompt_right) {
      QueueText(prompt_right, secondary, -0.8f, 0.0f, 0x40, 2.0f, 1.0f,
                0x80c0c0c0, 1.0f, 0.6f, 0);
    }
  }
  DrawQueuedText(elapsed);
  SetUnk00ad7470(0);
  NuPrimPopCoordSystemInline();
  NuQFntPopCoordinateSystem();
  NuQFntPopPrintMode();
  TextScaleX = old_x;
  TextScaleY = old_y;
}

// FUNCTION: LEGOBATMAN 0x004084c0
extern PC_CONTROL_SCREEN PcControlScreen;
i32 PcControlUpdate(struct FRAME_PAD *first, struct FRAME_PAD *second,
                    f32 elapsed) {
  return PcControlScreen.Update(first, second, elapsed);
}

// FUNCTION: LEGOBATMAN 0x004084f0
void PcControlDraw(void) { PcControlScreen.Draw(); }

i32 NuPadUnk006d5df0(i32 i);
extern "C" i32 NuPadGetDeadzoneByPortPS(i32 port);
extern "C" i32 PcInputAlternateDeadzone(i32 port);
extern "C" void PcInputSuppressKeyOne(u8 key);
void PcInput_Call520220(i32 a, i32 b);
extern "C" void PcInputResetMouseMotion(void);
// FUNCTION: LEGOBATMAN 0x00408500
void PC_CONTROL_SCREEN::Initialize(i32 count, i32 player, i32 resolve_bank,
                                   u8 is_drop_in) {
  if (!initialized || active) {
    return;
  }
  if (count <= 0) {
    player_count = 2;
  } else {
    player_count = count;
  }
  if (player >= 0) {
    selected_player = player;
  }
  drop_in = is_drop_in;
  if (drop_in && player_count == 1 && saved_ports[1] >= 0) {
    player_count = 2;
  }
  active = 1;
  missing_binding = 0;
  phase = 1;
  for (i32 i = 0; i < 4; ++i) {
    ports[i] = -1;
    original_ports[i] = -1;
  }
  for (i32 i = 0; i < player_count; ++i) {
    ports[i] = NuPadUnk006d5df0(i);
    original_ports[i] = ports[i];
    if (ports[i] == -1) {
      ports[i] = saved_ports[i];
    } else {
      PcInputCopyBindings(ports[i], 1, i);
      deadzone[i] = (f32)NuPadGetDeadzoneByPortPS(ports[i]);
      if (PcInput_PortIsKeyboard(ports[i])) {
        keyboard_deadzone = (f32)PcInputAlternateDeadzone(ports[i]);
      }
    }
  }
  config_hash = HashConfiguration();
  RefreshItems();
  for (i32 i = 0; i < 12; ++i) {
    text[i].key = 0;
  }
  PcInputSuppressKeyOne(1);
  if (resolve_bank >= 0) {
    PcInput_Call520220(resolve_bank, player_count);
  }
  missing_binding = HasMissingBindings();
  release_reset = 3;
  release_frames = 3;
  PcInputResetMouseMotion();
}

// FUNCTION: LEGOBATMAN 0x004086c0
void PcControlInit(i32 a, i32 b, i32 c, u8 d) {
  PcControlScreen.Initialize(a, b, c, d);
}
