// gameapi/unk_00674840.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x00674840
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00674840(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern char *g_unk00936e80[6][2];

// FUNCTION: LEGOBATMAN 0x00674860
i32 FUN_00674860(const char *name) {
  if (name == 0)
    return -1;
  for (i32 i = 0; i < 6; i++) {
    if (g_unk00936e80[i][0] != 0 && NuStrICmp(g_unk00936e80[i][0], name) == 0)
      return i;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006748a0
void FUN_006748a0(const char *name, char *bik, char *sub) {
  char buf[0x40];
  NuStrCpy(buf, name);
  if (NuStrICmp(name, "demointro") == 0 && g_a96070 != 0) {
    NuStrCat(buf, "_pal");
  }
  NuStrCpy(bik, "movies\\");
  NuStrCat(bik, buf);
  NuStrCat(bik, ".bik");
  if (sub != 0) {
    NuStrCpy(sub, "movies\\");
    NuStrCat(sub, buf);
    NuStrCat(sub, ".sub");
  }
}
