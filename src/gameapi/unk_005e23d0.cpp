// gameapi/unk_005e23d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005e23d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005e23d0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "../nu2api/numath/nuvec.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/actions/movement/climbing.h
typedef struct climb_slot_s {   // size 0x20
  NUVEC normal;                 // 0x00
  f32 impact_x;                 // 0x0c
  f32 impact_z;                 // 0x10
  struct AIPATHCNX *connection; // 0x14
  struct AIPATH *path;          // 0x18
  u32 flags;                    // 0x1c
} CLIMB_SLOT;

// TCS layout, from saga-pc gameapi/ai/aisys/gameaiscript.h
typedef struct climb_system_s { // size 0x8
  struct climb_slot_s *objects; // 0x0
  u16 count;                    // 0x4
  u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

// from saga-pc legoapi/climbing.cpp
// FUNCTION: LEGOBATMAN 0x005e4980
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count) {
  CLIMB_SYSTEM *system = NULL;
  if (count != 0) {
    system = (CLIMB_SYSTEM *)GameBufferAlloc(buffer, end, sizeof(*system));
    if (system != NULL) {
      system->capacity = (u16)count;
      system->objects = (CLIMB_SLOT *)GameBufferAlloc(
          buffer, end, system->capacity * sizeof(CLIMB_SLOT));
    }
  }
  return system;
}

void ClimbObject_FindNormal(CLIMB_SLOT *object);

// from saga-pc legoapi/climbing.cpp
// FUNCTION: LEGOBATMAN 0x005e4d50
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX *connection) {
  i32 index;
  CLIMB_SLOT *object;
  if (system != NULL) {
    object = system->objects;
    for (index = 0; index < system->count; ++index, ++object) {
      if (object->connection != connection) {
        continue;
      }
      if (object->flags & 2) {
        return NULL;
      }
      if (object->flags & 1) {
        return object;
      }
      ClimbObject_FindNormal(object);
      if (object->flags & 1) {
        return object;
      }
      object->flags |= 2;
    }
  }
  return NULL;
}
