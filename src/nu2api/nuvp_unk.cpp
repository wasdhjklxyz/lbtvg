// nu2api/nuvp_unk.cpp: placed by tools/new.py; file name unproven.

#include "nucore/common.h"
#include <stddef.h>

typedef struct PC_VIEWPORT { // size 0x18
  u32 x;                     // 0x00
  u32 y;                     // 0x04
  u32 width;                 // 0x08
  u32 height;                // 0x0c
  f32 min_z;                 // 0x10
  f32 max_z;                 // 0x14
} PC_VIEWPORT;

typedef struct PC_SPECIAL_PROJECTION_ADJUST { // size 0x10
  f32 x_scale;                                // 0x0
  f32 y_scale;                                // 0x4
  f32 x_offset;                               // 0x8
  f32 y_offset;                               // 0xc
} PC_SPECIAL_PROJECTION_ADJUST;

typedef struct render_post_viewport_prefix_s {    // size 0x40
  f32 source_x;                                   // 0x00
  f32 source_y;                                   // 0x04
  f32 source_right;                               // 0x08
  f32 source_bottom;                              // 0x0c
  f32 dest_x;                                     // 0x10
  f32 dest_y;                                     // 0x14
  f32 dest_right;                                 // 0x18
  f32 dest_bottom;                                // 0x1c
  f32 width_scale;                                // 0x20
  f32 height_scale;                               // 0x24
  f32 x_offset;                                   // 0x28
  f32 y_offset;                                   // 0x2c
  PC_SPECIAL_PROJECTION_ADJUST projection_adjust; // 0x30
} RENDER_POST_VIEWPORT_PREFIX;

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

extern i32 PS2_VCNTR_Y;

extern i32 PS2_VREZ_H;

extern i32 PS2_REZ_H;

extern i32 PS2_VCNTR_X;

extern i32 PS2_VREZ_W;

extern i32 PS2_REZ_W;

extern NUVPCURRENT vpCurrent;

extern RENDER_POST_VIEWPORT_PREFIX RenderPostViewportPrefix;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a280
void NuVpSetPosition2(f32 x, f32 y) {
  x += RenderPostViewportPrefix.x_offset;
  y += RenderPostViewportPrefix.y_offset;
  vpCurrent.x = (i32)((PS2_REZ_W * x / PS2_VREZ_W +
                       ((f32)PS2_VCNTR_X - (PS2_REZ_W >> 1))) *
                      16.0f);
  vpCurrent.y = (i32)((PS2_REZ_H * y / PS2_VREZ_H +
                       ((f32)PS2_VCNTR_Y - (PS2_REZ_H >> 1))) *
                      16.0f);
  vport_inval = 1;
}

static f32 NuFdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f) {
    return 0.0f;
  }
  return a / b;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a320
void NuVpGetPosition2(f32 *x, f32 *y) {
  *x = NuFdiv((f32)vpCurrent.x * 0.0625f -
                  ((f32)PS2_VCNTR_X - (f32)(PS2_REZ_W >> 1)),
              NuFdiv((f32)PS2_REZ_W, (f32)PS2_VREZ_W));
  *y = NuFdiv((f32)vpCurrent.y * 0.0625f -
                  ((f32)PS2_VCNTR_Y - (f32)(PS2_REZ_H >> 1)),
              NuFdiv((f32)PS2_REZ_H, (f32)PS2_VREZ_H));
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a490
void NuVpSetSize2(f32 width, f32 height) {
  width *= RenderPostViewportPrefix.width_scale;
  height *= RenderPostViewportPrefix.height_scale;
  vpCurrent.width = (i32)((f64)PS2_REZ_W * width / PS2_VREZ_W * 16.0);
  vpCurrent.height = (i32)((f64)PS2_REZ_H * height / PS2_VREZ_H * 16.0);
  vport_inval = 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a500
void NuVpGetSize2(f32 *width, f32 *height) {
  *width = (f32)((vpCurrent.width * 0.0625) / ((f64)PS2_REZ_W / PS2_VREZ_W));
  *height = (f32)((vpCurrent.height * 0.0625) / ((f64)PS2_REZ_H / PS2_VREZ_H));
}

void RenderPostViewportSet(f32 source_x, f32 source_y, f32 source_right,
                           f32 source_bottom, f32 dest_x, f32 dest_y,
                           f32 dest_right, f32 dest_bottom);

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct NUVIEWPORT2 { // size 0x40
  f32 x;                     // 0x00
  f32 y;                     // 0x04
  f32 width;                 // 0x08
  f32 height;                // 0x0c
  f32 min_z;                 // 0x10
  f32 max_z;                 // 0x14
  f32 center_x;              // 0x18
  f32 center_y;              // 0x1c
  f32 clip_min_x;            // 0x20
  f32 clip_min_y;            // 0x24
  f32 clip_max_x;            // 0x28
  f32 clip_max_y;            // 0x2c
  f32 projection_scale_x;    // 0x30
  f32 projection_scale_y;    // 0x34
  f32 scissor_scale_x;       // 0x38
  f32 scissor_scale_y;       // 0x3c
} NUVIEWPORT2;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a540
void NuVpSetCurrent2(NUVIEWPORT2 *viewport) {
  NuVpSetPosition2(viewport->x, viewport->y);
  NuVpSetSize2(viewport->width, viewport->height);
  vpCurrent.center_x = viewport->center_x;
  vpCurrent.center_y = viewport->center_y;
  vpCurrent.clip_min_x = viewport->clip_min_x;
  vpCurrent.clip_min_y = viewport->clip_min_y;
  vpCurrent.clip_max_x = viewport->clip_max_x;
  vpCurrent.clip_max_y = viewport->clip_max_y;
  vpCurrent.projection_scale_x = viewport->projection_scale_x;
  vpCurrent.projection_scale_y = viewport->projection_scale_y;
  vpCurrent.scissor_scale_x = viewport->scissor_scale_x;
  vpCurrent.scissor_scale_y = viewport->scissor_scale_y;
  vport_inval = 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a5e0
void NuVpGetCurrent2(NUVIEWPORT2 *viewport) {
  NuVpGetPosition2(&viewport->x, &viewport->y);
  NuVpGetSize2(&viewport->width, &viewport->height);
  viewport->center_x = vpCurrent.center_x;
  viewport->center_y = vpCurrent.center_y;
  viewport->clip_min_x = vpCurrent.clip_min_x;
  viewport->clip_min_y = vpCurrent.clip_min_y;
  viewport->clip_max_x = vpCurrent.clip_max_x;
  viewport->clip_max_y = vpCurrent.clip_max_y;
  viewport->projection_scale_x = vpCurrent.projection_scale_x;
  viewport->projection_scale_y = vpCurrent.projection_scale_y;
  viewport->scissor_scale_x = vpCurrent.scissor_scale_x;
  viewport->scissor_scale_y = vpCurrent.scissor_scale_y;
}

void NuVpUpdate(void);

extern char g_nuVpUnk029e3ae0[];

extern NUVPCURRENT g_unk009a7220;
// FUNCTION: LEGOBATMAN 0x0071a710
void FUN_0071a710(NUVPCURRENT *out) {
  if (out)
    *out = g_unk009a7220;
}

// FUNCTION: LEGOBATMAN 0x0071a750
char *NuVp_GetUnk029e3ae0(void) { return g_nuVpUnk029e3ae0; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a760
void NuViewPortSet(f32 left, f32 top, f32 right, f32 bottom) {
  static NUVIEWPORT2 vp = {
      0.0f,  0.0f,  640.0f, 224.0f, 8388607.0f, 0.0f, 0.5f, 0.5f,
      0.01f, 0.01f, 0.99f,  0.99f,  0.0f,       0.0f, 0.0f, 0.0f,
  };
  vp.x = left;
  vp.y = top;
  vp.width = right - left;
  vp.height = bottom - top;
  NuVpSetCurrent2(&vp);
  NuVpUpdate();
}

extern const f64 NuQFntHalfScale;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a7a0
void NuVpSetSourceRect(f32 left, f32 top, f32 right, f32 bottom) {
  f32 source_width = right - left;
  f32 source_height = bottom - top;
  f32 width = (f32)PS2_VREZ_W;
  f32 scaled_width = width / source_width * width;
  f32 height = (f32)PS2_VREZ_H;
  f32 scaled_height = height / source_height * height;
  f32 position_y = -top * (scaled_height / source_height) * NuQFntHalfScale;
  f32 position_x = -left * (scaled_width / source_width) * NuQFntHalfScale;
  NuVpSetPosition2(position_x, position_y);
  NuVpSetSize2(scaled_width, scaled_height);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a860
void NuVpSetDestRect(f32 left, f32 top, f32 right, f32 bottom) {
  NuVpSetPosition2(left, top);
  NuVpSetSize2(right - left, bottom - top);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a8b0
void NuVpGetRegions(f32 *source_x, f32 *source_y, f32 *source_right,
                    f32 *source_bottom, f32 *dest_x, f32 *dest_y,
                    f32 *dest_right, f32 *dest_bottom) {
  *source_x = RenderPostViewportPrefix.source_x;
  *source_y = RenderPostViewportPrefix.source_y;
  *source_right = RenderPostViewportPrefix.source_right;
  *source_bottom = RenderPostViewportPrefix.source_bottom;
  *dest_x = RenderPostViewportPrefix.dest_x;
  *dest_y = RenderPostViewportPrefix.dest_y;
  *dest_right = RenderPostViewportPrefix.dest_right;
  *dest_bottom = RenderPostViewportPrefix.dest_bottom;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a920
void RenderPostViewportReset(void) {
  f32 height = (f32)PS2_VREZ_H;
  f32 width = (f32)PS2_VREZ_W;
  RenderPostViewportSet(0.0f, 0.0f, width, height, 0.0f, 0.0f, width, height);
}

extern i32 g_unk029dcd40;
extern i32 g_unk029f19d4;
extern u32 g_unk029f1880;
void FUN_006ef3a0(u32 *a, i32 b);
void FUN_006ef3d0(i32 mode);

// FUNCTION: LEGOBATMAN 0x0071a970
void FUN_0071a970(u32 *p, i32 b) {
  FUN_006ef3a0(p, b);
  g_unk029dcd40++;
  FUN_006ef3d0(0);
  g_unk029f19d4 = 0;
  g_unk029f1880 = (*p + 15) & ~15;
  *p = ((*p + 15) & ~15) + 0xc00;
}

int FUN_00716930(void *pts, int count, int m);

i32 FUN_0071d6a0(void *, void *, void *, i32);

struct PrimVtx_s {
  f32 x, y, z, c, u, v;
};
struct PrimStream_s {
  PrimVtx_s *vertex_ptr;
};
extern PrimStream_s *g_unk029dcd34;
extern i32 g_unk029dcd38;
extern f32 numtx_identity[16];
void FUN_006f5cc0(i32 a, i32 b, void *c, void *d);
extern u8 g_unk029dcc13;
__declspec(noinline) static void FUN_006fda90(u32 c) {
  if (g_unk029dcc13)
    *(u32 *)&g_unk029dcd34->vertex_ptr->c = ((c >> 16) & 0xff) +
                                            ((c & 0xff) << 16) +
                                            (c & 0xff000000) + (c & 0xff00);
  else
    *(u32 *)&g_unk029dcd34->vertex_ptr->c =
        ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) + ((c >> 17) & 0x7f) +
        (c & 0xff000000);
}
void FUN_006ef240(void);

#define OCC_POS(p)                                                             \
  {                                                                            \
    f32 py = (p)->y;                                                           \
    f32 pz = (p)->z;                                                           \
    g_unk029dcd34->vertex_ptr->x = (p)->x;                                     \
    g_unk029dcd34->vertex_ptr->y = py;                                         \
    g_unk029dcd34->vertex_ptr->z = pz;                                         \
    g_unk029dcd34->vertex_ptr++;                                               \
    g_unk029dcd38++;                                                           \
  }

// FUNCTION: LEGOBATMAN 0x0071aac0
void OccluderDrawTriangleOutline(f32 *a, f32 *b, f32 *c, i32 colour) {
  i32 packed = colour;
  FUN_006f5cc0(15, 5, 0, 0);
  FUN_006fda90(packed);
  OCC_POS((PrimVtx_s *)a);
  FUN_006fda90(packed);
  OCC_POS((PrimVtx_s *)b);
  FUN_006fda90(packed);
  OCC_POS((PrimVtx_s *)c);
  FUN_006fda90(packed);
  OCC_POS((PrimVtx_s *)a);
  FUN_006ef240();
}

// STUB: LEGOBATMAN 0x0071ae30
// does not compile yet: C2061: syntax error : identifier 'NUMTL'
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
extern "C" void NuRndrRect(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0, f32 v0, f32 u1, f32 v1, i32 colour, NUMTL *material) {
    NuPrim2DBegin(16, 7, material);
    NuRndrPrimUV(u0, v0);
    NuRndrPrimSetColourLocal(colour);
    NuPrim2DAddXYZ(x, y, z);
    NuRndrPrimUV(u1, v1);
    NuRndrPrimSetColourLocal(colour);
    NuPrim2DAddXYZ(x + width, y + height, z);
    NuPrim2DEnd();
}
#endif

void FUN_006f5b20(i32 a, i32 b, void *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void FUN_006ef210(void);

// FUNCTION: LEGOBATMAN 0x0071af80
void FUN_0071af80(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material) {
  f32 fx = (f32)(x * 0.0625);
  f32 fy = (f32)(y * 0.0625);
  FUN_006f5b20(16, 7, material);
  FUN_006fda90(colour);
  PrimVtx_s *o = g_unk029dcd34->vertex_ptr;
  o->u = 0.0f;
  o->v = 0.0f;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  FUN_006fda90(colour);
  o = g_unk029dcd34->vertex_ptr;
  o->u = 1.0f;
  o->v = 1.0f;
  fy = (f32)(h * 0.0625) + fy;
  fx = (f32)(w * 0.0625) + fx;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  FUN_006ef210();
}

// STUB: LEGOBATMAN 0x0071b050
// does not compile yet: C2061: syntax error : identifier 'NUMTL'
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
void NuRndrRectUV2dNoScale(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0, f32 v0, f32 u1, f32 v1, i32 colour, NUMTL *material) {
    NuPrim2DBegin(16, 7, material);
    NuRndrPrimUV(u0, v0);
    NuRndrPrimSetColourLocal(colour);
    NuPrim2DAddXYZ(x, y, 0.0f);
    NuRndrPrimUV(u1, v1);
    NuRndrPrimSetColourLocal(colour);
    NuPrim2DAddXYZ(x + width, y + height, 0.0f);
    NuPrim2DEnd();
}
#endif

struct RndrVtx3d_s {
  f32 x, y, z;
  char pad0[0xc];
  u32 colour;
  f32 u, v;
};

void FUN_006f5b20(i32 a, i32 b, void *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

// FUNCTION: LEGOBATMAN 0x0071b100
void FUN_0071b100(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1,
                  u32 colour, void *material) {
  f32 fx = (f32)(x * 0.0625);
  f32 fy = (f32)(y * 0.0625);
  FUN_006f5b20(16, 7, material);
  PrimVtx_s *o = g_unk029dcd34->vertex_ptr;
  o->u = u0;
  o->v = v0;
  FUN_006fda90(colour);
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  o = g_unk029dcd34->vertex_ptr;
  o->u = u1;
  o->v = v1;
  FUN_006fda90(colour);
  fy = (f32)(h * 0.0625) + fy;
  fx = (f32)(w * 0.0625) + fx;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  FUN_006ef210();
}

// FUNCTION: LEGOBATMAN 0x0071b1e0
i32 FUN_0071b1e0(f32 *p, void *material, i32 count) {
  FUN_006f5b20(14, 7, material);
  for (i32 i = 0; i < count; i++) {
    FUN_006fda90(0xffffffff);
    PrimVtx_s *o = g_unk029dcd34->vertex_ptr;
    o->u = 0.0f;
    o->v = 0.0f;
    NuPrim2DAddXYZ(p[0] * 0.0625, p[1] * 0.0625, 0.0f);
    p += 7;
  }
  NuPrimFlushCount();
  return 1;
}

// STUB: LEGOBATMAN 0x0071b3d0
void FUN_0071b3d0(i32 x, i32 y, i32 w, i32 h, u32 *colours, void *material) {
  double k = 0.0625;
  f32 fx = (f32)(x * k);
  f32 fy = (f32)(y * k);
  f32 fw = (f32)(w * k);
  f32 fh = (f32)(h * k);
  PrimVtx_s *o;
  FUN_006f5b20(13, 7, material);
  FUN_006fda90(colours[0]);
  o = g_unk029dcd34->vertex_ptr;
  o->u = 0.0f;
  o->v = 0.0f;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  FUN_006fda90(colours[1]);
  o = g_unk029dcd34->vertex_ptr;
  o->u = 1.0f;
  o->v = 0.0f;
  fw = fw + fx;
  NuPrim2DAddXYZ(fw, fy, 0.0f);
  FUN_006fda90(colours[2]);
  o = g_unk029dcd34->vertex_ptr;
  o->u = 0.0f;
  o->v = 1.0f;
  fy = fh + fy;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  FUN_006fda90(colours[3]);
  o = g_unk029dcd34->vertex_ptr;
  o->u = 1.0f;
  o->v = 1.0f;
  NuPrim2DAddXYZ(fw, fy, 0.0f);
  FUN_006ef210();
}

// FUNCTION: LEGOBATMAN 0x0071b500
i32 NuRndrLine3d(RndrVtx3d_s *vertices, void *material, void *matrix) {
  FUN_006f5cc0(14, 7, material, matrix);
  FUN_006fda90(vertices[0].colour);
  {
    f32 u = vertices[0].u;
    f32 v = vertices[0].v;
    PrimVtx_s *output = g_unk029dcd34->vertex_ptr;
    output->u = u;
    output->v = v;
    f32 x = vertices[0].x;
    f32 y = vertices[0].y;
    f32 z = vertices[0].z;
    g_unk029dcd34->vertex_ptr->x = x;
    g_unk029dcd34->vertex_ptr->y = y;
    g_unk029dcd34->vertex_ptr->z = z;
    g_unk029dcd34->vertex_ptr++;
    ++g_unk029dcd38;
  }
  FUN_006fda90(vertices[1].colour);
  {
    f32 u = vertices[1].u;
    f32 v = vertices[1].v;
    PrimVtx_s *output = g_unk029dcd34->vertex_ptr;
    output->u = u;
    output->v = v;
    f32 x = vertices[1].x;
    f32 y = vertices[1].y;
    f32 z = vertices[1].z;
    g_unk029dcd34->vertex_ptr->x = x;
    g_unk029dcd34->vertex_ptr->y = y;
    g_unk029dcd34->vertex_ptr->z = z;
    g_unk029dcd34->vertex_ptr++;
    ++g_unk029dcd38;
  }
  FUN_006ef240();
  return 1;
}

// STUB: LEGOBATMAN 0x0071b5e0
void FUN_0071b5e0(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, u32 colour) {
  FUN_006f5cc0(14, 5, NULL, numtx_identity);
  FUN_006fda90(colour);
  g_unk029dcd34->vertex_ptr->u = 0.0f;
  g_unk029dcd34->vertex_ptr->v = 0.0f;
  g_unk029dcd34->vertex_ptr->x = x0;
  g_unk029dcd34->vertex_ptr->y = y0;
  g_unk029dcd34->vertex_ptr->z = z0;
  g_unk029dcd34->vertex_ptr++;
  ++g_unk029dcd38;
  FUN_006fda90(colour);
  g_unk029dcd34->vertex_ptr->u = 1.0f;
  g_unk029dcd34->vertex_ptr->v = 1.0f;
  g_unk029dcd34->vertex_ptr->x = x1;
  g_unk029dcd34->vertex_ptr->y = y1;
  g_unk029dcd34->vertex_ptr->z = z1;
  g_unk029dcd34->vertex_ptr++;
  ++g_unk029dcd38;
  FUN_006ef240();
}

// FUNCTION: LEGOBATMAN 0x0071b680
void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1,
                     i32 colour) {
  FUN_006f5cc0(14, 5, NULL, numtx_identity);
  FUN_006fda90(colour);
  g_unk029dcd34->vertex_ptr->x = x0;
  g_unk029dcd34->vertex_ptr->y = y0;
  g_unk029dcd34->vertex_ptr->z = z0;
  *(u32 *)g_unk029dcd34 += 0x18;
  ++g_unk029dcd38;
  FUN_006fda90(colour);
  g_unk029dcd34->vertex_ptr->x = x1;
  g_unk029dcd34->vertex_ptr->y = y1;
  g_unk029dcd34->vertex_ptr->z = z1;
  *(u32 *)g_unk029dcd34 += 0x18;
  ++g_unk029dcd38;
  FUN_006ef240();
}

void FUN_006ef210(void);

// FUNCTION: LEGOBATMAN 0x0071b710
void FUN_0071b710(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1,
                  u32 colour, void *material, i32 z) {
  f32 fx = (f32)(x * 0.0625);
  f32 fy = (f32)(y * 0.0625);
  f32 fz = (f32)(z * 5.960465188081798e-08);
  FUN_006f5b20(16, 7, material);
  PrimVtx_s *o = g_unk029dcd34->vertex_ptr;
  o->u = u0;
  o->v = v0;
  FUN_006fda90(colour);
  NuPrim2DAddXYZ(fx, fy, fz);
  o = g_unk029dcd34->vertex_ptr;
  o->u = u1;
  o->v = v1;
  FUN_006fda90(colour);
  fy = (f32)(h * 0.0625) + fy;
  fx = (f32)(w * 0.0625) + fx;
  NuPrim2DAddXYZ(fx, fy, fz);
  FUN_006ef210();
}

// STUB: LEGOBATMAN 0x0071b8c0
void FUN_0071b8c0(i32 *pos, f32 *uv, i32 count, u32 colour, void *material) {
  FUN_006f5b20(13, 7, material);
  for (i32 i = count; i > 0; i--) {
    FUN_006fda90(colour);
    if (uv != NULL) {
      f32 v = uv[1];
      PrimVtx_s *o = g_unk029dcd34->vertex_ptr;
      o->u = uv[0];
      o->v = v;
    }
    NuPrim2DAddXYZ(pos[0] * 0.0625, pos[1] * 0.0625, 0.0f);
    uv += 2;
    pos += 2;
  }
  FUN_006ef210();
}

#define AXP(X, Y, Z)                                                           \
  {                                                                            \
    g_unk029dcd34->vertex_ptr->x = (X);                                        \
    g_unk029dcd34->vertex_ptr->y = (Y);                                        \
    g_unk029dcd34->vertex_ptr->z = (Z);                                        \
    *(u32 *)g_unk029dcd34 += 0x18;                                             \
    ++g_unk029dcd38;                                                           \
  }

// FUNCTION: LEGOBATMAN 0x0071cb10
void NuRndrAxisBright(void *matrix, f32 length, i32 brightness) {
  f32 base = length * 0.8f;
  f32 width = length * 0.1f;
  i32 red = (i32)(0xff000000u | (brightness & 0xff));
  i32 green = (i32)(0xff000000u | ((brightness & 0xff) << 8));
  i32 blue = (i32)(0xff000000u | ((brightness & 0xff) << 16));
  FUN_006f5cc0(14, 5, NULL, matrix);
  FUN_006fda90(red);
  AXP(0, 0, 0)
  FUN_006fda90(red);
  AXP(length, 0, 0)
  FUN_006fda90(green);
  AXP(0, 0, 0)
  FUN_006fda90(green);
  AXP(0, length, 0)
  FUN_006fda90(blue);
  AXP(0, 0, 0)
  FUN_006fda90(blue);
  AXP(0, 0, length)
  FUN_006ef240();
  FUN_006f5cc0(15, 5, NULL, matrix);
  FUN_006fda90(red);
  AXP(base, -width, 0)
  FUN_006fda90(red);
  AXP(length, 0, 0)
  FUN_006fda90(red);
  AXP(base, width, 0)
  FUN_006ef240();
  FUN_006f5cc0(15, 5, NULL, matrix);
  FUN_006fda90(green);
  AXP(0, base, width)
  FUN_006fda90(green);
  AXP(0, length, 0)
  FUN_006fda90(green);
  AXP(0, base, -width)
  FUN_006ef240();
  FUN_006f5cc0(15, 5, NULL, matrix);
  FUN_006fda90(blue);
  AXP(0, width, base)
  FUN_006fda90(blue);
  AXP(0, 0, length)
  FUN_006fda90(blue);
  AXP(0, -width, base)
  FUN_006ef240();
}

// FUNCTION: LEGOBATMAN 0x0071cea0
void NuRndrAxisArrowsMtx(void *matrix, f32 length, void *material) {
  f32 base = length * 0.8f;
  f32 width = length * 0.1f;
  FUN_006f5cc0(14, 5, material, matrix);
  FUN_006fda90(0xff0000ff);
  AXP(0, 0, 0)
  FUN_006fda90(0xff0000ff);
  AXP(length, 0, 0)
  FUN_006fda90(0xff00ff00);
  AXP(0, 0, 0)
  FUN_006fda90(0xff00ff00);
  AXP(0, length, 0)
  FUN_006fda90(0xffff0000);
  AXP(0, 0, 0)
  FUN_006fda90(0xffff0000);
  AXP(0, 0, length)
  FUN_006ef240();
  FUN_006f5cc0(15, 5, material, matrix);
  FUN_006fda90(0xff0000ff);
  AXP(base, -width, 0)
  FUN_006fda90(0xff0000ff);
  AXP(length, 0, 0)
  FUN_006fda90(0xff0000ff);
  AXP(base, width, 0)
  FUN_006ef240();
  FUN_006f5cc0(15, 5, material, matrix);
  FUN_006fda90(0xff00ff00);
  AXP(0, base, width)
  FUN_006fda90(0xff00ff00);
  AXP(0, length, 0)
  FUN_006fda90(0xff00ff00);
  AXP(0, base, -width)
  FUN_006ef240();
  FUN_006f5cc0(15, 5, material, matrix);
  FUN_006fda90(0xffff0000);
  AXP(0, width, base)
  FUN_006fda90(0xffff0000);
  AXP(0, 0, length)
  FUN_006fda90(0xffff0000);
  AXP(0, -width, base)
  FUN_006ef240();
}

// STUB: LEGOBATMAN 0x0071d230
// does not compile yet: C2065: 'NUVEC' : undeclared identifier
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
extern "C" void NuRndrGrid(NUVEC *centre, NUVEC *size, i32 columns, i32 rows) {
    NUMTX matrix = NuMtxSetIdentityTemplate;
    f32 dx;
    f32 dz;
    f32 pos;
    i32 i;
    matrix.m30 = centre->x;
    matrix.m31 = 0.0f;
    matrix.m32 = centre->z;
    matrix.m00 = size->x * 0.5;
    matrix.m11 = 1.0f;
    matrix.m22 = size->z * 0.5;
    dx = (f32)(2.0 / columns);
    dz = (f32)(2.0 / rows);
    NuPrim3DBegin(14, 5, NULL, &matrix);
    pos = -1.0f;
    for (i = 0; i <= columns; ++i) {
        NuRndrPrimSetColourLocal((i32)0xff00ff00);
        NuRndrPrimPosition(pos, 0.0f, -1.0f);
        NuRndrPrimSetColourLocal((i32)0xff00ff00);
        NuRndrPrimPosition(pos, 0.0f, 1.0f);
        pos += dx;
    }
    pos = -1.0f;
    for (i = 0; i <= rows; ++i) {
        if (NuPrimNeedsOverbrightening != 0) {
            NuPrimStreamBufferPointer->vertex_ptr->colour = 0xff00ff00;
        } else {
            NuPrimStreamBufferPointer->vertex_ptr->colour = 0xff007f00;
        }
        NuRndrPrimPosition(-1.0f, 0.0f, pos);
        if (NuPrimNeedsOverbrightening != 0) {
            NuPrimStreamBufferPointer->vertex_ptr->colour = 0xff00ff00;
        } else {
            NuPrimStreamBufferPointer->vertex_ptr->colour = 0xff007f00;
        }
        NuRndrPrimPosition(1.0f, 0.0f, pos);
        pos += dz;
    }
    NuPrim3DEnd();
}
#endif

// STUB: LEGOBATMAN 0x0071d6a0
// does not compile yet: C2065: 'NURND_VERTEX3D' : undeclared identifier
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
i32 NuRndrStrip3d(NURND_VERTEX3D *vertices, NUMTL *material, NUMTX *matrix, i32 count) {
    i32 i;
    if (count == 0) {
        return 1;
    }
    NuPrim3DBegin(13, 7, material, matrix);
    for (i = 0; i < count; ++i) {
        NULGTVERTEX *output;
        f32 u;
        f32 v;
        f32 x;
        f32 y;
        f32 z;
        NuRndrPrimSetColourLocal((i32)vertices[i].colour);
        u = vertices[i].u;
        v = vertices[i].v;
        output = NuPrimStreamBufferPointer->vertex_ptr;
        output->u = u;
        output->v = v;
        x = vertices[i].position.x;
        y = vertices[i].position.y;
        z = vertices[i].position.z;
        NuPrimStreamBufferPointer->vertex_ptr->x = x;
        NuPrimStreamBufferPointer->vertex_ptr->y = y;
        NuPrimStreamBufferPointer->vertex_ptr->z = z;
        NuPrimStreamBufferPointer->addr += sizeof(NULGTVERTEX);
        ++NuPrimVertexCount;
    }
    NuPrim3DEnd();
    return 1;
}
#endif

// FUNCTION: LEGOBATMAN 0x0071d740
i32 NuRndrStrip3d(void *vertices, i32 count, void *matrix, void *material) {
  return FUN_0071d6a0(vertices, material, matrix, count);
}

// FUNCTION: LEGOBATMAN 0x0071ddc0
void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag) {
  struct E {
    u32 x, y, z;
    f32 r;
    u16 a, b, c, d;
  };
  if (flag == 0 && FUN_00716930(p, 1, 0) != 0) {
    return;
  }
  if (g_unk029f19d4 < 0x80) {
    E *e = &((E *)g_unk029f1880)[g_unk029f19d4];
    e->x = ((u32 *)p)[0];
    e->y = ((u32 *)p)[1];
    e->z = ((u32 *)p)[2];
    ((E *)g_unk029f1880)[g_unk029f19d4].r = r;
    ((E *)g_unk029f1880)[g_unk029f19d4].a = a;
    ((E *)g_unk029f1880)[g_unk029f19d4].b = b;
    ((E *)g_unk029f1880)[g_unk029f19d4].c = c;
    ((E *)g_unk029f1880)[g_unk029f19d4].d = d;
    g_unk029f19d4++;
  }
}
