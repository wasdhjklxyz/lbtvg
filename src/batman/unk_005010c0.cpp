// batman/unk_005010c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005010c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005010c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

typedef struct V3_005010c0 {
  f32 x, y, z;
} V3_005010c0;
struct Slot005010c0 {
  i32 i0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 a[4];
  f32 b[4];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  i32 v48[3];
};
extern f32 g_unk0095fd2c, g_unk0095fd30, g_unk0095fd34;
extern Slot005010c0 *g_unk009ce750;
extern int g_unk009ce754;
int NuSpecialExistsFn(void *sp);
void *NuSpecialGetMtx(void *sp);
V3_005010c0 *NuSpecialGetPos(void *sp);
void NuVecMtxRotate(void *out, void *v, void *m);

struct World00501100 {
  char pad0[0x140];
  void *scn140;
};
typedef Slot005010c0 Obj00501100;
extern i32 g_unk009ce758, g_unk009ce75c;
extern f32 g_unk0085e098, g_unk0085e0ac;
extern i32 g_unk0085e09c_i, g_unk0085e0a0_i, g_unk0085e0a4_i;
extern i32 g_unk0085e0b0;
int NuSpecialFind(void *scene, void *out, char *name, i32 flags);
Obj00501100 *FUN_0072afd0(void);
// FUNCTION: LEGOBATMAN 0x00500ee0
static i32 NuASin(f32 sin);

// STUB: LEGOBATMAN 0x00501100
void FUN_00501100(World00501100 *world) {
  g_unk009ce750 = 0;
  g_unk009ce754 = 0;
  g_unk009ce758 = 0;
  g_unk009ce75c = 0;
  NuSpecialFind(world->scn140, &g_unk009ce754, "Big_T", 0);
  if (NuSpecialExistsFn(&g_unk009ce754)) {
    g_unk009ce750 = FUN_0072afd0();
    g_unk009ce750->b5 = 1;
    g_unk009ce750->b6 = 0;
    g_unk009ce750->i0 = 2;
    V3_005010c0 p = *NuSpecialGetPos(&g_unk009ce754);
    f32 *v = g_unk009ce750->a;
    v[0] = p.x;
    v[1] = p.y;
    v[2] = p.z;
    v[3] = 1.0f;
    i32 *w = g_unk009ce750->v48;
    w[0] = g_unk0085e09c_i;
    w[1] = g_unk0085e0a0_i;
    w[2] = g_unk0085e0a4_i;
    Slot005010c0 *o = g_unk009ce750;
    i16 a = 0x4000 - (i16)NuASin(g_unk0085e0ac);
    o->f38 = (f32)a * 0.0054931640625;
    o->f40 = 1.0f;
    g_unk009ce750->f30 = 1.0f;
    g_unk009ce750->f34 = g_unk0085e098;
  }
}

// STUB: LEGOBATMAN 0x00501270
void FUN_00501270(void) {
  V3_005010c0 v;
  v.x = g_unk0095fd2c;
  v.y = g_unk0095fd30;
  v.z = g_unk0095fd34;
  if (NuSpecialExistsFn(&g_unk009ce754)) {
    NuVecMtxRotate(&v, &v, NuSpecialGetMtx(&g_unk009ce754));
    f32 *p = g_unk009ce750->b;
    p[0] = v.x;
    p[1] = v.y;
    p[2] = v.z;
    p[3] = 1.0f;
    V3_005010c0 *pos = NuSpecialGetPos(&g_unk009ce754);
    p = g_unk009ce750->a;
    p[0] = pos->x;
    p[1] = pos->y;
    p[2] = pos->z;
    p[3] = 1.0f;
  }
}
