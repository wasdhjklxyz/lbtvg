// nu2api/nu3d: NuEdgeAAFilterGen (RTTI vtable 0x897d7c; saga
// nupostfilter_generic.cpp), after the nuprocesscolourfilter_gen.cpp anchor
// at 0x701e80. File boundary unproven.

#include "../nucore/common.h"
#include "../nucore/nustring.h"

struct NuPostFilterGen {
  NuPostFilterGen() : enabled(false) {}
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
  NuEdgeAAFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

// FUNCTION: LEGOBATMAN 0x00702160
NuEdgeAAFilterGen::NuEdgeAAFilterGen() {}

// SYNTHETIC: LEGOBATMAN 0x00702170 NuEdgeAAFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00702190
void NuEdgeAAFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x007021a0
void NuEdgeAAFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x007021b0
void NuEdgeAAFilterGen::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x007021c0
void NuEdgeAAFilterGen::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x007021d0
void NuEdgeAAFilterGen::render() {}

extern const f32 g_unk008510a4;

extern u8 g_unk009a2330[];

// STUB: LEGOBATMAN 0x007021e0
static i32 FUN_007021e0(const void *data, i32 len) {
  i32 hash = len;
  if (len <= 0 || data == 0)
    return 0;
  i32 rem = len & 3;
  i32 n = len >> 2;
  const i16 *p = (const i16 *)data;
  for (; n > 0; n--) {
    hash += p[0];
    hash ^= (p[1] ^ (hash << 5)) << 11;
    p += 2;
    hash += hash >> 11;
  }
  switch (rem) {
  case 3:
    hash += p[0];
    hash ^= hash << 16;
    hash ^= ((i8) * (const char *)(p + 1)) << 18;
    hash += hash >> 11;
    break;
  case 2:
    hash += p[0];
    hash ^= hash << 11;
    hash += hash >> 17;
    break;
  case 1:
    hash += *(const i8 *)p;
    hash ^= hash << 10;
    hash += hash >> 1;
    break;
  }
  hash ^= hash << 3;
  hash += hash >> 5;
  hash ^= hash << 4;
  hash += hash >> 17;
  hash ^= hash << 25;
  hash += hash >> 6;
  return hash;
}

extern u32 g_unk009a22f0[];
extern i32 g_unk009a2310[];

struct Unk7022b0Entry {
  i32 value;
  i32 hash;
  i32 count;
};

struct Unk7022b0Table {
  Unk7022b0Entry e[256];
  i32 FUN_007022b0(const char *name, i32 value);
};

// STUB: LEGOBATMAN 0x007022b0
i32 Unk7022b0Table::FUN_007022b0(const char *name, i32 value) {
  i32 h = FUN_007021e0(name, NuStrLen(name));
  Unk7022b0Entry *end = e + 256;
  Unk7022b0Entry *p;
  for (p = e; p < end; p++) {
    if (p->count > 0 && p->hash == h) {
      p->value = value;
      return p - e;
    }
  }
  for (p = e; p < end; p++) {
    if (p->count == 0) {
      p->count++;
      p->hash = h;
      p->value = value;
      return p - e;
    }
  }
  return -1;
}

// STUB: LEGOBATMAN 0x007023a0
u8 FUN_007023a0(i32 *idx, u32 *mask) {
  i32 i = *idx;
  i32 m = g_unk009a22f0[i] & *mask;
  if (m == 0)
    return 0xff;
  i32 s = g_unk009a2310[i];
  i32 r = (m & (1 << (s + 11))) ? 0 : 1;
  r = ((m & (1 << (s + 2))) ? 0 : 1) + r * 2;
  r = ((m & (1 << (s + 12))) ? 0 : 1) + r * 2;
  r = ((m & (1 << (s + 3))) ? 0 : 1) + r * 2;
  r = ((m & (1 << (s + 8))) ? 0 : 1) + r * 2;
  r = ((m & (1 << (s - 1))) ? 0 : 1) + r * 2;
  r = ((m & (1 << (s + 9))) ? 0 : 1) + r * 2;
  r = ((m & (1 << s)) ? 0 : 1) + r * 2;
  return r;
}

// STUB: LEGOBATMAN 0x007027a0
u8 FUN_007027a0(u32 *face, u8 *mask) {
  u32 f = *face;
  u8 m = g_unk009a2330[f] & *mask;
  if (m == 0) {
    return 0xf;
  }
  u8 r;
  switch (f) {
  case 0:
    r = (~(m >> 2) & 8) + (~(m >> 5) & 2) + (~(m >> 1) & 4) + 1;
    return r;
  case 1:
    r = (~(m << 2) & 4) + (~(m >> 1) & 1) + (~m & 8) + 2;
    return r;
  case 2:
    r = (~(m >> 3) & 8) + (~(m >> 6) & 2) + (~(m >> 4) & 1) + 4;
    return r;
  case 3:
    r = (~(m >> 3) & 2) + (~(m >> 2) & 1) + (~(m * 2) & 4) + 8;
    return r;
  }
  return *(u8 *)&face;
}

struct nuvec_s;
struct numtx_s;
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

struct Unk702b80View {
  char pad0[0x40];
  char mtx[0x40];
  f32 f80;
  f32 f84;
  f32 f88;
  u32 f8c;
  u32 f90;
  u32 f94;
};

// FUNCTION: LEGOBATMAN 0x00702b80
bool FUN_00702b80(Unk702b80View *a, f32 *v) {
  f32 t[3];
  NuVecMtxTransform((nuvec_s *)t, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (t[0] >= 0.0f && t[0] < (f32)(a->f8c + 1) * a->f80 && t[1] >= 0.0f &&
      t[1] < (f32)(a->f90 + 1) * a->f84 && t[2] >= 0.0f &&
      t[2] < (f32)(a->f94 + 1) * a->f88) {
    return true;
  }
  return false;
}

// STUB: LEGOBATMAN 0x00702d90
i32 FUN_00702d90(f32 *p) {
  if (g_unk008510a4 > p[0]) {
    if (g_unk008510a4 > p[2]) {
      if (g_unk008510a4 > p[1]) {
        return 0;
      }
      return 4;
    }
    if (g_unk008510a4 > p[1]) {
      return 2;
    }
    return 6;
  }
  if (g_unk008510a4 > p[2]) {
    if (g_unk008510a4 > p[1]) {
      return 1;
    }
    return 5;
  }
  if (g_unk008510a4 > p[1]) {
    return 3;
  }
  return 7;
}

struct nuvec_s;
struct numtx_s;
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

struct Unk703350View {
  char pad0[0x34];
  f32 f34;
  char pad38[0x40 - 0x38];
  char mtx[0x40];
  f32 f80;
  f32 f84;
  u32 f88;
  u32 f8c;
};

static f32 Fabs703350(f32 f) {
  u32 bits = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&bits;
}

// FUNCTION: LEGOBATMAN 0x00703350
bool FUN_00703350(Unk703350View *a, f32 *v, f32 *out) {
  f32 t[3];
  NuVecMtxTransform((nuvec_s *)t, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (t[0] >= 0.0f && t[0] < (f32)(a->f88 + 1) * a->f80 && t[2] >= 0.0f &&
      t[2] < (f32)(a->f8c + 1) * a->f84) {
    f32 d = Fabs703350(v[1] - a->f34);
    if (d > *out)
      return false;
    *out = d;
    return true;
  }
  return false;
}

extern const double g_unk00851018;
extern const double g_unk00897da0;

// STUB: LEGOBATMAN 0x00703430
void FUN_00703430(Unk703350View *a, f32 *v, f32 *out) {
  NuVecMtxTransform((nuvec_s *)out, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (g_unk008510a4 > out[0]) {
    out[0] = g_unk008510a4;
  } else {
    double w = (f32)a->f88 * a->f80;
    if (!(w - g_unk00851018 > out[0]))
      out[0] = w - g_unk00897da0;
  }
  out[0] = out[0] - 0.5;
  if (g_unk008510a4 > out[2]) {
    out[2] = g_unk008510a4;
  } else {
    double w = (f32)a->f8c * a->f84;
    if (!(w - g_unk00851018 > out[2]))
      out[2] = w - g_unk00897da0;
  }
  out[2] = out[2] - 0.5;
}

// FUNCTION: LEGOBATMAN 0x007037d0
bool FUN_007037d0(Unk703350View *a, f32 *v, f32 *out) {
  f32 t[3];
  NuVecMtxTransform((nuvec_s *)t, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (t[0] >= 0.0f && t[0] < (f32)(a->f88 + 1) * a->f80 && t[2] >= 0.0f &&
      t[2] < (f32)(a->f8c + 1) * a->f84) {
    f32 d = Fabs703350(v[1] - a->f34);
    if (d > *out)
      return false;
    *out = d;
    return true;
  }
  return false;
}

struct V3_703f {
  f32 x, y, z;
};
struct Unk703f10Obj {
  char pad[0x20c];
  void *f20c;
};
extern Unk703f10Obj *g_adf710;
extern f32 g_adf700, g_adf704, g_adf708;
extern f32 g_29f1b40, g_29f1b44, g_29f1b48;
void FUN_00703d20(void *a, V3_703f *b, V3_703f *c, V3_703f *d);
void FUN_006fd220(V3_703f *a0, V3_703f *a1, V3_703f *a2, V3_703f *a3,
                  V3_703f *a4, V3_703f *a5);
void NuRndrSetAmbientLightPS(V3_703f *colour);

struct Unk7038b0View {
  char pad0[0x34];
  f32 f34;
  char pad38[0x40 - 0x38];
  char mtx[0x40];
  f32 f80;
  f32 f84;
  u32 f88;
  u32 f8c;
  u32 f90;
  f32 f94;
  f32 *f98;
};

// STUB: LEGOBATMAN 0x007038b0
void FUN_007038b0(Unk7038b0View *a, f32 *v, f32 *out) {
  NuVecMtxTransform((nuvec_s *)out, (nuvec_s *)v, (numtx_s *)a->mtx);
  double lo = g_unk008510a4;
  double c2 = g_unk00897da0;
  double c1 = g_unk00851018;
  if (lo > out[0]) {
    out[0] = lo;
  } else {
    double w = (f32)a->f88 * a->f80;
    if (!(w - c1 > out[0]))
      out[0] = w - c2;
  }
  out[0] = out[0] - c1;
  if (lo > out[2]) {
    out[2] = lo;
  } else {
    double w = (f32)a->f8c * a->f84;
    if (!(w - c1 > out[2]))
      out[2] = w - c2;
  }
  out[2] = out[2] - c1;
  f32 h = a->f98[(i32)out[2] * a->f8c + (i32)out[0]];
  out[1] = 0.0f;
  for (u32 i = 0; i < a->f90; i++) {
    if (v[1] >= a->f94 * (f32)i + h)
      break;
    out[1] = (f32)i;
  }
}

// STUB: LEGOBATMAN 0x00703f10
void FUN_00703f10(char *a) {
  if (g_adf710 != 0 && g_adf710->f20c != 0) {
    V3_703f v[6];
    FUN_00703d20(g_adf710->f20c, &v[0], &v[1], (V3_703f *)(a + 0x30));
    v[2].x = g_adf700;
    v[2].y = g_adf704;
    v[2].z = g_adf708;
    FUN_006fd220(&v[0], &v[1], &v[2], &v[3], &v[4], &v[5]);
    g_29f1b40 = v[2].x;
    g_29f1b44 = v[2].y;
    g_29f1b48 = v[2].z;
    NuRndrSetAmbientLightPS(&v[2]);
  }
}
