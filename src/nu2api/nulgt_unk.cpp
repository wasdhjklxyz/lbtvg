// nu2api/nulgt_unk.cpp: placed by tools/new.py; file name unproven.

#include "nucore/common.h"
#include <stddef.h>

#include "numath/nuvec.h"

#define NU_LGT_RAND() ((i32)(NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff))

typedef struct nulgtlaser_s { // size 0x38
  NUVEC start;                // 0x00
  NUVEC end;                  // 0x0c
  f32 width;                  // 0x18
  f32 segment_length;         // 0x1c
  f32 width_wobble;           // 0x20
  f32 end_width_ratio;        // 0x24
  f32 length;                 // 0x28
  u8 type;                    // 0x2c
  u8 arc;                     // 0x2d
  u8 padding[2];              // 0x2e
  u32 colour;                 // 0x30
  i32 seed;                   // 0x34
} NULGTLASER;

extern i32 NuLgtSeed;

extern i32 NuLgtArcLaserCnt;

extern i32 NuLgtArcLaserFrame;

extern NULGTLASER NuLgtLaserData[64];

extern i32 NuLgtLaserCnt;

#define NUDLISTITEM_JUMP 1 /* continue at the item `next` points to */

#define NUDLIST_NEXT 0x8d

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylistitem_s { // size 0x10
  u8 type;                           // 0x0
  u8 id;                             // 0x1
  u8 unknown_02[2];                  // 0x2
  void *next;                        // 0x4
  u32 data[2];                       // 0x8
} NUDISPLAYLISTITEM;

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylist_s {       // size 0x44
  struct nudisplay_list_s *scene;      // 0x00
  i32 material_id;                     // 0x04
  struct nurndrlibstate_s *state;      // 0x08
  NUDISPLAYLISTITEM *mtl_item;         // 0x0c
  NUDISPLAYLISTITEM *first;            // 0x10
  NUDISPLAYLISTITEM *mtl_last;         // 0x14
  NUDISPLAYLISTITEM *dynamic_geometry; // 0x18
  u32 texture_slots;                   // 0x1c
  u32 bitfield;                        // 0x20
  NUDISPLAYLISTITEM *items;            // 0x24
  NUDISPLAYLISTITEM *scene_first[2];   // 0x28
  NUDISPLAYLISTITEM *scene_next;       // 0x30
  i32 scene_buffer;                    // 0x34
  i32 scene_item_count;                // 0x38
  u8 unknown_003c[8];                  // 0x3c
} NUDISPLAYLIST;

extern i32 g_unk029f45f4;
void NuThreadCriticalSectionBegin(i32 cs);
void NuThreadCriticalSectionEnd(i32 cs);

typedef struct nudisplaysortnode_s {
  i32 key;
  i32 unknown_04;
  struct nudisplaysortnode_s *next;
} NUDISPLAYSORTNODE;

extern i32 g_unk029f4528;
extern NUDISPLAYSORTNODE *g_unk029f452c;

// FUNCTION: LEGOBATMAN 0x0071fce0
void __fastcall DisplayInsertSortPC(NUDISPLAYSORTNODE *node) {
  NUDISPLAYSORTNODE *head = g_unk029f452c;
  NUDISPLAYSORTNODE *prev = NULL;
  NUDISPLAYSORTNODE *cur = head;

  if (head == NULL) {
    g_unk029f452c = node;
    node->next = NULL;
    g_unk029f4528++;
    return;
  }
  do {
    if (cur->key >= node->key) {
      break;
    }
    prev = cur;
    cur = cur->next;
  } while (cur != NULL);
  if (prev == NULL) {
    node->next = head;
    g_unk029f4528++;
    g_unk029f452c = node;
    return;
  }
  node->next = cur;
  prev->next = node;
  g_unk029f4528++;
}

// FUNCTION: LEGOBATMAN 0x0071fe20
extern "C" void NuDisplayListBeginCriticalSection() {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
}

// FUNCTION: LEGOBATMAN 0x0071fe30
extern "C" void NuDisplayListEndCriticalSection() {
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00721a40
extern "C" void NuDisplayListAppendJump(NUDISPLAYLIST *list, void *next,
                                        NUDISPLAYLISTITEM *item) {
  list->mtl_last->next = next;
  NUDISPLAYLISTITEM *target = &list->dynamic_geometry[1];
  item->type = NUDLIST_NEXT;
  item->next = target;
  item->id = NUDLISTITEM_JUMP;
  list->mtl_last = item;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nurndrlibstate_s { // size 0x34
  u32 unknown_00[2];              // 0x00
  struct numtl_s *mtl;            // 0x08
  u32 unknown_0c[2];              // 0x0c
  i32 tex_id;                     // 0x14
  u16 unknown_18;                 // 0x18
  u16 unknown_1a;                 // 0x1a
  u16 unknown_1c;                 // 0x1c
  i16 konst_id;                   // 0x1e
  i32 global_id;                  // 0x20
  i16 lights_id;                  // 0x24
  u16 unknown_26;                 // 0x26
  u16 unknown_28;                 // 0x28
  u16 unknown_2a;                 // 0x2a
  i16 camera_id;                  // 0x2c
  i16 fog_id;                     // 0x2e
  i16 vertex_groups_id;           // 0x30
  i16 reflection_id;              // 0x32
} NURNDRLIBSTATE;

void NuDisplayListResetStateCache(NURNDRLIBSTATE *state);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722270
void NuDisplayListResetMaterialCursor(NUDISPLAYLIST *list) {
  NuDisplayListResetStateCache(list->state);
  list->mtl_last = list->first;
}

// STUB: LEGOBATMAN 0x007226a0
void NuDisplayListExecute(NUDISPLAYLISTITEM *item, void (**handlers)(void *)) {
  void (*fn)(void *);
  void (**table)(void *) = handlers;

  for (;;) {
    switch (item->id) {
    case 0:
      item++;
      break;
    case 1:
      item = (NUDISPLAYLISTITEM *)item->next;
      break;
    case 3:
      fn = table[item->type - 128];
      if (fn != NULL) {
        fn(item->next);
      }
      item++;
      break;
    case 4:
      return;
    default:
      for (;;) {
      }
    }
    while (0) {
    }
  }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x007227b0
void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble,
                NUVEC *start, NUVEC *delta, u32 colour, f32 end_width,
                f32 length) {
  i32 i;
  if (NuLgtLaserCnt >= 64) {
    return;
  }

  NuLgtLaserData[NuLgtLaserCnt].arc = 0;
  NuLgtLaserData[NuLgtLaserCnt].type = (u8)type;
  NuLgtLaserData[NuLgtLaserCnt].width = width;
  NuLgtLaserData[NuLgtLaserCnt].width_wobble = width_wobble;
  NuLgtLaserData[NuLgtLaserCnt].segment_length = segment_length;
  NuLgtLaserData[NuLgtLaserCnt].end_width_ratio = end_width / width;
  NuLgtLaserData[NuLgtLaserCnt].length = length;
  NuLgtLaserData[NuLgtLaserCnt].start = *start;
  NuLgtLaserData[NuLgtLaserCnt].end.x = delta->x + start->x;
  NuLgtLaserData[NuLgtLaserCnt].end.y = delta->y + start->y;
  NuLgtLaserData[NuLgtLaserCnt].end.z = delta->z + start->z;
  NuLgtLaserData[NuLgtLaserCnt].colour = colour;
  // The original tests the arc cursor here, even for a straight laser.
  if ((NuLgtArcLaserFrame & 1) == 0 ||
      NuLgtLaserData[NuLgtArcLaserCnt].seed == 0) {
    NuLgtLaserData[NuLgtLaserCnt].seed = NU_LGT_RAND();
  }
  for (i = 0; i < 6; ++i) {
    NU_LGT_RAND();
  }
  ++NuLgtLaserCnt;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00723fc0
extern "C" u8 NuPrim2DAddCLR(i32 minimum_unused, i32 maximum_unused,
                             f32 value) {
  return (u8)MIN(255.0f, MAX(0.0f, value));
}

// GLOBAL: LEGOBATMAN 0x029ee7f0
extern i32 g_unk029ee7f0;
// GLOBAL: LEGOBATMAN 0x029ee7f4
extern f32 g_unk029ee7f4;
// GLOBAL: LEGOBATMAN 0x029ee7f8
extern f32 g_unk029ee7f8;
// GLOBAL: LEGOBATMAN 0x029ee7fc
extern f32 g_unk029ee7fc;
// GLOBAL: LEGOBATMAN 0x029ee800
extern f32 g_unk029ee800;

// FUNCTION: LEGOBATMAN 0x00722770
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d) {
  g_unk029ee7f4 = a;
  g_unk029ee7f0 = mat;
  g_unk029ee7f8 = b;
  g_unk029ee7fc = c;
  g_unk029ee800 = d;
}
