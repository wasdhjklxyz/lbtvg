#pragma once

#include "nucore/common.h"

struct numtl_s;
struct nushadermtldesc_s;

class CNuConsole {
public:
  u8 active;
  u8 debug_enabled;
  u8 pad_0x2[0xe];
  i32 i10;
  i32 i14;
  i32 i18;
  i32 font_size;
  char font[0x80];
  u32 colours[5];
  i32 *pb4;
  f32 fb8;
  f32 fbc;
  f32 fc0;
  f32 fc4;
  u8 pad_0xc8[0x438];
  void *output;
  u8 output_enabled;
  u8 pad_0x505[0x3];
  void SendError(char *fmt, ...);
  void SendDebugText(char *fmt, ...);
  void ExitNow(char *fmt, ...);
  void SendWarning(char *fmt, ...);
  void SendD3DWarning(long hr, char *fmt, ...);
  void ResetFontUnk0052e580();
  void Unk0052e8e0();
  void Initialize();
  void CloseOutputUnk0052e540();
  void CloseOutputUnk0052fcf0();
};

typedef struct PC_VIEWPORT { // size 0x18
  u32 x;                     // 0x00
  u32 y;                     // 0x04
  u32 width;                 // 0x08
  u32 height;                // 0x0c
  f32 min_z;                 // 0x10
  f32 max_z;                 // 0x14
} PC_VIEWPORT;

class ShaderMtlDescFilter {
public:
  i32 p0;
  i32 p1;
  i32 p2;
  i32 p3;
  i32 p4;
  i32 p5;
  i32 p6;
  i32 p7;
  ShaderMtlDescFilter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a,
                      i32 b);
};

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

struct numtx_s;
struct nuvec_s;
struct vufnt_s;
typedef double f64;
typedef float f32;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
typedef struct vufnt_s VUFNT;

extern NUMTX NuMtxSetIdentityTemplate;
extern NUMTX vmtx;
extern NUVEC NuPortalWorldCamera;
extern VUFNT *system_qfont;
extern const f64 PCAtan2RadianScale;
extern f32 g_unk029f3d6c;
