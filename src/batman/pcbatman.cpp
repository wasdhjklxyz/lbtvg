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

struct Unk004046a0Mtl {
  char pad0[0x40];
  u32 flags40;
};
struct Unk004046a0Src {
  i32 f0, f4;
  i32 *f8;
  i32 fc;
  const char *f10;
};
struct Unk004046a0 {
  char pad0[0xa];
  u8 b0a;
  char pad0b[0x1c - 0xb];
  i32 f1c;
  char pad20[0x74 - 0x20];
  i32 f74;
  char pad78[0xa0 - 0x78];
  i32 fa0;
  char pada4[0xebc - 0xa4];
  Unk004046a0Mtl *mtl;
  i32 fec0;
  void Init(Unk004046a0Src *src, i32 a, i32 b);
};
extern "C" void PcInputSetBlockedKeys(const char *keys);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 plane);
Unk004046a0Mtl *NuMtlCreate(i32 count);
void NuMtlUpdate(Unk004046a0Mtl *mtl);

// STUB: LEGOBATMAN 0x004046a0
void Unk004046a0::Init(Unk004046a0Src *src, i32 a, i32 b) {
  i32 *list = src->f8;
  f74 = src->f4;
  fec0 = src->fc;
  b0a = 1;
  fa0 = src->f0;
  PcInputSetBlockedKeys(src->f10);
  i32 old = NuMtlSetCurrentRenderPlane(2);
  mtl = NuMtlCreate(1);
  mtl->flags40 = (mtl->flags40 & 0xfffffff1) | 1;
  mtl->flags40 &= 0xffffcfff;
  mtl->flags40 |= 0xc000;
  NuMtlUpdate(mtl);
  NuMtlSetCurrentRenderPlane(old);
  f1c = 0;
  if (list[0] != 0) {
    i32 *e = (i32 *)list[0];
    do {
      *(i32 *)((char *)this + f1c * 12 + 0xac) = (i32)e;
      struct Ent {
        i16 a;
        u8 b;
        u8 c;
        f32 f;
      };
      Ent *en = (Ent *)e;
      i32 n = 0;
      while (en[n].b != 0xff) {
        en[n].f = 0.0f;
        n++;
      }
      *(i32 *)((char *)this + f1c * 12 + 0xa4) = n;
      *(i32 *)((char *)this + (f1c + 0xe) * 12) = 0;
      f1c++;
      e = (i32 *)list[f1c];
    } while (e != 0);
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

extern "C" void NuQFntSetPointSize(struct vufnt_s *font, f32 w, f32 h);
extern "C" f32 NuQFntHeight(struct vufnt_s *font);
i32 FUN_00406f60(char *text, f32 width);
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
      i32 lines = FUN_00406f60(entry->text, entry->wrap_width);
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
