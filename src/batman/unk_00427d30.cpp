// batman/unk_00427d30.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

#include "../nu2api/numath/nuvec.h"

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void ResetPlayer(struct gameobject_s *arg0, i32 arg1, struct nuvec_s *arg2,
                 i32 arg3);

extern struct gameobject_s *Player[8];

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern i32 PLAYERCOUNT;

// from saga-pc legogame/creature.cpp
// FUNCTION: LEGOBATMAN 0x00427d30
extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
  i32 i;
  NUVEC offset = {0.0f, 0.0f, 0.2f};
  for (i = 0; i < PLAYERCOUNT; i++) {
    NUVEC position = {x, y, z};
    NuVecAdd(&position, &position, &offset);
    ResetPlayer(Player[i], 1, &position, 1);
    NuVecRotateY(&offset, &offset, 0x2000);
  }
}
