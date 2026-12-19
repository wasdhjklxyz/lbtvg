// batman/unk_00514340.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00514520
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005145a0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// FUNCTION: LEGOBATMAN 0x00514340
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00514360
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00514420
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00514440
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00514460
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00514490
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005144c0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005144f0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00514340(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00514340(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00514490(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005145a0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

struct FloatAt8 {
  char pad0[4];
  i32 count;
  f32 value;
  char pad1[0x14 - 0xc];
  f32 ratio_a;
  f32 ratio_b;
  char pad2[4];
  i32 index;
  f32 GetValue();
  void SetIndex(i32 idx, i32 update_ratio);
};

struct __declspec(align(16)) Vec3At514820 {
  f32 x, y, z;
  Vec3At514820 Add(const Vec3At514820 &o);
};

// STUB: LEGOBATMAN 0x005145f0
static void NuMtxMulInline(f32 *dst, f32 *a, f32 *b) {
  f32 t[16];
  for (int r = 0; r < 4; r++) {
    f32 *ar = a + r * 4;
    if (r == 0 || r == 1 || r == 2 || r == 3) {
    }
    t[r * 4 + 0] = ar[0] * b[0] + ar[1] * b[4] + b[8] * ar[2] + b[12] * ar[3];
    t[r * 4 + 1] = ar[1] * b[5] + ar[0] * b[1] + b[9] * ar[2] + b[13] * ar[3];
    t[r * 4 + 2] = ar[1] * b[6] + ar[0] * b[2] + b[10] * ar[2] + b[14] * ar[3];
    t[r * 4 + 3] = 0.0f;
  }
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

// FUNCTION: LEGOBATMAN 0x00514820
Vec3At514820 Vec3At514820::Add(const Vec3At514820 &o) {
  Vec3At514820 r;
  r.x = o.x + x;
  r.y = o.y + y;
  r.z = o.z + z;
  return r;
}

extern f32 SeekValF(f32 current, f32 target, f32 rate);
extern f32 NuRandFloat(void);
extern f32 g_c85caec;

struct SeekSixAt514880 {
  f32 cur[6];
  f32 tgt[6];
  i32 best;
  void Update(f32 dt);
};

// STUB: LEGOBATMAN 0x00514880
void SeekSixAt514880::Update(f32 dt) {
  f32 diff = 0.0f;
  f32 bestVal;
  i32 i;
  dt = dt * 100.0;
  best = 0;
  for (i = 0; i < 6; i++) {
    diff = SeekValF(cur[i], tgt[i], dt);
    cur[i] = diff;
    diff = diff - tgt[i];
    if (g_c85caec > NuFabs(diff)) {
      tgt[i] = NuRandFloat();
    }
    if (cur[i] > bestVal) {
      best = i;
      bestVal = cur[i];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005149f0
void FloatAt8::SetIndex(i32 idx, i32 update_ratio) {
  i32 n, c;
  f32 ratio;
  if (idx >= 0) {
    n = count;
    index = idx;
    if (n - 1 < idx) {
      c = n - 1;
    } else {
      c = idx;
    }
    index = c;
    if (update_ratio != 0) {
      ratio = (f32)c / n;
      ratio_b = ratio;
      ratio_a = ratio;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00514a70
f32 FloatAt8::GetValue() { return value; }

struct Unk00514ab0 {
  char pad0[0x24];
  i32 mode;
  bool IsMode1Or3();
};
// FUNCTION: LEGOBATMAN 0x00514ab0
bool Unk00514ab0::IsMode1Or3() { return mode == 1 || mode == 3; }

struct Unk00514b80 {
  char pad0[0x380];
  f32 v;
  u8 ScaledByte();
};
// FUNCTION: LEGOBATMAN 0x00514b80
u8 Unk00514b80::ScaledByte() {
  f32 dummy = 0.0f;
  return (u8)(v * 128.0f);
}
