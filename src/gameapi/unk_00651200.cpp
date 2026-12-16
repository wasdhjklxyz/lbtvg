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
