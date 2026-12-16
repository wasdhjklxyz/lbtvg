// gameapi/unk_00631d30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00631d30
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00631d50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00631d30(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

#include "gameobject_unk.h"

#include "../nu2api/nu3d/nuspecial.h"

// TCS layout, from saga-pc legoapi/shovesys.cpp
typedef struct shove_object_s { // size 0x18
  nuhspecial_s *special;        // 0x00
  NUVEC position;               // 0x04
  f32 radius;                   // 0x10
  i16 platform_id;              // 0x14
  i16 padding;                  // 0x16
} SHOVE_OBJECT;

// TCS layout, from saga-pc legoapi/shovesys.cpp
typedef struct shove_system_s { // size 0x184
  SHOVE_OBJECT objects[16];     // 0x000
  i32 count;                    // 0x180
} SHOVE_SYSTEM;

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius);

int NuSpecialExistsFn(nuhspecial_s *sp);

static SHOVE_SYSTEM ShoveSystem = {0};

// FUNCTION: LEGOBATMAN 0x00631d70
void ResetShoveSystem(void) { ShoveSystem.count = 0; }

// from saga-pc legoapi/shovesys.cpp
// FUNCTION: LEGOBATMAN 0x00631d80
void AddShoveObject(nuhspecial_s *special, i16 platform_id) {
  NUMTX *matrix;
  if (NuSpecialExistsFn(special) && ShoveSystem.count < 16) {
    ShoveSystem.objects[ShoveSystem.count].special = special;
    ShoveSystem.objects[ShoveSystem.count].platform_id = platform_id;
    NuSpecialGetRadius(special,
                       &ShoveSystem.objects[ShoveSystem.count].position,
                       &ShoveSystem.objects[ShoveSystem.count].radius);
    matrix = NuSpecialGetDrawMtx(special);
    NuVecMtxTransform(&ShoveSystem.objects[ShoveSystem.count].position,
                      &ShoveSystem.objects[ShoveSystem.count].position, matrix);
    ++ShoveSystem.count;
  }
}
