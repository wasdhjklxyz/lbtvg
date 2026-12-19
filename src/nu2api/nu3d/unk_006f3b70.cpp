// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp):
// NuEffectTexCreate2D (inlined into NuMotionAccumFilter::initTextureResources,
// so one TU), NuMainFilter's texture resources (RTTI vtable 0x8979e4, slots 3
// and 4), NuMotionAccumFilter (RTTI vtable 0x8982e4).

#include "../nucore/common.h"
#include "nu3d_types.h"
#include <math.h>
#include <xmemory>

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

struct Unk006f0bb0Item {
  char pad0[0x74];
  i32 f74;
  i32 f78;
  i32 f7c;
};
struct Unk006f0bb0Obj {
  char pad0[4];
  u32 count;
  Unk006f0bb0Item **items;
};
// GLOBAL: LEGOBATMAN 0x00b109bc
extern i32 *g_unk_00b109bc;

// FUNCTION: LEGOBATMAN 0x006f0bb0
i32 NuInitItemLinks(Unk006f0bb0Obj *obj) {
  u32 i;
  for (i = 0; i != obj->count; ++i) {
    obj->items[i]->f7c = g_unk_00b109bc[i];
    obj->items[i]->f74 = 0;
    obj->items[i]->f78 = 0;
  }
  return 1;
}

struct Unk006f0cd0Arr {
  i32 pad0;
  i32 count;
  u8 *data;
};
struct Unk006f0cd0Obj {
  char pad0[0x110];
  Unk006f0cd0Arr *arr;
};
i32 FUN_00731950(void *a, i32 b);

i32 FUN_00731760(void *a, i32 b);

// STUB: LEGOBATMAN 0x006f0c00
void FUN_006f0c00(Unk006f0cd0Obj *obj) {
  if (obj->arr != 0) {
    i32 i = 0;
    for (; i < obj->arr->count; i++) {
      u8 *e = i * 0x10 + obj->arr->data;
      u8 t = e[0];
      if (t == 0xb0) {
        i32 *p = *(i32 **)(e + 4);
        if (p[0] == 2 || p[0] == 4) {
          for (i32 j = 0; j != 3; j++) {
            p[2 + j] = FUN_00731760(obj, p[2 + j]);
          }
        }
        p[1] = FUN_00731760(obj, p[1]);
      } else if (t == 0xae || t == 0xaf) {
        i32 *q = *(i32 **)(e + 4);
        if (q != 0) {
          for (i32 j = 0; j < 3; j++) {
            q[j] = FUN_00731760(obj, q[j]);
          }
        }
      }
    }
  }
}

// STUB: LEGOBATMAN 0x006f0cd0
void Unk_006f0cd0(Unk006f0cd0Obj *obj) {
  if (obj->arr != 0) {
    for (i32 i = 0; i < obj->arr->count; i++) {
      u8 *e = i * 0x10 + obj->arr->data;
      if (e[0] == 0xb0) {
        i32 *p = *(i32 **)(e + 4);
        if (p[0] == 2 || p[0] == 4) {
          for (i32 j = 0; j != 3; j++) {
            p[2 + j] = FUN_00731950(obj, p[2 + j]);
          }
        }
        p[1] = FUN_00731950(obj, p[1]);
      } else if (e[0] == 0xae || e[0] == 0xaf) {
        i32 *q = *(i32 **)(e + 4);
        if (q) {
          for (i32 k = 0; k < 3; k++) {
            q[k] = FUN_00731950(obj, q[k]);
          }
        }
      }
    }
  }
}

struct Unk006f0da0Geom {
  char pad0[8];
  u16 vertex_count;
  char pad1[0x0e];
  u32 vertex_stride;
  u32 padg1c;
  void **index_buffer;
  void **vertex_buffer;
  u32 vertex_format;
  u32 *remap;
  void *dynamic_buffer;
};
struct Unk006f0da0Stream {
  char pad0[8];
  void *vertex_buffer;
};
struct Unk006f0da0Native {
  u16 vertex_buffer_count;
  char pad2[2];
  void **vertex_buffers;
  u16 index_buffer_count;
  char pad6[2];
  void **index_buffers;
  Unk006f0da0Geom **geometries;
  u32 geometry_count;
  Unk006f0da0Stream **streams;
  u32 stream_count;
};
struct Unk006f0da0Scene {
  char pad0[0xc];
  void **materials;
  i32 material_count;
  char pad10[0x58];
  i32 max_portals;
  char pad70[0x160];
  Unk006f0da0Native *native;
};
// GLOBAL: LEGOBATMAN 0x00b109a8
extern u16 g_unkb109a8;
// GLOBAL: LEGOBATMAN 0x00b109ac
extern void **g_unkb109ac;
// GLOBAL: LEGOBATMAN 0x00b109b0
extern u16 g_unkb109b0;
// GLOBAL: LEGOBATMAN 0x00b109b4
extern void **g_unkb109b4;
struct Unk6f0f50Arg;
extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
// GLOBAL: LEGOBATMAN 0x029dcde8
extern Unk6f0f50Arg *g_unk029dcde8[100];
void FUN_00727b40(void *mtl);
void FUN_00718560(void *scene, i32 depth);

// STUB: LEGOBATMAN 0x006f0da0
void FUN_006f0da0(Unk006f0da0Scene *scene) {
  Unk006f0da0Native *native = scene->native;
  u8 dynamic = 0;
  for (u32 i = 0; i != native->geometry_count; ++i) {
    Unk006f0da0Geom *geometry = native->geometries[i];
    geometry->index_buffer = (void **)g_unkb109b4[(u32)geometry->index_buffer];
    geometry->vertex_buffer =
        (void **)g_unkb109ac[(u32)geometry->vertex_buffer];
    if (geometry->vertex_format != 0) {
      if ((geometry->vertex_format & 0xf000) != 0) {
        u32 k = 0;
        if ((geometry->vertex_format & 0xfff) != 0) {
          do {
            u32 *slot = &geometry->remap[k];
            if (*slot != 0xffffffff) {
              *slot = (u32)g_unkb109ac[*slot];
            } else {
              *slot = 0;
            }
            ++k;
          } while (k != (geometry->vertex_format & 0xfff));
        }
      } else if (geometry->vertex_format != 0) {
        dynamic = 1;
        BeginUnk009d58f4Section();
        PCDeviceCreateVertexBuffer(geometry->vertex_stride *
                                       geometry->vertex_count,
                                   0x208, 0, 0, &geometry->dynamic_buffer);
        EndUnk009d58f4Section();
      }
    }
  }
  if (dynamic != 0) {
    i32 r = 0;
    do {
      if (g_unk029dcde8[r] == 0) {
        g_unk029dcde8[r] = (Unk6f0f50Arg *)scene;
        break;
      }
      ++r;
    } while (r != 100);
  }
  for (u32 i = 0; i != (native->stream_count & ~0x80u); ++i) {
    Unk006f0da0Stream *stream = native->streams[i];
    stream->vertex_buffer = g_unkb109ac[(u32)stream->vertex_buffer];
  }
  native->vertex_buffer_count = g_unkb109a8;
  native->index_buffer_count = g_unkb109b0;
  memcpy(native->vertex_buffers, g_unkb109ac, g_unkb109a8 * 4);
  memcpy(native->index_buffers, g_unkb109b4, g_unkb109b0 * 4);
  for (i32 m = 0; m < scene->material_count; ++m) {
    FUN_00727b40(scene->materials[m]);
  }
  FUN_00718560(scene, scene->max_portals);
}

struct Unk6f0f50Sub {
  u16 count0;
  u8 pad2[2];
  void **tex0;
  u16 count1;
  u8 pad6[2];
  void **tex1;
  struct Unk6f0f50Item **items;
  u32 item_count;
};
struct Unk6f0f50Cnt {
  i32 a;
  i32 b;
};
struct Unk6f0f50Item {
  u8 pad0[0x28];
  u32 flags;
  u8 pad2c[4];
  struct Unk6f0f50Com {
    struct Vt {
      void *p0, *p1;
      u32(__stdcall *Release)(Unk6f0f50Com *);
    } *vtbl;
  } *com;
};
struct Unk6f0f50Arg {
  u8 pad0[4];
  i32 count;
  u8 **textures;
  u8 **p0c;
  i32 count10;
  u8 pad14[0x1d0 - 0x14];
  Unk6f0f50Sub *sub;
};
extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);
extern "C" void PCDeviceReleaseTexture(void *texture);
char *Unk_006930b0(u32 index);
// GLOBAL: LEGOBATMAN 0x029dcde8
extern Unk6f0f50Arg *g_unk029dcde8[100];

// FUNCTION: LEGOBATMAN 0x006f0f50
void FUN_006f0f50(Unk6f0f50Arg *arg) {
  Unk6f0f50Sub *sub = arg->sub;
  u32 i;
  for (i = 0; i != sub->count0; i++) {
    BeginUnk009d58f4Section();
    PCDeviceReleaseTexture(&sub->tex0[i]);
    EndUnk009d58f4Section();
  }
  for (i = 0; i != sub->count1; i++) {
    BeginUnk009d58f4Section();
    PCDeviceReleaseTexture(&sub->tex1[i]);
    EndUnk009d58f4Section();
  }
  for (i = 0; i != (u32)arg->count; i++) {
    BeginUnk009d58f4Section();
    PCDeviceReleaseTexture((void **)(arg->textures[i] + 0x7c));
    EndUnk009d58f4Section();
  }
  u32 j;
  bool any = false;
  for (j = 0; j != sub->item_count; j++) {
    Unk6f0f50Item *it = sub->items[j];
    if (it->flags != 0 && (it->flags & 0xf000) == 0) {
      any = true;
      BeginUnk009d58f4Section();
      it->com->vtbl->Release(it->com);
      EndUnk009d58f4Section();
    }
  }
  if (any) {
    for (i32 k = 0; k != 100; k++) {
      if (g_unk029dcde8[k] == arg) {
        g_unk029dcde8[k] = 0;
        break;
      }
    }
  }
  char *base = (char *)*arg->p0c;
  for (i32 n = 0; n < arg->count10; n++) {
    u16 *q = (u16 *)(base + 0x1f4 + n * 0x2c4);
    for (i32 m = 2; m != 0; m--) {
      u16 v = *q;
      if ((i16)v > 0) {
        Unk6f0f50Cnt *c = (Unk6f0f50Cnt *)Unk_006930b0((i16)v);
        c->b--;
      }
      q++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f10b0
void Unk_006f10b0(void) {}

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

struct Unk006f10f0Vtbl;
struct Unk006f10f0Buf {
  Unk006f10f0Vtbl *vt;
};
struct Unk006f10f0Vtbl {
  void *s0;
  void *s1;
  void(__stdcall *release)(Unk006f10f0Buf *);
};
struct Unk006f10f0Geom {
  char pad0[8];
  u16 vertex_count;
  char pad1[0x0e];
  u32 vertex_stride;
  char pad2[0x0c];
  u32 vertex_format;
  char pad3[4];
  Unk006f10f0Buf *buf;
};
struct Unk006f10f0Native {
  char pad0[0x10];
  Unk006f10f0Geom **geometries;
  u32 geometry_count;
};
struct Unk006f10f0Scene {
  char pad0[0x1d0];
  Unk006f10f0Native *native_scene;
};
void BeginUnk009d58f4Section(void);
void EndUnk009d58f4Section(void);
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);

// FUNCTION: LEGOBATMAN 0x006f10f0
void NuGScnReleaseDynamicBuffers(void) {
  i32 i;
  u32 j;
  for (i = 0; i != 100; ++i) {
    Unk006f10f0Scene *scene = (Unk006f10f0Scene *)PCRegisteredNativeScenes[i];
    if (scene != 0) {
      Unk006f10f0Native *native = scene->native_scene;
      for (j = 0; j != native->geometry_count; ++j) {
        Unk006f10f0Geom *geometry = native->geometries[j];
        if (geometry->vertex_format != 0 &&
            (geometry->vertex_format & 0xf000) == 0) {
          BeginUnk009d58f4Section();
          geometry->buf->vt->release(geometry->buf);
          EndUnk009d58f4Section();
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f1160
void NuGScnRestoreDynamicBuffers(void) {
  i32 i;
  u32 j;
  for (i = 0; i != 100; ++i) {
    Unk006f10f0Scene *scene = (Unk006f10f0Scene *)PCRegisteredNativeScenes[i];
    if (scene != 0) {
      Unk006f10f0Native *native = scene->native_scene;
      for (j = 0; j != native->geometry_count; ++j) {
        Unk006f10f0Geom *geometry = native->geometries[j];
        if (geometry->vertex_format != 0 &&
            (geometry->vertex_format & 0xf000) == 0) {
          BeginUnk009d58f4Section();
          PCDeviceCreateVertexBuffer(geometry->vertex_stride *
                                         geometry->vertex_count,
                                     0x208, 0, 0, (void **)&geometry->buf);
          EndUnk009d58f4Section();
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f11e0
void Unk_006f11e0(void) {}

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

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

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

extern void (**CurrentItemTable)(void *);
void NuDisplayListExecute(void *item, void (**handlers)(void *));

void FUN_006eb8c0(void);
void FUN_00732a40(int a, int b);
void FUN_00733f50(void);
void FUN_007216d0(void);
i32 NuThreadCreateCriticalSection(void);
// GLOBAL: LEGOBATMAN 0x029f4018
extern int g_unk029f4018;
// GLOBAL: LEGOBATMAN 0x029f44c0
extern int g_unk029f44c0;
// GLOBAL: LEGOBATMAN 0x029f452c
extern int g_unk029f452c;
// GLOBAL: LEGOBATMAN 0x029f45f8
extern int g_unk029f45f8;
// GLOBAL: LEGOBATMAN 0x029f44e0
extern void *g_unk029f44e0;
// GLOBAL: LEGOBATMAN 0x029f4514
extern char g_unk029f4514[];
// GLOBAL: LEGOBATMAN 0x029dcac4
extern int g_unk029dcac4;
// GLOBAL: LEGOBATMAN 0x029f4490
extern unsigned int g_unk029f4490;
// GLOBAL: LEGOBATMAN 0x029f4498
extern int g_unk029f4498;
struct Unk006f16d0Cursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern Unk006f16d0Cursor *g_unk029f3d18;
// GLOBAL: LEGOBATMAN 0x029ee87c
extern int g_unk029ee87c;
// GLOBAL: LEGOBATMAN 0x029f45f4
extern int g_unk029f45f4;
// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[];

// FUNCTION: LEGOBATMAN 0x006f1440
void FUN_006f1440(int a, int b) {
  FUN_006eb8c0();
  g_unk029f4018 = 0;
  g_unk029f44c0 = 0;
  g_unk029f452c = 0;
  g_unk029f45f8 = 0;
  g_unk029f44e0 = g_unk029f4514;
  FUN_00732a40(a, b);
  g_unk029f4490 |= 0x10;
  g_unk029f4498 = 0;
  g_unk029f3d18 = (Unk006f16d0Cursor *)g_unk00b05ffc;
  g_unk029ee87c = g_unk029dcac4;
  FUN_00733f50();
  FUN_007216d0();
  g_unk029f45f4 = NuThreadCreateCriticalSection();
}

// FUNCTION: LEGOBATMAN 0x006f14c0
void NuDisplayListDrawItems(void *items) {
  NuDisplayListExecute(items, CurrentItemTable);
}

// FUNCTION: LEGOBATMAN 0x006f15e0
void NuDisplayListAddCmd87(void *state) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x87;
  *(u32 *)(ptr + 4) = 0;
  ptr[1] = 0;
}

// FUNCTION: LEGOBATMAN 0x006f15f0
void NuDisplayListAddCmd87b(void *state) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x87;
  *(u32 *)(ptr + 4) = 0;
  ptr[1] = 0;
}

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

struct Unk006f1650List {
  u8 pad0[0x14];
  Unk006f16d0Cmd *mtl_last; // 0x14
  u8 *dynamic_geometry;     // 0x18
};

// FUNCTION: LEGOBATMAN 0x006f1620
void NuDisplayListAddCmd87c(void *state) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x87;
  *(u32 *)(ptr + 4) = 0;
  ptr[1] = 0;
}

// FUNCTION: LEGOBATMAN 0x006f1630
void NuDisplayListAddCmd87d(void *state) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x87;
  *(u32 *)(ptr + 4) = 0;
  ptr[1] = 0;
}

// FUNCTION: LEGOBATMAN 0x006f1640
void Unk_006f1640(void) {}

// FUNCTION: LEGOBATMAN 0x006f1650
Unk006f16d0Cursor *NuDisplayListLinkItem(Unk006f1650List *list, u8 type,
                                         void *target) {
  Unk006f16d0Cursor *cursor;
  g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 0xf) & ~0xfU);
  cursor = g_unk029f3d18;
  list->mtl_last->next = cursor->p;
  cursor->p[0] = type;
  cursor->p[1] = 3;
  if (target != 0) {
    *(void **)(cursor->p + 4) = target;
  } else {
    *(u8 **)(cursor->p + 4) = cursor->p + 0x20;
  }
  cursor->p[0x10] = 0x8d;
  cursor->p[0x11] = 1;
  *(u8 **)(cursor->p + 0x14) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)(cursor->p + 0x10);
  cursor->p += 0x20;
  return target != 0 ? 0 : cursor;
}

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

struct DLMtx {
  f32 m[16];
};
struct DLVec {
  f32 x, y, z;
};
struct DLVari {
  DLMtx *p;
};
DLMtx *NuCameraGetScissorMtx(void);
DLMtx *NuCameraGetViewportMtx(void);
void NuMtxSetScale(DLMtx *m, DLVec *s);
void NuMtxSetTranslation(DLMtx *m, DLVec *v);
// The original's 0x6e4320 (annotated in pc/nutex_pc.cpp, where its address
// lies): a static of the TU this caller came from, so it takes its arguments
// in ecx/eax. A second copy here gives the call below that convention.
static void PCSpecialTransposeMatrix(DLMtx *out, DLMtx *matrix) {
  f32 saved;
  out->m[0] = matrix->m[0];
  saved = matrix->m[1];
  out->m[1] = matrix->m[4];
  out->m[4] = saved;
  saved = matrix->m[2];
  out->m[2] = matrix->m[8];
  out->m[8] = saved;
  saved = matrix->m[3];
  out->m[3] = matrix->m[12];
  out->m[12] = saved;
  out->m[5] = matrix->m[5];
  saved = matrix->m[6];
  out->m[6] = matrix->m[9];
  out->m[9] = saved;
  saved = matrix->m[7];
  out->m[7] = matrix->m[13];
  out->m[13] = saved;
  out->m[10] = matrix->m[10];
  saved = matrix->m[11];
  out->m[11] = matrix->m[14];
  out->m[14] = saved;
  out->m[15] = matrix->m[15];
}
// GLOBAL: LEGOBATMAN 0x009a1a24
extern f32 g_unk009a1a18, g_unk009a1a1c, g_unk009a1a20, g_unk009a1a24;
// GLOBAL: LEGOBATMAN 0x029de388
extern DLMtx g_unk029de348, g_unk029de388;

// FUNCTION: LEGOBATMAN 0x006f1720
void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix,
                                       void *material, void *geometry,
                                       void *existing) {
  DLVec translation;
  DLVec scale;
  DLMtx *result;
  NuCameraGetScissorMtx();
  NuCameraGetViewportMtx();
  scale.z = 1.0f;
  translation.z = translation.y = translation.x = 0.0f;
  scale.x = g_unk009a1a18;
  scale.y = g_unk009a1a1c;
  NuMtxSetScale(&g_unk029de388, &scale);
  translation.x = g_unk009a1a20;
  translation.y = g_unk009a1a24;
  NuMtxSetTranslation(&g_unk029de348, &translation);
  buffer->p = (DLMtx *)(((u32)buffer->p + 3) & ~3u);
  result = buffer->p;
  PCSpecialTransposeMatrix(result, matrix);
  buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
  return result;
}

union SkinCursor {
  u32 addr;
  i32 *i32_ptr;
  NUMTX *mtx_ptr;
};
struct SkinGeometry { // 0x38
  u8 pad0[8];
  u16 vertex_stride;            // 0x08
  u8 joint_indices[0x14 - 0xa]; // 0x0a
  u32 base_vertex;              // 0x14
  u32 vertex_count;             // 0x18
  u8 pad1c[0x24 - 0x1c];
  void *vertex_buffer;  // 0x24
  u32 morph_count;      // 0x28
  NUVEC **morph_deltas; // 0x2c
  u8 pad30[4];
  u8 *dynamic_vertices; // 0x34
};
struct SkinWeights {
  u8 pad0[8];
  f32 weights[1]; // 0x08
};
struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);
void NuMemCpy(void *destination, const void *source, u32 count);

// STUB: LEGOBATMAN 0x006f18c0
void *FUN_006f18c0(SkinCursor *buffer, NUMTX *skin, SkinWeights *weights,
                   SkinGeometry *geometry, void **render_geometry,
                   void *unused) {
  i32 *matrix_count;
  u32 vertex;
  u32 morph;
  u8 *destination;
  void *locked;
  SkinGeometry *copy;
  i32 i;
  if (weights != 0 && geometry->morph_count != 0) {
    *render_geometry = (void *)((buffer->addr + 31) & ~31u);
    buffer->addr = ((buffer->addr + 31) & ~31u) + sizeof(*copy);
    copy = (SkinGeometry *)*render_geometry;
    *copy = *geometry;
    locked = 0;
    BeginUnk009d58f4Section();
    FUN_005314f0(geometry->base_vertex * geometry->vertex_stride,
                 geometry->vertex_count * geometry->vertex_stride, (i32)&locked,
                 0x10, (Unk_VtObj2 *)geometry->vertex_buffer);
    EndUnk009d58f4Section();
    copy->dynamic_vertices = (u8 *)((buffer->addr + 31) & ~31u);
    buffer->addr = (buffer->addr + 31) & ~31u;
    buffer->addr += geometry->vertex_stride * geometry->vertex_count;
    destination = copy->dynamic_vertices;
    NuMemCpy(destination, locked,
             geometry->vertex_stride * geometry->vertex_count);
    for (vertex = 0; vertex != geometry->vertex_count; ++vertex) {
      for (morph = 0; morph != geometry->morph_count; ++morph) {
        f32 weight = weights->weights[morph];
        if (geometry->morph_deltas[morph] != 0 && weight != 0.0f) {
          ((NUVEC *)destination)->x +=
              geometry->morph_deltas[morph][vertex].x * weight;
          ((NUVEC *)destination)->y +=
              geometry->morph_deltas[morph][vertex].y * weight;
          ((NUVEC *)destination)->z +=
              geometry->morph_deltas[morph][vertex].z * weight;
        }
      }
      locked = (u8 *)locked + geometry->vertex_stride;
      destination += geometry->vertex_stride;
    }
    BeginUnk009d58f4Section();
    FUN_00531520((Unk_VtObj *)geometry->vertex_buffer);
    EndUnk009d58f4Section();
  } else {
    geometry->dynamic_vertices = 0;
    *render_geometry = geometry;
  }
  matrix_count = buffer->i32_ptr;
  buffer->addr += sizeof(*matrix_count);
  *matrix_count = 0;
  for (i = 0; geometry->joint_indices[i] != 255 && i < 8; ++i) {
    *buffer->mtx_ptr = skin[geometry->joint_indices[i]];
    buffer->addr += sizeof(NUMTX);
    ++*matrix_count;
  }
  return matrix_count;
}

f32 NuVecMagSqr(DLVec *v);
extern "C" f32 NuFsqrt(f32 f);
void NuMtxTranspose(DLMtx *m, DLMtx *m0);
void FUN_00730730(f32 *m, DLVec *dir);

// FUNCTION: LEGOBATMAN 0x006f17b0
DLMtx *FUN_006f17b0(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag) {
  DLVec dir;
  DLMtx *result;
  f64 sum;
  buffer->p = (DLMtx *)(((u32)buffer->p + 3) & ~3u);
  result = buffer->p;
  *result = *matrix;
  sum = NuVecMagSqr((DLVec *)((u8 *)buffer->p + 0x10));
  sum = NuVecMagSqr((DLVec *)buffer->p) + sum;
  sum = NuVecMagSqr((DLVec *)((u8 *)buffer->p + 0x20)) + sum;
  f32 radius = NuFsqrt((f32)(sum * 0.3333333432674408));
  buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
  *(f32 *)buffer->p = radius;
  buffer->p = (DLMtx *)((u8 *)buffer->p + 4);
  if (*flag == 0) {
    dir.x = dir.y = dir.z = 0.0f;
    NuMtxTranspose(buffer->p, NuCameraGetViewportMtx());
    ((f32 *)buffer->p)[3] = ((f32 *)buffer->p)[7] = ((f32 *)buffer->p)[0xb] =
        0.0f;
    buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
    return result;
  }
  DLMtx *next = buffer->p;
  dir.x = ((f32 *)matrix)[4];
  dir.y = ((f32 *)matrix)[5];
  dir.z = ((f32 *)matrix)[6];
  buffer->p = (DLMtx *)((u8 *)next + 0x40);
  FUN_00730730((f32 *)next, &dir);
  return result;
}

// FUNCTION: LEGOBATMAN 0x006f18b0
i32 Unk_006f18b0(i32 a, i32 b) { return b; }

// FUNCTION: LEGOBATMAN 0x006f1af0
void Unk_006f1af0(void) {}

// FUNCTION: LEGOBATMAN 0x006f1b00
void Unk_006f1b00(void) {}

// FUNCTION: LEGOBATMAN 0x006f1b10
i32 Unk_006f1b10(i32 a, i32 b) { return b; }

// FUNCTION: LEGOBATMAN 0x006f1b20
void NuDisplaySceneAddPS(NuDisplayScene *scene) {
  for (i32 i = 0; i < scene->count; i++) {
    NuDisplaySceneEntry *e = &scene->ent[i];
    if (e->cmd == 0x82) {
      e->cmd = 0x82;
    }
  }
}

struct Unk006f1c80Inner {
  char pad0[0x3c];
  f32 value;
};
struct Unk006f1c80Obj {
  char pad0[4];
  Unk006f1c80Inner *inner;
};

// FUNCTION: LEGOBATMAN 0x006f1b50
void Unk_006f1b50(void) {}

extern void (*PCDisplayItemHandlerPrefix[])(void *);
extern void (*PCDisplayShadowItemHandlers[])(void *);

struct Unk006f1b70Obj {
  char pad0[0x7c];
  u32 **p7c;
};

// FUNCTION: LEGOBATMAN 0x006f1b70
i32 Unk006f1b70(Unk006f1b70Obj *a, Unk006f1b70Obj *b, u32 *cursor, u32 limit) {
  if (a->p7c) {
    b->p7c = (u32 **)((*cursor + 3) & ~3);
  }
  u32 end = ((*cursor + 3) & ~3) + 4;
  *cursor = end;
  if (end > limit) {
    return 0;
  }
  if (b->p7c) {
    *b->p7c = *a->p7c;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006f1c50
void PostShadowSelectHandlers(i32 mode) {
  switch (mode) {
  case 0:
    CurrentItemTable = PCDisplayItemHandlerPrefix;
    break;
  case 1:
    CurrentItemTable = PCDisplayShadowItemHandlers;
    break;
  default:
    Unk006e40d0();
    break;
  }
}

static inline f32 Unk006f1c80Clamp(f32 x, f32 lo, f32 hi) {
  if (x < lo) {
    return lo;
  }
  if (x > hi) {
    return hi;
  }
  return x;
}

// FUNCTION: LEGOBATMAN 0x006f1c80
void NuSetInnerClamped(Unk006f1c80Obj *obj, i32, f32 v) {
  Unk006f1c80Inner *in = obj->inner;
  if (in != 0) {
    in->value = Unk006f1c80Clamp(v, 0.0f, 1.0f);
  }
}

struct Unk006f1cd0Inner {
  char pad[0x38];
  f32 f38;
};
struct Unk006f1cd0Obj {
  i32 f0;
  Unk006f1cd0Inner *inner;
};

// FUNCTION: LEGOBATMAN 0x006f1cd0
void Unk_006f1cd0(Unk006f1cd0Obj *obj, i32 b, i32 c) {
  Unk006f1cd0Inner *p = obj->inner;
  if (p != 0) {
    p->f38 = (f32)(c + 1);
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

#include "nucamera.h"

extern NUCAMERA global_camera;

struct Unk6f1e80Vp {
  char pad[0x80];
};
// GLOBAL: LEGOBATMAN 0x009a6f50
extern Unk6f1e80Vp g_unk009a6f50;
// GLOBAL: LEGOBATMAN 0x009a7010
extern NUMTX g_unk009a7010;
// GLOBAL: LEGOBATMAN 0x009a7050
extern NUMTX g_unk009a7050;
void FUN_0072ffc0(i32 a, i32 b);
void FUN_0071a710(Unk6f1e80Vp *out);
void FUN_00692930(NUMTX *dst, NUMTX *a, Unk6f1e80Vp *b);

// FUNCTION: LEGOBATMAN 0x006f1e80
void FUN_006f1e80(i32 a) {
  FUN_0072ffc0(a, 0);
  FUN_0071a710(&g_unk009a6f50);
  FUN_00692930(&g_unk009a7050, &g_unk009a6fd0, &g_unk009a6f50);
  g_unk009a7010 = g_unk009a7050;
}

struct Unk6f1ed0Cam {
  NUMTX mtx;
  f32 f40;
  f32 pad44;
  f32 f48;
  f32 f4c;
  f32 f50;
  f32 pad54[2];
  f32 f5c;
  f32 pad60[3];
};
void FUN_0072ffc0(Unk6f1ed0Cam *a, i32 b);
extern "C" void PCDeviceSetTransform(i32 state, const void *matrix);
// GLOBAL: LEGOBATMAN 0x009a6f10
extern NUMTX g_unk009a6f10;

// FUNCTION: LEGOBATMAN 0x006f1ed0
void FUN_006f1ed0(NUMTX *m, f32 a, f32 b, f32 c, f32 d, f32 e) {
  Unk6f1ed0Cam cam;
  cam.mtx = *m;
  cam.f40 = a;
  cam.f48 = b;
  cam.f4c = c;
  cam.f50 = d;
  cam.f5c = e;
  FUN_0072ffc0(&cam, 0);
  FUN_0071a710(&g_unk009a6f50);
  FUN_00692930(&g_unk009a7050, &g_unk009a6fd0, &g_unk009a6f50);
  g_unk009a7010 = g_unk009a7050;
  PCDeviceSetTransform(2, &g_unk009a6ed0);
  PCDeviceSetTransform(3, &g_unk009a6f10);
}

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

void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX NuMtxSetIdentityTemplate;

struct NUVEC4BLOCK {
  f32 x[4];
  f32 y[4];
  f32 z[4];
};

// GLOBAL: LEGOBATMAN 0x009a2008
extern i32 PCClipExtentsEnabled;
// GLOBAL: LEGOBATMAN 0x009d6c68
extern i32 PCClipUseSSE;
// GLOBAL: LEGOBATMAN 0x009a2020
extern u32 ClipOutcodeMask32[4];
// GLOBAL: LEGOBATMAN 0x009a2030
extern u32 ClipOutcodeMask16[4];
// GLOBAL: LEGOBATMAN 0x009a2040
extern u32 ClipOutcodeMask1[4];
// GLOBAL: LEGOBATMAN 0x009a2050
extern u32 ClipOutcodeMask2[4];
// GLOBAL: LEGOBATMAN 0x009a2060
extern u32 ClipOutcodeMask8[4];
// GLOBAL: LEGOBATMAN 0x009a2070
extern u32 ClipOutcodeMask4[4];
// GLOBAL: LEGOBATMAN 0x009a2080
extern f32 ClipOutcodeMinusOne[4];
// GLOBAL: LEGOBATMAN 0x009a20a0
extern f32 ClipFarLimits[4];
// GLOBAL: LEGOBATMAN 0x029e640c
extern f32 zx;
// GLOBAL: LEGOBATMAN 0x029f3414
extern f32 zy;
// GLOBAL: LEGOBATMAN 0x02995e00
extern NUMTX clip_test_mtx;
// GLOBAL: LEGOBATMAN 0x029dcf80
extern NUVEC4BLOCK ClipCornerBlocks[2];
// GLOBAL: LEGOBATMAN 0x029dd000
extern NUVEC4BLOCK ClipTransformedBlocks[2];
// GLOBAL: LEGOBATMAN 0x00b06000
extern u32 clip_outcode_workspace_prefix[8];

// STUB: LEGOBATMAN 0x006f20c0
void NuVecMtxTransformBlock(NUVEC *out, NUVEC *vectors, NUMTX *matrix,
                            i32 count) {
  i32 index;

  for (index = 0; index < count; ++index) {
    out->x = vectors->x * matrix->m00 + vectors->y * matrix->m10 +
             vectors->z * matrix->m20 + matrix->m30;
    out->y = vectors->x * matrix->m01 + vectors->y * matrix->m11 +
             vectors->z * matrix->m21 + matrix->m31;
    out->z = vectors->x * matrix->m02 + vectors->y * matrix->m12 +
             vectors->z * matrix->m22 + matrix->m32;
    out++;
    vectors++;
  }
}

// 0x006f22c0 is hand-written SSE assembly (explicit push/pop of esi, edi, ebx,
// ecx, edx around a movaps loop): it cannot live in src/ (no inline asm).
void PCVecMtxTransformClipBlocks(NUVEC4BLOCK *destination, NUVEC4BLOCK *source,
                                 NUMTX *matrix, i32 count, u32 *outcodes);

#define CLIP_CODE(code, v, far_clip)                                           \
  {                                                                            \
    if ((v).z < global_camera.near_clip)                                       \
      (code) |= 0x20;                                                          \
    if ((v).z > (far_clip))                                                    \
      (code) |= 0x10;                                                          \
    if ((v).x < -(v).z * zx)                                                   \
      (code) |= 1;                                                             \
    if ((v).x > (v).z * zx)                                                    \
      (code) |= 2;                                                             \
    if ((v).y < -(v).z * zy)                                                   \
      (code) |= 8;                                                             \
    if ((v).y > (v).z * zy)                                                    \
      (code) |= 4;                                                             \
  }

// STUB: LEGOBATMAN 0x006f2490
i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip,
                            i32 clip_screen) {
  NUVEC corners[8];
  NUVEC transformed[8];
  u8 codes[8];
  i32 i;

  if (PCClipExtentsEnabled == 0) {
    return 1;
  }
  if (clip_screen != 0) {
    Unk006e40d0();
    for (;;) {
    }
  }
  if (far_clip == 0.0f) {
    far_clip = global_camera.far_clip_override != 0.0f
                   ? global_camera.far_clip_override
                   : global_camera.far_clip;
  }
  if (world == 0 || world == &NuMtxSetIdentityTemplate) {
    clip_test_mtx = g_unk009a6ed0;
  } else {
    NuMtxMul(&clip_test_mtx, world, &g_unk009a6ed0);
  }

  ClipFarLimits[3] = far_clip;
  ClipFarLimits[2] = far_clip;
  ClipFarLimits[1] = far_clip;
  ClipFarLimits[0] = far_clip;
  if (PCClipUseSSE == 0) {
    corners[0].x = min->x;
    corners[0].y = min->y;
    corners[0].z = min->z;
    corners[1].x = max->x;
    corners[1].y = max->y;
    corners[1].z = max->z;
    corners[2].x = min->x;
    corners[2].y = min->y;
    corners[2].z = max->z;
    corners[3].x = max->x;
    corners[3].y = max->y;
    corners[3].z = min->z;
    corners[4].x = min->x;
    corners[4].y = max->y;
    corners[4].z = min->z;
    corners[5].x = min->x;
    corners[5].y = max->y;
    corners[5].z = max->z;
    corners[6].x = max->x;
    corners[6].y = min->y;
    corners[6].z = min->z;
    corners[7].x = max->x;
    corners[7].y = min->y;
    corners[7].z = max->z;
    NuVecMtxTransformBlock(transformed, corners, &clip_test_mtx, 8);
    memset(codes, 0, sizeof(codes));
    for (i = 0; i < 8; i += 4) {
      CLIP_CODE(codes[i], transformed[i], far_clip);
      CLIP_CODE(codes[i + 1], transformed[i + 1], far_clip);
      CLIP_CODE(codes[i + 2], transformed[i + 2], far_clip);
      CLIP_CODE(codes[i + 3], transformed[i + 3], far_clip);
    }
    if ((codes[0] & codes[1] & codes[2] & codes[3] & codes[4] & codes[5] &
         codes[6] & codes[7]) != 0) {
      return 0;
    }
    return (codes[0] | codes[1] | codes[2] | codes[3] | codes[4] | codes[5] |
            codes[6] | codes[7]) != 0
               ? 2
               : 1;
  } else {
    u32 *outcode = clip_outcode_workspace_prefix;
    ClipCornerBlocks[0].x[0] = min->x;
    ClipCornerBlocks[0].y[0] = min->y;
    ClipCornerBlocks[0].z[0] = min->z;
    ClipCornerBlocks[0].x[1] = max->x;
    ClipCornerBlocks[0].y[1] = max->y;
    ClipCornerBlocks[0].z[1] = max->z;
    ClipCornerBlocks[0].x[2] = min->x;
    ClipCornerBlocks[0].y[2] = min->y;
    ClipCornerBlocks[0].z[2] = max->z;
    ClipCornerBlocks[0].x[3] = max->x;
    ClipCornerBlocks[0].y[3] = max->y;
    ClipCornerBlocks[0].z[3] = min->z;
    ClipCornerBlocks[1].x[0] = min->x;
    ClipCornerBlocks[1].y[0] = max->y;
    ClipCornerBlocks[1].z[0] = min->z;
    ClipCornerBlocks[1].x[1] = min->x;
    ClipCornerBlocks[1].y[1] = max->y;
    ClipCornerBlocks[1].z[1] = max->z;
    ClipCornerBlocks[1].x[2] = max->x;
    ClipCornerBlocks[1].y[2] = min->y;
    ClipCornerBlocks[1].z[2] = min->z;
    ClipCornerBlocks[1].x[3] = max->x;
    ClipCornerBlocks[1].y[3] = min->y;
    ClipCornerBlocks[1].z[3] = max->z;
    PCVecMtxTransformClipBlocks(ClipTransformedBlocks, ClipCornerBlocks,
                                &clip_test_mtx, 8, outcode);
    if ((clip_outcode_workspace_prefix[0] & clip_outcode_workspace_prefix[1] &
         clip_outcode_workspace_prefix[2] & clip_outcode_workspace_prefix[3] &
         clip_outcode_workspace_prefix[4] & clip_outcode_workspace_prefix[5] &
         clip_outcode_workspace_prefix[6] & clip_outcode_workspace_prefix[7]) !=
        0) {
      return 0;
    }
    return (clip_outcode_workspace_prefix[0] |
            clip_outcode_workspace_prefix[1] |
            clip_outcode_workspace_prefix[2] |
            clip_outcode_workspace_prefix[3] |
            clip_outcode_workspace_prefix[4] |
            clip_outcode_workspace_prefix[5] |
            clip_outcode_workspace_prefix[6] |
            clip_outcode_workspace_prefix[7]) != 0
               ? 2
               : 1;
  }
}

#include "../numath/nutrig_unk.h"
i32 FUN_0073c990(f32 v);
// GLOBAL: LEGOBATMAN 0x00851018
extern f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x029d1278
extern f32 g_unk029d1278;
// GLOBAL: LEGOBATMAN 0x00b0bab0
extern f32 g_unk00b0bab0;
// GLOBAL: LEGOBATMAN 0x00b0baf8
extern f32 g_unk00b0baf8;
// GLOBAL: LEGOBATMAN 0x00b1bf6c
extern f32 g_unk00b1bf6c;

// FUNCTION: LEGOBATMAN 0x006f2c30
void NuMtxSetPerspectiveUnk(f32 *m, f32 fov, f32 aspect, f32 n, f32 f) {
  fov = (f32)((f64)fov * g_unk00851018);
  i32 angle = (i32)((f64)fov * 10430.3779296875);
  fov = NuSinApprox(angle + 0x4000);
  fov = fov / NuSinApprox(angle);
  f = f / (f - n);
  f32 cot = fov;
  f32 q = f;
  memset(m, 0, 0x40);
  m[0] = cot * aspect;
  m[5] = cot;
  m[10] = q;
  m[11] = 1.0f;
  m[14] = -q * n;
  f32 *g = (f32 *)&g_unk009a6f10;
  g[0] *= g_unk029d1278;
  g[5] *= g_unk00b0bab0;
  g[8] = g_unk00b1bf6c;
  g[9] = g_unk00b0baf8;
}

// STUB: LEGOBATMAN 0x006f2d00
void NuMtxSetOrthoUnk(f32 *m, f32 a, f32 b, f32 n, f32 f) {
  f32 r = 1.0f / (f - n);
  f32 q = n;
  n = r;
  m[0] = (f32)(2.0 / a);
  m[4] = 0.0f;
  m[8] = 0.0f;
  m[12] = 0.0f;
  m[1] = 0.0f;
  m[5] = 2.0f / (a * b);
  m[9] = 0.0f;
  m[13] = 0.0f;
  m[2] = 0.0f;
  m[6] = 0.0f;
  m[10] = n;
  m[14] = -q * r;
  m[3] = 0.0f;
  m[7] = 0.0f;
  m[11] = 0.0f;
  m[15] = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2d80
i32 NuCameraClipTestExtentsDefault(NUVEC *min, NUVEC *max) {
  return NuCameraClipTestExtents(min, max, NuCameraGetClippingMtx(), 0.0f, 0);
}

NUHGOBJ_EVAL *NuGHGRead(char *, VARIPTR *, VARIPTR);

struct Unk006f2db0Obj {
  char pad[0x1f4];
  i32 f1f4;
  i32 pad1f8;
  i32 f1fc;
};

// FUNCTION: LEGOBATMAN 0x006f2db0
i32 Unk_006f2db0(Unk006f2db0Obj *obj) {
  if (obj->f1f4 >= 4) {
    return obj->f1fc != 0;
  }
  return 0;
}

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

extern "C" void __cdecl __invalid_parameter_noinfo(void);

struct Unk006f3160Cont {
  u32 pad0;
  u32 pad4;
  u32 end;
};
struct Unk006f3160Iter {
  Unk006f3160Cont *cont;
  u32 ptr;
  Unk006f3160Iter *Next();
  Unk006f3160Iter *Next2();
  Unk006f3160Iter *Next3();
};

struct Unk006f3060Iter {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

// FUNCTION: LEGOBATMAN 0x006f3060
void **Unk006f3060Iter::Deref() {
  if (container == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    __invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk006f30c0Iter {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

struct Unk006f3090Iter {
  void *container;
  void **ptr;
  bool Equal(const Unk006f3090Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f3090
bool Unk006f3090Iter::Equal(const Unk006f3090Iter &other) const {
  if (container == 0 || container != other.container) {
    __invalid_parameter_noinfo();
  }
  return ptr == other.ptr;
}

// FUNCTION: LEGOBATMAN 0x006f30c0
void **Unk006f30c0Iter::Deref() {
  if (container == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    __invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk006f30f0Iter {
  void *container;
  void **ptr;
  bool Equal(const Unk006f30f0Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f30f0
bool Unk006f30f0Iter::Equal(const Unk006f30f0Iter &other) const {
  if (container == 0 || container != other.container) {
    __invalid_parameter_noinfo();
  }
  return ptr == other.ptr;
}

// FUNCTION: LEGOBATMAN 0x006f3160
Unk006f3160Iter *Unk006f3160Iter::Next() {
  if (cont == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < cont->end)) {
    __invalid_parameter_noinfo();
  }
  ptr += 8;
  return this;
}

// FUNCTION: LEGOBATMAN 0x006f3190
Unk006f3160Iter *Unk006f3160Iter::Next2() {
  if (cont == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < cont->end)) {
    __invalid_parameter_noinfo();
  }
  ptr += 8;
  return this;
}

struct Elem8A {
  u32 a;
  u32 b;
};

struct Unk006f3200Iter {
  void *container;
  Elem8A *ptr;
  i32 Diff(const Unk006f3200Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f3200
i32 Unk006f3200Iter::Diff(const Unk006f3200Iter &other) const {
  if (container == 0 || container != other.container) {
    __invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct Elem8B {
  u32 a;
  u32 b;
};

struct Unk006f3230Iter {
  void *container;
  Elem8B *ptr;
  i32 Diff(const Unk006f3230Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f3230
i32 Unk006f3230Iter::Diff(const Unk006f3230Iter &other) const {
  if (container == 0 || container != other.container) {
    __invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct PairIterAdd {
  struct Elem8 {
    u32 a, b;
  };
  struct View {
    char pad0[4];
    Elem8 *begin;
    Elem8 *end;
  } *container;
  Elem8 *ptr;
  PairIterAdd &Add(i32 n);
};

// FUNCTION: LEGOBATMAN 0x006f3260
PairIterAdd &PairIterAdd::Add(i32 n) {
  if (container == 0) {
    __invalid_parameter_noinfo();
  }
  Elem8 *p = ptr + n;
  if (p > container->end || p < container->begin) {
    __invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

struct PairIterAdd2 {
  struct Elem8 {
    u32 a, b;
  };
  struct View {
    char pad0[4];
    Elem8 *begin;
    Elem8 *end;
  } *container;
  Elem8 *ptr;
  PairIterAdd2 &Add(i32 n);
};

// FUNCTION: LEGOBATMAN 0x006f32a0
PairIterAdd2 &PairIterAdd2::Add(i32 n) {
  if (container == 0) {
    __invalid_parameter_noinfo();
  }
  Elem8 *p = ptr + n;
  if (p > container->end || p < container->begin) {
    __invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

struct POST_VERTEX_SHADER_CACHE_ENTRY {
  u32 f0;
  u32 f4;
};
struct Unk006f33b0Entry {
  u32 f0;
  u32 f4;
};

// FUNCTION: LEGOBATMAN 0x006f3350
template POST_VERTEX_SHADER_CACHE_ENTRY *
std::_Allocate<POST_VERTEX_SHADER_CACHE_ENTRY>(
    unsigned int, POST_VERTEX_SHADER_CACHE_ENTRY *);

// FUNCTION: LEGOBATMAN 0x006f33b0
template Unk006f33b0Entry *std::_Allocate<Unk006f33b0Entry>(unsigned int,
                                                            Unk006f33b0Entry *);

struct Unk6e4dd0Tex;
extern void FUN_006e4dd0(Unk6e4dd0Tex *t);
// FUNCTION: LEGOBATMAN 0x006f3720
void FUN_006f3720(void) {
  memset(g_unk00b10ad8, 0, 0x700);
  for (int i = 0; i != 32; i++) {
    g_unk0299656c[i] = 0;
    FUN_006e4dd0((Unk6e4dd0Tex *)&g_unk00b10ad8[i]);
  }
}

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
struct PC_EFFECT_SURFACE {
  i32 f0;
  u8 f4;
  char pad5[3];
  i32 f8;
  i16 fc;
  char pad0e[2];
  i32 f10;
  i16 f14;
  i16 f16;
  i16 registry_index;
  char pad1a[6];
  PC_EFFECT_SURFACE();
  ~PC_EFFECT_SURFACE();
  void Reset();
};

struct NUATTACH_s : PC_EFFECT_SURFACE {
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
  NuMainFilterGen();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual bool isEnabled();

  u8 pad0c[0x58 - 0xc];
  i32 active_filter_count; // 0x58
  u8 pad5c[0x70 - 0x5c];
  f32 program_scale; // 0x70
  u8 pad74[0x134 - 0x74];
};

struct NuMainFilter : NuMainFilterGen {
  NuMainFilter();
  ~NuMainFilter();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  NUATTACH_s attachment; // 0x134
};

struct StageTexView {
  void *resource;
  char pad[0x1c];
  u32 flags;
};
extern i32 PCDeviceSamplerInvalidation[16][2];
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

struct Unk006f3890Tex {
  char pad0[0x80];
  void *f80;
  char pad84[0x90 - 0x84];
};
// GLOBAL: LEGOBATMAN 0x029dd080
extern Unk006f3890Tex g_Unk029dd080[16];
Unk006f3890Tex *NuTextureGetDimensions(i32 tex_id);

// STUB: LEGOBATMAN 0x006f3890
void *FUN_006f3890(i32 tex_id) {
  Unk006f3890Tex *t = NuTextureGetDimensions(tex_id);
  if ((u32)(t - g_Unk029dd080) > 15) {
    return 0;
  }
  return t->f80;
}

struct Unk6f3990Tex {
  char pad0[0x20];
  u32 flags;
};

// GLOBAL: LEGOBATMAN 0x009d0a10
extern u32 g_unk009d0a10;
// GLOBAL: LEGOBATMAN 0x009d0a14
extern u32 g_unk009d0a14;

// GLOBAL: LEGOBATMAN 0x009d0a18
extern i32 g_unk009d0a18;

static inline nueffecttex_s *MakeFx6f38d0(u32 div, i32 levels, i32 usage) {
  u32 h = g_unk009d0a14 / div;
  u32 w = g_unk009d0a10 / div;
  nueffecttex_s *tex = NuEffectTexAlloc();
  Unk006e4eb0(tex, w, h, levels, 1, 0, usage);
  Unk6f3990Tex *t = (Unk6f3990Tex *)tex;
  t->flags = (t->flags & 0xffffdbff) | 0x1b00;
  return tex;
}

// STUB: LEGOBATMAN 0x006f38d0
nueffecttex_s *Unk006f38d0(u32 div, i32 levels) {
  i32 usage;
  i32 m = g_unk009d0a18;
  if (m == g_unk009d1014) {
    usage = 0xd;
  } else if (m == g_unk009d101c) {
    usage = 0xf;
  } else if (m >= 0x15) {
    if (m <= 0x16) {
      usage = 2;
    } else if (m == 0x4b) {
      usage = m - 0x47;
    } else {
      Unk006e40d0();
      usage = 0;
    }
  } else {
    Unk006e40d0();
    usage = 0;
  }
  return MakeFx6f38d0(div, levels, usage);
}

// STUB: LEGOBATMAN 0x006f3990
nueffecttex_s *Unk006f3990(u32 div, i32 levels, i32 usage) {
  u32 h = g_unk009d0a14 / div;
  u32 w = g_unk009d0a10 / div;
  nueffecttex_s *tex = NuEffectTexAlloc();
  Unk006e4eb0(tex, w, h, levels, 1, 0, usage);
  Unk6f3990Tex *t = (Unk6f3990Tex *)tex;
  t->flags = (t->flags & 0xffffdbff) | 0x1b00;
  return tex;
}

// STUB: LEGOBATMAN 0x006f3b10
static void PCGraphicsBindStageTexture(u32 stage, StageTexView *texture) {
  if (texture != 0) {
    const u32 *tuple = &texture->flags;
    if ((u32)PCDeviceSamplerInvalidation[stage][0] != tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[stage][1] != tuple[1]) {
      PCGraphicsSetSamplerTuple(stage, tuple);
    }
    PCDeviceSetTexture(stage, texture->resource);
  } else {
    PCDeviceSetTexture(stage, 0);
  }
}

struct Unk006f3b60Base {
  virtual void Unk0();
  ~Unk006f3b60Base();
};

// FUNCTION: LEGOBATMAN 0x006f3b60
Unk006f3b60Base::~Unk006f3b60Base() {}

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

extern u8 g_pc_surface_registry_init;

// FUNCTION: LEGOBATMAN 0x006f3bd0
PC_EFFECT_SURFACE::PC_EFFECT_SURFACE() {
  f0 = 0;
  f4 = 0;
  f8 = 0;
  fc = 0;
  f10 = 0;
  f14 = 0;
  f16 = 0;
  registry_index = -1;
  Reset();
  if (g_pc_surface_registry_init == 0) {
    memset(PcSurfaceRegistry, 0, sizeof(PcSurfaceRegistry));
    g_pc_surface_registry_init = 1;
  }
  for (i32 i = 0; i != 256; i++) {
    if (PcSurfaceRegistry[i] == NULL) {
      PcSurfaceRegistry[i] = this;
      registry_index = (i16)i;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f3c50
PC_EFFECT_SURFACE::~PC_EFFECT_SURFACE() {
  Reset();
  PcSurfaceRegistry[registry_index] = NULL;
}

// FUNCTION: LEGOBATMAN 0x006f3c70
NuProcessColourFilter::NuProcessColourFilter() {}

// FUNCTION: LEGOBATMAN 0x006f3c90
NuProcessColourFilter::~NuProcessColourFilter() {}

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

// SYNTHETIC: LEGOBATMAN 0x006f3ca0 NuProcessColourFilter::`scalar deleting destructor'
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

extern f32 g_rndr_global_specular;
extern NUVEC g_rndr_ambient;
extern u16 PCRndrAmbientId;
extern i32 PCRndrAmbientFlag;
extern f32 PCRndrAmbientR;
extern f32 PCRndrAmbientG;
extern f32 PCRndrAmbientB;

struct VtxElem {
  unsigned short stream;
  unsigned short offset;
  unsigned char type;
  unsigned char method;
  unsigned char usage;
  unsigned char usage_index;
};
extern "C" void PCDeviceCreateVertexDeclaration(const VtxElem *elements,
                                                void **decl);
// GLOBAL: LEGOBATMAN 0x029dcc40
extern void *g_unk029dcc40;
void FUN_006ea690(void);
void FUN_006f4b90(void);
void FUN_00725880(int, int);

class CD3DCore {
public:
  void FUN_0052b0e0(char flag);
  void FUN_0052d040();
  void FUN_0052ddc0(char flag);
};
extern CD3DCore g_d3dCoreGrab;
struct Unk6f49e0Vp {
  u32 X;
  u32 Y;
  u32 Width;
  u32 Height;
  f32 MinZ;
  f32 MaxZ;
};
extern Unk6f49e0Vp g_nutex_viewport;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
void Unk_006e40d0(void);
void Unk_006ea580(i32 *width, i32 *height);
extern "C" void NuVpSubmit(const void *viewport);

extern "C" void PCDeviceCreateVertexShader(const u32 *function, void **shader);
extern "C" void PCDeviceCreatePixelShader(const u32 *function, void **shader);
// GLOBAL: LEGOBATMAN 0x008933b0
extern u32 g_unk008933b0[];
// GLOBAL: LEGOBATMAN 0x00894a68
extern u32 g_unk00894a68[];
// GLOBAL: LEGOBATMAN 0x00893be0
extern u32 g_unk00893be0[];
// GLOBAL: LEGOBATMAN 0x00895a20
extern u32 g_unk00895a20[];
// GLOBAL: LEGOBATMAN 0x00895830
extern u32 g_unk00895830[];
// GLOBAL: LEGOBATMAN 0x009a18f0
extern VtxElem g_unk009a18f0[];
// GLOBAL: LEGOBATMAN 0x029f1b04
extern void *g_unk029f1b04;
// GLOBAL: LEGOBATMAN 0x029f1b08
extern void *g_unk029f1b08;
// GLOBAL: LEGOBATMAN 0x029f1b0c
extern void *g_unk029f1b0c;
// GLOBAL: LEGOBATMAN 0x029f1b14
extern void *g_unk029f1b14;
// GLOBAL: LEGOBATMAN 0x029f1b18
extern void *g_unk029f1b18;
// GLOBAL: LEGOBATMAN 0x029f1b1c
extern void *g_unk029f1b1c;
// GLOBAL: LEGOBATMAN 0x029f1b20
extern void *g_unk029f1b20;
// GLOBAL: LEGOBATMAN 0x029f1b24
extern void *g_unk029f1b24;
// GLOBAL: LEGOBATMAN 0x029f1b28
extern void *g_unk029f1b28;
// GLOBAL: LEGOBATMAN 0x029f1b2c
extern void *g_unk029f1b2c;
// GLOBAL: LEGOBATMAN 0x029f1b30
extern void *g_unk029f1b30;
// GLOBAL: LEGOBATMAN 0x029f1b34
extern void *g_unk029f1b34;
// GLOBAL: LEGOBATMAN 0x029f1b38
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
// GLOBAL: LEGOBATMAN 0x029f1b3c
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;

struct Unk6f3d80Tex {
  void *tex;
  char pad4[0x1c];
  u32 sampler[2];
};
struct Unk6f3d80Fx {
  char pad0[0x20];
  u32 flags;
};
struct Unk6f3d80Obj {
  void FUN_006f3d80();
  char pad0[8];
  void **pair;
  char name[1];
};
class CD3DCoreB {
public:
  void FUN_0052b150(char *target, int filter);
  void FUN_0052b200();
};
// GLOBAL: LEGOBATMAN 0x009d0fbc
extern Unk6f3d80Tex *g_unk009d0fbc;
// GLOBAL: LEGOBATMAN 0x009a227c
extern f32 g_unk009a2288, g_unk009a2284, g_unk009a2280, g_unk009a227c;
// GLOBAL: LEGOBATMAN 0x00b0980c
extern u32 g_unk00b09808, g_unk00b0980c;
// GLOBAL: LEGOBATMAN 0x029de3c8
extern char g_unk029de3c8;
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void FUN_006e7020(void **pair);

// STUB: LEGOBATMAN 0x006f3d80
void Unk6f3d80Obj::FUN_006f3d80() {
  Unk6f3d80Obj *self = this;
  Unk6f3d80Tex *tex = g_unk009d0fbc;
  f32 c[8];
  i32 w, h;
  ((CD3DCoreB *)&g_d3dCoreGrab)->FUN_0052b150(self->name, 2);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e7020(self->pair);
  w = 0;
  h = 0;
  Unk_006ea580(&w, &h);
  c[0] = g_unk009a2288 / (f32)(u32)w;
  c[1] = g_unk009a2288 / (f32)(u32)h;
  c[2] = g_unk009a2284;
  c[3] = (f32)(g_unk029de3c8 == 0);
  c[4] = g_unk009a2280;
  c[5] = g_unk009a227c;
  c[6] = 0.0f;
  c[7] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0, c, 2);
  Unk6f3d80Fx *fx = (Unk6f3d80Fx *)g_unk029dcc08;
  u32 f = (fx->flags & 0xfff5ffff) | 0x40000;
  fx->flags = (f & 0xfc2fffff) | 0x200000;
  if (tex) {
    if (g_unk00b09808 != tex->sampler[0] || g_unk00b0980c != tex->sampler[1]) {
      PCGraphicsSetSamplerTuple(0, tex->sampler);
    }
    PCDeviceSetTexture(0, tex->tex);
  } else {
    PCDeviceSetTexture(0, 0);
  }
  ((CD3DCoreB *)&g_d3dCoreGrab)->FUN_0052b200();
  PCDeviceSetTexture(0, 0);
}

// FUNCTION: LEGOBATMAN 0x006f3f00
i32 FUN_006f3f00(void) {
  g_unk029f1ab0 = 1;
  g_unk029f1b04 = 0;
  g_unk029f1b08 = 0;
  g_unk029f1b0c = 0;
  g_unk029f1b14 = 0;
  g_unk029f1b18 = 0;
  g_unk029f1b1c = 0;
  g_unk029f1b20 = 0;
  g_unk029f1b28 = 0;
  g_unk029f1b24 = 0;
  g_unk029f1b2c = 0;
  g_unk029f1b30 = 0;
  g_unk029f1b34 = 0;
  g_nuInstSurfGeomUnk029f1b38 = 0;
  g_nuInstSurfGeomUnk029f1b3c = 0;
  g_nuInstSurfGeomUnk029f1b38 = Unk006f3990(1, 1, 10);
  g_nuInstSurfGeomUnk029f1b3c = Unk006f3990(1, 1, 4);
  PCDeviceCreateVertexShader(g_unk008933b0, &g_unk029f1b20);
  PCDeviceCreatePixelShader(g_unk00894a68, &g_unk029f1b24);
  PCDeviceCreatePixelShader(g_unk00893be0, &g_unk029f1b28);
  PCDeviceCreatePixelShader(g_unk00895a20, &g_unk029f1b2c);
  PCDeviceCreatePixelShader(g_unk00895830, &g_unk029f1b30);
  PCDeviceCreateVertexDeclaration(g_unk009a18f0, &g_unk029f1b34);
  return 1;
}

struct Unk006f4920Job {
  i32 a;
  i32 b;
  u32 c;
  i32 d;
};
struct Unk006f4920Arg {
  char pad0[4];
  i32 count;
  u32 count2;
};
// GLOBAL: LEGOBATMAN 0x029f1b10
extern i32 g_unk029f1b10;
// GLOBAL: LEGOBATMAN 0x029f3ec8
extern i32 g_unk029f3ec8;
// GLOBAL: LEGOBATMAN 0x029f3ecc
extern i32 g_unk029f3ecc;
void FUN_006e8fc0(i32 a, i32 b, i32 c, i32(__stdcall *fn)(void *));
i32 __stdcall FUN_006f3fe0(void *a);
void __stdcall FUN_006e92e0(Unk006f4920Job *j);
i32 __stdcall FUN_006e94b0(Unk006f4920Job *j);

// FUNCTION: LEGOBATMAN 0x006f4920
bool FUN_006f4920(Unk006f4920Arg *arg, void *b, void *c, bool d) {
  if (arg->count > g_unk029f3ec8 || g_unk029f3ecc == 0) {
    Unk_006e40d0();
    return false;
  }
  g_unk029f1b04 = arg;
  g_unk029f1b08 = b;
  g_unk029f1b0c = c;
  g_unk029f1b10 = d;
  FUN_006e8fc0(0, arg->count, 200, FUN_006f3fe0);
  if (d) {
    Unk006f4920Job j;
    j.a = 0;
    j.b = 0;
    j.c = arg->count2;
    j.d = -1;
    FUN_006e92e0(&j);
    j.a = 0;
    j.b = 0;
    j.c = arg->count;
    j.d = -1;
    FUN_006e94b0(&j);
  }
  return true;
}

// STUB: LEGOBATMAN 0x006f49e0
void FUN_006f49e0(i32 mode) {
  switch (mode) {
  case 1:
    g_d3dCoreGrab.FUN_0052ddc0(0);
    break;
  case 2:
    g_d3dCoreGrab.FUN_0052ddc0(1);
    break;
  case 3:
    g_d3dCoreGrab.FUN_0052d040();
    break;
  default:
    Unk_006e40d0();
    break;
  }
  g_unk029dcc24 = mode;
  i32 width = 0;
  i32 height = 0;
  Unk_006ea580(&width, &height);
  g_nutex_viewport.MinZ = 0.0f;
  g_nutex_viewport.MaxZ = 1.0f;
  g_nutex_viewport.X = 0;
  g_nutex_viewport.Y = 0;
  g_nutex_viewport.Width = width;
  g_nutex_viewport.Height = height;
  NuVpSubmit(&g_nutex_viewport);
}

struct UnkIBuf;
struct UnkIBufVtbl {
  void *pad0[2];
  u32(__stdcall *Release)(UnkIBuf *self);
  void *pad3[8];
  i32(__stdcall *Lock)(UnkIBuf *self, u32 offset, u32 size, void **data,
                       u32 flags);
  i32(__stdcall *Unlock)(UnkIBuf *self);
};
struct UnkIBuf {
  UnkIBufVtbl *vtbl;
};
// GLOBAL: LEGOBATMAN 0x029dcc44
extern UnkIBuf *g_unk029dcc44;
// GLOBAL: LEGOBATMAN 0x029dcc48
extern UnkIBuf *g_unk029dcc48;
extern "C" void PCDeviceReleaseTexture(void *texture);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, UnkIBuf **out,
                                          void *handle);

struct Unk006f4a80Core {
  void FUN_0052d130(void *rt, i32 index);
  void SetDepthSurfaceFrom(void *holder);
  i32 FUN_0052b020();
};
struct Unk006f4a80Surf {
  void Set(void *tex, u32 lvl, char owns);
};
struct Unk006f4a80Vp {
  i32 x, y, w, h;
  f32 minz, maxz;
};
struct Unk006f4a80Tex {
  char pad0[4];
  u16 width;
  u16 height;
  char pad8[0xc];
  i32 kind;
  char pad1c[0x18];
  i32 f30;
};
// GLOBAL: LEGOBATMAN 0x029ddd94
extern Unk006f4a80Surf g_unk029dddd0, g_unk029ddd94;
// GLOBAL: LEGOBATMAN 0x00adf68c
extern i32 g_unkadf68c;

// GLOBAL: LEGOBATMAN 0x029dcc28
extern u32 *g_unk029dcc28;
// GLOBAL: LEGOBATMAN 0x029dcc2c
extern void *g_unk029dcc2c;
extern "C" void NuVpSubmit(const void *viewport);

// STUB: LEGOBATMAN 0x006f4a80
void FUN_006f4a80(Unk006f4a80Tex *color, Unk006f4a80Tex *depth, u32 level) {
  Unk006f4a80Core *core = (Unk006f4a80Core *)&g_d3dCoreGrab;
  void *zero = 0;
  if (color) {
    color->f30 = g_unkadf68c;
    g_unk029dddd0.Set(color, level, (char)(u32)zero);
    core->FUN_0052d130(&g_unk029dddd0, (i32)zero);
  } else {
    core->FUN_0052d130(zero, (i32)zero);
  }
  if (depth) {
    if (depth->kind == 2) {
      core->FUN_0052b020();
    } else {
      g_unk029ddd94.Set(depth, level, (char)(u32)zero);
      core->SetDepthSurfaceFrom(&g_unk029ddd94);
    }
  } else {
    core->SetDepthSurfaceFrom(zero);
  }
  if (g_unk029dcc24 != 4) {
    core->FUN_0052d130(zero, 1);
    core->FUN_0052d130(zero, 2);
    core->FUN_0052d130(zero, 3);
  }
  g_unk029dcc28 = (u32 *)color;
  g_unk029dcc2c = depth;
  Unk006f4a80Tex *t = color ? color : depth;
  if (t) {
    u32 h = t->height;
    u32 w = t->width;
    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.X = 0;
    g_nutex_viewport.MaxZ = 1.0f;
    g_nutex_viewport.Y = 0;
    g_nutex_viewport.Width = w;
    g_nutex_viewport.Height = h;
    NuVpSubmit(&g_nutex_viewport);
  }
  g_unk029dcc24 = 4;
}

// STUB: LEGOBATMAN 0x006f4b90
void FUN_006f4b90(void) {
  u16 *data;
  i32 i;
  u16 *p;

  if (g_unk029dcc44 != 0) {
    g_unk029dcc44->vtbl->Release(g_unk029dcc44);
    g_unk029dcc44 = 0;
  }
  if (g_unk029dcc48 != 0) {
    g_unk029dcc48->vtbl->Release(g_unk029dcc48);
    g_unk029dcc48 = 0;
  }
  PCDeviceReleaseTexture(&g_unk029dcc44);
  FUN_006ea690();
  PCDeviceCreateIndexBuffer(0xc000, 0, 0x65, 1, &g_unk029dcc48, 0);
  if (g_unk029dcc48->vtbl->Lock(g_unk029dcc48, 0, 0, (void **)&data, 0) >= 0) {
    i32 n = 0;
    for (i = 0x1000; i != 0; i--, n += 4) {
      u16 v = (u16)n;
      *data++ = v;
      *data++ = v + 1;
      *data++ = v + 2;
      *data++ = v;
      *data++ = v + 2;
      *data++ = v + 3;
    }
    g_unk029dcc48->vtbl->Unlock(g_unk029dcc48);
  }
}

// FUNCTION: LEGOBATMAN 0x006f4c90
void FUN_006f4c90(int a, int b) {
  VtxElem elems[2] = {{0, 0, 2, 0, 0, 0}, {0xff, 0, 0x11, 0, 0, 0}};
  PCDeviceCreateVertexDeclaration(elems, &g_unk029dcc40);
  FUN_006ea690();
  FUN_006f4b90();
  FUN_00725880(a, b);
}

// FUNCTION: LEGOBATMAN 0x006f4d00
i32 NuRndrSetAmbientLightSpecular(const NUVEC4 *colour) {
  g_rndr_global_specular = colour->w;
  g_rndr_ambient = *(const NUVEC *)colour;
  PCRndrAmbientR = colour->x;
  PCRndrAmbientG = colour->y;
  PCRndrAmbientB = colour->z;
  g_rndr_state_global_id += 1;
  PCRndrAmbientId += 1;
  PCRndrAmbientFlag = 0;
  return 0;
}

struct PartList_s;
struct RndrListState {
  u8 pad0[0xa];
  u16 id0a;
  i32 global_id; // 0x0c
  u16 id10;
  u8 pad12[6];
  u16 id18;
  u16 id1a;
  u16 id1c;
  u16 id1e;
  u16 id20;
};
struct RndrList {
  u8 pad0[8];
  RndrListState *state; // 0x08
};
struct RndrGlobal {
  u8 pad0[0xa];
  u16 id0a;
  i32 global_id; // 0x0c
  u16 id10;
  u8 pad12[6];
  u16 id18;
  u16 id1a;
  u16 id1c;
  u16 id1e;
  u16 id20;
  u8 pad22[2];
  void *cache24;
  u8 pad28[0x1f0 - 0x28];
  void *cache1f0;
  DLMtx camera_matrix; // 0x1f4
  f32 proj_m00;        // 0x234
  f32 proj_m11;
  f32 proj_m22;
  f32 proj_m23;
  f32 proj_m32;
  f32 proj_m33;
  void *cache24c;
  u8 pad250[0x26c - 0x250];
  void *cache26c;
  f32 viewport[4]; // 0x270
  u8 pad280[4];
  void *cache284;
  u8 pad288[0x298 - 0x288];
  void *cache298;
};
struct Unk006f4d60Blk {
  u32 w[8];
};
void *FUN_006eb4c0(RndrGlobal *g);
void *FUN_006eb680(RndrGlobal *g);
void *FUN_006eb5c0(RndrGlobal *g);
void *FUN_006eb650(RndrGlobal *g);
void *DisplayListBuildVertexGroupPacket(void *unused);
// GLOBAL: LEGOBATMAN 0x00adf68c
extern u32 g_unk00adf68c;
// GLOBAL: LEGOBATMAN 0x029f1920
extern Unk006f4d60Blk g_unk029f1920;

// FUNCTION: LEGOBATMAN 0x006f4d60
void FUN_006f4d60(PartList_s *list_in, void *global_in) {
  RndrList *list = (RndrList *)list_in;
  RndrGlobal *global = (RndrGlobal *)global_in;
  if (global == 0) {
    return;
  }
  if (list->state->global_id == global->global_id) {
    return;
  }
  if (list->state->id10 != global->id10) {
    if (global->cache24 == 0) {
      global->cache24 = FUN_006eb4c0(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0x94, global->cache24);
    list->state->id10 = global->id10;
  }
  if (list->state->id18 != global->id18) {
    if (global->cache1f0 == 0) {
      DLMtx projection;
      Unk006f16d0Cursor *cursor;
      f32 *viewport;
      memset(&projection.m[1], 0, sizeof(projection) - sizeof(f32));
      projection.m[0] = global->proj_m00;
      projection.m[5] = global->proj_m11;
      projection.m[10] = global->proj_m22;
      projection.m[11] = global->proj_m23;
      projection.m[14] = global->proj_m32;
      projection.m[15] = global->proj_m33;
      g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15u);
      cursor = g_unk029f3d18;
      global->cache1f0 = cursor->p;
      *(i32 *)cursor->p =
          ((i16)global->id18 + 5) * (global->global_id + 13) + g_unk00adf68c;
      cursor->p += 4;
      *(DLMtx *)cursor->p = global->camera_matrix;
      cursor->p += 0x40;
      *(DLMtx *)cursor->p = projection;
      cursor->p += 0x40;
      viewport = (f32 *)cursor->p;
      *viewport++ = global->viewport[0];
      cursor->p = (u8 *)viewport;
      *viewport++ = global->viewport[1];
      cursor->p = (u8 *)viewport;
      *viewport++ = global->viewport[2];
      cursor->p = (u8 *)viewport;
      *viewport++ = global->viewport[3];
      cursor->p = (u8 *)viewport;
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0x9a, global->cache1f0);
    list->state->id18 = global->id18;
  }
  if (list->state->id1a != global->id1a) {
    if (global->cache24c == 0) {
      global->cache24c = FUN_006eb680(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xa6, global->cache24c);
    list->state->id1a = global->id1a;
  }
  if (list->state->id0a != global->id0a) {
    if (global->cache26c == 0) {
      global->cache26c = FUN_006eb5c0(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xa5, global->cache26c);
    list->state->id0a = global->id0a;
  }
  if (list->state->id1e != global->id1e) {
    if (global->cache284 == 0) {
      global->cache284 = FUN_006eb650(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xab, global->cache284);
    list->state->id1e = global->id1e;
  }
  if (list->state->id1c != global->id1c) {
    void *packet = DisplayListBuildVertexGroupPacket(global);
    if (packet != 0) {
      NuDisplayListLinkItem((Unk006f1650List *)list, 0xa9, packet);
    }
    list->state->id1c = global->id1c;
  }
  if (list->state->id20 != global->id20) {
    if (global->cache298 == 0) {
      g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15u);
      Unk006f16d0Cursor *cursor = g_unk029f3d18;
      global->cache298 = (void *)(((u32)cursor->p + 3) & ~3u);
      cursor->p = (u8 *)((((u32)cursor->p + 3) & ~3u) + 0x20);
      *(Unk006f4d60Blk *)global->cache298 = g_unk029f1920;
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xb1, global->cache298);
    list->state->id20 = global->id20;
  }
  list->state->global_id = global->global_id;
}

struct Unk006f5070State {
  u8 pad0[0xc];
  i32 f0c;
  u8 pad10[0xc];
  i16 f1c;
};
struct Unk006f5070List {
  u8 pad0[8];
  Unk006f5070State *state;
};

// FUNCTION: LEGOBATMAN 0x006f5070
void Unk_006f5070(Unk006f5070List *list, Unk006f5070State *src) {
  if (src == 0) {
    return;
  }
  if (list->state->f0c != src->f0c) {
    if (list->state->f1c != src->f1c) {
      void *packet = DisplayListBuildVertexGroupPacket(src);
      if (packet != 0) {
        NuDisplayListLinkItem((Unk006f1650List *)list, 0xa9, packet);
      }
      list->state->f1c = src->f1c;
    }
    list->state->f0c = src->f0c;
  }
}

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

struct POST_SHADER_PROGRAM {
  char pad[16];
};
struct POST_SHADER_PROGRAM_POOL {
  POST_SHADER_PROGRAM programs[64];
  u8 occupied[8];
  i32 cursor;
  POST_SHADER_PROGRAM *Allocate(void);
};

struct Unk006f6730Iter {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

extern unsigned int NuDebrisIdealDynamicVBSize;
// GLOBAL: LEGOBATMAN 0x029dcd20
extern unsigned int NuDebrisMaxVertexCount;
extern unsigned int NuDebrisVertexBufferSize;
extern unsigned int NuDebrisSystemBuffers[8];
void FUN_006ee350(void);

struct VpDevViewF {
  i32 x, y, width, height;
  f32 f[12];
};
// GLOBAL: LEGOBATMAN 0x029e3ae0
extern VpDevViewF vpCurrent_29e3ae0;
// GLOBAL: LEGOBATMAN 0x029edbb0
extern VpDevViewF vpDevice_29edbb0;
// GLOBAL: LEGOBATMAN 0x029de424
extern i32 vport_inval_29de424;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 g_unk029f3f74;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 g_unk029f3f78;
void FUN_006ed9a0(void);

// FUNCTION: LEGOBATMAN 0x006f5500
void NuDebrisViewportInit_006f5500(void) {
  i32 h = g_unk029f3f78;
  i32 w = g_unk029f3f74;
  vpDevice_29edbb0.f[0] = 0.0f;
  vpDevice_29edbb0.f[1] = 1.0f;
  vpDevice_29edbb0.f[2] = 0.5f;
  vpDevice_29edbb0.f[3] = 0.5f;
  vpDevice_29edbb0.height = h << 4;
  vpDevice_29edbb0.width = w << 4;
  vpDevice_29edbb0.f[4] = 0.0f;
  vpDevice_29edbb0.f[5] = 0.0f;
  vpDevice_29edbb0.x = 0;
  vpDevice_29edbb0.f[6] = 1.0f;
  vpDevice_29edbb0.y = 0;
  vpDevice_29edbb0.f[7] = 1.0f;
  vpCurrent_29e3ae0 = vpDevice_29edbb0;
  vport_inval_29de424 = 1;
  FUN_006ed9a0();
}

// FUNCTION: LEGOBATMAN 0x006f5a10
void NuInitDebrisRenderer(unsigned int *buffer, unsigned int buffer_end) {
  unsigned int size;
  unsigned int *p;
  NuDebrisMaxVertexCount = NuDebrisIdealDynamicVBSize / 24u;
  size = NuDebrisMaxVertexCount * 24u;
  NuDebrisVertexBufferSize = size;
  p = NuDebrisSystemBuffers;
  do {
    *p = *buffer;
    *buffer += size;
    p++;
  } while (p != NuDebrisSystemBuffers + 8);
  FUN_006ee350();
}

struct PartScene_s {
  u8 pad0[0x58];
  u8 *material_used[2];
  u8 pad1[0x74 - 0x60];
  u32 render_flags;
};
struct PartList_s {
  PartScene_s *scene;
  i32 material_id;
  u8 pad0[0x14 - 8];
  Unk006f16d0Cmd *mtl_last;
  u8 *dynamic_geometry;
  u8 pad1[0x24 - 0x1c];
  u8 *items;
};
struct PartPacket_s {
  u8 pad0[0x10];
  struct {
    u8 pad[0x3c];
    PartList_s *display_list;
  } *material;
};
// GLOBAL: LEGOBATMAN 0x00b102c8
extern u8 g_unkb102c8[];
void FUN_006f4d60(PartList_s *list, void *state);

// FUNCTION: LEGOBATMAN 0x006f5a60
void AddParticleGroupToDisplayList(PartPacket_s *group) {
  PartList_s *list = group->material->display_list;
  Unk006f16d0Cursor *buffer;
  list->scene->render_flags |= 2;
  list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                            [list->material_id / 8] |=
      (u8)(1 << (list->material_id % 8));
  FUN_006f4d60(list, g_unkb102c8);
  g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15);
  buffer = g_unk029f3d18;
  list->mtl_last->next = buffer->p;
  list->items = buffer->p;
  buffer->p += 0x10;
  buffer->p[0] = 0x8d;
  buffer->p[1] = 1;
  *(u8 **)(buffer->p + 4) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)buffer->p;
  buffer->p += 0x10;
  list->items[0] = 0xa7;
  list->items[1] = 3;
  *(void **)(list->items + 4) = group;
  list->items += 0x10;
}

struct DLCtx71ff40;
struct DLMtl71ff40;
void FUN_0071ff40(DLCtx71ff40 *ctx, DLMtl71ff40 *mtl);
struct PrimMtl {
  u8 pad0[0x3c];
  PartList_s *display_list; // 0x3c
  u8 pad40[0x74 - 0x40];
  u16 texture_id; // 0x74
  u8 pad76[0x99 - 0x76];
  u8 kind; // 0x99
};
struct PrimPacket { // 0x38
  u32 primitive_type;
  u8 pad4[0x14 - 4];
  u32 buffer_offset; // 0x14
  i32 vertex_count;  // 0x18
  u8 pad1c[0x24 - 0x1c];
  void *vertex_buffer; // 0x24
  u8 pad28[0x38 - 0x28];
};
struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

// GLOBAL: LEGOBATMAN 0x029d1040
extern void *g_unk029d1040;
// GLOBAL: LEGOBATMAN 0x029dcd54
extern u32 g_unk029dcd54;
// GLOBAL: LEGOBATMAN 0x029dcd34
extern void **g_unk029dcd34;
// GLOBAL: LEGOBATMAN 0x029d106c
extern void *g_unk029d106c;
// GLOBAL: LEGOBATMAN 0x029edb64
extern PrimMtl *g_unk029edb64;
// GLOBAL: LEGOBATMAN 0x029de420
extern PrimMtl *g_unk029de420;
// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_unk029dcc13;
// GLOBAL: LEGOBATMAN 0x029f44d0
extern PartList_s g_unk029f44d0;
// GLOBAL: LEGOBATMAN 0x00b102d4
extern i32 g_unkb102d4;
// GLOBAL: LEGOBATMAN 0x00b102d2
extern u16 g_unkb102d2;
// GLOBAL: LEGOBATMAN 0x00b104a4
extern f32 g_unkb104a4;
// GLOBAL: LEGOBATMAN 0x00b104a1
extern u8 g_unkb104a1;
// GLOBAL: LEGOBATMAN 0x00b104a2
extern u8 g_unkb104a2;
// GLOBAL: LEGOBATMAN 0x00b10534
extern void *g_unkb10534;
// GLOBAL: LEGOBATMAN 0x029dcd38
extern i32 g_unk029dcd38;
// GLOBAL: LEGOBATMAN 0x029dcd3c
extern i32 *g_unk029dcd3c;
// GLOBAL: LEGOBATMAN 0x009a1a2c
extern u32 g_unk009a1a2c;

// STUB: LEGOBATMAN 0x006f5b20
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material) {
  PartList_s *list;
  Unk006f16d0Cursor *primitive_buffer;
  Unk006f16d0Cursor *cursor;
  PrimPacket *packet;
  if (g_unk029d1040 == 0) {
    g_unk029dcd54 = 0;
    BeginUnk009d58f4Section();
    FUN_005314f0(0, 0, (i32)&g_unk029d1040, 0x2000,
                 (Unk_VtObj2 *)g_unk029d106c);
    EndUnk009d58f4Section();
    g_unk029dcd34 = &g_unk029d1040;
  }
  if (material == 0) {
    material = g_unk029edb64;
  }
  if (material->texture_id != 0 || material->kind == 0xa8) {
    g_unk029dcc13 = 1;
  } else {
    g_unk029dcc13 = 0;
  }
  g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15);
  list = material->display_list;
  primitive_buffer = g_unk029f3d18;
  if (list != 0) {
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                              [list->material_id / 8] |=
        (u8)(1 << (list->material_id % 8));
  } else {
    list = &g_unk029f44d0;
    FUN_0071ff40((DLCtx71ff40 *)list, (DLMtl71ff40 *)material);
  }
  g_unkb102d4++;
  g_unkb102d2++;
  g_unkb104a4 = 0.0f;
  g_unkb104a1 = 0;
  g_unkb104a2 = 0;
  g_unkb10534 = 0;
  FUN_006f4d60(list, g_unkb102c8);
  g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15);
  cursor = g_unk029f3d18;
  list->mtl_last->next = cursor->p;
  list->items = cursor->p;
  cursor->p += 0x10;
  cursor->p[0] = 0x8d;
  cursor->p[1] = 1;
  *(u8 **)(cursor->p + 4) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)cursor->p;
  cursor->p += 0x10;
  packet = (PrimPacket *)primitive_buffer->p;
  primitive_buffer->p = (u8 *)(packet + 1);
  packet->primitive_type = primitive_type;
  g_unk029dcd38 = 0;
  g_unk009a1a2c = primitive_type;
  packet->vertex_buffer = g_unk029d106c;
  g_unk029dcd3c = &packet->vertex_count;
  packet->buffer_offset = g_unk029dcd54;
  list->items[0] = 0x93;
  list->items[1] = 3;
  *(void **)(list->items + 4) = packet;
  list->items += 0x10;
}

// GLOBAL: LEGOBATMAN 0x009a1a30
extern DLMtx g_unk009a1a30;

// STUB: LEGOBATMAN 0x006f5cc0
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, PrimMtl *material,
                  DLMtx *world_matrix) {
  PartList_s *list;
  Unk006f16d0Cursor *primitive_buffer;
  Unk006f16d0Cursor *cursor;
  void *transform;
  PrimPacket *packet;
  if (g_unk029d1040 == 0) {
    g_unk029dcd54 = 0;
    BeginUnk009d58f4Section();
    FUN_005314f0(0, 0, (i32)&g_unk029d1040, 0x2000,
                 (Unk_VtObj2 *)g_unk029d106c);
    EndUnk009d58f4Section();
    g_unk029dcd34 = &g_unk029d1040;
  }
  if (material == 0) {
    material = g_unk029de420;
  }
  if (material->texture_id != 0 || material->kind == 0xa8) {
    g_unk029dcc13 = 1;
  } else {
    g_unk029dcc13 = 0;
  }
  list = material->display_list;
  if (list != 0) {
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                              [list->material_id / 8] |=
        (u8)(1 << (list->material_id % 8));
  } else {
    Unk006e40d0();
    list = g_unk029de420->display_list;
  }
  FUN_006f4d60(list, g_unkb102c8);
  g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15);
  cursor = g_unk029f3d18;
  list->mtl_last->next = cursor->p;
  list->items = cursor->p;
  cursor->p += 0x20;
  cursor->p[0] = 0x8d;
  cursor->p[1] = 1;
  *(u8 **)(cursor->p + 4) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)cursor->p;
  cursor->p += 0x10;
  g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15);
  primitive_buffer = g_unk029f3d18;
  if (world_matrix == 0) {
    world_matrix = &g_unk009a1a30;
  }
  transform = DisplayListCreateGeomTransformPS((DLVari *)primitive_buffer,
                                               world_matrix, 0, 0, 0);
  packet = (PrimPacket *)primitive_buffer->p;
  primitive_buffer->p = (u8 *)(packet + 1);
  packet->primitive_type = primitive_type;
  g_unk029dcd3c = &packet->vertex_count;
  packet->vertex_buffer = g_unk029d106c;
  packet->buffer_offset = g_unk029dcd54;
  list->items[0] = 0x8c;
  list->items[1] = 3;
  *(void **)(list->items + 4) = transform;
  list->items += 0x10;
  list->items[0] = 0x82;
  list->items[1] = 3;
  *(void **)(list->items + 4) = packet;
  list->items += 0x10;
}

struct Unk006f6660Entry {
  char pad0[0x94];
  i32 a;
  i32 b;
};
// GLOBAL: LEGOBATMAN 0x00b1ba88
extern Unk006f6660Entry g_unk00b1ba88[8];
// GLOBAL: LEGOBATMAN 0x009a1e5c
extern i32 g_unk009a1e5c;
// GLOBAL: LEGOBATMAN 0x009a1e60
extern i32 g_unk009a1e60;
// GLOBAL: LEGOBATMAN 0x009a1e64
extern i32 g_unk009a1e64;
// GLOBAL: LEGOBATMAN 0x029dcdb8
extern i32 g_unk029dcdb8;
// GLOBAL: LEGOBATMAN 0x029dcdbc
extern i32 g_unk029dcdbc;

struct Unk006f6410Obj {
  char pad0[0x3c];
  i32 f3c;
  u32 f40;
  char pad44[0x1f0 - 0x44];
  u32 f1f0;
  i16 f1f4;
  i16 f1f6;
  char pad1f8[0x270 - 0x1f8];
  u32 f270;
  char pad274[0x2bc - 0x274];
  i32 f2bc;
};
extern "C" void PCDeviceSetVertexDeclaration(i32);
void FUN_006964a0(char *, Unk006f6410Obj *);
void FUN_006930d0(char *);
void FUN_006efba0(Unk006f6410Obj *);
// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006f6410Obj *g_unk029dcbf4;
// GLOBAL: LEGOBATMAN 0x0094e324
extern u8 g_unk0094e324;
// GLOBAL: LEGOBATMAN 0x009d6b64
extern i32 g_unk009d6b64;

// STUB: LEGOBATMAN 0x006f6410
void FUN_006f6410(Unk006f6410Obj *o) {
  char *p = Unk_006930b0(o->f1f6);
  if (p == NULL) {
    return;
  }
  g_unk029dcbf4 = o;
  if ((o->f1f0 & 0x300000) == 0 && o->f3c != 0) {
    FUN_006964a0(p, o);
    FUN_006930d0(p);
    PCDeviceSetVertexDeclaration(o->f2bc);
  }
  u32 m = o->f40 & 0xc000;
  if (m == 0x4000) {
    o->f40 = (o->f40 & 0xffff7fff) | m;
  }
  FUN_006efba0(o);
  if (g_unk0094e324 == 0 || g_unk009d6b64 != 0) {
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceSetRenderState(0x1b, 0);
    g_unk009d6b64 = 0;
  }
  u32 a = (o->f270 & 0x400000) ? 0xff : 0;
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 8);
  PCDeviceSetRenderState(0x37, 3);
  PCDeviceSetRenderState(0x35, 1);
  PCDeviceSetRenderState(0x36, 1);
  PCDeviceSetRenderState(0x39, a);
  PCDeviceSetRenderState(0x3a, -1);
  PCDeviceSetRenderState(0x3b, -1);
}

// STUB: LEGOBATMAN 0x006f6660
void FUN_006f6660(void) {
  g_unk029dcdbc = 0;
  g_unk009a1e5c = 8;
  memset(g_unk00b1ba88, 0, 0x4e0);
  g_unk00b1ba88[1].a = 2;
  g_unk00b1ba88[3].b = 2;
  g_unk00b1ba88[3].a = 4;
  g_unk00b1ba88[5].b = 4;
  g_unk00b1ba88[0].b = -1;
  g_unk00b1ba88[0].a = 1;
  g_unk00b1ba88[1].b = 0;
  g_unk00b1ba88[2].b = 1;
  g_unk00b1ba88[2].a = 3;
  g_unk00b1ba88[4].b = 3;
  g_unk00b1ba88[4].a = 5;
  g_unk00b1ba88[5].a = 6;
  g_unk00b1ba88[6].b = 5;
  g_unk00b1ba88[6].a = 7;
  g_unk00b1ba88[7].b = 6;
  g_unk00b1ba88[7].a = -1;
  g_unk009a1e60 = 0;
  g_unk009a1e64 = -1;
  g_unk029dcdb8 = 1;
}

// FUNCTION: LEGOBATMAN 0x006f6730
void **Unk006f6730Iter::Deref() {
  if (container == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    __invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk006f6790Iter {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

struct Unk006f6760Iter {
  void *container;
  void **ptr;
  bool NotEqual(const Unk006f6760Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f6760
bool Unk006f6760Iter::NotEqual(const Unk006f6760Iter &other) const {
  if (container == 0 || container != other.container) {
    __invalid_parameter_noinfo();
  }
  return ptr != other.ptr;
}

// FUNCTION: LEGOBATMAN 0x006f6790
void **Unk006f6790Iter::Deref() {
  if (container == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    __invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk006f67c0Iter {
  void *container;
  void **ptr;
  bool NotEqual(const Unk006f67c0Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f67c0
bool Unk006f67c0Iter::NotEqual(const Unk006f67c0Iter &other) const {
  if (container == 0 || container != other.container) {
    __invalid_parameter_noinfo();
  }
  return ptr != other.ptr;
}

// FUNCTION: LEGOBATMAN 0x006f6810
Unk006f3160Iter *Unk006f3160Iter::Next3() {
  if (cont == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < cont->end)) {
    __invalid_parameter_noinfo();
  }
  ptr += 8;
  return this;
}

struct Unk006f6840Iter {
  struct View {
    char pad0[8];
    char *end;
  } *container;
  char *ptr;
  Unk006f6840Iter &Next8();
};

// FUNCTION: LEGOBATMAN 0x006f6840
Unk006f6840Iter &Unk006f6840Iter::Next8() {
  if (container == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    __invalid_parameter_noinfo();
  }
  ptr += 8;
  return *this;
}

struct Elem8C {
  u32 a;
  u32 b;
};

struct Unk006f68d0Iter {
  void *container;
  Elem8C *ptr;
  i32 Diff(const Unk006f68d0Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f68d0
i32 Unk006f68d0Iter::Diff(const Unk006f68d0Iter &other) const {
  if (container == 0 || container != other.container) {
    __invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct Unk006f6940Iter {
  void *cont;
  char *ptr;
  int Diff(const Unk006f6940Iter &o);
};

// FUNCTION: LEGOBATMAN 0x006f6940
int Unk006f6940Iter::Diff(const Unk006f6940Iter &o) {
  if (cont == 0 || cont != o.cont) {
    __invalid_parameter_noinfo();
  }
  return (ptr - o.ptr) >> 3;
}

struct Unk006f69b0Cont {
  int f0;
  char *lo;
  char *hi;
};

struct Unk006f69b0Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006f69b0Iter &Add(int n);
};

// FUNCTION: LEGOBATMAN 0x006f69b0
Unk006f69b0Iter &Unk006f69b0Iter::Add(int n) {
  if (cont == 0) {
    __invalid_parameter_noinfo();
  }
  char *p = ptr + n * 8;
  if (p > cont->hi || p < cont->lo) {
    __invalid_parameter_noinfo();
  }
  ptr += n * 8;
  return *this;
}

struct Unk006f69f0Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006f69f0Iter &Add(int n);
};

// FUNCTION: LEGOBATMAN 0x006f69f0
Unk006f69f0Iter &Unk006f69f0Iter::Add(int n) {
  if (cont == 0) {
    __invalid_parameter_noinfo();
  }
  char *p = ptr + n * 8;
  if (p > cont->hi || p < cont->lo) {
    __invalid_parameter_noinfo();
  }
  ptr += n * 8;
  return *this;
}

struct Unk006f6a30Item {
  char pad[0x90];
};
struct Unk006f6a30Pool {
  Unk006f6a30Item items[16];
  u8 occupied[4];
  int cursor;
  void Free(Unk006f6a30Item *p);
  Unk006f6a30Item *Alloc();
};

// FUNCTION: LEGOBATMAN 0x006f6a30
void Unk006f6a30Pool::Free(Unk006f6a30Item *p) {
  int index = p - items;
  occupied[index >> 3] &= ~(u8)(1 << (index & 7));
  cursor = index;
}

// FUNCTION: LEGOBATMAN 0x006f6a70
Unk006f6a30Item *Unk006f6a30Pool::Alloc() {
  int i;
  int start = cursor;
  for (i = cursor; i < 16; ++i) {
    if (!(((signed char)occupied[i >> 3] >> (i & 7)) & 1))
      goto found;
  }
  for (i = 0; i < start; ++i) {
    if (!(((signed char)occupied[i >> 3] >> (i & 7)) & 1))
      goto found;
  }
  return 0;
found:
  occupied[i >> 3] |= (u8)(1 << (i & 7));
  cursor = (i + 1) % 16;
  return &items[i];
}

// FUNCTION: LEGOBATMAN 0x006f6b10
POST_SHADER_PROGRAM *POST_SHADER_PROGRAM_POOL::Allocate(void) {
  i32 index = cursor;
  for (; index < 64; ++index) {
    if (((i8)occupied[index >> 3] >> (index & 7) & 1) == 0) {
      goto found;
    }
  }
  for (index = 0; index < cursor; ++index) {
    if (((i8)occupied[index >> 3] >> (index & 7) & 1) == 0) {
      goto found;
    }
  }
  return NULL;
found:
  occupied[index >> 3] |= (u8)(1 << (index & 7));
  cursor = (index + 1) % 64;
  return &programs[index];
}

// FUNCTION: LEGOBATMAN 0x006f6cb0
u32 *CopyPairs(u32 *first, u32 *last, u32 *dest) {
  for (; first != last; first += 2, dest += 2) {
    if (dest) {
      dest[0] = first[0];
      dest[1] = first[1];
    }
  }
  return dest;
}

// FUNCTION: LEGOBATMAN 0x006f6ce0
u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest) {
  for (; first != last; first += 2, dest += 2) {
    if (dest) {
      dest[0] = first[0];
      dest[1] = first[1];
    }
  }
  return dest;
}

extern CD3DCore g_d3dCoreGrab;
extern "C" void PCDeviceClear(u32 count, const void *rectangles, u32 flags,
                              u32 color, f32 z, u32 stencil);
void FUN_006f4a80(u32 *p, i32 a, i32 b);

struct Unk6f6d20Ent {
  u32 first;
  u32 *p;
  i32 q;
  char pad[0x90 - 12];
};
// GLOBAL: LEGOBATMAN 0x029dd0fc
extern Unk6f6d20Ent g_unk029dd0fc[16];
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x029dcc28
extern u32 *g_unk029dcc28;

// FUNCTION: LEGOBATMAN 0x006f6d20
void FUN_006f6d20(void) {
  for (i32 i = 0; i < 16; ++i) {
    Unk6f6d20Ent *e = &g_unk029dd0fc[i];
    if (e->q != 0 && e->p != 0) {
      e->first = *e->p;
      FUN_006f4a80(e->p, 0, 0);
      u32 flags = 0;
      if (g_unk029dcc24 != 4 || g_unk029dcc28 != 0) {
        flags = 1;
      }
      PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
      i32 m = g_unk029dcc24;
      if (m > 0) {
        if (m > 2) {
          if (m == 4) {
            if (g_unk029dcc28 != 0) {
              g_unk029dcc28[0x34 / 4] = g_unk00adf68c;
            }
          }
        } else {
          g_d3dCoreGrab.FUN_0052b0e0(m == 2);
        }
      }
    }
  }
}

struct Unk6f6e20Tex {
  i32 f0;
  char pad4[6];
  u16 levels;
  char pad0c[0x24];
  i32 f30;
  i32 f34;
  char pad38[0];
};
// GLOBAL: LEGOBATMAN 0x009a228c
extern u8 g_unk009a228c;
extern void FUN_006e47f0(void *tex);

struct Unk6f6e20Com {
  struct V {
    void *p0, *p1;
    void(__stdcall *Release)(Unk6f6e20Com *);
  } *vtbl;
};

// STUB: LEGOBATMAN 0x006f6e20
void FUN_006f6e20(void) {
  if (g_unk009a228c) {
    struct Raw {
      i32 f0;
      u8 f4;
      char pad5[3];
      i32 f8;
      char padc[0xc];
      i16 registry_index;
      char pad1a[2];
    } raw;
    new (&raw) PC_EFFECT_SURFACE;
    Unk006f4a80Core *core = (Unk006f4a80Core *)&g_d3dCoreGrab;
    core->FUN_0052d130(0, 1);
    core->FUN_0052d130(0, 2);
    core->FUN_0052d130(0, 3);
    core->SetDepthSurfaceFrom(0);
    Unk6f6e20Tex *t = (Unk6f6e20Tex *)g_unk00b10ad8;
    for (i32 i = 0; t != (Unk6f6e20Tex *)g_unk00b10ad8 + 32; i++, t++) {
      if (g_unk0299656c[i] && t->f0 && t->f34 <= t->f30) {
        for (u16 l = 0; l != t->levels; l++) {
          ((NUATTACH_s *)&raw)->Unk006e85e0((nueffecttex_s *)t, l, 0);
          core->FUN_0052d130(&raw, 0);
          PCDeviceClear(0, 0, 1, 0, 1.0f, 0);
        }
      }
    }
    Unk6f6e20Tex *s0 = (Unk6f6e20Tex *)raw.f0;
    if (!s0 || s0->pad0c[0x1c] == 0) {
      Unk6f6e20Com *c = (Unk6f6e20Com *)raw.f8;
      if (c) {
        c->vtbl->Release(c);
        s0 = (Unk6f6e20Tex *)raw.f0;
      }
      raw.f8 = 0;
    }
    if (s0 && raw.f4) {
      FUN_006e47f0(s0);
    }
    PcSurfaceRegistry[raw.registry_index] = 0;
  }
}

struct Unk6f6f50Tex {
  char pad[0x38];
};
// GLOBAL: LEGOBATMAN 0x009a18e8
extern u32 g_unk009a18e8;
// GLOBAL: LEGOBATMAN 0x009a18ec
extern u32 g_unk009a18ec;
extern Unk6f6f50Tex g_unk00b10ad8_v[32];
// GLOBAL: LEGOBATMAN 0x029dcc0c
extern Unk6f6f50Tex *g_unk029dcc0c;
extern void FUN_006ffb10(u32 a, u32 b);
extern void FUN_006e4eb0(Unk6f6f50Tex *t, u32 w, u32 h, i32 l, i32 a, i32 b,
                         i32 c);
void Unk_006e40d0(void);

static Unk6f6f50Tex *Alloc6f6f50() {
  for (int i = 0; i != 32; i++) {
    if (g_unk0299656c[i] == 0) {
      g_unk0299656c[i] = 1;
      return &g_unk00b10ad8_v[i];
    }
  }
  Unk_006e40d0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006f6f50
void FUN_006f6f50(u32 a, u32 b) {
  Unk6f6f50Tex *t;
  g_unk009a18e8 = a;
  if (a >= 0x200)
    g_unk009a18e8 = 0x200;
  g_unk009a18ec = b;
  if (b >= 0x200)
    g_unk009a18ec = 0x200;
  if ((g_unk009d091c & 2) || (g_unk009d091c & 0x100)) {
    u32 p = 1;
    u32 q = 1;
    for (;;) {
      u32 m = a < 0x200 ? a : 0x200;
      if (p > m)
        break;
      p += p;
    }
    g_unk009a18e8 = p >> 1;
    for (;;) {
      u32 m = b < 0x200 ? b : 0x200;
      if (q > m)
        break;
      q += q;
    }
    g_unk009a18ec = q >> 1;
  }
  FUN_006ffb10(a, b);
  t = Alloc6f6f50();
  FUN_006e4eb0(t, g_unk009a18e8, g_unk009a18ec, 0, 1, 0, 2);
  g_unk029dcc08 = (nueffecttex_s *)t;
  t = Alloc6f6f50();
  FUN_006e4eb0(t, a, b, 1, 1, 0, 2);
  g_unk029dcc0c = t;
}

// FUNCTION: LEGOBATMAN 0x006f7a40
NuMainFilter::NuMainFilter() {
  if (!g_unk0094c0bb)
    program_scale = 0.25f;
}

// FUNCTION: LEGOBATMAN 0x006f7ab0
bool NuMainFilterGen::isEnabled() { return active_filter_count != 0; }

// STUB: LEGOBATMAN 0x006f7ac0
NuMainFilter::~NuMainFilter() {}

// FUNCTION: LEGOBATMAN 0x006f8210
void NuMotionAccumFilter::initTextureResources(i32 width, i32 height) {
  NuMotionAccumFilterGen::initTextureResources(width, height);
  texture = NuEffectTexCreate2D(width, height, 1, 1, 2);
}

struct Pair8 {
  u32 a;
  u32 b;
};

struct PairIterPostInc {
  struct View {
    char pad0[8];
    Pair8 *end;
  } *container;
  Pair8 *ptr;
  PairIterPostInc PostInc(int);
};

struct DebrisFrame { // 0x28
  NUVEC position;    // 0x00
  NUVEC corner2;     // 0x0c
  NUVEC corner1;     // 0x18
  u32 colour;        // 0x24
};
struct DebrisPartHeader {
  u8 pad0[0x10];
  f32 gravity; // 0x10
  u8 pad14[0x28 - 0x14];
  f32 u0; // 0x28
  f32 v0; // 0x2c
  f32 u1; // 0x30
  f32 v1; // 0x34
  u8 pad38[0x4c - 0x38];
  DebrisFrame frames[1]; // 0x4c
};
struct DebrisParticle { // 0x20
  NUVEC position;       // 0x00
  f32 start_time;       // 0x0c
  NUVEC momentum;       // 0x10
  f32 inverse_lifetime; // 0x1c
};
struct DebrisChunk {
  u8 pad0[0x20];
  DebrisParticle particles[32];
};
struct DebrisMaterial {
  u8 pad0[0x99];
  u8 kind;
};
struct DebrisVertex { // 0x18
  NUVEC position;
  u32 colour;
  f32 u;
  f32 v;
};
struct DebrisPacket { // 0x14
  u8 use_system_memory;
  u8 pad1[3];
  u32 buffer_index;
  i32 first_vertex;
  i32 vertex_count;
  void *material;
};
struct DebrisPlane {
  f32 x, y, z, w;
};

void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);
void NuRndrParticleSetRepeat(NUVEC *position);
i32 FUN_006ee460(void);

// GLOBAL: LEGOBATMAN 0x00b097c8
extern NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOBATMAN 0x00b111d8
extern DebrisPlane NuRndr_DebrisPlane;
// GLOBAL: LEGOBATMAN 0x029dcd10
extern u32 NuDebrisCurrentBufferIndex;
// GLOBAL: LEGOBATMAN 0x029dcd14
extern i32 NuDebrisUseSystemMemory;
// GLOBAL: LEGOBATMAN 0x029dcd18
extern u32 NuDebrisCurrentVertexCount;
// GLOBAL: LEGOBATMAN 0x029dcd24
extern DebrisVertex *NuDebrisVertexData;
// GLOBAL: LEGOBATMAN 0x029dcd28
extern DebrisPacket *NuDebrisCurrentPacket;
// GLOBAL: LEGOBATMAN 0x029dcd30
extern u32 NuDebrisFrameVertexCount;

// STUB: LEGOBATMAN 0x006f9d80
void FUN_006f9d80(DebrisPartHeader *header, DebrisChunk *chunk,
                  DebrisMaterial *material, f32 time, NUMTX *matrix,
                  i32 particle_type, f32 unused_a, f32 unused_b, f32 unused_c,
                  f32 near_clip) {
  f32 u0;
  f32 v0;
  f32 u1;
  f32 v1;
  i32 i;
  u32 emitted = 0;
  if (material->kind == 0x97) {
    u0 = 0.0f;
    u1 = 1.0f;
    v1 = 1.0f;
    v0 = 0.0f;
  } else {
    u0 = header->u0;
    u1 = header->u1;
    v0 = header->v0;
    v1 = header->v1;
  }
  for (i = 0; i != 32; ++i) {
    DebrisParticle *particle = &chunk->particles[i];
    f32 age = time - particle->start_time;
    f64 scaled = age * particle->inverse_lifetime;
    u32 frame_index = (u32)scaled;
    if (frame_index < 63) {
      f32 fraction = (f32)(scaled - (f32)frame_index);
      f32 distance;
      DebrisFrame *first = &header->frames[frame_index];
      NUVEC position;
      NUVEC rotated;
      NUVEC corners[4];
      NUVEC *corner;
      i32 count;
      u32 colour;
      u32 index;
      position.x = particle->position.x + particle->momentum.x * age;
      position.y = (f32)(particle->position.y + particle->momentum.y * age +
                         header->gravity * age * age * (f64)0.945f);
      position.z = particle->position.z + particle->momentum.z * age;
      rotated.x = position.x * matrix->m00 + position.y * matrix->m10 +
                  position.z * matrix->m20;
      rotated.y = position.x * matrix->m01 + position.y * matrix->m11 +
                  position.z * matrix->m21;
      rotated.z = position.x * matrix->m02 + position.y * matrix->m12 +
                  position.z * matrix->m22;
      NuRndr_DebrisMtx.m30 = rotated.x + matrix->m30;
      NuRndr_DebrisMtx.m31 = rotated.y + matrix->m31;
      NuRndr_DebrisMtx.m32 = rotated.z + matrix->m32;
      if (particle_type == 6 || particle_type == 7) {
        NuRndrParticleSetRepeat((NUVEC *)&NuRndr_DebrisMtx.m30);
      }
      distance = NuRndr_DebrisPlane.y * NuRndr_DebrisMtx.m31 +
                 NuRndr_DebrisPlane.x * NuRndr_DebrisMtx.m30 +
                 NuRndr_DebrisPlane.z * NuRndr_DebrisMtx.m32 +
                 NuRndr_DebrisPlane.w;
      if (distance < near_clip) {
        continue;
      }
      if (NuDebrisCurrentVertexCount + emitted + 6 > NuDebrisMaxVertexCount) {
        Unk006f16d0Cursor *buffer;
        DebrisPacket *packet;
        NuDebrisCurrentPacket->vertex_count += (i32)emitted;
        NuDebrisFrameVertexCount += emitted;
        emitted = 0;
        if (FUN_006ee460() == 0) {
          return;
        }
        g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15);
        buffer = g_unk029f3d18;
        packet = (DebrisPacket *)buffer->p;
        packet->material = NuDebrisCurrentPacket->material;
        packet->buffer_index = NuDebrisCurrentBufferIndex;
        packet->use_system_memory = (u8)NuDebrisUseSystemMemory;
        packet->first_vertex = (i32)NuDebrisCurrentVertexCount;
        packet->vertex_count = 0;
        buffer->p += sizeof(*packet);
        NuDebrisCurrentPacket = packet;
        AddParticleGroupToDisplayList((PartPacket_s *)packet);
      }
      corners[0].x = first[1].position.x * fraction +
                     first->position.x * (1.0f - fraction);
      corners[0].y = first[1].position.y * fraction +
                     first->position.y * (1.0f - fraction);
      corners[0].z = first[1].position.z * fraction +
                     first->position.z * (1.0f - fraction);
      corners[1].x =
          first[1].corner1.x * fraction + first->corner1.x * (1.0f - fraction);
      corners[1].y =
          first[1].corner1.y * fraction + first->corner1.y * (1.0f - fraction);
      corners[1].z =
          first[1].corner1.z * fraction + first->corner1.z * (1.0f - fraction);
      corners[2].x =
          first[1].corner2.x * fraction + first->corner2.x * (1.0f - fraction);
      corners[2].y =
          first[1].corner2.y * fraction + first->corner2.y * (1.0f - fraction);
      corners[2].z =
          first[1].corner2.z * fraction + first->corner2.z * (1.0f - fraction);
      corners[3].x = (corners[1].x - corners[2].x) + corners[0].x;
      corners[3].y = (corners[1].y - corners[2].y) + corners[0].y;
      corners[3].z = (corners[1].z - corners[2].z) + corners[0].z;
      corner = corners;
      for (count = 4; count != 0; --count) {
        NuVecMtxTransform(corner, corner, &NuRndr_DebrisMtx);
        ++corner;
      }
      colour = first->colour;
      index = NuDebrisCurrentVertexCount + emitted;
      NuDebrisVertexData[index].position = corners[0];
      NuDebrisVertexData[index].colour = colour;
      NuDebrisVertexData[index].u = u0;
      NuDebrisVertexData[index].v = v1;
      NuDebrisVertexData[index + 1].position = corners[2];
      NuDebrisVertexData[index + 1].colour = colour;
      NuDebrisVertexData[index + 1].u = u1;
      NuDebrisVertexData[index + 1].v = v1;
      NuDebrisVertexData[index + 2].position = corners[1];
      NuDebrisVertexData[index + 2].colour = colour;
      NuDebrisVertexData[index + 2].u = u1;
      NuDebrisVertexData[index + 2].v = v0;
      NuDebrisVertexData[index + 3].position = corners[0];
      NuDebrisVertexData[index + 3].colour = colour;
      NuDebrisVertexData[index + 3].u = u0;
      NuDebrisVertexData[index + 3].v = v1;
      NuDebrisVertexData[index + 4].position = corners[1];
      NuDebrisVertexData[index + 4].colour = colour;
      NuDebrisVertexData[index + 4].u = u1;
      NuDebrisVertexData[index + 4].v = v0;
      NuDebrisVertexData[index + 5].position = corners[3];
      NuDebrisVertexData[index + 5].colour = colour;
      NuDebrisVertexData[index + 5].u = u0;
      NuDebrisVertexData[index + 5].v = v0;
      emitted += 6;
    }
  }
  NuDebrisCurrentPacket->vertex_count += (i32)emitted;
  NuDebrisCurrentVertexCount += emitted;
  NuDebrisFrameVertexCount += emitted;
}

// FUNCTION: LEGOBATMAN 0x006fa2d0
PairIterPostInc PairIterPostInc::PostInc(int) {
  PairIterPostInc tmp = *this;
  if (container == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    __invalid_parameter_noinfo();
  }
  ++ptr;
  return tmp;
}

struct PairIterPostInc2 {
  struct View {
    char pad0[8];
    Pair8 *end;
  } *container;
  Pair8 *ptr;
  PairIterPostInc2 PostInc(int);
};

// FUNCTION: LEGOBATMAN 0x006fa310
PairIterPostInc2 PairIterPostInc2::PostInc(int) {
  PairIterPostInc2 tmp = *this;
  if (container == 0) {
    __invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    __invalid_parameter_noinfo();
  }
  ++ptr;
  return tmp;
}

// FUNCTION: LEGOBATMAN 0x006fa470
void FUN_006fa470(Pair8 *first, Pair8 *last, const Pair8 *value) {
  while (first != last) {
    *first = *value;
    ++first;
  }
}

struct Pair8B {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006fa4a0
void FUN_006fa4a0(Pair8B *first, Pair8B *last, const Pair8B *value) {
  while (first != last) {
    *first = *value;
    ++first;
  }
}

// FUNCTION: LEGOBATMAN 0x006fa4d0
void FillPairs(u32 *dest, u32 count, u32 *src) {
  for (; count > 0; --count, dest += 2) {
    if (dest) {
      dest[0] = src[0];
      dest[1] = src[1];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006fa500
void FillPairs2(u32 *dest, u32 count, u32 *src) {
  for (; count > 0; --count, dest += 2) {
    if (dest) {
      dest[0] = src[0];
      dest[1] = src[1];
    }
  }
}

struct NUNATIVETEX;
i32 NuTexRegisterDimensions(NUNATIVETEX *tex);

struct Unk006fa630Item {
  i32 f0;
  i32 f4;
  u32 f8[4];
  i32 f18;
  char pad1c[0x74 - 0x1c];
  i32 f74;
  i32 f78;
  i32 f7c;
  i32 f80;
  i32 f84;
  char pad88[0x90 - 0x88];
};
struct Unk006fa630Src {
  i32 f0;
  u16 f4;
  u16 f6;
};

// FUNCTION: LEGOBATMAN 0x006fa630
i32 FUN_006fa630(Unk006fa630Src *src) {
  Unk006f6a30Pool *pool = (Unk006f6a30Pool *)g_Unk029dd080;
  Unk006fa630Item *item = (Unk006fa630Item *)pool->Alloc();
  item->f80 = (i32)src;
  item->f84 = NuTexRegisterDimensions((NUNATIVETEX *)item);
  if (item->f84 == 0) {
    pool->Free((Unk006f6a30Item *)item);
    return 0;
  }
  item->f0 = src->f4;
  item->f4 = src->f6;
  item->f18 = 1;
  memset(item->f8, 0, sizeof(item->f8));
  item->f74 = 0;
  item->f78 = 0;
  item->f7c = src->f0;
  return item->f84;
}

struct nushaderprogram_s;
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c;
extern "C" void PCDeviceStretchRect(void *src, const void *src_rect, void *dst,
                                    const void *dst_rect, i32 filter);
void FUN_007000d0(void *info, void *src, void *tex0, i32 nib,
                  nushaderprogram_s *shaders, void *tex1);

struct NuPostFilter {
  static void copy(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3,
                   nushaderprogram_s *a4, nueffecttex_s *a5);
};

// STUB: LEGOBATMAN 0x006fa6d0
void NuPostFilter::copy(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3,
                        nushaderprogram_s *a4, nueffecttex_s *a5) {
  if (a4 == g_unk029f3e2c) {
    static PC_EFFECT_SURFACE s_src;
    static PC_EFFECT_SURFACE s_dst;
    ((NUATTACH_s *)&s_src)->Unk006e85e0(a2, a3, 0);
    ((NUATTACH_s *)&s_dst)->Unk006e85e0(a0, a1, 0);
    PCDeviceStretchRect((void *)s_src.f8, 0, (void *)s_dst.f8, 0,
                        (s_src.f14 != s_dst.f14 || s_src.f16 != s_dst.f16) ? 2
                                                                           : 0);
  } else {
    FUN_007000d0(a0, (void *)a1, a2, a3, a4, a5);
  }
}
