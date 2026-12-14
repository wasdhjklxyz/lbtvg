#pragma once
// gameapi/gizmo_unk.h: a gizmo set's record of one gizmo. Size 8 from
// players_unk.cpp's sizeof(GIZMO) allocations; field names from saga-pc's
// legoapi/gizmo/base/gizmo.h, same offsets.

#include "../nu2api/nucore/common.h"

typedef struct GIZMO_s {
  void *object;   // 0x00, the type's own record (TECHNO_s, GIZOBSTACLE_s, ...)
  i16 user_index; // 0x04
  u8 type_id;     // 0x06
  u8 pad7;
} GIZMO;
