// gameapi/unk_006649c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x006649c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006649e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00664a80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00664a90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006649c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

extern const f32 g_unk008510a4;
extern u8 g_unk009605a4;
extern i16 g_unk00961b0c;
extern i32 g_unk00960eb4;
extern "C" f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
struct GameObject_s;
void SuperCarry_PickUpBlowUp(GameObject_s *obj);
void Unk_005d52f0(i32 id);

// STUB: LEGOBATMAN 0x00664c20
void Unk_00664c20(char *o, i32 a, i32 *p) {
  f32 dur;
  f32 zero = 0.0f;
  *(u8 *)(o + 0x9db) = g_unk009605a4;
  *(i32 *)(o + 0x9bc) = a;
  *(u8 *)(o + 0x9d9) = 1;
  *(u8 *)(o + 0x9df) = 0;
  *(i16 *)(o + 0x9d0) = g_unk00961b0c;
  dur = _AnimDuration(*(i16 *)(o + 0x15b0), *(i16 *)(o + 0x9d0), zero, zero, 1);
  *(f32 *)(o + 0x98c) = dur;
  if (p) {
    *(f32 *)(o + 0x988) = 1.0f;
    *(i32 *)(o + 0x94c) = p[0];
    *(i32 *)(o + 0x950) = p[1];
    *(i32 *)(o + 0x954) = p[2];
  } else {
    *(f32 *)(o + 0x988) = zero;
  }
  if (dur <= zero) {
    *(f32 *)(o + 0x98c) = g_unk008510a4;
  }
  *(f32 *)(o + 0x998) = *(f32 *)(o + 0x98c);
  *(f32 *)(o + 0x970) = *(f32 *)(o + 0x98c);
  SuperCarry_PickUpBlowUp((GameObject_s *)o);
  Unk_005d52f0(g_unk00960eb4);
}

struct Unk00664d00Vec {
  f32 x, y, z;
};
extern "C" void NuSpecialGetBounds(void *special, Unk00664d00Vec *min,
                                   Unk00664d00Vec *max);
void NuMemCpy(void *destination, const void *source, u32 count);
i32 FUN_0073c990(f32 v);
void NuMtxPreRotateX(void *m, i32 a);
void NuMtxPreRotateY(void *m, i32 a);
void FUN_00686340(void *m, i32 a);
i32 NuSpecialDrawAt(void *sp, void *mtx);

// STUB: LEGOBATMAN 0x00664d00
i32 FUN_00664d00(char *o) {
  char *p = *(char **)(o + 0x228);
  char *sp = *(char **)(p + 0xb0) + 0x30;
  Unk00664d00Vec mn, mx;
  f32 m[16];
  NuSpecialGetBounds(sp, &mn, &mx);
  NuMemCpy(m, o, 0x40);
  f32 s = (f32)(*(f32 *)(o + 0xfc) / 10.0 * 360.0);
  NuMtxPreRotateX(
      m,
      FUN_0073c990((f32)(((i32) * (i8 *)(p + 0x11e) * s * 65536.0) / 360.0)));
  NuMtxPreRotateY(
      m,
      FUN_0073c990((f32)(((i32) * (i8 *)(p + 0x11f) * s * 65536.0) / 360.0)));
  FUN_00686340(m, FUN_0073c990((f32)(((i32) * (i8 *)(p + 0x120) * s * 65536.0) /
                                     360.0)));
  NuSpecialDrawAt(sp, m);
  return 0;
}

extern i32 g_unk00ab3648;
extern char *g_unk00ab364c;
extern i32 g_unk00ab0598;
f32 AnimListFrame(void *model, i32 animation, i32 frame);
f32 *AnimPlaying(void *packet, i32 animation, i32 target, i32 source);
void FUN_00664f90(char *o, f32 *m);

// STUB: LEGOBATMAN 0x00665610
void FUN_00665610(void) {
  i32 i;
  f32 m[16];
  f32 frame;
  f32 *p;
  for (i = 0; i < g_unk00ab3648; i++) {
    char *o = g_unk00ab364c + i * 0x1648;
    if (*(i8 *)(o + 0x9db) == *(i32 *)&g_unk009605a4 &&
        *(i32 *)(o + 0x9bc) != 0) {
      frame = AnimListFrame(*(void **)(o + 0x50), *(i16 *)(o + 0x9d0), 0);
      p = AnimPlaying(o + 8, *(i16 *)(o + 0x9d0), 1, 0);
      if ((frame <= 1.0f || p == 0 || *p < frame) &&
          0.0f < *(f32 *)(o + 0x98c)) {
        char *s = *(char **)(o + 0x9bc);
        NuSpecialDrawAt(*(char **)(s + 0xb0) + 0x30, s);
      } else {
        if (*(f32 *)(o + 0x970) == 0.0f) {
          *(f32 *)(o + 0x970) = *(f32 *)(o + 0x98c);
        }
        FUN_00664f90(o, m);
        NuSpecialDrawAt(*(char **)(*(char **)(o + 0x9bc) + 0xb0) + 0x30, m);
        g_unk00ab0598 = 0;
      }
    }
  }
}
