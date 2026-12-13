// gameapi/unk_0066ddd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0066ddd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0066ddd0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>

#include "../nu2api/numath/numtx.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct nuinstanim_s { // size 0x60
  NUMTX matrix;               // 0x00
  f32 tfactor;                // 0x40
  f32 first_frame;            // 0x44
  f32 interval;               // 0x48
  f32 ltime;                  // 0x4c
  u32 flags;                  // 0x50
  f32 fparam1;                // 0x54
  f32 prev_eval_time;         // 0x58
  u16 animation_index;        // 0x5c
  u16 instance_index;         // 0x5e
} NUINSTANIM;

// from saga-pc legoapi/edbobs.cpp
// FUNCTION: LEGOBATMAN 0x0066ddf0
i32 GetAnimDirection(NUINSTANIM *animation) {
  f32 tfactor;
  if (animation == NULL) {
    return -1;
  }
  tfactor = animation->tfactor;
  if (tfactor < 0.0f) {
    return 1;
  }
  if (tfactor > 0.0f) {
    return 0;
  }
  return -1;
}
