// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp):
// NuEffectTexCreate2D (inlined into NuMotionAccumFilter::initTextureResources,
// so one TU), NuMainFilter's texture resources (RTTI vtable 0x8979e4, slots 3
// and 4), NuMotionAccumFilter (RTTI vtable 0x8982e4).

#include "../nucore/common.h"
#include <math.h>

// 56-byte effect texture; layout unknown here.
struct nueffecttex_s {
  u8 pad[0x38];
};

void Unk006e40d0(); // error report
void Unk006e4eb0(nueffecttex_s *tex, i32 width, i32 height, i32 levels,
                 i32 format, i32 a, i32 usage); // initialises the texture

// GLOBAL: LEGOBATMAN 0x0299656c
extern u8 g_unk0299656c[32]; // effect texture pool: used flags
// GLOBAL: LEGOBATMAN 0x00b10ad8
extern nueffecttex_s g_unk00b10ad8[32]; // effect texture pool

static inline nueffecttex_s *NuEffectTexAlloc() {
  for (i32 i = 0; i != 32; i++) {
    if (!g_unk0299656c[i]) {
      g_unk0299656c[i] = 1;
      return &g_unk00b10ad8[i];
    }
  }
  Unk006e40d0();
  return 0;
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

extern struct NUGSCN_s *PCRegisteredNativeScenes[100];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f10c0
void PCRebaseNativeScene(NUGSCN *scene, u32 delta) {
  VARIPTR old_scene;
  i32 i;
  old_scene.void_ptr = scene;
  old_scene.addr -= delta;
  for (i = 0; i != 100; ++i) {
    if (PCRegisteredNativeScenes[i] == old_scene.void_ptr) {
      PCRegisteredNativeScenes[i] = scene;
      return;
    }
  }
}

f32 NuPowFast(f32, f32);

void PCDeviceSetGammaRamp(const void *ramp);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f1230
void PCSetGammaRamp(f32 gamma) {
  u16 ramp[3][256];
  for (i32 i = 0; i < 256; ++i) {
    i32 value = i * gamma * 255.0;
    i32 entry = 0;
    if (value > 0x7fff) {
      value -= 0x7fff;
      entry = 1;
      if (value > 0x7fff) {
        value = 0x7fff;
      }
    }
    entry = entry * -0x8000 | value;
    ramp[0][i] = entry;
    ramp[1][i] = entry;
    ramp[2][i] = entry;
  }
  PCDeviceSetGammaRamp(ramp);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f12f0
void PCApplyGammaTable(u8 *colour, const u8 *table, i32 offset) {
  i32 r;
  i32 g;
  i32 b;
  if (colour[0] == 0 && colour[1] == 0 && colour[2] == 0) {
    b = g = r = table[0];
  } else {
    r = table[colour[0]] + offset;
    g = table[colour[1]] + offset;
    b = table[colour[2]] + offset;
  }
  if (r > 255) {
    r = 255;
  }
  if (g > 255) {
    g = 255;
  }
  if (b > 255) {
    b = 255;
  }
  if (r < 0) {
    r = 0;
  }
  if (g < 0) {
    g = 0;
  }
  if (b < 0) {
    b = 0;
  }
  colour[0] = r;
  colour[1] = g;
  colour[2] = b;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f1380
void PCBuildGammaTable(f32 exponent, f32 scale, u8 *table) {
  f32 factor = scale * 255.0f / NuPowFast(255.0f, exponent);
  for (i32 i = 0; i < 256; i++) {
    f32 value = NuPowFast(i, exponent) * factor;
    if (value > 255.0f) {
      value = 255.0f;
    }
    table[i] = value;
  }
}

#include "nuspecial.h"

#include <stddef.h>

#include "../numath/numtx.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUHGOBJ_JOINT_OVERRIDE { // size 0x34
  NUVEC rotation;                       // 0x00
  NUVEC translation;                    // 0x0c
  NUVEC scale;                          // 0x18
  i16 rotation_max[3];                  // 0x24
  i16 rotation_min[3];                  // 0x2a
  u8 joint_index;                       // 0x30
  u8 flags;                             // 0x31
  u8 unknown_32[2];                     // 0x32
} NUHGOBJ_JOINT_OVERRIDE;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct DWA_WEIGHT_BLOCK { // size 0x208
  u32 unknown_00[2];              // 0x000
  f32 values[128];                // 0x008
} DWA_WEIGHT_BLOCK;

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

i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *, struct numtx_s *, i32, i16 *,
                      struct numtx_s *, DWA_WEIGHT_BLOCK **, i32);

void NuHGobjEval(NUHGOBJ_EVAL *, i32, NUHGOBJ_JOINT_OVERRIDE *,
                 struct numtx_s *);

#include <string.h>

// TCS layout, from saga-pc externals.h
typedef struct D3DXVECTOR3 D3DXVECTOR3;

// TCS layout, from saga-pc externals.h
typedef struct D3DXMATRIX D3DXMATRIX;

void NuMtxInv(numtx_s *m, numtx_s *m0);

D3DXMATRIX *__stdcall D3DXMatrixLookAtLH(D3DXMATRIX *, const D3DXVECTOR3 *,
                                         const D3DXVECTOR3 *,
                                         const D3DXVECTOR3 *);

void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);

void NuMtxGetTranslation(numtx_s *m, nuvec_s *t);

// FUNCTION: LEGOBATMAN 0x006f1600
void NuDisplayListAddMaterialState(void *state, u32 value) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x80;
  *(u32 *)(ptr + 4) = value;
  ptr[1] = 3;
}

struct NuDisplaySceneEntry {
  u8 cmd;
  u8 pad[15];
};

struct NuDisplayScene {
  u32 pad0;
  i32 count;                // 0x04
  NuDisplaySceneEntry *ent; // 0x08
};

struct Unk006f16d0Cmd {
  u8 pad0[4];
  u8 *next; // 0x04
};

struct Unk006f16d0Item {
  u8 pad0[0x14];
  Unk006f16d0Cmd *first; // 0x14
  u8 *tail_next;         // 0x18
  u8 pad1[0x24 - 0x1c];
  u8 *start; // 0x24
};

struct Unk006f16d0Cursor {
  u8 *p;
};

// GLOBAL: LEGOBATMAN 0x029f3d18
extern Unk006f16d0Cursor *g_unk029f3d18;

// FUNCTION: LEGOBATMAN 0x006f16d0
void NuDisplayListLinkItems(Unk006f16d0Item *item, i32 count) {
  g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15);
  Unk006f16d0Cursor *c = g_unk029f3d18;
  item->first->next = c->p;
  item->start = c->p;
  c->p += count << 4;
  c->p[0] = 0x8d;
  c->p[1] = 1;
  *(u8 **)(c->p + 4) = item->tail_next + 0x10;
  item->first = (Unk006f16d0Cmd *)c->p;
  c->p += 0x10;
}

// FUNCTION: LEGOBATMAN 0x006f1b20
void NuDisplaySceneAddPS(NuDisplayScene *scene) {
  for (i32 i = 0; i < scene->count; i++) {
    NuDisplaySceneEntry *e = &scene->ent[i];
    if (e->cmd == 0x82) {
      e->cmd = 0x82;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f1db0
extern "C" void NuCameraLookAt(NUMTX *camera, NUVEC *target) {
  NUVEC up = {0.0f, 1.0f, 0.0f};
  if (camera != NULL) {
    NUVEC position;
    NUMTX positioned;
    NUVEC at;
    NUVEC eye;
    NUMTX view;
    NUMTX result;

    NuMtxGetTranslation(camera, &position);
    NuMtxSetTranslation(&positioned, &position);
    at.x = target->x;
    at.y = target->y;
    at.z = target->z;
    eye.x = position.x;
    eye.y = position.y;
    eye.z = position.z;
    D3DXMatrixLookAtLH((D3DXMATRIX *)&view, (D3DXVECTOR3 *)&eye,
                       (D3DXVECTOR3 *)&at, (D3DXVECTOR3 *)&up);
    memcpy(&result, &view, sizeof(result));
    NuMtxInv(&result, &result);
    *camera = result;
  }
}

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

extern NUCAMERA global_camera;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f1f80
void NuCameraGetGlobalParameters(NUMTX *mtx, f32 *fov, f32 *aspect,
                                 f32 *near_clip, f32 *far_clip,
                                 f32 *portal_nearclip) {
  *mtx = global_camera.mtx;
  *fov = global_camera.fov;
  *aspect = global_camera.aspect;
  *near_clip = global_camera.near_clip;
  *far_clip = global_camera.far_clip;
  *portal_nearclip = global_camera.portal_nearclip;
}

NUMTX *NuCameraGetClippingMtx(void);

i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2d80
i32 NuCameraClipTestExtentsDefault(NUVEC *min, NUVEC *max) {
  return NuCameraClipTestExtents(min, max, NuCameraGetClippingMtx(), 0.0f, 0);
}

NUHGOBJ_EVAL *NuGHGRead(char *, VARIPTR *, VARIPTR);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2dd0
NUHGOBJ_EVAL *fun_00604b80(VARIPTR *buffer, char *name) {
  VARIPTR end;
  end.addr = 0xffffffff;
  return NuGHGRead(name, buffer, end);
}

#define NUHGOBJ_POI_NO_JOINT 0xff

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2df0
void NuHGobjPOILocalMtxFromIX(NUHGOBJ_EVAL *object, u8 index, NUMTX *joints,
                              NUMTX *result) {
  NUHGOBJ_POI *poi = &object->points[index];
  if (poi->joint_index == NUHGOBJ_POI_NO_JOINT) {
    *result = poi->matrix;
  } else {
    NuMtxMulVU0(result, &poi->matrix, &joints[poi->joint_index]);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2e50
i32 NuHGobjRndr(NUHGOBJ_EVAL *object, NUMTX *matrix, i32 count, i16 *layers) {
  __declspec(align(16)) NUMTX matrices[256];
  NuHGobjEval(object, 0, NULL, matrices);
  return NuHGobjRndrMtxDwa(object, matrix, count, layers, matrices, NULL, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2ea0
NUHGOBJ_POI *NuHGobjGetPOI(NUHGOBJ_EVAL *object, u8 index) {
  if (index < object->point_index_count) {
    index = object->point_index_map[index];
    if (index != 0xff) {
      return &object->points[index];
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2ee0
i32 fun_00604c90(void) { return 16; }

// FUNCTION: LEGOBATMAN 0x006f37b0
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage) {
  nueffecttex_s *tex = NuEffectTexAlloc();
  format &= ~0x30;
  switch (format) {
  case 0:
    break;
  case 1:
    break;
  default:
    Unk006e40d0();
    return 0;
  }
  Unk006e4eb0(tex, width, height, levels, format, 0, usage);
  return tex;
}

// GLOBAL: LEGOBATMAN 0x029dcc08
extern nueffecttex_s *g_unk029dcc08; // the back buffer's effect texture
// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;

// A render-target attachment (unknown class) embedded in the PC filters.
struct NUATTACH_s {
  void Unk006e85e0(nueffecttex_s *tex, i32 a, i32 b); // attach
  void Unk006e8580();                                 // release
};

struct NuPostFilterGen {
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

struct NuMainFilterGen : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual bool isEnabled();

  u8 pad0c[0x58 - 0xc];
  i32 active_filter_count; // 0x58
  u8 pad5c[0x134 - 0x5c];
};

struct NuMainFilter : NuMainFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  NUATTACH_s attachment; // 0x134
};

// FUNCTION: LEGOBATMAN 0x006f3b70
void NuMainFilter::initTextureResources(i32 width, i32 height) {
  if (g_unk0094c0bb)
    NuMainFilterGen::initTextureResources(width, height);
  attachment.Unk006e85e0(g_unk029dcc08, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x006f3bb0
void NuMainFilter::destroyTextureResources() {
  if (g_unk0094c0bb)
    NuMainFilterGen::destroyTextureResources();
  attachment.Unk006e8580();
}

struct NuMotionAccumFilterGen : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  nueffecttex_s *accumulation_texture; // 0x0c
};

struct NuMotionAccumFilter : NuMotionAccumFilterGen {
  virtual void initTextureResources(i32 width, i32 height);

  u8 pad10[0xac - 0x10];
  nueffecttex_s *texture; // 0xac
};

struct NuProcessColourFilterGen : NuPostFilterGen {
  NuProcessColourFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

struct NuProcessColourFilter : NuProcessColourFilterGen {
  NuProcessColourFilter();
  ~NuProcessColourFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

// FUNCTION: LEGOBATMAN 0x006f3c70
NuProcessColourFilter::NuProcessColourFilter() {}

// FUNCTION: LEGOBATMAN 0x006f3c90
NuProcessColourFilter::~NuProcessColourFilter() {}

// SYNTHETIC: LEGOBATMAN 0x006f3ca0 NuProcessColourFilter::`scalar deleting destructor'

struct NuSSAOFilterGen : NuPostFilterGen {
  NuSSAOFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

struct NuSSAOFilter : NuSSAOFilterGen {
  NuSSAOFilter();
  ~NuSSAOFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  u8 pad0c[0x14 - 0xc];
  i32 sample_count; // 0x14
  struct {
    f32 x, y, z, w;
  } samples[8]; // 0x18
};

// FUNCTION: LEGOBATMAN 0x006f3cc0
NuSSAOFilter::NuSSAOFilter() {
  sample_count = 8;
  for (i32 i = 0; i != sample_count; i++) {
    f32 angle = i * 0.7853982f;
    samples[i].x = cosf(angle);
    samples[i].y = sinf(angle);
    samples[i].w = samples[i].z = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006f3d50
NuSSAOFilter::~NuSSAOFilter() {}

// SYNTHETIC: LEGOBATMAN 0x006f3d60 NuSSAOFilter::`scalar deleting destructor'

#define D3DRS_FOGTABLEMODE 35

#define D3DRS_FOGENABLE 28

void PCDeviceSetRenderState(i32, u32);

extern i32 PCFogEnabled;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f54a0
void PCFogSetMode(i32 enable, i32 mode) {
  PCFogEnabled = enable != 0;
  PCDeviceSetRenderState(D3DRS_FOGENABLE, PCFogEnabled);
  if (enable) {
    if (mode == 1) {
      PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 1);
    } else {
      PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 3);
    }
  } else {
    PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006f7ab0
bool NuMainFilterGen::isEnabled() { return active_filter_count != 0; }

// FUNCTION: LEGOBATMAN 0x006f8210
void NuMotionAccumFilter::initTextureResources(i32 width, i32 height) {
  NuMotionAccumFilterGen::initTextureResources(width, height);
  texture = NuEffectTexCreate2D(width, height, 1, 1, 2);
}
