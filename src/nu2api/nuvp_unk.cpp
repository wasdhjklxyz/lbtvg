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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a920
void RenderPostViewportReset(void) {
  f32 height = (f32)PS2_VREZ_H;
  f32 width = (f32)PS2_VREZ_W;
  RenderPostViewportSet(0.0f, 0.0f, width, height, 0.0f, 0.0f, width, height);
}
