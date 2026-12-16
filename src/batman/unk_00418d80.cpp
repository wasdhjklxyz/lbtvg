// batman/unk_00418d80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00418d80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00418da0
static i32 NuAngSubInline(i32 a, i32 b);
// FUNCTION: LEGOBATMAN 0x00418dc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00418e80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00418ea0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00418d80(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00418da0(f32 *v, i32 i) {
  v[1] = (f32)NuAngSubInline(i, (i32)v[0]);
}

struct Unk00419830Vec {
  f32 x, y, z;
};

struct Unk00419830Player {
  u8 pad0[0x80];
  Unk00419830Vec pos;
};

// GLOBAL: LEGOBATMAN 0x00ab3980
extern Unk00419830Player *g_unk00ab3980;
// GLOBAL: LEGOBATMAN 0x00936168
extern void *g_unk00936168;
// GLOBAL: LEGOBATMAN 0x0093616c
extern Unk00419830Vec g_unk0093616c;
// GLOBAL: LEGOBATMAN 0x0093618c
extern i32 g_unk0093618c;

// FUNCTION: LEGOBATMAN 0x00419830
void ViewCamSetActive(void *cam, i32 flag) {
  if (g_unk00ab3980 == 0)
    return;
  g_unk00936168 = cam;
  if (cam != 0) {
    g_unk0093618c = flag;
    g_unk0093616c = g_unk00ab3980->pos;
  } else {
    g_unk0093618c = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004198a0
void *GetUnk00936168() { return g_unk00936168; }

// FUNCTION: LEGOBATMAN 0x004198b0
i32 GetUnk0093618c() { return g_unk0093618c; }

// FUNCTION: LEGOBATMAN 0x004198c0
Unk00419830Vec *GetUnk0093616cPtr() { return &g_unk0093616c; }

// FUNCTION: LEGOBATMAN 0x004198d0
void Unk004198d0(void) {}

#include <stdlib.h>
i32 RotDiff(u16 current, u16 target);

struct Unk00419f90Obj {
  char pad0[0x246];
  u16 f246;
  char pad248[0x896 - 0x248];
  u16 f896;
  char pad898[0x988 - 0x898];
  f32 f988;
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9d9 - 0x99c];
  u8 f9d9;
  char pad9da[0x9db - 0x9da];
  signed char f9db;
  char pad9dc[0x1325 - 0x9dc];
  u8 f1325;
};

struct Unk4198e0Vec {
  f32 x, y, z;
};
struct Unk4198e0Player {
  char pad0[0x1fc];
  u8 f1fc;
};
extern Unk4198e0Player *Player[2];
extern i32 LookAtBoth;
extern i32 g_unk009c5830;
void FUN_00418ef0(Unk4198e0Vec *out, i32 arg);
void NuVecAdd(Unk4198e0Vec *out, Unk4198e0Vec *a, Unk4198e0Vec *b);
void NuVecScale(Unk4198e0Vec *out, Unk4198e0Vec *v, f32 s);

// STUB: LEGOBATMAN 0x004198e0
void FUN_004198e0(Unk4198e0Vec *out, i32 arg) {
  Unk4198e0Vec tmp;
  i32 count;
  out->x = 0.0f;
  out->y = 0.0f;
  out->z = 0.0f;
  count = 0;
  for (Unk4198e0Player **pp = Player; (char *)pp < (char *)Player + 8; pp++) {
    Unk4198e0Player *p = *pp;
    if (p != 0 &&
        ((p->f1fc & 0x80) != 0 || LookAtBoth != 0 || g_unk009c5830 != 0)) {
      FUN_00418ef0(&tmp, arg);
      NuVecAdd(out, out, &tmp);
      count++;
    }
  }
  if (count > 0) {
    NuVecScale(out, out, 1.0f / (f32)count);
  }
}

// STUB: LEGOBATMAN 0x00419f90
i32 FUN_00419f90(Unk00419f90Obj *o) {
  if (o->f1325 != 0) {
    u16 a = o->f896;
    u16 b = o->f246;
    i32 d = RotDiff(a, b);
    signed char t = o->f9db;
    f64 k = 0.8;
    i32 r = abs(d) < 0x4000;
    if (t == 0x2a) {
      if (o->f98c < o->f998 * k)
        r = 1 - r;
    } else if (t == 0x4b && o->f9d9 == 2) {
      if (o->f988 < k)
        r = 1 - r;
    }
    return r;
  }
  return 0;
}
