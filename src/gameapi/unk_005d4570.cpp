// gameapi/unk_005d4570.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005d4570
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005d4610
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005d4570(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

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

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4750
i32 Hint_CurrentId(void) {
  return hintsys.active_hint != NULL ? hintsys.active_hint->id : -1;
}

// FUNCTION: LEGOBATMAN 0x005d4770
HINT *Hint_FindHint(i32 id) {
  HINT *h;
  if (id != -1) {
    h = hintsys.hints;
    if (h != NULL) {
      while (h->id != -1) {
        if (h->id == id) {
          return h;
        }
        h++;
      }
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4d70
extern "C" void HintSys_Dismiss(void) {
  hintsys.state = 2;
  hintsys.display_elapsed = 0.0f;
  hintsys.active_hint = NULL;
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4de0
void Hint_CancelCurrent(void) {
  HINT *hint = hintsys.active_hint;
  if (hint != NULL) {
    if (hint->display_duration != 0.0f &&
        (f64)hint->display_duration - 0.5 > hintsys.display_elapsed) {
      hintsys.display_elapsed = (f32)((f64)hint->display_duration - 0.5);
    }
    hint->cooldown = 0.0f;
  }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4e20
void Hint_Reset(void) {
  HINT *hint = hintsys.hints;
  if (hint == NULL) {
    return;
  }
  while (hint->id != -1) {
    hint->cooldown = 0.0f;
    ++hint;
  }
  hintsys.display_elapsed = 0.0f;
  hintsys.state = 2;
  hintsys.alpha = 0.0f;
  hintsys.active_hint = NULL;
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4f20
extern "C" void Hint_SaveBits(i32 index, i32 set) {
  i32 word = index / 32;
  if (word < hintsys.save_word_count) {
    if (set == 1) {
      hintsys.save_bits[word] |= 1 << (index & 31);
    } else {
      hintsys.save_bits[word] &= ~(1 << (index & 31));
    }
  }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4f60
void Hint_SaveGameState(HINT *hint) {
  HINT *candidate;
  i32 index;
  if (hintsys.hints == NULL || hintsys.save_bits == NULL) {
    return;
  }
  for (candidate = hintsys.hints, index = 0; candidate->id != -1;
       ++candidate, ++index) {
    if ((u16)candidate->id == (u16)hint->id) {
      if (index / 32 < hintsys.save_word_count) {
        hintsys.save_bits[index / 32] |= 1u << (index & 31);
      }
      return;
    }
  }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d50c0
void Hint_Draw(i32 viewport) {
  if (hintsys.active_hint != NULL && hintsys.draw_fn != NULL) {
    hintsys.draw_fn(hintsys.active_hint, viewport);
  }
}

void Hint_SetHint(HINT *, i32, i32);

HINT *Hint_FindHint(i32);

extern char **TTab;

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d52a0
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed) {
  HINT *hint;
  if (hintsys.active_hint != NULL && hintsys.active_hint->id == hint_id) {
    return;
  }
  if (hint_id < 0 || TTab[hint_id] == NULL) {
    hintsys.active_hint = NULL;
    return;
  }
  hint = Hint_FindHint(hint_id);
  if (hint != NULL) {
    Hint_SetHint(hint, force, allow_completed);
  }
}
