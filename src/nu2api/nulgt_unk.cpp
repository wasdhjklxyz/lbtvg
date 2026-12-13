// nu2api/nulgt_unk.cpp: placed by tools/new.py; file name unproven.

#include "nucore/common.h"
#include <stddef.h>

#include "numath/nuvec.h"

#define NU_LGT_RAND() ((i32)(NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff))

typedef struct nulgtlaser_s { // size 0x38
  NUVEC start;                // 0x00
  NUVEC end;                  // 0x0c
  f32 width;                  // 0x18
  f32 segment_length;         // 0x1c
  f32 width_wobble;           // 0x20
  f32 end_width_ratio;        // 0x24
  f32 length;                 // 0x28
  u8 type;                    // 0x2c
  u8 arc;                     // 0x2d
  u8 padding[2];              // 0x2e
  u32 colour;                 // 0x30
  i32 seed;                   // 0x34
} NULGTLASER;

extern i32 NuLgtSeed;

extern i32 NuLgtArcLaserCnt;

extern i32 NuLgtArcLaserFrame;

extern NULGTLASER NuLgtLaserData[64];

extern i32 NuLgtLaserCnt;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x007227b0
void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble,
                NUVEC *start, NUVEC *delta, u32 colour, f32 end_width,
                f32 length) {
  i32 i;
  if (NuLgtLaserCnt >= 64) {
    return;
  }

  NuLgtLaserData[NuLgtLaserCnt].arc = 0;
  NuLgtLaserData[NuLgtLaserCnt].type = (u8)type;
  NuLgtLaserData[NuLgtLaserCnt].width = width;
  NuLgtLaserData[NuLgtLaserCnt].width_wobble = width_wobble;
  NuLgtLaserData[NuLgtLaserCnt].segment_length = segment_length;
  NuLgtLaserData[NuLgtLaserCnt].end_width_ratio = end_width / width;
  NuLgtLaserData[NuLgtLaserCnt].length = length;
  NuLgtLaserData[NuLgtLaserCnt].start = *start;
  NuLgtLaserData[NuLgtLaserCnt].end.x = delta->x + start->x;
  NuLgtLaserData[NuLgtLaserCnt].end.y = delta->y + start->y;
  NuLgtLaserData[NuLgtLaserCnt].end.z = delta->z + start->z;
  NuLgtLaserData[NuLgtLaserCnt].colour = colour;
  // The original tests the arc cursor here, even for a straight laser.
  if ((NuLgtArcLaserFrame & 1) == 0 ||
      NuLgtLaserData[NuLgtArcLaserCnt].seed == 0) {
    NuLgtLaserData[NuLgtLaserCnt].seed = NU_LGT_RAND();
  }
  for (i = 0; i < 6; ++i) {
    NU_LGT_RAND();
  }
  ++NuLgtLaserCnt;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00723fc0
extern "C" u8 NuPrim2DAddCLR(i32 minimum_unused, i32 maximum_unused,
                             f32 value) {
  return (u8)MIN(255.0f, MAX(0.0f, value));
}
