#pragma once

#include "../nucore/common.h"
#include "../numath/nuvec.h"

typedef struct debris_colour_key_s { // size 0x8
  f32 time;                          // 0x0
  u8 red;                            // 0x4
  u8 green;                          // 0x5
  u8 blue;                           // 0x6
  u8 alpha_unused;                   // 0x7
} DEBRIS_COLOUR_KEY;

typedef struct debris_float_key_s { // size 0x8
  f32 time;                         // 0x0
  f32 value;                        // 0x4
} DEBRIS_FLOAT_KEY;

typedef struct debris_process_sphere_s { // size 0x1c
  NUVEC position;                        // 0x00
  NUVEC momentum;                        // 0x0c
  f32 time;                              // 0x18
} DEBRIS_PROCESS_SPHERE;

typedef struct sfx_file_info_s { // size 0x1c
  const char *filename;          // 0x00
  i32 pitch;                     // 0x04
  i32 static_sample;             // 0x08
  i32 index;                     // 0x0c
  u32 unknown_10[3];             // 0x10
} SFX_FILE_INFO;

typedef float f32;
typedef short i16;

extern f32 globaltime;
extern f32 panelglobaltime;
extern i16 *freedebkeys;
extern i32 freedebkeyptr;
extern i32 maxdebkeys;
extern int g_nuSoundInitialised;
