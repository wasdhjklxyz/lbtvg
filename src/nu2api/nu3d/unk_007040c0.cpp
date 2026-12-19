// nu2api/nu3d: NuSSAOFilterGen (RTTI vtable 0x897dc4; saga
// nupostfilter_generic.cpp). File boundary unproven.

#include <stdlib.h>

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "nucamera.h"

extern "C" f32 NuFsqrt(f32 f);

// GLOBAL: LEGOBATMAN 0x00897ae8
extern u16 PostShadowCubeFaceIndices[6][4];
// GLOBAL: LEGOBATMAN 0x00897b60
extern u16 cubeEdgeIndices[12][2];
// GLOBAL: LEGOBATMAN 0x00897b90
extern i32 cubeEdgeTopologies[12][2];
// GLOBAL: LEGOBATMAN 0x009a76c8
extern f32 PostShadowPlaneExtrusion;

struct __declspec(align(16)) NUVEC4 {
  f32 x, y, z, w;

  NUVEC4() {}
  nuvec_s operator-(const NUVEC4 &o) const;
};
void NuVec4MtxTransform(NUVEC4 *out, const NUVEC *v, const NUMTX *m);

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecCross(NUVEC *out, const NUVEC *l, const NUVEC *r);
f32 NuVecNorm(NUVEC *out, NUVEC *v);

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

#include "../numath/nuplane.h"

// LB1 layout, from tools/disasm.py of 0x7055c0: groups start at 0x180, stride
// 0x2d0.
struct PcFrustumGroup07055c0 {
  u8 unknown_0000[0x180];
  NUPLANE planes[12]; // 0x180
  i32 plane_count;    // 0x240
  u8 unknown_0244[0x8c];
};

class PCFrustumClipSet {
public:
  u8 unknown_0000[0x180];
  PcFrustumGroup07055c0 first_group; // 0x180
  bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
};

struct PlaneDotPoint {
  f32 x, y, z, w;
};

static inline f32 PlaneDot(const NUPLANE *plane, PlaneDotPoint p) {
  return plane->a * p.x + p.y * plane->b + plane->c * p.z;
}

// STUB: LEGOBATMAN 0x007055c0
bool PCFrustumClipSet::TestBox(const NUVEC *minimum, const NUVEC *maximum,
                               i32 group_index) {
  PcFrustumGroup07055c0 *group = &first_group + group_index;
  NUVEC4 corners[8];
  corners[0].x = minimum->x;
  corners[0].y = minimum->y;
  corners[0].z = minimum->z;
  corners[1].x = minimum->x;
  corners[1].y = maximum->y;
  corners[1].z = minimum->z;
  corners[2].x = maximum->x;
  corners[2].y = maximum->y;
  corners[2].z = minimum->z;
  corners[3].x = maximum->x;
  corners[3].y = minimum->y;
  corners[3].z = minimum->z;
  corners[4].x = minimum->x;
  corners[4].y = minimum->y;
  corners[4].z = maximum->z;
  corners[5].x = minimum->x;
  corners[5].y = maximum->y;
  corners[5].z = maximum->z;
  corners[6].x = maximum->x;
  corners[6].y = maximum->y;
  corners[6].z = maximum->z;
  corners[7].x = maximum->x;
  corners[7].y = minimum->y;
  corners[7].z = maximum->z;
  for (i32 plane_index = 0; plane_index < group->plane_count; ++plane_index) {
    const NUPLANE *plane = &group->planes[plane_index];
    i32 corner_index;
    for (corner_index = 0; corner_index < 8; ++corner_index) {
      f32 distance = PlaneDot(plane, *(PlaneDotPoint *)&corners[corner_index]);
      distance += plane->d;
      if (distance > 0.0f) {
        break;
      }
    }
    if (corner_index == 8) {
      return false;
    }
  }
  return true;
}

// STUB: LEGOBATMAN 0x00705850
i32 rawClip(const NUVEC4 *input, NUVEC4 *output, i32, const NUVEC4 *plane) {
  i32 count = 0;
  NUVEC4 *out = output;
  NUVEC4 *dst;
  for (i32 edge = 0; edge < 12; ++edge) {
    const NUVEC4 *a = &input[cubeEdgeIndices[edge][0]];
    const NUVEC4 *b = &input[cubeEdgeIndices[edge][1]];
    f32 da = (a->x * plane->x + a->y * plane->y + a->z * plane->z) + plane->w;
    f32 dot_b = plane->x * b->x + plane->y * b->y + b->z * plane->z;
    f32 db = dot_b + plane->w;
    if (da > 0.0f) {
      dst = out++;
      dst->x = a->x;
      dst->y = a->y;
      dst->z = a->z;
      dst->w = a->w;
      ++count;
      if (db > 0.0f) {
        ++count;
        dst = out++;
        dst->x = b->x;
        dst->y = b->y;
        dst->z = b->z;
        dst->w = b->w;
      } else {
        ++count;
        dst = out++;
        f32 t = da / (da - db);
        NUVEC4 delta;
        delta.x = b->x - a->x;
        delta.y = b->y - a->y;
        delta.z = b->z - a->z;
        NUVEC4 scaled;
        scaled.x = delta.x * t;
        scaled.y = delta.y * t;
        scaled.z = delta.z * t;
        NUVEC4 point;
        point.x = a->x + scaled.x;
        point.y = a->y + scaled.y;
        point.z = a->z + scaled.z;
        dst->x = point.x;
        dst->y = point.y;
        dst->z = point.z;
        dst->w = point.w;
      }
    } else if (db > 0.0f) {
      dst = out++;
      dst->x = b->x;
      dst->y = b->y;
      dst->z = b->z;
      dst->w = b->w;
      ++count;
      ++count;
      dst = out++;
      f32 t = -da / (db - da);
      NUVEC4 delta;
      delta.x = b->x - a->x;
      delta.y = b->y - a->y;
      delta.z = b->z - a->z;
      NUVEC4 scaled;
      scaled.x = delta.x * t;
      scaled.y = delta.y * t;
      scaled.z = delta.z * t;
      __declspec(align(16)) NUVEC4 point;
      point.x = a->x + scaled.x;
      point.y = a->y + scaled.y;
      point.z = a->z + scaled.z;
      dst->x = point.x;
      dst->y = point.y;
      dst->z = point.z;
      dst->w = point.w;
    }
  }
  return count;
}

static inline void NuVec4Transform(NUVEC4 *out, const NUVEC4 *in,
                                   const NUMTX *matrix) {
  out->x = in->y * matrix->m10 + in->x * matrix->m00 + matrix->m20 * in->z +
           matrix->m30;
  out->y = in->y * matrix->m11 + matrix->m01 * in->x + in->z * matrix->m21 +
           matrix->m31;
  out->z = in->y * matrix->m12 + matrix->m02 * in->x + in->z * matrix->m22 +
           matrix->m32;
  out->w = in->y * matrix->m13 + matrix->m03 * in->x + in->z * matrix->m23 +
           matrix->m33;
}

// GLOBAL: LEGOBATMAN 0x009a74a0
extern NUVEC4 PostShadowSymmetricCorners[8];
// GLOBAL: LEGOBATMAN 0x009a7520
extern NUVEC4 PostShadowPositiveCorners[8];

// STUB: LEGOBATMAN 0x00705d70
void PostShadowComputeClippingPlanes(const NUMTX *matrix, bool zero_near,
                                     NUVEC4 *left, NUVEC4 *right,
                                     NUVEC4 *bottom, NUVEC4 *top,
                                     NUVEC4 *near_plane, NUVEC4 *far_plane) {
  const NUVEC4 *source =
      zero_near ? PostShadowPositiveCorners : PostShadowSymmetricCorners;
  NUVEC4 corners[8];
  for (i32 i = 0; i < 8; ++i) {
    const NUVEC4 *in = &source[i];
    NUVEC4 result;
    f32 inverse;
    NuVec4Transform(&result, in, matrix);
    inverse = 1.0f / result.w;
    result.x *= inverse;
    result.y *= inverse;
    result.z *= inverse;
    corners[i].x = result.x;
    corners[i].y = result.y;
    corners[i].z = result.z;
    corners[i].w = result.w;
  }
  NUVEC4 near_up;
  near_up.x = corners[1].x - corners[0].x;
  near_up.y = corners[1].y - corners[0].y;
  near_up.z = corners[1].z - corners[0].z;
  NUVEC4 depth_left;
  depth_left.x = corners[4].x - corners[0].x;
  depth_left.y = corners[4].y - corners[0].y;
  depth_left.z = corners[4].z - corners[0].z;
  NUVEC4 far_left;
  far_left.x = corners[5].x - corners[6].x;
  far_left.y = corners[5].y - corners[6].y;
  far_left.z = corners[5].z - corners[6].z;
  NUVEC4 near_right;
  near_right.x = corners[3].x - corners[0].x;
  near_right.y = corners[3].y - corners[0].y;
  near_right.z = corners[3].z - corners[0].z;
  NUVEC4 far_down;
  far_down.x = corners[7].x - corners[6].x;
  far_down.y = corners[7].y - corners[6].y;
  far_down.z = corners[7].z - corners[6].z;
  __declspec(align(16)) NUVEC4 depth_right;
  depth_right.x = corners[2].x - corners[6].x;
  depth_right.y = corners[2].y - corners[6].y;
  depth_right.z = corners[2].z - corners[6].z;
  NuVecCross((NUVEC *)left, (NUVEC *)&near_up, (NUVEC *)&depth_left);
  NuVecNorm((NUVEC *)left, (NUVEC *)left);
  f32 dot = (left->y * corners[0].y + left->x * corners[0].x) +
            left->z * corners[0].z;
  left->w = -dot;
  NuVecCross((NUVEC *)right, (NUVEC *)&depth_right, (NUVEC *)&far_down);
  NuVecNorm((NUVEC *)right, (NUVEC *)right);
  dot = (right->y * corners[6].y + right->x * corners[6].x) +
        right->z * corners[6].z;
  right->w = -dot;
  NuVecCross((NUVEC *)top, (NUVEC *)&far_left, (NUVEC *)&depth_right);
  NuVecNorm((NUVEC *)top, (NUVEC *)top);
  dot = (top->y * corners[6].y + top->x * corners[6].x) + top->z * corners[6].z;
  top->w = -dot;
  NuVecCross((NUVEC *)bottom, (NUVEC *)&depth_left, (NUVEC *)&near_right);
  NuVecNorm((NUVEC *)bottom, (NUVEC *)bottom);
  dot = (bottom->y * corners[0].y + bottom->x * corners[0].x) +
        bottom->z * corners[0].z;
  bottom->w = -dot;
  NuVecCross((NUVEC *)far_plane, (NUVEC *)&far_down, (NUVEC *)&far_left);
  NuVecNorm((NUVEC *)far_plane, (NUVEC *)far_plane);
  dot = (far_plane->y * corners[6].y + far_plane->x * corners[6].x) +
        far_plane->z * corners[6].z;
  far_plane->w = -dot;
  NuVecCross((NUVEC *)near_plane, (NUVEC *)&near_right, (NUVEC *)&near_up);
  NuVecNorm((NUVEC *)near_plane, (NUVEC *)near_plane);
  dot = (near_plane->y * corners[0].y + near_plane->x * corners[0].x) +
        near_plane->z * corners[0].z;
  near_plane->w = -dot;
}

// FUNCTION: LEGOBATMAN 0x00706150
static void PostShadowMakePlanePrivate(const NUVEC4 *origin,
                                       const NUVEC4 *point_a,
                                       const NUVEC4 *point_b, NUVEC4 *plane) {
  __declspec(align(16)) NUVEC a = {
      point_a->x - origin->x, point_a->y - origin->y, point_a->z - origin->z};
  __declspec(align(16)) NUVEC b = {
      point_b->x - origin->x, point_b->y - origin->y, point_b->z - origin->z};
  NuVecCross((NUVEC *)plane, &a, &b);
  NuVecNorm((NUVEC *)plane, (NUVEC *)plane);
  plane->w = 1.0f;
  f32 dot = origin->y * plane->y + origin->x * plane->x + origin->z * plane->z;
  plane->w = -dot;
}

// Register helper (eax source, ecx destination); its single caller is the
// frustum cube below.
static __declspec(noinline) void NuMtxCopyRaw(NUMTX *destination,
                                              const NUMTX *source) {
  destination->m00 = source->m00;
  destination->m01 = source->m01;
  destination->m02 = source->m02;
  destination->m03 = source->m03;
  destination->m10 = source->m10;
  destination->m11 = source->m11;
  destination->m12 = source->m12;
  destination->m13 = source->m13;
  destination->m20 = source->m20;
  destination->m21 = source->m21;
  destination->m22 = source->m22;
  destination->m23 = source->m23;
  destination->m30 = source->m30;
  destination->m31 = source->m31;
  destination->m32 = source->m32;
  destination->m33 = source->m33;
}

static inline void OccluderVertexSet(NUVEC4 *v, f32 x, f32 y, f32 z, f32 w) {
  v->x = x;
  v->y = y;
  v->z = z;
  v->w = w;
}

#define POST_SHADOW_FAR_CORNER_X(corners, far_scale, i, x_expr)                \
  do {                                                                         \
    __declspec(align(16)) NUVEC4 scaled;                                       \
    scaled.x = x_expr;                                                         \
    scaled.y = corners[i].y * far_scale;                                       \
    scaled.z = corners[i].z * far_scale;                                       \
    OccluderVertexSet(&corners[(i) + 4], scaled.x, scaled.y, scaled.z,         \
                      scaled.w);                                               \
  } while (0)

#define POST_SHADOW_FAR_CORNER(corners, far_scale, i)                          \
  POST_SHADOW_FAR_CORNER_X(corners, far_scale, i, corners[i].x *far_scale)

// STUB: LEGOBATMAN 0x007061e0
void PostShadowComputeFrustumCube(const NUCAMERA *camera, NUVEC4 *corners,
                                  NUVEC4 *plane) {
  f32 half_fov = (f32)((f64)camera->fov * 0.5);
  i32 angle = (i32)((f64)half_fov * 10430.3779296875);
  f32 height =
      NuSinApprox(angle) * camera->near_clip / NuSinApprox(angle + 0x4000);
  f32 width = height / camera->aspect;
  f32 far_scale = camera->far_clip / camera->near_clip;
  OccluderVertexSet(&corners[0], -width, -height, camera->near_clip, 1.0f);
  OccluderVertexSet(&corners[1], -width, height, camera->near_clip, 1.0f);
  OccluderVertexSet(&corners[2], width, height, camera->near_clip, 1.0f);
  OccluderVertexSet(&corners[3], width, -height, camera->near_clip, 1.0f);
  POST_SHADOW_FAR_CORNER(corners, far_scale, 0);
  POST_SHADOW_FAR_CORNER(corners, far_scale, 1);
  POST_SHADOW_FAR_CORNER(corners, far_scale, 2);
  POST_SHADOW_FAR_CORNER(corners, far_scale, 3);
  NUMTX matrix;
  NuMtxCopyRaw(&matrix, &camera->mtx);
  for (i32 i = 0; i < 8; ++i) {
    NuVecMtxTransform((NUVEC *)&corners[i], (NUVEC *)&corners[i], &matrix);
  }
  PostShadowMakePlanePrivate(&corners[4], &corners[5], &corners[6], plane);
}

// FUNCTION: LEGOBATMAN 0x00706410
static void PostShadowMakePlaneFromNormal(const NUVEC4 *origin,
                                          const NUVEC *normal, NUVEC4 *plane) {
  OccluderVertexSet(plane, normal->x, normal->y, normal->z, 0.0f);
  NuVecNorm((NUVEC *)plane, (NUVEC *)plane);
  plane->w = 1.0f;
  f32 dot = origin->y * plane->y + origin->x * plane->x + origin->z * plane->z;
  plane->w = -dot;
}

// STUB: LEGOBATMAN 0x00706470
i32 PostShadowComputePlanes(const NUVEC4 *direction, const NUVEC4 *corners,
                            NUVEC4 *planes) {
  i32 count = 0;
  NUVEC4 extruded;
  f32 extrusion = -PostShadowPlaneExtrusion;
  __declspec(align(16)) NUVEC offset = {direction->x * extrusion,
                                        direction->y * extrusion,
                                        direction->z * extrusion};
  u8 positive[6];
  __declspec(align(16)) NUVEC b;
  __declspec(align(16)) NUVEC a;
  __declspec(align(16)) NUVEC normal;
  i32 face;
  NUVEC4 *output = planes;
  for (face = 0; face < 6; ++face) {
    const NUVEC4 *origin = &corners[PostShadowCubeFaceIndices[face][0]];
    const NUVEC4 *point_a = &corners[PostShadowCubeFaceIndices[face][1]];
    const NUVEC4 *point_b = &corners[PostShadowCubeFaceIndices[face][2]];
    b.x = point_b->x - origin->x;
    b.y = point_b->y - origin->y;
    b.z = point_b->z - origin->z;
    a.x = point_a->x - origin->x;
    a.y = point_a->y - origin->y;
    a.z = point_a->z - origin->z;
    NuVecCross(&normal, &a, &b);
    f32 dot = (normal.y * offset.y + normal.x * offset.x) + normal.z * offset.z;
    positive[face] = dot >= 0.0f;
    if (positive[face] == 0) {
      NUVEC inward = {-normal.x, -normal.y, -normal.z};
      PostShadowMakePlaneFromNormal(origin, &inward, output);
      ++count;
      ++output;
    }
  }
  output = planes + count;
  for (i32 edge = 0; edge < 12 && count < 9; ++edge) {
    u8 first_positive = positive[cubeEdgeTopologies[edge][0]];
    if (first_positive != positive[cubeEdgeTopologies[edge][1]]) {
      const NUVEC4 *origin = &corners[cubeEdgeIndices[edge][0]];
      const NUVEC4 *other = &corners[cubeEdgeIndices[edge][1]];
      extruded.x = origin->x + offset.x;
      extruded.y = origin->y + offset.y;
      extruded.z = origin->z + offset.z;
      if (first_positive != 0) {
        PostShadowMakePlanePrivate(origin, other, &extruded, output);
      } else {
        PostShadowMakePlanePrivate(&extruded, other, origin, output);
      }
      ++count;
      ++output;
    }
  }
  return count;
}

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

// STUB: LEGOBATMAN 0x00706700
void PostShadowComputeCapsule(const NUVEC4 *direction, const NUVEC4 *corners,
                              NUVEC4 *center, NUVEC4 *endpoint, f32 *radius) {
  center->x = corners[0].x;
  center->y = corners[0].y;
  center->z = corners[0].z;
  center->w = corners[0].w;
  for (i32 i = 1; i < 8; ++i) {
    center->x += corners[i].x;
    center->y += corners[i].y;
    center->z += corners[i].z;
  }
  center->x = center->x * 0.125;
  center->y = center->y * 0.125;
  center->z = center->z * 0.125;
  *radius = 0.0f;
  f32 distance;
  __declspec(align(16)) NUVEC4 delta;
  for (i32 i = 0; i < 8; ++i) {
    delta.x = center->x - corners[i].x;
    delta.y = center->y - corners[i].y;
    delta.z = center->z - corners[i].z;
    distance = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
    if (distance > *radius) {
      *radius = distance;
    }
  }
  *radius = NuFsqrt(distance);
  NUVEC scaled = {(f32)((f64)direction->x * 100.0),
                  (f32)((f64)direction->y * 100.0),
                  (f32)((f64)direction->z * 100.0)};
  delta.x = center->x - scaled.x;
  delta.y = center->y - scaled.y;
  delta.z = center->z - scaled.z;
  OccluderVertexSet(endpoint, delta.x, delta.y, delta.z, delta.w);
}

// FUNCTION: LEGOBATMAN 0x007069d0
static i32 ShadowSegmentClip(const SscVec *start, const SscVec *end,
                             const SscVec *point, f32 radius0, f32 radius1) {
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

// Stand-in for the real caller (a PC_SPECIAL_SHADOW_LIGHT method elsewhere) so
// the static is emitted.
i32 Unk_ShadowSegmentClip_Caller(const SscVec *start, const SscVec *end,
                                 const SscVec *point, f32 radius0,
                                 f32 radius1) {
  return ShadowSegmentClip(start, end, point, radius0, radius1);
}

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// STUB: LEGOBATMAN 0x00706c90
void FUN_00706c90(char *p) {
  PCDeviceSetPixelShaderConstantsF(0x85, (f32 *)(p + 0x12c), 1);
  PCDeviceSetPixelShaderConstantsF(0x86, (f32 *)(p + 0x13c), 1);
  PCDeviceSetPixelShaderConstantsF(0x88, (f32 *)(p + 0x14c), 1);
  f32 *e = (f32 *)(p + 0x19c);
  u32 r = 0x89;
  for (i32 i = 0; i < *(i32 *)(p + 0x124); i++, e += 28, r += 7) {
    PCDeviceSetPixelShaderConstantsF(r, e - 16, 4);
    PCDeviceSetPixelShaderConstantsF(r + 4, e, 1);
    PCDeviceSetPixelShaderConstantsF(r + 5, e + 4, 1);
    PCDeviceSetPixelShaderConstantsF(r + 6, e + 8, 1);
  }
}
// write it here

struct Unk707da0Mtx {
  f32 f[16];
};
void FUN_00692930(Unk707da0Mtx *dst, Unk707da0Mtx *a, Unk707da0Mtx *b);
void FUN_00692930(NUMTX *dst, NUMTX *a, NUMTX *b);

void NuMtxSetIdentity(Unk707da0Mtx *m);
void NuVecNeg(NUVEC *out, NUVEC *v);
void NuMtxInv(Unk707da0Mtx *m, Unk707da0Mtx *m0);

// STUB: LEGOBATMAN 0x00707cb0
static void BuildLookMtx_00707cb0(Unk707da0Mtx *m, NUVEC *a, NUVEC *b,
                                  Unk707da0Mtx *out) {
  NUVEC *r0 = (NUVEC *)&m->f[0];
  NUVEC *r1 = (NUVEC *)&m->f[4];
  NUVEC *r2 = (NUVEC *)&m->f[8];
  NUVEC n, c, t;
  Unk707da0Mtx inv;
  NuMtxSetIdentity(m);
  NuVecNeg(&n, a);
  *r1 = n;
  NuVecCross(&c, b, r1);
  t = c;
  NuVecCross(&c, r1, &t);
  *r2 = c;
  NuVecNorm(&n, r2);
  *r2 = n;
  NuVecCross(&c, r1, r2);
  *r0 = c;
  NuMtxInv(&inv, m);
  *out = inv;
}

// FUNCTION: LEGOBATMAN 0x00707da0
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

// FUNCTION: LEGOBATMAN 0x00707e60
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

// Stand-in callers (originals are in other TUs): keep the statics emitted.
void Unk_00707cb0_Caller(Unk707da0Mtx *m, NUVEC *a, NUVEC *b,
                         Unk707da0Mtx *out) {
  BuildLookMtx_00707cb0(m, a, b, out);
}

void Unk_00707da0_Caller(Unk707da0Mtx *in, char *out) {
  FUN_00707da0(in, out);
  FUN_00707e60(in, out);
}

void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
// GLOBAL: LEGOBATMAN 0x00897df0
extern NUMTX g_unk00897df0;

// FUNCTION: LEGOBATMAN 0x00707f20
static void FUN_00707f20(char *light, char *out) {
  NUMTX inv;
  NUMTX copy1;
  NUMTX product;
  NUMTX copy2;
  NUMTX result;
  NuMtxInvH(&inv, (const NUMTX *)(light + 0x60));
  copy1 = inv;
  FUN_00692930(&product, &copy1, (NUMTX *)(out + 0x10));
  copy2 = product;
  FUN_00692930(&result, &copy2, &g_unk00897df0);
  *(NUMTX *)(out + 0x50) = result;
}

void Unk_00707f20_Caller(char *light, char *out) { FUN_00707f20(light, out); }

// FUNCTION: LEGOBATMAN 0x00707fb0
static void PostShadowProjectBounds(i32 count, const NUVEC4 *vertices,
                                    NUVEC *offset, f32 scale, f32 *xmin_out,
                                    f32 *xmax_out, f32 *ymin_out,
                                    f32 *ymax_out) {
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

// Stand-in caller (original caller 0x0072b170 is in numtl_unk.cpp): keeps the
// static's register convention alive.
void Unk_PostShadowProjectBounds_Caller(i32 n, const NUVEC4 *v, NUVEC *o,
                                        f32 *a, f32 *b, f32 *c, f32 *d) {
  PostShadowProjectBounds(n, v, o, 1.0f, a, b, c, d);
}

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
  u32 valid_count;                      // 0x10
  bool queries_prepared;                // 0x14
  u8 unknown_15[11];                    // 0x15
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

#include "../numath/numtx_inline_unk.h"

static f32 Nu3dIncludesFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

static inline void OccluderCross(NUVEC *dst, const NUVEC &a, const NUVEC &b) {
  NuVecCross(dst, (NUVEC *)&a, (NUVEC *)&b);
}

struct PC_OCCLUDER_RECORD { // size 0xa0
  NUVEC4 vertices[4];       // 0x00
  NUVEC4 transformed[4];    // 0x40
  f32 min_x;                // 0x80
  f32 max_x;                // 0x84
  f32 min_y;                // 0x88
  f32 max_y;                // 0x8c
  f32 min_depth;            // 0x90
  f32 depth;                // 0x94
  u8 unknown_98[8];         // 0x98
};

// FUNCTION: LEGOBATMAN 0x0072abf0
void OccluderSet::PrepareForQueries(const NUMTX *query,
                                    const NUMTX *projection) {
  projection_matrix = *projection;
  query_matrix = *query;
  for (u32 index = 0; index != count; ++index) {
    PC_OCCLUDER_RECORD &record = occluders[index];
    record.min_x = 1000000.0f;
    record.min_y = 1000000.0f;
    record.min_depth = 1000000.0f;
    record.max_x = -1000000.0f;
    record.max_y = -1000000.0f;
    record.depth = -1000000.0f;
    bool valid = true;
    for (u32 vertex = 0; vertex != 4; ++vertex) {
      NuVec4MtxTransform(&record.transformed[vertex],
                         (NUVEC *)&record.vertices[vertex], &projection_matrix);
      if (!(record.transformed[vertex].w > 0.0f)) {
        valid = false;
        break;
      }
      record.transformed[vertex].x /= record.transformed[vertex].w;
      record.transformed[vertex].y /= record.transformed[vertex].w;
      record.transformed[vertex].z /= record.transformed[vertex].w;
      record.min_x = record.transformed[vertex].x < record.min_x
                         ? record.transformed[vertex].x
                         : record.min_x;
      record.min_y = record.transformed[vertex].y < record.min_y
                         ? record.transformed[vertex].y
                         : record.min_y;
      record.max_x = record.transformed[vertex].x > record.max_x
                         ? record.transformed[vertex].x
                         : record.max_x;
      record.max_y = record.transformed[vertex].y > record.max_y
                         ? record.transformed[vertex].y
                         : record.max_y;
      record.min_depth = record.transformed[vertex].w < record.min_depth
                             ? record.transformed[vertex].w
                             : record.min_depth;
      record.depth = record.transformed[vertex].w > record.depth
                         ? record.transformed[vertex].w
                         : record.depth;
    }
    if (valid && (record.depth < 0.0f || record.min_depth < 0.0f ||
                  record.max_x < -1.0f || record.min_x > 1.0f ||
                  record.max_y < -1.0f || record.min_y > 1.0f)) {
      valid = false;
    }
    if (valid) {
      indices[index] = index;
    } else {
      indices[index] = 0xffffffffu;
    }
  }
  qsort(indices, count, sizeof(*indices), SortByDepth);
  valid_count = count;
  for (u32 i = 0; i != count; ++i) {
    if (indices[i] == 0xffffffffu) {
      valid_count = i;
      break;
    }
  }
  queries_prepared = true;
}

// FUNCTION: LEGOBATMAN 0x007043b0
i32 OccluderSet::SortByDepth(const void *left, const void *right) {
  i32 a = *static_cast<const i32 *>(left);
  i32 b = *static_cast<const i32 *>(right);
  if (a == -1) {
    return 1;
  }
  if (b == -1) {
    return -1;
  }
  PC_OCCLUDER_RECORD *records = g_OcclusionManager.current_set->occluders;
  return records[a].depth < records[b].depth ? -1 : 1;
}

// STUB: LEGOBATMAN 0x00704400
bool OccluderSet::IsOccludedSphere(const NUVEC *center, f32 radius) {
  if (!queries_prepared || valid_count == 0) {
    return false;
  }
  __declspec(align(16)) NUVEC4 normal;
  NUVEC cross;
  NUVEC delta;
  i32 i;
  f32 screen_radius;
  NUVEC4 projected;
  i32 limit;
  NuVec4MtxTransform(&projected, center, &projection_matrix);
  if (projected.w < radius) {
    return false;
  }
  projected.x /= projected.w;
  projected.y /= projected.w;
  projected.z /= projected.w;
  screen_radius = radius / projected.w;
  limit = static_cast<i32>(count) > 100 ? 100 : static_cast<i32>(count);
  for (i = 0; i != limit; ++i) {
    if (indices[i] == 0xffffffffu) {
      continue;
    }
    PC_OCCLUDER_RECORD &record = occluders[indices[i]];
    if (record.depth > projected.w - radius - 2.0) {
      return false;
    }
    if (projected.x - screen_radius > record.max_x ||
        projected.y - screen_radius > record.max_y ||
        projected.x + screen_radius < record.min_x ||
        projected.y + screen_radius < record.min_y) {
      continue;
    }
    OccluderCross(&cross, record.transformed[2] - record.transformed[0],
                  record.transformed[1] - record.transformed[0]);
    bool clockwise = cross.z > 0.0f;
    normal.z = normal.w = 0.0f;
    i32 edge;
    for (edge = 0; edge != 4; ++edge) {
      i32 start = edge;
      i32 end = (edge + 1) % 4;
      if (!clockwise) {
        end = 3 - end;
        start = 3 - edge;
      }
      const NUVEC4 &first = record.transformed[start];
      const NUVEC4 &second = record.transformed[end];
      normal.x = second.y - first.y;
      normal.y = -(second.x - first.x);
      NuVecNorm((NUVEC *)&normal, (NUVEC *)&normal);
      normal.z = normal.w = 0.0f;
      delta.x = projected.x - first.x;
      delta.y = projected.y - first.y;
      delta.z = 0.0f;
      f32 distance =
          normal.x * delta.x + normal.y * delta.y + normal.z * delta.z;
      if (distance - screen_radius < 0.0) {
        break;
      }
    }
    if (edge == 4) {
      return true;
    }
  }
  return false;
}

// STUB: LEGOBATMAN 0x007046f0
bool OccluderSet::IsOccludedOBB(const NUVEC *minimum, const NUVEC *maximum,
                                const NUMTX *matrix) {
  f32 min_x = 1000000.0f;
  f32 min_y = 1000000.0f;
  f32 min_depth = 1000000.0f;
  f32 max_x = -1000000.0f;
  f32 max_y = -1000000.0f;
  if (!valid_count || !queries_prepared) {
    return false;
  }
  NUVEC4 corners[8];
  OccluderVertexSet(&corners[0], minimum->x, maximum->y, minimum->z, 1.0f);
  OccluderVertexSet(&corners[1], minimum->x, maximum->y, maximum->z, 1.0f);
  OccluderVertexSet(&corners[2], maximum->x, maximum->y, maximum->z, 1.0f);
  OccluderVertexSet(&corners[3], maximum->x, maximum->y, minimum->z, 1.0f);
  OccluderVertexSet(&corners[4], minimum->x, minimum->y, minimum->z, 1.0f);
  OccluderVertexSet(&corners[5], minimum->x, minimum->y, maximum->z, 1.0f);
  OccluderVertexSet(&corners[6], maximum->x, minimum->y, maximum->z, 1.0f);
  OccluderVertexSet(&corners[7], maximum->x, minimum->y, minimum->z, 1.0f);
  NUMTX transform;
  if (matrix) {
    FUN_00692930(&transform, (NUMTX *)matrix, &projection_matrix);
  } else {
    NuMtxCopyRaw(&transform, &projection_matrix);
  }
  for (u32 i = 0; i < 8; ++i) {
    NuVec4MtxTransform(&corners[i], (NUVEC *)&corners[i], &transform);
    if (corners[i].w <= 0.0f) {
      return false;
    }
    f32 x = corners[i].x / corners[i].w;
    corners[i].x = x;
    f32 y = corners[i].y / corners[i].w;
    corners[i].y = y;
    corners[i].z /= corners[i].w;
    if (min_x > x) {
      min_x = x;
    }
    if (min_y > y) {
      min_y = y;
    }
    if (max_x < x) {
      max_x = x;
    }
    if (max_y < y) {
      max_y = y;
    }
    if (min_depth > corners[i].w) {
      min_depth = corners[i].w;
    }
  }
  i32 limit = 100;
  if (static_cast<i32>(count) <= 100) {
    limit = static_cast<i32>(count);
  }
  for (i32 i = 0; i != limit; ++i) {
    if (indices[i] == 0xffffffffu) {
      continue;
    }
    PC_OCCLUDER_RECORD &record = occluders[indices[i]];
    if (record.depth > min_depth - 2.0f) {
      return false;
    }
    if (min_x > record.max_x || min_y > record.max_y || max_x < record.min_x ||
        max_y < record.min_y) {
      continue;
    }
    NUVEC cross;
    OccluderCross(&cross, record.transformed[2] - record.transformed[0],
                  record.transformed[1] - record.transformed[0]);
    bool clockwise = cross.z > 0.0f;
    NUVEC4 normal;
    normal.z = 0.0f;
    normal.w = 0.0f;
    bool separated = false;
    for (i32 edge = 0; edge != 4; ++edge) {
      i32 start = edge;
      i32 end = (edge + 1) % 4;
      if (!clockwise) {
        end = 3 - end;
        start = 3 - edge;
      }
      const NUVEC4 &first = record.transformed[start];
      const NUVEC4 &second = record.transformed[end];
      normal.x = second.y - first.y;
      normal.y = -(second.x - first.x);
      NuVecNorm((NUVEC *)&normal, (NUVEC *)&normal);
      normal.z = normal.w = 0.0f;
      for (u32 corner = 0; corner < 8; ++corner) {
        NUVEC delta;
        delta.x = corners[corner].x - first.x;
        delta.y = corners[corner].y - first.y;
        delta.z = 0.0f;
        if ((delta.y * normal.y + normal.x * delta.x + delta.z * normal.z) <
            0.01f) {
          separated = true;
          break;
        }
      }
      if (separated) {
        break;
      }
    }
    if (!separated) {
      return true;
    }
  }
  return false;
}

// Prim state shared with nuinline_unk.h (declared locally; this TU needs
// only a few of its statics).
struct Unk029dcd34V {
  f32 x, y, z;
  u32 colour;
  f32 u, v;
};
// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_unk029dcc13;
// GLOBAL: LEGOBATMAN 0x029dcd34
extern struct Unk029dcd34V **g_unk029dcd34;
// GLOBAL: LEGOBATMAN 0x029dcd38
extern i32 g_unk029dcd38;
// GLOBAL: LEGOBATMAN 0x029dcd40
extern i32 g_unk029dcd40;
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 g_unk00b0bab8[];
// GLOBAL: LEGOBATMAN 0x029f3e60
extern struct numtl_s *g_unk029f3e60;
// GLOBAL: LEGOBATMAN 0x029f3e64
extern struct numtl_s *g_unk029f3e64;
// GLOBAL: LEGOBATMAN 0x029f3e68
extern struct numtl_s *g_unk029f3e68;
// GLOBAL: LEGOBATMAN 0x029f3e6c
extern struct numtl_s *g_unk029f3e6c;

void Unk006ef3d0(i32 cs);
void FUN_006f5b20(i32 a, i32 b, struct numtl_s *c);
void FUN_006f5cc0(i32 a, i32 b, struct numtl_s *c, i32 d);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void NuPrimFlushCount2(void);
u32 NuRandInt(void);

static void NuPrim2DAddCLR(u32 c) {
  if (g_unk029dcc13)
    (*g_unk029dcd34)->colour = ((c >> 16) & 0xff) + ((c & 0xff) << 16) +
                               (c & 0xff000000) + (c & 0xff00);
  else
    (*g_unk029dcd34)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) +
                               ((c >> 17) & 0x7f) + (c & 0xff000000);
}

static void NuPrim3DAddXYZInline(f32 x, f32 y, f32 z) {
  (*g_unk029dcd34)->x = x;
  (*g_unk029dcd34)->y = y;
  (*g_unk029dcd34)->z = z;
  (*g_unk029dcd34)++;
  g_unk029dcd38++;
}

// FUNCTION: LEGOBATMAN 0x00704be0
void OccluderSet::RenderOccluders(bool depth_only) const {
  struct numtl_s *material;
  if (depth_only) {
    material = queries_prepared ? g_unk029f3e64 : g_unk029f3e60;
  } else {
    material = queries_prepared ? g_unk029f3e68 : g_unk029f3e6c;
  }
  u32 colour;
  if (queries_prepared) {
    g_unk029dcd40++;
    Unk006ef3d0(1);
    FUN_006f5b20(12, 5, material);
    for (u32 i = 0; i != count; ++i) {
      if (indices[i] == 0xffffffffu) {
        continue;
      }
      const PC_OCCLUDER_RECORD &record = occluders[indices[i]];
      if (record.min_depth < 0.0f || record.depth < 0.0f) {
        continue;
      }
      colour = NuRandInt() | 0xff000000u;
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[0].x, record.transformed[0].y,
                     record.transformed[0].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[1].x, record.transformed[1].y,
                     record.transformed[1].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[2].x, record.transformed[2].y,
                     record.transformed[2].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[2].x, record.transformed[2].y,
                     record.transformed[2].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[3].x, record.transformed[3].y,
                     record.transformed[3].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[0].x, record.transformed[0].y,
                     record.transformed[0].z);
    }
    NuPrimFlushCount();
    g_unk029dcd40--;
    Unk006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
  } else {
    FUN_006f5cc0(12, 5, material, 0);
    for (u32 i = 0; i != count; ++i) {
      const PC_OCCLUDER_RECORD &record = occluders[i];
      colour = NuRandInt() | 0xff000000u;
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[0].x, record.vertices[0].y,
                           record.vertices[0].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[1].x, record.vertices[1].y,
                           record.vertices[1].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[2].x, record.vertices[2].y,
                           record.vertices[2].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[2].x, record.vertices[2].y,
                           record.vertices[2].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[3].x, record.vertices[3].y,
                           record.vertices[3].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[0].x, record.vertices[0].y,
                           record.vertices[0].z);
    }
    NuPrimFlushCount2();
  }
}

// FUNCTION: LEGOBATMAN 0x00705210
static NUVEC4 *NuVec4Min(NUVEC4 *out, const NUVEC4 *a, const NUVEC4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w < b->w ? a->w : b->w;
  r.z = a->z < b->z ? a->z : b->z;
  r.y = a->y < b->y ? a->y : b->y;
  r.x = a->x < b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}

// FUNCTION: LEGOBATMAN 0x007052a0
static NUVEC4 *NuVec4Max(NUVEC4 *out, const NUVEC4 *a, const NUVEC4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w > b->w ? a->w : b->w;
  r.z = a->z > b->z ? a->z : b->z;
  r.y = a->y > b->y ? a->y : b->y;
  r.x = a->x > b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}

void Unk_NuVec4MinMax_Caller(NUVEC4 *o, NUVEC4 *a, NUVEC4 *b) {
  NuVec4Min(o, a, b);
  NuVec4Max(o + 1, a, b);
}

// STUB: LEGOBATMAN 0x0072a240
void OcclusionManager::FUN_0072a240(const NUVEC *a, const NUVEC *b,
                                    const NUVEC *c, const NUVEC *d) {
  if (!initialized || !enabled ||
      building_set->count >= building_set->capacity) {
    return;
  }
  if (occluder_dot_threshold > 0.0f || occluder_screen_threshold > 0.0f) {
    __declspec(align(16)) NUVEC4 projected[4];
    NuVec4MtxTransform(&projected[0], a, &g_unk009a6fd0);
    NuVec4MtxTransform(&projected[1], b, &g_unk009a6fd0);
    NuVec4MtxTransform(&projected[2], c, &g_unk009a6fd0);
    if (occluder_dot_threshold > 0.0f) {
      __declspec(align(16)) NUVEC normal;
      OccluderCross(&normal, projected[1] - projected[0],
                    projected[2] - projected[0]);
      NuVecNorm(&normal, &normal);
      if (Nu3dIncludesFabs(normal.z) < occluder_dot_threshold) {
        return;
      }
    }
    NuVec4MtxTransform(&projected[3], d, &g_unk009a6fd0);
    f32 min_x = 1000000.0f;
    f32 min_y = 1000000.0f;
    f32 max_x = -1000000.0f;
    f32 max_y = -1000000.0f;
    f32 min_depth = 1000000.0f;
    for (u32 i = 0; i != 4; ++i) {
      if (projected[i].w < 0.001f) {
        return;
      }
      projected[i].x /= projected[i].w;
      projected[i].y /= projected[i].w;
      projected[i].z /= projected[i].w;
      if (min_x > projected[i].x) {
        min_x = projected[i].x;
      }
      if (projected[i].y < min_y) {
        min_y = projected[i].y;
      }
      if (max_x < projected[i].x) {
        max_x = projected[i].x;
      }
      if (max_y < projected[i].y) {
        max_y = projected[i].y;
      }
      if (projected[i].w < min_depth) {
        min_depth = projected[i].w;
      }
    }
    if (occluder_screen_threshold > 0.0f) {
      f32 area = (max_y - min_y) * (max_x - min_x);
      if (area * 0.25 < occluder_screen_threshold) {
        return;
      }
    }
  }
  building_set->AddOccluder(a, b, c, d);
}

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

// FUNCTION: LEGOBATMAN 0x0072aec0
void OcclusionManagerEndFrame_0072aec0(void) {
  if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
    OccluderSet *old_building = g_OcclusionManager.building_set;
    OccluderSet *s = g_OcclusionManager.current_set;
    g_OcclusionManager.building_set = s;
    g_OcclusionManager.current_set = old_building;
    s->count = 0;
    s->valid_count = 0;
    s->queries_prepared = false;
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
