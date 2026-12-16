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

extern NUMTX VisibilityAlternateAbsoluteMatrix;

extern NUMTX VisibilityAlternateWorldMatrix;

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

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

extern NUMTX VisibilityPrimaryWorldMatrix;

extern NUCAMERA global_camera;

extern NUPLANE VisibilityDepthPlane;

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

// FUNCTION: LEGOBATMAN 0x00717840
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value) {
  NUTIMEBAR *b;
  if (g_nuTimeBarEnabled != 0) {
    b = g_nuTimeBars[bar];
    NuTimeGet(&b->times[slot]);
    b->values[slot] = value;
  }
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

// FUNCTION: LEGOBATMAN 0x00717ae0
extern "C" void NuTimeBarSetRender() {}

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
  near_side = distance - global_camera.near_clip;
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

// from saga nu2api/nu3d/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718460
void NuPortalInit(void) {
  fstack.void_ptr = fstackmem;
  fstack_top.addr = (((size_t)fstackmem) + 15) & ~(size_t)15;
  fstack_limit.void_ptr = fstackmem + 0x3000;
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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007186c0
u16 NuPortalGetRoomCount(NUGSCN *scene) {
  if (scene != NULL) {
    return scene->num_rooms;
  }
  return 0;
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

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719b40
extern "C" void ReadInstanceIDs(NUFILE file, NUGSCN *scene) {
  scene->num_instance_ids = NuFileReadInt(file);
  NuFileReadInt(file);
  scene->instance_ids = NuMemFileAddr(file);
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

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a240
void NuVpSetCurrent(NUVPCURRENT *viewport) {
  vpCurrent = *viewport;
  vport_inval = 1;
}
