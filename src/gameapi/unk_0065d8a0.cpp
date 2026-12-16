// gameapi/unk_0065d8a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0065d8a0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0065d8c0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0065d900
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0065d8a0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  NuVec4Set(v, a, a, a, a);
}

#include "gameobject_unk.h"

#include <string.h>

#include <stddef.h>

#include "../nu2api/numath/numtx.h"

#include "../nu2api/numath/nuvec.h"

#include "../nu2api/nu3d/nuspecial.h"

// TCS layout, from saga-pc nu2api/numath/nuvec.h
typedef struct GAME_ANTI_NODE_DATA {
  NUVEC position;
  f32 radius;
  f32 min_y;
  f32 max_y;
  f32 extent_x;
  f32 extent_z;
  u16 angle;
  u8 shape;
  u8 mode;
} GAME_ANTI_NODE_DATA;

static f32 GameantinodeFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);

int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc legoapi/gameantinode.cpp
// FUNCTION: LEGOBATMAN 0x0065e120
void GameAntiNodeData_Init(void *opaque_data, nuhspecial_s *special) {
  GAME_ANTI_NODE_DATA *data = (GAME_ANTI_NODE_DATA *)opaque_data;
  NUVEC minimum;
  NUVEC maximum;
  NUMTX *matrix;
  f32 x;
  f32 z;
  f32 difference;
  f32 y;
  f32 temporary;
  if (data != NULL) {
    memset(data, 0, sizeof(*data));
    if (special != NULL && NuSpecialExistsFn(special)) {
      NuSpecialGetBounds(special, &minimum, &maximum);
      matrix = NuSpecialGetMtx(special);
      NuVecMtxTransform(&minimum, &minimum, matrix);
      NuVecMtxTransform(&maximum, &maximum, matrix);
      (temporary = ((maximum.x - minimum.x) * 0.5),
       *(u32 *)&x = *(u32 *)&temporary & 0x7fffffff);
      (temporary = ((maximum.z - minimum.z) * 0.5),
       *(u32 *)&z = *(u32 *)&temporary & 0x7fffffff);
      difference = GameantinodeFabs(x - z);
      if (difference < 0.01f) {
        data->shape = 0;
        data->radius = x;
      } else {
        data->shape = 1;
        if (x > z) {
          data->radius = x;
        } else {
          data->radius = z;
        }
      }
      data->extent_x = x;
      data->extent_z = z;
      (temporary = ((maximum.y - minimum.y) * 0.5),
       *(u32 *)&y = *(u32 *)&temporary & 0x7fffffff);
      data->min_y = -y;
      data->max_y = y;
    }
  }
}

extern "C" i16 EdFileReadShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" char EdFileReadChar(void);

// from saga-pc legoapi/gameantinode.cpp
// FUNCTION: LEGOBATMAN 0x0065e270
void GameAntiNodeData_Read(void *opaque_data) {
  GAME_ANTI_NODE_DATA *data = (GAME_ANTI_NODE_DATA *)opaque_data;
  if ((u8)EdFileReadChar() <= 0) {
    return;
  }
  EdFileReadNuVec(&data->position);
  data->radius = EdFileReadFloat();
  data->min_y = EdFileReadFloat();
  data->max_y = EdFileReadFloat();
  data->extent_x = EdFileReadFloat();
  data->extent_z = EdFileReadFloat();
  data->angle = (u16)EdFileReadShort();
  data->shape = (u8)EdFileReadChar();
  data->mode = (u8)EdFileReadChar();
}

typedef struct antinodesys_s {
  u8 unknown_00[4];        // 0x00
  struct antinode_s *used; // 0x04
  struct antinode_s *free; // 0x08
  u8 unknown_0c[8];        // 0x0c
  i32 count;               // 0x14
} ANTINODESYS;

// TCS layout, from saga-pc legoapi/gameantinode.cpp
typedef struct antinode_s { // size 0x40
  NUVEC position;           // 0x00
  f32 radius;               // 0x0c
  f32 min_y;                // 0x10
  f32 max_y;                // 0x14
  f32 extent_x;             // 0x18
  f32 extent_z;             // 0x1c
  f32 remaining_time;       // 0x20
  u32 user_data[3];         // 0x24
  u16 angle;                // 0x30
  u8 shape;                 // 0x32
  u8 grid_min_x;            // 0x33
  u8 grid_min_z;            // 0x34
  u8 grid_max_x;            // 0x35
  u8 grid_max_z;            // 0x36
  u8 reserved_37;           // 0x37
  struct antinode_s *next;  // 0x38
  u8 unknown_3c[4];         // 0x3c
} ANTINODE;

// TCS layout, from saga-pc legoapi/gameantinode.cpp
typedef struct antinode_data_s { // size 0x24
  NUVEC position;                // 0x00
  f32 radius;                    // 0x0c
  f32 min_y;                     // 0x10
  f32 max_y;                     // 0x14
  f32 extent_x;                  // 0x18
  f32 extent_z;                  // 0x1c
  u16 angle;                     // 0x20
  u8 shape;                      // 0x22
  u8 mode;                       // 0x23
} ANTINODE_DATA;

// STUB: LEGOBATMAN 0x0065d9b0
void GameAntinode_UnregisterAntiNode(ANTINODESYS *system, ANTINODE *node) {
  ANTINODE *cur;
  ANTINODE *next;
  if (system == NULL || system->used == NULL || node == NULL) {
    return;
  }
  cur = system->used;
  if (cur == node) {
    system->used = cur->next;
    node->next = system->free;
    system->count--;
    system->free = node;
    return;
  }
  if (cur->next != NULL) {
    do {
      next = cur->next;
      if (next == node) {
        cur->next = node->next;
        node->next = system->free;
        system->free = node;
        break;
      }
      cur = next;
    } while (cur->next != NULL);
  }
  system->count--;
}

void *GameAntinode_RegisterAntiNode(void *, NUVEC *, f32, f32, f32, u16, i32,
                                    f32);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// from saga-pc legoapi/gameantinode.cpp
// FUNCTION: LEGOBATMAN 0x0065e3f0
void *GameAntinode_RegisterAntiNodeUsingData(void *system, NUVEC *position,
                                             u16 angle, void *opaque_data,
                                             f32 duration, i32 disabled) {
  ANTINODE_DATA *data = (ANTINODE_DATA *)opaque_data;
  ANTINODE *node = NULL;
  NUVEC centre;
  if (disabled != 0 || (data->mode & 1) != 0) {
    return NULL;
  }
  if (system != NULL && position != NULL) {
    centre = data->position;
    NuVecRotateY(&centre, &centre, angle);
    NuVecAdd(&centre, &centre, position);
    node = (ANTINODE *)GameAntinode_RegisterAntiNode(
        system, &centre, data->radius, data->extent_x, data->extent_z,
        (u16)(angle + data->angle), data->shape, duration);
    if (node != NULL) {
      node->min_y = data->min_y + position->y;
      node->max_y = data->max_y + position->y;
    }
  }
  return node;
}
