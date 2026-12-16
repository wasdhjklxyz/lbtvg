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

struct AntNode_s {
  char pad0[0x38];
  AntNode_s *next;
  char pad3c[4];
};
struct AntSys_s {
  AntNode_s *nodes;
  char pad4[4];
  AntNode_s *free;
  i32 cap;
  i32 capacity;
  char pad14[4];
};
struct AntVari_s {
  u32 addr;
};

// STUB: LEGOBATMAN 0x0065d920
void *GameAntnode_CreateSys(void *world, AntVari_s *buffer, AntVari_s *end,
                            i32 count) {
  u32 node_bytes = (u32)count * sizeof(AntNode_s);
  u32 total_bytes = node_bytes + sizeof(AntSys_s);
  AntSys_s *system;
  AntNode_s *node;
  i32 i;
  buffer->addr = (buffer->addr + 15) & ~15u;
  if (count == 0 || buffer->addr + total_bytes > end->addr) {
    return NULL;
  }
  memset((void *)buffer->addr, 0, total_bytes);
  system = (AntSys_s *)buffer->addr;
  buffer->addr += sizeof(AntSys_s);
  system->nodes = (AntNode_s *)buffer->addr;
  system->cap = count;
  system->capacity = count;
  system->free = system->nodes;
  node = system->nodes;
  for (i = 1; i < system->capacity - 1; ++i) {
    node->next = &system->nodes[i];
    node = node->next;
  }
  buffer->addr += node_bytes;
  return system;
}

struct Unk65dc50Player {
  char pad0[0x84];
  f32 y;
};
struct Unk65dc50Box {
  char pad0[0x14c];
  f32 x0;
  char pad150[4];
  f32 z0;
  f32 x1;
  char pad15c[4];
  f32 z1;
};
extern Unk65dc50Player *Player;
extern void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1,
                            i32 colour);

struct Unk65dc50V {
  f32 x, y, z;
};
// STUB: LEGOBATMAN 0x0065dc50
void FUN_0065dc50(Unk65dc50Box *b) {
  f32 dx = (b->x1 - b->x0) * 0.015625;
  f32 dz = (b->z1 - b->z0) * 0.015625;
  f32 t;
  Unk65dc50V p, q;
  for (t = 0.0f; t < 64.0f; t = t + 1.0) {
    p.x = t * dx + b->x0;
    p.y = Player->y;
    p.z = b->z0;
    q.x = p.x;
    q.y = Player->y;
    q.z = b->z1;
    NuRndrLine3dDbg(p.x, p.y, p.z, q.x, q.y, q.z, (i32)0xff0000ff);
  }
  for (t = 0.0f; t < 64.0f; t = t + 1.0) {
    p.x = b->x0;
    p.y = Player->y;
    p.z = t * dz + b->z0;
    q.x = b->x1;
    q.y = Player->y;
    q.z = p.z;
    NuRndrLine3dDbg(p.x, p.y, p.z, q.x, q.y, q.z, (i32)0xff00ff00);
  }
}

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
  void *world;             // 0x0c
  u8 unknown_10[4];
  i32 count; // 0x14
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

extern NUVEC v000;
extern f32 default_path_heighttol;
extern "C" f32 NuFsqrt(f32 f);
void GameAntinode_FindGridPosition(void *world, NUVEC *pos, f32 w, f32 h,
                                   u8 *min_x, u8 *min_z, u8 *max_x, u8 *max_z);

// FUNCTION: LEGOBATMAN 0x0065e2d0
// from saga-pc legoapi/gameantinode.cpp
void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position,
                                    f32 radius, f32 extent_x, f32 extent_z,
                                    u16 angle, i32 shape, f32 duration) {
  ANTINODESYS *system = (ANTINODESYS *)opaque_system;
  ANTINODE *node;
  f32 size;
  if (system == NULL || system->free == NULL) {
    return NULL;
  }
  node = system->free;
  if (position != NULL) {
    node->position = *position;
  } else {
    node->position = v000;
  }
  node->radius = radius;
  node->extent_x = extent_x;
  node->extent_z = extent_z;
  node->min_y = node->position.y - default_path_heighttol;
  node->max_y = node->position.y + default_path_heighttol;
  node->shape = (u8)shape;
  node->angle = angle;
  node->remaining_time = duration;
  switch ((u8)shape) {
  case 1:
    size = node->extent_x > node->extent_z ? node->extent_x : node->extent_z;
    break;
  case 2:
    size = NuFsqrt(node->extent_x * node->extent_x +
                   node->extent_z * node->extent_z);
    break;
  default:
    size = node->radius;
    break;
  }
  node->radius = size;
  GameAntinode_FindGridPosition(system->world, &node->position, size, size,
                                &node->grid_min_x, &node->grid_min_z,
                                &node->grid_max_x, &node->grid_max_z);
  system->free = node->next;
  node->next = system->used;
  ++system->count;
  system->used = node;
  return node;
}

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

// FUNCTION: LEGOBATMAN 0x0065e4d0
void *FUN_0065e4d0(void *opaque_system, ANTINODE *node, NUVEC *position,
                   u16 angle, void *opaque_data, f32 duration, i32 disabled) {
  ANTINODESYS *system = (ANTINODESYS *)opaque_system;
  ANTINODE_DATA *data = (ANTINODE_DATA *)opaque_data;
  f32 size;
  if (position != NULL && data != NULL) {
    i32 off = (data->mode & 1) ? 1 : disabled;
    if (node != NULL) {
      if (off != 0) {
        GameAntinode_UnregisterAntiNode(system, node);
        return NULL;
      }
      node->position = data->position;
      NuVecRotateY(&node->position, &node->position, angle);
      NuVecAdd(&node->position, &node->position, position);
      node->radius = data->radius;
      node->extent_x = data->extent_x;
      node->extent_z = data->extent_z;
      node->min_y = data->min_y + node->position.y;
      node->max_y = data->max_y + node->position.y;
      node->angle = data->angle + angle;
      node->shape = data->shape;
      node->remaining_time = duration;
      switch (node->shape) {
      case 1:
        size =
            node->extent_x > node->extent_z ? node->extent_x : node->extent_z;
        break;
      case 2:
        size = NuFsqrt(node->extent_x * node->extent_x +
                       node->extent_z * node->extent_z);
        break;
      default:
        size = node->radius;
        break;
      }
      GameAntinode_FindGridPosition(system->world, &node->position, size, size,
                                    &node->grid_min_x, &node->grid_min_z,
                                    &node->grid_max_x, &node->grid_max_z);
    } else if (off == 0) {
      node = (ANTINODE *)GameAntinode_RegisterAntiNodeUsingData(
          system, position, angle, data, duration, 0);
    }
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x0065e660
void Unk_0065e660(void) {}
