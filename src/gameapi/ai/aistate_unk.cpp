// gameapi/ai/aistate_unk.cpp: placed by tools/new.py; file name unproven.
// from saga gameapi/ai/aisys/aistate.cpp

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../gameapi_types.h"
#include "ai_types.h"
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
  f32 sq = d.x * d.x + d.y * d.y + d.z * d.z;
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

// 0x006a10a0 is a lone `ret` (debug report compiled out). Static and empty:
// calls vanish until one passes a pointer, then stay.
static void AIDebugUnk006a10a0(...) {}

// FUNCTION: LEGOBATMAN 0x006a17f0
static void *FUN_006a17f0(u32 *buf, u32 *buf_end, u32 size) {
  void *ret = NULL;
  if (buf != NULL && buf_end != NULL) {
    if (*buf + size < *buf_end) {
      ret = (void *)((*buf + 15) & ~15u);
      *buf = ((*buf + 15) & ~15u) + size;
      memset(ret, 0, size);
    }
  }
  return ret;
}

// Keeps the register-convention static above alive: its real callers are in
// other files.
void *Unk_InlineUser_006a17f0(u32 *buf, u32 *buf_end, u32 size) {
  AIDebugUnk006a10a0(buf);
  return FUN_006a17f0(buf, buf_end, size);
}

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

static f32 (*g_ad692c)(struct APIOBJECT *);

// FUNCTION: LEGOBATMAN 0x006a61d0
void FUN_006a61d0(void *v) { g_ad692c = (f32 (*)(struct APIOBJECT *))v; }

static void (*g_ad6940)(struct AISYS_s *, nuhspecial_s *);

// FUNCTION: LEGOBATMAN 0x006a61e0
void FUN_006a61e0(void *v) {
  g_ad6940 = (void (*)(struct AISYS_s *, nuhspecial_s *))v;
}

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

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h, grown to LB1's size
typedef struct AIPATHCNX {         // size 0x28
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
  u32 unknown_24;                  // 0x24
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

// LB1 packet: saga-pc's AIPACKET with every AIPATHINFO 4 bytes larger, so the
// fields after 0x158 sit +4 and after 0x1cc +8.
#define AIPACKET_NO_ROUTE 0xff
#define AIPACKET_RIGHT_DIVERSION 0x20
#define AIPACKET_LEFT_DIVERSION 0x40
struct AIPathInfoW {
  struct AIPATH *path;          // 0x00
  struct AIPATHCNX *connection; // 0x04
  u8 direction;                 // 0x08
  u8 path_index;                // 0x09
  u16 game_flags;               // 0x0a
  u16 next_check;               // 0x0c
  union {
    u16 flags_word; // 0x0e
    struct {
      u16 on_path : 1;
      u16 was_on_path : 1;
      u16 route_checked : 1;
      u16 narrow_path : 1;
    };
  };
  f32 distance; // 0x10
  f32 width;    // 0x14
  u32 unk18;
};
struct AIPACKET {
  u8 pad0[0x84];
  AIPathInfoW script_destination_path_info; // 0x84
  u8 pada0[0xd0 - 0xa0];
  struct APIOBJECT *owner; // 0xd0
  u8 padd4[0xf4 - 0xd4];
  struct APIOBJECT *dont_avoid_character; // 0xf4
  u8 padf8[0x104 - 0xf8];
  NUVEC movement_destination; // 0x104
  u8 pad110[4];
  NUVEC movement_position; // 0x114
  f32 mover_height;        // 0x120
  i16 inside_path_node;    // 0x124
  u8 pad126[0x130 - 0x126];
  u32 route_mask_low;   // 0x130
  u32 route_mask_high;  // 0x134
  u8 creature_index;    // 0x138
  u8 path_update_flag;  // 0x139
  u16 available_routes; // 0x13a
  u8 current_route;     // 0x13c
  u8 next_route;        // 0x13d
  u8 pad13e[0x144 - 0x13e];
  struct AIGROUP *group; // 0x144
  u8 group_member_index; // 0x148
  u8 group_column;       // 0x149
  u8 group_row;          // 0x14a
  u8 pad14b[0x158 - 0x14b];
  AIPathInfoW path_info;      // 0x158
  NUVEC last_path_position;   // 0x174
  AIPATHNODE *goal_path_node; // 0x180
  u8 pad184[0x190 - 0x184];
  f32 antinode_timer;                        // 0x190
  AIPATHCNX *intersection_connection;        // 0x194
  AIPATHCNX *intersection_target_connection; // 0x198
  NUVEC right_diversion;                     // 0x19c
  NUVEC left_diversion;                      // 0x1a8
  u8 pad1b4[0x1f0 - 0x1b4];
  union {
    u32 flags; // 0x1f0
    struct {
      u32 : 15;
      u32 antinode_clockwise : 1; // 0x8000
    };
  };
  u8 pad1f4[0x1fc - 0x1f4];
  u32 capabilities; // 0x1fc
};

struct APIOBJECT {
  void *owner;  // 0x00
  AIPACKET *ai; // 0x04
  u8 pad8[0x5c - 8];
  NUVEC position; // 0x5c
  u8 pad68[0xac - 0x68];
  f32 collision_radius; // 0xac
  u8 padb0[0x17c - 0xb0];
  f32 collision_min_y; // 0x17c
  u8 pad180[0x188 - 0x180];
  f32 collision_max_y; // 0x188
  u8 pad18c[0x1d8 - 0x18c];
  f32 respawn_timer; // 0x1d8
  u8 pad1dc[0x1f8 - 0x1dc];
  u32 motion_flags; // 0x1f8
  u32 flags_low;    // 0x1fc
  u8 pad200[0x20c - 0x200];
  nuhspecial_s collision_special; // 0x20c
  u8 pad218[0x257 - 0x218];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259
  u8 pad25a[0x25e - 0x25a];
  u16 collision_priority;          // 0x25e
  u16 resolved_collision_priority; // 0x260
  u8 pad262[2];
  struct APIOBJECT *collision_link; // 0x264
};

struct AIROW {
  AIPathInfoW path_info;             // 0x00
  NUVEC position;                    // 0x1c
  i32 rotation;                      // 0x28
  struct AIPATHCNX *next_connection; // 0x2c
  u8 next_direction;                 // 0x30
  u8 is_alive;                       // 0x31
  u8 pad32[2];
  union {
    u32 flags; // 0x34
    struct {
      u32 is_clockwise : 1;
      u32 is_turning : 1;
    };
  };
};

typedef struct AIGROUP {
  struct APIOBJECT *leader; // 0x000
  i16 rotation_speed;       // 0x004
  u8 row_count;             // 0x006
  u8 member_count;          // 0x007
  u8 count_across;          // 0x008
  u8 pad09[3];
  struct APIOBJECT *members[16]; // 0x00c
  i32 member_is_alive;           // 0x04c
  union {
    u32 flags; // 0x050
    struct {
      u32 flags_bits_0_1 : 2;
      u32 is_reversed : 1;
      u32 flags_bit_3 : 1;
      u32 is_row_turning : 1;
    };
  };
  AIROW rows[4]; // 0x054
  f32 radius;    // 0x134
  f32 x_spacing; // 0x138
  f32 z_spacing; // 0x13c
  f32 max_speed; // 0x140
} AIGROUP;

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

struct AIPATHSPECIALROUTE { // size 0x8
  u8 path_count;            // 0x0
  u8 pad01[3];
  AIPATH **paths; // 0x4
};

struct AIPATHSYSW {                   // size 0x10
  u8 path_count;                      // 0x0
  u8 pad01;                           // 0x1
  u16 special_route_count;            // 0x2
  AIPATH **paths;                     // 0x4
  AIPATH *active_path;                // 0x8
  AIPATHSPECIALROUTE *special_routes; // 0xc
};

extern "C" {
i32 EdFileReadInt(void);
char EdFileReadChar(void);
u8 EdFileReadUnsignedChar(void);
i16 EdFileReadShort(void);
f32 EdFileReadFloat(void);
void EdFileRead(void *buffer, i32 length);
void EdFileMovePointer(i32 length);
}

struct nugscn_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

// GLOBAL: LEGOBATMAN 0x0099e278
extern i32 Unk_99e278;
// GLOBAL: LEGOBATMAN 0x0099e280
extern f32 Unk_99e280;
// GLOBAL: LEGOBATMAN 0x00ad68f0
extern u8 (*Unk_ad68f0)(char *name);

// STUB: LEGOBATMAN 0x006a6620
static AIPATHSYSW *AISysLoadPaths(u32 *cursor, i32 version, nugscn_s *scene,
                                  u32 *end) {
  AIPATHSYSW *system = NULL;
  i32 count = EdFileReadInt();
  i32 path_index;
  i32 index;
  i32 route_index;
  i32 row;
  i32 length;
  i32 character_count;
  char special_name[256];
  if (count != 0) {
    system = (AIPATHSYSW *)AISysBufferAlloc(cursor, end, sizeof(*system));
    if (system != NULL) {
      system->path_count = (u8)count;
      system->paths = (AIPATH **)AISysBufferAlloc(
          cursor, end, system->path_count * sizeof(AIPATH *));
      for (path_index = 0; path_index < system->path_count; ++path_index) {
        AIPATH *path;
        system->paths[path_index] =
            (AIPATH *)AISysBufferAlloc(cursor, end, sizeof(AIPATH));
        path = system->paths[path_index];
        EdFileRead(path->name, 16);
        path->node_count = (u8)EdFileReadChar();
        path->flags = (u8)EdFileReadChar();
        path->index = (u8)path_index;
        if (version == 1) {
          path->connection_count = EdFileReadChar();
        } else {
          path->connection_count = EdFileReadShort();
        }
        if (path->connection_count != 0) {
          path->connections = (AIPATHCNX *)AISysBufferAlloc(
              cursor, end, path->connection_count * sizeof(AIPATHCNX));
          for (index = 0; index < path->connection_count; ++index) {
            AIPATHCNX *connection = &path->connections[index];
            connection->node_indices[0] = (u8)EdFileReadChar();
            connection->node_indices[1] = (u8)EdFileReadChar();
            if (version > 11) {
              connection->traversal_flags[0] = EdFileReadInt();
              connection->traversal_flags[1] = EdFileReadInt();
            } else if (version > 8) {
              connection->traversal_flags[0] = EdFileReadShort();
              connection->traversal_flags[1] = EdFileReadShort();
            } else {
              connection->traversal_flags[0] = EdFileReadChar();
              connection->traversal_flags[1] = EdFileReadChar();
            }
            connection->original_traversal_flags[0] =
                connection->traversal_flags[0];
            connection->original_traversal_flags[1] =
                connection->traversal_flags[1];
            connection->rotation = EdFileReadShort();
            connection->route_mask = (u16)EdFileReadShort();
            connection->distance = EdFileReadFloat();
            connection->horizontal_distance = EdFileReadFloat();
            if (connection->horizontal_distance == 0.0f) {
              connection->horizontal_distance = 0.00001f;
            }
          }
        }
        if (version == 1) {
          EdFileReadChar();
        }
        if (path->node_count != 0) {
          path->nodes = (AIPATHNODE *)AISysBufferAlloc(
              cursor, end, path->node_count * sizeof(AIPATHNODE));
          for (index = 0; index < path->node_count; ++index) {
            AIPATHNODE *node = &path->nodes[index];
            length = EdFileReadInt();
            if (length != 0) {
              node->name = (char *)AISysBufferAlloc(cursor, end, length + 1);
              EdFileRead(node->name, length);
            }
            node->position.x = EdFileReadFloat();
            node->position.y = EdFileReadFloat();
            node->position.z = EdFileReadFloat();
            node->radius = EdFileReadFloat();
            node->radius_squared = node->radius * node->radius;
            if (version > 7) {
              node->min_height = EdFileReadFloat();
              node->max_height = EdFileReadFloat();
            } else {
              node->min_height = node->position.y - Unk_99e280;
              node->max_height = node->position.y + Unk_99e280;
            }
            node->min_height_offset = node->min_height - node->position.y;
            node->max_height_offset = node->max_height - node->position.y;
            node->connection_count = (u8)EdFileReadChar();
            node->flags = (u8)EdFileReadChar();
            EdFileReadChar();
            node->runtime_flags = (u8)EdFileReadChar() & 0xf9;
            node->path_flags = EdFileReadShort();
            if (version >= 19) {
              node->special_route_index = (u8)EdFileReadChar();
            } else {
              EdFileReadChar();
              node->special_route_index = 0xff;
            }
            length = EdFileReadChar();
            if (length != 0) {
              EdFileRead(special_name, length);
              node->has_special =
                  (u8)(NuSpecialFind(scene, &node->special_handle, special_name,
                                     1) != 0);
              node->special_position.x = EdFileReadFloat();
              node->special_position.y = EdFileReadFloat();
              node->special_position.z = EdFileReadFloat();
            }
            if (path->connections != NULL && node->connection_count != 0) {
              node->connections = (AIPATHCNX **)AISysBufferAlloc(
                  cursor, end, node->connection_count * sizeof(AIPATHCNX *));
              for (row = 0; row < node->connection_count; ++row) {
                node->connections[row] = &path->connections[EdFileReadShort()];
              }
              if ((node->connection_count & 1) != 0) {
                EdFileReadShort();
              }
            }
            if (version >= 5) {
              node->route_membership_mask = (u16)EdFileReadShort();
              node->route_boundary_mask = (u16)EdFileReadShort();
            }
            node->distance_cache_nodes[0] = 0xff;
            node->distance_cache_nodes[1] = 0xff;
          }
          AIPathCalcExtents(path);
        }
        if (Unk_99e278 < 2) {
          path->route_matrix = (u8 **)AISysBufferAlloc(
              cursor, end, path->node_count * sizeof(u8 *));
        }
        for (index = 0; index < path->node_count; ++index) {
          if (Unk_99e278 > 1) {
            EdFileMovePointer(path->node_count);
          } else {
            path->route_matrix[index] =
                (u8 *)AISysBufferAlloc(cursor, end, path->node_count);
            EdFileRead(path->route_matrix[index], path->node_count);
          }
        }
        if (version >= 5) {
          path->route_count = (u8)EdFileReadChar();
          if (path->route_count != 0) {
            path->routes = (AIPATHROUTE *)AISysBufferAlloc(
                cursor, end, path->route_count * sizeof(AIPATHROUTE));
            for (route_index = 0; route_index < path->route_count;
                 ++route_index) {
              AIPATHROUTE *route = &path->routes[route_index];
              length = EdFileReadChar();
              if (length != 0) {
                route->name = (char *)AISysBufferAlloc(cursor, end, length);
                EdFileRead(route->name, length);
                route->route_count = (u8)EdFileReadChar();
                route->exit_node_count = (u8)EdFileReadChar();
                EdFileReadChar();
                EdFileReadChar();
                if (path->node_count != 0 && route->route_count != 0) {
                  route->node_routes =
                      (u8 *)AISysBufferAlloc(cursor, end, path->node_count);
                  EdFileRead(route->node_routes, path->node_count);
                  route->node_directions =
                      (u8 *)AISysBufferAlloc(cursor, end, route->route_count);
                  EdFileRead(route->node_directions, route->route_count);
                  route->route_nodes = (u8 **)AISysBufferAlloc(
                      cursor, end, route->route_count * sizeof(u8 *));
                  for (row = 0; row < route->route_count; ++row) {
                    route->route_nodes[row] =
                        (u8 *)AISysBufferAlloc(cursor, end, route->route_count);
                    EdFileRead(route->route_nodes[row], route->route_count);
                  }
                  if (route->exit_node_count != 0) {
                    route->exit_nodes = (u8 *)AISysBufferAlloc(
                        cursor, end, route->exit_node_count);
                    EdFileRead(route->exit_nodes, route->exit_node_count);
                  }
                }
              }
              character_count = EdFileReadChar();
              for (row = 0; row < character_count; ++row) {
                length = EdFileReadChar();
                EdFileRead(special_name, length);
                if (Unk_ad68f0 != NULL) {
                  i32 type = Unk_ad68f0(special_name);
                  if (type >= 0) {
                    if (type < 64) {
                      *(u64 *)&route->character_mask[0] |= (u64)1 << type;
                      *(u64 *)&route->character_mask[2] |= (u64)1 << type;
                    } else {
                      *(u64 *)&route->character_mask[0] = 0xffffffffffffffff;
                      *(u64 *)&route->character_mask[2] |= 0x8000000000000000;
                    }
                  }
                }
              }
            }
          }
        }
        if (version >= 19) {
          path->special_route_count = (u8)EdFileReadChar();
          if (path->special_route_count != 0) {
            AIPATHNODELINK *link;
            path->special_routes = (AIPATHNODELINK *)AISysBufferAlloc(
                cursor, end,
                path->special_route_count * sizeof(AIPATHNODELINK));
            link = path->special_routes;
            for (index = 0; index < path->special_route_count;
                 ++index, ++link) {
              link->node_index = EdFileReadUnsignedChar();
              link->special_route_index = EdFileReadShort();
            }
          }
        }
      }
      if (version >= 19) {
        system->special_route_count = (u16)EdFileReadShort();
        if (system->special_route_count != 0) {
          AIPATHSPECIALROUTE *route;
          system->special_routes = (AIPATHSPECIALROUTE *)AISysBufferAlloc(
              cursor, end,
              system->special_route_count * sizeof(AIPATHSPECIALROUTE));
          route = system->special_routes;
          for (index = 0; index < system->special_route_count;
               ++index, ++route) {
            route->path_count = (u8)EdFileReadChar();
            if (route->path_count != 0) {
              route->paths = (AIPATH **)AISysBufferAlloc(
                  cursor, end, route->path_count * sizeof(AIPATH *));
              for (row = 0; row < route->path_count; ++row) {
                i32 path_index = EdFileReadChar();
                route->paths[row] = system->paths[path_index];
              }
            }
          }
        }
      }
    }
  }
  return system;
}

// Keeps the register-convention static above alive: its real caller
// (0x6b5000, AISysLoadEx) is in another file.
AIPATHSYSW *Unk_InlineUser_006a6620(u32 *cursor, i32 version, nugscn_s *scene,
                                    u32 *end) {
  return AISysLoadPaths(cursor, version, scene, end);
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

// FUNCTION: LEGOBATMAN 0x006a7270
void AddToAIGroup(AIGROUP *group, APIOBJECT *object) {
  i32 row_count;
  if (group == NULL || object == NULL || group->member_count >= 16) {
    return;
  }
  row_count =
      (i32)(NuFdiv((f32)(group->member_count + 1), (f32)group->count_across));
  if ((group->member_count + 1) % group->count_across != 0) {
    ++row_count;
  }
  if (row_count > 4) {
    return;
  }
  if (group->member_count == 0) {
    group->leader = object;
    if (group->x_spacing > 0.0f) {
      group->radius = ((f32)group->count_across - 1.0) * group->x_spacing * 0.5;
      group->rotation_speed =
          (i32)(10430.378350470453f *
                NuFdiv(group->max_speed, (f32)(group->radius * 60.0)));
    } else {
      group->radius = 0.0f;
      group->rotation_speed = 100;
    }
  }
  group->row_count = (u8)(row_count);
  object->ai->group = group;
  object->ai->group_member_index = group->member_count;
  object->ai->group_row = (i32)(NuFdiv((f32)((i32)(group->member_count)),
                                       (f32)((i32)(group->count_across))));
  object->ai->group_column = group->member_count % group->count_across;
  group->members[group->member_count] = object;
  ++group->member_count;
}

// FUNCTION: LEGOBATMAN 0x006a7410
void AiClear144(void *p) {
  if (p) {
    memset(p, 0, 0x144);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
#define AIGROUP_IN_USE 0x1
#define AIGROUP_ALL_DEAD 0x2

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
i32 NuAtan2D(f32 dx, f32 dy);
f32 NuAtan2(f32 x, f32 y);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
i32 NuAngAdd(i32 a, i32 b);

struct AILOCATORV {
  char name[0x10];       // 0x00
  NUVEC position;        // 0x10
  i32 rotation;          // 0x1c
  AIPathInfoW path_info; // 0x20
  i32 rotation_offset;   // 0x3c
  u8 pad40[4];
};

struct AISYSV {
  u8 pad000[0x230];
  i32 locator_count;    // 0x230
  AILOCATORV *locators; // 0x234
  u8 pad238[0x248 - 0x238];
  AIGROUP groups[16];    // 0x248
  i32 antinode_count;    // 0x1688
  AIANTINODE *antinodes; // 0x168c
  u8 pad1690[0x1698 - 0x1690];
  APIOBJECT *player_1; // 0x1698
  APIOBJECT *player_2; // 0x169c
};

// STUB: LEGOBATMAN 0x006a7440
void FUN_006a7440(AISYSV *system, APIOBJECT *player_1, APIOBJECT *player_2) {
  i32 index;
  i32 locator_index;
  i32 group_index;
  AILOCATORV *locator;
  NUVEC forward = {0.0f, 0.0f, 1.0f};
  NUVEC rotated;
  if (system != NULL) {
    system->player_1 = player_1;
    system->player_2 = player_2;
    for (index = 0; index < system->antinode_count + 64; ++index) {
      AIANTINODE *antinode;
      if (index < system->antinode_count) {
        antinode = &system->antinodes[index];
      } else {
        antinode = &dynamic_antinodes[index - system->antinode_count];
      }
      numtx_s *draw_matrix;
      if (antinode->has_special == 0) {
        continue;
      }
      if (g_ad6940 != NULL &&
          NuSpecialGetVisibilityFn(&antinode->special_handle) == 0) {
        g_ad6940((AISYS_s *)system, &antinode->special_handle);
      }
      if (NuSpecialGetVisibilityFn(&antinode->special_handle) == 0) {
        continue;
      }
      draw_matrix = NuSpecialGetDrawMtx(&antinode->special_handle);
      NuVecMtxTransform(&antinode->position, &antinode->special_position,
                        draw_matrix);
      antinode->min_y = antinode->min_y_offset + antinode->position.y;
      antinode->max_y = antinode->max_y_offset + antinode->position.y;
      if (antinode->type != 0) {
        NuVecMtxRotate(&rotated, &forward, draw_matrix);
        antinode->rotation = NuAtan2D(rotated.x, rotated.z);
        antinode->rotation =
            NuAngAdd(antinode->rotation, antinode->rotation_offset);
      }
    }
    locator = system->locators;
    for (locator_index = 0; locator_index < system->locator_count;
         ++locator_index, ++locator) {
      AIPATH *path = locator->path_info.path;
      AIPATHCNX *connection = locator->path_info.connection;
      if (path != NULL &&
          ((path->nodes[connection->node_indices[0]].runtime_flags & 0x02) !=
               0 ||
           (path->nodes[connection->node_indices[1]].runtime_flags & 0x02) !=
               0)) {
        AIPATHNODE *nodes = path->nodes;
        AIPATHNODE *end = &nodes[connection->node_indices[1]];
        NUVEC *start_position = &nodes[connection->node_indices[0]].position;
        NUVEC delta;
        NUVEC direction;
        NUVEC offset;
        f32 radius;
        f32 direction_x;
        i32 path_angle;
        NuVecSub(&delta, &end->position, start_position);
        NuVecNorm(&direction, &delta);
        if (locator->path_info.distance > 1.0f) {
          radius = end->radius;
        } else if (locator->path_info.distance < 0.0f) {
          radius = nodes[connection->node_indices[0]].radius;
        } else {
          radius = (1.0f - locator->path_info.distance) *
                       nodes[connection->node_indices[0]].radius +
                   end->radius * locator->path_info.distance;
        }
        direction_x = direction.x;
        direction.x = direction.z * radius;
        direction.z = -direction_x * radius;
        locator->position = *start_position;
        NuVecScale(&offset, &delta, locator->path_info.distance);
        NuVecAdd(&locator->position, &locator->position, &offset);
        NuVecScale(&offset, &direction, locator->path_info.width);
        NuVecAdd(&locator->position, &locator->position, &offset);
        path_angle = (i32)(NuAtan2(delta.x, delta.z) * 10430.378350470453);
        locator->rotation = NuAngAdd(path_angle, locator->rotation_offset);
      }
    }
    for (group_index = 0; group_index < 16; ++group_index) {
      AIGROUP *group = &system->groups[group_index];
      if ((group->flags & AIGROUP_IN_USE) != 0) {
        if (group->member_is_alive != 0) {
          group->flags &= ~AIGROUP_ALL_DEAD;
        } else {
          group->flags |= AIGROUP_ALL_DEAD;
        }
      }
    }
  }
}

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

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAngSub(i32 a, i32 b);
extern "C" int __cdecl abs(int n);
#pragma intrinsic(abs)

static f32 SafeDivide6a7c50(f32 numerator, f32 denominator) {
  if (numerator == 0.0f || denominator == 0.0f) {
    return 0.0f;
  }
  return numerator / denominator;
}

// GLOBAL: LEGOBATMAN 0x0099e29c
extern f32 Unk_99e29c;
// GLOBAL: LEGOBATMAN 0x0099e2a0
extern f32 Unk_99e2a0;

// FUNCTION: LEGOBATMAN 0x006a7c50
void FUN_006a7c50(APIOBJECT *object, AIANTINODE *antinode, NUVEC *difference,
                  f32 radius) {
  f32 distance_squared;
  f32 aspect;
  NUVEC local_position;
  NUVEC boundary;
  i32 angle;
  NUVEC local_object;
  NUVEC object_boundary;
  NUVEC local_destination;
  i32 object_angle;
  i32 turn;
  NUVEC gradient;
  i32 absolute_turn;
  f32 scale;
  f32 outer_distance;
  distance_squared =
      (difference->x * difference->x) + (difference->z * difference->z);
  if (distance_squared < radius * radius) {
    aspect = SafeDivide6a7c50(antinode->base_height, antinode->base_radius);
    difference->y = 0.0f;
    NuVecRotateY(&local_position, difference, -antinode->rotation);
    angle = NuAtan2D(aspect * local_position.x, local_position.z);
    boundary.x = NuSinApprox(angle) * antinode->base_radius;
    boundary.y = 0.0f;
    boundary.z = NuCosApprox(angle) * antinode->base_height;
    NuVecNorm(difference, &boundary);
    NuVecScale(difference, difference, object->ai->mover_height);
    NuVecAdd(&boundary, &boundary, difference);
    outer_distance = boundary.x * boundary.x + boundary.z * boundary.z;
    if (distance_squared < outer_distance) {
      object->flags_low |= 0x40000;
      if ((antinode->game_flags & 8) == 0) {
        difference->x = object->position.x - antinode->position.x;
        difference->y = 0.0f;
        difference->z = object->position.z - antinode->position.z;
        NuVecRotateY(&local_object, difference, -antinode->rotation);
        object_angle = NuAtan2D(aspect * local_object.x, local_object.z);
        object_boundary.x = NuSinApprox(object_angle) * antinode->base_radius;
        object_boundary.y = 0.0f;
        object_boundary.z = NuCosApprox(object_angle) * antinode->base_height;
        NuVecNorm(difference, &object_boundary);
        NuVecScale(difference, difference, object->ai->mover_height);
        NuVecAdd(&object_boundary, &object_boundary, difference);
        difference->x =
            object->ai->movement_destination.x - antinode->position.x;
        difference->y = 0.0f;
        difference->z =
            object->ai->movement_destination.z - antinode->position.z;
        NuVecRotateY(&local_destination, difference, -antinode->rotation);
        turn = NuAtan2D(aspect * local_destination.x, local_destination.z);
        turn = NuAngSub(turn, object_angle);
        if (object->ai->antinode_timer > 0.0f) {
          if (((!object->ai->path_info.on_path &&
                object->ai->path_info.was_on_path) ||
               object->respawn_timer > 1.0f) &&
              object->ai->antinode_timer < Unk_99e29c) {
            object->ai->antinode_clockwise = !object->ai->antinode_clockwise;
            object->ai->antinode_timer = Unk_99e29c + Unk_99e2a0;
          }
          if (object->ai->antinode_clockwise) {
            if (turn < 0) {
              turn += 0x10000;
            }
          } else if (turn > 0) {
            turn -= 0x10000;
          }
        } else if (turn > 0) {
          object->ai->antinode_clockwise = 1;
        } else {
          object->ai->antinode_clockwise = 0;
        }
        if ((antinode->game_flags & 2) == 0 &&
            object->ai->antinode_timer < Unk_99e29c) {
          object->ai->antinode_timer = Unk_99e29c;
        }
        gradient.x = NuCosApprox(object_angle) * antinode->base_radius;
        gradient.z = -NuSinApprox(object_angle) * antinode->base_height;
        if (turn < 0) {
          gradient.x = -gradient.x;
          gradient.z = -gradient.z;
        }
        absolute_turn = abs(turn);
        if (absolute_turn < 1820) {
          scale = absolute_turn / 1820.0;
          gradient.x *= scale;
          gradient.z *= scale;
        }
        object->ai->movement_position.x = object_boundary.x + gradient.x;
        object->ai->movement_position.y = 0.0f;
        object->ai->movement_position.z = object_boundary.z + gradient.z;
        NuVecRotateY(&object->ai->movement_position,
                     &object->ai->movement_position, antinode->rotation);
        NuVecAdd(&object->ai->movement_position, &object->ai->movement_position,
                 &antinode->position);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006a8080
void FUN_006a8080(APIOBJECT *object, AIANTINODE *antinode, NUVEC *difference,
                  f32 radius) {
  i32 corner_angle;
  NUVEC local_object;
  f32 scale;
  i32 object_angle;
  i32 angle;
  i32 turn;
  i32 turn_offset = 0;
  NUVEC gradient;
  i32 absolute_turn;
  f32 distance_x;
  f32 base_radius;
  difference->x = object->ai->movement_position.x - antinode->position.x;
  if (difference->x > radius || difference->x < -radius) {
    return;
  }
  difference->z = object->ai->movement_position.z - antinode->position.z;
  if (difference->z > radius || difference->z < -radius ||
      object->collision_min_y > antinode->max_y ||
      antinode->min_y > object->collision_max_y) {
    return;
  }
  NuVecRotateY(difference, difference, -antinode->rotation);
  distance_x = NuFabs(difference->x);
  base_radius = antinode->base_radius;
  if (distance_x < base_radius + object->ai->mover_height &&
      NuFabs(difference->z) <
          antinode->base_height + object->ai->mover_height) {
    NUVEC local_destination;
    f32 antinode_z;
    u8 game_flags;
    object->flags_low |= 0x40000;
    if ((antinode->game_flags & 8) == 0) {
      difference->x = object->position.x - antinode->position.x;
      difference->y = 0.0f;
      difference->z = object->position.z - antinode->position.z;
      NuVecRotateY(&local_object, difference, -antinode->rotation);
      object_angle = NuAtan2D(local_object.x, local_object.z);
      difference->x = object->ai->movement_destination.x - antinode->position.x;
      difference->y = 0.0f;
      antinode_z = antinode->position.z;
      difference->z = object->ai->movement_destination.z - antinode_z;
      NuVecRotateY(&local_destination, difference, -antinode->rotation);
      turn = NuAtan2D(local_destination.x, local_destination.z);
      turn = NuAngSub(turn, object_angle);
      if (object->ai->antinode_timer > 0.0f) {
        if (((!object->ai->path_info.on_path &&
              object->ai->path_info.was_on_path) ||
             object->respawn_timer > 1.0f) &&
            object->ai->antinode_timer < Unk_99e29c) {
          object->ai->antinode_clockwise = !object->ai->antinode_clockwise;
          object->ai->antinode_timer = Unk_99e29c + Unk_99e2a0;
        }
        if (object->ai->antinode_clockwise) {
          if (turn < 0) {
            turn_offset = 0x10000;
          }
        } else if (turn > 0) {
          turn_offset = -0x10000;
        }
      } else if (turn > 0) {
        object->ai->antinode_clockwise = 1;
      } else {
        object->ai->antinode_clockwise = 0;
      }
      game_flags = antinode->game_flags;
      if ((game_flags & 2) == 0 && object->ai->antinode_timer < Unk_99e29c) {
        object->ai->antinode_timer = Unk_99e29c;
      }
      corner_angle = NuAtan2D(antinode->base_radius, antinode->base_height);
      angle = NuAngAdd(object_angle, 0);

      if (angle > 0x8000 - corner_angle) {
        gradient.x = -1.0f;
        gradient.z = 0.0f;
        object->ai->movement_position.x =
            (object->ai->mover_height + antinode->base_radius) *
            NuSinApprox(angle);
        object->ai->movement_position.z =
            -(object->ai->mover_height + antinode->base_height);
      } else if (angle > corner_angle) {
        gradient.x = 0.0f;
        gradient.z = -1.0f;
        object->ai->movement_position.x =
            object->ai->mover_height + antinode->base_radius;
        object->ai->movement_position.z =
            NuCosApprox(angle) *
            (object->ai->mover_height + antinode->base_height);
      } else if (angle > -corner_angle) {
        gradient.x = 1.0f;
        gradient.z = 0.0f;
        object->ai->movement_position.x =
            (object->ai->mover_height + antinode->base_radius) *
            NuSinApprox(angle);
        object->ai->movement_position.z =
            object->ai->mover_height + antinode->base_height;
      } else if (angle > corner_angle - 0x8000) {
        gradient.x = 0.0f;
        gradient.z = 1.0f;
        object->ai->movement_position.x =
            -(object->ai->mover_height + antinode->base_radius);
        object->ai->movement_position.z =
            NuCosApprox(angle) *
            (object->ai->mover_height + antinode->base_height);
      } else {
        gradient.x = -1.0f;
        gradient.z = 0.0f;
        object->ai->movement_position.x =
            (object->ai->mover_height + antinode->base_radius) *
            NuSinApprox(angle);
        object->ai->movement_position.z =
            -(object->ai->mover_height + antinode->base_height);
      }
      if (turn + turn_offset < 0) {
        gradient.x = -gradient.x;
        gradient.z = -gradient.z;
      }
      absolute_turn = abs(turn);
      if (absolute_turn < 1820) {
        scale = absolute_turn / 1820.0;
        gradient.x *= scale;
        gradient.z *= scale;
      }
      object->ai->movement_position.x += gradient.x;
      object->ai->movement_position.y = 0.0f;
      object->ai->movement_position.z += gradient.z;
      NuVecRotateY(&object->ai->movement_position,
                   &object->ai->movement_position, antinode->rotation);
      NuVecAdd(&object->ai->movement_position, &object->ai->movement_position,
               &antinode->position);
    }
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

typedef void (*CHECK_ANTINODE_FN)(APIOBJECT *, AIANTINODE *, NUVEC *, f32);
// GLOBAL: LEGOBATMAN 0x0099e2a4
extern CHECK_ANTINODE_FN checkantinodefns[3];

int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// FUNCTION: LEGOBATMAN 0x006a85a0
void FUN_006a85a0(AISYSV *system, i32 object_count, APIOBJECT **objects,
                  i32 *unused) {
  AIANTINODE *active[192];
  i32 count;
  i32 index;
  i32 obstacle;
  AIANTINODE *antinode;
  APIOBJECT *object;
  NUVEC difference;
  f32 radius;
  if (system != NULL) {
    count = 0;
    antinode = system->antinodes;
    for (index = 0; index < system->antinode_count && count < 192;
         ++index, ++antinode) {
      if (antinode->enabled &&
          (!antinode->has_special ||
           NuSpecialGetVisibilityFn(&antinode->special_handle))) {
        active[count++] = antinode;
      }
    }
    antinode = dynamic_antinodes;
    for (index = 0; index < 64 && count < 192; ++index, ++antinode) {
      if (antinode->enabled &&
          (!antinode->has_special ||
           NuSpecialGetVisibilityFn(&antinode->special_handle))) {
        active[count++] = antinode;
      }
    }
    if (count != 0) {
      for (index = 0; index < object_count; ++index) {
        object = objects[index];
        {
          u32 flags = object->flags_low;
          if (flags & 0x20000) {
            continue;
          }
          if (flags & 0x80) {
            continue;
          }
        }
        for (obstacle = 0; obstacle < count; ++obstacle) {
          antinode = active[obstacle];
          if (NuSpecialExistsFn(&object->collision_special) &&
              NuSpecialCompare(&object->collision_special,
                               &antinode->special_handle)) {
            continue;
          }
          if (((u64)1 << object->object_id) & antinode->object_mask) {
            continue;
          }
          radius = object->ai->mover_height + antinode->radius;
          difference.x = object->ai->movement_position.x - antinode->position.x;
          if (difference.x > radius || difference.x < -radius) {
            continue;
          }
          difference.z = object->ai->movement_position.z - antinode->position.z;
          if (difference.z > radius || difference.z < -radius ||
              object->collision_min_y > antinode->max_y) {
            continue;
          }
          if (!(antinode->min_y > object->collision_max_y)) {
            checkantinodefns[antinode->type](object, antinode, &difference,
                                             radius);
          }
        }
      }
    }
  }
  AIAntinodeCullSingleFrame();
}

// FUNCTION: LEGOBATMAN 0x006a8cb0
void FUN_006a8cb0(AISYSV *system, i32 object_count, APIOBJECT **objects,
                  i32 *immovable, f32 delta_time) {
  i32 index;
  i32 first_index;
  i32 second_index;
  i32 first_fixed;
  i32 second_fixed;
  APIOBJECT *first;
  APIOBJECT *second;
  NUVEC difference;
  f32 radius;
  f32 distance;
  f32 overlap;

  for (index = 0; index < object_count; ++index) {
    first = objects[index];
    first->ai->antinode_timer -= delta_time;
    if (first->ai->antinode_timer < 0.0f) {
      first->ai->antinode_timer = 0.0f;
    }
  }
  for (first_index = 0; first_index < object_count - 1; ++first_index) {
    first = objects[first_index];
    for (second_index = first_index + 1; second_index < object_count;
         ++second_index) {
      second = objects[second_index];
      radius = first->ai->mover_height + second->ai->mover_height;
      difference.x =
          first->ai->movement_position.x - second->ai->movement_position.x;
      if (difference.x > radius || difference.x < -radius) {
        continue;
      }
      difference.z =
          first->ai->movement_position.z - second->ai->movement_position.z;
      if (difference.z > radius || difference.z < -radius) {
        continue;
      }
      if (first->collision_min_y > second->collision_max_y ||
          second->collision_min_y > first->collision_max_y) {
        continue;
      }
      if (first->collision_link == second || second->collision_link == first) {
        continue;
      }
      if (immovable != NULL) {
        first_fixed = immovable[first_index];
        second_fixed = immovable[second_index];
      } else {
        first_fixed = 0;
        second_fixed = 0;
      }
      if (first->ai->dont_avoid_character == second) {
        first_fixed = 1;
      }
      if (second->ai->dont_avoid_character == first) {
        second_fixed = 1;
      }
      if (first->flags_low & 0x80) {
        first_fixed = 1;
      }
      if (second->flags_low & 0x80) {
        second_fixed = 1;
      }
      if (second->collision_priority < first->collision_priority) {
        first_fixed = 1;
      } else if (second->collision_priority > first->collision_priority) {
        second_fixed = 1;
      } else {
        continue;
      }
      if (first_fixed && second_fixed) {
        continue;
      }
      distance =
          NuFsqrt(difference.x * difference.x + difference.z * difference.z);
      if (!(distance < radius)) {
        continue;
      }
      difference.y = 0.0f;
      overlap = radius - distance;
      if (first_fixed) {
        if (first->collision_priority > second->resolved_collision_priority) {
          NuVecScale(&difference, &difference, NuFdiv(overlap, distance));
          NuVecSub(&second->ai->movement_position,
                   &second->ai->movement_position, &difference);
          second->resolved_collision_priority = first->collision_priority;
        }
      } else if (second_fixed) {
        if (second->collision_priority > first->resolved_collision_priority) {
          NuVecScale(&difference, &difference, NuFdiv(overlap, distance));
          NuVecAdd(&first->ai->movement_position, &first->ai->movement_position,
                   &difference);
          first->resolved_collision_priority = second->collision_priority;
        }
      } else {
        AIDebugUnk006a10a0();
        NuVecScale(&difference, &difference, NuFdiv(overlap, distance));
        NuVecSub(&second->ai->movement_position, &second->ai->movement_position,
                 &difference);
      }
      if (first->ai->antinode_timer > Unk_99e29c &&
          second->ai->antinode_timer > Unk_99e29c) {
        if (first->ai->antinode_timer > second->ai->antinode_timer) {
          second->ai->antinode_timer = first->ai->antinode_timer;
          second->ai->antinode_clockwise = first->ai->antinode_clockwise;
        } else {
          first->ai->antinode_timer = second->ai->antinode_timer;
          first->ai->antinode_clockwise = second->ai->antinode_clockwise;
        }
      } else if (second->ai->antinode_timer > Unk_99e29c) {
        first->ai->antinode_timer = second->ai->antinode_timer;
        first->ai->antinode_clockwise = second->ai->antinode_clockwise;
      } else if (first->ai->antinode_timer > 0.0f) {
        second->ai->antinode_timer = first->ai->antinode_timer;
        second->ai->antinode_clockwise = first->ai->antinode_clockwise;
      }
      if ((first->motion_flags ^ second->motion_flags) & 1) {
        first->ai->flags |= 0x4000;
        second->ai->flags |= 0x4000;
      }
    }
  }
  FUN_006a85a0(system, object_count, objects, immovable);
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

// FUNCTION: LEGOBATMAN 0x006a9670
void FUN_006a9670(AIPACKET *packet, AIPATH *path) {
  i32 route;

  if (packet->path_info.path == path) {
    return;
  }
  memset(&packet->path_info, 0, sizeof(packet->path_info));
  packet->path_info.path = path;
  packet->path_info.path_index = 0xff;
  packet->available_routes = 0;
  packet->inside_path_node = -1;
  packet->current_route = AIPACKET_NO_ROUTE;
  packet->next_route = 0;
  packet->goal_path_node = NULL;
  if (path != NULL) {
    for (route = 0; route < path->route_count; route++) {
      if ((*(u64 *)&path->routes[route].character_mask[0] &
           *(u64 *)&packet->route_mask_low) != 0) {
        packet->available_routes |= (u16)((u64)1 << route);
      }
    }
  }
}

void FUN_006a10b0(char *name, i32 from, i32 to);

// STUB: LEGOBATMAN 0x006a9740
f32 AIPathNodeDistanceToPathNode(AIPATH *path, i32 start_node,
                                 i32 destination_node, i32 route_index,
                                 u32 excluded_route_mask) {
  AIPATHNODE *nodes;
  AIPATHNODE *node;
  AIPATHNODE *start;
  AIPATHNODE *destination;
  AIPATHCNX *connection;
  AIPATHCNX *previous_connection = NULL;
  AIPATHROUTE *route = NULL;
  f32 *cached_distance = NULL;
  f32 distance = 0.0f;
  i32 connection_index;
  i32 node_index;
  f32 nearest;
  i32 index;
  f32 first;
  f32 second;
  f32 candidate;

  if (path->route_matrix == NULL) {
    return FLT_MAX;
  }
  if (start_node == destination_node) {
    return distance;
  }
  start = &path->nodes[start_node];
  destination = &path->nodes[destination_node];
  if (excluded_route_mask == 0 && route_index == AIPACKET_NO_ROUTE) {
    if (start->distance_cache_nodes[0] == destination_node) {
      return start->distance_cache[0];
    }
    if (start->distance_cache_nodes[1] == destination_node) {
      return start->distance_cache[1];
    }
    start->distance_cache_nodes[1] = start->distance_cache_nodes[0];
    start->distance_cache[1] = start->distance_cache[0];
    start->distance_cache_nodes[0] = (u8)destination_node;
    cached_distance = &start->distance_cache[0];
    *cached_distance = distance;
  }
  nodes = path->nodes;
  node_index = start - nodes;
  node = start;
  if (route_index != AIPACKET_NO_ROUTE) {
    route = &path->routes[route_index];
    if (((u64)start->route_membership_mask & ((u64)1 << route_index)) == 0) {
      return FLT_MAX;
    }
  }

  while (node != destination) {
    if (route != NULL) {
      if (((u64)destination->route_membership_mask & ((u64)1 << route_index)) !=
          0) {
        if (route->node_routes[node_index] < route->route_count &&
            route->node_routes[destination_node] < route->route_count) {
          connection_index =
              route->route_nodes[route->node_routes[node_index]]
                                [route->node_routes[destination_node]];
        } else {
          FUN_006a10b0(route->name, node_index, destination_node);
          if (cached_distance != NULL) {
            *cached_distance = FLT_MAX;
          }
          return FLT_MAX;
        }
      } else {
        nearest = FLT_MAX;
        for (index = 0; index < route->exit_node_count; ++index) {
          first = route->exit_nodes[index] == start_node
                      ? 0.0f
                      : AIPathNodeDistanceToPathNode(path, start_node,
                                                     route->exit_nodes[index],
                                                     route_index, 0);
          second = route->exit_nodes[index] == destination_node
                       ? 0.0f
                       : AIPathNodeDistanceToPathNode(
                             path, route->exit_nodes[index], destination_node,
                             AIPACKET_NO_ROUTE, (u32)((u64)1 << route_index));
          if (first != FLT_MAX && second != FLT_MAX) {
            candidate = second + first;
          } else {
            candidate = FLT_MAX;
          }
          if (candidate < nearest) {
            nearest = candidate;
          }
        }
        if (nearest == FLT_MAX) {
          if (cached_distance != NULL) {
            *cached_distance = FLT_MAX;
          }
          return FLT_MAX;
        }
        distance += nearest;
        break;
      }
    } else {
      connection_index = path->route_matrix[node_index][destination_node];
    }
    if (connection_index == 0xff) {
      if (cached_distance != NULL) {
        *cached_distance = FLT_MAX;
      }
      return FLT_MAX;
    }
    connection = node->connections[connection_index];
    if (connection == NULL) {
      return FLT_MAX;
    }
    if ((connection->route_mask & excluded_route_mask) != 0) {
      if (cached_distance != NULL) {
        *cached_distance = FLT_MAX;
      }
      return FLT_MAX;
    }
    if (previous_connection == connection) {
      break;
    }
    previous_connection = connection;
    node_index = node_index == connection->node_indices[0]
                     ? connection->node_indices[1]
                     : connection->node_indices[0];
    distance += connection->distance;
    node = &nodes[node_index];
  }
  if (cached_distance != NULL) {
    *cached_distance = distance;
  }
  return distance;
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

// FUNCTION: LEGOBATMAN 0x006a6000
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

extern f32 AIPathConnectionMargin;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuLineLineIntersect(NUVEC *pnt0, NUVEC *v0, NUVEC *pnt1, NUVEC *v1, f32 *s,
                        f32 *t);
i32 NuAngAdd(i32 a, i32 b);
i32 NuAngSub(i32 a, i32 b);
#define PCPathArcSine(x) ((i16)NuASin(x))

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

void FUN_006a9f40(void *context, AIPATH *path, AIPATHNODE *node);
f32 NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta);

#define WITHIN_RESULT(distance_value, width_value)                             \
  if (path_info != NULL) {                                                     \
    path_info->narrow_path = narrow;                                           \
    path_info->on_path = 1;                                                    \
    path_info->direction = 0;                                                  \
    path_info->connection = connection;                                        \
    path_info->distance = (distance_value);                                    \
    path_info->width = (width_value);                                          \
  }

// STUB: LEGOBATMAN 0x006aa110
__declspec(noinline) i32 WithinConnection(
    void *context, NUVEC *position, AIPATH *path, AIPATHCNX *connection,
    i32 reserved_check, AIPATHCNX *previous_connection, i32 route_index,
    i32 reserved_ground, AIPathInfoW *path_info, f32 radius, i32 update_once) {
  AIPATHNODE *first;
  AIPATHNODE *second;
  f32 first_radius;
  f32 second_radius;
  i32 narrow;
  NUVEC delta;
  NUVEC local;
  f32 distance_squared;

  if (update_once != 0) {
    if (connection->last_search_checksum == path->search_checksum) {
      return 0;
    }
    connection->last_search_checksum = path->search_checksum;
  }

  if (route_index != AIPACKET_NO_ROUTE && previous_connection != NULL &&
      (((i64)1 << route_index) & connection->route_mask) == 0) {
    AIPATHNODE *shared;

    if (previous_connection->node_indices[0] == connection->node_indices[0] ||
        previous_connection->node_indices[0] == connection->node_indices[1]) {
      shared = &path->nodes[previous_connection->node_indices[0]];
    } else if (previous_connection->node_indices[1] ==
                   connection->node_indices[0] ||
               previous_connection->node_indices[1] ==
                   connection->node_indices[1]) {
      shared = &path->nodes[previous_connection->node_indices[1]];
    } else {
      return 0;
    }
    if (shared == NULL ||
        (((i64)1 << route_index) & shared->route_boundary_mask) == 0) {
      return 0;
    }
  }

  first = &path->nodes[connection->node_indices[0]];
  second = &path->nodes[connection->node_indices[1]];
  narrow = 0;
  if (first->radius > radius + AIPathConnectionMargin) {
    first_radius = first->radius - radius;
  } else {
    narrow = 1;
    first_radius = first->radius;
  }
  if (second->radius > radius + AIPathConnectionMargin) {
    second_radius = second->radius - radius;
  } else {
    narrow = 1;
    second_radius = second->radius;
  }

  if (first->has_special != 0 &&
      (path->updated_node_bits[connection->node_indices[0] / 8] &
       (1 << (connection->node_indices[0] % 8))) == 0) {
    FUN_006a9f40(context, path, first);
  }
  if (second->has_special != 0 &&
      (path->updated_node_bits[connection->node_indices[1] / 8] &
       (1 << (connection->node_indices[1] % 8))) == 0) {
    FUN_006a9f40(context, path, second);
  }

  delta.x = position->x - first->position.x;
  delta.z = position->z - first->position.z;
  NuVecRotateY(&local, &delta, -connection->rotation);

  if (connection->horizontal_distance < NuFabs(second_radius - first_radius)) {
    if (second_radius > first_radius) {
      first = second;
      first_radius = second_radius;
    }
    if (position->y < first->min_height || position->y > first->max_height) {
      return 0;
    }
    delta.x = position->x - first->position.x;
    delta.z = position->z - first->position.z;
    distance_squared = delta.x * delta.x + delta.z * delta.z;
    if (first_radius * first_radius >= distance_squared) {
      WITHIN_RESULT(local.z / connection->horizontal_distance, local.x)
      return 1;
    }
    return 0;
  } else {
    f32 abs_local_x = local.x < 0.0f ? -local.x : local.x;
    i32 intersection_angle;
    NUVEC wall;
    NUVEC offset;

    if (abs_local_x > first_radius && abs_local_x > second_radius) {
      return 0;
    }
    if (local.z < -first_radius ||
        local.z > connection->horizontal_distance + second_radius) {
      return 0;
    }

    intersection_angle = PCPathArcSine((second_radius - first_radius) /
                                       connection->horizontal_distance);
    wall = local;
    if (wall.x < 0.0f) {
      wall.x = -wall.x;
    }
    NuVecRotateY(&wall, &wall, -intersection_angle);

    if (wall.z < 0.0f) {
      if (position->y < first->min_height || position->y > first->max_height) {
        return 0;
      }
      if (NuVecXZDistSqr(position, &first->position, &offset) <=
          first_radius * first_radius) {
        WITHIN_RESULT(local.z / connection->horizontal_distance, local.x)
        return 1;
      }
      return 0;
    } else {
      f32 end_circle =
          NuCosApprox(intersection_angle) * connection->horizontal_distance;

      if (wall.z > end_circle) {
        if (position->y < second->min_height ||
            position->y > second->max_height) {
          return 0;
        }
        if (NuVecXZDistSqr(position, &second->position, &offset) <=
            second_radius * second_radius) {
          WITHIN_RESULT(local.z / connection->horizontal_distance, local.x)
          return 1;
        }
        return 0;
      } else {
        f32 minimum;
        f32 maximum;

        if (local.z < first_radius) {
          minimum = first->min_height;
          maximum = first->max_height;
          if (local.z > connection->horizontal_distance - second_radius) {
            if (second->min_height < minimum) {
              minimum = second->min_height;
            }
            if (second->max_height > maximum) {
              maximum = second->max_height;
            }
          }
        } else if (local.z > connection->horizontal_distance - second_radius) {
          minimum = second->min_height;
          maximum = second->max_height;
        } else {
          f32 fraction =
              (local.z - first_radius) / (connection->horizontal_distance -
                                          (first_radius + second_radius));
          minimum = second->min_height * fraction +
                    first->min_height * (1.0f - fraction);
          maximum = second->max_height * fraction +
                    first->max_height * (1.0f - fraction);
        }
        if (position->y < minimum || position->y > maximum) {
          return 0;
        }
        if (!(first_radius > wall.x)) {
          return 0;
        }
      }
    }
  }

  WITHIN_RESULT(local.z / connection->horizontal_distance, local.x)
  return 1;
}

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

// FUNCTION: LEGOBATMAN 0x006aa800
void AISysCharacterSetPathCnx(AIPACKET *packet, NUVEC *position,
                              AIPATHCNX *connection, i32 direction) {
  AIPACKET *path_packet = packet;
  AIPATH *path;
  u32 connection_flags;

  if (connection == NULL || path_packet->owner == NULL) {
    path_packet->path_info.connection = connection;
    path_packet->current_route = AIPACKET_NO_ROUTE;
    path_packet->next_route = 0;
    return;
  }

  if (path_packet->path_info.connection == connection &&
      path_packet->path_info.direction == direction &&
      (!path_packet->path_info.on_path ||
       path_packet->path_info.route_checked)) {
    return;
  }

  connection_flags = connection->traversal_flags[direction];
  if (connection_flags != 0) {
    if ((connection_flags & 0x98000000) != 0) {
      AISysFindRoute((AIRoutePacketView *)packet);
      return;
    }
    if ((path_packet->capabilities & connection_flags) == 0) {
      return;
    }
  }

  if (path_packet->path_info.connection != connection ||
      path_packet->path_info.direction != direction) {
    AIPATHNODE *node;
    NUVEC delta;
    NUVEC rotated;

    path_packet->path_info.direction = (u8)direction;
    path_packet->path_info.connection = connection;
    path_packet->path_update_flag = 0;
    path = path_packet->path_info.path;
    node = &path->nodes[connection->node_indices[0]];
    delta.x = position->x - node->position.x;
    delta.z = position->z - node->position.z;
    NuVecRotateY(&rotated, &delta, -connection->rotation);
    path_packet->path_info.distance =
        rotated.z / connection->horizontal_distance;
    path_packet->path_info.width = rotated.x;
    path_packet->path_info.route_checked = 0;
  }

  if (path_packet->path_info.on_path && !path_packet->path_info.route_checked) {
    if (path_packet->current_route != AIPACKET_NO_ROUTE) {
      if ((path_packet->path_info.connection->route_mask &
           ((u64)1 << path_packet->current_route)) == 0) {
        path_packet->current_route = AIPACKET_NO_ROUTE;
      }
    }
    if (path_packet->current_route == AIPACKET_NO_ROUTE) {
      AISysFindRoute((AIRoutePacketView *)packet);
    }
    path_packet->path_info.route_checked = 1;
  }
}

f32 AIPathNodeDistanceToPathNode(AIPATH *path, i32 start_node,
                                 i32 destination_node, i32 route_index,
                                 u32 excluded_route_mask);

i32 WithinConnection(void *context, NUVEC *position, AIPATH *path,
                     AIPATHCNX *connection, i32 reserved_check,
                     AIPATHCNX *previous_connection, i32 route_index,
                     i32 reserved_ground, AIPathInfoW *path_info, f32 radius,
                     i32 update_once);

f32 NuLineSegToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point,
                              NUVEC *closest);

// STUB: LEGOBATMAN 0x006aa980
void AISysGetPathPosEx(AISYS_s *system, NUVEC *position, AIPathInfoW *info,
                       AIPATH *path, i32 checks, i32 search_all_paths,
                       f32 *nearest_distance_squared) {
  AIPATHCNX *current;
  AIPATHNODE *node;
  i32 index;
  i32 remaining;
  info->flags_word &= 0xfffe;
  if (system == NULL || system->path_sys == NULL ||
      system->path_sys->path_count == 0) {
    return;
  }
  if (search_all_paths != 0) {
    if (info->path == NULL) {
      info->path = (AIPATH *)system->path_sys->paths[0];
      info->connection = NULL;
      info->next_check = 0;
    }
    path = info->path;
  } else {
    if (path == NULL) {
      path = (AIPATH *)system->path_sys->active_path;
    }
    if (info->path != path) {
      info->path = path;
      info->connection = NULL;
      info->next_check = 0;
    }
  }
  AISysResetPathSearchConnectionChecks(info->path);
  current = info->connection;
  if (current != NULL) {
    if (WithinConnection(system, position, path, current, 1, NULL,
                         AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
      return;
    }
    node = &info->path->nodes[current->node_indices[info->direction]];
    for (index = 0; index < node->connection_count; ++index) {
      AIPATHCNX *candidate = node->connections[index];
      if (candidate != current &&
          WithinConnection(system, position, path, candidate, 1, NULL,
                           AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
        return;
      }
    }
    node = &info->path->nodes[current->node_indices[info->direction == 0]];
    for (index = 0; index < node->connection_count; ++index) {
      AIPATHCNX *candidate = node->connections[index];
      if (candidate != current &&
          WithinConnection(system, position, path, candidate, 1, NULL,
                           AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
        return;
      }
    }
  }
  if (search_all_paths == 0) {
    remaining = checks;
    if (remaining > info->path->node_count) {
      remaining = info->path->node_count;
    }
    while (remaining != 0) {
      node = &info->path->nodes[info->next_check];
      for (index = 0; index < node->connection_count; ++index) {
        AIPATHCNX *candidate = node->connections[index];
        if (candidate != NULL &&
            WithinConnection(system, position, path, candidate, 1, NULL,
                             AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
          return;
        }
      }
      info->next_check = (info->next_check + 1) % info->path->node_count;
      --remaining;
    }
  } else {
    AIPATH *saved_path = info->path;
    AIPATHCNX *saved_connection = info->connection;
    i32 saved_direction = info->direction;
    u8 start_path;
    u16 start_node;
    i32 inside_extents;
    if (info->path_index == -1 || info->path_index == 0xff) {
      info->path_index = saved_path->index;
    }
    if (info->path_index >= system->path_sys->path_count) {
      info->path_index = 0;
    }
    info->path = (AIPATH *)system->path_sys->paths[info->path_index];
    if (info->next_check >= info->path->node_count) {
      info->next_check = 0;
    }
    AISysResetPathSearchConnectionChecks(info->path);
    start_path = info->path_index;
    start_node = info->next_check;
    inside_extents = 0;
    remaining = checks;
    while (remaining != 0) {
      if (inside_extents == 0) {
        inside_extents = AIPathCheckExtents(info->path, position);
      }
      if (inside_extents != 0) {
        node = &info->path->nodes[info->next_check];
        for (index = 0; index < node->connection_count; ++index) {
          AIPATHCNX *candidate = node->connections[index];
          if (WithinConnection(system, position, info->path, candidate, 1, NULL,
                               AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
            return;
          }
          if (nearest_distance_squared != NULL) {
            AIPATHCNX *connection = node->connections[index];
            f32 distance = NuLineSegToPointDistSqrEx(
                &info->path->nodes[connection->node_indices[0]].position,
                &info->path->nodes[connection->node_indices[1]].position,
                position, NULL);
            if (distance < *nearest_distance_squared) {
              *nearest_distance_squared = distance;
              saved_path = info->path;
              saved_connection = candidate;
            }
          }
        }
        ++info->next_check;
      }
      if (info->next_check >= info->path->node_count || inside_extents == 0) {
        info->next_check = 0;
        ++info->path_index;
        if (info->path_index >= system->path_sys->path_count) {
          info->path_index = 0;
        }
        info->path = (AIPATH *)system->path_sys->paths[info->path_index];
        info->connection = NULL;
        AISysResetPathSearchConnectionChecks(info->path);
        inside_extents = 0;
      }
      --remaining;
      if (info->path_index == start_path && info->next_check == start_node) {
        break;
      }
    }
    info->path = saved_path;
    info->connection = saved_connection;
    info->direction = saved_direction;
    if (info->next_check >= info->path->node_count) {
      info->next_check = info->path->node_count - 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006aae30
static AIPATHCNX *GetNextConnection(const AIPACKET *packet, i32 *direction) {
  i32 node_index;
  AIPATHNODE *node;
  u32 destination;
  AIPATHCNX *connection = NULL;
  i32 connection_index;
  u8 route_index;
  AIPATHROUTE *route;
  i32 next_node = 0;
  f32 nearest;
  i32 index;
  f32 first;
  f32 second;
  f32 distance;

  if (packet->goal_path_node == NULL) {
    return NULL;
  }
  if (packet->path_info.connection == NULL) {
    return NULL;
  }
  node_index = packet->path_info.connection
                   ->node_indices[packet->path_info.direction == 0];
  node = &packet->path_info.path->nodes[node_index];
  destination = packet->goal_path_node - packet->path_info.path->nodes;
  if (destination > 0xff) {
    return NULL;
  }
  connection_index =
      packet->path_info.path->route_matrix[node_index][destination];
  if (connection_index < node->connection_count) {
    connection = node->connections[connection_index];
    *direction = connection->node_indices[0] != node_index;
  }
  route_index = packet->current_route;
  if (route_index != AIPACKET_NO_ROUTE) {
    if ((((u64)1 << route_index) & node->route_membership_mask) == 0) {
      return NULL;
    }
    if ((((u64)1 << route_index) & node->route_boundary_mask) == 0 ||
        (connection != NULL &&
         (((u64)1 << route_index) & connection->route_mask) != 0)) {
      route = &packet->path_info.path->routes[packet->current_route];
      connection = NULL;
      if ((((u64)1 << packet->current_route) &
           packet->path_info.path->nodes[destination].route_membership_mask) !=
          0) {
        connection_index = route->route_nodes[route->node_routes[node_index]]
                                             [route->node_routes[destination]];
      } else {
        nearest = FLT_MAX;
        for (index = 0; index < route->exit_node_count; ++index) {
          first = AIPathNodeDistanceToPathNode(
              packet->path_info.path, node_index, route->exit_nodes[index],
              packet->current_route, 0);
          second = AIPathNodeDistanceToPathNode(
              packet->path_info.path, route->exit_nodes[index], destination,
              AIPACKET_NO_ROUTE, (u32)((u64)(1) << packet->current_route));
          if (first != FLT_MAX && second != FLT_MAX) {
            distance = first + second;
          } else {
            distance = FLT_MAX;
          }
          if (distance < nearest) {
            nearest = distance;
            next_node = route->exit_nodes[index];
          }
        }
        if (nearest != FLT_MAX) {
          connection_index = route->route_nodes[route->node_routes[node_index]]
                                               [route->node_routes[next_node]];
        } else {
          return NULL;
        }
      }
      if (connection_index < node->connection_count) {
        connection = node->connections[connection_index];
        *direction = connection->node_indices[0] != node_index;
      }
    }
  }
  return connection;
}

// Keeps the register-convention static above alive: its real callers
// (0x6aef00, 0x6b7880, 0x6b7a40) are in other files.
AIPATHCNX *Unk_InlineUser_006aae30(AIPACKET *packet, i32 *direction) {
  return GetNextConnection(packet, direction);
}

// FUNCTION: LEGOBATMAN 0x006ab0f0
static u32 CalculateRightIntersection(APIOBJECT *object,
                                      AIPATHCNX *first_connection,
                                      AIPATHCNX *second_connection,
                                      i32 first_angle, i32 second_angle,
                                      AIPATHNODE *before, AIPATHNODE *shared,
                                      AIPATHNODE *after, NUVEC *result) {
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

// FUNCTION: LEGOBATMAN 0x006ab3d0
u32 CalculateIntersection(void *system, AIPACKET *packet, APIOBJECT *object,
                          AIPATHCNX *current_connection,
                          AIPATHCNX *target_connection) {
  AIPATH *path;
  AIPATHNODE *before;
  AIPATHNODE *shared;
  AIPATHNODE *after;
  i32 first_angle;
  i32 second_angle;
  u32 right;
  u32 left;

  if (current_connection == packet->intersection_connection &&
      target_connection == packet->intersection_target_connection) {
    return ((packet->flags & AIPACKET_RIGHT_DIVERSION) != 0) |
           ((packet->flags & AIPACKET_LEFT_DIVERSION) != 0);
  }
  packet->flags &= ~(AIPACKET_RIGHT_DIVERSION | AIPACKET_LEFT_DIVERSION);
  packet->intersection_connection = current_connection;
  packet->intersection_target_connection = target_connection;

  path = packet->path_info.path;

  if (current_connection->node_indices[0] ==
      target_connection->node_indices[0]) {
    before = &path->nodes[current_connection->node_indices[1]];
    shared = &path->nodes[current_connection->node_indices[0]];
    after = &path->nodes[target_connection->node_indices[1]];
    first_angle = NuAngAdd(current_connection->rotation, 0x8000);
    second_angle = NuAngAdd(target_connection->rotation, 0x8000);
  } else if (current_connection->node_indices[0] ==
             target_connection->node_indices[1]) {
    before = &path->nodes[current_connection->node_indices[1]];
    shared = &path->nodes[current_connection->node_indices[0]];
    after = &path->nodes[target_connection->node_indices[0]];
    first_angle = NuAngAdd(current_connection->rotation, 0x8000);
    second_angle = target_connection->rotation;
  } else if (current_connection->node_indices[1] ==
             target_connection->node_indices[0]) {
    before = &path->nodes[current_connection->node_indices[0]];
    shared = &path->nodes[current_connection->node_indices[1]];
    after = &path->nodes[target_connection->node_indices[1]];
    first_angle = current_connection->rotation;
    second_angle = NuAngAdd(target_connection->rotation, 0x8000);
  } else if (current_connection->node_indices[1] ==
             target_connection->node_indices[1]) {
    before = &path->nodes[current_connection->node_indices[0]];
    shared = &path->nodes[current_connection->node_indices[1]];
    after = &path->nodes[target_connection->node_indices[0]];
    first_angle = current_connection->rotation;
    second_angle = target_connection->rotation;
  } else {
    return 0;
  }
  if (WithinConnection(system, &after->position, path, current_connection, 1,
                       current_connection, packet->current_route,
                       object->object_id, NULL, 0.0f, 1) != 0) {
    return 0;
  }
  right = CalculateRightIntersection(
      object, current_connection, target_connection, first_angle, second_angle,
      before, shared, after, &packet->right_diversion);
  packet->flags =
      (packet->flags & ~AIPACKET_RIGHT_DIVERSION) | ((right & 1) << 5);
  left = CalculateRightIntersection(
      object, target_connection, current_connection, second_angle, first_angle,
      after, shared, before, &packet->left_diversion);
  packet->flags =
      (packet->flags & ~AIPACKET_LEFT_DIVERSION) | ((left & 1) << 6);
  return ((packet->flags & AIPACKET_RIGHT_DIVERSION) != 0) |
         ((packet->flags & AIPACKET_LEFT_DIVERSION) != 0);
}

f32 FUN_00691540(NUVEC *start, NUVEC *end, NUVEC *point);
u32 NuRandInt(void);

static void AisysallVecZero(NUVEC *v) { v->z = v->y = v->x = 0.0f; }

// STUB: LEGOBATMAN 0x006ab640
i32 FUN_006ab640(AIGROUP *group, AIROW *row, AIROW *previous,
                 APIOBJECT *leader) {
  i32 i;
  NUVEC offset;
  NUVEC rotated;
  NUVEC centre;
  i32 node_index;
  i32 first;
  u8 route;
  i32 direction;
  i32 current_angle;
  i32 next_angle;
  f32 distance;
  i32 angle;
  i32 difference;
  i32 step;
  AIPATHNODE *node;
  AIPATHCNX *next;
  AIPATHNODE *other;
  AIPATHNODE *nodes;
  APIOBJECT *object;
  AIPATH *path;
  if (row->path_info.connection == NULL) {
    return 0;
  }
  node_index =
      row->path_info.connection->node_indices[row->path_info.direction == 0];
  node = &row->path_info.path->nodes[node_index];
  if (row->next_connection == NULL) {
    if (previous != NULL) {
      if (row->path_info.connection == previous->path_info.connection) {
        row->next_connection = previous->next_connection;
      } else {
        row->next_connection = previous->path_info.connection;
      }
    } else {
      first = NuRandInt() % node->connection_count;
      for (i = 0; i < node->connection_count; ++i) {
        row->next_connection =
            node->connections[(first + i) % node->connection_count];
        next = row->next_connection;
        if (next != row->path_info.connection) {
          route = leader->ai->current_route;
          if (route == AIPACKET_NO_ROUTE ||
              (((u64)1 << route) & next->route_mask) != 0 ||
              (((u64)1 << route) & node->route_boundary_mask) != 0) {
            direction = next->node_indices[0] != node_index;
            other =
                &row->path_info.path->nodes[next->node_indices[direction == 0]];
            if (other->radius > group->radius &&
                next->traversal_flags[direction] == 0) {
              break;
            }
          }
        }
        row->next_connection = NULL;
      }
      if (row->next_connection == NULL) {
        row->next_connection = row->path_info.connection;
      }
    }
    next = row->next_connection;
    if (next != NULL) {
      direction = next->node_indices[0] != node_index;
    }
    if (next != NULL && next->traversal_flags[direction] == 0) {
      if (row->path_info.direction != 0) {
        current_angle = NuAngAdd(0x8000, row->path_info.connection->rotation);
      } else {
        current_angle = row->path_info.connection->rotation;
      }
      if (row->path_info.connection
              ->node_indices[row->path_info.direction == 0] ==
          row->next_connection->node_indices[0]) {
        row->next_direction = 0;
        next_angle = row->next_connection->rotation;
      } else {
        row->next_direction = 1;
        next_angle = NuAngAdd(0x8000, row->next_connection->rotation);
      }
      if (NuAngSub(next_angle, current_angle) < 0) {
        row->is_clockwise = 1;
      } else {
        row->is_clockwise = 0;
      }
    }
    if (row->next_connection == NULL) {
      return 0;
    }
  }
  offset.y = 0.0f;
  offset.z = 0.0f;
  offset.x = row->is_clockwise ? -group->radius : group->radius;
  NuVecRotateY(&rotated, &offset, row->rotation);
  NuVecAdd(&centre, &rotated, &row->position);
  if (!row->is_turning) {
    AIPATHCNX *target = row->next_connection;
    AIPATHCNX *current = row->path_info.connection;
    path = row->path_info.path;
    if (current == target) {
      node = &path->nodes[row->path_info.connection
                              ->node_indices[row->path_info.direction == 0]];
      distance = NuVecXZDistSqr(&row->position, &node->position, &rotated);
      if (distance < node->radius_squared) {
        for (i = 0; i < group->row_count; ++i) {
          group->rows[i].next_connection = NULL;
          group->rows[i].rotation = NuAngAdd(group->rows[i].rotation, 0x8000);
          group->rows[i].path_info.direction =
              group->rows[i].path_info.direction == 0;
        }
        group->is_reversed = !group->is_reversed;
        group->leader = NULL;
        if (group->is_reversed) {
          for (i = group->member_count - 1; i >= 0; --i) {
            object = group->members[i];
            if (object != NULL && (object->flags_low & 1) &&
                (object->flags_low & 0x1000) && object->dead == 0) {
              group->leader = group->members[i];
              return 1;
            }
          }
        } else {
          for (i = 0; i < group->member_count; ++i) {
            object = group->members[i];
            if (object->owner != NULL && (object->flags_low & 1) &&
                (object->flags_low & 0x1000) && object->dead == 0) {
              group->leader = group->members[i];
              return 1;
            }
          }
        }
        return 1;
      }
    } else {
      nodes = path->nodes;
      node = &nodes[row->next_connection->node_indices[0]];
      other = &nodes[row->next_connection->node_indices[1]];
      distance = FUN_00691540(&node->position, &other->position, &centre);
      if (distance <= group->radius * group->radius) {
        row->is_turning = 1;
      }
    }
  }
  if (row->is_turning) {
    angle = row->next_connection->rotation;
    if (row->next_direction != 0) {
      angle = NuAngAdd(angle, 0x8000);
    }
    difference = NuAngSub(angle, row->rotation);
    step = group->rotation_speed;
    if (difference > step) {
      difference = step;
    } else if (difference < -step) {
      difference = -step;
    } else {
      row->is_turning = 0;
      row->path_info.connection = row->next_connection;
      row->next_connection = NULL;
      row->path_info.direction = row->next_direction;
    }
    row->rotation = NuAngAdd(difference, row->rotation);
    NuVecRotateY(&rotated, &offset, row->rotation);
    NuVecSub(&row->position, &centre, &rotated);
    return 0;
  }
  if (!group->is_row_turning) {
    angle = row->path_info.connection->rotation;
    if (row->path_info.direction != 0) {
      angle = NuAngAdd(angle, 0x8000);
    }
    difference = NuAngSub(angle, row->rotation);
    step = group->rotation_speed;
    if (difference > step) {
      difference = step;
    } else if (difference < -step) {
      difference = -step;
    }
    row->rotation = NuAngAdd(difference, row->rotation);
    AisysallVecZero(&rotated);
    if (g_ad692c != NULL) {
      rotated.z = g_ad692c(leader);
    }
    NuVecRotateY(&rotated, &rotated, row->rotation);
    NuVecAdd(&row->position, &row->position, &rotated);
    row->position.y = leader->position.y;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x006abb60
i32 FUN_006abb60(AIGROUP *group, AIROW *row, AIROW *previous,
                 APIOBJECT *leader) {
  i32 i;
  i32 reverse;
  AIPATHCNX *next;
  i32 node_index;
  i32 direction_node;
  i32 connection_index;
  i32 angle;
  i32 difference;
  i32 speed;
  f32 distance;
  NUVEC offset;
  NUVEC rotated;
  NUVEC centre;
  AIPACKET *ai;
  AIPATHCNX *connection = row->path_info.connection;
  AIPATHNODE *nodes;
  AIPATHNODE *node;
  AIPATHNODE *node1;
  APIOBJECT *object;
  NUVEC *position;
  if (connection == NULL) {
    return 0;
  }
  node_index = connection->node_indices[row->path_info.direction == 0];
  direction_node = node_index;
  if (row->next_connection == NULL) {
    if (previous != NULL) {
      row->next_connection =
          row->path_info.connection == previous->path_info.connection
              ? previous->next_connection
              : previous->path_info.connection;
    } else if (group->leader != NULL) {
      ai = group->leader->ai;
      if (ai->script_destination_path_info.path == row->path_info.path) {
        if (ai->script_destination_path_info.distance > 0.5f) {
          direction_node =
              ai->script_destination_path_info.connection->node_indices[1];
        } else {
          direction_node =
              ai->script_destination_path_info.connection->node_indices[0];
        }
        connection_index =
            row->path_info.path->route_matrix[node_index][direction_node];
        if (connection_index != 0xff) {
          row->next_connection = row->path_info.path->nodes[node_index]
                                     .connections[connection_index];
          next = row->next_connection;
          reverse = next->node_indices[0] != node_index;
          if (next->traversal_flags[reverse] != 0) {
            row->next_connection = NULL;
          }
        }
      }
    }
    next = row->next_connection;
    if (next != NULL) {
      reverse = next->node_indices[0] != direction_node;
    }
    if (next != NULL) {
      if (next->traversal_flags[reverse] == 0) {
        if (row->path_info.direction != 0) {
          angle = NuAngAdd(0x8000, row->path_info.connection->rotation);
        } else {
          angle = row->path_info.connection->rotation;
        }
        if (row->path_info.connection
                ->node_indices[row->path_info.direction == 0] ==
            row->next_connection->node_indices[0]) {
          row->next_direction = 0;
          difference = row->next_connection->rotation;
        } else {
          row->next_direction = 1;
          difference = NuAngAdd(0x8000, row->next_connection->rotation);
        }
        if (NuAngSub(difference, angle) < 0) {
          row->flags |= 1;
        } else {
          row->flags &= ~1;
        }
      }
    }
  }
  if (row->next_connection != NULL) {
    offset.z = offset.y = 0.0f;
    offset.x = (row->flags & 1) != 0 ? -group->radius : group->radius;
    NuVecRotateY(&rotated, &offset, row->rotation);
    position = &row->position;
    NuVecAdd(&centre, &rotated, position);
    if (!row->is_turning) {
      if (row->path_info.connection == row->next_connection) {
        node = &row->path_info.path
                    ->nodes[row->path_info.connection
                                ->node_indices[row->path_info.direction == 0]];
        distance = NuVecXZDistSqr(position, &node->position, &rotated);
        if (distance < node->radius_squared) {
          for (i = 0; i < group->row_count; ++i) {
            group->rows[i].next_connection = NULL;
            group->rows[i].rotation = NuAngAdd(group->rows[i].rotation, 0x8000);
            group->rows[i].path_info.direction =
                group->rows[i].path_info.direction == 0;
          }
          group->is_reversed = !group->is_reversed;
          group->leader = NULL;
          if (group->is_reversed) {
            for (i = group->member_count - 1; i >= 0; --i) {
              object = group->members[i];
              if (object != NULL && (object->flags_low & 1) != 0 &&
                  (object->flags_low & 0x1000) != 0 && object->dead == 0) {
                group->leader = group->members[i];
                break;
              }
            }
          } else {
            for (i = 0; i < group->member_count; ++i) {
              object = group->members[i];
              if (object->owner != NULL && (object->flags_low & 1) != 0 &&
                  (object->flags_low & 0x1000) != 0 && object->dead == 0) {
                group->leader = group->members[i];
                break;
              }
            }
          }
          return 1;
        }
      } else {
        nodes = row->path_info.path->nodes;
        node = &nodes[row->next_connection->node_indices[0]];
        node1 = &nodes[row->next_connection->node_indices[1]];
        distance = FUN_00691540(&node->position, &node1->position, &centre);
        if (distance <= group->radius * group->radius) {
          row->is_turning = 1;
        }
      }
    }
    if (row->is_turning) {
      angle = row->next_connection->rotation;
      if (row->next_direction != 0) {
        angle = NuAngAdd(angle, 0x8000);
      }
      difference = NuAngSub(angle, row->rotation);
      speed = group->rotation_speed;
      if (difference > speed) {
        difference = speed;
      } else if (difference < -speed) {
        difference = -speed;
      } else {
        row->is_turning = 0;
        row->path_info.connection = row->next_connection;
        row->path_info.direction = row->next_direction;
        row->next_connection = NULL;
      }
      row->rotation = NuAngAdd(difference, row->rotation);
      NuVecRotateY(&rotated, &offset, row->rotation);
      NuVecSub(position, &centre, &rotated);
      return 0;
    }
    if (!group->is_row_turning) {
      angle = row->path_info.connection->rotation;
      if (row->path_info.direction != 0) {
        angle = NuAngAdd(angle, 0x8000);
      }
      difference = NuAngSub(angle, row->rotation);
      speed = group->rotation_speed;
      if (difference > speed) {
        difference = speed;
      } else if (difference < -speed) {
        difference = -speed;
      }
      row->rotation = NuAngAdd(difference, row->rotation);
      rotated.x = 0.0f;
      rotated.y = 0.0f;
      rotated.z = 0.0f;
      if (g_ad692c != NULL) {
        rotated.z = g_ad692c(leader);
      }
      NuVecRotateY(&rotated, &rotated, row->rotation);
      NuVecAdd(position, position, &rotated);
      row->position.y = leader->position.y;
    }
  } else {
    if (row->path_info.direction != 0) {
      if (row->path_info.distance < 0.0f) {
        return 1;
      }
    } else if (row->path_info.distance > 1.0f) {
      return 1;
    }
    angle = row->path_info.connection->rotation;
    if (row->path_info.direction != 0) {
      angle = NuAngAdd(angle, 0x8000);
    }
    difference = NuAngSub(angle, row->rotation);
    speed = group->rotation_speed;
    if (difference > speed) {
      difference = speed;
    } else if (difference < -speed) {
      difference = -speed;
    }
    row->rotation = NuAngAdd(difference, row->rotation);
    rotated.x = 0.0f;
    rotated.y = 0.0f;
    rotated.z = 0.0f;
    if (g_ad692c != NULL) {
      rotated.z = g_ad692c(leader);
    }
    NuVecRotateY(&rotated, &rotated, row->rotation);
    NuVecAdd(&row->position, &row->position, &rotated);
    row->position.y = leader->position.y;
  }
  return 0;
}
