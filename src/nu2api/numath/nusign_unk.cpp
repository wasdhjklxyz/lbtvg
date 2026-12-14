// nu2api/numath/nusign_unk.cpp: the global NuFsign (0x00688fe0) sits between
// NuFneg (0x00688fc0) and NuEquiv (0x00689010) but cannot live in
// nuvec_unk.cpp: that TU includes nuinline_unk.h, which defines the static
// NuFsign copy (0x684000), and VC8 rejects an extern "C" definition of the
// same name in one TU (C2084/C2732). Its own TU, like nufloat_unk.cpp.

#include "../nucore/common.h"

// from saga-pc nu2api/numath_includes.cpp: sign test, no 0 case (-1.0f is a
// .rdata constant at 0x8514d0; the positive branch is fld1).
// FUNCTION: LEGOBATMAN 0x00688fe0
extern "C" f32 NuFsign(f32 value) {
  if (*(u32 *)&value & 0x80000000) {
    value = -1.0f;
  } else {
    value = 1.0f;
  }
  return value;
}