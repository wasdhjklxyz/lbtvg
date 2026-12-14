// nu2api/nu3d/nucamera_gen.cpp: __FILE__ anchor at 0x007151e0
// (NuCameraDestroy).

#include "../numath/numtx.h"
#include "../numath/nuvec.h"

typedef struct nucamera_s {
  NUMTX mtx;      // 0x00
  f32 fov;        // 0x40
  f32 unknown_44; // 0x44
  f32 aspect;     // 0x48
  f32 near_clip;  // 0x4c
  f32 far_clip;   // 0x50
  f32 unknown_54; // 0x54
  f32 unknown_58; // 0x58
  f32 unknown_5c; // 0x5c
  NUVEC scale;    // 0x60
} NUCAMERA;

void NuMtxSetIdentity(NUMTX *m);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// FUNCTION: LEGOBATMAN 0x00715180
NUCAMERA *NuCameraCreate() {
  NUCAMERA *cam = (NUCAMERA *)NuMemAllocFn(sizeof(NUCAMERA), __FILE__, 0x12a);

  NuMtxSetIdentity(&cam->mtx);

  cam->fov = 0.75f;
  cam->unknown_44 = 0.0f;
  cam->near_clip = 0.15f;
  cam->unknown_5c = 0.0f;
  cam->far_clip = 10000.0f;
  cam->aspect = 0.75f;
  cam->scale.z = 1.0f;
  cam->scale.y = 1.0f;
  cam->scale.x = 1.0f;
  cam->unknown_58 = 0.0f;
  cam->unknown_54 = 0.0f;

  return cam;
}

// FUNCTION: LEGOBATMAN 0x007151e0
void NuCameraDestroy(NUCAMERA *camera) {
  if (camera != 0) {
    NuMemFreeFn(camera, __FILE__, 0x147);
  }
}

#include "../numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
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

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nugscn_instance_bounds_s { // size 0x20
  NUVEC4 center;                          // 0x00
  NUVEC4 extent;                          // 0x10
} NUGSCN_INSTANCE_BOUNDS;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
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

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtreenode_s { // size 0x20
  NUVEC minimum;                     // 0x00
  NUVEC maximum;                     // 0x0c
  u16 children[2];                   // 0x18
  u16 instance_count;                // 0x1c
  u16 first_instance;                // 0x1e
} NUVISIBOXTREENODE;

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtree_s { // size 0x1c
  u32 unknown_00;                // 0x00
  u32 root_count;                // 0x04
  u32 *roots;                    // 0x08
  f32 *far_clip;                 // 0x0c
  u16 *instances;                // 0x10
  u32 unknown_14;                // 0x14
  NUVISIBOXTREENODE *nodes;      // 0x18
} NUVISIBOXTREE;

i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);

extern NUMTX NuMtxSetIdentityTemplate;

f32 NuAtan2DAF(f32 dx, f32 dy);

extern const f64 PCAtan2RadianScale;

#include <stddef.h>

extern NUMTX vpc_sci_mtx;

extern NUMTX vpc_vport_mtx;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nucamerareflect_s { // size 0x84
  u32 unknown_00;                  // 0x00
  NUMTX mtx;                       // 0x04
  u32 unknown_44[16];              // 0x44
} NUCAMERAREFLECT;

void NuCameraSet(NUCAMERA *camera);

extern NUCAMERAREFLECT global_reflect;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716310
extern "C" void NuCameraSetReflect(NUCAMERA *camera, NUCAMERAREFLECT *reflect) {
  global_reflect = *reflect;
  NuCameraSet(camera);
  *reflect = global_reflect;
}

extern NUVEC cam_axes;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716350
void NuCameraSetAxes(NUVEC *axes) { cam_axes = *axes; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716430
void NuCameraGetClipMtx(NUMTX *viewport, NUMTX *scissor) {
  if (viewport != NULL) {
    *viewport = vpc_vport_mtx;
  }
  if (scissor != NULL) {
    *scissor = vpc_sci_mtx;
  }
}

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

extern NUCAMERA global_camera;

extern f32 zy;

extern f32 zx;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716470
extern "C" void NuCameraRayCast(NUVEC *point, f32 x, f32 y) {
  point->x = x * zx;
  point->y = y * zy;
  point->z = 1.0f;
  NuVecMtxRotate(point, point, &global_camera.mtx);
}

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

extern NUMTX vmtx;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007165f0
void NuCameraTransformView(NUVEC *view, NUVEC *world, i32 count,
                           NUMTX *matrix) {
  NUMTX transform;
  NUVEC *end = world + count;
  if (matrix != NULL) {
    NuMtxMul(&transform, matrix, &vmtx);
  } else {
    transform = vmtx;
  }
  while (world < end) {
    NuVecMtxTransform(view++, world++, &transform);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716b00
extern "C" void NuCameraGetClippingRatios(f32 *horizontal, f32 *vertical) {
  *horizontal = zx;
  *vertical = zy;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716ee0
f32 NuCameraFocalLenToFOV(f32 focal_length) {
  // 17.5 here; TCS (saga-pc) has 18.0
  f32 ratio = (f32)(17.5 / focal_length);
  f32 result = (f32)(NuAtan2DAF(ratio, 1.0f) * PCAtan2RadianScale * 2.0);
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716f80
extern "C" f32 NuCameraCalcAperture(f32 focal_length, f32 root_fstop) {
  f32 aperture;

  root_fstop = root_fstop * root_fstop;
  if (focal_length == 0.0f || root_fstop == 0.0f) {
    aperture = 0.0f;
  } else {
    aperture = focal_length / root_fstop;
  }
  return aperture;
}

extern "C" f32 NuFsqrt(f32 f);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716fd0
extern "C" f32 NuCameraCalcRootFStop(f32 focal_length, f32 aperture) {
  f32 ratio;

  if (focal_length == 0.0f || aperture == 0.0f) {
    ratio = 0.0f;
  } else {
    ratio = focal_length / aperture;
  }
  return NuFsqrt(ratio);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00717200
void BoxTreeRndrRec(NUVISIBOXTREE *tree, u8 *results, NUVISIBOXTREENODE *node,
                    i32 instance_count, f32 far_clip, NUGSCN *scene) {
  if (node->children[0] == 0xffff) {
    i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum,
                                       &NuMtxSetIdentityTemplate, far_clip, 0);
    u32 instance = tree->instances[node->first_instance];
    results[instance >> 2] |= clip << ((instance & 3) * 2);
  } else {
    i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum,
                                       &NuMtxSetIdentityTemplate, far_clip, 1);
    if (clip == 0) {
      return;
    }
    if (clip == 1) {
      for (i32 i = 0; i < node->instance_count; ++i) {
        u32 instance = tree->instances[node->first_instance + i];
        results[instance >> 2] |= 1 << ((instance & 3) * 2);
      }
    } else {
      BoxTreeRndrRec(tree, results, &tree->nodes[node->children[0]],
                     instance_count, far_clip, scene);
      BoxTreeRndrRec(tree, results, &tree->nodes[node->children[1]],
                     instance_count, far_clip, scene);
    }
  }
}
