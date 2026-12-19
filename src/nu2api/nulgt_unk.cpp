// nu2api/nulgt_unk.cpp: placed by tools/new.py; file name unproven.

#include "nucore/common.h"
#include "numath/nutrig_unk.h"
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

typedef struct nuwind_s { // size 0x38
  u8 pad0[0x54];
  f32 phase;                   // 0x54
  f32 phase_speed_scale;       // 0x58
  f32 accumulated_time;        // 0x5c
  f32 scaled_accumulated_time; // 0x60
  f32 scale64;                 // 0x64
} NUWIND;

const f64 nu_wind_phase_scale = 1.0 / 256.0;

f32 NuFmod(f32 a, f32 b);

// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x0071f370
void NuWindAnimate(NUWIND *wind, f32 frame_time) {
  if (wind != NULL) {
    wind->phase += nu_wind_phase_scale * wind->phase_speed_scale * frame_time;
    if (wind->phase >= 1.0f) {
      wind->phase = NuFmod(wind->phase, 1.0f);
    }
    wind->accumulated_time = frame_time + wind->accumulated_time;
    wind->scaled_accumulated_time =
        wind->scale64 * frame_time + wind->scaled_accumulated_time;
  }
}

struct Unk6eaf10;
void FUN_006eaf10(Unk6eaf10 *o);
void NuMemSet128(void *dst, u8 value, i32 count);

// TCS layout, from saga-pc nu2api/nu3d/numtl.h
struct Unk721800UvAnim {
  u8 u_mode;
  u8 v_mode;
  u8 pad2[2];
  f32 u_amplitude;
  f32 v_amplitude;
  f32 u_frequency;
  f32 v_frequency;
};
typedef struct numtl_s {
  union {
    u16 flags;
    struct {
      i16 in_use : 1;
      i16 flag_02 : 1;
      i16 flag_04 : 1;
      i16 flag_08 : 1;
      i16 sort_layer : 8; // major display sort key
    };
  }; // 0x000
  u8 unknown_002[0x3c - 2];
  NUDISPLAYLIST *display_list; // 0x03c
  u8 unknown_040[0x76 - 0x40];
  i16 sort_priority; // 0x076
  u8 unknown_078[3];
  u8 disable_u; // 0x07b
  u8 disable_v; // 0x07c
  u8 unknown_07d[0x1c0 - 0x7d];
  i32 animation_ids[4];        // 0x1c0
  f32 animation_offsets[4][2]; // 0x1d0
  u8 unknown_1f0[8];
  Unk721800UvAnim uv_animations[4]; // 0x1f8
} NUMTL;

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nusortpri_s {
  i32 sort_pri;                 // 0x00
  NUDISPLAYLISTITEM *items;     // 0x04
  struct nusortpri_s *sys_next; // 0x08
  u8 unknown_0c[0xc];
  u32 sort_flags;                         // 0x18
  struct nudisplay_list_s *display_scene; // 0x1c
  u16 nmtls;                              // 0x20
  u16 mtl_first;                          // 0x22
} NUSORTPRI;

typedef struct nudisplay_scene_view_s {
  u8 pad0[4];
  i32 item_count;           // 0x04
  NUDISPLAYLISTITEM *items; // 0x08
  u8 padc[4];
  u32 clip_count; // 0x10
  u8 pad14[0x1c];
  void *clip_used[2]; // 0x30
  u8 pad38[0x14];
  u32 material_count;             // 0x4c
  NUMTL **display_materials;      // 0x50
  NUDISPLAYLIST **material_lists; // 0x54
  void *material_used[2];         // 0x58
  i32 sort_count;                 // 0x60
  NUSORTPRI *sort_pris;           // 0x64
  u8 pad68[0xc];
  u32 render_flags; // 0x74
  u8 pad78[8];
  void *local_state; // 0x80
} NUDISPLAY_LIST_VIEW;

// FUNCTION: LEGOBATMAN 0x0071f990
static void ResetSceneBeforeFramePC(NUDISPLAY_LIST_VIEW *scene, i32 force) {
  i32 blocks;
  u32 i;
  if (force == 0 && (scene->render_flags & 6) == 0) {
    return;
  }
  if (scene->material_count != 0) {
    NuMemSet128(scene->material_used[(scene->render_flags >> 15) & 1], 0,
                (static_cast<i32>((scene->material_count + 7) >> 3) >> 4) + 1);
  }
  if (scene->clip_count != 0) {
    blocks = (((static_cast<i32>(scene->clip_count) + 7) / 8) * 2) / 16 + 1;
    NuMemSet128(scene->clip_used[(scene->render_flags >> 15) & 1], 0, blocks);
    if (force != 0) {
      NuMemSet128(scene->clip_used[((scene->render_flags >> 15) ^ 1) & 1], 255,
                  blocks);
    }
  }
  for (i = 0; i < scene->material_count; ++i) {
    NUDISPLAYLIST *list = scene->material_lists[i];
    list->mtl_last = list->first;
    if (force != 0) {
      list->scene_buffer = 0;
    } else {
      list->scene_buffer = list->scene_buffer == 0;
    }
    list->scene_next = list->scene_first[list->scene_buffer];
    FUN_006eaf10((Unk6eaf10 *)list->state);
  }
  scene->render_flags &= ~14u;
}

extern "C" void *memset(void *, int, unsigned int);
void Unk_006f1640(void);

// from saga nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071fa80
extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer,
                                    u32 end, i32 item_count, i32 material_count,
                                    i32 unused5, i32 unused6, i32 sort_count,
                                    i32 unused8, i32 allocate_materials) {
  i32 i;
  i32 used_size;
  NUDISPLAYLIST *lists;
  NUDISPLAYLISTITEM *first;
  *buffer = (*buffer + 15) & ~15u;
  scene->item_count = item_count;
  scene->items = (NUDISPLAYLISTITEM *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + item_count * sizeof(NUDISPLAYLISTITEM);
  scene->material_count = material_count;
  *buffer = (*buffer + 15) & ~15u;
  scene->display_materials = (NUMTL **)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(NUMTL *);
  scene->material_lists = (NUDISPLAYLIST **)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(NUDISPLAYLIST *);
  memset(scene->display_materials, 0, material_count * sizeof(NUMTL *));
  memset(scene->material_lists, 0, material_count * sizeof(NUDISPLAYLIST *));
  if (allocate_materials != 0) {
    u8 *materials = (u8 *)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + material_count * 0x2c4;
    for (i = 0; i < material_count; ++i) {
      scene->display_materials[i] = (NUMTL *)(materials + i * 0x2c4);
    }
  }
  lists = (NUDISPLAYLIST *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(*lists);
  memset(lists, 0, material_count * sizeof(*lists));
  first = (NUDISPLAYLISTITEM *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(*first);
  memset(first, 0, material_count * sizeof(*first));
  for (i = 0; i < material_count; ++i) {
    scene->material_lists[i] = lists;
    lists->state = (struct nurndrlibstate_s *)((*buffer + 3) & ~3u);
    *buffer = ((*buffer + 3) & ~3u) + 0x24;
    lists->first = &first[i];
    FUN_006eaf10((Unk6eaf10 *)lists->state);
    ++lists;
  }
  scene->local_state = NULL;
  for (i = 0; (u32)i < scene->material_count; ++i) {
    NUDISPLAYLISTITEM *item = scene->material_lists[i]->first;
    item->type = NUDLIST_NEXT;
    item->next = NULL;
    item->id = NUDLISTITEM_JUMP;
  }
  used_size = (((material_count + 7) / 8) / 16 + 1) * 16;
  scene->material_used[0] = (void *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + used_size;
  scene->material_used[1] = (void *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + used_size;
  scene->sort_count = sort_count;
  scene->sort_pris = (NUSORTPRI *)*buffer;
  *buffer += sort_count * sizeof(NUSORTPRI);
  memset(scene->sort_pris, 0, sort_count * sizeof(NUSORTPRI));
  for (i = 0; i < sort_count; ++i) {
    scene->sort_pris[i].display_scene = (struct nudisplay_list_s *)scene;
    scene->sort_pris[i].nmtls = 0;
    scene->sort_pris[i].mtl_first = 0;
  }
  ((void (*)(NUDISPLAY_LIST_VIEW *, u32 *, u32))Unk_006f1640)(scene, buffer,
                                                              end);
  ResetSceneBeforeFramePC(scene, 1);
}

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

struct MtlView74 {
  char pad0[0x74];
  i16 texture_id;
};
struct MtlCursor {
  u8 *addr;
};
extern i32 g_unk009a7264;
extern "C" {
void FUN_006f15e0(void *, i32);
void FUN_006f15f0(void *, i32);
void NuDisplayListAddMaterialState(void *, void *);
void FUN_006f1620(void *, void *);
void FUN_006f1630(void *, void *);
}

// STUB: LEGOBATMAN 0x0071fd80
NUDISPLAYLISTITEM *NuDisplayListCreateMtlDlist(NUDISPLAYLISTITEM *unused,
                                               MtlView74 *material,
                                               MtlCursor *cursor, u8 *end) {
  NUDISPLAYLISTITEM *items = (NUDISPLAYLISTITEM *)cursor->addr;
  cursor->addr += 0x80;
  items[0].type = 0x85;
  items[0].next = items + g_unk009a7264 - 1;
  items[0].id = 1;
  FUN_006f15e0(items + 1, material->texture_id);
  FUN_006f15f0(items + 2, material->texture_id);
  NuDisplayListAddMaterialState(items + 3, material);
  FUN_006f1620(items + 4, material);
  FUN_006f1630(items + 5, material);
  items[6].next = items + g_unk009a7264 - 1;
  items[6].type = 0x8b;
  items[6].id = 1;
  items[7].type = 0x84;
  items[7].next = NULL;
  items[7].id = 4;
  return items;
}

// FUNCTION: LEGOBATMAN 0x0071fe20
extern "C" void NuDisplayListBeginCriticalSection() {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
}

// FUNCTION: LEGOBATMAN 0x0071fe30
extern "C" void NuDisplayListEndCriticalSection() {
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct nudisplay_list_s {
  u8 unknown_00[0x50];
  NUMTL **display_materials; // 0x50
  u8 unknown_54[0x60 - 0x54];
  i32 sort_count;       // 0x60
  NUSORTPRI *sort_pris; // 0x64
};

struct Unk71fe90Obj {
  char pad0[0x3c];
  i32 flag;
};
extern u32 g_unk029f4468;
extern Unk71fe90Obj **g_unk029f446c;
extern u32 g_unk029f44b4;
extern Unk71fe90Obj **g_unk029f44b8;
void Unk_006fceb0(void);
#define Unk006fceb0Ret() ((i32 (*)(void))Unk_006fceb0)()

// STUB: LEGOBATMAN 0x0071fe90
void FUN_0071fe90(Unk71fe90Obj *obj) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  if (obj->flag == 0) {
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return;
  }
  u32 n = g_unk029f4468;
  if (n == 0) {
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return;
  }
  for (u32 i = 0; i < n; i++) {
    if (g_unk029f446c[i] == obj) {
      if (i == (u32)-1) {
        NuThreadCriticalSectionEnd(g_unk029f45f4);
        return;
      }
      if (g_unk029f44b4 == 0x80) {
        Unk_006fceb0();
        NuThreadCriticalSectionEnd(g_unk029f45f4);
        return;
      }
      g_unk029f44b8[g_unk029f44b4] = obj;
      g_unk029f44b4++;
      NuThreadCriticalSectionEnd(g_unk029f45f4);
      return;
    }
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct DLNode71ff40 {
  u8 op;
  u8 b;
  u8 pad[2];
  void *arg;
  u8 pad2[8];
};

struct DLState71ff40 {
  void *cur;
  i32 val;
};

struct DLCtx71ff40 {
  char pad0[8];
  DLState71ff40 *st;
  char pad1[8];
  DLNode71ff40 *last;
};

struct DLMtl71ff40 {
  char pad[0x74];
  i16 id;
};

extern char **g_unk029f3d18;

// FUNCTION: LEGOBATMAN 0x0071ff40
void FUN_0071ff40(DLCtx71ff40 *ctx, DLMtl71ff40 *mtl) {
  if (mtl == ctx->st->cur) {
    return;
  }
  *g_unk029f3d18 = (char *)(((u32)*g_unk029f3d18 + 15) & ~15);
  char **g = g_unk029f3d18;
  ctx->last->arg = *g;
  char *base;
  if (mtl->id > 0 && mtl->id != ctx->st->val) {
    base = *g;
    *g = base + 0x60;
    ((DLNode71ff40 *)base)->op = 0x87;
    ((DLNode71ff40 *)base)->arg = 0;
    ((DLNode71ff40 *)base)->b = 0;
    base += 0x10;
    ((DLNode71ff40 *)base)->op = 0x87;
    ((DLNode71ff40 *)base)->arg = 0;
    ((DLNode71ff40 *)base)->b = 0;
    i32 id = mtl->id;
    base += 0x10;
    ctx->st->val = id;
  } else {
    base = *g;
    *g = base + 0x40;
  }
  DLNode71ff40 *p = (DLNode71ff40 *)base;
  p->op = 0x80;
  p->arg = mtl;
  p->b = 3;
  p++;
  p->op = 0x87;
  p->arg = 0;
  p->b = 0;
  p++;
  p->op = 0x87;
  p->arg = 0;
  p->b = 0;
  p++;
  p->op = 0x8d;
  p->arg = 0;
  p->b = 1;
  ctx->last = p;
  ctx->st->cur = mtl;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00720000
extern "C" void
NuDisplayListRecalculateMaterialStartsPC(struct nudisplay_list_s *scene) {
  i32 total = 0;
  i32 i;
  i32 j;
  for (i = 0; i < scene->sort_count; ++i) {
    total += scene->sort_pris[i].nmtls;
  }
  for (i = 0; i < scene->sort_count; ++i) {
    NUSORTPRI *sort = &scene->sort_pris[i];
    if (sort->nmtls != 0) {
      for (j = 0; j < total; ++j) {
        NUMTL *material = scene->display_materials[j];
        i32 key = material->sort_layer * 131072 + material->sort_priority;
        if (key == sort->sort_pri) {
          scene->sort_pris[i].mtl_first = (u16)j;
          break;
        }
      }
    }
  }
}

extern NUDISPLAY_LIST_VIEW g_unk029f441c;
extern i32 g_unk029f44ac;
extern NUMTL **g_unk029f44b0;
extern u8 *g_unk029f44bc;
extern u32 g_unk029f44c0;
extern u32 g_unk029f44c4;
extern u8 *g_unk029f44c8;
extern u8 *g_unk029f44cc;
extern i32 g_unk009a7268;
extern i32 g_unk009a726c;

// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x007200b0
void FUN_007200b0(void) {
  NUDISPLAY_LIST_VIEW *scene = &g_unk029f441c;
  i32 queued;
  i32 i;
  if (g_unk029f44ac == 0 && (i32)g_unk029f44b4 == 0) {
    return;
  }
  for (queued = 0; queued < (i32)g_unk029f44b4; ++queued) {
    NUMTL *material = ((NUMTL **)g_unk029f44b8)[queued];
    NUDISPLAYLISTITEM *items;
    NUSORTPRI *sort;
    i32 index;
    i32 key;
    i32 sort_index;
    i32 count;
    i32 found;
    if (material->display_list == NULL) {
      continue;
    }
    index = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (scene->display_materials[i] == material) {
        index = i;
        break;
      }
    }
    if (index == -1) {
      continue;
    }
    if (--g_unk029f44bc[index] > 0) {
      continue;
    }
    key = material->sort_layer * 131072 + material->sort_priority;
    sort_index = -1;
    for (i = 0; i < scene->sort_count; ++i) {
      if (scene->sort_pris[i].sort_pri == key) {
        sort_index = i;
      }
    }
    items = material->display_list->mtl_item;
    found = 1;
    if (scene->sort_pris[sort_index].items == items) {
      scene->sort_pris[sort_index].items =
          (NUDISPLAYLISTITEM *)items[g_unk009a726c].next;
    } else {
      count = scene->sort_pris[sort_index].nmtls;
      found = 0;
      for (i = 0; i < count; ++i) {
        NUDISPLAYLISTITEM *previous =
            (scene->display_materials[scene->sort_pris[sort_index].mtl_first +
                                      i])
                ->display_list->mtl_item;
        if (previous[g_unk009a726c].next == items) {
          previous[g_unk009a726c].next = items[g_unk009a726c].next;
          found = 1;
          break;
        }
      }
    }
    if (found) {
      items[g_unk009a726c].id = 4;
      items[g_unk009a726c].next = NULL;
      items[g_unk009a726c].type = 0x84;
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44cc[i] != 0 &&
          items == (NUDISPLAYLISTITEM *)(g_unk029f44c4 + (u32)i * 0x80)) {
        g_unk029f44cc[i] = 0;
        break;
      }
    }
    if (--scene->sort_pris[sort_index].nmtls == 0) {
      NUSORTPRI *previous = NULL;
      NUSORTPRI *current = (NUSORTPRI *)g_unk029f452c;
      sort = &scene->sort_pris[sort_index];
      while (current != sort) {
        previous = current;
        current = current->sys_next;
      }
      if (previous == NULL) {
        g_unk029f452c = (NUDISPLAYSORTNODE *)sort->sys_next;
      } else {
        previous->sys_next = sort->sys_next;
      }
      --g_unk029f4528;
      for (i = sort_index; i < scene->sort_count - 1; ++i) {
        scene->sort_pris[i] = scene->sort_pris[i + 1];
      }
      --scene->sort_count;
    }
    {
      NUDISPLAYLIST *removed = scene->material_lists[index];
      for (i = index; i < (i32)scene->material_count - 1; ++i) {
        scene->display_materials[i] = scene->display_materials[i + 1];
        scene->material_lists[i] = scene->material_lists[i + 1];
        g_unk029f44bc[i] = g_unk029f44bc[i + 1];
      }
      scene->material_lists[scene->material_count - 1] = removed;
      g_unk029f44bc[scene->material_count - 1] = 0;
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44bc[i] != 0) {
        NUMTL *used = scene->display_materials[i];
        used->display_list->material_id = i;
      }
    }
    NuDisplayListRecalculateMaterialStartsPC((struct nudisplay_list_s *)scene);
    material->display_list = NULL;
  }
  g_unk029f44b4 = 0;
  for (queued = 0; queued < g_unk029f44ac; ++queued) {
    NUMTL *material = g_unk029f44b0[queued];
    NUDISPLAYLIST *unused;
    NUDISPLAYLISTITEM *items;
    MtlCursor cursor;
    i32 index = -1;
    i32 insert = -1;
    i32 stream_index = -1;
    i32 key;
    i32 sort_index = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (scene->display_materials[i] == material) {
        index = i;
        break;
      }
    }
    if (index != -1) {
      ++g_unk029f44bc[index];
      continue;
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44bc[i] == 0) {
        index = i;
        break;
      }
    }
    if (index == -1) {
      Unk_006fceb0();
      continue;
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44cc[i] == 0) {
        g_unk029f44cc[i] = 1;
        stream_index = i;
        break;
      }
    }
    key = material->sort_layer * 131072 + material->sort_priority;
    for (i = 0; i < scene->sort_count; ++i) {
      if (scene->sort_pris[i].sort_pri == key) {
        sort_index = i;
      }
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44bc[i] != 0) {
        NUMTL *other = scene->display_materials[i];
        if (key <= other->sort_layer * 131072 + other->sort_priority) {
          insert = i;
          break;
        }
      }
    }
    if (insert == -1) {
      insert = index;
    }
    unused = scene->material_lists[scene->material_count - 1];
    for (i = (i32)scene->material_count - 2; i >= insert; --i) {
      scene->display_materials[i + 1] = scene->display_materials[i];
      scene->material_lists[i + 1] = scene->material_lists[i];
      g_unk029f44bc[i + 1] = g_unk029f44bc[i];
    }
    scene->material_lists[insert] = unused;
    g_unk029f44bc[insert] = 0;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44bc[i] != 0) {
        (scene->display_materials[i])->display_list->material_id = i;
      }
    }
    g_unk029f44bc[insert] = 1;
    material->display_list = scene->material_lists[insert];
    cursor.addr = (u8 *)(g_unk029f44c4 + (stream_index << 7));
    items = NuDisplayListCreateMtlDlist(material->display_list->mtl_item,
                                        (MtlView74 *)material, &cursor,
                                        g_unk029f44c8);
    scene->display_materials[insert] = material;
    material->display_list->mtl_item = items;
    material->display_list->dynamic_geometry = items + g_unk009a7268;
    material->display_list->scene = (struct nudisplay_list_s *)scene;
    material->display_list->material_id = insert;
    if (sort_index != -1) {
      if (insert != 0 &&
          scene->display_materials[insert - 1]->sort_layer * 131072 +
                  scene->display_materials[insert - 1]->sort_priority ==
              key) {
        NUDISPLAYLISTITEM *anchor =
            (scene->display_materials[insert - 1])->display_list->mtl_item;
        items[g_unk009a726c].type = NUDLIST_NEXT;
        items[g_unk009a726c].next = anchor[g_unk009a726c].next;
        items[g_unk009a726c].id = NUDLISTITEM_JUMP;
        anchor[g_unk009a726c].next = items;
      } else {
        NUDISPLAYLISTITEM *head = scene->sort_pris[sort_index].items;
        items[g_unk009a726c].type = NUDLIST_NEXT;
        items[g_unk009a726c].next = head;
        items[g_unk009a726c].id = NUDLISTITEM_JUMP;
        scene->sort_pris[sort_index].items = items;
      }
    } else {
      sort_index = scene->sort_count;
      if (sort_index >= 0x80) {
        Unk_006fceb0();
      }
      scene->sort_pris[sort_index].sort_pri = key;
      scene->sort_pris[sort_index].items = items;
      scene->sort_pris[sort_index].sort_flags = g_unk029f44c0;
      scene->sort_pris[sort_index].nmtls = 0;
      DisplayInsertSortPC((NUDISPLAYSORTNODE *)&scene->sort_pris[sort_index]);
      ++scene->sort_count;
    }
    ++scene->sort_pris[sort_index].nmtls;
    NuDisplayListRecalculateMaterialStartsPC((struct nudisplay_list_s *)scene);
  }
  g_unk029f44ac = 0;
}

extern "C" f32 NuFsqrt(f32 f);

struct Unk720790Entry {
  char pad0[8];
  i32 count;
};
extern Unk720790Entry *g_unk029f4594[];

// FUNCTION: LEGOBATMAN 0x00720790
bool IsUnk720790Positive(i32 index) { return g_unk029f4594[index]->count > 0; }

// FUNCTION: LEGOBATMAN 0x007207b0
void Unk_007207b0(void) {}

// FUNCTION: LEGOBATMAN 0x007207c0
void Unk_007207c0(void) {}

extern i32 g_unk029f4018;
extern NUDISPLAY_LIST_VIEW *g_unk029f401c[];
extern i32 g_unk029f4640;
extern u8 *g_unk029f45f8;
struct NuDisplayScene;
void NuDisplaySceneAddPS(NuDisplayScene *scene);

struct Unk720810Node {
  i32 key;
  char pad4[0x20];
};
struct Unk720810Obj {
  char pad0[0x12c];
  u32 f12c;
};
struct Unk720810Tail {
  char pad0[0xc];
  u8 *next;
};
struct Unk720810Scene {
  char pad0[0x10];
  i32 f10;
  char pad14[0x60 - 0x14];
  i32 node_count;
  Unk720810Node *nodes;
  i32 f68;
  char pad6c[0x74 - 0x6c];
  u32 f74;
  Unk720810Obj *f78;
  char pad7c[0x8c - 0x7c];
  Unk720810Tail *f8c;
};

// FUNCTION: LEGOBATMAN 0x00720810
void FUN_00720810(NUDISPLAY_LIST_VIEW *sc, u32 *p) {
  Unk720810Scene *scene = (Unk720810Scene *)sc;
  Unk720810Obj *o;
  i32 t;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  i32 n = g_unk029f4018;
  if (n >= 0x100)
    n = Unk006fceb0Ret();
  g_unk029f401c[n] = (NUDISPLAY_LIST_VIEW *)scene;
  *(volatile i32 *)&g_unk029f4018 += 1;
  ResetSceneBeforeFramePC((NUDISPLAY_LIST_VIEW *)scene, 1);
  for (i32 i = 0; i < scene->node_count; i++) {
    if (g_unk029f4640 != 0)
      scene->nodes[i].key += g_unk029f4640 << 17;
    DisplayInsertSortPC((NUDISPLAYSORTNODE *)&scene->nodes[i]);
  }
  if (scene->f8c) {
    scene->f8c->next = g_unk029f45f8;
    g_unk029f45f8 = (u8 *)scene->f8c;
  }
  t = (scene->f10 + 7) / 8;
  scene->f74 &= 0xffffdfef;
  o = scene->f78;
  scene->f68 = 0;
  o->f12c = (*p + 0x7f) & 0xffffff80;
  *p = t + ((*p + 0x7f) & 0xffffff80);
  NuDisplaySceneAddPS((NuDisplayScene *)scene);
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

void Unk_006f1b50(void *scene);
void Unk_006fced0(i32 v);
struct Unk720900Link {
  char pad0[0xc];
  Unk720900Link *next;
};
struct Unk720900Scene {
  i32 f0;
  char pad4[0x5c];
  i32 node_count;
  u8 *nodes;
  char pad68[0x8c - 0x68];
  Unk720900Link *f8c;
};

// STUB: LEGOBATMAN 0x00720900
void FUN_00720900(NUDISPLAY_LIST_VIEW *sc) {
  Unk720900Scene *scene = (Unk720900Scene *)sc;
  i32 removed = 0;
  if (sc != NULL) {
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    Unk_006f1b50(sc);
    i32 n = g_unk029f4018;
    i32 k = 0;
    if (n > 0) {
      NUDISPLAY_LIST_VIEW **p = g_unk029f401c;
      do {
        if (*p == sc)
          goto found;
        k++;
        p++;
      } while (k < n);
    }
    Unk_006fceb0();
    for (;;) {
    }
  found:
    Unk_006fced0(scene->f0);
    for (i32 i = 0, off = 0; i < scene->node_count; i++, off += 0x24) {
      NUDISPLAYSORTNODE *target = (NUDISPLAYSORTNODE *)(scene->nodes + off);
      NUDISPLAYSORTNODE *prev = NULL;
      NUDISPLAYSORTNODE *cur = g_unk029f452c;
      while (cur != target) {
        prev = cur;
        cur = cur->next;
      }
      if (prev == NULL)
        g_unk029f452c = cur->next;
      else
        prev->next = cur->next;
      g_unk029f4528 -= 1;
    }
    Unk720900Link *l = scene->f8c;
    if (l != NULL) {
      Unk720900Link *q = (Unk720900Link *)g_unk029f45f8;
      if (q == l) {
        g_unk029f45f8 = (u8 *)l->next;
      } else {
        if (q->next != l) {
          do {
            q = q->next;
          } while (q->next != l);
        }
        q->next = q->next->next;
      }
    }
    NUDISPLAY_LIST_VIEW **q2 = g_unk029f401c;
    for (i32 j = 0; j < g_unk029f4018; j++, q2++) {
      NUDISPLAY_LIST_VIEW *v = *q2;
      g_unk029f401c[j - removed] = v;
      if (*q2 == sc)
        removed++;
    }
    if (removed != 0)
      g_unk029f4018 -= 1;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
  }
}

#define NU_FABS_STORE(destination, source)                                     \
  do {                                                                         \
    union {                                                                    \
      f32 value;                                                               \
      u32 bits;                                                                \
    } storage;                                                                 \
    u32 bits;                                                                  \
    storage.value = (source);                                                  \
    bits = storage.bits;                                                       \
    bits &= 0x7fffffff;                                                        \
    storage.bits = bits;                                                       \
    (destination) = storage.value;                                             \
  } while (0)

#include "numath/numtx.h"
#include "numath/nuvec4.h"

struct Unk720f40Disp {
  char pad0[0x40];
  NUMTX mtx;
  f32 min_x, min_y, min_z;
  f32 padsix;
  f32 max_x, max_y, max_z;
  char pad9c[0xc0 - 0x9c];
  i32 ix;
  NUMTX *override;
};

struct Unk720f40Inst {
  char pad0[0x40];
  struct {
    char pad0[0x48];
    NUMTX *m;
  } *mtx;
};

struct Unk720f40List {
  char pad0[0x44];
  NUVEC4 *clip;
  char pad48[0x74 - 0x48];
  u32 render_flags;
};

struct Unk720f40Scene {
  char pad0[0x110];
  Unk720f40List *list;
};

struct Unk720f40Special {
  Unk720f40Scene *scene;
  Unk720f40Inst *inst;
  Unk720f40Disp *disp;
};

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void FUN_006f1bc0(Unk720f40Special *special, NUMTX *m);

static __declspec(noinline) void Unk720f40Abs(NUVEC4 *destination,
                                              NUVEC4 *source) {
  NU_FABS_STORE(destination->x, source->x);
  NU_FABS_STORE(destination->y, source->y);
  NU_FABS_STORE(destination->z, source->z);
  NU_FABS_STORE(destination->w, source->w);
}

void NuVecMin(nuvec_s *dst, nuvec_s *a, nuvec_s *b);
void NuVecMax(nuvec_s *dst, nuvec_s *a, nuvec_s *b);

// from saga nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00720a30
void xxxNuDisplayListUpdateSpecial(Unk720f40Special *special) {
  Unk720f40List *scene = special->scene->list;
  Unk720f40Disp *display = special->disp;
  NUMTX *src;
  if (special->inst) {
    src = special->inst->mtx->m;
    if (src == 0)
      src = (NUMTX *)special->inst->mtx;
  } else if (display) {
    src = display->override;
    if (src == (NUMTX *)-1 || src == 0)
      src = &display->mtx;
  } else {
    src = 0;
  }
  NUMTX matrix = *src;
  NUVEC4 corners[8];
  NUVEC4 maximum;
  NUVEC4 minimum;

  corners[0].x = display->min_x;
  corners[0].y = display->min_y;
  corners[0].z = display->min_z;
  corners[1].x = display->max_x;
  corners[1].y = display->max_y;
  corners[1].z = display->max_z;
  corners[2].x = display->min_x;
  corners[2].y = display->min_y;
  corners[2].z = display->max_z;
  corners[3].x = display->max_x;
  corners[3].y = display->max_y;
  corners[3].z = display->min_z;
  corners[4].x = display->min_x;
  corners[4].y = display->max_y;
  corners[4].z = display->min_z;
  corners[5].x = display->min_x;
  corners[5].y = display->max_y;
  corners[5].z = display->max_z;
  corners[6].x = display->max_x;
  corners[6].y = display->min_y;
  corners[6].z = display->min_z;
  corners[7].x = display->max_x;
  corners[7].y = display->min_y;
  corners[7].z = display->max_z;
  NuVecMtxTransform((nuvec_s *)&corners[0], (nuvec_s *)&corners[0], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[1], (nuvec_s *)&corners[1], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[2], (nuvec_s *)&corners[2], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[3], (nuvec_s *)&corners[3], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[4], (nuvec_s *)&corners[4], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[5], (nuvec_s *)&corners[5], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[6], (nuvec_s *)&corners[6], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[7], (nuvec_s *)&corners[7], &matrix);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&corners[0], (nuvec_s *)&corners[1]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[2]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[3]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[4]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[5]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[6]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[7]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&corners[0], (nuvec_s *)&corners[1]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[2]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[3]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[4]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[5]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[6]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[7]);
  if ((scene->render_flags & 0x4000) != 0) {
    NUVEC4 center;
    __declspec(align(16)) NUVEC4 extent;
    center.x = minimum.x + maximum.x;
    center.y = minimum.y + maximum.y;
    center.z = minimum.z + maximum.z;
    center.x *= 0.5f;
    center.y *= 0.5f;
    center.z *= 0.5f;
    extent.x = maximum.x - minimum.x;
    extent.y = maximum.y - minimum.y;
    extent.z = maximum.z - minimum.z;
    extent.x *= 0.5f;
    extent.y *= 0.5f;
    extent.z *= 0.5f;
    center.w = NuFsqrt(extent.y + extent.x + extent.z);
    scene->clip[display->ix * 2] = center;
    scene->clip[display->ix * 2 + 1] = extent;
  } else {
    scene->clip[display->ix * 2] = minimum;
    scene->clip[display->ix * 2 + 1] = maximum;
  }
  FUN_006f1bc0(special, &matrix);
}

// FUNCTION: LEGOBATMAN 0x00720f40
void NuDisplayListUpdateSpecial(Unk720f40Special *special) {
  Unk720f40Disp *display = special->disp;
  Unk720f40List *display_scene = special->scene->list;
  NUMTX *src;
  if (special->inst) {
    src = special->inst->mtx->m;
    if (src == 0)
      src = (NUMTX *)special->inst->mtx;
  } else if (display) {
    src = display->override;
    if (src == (NUMTX *)-1 || src == 0)
      src = &display->mtx;
  } else {
    src = 0;
  }
  NUMTX draw_matrix = *src;
  NUVEC4 extent;
  __declspec(align(16)) NUVEC4 center;
  NUMTX absolute;

  extent.x = display->max_x - display->min_x;
  extent.y = display->max_y - display->min_y;
  extent.z = display->max_z - display->min_z;
  extent.x *= 0.5;
  extent.y *= 0.5;
  extent.z *= 0.5;
  center.x = display->max_x + display->min_x;
  center.y = display->max_y + display->min_y;
  center.z = display->max_z + display->min_z;
  center.x *= 0.5;
  center.y *= 0.5;
  center.z *= 0.5;

  NU_FABS_STORE(absolute.m00, draw_matrix.m00);
  NU_FABS_STORE(absolute.m01, draw_matrix.m01);
  NU_FABS_STORE(absolute.m02, draw_matrix.m02);
  Unk720f40Abs((NUVEC4 *)&absolute.m10, (NUVEC4 *)&draw_matrix.m10);
  Unk720f40Abs((NUVEC4 *)&absolute.m20, (NUVEC4 *)&draw_matrix.m20);
  f32 extent_x = absolute.m00 * extent.x + absolute.m10 * extent.y +
                 absolute.m20 * extent.z;
  f32 extent_y = absolute.m01 * extent.x + absolute.m11 * extent.y +
                 absolute.m21 * extent.z;
  extent.z = absolute.m02 * extent.x + absolute.m12 * extent.y +
             absolute.m22 * extent.z;
  extent.x = extent_x;
  extent.y = extent_y;
  NuVecMtxTransform((nuvec_s *)&center, (nuvec_s *)&center, &draw_matrix);
  center.w = NuFsqrt(extent.x + extent.y + extent.z);
  if ((display_scene->render_flags & 0x4000) != 0) {
    display_scene->clip[display->ix * 2] = center;
    display_scene->clip[display->ix * 2 + 1] = extent;
  } else {
    NUVEC4 maximum;
    maximum.x = center.x + extent.x;
    maximum.y = center.y + extent.y;
    maximum.z = center.z + extent.z;
    extent.x = center.x - extent.x;
    extent.y = center.y - extent.y;
    extent.z = center.z - extent.z;
    display_scene->clip[display->ix * 2] = extent;
    display_scene->clip[display->ix * 2 + 1] = maximum;
  }
  FUN_006f1bc0(special, &draw_matrix);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00721270
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end) {
  f32 alpha;
  if (end > start) {
    alpha = 1.0f;
    if (distance > start * start) {
      alpha = (end - NuFsqrt(distance)) / (end - start);
      if (alpha < 0.0f) {
        alpha = 0.0f;
      }
    }
  } else {
    alpha = 0.0f;
    if (distance > end * end) {
      alpha = (NuFsqrt(distance) - end) / (start - end);
      if (alpha > 1.0f) {
        alpha = 1.0f;
      }
    }
  }
  return alpha;
}

extern i32 g_unk00adf6fc;
extern i32 g_unk029f4018;
extern NUDISPLAY_LIST_VIEW *g_unk029f401c[];
extern NUDISPLAY_LIST_VIEW g_unk029f441c;
extern i32 g_unk029f4530;
void FUN_006eb8a0(void);

struct Unk7216d0Node {
  char pad0[8];
  Unk7216d0Node *next;
  char padc[8];
  u32 flags;
};
struct Unk7216d0Scene {
  char pad0[0x78];
  struct Unk7216d0Sub *sub;
};
struct Unk7216d0Sub {
  char pad0[0x44];
  i32 f44;
};

struct Unk007213d0Entry {
  char pad0[8];
  u32 *idx;
};

struct Unk007213d0 {
  char pad0[8];
  char *verts;
  i32 padc;
  i32 count;
  Unk007213d0Entry *entries;
  u16 *counts;
  char pad1c[0x14];
  u8 *tab[2];
  char pad38[0x30];
  f32 *vals;
  char pad6c[8];
  u32 flags;
};

extern void FUN_006f1c80(void *a, void *b, f32 v);

// STUB: LEGOBATMAN 0x007213d0
static void FUN_007213d0(Unk007213d0 *self) {
  if (self->vals == NULL) {
    return;
  }
  u8 *p = self->tab[(self->flags >> 15) & 1];
  u16 *cnt = self->counts;
  i32 groups = (self->count + 15) / 16;
  i32 i = 0;
  for (i32 g = 0; g < groups; g++, p += 4) {
    if (*(i32 *)p == 0) {
      i += 16;
      continue;
    }
    for (i32 k = 0; k < 4; k++) {
      u8 b = p[k];
      for (i32 sh = 0; sh < 8; sh += 2) {
        f32 v = self->vals[i];
        if ((b >> sh) & 3) {
          for (i32 s = 0; s < cnt[i]; s++) {
            char *q = self->verts + self->entries[i].idx[s] * 16;
            FUN_006f1c80(q - 0x10, q, v);
          }
        }
        i++;
        if (i >= self->count) {
          return;
        }
      }
    }
  }
}

extern i32 g_unk029f557c;
extern void Unk_0058fc70(i32 id);

// STUB: LEGOBATMAN 0x00721520
static void FUN_00721520(Unk007213d0 *self) {
  Unk007213d0 *s = self;
  Unk7216d0Sub *unused = NULL;
  (void)unused;
  Unk_0058fc70(g_unk029f557c);
  u8 *prev = s->tab[(~(s->flags >> 15)) & 1];
  u8 *p = s->tab[(s->flags >> 15) & 1];
  u16 *cnt = s->counts;
  i32 groups = (s->count + 15) / 16;
  i32 i = 0;
  for (i32 g = 0; g < groups; g++, p += 4) {
    if (*(i32 *)p == *(i32 *)(prev + (p - s->tab[(s->flags >> 15) & 1]))) {
      i += 16;
      continue;
    }
    for (i32 k = 0; k < 4; k++) {
      u32 b = p[k];
      for (i32 sh = 0; sh < 8; sh += 2) {
        u32 m = (b >> sh) & 3;
        for (i32 n = 0; n < cnt[i]; n++) {
          char *q = s->verts + s->entries[i].idx[n] * 16;
          q[1] = m ? 3 : 0;
          q[-0xf] = m ? 3 : 0;
        }
        i++;
        if (i >= s->count) {
          return;
        }
      }
    }
  }
}

// STUB: LEGOBATMAN 0x007216d0
void FUN_007216d0(void) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  g_unk029f441c.render_flags = (g_unk029f441c.render_flags & ~0x8000u) |
                               (~g_unk029f441c.render_flags & 0x8000u);
  ResetSceneBeforeFramePC(&g_unk029f441c, 0);
  i32 gate = g_unk00adf6fc;
  if (gate == 0) {
    i32 i = 0;
    if (g_unk029f4018 > 0) {
      NUDISPLAY_LIST_VIEW **pp = g_unk029f401c;
      do {
        NUDISPLAY_LIST_VIEW *s = *pp;
        s->render_flags =
            (s->render_flags & ~0x8000u) | (~s->render_flags & 0x8000u);
        ResetSceneBeforeFramePC(s, 0);
        Unk7216d0Sub *sub = ((Unk7216d0Scene *)s)->sub;
        if (sub != NULL) {
          sub->f44 = 0;
        }
        ++i;
        ++pp;
      } while (i < g_unk029f4018);
    }
    Unk7216d0Node *n = (Unk7216d0Node *)g_unk029f452c;
    if (n != NULL) {
      do {
        n->flags &= ~2u;
        n = n->next;
      } while (n != NULL);
    }
  }
  g_unk029f4530 = 0;
  FUN_006eb8a0();
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct Unk721800Set {
  struct nudisplay_list_s *scene; // 0x00
  i32 material_count;             // 0x04
  i32 *material_indices;          // 0x08
  Unk721800Set *next;             // 0x0c
};
extern f32 g_unk02a10c44;
f32 NuFloorF(f32 x);
void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v);

// FUNCTION: LEGOBATMAN 0x00721800
void FUN_00721800(f32 frame_time) {
  Unk721800Set *set;
  g_unk02a10c44 += frame_time;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  for (set = (Unk721800Set *)g_unk029f45f8; set != NULL; set = set->next) {
    i32 index;
    NUDISPLAY_LIST_VIEW *scene = (NUDISPLAY_LIST_VIEW *)set->scene;
    for (index = 0; index < set->material_count; ++index) {
      NUMTL *material = scene->display_materials[set->material_indices[index]];
      i32 layer;
      if (material->disable_u == 1 || material->disable_v == 1) {
        continue;
      }
      for (layer = 0; layer < 4; ++layer) {
        Unk721800UvAnim *animation;
        f32 u;
        f32 v;
        if (material->animation_ids[layer] == -1) {
          continue;
        }
        animation = &material->uv_animations[layer];
        u = 0.0f;
        switch (animation->u_mode) {
        case 2:
          material->animation_offsets[layer][0] +=
              animation->u_frequency * frame_time;
          material->animation_offsets[layer][0] -=
              NuFloorF(material->animation_offsets[layer][0]);
          u = material->animation_offsets[layer][0];
          break;
        case 3:
          u = NuSinApprox((i32)((animation->u_frequency * g_unk02a10c44) *
                                (f32)65536.0)) *
              animation->u_amplitude;
          break;
        case 4:
          u = NuSinApprox(0x4000 -
                          (i32)((animation->u_frequency * g_unk02a10c44) *
                                (f32)-65536.0)) *
              animation->u_amplitude;
          break;
        }
        v = 0.0f;
        switch (animation->v_mode) {
        case 2:
          material->animation_offsets[layer][1] +=
              animation->v_frequency * frame_time;
          material->animation_offsets[layer][1] -=
              NuFloorF(material->animation_offsets[layer][1]);
          v = material->animation_offsets[layer][1];
          break;
        case 3:
          v = NuSinApprox((i32)((animation->v_frequency * g_unk02a10c44) *
                                (f32)65536.0)) *
              animation->v_amplitude;
          break;
        case 4:
          v = NuSinApprox(0x4000 -
                          (i32)((animation->v_frequency * g_unk02a10c44) *
                                (f32)-65536.0)) *
              animation->v_amplitude;
          break;
        }
        NuMtlSetUVOffsetPS(material, layer, u, v);
      }
    }
  }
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

// (parked, not compiled) 0x00721f10
// does not compile yet: C2061: syntax error : identifier 'NUMTX'
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
void DisplayListProcessLightmappedPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, NUMTX *matrix,
                                                void **packet, f32 alpha) {
        NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 15) & ~15u;
        VARIPTR *buffer = NuDisplayListLinkItems(list, 3);
        void *next = geometry->next;
        void *lightmap = geometry[-2].next;
        list->items->type = geometry[-2].type;
        list->items->id = NUDLISTITEM_CALL;
        list->items->next = lightmap;
        list->items++;
        output[0] = list->items - 1;
        void *transform =
            DisplayListCreateGeomTransformPS(buffer, matrix, list->scene->display_materials[list->material_id], next, *packet);
        *packet = transform;
        list->items->type = NUDLIST_TRANSFORM_REF;
        list->items->id = NUDLISTITEM_CALL;
        list->items->next = transform;
        list->items++;
        output[1] = list->items - 1;
        list->items->type = NUDLIST_GEOMCALL;
        list->items->id = NUDLISTITEM_CALL;
        list->items->next = next;
        list->items++;
        output[2] = list->items - 1;
        DisplayListSetAlphaPS(output[1], output[2], alpha);
    }
#endif

// (parked, not compiled) 0x007220f0
// does not compile yet: C2061: syntax error : identifier 'NUMTX'
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
void DisplayListProcessFaceonPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, NUMTX *matrix,
                                           f32 alpha) {
        VARIPTR *buffer = NuDisplayListLinkItems(list, 2);
        void *packet = DisplayListCreateFaceonTransformPS(buffer, matrix, list->scene->display_materials[list->material_id],
                                                          Nu3dIncludesItemGetNext(geometry));
        output[0] = Nu3dIncludesAppendItem(list, NUDLIST_FACEON_TRANSFORM, packet);
        packet = NuDisplayListPrepareFaceonPS(buffer, Nu3dIncludesItemGetNext(geometry), matrix);
        output[1] = Nu3dIncludesAppendItem(list, NUDLIST_FACEON, packet);
        DisplayListSetAlphaPS(output[0], output[1], alpha);
    }
#endif

// (parked, not compiled) 0x00722190
// does not compile yet: C2061: syntax error : identifier 'NUMTX'
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
void DisplayListProcessSpecialItemPC(NUMTL *material, NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, i32 index,
                                                NUDISPLAYLISTITEM **output, NUMTX *matrix, void **packet, NUMTX *skin, void *weights,
                                                f32 alpha, i32 shadow) {
        if (geometry->type != NUDLIST_FACEON) {
            if (skin == NULL) {
                if ((material->shader.flags & 0x80000000u) != 0 && index > 1 &&
                    (geometry[-2].type == NUDLIST_LIGHTMAP || geometry[-2].type == 0xae || geometry[-2].type == 0xaf)) {
                    DisplayListProcessLightmappedPC(list, geometry, output, matrix, packet, alpha);
                } else {
                    DisplayListProcessGeomPC(list, geometry, output, matrix, packet, alpha, shadow);
                }
            } else {
                DisplayListProcessSkinPC(list, geometry, output, matrix, packet, skin, weights, shadow);
            }
        } else {
            DisplayListProcessFaceonPC(list, geometry, output, matrix, alpha);
        }
    }
#endif

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722270
void NuDisplayListResetMaterialCursor(NUDISPLAYLIST *list) {
  NuDisplayListResetStateCache(list->state);
  list->mtl_last = list->first;
}

struct Unk722300Tex {
  char pad0[0xf8];
  u8 f8;
  u8 f9;
  u8 fa;
};
struct Unk722300Flag {
  char pad0[1];
  u8 vis;
};
struct Unk722300Item {
  char pad0[4];
  i32 idx;
  char pad8[4];
  Unk722300Flag *flag;
};
struct Unk722300 {
  char pad0[0x4c];
  i32 count;
  Unk722300Tex **table;
  Unk722300Item **items;
  u8 *buf[2];
  char pad60[0x74 - 0x60];
  u32 flags;
};
extern i32 g_unk009d10c4;

// STUB: LEGOBATMAN 0x00722300
static void FUN_00722300(Unk722300 *s) {
  if (s == 0 || s->table == 0 || *(i32 *)s->table == 0) {
    return;
  }
  u8 *cur = s->buf[(s->flags >> 15) & 1];
  Unk722300Item **items = s->items;
  u8 *prev = s->buf[(~(s->flags >> 15)) & 1];
  i32 n = (s->count + 7) >> 3;
  i32 e = 0;
  for (i32 k = 0; k < n; k++) {
    u32 c = cur[k];
    if (c == prev[k]) {
      e += 8;
      continue;
    }
    for (i32 b = 0; b < 8; b++) {
      Unk722300Item *it = items[e];
      Unk722300Tex *t = s->table[it->idx];
      u32 set = (c >> b) & 1;
      u32 ok;
      if (t == 0) {
        ok = set;
      } else if (set == 0) {
        ok = 0;
      } else if (g_unk009d10c4 != 1) {
        ok = t->f8 != 0xff;
      } else {
        ok = t->f8 != 0xff && (u32)(t->fa + t->f9 + t->f8) != 0;
      }
      it->flag->vis = ok ? 0 : 1;
      e++;
      if (e >= s->count) {
        return;
      }
    }
  }
}

struct PartList_s;
void FUN_006f4d60(PartList_s *list, void *state);
void FUN_006eb840(char *p);
void Unk_006eaf40(void);

struct Unk722430Node {
  char pad0[8];
  Unk722430Node *next;
  char padc[0x10];
  NUDISPLAY_LIST_VIEW *scene;
  u16 nmtls;
  u16 mtl_first;
};
struct Unk722430State {
  u32 words[9];
};
struct Unk722430Mtl {
  char pad0[0x44];
  u32 word2;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722430
void FUN_00722430(void) {
  Unk722430State state;
  NUDISPLAY_LIST_VIEW *last_local;
  Unk722430Node *sort;
  NUDISPLAY_LIST_VIEW **p;
  i32 i;
  i32 j;
  FUN_006eaf10((Unk6eaf10 *)&state);
  sort = (Unk722430Node *)g_unk029f452c;
  last_local = NULL;
  for (; sort != NULL; sort = sort->next) {
    NUDISPLAY_LIST_VIEW *scene = sort->scene;
    if ((scene->render_flags & 6) != 0) {
      for (i = 0; i < sort->nmtls; ++i) {
        i32 off = (sort->mtl_first + i) * 4;
        NUDISPLAYLIST *list =
            *(NUDISPLAYLIST **)((u8 *)scene->material_lists + off);
        Unk722430Mtl *material;
        if (list->mtl_item->id != 0) {
          continue;
        }
        material = *(Unk722430Mtl **)((u8 *)scene->display_materials + off);
        if (scene->local_state != NULL && (scene->render_flags & 4) != 0) {
          if (list->mtl_last != list->first) {
            FUN_006f4d60((PartList_s *)list, scene->local_state);
            last_local = (NUDISPLAY_LIST_VIEW *)scene->local_state;
          } else if (last_local != scene->local_state) {
            FUN_006f4d60((PartList_s *)list, scene->local_state);
            last_local = (NUDISPLAY_LIST_VIEW *)scene->local_state;
          }
        } else {
          last_local = NULL;
        }
        if (list->mtl_last != list->first) {
          *list->dynamic_geometry = *list->first;
          if ((scene->render_flags & 4) == 0) {
            list->mtl_last->next = list->mtl_item->next;
          } else if (list->scene_first[list->scene_buffer] !=
                     list->scene_next) {
            list->mtl_last->next = list->scene_first[list->scene_buffer];
            list->scene_next->type = NUDLIST_NEXT;
            list->scene_next->id = NUDLISTITEM_JUMP;
            list->scene_next->next = list->dynamic_geometry + 1;
          }
          list->mtl_last = list->first;
        } else if (list->scene_first[list->scene_buffer] != list->scene_next) {
          list->dynamic_geometry->next = list->scene_first[list->scene_buffer];
          list->scene_next->type = NUDLIST_NEXT;
          list->scene_next->id = NUDLISTITEM_JUMP;
          list->scene_next->next = list->dynamic_geometry + 1;
        } else {
          list->dynamic_geometry->next = list->dynamic_geometry + 1;
        }
        ((void (*)(Unk722430State *, Unk722430Mtl *,
                   NUDISPLAYLISTITEM *))Unk_006eaf40)(&state, material,
                                                      list->mtl_item);
        if ((u8)(scene->render_flags >> 5) != 0 &&
            ((u8)(scene->render_flags >> 5) & (u8)(material->word2 >> 14)) !=
                0) {
          list->mtl_item->id = NUDLISTITEM_JUMP;
          ((u8 *)scene->material_used[(scene->render_flags >> 15) &
                                      1])[list->material_id / 8] &=
              (u8) ~(1u << (list->material_id % 8));
        }
      }
    }
  }
  j = 0;
  if (g_unk029f4018 > 0) {
    p = g_unk029f401c;
    do {
      NUDISPLAY_LIST_VIEW *v = *p;
      if (v->local_state != NULL) {
        FUN_006eb840((char *)v->local_state);
      }
      j++;
      p++;
    } while (j < g_unk029f4018);
  }
}

// STUB: LEGOBATMAN 0x007226a0
void NuDisplayListExecute(NUDISPLAYLISTITEM *item, void (**handlers)(void *)) {
  for (;; item++) {
    switch (item->id) {
    case 0:
      break;
    case 1:
      item = (NUDISPLAYLISTITEM *)item->next;
      continue;
    case 3: {
      void (*fn)(void *) = handlers[item->type - 128];
      if (fn != NULL) {
        fn(item->next);
      }
      break;
    }
    case 4:
      return;
    default:
      for (;;) {
      }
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

struct Unk00723da0Entry {
  u32 a[3];
  u32 b[3];
  u32 c[3];
  f32 f4, f5, f6, f7;
  u8 t;
  char pad35[3];
  u32 color;
  u32 k9;
  i32 rnd;
};
extern Unk00723da0Entry g_unk029e6520[16];
extern i32 g_unk029f1a1c;
extern u32 g_unk029f2d9c;
extern i32 g_unk009a7278;

// GLOBAL: LEGOBATMAN 0x029e3ad4
extern i32 g_unk029e3ad4;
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
// GLOBAL: LEGOBATMAN 0x009a7278
extern i32 g_unk009a7278;
// GLOBAL: LEGOBATMAN 0x009a7050
extern NUMTX g_unk009a7050;
// GLOBAL: LEGOBATMAN 0x009a6f90
extern NUMTX g_unk009a6f90;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 g_unk029f3f74;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 g_unk029f3f78;
extern i32 g_unk009a1e40;
extern i32 g_unk009a1e44;
// GLOBAL: LEGOBATMAN 0x029dcd34
struct Unk029dcd34V {
  f32 x, y, z;
  u32 colour;
  f32 u, v;
};
extern Unk029dcd34V **g_unk029dcd34;
extern i32 g_unk029dcd40;
extern i32 g_unk00b0bab8[];
void Unk006ef3d0(i32 cs);
void Unk006f5b20(i32 a, i32 b, void *c);
extern u8 g_unk029dcc13;
static void NuPrim2DAddCLRLocal(u32 c) {
  if (g_unk029dcc13)
    (*g_unk029dcd34)->colour = ((c >> 16) & 0xff) + ((c & 0xff) << 16) +
                               (c & 0xff000000) + (c & 0xff00);
  else
    (*g_unk029dcd34)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) +
                               ((c >> 17) & 0x7f) + (c & 0xff000000);
}
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void *NuScratchAlloc128(i32 size);
extern "C" void NuScratchRelease(void);
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m);
void Unk_00691d80(NUVEC4 *out, NUVEC4 *input, f32 scale);
void *FUN_00692930(void *dst, const void *src, unsigned int n);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" f32 NuFsqrt(f32 f);

// STUB: LEGOBATMAN 0x007228d0
void FUN_007228d0(i32 paused) {
  u8 *bytes;
  i32 i;
  i32 k;
  f32 tex_v[4];
  f32 tex_u[4];
  u32 saved_seed;
  NUVEC4 *vertices;
  f32 aspect;
  u32 colour;
  i32 red;
  i32 green;
  i32 blue;
  i32 alpha;
  i32 blues[2];
  i32 greens[2];
  i32 reds[2];
  i32 alphas[2];
  f32 dx;
  f32 dy;
  f32 dz;
  f32 remaining;
  NUVEC perpendicular;
  f32 length;
  f32 step;
  f32 width_scale;
  f32 fraction;
  f64 next_fraction;
  f64 wobble_limit;
  f32 offset_x;
  f32 offset_y;
  f32 wobble_x;
  f32 wobble_y;
  if (paused) {
    NuLgtLaserCnt = g_unk029e3ad4;
  }
  if (g_unk029ee7f0 == 0 || NuLgtLaserCnt == 0) {
    g_unk029e3ad4 = 0;
    return;
  }

  tex_v[0] = g_unk029ee7f8;
  tex_v[1] = g_unk029ee7f8;
  tex_v[2] = g_unk029ee800;
  tex_v[3] = g_unk029ee800;
  saved_seed = g_unk009a7278;
  vertices = (NUVEC4 *)NuScratchAlloc128(0x80);
  g_unk009a6f90.m22 = 1.0f;
  FUN_00692930(&g_unk009a7050, &g_unk009a7050, (unsigned int)&g_unk009a6f90);
  aspect = (f32)g_unk029f3f74 / g_unk029f3f78;

  for (i = 0; i < NuLgtLaserCnt; ++i) {
    vertices[4].x = NuLgtLaserData[i].start.x;
    vertices[4].y = NuLgtLaserData[i].start.y;
    vertices[4].z = NuLgtLaserData[i].start.z;
    vertices[4].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &g_unk009a7050);
    vertices[5].x = NuLgtLaserData[i].end.x;
    vertices[5].y = NuLgtLaserData[i].end.y;
    vertices[5].z = NuLgtLaserData[i].end.z;
    vertices[5].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &g_unk009a7050);
    if (!(vertices[4].w >= 0.5f) && !(vertices[5].w >= 0.5f)) {
      continue;
    }

    if (vertices[4].w < 0.5f) {
      if (NuLgtLaserData[i].arc == 0) {
        colour = NuLgtLaserData[i].colour;
        bytes = (u8 *)&colour;
        red = colour & 0xff;
        green = (colour >> 8) & 0xff;
        blue = bytes[2];
        alpha = bytes[3];
      } else {
        red = (i32)((i32)(NuLgtLaserData[i].colour & 0xff) *
                    (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
        green = (i32)((((i32)NuLgtLaserData[i].colour >> 8) & 0xff) *
                      (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
        blue = (i32)((((i32)NuLgtLaserData[i].colour >> 16) & 0xff) *
                     (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
        alpha = (i32)((((i32)NuLgtLaserData[i].colour >> 24) & 0xff) *
                      (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
      }
      vertices[6].x = (NuLgtLaserData[i].start.x - NuLgtLaserData[i].end.x) *
                          (vertices[5].w - 0.5) /
                          (vertices[5].w - vertices[4].w) +
                      NuLgtLaserData[i].end.x;
      vertices[6].y = (NuLgtLaserData[i].start.y - NuLgtLaserData[i].end.y) *
                          (vertices[5].w - 0.5) /
                          (vertices[5].w - vertices[4].w) +
                      NuLgtLaserData[i].end.y;
      vertices[6].z = (NuLgtLaserData[i].start.z - NuLgtLaserData[i].end.z) *
                          (vertices[5].w - 0.5) /
                          (vertices[5].w - vertices[4].w) +
                      NuLgtLaserData[i].end.z;
    } else {
      colour = NuLgtLaserData[i].colour;
      bytes = (u8 *)&colour;
      red = colour & 0xff;
      green = (colour >> 8) & 0xff;
      blue = bytes[2];
      alpha = bytes[3];
      vertices[6].x = NuLgtLaserData[i].start.x;
      vertices[6].y = NuLgtLaserData[i].start.y;
      vertices[6].z = NuLgtLaserData[i].start.z;
    }
    vertices[6].w = 1.0f;

    remaining = (vertices[6].x - NuLgtLaserData[i].end.x) *
                    (vertices[6].x - NuLgtLaserData[i].end.x) +
                (vertices[6].y - NuLgtLaserData[i].end.y) *
                    (vertices[6].y - NuLgtLaserData[i].end.y) +
                (vertices[6].z - NuLgtLaserData[i].end.z) *
                    (vertices[6].z - NuLgtLaserData[i].end.z);
    remaining = NuFsqrt(remaining);
    if (vertices[5].w < 0.5f) {
      vertices[7].x = (NuLgtLaserData[i].end.x - NuLgtLaserData[i].start.x) *
                          (vertices[4].w - 0.5) /
                          (vertices[4].w - vertices[5].w) +
                      NuLgtLaserData[i].start.x;
      vertices[7].y = (NuLgtLaserData[i].end.y - NuLgtLaserData[i].start.y) *
                          (vertices[4].w - 0.5) /
                          (vertices[4].w - vertices[5].w) +
                      NuLgtLaserData[i].start.y;
      vertices[7].z = (NuLgtLaserData[i].end.z - NuLgtLaserData[i].start.z) *
                          (vertices[4].w - 0.5) /
                          (vertices[4].w - vertices[5].w) +
                      NuLgtLaserData[i].start.z;
    } else {
      vertices[7].x = NuLgtLaserData[i].end.x;
      vertices[7].y = NuLgtLaserData[i].end.y;
      vertices[7].z = NuLgtLaserData[i].end.z;
    }
    vertices[7].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[4], &vertices[6], &g_unk009a7050);
    Unk_00691d80(&vertices[4], &vertices[4], 1.0f / vertices[4].w);
    NuVec4MtxTransformVU0(&vertices[5], &vertices[7], &g_unk009a7050);
    Unk_00691d80(&vertices[5], &vertices[5], 1.0f / vertices[5].w);
    if (vertices[4].x < 0.0f && vertices[5].x < 0.0f) {
      continue;
    }
    if (vertices[4].x > (f32)g_unk029f3f74 &&
        vertices[5].x > (f32)g_unk029f3f74) {
      continue;
    }
    if (vertices[4].y < 0.0f && vertices[5].y < 0.0f) {
      continue;
    }
    if (vertices[4].y > (f32)g_unk029f3f78 &&
        vertices[5].y > (f32)g_unk029f3f78) {
      continue;
    }

    perpendicular.x = (vertices[5].y - vertices[4].y) * aspect;
    perpendicular.y = vertices[4].x - vertices[5].x;
    perpendicular.z = 0.0f;
    NuVecNorm(&perpendicular, &perpendicular);
    static f32 height_scale = (f32)g_unk029f3f78 / 720.0;
    perpendicular.x =
        perpendicular.x *
        (aspect * (NuLgtLaserData[i].width * 500.0) * height_scale);
    perpendicular.y =
        (NuLgtLaserData[i].width * 500.0) * height_scale * perpendicular.y;
    dx = vertices[7].x - vertices[6].x;
    vertices[7].x = dx;
    dy = vertices[7].y - vertices[6].y;
    vertices[7].y = dy;
    dz = vertices[7].z - vertices[6].z;
    vertices[7].z = dz;
    vertices[7].w -= vertices[6].w;
    length = dx * dx + dy * dy + dz * dz;
    length = NuFsqrt(length);
    if (!(length > 0.0f)) {
      continue;
    }

    step = NuLgtLaserData[i].segment_length / length;
    g_unk009a7278 = NuLgtLaserData[i].seed;
    if (step > 1.0f) {
      step = 1.0f;
    }

    tex_u[0] = tex_u[2] = g_unk029ee7f4;
    tex_u[1] = tex_u[3] = g_unk029ee7fc;
    vertices[4].x = vertices[6].x;
    vertices[4].y = vertices[6].y;
    vertices[4].z = vertices[6].z;
    vertices[4].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &g_unk009a7050);
    width_scale = 1.0f / vertices[4].w;
    Unk_00691d80(&vertices[4], &vertices[4], width_scale);
    if (remaining < NuLgtLaserData[i].length) {
      if (remaining < 0.0f) {
        width_scale *= NuLgtLaserData[i].end_width_ratio;
      } else {
        width_scale +=
            (NuLgtLaserData[i].end_width_ratio * width_scale - width_scale) *
            (NuLgtLaserData[i].length - remaining) / NuLgtLaserData[i].length;
      }
    }
    offset_x = width_scale * perpendicular.x;
    offset_y = width_scale * perpendicular.y;
    reds[0] = reds[1] = red;
    greens[0] = greens[1] = green;
    blues[0] = blues[1] = blue;
    alphas[0] = alphas[1] = alpha;
    vertices[1].x = vertices[4].x - offset_x;
    vertices[1].y = vertices[4].y - offset_y;
    vertices[3].x = vertices[4].x + offset_x;
    vertices[3].y = vertices[4].y + offset_y;
    vertices[1].z = vertices[4].z;
    vertices[3].z = vertices[4].z;
    remaining -= NuLgtLaserData[i].segment_length;

    fraction = 0.0f;
    wobble_limit = 1.0 - 1.5 * step;
    while (fraction < 1.0f) {
      next_fraction = fraction + step;
      if (next_fraction >= 1.0f) {
        if (NuLgtLaserData[i].arc) {
          alphas[1] = 0;
        }
        vertices[5].x = vertices[7].x + vertices[6].x;
        vertices[5].y = vertices[7].y + vertices[6].y;
        vertices[5].z = vertices[7].z + vertices[6].z;
        tex_u[0] = tex_u[2] =
            g_unk029ee7fc +
            (1.0f - fraction) * (g_unk029ee7f4 - g_unk029ee7fc) / step;
      } else {
        if (NuLgtLaserData[i].arc) {
          alphas[1] = (i32)((1.0f - fraction - step) * alpha);
        }
        vertices[5].x = vertices[7].x * next_fraction + vertices[6].x;
        vertices[5].y = vertices[7].y * next_fraction + vertices[6].y;
        vertices[5].z = vertices[7].z * next_fraction + vertices[6].z;
      }
      vertices[5].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &g_unk009a7050);
      width_scale = 1.0f / vertices[5].w;
      Unk_00691d80(&vertices[5], &vertices[5], width_scale);
      if (remaining < NuLgtLaserData[i].length) {
        if (remaining < 0.0f) {
          width_scale *= NuLgtLaserData[i].end_width_ratio;
        } else {
          width_scale +=
              (width_scale * NuLgtLaserData[i].end_width_ratio - width_scale) *
              (NuLgtLaserData[i].length - remaining) / NuLgtLaserData[i].length;
        }
      }

      if (fraction < wobble_limit && NuLgtLaserData[i].seed != 0) {
        wobble_y = (f32)((NU_LGT_RAND() & 0xff) - 128);
        wobble_x = wobble_y * perpendicular.x * NuLgtLaserData[i].width_wobble *
                   width_scale;
        wobble_y = wobble_y * perpendicular.y * NuLgtLaserData[i].width_wobble *
                   width_scale;
      } else {
        wobble_x = wobble_y = 0.0f;
      }
      offset_x = width_scale * perpendicular.x;
      offset_y = width_scale * perpendicular.y;
      vertices[0].x = vertices[5].x - offset_x + wobble_x;
      vertices[0].y = vertices[5].y - offset_y + wobble_y;
      vertices[2].x = vertices[5].x + offset_x + wobble_x;
      vertices[2].y = vertices[5].y + offset_y + wobble_y;
      vertices[0].z = vertices[5].z;
      vertices[2].z = vertices[5].z;
      ++g_unk029dcd40;
      Unk006ef3d0(0);
      Unk006f5b20(13, 7, (void *)g_unk029ee7f0);
      for (k = 0; k < 4; ++k) {
        NuPrim2DAddCLRLocal(
            (alphas[1 - (k & 1)] << 24) | ((blues[1 - (k & 1)] & 0xff) << 16) |
            ((greens[1 - (k & 1)] & 0xff) << 8) | (reds[1 - (k & 1)] & 0xff));
        Unk029dcd34V *vertex = *g_unk029dcd34;
        vertex->u = tex_u[k];
        vertex->v = tex_v[k];
        NuPrim2DAddXYZ(vertices[k].x * ((f32)g_unk009a1e40 / g_unk029f3f74),
                       vertices[k].y * ((f32)g_unk009a1e44 / g_unk029f3f78),
                       vertices[k].z);
      }
      NuPrimFlushCount();
      i32 restore = g_unk00b0bab8[--g_unk029dcd40];
      Unk006ef3d0(restore);
      vertices[1].x = vertices[0].x;
      vertices[1].y = vertices[0].y;
      vertices[1].z = vertices[0].z;
      vertices[3].x = vertices[2].x;
      vertices[3].y = vertices[2].y;
      vertices[3].z = vertices[2].z;
      alphas[0] = alphas[1];
      fraction = (f32)next_fraction;
      remaining -= NuLgtLaserData[i].segment_length;
    }
  }
  g_unk009a7278 = saved_seed;
  g_unk029e3ad4 = NuLgtLaserCnt;
  NuLgtLaserCnt = 0;
  NuScratchRelease();
}

// STUB: LEGOBATMAN 0x00723da0
void FUN_00723da0(u8 t, u32 *a, u32 *b, u32 *c, f32 f4, f32 f5, f32 f6, f32 f7,
                  u32 col, u32 k9) {
  u32 al = (col >> 24) * 2;
  if (al > 0xff) {
    al = 0xff;
  }
  u32 alpha = al << 24;
  u32 r = ((col >> 16) & 0xff) * 2;
  if (r > 0xff) {
    r = 0xff;
  }
  u32 g = (col & 0xff00) * 2;
  if (g > 0xff00) {
    g = 0xff00;
  }
  u32 bl = (col & 0xff) * 2;
  if (bl > 0xff) {
    bl = 0xff;
  }
  i32 n = g_unk029f1a1c;
  if (n < 16) {
    Unk00723da0Entry *e = &g_unk029e6520[n];
    e->t = t;
    e->a[0] = a[0];
    e->a[1] = a[1];
    e->a[2] = a[2];
    e->b[0] = b[0];
    e->b[1] = b[1];
    e->b[2] = b[2];
    e->c[0] = c[0];
    e->c[1] = c[1];
    e->c[2] = c[2];
    e->f4 = f4;
    e->f5 = f5;
    e->f6 = f6;
    e->f7 = f7;
    e->color = (bl << 16) | g | r | alpha;
    e->k9 = k9;
    i32 s;
    if ((g_unk029f2d9c & 1) == 0 || e->rnd == 0) {
      s = (g_unk009a7278 * 0x24cd + 1) & 0xffff;
      e->rnd = s;
    } else {
      s = g_unk009a7278;
    }
    g_unk009a7278 = (s * 0x3139 - 0x5186) & 0xffff;
    g_unk029f1a1c = n + 1;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00723fc0
extern "C" u8 NuPrim2DAddCLR(i32 minimum_unused, i32 maximum_unused,
                             f32 value) {
  return (u8)MIN(255.0f, MAX(0.0f, value));
}

// FUNCTION: LEGOBATMAN 0x00722770
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d) {
  g_unk029ee7f4 = a;
  g_unk029ee7f0 = mat;
  g_unk029ee7f8 = b;
  g_unk029ee7fc = c;
  g_unk029ee800 = d;
}

// FUNCTION: LEGOBATMAN 0x00724040
extern "C" void RenderPostClearScreen(void) {
  i32 restore_mode;
  Unk029dcd34V *vertex;
  ++g_unk029dcd40;
  Unk006ef3d0(1);
  Unk006f5b20(13, 7, NULL);
  NuPrim2DAddCLRLocal(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 0.0f;
  vertex->v = 0.0f;
  NuPrim2DAddXYZ(-1.0f, -1.0f, 0.0f);
  NuPrim2DAddCLRLocal(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 1.0f;
  vertex->v = 0.0f;
  NuPrim2DAddXYZ(1.0f, -1.0f, 0.0f);
  NuPrim2DAddCLRLocal(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 0.0f;
  vertex->v = 1.0f;
  NuPrim2DAddXYZ(-1.0f, 1.0f, 0.0f);
  NuPrim2DAddCLRLocal(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 1.0f;
  vertex->v = 1.0f;
  NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
  NuPrimFlushCount();
  restore_mode = g_unk00b0bab8[g_unk029dcd40 - 1];
  --g_unk029dcd40;
  Unk006ef3d0(restore_mode);
}

extern u32 g_unk029f4638;
extern u32 g_unk029e3c58;
extern void *g_unk029ee870;
extern "C" void *memset(void *, int, unsigned int);

// FUNCTION: LEGOBATMAN 0x00725880
void FUN_00725880(u32 *cursor) {
  g_unk029f4638 = (*cursor + 3) & ~3;
  *cursor = ((*cursor + 3) & ~3) + 0x3d860;
  g_unk029e3c58 = (*cursor + 3) & ~3;
  *cursor = ((*cursor + 3) & ~3) + 0x7d0;
  g_unk029ee870 = (void *)((*cursor + 3) & ~3);
  *cursor = ((*cursor + 3) & ~3) + 0x7d0;
  memset(g_unk029ee870, 0, 0x7d0);
}

struct Unk726b80Vtx {
  f32 x, y, z;
};
// GLOBAL: LEGOBATMAN 0x029f4634
extern i32 g_unk029f4634;
// GLOBAL: LEGOBATMAN 0x029f463c
extern u32 g_unk029f463c;
// GLOBAL: LEGOBATMAN 0x029f1968
extern NUVEC g_unk029f1968[8];
// GLOBAL: LEGOBATMAN 0x029f2b14
extern i32 g_unk029f2b14;

static f32 Unk726b80Fdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f)
    return 0.0f;
  return a / b;
}

// STUB: LEGOBATMAN 0x00726b80
void FUN_00726b80(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value,
                  f32 far_value) {
  NUVEC4 v[32];
  NUVEC4 centre;
  NUVEC axis[3];
  NUVEC local;
  f32 scale[3];
  i32 i;
  Unk726b80Vtx *data = *(Unk726b80Vtx **)&g_unk029f4638;

  v[4].x = axes[0].x;
  v[4].y = axes[0].y;
  v[4].z = axes[0].z;
  v[4].w = 1.0f;
  NuVec4MtxTransformVU0(&centre, &v[4], matrix);
  v[0].x = axes[2].x + axes[0].x;
  v[0].y = axes[2].y + axes[0].y;
  v[0].z = axes[2].z + axes[0].z;
  v[0].w = 1.0f;
  NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
  axis[0].x = v[0].x - centre.x;
  axis[0].y = v[0].y - centre.y;
  axis[0].z = v[0].z - centre.z;
  v[1].x = axes[1].x + axes[0].x;
  v[1].y = axes[1].y + axes[0].y;
  v[1].z = axes[1].z + axes[0].z;
  v[1].w = 1.0f;
  NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
  axis[1].x = v[1].x - centre.x;
  axis[1].y = v[1].y - centre.y;
  axis[1].z = v[1].z - centre.z;
  v[2].x = axes[3].x + axes[0].x;
  v[2].y = axes[3].y + axes[0].y;
  v[2].z = axes[3].z + axes[0].z;
  v[2].w = 1.0f;
  NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
  axis[2].x = v[2].x - centre.x;
  axis[2].y = v[2].y - centre.y;
  axis[2].z = v[2].z - centre.z;
  scale[0] = Unk726b80Fdiv(1.0f, NuFsqrt(axis[0].x * axis[0].x +
                                         axis[0].y * axis[0].y +
                                         axis[0].z * axis[0].z));
  scale[1] = Unk726b80Fdiv(1.0f, NuFsqrt(axis[1].x * axis[1].x +
                                         axis[1].y * axis[1].y +
                                         axis[1].z * axis[1].z));
  scale[2] = Unk726b80Fdiv(1.0f, NuFsqrt(axis[2].x * axis[2].x +
                                         axis[2].y * axis[2].y +
                                         axis[2].z * axis[2].z));
  if (g_unk029f463c < 250) {
    ((u32 *)g_unk029e3c58)[g_unk029f463c] = g_unk029f4634;
    ((u32 *)g_unk029ee870)[g_unk029f463c] = 8;
    g_unk029f463c++;
  }
  for (i = 0; i < 8; i++) {
    g_unk029f2b14 += 2;
    local.x = (g_unk029f1968[i].x * axis[0].x + g_unk029f1968[i].y * axis[0].y +
               g_unk029f1968[i].z * axis[0].z) *
              scale[0];
    local.y = (g_unk029f1968[i].x * axis[1].x + g_unk029f1968[i].y * axis[1].y +
               g_unk029f1968[i].z * axis[1].z) *
              scale[1];
    local.z = (g_unk029f1968[i].x * axis[2].x + g_unk029f1968[i].y * axis[2].y +
               g_unk029f1968[i].z * axis[2].z) *
              scale[2];
    v[0].x = axis[0].x * local.x + axis[1].x * local.y + axis[2].x * local.z;
    v[0].y = axis[0].y * local.x + axis[1].y * local.y + axis[2].y * local.z;
    v[0].z = axis[0].z * local.x + axis[1].z * local.y + axis[2].z * local.z;
    local.x = (g_unk029f1968[(i + 1) & 7].x * axis[0].x +
               g_unk029f1968[(i + 1) & 7].y * axis[0].y +
               g_unk029f1968[(i + 1) & 7].z * axis[0].z) *
              scale[0];
    local.y = (g_unk029f1968[(i + 1) & 7].x * axis[1].x +
               g_unk029f1968[(i + 1) & 7].y * axis[1].y +
               g_unk029f1968[(i + 1) & 7].z * axis[1].z) *
              scale[1];
    local.z = (g_unk029f1968[(i + 1) & 7].x * axis[2].x +
               g_unk029f1968[(i + 1) & 7].y * axis[2].y +
               g_unk029f1968[(i + 1) & 7].z * axis[2].z) *
              scale[2];
    v[1].x = axis[0].x * local.x + axis[1].x * local.y + axis[2].x * local.z;
    v[1].y = axis[0].y * local.x + axis[1].y * local.y + axis[2].y * local.z;
    v[1].z = axis[0].z * local.x + axis[1].z * local.y + axis[2].z * local.z;
    v[0].x += centre.x;
    v[0].y += centre.y;
    v[0].z += centre.z;
    v[1].x += centre.x;
    v[1].y += centre.y;
    v[1].z += centre.z;
    v[2].x = v[0].x + offset->x * 5.0;
    v[2].y = v[0].y + offset->y * 5.0;
    v[2].z = v[0].z + offset->z * 5.0;
    v[3].x = v[1].x + offset->x * 5.0;
    v[3].y = v[1].y + offset->y * 5.0;
    v[3].z = v[1].z + offset->z * 5.0;
    data = *(Unk726b80Vtx **)&g_unk029f4638;
    data[g_unk029f4634].x = v[0].x;
    data[g_unk029f4634].y = v[0].y;
    data[g_unk029f4634].z = v[0].z;
    data[g_unk029f4634 + 1].x = v[2].x;
    data[g_unk029f4634 + 1].y = v[2].y;
    data[g_unk029f4634 + 1].z = v[2].z;
    data[g_unk029f4634 + 2].x = v[3].x;
    data[g_unk029f4634 + 2].y = v[3].y;
    data[g_unk029f4634 + 2].z = v[3].z;
    data[g_unk029f4634 + 3].x = v[0].x;
    data[g_unk029f4634 + 3].y = v[0].y;
    data[g_unk029f4634 + 3].z = v[0].z;
    data[g_unk029f4634 + 4].x = v[3].x;
    data[g_unk029f4634 + 4].y = v[3].y;
    data[g_unk029f4634 + 4].z = v[3].z;
    data[g_unk029f4634 + 5].x = v[1].x;
    data[g_unk029f4634 + 5].y = v[1].y;
    data[g_unk029f4634 + 5].z = v[1].z;
    g_unk029f4634 += 6;
  }
}

void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

struct Unk7258f0Cyl {
  f32 centre[3];
  f32 axis[3];
  f32 side[3];
  f32 unk24;
  f32 up[3];
};

// STUB: LEGOBATMAN 0x007258f0
void FUN_007258f0(Unk7258f0Cyl *cylinder, NUMTX *matrix, NUVEC *offset) {
  NUVEC axis[3];
  u32 count = g_unk029f463c;
  NUVEC4 v[32];
  NUVEC4 centre;
  NUVEC length;
  NUVEC perp;
  f32 scale;
  f32 inv_length;
  f32 dot2;
  i32 i;

  if (*(u8 *)cylinder & 1) {
    if (count < 250) {
      ((u32 *)g_unk029e3c58)[g_unk029f463c] = g_unk029f4634;
      ((u32 *)g_unk029ee870)[g_unk029f463c] = 10;
      g_unk029f463c++;
    }
    v[4].x = cylinder->centre[0];
    v[4].y = cylinder->centre[1];
    v[4].z = cylinder->centre[2];
    v[4].w = 1.0f;
    NuVec4MtxTransformVU0(&centre, &v[4], matrix);
    v[0].x = cylinder->axis[0] + cylinder->centre[0];
    v[0].y = cylinder->axis[1] + cylinder->centre[1];
    v[0].z = cylinder->axis[2] + cylinder->centre[2];
    v[0].w = 1.0f;
    NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
    axis[0].x = v[0].x - centre.x;
    axis[0].y = v[0].y - centre.y;
    axis[0].z = v[0].z - centre.z;
    v[1].x = cylinder->side[0] + cylinder->centre[0];
    v[1].y = cylinder->side[1] + cylinder->centre[1];
    v[1].z = cylinder->side[2] + cylinder->centre[2];
    v[1].w = 1.0f;
    NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
    axis[1].x = v[1].x - centre.x;
    axis[1].y = v[1].y - centre.y;
    axis[1].z = v[1].z - centre.z;
    v[2].x = cylinder->up[0] + cylinder->centre[0];
    v[2].y = cylinder->up[1] + cylinder->centre[1];
    v[2].z = cylinder->up[2] + cylinder->centre[2];
    v[2].w = 1.0f;
    NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
    axis[2].x = v[2].x - centre.x;
    axis[2].y = v[2].y - centre.y;
    axis[2].z = v[2].z - centre.z;
    length.x = axis[0].x;
    length.y = axis[0].y;
    length.z = axis[0].z;
    NuVecCross(&perp, &axis[0], offset);
    scale = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
    if (scale > 0.0f) {
      scale = Unk726b80Fdiv(1.0f, NuFsqrt(scale));
    }
    perp.x *= scale;
    perp.y *= scale;
    perp.z *= scale;
    inv_length =
        length.x * length.x + length.y * length.y + length.z * length.z;
    if (inv_length > 0.0f) {
      inv_length = Unk726b80Fdiv(1.0f, NuFsqrt(inv_length));
    } else {
      inv_length = 0.0f;
    }
    scale = perp.x * axis[1].x + perp.y * axis[1].y + perp.z * axis[1].z;
    dot2 = perp.x * axis[2].x + perp.y * axis[2].y + perp.z * axis[2].z;
    dot2 = dot2 * dot2 + scale * scale;
    scale = NuFsqrt(dot2);
    for (i = 0; i < 10; i++) {
      g_unk029f2b14 += 2;
      switch (i) {
      case 0:
        v[0].x = perp.x * scale + length.x;
        v[0].y = perp.y * scale + length.y;
        v[0].z = perp.z * scale + length.z;
        v[1].x = perp.x * scale - length.x;
        v[1].y = perp.y * scale - length.y;
        v[1].z = perp.z * scale - length.z;
        break;
      case 1:
        v[0].x = perp.x * scale - length.x;
        v[0].y = perp.y * scale - length.y;
        v[0].z = perp.z * scale - length.z;
        v[1].x = perp.x * scale * 0.707f - length.x -
                 inv_length * length.x * scale * 0.707f;
        v[1].y = perp.y * scale * 0.707f - length.y -
                 inv_length * length.y * scale * 0.707f;
        v[1].z = perp.z * scale * 0.707f - length.z -
                 inv_length * length.z * scale * 0.707f;
        break;
      case 2:
        v[0].x = perp.x * scale * 0.707f - length.x -
                 inv_length * length.x * scale * 0.707f;
        v[0].y = perp.y * scale * 0.707f - length.y -
                 inv_length * length.y * scale * 0.707f;
        v[0].z = perp.z * scale * 0.707f - length.z -
                 inv_length * length.z * scale * 0.707f;
        v[1].x = -length.x - scale * length.x * inv_length;
        v[1].y = -length.y - scale * length.y * inv_length;
        v[1].z = -length.z - scale * length.z * inv_length;
        break;
      case 3:
        v[0].x = -length.x - scale * length.x * inv_length;
        v[0].y = -length.y - scale * length.y * inv_length;
        v[0].z = -length.z - scale * length.z * inv_length;
        v[1].x = -length.x - perp.x * scale * 0.707f -
                 inv_length * length.x * scale * 0.707f;
        v[1].y = -length.y - perp.y * scale * 0.707f -
                 inv_length * length.y * scale * 0.707f;
        v[1].z = -length.z - perp.z * scale * 0.707f -
                 inv_length * length.z * scale * 0.707f;
        break;
      case 4:
        v[0].x = -length.x - perp.x * scale * 0.707f -
                 inv_length * length.x * scale * 0.707f;
        v[0].y = -length.y - perp.y * scale * 0.707f -
                 inv_length * length.y * scale * 0.707f;
        v[0].z = -length.z - perp.z * scale * 0.707f -
                 inv_length * length.z * scale * 0.707f;
        v[1].x = -length.x - perp.x * scale;
        v[1].y = -length.y - perp.y * scale;
        v[1].z = -length.z - perp.z * scale;
        break;
      case 5:
        v[0].x = -length.x - perp.x * scale;
        v[0].y = -length.y - perp.y * scale;
        v[0].z = -length.z - perp.z * scale;
        v[1].x = length.x - perp.x * scale;
        v[1].y = length.y - perp.y * scale;
        v[1].z = length.z - perp.z * scale;
        break;
      case 6:
        v[0].x = length.x - perp.x * scale;
        v[0].y = length.y - perp.y * scale;
        v[0].z = length.z - perp.z * scale;
        v[1].x = length.x - perp.x * scale * 0.707f +
                 scale * length.x * inv_length * 0.707f;
        v[1].y = length.y - perp.y * scale * 0.707f +
                 scale * length.y * inv_length * 0.707f;
        v[1].z = length.z - perp.z * scale * 0.707f +
                 scale * length.z * inv_length * 0.707f;
        break;
      case 7:
        v[0].x = length.x - perp.x * scale * 0.707f +
                 scale * length.x * inv_length * 0.707f;
        v[0].y = length.y - perp.y * scale * 0.707f +
                 scale * length.y * inv_length * 0.707f;
        v[0].z = length.z - perp.z * scale * 0.707f +
                 scale * length.z * inv_length * 0.707f;
        v[1].x = length.x + scale * length.x * inv_length;
        v[1].y = length.y + scale * length.y * inv_length;
        v[1].z = length.z + scale * length.z * inv_length;
        break;
      case 8:
        v[0].x = length.x + scale * length.x * inv_length;
        v[0].y = length.y + scale * length.y * inv_length;
        v[0].z = length.z + scale * length.z * inv_length;
        v[1].x = perp.x * scale * 0.707f + length.x +
                 scale * length.x * inv_length * 0.707f;
        v[1].y = perp.y * scale * 0.707f + length.y +
                 scale * length.y * inv_length * 0.707f;
        v[1].z = perp.z * scale * 0.707f + length.z +
                 scale * length.z * inv_length * 0.707f;
        break;
      case 9:
        v[0].x = perp.x * scale * 0.707f + length.x +
                 scale * length.x * inv_length * 0.707f;
        v[0].y = perp.y * scale * 0.707f + length.y +
                 scale * length.y * inv_length * 0.707f;
        v[0].z = perp.z * scale * 0.707f + length.z +
                 scale * length.z * inv_length * 0.707f;
        v[1].x = length.x + perp.x * scale;
        v[1].y = length.y + perp.y * scale;
        v[1].z = length.z + perp.z * scale;
        break;
      }
      v[0].x += centre.x;
      v[0].y += centre.y;
      v[0].z += centre.z;
      v[1].x += centre.x;
      v[1].y += centre.y;
      v[1].z += centre.z;
      v[2].x = v[0].x + offset->x * 5.0;
      v[2].y = v[0].y + offset->y * 5.0;
      v[2].z = v[0].z + offset->z * 5.0;
      v[3].x = v[1].x + offset->x * 5.0;
      v[3].y = v[1].y + offset->y * 5.0;
      v[3].z = v[1].z + offset->z * 5.0;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].x = v[2].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].y = v[2].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].z = v[2].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].x = v[1].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].y = v[1].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].z = v[1].z;
      g_unk029f4634 += 6;
    }
  } else {
    if (count < 250) {
      ((u32 *)g_unk029e3c58)[g_unk029f463c] = g_unk029f4634;
      ((u32 *)g_unk029ee870)[g_unk029f463c] = 4;
      g_unk029f463c++;
    }
    v[4].x = cylinder->centre[0];
    v[4].y = cylinder->centre[1];
    v[4].z = cylinder->centre[2];
    v[4].w = 1.0f;
    NuVec4MtxTransformVU0(&centre, &v[4], matrix);
    v[0].x = cylinder->axis[0] + cylinder->centre[0];
    v[0].y = cylinder->axis[1] + cylinder->centre[1];
    v[0].z = cylinder->axis[2] + cylinder->centre[2];
    v[0].w = 1.0f;
    NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
    axis[0].x = v[0].x - centre.x;
    axis[0].y = v[0].y - centre.y;
    axis[0].z = v[0].z - centre.z;
    v[1].x = cylinder->side[0] + cylinder->centre[0];
    v[1].y = cylinder->side[1] + cylinder->centre[1];
    v[1].z = cylinder->side[2] + cylinder->centre[2];
    v[1].w = 1.0f;
    NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
    axis[1].x = v[1].x - centre.x;
    axis[1].y = v[1].y - centre.y;
    axis[1].z = v[1].z - centre.z;
    v[2].x = cylinder->up[0] + cylinder->centre[0];
    v[2].y = cylinder->up[1] + cylinder->centre[1];
    v[2].z = cylinder->up[2] + cylinder->centre[2];
    v[2].w = 1.0f;
    NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
    axis[2].x = v[2].x - centre.x;
    axis[2].y = v[2].y - centre.y;
    axis[2].z = v[2].z - centre.z;
    length.x = axis[0].x;
    length.y = axis[0].y;
    length.z = axis[0].z;
    NuVecCross(&perp, &axis[0], offset);
    scale = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
    if (scale > 0.0f) {
      scale = Unk726b80Fdiv(1.0f, NuFsqrt(scale));
    }
    perp.x *= scale;
    perp.y *= scale;
    perp.z *= scale;
    inv_length =
        length.x * length.x + length.y * length.y + length.z * length.z;
    if (inv_length > 0.0f) {
      inv_length = Unk726b80Fdiv(1.0f, NuFsqrt(inv_length));
    } else {
      inv_length = 0.0f;
    }
    scale = perp.x * axis[1].x + perp.y * axis[1].y + perp.z * axis[1].z;
    dot2 = perp.x * axis[2].x + perp.y * axis[2].y + perp.z * axis[2].z;
    dot2 = dot2 * dot2 + scale * scale;
    scale = NuFsqrt(dot2);
    perp.x *= scale;
    perp.y *= scale;
    perp.z *= scale;
    for (i = 0; i < 4; i++) {
      switch (i) {
      case 0:
        v[0].x = perp.x + length.x;
        v[0].y = perp.y + length.y;
        v[0].z = perp.z + length.z;
        v[1].x = perp.x - length.x;
        v[1].y = perp.y - length.y;
        v[1].z = perp.z - length.z;
        break;
      case 1:
        v[0].x = perp.x - length.x;
        v[0].y = perp.y - length.y;
        v[0].z = perp.z - length.z;
        v[1].x = -length.x - perp.x;
        v[1].y = -length.y - perp.y;
        v[1].z = -length.z - perp.z;
        break;
      case 2:
        v[0].x = -length.x - perp.x;
        v[0].y = -length.y - perp.y;
        v[0].z = -length.z - perp.z;
        v[1].x = length.x - perp.x;
        v[1].y = length.y - perp.y;
        v[1].z = length.z - perp.z;
        break;
      case 3:
        v[0].x = length.x - perp.x;
        v[0].y = length.y - perp.y;
        v[0].z = length.z - perp.z;
        v[1].x = perp.x + length.x;
        v[1].y = perp.y + length.y;
        v[1].z = perp.z + length.z;
        break;
      }
      v[0].x += centre.x;
      v[0].y += centre.y;
      v[0].z += centre.z;
      v[1].x += centre.x;
      v[1].y += centre.y;
      v[1].z += centre.z;
      v[2].x = v[0].x + offset->x * 5.0;
      v[2].y = v[0].y + offset->y * 5.0;
      v[2].z = v[0].z + offset->z * 5.0;
      v[3].x = v[1].x + offset->x * 5.0;
      v[3].y = v[1].y + offset->y * 5.0;
      v[3].z = v[1].z + offset->z * 5.0;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].x = v[2].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].y = v[2].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].z = v[2].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].x = v[1].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].y = v[1].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].z = v[1].z;
      g_unk029f4634 += 6;
    }
  }
}
