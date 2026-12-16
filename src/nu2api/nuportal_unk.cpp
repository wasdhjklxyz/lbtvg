// nu2api/nuportal_unk.cpp: placed by tools/new.py; file name unproven.

#include "nucore/common.h"
#include <stddef.h>

#include "numath/nuvec.h"

#include "numath/nuplane.h"

enum { NUPORTAL_FLAG_ACTIVE = 1 };

typedef struct NUPORTAL { // size 0x20
  NUPLANE plane;          // 0x00
  NUVEC *vertices;        // 0x10
  i16 vertex_count;       // 0x14
  u16 front_room;         // 0x16
  u16 back_room;          // 0x18
  i8 id;                  // 0x1a
  u8 unknown_1b[0x1];     // 0x1b
  u32 flags;              // 0x1c
} NUPORTAL;

#include "numath/numtx.h"

#include "numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nucamera.h
typedef struct nucamera_s { // size 0x78
  NUMTX mtx;                // 0x00
  f32 fov;                  // 0x40
  f32 aspect;               // 0x44
  f32 near_clip;            // 0x48
  f32 far_clip;             // 0x4c
  f32 projection_offset_x;  // 0x50
  f32 projection_offset_y;  // 0x54
  f32 projection_scale_x;   // 0x58
  f32 projection_scale_y;   // 0x5c
  f32 near_clip_override;   // 0x60
  f32 far_clip_override;    // 0x64
  f32 portal_nearclip;      // 0x68
  NUVEC scale;              // 0x6c
} NUCAMERA;

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct visibility_extent_scratch_s { // size 0x10
  NUVEC xyz;                                 // 0x0
  f32 w;                                     // 0xc
} VISIBILITY_EXTENT_SCRATCH;

// GLOBAL: LEGOBATMAN 0x029f1a20
extern NUMTX VisibilityAlternateAbsoluteMatrix;

// GLOBAL: LEGOBATMAN 0x029edbf0
extern NUMTX VisibilityAlternateWorldMatrix;

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

// GLOBAL: LEGOBATMAN 0x029f2da0
extern NUMTX VisibilityPrimaryAbsoluteMatrix;

static void VisibilityTransformFour(NUVEC4 *out, NUVEC *point, NUMTX *matrix) {
  out->x = matrix->m10 * point->y + point->x * matrix->m00 +
           matrix->m20 * point->z + matrix->m30;
  out->y = matrix->m01 * point->x + matrix->m11 * point->y +
           matrix->m21 * point->z + matrix->m31;
  out->z = matrix->m02 * point->x + matrix->m12 * point->y +
           matrix->m22 * point->z + matrix->m32;
  out->w = matrix->m03 * point->x + matrix->m13 * point->y +
           matrix->m23 * point->z + matrix->m33;
}

// GLOBAL: LEGOBATMAN 0x029ee7b0
extern NUMTX VisibilityPrimaryWorldMatrix;

// GLOBAL: LEGOBATMAN 0x029f3d20
extern NUCAMERA global_camera;

// GLOBAL: LEGOBATMAN 0x029f2b20
extern NUPLANE VisibilityDepthPlane;

// GLOBAL: LEGOBATMAN 0x029ee840
extern NUPLANE VisibilityAbsoluteDepthPlane;

#include "nucore/nuapi_unk.h"

typedef struct NUTIMEBAR { // partial layout
  i32 *buffers[4];         // 0x00
  NUTIME *times;           // 0x10
  u8 unknown_14[0xc];      // 0x14
  i32 *current;            // 0x20: which buffer each slot writes to
  i32 *values;             // 0x24
} NUTIMEBAR;

// GLOBAL: LEGOBATMAN 0x029f3fcc
extern i32 g_nuTimeBarEnabled;
// GLOBAL: LEGOBATMAN 0x029f1a64
extern NUTIMEBAR *g_nuTimeBars[];

void NuTimeGet(NUTIME *t);

struct TimeBarSet {
  i32 pad0;
  i32 slot_count;
  i32 *accumulators[2];
  char pad1[0x10];
  i32 *toggle_flags;
};

struct TbView {
  i32 uses_buffer;
  i32 slot_count;
  i32 *a[8];
  i32 visible;
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void *memset(void *, int, unsigned int);
extern "C" void *memcpy(void *, const void *, unsigned int);
void Unk_006fceb0(void);
extern TbView *g_timeBarTable[16];
extern i32 g_timeBarEngineColours[];
extern i32 g_timeBarDefaultColours[];

#define TB_ALIGN(x) (((x) + 3) & ~3)
#define TB_FILE                                                                \
  "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\nutimebar_gen.cpp"

// FUNCTION: LEGOBATMAN 0x007173c0
static i32 CreateTimeBar(VARIPTR *buffer, VARIPTR unused, i32 *colours,
                         i32 slot_count) {
  TbView *timebar;
  i32 set;
  i32 i;

  if (buffer != NULL) {
    timebar = (TbView *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + 0x2c;
    memset(timebar, 0, 0x2c);
    timebar->a[0] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[1] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[2] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 8;
    timebar->a[3] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[4] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[5] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[6] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[7] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->uses_buffer = 1;
  } else {
    timebar = (TbView *)NuMemAllocFn(0x2c, TB_FILE, 0xf0);
    memset(timebar, 0, 0x2c);
    timebar->a[0] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf3);
    timebar->a[1] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf4);
    timebar->a[2] = (i32 *)NuMemAllocFn(slot_count * 8, TB_FILE, 0xf5);
    timebar->a[3] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf6);
    timebar->a[4] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf7);
    timebar->a[5] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf8);
    timebar->a[6] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf9);
    timebar->a[7] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xfa);
    timebar->uses_buffer = 0;
  }
  memset(timebar->a[0], 0, slot_count * 4);
  memset(timebar->a[1], 0, slot_count * 4);
  memset(timebar->a[2], 0, slot_count * 4);
  memset(timebar->a[3], 0, slot_count * 4);
  memset(timebar->a[4], 0, slot_count * 4);
  memset(timebar->a[5], 0, slot_count * 4);
  memset(timebar->a[6], 0, slot_count * 4);
  memset(timebar->a[7], 0, slot_count * 4);
  for (i = 0; i < 16; i++) {
    if (g_timeBarTable[i] == NULL) {
      g_timeBarTable[i] = timebar;
      set = i - 1;
      goto found;
    }
  }
  Unk_006fceb0();
  set = 0;
found:
  if (colours != NULL) {
    memcpy(timebar->a[5], colours, slot_count * 4);
  } else if (set == -1) {
    memcpy(timebar->a[5], g_timeBarEngineColours, slot_count * 4);
  } else {
    memcpy(timebar->a[5], g_timeBarDefaultColours, slot_count * 4);
  }
  timebar->slot_count = slot_count;
  timebar->visible = set > 0;
  return set;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007176b0
i32 NuTimeBarCreateSet(i32 *colours) {
  VARIPTR buffer;
  buffer.addr = 0;
  return CreateTimeBar(NULL, buffer, colours, 16);
}

// STUB: LEGOBATMAN 0x007177b0
// does not compile yet
#if 0
void NuTimeBarSlotReset(i32 set, i32 slot) {
  TimeBarSet *timebar;
  if (g_nuTimeBarEnabled == 0) {
    return;
  }

  if (set == -1 && slot == 0) {
    i32 index;
    timebar = (TimeBarSet *)g_nuTimeBars[-1];
    for (index = 0; index < timebar->slot_count; ++index) {
      timebar->toggle_flags[index] ^= 1;
      timebar->accumulators[timebar->toggle_flags[index] == 0][index] = 0;
    }
    return;
  }

  timebar = (TimeBarSet *)g_nuTimeBars[set];
  timebar->toggle_flags[slot] ^= 1;
  timebar->accumulators[timebar->toggle_flags[slot] == 0][slot] = 0;
}
#endif

// FUNCTION: LEGOBATMAN 0x00717840
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value) {
  NUTIMEBAR *b;
  if (g_nuTimeBarEnabled != 0) {
    b = g_nuTimeBars[bar];
    NuTimeGet(&b->times[slot]);
    b->values[slot] = value;
  }
}

void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b);
f32 NuTimeMicroSeconds(NUTIME *t);

// STUB: LEGOBATMAN 0x00717880
i32 NuTimeBarSlotEnd(i32 bar, i32 slot) {
  NUTIMEBAR *b;
  NUTIME now;
  NUTIME diff;
  if (g_nuTimeBarEnabled == 0) {
    return 0;
  }
  b = g_nuTimeBars[bar];
  NuTimeGet(&now);
  NuTimeSub(&diff, &now, &b->times[slot]);
  b->buffers[3 - b->current[slot]][slot] += (i32)NuTimeMicroSeconds(&diff);
  return b->buffers[3 - b->current[slot]][slot];
}

// FUNCTION: LEGOBATMAN 0x00717990
void _NuTimeBarSlotSetEx(i32 bar, i32 slot, i32 a, i32 value) {
  NUTIMEBAR *b;
  if (g_nuTimeBarEnabled != 0) {
    b = g_nuTimeBars[bar];
    b->buffers[3 - b->current[slot]][slot] = a;
    b->values[slot] = value;
  }
}

// STUB: LEGOBATMAN 0x007179d0
static f32 TimeUnitsToValue(i32 mode, u32 ticks, i32 flag) {
  if (flag == -1) {
    if (mode == 8) {
      return (f32)(ticks / 1000.0);
    }
    if (mode == 9) {
      return (f32)(ticks / 1000000.0);
    }
  }
  return (f32)(ticks * 60.0 / 1000000.0);
}

// FUNCTION: LEGOBATMAN 0x00717ae0
extern "C" void NuTimeBarSetRender() {}

#define NU_FABS_STORE(destination, source)                                     \
  do {                                                                         \
    union {                                                                    \
      f32 value;                                                               \
      u32 bits;                                                                \
    } storage;                                                                 \
    u32 bits;                                                                  \
    storage.value = (source);                                                  \
    bits = storage.bits;                                                       \
    bits &= 0x7fffffff;                                                        \
    storage.bits = bits;                                                       \
    (destination) = storage.value;                                             \
  } while (0)

// GLOBAL: LEGOBATMAN 0x009a6ed0
extern NUMTX vmtx;
// GLOBAL: LEGOBATMAN 0x029edb70
extern NUMTX VisibilityPrimaryPlaneMatrix;
// GLOBAL: LEGOBATMAN 0x029edc30
extern NUMTX VisibilityAlternatePlaneMatrix;
void NuMtxMulH(NUMTX *, const NUMTX *, const NUMTX *);

static __declspec(noinline) void VisibilityAbsoluteFour(NUVEC4 *destination,
                                                        NUVEC4 *source) {
  NU_FABS_STORE(destination->x, source->x);
  NU_FABS_STORE(destination->y, source->y);
  NU_FABS_STORE(destination->z, source->z);
  NU_FABS_STORE(destination->w, source->w);
}

extern i32 TreeInitialised;
extern f32 g_unk029f3d6c;
extern f32 g_unk029e640c;
extern f32 g_unk029f3414;
extern f32 g_unk029e3c6c;
extern f32 g_unk029edc9c;
void NuMtxSetZero(numtx_s *m);
extern "C" f32 NuFsqrt(f32 f);

// FUNCTION: LEGOBATMAN 0x00717b20
void VisibilityTreeInitialise(void) {
  f32 near_distance = g_unk029f3d6c;
  f32 near_squared;
  TreeInitialised = 1;
  near_squared = near_distance * near_distance;
  {
    f32 horizontal;
    f32 vertical;
    f32 squared;
    f32 inverse_horizontal;
    f32 inverse_vertical;
    horizontal = g_unk029e640c * near_distance;
    vertical = near_distance * g_unk029f3414;
    squared = horizontal * horizontal + near_squared;
    inverse_horizontal = 1.0f / NuFsqrt(squared);
    squared = vertical * vertical + near_squared;
    inverse_vertical = 1.0f / NuFsqrt(squared);
    NuMtxSetZero(&VisibilityPrimaryPlaneMatrix);
    VisibilityPrimaryPlaneMatrix.m00 = -near_distance * inverse_horizontal;
    VisibilityPrimaryPlaneMatrix.m20 = -horizontal * inverse_horizontal;
    VisibilityPrimaryPlaneMatrix.m01 = -VisibilityPrimaryPlaneMatrix.m00;
    VisibilityPrimaryPlaneMatrix.m21 = VisibilityPrimaryPlaneMatrix.m20;
    VisibilityPrimaryPlaneMatrix.m12 = near_distance * inverse_vertical;
    VisibilityPrimaryPlaneMatrix.m22 = -vertical * inverse_vertical;
    VisibilityPrimaryPlaneMatrix.m13 = -VisibilityPrimaryPlaneMatrix.m12;
    VisibilityPrimaryPlaneMatrix.m23 = VisibilityPrimaryPlaneMatrix.m22;
  }
  {
    f32 horizontal;
    f32 vertical;
    f32 squared;
    f32 inverse_horizontal;
    f32 inverse_vertical;
    horizontal = g_unk029e3c6c * near_distance;
    vertical = near_distance * g_unk029edc9c;
    squared = horizontal * horizontal + near_squared;
    inverse_horizontal = 1.0f / NuFsqrt(squared);
    squared = vertical * vertical + near_squared;
    inverse_vertical = 1.0f / NuFsqrt(squared);
    NuMtxSetZero(&VisibilityAlternatePlaneMatrix);
    VisibilityAlternatePlaneMatrix.m00 = -near_distance * inverse_horizontal;
    VisibilityAlternatePlaneMatrix.m20 = -horizontal * inverse_horizontal;
    VisibilityAlternatePlaneMatrix.m01 = -VisibilityAlternatePlaneMatrix.m00;
    VisibilityAlternatePlaneMatrix.m21 = VisibilityAlternatePlaneMatrix.m20;
    VisibilityAlternatePlaneMatrix.m12 = near_distance * inverse_vertical;
    VisibilityAlternatePlaneMatrix.m22 = -vertical * inverse_vertical;
    VisibilityAlternatePlaneMatrix.m13 = -VisibilityAlternatePlaneMatrix.m12;
    VisibilityAlternatePlaneMatrix.m23 = VisibilityAlternatePlaneMatrix.m22;
  }
}

// FUNCTION: LEGOBATMAN 0x00717d80
void VisibilityTreePrepare(void) {
  f32 distance;
  NuMtxMulH(&VisibilityPrimaryWorldMatrix, &vmtx,
            &VisibilityPrimaryPlaneMatrix);
  NuMtxMulH(&VisibilityAlternateWorldMatrix, &vmtx,
            &VisibilityAlternatePlaneMatrix);
  *(NUVEC *)&VisibilityDepthPlane = *(NUVEC *)&global_camera.mtx.m20;
  distance = global_camera.mtx.m30 * global_camera.mtx.m20 +
             global_camera.mtx.m21 * global_camera.mtx.m31 +
             global_camera.mtx.m22 * global_camera.mtx.m32;
  VisibilityDepthPlane.d = -distance;
  NU_FABS_STORE(VisibilityAbsoluteDepthPlane.a, VisibilityDepthPlane.a);
  NU_FABS_STORE(VisibilityAbsoluteDepthPlane.b, VisibilityDepthPlane.b);
  NU_FABS_STORE(VisibilityAbsoluteDepthPlane.c, VisibilityDepthPlane.c);
  VisibilityAbsoluteDepthPlane.d = 0.0f;
  NU_FABS_STORE(VisibilityPrimaryAbsoluteMatrix.m00,
                VisibilityPrimaryWorldMatrix.m00);
  NU_FABS_STORE(VisibilityPrimaryAbsoluteMatrix.m01,
                VisibilityPrimaryWorldMatrix.m01);
  NU_FABS_STORE(VisibilityPrimaryAbsoluteMatrix.m02,
                VisibilityPrimaryWorldMatrix.m02);
  NU_FABS_STORE(VisibilityPrimaryAbsoluteMatrix.m03,
                VisibilityPrimaryWorldMatrix.m03);
  VisibilityAbsoluteFour((NUVEC4 *)&VisibilityPrimaryAbsoluteMatrix.m10,
                         (NUVEC4 *)&VisibilityPrimaryWorldMatrix.m10);
  VisibilityAbsoluteFour((NUVEC4 *)&VisibilityPrimaryAbsoluteMatrix.m20,
                         (NUVEC4 *)&VisibilityPrimaryWorldMatrix.m20);
  VisibilityPrimaryAbsoluteMatrix.m30 = 0.0f;
  VisibilityPrimaryAbsoluteMatrix.m31 = 0.0f;
  VisibilityPrimaryAbsoluteMatrix.m32 = 0.0f;
  VisibilityPrimaryAbsoluteMatrix.m33 = 0.0f;
  NU_FABS_STORE(VisibilityAlternateAbsoluteMatrix.m00,
                VisibilityAlternateWorldMatrix.m00);
  NU_FABS_STORE(VisibilityAlternateAbsoluteMatrix.m01,
                VisibilityAlternateWorldMatrix.m01);
  NU_FABS_STORE(VisibilityAlternateAbsoluteMatrix.m02,
                VisibilityAlternateWorldMatrix.m02);
  NU_FABS_STORE(VisibilityAlternateAbsoluteMatrix.m03,
                VisibilityAlternateWorldMatrix.m03);
  VisibilityAbsoluteFour((NUVEC4 *)&VisibilityAlternateAbsoluteMatrix.m10,
                         (NUVEC4 *)&VisibilityAlternateWorldMatrix.m10);
  VisibilityAbsoluteFour((NUVEC4 *)&VisibilityAlternateAbsoluteMatrix.m20,
                         (NUVEC4 *)&VisibilityAlternateWorldMatrix.m20);
  VisibilityAlternateAbsoluteMatrix.m30 = 0.0f;
  VisibilityAlternateAbsoluteMatrix.m31 = 0.0f;
  VisibilityAlternateAbsoluteMatrix.m32 = 0.0f;
  VisibilityAlternateAbsoluteMatrix.m33 = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00717f90
i32 VisibilityTreeClipNode(NUVEC *center, NUVEC *extent, f32 far_distance,
                           i32 instance) {
  __declspec(align(16)) NUVEC4 projected;
  VISIBILITY_EXTENT_SCRATCH projected_extent;
  f32 radius;
  f32 distance;
  f32 far_side;
  f32 near_side;
  radius = extent->y * VisibilityAbsoluteDepthPlane.b +
           extent->x * VisibilityAbsoluteDepthPlane.a +
           extent->z * VisibilityAbsoluteDepthPlane.c;
  distance = center->y * VisibilityDepthPlane.b +
             center->x * VisibilityDepthPlane.a +
             center->z * VisibilityDepthPlane.c;
  distance += VisibilityDepthPlane.d;
  far_side = distance - far_distance;
  near_side = distance - global_camera.far_clip;
  if (far_side > radius || near_side < -radius) {
    return 0;
  }
  VisibilityTransformFour(&projected, center, &VisibilityPrimaryWorldMatrix);
  NuVecMtxTransform(&projected_extent.xyz, extent,
                    &VisibilityPrimaryAbsoluteMatrix);
  if (projected.x > projected_extent.xyz.x ||
      projected.y > projected_extent.xyz.y ||
      projected.z > projected_extent.xyz.z ||
      projected.w > projected_extent.w) {
    return 0;
  }
  if (projected.x > -projected_extent.xyz.x ||
      projected.y > -projected_extent.xyz.y ||
      projected.z > -projected_extent.xyz.z ||
      projected.w > -projected_extent.w) {
    if (instance == 0) {
      return 2;
    }
    VisibilityTransformFour(&projected, center,
                            &VisibilityAlternateWorldMatrix);
    NuVecMtxTransform(&projected_extent.xyz, extent,
                      &VisibilityAlternateAbsoluteMatrix);
    if (projected.x > projected_extent.xyz.x ||
        projected.y > projected_extent.xyz.y ||
        projected.z > projected_extent.xyz.z ||
        projected.w > projected_extent.w) {
      return 0;
    }
    if (projected.x > -projected_extent.xyz.x ||
        projected.y > -projected_extent.xyz.y ||
        projected.z > -projected_extent.xyz.z ||
        projected.w > -projected_extent.w) {
      return 2;
    }
    return 1;
  }
  if (instance != 0) {
    return 1;
  }
  if (far_side > -radius) {
    return 2;
  }
  if (near_side < radius) {
    return 2;
  }
  return 1;
}

static VARIPTR fstack;

static u8 fstackmem[0x3000];

static VARIPTR fstack_top;

static VARIPTR fstack_limit;

struct VISIBILITY_TREE_NODE {
  u16 bounds_index;
  u16 subtree_instance_count;
  u16 child_count;
  u16 child_first;
  u16 instance_count;
  u16 instance_first;
};
struct VISIBILITY_TREE_BOUNDS {
  NUVEC center;
  f32 pad0c;
  NUVEC extent;
  f32 pad1c;
};
struct VISIBILITY_INSTANCE_TREE {
  u8 pad0[8];
  u16 *instance_ids;
  VISIBILITY_TREE_BOUNDS *instance_bounds;
  u8 pad10[4];
  VISIBILITY_TREE_NODE *nodes;
  VISIBILITY_TREE_BOUNDS *node_bounds;
  u16 root_count;
  u8 pad1e[2];
  u16 *root_indices;
  f32 *root_far_distance;
};
struct VisiClip {
  u8 pad0[0x20];
  u8 *clip_results;
};
extern VisiClip *myvisi;

// STUB: LEGOBATMAN 0x00718250
static void VisibilityTreeWalk(i32 root_index, VISIBILITY_INSTANCE_TREE *tree) {
  VISIBILITY_TREE_NODE *work[100];
  VISIBILITY_TREE_NODE **cursor = work + 1;
  f32 far_distance;
  work[0] = &tree->nodes[tree->root_indices[root_index]];
  far_distance = tree->root_far_distance[root_index];
  if (far_distance == 0.0f) {
    far_distance = global_camera.far_clip;
  }
  do {
    VISIBILITY_TREE_NODE *node = *--cursor;
    VISIBILITY_TREE_BOUNDS *bounds = &tree->node_bounds[node->bounds_index];
    i32 clip = VisibilityTreeClipNode(&bounds->center, &bounds->extent,
                                      far_distance, 0);
    if (clip == 0) {
      continue;
    }
    if (clip == 1) {
      u16 *id = tree->instance_ids + node->instance_first;
      u16 *end = id + node->subtree_instance_count;
      while (id != end) {
        u16 index = *id++;
        myvisi->clip_results[index >> 2] |= (u8)(1 << ((index & 3) * 2));
      }
    } else {
      VISIBILITY_TREE_NODE *child;
      VISIBILITY_TREE_NODE *child_end;
      u16 *id;
      u16 *end;
      VISIBILITY_TREE_BOUNDS *instance_bounds;
      if (node->child_count > 0) {
        child = tree->nodes + node->child_first;
        child_end = child + node->child_count;
        while (child != child_end) {
          *cursor++ = child++;
        }
      }
      if (node->instance_count > 0) {
        id = tree->instance_ids + node->instance_first;
        end = id + node->instance_count;
        instance_bounds = tree->instance_bounds + node->instance_first;
        while (id != end) {
          u16 index = *id++;
          i32 instance_clip =
              VisibilityTreeClipNode(&instance_bounds->center,
                                     &instance_bounds->extent, far_distance, 1);
          myvisi->clip_results[index >> 2] |=
              (u8)(instance_clip << ((index & 3) * 2));
          ++instance_bounds;
        }
      }
    }
  } while (cursor != work);
}

struct Unk7183e0Result {
  u8 pad0[0x14];
  VISIBILITY_INSTANCE_TREE *instance_tree;
  u8 pad18[0x10];
  union {
    u32 flags;
    struct {
      u32 low : 4;
      u32 instance_tree_bit : 1;
    } bits;
  };
};
extern i32 do_InstTree;
extern i32 TreeInitialised;
void VisibilityTreeInitialise(void);

// FUNCTION: LEGOBATMAN 0x007183e0
void NuVisiInstTree(Unk7183e0Result *result, void *scene) {
  i32 enabled = result->instance_tree != 0 && do_InstTree != 0;
  i32 root;
  VISIBILITY_INSTANCE_TREE *tree;
  result->bits.instance_tree_bit = enabled;
  if ((result->flags & 0x10u) == 0) {
    return;
  }
  myvisi = (VisiClip *)result;
  if (TreeInitialised == 0) {
    VisibilityTreeInitialise();
  }
  VisibilityTreePrepare();
  tree = result->instance_tree;
  for (root = tree->root_count - 1; root >= 0; --root) {
    VisibilityTreeWalk(root, result->instance_tree);
  }
}

// from saga nu2api/nu3d/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718460
void NuPortalInit(void) {
  fstack.void_ptr = fstackmem;
  fstack_top.addr = (((size_t)fstackmem) + 15) & ~(size_t)15;
  fstack_limit.void_ptr = fstackmem + 0x3000;
}

struct PortalEntryView {
  char pad0[0x1a];
  i8 id;
  char pad1b;
  volatile u32 flags;
};
struct PortalSceneView {
  char pad0[0x6c];
  u32 count;
  PortalEntryView *entries;
};

// STUB: LEGOBATMAN 0x00718490
void NuPortalSetEntryFlag(PortalSceneView *scene, i32 id, i32 set) {
  for (u32 i = 0; i < scene->count; ++i) {
    if (scene->entries[i].id == id) {
      if (set != 0) {
        scene->entries[i].flags |= 1;
      } else {
        scene->entries[i].flags = 0;
      }
    }
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007184f0
void NuPortalSetActiveDirect(NUPORTAL *portal, i32 active) {
  if (portal != NULL) {
    if (active != 0) {
      portal->flags |= NUPORTAL_FLAG_ACTIVE;
    } else {
      portal->flags = 0;
    }
  }
}

#include "numath/nuvec4.h"

typedef struct nuvisibilityresult_s {                 // size 0x2c
  i32 instance_count;                                 // 0x00
  struct nuvisioctree_s *octree;                      // 0x04
  struct NUGSCN_s *source_scene;                      // 0x08
  struct visibility_occlusion_grid_s *occlusion_data; // 0x0c
  u8 unknown_10[4];                                   // 0x10
  struct visibility_instance_tree_s *instance_tree;   // 0x14
  void *portal_marker;                                // 0x18
  u8 *portal_bits;                                    // 0x1c
  u8 *clip_results;                                   // 0x20
  u8 *instance_tree_bits;                             // 0x24
  u32 flags;                                          // 0x28
} NUVISIBILITYRESULT;

typedef struct nugscn_instance_bounds_s { // size 0x20
  NUVEC4 center;                          // 0x00
  NUVEC4 extent;                          // 0x10
} NUGSCN_INSTANCE_BOUNDS;

typedef struct NUGSCN_s {                                    // size 0x20c
  i32 *texture_ids;                                          // 0x000
  i32 texture_count;                                         // 0x004
  struct nutexdim_s **textures;                              // 0x008
  struct numtl_s **materials;                                // 0x00c
  i32 material_count;                                        // 0x010
  i32 num_objects;                                           // 0x014
  struct nugobj_s **objects;                                 // 0x018
  i32 num_instances;                                         // 0x01c
  struct nuinstance_s *instances;                            // 0x020
  i32 special_count;                                         // 0x024
  struct nuspecial_legacy_s *specials;                       // 0x028
  u32 unknown_002c;                                          // 0x02c
  i32 spline_count;                                          // 0x030
  struct nugspline_s *splines;                               // 0x034
  u32 unknown_0038[2];                                       // 0x038
  struct NUGSCN_s **additional_scenes;                       // 0x040
  i32 frame_reset_marker;                                    // 0x044
  i16 num_instance_animations;                               // 0x048
  i16 num_instance_animation_data;                           // 0x04a
  struct nuinstanim_s *instance_animations;                  // 0x04c
  struct numtx_s *instance_animation_matrices;               // 0x050
  void **instance_animation_data;                            // 0x054
  i32 num_instance_ids;                                      // 0x058
  void *instance_ids;                                        // 0x05c
  i32 num_texture_anims;                                     // 0x060
  struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x064
  u16 *texture_anim_ids;                                     // 0x068
  i32 max_portals;                                           // 0x06c
  struct NUPORTAL *portals;                                  // 0x070
  i32 num_rooms;                                             // 0x074
  struct NUGSCNROOM_s *rooms;                                // 0x078
  u32 unknown_007c[8];                                       // 0x07c
  struct NUPORTAL_FRUSTUM *portal_frusta[16];                // 0x09c
  i32 num_portal_frusta;                                     // 0x0dc
  i32 camera_room;                                           // 0x0e0
  i32 portal_depth;                                          // 0x0e4
  u32 unknown_e8[2];                                         // 0x0e8
  i32 sphere_count;                                          // 0x0f0
  i32 portal_instance_count;                                 // 0x0f4
  struct NUPORTALSPHERE *portal_spheres;                     // 0x0f8
  NUGSCN_INSTANCE_BOUNDS *portal_boxes;                      // 0x0fc
  u32 unknown_100[4];                                        // 0x100
  struct nudisplay_list_s *display_list;                     // 0x110
  u32 unknown_0114[3];                                       // 0x114
  NUVISIBILITYRESULT visibility;                             // 0x120
  u32 unknown_014c[3];                                       // 0x14c
  i32 shader_texture_animation_enabled;                      // 0x158
  u32 unknown_015c[3];                                       // 0x15c
  i32 character_version_selector;                            // 0x168
  u32 unknown_016c[0x19];                                    // 0x16c
  struct SCENE_FIXUP_NATIVE *native_scene;                   // 0x1d0

  struct {                                       // size 0xc
    u8 *data;                                    // 0x1d4
    u32 size;                                    // 0x1d8
    u32 unknown_08;                              // 0x1dc
  } ingest;                                      // 0x1d4
  struct nugscn_anim_lookup_s *end_frame_lookup; // 0x1e0
  u32 unknown_01e4[4];                           // 0x1e4
  u32 legacy_format;                             // 0x1f4
  u32 unknown_01f8[5];                           // 0x1f8
} NUGSCN;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718560
void NuPortalMaxDepth(NUGSCN *scene, i32 depth) { scene->portal_depth = depth; }

// TCS layout, from saga-pc nu2api/nu3d/nuportal.h
typedef struct NUPORTALSPHERE { // size 0x10
  NUVEC center;                 // 0x0
  f32 radius;                   // 0xc
} NUPORTALSPHERE;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUPORTAL_FRUSTUM { // size 0xa0
  f32 transposed_planes[32];      // 0x00
  NUPLANE *planes;                // 0x80
  NUVEC minimum;                  // 0x84
  NUVEC maximum;                  // 0x90
  i16 plane_count;                // 0x9c
  i16 room_id;                    // 0x9e
} NUPORTAL_FRUSTUM;

extern NUPLANE NuPortalCameraPlane;

extern void Unk_006fceb0(void);
static i32 *NuPortalFrustumCount;
static NUPORTAL_FRUSTUM **NuPortalFrusta;
// STUB: LEGOBATMAN 0x00718570
static NUPORTAL_FRUSTUM *allocateFrustrum(i32 plane_count) {
  NUPORTAL_FRUSTUM *frustum = (NUPORTAL_FRUSTUM *)fstack_top.void_ptr;
  u32 limit = fstack_limit.addr;
  u32 top = ((fstack_top.addr + 15) & ~15U) + sizeof(*frustum);
  if (top >= limit) {
    Unk_006fceb0();
  }
  frustum->planes = (NUPLANE *)top;
  top += plane_count * sizeof(NUPLANE);
  fstack_top.addr = top;
  if (top >= limit) {
    Unk_006fceb0();
  }
  i32 *count = NuPortalFrustumCount;
  frustum->plane_count = plane_count;
  NuPortalFrusta[*count] = frustum;
  ++*count;
  if (*count >= 16) {
    Unk_006fceb0();
  }
  return frustum;
}

// STUB: LEGOBATMAN 0x007185e0
NUPORTAL_FRUSTUM *copyFrustrum(NUPORTAL_FRUSTUM *source) {
  NUPORTAL_FRUSTUM *copy = allocateFrustrum(source->plane_count);
  i32 i;
  *copy = *source;
  for (i = 0; i < source->plane_count; ++i) {
    copy->planes[i] = source->planes[i];
  }
  return copy;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007186c0
u16 NuPortalGetRoomCount(NUGSCN *scene) {
  if (scene != NULL) {
    return scene->num_rooms;
  }
  return 0;
}

struct NUGSCNROOM_s {
  char pad0[8];
  i16 *portal_indices;
  char pad0c[3];
  u8 portal_count;
  u8 flags;
  char pad11[3];
  u8 priority;
  char pad15[3];
};
typedef NUGSCNROOM_s NUGSCNROOM;
i16 PortalPointInRoom(NUGSCNROOM *room, NUVEC *position);

// STUB: LEGOBATMAN 0x007186e0
// from saga-pc nu2api/nu3d_includes.cpp
i16 NuPortalWhichRoom(NUGSCN *scene, NUVEC *position) {
  i16 candidates[2];
  i16 candidate_count = 0;
  i16 room_index;
  NUGSCNROOM *first;
  NUGSCNROOM *second;

  if (scene == NULL || position == NULL) {
    return -1;
  }

  candidates[0] = 0;
  candidates[1] = 0;
  for (room_index = 0; room_index < scene->num_rooms; room_index++) {
    if (!PortalPointInRoom(&scene->rooms[room_index], position)) {
      continue;
    }
    first = &scene->rooms[candidates[0]];
    second = &scene->rooms[candidates[1]];
    if (candidate_count == 2) {
      if (first->priority == second->priority) {
        Unk_006fceb0();
      }
      if (first->priority < second->priority) {
        if ((first->flags & 1) == 0) {
          Unk_006fceb0();
        }
        candidates[0] = room_index;
      } else {
        if ((second->flags & 1) == 0) {
          Unk_006fceb0();
        }
        candidates[1] = room_index;
      }
    }
    candidates[candidate_count] = room_index;
    candidate_count++;
    if (candidate_count == 2 && (first->flags & 1) == 0 &&
        (second->flags & 1) == 0) {
      break;
    }
  }

  if (candidate_count == 1) {
    return candidates[0];
  }
  if (candidate_count == 0) {
    return -1;
  }

  {
    i16 first_portal;

    first = &scene->rooms[candidates[0]];
    second = &scene->rooms[candidates[1]];
    for (first_portal = 0; first_portal < first->portal_count; first_portal++) {
      i16 portal_index = first->portal_indices[first_portal];
      i16 second_portal;

      for (second_portal = 0; second_portal < second->portal_count;
           second_portal++) {
        if (portal_index == second->portal_indices[second_portal]) {
          NUPORTAL *portal = &scene->portals[portal_index];
          f32 side = portal->plane.a * position->x +
                     portal->plane.b * position->y +
                     portal->plane.c * position->z + portal->plane.d;
          if (side < 0.0f) {
            return portal->front_room;
          }
          return portal->back_room;
        }
      }
    }
  }
  return -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007188d0
i32 clipTestSphere(NUPORTALSPHERE *sphere, NUPORTAL_FRUSTUM *frustum) {
  i32 fully_inside = 0;
  i32 i;
  f32 camera_distance;
  for (i = 0; i < frustum->plane_count; ++i) {
    NUPLANE *plane = &frustum->planes[i];
    f32 distance = plane->a * sphere->center.x + plane->b * sphere->center.y +
                   plane->c * sphere->center.z + plane->d;
    if (distance < -sphere->radius) {
      return 0;
    }
    if (distance > sphere->radius) {
      ++fully_inside;
    }
  }
  camera_distance = NuPortalCameraPlane.a * sphere->center.x +
                    NuPortalCameraPlane.b * sphere->center.y +
                    NuPortalCameraPlane.c * sphere->center.z +
                    NuPortalCameraPlane.d;
  if (camera_distance < -sphere->radius) {
    return 0;
  }
  if (camera_distance > sphere->radius) {
    ++fully_inside;
  }
  return fully_inside == frustum->plane_count + 1 ? 1 : 2;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007189b0
i32 clipTestBox(NUVEC *minimum, NUVEC *maximum, NUPLANE *planes,
                i32 plane_count) {
  NUVEC corners[8];
  i32 inside_vertices = 0;
  i32 plane_index;
  i32 corner_index;

  corners[0].x = minimum->x;
  corners[0].y = minimum->y;
  corners[0].z = minimum->z;
  corners[1].x = maximum->x;
  corners[1].y = minimum->y;
  corners[1].z = minimum->z;
  corners[2].x = minimum->x;
  corners[2].y = maximum->y;
  corners[2].z = minimum->z;
  corners[3].x = maximum->x;
  corners[3].y = maximum->y;
  corners[3].z = minimum->z;
  corners[4].x = minimum->x;
  corners[4].y = minimum->y;
  corners[4].z = maximum->z;
  corners[5].x = maximum->x;
  corners[5].y = minimum->y;
  corners[5].z = maximum->z;
  corners[6].x = minimum->x;
  corners[6].y = maximum->y;
  corners[6].z = maximum->z;
  corners[7].x = maximum->x;
  corners[7].y = maximum->y;
  corners[7].z = maximum->z;

  for (plane_index = 0; plane_index < plane_count; plane_index++) {
    i32 outside = 0;
    for (corner_index = 0; corner_index < 8; corner_index++) {
      f32 distance = planes[plane_index].a * corners[corner_index].x +
                     planes[plane_index].b * corners[corner_index].y +
                     planes[plane_index].c * corners[corner_index].z +
                     planes[plane_index].d;
      if (distance < 0.0f) {
        outside++;
      } else {
        inside_vertices++;
      }
    }
    if (outside == 8) {
      return 0;
    }
  }
  return inside_vertices == plane_count * 8 ? 1 : 2;
}

struct PortalMtx {
  f32 m[16];
};
extern PortalMtx NuPortalProjectionScratch;
extern PortalMtx NuPortalProjectionInverse;
extern PortalMtx vpc_vport_mtx;
extern NUVEC NuPortalBoundsOne;
extern NUVEC NuPortalBoundsMinusOne;
void NuMtxInvH(PortalMtx *mi, const PortalMtx *m0);
f32 NuVecMtxTransformH(NUVEC *out, NUVEC *v, PortalMtx *m);
void NuVecMax(NUVEC *v, NUVEC *v0, NUVEC *v1);
void NuVecMin(NUVEC *v, NUVEC *v0, NUVEC *v1);

struct Unk718ba0Obj {
  char pad0[0x80];
  f32 *planes;
  char pad84[0x9c - 0x84];
  i16 count;
};

static f32 Fabs718ba0(f32 f) {
  u32 bits = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&bits;
}

// STUB: LEGOBATMAN 0x00718ba0
i32 FUN_00718ba0(f32 *c, f32 *e, Unk718ba0Obj *o) {
  f32 *pl;
  for (i32 i = 0, n = o->count, one = (pl = o->planes, 0); i < n; i++) {
    f32 dist = pl[1] * c[1] + c[0] * pl[0] + pl[2] * c[2] + pl[3];
    f32 ax = Fabs718ba0(pl[0]);
    f32 ay = Fabs718ba0(pl[1]);
    f32 az = Fabs718ba0(pl[2]);
    f32 r = e[1] * ay + e[0] * ax + e[2] * az;
    if (dist < -r)
      return 0;
    pl += 4;
  }
  return 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718c80
static void transposeClipPlanes(NUPORTAL_FRUSTUM *frustum) {
  NUPLANE *planes = frustum->planes;
  frustum->transposed_planes[3] = NuPortalCameraPlane.a;
  frustum->transposed_planes[7] = NuPortalCameraPlane.b;
  frustum->transposed_planes[11] = NuPortalCameraPlane.c;
  frustum->transposed_planes[15] = NuPortalCameraPlane.d;
  frustum->transposed_planes[16] = NuPortalCameraPlane.a;
  frustum->transposed_planes[20] = NuPortalCameraPlane.b;
  frustum->transposed_planes[24] = NuPortalCameraPlane.c;
  frustum->transposed_planes[28] = NuPortalCameraPlane.d;
  frustum->transposed_planes[17] = NuPortalCameraPlane.a;
  frustum->transposed_planes[21] = NuPortalCameraPlane.b;
  frustum->transposed_planes[25] = NuPortalCameraPlane.c;
  frustum->transposed_planes[29] = NuPortalCameraPlane.d;
  frustum->transposed_planes[18] = NuPortalCameraPlane.a;
  frustum->transposed_planes[22] = NuPortalCameraPlane.b;
  frustum->transposed_planes[26] = NuPortalCameraPlane.c;
  frustum->transposed_planes[30] = NuPortalCameraPlane.d;
  frustum->transposed_planes[19] = NuPortalCameraPlane.a;
  frustum->transposed_planes[23] = NuPortalCameraPlane.b;
  frustum->transposed_planes[27] = NuPortalCameraPlane.c;
  frustum->transposed_planes[31] = NuPortalCameraPlane.d;

  frustum->transposed_planes[0] = planes[0].a;
  frustum->transposed_planes[4] = planes[0].b;
  frustum->transposed_planes[8] = planes[0].c;
  frustum->transposed_planes[12] = planes[0].d;
  frustum->transposed_planes[1] = planes[1].a;
  frustum->transposed_planes[5] = planes[1].b;
  frustum->transposed_planes[9] = planes[1].c;
  frustum->transposed_planes[13] = planes[1].d;
  frustum->transposed_planes[2] = planes[2].a;
  frustum->transposed_planes[6] = planes[2].b;
  frustum->transposed_planes[10] = planes[2].c;
  frustum->transposed_planes[14] = planes[2].d;
  if (frustum->plane_count < 4) {
    return;
  }
  frustum->transposed_planes[3] = planes[3].a;
  frustum->transposed_planes[7] = planes[3].b;
  frustum->transposed_planes[11] = planes[3].c;
  frustum->transposed_planes[15] = planes[3].d;
  if (frustum->plane_count < 5) {
    return;
  }
  frustum->transposed_planes[16] = planes[4].a;
  frustum->transposed_planes[20] = planes[4].b;
  frustum->transposed_planes[24] = planes[4].c;
  frustum->transposed_planes[28] = planes[4].d;
  if (frustum->plane_count < 6) {
    return;
  }
  frustum->transposed_planes[17] = planes[5].a;
  frustum->transposed_planes[21] = planes[5].b;
  frustum->transposed_planes[25] = planes[5].c;
  frustum->transposed_planes[29] = planes[5].d;
  if (frustum->plane_count < 7) {
    return;
  }
  frustum->transposed_planes[18] = planes[6].a;
  frustum->transposed_planes[22] = planes[6].b;
  frustum->transposed_planes[26] = planes[6].c;
  frustum->transposed_planes[30] = planes[6].d;
  if (frustum->plane_count < 8) {
    return;
  }
  frustum->transposed_planes[19] = planes[7].a;
  frustum->transposed_planes[23] = planes[7].b;
  frustum->transposed_planes[27] = planes[7].c;
  frustum->transposed_planes[31] = planes[7].d;
}

extern NUVEC NuPortalWorldCamera;
// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x00719110
static i32 clipPortalAgainstFrustrum(NUGSCN *scene, i16 room_id,
                                     NUPORTAL *portal,
                                     NUPORTAL_FRUSTUM *frustum, i16 next_room) {
  i32 total_inside;
  i32 plane_index;
  if (scene->rooms[room_id].priority < scene->rooms[next_room].priority) {
    f32 distance = portal->plane.a * NuPortalWorldCamera.x +
                   portal->plane.b * NuPortalWorldCamera.y +
                   portal->plane.c * NuPortalWorldCamera.z + portal->plane.d;
    if (portal->back_room == (u16)room_id && distance < 0.0f) {
      return 0;
    }
    if (portal->front_room == (u16)room_id && distance > 0.0f) {
      return 0;
    }
  }
  total_inside = 0;
  for (plane_index = 0; plane_index < frustum->plane_count; ++plane_index) {
    i32 outside = 0;
    i32 vertex_index;
    for (vertex_index = 0; vertex_index < portal->vertex_count;
         ++vertex_index) {
      f32 distance =
          portal->vertices[vertex_index].x * frustum->planes[plane_index].a +
          portal->vertices[vertex_index].y * frustum->planes[plane_index].b +
          frustum->planes[plane_index].c * portal->vertices[vertex_index].z +
          frustum->planes[plane_index].d;
      if (distance >= 0.0f) {
        ++total_inside;
      } else {
        ++outside;
      }
    }
    if (outside == portal->vertex_count) {
      return 0;
    }
  }
  return total_inside == frustum->plane_count * portal->vertex_count ? 1 : 2;
}

// STUB: LEGOBATMAN 0x00719380
void computePortalExtents(NUPORTAL *portal, NUVEC *maximum, NUVEC *minimum) {
  i32 i;
  NuPortalProjectionScratch = vpc_vport_mtx;
  NuMtxInvH(&NuPortalProjectionInverse, &NuPortalProjectionScratch);
  NuVecMtxTransformH(maximum, &portal->vertices[0], &NuPortalProjectionScratch);
  *minimum = *maximum;
  for (i = 1; i < portal->vertex_count; ++i) {
    NUVEC point;
    NuVecMtxTransformH(&point, &portal->vertices[i],
                       &NuPortalProjectionScratch);
    NuVecMax(maximum, maximum, &point);
    NuVecMin(minimum, minimum, &point);
  }
  NuVecMin(maximum, maximum, &NuPortalBoundsOne);
  NuVecMax(maximum, maximum, &NuPortalBoundsMinusOne);
  NuVecMin(minimum, minimum, &NuPortalBoundsOne);
  NuVecMax(minimum, minimum, &NuPortalBoundsMinusOne);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x00719470
i32 intersectPortalExtents(NUVEC *first_minimum, NUVEC *first_maximum,
                           NUVEC *second_minimum, NUVEC *second_maximum,
                           NUVEC *minimum, NUVEC *maximum) {
  if (second_maximum->x <= first_minimum->x ||
      second_maximum->y <= first_minimum->y ||
      second_minimum->x >= first_maximum->x ||
      second_minimum->y >= first_maximum->y) {
    return 0;
  }
  if (second_minimum->x > first_minimum->x) {
    minimum->x = second_minimum->x;
  } else {
    minimum->x = first_minimum->x;
  }
  if (second_minimum->y > first_minimum->y) {
    minimum->y = second_minimum->y;
  } else {
    minimum->y = first_minimum->y;
  }
  if (second_maximum->x < first_maximum->x) {
    maximum->x = second_maximum->x;
  } else {
    maximum->x = first_maximum->x;
  }
  if (second_maximum->y < first_maximum->y) {
    maximum->y = second_maximum->y;
  } else {
    maximum->y = first_maximum->y;
  }
  return 1;
}

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
f32 NuVecNorm(NUVEC *out, NUVEC *v);
struct NuPortalLocalViewPos {
  f32 m30, m31, m32;
};
extern NuPortalLocalViewPos NuPortalLocalView;
// STUB: LEGOBATMAN 0x00719530
// from saga-pc nu2api/nu3d_includes.cpp
NUPORTAL_FRUSTUM *buildPortalFrustrum(NUPORTAL *portal, i32 room_id) {
  NUPORTAL_FRUSTUM *frustum = allocateFrustrum(portal->vertex_count);
  NUVEC camera_position;
  frustum->room_id = room_id;
  camera_position.x = NuPortalLocalView.m30;
  camera_position.y = NuPortalLocalView.m31;
  camera_position.z = NuPortalLocalView.m32;
  f32 camera_side = portal->plane.a * NuPortalLocalView.m30 +
                    portal->plane.b * NuPortalLocalView.m31 +
                    portal->plane.c * NuPortalLocalView.m32 + portal->plane.d;
  i32 i;
  for (i = 0; i < portal->vertex_count; ++i) {
    NUVEC normal;
    NUVEC second;
    NuVecSub(&normal, &camera_position, &portal->vertices[i]);
    NuVecSub(&second, &camera_position,
             &portal->vertices[(i + 1) % portal->vertex_count]);
    NuVecCross(&normal, &normal, &second);
    NuVecNorm(&normal, &normal);
    if (camera_side < 0.0f) {
      frustum->planes[i].a = normal.x;
      frustum->planes[i].b = normal.y;
      frustum->planes[i].c = normal.z;
      frustum->planes[i].d =
          -(normal.x * camera_position.x + normal.y * camera_position.y +
            normal.z * camera_position.z);
    } else {
      frustum->planes[i].a = -normal.x;
      frustum->planes[i].b = -normal.y;
      frustum->planes[i].c = -normal.z;
      frustum->planes[i].d = normal.x * camera_position.x +
                             normal.y * camera_position.y +
                             normal.z * camera_position.z;
    }
  }
  /* Argument order is portal, maximum, minimum. */
  computePortalExtents(portal, &frustum->maximum, &frustum->minimum);
  transposeClipPlanes(frustum);
  return frustum;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719700
i32 NuPortalRoomVisible(NUGSCN *scene, i16 room_id) {
  if (scene == NULL || scene->max_portals == 0) {
    return 1;
  }
  for (i32 i = 0; i < scene->num_portal_frusta; ++i) {
    if (scene->portal_frusta[i]->room_id == room_id) {
      return 1;
    }
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719760
void NuPortalRoomClipTestAll(NUGSCN *scene, u8 *visible) {
  if (scene == NULL || scene->max_portals == 0) {
    return;
  }
  for (i32 room = 0; room < scene->num_rooms; ++room) {
    visible[room] = 0;
  }
  visible[scene->camera_room] = 1;
  for (i32 i = 0; i < scene->num_portal_frusta; ++i) {
    i32 room_id = scene->portal_frusta[i]->room_id;
    if (room_id >= 0) {
      visible[room_id] = 1;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007197e0
i32 NuPortalClipTest(NUGSCN *scene, NUVEC *position, f32 radius, i16 room_id) {
  i32 i;
  if (scene->max_portals == 0) {
    return 1;
  }
  if (room_id == scene->camera_room) {
    return 1;
  }
  for (i = 0; i < scene->num_portal_frusta; ++i) {
    NUPORTAL_FRUSTUM *frustum = scene->portal_frusta[i];
    if (frustum != NULL && frustum->room_id == room_id) {
      NUPORTALSPHERE sphere;
      i32 result;
      sphere.center.x = position->x;
      sphere.center.y = position->y;
      sphere.center.z = position->z;
      sphere.radius = radius;
      result = clipTestSphere(&sphere, frustum);
      if (result != 0) {
        return result;
      }
    }
  }
  return 0;
}

#include "../gameapi/ai/aisys_unk.h"

// TCS layout, from saga-pc nu2api/nucore/nuanimdata.h
typedef struct state_anim_s { // size 0xc
  u16 count;                  // 0x0
  u16 unknown_0002;           // 0x2
  f32 *times;                 // 0x4
  u8 *values;                 // 0x8
} STATE_ANIM;

// the scaled index (add ecx, [esi+0x224]). Pointer/int/local shapes tried.
i32 Action_SetSide(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007198b0
i32 StateAnimEvaluate2(STATE_ANIM *state, u8 *index, u8 *value, f32 frame) {
  i32 cursor = *index;
  i32 old_value;
  i32 new_value;
  if (cursor >= state->count) {
    cursor = state->count - 1;
  }
  if (cursor < 0) {
    cursor = 0;
  }
  old_value = state->values[cursor];
  if (frame >= state->times[cursor]) {
    while (cursor < state->count - 1) {
      ++cursor;
      if (state->times[cursor] > frame) {
        --cursor;
        break;
      }
    }
  } else {
    while (cursor > 0) {
      --cursor;
      if (state->times[cursor] <= frame) {
        break;
      }
    }
  }
  new_value = state->values[cursor];
  *value = (u8)new_value;
  *index = (u8)cursor;
  return old_value != new_value;
}

struct Unk719950Table {
  u16 count;
  f32 *times;
  u8 *values;
};

void Unk_006fced0(void);

// STUB: LEGOBATMAN 0x00719950
i32 FUN_00719950(Unk719950Table *tbl, u8 *idx, f32 t, u8 *out) {
  if (*idx < tbl->count && tbl->times[*idx] <= t) {
    do {
      *out = tbl->values[*idx];
      *idx += 1;
    } while (*idx < tbl->count && tbl->times[*idx] <= t);
    return 1;
  }
  if (*idx != 0 && tbl->times[*idx - 1] > t) {
    do {
      *idx -= 1;
      if (*idx != 0) {
        *out = tbl->values[*idx - 1];
      } else {
        Unk_006fced0();
        *out = tbl->values[0];
      }
    } while (*idx != 0 && tbl->times[*idx - 1] > t);
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719a30
STATE_ANIM *StateAnimFixPtrs(STATE_ANIM *state, i32 delta) {
  state = state ? (STATE_ANIM *)((u32)state + delta) : NULL;
  if (state != NULL) {
    state->times = state->times ? (f32 *)((u32)state->times + delta) : NULL;
    state->values = state->values ? (u8 *)((u32)state->values + delta) : NULL;
  }
  return state;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_RENDER_PART { // size 0x14
  const char *name;                  // 0x00
  nuhspecial_s **rigid;              // 0x04
  nuhspecial_s *smooth;              // 0x08
  nuhspecial_s **alternate_rigid;    // 0x0c
  nuhspecial_s *alternate_smooth;    // 0x10
} NUHGOBJ_RENDER_PART;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_POI { // size 0x50
  NUMTX matrix;              // 0x00
  u8 unknown_40[4];          // 0x40
  u8 joint_index;            // 0x44
  u8 unknown_45[11];         // 0x45
} NUHGOBJ_POI;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_EVAL_JOINT { // size 0x60
  NUMTX bind_matrix;                // 0x00
  NUVEC pivot;                      // 0x40
  u8 unknown_4c_4f[4];              // 0x4c
  u8 parent_index;                  // 0x50
  u8 flags;                         // 0x51
  u8 unknown_52_5f[14];             // 0x52
} NUHGOBJ_EVAL_JOINT;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_TEXTURE_ANIM { // size 0x20
  char *name;                         // 0x00
  u32 unknown_04;                     // 0x04
  i16 *frames;                        // 0x08
  i16 frame_count;                    // 0x0c
  i16 unknown_0e;                     // 0x0e
  struct numtl_s *material;           // 0x10
  u8 unknown_14[12];                  // 0x14
} NUHGOBJ_TEXTURE_ANIM;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_EVAL {               // size 0x1c4
  u8 unknown_0[0xc];                        // 0x000
  struct numtl_s **materials;               // 0x00c
  i32 material_count;                       // 0x010
  u8 unknown_14[0x4c];                      // 0x014
  i32 texture_count;                        // 0x060
  NUHGOBJ_TEXTURE_ANIM *textures;           // 0x064
  u8 unknown_68[0xa8];                      // 0x068
  struct nudisplay_list_s *display_list;    // 0x110
  u8 data_0x114[84];                        // 0x114
  i32 joint_count;                          // 0x168
  NUHGOBJ_EVAL_JOINT *joints;               // 0x16c
  NUMTX *bind_matrices;                     // 0x170
  NUMTX *inverse_bind;                      // 0x174
  i32 joint_override_map_count;             // 0x178
  u8 *joint_override_map;                   // 0x17c
  u8 data_0x180[4];                         // 0x180
  NUHGOBJ_POI *points;                      // 0x184
  i32 point_index_count;                    // 0x188
  u8 *point_index_map;                      // 0x18c
  i32 render_count;                         // 0x190
  NUHGOBJ_RENDER_PART *render_parts;        // 0x194
  u8 unknown_198[4];                        // 0x198
  struct PC_HG_SHADOW_GROUP *shadow_groups; // 0x19c
  u8 suppress_shadow_points;                // 0x1a0
  u8 unknown_1a1[11];                       // 0x1a1
  NUVEC bounds_min;                         // 0x1ac
  NUVEC bounds_max;                         // 0x1b8
} NUHGOBJ_EVAL;

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

void *NuMemFileAddr(int file);

i32 NuFileReadInt(int file);

extern "C" void *Unk_006f04e0(i32 size, i32 align);
struct RiaMtx {
  f32 m[16];
};
struct RiaAnim {
  RiaMtx matrix;
  char pad40[0x1e];
  i16 instance_index;
};
struct RiaSpecial {
  RiaMtx matrix;
  char pad40[0xc4 - 0x40];
  RiaAnim *anim;
  char pad_c8[0xd0 - 0xc8];
};
struct RiaDlist {
  char pad0[0x6c];
  i32 special_count;
  RiaSpecial *specials;
};
struct RiaScene {
  char pad0[0x48];
  u16 num_instance_animations;
  char pad4a[2];
  RiaAnim *animations;
  void *matrices;
  char pad54[0x110 - 0x54];
  RiaDlist *display_list;
};

// STUB: LEGOBATMAN 0x00719a70
extern "C" void ReadInstAnimBlockDlist(NUFILE file, RiaScene *scene) {
  RiaDlist *display_list = scene->display_list;
  RiaAnim *animations;
  i32 i;
  scene->num_instance_animations = NuFileReadInt(file);
  NuFileReadInt(file);
  animations = (RiaAnim *)NuMemFileAddr(file);
  scene->animations = animations;
  if (animations != NULL) {
    for (i = 0; i < display_list->special_count; i++) {
#define SPA(o) (*(RiaAnim **)((o) + (char *)display_list->specials + 0xc4))
      i32 index = (i32)SPA(i * 0xd0);
      if (index != -1) {
        SPA(i * 0xd0) = &animations[index];
        SPA(i * 0xd0)->matrix =
            *(RiaMtx *)(i * 0xd0 + (char *)display_list->specials);
        SPA(i * 0xd0)->instance_index = i;
      } else {
        SPA(i * 0xd0) = NULL;
      }
    }
  }
  if (scene->num_instance_animations != 0) {
    scene->matrices =
        Unk_006f04e0((i16)scene->num_instance_animations * 64, 0x10);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719b40
extern "C" void ReadInstanceIDs(NUFILE file, NUGSCN *scene) {
  scene->num_instance_ids = NuFileReadInt(file);
  NuFileReadInt(file);
  scene->instance_ids = NuMemFileAddr(file);
}

extern i32 g_unk029f4004;

// FUNCTION: LEGOBATMAN 0x00719c70
i32 Unk_00719c70(RiaScene *scene) {
  if (scene != NULL) {
    if (scene->display_list != NULL) {
      return scene->display_list->special_count;
    }
    return *(i32 *)((char *)scene + 0x24);
  }
  return 0;
}

struct PortalRefOut {
  RiaScene *scene;
  char *a;
  char *b;
};

// FUNCTION: LEGOBATMAN 0x00719c90
void Unk_00719c90(PortalRefOut *out, RiaScene *scene, i32 idx) {
  if (scene != NULL && out != NULL) {
    char *dl = (char *)scene->display_list;
    if (dl != NULL && idx < *(i32 *)(dl + 0x6c)) {
      out->scene = scene;
      out->a = NULL;
      out->b = (char *)(idx * 0xd0 +
                        *(i32 *)(*(char **)((char *)scene + 0x110) + 0x70));
    } else if (idx < *(i32 *)((char *)scene + 0x24)) {
      out->scene = scene;
      out->a = (char *)(idx * 0x50 + *(i32 *)((char *)scene + 0x28));
      out->b = NULL;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00719d90
void Unk_00719d90Set(i32 v) { g_unk029f4004 = v; }

void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
void NuVecNeg(NUVEC *out, NUVEC *v);
void NuMtxPreTranslate(NUMTX *m, NUVEC *t);
void FUN_006f2490(NUVEC *min, NUVEC *max, NUMTX *m, f32 r, i32 z);
extern u8 g_unk_029f400c;
extern u8 g_unk_029f400d;

// FUNCTION: LEGOBATMAN 0x00719db0
void FUN_00719db0(NUHGOBJ_EVAL *object, NUMTX *mtx, NUMTX *mtxs) {
  NUVEC half;
  NUVEC min;
  NUMTX m;
  if (g_unk_029f400c == 0) {
    min = object->bounds_min;
    half = object->bounds_max;
    FUN_006f2490(&min, &half, mtx, 0.0f, 0);
  } else {
    g_unk_029f400c = 0;
    NuVecSub(&half, &object->bounds_max, &object->bounds_min);
    NuVecScale(&half, &half, 0.5f);
    NuVecNeg(&min, &half);
    m = *mtx;
    NuMtxPreTranslate(&m,
                      (NUVEC *)((char *)mtxs + g_unk_029f400d * 0x40 + 0x30));
    FUN_006f2490(&min, &half, &m, 0.0f, 0);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719ef0
void NuHGobjJointMtx(NUHGOBJ_EVAL *object, u8 index, NUMTX *world_matrix,
                     NUMTX *joint_matrices, NUMTX *result) {
  NuMtxMulVU0(result, &joint_matrices[object->joint_override_map[index]],
              world_matrix);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719f20
void NuHGobjPOIMtx(NUHGOBJ_EVAL *object, u8 index, NUMTX *world_matrix,
                   NUMTX *joint_matrices, NUMTX *result) {
  NUHGOBJ_POI *point = &object->points[object->point_index_map[index]];
  NuMtxMulVU0(result, &point->matrix, &joint_matrices[point->joint_index]);
  NuMtxMulVU0(result, result, world_matrix);
}

int NuStrICmp(const char *a, const char *b);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719fb0
i32 NuHGobjGetLayerIndex(const char *name, NUHGOBJ_EVAL *object) {
  i32 i;
  for (i = 0; i < object->render_count; ++i) {
    if (NuStrICmp(name, object->render_parts[i].name) == 0) {
      return i;
    }
  }
  return -1;
}

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h
typedef struct PC_VIEWPORT { // size 0x18
  u32 x;                     // 0x00
  u32 y;                     // 0x04
  u32 width;                 // 0x08
  u32 height;                // 0x0c
  f32 min_z;                 // 0x10
  f32 max_z;                 // 0x14
} PC_VIEWPORT;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuvpcurrent_s { // size 0x40

  union { // size 0x18
    PC_VIEWPORT viewport;

    struct {      // size 0x18
      i32 x;      // 0x00
      i32 y;      // 0x04
      i32 width;  // 0x08
      i32 height; // 0x0c
      f32 min_z;  // 0x10
      f32 max_z;  // 0x14
    };
  }; // 0x00

  f32 center_x;           // 0x18
  f32 center_y;           // 0x1c
  f32 clip_min_x;         // 0x20
  f32 clip_min_y;         // 0x24
  f32 clip_max_x;         // 0x28
  f32 clip_max_y;         // 0x2c
  f32 projection_scale_x; // 0x30
  f32 projection_scale_y; // 0x34
  f32 scissor_scale_x;    // 0x38
  f32 scissor_scale_y;    // 0x3c
} NUVPCURRENT;

extern i32 vport_inval;

extern NUVPCURRENT vpCurrent;

extern i32 g_unk00adf6d0;
// FUNCTION: LEGOBATMAN 0x0071a010
i32 FUN_0071a010(i32 v) {
  i32 old = g_unk00adf6d0;
  g_unk00adf6d0 = v;
  return old;
}

extern i32 g_unk00adf6d8;
// FUNCTION: LEGOBATMAN 0x0071a020
i32 FUN_0071a020(i32 v) {
  i32 old = g_unk00adf6d8;
  g_unk00adf6d8 = v;
  return old;
}

extern f32 g_unk029e3af0;
extern f32 g_unk029e3af4;

// FUNCTION: LEGOBATMAN 0x0071a200
void Unk_0071a200(f32 a, f32 b) {
  vport_inval = 1;
  g_unk029e3af0 = a;
  g_unk029e3af4 = b;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a240
void NuVpSetCurrentPortal(NUVPCURRENT *viewport) {
  vpCurrent = *viewport;
  vport_inval = 1;
}
