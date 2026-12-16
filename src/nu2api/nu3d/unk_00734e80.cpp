// nu2api/nu3d, file unknown: NuMotionFilterGen::initResources (RTTI vtable
// 0x89842c slot 1; Mac binds four shader parameters by name).

#include "../nucore/common.h"

struct NuFramebuffer;
struct NuProxyAttachment;

// 12-byte port entry; only the reference count is evidenced.
struct NuDataPortEntry {
  u32 u00;
  u32 u04;
  i32 refs; // 0x08
};

// Entries first.
class NuDataPortManager {
public:
  i32 registerPort(char const *name, void *data);

  NuDataPortEntry ports[1];
};

// Mac NuDataPort<T>: {index, manager}; the Mac assert in unregister is
// compiled out here.
template <class T> class NuDataPort {
public:
  ~NuDataPort() {
    if (index >= 0)
      unregister();
  }
  NuDataPortEntry *unregister() {
    NuDataPortEntry *e = &manager->ports[index];
    e->refs += -1;
    return e;
  }
  void registerData(char const *name, T data, NuDataPortManager &mgr) {
    if (index >= 0)
      unregister();
    manager = &mgr;
    index = mgr.registerPort(name, data);
  }

  i32 index;                  // 0x00
  NuDataPortManager *manager; // 0x04
};

// GLOBAL: LEGOBATMAN 0x029f82f0
extern NuDataPortManager g_unk029f82f0; // the data port manager

struct NuMotionFilterGen {
  virtual ~NuMotionFilterGen();
  virtual void initResources();
  virtual void destroyResources();

  u8 pad04[8 - 4];
  NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
  NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
  NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
  NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
};

void NuVpSetPosition2(f32 x, f32 y);

extern i32 PS2_VCNTR_X;

extern i32 PS2_VREZ_W;

extern i32 PS2_REZ_W;

extern i32 PS2_VCNTR_Y;

static f32 NuFdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f) {
    return 0.0f;
  }
  return a / b;
}

extern i32 PS2_VREZ_H;

extern i32 PS2_REZ_H;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007326e0
void NuVpSetPosition(f32 x, f32 y) {
  f32 pixel_height = (f32)PS2_REZ_H;
  f32 virtual_height = (f32)PS2_VREZ_H;
  f32 y_ratio = NuFdiv(pixel_height, virtual_height);
  f32 y_offset = (f32)((f64)y * 0.0625 - ((f32)PS2_VCNTR_Y - (PS2_REZ_H >> 1)));
  f32 new_y = NuFdiv(y_offset, y_ratio);
  f32 pixel_width = (f32)PS2_REZ_W;
  f32 virtual_width = (f32)PS2_VREZ_W;
  f32 x_ratio = NuFdiv(pixel_width, virtual_width);
  f32 x_offset = (f32)((f64)x * 0.0625 - ((f32)PS2_VCNTR_X - (PS2_REZ_W >> 1)));
  f32 new_x = NuFdiv(x_offset, x_ratio);
  NuVpSetPosition2(new_x, new_y);
}

void NuVpSetSize2(f32 width, f32 height);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00732840
void NuVpSetSize(f32 width, f32 height) {
  f32 new_height = (height * 0.0625) / ((f64)PS2_REZ_H / PS2_VREZ_H);
  f32 new_width = (width * 0.0625) / ((f64)PS2_REZ_W / PS2_VREZ_W);
  NuVpSetSize2(new_width, new_height);
}

// FUNCTION: LEGOBATMAN 0x00734e80
void NuMotionFilterGen::initResources() {
  out_framebuffer.registerData("postEffect.outFramebuffer", 0, g_unk029f82f0);
  color_buffer.registerData("postEffect.colorBuffer", 0, g_unk029f82f0);
  velocity_buffer.registerData("postEffect.velocityBuffer", 0, g_unk029f82f0);
  depth_buffer.registerData("postEffect.depthBuffer", 0, g_unk029f82f0);
}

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
  void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void AddOccluder(const NUVEC *, f32);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsInitialized();
  bool IsActive();
  void SetOccluderDotThreshold(f32 threshold);
  void SetOccluderScreenThreshold(f32 threshold);
  OccluderSet *GetCurrentSet();
  void SetEnabled(bool value);
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00734fb0
void OcclusionManager::Init(u32 capacity, VARIPTR *buffer, VARIPTR buffer_end) {
  if (capacity != 0) {
    sets[0].Init(capacity, buffer, buffer_end);
    sets[1].Init(capacity, buffer, buffer_end);
    occluder_dot_threshold = 0.3f;
    building_set = &sets[0];
    current_set = &sets[1];
    occluder_screen_threshold = -1.0f;
    initialized = true;
    enabled = true;
  }
}

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags);

extern u32 NuQFntMode;

extern VUFNT *system_qfont;

extern OcclusionManager g_OcclusionManager;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735100
extern "C" i32 NuOcclusionManagerIsOccludedSphere(const NUVEC *center,
                                                  f32 radius) {
  return g_OcclusionManager.IsOccludedSphere(center, radius) ? 1 : 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735120
extern "C" i32 NuOcclusionManagerIsOccludedOBB(const NUVEC *minimum,
                                               const NUVEC *maximum,
                                               const NUMTX *matrix) {
  return g_OcclusionManager.IsOccludedOBB(minimum, maximum, matrix) ? 1 : 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737930
void NuQFntPrintCharWHook(void *, VUFNT *font, u16 *text, u32 flags) {
  NuQFntPrintCharW(font, text, flags);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737950
void NuQFntPrintW(VUFNT *font, u16 *text) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    NuQFntPrintCharW(font, text, NuQFntMode);
  }
}

void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737980
void NuQFntPrintU(VUFNT *font, char *text) {
  u16 encoded[1024];
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL && text != NULL) {
    NuQFntUTF8toQCode(font, text, encoded);
    NuQFntPrintCharW(font, encoded, NuQFntMode);
  }
}

#include "nuspecial.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *,
                                   f32);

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
typedef struct ANI3_SCALEMIN { // size 0x8
  f32 scale;                   // 0x0
  f32 minimum;                 // 0x4
} ANI3_SCALEMIN;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_HEADER { // size 0x3c
  i32 magic;                 // 0x00
  u16 node_count;            // 0x04
  u16 key_count;             // 0x06
  u16 key_stride;            // 0x08
  u16 frame_count;           // 0x0a
  u16 curve_count;           // 0x0c
  u16 first_frame;           // 0x0e
  u8 end_frame;              // 0x10
  u8 constant_index;         // 0x11
  u8 fixed_up;               // 0x12 (pointers fixed up after loading)
  u8 format_flags;           // 0x13
  u16 next_block;            // 0x14
  u16 declared_end_frame;    // 0x16
  u8 pad_18[4];              // 0x18
  f32 minimum;               // 0x1c
  f32 scale;                 // 0x20
  ANI3_SCALEMIN *scale_min;  // 0x24
  i16 *constants;            // 0x28
  u16 *curve_types;          // 0x2c
  u8 *keys;                  // 0x30
  u8 *node_flags;            // 0x34
  void *extra_data;          // 0x38
} ANI3_HEADER;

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

void NuHGobjEvalAnim2Root(NUHGOBJ_EVAL *, ANI3_HEADER *, f32, i32,
                          NUHGOBJ_JOINT_OVERRIDE *, struct numtx_s *,
                          ANI3_ROOT_CALLBACK, void *);

extern i32 g_unk029f3f38;
extern i32 g_unk029f3f40;
extern i32 g_unk029edb20[16];

// FUNCTION: LEGOBATMAN 0x00737c00
void NuQFntPrint2dU(VUFNT *font, char *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = g_unk029f3f38;
  }
  g_unk029f3f38 = 2;
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    g_unk029f3f38 = g_unk029edb20[--g_unk029f3f40];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737d30
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time,
                      i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices) {
  NuHGobjEvalAnim2Root(object, animation, time, override_count, overrides,
                       matrices, NULL, NULL);
}
