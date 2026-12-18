// nu2api/nu3d/nucamera.h: the camera. Batman's layout, not TCS's (saga-pc
// nucamera.h puts aspect at 0x44 and has projection offset/scale fields
// Batman lacks): offsets 0x40-0x60 come from matched code (NuCameraCreate
// 0x715180, VisibilityTreeClipNode, DrawGameObjects, the unk_006f3b70
// getters). The names of 0x54-0x5c are TCS's by role.

#pragma once

#include "../numath/numtx.h"
#include "../numath/nuvec.h"

typedef struct nucamera_s { // size 0x6c
  NUMTX mtx;                // 0x00
  f32 fov;                  // 0x40
  f32 unknown_44;           // 0x44
  f32 aspect;               // 0x48
  f32 near_clip;            // 0x4c
  f32 far_clip;             // 0x50
  f32 near_clip_override;   // 0x54 [likely]
  f32 far_clip_override;    // 0x58 [likely: DrawGameObjects caps it per frame]
  f32 portal_nearclip;      // 0x5c
  NUVEC scale;              // 0x60
} NUCAMERA;
