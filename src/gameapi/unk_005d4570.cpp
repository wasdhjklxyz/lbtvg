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

extern HINT *g_unk00ac6f24;
extern char **TTab;

// FUNCTION: LEGOBATMAN 0x005d47b0
i32 Hint_IsAvailable_005d47b0(i32 id) {
  HINT *h;
  if (g_unk00ac6f24 == NULL || g_unk00ac6f24->id != id) {
    if (id >= 0 && TTab[id] != NULL) {
      h = Hint_FindHint(id);
      if (h != NULL && h->unknown_15[1] == 0 && !(h->cooldown > 0.0f)) {
        return 1;
      }
    }
  }
  return 0;
}

extern i32 g_unk00ac6f20;

// FUNCTION: LEGOBATMAN 0x005d4800
u32 Hint_GetByte16(i32 id) {
  if (g_unk00ac6f20 != 0) {
    HINT *h = Hint_FindHint(id);
    if (h != NULL) {
      return ((u8 *)h)[0x16];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d4830
unsigned int Unk_GetByte16_005d4830(const unsigned char *p) { return p[0x16]; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4d70
extern "C" void HintSys_Dismiss(void) {
  hintsys.state = 2;
  hintsys.display_elapsed = 0.0f;
  hintsys.active_hint = NULL;
}

// from saga-pc legoapi/hint.cpp
extern void *g_unk00ac6f00;
extern i32 g_unk00ac6f20, g_unk00ac6f2c, g_unk00ac6f30;
extern u8 g_unk00ac6f29;
extern f32 g_unk00ac6f34;
void Unk_005d4840(void);

// FUNCTION: LEGOBATMAN 0x005d4d90
void HintSys_Setup_005d4d90(void *fn, i32 a, i32 b, i32 c) {
  g_unk00ac6f00 = fn;
  if (fn == 0) {
    g_unk00ac6f00 = (void *)Unk_005d4840;
  }
  g_unk00ac6f34 = 0.0f;
  g_unk00ac6f20 = a;
  g_unk00ac6f2c = b;
  g_unk00ac6f30 = c;
  g_unk00ac6f29 = 2;
  g_unk00ac6f24 = 0;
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

struct HintEnt005d4ee0 {
  i16 id;
  char pad2[0x12];
  i16 f14;
  u8 f16;
  char pad17[5];
};
extern i32 g_unk009c9f50;
extern i32 g_unk009c9f54;
// FUNCTION: LEGOBATMAN 0x005d4ee0
void Unk_005d4ee0() {
  HintEnt005d4ee0 *e = (HintEnt005d4ee0 *)g_unk00ac6f20;
  g_unk009c9f54 = 0;
  g_unk009c9f50 = 0;
  if (e != 0) {
    while (e->id != -1) {
      e->f16 = 0;
      e->f14 = 0;
      e++;
    }
  }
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

// FUNCTION: LEGOBATMAN 0x005d5050
void Unk_005d5050() {
  HintEnt005d4ee0 *e = (HintEnt005d4ee0 *)g_unk00ac6f20;
  if (e != 0 && g_unk00ac6f2c != 0) {
    i32 i = 0;
    while (e->id != -1) {
      i32 word = i / 32;
      if (word >= g_unk00ac6f30) {
        break;
      }
      e->f16 = (((u32 *)g_unk00ac6f2c)[word] & (1 << (i % 32))) != 0;
      e++;
      i++;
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

extern float g_HintFloat_00ac6f38;
// FUNCTION: LEGOBATMAN 0x005d50e0
void Unk_ClearHintFloat_005d50e0(void) { g_HintFloat_00ac6f38 = 0.0f; }

extern HINT g_unk00ac6f04;

// FUNCTION: LEGOBATMAN 0x005d50f0
void FUN_005d50f0(i16 id, f32 duration, f32 repeat) {
  g_unk00ac6f04.id = id;
  g_unk00ac6f04.display_duration = duration;
  g_unk00ac6f04.repeat_delay = repeat;
  g_unk00ac6f04.flags = 0;
  g_unk00ac6f04.colour_index = -1;
  g_unk00ac6f04.cooldown = 0.0f;
  g_unk00ac6f04.price = 0;
  g_unk00ac6f04.update_fn = 0;
  *(u16 *)&g_unk00ac6f04.completed = 0;
  g_unk00ac6f04.unknown_15[1] = 0;
  g_unk00ac6f24 = &g_unk00ac6f04;
}

struct Unk5d51e0Hint {
  char pad0[2];
  u8 flags;
  char pad3[0x9];
  f32 repeat_delay;
  char pad10[4];
  u16 count;
  u8 completed;
  char pad17;
  f32 cooldown;
};
extern f32 g_unk00ac6f38;
extern "C" i32 qrand(void);

struct Sel005d5150 {
  char pad0[2];
  char kind;
  char pad1;
  void *p;
};
extern char *Game_AreaSave;
i32 Game_100PercentComplete();
int FUN_00640760(int);
int FUN_0040189d();

// FUNCTION: LEGOBATMAN 0x005d5150
int FUN_005d5150(Sel005d5150 *s) {
  char k = s->kind;
  if (k == 1) {
    if (s->p != 0) {
      char *a = *(char **)s->p;
      if (a != 0) {
        if (Game_AreaSave[(unsigned)(unsigned char)a[0x84] * 12 + 3] == 0) {
          return 0;
        }
      }
    }
  } else if (k == 2) {
    unsigned short *q = (unsigned short *)s->p;
    if (q != 0 && *q != 0xffff) {
      if (FUN_00640760((short)*q) == 0) {
        return 0;
      }
    }
  } else if (k == 3) {
    if (Game_100PercentComplete() == 0) {
      return 0;
    }
  } else if (k == 4) {
    if (Game_100PercentComplete() == 0) {
      return 0;
    }
    if (FUN_0040189d() == 0) {
      return 0;
    }
  }
  return 1;
}
// write it here

// STUB: LEGOBATMAN 0x005d51e0
void FUN_005d51e0(Unk5d51e0Hint *h, i32 force, i32 arg3) {
  if (g_unk00ac6f24 != NULL && (Unk5d51e0Hint *)g_unk00ac6f24 == h) {
    return;
  }
  if (h != NULL) {
    if (force == 0) {
      if (h->completed != 0 && arg3 == 0) {
        return;
      }
      if (0.0f > h->cooldown) {
        return;
      }
    }
    g_unk00ac6f34 = g_unk00ac6f38 = 0.0f;
  } else {
    g_unk00ac6f24 = NULL;
    return;
  }
  g_unk00ac6f24 = (HINT *)h;
  if (force == 0) {
    h->count += 1;
    if (h->flags & 1) {
      h->completed = 1;
      Hint_SaveGameState((HINT *)h);
    }
  }
  i32 r;
  do {
    r = qrand() / 0x4000;
  } while (r == g_unk00ac6f29);
  g_unk00ac6f29 = (u8)r;
  g_unk00ac6f38 = 0.0f;
  h->cooldown = h->repeat_delay;
}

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

struct Unk005d5330View {
  char pad[0x14];
  u16 f14;
  u8 f16;
};

// FUNCTION: LEGOBATMAN 0x005d52f0
void Unk_005d52f0(i32 id) {
  if (id != -1) {
    Unk005d5330View *h = (Unk005d5330View *)Hint_FindHint(id);
    if (h != NULL && h->f16 == 0 && h->f14 != 0) {
      h->f16 = 1;
      Hint_SaveGameState((HINT *)h);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005d5330
void Unk_005d5330(Unk005d5330View *h) {
  if (h != NULL && h->f16 == 0 && h->f14 != 0) {
    h->f16 = 1;
    Hint_SaveGameState((HINT *)h);
  }
}
