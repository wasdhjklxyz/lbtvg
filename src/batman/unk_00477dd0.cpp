// batman/unk_00477dd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00477dd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00477dd0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>

// TCS layout, from saga-pc legoapi/menus/core/hint.h
typedef struct HINT { // size 0x1c

  union { // size 0xc

    struct {                // size 0xc
      i16 id;               // 0x00
      u8 flags;             // 0x02
      i8 colour_index;      // 0x03
      u32 price;            // 0x04
      f32 display_duration; // 0x08
    };
  }; // 0x00

  f32 repeat_delay; // 0x0c

  union { // size 0x4
    i32 (*update_fn)(struct HINT *);
    u8 unknown_10[4];
  }; // 0x10

  u8 completed;     // 0x14
  u8 unknown_15[3]; // 0x15
  f32 cooldown;     // 0x18
} HINT;

// TCS layout, from saga-pc legoapi/menus/core/hint.h
typedef struct HINTSYS { // size 0x20

  union { // size 0x4
    u8 unknown_0[4];
    void (*draw_fn)(HINT *, i32);
  }; // 0x00

  HINT *hints;         // 0x04
  HINT *active_hint;   // 0x08
  u8 unknownc;         // 0x0c
  u8 state;            // 0x0d
  u8 unknowne[2];      // 0x0e
  u32 *save_bits;      // 0x10
  i32 save_word_count; // 0x14
  f32 display_elapsed; // 0x18
  f32 alpha;           // 0x1c
} HINTSYS;

extern HINTSYS hintsys;

// from saga-pc legogame/gamehint.cpp
// FUNCTION: LEGOBATMAN 0x00477e00
f32 CurrentHintAlpha(void) {
  f32 alpha;
  f32 fade_start;
  if (hintsys.active_hint == NULL) {
    return 0.0f;
  }
  alpha = 1.0f;
  if (hintsys.active_hint->display_duration > 0.0f) {
    fade_start = (f32)((f64)hintsys.active_hint->display_duration - 0.5);
    if (hintsys.display_elapsed >= fade_start) {
      alpha = 1.0f - (hintsys.display_elapsed - fade_start) /
                         (hintsys.active_hint->display_duration - fade_start);
      if (alpha <= 0.0f) {
        alpha = 0.0f;
      }
    }
  }
  return alpha * hintsys.alpha;
}
