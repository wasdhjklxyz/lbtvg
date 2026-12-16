#pragma once

#include "../nucore/common.h"

struct nugraph_s {  // size 0x5c
  i8 interpolation; // 0x00
  i8 point_count;   // 0x01
  u8 pad_02[2];     // 0x02
  f32 x[8];         // 0x04
  f32 y[8];         // 0x24
  f32 x_scale;      // 0x44
  f32 y_scale;      // 0x48
  f32 x_extent;     // 0x4c
  f32 y_extent;     // 0x50
  f32 x_offset;     // 0x54
  f32 y_offset;     // 0x58
};

typedef struct nuquat_s { // size 0x10
  f32 x;                  // 0x0
  f32 y;                  // 0x4
  f32 z;                  // 0x8
  f32 w;                  // 0xc
} NUQUAT;
