// nu2api/nu3d/nuqfnt_unk.cpp: saga keeps NuQFntDuplicate in
// nu2api/nu3d/nuqfnt.cpp; file name unproven.

#include "../nucore/common.h"
#include <stddef.h>

// An empty function (0x006fceb0 is a lone `ret`), see nutexanm_gen.cpp.
static void NuErrorUnk006fceb0(...) {}

typedef struct nuattrib_s {
  u32 a; // 0x40
  u32 b; // 0x44
} NUATTRIB;

typedef struct numtl_s {
  u8 pad0[0x40];
  NUATTRIB attribs; // 0x40
  u8 pad48[0x74 - 0x48];
  u16 tex_id;   // 0x74
  u16 sort_pri; // 0x76
  u8 pad78[0x2c0 - 0x78];
  u16 version; // 0x2c0
} NUMTL;

typedef struct vufnt_s {
  u8 pad0[6];
  u16 flags; // 0x06
  i32 size;  // 0x08
  u8 padc[0x34 - 0xc];
  u32 glyphs;      // 0x34
  u32 unicode_map; // 0x38
  u8 pad3c[0x40 - 0x3c];
  NUMTL *mtl; // 0x40
} VUFNT;

// GLOBAL: LEGOBATMAN 0x029f4640
extern i32 g_nuMtlRenderPlane;
extern i32 numtl_renderplane;

void NuMemCpy(unsigned char *dst, unsigned char *src, int n);
NUMTL *NuMtlCreateUnk00727b60(i32 is3d);
void NuMtlUpdatePS(NUMTL *mtl);

static inline i32 NuMtlSetCurrentRenderPlane(i32 plane) {
  if (plane >= 0x18 || plane < 0)
    NuErrorUnk006fceb0();
  i32 old = g_nuMtlRenderPlane;
  g_nuMtlRenderPlane = plane;
  return old;
}

static inline void NuMtlUpdate(NUMTL *mtl) {
  NuMtlUpdatePS(mtl);
  mtl->version++;
}

// from saga nu2api/nu3d/nuqfnt.cpp
// STUB: LEGOBATMAN 0x0072e150
// the empty NuErrorUnk006fceb0 calls get optimised away here (orig keeps
// them and relies on eax surviving); rest of the body unverified.
VUFNT *NuQFntDuplicate(VUFNT *font, i32 flags, i32 render_plane, VARIPTR *buf,
                       VARIPTR *buf_end) {
  if (font == NULL)
    NuErrorUnk006fceb0();
  VUFNT *duplicate = (VUFNT *)((buf->addr + 0xf) & ~0xf);
  buf->void_ptr = duplicate;
  buf->addr += font->size;

  if (buf->addr < buf_end->addr) {
    NuMemCpy((unsigned char *)duplicate, (unsigned char *)font, font->size);
    duplicate->flags |= 1;
    duplicate->glyphs += (u32)duplicate - (u32)font;
    duplicate->unicode_map += (u32)duplicate - (u32)font;
  }

  i32 previous_render_plane = NuMtlSetCurrentRenderPlane(render_plane);
  NUMTL *material = NuMtlCreateUnk00727b60((flags & 8) ? 1 : 0);
  duplicate->mtl = material;
  material->attribs = font->mtl->attribs;
  duplicate->mtl->tex_id = font->mtl->tex_id;
  duplicate->mtl->sort_pri = font->mtl->sort_pri;
  duplicate->mtl->attribs.a = (duplicate->mtl->attribs.a & ~0x10000) | 0x20000;
  if (flags & 8) {
    duplicate->mtl->attribs.b &= ~0x800000;
  }
  if (flags & 0x40) {
    duplicate->mtl->attribs.a &= ~0xc000;
  }
  NuMtlUpdate(duplicate->mtl);
  NuMtlSetCurrentRenderPlane(previous_render_plane);
  return duplicate;
}

void NuTimeBarInitEx(VARIPTR *buffer, VARIPTR end);

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);
extern VUFNT *g_unk029f3f30;
extern i32 g_unk029f3f38;
extern i32 g_unk029f3f40;
extern i32 g_unk029edb20[16];

struct QFntLoadMtl;
struct QFntLoadView {
  char pad0[0x2c];
  void *p2c;
  void *p30;
  u32 glyphs;
  u32 unicode_map;
  char pad3c[0x40 - 0x3c];
  QFntLoadMtl *mtl;
  void *p44;
  u32 p48;
};
struct QFntLoadMtl {
  char pad0[0x40];
  u32 word;
  char pad1[0x54 - 0x44];
  f32 r, g, b;
  char pad2[0x70 - 0x60];
  f32 opacity;
  i16 tex;
  char pad3[0x2c0 - 0x76];
  u16 count;
};
extern "C" int sprintf(char *, const char *, ...);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
void *FUN_0072db50(char *name, u32 *cursor, u32 limit);
i32 FUN_006e6060(char *path, u32 *cursor, u32 limit);
QFntLoadMtl *FUN_00727b60(i32 a, i32 plane, i32 c);
void FUN_00728460(int);
void Unk_006fced0(char *name);
void _NuMtlUpdatePS(void *mtl);

// STUB: LEGOBATMAN 0x0072e270
void *FUN_0072e270(char *name, char *tex_name, i32 unused, i32 unused2,
                   u32 *cursor, u32 *limit) {
  char path[0x400];
  void *r = FUN_0072db50(name, cursor, *limit);
  if (r != NULL) {
    return r;
  }
  u32 saved = *cursor;
  *cursor = (saved + 15) & ~15U;
  sprintf(path, "%s.qfn", name);
  int n = NuFileLoadBuffer(path, (void *)*cursor, *limit - *cursor);
  if (n != 0) {
    QFntLoadView *font = (QFntLoadView *)*cursor;
    font->glyphs += (u32)font;
    font->unicode_map += (u32)font;
    *cursor = ((u32)n + *cursor + 15) & ~15U;
    font->p48 = *cursor;
    *cursor += 0x58;
    font->p2c = (char *)font->p48 + 0x50;
    font->p30 = (char *)font->p48 + 0x54;
    font->p44 = (void *)font->p48;
    if (tex_name == NULL) {
      sprintf(path, "%s", name);
    } else {
      sprintf(path, "%s", tex_name);
    }
    i32 tex = FUN_006e6060(path, cursor, *limit);
    if (tex != 0) {
      font->mtl = FUN_00727b60(1, numtl_renderplane, 0);
      if (font->mtl != NULL) {
        font->mtl->r = 1.0f;
        font->mtl->g = 1.0f;
        font->mtl->b = 1.0f;
        font->mtl->word = (font->mtl->word & ~0x1000U) | 0x2000U;
        font->mtl->word |= 0xc000U;
        font->mtl->opacity = 1.0f;
        font->mtl->word = (font->mtl->word & ~14U) | 1U;
        font->mtl->word |= 0x40000U;
        font->mtl->tex = (i16)tex;
        QFntLoadMtl *m = font->mtl;
        _NuMtlUpdatePS(m);
        m->count++;
        return font;
      }
      FUN_00728460(tex);
    }
  }
  Unk_006fced0(name);
  *cursor = saved;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0072e8f0
void NuQFntMove2d(VUFNT *font, f32 x, f32 y, f32 z) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = g_unk029f3f38;
  }
  g_unk029f3f38 = 2;
  if (font == NULL) {
    font = g_unk029f3f30;
  }
  if (font != NULL) {
    NuQFntMoveRS(0, font, x, y, z);
  }
  if (g_unk029f3f40 > 0) {
    g_unk029f3f38 = g_unk029edb20[--g_unk029f3f40];
  }
}

struct Unk0072e970Buf {
  i32 a;
  union {
    i32 count;
    i16 scount;
  };
  void *joints;
  void *flags;
};
struct Unk0072e970Anim {
  char pad0[4];
  u16 count;
};
struct Unk0072e970Obj {
  char pad0[0x168];
  i32 f168;
};
struct Unk0072e970Glob {
  char pad0[4];
  i16 count;
};
extern Unk0072e970Glob *globalbuffer;
extern void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *,
                               void *);
extern "C" void *NuScratchAlloc32(i32 size);
extern "C" void NuScratchRelease(void);
void FUN_0070c860(Unk0072e970Anim *anim, f32 t, Unk0072e970Buf *buf, i32 a,
                  i32 b, Unk0072e970Obj *obj);
void FUN_0072d000(Unk0072e970Buf *buf, Unk0072e970Obj *obj, void *a, void *b,
                  f32 *v, void *c);

// STUB: LEGOBATMAN 0x0072e970
void FUN_0072e970(Unk0072e970Obj *obj, Unk0072e970Anim *anim, f32 time,
                  void *a4, void *a5, void *a6, void *a7, void *a8) {
  f32 v[3];
  Unk0072e970Buf buf;
  v[2] = 0.0f;
  v[1] = 0.0f;
  v[0] = 0.0f;
  buf.scount = globalbuffer->count;
  buf.a = 0;
  void *p = NuScratchAlloc32((buf.scount + 1) * 0x30);
  buf.joints = (void *)(((u32)p + 0xf) & ~0xf);
  buf.flags = NuScratchAlloc32(buf.scount);
  FUN_0070c860(anim, time - 1.0, &buf, (buf.count = anim->count, obj->f168), 0,
               obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buf, obj, a4, a5);
  }
  FUN_0072d000(&buf, obj, a6, a7, v, a8);
  NuScratchRelease();
  NuScratchRelease();
}

struct Unk0072ee60Anim {
  char pad0[4];
  u16 count;
  char pad6[0xd];
  u8 flag;
};
extern unsigned char ForceEulerToQuat;
extern int NumQuatPushes;
extern unsigned char QuatPushes[4];
extern void Unk_006fceb0(void);
void FUN_0072d530(Unk0072e970Buf *buf, Unk0072ee60Anim *anim, f32 t, i32 a,
                  f32 b, i32 c, Unk0072e970Obj *obj, f32 *v);
void FUN_0070d900(Unk0072ee60Anim *anim, f32 t, u32 *count, f32 w, i32 a, i32 b,
                  Unk0072e970Buf *buf, Unk0072e970Obj *obj);

// STUB: LEGOBATMAN 0x0072ee60
void FUN_0072ee60(Unk0072e970Obj *obj, Unk0072ee60Anim *a1, f32 t1,
                  Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5,
                  void *a6, void *a7, void *a8) {
  Unk0072e970Buf buf;
  __declspec(align(16)) f32 v[3];
  u32 count;
  buf.scount = globalbuffer->count;
  buf.a = 0;
  void *p = NuScratchAlloc32((buf.scount + 1) * 0x30);
  buf.joints = (void *)(((u32)p + 0xf) & ~0xf);
  buf.flags = NuScratchAlloc32(buf.scount);
  v[2] = 0.0f;
  v[1] = 0.0f;
  v[0] = 0.0f;
  unsigned char prev = ForceEulerToQuat;
  unsigned char nv = (a1->flag | a2->flag) & 1 | prev;
  if (NumQuatPushes < 4) {
    QuatPushes[NumQuatPushes++] = prev;
    ForceEulerToQuat = nv;
  } else {
    Unk_006fceb0();
  }
  FUN_0072d530(&buf, a1, t1, 1, 0.0f, 0, obj, v);
  count = a2->count;
  FUN_0070d900(a2, (f32)(t2 - 1.0), &count, w, obj->f168, 0, &buf, obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buf, obj, a4, a5);
  }
  FUN_0072d000(&buf, obj, a6, a7, v, a8);
  NuScratchRelease();
  NuScratchRelease();
  if (NumQuatPushes != 0) {
    ForceEulerToQuat = QuatPushes[--NumQuatPushes];
  } else {
    Unk_006fceb0();
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730880
void NuTimeBarInit(void) {
  VARIPTR unused_buffer;
  unused_buffer.addr = 0;
  NuTimeBarInitEx(NULL, unused_buffer);
}

#include "../numath/numtx.h"

#include "../numath/nuvec.h"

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

extern NUCAMERA NuPortalRestoreCamera;

void NuRndrBoundingBox(NUVEC *minimum, NUVEC *maximum, struct numtx_s *matrix,
                       i32 colour);

extern NUMTX NuMtxSetIdentityTemplate;

void NuCameraSet(NUCAMERA *camera);

extern NUCAMERA NuPortalDebugCamera;

extern i32 NuPortalCameraSelect;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730890
void NuPortalDrawDebugBox(NUVEC *center, NUVEC *extent, i32 colour) {
  __declspec(align(16)) NUVEC maximum;
  __declspec(align(16)) NUVEC minimum;
  maximum.x = center->x + extent->x;
  maximum.y = center->y + extent->y;
  maximum.z = center->z + extent->z;
  minimum.x = center->x - extent->x;
  minimum.y = center->y - extent->y;
  minimum.z = center->z - extent->z;
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalDebugCamera);
  }
  NuRndrBoundingBox(&minimum, &maximum, &NuMtxSetIdentityTemplate, colour);
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalRestoreCamera);
  }
}

struct Unk00731950Tex {
  char pad0[8];
  char name[16];
  i32 refcnt;
};
struct Unk00731950List {
  i32 *ids;
  i32 count;
  Unk00731950Tex **tex;
};
extern Unk00731950Tex **g_unk029f1884;
int NuTexGetUnresolvedTextureTIDPS();
void Unk_006fcec0(void);

struct DrawSceneSphereScene {
  char pad0[0xf0];
  i32 sphere_count;
  char padf4[4];
  char *spheres;
};
void FUN_0071d800(void *center, f32 radius, u32 colour, f32 a);

void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern i32 NuPortalDebugEnabled;
extern f32 zx;
extern f32 zy;
extern NUCAMERA global_camera;
extern NUVEC NuPortalWorldCamera;
void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1,
                     i32 colour);

struct Unk00730b40Vert {
  f32 x, y, z, w;
  u32 col;
  f32 u, v;
};
i32 FUN_0071b1e0(f32 *p, void *material, i32 count);
extern const f64 g_unk00851018;

// STUB: LEGOBATMAN 0x00730b40
void FUN_00730b40(u32 colour, f32 *p1, f32 *p0) {
  Unk00730b40Vert v[8];
  f32 x0, y0, x1, y1;
  for (int i = 0; i < 8; i++) {
    v[i].col = colour;
  }
  x0 = (f32)(p0[0] * g_unk00851018 + g_unk00851018);
  y0 = (f32)(g_unk00851018 - p0[1] * g_unk00851018);
  y1 = (f32)(g_unk00851018 - p1[1] * g_unk00851018);
  x1 = (f32)(p1[0] * g_unk00851018 + g_unk00851018);
  v[0].x = x0;
  v[0].y = y0;
  v[0].z = 1.0f;
  v[1].x = x0;
  v[1].y = y1;
  v[1].z = 1.0f;
  v[2].x = x0;
  v[2].y = y1;
  v[2].z = 1.0f;
  v[3].x = x1;
  v[3].y = y1;
  v[3].z = 1.0f;
  v[4].x = x1;
  v[4].y = y1;
  v[4].z = 1.0f;
  v[5].x = x1;
  v[5].y = y0;
  v[5].z = 1.0f;
  v[6].x = x1;
  v[6].y = y0;
  v[6].z = 1.0f;
  v[7].x = x0;
  v[7].y = y0;
  v[7].z = 1.0f;
  FUN_0071b1e0((f32 *)v, 0, 8);
}

// FUNCTION: LEGOBATMAN 0x00730c80
void drawInitialFrustum(void) {
  NUVEC rays[4];
  NUVEC corners[4];
  i32 i;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  rays[0].x = zx * -1.0;
  rays[0].y = zy * -1.0;
  rays[0].z = 1.0f;
  NuVecMtxRotate(&rays[0], &rays[0], &global_camera.mtx);
  rays[1].x = zx * -1.0;
  rays[1].y = zy;
  rays[1].z = 1.0f;
  NuVecMtxRotate(&rays[1], &rays[1], &global_camera.mtx);
  rays[2].x = zx;
  rays[2].y = zy;
  rays[2].z = 1.0f;
  NuVecMtxRotate(&rays[2], &rays[2], &global_camera.mtx);
  rays[3].x = zx;
  rays[3].y = zy * -1.0;
  rays[3].z = 1.0f;
  NuVecMtxRotate(&rays[3], &rays[3], &global_camera.mtx);
  for (i = 0; i < 4; ++i) {
    NuVecScale(&corners[i], &rays[i], 0.2f);
    NuVecAdd(&corners[i], &corners[i], &NuPortalWorldCamera);
  }
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalDebugCamera);
  }
  for (i = 0; i < 4; ++i) {
    NUVEC *a = &corners[i];
    NUVEC *b = &corners[(i + 1) % 4];
    NuRndrLine3dDbg(NuPortalWorldCamera.x, NuPortalWorldCamera.y,
                    NuPortalWorldCamera.z, a->x, a->y, a->z, -1);
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xffff0000U);
  }
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalRestoreCamera);
  }
}

// STUB: LEGOBATMAN 0x00731140
void drawSceneSphere(DrawSceneSphereScene *scene, i32 sphere_index) {
  if (sphere_index != -1 && sphere_index < scene->sphere_count) {
    char *sphere = scene->spheres + sphere_index * 16;
    FUN_0071d800(sphere, *(f32 *)(sphere + 0xc), 0x400000, 1.0f);
  }
}

void Unk_006fcec0(i32 x);
struct Unk00731760Scene {
  i32 *table;
  i32 count;
  char pad8[0x110 - 8];
  i32 *p110;
};
int FUN_00728340(Unk00731760Scene *scene, int id);
void NuTexAddReference(i32 tex_id, Unk00731760Scene *scene);

// STUB: LEGOBATMAN 0x00731760
int FUN_00731760(Unk00731760Scene *scene, int id) {
  if (id == -1) {
    return 0;
  }
  int idx = id & 0x3fff;
  if (idx < scene->count && idx >= 0) {
    if (id & 0x4000) {
      int r = FUN_00728340(scene, id);
      if (r != 0) {
        return r;
      }
      Unk_006fcec0();
      int tid = NuTexGetUnresolvedTextureTIDPS();
      NuTexAddReference(tid, scene);
      return tid;
    }
    return scene->table[id];
  }
  Unk_006fcec0(*scene->p110);
  return 0;
}

struct Unk007317d0Mtl {
  char pad0[0x44];
  u32 flags44;
  char pad48[0x74 - 0x48];
  i16 w74;
  char pad76[0xb8 - 0x76];
  i32 f_b8, f_bc, f_c0, f_c4;
  char pad_c8[0xe8 - 0xc8];
  i32 f_e8, f_ec;
  char pad_f0[0xfc - 0xf0];
  i32 f_fc, f_100, f_104, f_108, f_10c, f_110;
  char pad114[0x24c - 0x114];
  i32 f_24c;
  char pad250[0x298 - 0x250];
  i32 f_298, f_29c;
  char pad2a0[0x2c0 - 0x2a0];
  u16 w2c0;
};
struct Unk007317d0Scene {
  char pad0[0xc];
  Unk007317d0Mtl **mtls;
  i32 count;
};
void _NuMtlUpdatePS(Unk007317d0Mtl *m);
void FUN_006f0c00(Unk007317d0Scene *s);

// STUB: LEGOBATMAN 0x007317d0
void FUN_007317d0(Unk007317d0Scene *s) {
  i32 i;
  for (i = 0; i < s->count; i++) {
    Unk007317d0Mtl *m = s->mtls[i];
    m->w74 = 0;
    m->f_fc = FUN_00731760((Unk00731760Scene *)s, m->f_fc);
    m->f_e8 = FUN_00731760((Unk00731760Scene *)s, m->f_e8);
    m->f_100 = FUN_00731760((Unk00731760Scene *)s, m->f_100);
    m->f_ec = FUN_00731760((Unk00731760Scene *)s, m->f_ec);
    m->f_104 = FUN_00731760((Unk00731760Scene *)s, m->f_104);
    m->f_24c = FUN_00731760((Unk00731760Scene *)s, m->f_24c);
    m->f_108 = FUN_00731760((Unk00731760Scene *)s, m->f_108);
    m->f_b8 = FUN_00731760((Unk00731760Scene *)s, m->f_b8);
    m->f_bc = FUN_00731760((Unk00731760Scene *)s, m->f_bc);
    m->f_c0 = FUN_00731760((Unk00731760Scene *)s, m->f_c0);
    m->f_c4 = FUN_00731760((Unk00731760Scene *)s, m->f_c4);
    m->f_10c = FUN_00731760((Unk00731760Scene *)s, m->f_10c);
    m->f_110 = FUN_00731760((Unk00731760Scene *)s, m->f_110);
    m->f_298 = FUN_00731760((Unk00731760Scene *)s, m->f_298);
    m->f_29c = FUN_00731760((Unk00731760Scene *)s, m->f_29c);
    s->mtls[i]->flags44 &= 0xffbfffff;
    Unk007317d0Mtl *m2 = s->mtls[i];
    _NuMtlUpdatePS(m2);
    m2->w2c0 += 1;
  }
  FUN_006f0c00(s);
}

// STUB: LEGOBATMAN 0x00731950
int FUN_00731950(Unk00731950List *list, int tid) {
  int result = -1;
  if (tid != 0) {
    if (tid == NuTexGetUnresolvedTextureTIDPS()) {
      if (tid > 0 && g_unk029f1884[tid - 1] != 0) {
        g_unk029f1884[tid - 1]->refcnt += -1;
      }
      return result;
    }
    Unk00731950Tex *t = tid > 0 ? g_unk029f1884[tid - 1] : 0;
    int n = list->count;
    int i = 0;
    if (n != 0) {
      for (; i != n; i++) {
        const char *p = list->tex[i]->name;
        int j = 0;
        for (; j < 16; j++, p++) {
          if (t->name[j] != *p)
            break;
        }
        if (j >= 16 && list->ids[i] == tid) {
          if (list->tex[i]->refcnt < 0) {
            if (tid > 0 && g_unk029f1884[tid - 1] != 0)
              g_unk029f1884[tid - 1]->refcnt += -1;
            i |= 0x4000;
          }
          result = i;
          if (result != -1)
            return result;
          goto fail;
        }
      }
      result = (int)list;
    }
  fail:
    Unk_006fcec0();
  }
  return result;
}

void FUN_006f0cd0(Unk00731950List *list);

struct Unk00731a50Sub {
  int pad0;
  int f4, f8, fc, f10;
  char pad14[0x34 - 0x14];
  int f34, f38;
  char pad3c[0x48 - 0x3c];
  int f48, f4c, f50, f54, f58, f5c;
  char pad60[0x198 - 0x60];
  int f198;
  char pad19c[0x1e4 - 0x19c];
  int f1e4, f1e8;
};
struct Unk00731a50Item {
  char pad0[0xb4];
  Unk00731a50Sub sub;
};

// STUB: LEGOBATMAN 0x00731a50
void FUN_00731a50(Unk00731950List *list) {
  for (int i = 0; i < *(int *)((char *)list + 0x10); i++) {
    Unk00731a50Item *item = (*(Unk00731a50Item ***)((char *)list + 0xc))[i];
    int first = *(int *)((char *)item + 0xfc);
    Unk00731a50Sub *s = (Unk00731a50Sub *)((char *)item + 0xb4);
    s->f48 = FUN_00731950(list, first);
    s->f34 = FUN_00731950(list, s->f34);
    s->f4c = FUN_00731950(list, s->f4c);
    s->f38 = FUN_00731950(list, s->f38);
    s->f50 = FUN_00731950(list, s->f50);
    s->f198 = FUN_00731950(list, s->f198);
    s->f54 = FUN_00731950(list, s->f54);
    s->f4 = FUN_00731950(list, s->f4);
    s->f8 = FUN_00731950(list, s->f8);
    s->fc = FUN_00731950(list, s->fc);
    s->f10 = FUN_00731950(list, s->f10);
    s->f58 = FUN_00731950(list, s->f58);
    s->f5c = FUN_00731950(list, s->f5c);
    s->f1e4 = FUN_00731950(list, s->f1e4);
    s->f1e8 = FUN_00731950(list, s->f1e8);
  }
  FUN_006f0cd0(list);
}

struct Unk00732530Obj {
  char pad0[0xc];
  int *items;
  int count;
};
struct Unk00732530Ctx {
  Unk00732530Obj *Lookup(int a, int b, int c);
};
extern int DAT_00adf6d4;
void _NuMtlUpdatePS(void *mtl);

// STUB: LEGOBATMAN 0x00732530
Unk00732530Obj *FUN_00732530(Unk00732530Ctx *ctx, int a, int b) {
  int i = 0;
  DAT_00adf6d4 = 1;
  Unk00732530Obj *obj = ctx->Lookup(a, b, 0);
  if (obj != 0 && obj->count != 0) {
    do {
      char *m = (char *)obj->items[i];
      *(unsigned *)(m + 0x270) |= 0x400000;
      char *m2 = (char *)obj->items[i];
      _NuMtlUpdatePS(m2);
      *(short *)(m2 + 0x2c0) += 1;
      i++;
    } while (i != obj->count);
    DAT_00adf6d4 = 0;
    return obj;
  }
  DAT_00adf6d4 = i;
  return obj;
}

struct Unk007325c0Obj {
  i32 *ids;
  i32 count;
  Unk00731950Tex **tex;
  char pad0c[0x40 - 0xc];
  i32 **p40;
  char pad44[0x64 - 0x44];
  i32 key;
  char pad68[0x110 - 0x68];
  i32 f110;
};
void FUN_00712d80(i32 key);
void FUN_006e61e0(Unk00731950Tex *tex);
void FUN_00720900(i32 v);
void FUN_006f0f50(void *p);

// STUB: LEGOBATMAN 0x007325c0
void FUN_007325c0(Unk007325c0Obj *obj) {
  if (obj->key != 0) {
    FUN_00712d80(obj->key);
  }
  FUN_00731a50((Unk00731950List *)obj);
  for (i32 i = 0; i < obj->count; i++) {
    if (obj->tex[i]->refcnt >= 0) {
      i32 tid = obj->ids[i];
      Unk00731950Tex *t;
      if (!(tid > 0 && (t = g_unk029f1884[tid - 1]) != 0 && t->refcnt > 0)) {
        FUN_006e61e0(g_unk029f1884[tid - 1]);
        g_unk029f1884[tid - 1] = 0;
      } else {
        Unk00731950Tex *u = t;
        if (u != 0) {
          u->refcnt += -1;
        }
      }
    }
  }
  if (obj->p40 != 0) {
    for (i32 i = 0; obj->p40[i] != 0; i++) {
      FUN_00720900(*(i32 *)((char *)obj->p40[i] + 0x110));
    }
  }
  FUN_00720900(obj->f110);
  FUN_006f0f50(obj);
}
