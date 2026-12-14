// batman/move_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

#include "../gameapi/gameobject_unk.h"

// GLOBAL: LEGOBATMAN 0x009cb09c
static GameObject_s *ForceBackObj = NULL;

// GLOBAL: LEGOBATMAN 0x009cb0a0
static NUVEC *ForceBackPos = NULL;

// GLOBAL: LEGOBATMAN 0x009cb064
static f32 ForceBackRadius = 0.0f;

// GLOBAL: LEGOBATMAN 0x009cb068
static f32 ForceBackRadius2 = 0.0f;

// GLOBAL: LEGOBATMAN 0x009cb0a4
static i32 ForceBackType = 0;

// FUNCTION: LEGOBATMAN 0x004c9d00
// from saga-pc legogame/move.cpp (exact there, same size)
void SetForceBack(GameObject_s *object, NUVEC *position, f32 radius, i32 type) {
  ForceBackObj = object;
  ForceBackPos = object != NULL ? &object->v80 : position;
  ForceBackRadius = radius;
  ForceBackRadius2 = radius * radius;
  ForceBackType = type;
}
