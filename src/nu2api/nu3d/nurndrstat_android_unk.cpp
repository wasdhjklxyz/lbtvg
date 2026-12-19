// nu2api/nu3d/nurndrstat_android_unk.cpp: placed by tools/new.py; file name
// unproven.

#include "../nucore/common.h"
#include <stddef.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00b102d4
extern i32 g_rndr_state_global_id;
// GLOBAL: LEGOBATMAN 0x00b102e6
extern u16 g_rndr_state_reflection_id;
// GLOBAL: LEGOBATMAN 0x00b10548
extern i32 g_rndr_state_reflection;
// GLOBAL: LEGOBATMAN 0x00b1054c
extern void *g_rndr_state_reflection_state;

// FUNCTION: LEGOBATMAN 0x006ebae0
void RndrStateSetReflection(i32 reflection) {
  g_rndr_state_reflection = reflection;
  g_rndr_state_global_id++;
  g_rndr_state_reflection_id++;
  g_rndr_state_reflection_state = NULL;
}

void NuRndrClear(i32 clear_flags, i32 bg_colour, f32 alpha);

struct PC_DL_FACEON_DRAW_PACKET {
  int pad0;
  u32 primitive_count;
  void *vertex_buffer;
  u32 first_vertex;
};
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
extern "C" void PCDeviceDrawPrimitive(u32 type, u32 start, u32 count);

extern f32 g_rndr_fog_far_b10550;
extern f32 g_rndr_fog_b10554;
extern f32 g_rndr_fog_b10558;

static inline f32 FogFarOr(f32 zero, f32 v) { return v <= zero ? 30000.0f : v; }
// FUNCTION: LEGOBATMAN 0x006ebb50
void NuRndrGetFogParams(f32 *a, f32 *b, f32 *c) {
  f32 v = FogFarOr(0.0f, g_rndr_fog_far_b10550);
  *a = v;
  *b = g_rndr_fog_b10554;
  *c = g_rndr_fog_b10558;
}

struct RndrMatView {
  char pad0[0x26c];
  u32 flags_26c;
  u32 flags_270;
};
extern RndrMatView *g_rndr_mat_b1ba7c;
extern f32 g_rndr_f_29de330;
extern i32 g_rndr_9a1960;
struct RndrSizePacket;
void FUN_00692d10(i32 id, RndrSizePacket *p);

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
void NuRndrResetStreamBuffer(void);
extern void *g_stream_b1bf68;
extern void *g_stream_29d1074;
extern i32 g_stream_29dcc54;
extern i32 g_stream_29dcc58;

// STUB: LEGOBATMAN 0x006ebc80
void NuRndrStreamInit(i32 size, u32 *cursor) {
  void *buf = NULL;
  if (cursor == NULL) {
    g_stream_b1bf68 = NuMemAllocFn(size,
                                   "c:\\tt\\legobatman1_clean\\batman_"
                                   "resub2\\nu2api\\nu3d\\pc\\nustream.cpp",
                                   0x78);
    buf = NuMemAllocFn(size,
                       "c:\\tt\\legobatman1_clean\\batman_"
                       "resub2\\nu2api\\nu3d\\pc\\nustream.cpp",
                       0x79);
  } else {
    g_stream_b1bf68 = (void *)((*cursor + 0x1f) & ~0x1f);
    buf = (void *)(((u32)g_stream_b1bf68 + size + 0x1f) & ~0x1f);
    *cursor = (u32)buf + size;
  }
  g_stream_29d1074 = buf;
  g_stream_29dcc54 = size;
  g_stream_29dcc58 = 0;
  memset(g_stream_b1bf68, 0, size);
  memset(buf, 0, size);
  NuRndrResetStreamBuffer();
}

// FUNCTION: LEGOBATMAN 0x006ec120
void NuRndrSetState006ec120(i32 value) {
  RndrMatView *m;
  g_rndr_f_29de330 = 1.0f;
  m = g_rndr_mat_b1ba7c;
  if (m == NULL || !(m->flags_26c & 0x4000000)) {
    u32 f = m->flags_270;
    if (!(f & 0x10000) && !(f & 4) && !(m->flags_26c & 0x80001000)) {
      goto skip;
    }
  }
  g_rndr_f_29de330 = 0.0f;
skip:
  FUN_00692d10(0x62, (RndrSizePacket *)&g_rndr_f_29de330);
  g_rndr_9a1960 = value;
}

struct RndrQ4 {
  u32 a, b, c, d;
};
extern u32 g_rndr_b109c0, g_rndr_b109c4, g_rndr_b109c8, g_rndr_b109cc;
extern i32 g_rndr_29dcbf4;
void FUN_006ebe80(f32 a, RndrQ4 q);
void FUN_00714f20(i32 a, f32 *v);
void FUN_00692d70(i32 a, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x006ec220
void NuRndrSetFaceOnState(f32 *p) {
  f32 a = p[0x3c / 4];
  f32 b = p[0x38 / 4];
  RndrQ4 q;
  q.a = g_rndr_b109c0;
  q.b = g_rndr_b109c4;
  q.c = g_rndr_b109c8;
  q.d = g_rndr_b109cc;
  FUN_006ebe80(a, q);
  NuRndrSetState006ec120((int)b != 1);
  f32 v[3];
  v[0] = p[0xc / 4];
  v[1] = p[0x1c / 4];
  v[2] = p[0x2c / 4];
  FUN_00714f20(g_rndr_29dcbf4, v);
  p[0x3c / 4] = 1.0f;
  p[0x38 / 4] = 0.0f;
  FUN_00692d70(0x11, 0, 1, (i32)p);
  p[0x3c / 4] = a;
  p[0x38 / 4] = b;
}

// FUNCTION: LEGOBATMAN 0x006ec390
void NuDisplayListDrawFaceOn(void *arg) {
  PC_DL_FACEON_DRAW_PACKET *packet = (PC_DL_FACEON_DRAW_PACKET *)arg;
  if (packet == NULL) {
    return;
  }
  PCDeviceSetStreamSource(0, packet->vertex_buffer, 0, 32);
  PCDeviceDrawPrimitive(4, packet->first_vertex, packet->primitive_count * 2u);
}

struct RndrVec5View {
  i32 w0;
  f32 w4;
  f32 w8;
  f32 wc;
  f32 w10;
};
extern i32 g_rndr_29dcc5c;
extern u32 g_rndr_b109c0, g_rndr_b109c4, g_rndr_b109c8, g_rndr_b109cc;

struct RndrFaceMtx {
  f32 m[16];
};
struct RndrFaceVec4 {
  f32 x, y, z, w;
};
struct RndrFaceMat {
  char pad0[0x40];
  u32 attribs;
};
extern i32 g_rndr_9a1a7c;
extern "C" void NuMtxTranspose(RndrFaceMtx *m, RndrFaceMtx *m0);
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
void FUN_006e5b20(i32 mode);

// STUB: LEGOBATMAN 0x006ec3c0
void NuDisplayListFaceOnTransform(void *arg) {
  RndrFaceMtx mtx = *(RndrFaceMtx *)arg;
  RndrFaceVec4 values;
  RndrFaceVec4 tint;
  f32 opacity;
  f32 *cursor = (f32 *)arg;
  values.x = mtx.m[12];
  values.y = mtx.m[13];
  values.z = mtx.m[14];
  values.w = 1.0f;
  mtx.m[12] = 0.0f;
  mtx.m[13] = 0.0f;
  mtx.m[14] = 0.0f;
  opacity = mtx.m[15];
  mtx.m[15] = 1.0f;
  NuMtxTranspose(&mtx, &mtx);
  PCDeviceSetVertexShaderConstantsF(0x50, mtx.m, 4);
  cursor += 16;
  PCDeviceSetVertexShaderConstantsF(0x59, &values.x, 1);
  values.x = *cursor;
  cursor += 1;
  values.y = 1.0f;
  values.z = values.w = 0.0f;
  PCDeviceSetVertexShaderConstantsF(0x54, &values.x, 1);
  mtx = *(RndrFaceMtx *)cursor;
  NuMtxTranspose(&mtx, &mtx);
  PCDeviceSetVertexShaderConstantsF(0x55, mtx.m, 4);
  *(u32 *)&tint.x = g_rndr_b109c0;
  *(u32 *)&tint.y = g_rndr_b109c4;
  *(u32 *)&tint.z = g_rndr_b109c8;
  *(u32 *)&tint.w = g_rndr_b109cc;
  if (opacity < 1.0f) {
    tint.w *= opacity;
    g_rndr_9a1a7c = 1;
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
  } else {
    FUN_006e5b20((((RndrFaceMat *)g_rndr_29dcbf4)->attribs >> 14) & 3);
    PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
  }
}

// FUNCTION: LEGOBATMAN 0x006ec7f0
void NuRndrSetVec006ec7f0(RndrVec5View *p) {
  f32 v[4];
  v[0] = p->w8;
  v[1] = p->wc;
  g_rndr_29dcc5c = p->w0;
  v[2] = p->w10;
  v[3] = p->w4;
  g_rndr_b109c0 = *(u32 *)&v[0];
  g_rndr_b109c4 = *(u32 *)&v[1];
  g_rndr_b109c8 = *(u32 *)&v[2];
  g_rndr_b109cc = *(u32 *)&v[3];
  FUN_00692d10(0x37, (RndrSizePacket *)v);
}

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
struct RndrTexView {
  char pad0[0x7c];
  void *resource;
};
RndrTexView *NuTextureGetDimensions(i32 tex_id);

struct RndrTexState006ec890 {
  i32 mode;
  i32 tex;
  i32 tex_ids[3];
  f32 a;
  f32 b;
  f32 c;
  f32 d;
};
extern RndrTexState006ec890 *g_rndr_tex_state_cur;
extern RndrTexState006ec890 *g_rndr_tex_state_last;
extern u8 g_unk0094c0bb;
extern i32 g_unk009d10c4;

// FUNCTION: LEGOBATMAN 0x006ec890
void FUN_006ec890(void) {
  RndrTexState006ec890 *s = g_rndr_tex_state_cur;
  f32 v[4];
  if (s == 0 || s == g_rndr_tex_state_last) {
    return;
  }
  g_rndr_tex_state_last = s;
  if ((s->mode == 2 || s->mode == 4) && g_unk0094c0bb == 0) {
    s->mode = 3;
  }
  if (s->mode == 1 || s->mode == 3) {
    i32 stage = 0;
    if (g_unk009d10c4 == 1) {
      stage = 1;
    }
    RndrTexView *t;
    if (s->tex > 0) {
      t = NuTextureGetDimensions(s->tex);
    } else {
      t = NuTextureGetDimensions(1);
    }
    PCDeviceSetTexture(stage, t->resource);
    PCDeviceSetSamplerState(stage, 1, 1);
    PCDeviceSetSamplerState(stage, 2, 1);
    v[0] = s->a;
    v[1] = s->b;
    if (s->mode == 3) {
      v[2] = s->c;
      v[3] = s->d;
    } else {
      v[2] = 1.0f;
      v[3] = 1.0f;
    }
    FUN_00692d10(0x5f, (RndrSizePacket *)v);
  } else if (s->mode == 2 || s->mode == 4) {
    for (i32 i = 0; i < 3; i++) {
      RndrTexView *t;
      if (s->tex_ids[i] > 0) {
        t = NuTextureGetDimensions(s->tex_ids[i]);
      } else {
        t = NuTextureGetDimensions(1);
      }
      PCDeviceSetTexture(i, t->resource);
      PCDeviceSetSamplerState(i, 1, 1);
      PCDeviceSetSamplerState(i, 2, 1);
    }
    v[0] = s->a;
    v[1] = s->b;
    if (s->mode == 4) {
      v[2] = s->c;
      v[3] = s->d;
    } else {
      v[2] = 1.0f;
      v[3] = 1.0f;
    }
    FUN_00692d10(0x5f, (RndrSizePacket *)v);
  }
}

// FUNCTION: LEGOBATMAN 0x006eca10
void RndrSetTextures006eca10(i32 *tex_ids) {
  f32 v[3];
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  for (i32 i = 0; i < 3; i++) {
    RndrTexView *t;
    if (tex_ids[i] != -1) {
      t = NuTextureGetDimensions(tex_ids[i]);
    } else {
      t = NuTextureGetDimensions(1);
    }
    PCDeviceSetTexture(i, t->resource);
    PCDeviceSetSamplerState(i, 1, 1);
    PCDeviceSetSamplerState(i, 2, 1);
  }
  FUN_00692d10(0x5f, (RndrSizePacket *)v);
}

struct RndrTexParams006eca90 {
  i32 tex_ids[3];
  f32 a;
  f32 b;
};

// FUNCTION: LEGOBATMAN 0x006eca90
void RndrSetTextures006eca90(RndrTexParams006eca90 *p) {
  f32 v[3];
  i32 i;
  for (i = 0; i < 3; i++) {
    RndrTexView *t;
    if (p->tex_ids[i] != -1) {
      t = NuTextureGetDimensions(p->tex_ids[i]);
    } else {
      t = NuTextureGetDimensions(1);
    }
    PCDeviceSetTexture(i, t->resource);
    PCDeviceSetSamplerState(i, 1, 1);
    PCDeviceSetSamplerState(i, 2, 1);
  }
  v[0] = p->a;
  v[1] = -p->b;
  v[2] = 0.0f;
  FUN_00692d10(0x5f, (RndrSizePacket *)v);
}

// FUNCTION: LEGOBATMAN 0x006ecb20
int Unk_ReturnOne_006ecb20(void) { return 1; }

struct RndrSizePacket {
  char pad0[8];
  i32 b8;
  i32 bc;
};
extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;
void FUN_00692d10(i32 id, RndrSizePacket *p);

// FUNCTION: LEGOBATMAN 0x006ecb40
void NuRndrSetSize(RndrSizePacket *p) {
  FUN_00692d10(0x6b, p);
  g_rndr_size_c = p->bc;
  g_rndr_size_8 = p->b8;
}

extern i32 g_dwa_limit;
extern i32 g_dwa_count;
extern i32 DwaWeightCapacity, DwaPointerCapacity, DwaBlockCapacity, DwaEnabled,
    DwaBlockCount, DwaStreamCapacity;
extern char DwaBlockTable[0x400];
// FUNCTION: LEGOBATMAN 0x006ecb70
void NuRndrDwaInit(void) {
  DwaWeightCapacity = 0x4000;
  DwaPointerCapacity = 0x4000;
  DwaBlockCapacity = 0x2000;
  DwaEnabled = 1;
  DwaBlockCount = 0;
  g_dwa_limit = 0xef00;
  g_dwa_count = 0x800;
  memset(DwaBlockTable, 0, sizeof(DwaBlockTable));
  DwaStreamCapacity = 0x2000;
}

struct numtx_s;
void NuMtxSetIdentity(numtx_s *m);
void NuRndrInitGeneric(void);
struct RndrEntry28 {
  u16 v;
  char pad[0x26];
};
extern numtx_s g_rndr_mtx_29dcac8;
extern i32 g_rndr_29dcc70, g_rndr_29dcc74;
struct RndrV3 {
  f32 x, y, z;
};
extern RndrV3 g_rndr_29dcc34;
extern f32 g_rndr_29f4628, g_rndr_29f462c;
extern u32 g_rndr_299658c;
extern RndrEntry28 g_rndr_entries_b0bb20[32];

// FUNCTION: LEGOBATMAN 0x006ecbd0
void NuRndrStateInit006ecbd0(void) {
  g_rndr_29dcc70 = 1;
  g_rndr_29dcc74 = 1;
  NuMtxSetIdentity(&g_rndr_mtx_29dcac8);
  RndrV3 v;
  v.x = 0.0f;
  v.y = -0.75f;
  v.z = -0.75f;
  g_rndr_29dcc34 = v;
  g_rndr_29f4628 = 4.0f;
  g_rndr_29f462c = 6.0f;
  g_rndr_299658c = 0x101010;
  for (i32 i = 0; i < 32; i++) {
    g_rndr_entries_b0bb20[i].v = 0;
  }
  NuRndrInitGeneric();
}

// FUNCTION: LEGOBATMAN 0x006ecc70
void Unk_006ecc70(void) {}

// GLOBAL: LEGOBATMAN 0x009a1970
extern i32 g_dwa_limit;
// GLOBAL: LEGOBATMAN 0x009a1974
extern i32 g_dwa_count;
// GLOBAL: LEGOBATMAN 0x00b06080
extern void *g_dwa_pool[];
void Unk_006e40d0(void);

extern char g_dwa_block_pool[];

// FUNCTION: LEGOBATMAN 0x006ecdc0
void *NuRndrAllocDWABlock(i32 count) {
  if (count == 0) {
    return NULL;
  }
  i32 size = count * 4 + 0x204;
  g_dwa_limit -= size;
  if (g_dwa_limit < 0) {
    Unk_006e40d0();
    return NULL;
  }
  void *p = g_dwa_block_pool + g_dwa_limit * 0x208;
  memset(p, 0, size);
  return p;
}

// FUNCTION: LEGOBATMAN 0x006ece10
void **NuRndrCreateBlendShapeDWAPointers(i32 count) {
  g_dwa_count -= count;
  if (g_dwa_limit < 0) {
    Unk_006e40d0();
    return NULL;
  }
  return &g_dwa_pool[g_dwa_count];
}

// FUNCTION: LEGOBATMAN 0x006ece40
void Unk_006ece40(void) {}

void FUN_007228d0(i32 paused);
void FUN_007233b0(i32 paused);
extern f32 NuRndrFxHeightOverride, NuRndrFxHeight, NuRndrFxPreviousHeight;
extern u32 NuRndrFxColour;
extern i32 NuRndrFxClearFlags;
// FUNCTION: LEGOBATMAN 0x006ed0e0
void NuRndrFx(i32 paused) {
  FUN_007228d0(paused);
  FUN_007233b0(paused);
  if (NuRndrFxHeightOverride != 0.0f) {
    NuRndrFxHeight = NuRndrFxHeightOverride;
    NuRndrFxColour = 0xc04080c0;
  }
  if (paused != 0) {
    NuRndrFxHeight = NuRndrFxPreviousHeight;
  } else {
    NuRndrFxPreviousHeight = NuRndrFxHeight;
  }
  NuRndrFxClearFlags = 1;
}

// FUNCTION: LEGOBATMAN 0x006ed210
void *Unk_CallReturnNull_006ed210(void) {
  Unk_006e40d0();
  return NULL;
}

void FUN_006ebc80(i32 a, i32 b);
void FUN_006ecbd0(void);

// FUNCTION: LEGOBATMAN 0x006ed260
void FUN_006ed260(i32 a, i32 b) {
  FUN_006ebc80(a, b);
  FUN_006ecbd0();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ed290
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 alpha) {
  NuRndrClear(clear_flags, bottom_colour, alpha);
}

extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
extern f32 g_vpCurrentMinZ;
struct VPST_MAT {
  f32 m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32,
      m33;
};
extern VPST_MAT NuCameraScalingTemplate;
static const f64 NuQFntHalfScale = 0.5;

// FUNCTION: LEGOBATMAN 0x006ed480
void Unk_006ed480(void) {}

// FUNCTION: LEGOBATMAN 0x006ed570
void Unk_006ed570(void) {}

// FUNCTION: LEGOBATMAN 0x006ed650
void Unk_006ed650(void) {}

// FUNCTION: LEGOBATMAN 0x006ed660
void Unk_006ed660(void) {}

// FUNCTION: LEGOBATMAN 0x006ed670
void Unk_ClearOut_006ed670(i32 *out) { *out = 0; }

// FUNCTION: LEGOBATMAN 0x006ed680
void Unk_006ed680(void) {}

struct VpDevView {
  i32 x, y, width, height, min_z, max_z;
  i32 rest[10];
};
struct VpRestoreViewport {
  i32 x, y;
  u32 width, height;
  i32 min_z, max_z;
};
extern VpDevView vpCurrent_29e3ae0;
extern VpDevView vpDevice_29edbb0;
extern i32 vport_inval_29de424;
extern "C" void NuVpSubmit(const void *viewport);

// FUNCTION: LEGOBATMAN 0x006ed690
void NuVpRestore(void) {
  VpRestoreViewport viewport;
  vpCurrent_29e3ae0 = vpDevice_29edbb0;
  viewport.x = vpDevice_29edbb0.x;
  viewport.y = vpDevice_29edbb0.y;
  viewport.width = vpDevice_29edbb0.width;
  viewport.height = vpDevice_29edbb0.height;
  viewport.min_z = vpDevice_29edbb0.min_z;
  viewport.max_z = vpDevice_29edbb0.max_z;
  viewport.width >>= 4;
  viewport.height >>= 4;
  NuVpSubmit(&viewport);
  vport_inval_29de424 = 1;
}

// FUNCTION: LEGOBATMAN 0x006ed8e0
void NuVpBuildScalingTemplate(void) {
  f32 width = (f32)PS2_REZ_W;
  f32 height = (f32)PS2_REZ_H;
  f32 min_z = g_vpCurrentMinZ;
  NuCameraScalingTemplate.m00 = width * NuQFntHalfScale;
  NuCameraScalingTemplate.m01 = 0.0f;
  NuCameraScalingTemplate.m02 = 0.0f;
  NuCameraScalingTemplate.m03 = 0.0f;
  NuCameraScalingTemplate.m10 = 0.0f;
  NuCameraScalingTemplate.m11 = (f32)(-height * NuQFntHalfScale);
  NuCameraScalingTemplate.m12 = 0.0f;
  NuCameraScalingTemplate.m13 = 0.0f;
  NuCameraScalingTemplate.m20 = 0.0f;
  NuCameraScalingTemplate.m21 = 0.0f;
  NuCameraScalingTemplate.m22 = (f32)(16777215.0 - (f64)min_z);
  NuCameraScalingTemplate.m23 = 0.0f;
  NuCameraScalingTemplate.m30 = width * NuQFntHalfScale + 0.0;
  NuCameraScalingTemplate.m31 = (f32)(0.0 + (f64)height * NuQFntHalfScale);
  NuCameraScalingTemplate.m32 = min_z;
  NuCameraScalingTemplate.m33 = 1.0f;
}

struct RPV_PREFIX {
  f32 source_x, source_y, source_right, source_bottom;
  f32 dest_x, dest_y, dest_right, dest_bottom;
  f32 width_scale, height_scale, x_offset, y_offset;
  struct {
    f32 x_scale, y_scale, x_offset, y_offset;
  } projection_adjust;
};
extern RPV_PREFIX RenderPostViewportPrefix;
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;

// FUNCTION: LEGOBATMAN 0x006edc80
void RenderPostViewportSet(f32 source_x, f32 source_y, f32 source_right,
                           f32 source_bottom, f32 dest_x, f32 dest_y,
                           f32 dest_right, f32 dest_bottom) {
  RenderPostViewportPrefix.source_x = source_x;
  RenderPostViewportPrefix.source_y = source_y;
  RenderPostViewportPrefix.source_right = source_right;
  RenderPostViewportPrefix.source_bottom = source_bottom;
  RenderPostViewportPrefix.dest_x = dest_x;
  RenderPostViewportPrefix.dest_y = dest_y;
  RenderPostViewportPrefix.dest_right = dest_right;
  RenderPostViewportPrefix.dest_bottom = dest_bottom;
  RenderPostViewportPrefix.x_offset = dest_x;
  RenderPostViewportPrefix.y_offset = dest_y;
  f32 width = (f32)PS2_VREZ_W;
  RenderPostViewportPrefix.width_scale = (dest_right - dest_x) / width;
  f32 height = (f32)PS2_VREZ_H;
  RenderPostViewportPrefix.height_scale = (dest_bottom - dest_y) / height;
  RenderPostViewportPrefix.projection_adjust.x_scale =
      width / (source_right - source_x);
  RenderPostViewportPrefix.projection_adjust.y_scale =
      height / (source_bottom - source_y);
  RenderPostViewportPrefix.projection_adjust.x_offset =
      ((width - source_right) - source_x) * 2.0f / width;
  RenderPostViewportPrefix.projection_adjust.y_offset =
      ((height - source_bottom) - source_y) * -2.0f / height;
}

struct DEBRIS_PARTICLE_CHUNK {
  u8 command;
  u8 pad[3];
  DEBRIS_PARTICLE_CHUNK *next;
};
struct DEBRISPARTICLE {
  struct {
    f32 x, y, z;
  } position;
  f32 start_time;
  struct {
    f32 x, y, z;
  } momentum;
  f32 inverse_lifetime;
};
struct DEBRIS_PARTICLE_FRAME { // 0x28
  struct {
    f32 x, y, z;
  } position; // 0x00
  struct {
    f32 x, y, z;
  } texture_offset; // 0x0c
  struct {
    f32 x, y, z;
  } extent;   // 0x18
  u32 colour; // 0x24
};
struct debris_part_header_s {       // 0xa4c
  u8 fields_000[16];                // 0x000
  f32 gravity;                      // 0x010
  f32 last_render_time;             // 0x014
  u8 fields_018[16];                // 0x018
  f32 texture_u0;                   // 0x028
  f32 texture_v0;                   // 0x02c
  f32 texture_u1;                   // 0x030
  f32 texture_v1;                   // 0x034
  u8 fields_038[20];                // 0x038
  DEBRIS_PARTICLE_FRAME frames[64]; // 0x04c
};

struct nuhspecial_s {
  void *scene;
};
struct numtx_s;
void NuSpecialConstAlpha(int enabled, f32 alpha);
int NuDisplayListRndrSpecial(nuhspecial_s *handle, numtx_s *matrix, int a,
                             void *b, void *c);
// FUNCTION: LEGOBATMAN 0x006edd70
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha) {
  i32 result;
  if (handle->scene == NULL) {
    return 0;
  }
  if (alpha <= 0.0f) {
    return 0;
  }
  if (alpha < 1.0f) {
    NuSpecialConstAlpha(1, alpha);
    result = NuDisplayListRndrSpecial(handle, matrix, 0, NULL, NULL);
    NuSpecialConstAlpha(0, 0.0f);
  } else {
    result = NuDisplayListRndrSpecial(handle, matrix, 0, NULL, NULL);
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x006edfd0
int Unk_ReturnZero_006edfd0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006edfe0
void Unk_006edfe0(void) {}

// GLOBAL: LEGOBATMAN 0x029dcd0c
extern i32 g_unk_029dcd0c;

struct nuvec_s {
  f32 x, y, z;
};
struct nuvec4_s {
  f32 x, y, z, w;
};
struct numtx_s {
  f32 m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32,
      m33;
};
typedef nuvec_s NUVEC;
typedef nuvec4_s NUVEC4;
typedef numtx_s NUMTX;
extern NUMTX g_camera_mtx_029f3d20;
extern NUMTX numtx_identity;
void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecLerp(NUVEC *out, NUVEC *left, NUVEC *right, f32 t);
void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
f32 NuVecNorm(NUVEC *out, NUVEC *v);
f32 NuVecDot(NUVEC *a, NUVEC *b);
void NuVecNeg(NUVEC *out, NUVEC *v);
extern "C" f32 NuFsqrt(f32 f);
void NuRndrStateSetSpecularLightEx(const NUVEC *direction, const NUMTX *m,
                                   const NUVEC *intensity);

// FUNCTION: LEGOBATMAN 0x006edff0
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity) {
  static NUVEC rndrstream_specular_dir = {0.0f, 0.0f, 1.0f};
  static NUVEC4 rndrstream_specular_intensity = {1.0f, 1.0f, 1.0f, 1.0f};
  static NUVEC camvec = {0.0f, 0.0f, -1.0f};
  NUVEC view_direction;
  NUVEC half_direction;
  NUVEC light_direction;
  NUVEC eye_direction;
  NUVEC axis;
  NUMTX matrix;
  f32 horizontal;
  f32 facing;
  f32 weight;
  f32 remainder;
  if (direction != NULL) {
    rndrstream_specular_dir = *direction;
  }
  if (intensity != NULL) {
    rndrstream_specular_intensity = *intensity;
  }
  NuVecInvMtxRotate(&view_direction, &rndrstream_specular_dir,
                    &g_camera_mtx_029f3d20);
  NuVecLerp(&half_direction, &view_direction, &camvec, 0.5f);
  NuVecMtxRotate(&half_direction, &half_direction, &g_camera_mtx_029f3d20);
  NuVecNorm(&half_direction, &half_direction);
  NuVecNorm(&light_direction, &rndrstream_specular_dir);
  eye_direction.x = -g_camera_mtx_029f3d20.m20;
  eye_direction.y = -g_camera_mtx_029f3d20.m21;
  eye_direction.z = -g_camera_mtx_029f3d20.m22;
  facing = NuVecDot(&eye_direction, &light_direction);
  axis = half_direction;
  matrix = numtx_identity;
  horizontal = NuFsqrt(axis.x * axis.x + axis.z * axis.z);
  if (horizontal > 1.1754943508222875e-38f) {
    matrix.m00 = axis.z / horizontal;
    matrix.m10 = (axis.x * axis.y) / horizontal;
    matrix.m20 = -axis.x;
    matrix.m01 = 0.0f;
    matrix.m11 = horizontal;
    matrix.m21 = axis.y;
    matrix.m02 = axis.x / horizontal;
    matrix.m12 = (axis.z * -axis.y) / horizontal;
    matrix.m22 = axis.z;
  } else {
    matrix.m11 = matrix.m22 = 0.0f;
    matrix.m21 = axis.y;
    matrix.m12 = -axis.y;
  }
  matrix.m31 = matrix.m30 = 0.5f;
  if (facing < 0.0f) {
    weight = facing * facing;
    weight *= weight;
    weight *= weight;
    weight *= weight;
    weight *= weight;
    remainder = 1.0f - weight;
    if (matrix.m00 * light_direction.x + matrix.m10 * light_direction.y +
            matrix.m20 * light_direction.z >=
        0.0f) {
      matrix.m00 = matrix.m00 * remainder + light_direction.x * weight;
      matrix.m10 = matrix.m10 * remainder + light_direction.y * weight;
      matrix.m20 = matrix.m20 * remainder + light_direction.z * weight;
    } else {
      matrix.m00 = matrix.m00 * remainder - light_direction.x * weight;
      matrix.m10 = matrix.m10 * remainder - light_direction.y * weight;
      matrix.m20 = matrix.m20 * remainder - light_direction.z * weight;
    }
    if (matrix.m01 * light_direction.x + matrix.m11 * light_direction.y +
            matrix.m21 * light_direction.z >=
        0.0f) {
      matrix.m01 = matrix.m01 * remainder + light_direction.x * weight;
      matrix.m11 = matrix.m11 * remainder + light_direction.y * weight;
      matrix.m21 = matrix.m21 * remainder + light_direction.z * weight;
    } else {
      matrix.m01 = matrix.m01 * remainder - light_direction.x * weight;
      matrix.m11 = matrix.m11 * remainder - light_direction.y * weight;
      matrix.m21 = matrix.m21 * remainder - light_direction.z * weight;
    }
  }
  NuVecNeg(&view_direction, &view_direction);
  NuRndrStateSetSpecularLightEx(&view_direction, &matrix,
                                (NUVEC *)&rndrstream_specular_intensity);
  return 1;
}

extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);
extern "C" void PCDeviceReleaseTexture(void **texture);
extern void *g_unk02996158[4];

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
extern void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, void *o);
extern i32 g_unk029dcd10;
extern i32 g_unk029dcd14;
extern i32 g_unk029dcd18;
extern i32 g_unk029dcd1c;
extern i32 g_unk029dcd24;
extern i32 g_unk029dcd2c;

// FUNCTION: LEGOBATMAN 0x006ee350
void FUN_006ee350(void) {
  g_unk029dcd14 = 0;
  g_unk029dcd10 = 0;
  g_unk029dcd18 = 0;
  g_unk029dcd2c = 0;
  BeginUnk009d58f4Section();
  for (void **p = g_unk02996158; p != g_unk02996158 + 4; p++) {
    PCDeviceCreateVertexBuffer(g_unk029dcd1c, 0x208, 0, 0, p);
  }
  FUN_005314f0(0, g_unk029dcd1c, (i32)&g_unk029dcd24, 0x2000,
               g_unk02996158[g_unk029dcd14]);
  EndUnk009d58f4Section();
}

// FUNCTION: LEGOBATMAN 0x006ee3d0
void NuRndrReleaseTextures(void) {
  for (void **p = g_unk02996158; p != g_unk02996158 + 4; p++) {
    BeginUnk009d58f4Section();
    PCDeviceReleaseTexture(p);
    EndUnk009d58f4Section();
  }
}

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);
// GLOBAL: LEGOBATMAN 0x029dcd10
extern i32 g_unk029dcd10;
// GLOBAL: LEGOBATMAN 0x029dcd14
extern i32 g_unk029dcd14;
// GLOBAL: LEGOBATMAN 0x029dcd18
extern i32 g_unk029dcd18;
// GLOBAL: LEGOBATMAN 0x029dcd24
extern i32 g_unk029dcd24;
// GLOBAL: LEGOBATMAN 0x029dcd2c
extern i32 g_unk029dcd2c;
// GLOBAL: LEGOBATMAN 0x029dcd30
extern i32 g_unk029dcd30;

// FUNCTION: LEGOBATMAN 0x006ee400
void Unk_ResetRndrState(void) {
  if (g_unk029dcd10 == 0 && g_unk029dcd24 != 0) {
    BeginUnk009d58f4Section();
    FUN_00531520((Unk_VtObj *)g_unk02996158[g_unk029dcd14]);
    EndUnk009d58f4Section();
  }
  g_unk029dcd24 = 0;
  g_unk029dcd14 = 0;
  g_unk029dcd10 = 0;
  g_unk029dcd18 = 0;
  g_unk029dcd2c = 0;
  g_unk029dcd30 = 0;
}

extern u32 g_unk029dcb08[];
extern i32 g_unk029dcd1c;

// FUNCTION: LEGOBATMAN 0x006ee460
i32 FUN_006ee460(void) {
  i32 flag = g_unk029dcd10;
  u32 idx;
  if (flag == 0 && g_unk029dcd24 != 0) {
    BeginUnk009d58f4Section();
    FUN_00531520((Unk_VtObj *)g_unk02996158[g_unk029dcd14]);
    EndUnk009d58f4Section();
    flag = g_unk029dcd10;
  }
  if (flag != 0) {
    idx = g_unk029dcd14 + 1;
    if (idx >= 8) {
      Unk_006e40d0();
      return 0;
    }
    idx &= 7;
  } else {
    idx = g_unk029dcd14 + 1;
    if (idx >= 4) {
      flag = 1;
      idx = 0;
      g_unk029dcd10 = flag;
    } else {
      idx &= 3;
    }
  }
  g_unk029dcd14 = idx;
  g_unk029dcd18 = 0;
  if (flag != 0) {
    g_unk029dcd24 = g_unk029dcb08[idx];
    return 1;
  }
  BeginUnk009d58f4Section();
  FUN_005314f0(0, g_unk029dcd1c, (i32)&g_unk029dcd24, 0x2000,
               g_unk02996158[g_unk029dcd14]);
  EndUnk009d58f4Section();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ee540
void Unk_SetGlobal_006ee540(i32 value) { g_unk_029dcd0c = value; }

// FUNCTION: LEGOBATMAN 0x006ee5c0
DEBRIS_PARTICLE_CHUNK *CreateDmaParticleSet(void *memory, i32 *size) {
  u8 *cursor = (u8 *)memory;
  u8 *start = cursor;
  DEBRIS_PARTICLE_CHUNK *chunk = (DEBRIS_PARTICLE_CHUNK *)cursor;
  DEBRISPARTICLE *particle;
  i32 i;
  chunk->command = 0x52;
  chunk->next = NULL;
  cursor += 0x10;
  ((u32 *)cursor)[1] = 0;
  ((u32 *)cursor)[2] = 0;
  ((u32 *)cursor)[3] = 0;
  ((u32 *)cursor)[4] = 0;
  cursor += 0x10;
  for (i = 0; i < 32; ++i) {
    particle = (DEBRISPARTICLE *)cursor;
    particle->position.x = 1.0f;
    particle->position.y = 2.0f;
    particle->position.z = 3.0f;
    particle->momentum.x = 4.0f;
    particle->momentum.y = 5.0f;
    particle->momentum.z = 6.0f;
    particle->start_time = -1.0f;
    particle->inverse_lifetime = 128.0f;
    cursor += sizeof(DEBRISPARTICLE);
  }
  *(u32 *)cursor = 0;
  cursor += sizeof(u32);
  *size = cursor - start;
  return (DEBRIS_PARTICLE_CHUNK *)start;
}

// FUNCTION: LEGOBATMAN 0x006ee680
// from saga-pc nu2api/nu3d_pc_includes.cpp
debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size) {
  u8 *cursor = (u8 *)(((u32)memory + 0xf) & ~0xf);
  u8 *start = cursor;
  debris_part_header_s *header = (debris_part_header_s *)cursor;
  cursor = (u8 *)&header->frames[64];
  *size = cursor - start;
  return (debris_part_header_s *)start;
}

// FUNCTION: LEGOBATMAN 0x006ee6a0
// from saga-pc nu2api/nu3d_pc_includes.cpp
void LinkDmaParticalSets(DEBRIS_PARTICLE_CHUNK **chunks, i32 count) {
  DEBRIS_PARTICLE_CHUNK *chunk = chunks[count - 1];
  i32 i;
  chunk->command = 0x52;
  chunk->next = NULL;
  for (i = count - 2; i >= 0; --i) {
    chunk = chunks[i];
    chunk->command = 0x4e;
    chunk->next = chunks[i + 1];
  }
}

struct NULGTVERTEX {
  f32 x, y, z;
  u32 colour;
  f32 u, v;
};
union NUPRIM_SBP {
  NULGTVERTEX *vertex_ptr;
  u32 addr;
  void *void_ptr;
};
extern NUPRIM_SBP *NuPrimStreamBufferPointer;
extern i32 NuPrimVertexCount;
extern i32 NuPrimCurrentPrimitiveType;
extern f32 NuPrimXScale, NuPrimYScale, NuPrimXBias, NuPrimYBias;

extern i32 g_unk029dcd38;
extern i32 *g_unk029dcd3c;
extern i32 g_unk029dcd54;

// FUNCTION: LEGOBATMAN 0x006ee6e0
extern NUVEC NuRndrDebBase;
extern NUVEC NuRndrDebRange;

void NuRndrParticleSetRepeat(NUVEC *position) {
  NUVEC repeat;
  repeat.x = (position->x - NuRndrDebBase.x) / NuRndrDebRange.x;
  repeat.y = (position->y - NuRndrDebBase.y) / NuRndrDebRange.y;
  repeat.z = (position->z - NuRndrDebBase.z) / NuRndrDebRange.z;
  repeat.x -= (f32)((i32)(repeat.x + 65536.0) - 65536);
  repeat.y -= (f32)((i32)(repeat.y + 65536.0) - 65536);
  repeat.z -= (f32)((i32)(repeat.z + 65536.0) - 65536);
  position->x = NuRndrDebBase.x + repeat.x * NuRndrDebRange.x;
  position->y = NuRndrDebBase.y + repeat.y * NuRndrDebRange.y;
  position->z = NuRndrDebBase.z + repeat.z * NuRndrDebRange.z;
}

// FUNCTION: LEGOBATMAN 0x006ef210
void NuPrimFlushCount(void) {
  *g_unk029dcd3c = g_unk029dcd38;
  g_unk029dcd54 += g_unk029dcd38;
  g_unk029dcd38 = 0;
}

// FUNCTION: LEGOBATMAN 0x006ef240
void NuPrimFlushCount2(void) {
  *g_unk029dcd3c = g_unk029dcd38;
  g_unk029dcd54 += g_unk029dcd38;
  g_unk029dcd38 = 0;
}

// FUNCTION: LEGOBATMAN 0x006ef270
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z) {
  NuPrimStreamBufferPointer->vertex_ptr->x = NuPrimXScale * x + NuPrimXBias;
  NuPrimStreamBufferPointer->vertex_ptr->y = NuPrimYScale * y + NuPrimYBias;
  NuPrimStreamBufferPointer->vertex_ptr->z = z;
  NuPrimStreamBufferPointer->addr += sizeof(NULGTVERTEX);
  NuPrimVertexCount++;

  if (NuPrimCurrentPrimitiveType == 0x10 && (NuPrimVertexCount & 1) == 0) {
    /* Expand the two sprite corners just written into two triangles. */
    NULGTVERTEX *next = NuPrimStreamBufferPointer->vertex_ptr;
    NuPrimStreamBufferPointer->void_ptr = next + 4;
    NuPrimVertexCount += 4;
    next[0] = next[-1];
    next[1] = next[-1];
    next[2].x = next[-2].x;
    next[2].y = next[-1].y;
    next[2].z = next[-1].z;
    next[2].colour = next[-1].colour;
    next[2].u = next[-2].u;
    next[2].v = next[-1].v;
    next[-1].x = next[0].x;
    next[-1].y = next[-2].y;
    next[-1].z = next[-2].z;
    next[-1].colour = next[-2].colour;
    next[-1].u = next[0].u;
    next[-1].v = next[-2].v;
    next[3] = next[-2];
  }
}

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
extern u32 g_unk029dcd4c;
extern void *g_unk029d106c;

extern u32 g_unk009a1a78;
extern u32 g_unk029dcd50;

// FUNCTION: LEGOBATMAN 0x006ef3a0
void NuRndrRoundDownTo24(void) {
  u32 q = g_unk009a1a78 / 24;
  g_unk029dcd50 = q;
  g_unk029dcd4c = q * 24;
}

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);
extern i32 g_unk029d1040;

extern i32 g_unk029dcd40;
extern i32 g_unk00b0bab8[];
extern f32 g_unk009a1a70, g_unk009a1a74, g_unk029dcd44, g_unk029dcd48;

// FUNCTION: LEGOBATMAN 0x006ef3d0
void FUN_006ef3d0(i32 mode) {
  g_unk00b0bab8[g_unk029dcd40] = mode;
  switch (mode) {
  case 0:
    g_unk009a1a70 = 0.003125f;
    g_unk009a1a74 = -0.008928571827709675f;
    g_unk029dcd44 = -1.0f;
    g_unk029dcd48 = 1.0f;
    break;
  case 1:
    g_unk009a1a74 = g_unk009a1a70 = 1.0f;
    g_unk029dcd48 = g_unk029dcd44 = 0.0f;
    break;
  case 2:
    g_unk009a1a70 = 2.0f;
    g_unk009a1a74 = -2.0f;
    g_unk029dcd44 = -1.0f;
    g_unk029dcd48 = 1.0f;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006ef450
void NuRndrReleaseVertexBuffer(void) {
  if (g_unk029d1040 != 0) {
    BeginUnk009d58f4Section();
    FUN_00531520((Unk_VtObj *)g_unk029d106c);
    EndUnk009d58f4Section();
    g_unk029d1040 = 0;
  }
  PCDeviceReleaseTexture(&g_unk029d106c);
}

// FUNCTION: LEGOBATMAN 0x006ef490
void FUN_006ef490(void) {
  PCDeviceCreateVertexBuffer(g_unk029dcd4c, 0x208, 0, 0, &g_unk029d106c);
}

// FUNCTION: LEGOBATMAN 0x006ef4b0
extern "C" void Initialise_PS(void *state) {
  *(u32 *)((u8 *)state + 0x13c) = 0x2993f80;
}

struct PFR_ROOM {
  i16 *indices;
  char pad4[8];
  i16 count;
};
struct PFR_INST {
  char pad0[0x44];
  u32 flags;
  char pad48[8];
};
struct PFR_SCN {
  char pad0[0x20];
  PFR_INST *instances;
  char pad24[0xec];
  void *display_list;
};
extern u8 NuPortalVisibilityBits[];

// FUNCTION: LEGOBATMAN 0x006ef4c0
void PortalFlagRoomVisible(PFR_ROOM *room, PFR_SCN *scene) {
  i32 i;
  if (scene->display_list != NULL) {
    for (i = 0; i < room->count; ++i) {
      i32 index = room->indices[i];
      NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
    }
  } else {
    for (i = 0; i < room->count; ++i) {
      scene->instances[room->indices[i]].flags |= 4;
    }
  }
}

struct SAIV_SCN {
  char pad0[0x1c];
  i32 num_instances;
  PFR_INST *instances;
  char pad24[0xec];
  void *display_list;
};
// FUNCTION: LEGOBATMAN 0x006ef540
void SetAllInstancesVisible(SAIV_SCN *scene) {
  i32 i;
  if (scene->display_list != NULL) {
    memset(NuPortalVisibilityBits, 255, 0x271);
  } else {
    for (i = 0; i < scene->num_instances; ++i) {
      scene->instances[i].flags |= 4;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ef590
void SetAllInstancesHidden(SAIV_SCN *scene) {
  i32 i;
  if (scene->display_list != NULL) {
    memset(NuPortalVisibilityBits, 0, 0x271);
  } else {
    for (i = 0; i < scene->num_instances; ++i) {
      scene->instances[i].flags &= ~4U;
    }
  }
}

struct NUMTL_PS {
  char pad0[0x54];
  f32 diffuse_r, diffuse_g, diffuse_b;
  char pad60[0x74 - 0x60];
  i16 texture_id;
  char pad76[0xb4 - 0x76];
  char shader[4];
  i32 diffuse_map_id0;
  char padbc[0xc8 - 0xbc];
  u32 diffuse_colour0;
  char padcc[0x15c - 0xcc];
  u8 texture_unit_count;
  char pad15d[0x1f0 - 0x15d];
  u32 vertex_format;
};
void NuShaderMtlDescInit(void *shader);
// FUNCTION: LEGOBATMAN 0x006ef800
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d) {
  NuShaderMtlDescInit(mtl->shader);
  if (mtl->texture_id > 0) {
    mtl->diffuse_map_id0 = mtl->texture_id;
    if (mtl->texture_unit_count <= 0) {
      mtl->texture_unit_count = 1;
    }
    if ((mtl->vertex_format & 0x3800) <= 0) {
      mtl->vertex_format = (mtl->vertex_format & 0xffffcfff) | 0x800;
    }
  } else {
    u32 colour = static_cast<u8>(mtl->diffuse_b * 255.0) | 0xffffff00;
    colour = (colour << 8) | static_cast<u8>(mtl->diffuse_g * 255.0);
    colour = (colour << 8) | static_cast<u8>(mtl->diffuse_r * 255.0);
    mtl->diffuse_colour0 = colour;
  }
  if (is_3d == 0) {
    mtl->vertex_format |= 0x40000;
  }
}
