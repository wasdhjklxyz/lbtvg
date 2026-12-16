// nu2api/nu3d: NuSSAOFilterGen (RTTI vtable 0x897dc4; saga
// nupostfilter_generic.cpp). File boundary unproven.

#include "../nucore/common.h"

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

struct NuSSAOFilterGen : NuPostFilterGen {
  NuSSAOFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

// FUNCTION: LEGOBATMAN 0x007040c0
NuSSAOFilterGen::NuSSAOFilterGen() {}

struct Obj_007040d0 {
  char pad0[0x10];
  i32 v;
};
extern Obj_007040d0 *g_unk029f3e1c;

// FUNCTION: LEGOBATMAN 0x007040d0
void SetUnk029f3e1c_v(i32 v) {
  if (g_unk029f3e1c) {
    g_unk029f3e1c->v = v;
  }
}

struct Zero5_00704280 {
  i32 a, b, c, d, e;
  Zero5_00704280();
};

// FUNCTION: LEGOBATMAN 0x00704280
Zero5_00704280::Zero5_00704280() : a(0), b(0), c(0), d(0), e(0) {}

// FUNCTION: LEGOBATMAN 0x007042a0
void Unk_007042a0(void) {}

struct Unk7042c0Vec {
  f32 x, y, z;
};
struct Unk7042c0Quad {
  f32 v[4][4];
  char pad40[0x60];
};
struct Unk7042c0 {
  Unk7042c0Quad *items;
  char pad4[4];
  u32 capacity;
  u32 count;
  char pad10[4];
  u8 dirty;
  void Add(Unk7042c0Vec *a, Unk7042c0Vec *b, Unk7042c0Vec *c, Unk7042c0Vec *d);
};

// STUB: LEGOBATMAN 0x007042c0
void Unk7042c0::Add(Unk7042c0Vec *a, Unk7042c0Vec *b, Unk7042c0Vec *c,
                    Unk7042c0Vec *d) {
  if (count < capacity) {
    dirty = 0;
    f32 *p = items[count].v[0];
    f32 y = a->y;
    f32 z = a->z;
    p[0] = a->x;
    p[1] = y;
    p[2] = z;
    p[3] = 1.0f;
    p = items[count].v[1];
    y = b->y;
    z = b->z;
    p[0] = b->x;
    p[1] = y;
    p[2] = z;
    p[3] = 1.0f;
    p = items[count].v[2];
    y = c->y;
    z = c->z;
    p[0] = c->x;
    p[1] = y;
    p[2] = z;
    p[3] = 1.0f;
    p = items[count].v[3];
    y = d->y;
    z = d->z;
    p[0] = d->x;
    p[1] = y;
    p[2] = z;
    p[3] = 1.0f;
    count++;
  }
}

// FUNCTION: LEGOBATMAN 0x00705010
extern "C" void NuOcclusionManagerEndFrame() {}

struct Cam00705500 {
  i32 f0;
  u8 b4, b5, b6;
  char pad7[0x30 - 7];
  f32 f30, f34, f38, f3c, f40;
  char pad44[0x54 - 0x44];
  f32 f54, f58, f5c;
  char pad60[0x160 - 0x60];
  f32 f160, f164, f168, f16c, f170, f174;
  char pad178[0x1260 - 0x178];
  i32 f1260;
  char pad1264[0x12e0 - 0x1264];
  i32 f12e0, f12e4;
  void Init();
};

struct PcShadowLight00705430 {
  void SetParameterf(i32 parameter, f32 value);
};

// FUNCTION: LEGOBATMAN 0x00705430
extern "C" void NuDynamicLightSetParameterf(PcShadowLight00705430 *light,
                                            i32 parameter, f32 value) {
  light->SetParameterf(parameter, value);
}

// FUNCTION: LEGOBATMAN 0x00705500
void Cam00705500::Init() {
  f30 = 1.0f;
  f0 = 0;
  f34 = 2.0f;
  b4 = 0;
  b5 = 1;
  f38 = 60.0f;
  b6 = 0;
  f1260 = 0;
  f12e0 = 0;
  f12e4 = 0;
  f40 = 1.0f;
  f3c = 1.0f;
  f54 = 0.0f;
  f5c = 0.0f;
  f58 = 1.0f;
  f164 = 100.0f;
  f168 = 0.0f;
  f160 = 0.8f;
  f16c = 0.0f;
  f170 = 100.0f;
  f174 = 110.0f;
}

// STUB: LEGOBATMAN 0x00706150
// does not compile yet: C4430: missing type specifier - int assumed. Note: C++
// does not support default-int
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
void PostShadowMakePlanePrivate(const NUVEC4 *origin, const NUVEC4 *point_a, const NUVEC4 *point_b, NUVEC4 *plane) {
    __declspec(align(16)) NUVEC a = {point_a->x - origin->x, point_a->y - origin->y, point_a->z - origin->z};
    __declspec(align(16)) NUVEC b = {point_b->x - origin->x, point_b->y - origin->y, point_b->z - origin->z};
    NuVecCross(&plane->xyz, &a, &b);
    NuVecNorm(&plane->xyz, &plane->xyz);
    plane->w = 1.0f;
    f32 dot = origin->x * plane->x + origin->y * plane->y + origin->z * plane->z;
    plane->w = -dot;
}
#endif

struct SscVec {
  f32 x, y, z;
};
static inline f32 SscLenSq(const SscVec &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}
static inline f32 SscDot(const SscVec &a, const SscVec &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline void SscSub(SscVec &o, const SscVec &a, const SscVec &b) {
  o.x = a.x - b.x;
  o.y = a.y - b.y;
  o.z = a.z - b.z;
}

// STUB: LEGOBATMAN 0x007069d0
static i32 ShadowSegmentClip(const SscVec *end, const SscVec *point,
                             const SscVec *start, f32 radius0, f32 radius1) {
  __declspec(align(16)) SscVec segment;
  SscVec delta;
  SscSub(segment, *end, *start);
  f32 length = SscLenSq(segment);
  SscSub(delta, *point, *start);
  f32 dot = SscDot(segment, delta);
  f32 inverse = 1.0f / length;
  f32 projection = inverse * dot;
  projection *= projection > 0.0f;
  projection = (projection > 1.0f) + projection * (projection <= 1.0f);
  f32 distance = SscLenSq(delta);
  distance =
      distance + length * projection * projection - dot * 2.0f * projection;
  f64 sum = (f64)radius0 + radius1;
  if (distance > (f32)(sum * sum)) {
    return 0;
  }
  f64 difference = (f64)radius0 - radius1;
  f32 difference_squared = difference * difference;
  return difference_squared > distance ? 1 : 2;
}

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// STUB: LEGOBATMAN 0x00706c90
void FUN_00706c90(char *p) {
  PCDeviceSetPixelShaderConstantsF(0x85, (f32 *)(p + 0x12c), 1);
  PCDeviceSetPixelShaderConstantsF(0x86, (f32 *)(p + 0x13c), 1);
  PCDeviceSetPixelShaderConstantsF(0x88, (f32 *)(p + 0x14c), 1);
  struct E {
    f32 a[16];
    f32 b[4];
    f32 c[4];
    f32 d[4];
  };
  E *e = (E *)(p + 0x15c);
  u32 r = 0x89;
  for (i32 i = 0; i < *(i32 *)(p + 0x124); i++, e++, r += 7) {
    PCDeviceSetPixelShaderConstantsF(r, e->a, 4);
    PCDeviceSetPixelShaderConstantsF(r + 4, e->b, 1);
    PCDeviceSetPixelShaderConstantsF(r + 5, e->c, 1);
    PCDeviceSetPixelShaderConstantsF(r + 6, e->d, 1);
  }
}
// write it here

struct Unk707da0Mtx {
  f32 f[16];
};
void FUN_00692930(Unk707da0Mtx *dst, Unk707da0Mtx *a, Unk707da0Mtx *b);

struct Unk707cb0Vec {
  f32 x, y, z;
};
void NuMtxSetIdentity(Unk707da0Mtx *m);
void NuVecNeg(Unk707cb0Vec *out, Unk707cb0Vec *v);
void NuVecCross(Unk707cb0Vec *out, Unk707cb0Vec *l, Unk707cb0Vec *r);
f32 NuVecNorm(Unk707cb0Vec *out, Unk707cb0Vec *v);
void NuMtxInv(Unk707da0Mtx *m, Unk707da0Mtx *m0);

// STUB: LEGOBATMAN 0x00707cb0
static void BuildLookMtx_00707cb0(Unk707da0Mtx *m, Unk707cb0Vec *a,
                                  Unk707cb0Vec *b, Unk707da0Mtx *out) {
  Unk707cb0Vec *r0 = (Unk707cb0Vec *)&m->f[0];
  Unk707cb0Vec *r1 = (Unk707cb0Vec *)&m->f[4];
  Unk707cb0Vec *r2 = (Unk707cb0Vec *)&m->f[8];
  Unk707cb0Vec n, c, t, u;
  Unk707da0Mtx inv;
  NuMtxSetIdentity(m);
  NuVecNeg(&n, a);
  *r1 = n;
  NuVecCross(&c, b, r1);
  t = c;
  NuVecCross(&u, r1, &t);
  *r2 = u;
  NuVecNorm(&n, r2);
  *r2 = n;
  NuVecCross(&c, r1, r2);
  *r0 = c;
  NuMtxInv(&inv, m);
  *out = inv;
}

// STUB: LEGOBATMAN 0x00707da0
static void FUN_00707da0(Unk707da0Mtx *in, char *out) {
  Unk707da0Mtx m;
  Unk707da0Mtx a;
  Unk707da0Mtx b;
  Unk707da0Mtx c;
  m.f[0] = 1.0f;
  m.f[1] = 0.0f;
  m.f[2] = 0.0f;
  m.f[3] = 0.0f;
  m.f[4] = 0.0f;
  m.f[5] = 1.0f;
  m.f[6] = 0.0f;
  m.f[7] = 0.0f;
  m.f[8] = 0.0f;
  m.f[9] = 0.0f;
  m.f[10] = 2.0f;
  m.f[11] = 0.0f;
  m.f[12] = 0.0f;
  m.f[13] = 0.0f;
  m.f[14] = -1.0f;
  m.f[15] = 1.0f;
  FUN_00692930(&a, in, in + 1);
  b = a;
  FUN_00692930(&c, &b, &m);
  *(Unk707da0Mtx *)(out + 0x10) = c;
}

// STUB: LEGOBATMAN 0x00707e60
static void FUN_00707e60(Unk707da0Mtx *in, char *out) {
  Unk707da0Mtx m;
  Unk707da0Mtx a;
  Unk707da0Mtx b;
  Unk707da0Mtx c;
  m.f[0] = 1.0f;
  m.f[1] = 0.0f;
  m.f[2] = 0.0f;
  m.f[3] = 0.0f;
  m.f[4] = 0.0f;
  m.f[5] = 1.0f;
  m.f[6] = 0.0f;
  m.f[7] = 0.0f;
  m.f[8] = 0.0f;
  m.f[9] = 0.0f;
  m.f[10] = 2.0f;
  m.f[11] = 0.0f;
  m.f[12] = 0.0f;
  m.f[13] = 0.0f;
  m.f[14] = -1.0f;
  m.f[15] = 1.0f;
  FUN_00692930(&a, in, in + 1);
  b = a;
  FUN_00692930(&c, &b, &m);
  *(Unk707da0Mtx *)(out + 0x10) = c;
}

// STUB: LEGOBATMAN 0x00707fb0
// does not compile yet: C4430: missing type specifier - int assumed. Note: C++
// does not support default-int
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
void PostShadowProjectBounds(i32 count, const NUVEC4 *vertices, NUVEC *offset, f32 scale, f32 *xmin_out, f32 *xmax_out,
                                        f32 *ymin_out, f32 *ymax_out) {
        f32 xmin = 3.402823466e38f;
        f32 xmax = -3.402823466e38f;
        f32 ymin = 3.402823466e38f;
        f32 ymax = -3.402823466e38f;
        for (i32 i = 0; i < count; ++i) {
            NUVEC result;
            NuVecAdd(&result, (NUVEC *)&vertices[i], offset);
            f32 x = result.x * scale / result.z;
            f32 y = result.y * scale / result.z;
            if (x < xmin) {
                xmin = x;
            } else if (x > xmax) {
                xmax = x;
            }
            if (y < ymin) {
                ymin = y;
            } else if (y > ymax) {
                ymax = y;
            }
        }
        *xmin_out = xmin;
        *xmax_out = xmax;
        *ymin_out = ymin;
        *ymax_out = ymax;
    }
#endif

// SYNTHETIC: LEGOBATMAN 0x00729d30 NuSSAOFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007040f0
void NuSSAOFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x00704100
void NuSSAOFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x00704110
void NuSSAOFilterGen::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x00704120
void NuSSAOFilterGen::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x00704130
void NuSSAOFilterGen::render() {}

#include "../numath/numtx.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OccluderSet { // size 0xa0
  OccluderSet();
  ~OccluderSet();
  static struct numtl_s *ms_pZOnlyMtl3D;
  static struct numtl_s *ms_pZOnlyMtl2D;
  static struct numtl_s *ms_pAlphaMtl2D;
  void Init(u32, VARIPTR *, VARIPTR);
  struct PC_OCCLUDER_RECORD *occluders; // 0x00
  u32 *indices;                         // 0x04
  u32 capacity;                         // 0x08
  u32 count;                            // 0x0c
  bool queries_prepared;                // 0x10
  u8 unknown_11[15];                    // 0x11
  NUMTX projection_matrix;              // 0x20
  NUMTX query_matrix;                   // 0x60
  bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void RenderOccluders(bool) const;
  void OnCameraSet();
  bool IsOccludedSphere(const NUVEC *, f32);
  void PrepareForQueries(const NUMTX *, const NUMTX *);
  static i32 SortByDepth(const void *, const void *);
  u32 GetCount();
  u32 GetCapacity();
  bool QueriesPrepared();
  void Clear();
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OcclusionManager { // size 0x170
  OcclusionManager();
  ~OcclusionManager();
  void Init(u32, VARIPTR *, VARIPTR);
  bool initialized;              // 0x000
  bool enabled;                  // 0x001
  u8 unknown_02[14];             // 0x002
  OccluderSet sets[2];           // 0x010
  OccluderSet *building_set;     // 0x150
  OccluderSet *current_set;      // 0x154
  f32 occluder_dot_threshold;    // 0x158
  f32 occluder_screen_threshold; // 0x15c
  u32 occluded_count;            // 0x160
  u32 query_count;               // 0x164
  u8 unknown_168[8];             // 0x168
  bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsOccludedSphere(const NUVEC *, f32);
  void EndFrame();
  void BeginFrame();
  void OnCameraSet();
  void RenderZPass() const;
  void RenderStats() const;
  void FUN_0072a240(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void AddOccluder(const NUVEC *, f32);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsInitialized();
  bool IsActive();
  void SetOccluderDotThreshold(f32 threshold);
  void SetOccluderScreenThreshold(f32 threshold);
  OccluderSet *GetCurrentSet();
  void SetEnabled(bool value);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00704210
bool OcclusionManager::IsActive() { return initialized && enabled; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00704230
void OcclusionManager::SetOccluderDotThreshold(f32 threshold) {
  occluder_dot_threshold = threshold;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00704240
void OcclusionManager::SetOccluderScreenThreshold(f32 threshold) {
  occluder_screen_threshold = threshold;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00704250
OccluderSet *OcclusionManager::GetCurrentSet() { return current_set; }

struct OccCorner {
  f32 x, y, z, w;
};
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

extern NUMTX vmtx;
#include "../numath/numtx_inline_unk.h"

// FUNCTION: LEGOBATMAN 0x0072a4d0
void OcclusionManager::AddOccluder(const NUVEC *center, f32 radius) {
  if (initialized && enabled) {
    __declspec(align(16)) OccCorner v[4];
    __declspec(align(16)) f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vmtx);
    OccCorner r, u, f;
    r.x = m[0] * radius, r.y = m[4] * radius, r.z = m[8] * radius;
    u.x = m[1] * radius, u.y = m[5] * radius, u.z = m[9] * radius;
    f.x = m[2] * radius, f.y = m[6] * radius, f.z = m[10] * radius;
    v[0].x = center->x;
    v[0].y = center->y;
    v[0].z = center->z;
    v[0].w = 1.0f;
    v[1].x = center->x;
    v[1].y = center->y;
    v[1].z = center->z;
    v[1].w = 1.0f;
    v[2].x = center->x;
    v[2].y = center->y;
    v[2].z = center->z;
    v[2].w = 1.0f;
    v[3].x = center->x;
    v[3].y = center->y;
    v[3].z = center->z;
    v[3].w = 1.0f;
    v[0].x += u.x;
    v[0].y += u.y;
    v[0].z += u.z;
    v[0].x -= r.x;
    v[0].y -= r.y;
    v[0].z -= r.z;
    v[0].x -= f.x;
    v[0].y -= f.y;
    v[0].z -= f.z;
    v[1].x += u.x;
    v[1].y += u.y;
    v[1].z += u.z;
    v[1].x += r.x;
    v[1].y += r.y;
    v[1].z += r.z;
    v[1].x += f.x;
    v[1].y += f.y;
    v[1].z += f.z;
    v[2].x -= u.x;
    v[2].y -= u.y;
    v[2].z -= u.z;
    v[2].x += r.x;
    v[2].y += r.y;
    v[2].z += r.z;
    v[2].x += f.x;
    v[2].y += f.y;
    v[2].z += f.z;
    v[3].x -= u.x;
    v[3].y -= u.y;
    v[3].z -= u.z;
    v[3].x -= r.x;
    v[3].y -= r.y;
    v[3].z -= r.z;
    v[3].x -= f.x;
    v[3].y -= f.y;
    v[3].z -= f.z;
    FUN_0072a240((const NUVEC *)&v[0], (const NUVEC *)&v[1],
                 (const NUVEC *)&v[2], (const NUVEC *)&v[3]);
  }
}

// FUNCTION: LEGOBATMAN 0x0072a790
void OcclusionManager::AddOccluder(const NUVEC *min, const NUVEC *max,
                                   const NUMTX *mtx) {
  OccCorner la, lb;
  if (initialized && enabled) {
    __declspec(align(16)) OccCorner c[8];
    OccCorner *p = c;
    OcclusionManager *self = this;
    la.x = min->x;
    la.y = min->y;
    la.z = min->z;
    lb.x = max->x;
    lb.y = max->y;
    lb.z = max->z;
    f32 ax = la.x, ay = la.y, az = la.z;
    f32 bx = lb.x, by = lb.y, bz = lb.z;
    c[0].x = ax;
    c[0].y = by;
    c[0].z = az;
    c[0].w = 1.0f;
    c[1].x = bx;
    c[1].y = by;
    c[1].z = bz;
    c[1].w = 1.0f;
    c[2].x = bx;
    c[2].y = ay;
    c[2].z = bz;
    c[2].w = 1.0f;
    c[3].x = ax;
    c[3].y = ay;
    c[3].z = az;
    c[3].w = 1.0f;
    c[4].x = ax;
    c[4].y = by;
    c[4].z = bz;
    c[4].w = 1.0f;
    c[5].x = bx;
    c[5].y = by;
    c[5].z = az;
    c[5].w = 1.0f;
    c[6].x = bx;
    c[6].y = ay;
    c[6].z = az;
    c[6].w = 1.0f;
    c[7].x = ax;
    c[7].y = ay;
    c[7].z = bz;
    c[7].w = 1.0f;
    i32 i = 8;
    do {
      NuVecMtxTransform((nuvec_s *)p, (nuvec_s *)p, (numtx_s *)mtx);
      ++p;
    } while (--i != 0);
    self->FUN_0072a240((const NUVEC *)&c[0], (const NUVEC *)&c[1],
                       (const NUVEC *)&c[2], (const NUVEC *)&c[3]);
    self->FUN_0072a240((const NUVEC *)&c[4], (const NUVEC *)&c[5],
                       (const NUVEC *)&c[6], (const NUVEC *)&c[7]);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072a920
void OcclusionManager::RenderZPass() const {
  if (initialized && enabled) {
    current_set->RenderOccluders(true);
  }
}

extern OcclusionManager g_OcclusionManager;

// FUNCTION: LEGOBATMAN 0x0072aec0
void OcclusionManagerEndFrame_0072aec0(void) {
  if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
    OccluderSet *old_building = g_OcclusionManager.building_set;
    OccluderSet *s = g_OcclusionManager.current_set;
    g_OcclusionManager.building_set = s;
    g_OcclusionManager.current_set = old_building;
    s->count = 0;
    *(u32 *)&s->queries_prepared = 0;
    s->unknown_11[3] = 0;
    g_OcclusionManager.occluded_count = 0;
    g_OcclusionManager.query_count = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072af40
void NuOcclusionManagerAddOccluderSphere(const NUVEC *center, f32 radius) {
  g_OcclusionManager.AddOccluder(center, radius);
}

struct InstSurfSlot;
struct InstSurfSlots {
  bool Add(InstSurfSlot *slot);
};
struct ShadowSlotView {
  char pad0[6];
  char flag;
  char pad1[0x12e8 - 7];
  int value;
};
extern InstSurfSlots nuspecial_shadow_manager;
extern int g_ShadowDirty;

// FUNCTION: LEGOBATMAN 0x0072afa0
void NuShadowSlotAdd(ShadowSlotView *slot, int value) {
  if (slot->flag) {
    nuspecial_shadow_manager.Add((InstSurfSlot *)slot);
    slot->value = value;
    g_ShadowDirty = 1;
  }
}

extern unsigned char g_dynamicLightUsed[20];
extern unsigned char g_dynamicLightsInit;
struct DynLight : Cam00705500 {
  char padx[0x12f0 - sizeof(Cam00705500)];
};
extern DynLight g_dynamicLights[];
extern void Unk_006fceb0(void);

// STUB: LEGOBATMAN 0x0072afd0
Cam00705500 *NuDynamicLightAlloc(void) {
  if (!g_dynamicLightsInit) {
    int *p = (int *)g_dynamicLightUsed;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    g_dynamicLightsInit = 1;
  }
  int i = 0;
  do {
    if (!g_dynamicLightUsed[i]) {
      g_dynamicLightUsed[i] = 1;
      Cam00705500 *c = &g_dynamicLights[i];
      c->Init();
      return c;
    }
    i++;
  } while (i != 20);
  Unk_006fceb0();
  return 0;
}
