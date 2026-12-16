// batman/charconfig_batman_unk.cpp: Batman-specific character config
// keyword parsers (keyword table 0x00936288); between pcbatman.cpp and
// pcapi.cpp by link order, file name unproven.

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0041cff0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

i32 NuFParGetWord(NUFPAR *parser);
i32 Unk0061ff40(char *name);
i32 Unk00629850(char *name);

struct CHARCONFIG_RUNTIME_s {
  u8 pad0[0x22b];
  i8 variant; // 0x22b
  u8 pad22c[0x234 - 0x22c];
  u8 security_guard;  // 0x234
  u8 security_access; // 0x235
};

struct CHARCONFIG_s {
  CHARCONFIG_RUNTIME_s *runtime;
};

extern CHARCONFIG_s charconfig;

// FUNCTION: LEGOBATMAN 0x0041d020
void CC_variant(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "off") == 0)
      charconfig.runtime->variant = -1;
    else
      charconfig.runtime->variant = Unk0061ff40(parser->word_buf);
  }
}

// keywords "security_guard" and "security_type"
// FUNCTION: LEGOBATMAN 0x0041d090
void CC_security_guard(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    charconfig.runtime->security_guard = Unk00629850(parser->word_buf);
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
      charconfig.runtime->security_guard = 0xff;
  }
}

// FUNCTION: LEGOBATMAN 0x0041d110
void CC_security_access(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    charconfig.runtime->security_access = Unk00629850(parser->word_buf);
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
      charconfig.runtime->security_access = 0xff;
  }
}

// GLOBAL: LEGOBATMAN 0x00936e38
extern i32 g_unk00936e38;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x009c5a04
extern i32 g_unk009c5a04;

// Name from the Mac order (after CC_security_access); same shape there.
// FUNCTION: LEGOBATMAN 0x0041d190
i32 InitDefaultGame(void) {
  i32 ok = 0;
  if (g_unk00936e38 == 0) {
    g_unk009c5a04 = 0;
    g_unk00936e34 = 1;
    g_unk009c5a00 = 0;
    ok = 1;
  }
  return ok;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_charconfig_batman_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}
