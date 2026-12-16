// gameapi/unk_00651200.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00651200
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00651220
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006512c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00651200(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include <stddef.h>

extern f32 CreditsAlpha;

extern i32 CreditsFlag;

static f32 Credits_Duration = 120.0f;

struct CreditsType {
  const char *name;
  i32 data[5];
};

extern CreditsType CreditsTypes[6];

// FUNCTION: LEGOBATMAN 0x006512e0
CreditsType *CreditsFindType(const char *name) {
  for (i32 i = 0; i < 6; i++) {
    if (NuStrICmp(CreditsTypes[i].name, name) == 0) {
      return &CreditsTypes[i];
    }
  }
  return NULL;
}

extern f32 CreditsTime;
extern f32 CreditsFinishedTime;
extern void *LastLData;
extern void *STATUS_LDATA;
void BackDrop_ResetColours(void);

struct CreditsEntry {
  char *name;
  f32 x, y, z;
  u8 b10, b11, b12, b13, b14;
  char pad15;
  u16 flags;
};

void *GameBufferAlloc(void *buf, void *buf_end, i32 size);

struct Unk651330Parser {
  char pad0[0x910];
  char *word;
};
i32 NuFParGetWord(Unk651330Parser *parser);

// STUB: LEGOBATMAN 0x00651330
static void FUN_00651330(Unk651330Parser *parser, i32 value, u8 *out) {
  if (NuFParGetWord(parser) != 0) {
    f32 scale = NuAToF(parser->word);
    if (scale > 1.0f) {
      scale = 1.0f;
    } else if (scale < 0.0f) {
      scale = 0.0f;
    }
    if (value > 0xff) {
      value = 0xff;
    } else if (value < 0) {
      value = 0;
    }
    *out = (u8)(i32)((f32)value * scale);
  }
}

// STUB: LEGOBATMAN 0x00651420
static void FUN_00651420(CreditsEntry *e, const char *name, f32 x, f32 y, f32 z,
                         u8 b0, u8 b1, u8 b2, u8 b3, u8 b4, void *buf,
                         void *buf_end) {
  char *s = NULL;
  i32 len = NuStrLen(name);
  if (len != 0) {
    s = (char *)GameBufferAlloc(buf, buf_end, len + 1);
    NuStrCpy(s, name);
  }
  e->x = x;
  e->y = y;
  e->z = z;
  e->flags &= ~1;
  e->name = s;
  e->b10 = b0;
  e->b11 = b1;
  e->b12 = b2;
  e->b13 = b3;
  e->b14 = b4;
}

// FUNCTION: LEGOBATMAN 0x00651c90
void Credits_Init(void) {
  CreditsAlpha = 1.0f;
  CreditsTime = 0.0f;
  CreditsFinishedTime = 0.0f;
  CreditsFlag = 0;
  if (LastLData != STATUS_LDATA) {
    BackDrop_ResetColours();
  }
}

// from saga-pc legoapi/credits.cpp
// FUNCTION: LEGOBATMAN 0x00652200
void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha) {
  if (duration != NULL) {
    *duration = Credits_Duration;
  }
  if (flag != NULL) {
    *flag = CreditsFlag;
  }
  if (alpha != NULL) {
    *alpha = CreditsAlpha;
  }
}
