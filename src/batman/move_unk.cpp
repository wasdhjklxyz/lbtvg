// batman/move_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/gameobject_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>

static f32 ForceBackRadius = 0.0f;

static GameObject_s *ForceBackObj = NULL;

static NUVEC *ForceBackPos = NULL;

static f32 ForceBackRadius2 = 0.0f;

static i32 ForceBackType = 0;

// FUNCTION: LEGOBATMAN 0x004c9d00
void SetForceBack(GameObject_s *object, nuvec_s *position, f32 radius,
                  i32 type) {
  ForceBackObj = object;
  ForceBackPos = object != NULL ? &object->v80 : position;
  ForceBackRadius = radius;
  ForceBackRadius2 = radius * radius;
  ForceBackType = type;
}