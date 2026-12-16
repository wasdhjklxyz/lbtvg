// nu2api/nu3d, file unknown: NuMotionFilterGen::initResources (RTTI vtable
// 0x89842c slot 1; Mac binds four shader parameters by name).

#include "../nucore/common.h"
#include <stdarg.h>
#include <stdio.h>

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

void FUN_00728460(int);

void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag);

// FUNCTION: LEGOBATMAN 0x007328a0
void FUN_007328a0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d) {
  FUN_0071ddc0(p, r, a, b, c, d, 0);
}

// FUNCTION: LEGOBATMAN 0x007329e0
void FUN_007329e0(int *obj, int idx) {
  if (obj != 0) {
    if (obj[idx] > 0) {
      FUN_00728460(obj[idx]);
      obj[idx] = -1;
      obj[0x10] = 0;
    }
    if (obj[0x11] != 0) {
      FUN_00728460(obj[idx + 8]);
      obj[idx + 8] = -1;
      obj[0x11] = 0;
    }
  }
}

struct RefEntry734e20 {
  i32 a;
  i32 b;
  i32 cnt;
};

struct Obj734e20 {
  void *vtbl;
  i32 pad4;
  i32 i8;
  RefEntry734e20 *a8;
  i32 i10;
  RefEntry734e20 *a10;
  i32 i18;
  RefEntry734e20 *a18;
  i32 i20;
  RefEntry734e20 *a20;
  void Release();
};

extern void *DAT_0089766c;

struct DrawBucket007330f0 {
  i32 n0;
  void **l0;
  i32 n1;
  void **l1;
};
extern i32 g_unk029f45f4;
extern DrawBucket007330f0 *g_unk029f4594[];
void NuThreadCriticalSectionBegin(i32 cs);
void NuThreadCriticalSectionEnd(i32 cs);
void NuDisplayListDrawItems(void *items);

// STUB: LEGOBATMAN 0x007330f0
void DrawBucketFlush_007330f0(i32 idx, u8 flag) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  DrawBucket007330f0 **slot = &g_unk029f4594[idx];
  i32 n;
  void **list;
  if (flag) {
    n = (*slot)->n1;
    list = (*slot)->l1;
  } else {
    n = (*slot)->n0;
    list = (*slot)->l0;
  }
  i32 i = 0;
  if (n != 0) {
    do {
      NuDisplayListDrawItems(((void **)list[i])[1]);
      i++;
    } while (i != n);
  }
  if (!flag) {
    NuDisplayListDrawItems((char *)*slot + 0x10);
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct Pool00734d00 {
  char items[0x2d00];
  char bits[0x20];
  i32 next;
  void *Alloc();
};

struct Unk734c60Entry {
  i32 a, b, count;
};

struct Unk734c60Table {
  i32 FUN_007022b0(const char *name, i32 value);
};

struct Unk734c60Holder {
  i32 idx;
  Unk734c60Entry *entries;
  void Set(const char *name, i32 value, Unk734c60Table *table);
  void Set2(const char *name, i32 value, Unk734c60Table *table);
};

struct NuTexDim734bd0 {
  char pad0[0x18];
  i32 ref_count;
};
struct NuTex734bd0;
extern NuTexDim734bd0 **g_unk029f1884;
void *FUN_006f3890(i32 id);
void FUN_006e47f0(void *p);
void FUN_006e61e0(NuTexDim734bd0 *p);

// FUNCTION: LEGOBATMAN 0x00734bd0
void NuTexDestroyId(i32 texture_id) {
  if (texture_id == 0) {
    return;
  }
  bool persistent = false;
  if (texture_id > 0) {
    NuTexDim734bd0 *dimensions = g_unk029f1884[texture_id - 1];
    persistent = dimensions != 0 && dimensions->ref_count == -1;
  }
  if (!persistent) {
    void *render_texture = FUN_006f3890(texture_id);
    if (render_texture != 0) {
      FUN_006e47f0(render_texture);
    }
    FUN_006e61e0(g_unk029f1884[texture_id - 1]);
  }
  g_unk029f1884[texture_id - 1] = 0;
}

// FUNCTION: LEGOBATMAN 0x00734c60
void Unk734c60Holder::Set(const char *name, i32 value, Unk734c60Table *table) {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
  entries = (Unk734c60Entry *)table;
  idx = table->FUN_007022b0(name, value);
}

// FUNCTION: LEGOBATMAN 0x00734cc0
void Unk734c60Holder::Set2(const char *name, i32 value, Unk734c60Table *table) {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
  entries = (Unk734c60Entry *)table;
  idx = table->FUN_007022b0(name, value);
}
// FUNCTION: LEGOBATMAN 0x00734d00
void *Pool00734d00::Alloc() {
  i32 i;
  for (i = next; i < 0xf0; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  for (i = 0; i < next; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00734e20
void Obj734e20::Release() {
  RefEntry734e20 *p;
  i32 d = -1;
  if (i20 >= 0) {
    a20[i20].cnt += d;
    p = &a20[i20];
  }
  if (i18 >= 0) {
    a18[i18].cnt += d;
    p = &a18[i18];
  }
  if (i10 >= 0) {
    a10[i10].cnt += d;
    p = &a10[i10];
  }
  if (i8 >= 0) {
    a8[i8].cnt += d;
    p = &a8[i8];
  }
  vtbl = &DAT_0089766c;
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
  u8 unknown_10[4];                     // 0x10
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

extern NUMTX vmtx;
extern NUMTX g_unk009a6fd0;

// FUNCTION: LEGOBATMAN 0x00735020
bool OcclusionManager::IsOccludedSphere(const NUVEC *center, f32 radius) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&vmtx, &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedSphere(center, radius);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00735080
bool OcclusionManager::IsOccludedOBB(const NUVEC *a, const NUVEC *b,
                                     const NUMTX *m) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&vmtx, &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedOBB(a, b, m);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x007350e0
extern "C" void NuOcclusionManagerInit(u32 capacity, VARIPTR *buffer,
                                       VARIPTR buffer_end) {
  g_OcclusionManager.Init(capacity, buffer, buffer_end);
}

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

extern "C" void *NuPtrBlockFix(void *block);
extern void FUN_0070b740(void *a, u32 base, u32 extra);
extern void *FUN_0072c390(void *h, u32 base, i32 mode, u32 extra);
extern void Unk_006fceb0(void);

struct Hdr00737650 {
  u32 a;
  u32 off;
  u8 *ptr;
};

// FUNCTION: LEGOBATMAN 0x00737650
void *FUN_00737650(u16 tag, Hdr00737650 **pp) {
  Hdr00737650 *p = *pp;
  u32 a = p->a;
  if ((p->off & 0xffffff00) == 0x414e4900) {
    return NuPtrBlockFix(p);
  }
  if ((a & 0xffffff00) == 0x414e4900) {
    FUN_0070b740(p, (u32)p, 0);
    return p;
  }
  if (a != 2) {
    Unk_006fceb0();
  }
  u32 base = (u32)p - p->off;
  (*pp)->ptr = (u8 *)FUN_0072c390(p->ptr, base, 0, 0);
  *(u16 *)((*pp)->ptr + 0xa) = tag;
  (*pp)->off = (u32)*pp;
  return (*pp)->ptr;
}

extern void FUN_0072d640(i32 a, i32 b, f32 c, i32 d);

extern "C" i32 NuFileOpen(char *path, i32 mode);
extern "C" __int64 NuFileOpenSize(i32 id);
extern "C" void NuFileClose(i32 file);
extern "C" i32 NuFileRead(i32 file, void *buf, i32 size);
extern void FUN_006fcea0(...);
extern void FUN_006fcec0(...);

// STUB: LEGOBATMAN 0x00737780
void *FUN_00737780(i32 a, i32 b, i32 c, i32 *out) {
  u32 *cursor = (u32 *)b;
  u32 limit = (u32)c;
  *out = 0;
  u32 start = *cursor;
  u8 *buf;
  i32 size;
  i32 f;
  if (start < limit && start != 0 && limit != 0) {
    f = NuFileOpen((char *)a, 0);
    if (f == 0) {
      FUN_006fcec0(a);
      return 0;
    }
    size = (i32)NuFileOpenSize(f);
    u32 al = *cursor + 0xf;
    u32 end = (al & 0xfffffff0) + size;
    buf = (u8 *)(al & 0xfffffff0);
    *cursor = end;
    if (*cursor > limit) {
      FUN_006fcea0(a);
      *cursor = start;
      NuFileClose(f);
      return 0;
    }
    NuFileRead(f, buf, size);
    NuFileClose(f);
    if ((*(u32 *)(buf + 4) & 0xffffff00) == 0x414e4900) {
      void *r = NuPtrBlockFix(buf);
      *out = (i32)r;
      return r;
    }
    *out = (i32)buf;
    return FUN_00737650(size, (Hdr00737650 **)out);
  }
  FUN_006fcea0(a, start, limit);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00737910
void FUN_00737910(i32 a, i32 b, f32 c, i32 d) { FUN_0072d640(a, b, c, d); }

// FUNCTION: LEGOBATMAN 0x00737880
void FUN_00737880(i32 a, i32 b, i32 c) {
  i32 v = 0;
  FUN_00737780(a, b, c, &v);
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

// FUNCTION: LEGOBATMAN 0x007379f0
void NuQFntPrintVU(VUFNT *font, const char *fmt, va_list args) {
  char buf[0x400];
  vsprintf(buf, fmt, args);
  NuQFntPrintU(font, buf);
}

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);
f32 FUN_007106b0(VUFNT *font, char *text);

// FUNCTION: LEGOBATMAN 0x00737a50
void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format,
                   ...) {
  char text[1024];
  va_list arguments;
  i32 width;
  i32 left;

  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = g_unk029f3f38;
  }
  g_unk029f3f38 = 2;
  va_start(arguments, format);
  vsprintf(text, format, arguments);
  va_end(arguments);
  width = (i32)FUN_007106b0(font, text);
  switch (alignment) {
  case 0x10:
    left = x;
    break;
  case 0x20:
    left = x - width;
    break;
  case 0x40:
    left = x - width / 2;
    break;
  default:
    left = x;
    break;
  }
  {
    VUFNT *f = font;
    if (f == NULL) {
      f = system_qfont;
    }
    if (f != NULL) {
      void *stream;
      if (g_unk029f3f38 & 2) {
        stream = NULL;
      } else {
        stream = (char *)*(void **)((char *)f + 0x40) + 4;
      }
      NuQFntMoveRS(stream, f, (f32)left, (f32)y, 0.0f);
    }
  }
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    g_unk029f3f38 = g_unk029edb20[--g_unk029f3f40];
  }
}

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

struct Unk7386c0 {
  void FUN_00734e20();
  Unk7386c0 *FUN_007386c0(unsigned int flags);
};

extern void FUN_0073d2ca(void *p);

extern void NuRndrEndScene(void);

void FUN_006fceb0(void);
void FUN_0072ee60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i, i32 j, i32 k);

// FUNCTION: LEGOBATMAN 0x00737d60
void FUN_00737d60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i) {
  if ((*b & 0xffffff00) == 0x414e4900) {
    FUN_0072ee60(a, b, c, d, e, f, g, h, i, 0, 0);
    return;
  }
  FUN_006fceb0();
}

// FUNCTION: LEGOBATMAN 0x00737e10
void FUN_00737e10(void) { NuRndrEndScene(); }

struct Unk00737dc0Scene {
  i32 scene_id;
  char pad4[0x34];
  i32 dyn_light_count;
  char pad3c[0x25c - 0x3c];
};
extern Unk00737dc0Scene g_unk029f2b30;
extern Unk00737dc0Scene g_unk029e3dc0[];
extern i32 g_unk029df988;
i32 FUN_00732d50(void);

// FUNCTION: LEGOBATMAN 0x00737dc0
void NuRndrEndScene(void) {
  i32 scene_id = FUN_00732d50();
  g_unk029f2b30.scene_id = scene_id;
  if (g_unk029f2b30.dyn_light_count != 0 && scene_id != -1) {
    g_unk029f2b30.scene_id = -1;
  }
  g_unk029e3dc0[g_unk029df988] = g_unk029f2b30;
  g_unk029df988 += 1;
}

struct Unk7380a0Cam {
  char pad0[0x1c];
  i32 f1c;
};
struct Unk7380a0Inner {
  i32 f0;
  char pad4[4];
  Unk7380a0Cam *cam;
  char padc[0x14 - 0xc];
  i32 f14;
  i32 f18;
  char pad1c[0x20 - 0x1c];
  i32 f20;
  i32 f24;
  u32 f28;
};
struct Unk7380a0Obj {
  char pad0[0x1c];
  i32 f1c;
  char pad20[0x120 - 0x20];
  Unk7380a0Inner inner;
};
extern i32 g_unk009a6eb8;
extern i32 g_unk009a7210;
extern i32 g_unk009a7214;
extern void *g_unk029f3fac;
extern i32 g_unk029f3fb8;
extern i32 g_unk029f3d90;
void SetCameraUnk716b20(void *cam);
void FUN_00731560(void *);
void NuVisiInstTree(void *result, void *scene);
void FUN_006f1e80(i32 a);

// STUB: LEGOBATMAN 0x007380a0
void *FUN_007380a0(i32 unused, Unk7380a0Obj *obj) {
  Unk7380a0Inner *in;
  if (obj == 0 || g_unk009a6eb8 == 0) {
    return 0;
  }
  SetCameraUnk716b20(g_unk029f3fac);
  in = &obj->inner;
  in->f20 = 0;
  in->f24 = 0;
  if (in->cam != 0) {
    in->f0 = in->cam->f1c;
  } else {
    in->f0 = obj->f1c;
  }
  in->f28 &= 0xffffffea;
  if (in->f18 != 0 && g_unk009a7214 != 0) {
    FUN_00731560(obj);
  } else if (in->f14 != 0 && g_unk009a7210 != 0) {
    in->f20 = (i32)obj;
    NuVisiInstTree(in, obj);
    in->f28 |= 1;
  }
  if (g_unk029f3fb8 == 1) {
    FUN_006f1e80((i32)&g_unk029f3d90);
  }
  return in;
}

// FUNCTION: LEGOBATMAN 0x007386c0
Unk7386c0 *Unk7386c0::FUN_007386c0(unsigned int flags) {
  FUN_00734e20();
  if (flags & 1) {
    FUN_0073d2ca(this);
  }
  return this;
}

struct Unk738b70 {
  void FUN_00734e20();
  Unk738b70 *FUN_00738b70(unsigned int flags);
};

// FUNCTION: LEGOBATMAN 0x00738b70
Unk738b70 *Unk738b70::FUN_00738b70(unsigned int flags) {
  FUN_00734e20();
  if (flags & 1) {
    FUN_0073d2ca(this);
  }
  return this;
}

extern f32 g_unk008570a4;
extern Pool00734d00 g_pool029f5580;

struct Unk738fb0 {
  char pad0[0xc0];
  f32 f0c0;
  f32 f0c4;
  char pad1[8];
  f32 f0d0;
  char pad2[0x240 - 0xd4];
  i32 f240;
  char pad3[0x284 - 0x244];
  i32 e[2];
  char padx[4];
  char pad4[0x2cc - 0x290];
  i32 f2cc;
  Unk738fb0 *FUN_00738fb0();
};

struct DynLight738df0 {
  void *f0;
  char f4;
  char pad[0x12e4 - 5];
  int f12e4;
  char pad2[0x12f0 - 0x12e8];
  void FUN_00737020();
};
extern DynLight738df0 g_dynamicLights[20];
extern char g_dynamicLightUsed[20];
extern DynLight738df0 *nuspecial_shadow_manager;
extern int g_unk029e6384[];
extern int g_unk029e6404;

// STUB: LEGOBATMAN 0x00738df0
void FUN_00738df0() {
  int i = 0;
  DynLight738df0 *l = g_dynamicLights;
  do {
    if (g_dynamicLightUsed[i] && l->f4 && l->f12e4 == 0) {
      if (l->f0 == 0) {
        nuspecial_shadow_manager = l;
      } else {
        g_unk029e6384[g_unk029e6404] = (int)l;
        g_unk029e6404 += 1;
      }
      l->f12e4 = 1;
      l->FUN_00737020();
    }
    l++;
    i++;
  } while (l != g_dynamicLights + 20);
}

// FUNCTION: LEGOBATMAN 0x00738fb0
Unk738fb0 *Unk738fb0::FUN_00738fb0() {
  f0c0 = g_unk008570a4;
  f2cc = 0;
  f240 = 0;
  f0c4 = 0.0f;
  f0d0 = 1.0f;
  i32 *p = e;
  for (int i = 2; i != 0; i--) {
    *(void **)(p + 2) = g_pool029f5580.Alloc();
    *p = 0;
    p++;
  }
  return this;
}

struct Src007396f0 {
  char pad0[0x180];
  char items[1];
  char pad1[0x1260 - 0x181];
  int count;
};

struct Dst007396f0 {
  char pad0[0x124];
  int count;
  void **arr;
};

void *FUN_00737320(Src007396f0 *src, void *item, char **cursor, int arg);

struct Src007395c0 {
  char pad0[6];
  char f6;
  char pad7[0x10 - 7];
  int f10, f14, f18;
  char pad1c[4];
  int f20, f24, f28;
  char pad2c[0x180 - 0x2c];
  char items[1];
  char pad181[0x1260 - 0x181];
  int count;
};

struct Dst007395c0 {
  int f0;
  char f4;
  char f5;
  char pad6[2];
  int f8, fc, f10, f14, f18, f1c;
  char pad20[0x124 - 0x20];
  int f124;
  int *f128;
  char pad12c[0x23c - 0x12c];
};

void FUN_00707840(Dst007395c0 *d, int arg);

// STUB: LEGOBATMAN 0x007395c0
void FUN_007395c0(Src007395c0 *src, char **cursor, int arg, void **arr,
                  int *out) {
  *out = 0;
  if (src->f6 == 0) {
    return;
  }
  int i = 0;
  if (src->count == 0) {
    return;
  }
  char *item = src->items;
  do {
    Dst007395c0 *d = (Dst007395c0 *)(((unsigned)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->f5 = 1;
    d->f0 = 0;
    d->f4 = 0;
    d->f8 = src->f10;
    d->fc = src->f14;
    d->f10 = src->f18;
    d->f14 = src->f20;
    d->f18 = src->f24;
    d->f1c = src->f28;
    d->f124 = 1;
    int *p = (int *)(((unsigned)*cursor + 0xf) & ~0xf);
    *cursor = (char *)(p + 1);
    d->f128 = p;
    *d->f128 = (int)FUN_00737320((Src007396f0 *)src, item, cursor, arg);
    FUN_00707840(d, arg);
    item += 0x2d0;
    i++;
  } while (i != src->count);
}

// STUB: LEGOBATMAN 0x007396f0
static void FUN_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor,
                         int arg) {
  self->count = src->count;
  char *p = (char *)(((unsigned)*cursor + 0xf) & ~0xf);
  *cursor = p + (unsigned)self->count * 4;
  self->arr = (void **)p;
  char *item = src->items;
  for (int i = 0; i < self->count; i++) {
    self->arr[i] = FUN_00737320(src, item, cursor, arg);
    item += 0x2d0;
  }
}

// FUNCTION: LEGOBATMAN 0x007398c0
void *FUN_007398c0(Hdr00737650 *block, int tag) {
  int fixed = 0;
  void *r = block;
  if (tag == 0) {
    return 0;
  }
  if ((*(u32 *)((char *)block + 4) & 0xffffff00) == 0x414e4900) {
    fixed = 1;
    r = NuPtrBlockFix(block);
  }
  block = (Hdr00737650 *)r;
  if (fixed == 0) {
    r = FUN_00737650(tag, &block);
  }
  return r;
}

extern int nuspecial_nshadowlights;
extern void *nuspecial_shadowlights[4];
extern int nuspecial_shadowLightClipOverrides[4];
extern int nuspecial_shadowLightHaveClipOverrides;
struct ClipV4 {
  f32 x, y, z, w;
};
struct ClipV3 {
  f32 x, y, z;
};
struct ClipLight738e60 {
  int FUN_00738e60(ClipV4 *a, ClipV4 *b);
};

// STUB: LEGOBATMAN 0x00739910
extern "C" i32 _NuSpecialClipTestShadowLights(ClipV3 *minimum, ClipV3 *maximum,
                                              i32 force) {
  i32 any = 0;
  if (force) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  if (nuspecial_shadowLightHaveClipOverrides) {
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      if (nuspecial_shadowLightClipOverrides[light] > 0) {
        any = 1;
        break;
      }
    }
  } else {
    ClipV4 min_copy;
    ClipV4 max_copy;
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      *(ClipV3 *)&min_copy = *minimum;
      *(ClipV3 *)&max_copy = *maximum;
      ClipV4 min_box;
      __declspec(align(16)) ClipV4 max_box;
      max_box.x = max_copy.x;
      max_box.y = max_copy.y;
      max_box.z = max_copy.z;
      max_box.w = max_copy.w;
      min_box.x = min_copy.x;
      min_box.y = min_copy.y;
      min_box.z = min_copy.z;
      min_box.w = min_copy.w;
      i32 result = ((ClipLight738e60 *)nuspecial_shadowlights[light])
                       ->FUN_00738e60(&min_box, &max_box);
      nuspecial_shadowLightClipOverrides[light] = result;
      if (result > 0) {
        any = 1;
      }
    }
    nuspecial_shadowLightHaveClipOverrides = 1;
  }
  return any;
}
