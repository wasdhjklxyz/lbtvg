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

extern u8 *g_unk009c59cc;
extern char g_unk0093cde8[];
extern void *g_unk00ac6f3c;
extern i32 g_unk00960da8, g_unk00960dac, g_unk00960db0, g_unk00960db4,
    g_unk00960dbc, g_unk00960e38, g_unk00960e3c, g_unk00960da4, g_unk00960dc8,
    g_unk00960dcc, g_unk00960d9c, g_unk00960e0c, g_unk00960e08, g_unk00960e68,
    g_unk00960e6c, g_unk00960e70, g_unk00960e74, g_unk00960e78, g_unk00960e7c,
    g_unk00960e80, g_unk00960e84, g_unk00960e8c, g_unk00960e90, g_unk00960e94,
    g_unk00960e98, g_unk00960e9c, g_unk00960ea0, g_unk00960ea4, g_unk00960ea8,
    g_unk00960eac, g_unk00960eb0, g_unk00960eb4, g_unk00960eb8, g_unk00960ebc,
    g_unk00960ec0, g_unk00960ec8, g_unk00960ec4, g_unk00960e88, g_unk00960db8,
    g_unk00960ecc, g_unk00960ed0, g_unk00960ed4;
void HintSys_Setup_005d4d90(void *fn, void *a, void *b, i32 c);
void *Hint_FindHint(i32 id);

// FUNCTION: LEGOBATMAN 0x00477ec0
void FUN_00477ec0(void) {
  g_unk00960da8 = 0x191;
  g_unk00960dac = 0x192;
  g_unk00960db0 = 0x194;
  g_unk00960db4 = 0x195;
  g_unk00960dbc = 0x197;
  g_unk00960e38 = 0x198;
  g_unk00960e3c = 0x19a;
  g_unk00960da4 = 0x1a4;
  g_unk00960dc8 = 0x1a5;
  g_unk00960dcc = 0x1a6;
  g_unk00960d9c = 0x1a8;
  g_unk00960e0c = 0x1a9;
  g_unk00960e08 = 0x1aa;
  g_unk00960e68 = 0x196;
  g_unk00960e6c = 0x199;
  g_unk00960e70 = 0x1ab;
  g_unk00960e74 = 0x1ac;
  g_unk00960e78 = 0x1ad;
  g_unk00960e7c = 0x1ae;
  g_unk00960e80 = 0x1af;
  g_unk00960e84 = 0x1b0;
  g_unk00960e8c = 0x1b2;
  g_unk00960e90 = 0x1b3;
  g_unk00960e94 = 0x1b4;
  g_unk00960e98 = 0x1b5;
  g_unk00960e9c = 0x1b7;
  g_unk00960ea0 = 0x1b6;
  g_unk00960ea4 = 0x1b8;
  g_unk00960ea8 = 0x19c;
  g_unk00960eac = 0x1c0;
  g_unk00960eb0 = 0x1c1;
  g_unk00960eb4 = 0x1bf;
  g_unk00960eb8 = 0x1f1;
  g_unk00960ebc = 0x1e9;
  g_unk00960ec0 = 0x1ea;
  g_unk00960ec8 = 0x1ec;
  g_unk00960ec4 = 0x1ef;
  g_unk00960e88 = 0x1b1;
  g_unk00960db8 = 0x190;
  g_unk00960ecc = 0x1bb;
  g_unk00960ed0 = 0x1bc;
  g_unk00960ed4 = 0x1b9;
  HintSys_Setup_005d4d90(0, g_unk0093cde8, g_unk009c59cc + 0x7bc4, 3);
  g_unk00ac6f3c = Hint_FindHint(g_unk00960e88);
}
