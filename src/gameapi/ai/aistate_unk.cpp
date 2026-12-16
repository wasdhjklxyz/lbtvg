// gameapi/ai/aistate_unk.cpp: placed by tools/new.py; file name unproven.
// from saga gameapi/ai/aisys/aistate.cpp

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "aisys_unk.h"
#include <stddef.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006a1370
static void NuVecZeroInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006a14a0
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x006a14d0
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a14e0
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x006a14f0
static i32 NuVecInBoxInline(f32 *p, f32 *min, f32 *max) {
  if (p[0] > min[0] && p[0] < max[0] && p[1] > min[1] && p[1] < max[1] &&
      p[2] > min[2] && p[2] < max[2])
    return 1;
  return 0;
}

i32 Unk_InlineUser_InBox_006a14f0(f32 *p, f32 *min, f32 *max) {
  return NuVecInBoxInline(p, min, max);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006a1550
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006a15b0
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006a10d0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006a10f0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x006a1130
static i32 NuAngSubInline(i32 a, i32 b);
// FUNCTION: LEGOBATMAN 0x006a1150
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x006a1180
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x006a12c0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006a1360
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006a1380
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006a13a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006a13c0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a13e0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a1400
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x006a1420
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x006a1440
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a1450
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006a1470
static f32 NuVecMagSqrInline(f32 *v);

typedef struct AIACTIONENTRY_s {
  void *func;    // 0x0
  u8 pad[5];     // 0x4
  u8 registered; // 0x9
  u16 id;        // 0xa
} AIACTIONENTRY;

extern AIACTIONENTRY *ai_script_actions;
extern AIACTIONENTRY ai_builtin_actions[];

typedef struct AICONDITIONENTRY_s {
  char *name; // 0x0
  u8 pad[8];  // 0x4
} AICONDITIONENTRY;

// GLOBAL: LEGOBATMAN 0x00ad4500
extern AICONDITIONENTRY *ai_script_conditions;
// GLOBAL: LEGOBATMAN 0x0099dd28
extern AICONDITIONENTRY ai_builtin_conditions[];
struct __declspec(align(16)) AiVecXZ {
  f32 x, y, z;
};

// STUB: LEGOBATMAN 0x006a15c0
f32 Unk_VecDist_006a15c0(f32 *a, f32 *b) {
  AiVecXZ d;
  d.x = a[0] - b[0];
  d.y = a[1] - b[1];
  d.z = a[2] - b[2];
  f32 sq = d.y * d.y + d.z * d.z + d.x * d.x;
  return NuFsqrt(sq);
}

// FUNCTION: LEGOBATMAN 0x006a1620
f32 AiDistSqXZ(f32 *a, f32 *b) {
  AiVecXZ d;
  d.x = a[0] - b[0];
  d.y = 0.0f;
  d.z = a[2] - b[2];
  return d.x * d.x + d.y * d.y + d.z * d.z;
}

struct ChainOwner100 {
  void Unlink(char *arg, i32 unused);
};
struct ChainPool100 {
  i32 count;
  char pad4[0x10];
  i32 count2;
  char pad18[0x248];
  void *head;
};
struct GMemPool;
extern GMemPool *g_memPool;

// STUB: LEGOBATMAN 0x006a1740
void Unk_006a1740(void **p) {
  ChainPool100 *pool = (ChainPool100 *)g_memPool;
  if (p) {
    ((ChainOwner100 *)g_memPool)->Unlink((char *)p, 0x60);
    *p = pool->head;
    pool->head = p;
    pool->count++;
    pool->count2++;
  }
}

// STUB: LEGOBATMAN 0x006a17a0
void Unk_006a17a0(void **p) {
  ChainPool100 *pool = (ChainPool100 *)g_memPool;
  if (p) {
    ((ChainOwner100 *)g_memPool)->Unlink((char *)p, 0x60);
    *p = pool->head;
    pool->head = p;
    pool->count++;
    pool->count2++;
  }
}

// STUB: LEGOBATMAN 0x006a17f0
static void *FUN_006a17f0(unsigned int *end, unsigned int *cur,
                          unsigned int size) {
  if (cur && end && *cur + size < *end) {
    unsigned int p = (*cur + 15) & ~15u;
    *cur = p + size;
    memset((void *)p, 0, size);
    return (void *)p;
  }
  return 0;
}
// write it here

// FUNCTION: LEGOBATMAN 0x006a1830
static AICONDITIONENTRY *AIConditionFind(char *name) {
  AICONDITIONENTRY *c;

  c = ai_script_conditions;
  if (c != NULL && c->name != NULL) {
    do {
      if (NuStrICmp(name, c->name) == 0)
        return c;
      c++;
    } while (c->name != NULL);
  }
  for (c = ai_builtin_conditions; c->name != NULL; c++) {
    if (NuStrICmp(name, c->name) == 0)
      return c;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a1890
static AIACTIONENTRY *AIActionFind(char *name) {
  AIACTIONENTRY *a;

  a = ai_script_actions;
  if (a != NULL) {
    char *n;
    while ((n = (char *)a->func) != NULL) {
      if (NuStrICmp(name, n) == 0)
        return a;
      a++;
    }
  }
  for (a = ai_builtin_actions; a->func != NULL; a++) {
    if (NuStrICmp(name, (char *)a->func) == 0)
      return a;
  }
  return NULL;
}

// Keeps the register-convention statics above alive until their real callers
// are matched.
void Unk_InlineUser_006a1830(char *name, void **out) {
  out[0] = AIConditionFind(name);
  out[1] = AIActionFind(name);
}

// FUNCTION: LEGOBATMAN 0x006a18f0
void RegisterAIScriptActions(AIACTIONENTRY *actions) {
  i32 i;
  AIACTIONENTRY *a;

  i = 0;
  ai_script_actions = actions;
  for (a = actions; a->func != NULL; a++, i++) {
    a->registered = 1;
    a->id = (u16)i;
  }
  i = 0;
  for (a = ai_builtin_actions; a->func != NULL; a++, i++) {
    a->registered = 0;
    a->id = (u16)i;
  }
}

// FUNCTION: LEGOBATMAN 0x006a1940
void FUN_006a1940(AICONDITIONENTRY *conditions) {
  ai_script_conditions = conditions;
}

// FUNCTION: LEGOBATMAN 0x006a1950
AISTATE *AIStateFind(char *name, AISCRIPT *script) {
  AISTATE *state;

  state = (AISTATE *)NuListGetHead(&script->states);

  if (name != NULL) {
    while (state != NULL) {
      if (NuStrICmp(name, state->name) == 0) {
        return state;
      }

      state = (AISTATE *)NuListGetNext(&script->states, &state->list_node);
    }
  }

  return NULL;
}

extern u8 (*g_unk00ad68ec)(char *name);
static void *g_ad68f0;

// FUNCTION: LEGOBATMAN 0x006a6130
void FUN_006a6130(u8 (*v)(char *name)) {
  g_unk00ad68ec = v;
  g_ad68f0 = (void *)v;
}

// FUNCTION: LEGOBATMAN 0x006a6140
void FUN_006a6140(void *v) { g_ad68f0 = v; }

// FUNCTION: LEGOBATMAN 0x006a6150
static void *g_ad68f4;
static void *g_ad68f8;
void FUN_006a6150(void *v) {
  g_ad68f4 = v;
  g_ad68f8 = v;
}

// FUNCTION: LEGOBATMAN 0x006a6160

void FUN_006a6160(void *v) { g_ad68f8 = v; }

// FUNCTION: LEGOBATMAN 0x006a6170
static void *g_ad68fc;
void FUN_006a6170(void *v) { g_ad68fc = v; }

// FUNCTION: LEGOBATMAN 0x006a6180
static void *g_ad6900;
void FUN_006a6180(void *v) { g_ad6900 = v; }

// FUNCTION: LEGOBATMAN 0x006a6190
static void *g_ad6904;
void FUN_006a6190(void *v) { g_ad6904 = v; }

// FUNCTION: LEGOBATMAN 0x006a61b0
static void *g_ad690c;
void FUN_006a61b0(void *v) { g_ad690c = v; }

// FUNCTION: LEGOBATMAN 0x006a61c0
static void *g_ad6910;
void FUN_006a61c0(void *v) { g_ad6910 = v; }

// FUNCTION: LEGOBATMAN 0x006a61d0
static void *g_ad692c;
void FUN_006a61d0(void *v) { g_ad692c = v; }

// FUNCTION: LEGOBATMAN 0x006a61e0
static void *g_ad6940;
void FUN_006a61e0(void *v) { g_ad6940 = v; }

// FUNCTION: LEGOBATMAN 0x006a61f0
static void *g_ad6944;
void FUN_006a61f0(void *v) { g_ad6944 = v; }

// FUNCTION: LEGOBATMAN 0x006a6200
static void *g_ad6924;
void FUN_006a6200(void *v) { g_ad6924 = v; }

// FUNCTION: LEGOBATMAN 0x006a6230
static void *g_ad6918;
void FUN_006a6230(void *v) { g_ad6918 = v; }

// FUNCTION: LEGOBATMAN 0x006a6240
static void *g_ad691c;
void FUN_006a6240(void *v) { g_ad691c = v; }

// FUNCTION: LEGOBATMAN 0x006a6250
static void *g_ad6920;
void FUN_006a6250(void *v) { g_ad6920 = v; }

// FUNCTION: LEGOBATMAN 0x006a6260
static void *g_ad6930;
void FUN_006a6260(void *v) { g_ad6930 = v; }

// FUNCTION: LEGOBATMAN 0x006a6270
static void *g_ad6934;
void FUN_006a6270(void *v) { g_ad6934 = v; }

// FUNCTION: LEGOBATMAN 0x006a6280
static void *g_ad6938;
void FUN_006a6280(void *v) { g_ad6938 = v; }

// FUNCTION: LEGOBATMAN 0x006a6290
static void *g_ad693c;
void FUN_006a6290(void *v) { g_ad693c = v; }

// FUNCTION: LEGOBATMAN 0x006a62b0
i32 AIScriptSetInterrupt(AISCRIPTPROCESS *processor, u8 priority, u8 id,
                         char *state_name, f32 time) {
  AISTATE *state;

  if (priority >= processor->interrupt_priority) {
    state = AIStateFind(state_name, processor->script);

    if (state != NULL) {
      processor->interrupt_priority = priority;
      processor->interrupt_id = id;
      processor->interrupt_state = state;
      processor->interrupt_timer = time;

      return 1;
    }
  }

  return 0;
}

struct AIPATHCNXIDX_s {
  u8 pad0[0x10];
  u8 idx0; // 0x10
  u8 idx1; // 0x11
};

struct AIPATHNODE_s {
  char *name; // 0x00
  u8 pad04[0x28 - 0x04];
  u8 connection_count; // 0x28
  u8 pad29[0x34 - 0x29];
  AIPATHCNXIDX_s **connections; // 0x34
  u8 pad38[0x5c - 0x38];
};

struct AIPATH_s {
  char name[0x10]; // 0x00
  u8 node_count;   // 0x10
  u8 pad11[0x7c - 0x11];
  AIPATHNODE_s *nodes; // 0x7c
};

struct AIPATHSYS_s {
  u8 path_count; // 0x00
  u8 pad01[3];
  AIPATH_s **paths;      // 0x04
  AIPATH_s *active_path; // 0x08
};

struct AILOCATOR_s {
  char name[0x10]; // 0x00
  u8 pad10[0x44 - 0x10];
};

struct AILOCATORSET_s {
  char name[0x10]; // 0x00
  u8 pad10[0x1c - 0x10];
};

struct AIAREA_s {
  char name[0x10]; // 0x00
  u8 pad10[0x40 - 0x10];
};

struct AISYS_s {
  u8 pad000[0x21c];
  AIPATHSYS_s *path_sys; // 0x21c
  u8 pad220[0x230 - 0x220];
  i32 locator_count;            // 0x230
  AILOCATOR_s *locators;        // 0x234
  i32 locator_set_count;        // 0x238
  AILOCATORSET_s *locator_sets; // 0x23c
  i32 area_count;               // 0x240
  AIAREA_s *areas;              // 0x244
};

#include <float.h>

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
typedef struct AIPATHNODELINK { // size 0x4
  u8 node_index;                // 0x0
  u8 unknown_1;                 // 0x1
  i16 special_route_index;      // 0x2
} AIPATHNODELINK;

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
struct AIPATHROUTE {     // size 0x28
  char *name;            // 0x00
  u8 *node_routes;       // 0x04
  u8 *node_directions;   // 0x08
  u8 *exit_nodes;        // 0x0c
  u8 route_count;        // 0x10
  u8 exit_node_count;    // 0x11
  u8 pad_12[2];          // 0x12
  u8 **route_nodes;      // 0x14
  u32 character_mask[4]; // 0x18
};

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
typedef struct AIPATHCNX {         // size 0x24
  u32 traversal_flags[2];          // 0x00
  u32 original_traversal_flags[2]; // 0x08
  u8 node_indices[2];              // 0x10
  i16 rotation;                    // 0x12
  u16 route_mask;                  // 0x14
  u8 open;                         // 0x16
  u8 last_search_checksum;         // 0x17
  f32 distance;                    // 0x18
  f32 horizontal_distance;         // 0x1c
  f32 max_horizontal_distance;     // 0x20
} AIPATHCNX;

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
struct AIPATHNODE {            // size 0x5c
  char *name;                  // 0x00
  NUVEC position;              // 0x04
  f32 radius;                  // 0x10
  f32 radius_squared;          // 0x14
  f32 min_height;              // 0x18
  f32 min_height_offset;       // 0x1c
  f32 max_height;              // 0x20
  f32 max_height_offset;       // 0x24
  u8 connection_count;         // 0x28
  u8 flags;                    // 0x29
  u8 has_special;              // 0x2a
  u8 runtime_flags;            // 0x2b
  i16 path_flags;              // 0x2c
  u8 distance_cache_nodes[2];  // 0x2e
  u8 special_route_index;      // 0x30
  u8 pad_31[3];                // 0x31
  AIPATHCNX **connections;     // 0x34
  f32 distance_cache[2];       // 0x38
  nuhspecial_s special_handle; // 0x40
  NUVEC special_position;      // 0x4c
  u16 route_membership_mask;   // 0x58
  u16 route_boundary_mask;     // 0x5a
};

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
typedef struct AIPATH {             // size 0xa8
  char name[0x10];                  // 0x00
  u8 node_count;                    // 0x10
  u8 flags;                         // 0x11
  u16 connection_count;             // 0x12
  u8 route_count;                   // 0x14
  u8 index;                         // 0x15
  u8 unknown_16[2];                 // 0x16
  u8 updated_node_bits[0x20];       // 0x18
  u8 previous_inside_node_bits[32]; // 0x38
  u8 inside_node_bits[0x20];        // 0x58
  u8 search_checksum;               // 0x78
  u8 search_reset_node;             // 0x79
  u8 special_route_count;           // 0x7a
  u8 unknown_7b;                    // 0x7b
  AIPATHNODE *nodes;                // 0x7c
  AIPATHCNX *connections;           // 0x80
  u8 **route_matrix;                // 0x84
  AIPATHROUTE *routes;              // 0x88
  AIPATHNODELINK *special_routes;   // 0x8c
  NUVEC bounds_min;                 // 0x90
  NUVEC bounds_max;                 // 0x9c
} AIPATH;

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecScale(nuvec_s *out, nuvec_s *v, float s);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

struct Unk6a63a0List {
  u8 count;
  char **names;
  char *current;
};

struct Unk6a63a0Obj {
  char pad0[0x21c];
  Unk6a63a0List *list;
};

void *FUN_006a10a0(void);

// STUB: LEGOBATMAN 0x006a6350
void *AISysBufferAlloc(u32 *cursor, u32 *end, u32 size) {
  void *result = NULL;

  if (cursor != NULL && end != NULL) {
    if (*cursor + size < *end) {
      result = (void *)((*cursor + 15) & ~15u);
      *cursor = ((*cursor + 15) & ~15u) + size;
      memset(result, 0, size);
    } else {
      return FUN_006a10a0();
    }
  } else {
    return FUN_006a10a0();
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x006a63a0
i32 Unk_SelectListName(Unk6a63a0Obj *obj, const char *name) {
  char *found;
  i32 i;
  if (obj != NULL && obj->list != NULL) {
    if (name != NULL) {
      for (i = 0; i < obj->list->count; i++) {
        if (NuStrICmp(obj->list->names[i], name) == 0) {
          found = obj->list->names[i];
          goto check;
        }
      }
      return 0;
    }
    found = obj->list->names[0];
  check:
    if (found != NULL && found != obj->list->current) {
      obj->list->current = found;
      return 1;
    }
  }
  return 0;
}

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a6410
void AIPathCalcExtents(AIPATH *path) {
  NUVEC delta;
  NUVEC corner;
  i32 index;
  path->bounds_min.x = FLT_MAX;
  path->bounds_min.y = FLT_MAX;
  path->bounds_min.z = FLT_MAX;
  path->bounds_max.x = -FLT_MAX;
  path->bounds_max.y = -FLT_MAX;
  path->bounds_max.z = -FLT_MAX;
  for (index = 0; index < path->node_count; ++index) {
    AIPATHNODE *node = &path->nodes[index];
    corner.x = node->position.x - node->radius;
    corner.y = node->min_height;
    corner.z = node->position.z - node->radius;
    if (corner.x < path->bounds_min.x) {
      path->bounds_min.x = corner.x;
    }
    if (corner.y < path->bounds_min.y) {
      path->bounds_min.y = corner.y;
    }
    if (corner.z < path->bounds_min.z) {
      path->bounds_min.z = corner.z;
    }
    corner.x = node->radius + node->position.x;
    corner.y = node->max_height;
    corner.z = node->radius + node->position.z;
    if (corner.x > path->bounds_max.x) {
      path->bounds_max.x = corner.x;
    }
    if (corner.y > path->bounds_max.y) {
      path->bounds_max.y = corner.y;
    }
    if (corner.z > path->bounds_max.z) {
      path->bounds_max.z = corner.z;
    }
  }
  NuVecSub(&delta, &path->bounds_max, &path->bounds_min);
  NuVecScale(&delta, &delta, 0.1f);
  NuVecSub(&path->bounds_min, &path->bounds_min, &delta);
  NuVecAdd(&path->bounds_max, &path->bounds_max, &delta);
}

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a65a0
i32 AIPathCheckExtents(AIPATH *path, NUVEC *position) {
  if (position->x < path->bounds_min.x || position->y < path->bounds_min.y ||
      position->z < path->bounds_min.z || position->x > path->bounds_max.x ||
      position->y > path->bounds_max.y || position->z > path->bounds_max.z) {
    return 0;
  }
  return 1;
}

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
typedef struct AIANTINODE {    // size 0x58
  NUVEC position;              // 0x00
  f32 radius;                  // 0x0c
  f32 min_y;                   // 0x10
  f32 min_y_offset;            // 0x14
  f32 max_y;                   // 0x18
  f32 max_y_offset;            // 0x1c
  nuhspecial_s special_handle; // 0x20
  NUVEC special_position;      // 0x2c
  i32 rotation;                // 0x38
  i32 rotation_offset;         // 0x3c
  f32 base_radius;             // 0x40
  f32 base_height;             // 0x44
  u8 enabled;                  // 0x48
  u8 game_flags;               // 0x49
  u8 type;                     // 0x4a
  u8 has_special;              // 0x4b
  u8 unknown_4c_b[0x4];        // 0x4c

  union { // size 0x8

    struct {              // size 0x8
      u8 special_type;    // 0x50
      u8 unknown_51[0x7]; // 0x51
    };

    i64 object_mask; /* the grabber's single-frame node: the objects it keeps
                        away */

    u32 excluded_character_types[2]; /* one bit per object id */
  }; // 0x50
} AIANTINODE;

extern f32 default_path_heighttol;

extern AIANTINODE dynamic_antinodes[64];

struct Slot006a7200 {
  char pad0[8];
  u8 type;
  char pad1[0x50 - 9];
  u32 flags;
  char pad2[0x138 - 0x54];
  f32 a;
  f32 b;
  f32 c;
};

// FUNCTION: LEGOBATMAN 0x006a7200
Slot006a7200 *FUN_006a7200(char *obj, i32 type, f32 a, f32 b, f32 c) {
  if (obj != 0 && type != 0) {
    Slot006a7200 *s = (Slot006a7200 *)(obj + 0x248);
    for (i32 i = 0; i < 16; i++) {
      if ((s->flags & 1) == 0) {
        *(u32 *)(obj + 0x298 + i * 0x144) |= 1;
        s->flags &= ~8;
        s->a = a;
        s->type = (u8)type;
        s->b = b;
        s->c = c;
        return s;
      }
      s = (Slot006a7200 *)((char *)s + 0x144);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006a7410
void AiClear144(void *p) {
  if (p) {
    memset(p, 0, 0x144);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a78a0
AIANTINODE *AIAntinodeCreate(NUVEC *position, f32 radius) {
  i32 index;
  for (index = 0; index < 64; ++index) {
    AIANTINODE *antinode = &dynamic_antinodes[index];
    if (antinode->enabled == 0) {
      memset(antinode, 0, sizeof(*antinode));
      antinode->enabled = 1;
      antinode->game_flags |= 1;
      antinode->position = *position;
      antinode->radius = radius;
      antinode->min_y = antinode->position.y - default_path_heighttol;
      antinode->max_y = antinode->position.y + default_path_heighttol;
      return antinode;
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a7910
AIANTINODE *AIAntinodeCreateSingleFrame(NUVEC *position, f32 radius) {
  i32 index;
  for (index = 0; index < 64; ++index) {
    AIANTINODE *antinode = &dynamic_antinodes[index];
    if (antinode->enabled == 0) {
      memset(antinode, 0, sizeof(*antinode));
      antinode->enabled = 1;
      antinode->game_flags |= 5;
      antinode->position = *position;
      antinode->radius = radius;
      antinode->min_y = antinode->position.y - default_path_heighttol;
      antinode->max_y = antinode->position.y + default_path_heighttol;
      return antinode;
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a7980
void AIAntinodeDestroy(AIANTINODE *antinode) {
  if ((antinode->game_flags & 1) != 0) {
    memset(antinode, 0, sizeof(*antinode));
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a79a0
void AIAntinodeCullSingleFrame(void) {
  i32 index;
  for (index = 0; index < 64; ++index) {
    AIANTINODE *antinode = &dynamic_antinodes[index];
    if (antinode->enabled != 0 && (antinode->game_flags & 4) != 0) {
      memset(antinode, 0, sizeof(*antinode));
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006a79d0
void AIAntinodeMove(AIANTINODE *antinode, NUVEC *position, f32 radius,
                    f32 below, f32 above) {
  if (antinode != NULL) {
    antinode->position = *position;
    antinode->radius = radius;
    antinode->min_y = antinode->position.y - below;
    antinode->max_y = antinode->position.y + above;
  }
}

struct UnkMtx6a8570 {
  f32 m[16];
};
struct UnkPosRot6a8570 {
  f32 x, y, z;
  char pad[0x38 - 0xc];
  i32 rot;
};
void NuMtxSetTranslation(UnkMtx6a8570 *m, UnkPosRot6a8570 *v);
void NuMtxPreRotateY(UnkMtx6a8570 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x006a8570
void UnkBuildPosRotMtx(UnkPosRot6a8570 *o) {
  UnkMtx6a8570 mtx;
  NuMtxSetTranslation(&mtx, o);
  NuMtxPreRotateY(&mtx, o->rot);
}

// FUNCTION: LEGOBATMAN 0x006a9610
static void AISysResetPathSearchConnectionChecks(AIPATH *path) {
  if (path == NULL || path->nodes == NULL || path->node_count == 0)
    return;
  path->search_checksum++;
  if (path->search_checksum == 0)
    path->search_checksum = 1;
  path->search_reset_node++;
  if (path->search_reset_node >= path->node_count)
    path->search_reset_node = 0;
  AIPATHNODE *node = &path->nodes[path->search_reset_node];
  for (i32 i = 0; i < node->connection_count; i++)
    node->connections[i]->last_search_checksum = 0;
}

// Keeps the register-convention static above alive until its real callers
// are matched.
void Unk_InlineUser_006a9610(AIPATH *path) {
  AISysResetPathSearchConnectionChecks(path);
}

struct Unk6a9670Def {
  char pad0[0x14];
  u8 count;
  char pad15[0x88 - 0x15];
  char *entries;
};

struct Unk6a9670Obj {
  char pad0[0x124];
  u16 w124;
  char pad126[0x130 - 0x126];
  u64 mask;
  u16 w138;
  u16 w13a;
  u8 b13c;
  u8 b13d;
  char pad13e[0x158 - 0x13e];
  Unk6a9670Def *def;
  i32 f15c;
  union {
    i32 f160;
    struct {
      u8 b160;
      u8 b161;
    };
  };
  i32 f164;
  i32 f168;
  i32 f16c;
  i32 f170;
  char pad174[0x180 - 0x174];
  i32 f180;
};

// STUB: LEGOBATMAN 0x006a9670
void FUN_006a9670(Unk6a9670Obj *o, Unk6a9670Def *def) {
  i32 i;
  if (o->def == def) {
    return;
  }
  o->f160 = 0;
  o->f15c = 0;
  o->f164 = 0;
  o->f168 = 0;
  o->f16c = 0;
  o->f170 = 0;
  o->def = def;
  o->b161 = 0xff;
  o->w13a = 0;
  o->w124 = 0xffff;
  o->b13c = 0xff;
  o->b13d = 0;
  o->f180 = 0;
  if (def != NULL) {
    for (i = 0; i < def->count; i++) {
      if ((*(u64 *)(def->entries + i * 0x28 + 0x18) & o->mask) != 0) {
        o->w13a |= (u16)((u64)1 << i);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006a9ac0
AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name) {
  if (sys != NULL) {
    for (i32 i = 0; i < sys->locator_count; ++i) {
      if (NuStrICmp(sys->locators[i].name, name) == 0)
        return &sys->locators[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a9b20
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name) {
  if (system != NULL) {
    for (i32 index = 0; index < system->locator_set_count; ++index) {
      if (NuStrICmp(system->locator_sets[index].name, name) == 0)
        return &system->locator_sets[index];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a9b90
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name) {
  if (sys != NULL) {
    for (i32 i = 0; i < sys->area_count; ++i) {
      AIAREA_s *area = &sys->areas[i];
      if (NuStrICmp(name, area->name) == 0)
        return area;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a9bf0
AIPATH_s *AISysFindPath(AISYS_s *sys, char *name) {
  if (sys != NULL && sys->path_sys != NULL) {
    for (i32 i = 0; i < sys->path_sys->path_count; ++i) {
      if (NuStrICmp(sys->path_sys->paths[i]->name, name) == 0)
        return sys->path_sys->paths[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006a9c50
AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name) {
  if (path != NULL || (system != NULL && system->path_sys != NULL &&
                       system->path_sys->path_count != 0 &&
                       (path = system->path_sys->active_path) != NULL)) {
    for (i32 index = 0; index < path->node_count; ++index) {
      if (path->nodes[index].name != NULL &&
          NuStrICmp(path->nodes[index].name, name) == 0)
        return &path->nodes[index];
    }
  }
  return NULL;
}

// 0x006a10a0 is a lone `ret` (debug report compiled out).
static void AIDebugUnk006a10a0(...) {}

struct AIPATHCNXTYPE_s {
  u32 connection_flag;   // 0x00
  void *context;         // 0x04
  char name[0x40];       // 0x08
  char short_name[0x20]; // 0x48
  u32 flags;             // 0x68
};

// GLOBAL: LEGOBATMAN 0x00ad4548
static AIPATHCNXTYPE_s aipathcnxtypes[32];

// GLOBAL: LEGOBATMAN 0x00ad52c8
static i32 naipathcnxtypes;

// FUNCTION: LEGOBATMAN 0x006a5fe0
void AISysClearAllPathCnxTypes(void) {
  naipathcnxtypes = 0;
  memset(aipathcnxtypes, 0, sizeof(aipathcnxtypes));
}

// STUB: LEGOBATMAN 0x006a6000
// VC8 drops calls to an empty static unless some call in the TU passes it a
// pointer argument (see NuMtlSetCurrentRenderPlane); needs that caller first.
void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag,
                              void *context, u32 flags) {
  if (name == NULL || strlen(name) >= 0x40 || connection_flag == 0 ||
      naipathcnxtypes >= 32) {
    AIDebugUnk006a10a0();
    return;
  }
  for (i32 i = 0; i < naipathcnxtypes; i++) {
    if (aipathcnxtypes[i].connection_flag & connection_flag)
      AIDebugUnk006a10a0();
  }
  AIPATHCNXTYPE_s *type = &aipathcnxtypes[naipathcnxtypes++];
  strcpy(type->name, name);
  strcpy(type->short_name, short_name);
  type->connection_flag = connection_flag;
  type->context = context;
  type->flags = flags;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_aistate_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_aistate_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_aistate_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_4_aistate_unk(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_006a1180(f32 a) { return NuASin(a); }

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_006a13c0(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_006a1450(f32 *v) {
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_006a1420(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMinInline(v, v + 4, v + 8);
  NuVecMaxInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006a1130(f32 *v, i32 i) {
  v[1] = (f32)NuAngSubInline(i, (i32)v[0]);
}

// GLOBAL: LEGOBATMAN 0x00ad4524
extern i32 g_scriptErrorLevel;

// FUNCTION: LEGOBATMAN 0x006a17e0
extern "C" void SetScriptErrorLevel(u32 level) {
  if (level <= 2u) {
    *(u32 *)0xad4524 = level;
  }
}

struct APIOBJECT_cbr {
  char pad0[0xac];
  f32 collision_radius;
};
#define APIOBJECT APIOBJECT_cbr
extern f32 AIPathConnectionMargin;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuLineLineIntersect(NUVEC *pnt0, NUVEC *v0, NUVEC *pnt1, NUVEC *v1, f32 *s,
                        f32 *t);
i32 NuAngAdd(i32 a, i32 b);
i32 NuAngSub(i32 a, i32 b);
#define PCPathArcSine NuASin

// FUNCTION: LEGOBATMAN 0x006a9cd0
void *AIPAthFindPathCnx(AISYS_s *system, AIPATH_s *path, char *from_name,
                        char *to_name, i32 *direction) {
  AIPATHNODE_s *from;
  AIPATHNODE_s *to;
  i32 to_index;
  i32 index;
  if (path == NULL) {
    if (system == NULL || system->path_sys == NULL ||
        system->path_sys->path_count == 0)
      return NULL;
    path = system->path_sys->active_path;
  }
  if (path != NULL) {
    from = AIPathFindNode(system, path, from_name);
    to = AIPathFindNode(system, path, to_name);
    if (from == NULL || to == NULL || from == to)
      return NULL;
    to_index = to - path->nodes;
    for (index = 0; index < from->connection_count; ++index) {
      if (from->connections[index]->idx0 == to_index) {
        *direction = 1;
        return from->connections[index];
      }
      if (from->connections[index]->idx1 == to_index) {
        *direction = 0;
        return from->connections[index];
      }
    }
  }
  return NULL;
}

struct AIRoutePathView {
  char pad0[0x14];
  u8 route_count;
};
struct AIRoutePacketView {
  char pad0[0x13a];
  u16 available_routes;
  u8 current_route;
  u8 next_route;
  char pad13e[0x158 - 0x13e];
  struct {
    AIRoutePathView *path;
    AIPATHCNX *connection;
  } path_info;
};

// FUNCTION: LEGOBATMAN 0x006aa760
void AISysFindRoute(AIRoutePacketView *packet) {
  u8 route_count = packet->path_info.path->route_count;
  i32 start_route;
  i32 route;

  if (route_count == 0 || packet->path_info.connection == NULL) {
    return;
  }
  if ((u16)(packet->path_info.connection->route_mask &
            packet->available_routes) == 0) {
    return;
  }

  start_route = packet->next_route;
  if (start_route < 0 || start_route >= route_count) {
    start_route = 0;
  }
  route = start_route;
  do {
    if ((((u64)1 << route) & (u16)(packet->path_info.connection->route_mask &
                                   packet->available_routes)) != 0) {
      packet->current_route = (u8)route;
      packet->next_route = (u8)(route + 1);
      return;
    }
    ++route;
    if (route >= route_count) {
      route = 0;
    }
  } while (route != start_route);
}

// STUB: LEGOBATMAN 0x006ab0f0
u32 CalculateRightIntersection(APIOBJECT *object, AIPATHCNX *first_connection,
                               AIPATHCNX *second_connection, i32 first_angle,
                               i32 second_angle, AIPATHNODE *before,
                               AIPATHNODE *shared, AIPATHNODE *after,
                               NUVEC *result) {
  f32 before_radius;
  f32 shared_radius;
  f32 after_radius;
  NUVEC first_start;
  NUVEC first_end;
  i32 angle;
  NUVEC second_start;
  NUVEC second_end;
  NUVEC first_origin;
  NUVEC first_direction;
  NUVEC second_origin;
  NUVEC second_direction;
  f32 first_parameter;
  f32 second_parameter;

  before_radius =
      before->radius - (object->collision_radius + AIPathConnectionMargin);
  if (before_radius < 0.0f) {
    before_radius = 0.0f;
  }
  shared_radius =
      shared->radius - (object->collision_radius + AIPathConnectionMargin);
  if (shared_radius < 0.0f) {
    shared_radius = 0.0f;
  }
  after_radius =
      after->radius - (object->collision_radius + AIPathConnectionMargin);
  if (after_radius < 0.0f) {
    after_radius = 0.0f;
  }
  first_start.x = before_radius;
  first_start.y = 0.0f;
  first_start.z = 0.0f;
  first_end.x = before_radius;
  first_end.y = 0.0f;
  first_end.z = first_connection->horizontal_distance;
  angle = PCPathArcSine((shared_radius - before_radius) /
                        first_connection->horizontal_distance);
  angle = NuAngAdd(first_angle, angle);
  NuVecRotateY(&first_start, &first_start, angle);
  NuVecRotateY(&first_end, &first_end, angle);
  NuVecAdd(&first_start, &first_start, &before->position);
  NuVecAdd(&first_end, &first_end, &before->position);

  second_start.x = -after_radius;
  second_start.y = 0.0f;
  second_start.z = 0.0f;
  second_end.x = -after_radius;
  second_end.y = 0.0f;
  second_end.z = second_connection->horizontal_distance;
  angle = PCPathArcSine((shared_radius - after_radius) /
                        second_connection->horizontal_distance);
  angle = NuAngSub(second_angle, angle);
  NuVecRotateY(&second_start, &second_start, angle);
  NuVecRotateY(&second_end, &second_end, angle);
  NuVecAdd(&second_start, &second_start, &after->position);
  NuVecAdd(&second_end, &second_end, &after->position);

  first_origin = first_start;

  NuVecSub(&first_direction, &first_end, &first_origin);
  second_origin = second_start;

  NuVecSub(&second_direction, &second_end, &second_origin);

  if (NuLineLineIntersect(&first_origin, &first_direction, &second_origin,
                          &second_direction, &first_parameter,
                          &second_parameter) != 0 &&
      first_parameter >= 0.0f && second_parameter >= 0.0f &&
      first_parameter <= 1.0f && second_parameter <= 1.0f) {
    first_origin.y = shared->position.y * first_parameter +
                     before->position.y * (1.0f - first_parameter);
    NuVecScale(&first_direction, &first_direction, first_parameter);
    NuVecAdd(result, &first_origin, &first_direction);
    return 1;
  }
  return 0;
}
