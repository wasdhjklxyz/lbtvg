// gameapi/ai/aisys/AIBugPit.cpp: certain range 0x006b1220..0x006be490.

#include "AIBugPit.h"
#include "../../../nu2api/nu3d/nu3d_types.h"
#include "../../../nu2api/nucore/nustring.h"
#include "../../../nu2api/numath/nuinline_unk.h"
#include "../../../nu2api/numath/nutrig_unk.h"
#include "../ai_types.h"
#include "../aisys_unk.h"
#include <float.h>
extern "C" void *memset(void *, int, unsigned int);

// Local views of the AI runtime structs (tag names follow saga-pc so that
// mangled names agree across files; layouts are LB1's, verified per function).
typedef struct AIPATHNODELINK {
  u8 node_index;
  u8 unknown_1;
  i16 special_route_index;
} AIPATHNODELINK;
struct AIPATHROUTE {
  char *name;
  u8 *node_routes;
  u8 *node_directions;
  u8 *exit_nodes;
  u8 route_count;
  u8 exit_node_count;
  u8 pad_12[2];
  u8 **route_nodes;
  u32 character_mask[4];
};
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
struct AIPATHNODE {            // size 0x5c
  char *name;                  // 0x00
  nuvec_s position;            // 0x04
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
  nuvec_s special_position;    // 0x4c
  u16 route_membership_mask;   // 0x58
  u16 route_boundary_mask;     // 0x5a
};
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
  nuvec_s bounds_min;               // 0x90
  nuvec_s bounds_max;               // 0x9c
} AIPATH;
struct AIPathInfoW {     // size 0x1c
  AIPATH *path;          // 0x00
  AIPATHCNX *connection; // 0x04
  u8 direction;          // 0x08
  u8 path_index;         // 0x09
  u16 game_flags;        // 0x0a
  u16 next_check;        // 0x0c
  union {
    struct {
      u16 on_path : 1;       // 0x0e:0
      u16 was_on_path : 1;   // 0x0e:1
      u16 route_checked : 1; // 0x0e:2
      u16 narrow_path : 1;   // 0x0e:3
    };
    struct {
      u8 flags; // 0x0e
      u8 pad0f;
    };
    u16 flags_word; // 0x0e
  };
  f32 distance; // 0x10
  f32 width;    // 0x14
  u32 unk18;
};
struct AILOCATOR {
  char pad0[0x10];
  nuvec_s position; // 0x10
  char pad1c[4];
  AIPathInfoW path_info; // 0x20
};
struct AICREATURE { // size 0xa8
  char pad0[0x20];
  nuvec_s position; // 0x20
  char pad2c[4];
  AIPathInfoW path_info; // 0x30
  u32 flags;             // 0x4c
  char pad50[0x64 - 0x50];
  f32 script_params[4]; // 0x64
  char pad74[0xa8 - 0x74];
};
struct AISYS {
  char pad0[0x21c];
  void *path_sys;        // 0x21c
  i32 creature_count;    // 0x220
  AICREATURE *creatures; // 0x224
};
struct APIOBJECT {
  char pad0[0x5c];
  nuvec_s position; // 0x5c
  char pad68[0xac - 0x68];
  f32 collision_radius; // 0xac
  char padb0[0x1f8 - 0xb0];
  u32 motion_flags; // 0x1f8
  u32 flags_low;    // 0x1fc
  char pad200[0x20c - 0x200];
  nuhspecial_s collision_special; // 0x20c
  char pad218[0x24a - 0x218];
  i16 supporting_platform_id; // 0x24a
  char pad24c[0x259 - 0x24c];
  u8 object_id; // 0x259
};
struct AIPACKET {
  char pad0[4];
  void *script; // 0x04
  void *state;  // 0x08
  char pad0c[0xa8 - 0x0c];
  AILOCATOR *locator; // 0xa8
  char pada8[0xcc - 0xac];
  AIPACKET *alternate_processor; // 0xcc
  char padd0[0x104 - 0xd0];
  nuvec_s movement_destination;   // 0x104
  f32 movement_stopping_distance; // 0x110
  nuvec_s movement_position;      // 0x114
  f32 mover_height;               // 0x120
  i16 inside_path_node;           // 0x124
  char pad126[0x138 - 0x126];
  u8 creature_index;    // 0x138
  u8 path_update_flag;  // 0x139
  u16 available_routes; // 0x13a
  u8 current_route;     // 0x13c
  u8 next_route;        // 0x13d
  char pad13e[0x14b - 0x13e];
  u8 movement_target_direction;              // 0x14b
  nuvec_s terrain_origin;                    // 0x14c
  AIPathInfoW path_info;                     // 0x158
  nuvec_s last_path_position;                // 0x174
  AIPATHNODE *goal_path_node;                // 0x180
  f32 movement_instruction_parameter;        // 0x184
  void *path_target;                         // 0x188
  AIPATHCNX *movement_target;                // 0x18c
  f32 antinode_timer;                        // 0x190
  AIPATHCNX *intersection_connection;        // 0x194
  AIPATHCNX *intersection_target_connection; // 0x198
  nuvec_s right_diversion;                   // 0x19c
  nuvec_s left_diversion;                    // 0x1a8
  char pad1b4[4];
  nuvec_s fallback_destination;   // 0x1b8
  f32 fallback_stopping_distance; // 0x1c4
  f32 movement_parameter;         // 0x1c8
  char pad1cc[4];
  AIPathInfoW fallback_path_info; // 0x1d0
  nuvec_s *movement_look_target;  // 0x1ec
  u32 flags;                      // 0x1f0
  u32 navigation_flags;           // 0x1f4
  f32 movement_target_radius;     // 0x1f8
  char pad1fc[4];
  i32 frame_state; // 0x200
  char pad204[0x210 - 0x204];
  f32 time_off_path; // 0x210
};

// GLOBAL: LEGOBATMAN 0x00ad691c
extern i32 (*AIRespawnOnPathFn)(APIOBJECT *);
// GLOBAL: LEGOBATMAN 0x0099e2bc
extern i32 new_retreat;
// GLOBAL: LEGOBATMAN 0x0099e374
extern i32 AIPathDefaultChecks;

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
// GLOBAL: LEGOBATMAN 0x0099e294
extern f32 ai_moveradius;
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuSpecialClear(nuhspecial_s *special);
void FUN_006b6c40(AISYS *system, APIOBJECT *object, AIPACKET *packet,
                  i32 checks, i32 ground);
void FUN_006a9f40(AISYS *system, AIPATH *path, AIPATHNODE *node);
void FUN_006b9ae0(AISYS *system, APIOBJECT *object, AIPACKET *packet,
                  AISCRIPTPROCESS_s *processor, f32 elapsed);
void AISysCharacterMovement(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                            i32 ground);

void FUN_006b8970(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                  i32 checks);
static void AIRetreatFromDestinationPath(AIPACKET *packet, AISYS *system,
                                         APIOBJECT *object, i32 checks);
void AISysCharacterSetPathCnx(AIPACKET *packet, nuvec_s *position,
                              AIPATHCNX *connection, i32 direction);
f32 AIPathNodeDistanceToPathNode(AIPATH *path, i32 from, i32 to, i32 route,
                                 u32 route_mask);
i32 WithinConnection(void *system, nuvec_s *position, AIPATH *path,
                     AIPATHCNX *connection, i32 direction, AIPATHCNX *exclude,
                     i32 route, i32 object_id, AIPathInfoW *info, f32 margin,
                     i32 flag);
u32 CalculateIntersection(void *system, AIPACKET *packet, APIOBJECT *object,
                          AIPATHCNX *current_connection,
                          AIPATHCNX *target_connection);
u32 NuRandInt(void);
static f32 AIPathFabs(f32 f) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

static f32 AIPathSafeDivide(f32 numerator, f32 denominator) {
  if (numerator == 0.0f || denominator == 0.0f) {
    return 0.0f;
  }
  return numerator / denominator;
}

// GLOBAL: LEGOBATMAN 0x0099e2c0
extern i32 g_aiSysNextGen;

// STUB: LEGOBATMAN 0x006ac1a0
// does not compile yet: C2065: 'AIPATH' : undeclared identifier
#if 0
// from saga-pc gameapi/aisysall.c
i32 AIMoveFindNearestSpecialRouteNode(AIPATH *path, NUVEC *destination, i32 *nearest_node, f32 *distance) {
    AIPATHNODELINK *routes = path->special_routes;
    f32 nearest = FLT_MAX;
    i32 node = -1;
    i32 index;
    f32 candidate;

    for (index = 0; index < path->special_route_count; ++index) {
        candidate = NuVecDistSqr(&path->nodes[routes[index].node_index].position, destination, NULL);
        if (candidate < nearest) {
            nearest = candidate;
            node = routes[index].node_index;
        }
    }
    if (node >= 0) {
        *nearest_node = node;
        *distance = nearest;
        return 1;
    }
    return 0;
}
#endif

struct nuvec_s;
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
struct Unk6ac930 {
  char pad0[0x24];
  f32 offset;
};

struct AIBugEntry_c240 {
  unsigned char count;
  char pad1[3];
  int **list;
};

struct AIBugTable_c240 {
  char pad0[0xc];
  AIBugEntry_c240 *entries;
};

struct AIBugCtx_c240 {
  char pad0[0x21c];
  AIBugTable_c240 *table;
};

struct AIBugNode_c240 {
  char pad0[0x7a];
  unsigned char count;
  char pad1[0x8c - 0x7b];
  short (*links)[2];
};

// STUB: LEGOBATMAN 0x006ac240
i32 AIBugSearchLinks(AIBugCtx_c240 *system, AIBugNode_c240 *path, int *target) {
  i32 index;
  i32 route_index;
  AIBugEntry_c240 *route;
  for (index = 0; index < path->count; ++index) {
    route_index = path->links[index][1];
    route = &system->table->entries[route_index];
    for (route_index = 0; route_index < route->count; ++index) {
      if (route->list[route_index] == target) {
        return 1;
      }
      if (AIBugSearchLinks(system, path, target)) {
        return 1;
      }
    }
  }
  return 0;
}

struct Unk6ac4a0Ptr {
  char pad0[0x10];
  u8 b10;
};
struct Unk6ac4a0Entry {
  char pad0[4];
  i32 i4, i8, ic;
  f32 f10;
  char pad14[0x28 - 0x14];
  u8 count;
  char pad29[0x34 - 0x29];
  Unk6ac4a0Ptr **ptrs;
  char pad38[0x5c - 0x38];
};
struct Unk6ac4a0Ctx {
  char pad0[0x7c];
  Unk6ac4a0Entry *entries;
};
struct Unk6ac4a0 {
  char pad0[0x143];
  u8 b143;
  char pad144[0x158 - 0x144];
  Unk6ac4a0Ctx *ctx;
  char pad15c[0x1b8 - 0x15c];
  i32 i1b8, i1bc, i1c0;
  f32 f1c4, f1c8;
  char pad1cc[4];
  i32 i1d0;
  Unk6ac4a0Ptr *p1d4;
  u8 b1d8;
  char pad1d9[3];
  i32 i1dc;
  f32 f1e0;
  i32 i1e4, i1e8;
  i32 Init();
};

struct nuvec_s;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
struct Unk6ac2b0Node {
  char pad0[0x10];
  u8 b10;
  char pad11[0x7a - 0x11];
  u8 b7a;
  char pad7b;
  u8 *p7c;
  char pad80[0x8c - 0x80];
  u8 (*p8c)[4];
};
struct Unk6ac2b0Obj {
  char pad0[0x142];
  u8 b142;
  u8 b143;
  char pad144[0x1f4 - 0x144];
  u32 f1f4;
};

// FUNCTION: LEGOBATMAN 0x006ac2b0
static void AIBugNearestNode(Unk6ac2b0Obj *o, Unk6ac2b0Node *n, nuvec_s *pos) {
  f32 best = 3.402823466e+38f;
  f32 d;
  i32 count = 4;
  if (n->b7a > 0 && (o->f1f4 & 4)) {
    u8(*links)[4] = n->p8c;
    if (o->b143 >= n->b10)
      o->b143 = 0xff;
    if (o->b142 >= n->b7a)
      o->b142 = 0;
    if (o->b143 < n->b10)
      best = NuVecDistSqr((nuvec_s *)(n->p7c + o->b143 * 0x5c + 4), pos, 0);
    i32 start = o->b142;
    do {
      if (o->b143 != o->b142) {
        d = NuVecDistSqr((nuvec_s *)(n->p7c + links[o->b142][0] * 0x5c + 4),
                         pos, 0);
        if (d < best) {
          best = d;
          o->b143 = links[o->b142][0];
        }
      }
      o->b142++;
      if (o->b142 > n->b7a)
        o->b142 = 0;
      if (--count <= 0)
        break;
    } while (o->b142 != start);
  } else {
    if (o->b143 >= n->b10)
      o->b143 = 0xff;
    if (o->b142 >= n->b10)
      o->b142 = 0;
    if (o->b143 < n->b10)
      best = NuVecDistSqr((nuvec_s *)(n->p7c + o->b143 * 0x5c + 4), pos, 0);
    do {
      d = NuVecDistSqr((nuvec_s *)(n->p7c + o->b142 * 0x5c + 4), pos, 0);
      if (d < best) {
        best = d;
        o->b143 = o->b142;
      }
      o->b142++;
      if (o->b142 > n->b10)
        o->b142 = 0;
      count--;
    } while (count > 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006ac4a0
i32 Unk6ac4a0::Init() {
  Unk6ac4a0Entry *e = &ctx->entries[b143];
  if (e->count != 0) {
    i1b8 = e->i4;
    i1bc = e->i8;
    i1c0 = e->ic;
    f1c4 = 0.0f;
    f1c8 = e->f10 - 1.0f > 1.0f ? e->f10 - 1.0f : 1.0f;
    memset(&i1d0, 0, 0x1c);
    i1d0 = (i32)ctx;
    p1d4 = e->ptrs[0];
    b1d8 = e->ptrs[0]->b10 == b143;
    f1e0 = e->ptrs[0]->b10 == b143 ? 0.0f : 1.0f;
    return 1;
  }
  return 0;
}

struct Unk6ac700Ctx {
  char pad0[0x10];
  u8 b10;
};
struct Unk6ac700 {
  char pad0[0x143];
  u8 b143;
  char pad144[0x158 - 0x144];
  Unk6ac700Ctx *ctx;
  char pad15c[0x1b8 - 0x15c];
  i32 i1b8;
  char pad1bc[0x1d0 - 0x1bc];
  Unk6ac700Ctx *i1d0;
  i32 i1d4;
  char pad1d8[0x1e8 - 0x1d8];
};

struct BugRouteNode6ac580 {
  char pad0[4];
  nuvec_s pos;
  char pad10[4];
  f32 f14;
  char pad18[0x30 - 0x18];
  u8 b30;
};
struct BugRouteLink6ac580 {
  u8 count;
  char pad1[3];
  i32 **list;
};
struct BugRouteMap6ac580 {
  char pad0[0xc];
  BugRouteLink6ac580 *links;
};
struct BugRouteCtx6ac580 {
  char pad0[0x21c];
  BugRouteMap6ac580 *map;
};
struct BugRouteGraph6ac580 {
  char pad0[0x7a];
  u8 count;
  char pad7b[0x7c - 0x7b];
  char *nodes;
  char pad80[0x8c - 0x80];
  struct {
    i16 a, link;
  } *table;
};
struct BugRoutePair6ac580 {
  char pad0[0x10];
  u8 a, b;
};
struct BugRouteObj6ac580 {
  char pad0[0xd0];
  struct {
    char pad0[0x5c];
    nuvec_s pos;
  } *inner;
  char padd4[0x158 - 0xd4];
  BugRouteGraph6ac580 *graph;
  BugRoutePair6ac580 *pair;
  char pad160[0x1b8 - 0x160];
  char b1b8[0x18];
  i32 *i1d0;
};
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void FUN_006a9670(void *o, i32 *p);
void FUN_006ac1a0(void *path, void *a, void *b);

// STUB: LEGOBATMAN 0x006ac580
i32 FUN_006ac580(BugRouteCtx6ac580 *ctx, BugRouteObj6ac580 *o) {
  BugRouteNode6ac580 *a =
      (BugRouteNode6ac580 *)(o->graph->nodes + o->pair->a * 0x5c);
  BugRouteNode6ac580 *b =
      (BugRouteNode6ac580 *)(o->graph->nodes + o->pair->b * 0x5c);
  i32 *node = 0;
  i32 i;
  f32 da = NuVecDistSqr(&o->inner->pos, &a->pos, 0) - a->f14;
  f64 dd = da;
  f32 db = NuVecDistSqr(&o->inner->pos, &b->pos, 0) - b->f14;
  if (db > dd) {
    a = b;
  }
  if (a->b30 < o->graph->count) {
    BugRouteLink6ac580 *l = &ctx->map->links[o->graph->table[a->b30].link];
    i32 n = l->count;
    for (i = 0; i < n; i++) {
      if (l->list[i] == o->i1d0) {
        FUN_006a9670(o, o->i1d0);
        return 1;
      }
    }
    f32 best = 3.4028234663852886e+38f;
    for (i = 0; i < l->count; i++) {
      f32 out[1];
      f32 val;
      FUN_006ac1a0(o->b1b8, out, &val);
      if (val < best) {
        best = val;
        node = l->list[i];
      }
    }
    if (node != 0) {
      FUN_006a9670(o, node);
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ac700
static i32 FUN_006ac700(Unk6ac700 *o) {
  if (o->ctx == o->i1d0 && o->i1d4 != 0) {
    return 0;
  }
  AIBugNearestNode((Unk6ac2b0Obj *)o, (Unk6ac2b0Node *)o->ctx,
                   (nuvec_s *)&o->i1b8);
  if (o->b143 < o->ctx->b10 && ((Unk6ac4a0 *)o)->Init()) {
    return 1;
  }
  return -1;
}

struct Unk6ac760Node {
  char pad0[8];
  int f8 : 5;
  char pad1[0x0c];
  Unk6ac760Node *next;
  int f1c : 9;
};
struct Unk6ac760Item {
  char pad0[4];
  nuvec_s pos;
  f32 radius;
  char pad1[0x20];
  int *tab;
  char pad2[0x24];
};
struct Unk6ac760Mgr {
  char pad0[0x7c];
  Unk6ac760Item *items;
};
struct Unk6ac760Ent {
  char pad0[0x14c];
  nuvec_s pos;
  Unk6ac760Mgr *mgr;
  int a15c;
  char pad2[0xbc];
  int count;
  int a220[15];
  int a25c[15];
};
extern "C++" Unk6ac760Node *NuListGetHead(void *list);
extern "C++" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x006ac760
int FUN_006ac760(void *list, Unk6ac760Ent *ent) {
  Unk6ac760Node *node = NuListGetHead(list);
  Unk6ac760Mgr *mgr = ent->mgr;
  Unk6ac760Node *prev;
  nuvec_s tmp;
  int idx = ent->count - 1;
  if (idx < 15) {
    ent->a220[idx] = node->f1c;
    ent->a25c[idx] = node->f8;
  }
  idx--;
  if (node->next) {
    prev = node;
    node = node->next;
    while (node) {
      if (idx < 15) {
        ent->a220[idx] = node->f1c;
        ent->a25c[idx] = node->f8;
      }
      idx--;
      if (ent->mgr && !node->next) {
        double lim = mgr->items[node->f1c].radius + 2.0;
        if (NuVecDist(&mgr->items[node->f1c].pos, &ent->pos, &tmp) < lim) {
          ent->a15c = mgr->items[node->f1c].tab[node->f8];
          return prev->f1c;
        }
        return node->f1c;
      }
      prev = node;
      node = node->next;
    }
  }
  {
    double lim = mgr->items[node->f1c].radius + 2.0;
    if (NuVecDist(&mgr->items[node->f1c].pos, &ent->pos, &tmp) < lim) {
      ent->a15c = mgr->items[node->f1c].tab[node->f8];
      return -1;
    }
    return NuListGetHead(list)->f1c;
  }
}

// FUNCTION: LEGOBATMAN 0x006ac930
f32 FUN_006ac930(Unk6ac930 *obj, nuvec_s *a, nuvec_s *b) {
  struct {
    f32 x, y, z;
  } d;
  return NuVecDist(a, b, (nuvec_s *)&d) + obj->offset;
}

struct Unk6ad660Vec {
  i32 x, y, z;
};
struct Unk6ad660Inner {
  char pad0[0x5c];
  Unk6ad660Vec pos;
};
struct Unk6ad660Src {
  char pad0[0xd0];
  Unk6ad660Inner *inner;
  char padd4[0x13a - 0xd4];
  u16 w13a;
  char pad13c[0x158 - 0x13c];
  char b158[0x1b8 - 0x158];
  Unk6ad660Vec v1b8;
  char pad1c4[0x1d4 - 0x1c4];
  i32 i1d4;
  char pad1d8[0x1fc - 0x1d8];
  i32 i1fc;
};
struct Unk6ad660Dst {
  void *p0;
  i32 i4;
  Unk6ad660Vec v8;
  Unk6ad660Vec v14;
  u16 w20;
  i32 i24;
};

struct Unk6acb00Link {
  char pad0[8];
  int f : 5;
  char pad0c[0x18 - 0xc];
  Unk6acb00Link *next;
  int idx : 9;
};
struct Unk6acb00Entry {
  char pad0[0x28];
  unsigned char count;
  char pad29[0x34 - 0x29];
  int **ptrs;
  char pad38[0x5c - 0x38];
};
struct Unk6acb00Ctx {
  char pad0[0x7c];
  Unk6acb00Entry *entries;
};
struct Unk6acb00Hdr;
Unk6acb00Link *NuListGetHead(Unk6acb00Hdr *list);

struct BPNode;
struct BPLink {
  char pad0[0x1c];
  int idx : 9;
};
struct BPNode {
  char pad0[0x18];
  BPLink *link;
  int idx : 9;
};
struct BPEnt {
  char pad0[4];
  nuvec_s pos;
  f32 f10;
  char pad14[0x5c - 0x14];
};
struct BPCtx {
  char pad0[0x7c];
  BPEnt *ents;
};
struct BPSrc {
  char pad0[0x18];
  BPNode *node;
  int idx : 9;
};
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecMag(nuvec_s *v);

// STUB: LEGOBATMAN 0x006ac960
f32 FUN_006ac960(BPSrc *p, BPCtx *ctx) {
  BPNode *a = p->node;
  if (a && a->link) {
    nuvec_s v1, v2;
    v1.x = ctx->ents[a->link->idx].pos.x - ctx->ents[a->idx].pos.x;
    v1.y = ctx->ents[a->link->idx].pos.y - ctx->ents[a->idx].pos.y;
    v1.z = ctx->ents[a->link->idx].pos.z - ctx->ents[a->idx].pos.z;
    v2.x = ctx->ents[p->idx].pos.x - ctx->ents[a->idx].pos.x;
    v2.y = ctx->ents[p->idx].pos.y - ctx->ents[a->idx].pos.y;
    v2.z = ctx->ents[p->idx].pos.z - ctx->ents[a->idx].pos.z;
    NuVecNorm(&v1, &v1);
    NuVecNorm(&v2, &v2);
    NuVecScale(&v1, &v1, ctx->ents[a->idx].f10);
    NuVecScale(&v2, &v2, ctx->ents[a->idx].f10);
    NuVecSub(&v1, &v1, &v2);
    f32 m = NuVecMag(&v1);
    return ctx->ents[a->idx].f10 * 2.0f - m;
  }
  return 0.0f;
}

// STUB: LEGOBATMAN 0x006acb00
i32 FUN_006acb00(Unk6acb00Hdr *list, int *target, Unk6acb00Ctx *ctx) {
  Unk6acb00Link *head = NuListGetHead(list);
  i32 count = 1;
  i32 carry = head->f;
  Unk6acb00Link *n;
  if (head->next) {
    i32 old = head->next->f;
    head->next->f = carry;
    carry = old;
    for (n = head->next; n; n = n->next) {
      count++;
      if (n->next) {
        old = n->next->f;
        n->next->f = carry;
        carry = old;
      }
    }
  }
  head = NuListGetHead(list);
  Unk6acb00Entry *entries = ctx->entries;
  Unk6acb00Entry *e = &entries[head->idx];
  i32 i = 0;
  if (e->count > i) {
    int **p = e->ptrs;
    do {
      if (*p == target) {
        head->f = 0;
        break;
      }
      i++;
      p++;
    } while (i < entries[head->idx].count);
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x006ad660
void FUN_006ad660(Unk6ad660Src *src, Unk6ad660Dst *dst) {
  dst->v8 = src->inner->pos;
  dst->i4 = src->i1d4;
  dst->v14 = src->v1b8;
  dst->p0 = src->b158;
  dst->w20 = src->w13a;
  dst->i24 = src->i1fc;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk6aecb0Self {
  u8 pad0[0x104];
  nuvec_s dest;
  f32 destw;
  u8 pad114[0x1b8 - 0x114];
  nuvec_s pos;
  f32 padc4;
  f32 range;
};
struct Unk6aecb0Tgt {
  u8 pad0[0x5c];
  nuvec_s pos;
};

struct Unk6ae750Self {
  u8 pad0[0x104];
  nuvec_s dest;
  f32 destw;
  u8 pad114[0x1b8 - 0x114];
  nuvec_s pos;
  f32 f1c4;
  f32 f1c8;
  u8 pad1cc[0x1f0 - 0x1cc];
  u32 flags;
};
i32 NuAtan2D(f32 dx, f32 dy);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAngAdd(i32 a, i32 b);
i32 NuAngSub(i32 a, i32 b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

struct Unk6acb00Hdr {
  i32 a;
  i32 b;
};
struct Unk6ad900Buf {
  u32 data[0x1fe0 / 4];
};
__int64 FUN_006acbe0(Unk6ad660Dst *dst, Unk6ad900Buf *buf);

// FUNCTION: LEGOBATMAN 0x006ad900
bool FUN_006ad900(Unk6ad660Src *src) {
  __int64 hdr;
  Unk6ad660Dst dst;
  Unk6ad900Buf buf;
  FUN_006ad660(src, &dst);
  memset(&buf, 0, sizeof(buf));
  hdr = FUN_006acbe0(&dst, &buf);
  return NuListGetHead((Unk6acb00Hdr *)&hdr) != 0;
}

struct Unk6addf0Ent {
  char pad0[4];
  nuvec_s pos;
  char pad1[0x14 - 0x10];
  f32 radius;
  char pad2[0x5c - 0x18];
};
struct Unk6addf0Sel {
  char pad0[0x10];
  u8 a;
  u8 b;
};
struct Unk6addf0Set {
  char pad0[0x7c];
  Unk6addf0Ent *ents;
};
struct Unk6addf0Obj {
  char pad0[0x104];
  i32 f104;
  i32 f108;
  i32 f10c;
  f32 f110;
  char pad1[0x158 - 0x114];
  Unk6addf0Set *set;
  Unk6addf0Sel *cur;
  char pad2[0x1b8 - 0x160];
  i32 f1b8;
  i32 f1bc;
  i32 f1c0;
  f32 f1c4;
  char pad3[0x1d4 - 0x1c8];
  Unk6addf0Sel *sel;
};
extern i32 g_ad437c;
extern i32 g_ad4380;
extern Unk6addf0Obj *g_ad4394[8];
void NuThreadSignalSend(i32 thread);

// STUB: LEGOBATMAN 0x006addf0
void FUN_006addf0(Unk6addf0Obj *self, Unk6addf0Obj *other, nuvec_s *p) {
  nuvec_s *pos = (nuvec_s *)((char *)p + 0x5c);
  Unk6addf0Sel *sel = other->sel;
  Unk6addf0Set *set = other->set;
  Unk6addf0Ent *base = set->ents;
  Unk6addf0Ent *e = &set->ents[sel->a];
  nuvec_s tmp;
  if (!(NuVecDistSqr(pos, &set->ents[sel->a].pos, &tmp) > e->radius) ||
      !(NuVecDistSqr(pos, &base[sel->b].pos, &tmp) > e->radius)) {
    goto B;
  }
  goto L;
B: {
  Unk6addf0Ent *f = &set->ents[sel->b];
  if (!(NuVecDistSqr(pos, &e->pos, &tmp) > f->radius))
    goto C;
  if (!(NuVecDistSqr(pos, &f->pos, &tmp) > f->radius))
    goto C;
}
L:
  if (self->cur != self->sel) {
    i32 i;
    i32 free = -1;
    for (i = 0; i < 8; i += 1) {
      Unk6addf0Obj *o = g_ad4394[i];
      if (o == 0 && free == -1)
        free = i;
      if (o == self)
        goto done;
    }
    if (free != -1) {
      g_ad4394[free] = self;
    } else {
      for (i = 0; i < 8; i += 1) {
        if (g_ad4394[i] == 0) {
          g_ad4394[i] = self;
          break;
        }
      }
      if (i >= 8)
        goto done;
    }
    g_ad4380 += 1;
  done:
    if (g_ad4380 > 0)
      NuThreadSignalSend(g_ad437c);
    return;
  }
C:
  if (self->sel)
    self->cur = self->sel;
  self->f104 = self->f1b8;
  self->f108 = self->f1bc;
  self->f10c = self->f1c0;
  self->f110 = self->f1c4;
}

// STUB: LEGOBATMAN 0x006adfc0
static void AIRetreatFromDestinationPath(AIPACKET *packet, AISYS *system,
                                         APIOBJECT *object, i32 checks) {
  nuvec_s difference;
  AIPATHCNX *connection;
  AIPATH *path;
  AIPATHCNX *destination_connection;
  f32 parameter;
  f32 destination_a;
  f32 destination_b;
  AIPATHNODE *node;
  f32 best_distance;
  i32 direction;
  f32 partial_distance;
  f32 candidate;
  f32 partial_distance_2;
  f32 candidate_2;
  i32 end_node;
  AIPATHNODE *node_2;
  i32 start;
  i32 index;
  AIPATHCNX *target;
  u8 old_direction;
  AIPATHNODE *node_3;
  i32 index_2;
  AIPATHCNX *target_2;
  i32 angle;
  i32 angle_2;

  connection = packet->path_info.connection;
  if (connection == 0 || packet->fallback_path_info.connection == 0 ||
      packet->path_info.path != packet->fallback_path_info.path) {
    return;
  }
  path = packet->path_info.path;
  destination_connection = packet->fallback_path_info.connection;
  if (connection == destination_connection) {
    AISysCharacterSetPathCnx(packet, &object->position, connection,
                             packet->path_info.distance <
                                 packet->fallback_path_info.distance);
  } else {
    best_distance = 0.0f;
    direction = 0;
    parameter = packet->path_info.distance;
    if (parameter > 1.0f) {
      parameter = 1.0f;
    } else if (parameter < 0.0f) {
      parameter = 0.0f;
    }
    partial_distance = AIPathFabs(parameter * connection->distance);
    partial_distance_2 = AIPathFabs((1.0f - parameter) * connection->distance);
    destination_a = AIPathFabs(destination_connection->distance *
                               packet->fallback_path_info.distance);
    destination_b = AIPathFabs((1.0f - packet->fallback_path_info.distance) *
                               destination_connection->distance);
    if (packet->current_route != 0xff &&
        (((u64)1 << packet->current_route) &
         (destination_connection->route_mask)) == 0) {
      node = &path->nodes[destination_connection->node_indices[0]];
      if (((u64)1 << packet->current_route) &
          (node->route_membership_mask & ~node->route_boundary_mask)) {
        destination_a = FLT_MAX;
      }
      node = &path->nodes[destination_connection->node_indices[1]];
      if (((u64)1 << packet->current_route) &
          (node->route_membership_mask & ~node->route_boundary_mask)) {
        destination_b = FLT_MAX;
      }
    }

    if ((packet->path_info.connection->traversal_flags[1] & 0x40000000) == 0) {
      candidate = AIPathNodeDistanceToPathNode(
                      path, packet->path_info.connection->node_indices[0],
                      destination_connection->node_indices[0],
                      packet->current_route, 0) +
                  partial_distance + destination_a;
      if (candidate > best_distance) {
        best_distance = candidate;
        direction = 1;
      }
      candidate = AIPathNodeDistanceToPathNode(
                      packet->path_info.path,
                      packet->path_info.connection->node_indices[0],
                      packet->fallback_path_info.connection->node_indices[1],
                      packet->current_route, 0) +
                  partial_distance + destination_b;
      if (candidate > best_distance) {
        best_distance = candidate;
        direction = 1;
      }
    }
    if ((packet->path_info.connection->traversal_flags[0] & 0x40000000) == 0) {
      candidate_2 = AIPathNodeDistanceToPathNode(
                        packet->path_info.path,
                        packet->path_info.connection->node_indices[1],
                        packet->fallback_path_info.connection->node_indices[0],
                        packet->current_route, 0) +
                    partial_distance_2 + destination_a;
      if (candidate_2 > best_distance) {
        best_distance = candidate_2;
        direction = 0;
      }
      candidate_2 = AIPathNodeDistanceToPathNode(
                        packet->path_info.path,
                        packet->path_info.connection->node_indices[1],
                        packet->fallback_path_info.connection->node_indices[1],
                        packet->current_route, 0) +
                    partial_distance_2 + destination_b;
      if (candidate_2 > best_distance) {
        direction = 0;
      }
    }
    AISysCharacterSetPathCnx(packet, &object->position,
                             packet->path_info.connection, direction);
  }

  connection = packet->path_info.connection;
  end_node = connection->node_indices[packet->path_info.direction == 0];
  packet->goal_path_node = &path->nodes[end_node];
  if (packet->movement_target != 0 &&
      packet->movement_target->node_indices[0] != end_node &&
      packet->movement_target->node_indices[1] != end_node) {
    packet->movement_target = 0;
  }
  if (packet->movement_target == 0) {
    node_2 = &packet->path_info.path->nodes[end_node];
    start = NuRandInt() % node_2->connection_count;
    connection = packet->path_info.connection;
    for (index = 0; index < node_2->connection_count; ++index) {
      packet->movement_target =
          node_2->connections[(index + start) % node_2->connection_count];
      target = packet->movement_target;
      if (target != connection &&
          (packet->current_route == 0xff ||
           (((u64)1 << packet->current_route) & (target->route_mask)) != 0 ||
           (((u64)1 << packet->current_route) &
            (node_2->route_boundary_mask)) != 0) &&
          target->traversal_flags[target->node_indices[0] != end_node] == 0) {
        break;
      }
      packet->movement_target = 0;
    }
  }
  if (packet->movement_target == 0) {
    old_direction = packet->path_info.direction;
    connection = packet->path_info.connection;
    end_node = connection->node_indices[old_direction];
    node_3 = &path->nodes[end_node];
    for (index_2 = 0; index_2 < node_3->connection_count; ++index_2) {
      packet->movement_target = node_3->connections[index_2];
      target_2 = packet->movement_target;
      if (target_2 != connection &&
          target_2->traversal_flags[target_2->node_indices[0] != end_node] ==
              0) {
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 old_direction == 0);
        connection = packet->path_info.connection;
        end_node = connection->node_indices[packet->path_info.direction == 0];
        packet->goal_path_node = &path->nodes[end_node];
        break;
      }
      packet->movement_target = 0;
    }
  }
  if (packet->movement_target != 0) {
    if (WithinConnection(
            system, &packet->terrain_origin, packet->path_info.path,
            packet->movement_target, checks, connection, packet->current_route,
            object->object_id, 0, object->collision_radius, 0) != 0) {
      AISysCharacterSetPathCnx(
          packet, &object->position, packet->movement_target,
          packet->movement_target->node_indices[0] != end_node);
      packet->goal_path_node =
          &path->nodes[packet->path_info.connection
                           ->node_indices[packet->path_info.direction == 0]];
      packet->movement_destination = packet->goal_path_node->position;
      packet->movement_target = 0;
      packet->movement_stopping_distance = 0.0f;
      return;
    }

    packet->movement_destination =
        packet->path_info.path
            ->nodes[packet->movement_target
                        ->node_indices[packet->movement_target_direction == 0]]
            .position;
    packet->movement_stopping_distance = 0.0f;
    if (CalculateIntersection(system, packet, object,
                              packet->path_info.connection,
                              packet->movement_target) == 0) {
      return;
    }
    if ((packet->flags & 0x40) != 0) {
      NuVecSub(&difference, &packet->left_diversion, &object->position);
      angle = NuAtan2D(difference.x, difference.z);
      NuVecSub(&difference, &packet->movement_destination, &object->position);
      angle_2 = NuAtan2D(difference.x, difference.z);
      if (NuAngSub(angle_2, angle) < 0) {
        packet->movement_destination = packet->left_diversion;
        return;
      }
    }
    if ((packet->flags & 0x20) != 0) {
      NuVecSub(&difference, &packet->right_diversion, &object->position);
      angle = NuAtan2D(difference.x, difference.z);
      NuVecSub(&difference, &packet->movement_destination, &object->position);
      angle_2 = NuAtan2D(difference.x, difference.z);
      if (NuAngSub(angle_2, angle) > 0) {
        packet->movement_destination = packet->right_diversion;
      }
    }
  } else {
    packet->movement_destination = packet->goal_path_node->position;
    packet->movement_stopping_distance = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006ae750
void FUN_006ae750(void *unused, Unk6ae750Self *self, Unk6aecb0Tgt *target,
                  f32 dist) {
  nuvec_s diff;
  nuvec_s tmp;
  f32 m;
  if (self->f1c8 < self->f1c4) {
    m = self->f1c4;
  } else {
    m = self->f1c8;
  }
  dist = m;
  NuVecSub(&diff, &target->pos, &self->pos);
  i32 ang = NuAtan2D(diff.x, diff.z);
  diff.x = 0.0f;
  diff.z = dist;
  NuVecRotateY(&diff, &diff, ang);
  NuVecAdd(&tmp, &self->pos, &diff);
  i32 ang2;
  if (self->flags & 0x200) {
    ang2 = NuAngSub(ang, 0x4000);
  } else {
    ang2 = NuAngAdd(ang, 0x4000);
  }
  diff.x = 0.0f;
  diff.y = 0.0f;
  diff.z = 0.5f;
  NuVecRotateY(&diff, &diff, ang2);
  NuVecAdd(&self->dest, &tmp, &diff);
  self->destw = 0.0f;
  self->flags |= 0x400;
}

// STUB: LEGOBATMAN 0x006ae860
void FUN_006ae860(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                  i32 checks) {
  NUVEC difference;
  i32 node_index;
  i32 node_index_2;
  AIPATHCNX *target;
  i32 start;
  i32 index;
  AIPATHNODE *node;
  AIPATHNODE *node_2;
  f32 distance;
  i32 angle;
  i32 angle_2;
  i32 destination_angle;
  u8 route;

  if (packet->movement_target != 0) {
    node_index = packet->path_info.connection
                     ->node_indices[packet->path_info.direction == 0];
    if (packet->movement_target->node_indices[0] != node_index &&
        packet->movement_target->node_indices[1] != node_index) {
      packet->movement_target = 0;
    }
  }
  if (packet->movement_target == 0) {
    node_index_2 = packet->path_info.connection
                       ->node_indices[packet->path_info.direction == 0];
    node = &packet->path_info.path->nodes[node_index_2];
    start = NuRandInt() % node->connection_count;
    for (index = 0; index < node->connection_count; ++index) {
      packet->movement_target =
          node->connections[(index + start) % node->connection_count];
      target = packet->movement_target;
      if (target != packet->path_info.connection) {
        if (packet->current_route == 0xff ||
            (((u64)1 << packet->current_route) & (target->route_mask)) != 0 ||
            (((u64)1 << packet->current_route) & (node->route_boundary_mask)) !=
                0) {
          if (target->node_indices[0] == node_index_2) {
            packet->movement_target_direction = 0;
          } else {
            packet->movement_target_direction = 1;
          }
          if (target->traversal_flags[packet->movement_target_direction] == 0) {
            break;
          }
        }
      }
      packet->movement_target = 0;
    }
  }
  if (packet->movement_target != 0) {
    packet->flags |= 0x80000;
    if (WithinConnection(system, &packet->terrain_origin,
                         packet->path_info.path, packet->movement_target,
                         checks, packet->path_info.connection,
                         packet->current_route, object->object_id, 0,
                         object->collision_radius, 0) != 0) {
      AISysCharacterSetPathCnx(packet, &object->position,
                               packet->movement_target,
                               packet->movement_target_direction);
      packet->goal_path_node =
          &packet->path_info.path
               ->nodes[packet->path_info.connection
                           ->node_indices[packet->path_info.direction == 0]];
      packet->movement_stopping_distance = 0.0f;
      packet->movement_destination = packet->goal_path_node->position;
      packet->movement_target = 0;
    } else {
      packet->movement_destination =
          packet->path_info.path
              ->nodes[packet->movement_target->node_indices
                          [packet->movement_target_direction == 0]]
              .position;
      packet->movement_stopping_distance = 0.0f;
      if (CalculateIntersection(system, packet, object,
                                packet->path_info.connection,
                                packet->movement_target) != 0) {
        if ((packet->flags & 0x40) != 0) {
          NuVecSub(&difference, &packet->left_diversion, &object->position);
          angle = NuAtan2D(difference.x, difference.z);
          NuVecSub(&difference, &packet->movement_destination,
                   &object->position);
          destination_angle = NuAtan2D(difference.x, difference.z);
          if (NuAngSub(destination_angle, angle) < 0) {
            packet->movement_destination = packet->left_diversion;
            return;
          }
        }
        if ((packet->flags & 0x20) != 0) {
          NuVecSub(&difference, &packet->right_diversion, &object->position);
          angle_2 = NuAtan2D(difference.x, difference.z);
          NuVecSub(&difference, &packet->movement_destination,
                   &object->position);
          destination_angle = NuAtan2D(difference.x, difference.z);
          if (NuAngSub(destination_angle, angle_2) > 0) {
            packet->movement_destination = packet->right_diversion;
          }
        }
      }
    }
  } else {
    node_2 = &packet->path_info.path
                  ->nodes[packet->path_info.connection
                              ->node_indices[packet->path_info.direction == 0]];
    distance =
        NuVecXZDistSqr(&object->position, &node_2->position, &difference);
    if (distance < node_2->radius_squared) {
      AISysCharacterSetPathCnx(packet, &object->position,
                               packet->path_info.connection,
                               packet->path_info.direction == 0);
      node_2 =
          &packet->path_info.path
               ->nodes[packet->path_info.connection
                           ->node_indices[packet->path_info.direction == 0]];
      packet->goal_path_node = node_2;
    }
    packet->movement_destination = node_2->position;
    packet->movement_stopping_distance = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006aecb0
void FUN_006aecb0(void *unused, Unk6aecb0Self *self, Unk6aecb0Tgt *target) {
  nuvec_s diff;
  f32 d;
  if (self->range > 0.0f && (d = NuVecDistSqr(&self->pos, &target->pos, &diff),
                             d < self->range * self->range)) {
    self->dest = target->pos;
    self->destw = 0.0f;
  } else {
    self->dest = self->pos;
    self->destw = 0.0f;
  }
}

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

// STUB: LEGOBATMAN 0x006aed60
void Unk6aed60(Unk6aecb0Self *self, Unk6aecb0Tgt *target) {
  nuvec_s tmp;
  self->dest = target->pos;
  self->destw = 0.0f;
  switch (*(u32 *)((u8 *)self + 0x1f0) & 7) {
  case 1:
  case 6:
  case 7:
    self->dest = self->pos;
    self->destw = self->padc4;
    break;
  case 2:
    NuVecSub(&tmp, &target->pos, &self->pos);
    NuVecNorm(&tmp, &tmp);
    NuVecScale(&tmp, &tmp, self->range);
    NuVecAdd(&self->dest, &target->pos, &tmp);
    self->destw = self->padc4;
    break;
  }
  *(u32 *)((u8 *)self + 0x1f0) &= 0xfffffff8;
}

struct Unk006aefa0 {
  int count;
  char *items;
  int list[4];
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

// STUB: LEGOBATMAN 0x006aefa0
void FUN_006aefa0(Unk006aefa0 *p) {
  if (p) {
    p->list[0] = p->list[1] = p->list[2] = p->list[3] = 0;
    memset(p->items, 0, p->count * 0x30);
    for (int i = 0; i < p->count; i++) {
      NuListAppend((NULISTHDR *)p->list, (NULISTLNK *)(p->items + i * 0x30));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006af110
extern "C" i32 AiSysIsCurrentPlatform(char *name) {
  if (!g_aiSysNextGen &&
      (NuStrICmp(name, "CURRGEN") == 0 || NuStrICmp(name, "CURRENTGEN") == 0))
    return 1;
  if (g_aiSysNextGen && NuStrICmp(name, "NEXTGEN") == 0)
    return 1;
  if (!g_aiSysNextGen && NuStrICmp(name, "PC") == 0)
    return 1;
  if (g_aiSysNextGen && NuStrICmp(name, "PC_HIRES") == 0)
    return 1;
  return 0;
}

i32 NewShadowOnPlatform(void);

extern i32 geom;

extern i32 g_unk00ad6954;
extern i32 g_unk00ad6958;
extern i32 g_unk00ad695c;
extern i32 g_unk00ad6960;

struct Unk6af250Inner {
  char pad0[0xa8];
  int time;
};
struct Unk6af250Ret {
  int pad0;
  Unk6af250Inner *inner;
};
struct Unk6af250Obj {
  char pad0[0x234];
  int time;
};
struct Unk6af250Arg {
  char pad0[0x10];
  signed char count;
  char pad11[3];
  unsigned char *a14;
  unsigned char *a18;
};
extern Unk6af250Ret *(*g_unk00ad6944)(int);

// STUB: LEGOBATMAN 0x006af1a0
unsigned int FUN_006af1a0(const char *s) {
  int len = NuStrLen(s);
  int padded;
  if (len > 0x20) {
    len = 0x20;
  }
  padded = len <= 4      ? 4
           : len <= 8    ? 8
           : len <= 0xc  ? 0xc
           : len <= 0x10 ? 0x10
           : len <= 0x18 ? 0x18
                         : 0x20;
  unsigned int h = 0x1505;
  for (int i = 0; i < len; i++) {
    char c = s[i];
    int v = (c >= 'a' && c <= 'z') ? c - 0x20 : c;
    h = h * 0x4f + v;
  }
  if (len < padded) {
    padded -= len;
    do {
      h = h * 0x4f + 0x20;
    } while (--padded != 0);
  }
  return h;
}

// FUNCTION: LEGOBATMAN 0x006af250
void FUN_006af250(Unk6af250Obj *obj, Unk6af250Arg *arg) {
  int i;
  Unk6af250Arg *arg_local = arg;

  if (arg_local && g_unk00ad6944) {
    i = 0;
    if (arg_local->count > i) {
      do {
        int id = (unsigned char)i[arg_local->a18];
        if ((unsigned char)id != 0xff && (unsigned char)id != 0x80) {
          unsigned char v = -1;
          unsigned char *temp10;
          Unk6af250Ret *r = g_unk00ad6944(id);
          if (r && r->inner && r->inner->time) {
            v = (r->inner->time - obj->time) / 68;
          }
          temp10 = arg_local->a14;
          if (v != temp10[i]) {
            unsigned char *temp15;
            temp15 = arg_local->a18;
            temp15[i] = 0xff;
          }
        }
        ++i;
      } while (i < arg_local->count);
    }
  }
}

struct Unk6af2e0Inner {
  char pad0[0xa8];
  void *a8;
};
struct Unk6af2e0Ent {
  char pad0[4];
  Unk6af2e0Inner *inner;
  char pad8[0x251];
  unsigned char b259;
};
struct Unk6af2e0Obj {
  char pad0[0x234];
  char *arr;
};
extern "C++" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C++" int NuCameraSphereCulled(nuvec_s *v, f32 r, numtx_s *m);
extern numtx_s numtx_identity;

// FUNCTION: LEGOBATMAN 0x006af2e0
void FUN_006af2e0(Unk6af2e0Obj *obj, Unk6af250Arg *arg, Unk6af2e0Ent *ent,
                  f32 r, nuvec_s *pos, nuvec_s *pos2, f32 radius, int flag) {
  f32 best = (f32)3.4028234663852886e+38;
  int bi = -1;
  f32 rsq;
  nuvec_s tmp;
  int i;
  if (arg && ent && ent->inner && pos) {
    if (r > 0.0f) {
      best = r * r;
    }
    if (flag) {
      FUN_006af250((Unk6af250Obj *)obj, arg);
    }
    for (i = 0; i < arg->count; i++) {
      if (flag && arg->a18[i] != 0xff) {
        continue;
      }
      char *item = obj->arr + arg->a14[i] * 0x44;
      f32 d;
      if (radius != 0.0f && !NuCameraSphereCulled((nuvec_s *)(item + 0x10),
                                                  radius, &numtx_identity)) {
        continue;
      }
      d = NuVecDistSqr(pos, (nuvec_s *)(item + 0x10), &tmp);
      if (d < best) {
        best = d;
        bi = i;
      }
      if (pos2) {
        d = NuVecDistSqr(pos2, (nuvec_s *)(item + 0x10), &tmp);
        if (d < best) {
          best = d;
          bi = i;
        }
      }
    }
    if (bi != -1) {
      ent->inner->a8 = obj->arr + arg->a14[bi] * 0x44;
      arg->a18[bi] = ent->b259;
    }
  }
}
// FUNCTION: LEGOBATMAN 0x006af480
void FUN_006af480(Unk6af2e0Obj *obj, Unk6af250Arg *arg, Unk6af2e0Ent *ent,
                  f32 r, nuvec_s *pos, nuvec_s *pos2, f32 radius, int flag) {
  f32 best = 0.0f;
  int bi = -1;
  nuvec_s tmp;
  int i;
  if (arg && ent && ent->inner) {
    if (flag) {
      FUN_006af250((Unk6af250Obj *)obj, arg);
    }
    for (i = 0; i < arg->count; i++) {
      if (flag && arg->a18[i] != 0xff) {
        continue;
      }
      char *item = obj->arr + arg->a14[i] * 0x44;
      f32 d;
      if (radius != 0.0f && !NuCameraSphereCulled((nuvec_s *)(item + 0x10),
                                                  radius, &numtx_identity)) {
        continue;
      }
      d = NuVecDistSqr(pos, (nuvec_s *)(item + 0x10), &tmp);
      if (d > best) {
        if (pos2) {
          f32 d2 = NuVecDistSqr(pos2, (nuvec_s *)(item + 0x10), &tmp);
          if (d2 > best) {
            if (d > d2) {
              d = d2;
            }
            if (r == 0.0f || r * r > d) {
              best = d;
              bi = i;
            }
          }
        } else if (r == 0.0f || r * r > d) {
          best = d;
          bi = i;
        }
      }
    }
    if (bi != -1) {
      ent->inner->a8 = obj->arr + arg->a14[bi] * 0x44;
      arg->a18[bi] = ent->b259;
    }
  }
}

extern "C++" unsigned int NuRandInt(void);

// FUNCTION: LEGOBATMAN 0x006af620
void FUN_006af620(Unk6af2e0Obj *obj, Unk6af250Arg *arg, Unk6af2e0Ent *ent,
                  f32 r, nuvec_s *pos, f32 radius, int flag) {
  f32 best = (f32)3.4028234663852886e+38;
  nuvec_s tmp;
  int n;
  int i;
  int pick;
  if (arg && ent && ent->inner) {
    if (!pos) {
      pos = (nuvec_s *)((char *)ent + 0x5c);
    }
    if (r > 0.0f) {
      best = r * r;
    }
    if (flag) {
      FUN_006af250((Unk6af250Obj *)obj, arg);
    }
    n = 0;
    for (i = 0; i < arg->count; i++) {
      if (flag && arg->a18[i] != 0xff) {
        continue;
      }
      char *item = obj->arr + arg->a14[i] * 0x44;
      if (radius != 0.0f && !NuCameraSphereCulled((nuvec_s *)(item + 0x10),
                                                  radius, &numtx_identity)) {
        continue;
      }
      if (NuVecDistSqr(pos, (nuvec_s *)(item + 0x10), &tmp) <= best) {
        n++;
      }
    }
    if (n) {
      pick = NuRandInt() % n;
      n = 0;
      for (i = 0; i < arg->count; i++) {
        if (flag && arg->a18[i] != 0xff) {
          continue;
        }
        char *item = obj->arr + arg->a14[i] * 0x44;
        if (NuVecDistSqr(pos, (nuvec_s *)(item + 0x10), &tmp) <= best) {
          if (pick == n) {
            ent->inner->a8 = item;
            arg->a18[i] = ent->b259;
            return;
          }
          n++;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006af800
void SetUnk00ad6954(i32 v) { g_unk00ad6954 = v; }

// FUNCTION: LEGOBATMAN 0x006af810
void SetUnk00ad6958(i32 v) { g_unk00ad6958 = v; }

// FUNCTION: LEGOBATMAN 0x006af820
void SetUnk00ad695c(i32 v) { g_unk00ad695c = v; }

// FUNCTION: LEGOBATMAN 0x006af830
void SetUnk00ad6960(i32 v) { g_unk00ad6960 = v; }

struct BugPitPos {
  f32 x, y, z;
};
struct BugPitCyl {
  char pad0[4];
  f32 cx;
  char pad1[4];
  f32 cz;
  char pad2[4];
  f32 radius;
  f32 ymin;
  char pad3[4];
  f32 ymax;
};

// FUNCTION: LEGOBATMAN 0x006af840
i32 BugPitPosInCylinder(BugPitPos *pos, BugPitCyl *cyl) {
  if (!(pos->y > cyl->ymax) && !(pos->y < cyl->ymin)) {
    f32 dx = pos->x - cyl->cx;
    f32 dz = pos->z - cyl->cz;
    dz = dz * dz + dx * dx;
    if (dz < cyl->radius) {
      return 1;
    }
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOBATMAN 0x006af900
i32 AITerrShadowOnPlatform(void) {
  i32 platform = -1;
  if (geom == 0) {
    platform = NewShadowOnPlatform();
  }
  return platform;
}

struct BugPitVec3 {
  f32 x, y, z;
};
struct BugPitPointList {
  char pad0[8];
  BugPitVec3 *points;
};
struct __declspec(align(16)) BugPitVec4 {
  BugPitVec3 v;
  f32 w;
};

struct BugPitUnused {
  BugPitVec4 tmp;
};

f32 NuRandFloat(void);
extern const double g_unk_008510a8;

// STUB: LEGOBATMAN 0x006af920
f32 FUN_006af920(f32 lo, f32 hi) {
  f32 r = NuRandFloat();
  f32 a = lo;
  f32 b = hi;
  hi = hi - lo + g_unk_008510a8;
  hi = a + r * hi;
  hi = hi > a ? hi : a;
  hi = hi < b ? hi : b;
  return hi;
}

struct BugPitLerpVec {
  f32 x, y, z;
};

struct BugPitPoly4 {
  f32 x, y, z, w;
};

// FUNCTION: LEGOBATMAN 0x006b00e0
i32 FUN_006b00e0(BugPitPoly4 *v, i32 n, BugPitLerpVec *p) {
  f32 px = p->x;
  f32 pz = p->z;
  i32 c = 0;
  i32 cnt = n - 1;
  if (cnt > 0) {
    i32 i = cnt;
    do {
      if ((v[0].x < px && v[1].x >= px) || (v[0].x > px && v[1].x <= px)) {
        if (v[0].z >= pz && v[1].z >= pz) {
          c++;
        } else if (v[0].z >= pz || v[1].z >= pz) {
          f32 a = px - v[0].x;
          f32 b = v[1].x - v[0].x;
          f32 t;
          if (a != 0.0f && b != 0.0f) {
            t = a / b;
          } else {
            t = 0.0f;
          }
          f32 z = (v[1].z - v[0].z) * t + v[0].z;
          if (z >= pz) {
            c++;
          }
        }
      }
      v++;
    } while (--i != 0);
  }
  return c & 1;
}

// FUNCTION: LEGOBATMAN 0x006b0230
void BugPitVecLerp(BugPitLerpVec *out, BugPitLerpVec *a, BugPitLerpVec *b,
                   f32 t) {
  __declspec(align(16)) BugPitLerpVec d;
  d.x = b->x - a->x;
  d.y = b->y - a->y;
  d.z = b->z - a->z;
  d.x *= t;
  d.y *= t;
  d.z *= t;
  out->x = a->x + d.x;
  out->y = d.y + a->y;
  out->z = a->z + d.z;
}

struct BugPitSeq {
  char pad[0x34];
  int count;
  char pad2[0x80 - 0x38];
  int field80;
};
void FUN_006b0560(BugPitLerpVec *out, BugPitLerpVec *arr, f32 t, int n, int c);

void FUN_006b02a0(BugPitLerpVec *out, BugPitLerpVec *p, f32 t, int c);

// STUB: LEGOBATMAN 0x006b0560
void FUN_006b0560(BugPitLerpVec *out, BugPitLerpVec *arr, f32 t, int n, int c) {
  int i = (int)t;
  f32 fi = (f32)i;
  t -= fi;
  f32 f = t;
  char *p = (char *)arr;
  if (i <= 0) {
    BugPitVecLerp(out, arr, (BugPitLerpVec *)(p + 16), f + fi);
    return;
  }
  if (i >= n - 1) {
    BugPitLerpVec *e = (BugPitLerpVec *)(p + n * 16);
    int k = i - n + 1;
    BugPitVecLerp(out, (BugPitLerpVec *)((char *)e - 16), e, (f32)k + f);
    return;
  }
  FUN_006b02a0(out, (BugPitLerpVec *)(p + i * 16 - 16), f, c);
}

extern const f64 g_unk008510a8;
void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

struct BugPitFrame {
  nuvec_s tangent;
  f32 w;
  f32 up[4];
  nuvec_s side;
  f32 pad2c;
  BugPitLerpVec pos;
};

// STUB: LEGOBATMAN 0x006b0660
int BugPitSeqFrame(BugPitSeq *p, f32 t, BugPitFrame *out, int c) {
  if (t < 0.0f) {
    t = 0.0f;
  }
  FUN_006b0560((BugPitLerpVec *)&out->pos, (BugPitLerpVec *)p->field80, t,
               p->count - 1, c);
  __declspec(align(16)) BugPitPoly4 a;
  BugPitPoly4 b;
  FUN_006b0560((BugPitLerpVec *)&a, (BugPitLerpVec *)p->field80,
               (f32)(t - g_unk008510a8), p->count - 1, c);
  FUN_006b0560((BugPitLerpVec *)&b, (BugPitLerpVec *)p->field80,
               (f32)(t + g_unk008510a8), p->count - 1, c);
  a.x = b.x - a.x;
  a.y = b.y - a.y;
  a.z = b.z - a.z;
  NuVecNorm(&out->tangent, (nuvec_s *)&a);
  out->w = 1.0f;
  BugPitPoly4 u;
  u.x = 0.0f;
  u.y = 1.0f;
  u.z = 0.0f;
  u.w = 1.0f;
  *(BugPitPoly4 *)out->up = u;
  NuVecCross(&out->side, &out->tangent, (nuvec_s *)out->up);
  return 1;
}

// STUB: LEGOBATMAN 0x006b07c0
int BugPitSeqEval(BugPitSeq *p, f32 t, int a, int c) {
  if (t < 0.0f) {
    t = 0.0f;
  }
  int cnt = p->count;
  int n = cnt - 1;
  f32 nf = (f32)n;
  if (t > nf) {
    t = nf - 0.00001;
  }
  FUN_006b0560((BugPitLerpVec *)a, (BugPitLerpVec *)p->field80, t, n, c);
  return 1;
}

// STUB: LEGOBATMAN 0x006b0870
void BugPitGetPoint(BugPitPointList *list, i32 unused, i32 index,
                    BugPitVec4 *out, i32 count) {
  BugPitVec4 tmp;
  if (index >= 0 && index < count) {
    out->v = list->points[index];
    out->w = 0.0f;
  } else {
    out->v.x = 0.0f;
    out->v.y = 0.0f;
    out->v.z = 0.0f;
    out->w = 1.0f;
  }
}

f32 NuPlnDist(BugPitVec4 *p, BugPitVec4 *v);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);

struct Unk6b10f0 {
  BugPitVec4 planes[5];
  i32 Clip(BugPitVec4 *point, nuvec_s *dir, f32 *tmin, f32 *tmax);
};

// FUNCTION: LEGOBATMAN 0x006b10f0
i32 Unk6b10f0::Clip(BugPitVec4 *point, nuvec_s *dir, f32 *tmin, f32 *tmax) {
  for (i32 i = 0; i < 5; i++) {
    f32 dist = NuPlnDist(&planes[i], point);
    f32 denom = NuVecDot(dir, (nuvec_s *)&planes[i]);
    if (denom != 0.0f) {
      f32 t = -dist / denom;
      if (denom < 0.0f) {
        if (t > *tmin) {
          *tmin = t;
        }
      } else {
        if (t < *tmax) {
          *tmax = t;
        }
      }
    }
  }
  return *tmax >= *tmin;
}

struct Unk6b15b0 {
  f32 f[12];
  int a;
  int b;
  unsigned int bit0 : 1;
  unsigned int bits1 : 15;
  unsigned int bits2 : 16;
  int c;
  char blob[0x40];
  int d[6];
  Unk6b15b0 &operator=(const Unk6b15b0 &o);
};

// FUNCTION: LEGOBATMAN 0x006b15b0
Unk6b15b0 &Unk6b15b0::operator=(const Unk6b15b0 &o) {
  f[0] = o.f[0];
  f[1] = o.f[1];
  f[2] = o.f[2];
  f[3] = o.f[3];
  f[4] = o.f[4];
  f[5] = o.f[5];
  f[6] = o.f[6];
  f[7] = o.f[7];
  f[8] = o.f[8];
  f[9] = o.f[9];
  f[10] = o.f[10];
  f[11] = o.f[11];
  a = o.a;
  b = o.b;
  bit0 = o.bit0;
  bits1 = o.bits1;
  bits2 = o.bits2;
  c = o.c;
  for (int i = 0; i < 0x40; i++) {
    blob[i] = o.blob[i];
  }
  d[0] = o.d[0];
  d[1] = o.d[1];
  d[2] = o.d[2];
  d[3] = o.d[3];
  d[4] = o.d[4];
  d[5] = o.d[5];
  return *this;
}

struct AIBugPitPropCell {
  unsigned char pad0[0x10];
  float threshold;
  AIBugPitPropCell *target;
  AIBugPitPropCell *n0;
  AIBugPitPropCell *n1;
  AIBugPitPropCell *n2;
  AIBugPitPropCell *n3;
  int dist;
  unsigned char pad2c[4];
};

struct AIBugPitGridProp : AIBugPitGridBase {
  AIBugPitPropCell *cells;
  void Propagate(float limit);
};

struct AIBugPitInitCell {
  float x;
  float y;
  float z;
  float w;
  int pad10;
  int f14;
  AIBugPitInitCell *n[4];
};

struct AIBugPitOwnerView {
  char pad0[0xf8];
  float groundY;
};

struct AIBugPitGridInit : AIBugPitGridBase {
  AIBugPitInitCell *cells;
  char pad28[0x40 - 0x28];
  AIBugPitOwnerView *owner;
  void InitCells();
};

struct AIBugPitRangeObj {
  char pad0[0x20];
  float dx, dy, dz;
  char pad2c[4];
  float px, py, pz;
};

struct AIBugPitRangeView {
  char pad0[0xd0];
  float x, y, z;
  char padDC[0xf4 - 0xdc];
  int f4;
  char padF8[0x108 - 0xf8];
  float maxDistSq;
  float minDot;
  float maxDot;
  void CheckRange(AIBugPitRangeObj *o);
};

void Unk_006a10a0(void);

struct __declspec(align(16)) AIBugPitRangeVec {
  float x, y, z;
};

// STUB: LEGOBATMAN 0x006b19c0
void AIBugPitRangeView::CheckRange(AIBugPitRangeObj *o) {
  f4 = 1;
  if (o == 0)
    Unk_006a10a0();
  if (maxDistSq != 0.0f) {
    AIBugPitRangeVec d;
    d.x = x - o->px;
    d.y = y - o->py;
    d.z = z - o->pz;
    float s = d.x * d.x + d.y * d.y + d.z * d.z;
    if (s > maxDistSq)
      f4 = 0;
  }
  if (minDot != -1000.0) {
    AIBugPitRangeVec d;
    d.x = x - o->px;
    d.y = y - o->py;
    d.z = z - o->pz;
    float s = o->dy * d.y + o->dx * d.x + o->dz * d.z;
    if (s < minDot)
      f4 = 0;
  }
  if (maxDot != -1000.0) {
    AIBugPitRangeVec d;
    d.x = x - o->px;
    d.y = y - o->py;
    d.z = z - o->pz;
    float s = o->dy * d.y + o->dx * d.x + o->dz * d.z;
    if (s > maxDot)
      f4 = 0;
  }
}

// STUB: LEGOBATMAN 0x006b1bc0
void AIBugPitGridInit::InitCells() {
  AIVec v = *(AIVec *)this;
  v.z += cellSize * 0.5;
  v.y = owner->groundY;
  int h = height;
  int w = width;
  for (int j = 0; j < h; j++) {
    v.x = originX + cellSize * 0.5;
    AIBugPitInitCell *c = &cells[j * w];
    for (int i = 0; i < w; i++) {
      c->x = v.x;
      c->y = v.y;
      c->z = v.z;
      c->w = v.w;
      c->f14 = 0;
      c->n[0] = 0;
      c->n[1] = 0;
      c->n[2] = 0;
      c->n[3] = 0;
      if (j > 0)
        c->n[0] = &cells[(j - 1) * w + i];
      if (i < w - 1)
        c->n[1] = &cells[j * w + i + 1];
      if (j < h - 1)
        c->n[2] = &cells[(j + 1) * w + i];
      if (i > 0)
        c->n[3] = &cells[j * w + i - 1];
      v.x += cellSize;
      c++;
    }
    v.z += cellSize;
  }
}

// STUB: LEGOBATMAN 0x006b1d30
void AIBugPitGridProp::Propagate(float limit) {
  AIBugPitPropCell *c = cells;
  for (int z = 0; z < height; z++) {
    for (int x = 0; x < width; x++, c++) {
      c->target = 0;
      if (!(c->threshold > limit)) {
        c->dist = 10;
        if (c->n0 != 0 && c->n0->dist < c->dist) {
          c->dist = c->n0->dist;
          c->target = c->n0->target ? c->n0->target : c->n0;
        }
        if (c->n1 != 0 && c->n1->dist < c->dist) {
          c->dist = c->n1->dist;
          c->target = c->n1->target ? c->n1->target : c->n1;
        }
        if (c->n2 != 0 && c->n2->dist < c->dist) {
          c->dist = c->n2->dist;
          c->target = c->n2->target ? c->n2->target : c->n2;
        }
        if (c->n3 != 0 && c->n3->dist < c->dist) {
          c->dist = c->n3->dist;
          c->target = c->n3->target ? c->n3->target : c->n3;
        }
        c->dist += 1;
      } else {
        c->dist = 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006b24d0
void AIBugPitGridBase::CellOf(int index, int *ix, int *iz) {
  int q = index / width;
  *iz = q;
  *ix = index - q * width;
}

// FUNCTION: LEGOBATMAN 0x006b21d0
void AIBugPitGrid48::WorldToCell(const AIVec *pos, int *ix, int *iz) {
  AIVec d;
  d.x = pos->x - originX;
  d.z = pos->z - originZ;
  float s = invCellSize;
  d.x *= s;
  d.z *= s;
  *ix = (int)d.x;
  *iz = (int)d.z;
}

// FUNCTION: LEGOBATMAN 0x006b22d0
void AIBugPitGrid32::WorldToCell(const AIVec *pos, int *ix, int *iz) {
  AIVec d;
  d.x = pos->x - originX;
  d.z = pos->z - originZ;
  float s = invCellSize;
  d.x *= s;
  d.z *= s;
  *ix = (int)d.x;
  *iz = (int)d.z;
}

// FUNCTION: LEGOBATMAN 0x006b2250
int AIBugPitGrid48::IndexOf(int ix, int iz) {
  if (clamp) {
    int cx;
    int cz;
    if (ix < 0)
      cx = 0;
    else if (ix > width - 1)
      cx = width - 1;
    else
      cx = ix;
    if (iz < 0)
      cz = 0;
    else if (iz > height - 1)
      cz = height - 1;
    else
      cz = iz;
    return width * cz + cx;
  }
  if (ix >= 0 && ix < width && iz >= 0 && iz < height)
    return width * iz + ix;
  return cellCount - 1;
}

// FUNCTION: LEGOBATMAN 0x006b2350
int AIBugPitGrid32::IndexOf(int ix, int iz) {
  if (clamp) {
    int cx;
    int cz;
    if (ix < 0)
      cx = 0;
    else if (ix > width - 1)
      cx = width - 1;
    else
      cx = ix;
    if (iz < 0)
      cz = 0;
    else if (iz > height - 1)
      cz = height - 1;
    else
      cz = iz;
    return width * cz + cx;
  }
  if (ix >= 0 && ix < width && iz >= 0 && iz < height)
    return width * iz + ix;
  return cellCount - 1;
}

// FUNCTION: LEGOBATMAN 0x006b2500
AIVec AIBugPitGrid48::CellCenter(int ix, int iz) {
  AIVec v;
  v.x = (float)((ix + 0.5) * cellSize + originX);
  v.y = 1.0f;
  v.z = (float)((iz + 0.5) * cellSize + originZ);
  return v;
}

// FUNCTION: LEGOBATMAN 0x006b2580
AIVec AIBugPitGrid32::CellCenter(int ix, int iz) {
  AIVec v;
  v.x = (float)((ix + 0.5) * cellSize + originX);
  v.y = 1.0f;
  v.z = (float)((iz + 0.5) * cellSize + originZ);
  return v;
}

// FUNCTION: LEGOBATMAN 0x006b25f0
void AIBugPitBufferA::Free() {
  g_memPool->Free(data, size, 0);
  data = 0;
}

// FUNCTION: LEGOBATMAN 0x006b2630
void AIBugPitBufferB::Free() {
  g_memPool->Free(data, size, 0);
  data = 0;
}

#include "../../../nu2api/nucore/common.h"
#include <stdio.h>

struct AISYS_s;

// GLOBAL: LEGOBATMAN 0x0099e290
extern i32 ai_usepackfile;

i32 NuFileSize(char *path);
void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                    i32 alignment);
void AIScriptLoadAllPakFile(void *pak, char *path, VARIPTR *buf,
                            VARIPTR *buf_end, AISYS_s *sys);

struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
};

i32 NuFParGetWord(struct nufpar_s *parser);
void NuFParSuspend(struct nufpar_s *parser);
void NuFParResume(struct nufpar_s *parser);
struct AISCRIPT_s;
void AIScriptOpenPakFileParse(AISCRIPT_s **script, void *pak, char *name,
                              char *path, VARIPTR *buf, VARIPTR *buf_end);

// also annotated in gameapi/ai/aiscript_unk.cpp (same TU: 0x6a19a0..0x6b3370)
// GLOBAL: LEGOBATMAN 0x00ad44f0
extern VARIPTR *load_buff;
// GLOBAL: LEGOBATMAN 0x00ad44f4
extern VARIPTR *load_endbuff;
// GLOBAL: LEGOBATMAN 0x00ad44f8
extern AISCRIPT_s *load_aiscript;
// GLOBAL: LEGOBATMAN 0x00ad4518
extern char *load_path;
// GLOBAL: LEGOBATMAN 0x00ad451c
extern void *load_pakfile;

struct XCondNode {
  char pad0[8];
  char *name;
  char list[1];
};
struct XCondScript {
  char pad0[8];
  i32 f8;
  char pad0c[0x40];
  char macros[1];
};
struct XCondCur {
  char pad0[0x18];
  char *name;
};
i32 NuFParGetLine(struct nufpar_s *parser);
extern "C" char *NuStrChr(char *s, char c);
void AIScriptCopyConditions(void *src, void *dst, VARIPTR *buf,
                            VARIPTR *buf_end);
void FUN_006a10a0(...);
void FUN_006a10b0(...);
void FUN_006a10c0(...);
void FUN_006a1d90(struct nufpar_s *parser, i32 *idx);
void FUN_006a1c90(void *cond, struct nufpar_s *parser);
extern XCondCur *g_unk00ad44fc;
extern void *load_conditionshdr;
extern i32 g_unk00ad99dcb4;
extern char g_emptystr[];

// STUB: LEGOBATMAN 0x006b2aa0
void xConditions(struct nufpar_s *parser) {
  i32 complex_idx = 0;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0) {
      return;
    }
    if (NuStrICmp(parser->word_buf, "SetPlatform") == 0) {
      NuFParGetWord(parser);
      g_unk00ad99dcb4 = AiSysIsCurrentPlatform(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "EndPlatform") == 0) {
      g_unk00ad99dcb4 = 1;
    } else if (g_unk00ad99dcb4 != 0) {
      if (NuStrICmp(parser->word_buf, "IF") == 0) {
        FUN_006a1d90(parser, &complex_idx);
      } else if (NuStrICmp(parser->word_buf, "OnMacro") == 0) {
        XCondNode *macro;
        NuFParGetWord(parser);
        macro = (XCondNode *)NuListGetHead(
            (NULISTHDR *)((XCondScript *)load_aiscript)->macros);
        while (macro != 0) {
          if (NuStrICmp(macro->name, parser->word_buf) == 0) {
            AIScriptCopyConditions(macro->list, load_conditionshdr, load_buff,
                                   load_endbuff);
            FUN_006a1c90(NuListGetTail((NULISTHDR *)load_conditionshdr),
                         parser);
            break;
          }
          macro = (XCondNode *)NuListGetNext(
              (NULISTHDR *)((XCondScript *)load_aiscript)->macros,
              (NULISTLNK *)macro);
        }
        if (macro == 0) {
          if (g_unk00ad4524 == 1) {
            FUN_006a10b0(parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                         g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          } else {
            FUN_006a10a0(parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                         g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          }
        }
      } else if (NuStrChr(parser->word_buf, '{') == 0) {
        if (g_unk00ad4524 == 1) {
          FUN_006a10c0(((XCondScript *)load_aiscript)->f8,
                       g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
        } else {
          FUN_006a10a0(((XCondScript *)load_aiscript)->f8,
                       g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
        }
      }
    }
  }
}

struct XActMacro {
  char pad0[8];
  char *name;
  char actions[1];
};
struct XActAction {
  char pad0[8];
  char **params;
  i32 param_count;
  void *definition;
};
void FUN_006a28d0(void *src, void *dst, VARIPTR *buf, VARIPTR *buf_end);
i32 NuStrCmp(const char *a, const char *b);
void *XActFind(char *name);
void *XActAlloc(VARIPTR *buf, VARIPTR *buf_end, u32 size);
char *XActCopyString(char *str, VARIPTR *buf, VARIPTR *buf_end);
extern void *load_actionshdr;

// STUB: LEGOBATMAN 0x006b2d00
void xActions(struct nufpar_s *parser) {
  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "}") == 0) {
      return;
    }
    if (NuStrICmp(parser->word_buf, "SetPlatform") == 0) {
      NuFParGetWord(parser);
      g_unk00ad99dcb4 = AiSysIsCurrentPlatform(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "EndPlatform") == 0) {
      g_unk00ad99dcb4 = 1;
    } else if (g_unk00ad99dcb4 != 0) {
      if (NuStrICmp(parser->word_buf, "DoMacro") == 0) {
        XActMacro *macro;
        NuFParGetWord(parser);
        macro = (XActMacro *)NuListGetHead(
            (NULISTHDR *)((XCondScript *)load_aiscript)->macros);
        while (macro != 0) {
          if (NuStrICmp(macro->name, parser->word_buf) == 0) {
            FUN_006a28d0(macro->actions, load_actionshdr, load_buff,
                         load_endbuff);
            break;
          }
          macro = (XActMacro *)NuListGetNext(
              (NULISTHDR *)((XCondScript *)load_aiscript)->macros,
              (NULISTLNK *)macro);
        }
        if (macro == 0) {
          if (g_unk00ad4524 == 1) {
            FUN_006a10b0(parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                         g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          } else {
            FUN_006a10a0(parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                         g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          }
        }
      } else {
        char params[24][128];
        void *definition = XActFind(parser->word_buf);
        if (definition != 0) {
          i32 param_count;
          i32 i;
          XActAction *action = (XActAction *)XActAlloc(load_endbuff, load_buff,
                                                       sizeof(XActAction) + 4);
          if (action == 0) {
            continue;
          }
          NuListAppend((NULISTHDR *)load_actionshdr, (NULISTLNK *)action);
          action->definition = definition;
          param_count = 0;
          while (NuFParGetWord(parser) != 0) {
            if (NuStrCmp(parser->word_buf, "\\") == 0) {
              NuFParGetLine(parser);
            } else {
              NuStrCpy(params[param_count++], parser->word_buf);
            }
          }
          if (param_count != 0) {
            action->params = (char **)XActAlloc(load_endbuff, load_buff,
                                                param_count * sizeof(char *));
            if (action->params != 0) {
              action->param_count = param_count;
              for (i = 0; i < param_count; i++) {
                action->params[i] =
                    XActCopyString(params[i], load_buff, load_endbuff);
              }
            }
          }
        } else if (NuStrChr(parser->word_buf, '{') == 0) {
          if (g_unk00ad4524 == 1) {
            FUN_006a10b0(parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                         g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          } else {
            FUN_006a10a0(parser->word_buf, ((XCondScript *)load_aiscript)->f8,
                         g_unk00ad44fc ? g_unk00ad44fc->name : g_emptystr);
          }
        }
      }
    }
  }
}

// keyword "INCLUDE" in table 0x0099dce0
// FUNCTION: LEGOBATMAN 0x006b32f0
void xInclude(struct nufpar_s *parser) {
  VARIPTR *tmp_buf = load_buff;
  VARIPTR *tmp_buf_end = load_endbuff;
  AISCRIPT_s *tmp_script = load_aiscript;
  NuFParGetWord(parser);
  NuFParSuspend(parser);
  AIScriptOpenPakFileParse(&load_aiscript, load_pakfile, parser->word_buf,
                           load_path, load_buff, load_endbuff);
  NuFParResume(parser);
  load_buff = tmp_buf;
  load_endbuff = tmp_buf_end;
  load_aiscript = tmp_script;
}

struct LAPFpar {
  char pad0[0x910];
  char *word_buf;
};
struct LAPNode {
  char pad0[0xc];
  short f0c;
  char pad0e[0x32];
  u32 flags;
};
struct LAPSys {
  char pad0[0x228];
  char scripts[1];
};
extern "C" {
void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
i32 NuMemFileOpen(void *buf, i32 size, i32 mode);
i32 NuFilePakGetItem(void *pak, char *name);
i32 NuFilePakGetItemInfo(void *pak, i32 item, void **addr, i32 *size);
i32 NuFileOpen(char *path, i32 mode);
void NuFileClose(i32 file);
LAPFpar *NuFParOpen(i32 file);
void NuFParClose(LAPFpar *parser);
i32 NuFParGetLine(LAPFpar *parser);
i32 NuFParGetWord(LAPFpar *parser);
LAPNode *FUN_006b3690(char *name, VARIPTR *buf, VARIPTR *end, void *pak,
                      char *path);
i32 AIScriptBuildDerivedScript(LAPNode *script, VARIPTR *buffer, VARIPTR *end,
                               LAPSys *sys);
extern i32 ai_onlyusepackfile;
extern char global_aiscripts[];

extern NULISTHDR *g_unk00ad4508;

struct XRefScript {
  char pad0[8];
  char *name;
  char pad0c[4];
  char *return_state_name;
  char pad14[4];
  u32 flags;
  char conditions[8];
};

static void *XRefBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, u32 size) {
  void *ret = 0;
  if (buf != 0 && buf_end != 0) {
    if (buf->addr + size < buf_end->addr) {
      ret = (void *)((buf->addr + 15) & ~15);
      buf->addr = ((buf->addr + 15) & ~15) + size;
      memset(ret, 0, size);
    } else {
      FUN_006a10a0();
    }
  } else {
    FUN_006a10a0();
  }
  return ret;
}

static char *XRefCopyString(char *str, VARIPTR *buf, VARIPTR *buf_end) {
  char *dst = 0;
  if (str != 0) {
    u32 len = NuStrLen(str);
    if (len != 0) {
      dst = (char *)XRefBufferAlloc(buf, buf_end, len + 1);
      NuStrCpy(dst, str);
    }
  }
  return dst;
}

// STUB: LEGOBATMAN 0x006b3370
void xRefScript(struct nufpar_s *parser) {
  XRefScript *reference;
  VARIPTR saved_buffer;
  i32 done;

  if (g_unk00ad4508 == 0) {
    return;
  }
  VARIPTR *eb = load_endbuff;
  saved_buffer = *load_buff;
  reference = (XRefScript *)XRefBufferAlloc(load_buff, eb, 0x24);
  if (reference == 0) {
    return;
  }
  memset(reference, 0, 0x24);
  done = 0;
  while (!done && NuFParGetLine(parser) != 0) {
    while (!done && NuFParGetWord(parser) != 0) {
      char *cursor;
      if (NuStrICmp(parser->word_buf, "}") == 0) {
        done = 1;
      } else if ((cursor = NuStrIStr(parser->word_buf, "Script")) != 0) {
        cursor += 7;
        reference->name = XRefCopyString(cursor, load_buff, load_endbuff);
      } else if ((cursor = NuStrIStr(parser->word_buf, "ReturnState")) != 0) {
        cursor += 12;
        reference->return_state_name =
            XRefCopyString(cursor, load_buff, load_endbuff);
      } else if (NuStrICmp(parser->word_buf, "CONDITIONS") == 0) {
        load_conditionshdr = reference->conditions;
        condition_has_no_goto = 1;
        xConditions(parser);
        load_conditionshdr = 0;
        condition_has_no_goto = 0;
      } else if (NuStrIStr(parser->word_buf, "Source") != 0) {
        if (NuStrIStr(parser->word_buf, "Global") != 0) {
          reference->flags |= 1;
        } else if (NuStrIStr(parser->word_buf, "Level") != 0) {
          reference->flags |= 2;
        }
      }
    }
  }
  if (reference->name != 0) {
    if ((reference->flags & 3) == 0) {
      reference->flags |= 3;
    }
    NuListAppend(g_unk00ad4508, (NULISTLNK *)reference);
  } else {
    FUN_006a10b0();
    *load_buff = saved_buffer;
  }
}

void *AIStateFind(char *name, void *script);

// In-TU statics so VC8 emits the register conventions of the original: bodies
// copied from aiscript_unk.cpp (0x6a1a90, 0x6a2540) and saga (0x6a21a0).
struct nufpar_s *NuFParCreate(char *filename);
void NuFParDestroy(struct nufpar_s *parser);
i32 NuFParPushCom(struct nufpar_s *parser, void *commands);
i32 NuFParInterpretWord(struct nufpar_s *parser);
extern char g_unk0099dce0[];
// GLOBAL: LEGOBATMAN 0x00ad4520
extern i32 aiscript_const_curr;

static struct nufpar_s *PBOpenParser(void *pak, char *filename, char *path) {
  char script_name[64];
  char filepath[128];
  char *extension;
  i32 item;
  i32 size;
  void *data;
  i32 file;
  NuStrCpy(script_name, filename);
  extension = NuStrIStr(script_name, ".scp");
  if (extension != 0) {
    *extension = 0;
    sprintf(filepath, "%s\\%s", path, filename);
    if (pak != 0) {
      item = NuFilePakGetItem(pak, filename);
      if (item != 0) {
        NuFilePakGetItemInfo(pak, item, &data, &size);
        file = NuMemFileOpen(data, size, 0);
        if (file != 0) {
          return (struct nufpar_s *)NuFParOpen(file);
        }
        FUN_006a10c0(filename);
      } else if (g_unk00ad4524 == 1) {
        FUN_006a10c0(filename);
      } else {
        FUN_006a10a0(filename);
      }
      if (ai_onlyusepackfile != 0) {
        if (g_unk00ad4524 == 1) {
          FUN_006a10b0(filename);
        } else {
          FUN_006a10a0(filename);
        }
      }
    }
    return NuFParCreate(filepath);
  }
  return 0;
}

static void PBLoadBody(VARIPTR *buff, VARIPTR *endbuff, struct nufpar_s *parser,
                       AISCRIPT_s *script) {
  char *cur;
  if (script == 0) {
    return;
  }
  load_buff = buff;
  load_endbuff = endbuff;
  load_aiscript = script;
  aiscript_const_curr = 0;
  NuFParPushCom(parser, g_unk0099dce0);
  if (NuFParGetLine(parser) != 0) {
    cur = (char *)script + 0x44;
    do {
      NuFParGetWord(parser);
      g_unk00ad4508 = (NULISTHDR *)cur;
      NuFParInterpretWord(parser);
    } while (NuFParGetLine(parser) != 0);
  }
  load_buff = 0;
  load_endbuff = 0;
  load_aiscript = 0;
  g_unk00ad4508 = 0;
}

static char *PBCopyString(char *str, VARIPTR *buf, VARIPTR *buf_end) {
  char *dst = 0;
  if (str != 0) {
    u32 len = NuStrLen(str);
    if (len != 0) {
      void *ret = 0;
      u32 size = len + 1;
      if (buf != 0 && buf_end != 0) {
        if (buf->addr + size < buf_end->addr) {
          ret = (void *)((buf->addr + 15) & ~15);
          buf->addr = ((buf->addr + 15) & ~15) + size;
          memset(ret, 0, size);
        } else {
          FUN_006a10a0();
        }
      } else {
        FUN_006a10a0();
      }
      dst = (char *)ret;
      NuStrCpy(dst, str);
    }
  }
  return dst;
}

// STUB: LEGOBATMAN 0x006b3020
void AIScriptOpenPakFileParse(AISCRIPT_s **script_ref, void *pak,
                              char *filename, char *path, VARIPTR *buffer,
                              VARIPTR *end) {
  struct nufpar_s *parser = PBOpenParser(pak, filename, path);
  VARIPTR *final_end = end;
  char script_name[64];
  char *extension;
  AISCRIPT_s *script;
  if (parser != 0) {
    if (*script_ref == 0) {
      void *ret = 0;
      if (buffer != 0 && final_end != 0) {
        if (buffer->addr + 0x5c < final_end->addr) {
          ret = (void *)((buffer->addr + 15) & ~15);
          buffer->addr = ((buffer->addr + 15) & ~15) + 0x5c;
          memset(ret, 0, 0x5c);
        } else {
          FUN_006a10a0();
        }
      } else {
        FUN_006a10a0();
      }
      script = (AISCRIPT_s *)ret;
      *script_ref = script;
      if (script != 0) {
        memset(script, 0, 0x5c);
        NuStrCpy(script_name, filename);
        extension = NuStrIStr(script_name, ".scp");
        if (extension != 0) {
          *extension = 0;
        }
        (*script_ref)->name = PBCopyString(script_name, buffer, final_end);
      }
    }
    PBLoadBody(buffer, final_end, parser, *script_ref);
    NuFParDestroy(parser);
  } else if (g_unk00ad4524 == 1) {
    FUN_006a10b0(filename);
  } else {
    FUN_006a10a0(filename);
  }
}
struct BPInner {
  char pad0[0x20];
  char *name;
  void *state;
};

// STUB: LEGOBATMAN 0x006b3690
char *FUN_006b3690(char *path, void *pak, void *a1, void *a2, void *a3) {
  char *script = 0;
  load_path = path;
  load_pakfile = pak;
  AIScriptOpenPakFileParse((AISCRIPT_s **)&script, pak, (char *)a1, path,
                           (VARIPTR *)a2, (VARIPTR *)a3);
  load_path = 0;
  load_pakfile = 0;
  if (script != 0) {
    NULISTLNK *outer = NuListGetHead((NULISTHDR *)(script + 0x14));
    while (outer != 0) {
      char *o = (char *)outer;
      BPInner *in = (BPInner *)NuListGetHead((NULISTHDR *)(o + 8));
      while (in != 0) {
        in->state = AIStateFind(in->name, script);
        if (in->name != 0 && in->state == 0) {
          if (g_unk00ad4524 == 1) {
            FUN_006a10b0(in->name, *(void **)(script + 8),
                         *(void **)(o + 0x18));
          } else {
            FUN_006a10a0(in->name, *(void **)(script + 8),
                         *(void **)(o + 0x18));
          }
        }
        in = (BPInner *)NuListGetNext((NULISTHDR *)(o + 8), (NULISTLNK *)in);
      }
      NULISTLNK *other = NuListGetNext((NULISTHDR *)(script + 0x14), outer);
      while (other != 0) {
        if (NuStrICmp(*(char **)((char *)other + 0x18), *(char **)(o + 0x18)) ==
            0) {
          if (g_unk00ad4524 == 1) {
            FUN_006a10b0(*(void **)(o + 0x18), *(void **)(script + 8));
          } else {
            FUN_006a10a0(*(void **)(o + 0x18), *(void **)(script + 8));
          }
        }
        other = NuListGetNext((NULISTHDR *)(script + 0x14), other);
      }
      outer = NuListGetNext((NULISTHDR *)(script + 0x14), outer);
    }
  }
  return script;
}

// STUB: LEGOBATMAN 0x006b37e0
void AIScriptLoadAllPakFile(void *pak, char *path, VARIPTR *buffer,
                            VARIPTR *end_buffer, AISYS_s *sys_) {
  LAPSys *sys = (LAPSys *)sys_;
  char *scripts;
  LAPFpar *parser;
  i32 file;
  void *memfile;
  i32 memfile_size;
  i32 item_index;
  i32 file_count;
  i32 i;
  i32 done;
  char filepath[0x80];
  char script_files[0x80][0x18];
  LAPNode *script;

  file_count = 0;
  scripts = (sys != NULL) ? sys->scripts : global_aiscripts;
  file = 0;
  if (pak != NULL) {
    item_index = NuFilePakGetItem(pak, "script.txt");
    if (item_index != 0) {
      NuFilePakGetItemInfo(pak, item_index, &memfile, &memfile_size);
      file = NuMemFileOpen(memfile, memfile_size, 0);
      if (file == 0) {
        FUN_006a10c0();
      }
    } else if (g_unk00ad4524 == 1) {
      FUN_006a10c0();
    } else {
      FUN_006a10a0();
    }
    if (file == 0 && ai_onlyusepackfile == 1) {
      if (g_unk00ad4524 == 1) {
        FUN_006a10b0();
      } else {
        FUN_006a10a0();
      }
    }
  }

  if (file == 0) {
    sprintf(filepath, "%s\\script.txt", path);
    file = NuFileOpen(filepath, 0);
  }

  if (file != 0) {
    parser = NuFParOpen(file);
    if (parser != NULL) {
      while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrLen(parser->word_buf) > 15u) {
          FUN_006a10a0(parser->word_buf);
        }
        NuStrCpy(script_files[file_count], parser->word_buf);
        NuStrCat(script_files[file_count], ".scp");
        file_count++;
      }
      NuFParClose(parser);
    }
    NuFileClose(file);

    for (i = 0; i < file_count; i++) {
      script = FUN_006b3690(script_files[i], buffer, end_buffer, pak, path);
      if (script != NULL) {
        NuListAppend((NULISTHDR *)scripts, (NULISTLNK *)script);
        script->f0c = 0;
        if (sys != NULL) {
          script->flags |= 1u;
        }
      }
    }
  }

  if (sys != NULL) {
    done = 0;
    while (!done) {
      done = 1;
      script = (LAPNode *)NuListGetHead((Unk6acb00Hdr *)sys->scripts);
      while (script != NULL) {
        if (AIScriptBuildDerivedScript(script, buffer, end_buffer, sys) == 0) {
          done = 0;
        }
        script = (LAPNode *)NuListGetNext((NULISTHDR *)sys->scripts,
                                          (NULISTLNK *)script);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006b3a60
void AIScriptLoadAll(char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys) {
  void *pak;
  VARIPTR pak_start;
  char filepath[0x80];
  i32 pak_size;

  pak = 0;
  pak_start = *buf_end;

  if (ai_usepackfile) {
    sprintf(filepath, "%s\\ai.pak", path);

    pak_size = NuFileSize(filepath);
    if (pak_size > 0) {
      pak_start.addr = buf_end->addr - ((pak_size + 0x10) & ~0xf);
      pak = NuFilePakLoad(filepath, &pak_start, *buf_end, 0x10);
    }
  }

  AIScriptLoadAllPakFile(pak, path, buf, &pak_start, sys);
}

i32 AIScriptSetInterrupt(AISCRIPTPROCESS_s *processor, u8 priority, u8 id,
                         char *state_name, f32 time);

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
i32 NuRand(void *rand);

#define RESPAWN_LOCATOR(packet) (*(void **)((u8 *)(packet) + 0x1b4))

struct BugPitScanNode {
  char pad0[8];
  f32 value;
  char pad1[2];
  u8 flags;
  i8 slot;
  char pad2[2];
  char *str;
  char pad3[0xc];
  i32 field_1c;
};

i32 FUN_006b2650(void *a, void *proc, void *packet, void *node, i32 idx);
void FUN_006b3b20(void *list, void *packet, void *proc);

struct AICONDITION {
  NULISTLNK link;  // 0x00
  f32 param_value; // 0x08
  char pad0c;
  i8 param_index;           // 0x0d
  u16 flags;                // 0x0e
  char *complex_expression; // 0x10
  char pad14[0x1c - 0x14];
  void *definition; // 0x1c
  char pad20[4];
  AISTATE *next_state; // 0x24
};

i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor,
                 AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

// FUNCTION: LEGOBATMAN 0x006b3b20
static void FUN_006b3b20(NULISTHDR *conditions, AIPACKET_s *packet,
                         AISCRIPTPROCESS_s *processor, AICONDITION *condition,
                         i32 stack_index) {
  AICONDITION *remaining;

  if (processor->param_stack[stack_index].force_complex_eval != 0) {
    if (processor->param_stack[stack_index].is_first_time_state != 0) {
      remaining =
          (AICONDITION *)NuListGetNext(conditions, (NULISTLNK *)condition);
      while (remaining != NULL) {
        if ((remaining->flags & 8) != 0) {
          processor->param_stack[stack_index]
              .complex_params[remaining->param_index] = AIParamToFloatEx(
              packet, processor, remaining->complex_expression);
        }
        remaining = (AICONDITION *)NuListGetNext(conditions, &remaining->link);
      }
    }
    processor->param_stack[stack_index].force_complex_eval = 0;
  }
}

// STUB: LEGOBATMAN 0x006b3ba0
static AICONDITION *FUN_006b3ba0(i32 stack_index, AISYS_s *system,
                                 NULISTHDR *conditions, AIPACKET_s *packet,
                                 AISCRIPTPROCESS_s *processor) {
  AICONDITION *condition;

  if (processor != NULL && conditions != NULL) {
    condition = (AICONDITION *)NuListGetHead(conditions);
    while (condition != NULL) {
      if (condition->definition != NULL &&
          FUN_006b2650(system, processor, packet, condition, stack_index) !=
              0) {
        if ((condition->flags & 1) == 0) {
          break;
        }
      } else {
        while ((condition->flags & 1) != 0) {
          condition =
              (AICONDITION *)NuListGetNext(conditions, &condition->link);
          if (condition == NULL) {
            break;
          }
          if (processor->param_stack[stack_index].is_first_time_state != 0 &&
              (condition->flags & 8) != 0) {
            processor->param_stack[stack_index]
                .complex_params[condition->param_index] = AIParamToFloatEx(
                packet, processor, condition->complex_expression);
            condition->param_value =
                processor->param_stack[stack_index]
                    .complex_params[condition->param_index];
          }
        }
        if (condition == NULL) {
          break;
        }
      }
      condition = (AICONDITION *)NuListGetNext(conditions, &condition->link);
    }
    FUN_006b3b20(conditions, packet, processor, condition, stack_index);
    processor->param_stack[stack_index].is_first_time_state = 0;
    return condition;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006b4170
i32 Action_SetRespawnLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 elapsed) {
  struct AILOCATOR_s *locators[32];
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  if (first_time != 0) {
    RESPAWN_LOCATOR(packet) = processor->locator;
    i32 count = 0;
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "locator");
      if (value != NULL) {
        if (count < 32) {
          locators[count] = AIPathFindLocator(sys, value + 8);
          if (locators[count] != NULL)
            count++;
        }
      } else if (NuStrICmp(params[i], "clear") == 0) {
        RESPAWN_LOCATOR(packet) = NULL;
        return 1;
      }
    }
    if (count != 0)
      RESPAWN_LOCATOR(packet) = locators[NuRand(NULL) % count];
  }
  return 1;
}

// AISYS_s +0x21c
struct AIBLOCKPATHSYS_s {
  u8 path_count; // 0x00
  u8 pad1[8 - 1];
  void *active_path; // 0x08
};

#define BP_PATHSYS(sys) (*(AIBLOCKPATHSYS_s **)((u8 *)(sys) + 0x21c))

void AIPathCnxSetTemporaryBlock(void *path, char *from, char *to, i32 blocked);

struct UnkCnxView {
  u32 traversal_flags[2];
  u8 pad[8];
  u8 node_indices[2];
};
struct UnkNodeView {
  u8 pad[0x28];
  u8 connection_count;
  u8 pad2[0xb];
  UnkCnxView **connections;
  u8 pad3[0x5c - 0x38];
};
struct UnkPathView {
  u8 pad[0x7c];
  UnkNodeView *nodes;
};
UnkNodeView *AIPathFindNode(void *system, void *path, char *name);

// FUNCTION: LEGOBATMAN 0x006b4290
void AIPathCnxSetTemporaryBlock(void *p, char *from_name, char *to_name,
                                i32 blocked) {
  UnkPathView *path = (UnkPathView *)p;
  UnkNodeView *from;
  UnkNodeView *to;
  UnkCnxView *connection;
  i32 to_index;
  i32 index;
  i32 direction;
  if (path == 0 || from_name == 0 || to_name == 0) {
    return;
  }
  from = AIPathFindNode(0, path, from_name);
  to = AIPathFindNode(0, path, to_name);
  if (from == 0 || to == 0) {
    return;
  }
  to_index = to - path->nodes;
  for (index = 0; index < from->connection_count; index++) {
    if (from->connections[index]->node_indices[0] == to_index) {
      direction = 1;
    } else if (from->connections[index]->node_indices[1] == to_index) {
      direction = 0;
    } else {
      continue;
    }
    connection = from->connections[index];
    if (connection != 0) {
      if (blocked != 0) {
        connection->traversal_flags[direction] |= 0x80000000;
      } else {
        connection->traversal_flags[direction] &= ~0x80000000;
      }
    }
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x006b4350
i32 Action_BlockPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                     AIPACKET_s *packet, char **params, i32 param_count,
                     i32 first_time, f32 elapsed) {
  char *from = NULL;
  char *to = NULL;
  i32 blocked = 1;
  i32 both_ways = 0;
  if (sys != NULL && BP_PATHSYS(sys) != NULL &&
      BP_PATHSYS(sys)->path_count != 0 && first_time != 0) {
    for (i32 index = 0; index < param_count; ++index) {
      char *value = NuStrIStr(params[index], "from");
      if (value != NULL) {
        from = value + 5;
        continue;
      }
      value = NuStrIStr(params[index], "to");
      if (value != NULL)
        to = value + 3;
      else if (NuStrICmp(params[index], "bothways") == 0)
        both_ways = 1;
      else if (NuStrICmp(params[index], "FALSE") == 0)
        blocked = 0;
    }
    if (from != NULL && to != NULL) {
      AIPathCnxSetTemporaryBlock(BP_PATHSYS(sys)->active_path, from, to,
                                 blocked);
      if (both_ways)
        AIPathCnxSetTemporaryBlock(BP_PATHSYS(sys)->active_path, to, from,
                                   blocked);
    }
  }
  return 1;
}

struct AIPATHCNXOBS_s {
  u32 traversal_flags; // 0x00
  u8 pad4[0x16 - 4];
  u8 open; // 0x16
};

AIPATHCNXOBS_s *AIPathFindPathCnx(AISYS_s *sys, void *path, char *from,
                                  char *to, i32 *direction);

// active path +0x7c: nodes, radius at +0x10
#define BPPATH_RADIUS0(sys)                                                    \
  (*(f32 *)(*(u8 **)((u8 *)BP_PATHSYS(sys)->active_path + 0x7c) + 0x10))

// AIPATHCNX_s: lengths
struct AIPATHCNXLEN_s {
  u32 traversal_flags[2]; // 0x00
  u8 pad8[0x1c - 8];
  f32 horizontal_distance;     // 0x1c
  f32 max_horizontal_distance; // 0x20
};

// FUNCTION: LEGOBATMAN 0x006b4470
i32 Action_PathConnectionMaxLength(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                   AIPACKET_s *packet, char **params,
                                   i32 param_count, i32 first_time,
                                   f32 elapsed) {
  f32 length = 0.0f;
  char *to = NULL;
  char *from = NULL;
  if (sys != NULL && first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "from");
      if (value != NULL)
        from = value + 5;
      else if ((value = NuStrIStr(params[i], "to")) != NULL)
        to = value + 3;
      else if ((value = NuStrIStr(params[i], "length")) != NULL)
        length = AIParamToFloatEx(packet, processor, value + 7);
    }
    if (from != NULL && to != NULL) {
      i32 direction;
      AIPATHCNXLEN_s *connection = (AIPATHCNXLEN_s *)AIPathFindPathCnx(
          sys, BP_PATHSYS(sys)->active_path, from, to, &direction);
      if (connection != NULL) {
        connection->max_horizontal_distance = length;
        if (length == 0.0f) {
          connection->traversal_flags[0] &= ~0x08000000;
          connection->traversal_flags[1] &= ~0x08000000;
        } else if (connection->horizontal_distance >
                   length + BPPATH_RADIUS0(sys) + BPPATH_RADIUS0(sys)) {
          connection->traversal_flags[0] |= 0x08000000;
          connection->traversal_flags[1] |= 0x08000000;
        } else {
          connection->traversal_flags[0] &= ~0x08000000;
          connection->traversal_flags[1] &= ~0x08000000;
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b45a0
i32 Action_PathConnectionObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                  AIPACKET_s *packet, char **params,
                                  i32 param_count, i32 first_time,
                                  f32 elapsed) {
  char *from = NULL;
  char *to = NULL;
  i32 open = 0;
  if (sys != NULL && first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "from");
      if (value != NULL)
        from = value + 5;
      else if ((value = NuStrIStr(params[i], "to")) != NULL)
        to = value + 3;
      else if (NuStrICmp(params[i], "open") == 0)
        open = 1;
    }
    if (from != NULL && to != NULL) {
      i32 direction;
      AIPATHCNXOBS_s *connection =
          AIPathFindPathCnx(sys, NULL, from, to, &direction);
      if (connection != NULL && (connection->traversal_flags & 0x20000000) != 0)
        connection->open = open;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b4670
i32 Action_SetInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                        AIPACKET_s *packet, char **params, i32 param_count,
                        i32 is_first_time, f32 dt) {
  f32 time = 0.0f;
  u8 priority = 0;
  u8 id = 0;
  char *state_name = 0;
  char *value;
  if (is_first_time && processor != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if ((value = NuStrIStr(params[i], "priority")) != 0) {
        priority = (u8)AIParamToFloatEx(packet, processor, value + 9);
      } else if ((value = NuStrIStr(params[i], "id")) != 0) {
        id = (u8)AIParamToFloatEx(packet, processor, value + 3);
      } else if ((value = NuStrIStr(params[i], "state")) != 0) {
        state_name = value + 6;
      } else if ((value = NuStrIStr(params[i], "time")) != 0) {
        time = AIParamToFloatEx(packet, processor, value + 5);
      }
    }
    if (state_name != 0)
      AIScriptSetInterrupt(processor, priority, id, state_name, time);
  }
  return 1;
}

void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag,
                              void *context, u32 flags);

i32 NuStrCmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x006b47e0
i32 Action_ClearInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 is_first_time, f32 dt) {
  char *state_name = NULL;
  i32 i;
  char *value;

  if (is_first_time) {
    if (processor != NULL) {
      for (i = 0; i < param_count; i++) {
        value = NuStrIStr(params[i], "state");
        if (value != NULL) {
          state_name = value + 6;
        }
      }
      if (state_name != NULL && processor->interrupt_state != NULL &&
          NuStrCmp(state_name, processor->interrupt_state->name) == 0) {
        processor->interrupt_timer = 0.0f;
        processor->interrupt_priority = 0;
        processor->interrupt_id = 0;
        processor->interrupt_state = NULL;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b4f70
void AISysRegisterDefaultPathCnxTypes(void) {
  AISysRegisterPathCnxType("Permanent Block", "PermBlock", 0x40000000, 0, 0);
  AISysRegisterPathCnxType("Temporary Block", "Block", 0x80000000, 0, 0);
  AISysRegisterPathCnxType("Link Obstacle", "Obstacle", 0x20000000, 0, 1);
}

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
int NuStrNCpy(char *dst, const char *src, int n);

void *AISysLoadEx(void *buffer, void *buffer_end, int storage_size, void *scene,
                  char *directory, char *name, char *parameter,
                  char *directory2);

// FUNCTION: LEGOBATMAN 0x006b5db0
void *AISysLoad(void *buffer, void *buffer_end, int storage_size, void *scene,
                char *directory, char *name, char *parameter) {
  return AISysLoadEx(buffer, buffer_end, storage_size, scene, directory, name,
                     parameter, directory);
}

extern void FUN_006b7880(void *a, char *self, int c, int d);

// GLOBAL: LEGOBATMAN 0x0099e2b0
extern f32 AIPathConnectionMargin;

void AIPathNodeUpdatePos(void *, AIPATH *, AIPATHNODE *);

// STUB: LEGOBATMAN 0x006b5e00
static u32 CharacterTestPathCnx(AIPACKET *packet, AISYS *system,
                                APIOBJECT *object, AIPATHCNX *connection,
                                i32 direction, f32 *nearest_distance) {
  AIPATH *path;
  u32 flags;
  AIPATHCNX *current;
  AIPATHNODE *shared;
  AIPATHNODE *first;
  AIPATHNODE *second;
  f32 first_radius;
  i32 narrow;
  f32 second_radius;
  NUVEC delta;
  NUVEC local;
  NUVEC radial;
  f32 height_distance;
  f32 distance;
  f32 clearance;
  i32 node_index;
  i32 angle;
  NUVEC wall;
  f32 length;
  f32 denominator;
  f32 numerator;
  f32 fraction;
  f32 height;
  f32 minimum;
  f32 maximum;

  path = packet->path_info.path;
  if (connection->last_search_checksum != path->search_checksum &&
      path->nodes != NULL) {
    connection->last_search_checksum = path->search_checksum;
    if (*(void **)((u8 *)object + 0x54) != NULL) {
      flags = connection->traversal_flags[0] | connection->traversal_flags[1];
      if (flags != 0) {
        if (direction != -1) {
          flags = connection->traversal_flags[direction];
        }
        if (flags != 0 &&
            ((*(u32 *)((u8 *)packet + 0x1fc) & flags) == 0 ||
             (flags & (0x08000000 | 0x10000000 | 0x80000000)) != 0)) {
          return 0;
        }
      }
    }
    if ((object->flags_low & 0x80) == 0 && packet->current_route != 0xff &&
        ((u64)connection->route_mask & ((u64)1 << packet->current_route)) ==
            0) {
      current = packet->path_info.connection;
      if (current == NULL || current == connection) {
        return 0;
      }
      shared = NULL;
      if (current->node_indices[0] == connection->node_indices[0]) {
        shared = &path->nodes[current->node_indices[0]];
      } else if (current->node_indices[0] == connection->node_indices[1]) {
        shared = &path->nodes[current->node_indices[0]];
      } else if (current->node_indices[1] == connection->node_indices[0]) {
        shared = &path->nodes[current->node_indices[1]];
      } else if (current->node_indices[1] == connection->node_indices[1]) {
        shared = &path->nodes[current->node_indices[1]];
      }
      if (shared == NULL || ((u64)shared->route_boundary_mask &
                             ((u64)1 << packet->current_route)) == 0) {
        return 0;
      }
    }
    if (direction == -1) {
      direction = 0;
    }
    first = &path->nodes[connection->node_indices[0]];
    second = &path->nodes[connection->node_indices[1]];
    narrow = 0;
    if (first->radius > AIPathConnectionMargin + object->collision_radius) {
      first_radius = first->radius - object->collision_radius;
    } else {
      first_radius = first->radius;
      narrow = 1;
    }
    if (second->radius > AIPathConnectionMargin + object->collision_radius) {
      second_radius = second->radius - object->collision_radius;
    } else {
      second_radius = second->radius;
      narrow = 1;
    }
    if (first->has_special != 0 &&
        (path->updated_node_bits[connection->node_indices[0] / 8] &
         (1 << (connection->node_indices[0] % 8))) == 0) {
      AIPathNodeUpdatePos(system, path, first);
    }
    if (second->has_special != 0 &&
        (path->updated_node_bits[connection->node_indices[1] / 8] &
         (1 << (connection->node_indices[1] % 8))) == 0) {
      AIPathNodeUpdatePos(system, path, second);
    }

    delta.x = object->position.x - first->position.x;
    delta.z = object->position.z - first->position.z;

    NuVecRotateY(&local, &delta, -connection->rotation);

    if (connection->horizontal_distance <
        AIPathFabs(second_radius - first_radius)) {
      if (second_radius > first_radius) {
        first_radius = second_radius;
        first = second;
      }
      height_distance =
          AIPathFabs(first->position.y - packet->terrain_origin.y);
      distance = NuVecXZDist(&object->position, &first->position, &radial);

      if (packet->terrain_origin.y < first->min_height ||
          packet->terrain_origin.y > first->max_height) {
        clearance = distance - first_radius;
        clearance = height_distance > clearance ? height_distance : clearance;
      } else if (distance <= first_radius) {
        packet->path_info.narrow_path = narrow;
        packet->path_info.on_path = 1;
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        packet->last_path_position = object->position;
        node_index = first - path->nodes;
        path->inside_node_bits[node_index / 8] |= 1 << (node_index % 8);
        packet->inside_path_node = node_index;
        if (NuVecXZDistSqr(&object->position, &second->position, &radial) <=
            second_radius * second_radius) {
          node_index = second - path->nodes;
          path->inside_node_bits[node_index / 8] |= 1 << (node_index % 8);
          packet->inside_path_node = node_index;
        }
        return 1;
      } else {
        clearance = distance - first_radius;
      }
      if (clearance < *nearest_distance) {
        *nearest_distance = clearance;
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        if (distance <= first_radius) {
          packet->last_path_position.x = object->position.x;
          packet->last_path_position.z = object->position.z;
        } else {
          packet->last_path_position.x = radial.x * first_radius / distance;
          packet->last_path_position.x += first->position.x;
          packet->last_path_position.z = radial.z * first_radius / distance;
          packet->last_path_position.z += first->position.z;
        }
        packet->last_path_position.y = first->position.y;
        packet->inside_path_node = -1;
      }
      return 0;
    }

    angle = NuASin(
        NuFdiv(second_radius - first_radius, connection->horizontal_distance));
    wall = local;
    if (wall.x < 0.0f) {
      wall.x = -wall.x;
    }
    NuVecRotateY(&wall, &wall, -angle);
    length = NuSinApprox(angle + 0x4000) * connection->horizontal_distance;
    if (wall.z < 0.0f) {
      height_distance =
          AIPathFabs(first->position.y - packet->terrain_origin.y);
      distance = NuVecXZDist(&object->position, &first->position, &radial);

      if (packet->terrain_origin.y < first->min_height ||
          packet->terrain_origin.y > first->max_height) {
        clearance = distance - first_radius;
        clearance = height_distance > clearance ? height_distance : clearance;
      } else if (distance <= first_radius) {
        packet->path_info.narrow_path = narrow;
        packet->path_info.on_path = 1;
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        packet->last_path_position = object->position;
        path->inside_node_bits[connection->node_indices[0] / 8] |=
            1 << (connection->node_indices[0] % 8);
        packet->inside_path_node = connection->node_indices[0];
        return 1;
      } else {
        clearance = distance - first_radius;
      }
      if (clearance < *nearest_distance) {
        *nearest_distance = clearance;
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        if (distance <= first_radius) {
          packet->last_path_position.x = object->position.x;
          packet->last_path_position.z = object->position.z;
        } else {
          packet->last_path_position.x = radial.x * first_radius / distance;
          packet->last_path_position.x += first->position.x;
          packet->last_path_position.z = radial.z * first_radius / distance;
          packet->last_path_position.z += first->position.z;
        }
        packet->last_path_position.y = first->position.y;
        packet->inside_path_node = -1;
      }
    }
    if (wall.z > length) {
      height_distance =
          AIPathFabs(second->position.y - packet->terrain_origin.y);
      distance = NuVecXZDist(&object->position, &second->position, &radial);

      if (packet->terrain_origin.y < second->min_height ||
          packet->terrain_origin.y > second->max_height) {
        clearance = distance - second_radius;
        clearance = height_distance > clearance ? height_distance : clearance;
      } else if (distance <= second_radius) {
        packet->path_info.narrow_path = narrow;
        packet->path_info.on_path = 1;
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        packet->last_path_position = object->position;
        path->inside_node_bits[connection->node_indices[1] / 8] |=
            1 << (connection->node_indices[1] % 8);
        packet->inside_path_node = connection->node_indices[1];
        return 1;
      } else {
        clearance = distance - second_radius;
      }
      if (clearance < *nearest_distance) {
        *nearest_distance = clearance;
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        if (second_radius < distance) {
          packet->last_path_position.x = radial.x * second_radius / distance;
          packet->last_path_position.x += second->position.x;
          packet->last_path_position.z = radial.z * second_radius / distance;
          packet->last_path_position.z += second->position.z;
        } else {
          packet->last_path_position.x = object->position.x;
          packet->last_path_position.z = object->position.z;
        }
        packet->last_path_position.y = second->position.y;
        packet->inside_path_node = -1;
      }
    } else if (!(wall.z < 0.0f)) {
      if (first_radius > local.z) {
        height = first->position.y;
        minimum = first->min_height;
        maximum = first->max_height;
        if (local.z > connection->horizontal_distance - second_radius) {
          minimum = second->min_height < minimum ? second->min_height : minimum;
          maximum = second->max_height > maximum ? second->max_height : maximum;
        }
      } else if (local.z > connection->horizontal_distance - second_radius) {
        height = second->position.y;
        minimum = second->min_height;
        maximum = second->max_height;
      } else {
        denominator =
            connection->horizontal_distance - (first_radius + second_radius);
        numerator = local.z - first_radius;
        fraction = AIPathSafeDivide(numerator, denominator);
        height = second->position.y * fraction +
                 first->position.y * (1.0f - fraction);
        minimum = second->min_height * fraction +
                  first->min_height * (1.0f - fraction);
        maximum = second->max_height * fraction +
                  first->max_height * (1.0f - fraction);
      }
      height_distance = AIPathFabs(height - packet->terrain_origin.y);

      if (height_distance > 0.0f && (packet->terrain_origin.y < minimum ||
                                     packet->terrain_origin.y > maximum)) {
        clearance = wall.x - first_radius;
        clearance = height_distance > clearance ? height_distance : clearance;
      } else if (first_radius > wall.x) {
        packet->path_info.narrow_path = narrow;
        packet->path_info.on_path = 1;
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        packet->last_path_position = object->position;
        packet->inside_path_node = -1;
        if (first_radius > local.z) {
          if (NuVecXZDistSqr(&object->position, &first->position, &radial) <=
              first_radius * first_radius) {
            path->inside_node_bits[connection->node_indices[0] / 8] |=
                1 << (connection->node_indices[0] % 8);
            packet->inside_path_node = connection->node_indices[0];
          }
        } else if (local.z > length - second_radius) {
          if (NuVecXZDistSqr(&object->position, &second->position, &radial) <=
              second_radius * second_radius) {
            path->inside_node_bits[connection->node_indices[1] / 8] |=
                1 << (connection->node_indices[1] % 8);
            packet->inside_path_node = connection->node_indices[1];
          }
        }
        return 1;
      } else {
        clearance = wall.x - first_radius;
      }
      if (clearance < *nearest_distance) {
        *nearest_distance = clearance;
        AISysCharacterSetPathCnx(packet, &object->position, connection,
                                 direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        if (wall.x < first_radius) {
          packet->last_path_position.x = object->position.x;
          packet->last_path_position.z = object->position.z;
        } else {
          wall.x = first_radius;
          NuVecRotateY(&wall, &wall, angle);
          if (local.x < 0.0f) {
            wall.x = -wall.x;
          }
          NuVecRotateY(&wall, &wall, connection->rotation);
          packet->last_path_position.x = wall.x + first->position.x;
          packet->last_path_position.z = first->position.z + wall.z;
        }
        packet->last_path_position.y = first->position.y;
        packet->inside_path_node = -1;
      }
    }
  }
  return 0;
}

struct AIPATHSYS {
  u8 path_count;
  char pad1[3];
  AIPATH **paths;      // 0x04
  AIPATH *active_path; // 0x08
};
#define PSYS(s) ((AIPATHSYS *)(s)->path_sys)
#define PATHFLAGS(p) (*(u16 *)((u8 *)(p) + 0x166))

void FUN_006a9670(AIPACKET_s *packet, AIPATH *path);
i32 AIPathCheckExtents(AIPATH *, nuvec_s *);

// Statics with eax arguments: only emitted that way when defined in this TU.
static void AISysResetPathSearchConnectionChecks(AIPATH *path) {
  AIPATHNODE *node;
  i32 connection_index;
  if (path == 0 || path->nodes == 0 || path->node_count == 0) {
    return;
  }
  ++path->search_checksum;
  if (path->search_checksum == 0) {
    path->search_checksum = 1;
  }
  ++path->search_reset_node;
  if (path->search_reset_node >= path->node_count) {
    path->search_reset_node = 0;
  }
  node = &path->nodes[path->search_reset_node];
  for (connection_index = 0; connection_index < node->connection_count;
       ++connection_index) {
    node->connections[connection_index]->last_search_checksum = 0;
  }
}

// STUB: LEGOBATMAN 0x006b6c40
void FUN_006b6c40(AISYS *system, APIOBJECT *object, AIPACKET *packet,
                  i32 checks, i32 ground) {
  f32 nearest_distance_squared;
  u16 previous_flags;
  AIPATH *path;
  AIPATHCNX *current_connection;
  i32 current_direction;
  AIPATHNODE *first_node;
  AIPATHCNX *candidate;
  i32 candidate_direction;
  AIPATHNODE *second_node;
  i32 remaining_checks;
  AIPATHNODE *node;
  AIPATH *original_path;
  AIPATHCNX *original_connection;
  i32 original_direction;
  i32 position_inside_path_bounds;
  i32 connection_index;

  nearest_distance_squared = 3.402823466e+38f;

  previous_flags = PATHFLAGS(packet);
  PATHFLAGS(packet) =
      (previous_flags & ~(1 | 2 | 8)) | ((previous_flags & 1) << 1);

  if (system == 0 || system->path_sys == 0 || PSYS(system)->path_count == 0) {
    PATHFLAGS(packet) &= ~1;
    FUN_006a9670((AIPACKET_s *)packet, 0);
    packet->path_info.connection = 0;
    packet->next_route = 0;
    packet->current_route = 0xff;
    return;
  }

  path = packet->path_info.path;
  if (path == 0) {
    if ((packet->navigation_flags & 2) != 0) {
      FUN_006a9670((AIPACKET_s *)packet, PSYS(system)->paths[0]);
    } else {
      FUN_006a9670((AIPACKET_s *)packet, PSYS(system)->active_path);
    }
    packet->path_info.connection = 0;
    packet->current_route = 0xff;
    packet->next_route = 0;
    packet->path_info.next_check = 0;
    packet->path_info.path_index = 0;
  }
  path = packet->path_info.path;
  AISysResetPathSearchConnectionChecks(path);

  current_connection = packet->path_info.connection;
  if (current_connection != 0) {
    current_direction = packet->path_info.direction;
    if (CharacterTestPathCnx(packet, system, object, current_connection,
                             current_direction,
                             &nearest_distance_squared) != 0) {
      return;
    }

    if (!((object->flags_low & 0x80) != 0 ||
          (packet->path_target == 0 && packet->path_update_flag == 0 &&
           ground != 0))) {
      return;
    }

    path = packet->path_info.path;
    first_node =
        &path->nodes[current_connection->node_indices[current_direction]];
    for (connection_index = 0; connection_index < first_node->connection_count;
         ++connection_index) {
      candidate = first_node->connections[connection_index];
      if (candidate != current_connection) {
        candidate_direction =
            candidate->node_indices[0] !=
            current_connection->node_indices[current_direction];
        if (CharacterTestPathCnx(packet, system, object, candidate,
                                 candidate_direction,
                                 &nearest_distance_squared) != 0) {
          return;
        }
      }
    }

    path = packet->path_info.path;
    second_node =
        &path->nodes[current_connection->node_indices[current_direction == 0]];
    for (connection_index = 0; connection_index < second_node->connection_count;
         ++connection_index) {
      candidate = second_node->connections[connection_index];
      if (candidate != current_connection) {
        candidate_direction =
            candidate->node_indices[0] !=
            current_connection->node_indices[current_direction == 0];
        if (CharacterTestPathCnx(packet, system, object, candidate,
                                 candidate_direction,
                                 &nearest_distance_squared) != 0) {
          return;
        }
      }
    }
  }

  if ((packet->navigation_flags & 2) == 0) {
    path = packet->path_info.path;
    remaining_checks = checks;
    if (remaining_checks > path->node_count) {
      remaining_checks = path->node_count;
    }
    for (; remaining_checks > 0; --remaining_checks) {
      node = &packet->path_info.path->nodes[packet->path_info.next_check];
      for (connection_index = 0; connection_index < node->connection_count;
           ++connection_index) {
        if (CharacterTestPathCnx(packet, system, object,
                                 node->connections[connection_index], -1,
                                 &nearest_distance_squared) != 0) {
          return;
        }
      }
      path = packet->path_info.path;
      packet->path_info.next_check =
          (packet->path_info.next_check + 1) % path->node_count;
    }
    return;
  }

  original_direction = packet->path_info.direction;
  original_connection = packet->path_info.connection;
  original_path = packet->path_info.path;

  // MATCH-EXCEPTION: the original tests the u8 index against -1 (never true
  // after promotion) and then 0xff.
  if (packet->path_info.path_index == -1 ||
      packet->path_info.path_index == 0xff) {
    packet->path_info.path_index = original_path->index;
  }
  if (packet->path_info.path_index >= PSYS(system)->path_count) {
    packet->path_info.path_index = 0;
  }

  path = PSYS(system)->paths[packet->path_info.path_index];
  packet->path_info.path = path;
  if (packet->path_info.next_check >= path->node_count) {
    packet->path_info.next_check = 0;
  }
  AISysResetPathSearchConnectionChecks(path);

  position_inside_path_bounds = 0;
  for (remaining_checks = checks; remaining_checks > 0; --remaining_checks) {
    if (!position_inside_path_bounds) {
      position_inside_path_bounds =
          AIPathCheckExtents(packet->path_info.path, &object->position);
    }

    if (position_inside_path_bounds) {
      path = packet->path_info.path;
      node = &path->nodes[packet->path_info.next_check];
      for (connection_index = 0; connection_index < node->connection_count;
           ++connection_index) {
        if (CharacterTestPathCnx(packet, system, object,
                                 node->connections[connection_index], -1,
                                 &nearest_distance_squared) != 0) {
          return;
        }
      }
    }

    ++packet->path_info.next_check;
    if (packet->path_info.next_check < packet->path_info.path->node_count &&
        position_inside_path_bounds) {
      continue;
    }

    ++packet->path_info.path_index;
    packet->path_info.next_check = 0;
    if (packet->path_info.path_index >= PSYS(system)->path_count) {
      packet->path_info.path_index = 0;
    }

    path = PSYS(system)->paths[packet->path_info.path_index];
    packet->path_info.path = path;
    packet->path_info.connection = 0;
    packet->current_route = 0xff;
    packet->next_route = 0;
    AISysResetPathSearchConnectionChecks(packet->path_info.path);
    position_inside_path_bounds = 0;
  }

  packet->path_info.path = original_path;
  packet->path_info.connection = original_connection;
  packet->path_info.direction = original_direction;
}

// FUNCTION: LEGOBATMAN 0x006b8920
void FUN_006b8920(void *a, char *self, int c, int d) {
  int f1b8 = *(int *)(self + 0x1b8);
  int f1bc = *(int *)(self + 0x1bc);
  int f1c0 = *(int *)(self + 0x1c0);
  int *temp3;
  FUN_006b7880(a, self, c, d);
  *(int *)(self + 0x1b8) = f1b8;
  temp3 = (int *)(self + 0x1bc);
  *temp3 = f1bc;
  *(int *)(self + 0x1c0) = f1c0;
}

struct Unk6b8c30Self {
  char pad0[0x104];
  i32 i104;
  i32 i108;
  i32 i10c;
  f32 f110;
  char pad114[0x158 - 0x114];
  void *p158;
  void *p15c;
  char pad160[0x1f0 - 0x160];
  u32 flags;
};
struct Unk6b8c30Tgt {
  char pad0[0x5c];
  i32 i5c;
  i32 i60;
  i32 i64;
};
void FUN_006ae860(void *a, Unk6b8c30Self *self, Unk6b8c30Tgt *tgt, int d);
void FUN_006b8b40(void *a, Unk6b8c30Self *self, Unk6b8c30Tgt *tgt, int d);
void FUN_006aed60(Unk6b8c30Tgt *tgt);

// FUNCTION: LEGOBATMAN 0x006b8970
void FUN_006b8970(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                  i32 checks) {
  nuvec_s difference;
  f32 distance;
  nuvec_s position;
  nuvec_s path_position;
  AIPathInfoW path_info;

  distance = NuVecXZDist(&object->position, &packet->fallback_destination,
                         &difference);
  if (distance == 0.0f) {
    difference.x = packet->movement_parameter;
    difference.y = 0.0f;
    difference.z = 0.0f;
  } else {
    NuVecScale(&difference, &difference, packet->movement_parameter / distance);
  }
  NuVecAdd(&packet->movement_destination, &packet->fallback_destination,
           &difference);
  packet->movement_stopping_distance = 0.0f;
  distance = NuVecXZDist(&packet->movement_destination, &object->position,
                         &difference);
  if (distance > ai_moveradius) {
    NuVecScale(&difference, &difference, ai_moveradius / distance);
    NuVecAdd(&packet->movement_destination, &object->position, &difference);
  }

  path_info = packet->path_info;
  position = object->position;
  path_position = packet->last_path_position;
  object->position = packet->movement_destination;
  FUN_006b6c40(system, object, packet, 0, 1);
  packet->movement_destination = packet->last_path_position;
  packet->path_info = path_info;
  object->position = position;
  packet->last_path_position = path_position;
}

// FUNCTION: LEGOBATMAN 0x006b8b40
void FUN_006b8b40(AISYS *system, AIPACKET *packet, APIOBJECT *object,
                  i32 checks) {
  nuvec_s difference;
  f32 distance;

  if (new_retreat != 0) {
    FUN_006b8970(system, packet, object, checks);
    return;
  }
  if ((packet->path_info.flags & 1) != 0) {
    distance = NuVecXZDist(&object->position, &packet->fallback_destination,
                           &difference);
    if (distance == 0.0f) {
      difference.x = packet->movement_parameter;
      difference.y = 0.0f;
      difference.z = 0.0f;
    } else {
      NuVecScale(&difference, &difference,
                 packet->movement_parameter / distance);
    }
    NuVecAdd(&packet->movement_destination, &object->position, &difference);
    packet->movement_stopping_distance = 0.0f;
  } else {
    AIRetreatFromDestinationPath(packet, system, object, checks);
  }
}

// STUB: LEGOBATMAN 0x006b8c30
void FUN_006b8c30(void *a, Unk6b8c30Self *self, Unk6b8c30Tgt *tgt, f32 d) {
  self->flags &= 0xdfffffff;
  if (g_unk00ad6958 &&
      ((int (*)(void *, void *, void *))g_unk00ad6958)(a, self, tgt)) {
    self->flags |= 0x80080000;
    return;
  }
  if (self->p158 && self->p15c) {
    self->i104 = tgt->i5c;
    self->i108 = tgt->i60;
    self->i10c = tgt->i64;
    self->f110 = 0.0f;
    switch (self->flags & 7) {
    case 1:
      FUN_006b7880(a, (char *)self, (int)tgt, *(int *)&d);
      break;
    case 2:
      FUN_006b8920(a, (char *)self, (int)tgt, *(int *)&d);
      break;
    case 3:
      FUN_006b8b40(a, self, tgt, *(int *)&d);
      break;
    case 4:
      FUN_006ae750(a, (Unk6ae750Self *)self, (Unk6aecb0Tgt *)tgt, d);
      break;
    case 5:
      FUN_006ae860(a, self, tgt, *(int *)&d);
      break;
    case 6:
      FUN_006aecb0(a, (Unk6aecb0Self *)self, (Unk6aecb0Tgt *)tgt);
      break;
    case 7:
      break;
    }
    self->flags &= 0xfffffff8;
  } else {
    FUN_006aed60(tgt);
  }
}

// STUB: LEGOBATMAN 0x006b8e20
NULISTLNK *FUN_006b8e20(char *self, const char *name, int unused) {
  NULISTLNK *result = 0;
  int u = unused;
  if (self != 0 && u == 0) {
    if (name != 0) {
      unsigned int hash = FUN_006af1a0(name);
      NULISTLNK *n = NuListGetHead((NULISTHDR *)(self + 0x10));
      while (n != 0) {
        if (hash == *(unsigned int *)((char *)n + 0x28)) {
          return n;
        }
        n = NuListGetNext((NULISTHDR *)(self + 0x10), n);
      }
    }
    NULISTLNK *node = NuListGetHead((NULISTHDR *)(self + 8));
    if (node != 0) {
      NuListRemove((NULISTHDR *)(self + 8), node);
      NuListAppend((NULISTHDR *)(self + 0x10), node);
      NuStrNCpy((char *)node + 8, name, 0x20);
      *(unsigned int *)((char *)node + 0x28) = FUN_006af1a0(name);
    }
    result = node;
  }
  return result;
}

struct Unk006b93a0Grid : AIBugPitGrid48 {
  int IndexOfPos(const AIVec *pos);
};

// FUNCTION: LEGOBATMAN 0x006b93a0
int Unk006b93a0Grid::IndexOfPos(const AIVec *pos) {
  AIVec d;
  d.x = pos->x - originX;
  d.z = pos->z - originZ;
  float s = invCellSize;
  d.x *= s;
  d.z *= s;
  return IndexOf((int)d.x, (int)d.z);
}

// FUNCTION: LEGOBATMAN 0x006b9430
AIVec AIBugPitGrid48::CellCenterOf(const AIBugPitCell48 *cell) {
  int index = cell - cells;
  if (index >= 0 && index < cellCount) {
    int ix;
    int iz;
    CellOf(index, &ix, &iz);
    return CellCenter(ix, iz);
  }
  return AIVec(0.0f, 0.0f, 0.0f, 1.0f);
}

struct Unk006b94c0Grid : AIBugPitGrid32 {
  int IndexOfPos(const AIVec *pos);
};

// FUNCTION: LEGOBATMAN 0x006b94c0
int Unk006b94c0Grid::IndexOfPos(const AIVec *pos) {
  AIVec d;
  d.x = pos->x - originX;
  d.z = pos->z - originZ;
  float s = invCellSize;
  d.x *= s;
  d.z *= s;
  return IndexOf((int)d.x, (int)d.z);
}

// FUNCTION: LEGOBATMAN 0x006b9520
AIVec AIBugPitGrid32::CellCenterOf(const AIBugPitCell32 *cell) {
  int index = cell - cells;
  if (index >= 0 && index < cellCount) {
    int ix;
    int iz;
    CellOf(index, &ix, &iz);
    return CellCenter(ix, iz);
  }
  return AIVec(0.0f, 0.0f, 0.0f, 1.0f);
}

// FUNCTION: LEGOBATMAN 0x006b1e40
void AIBugPitGrid32::AdvanceCells() {
  AIBugPitCell32 *cell = cells;
  for (int iz = 0; iz < height; iz++) {
    for (int ix = 0; ix < width; ix++) {
      cell->cur = cell->next;
      cell->next = 0;
      cell++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006b95e0
void AIBugPitBufferA::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006b9640
void AIBugPitBufferB::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

void FollowAPIObject(Unk_AIPacketObj *api, void *target, u8 flags, f32 param);
// annotated in batman/aiactions_unk.cpp (0x00ad6918)
extern i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

struct FaiRoute {
  u8 pad[0x84];
  u8 **route_matrix;
};
struct FaiCnx {
  u8 pad[0x10];
  u8 node_indices[2];
};
struct FaiAI;
struct FaiPathInfo {
  FaiRoute *path;
  FaiCnx *connection;
  u8 pad8[6];
  u8 flags;
};
struct FaiAI {
  u8 pad0[0x120];
  f32 mover_height;
  u8 pad124[0x14c - 0x124];
  nuvec_s terrain_origin;
  u8 pad158[0];
};
struct FaiObj {
  u8 pad0[4];
  u8 *ai;
};
extern i32 g_aiFollowUnk99e278;
extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination,
                                  f32 stopping_distance, AIPATHINFO *path_info,
                                  i32 mode, f32 movement_parameter);

#include "../../../nu2api/nucore/nulist.h"
i32 Action_Else(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time);
i32 Action_EndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time);
i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time);
i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time);
i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char **args, int argc, int flags, f32 time);

struct BugPitScriptOwner {
  u8 pad0[8];
  char *list_owner;
  NULISTLNK *cur;
  u32 f10;
  u8 pad14[0x38 - 0x14];
  u8 f38;
  u8 pad39[0x50 - 0x39];
  u32 flags50;
  u8 pad54[0xb5 - 0x54];
  u8 flagsb5;
  u16 fb6;
};
struct BugPitScriptEntry {
  u8 pad0[4];
  void *fn;
};
struct BugPitScriptLink {
  u8 pad0[0x10];
  BugPitScriptEntry *entry;
};

// STUB: LEGOBATMAN 0x006b9670
static i32 FUN_006b9670(BugPitScriptOwner *self) {
  NULISTLNK *node;
  if (self == 0) {
    return 0;
  }
  if (self->cur != 0) {
    node = NuListGetNext((NULISTHDR *)(self->list_owner + 0x10), self->cur);
  } else {
    node = NuListGetHead((NULISTHDR *)(self->list_owner + 0x10));
  }
  if (node != 0) {
    if ((self->flagsb5 & 3) != 0) {
      do {
        void *fn = ((BugPitScriptLink *)node)->entry->fn;
        if (fn == (void *)Action_Else || fn == (void *)Action_ElseIf ||
            fn == (void *)Action_OrIf || fn == (void *)Action_AndIf ||
            fn == (void *)Action_EndIf) {
          break;
        }
        node = NuListGetNext((NULISTHDR *)(self->list_owner + 0x10), node);
      } while (node != 0);
    }
    if (node != 0) {
      self->flags50 |= 1;
      self->cur = node;
      return 1;
    }
  }
  self->cur = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b9720
void FUN_006b9720(BugPitScriptOwner *self, char *owner) {
  if (self != 0 && owner != 0) {
    if ((self->flags50 & 4) == 0) {
      self->fb6 = 0;
    }
    self->flagsb5 &= 0xfc;
    self->flags50 &= ~4u;
    self->list_owner = owner;
    self->cur = 0;
    self->f10 = 0;
    self->f38 = 1;
    FUN_006b9670(self);
  }
}

AISTATE *AIStateFind(char *name, AISCRIPT *script);
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default,
                       i32 check_level_scripts, i32 check_global_scripts);
void AIScriptRelinkGlobal(AISCRIPT **ref);

#define BP_PROC_B5(p) (((u8 *)(p))[0xb5])

// STUB: LEGOBATMAN 0x006b97b0
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet,
                           AISCRIPTPROCESS_s *processor, AICREATURE *creature,
                           char *script_name, char *start_state_name,
                           i32 can_use_default, AISCRIPT *script,
                           AISTATE *start_state) {
  i32 i;
  i32 j;

  if (processor == NULL) {
    return;
  }
  BP_PROC_B5(processor) &= 0xfc;
  processor->unknown_flag_4 = 0;
  processor->unknown_b2 = 0;
  if (script == NULL) {
    script = AIScriptFind(system, script_name, can_use_default, 1, 1);
  }
  if (script != NULL) {
    processor->script = script;
    processor->next_state = NULL;
    if (processor->base_script == NULL) {
      processor->base_script = script;
    }
    if (creature != NULL) {
      f32 *source = creature->script_params;
      f32 *dest = processor->params;
      AISCRIPTPARAMS *parameter = script->params;
      j = 4;
      do {
        *dest = *source;
        source++;
        dest++;
        j--;
      } while (j != 0);
      dest = processor->params;
      i = 0;
      do {
        if ((creature->flags & ((i64)2 << i)) == 0) {
          *dest = parameter->default_val;
        }
        i++;
        dest++;
        parameter++;
      } while (i < 4);
    } else {
      f32 *dest = processor->params;
      AISCRIPTPARAMS *parameter = script->params;
      j = 4;
      do {
        *dest++ = (parameter++)->default_val;
        j--;
      } while (j != 0);
    }
    if (start_state == NULL && start_state_name != NULL) {
      start_state = AIStateFind(start_state_name, script);
    }
    if (start_state != NULL) {
      FUN_006b9720((BugPitScriptOwner *)processor, (char *)start_state);
    } else {
      AISTATE *base = AIStateFind("Base", processor->script);
      if (base != NULL) {
        FUN_006b9720((BugPitScriptOwner *)processor, (char *)base);
      }
    }
  }
  processor->interrupt_timer = 0.0f;
  processor->interrupt_priority = 0;
  processor->interrupt_id = 0;
  processor->interrupt_state = NULL;
  processor->return_to_state = NULL;
}

// FUNCTION: LEGOBATMAN 0x006b9940
static i32 FUN_006b9940(AISCRIPTPROCESS_s *processor, AISYS_s *system,
                        AIPACKET_s *packet) {
  AIREFSCRIPT *reference;
  AISTATE *state_ref_owner;
  AICONDITION *entry_condition;

  if (system != NULL && processor != NULL && processor->script != NULL &&
      processor->active_ref_count < 4) {
    for (reference =
             (AIREFSCRIPT *)NuListGetHead(&processor->script->ref_scripts);
         reference != NULL;
         reference = (AIREFSCRIPT *)NuListGetNext(
             &processor->script->ref_scripts, &reference->list_node)) {
      processor->param_stack[1].is_first_time_state = 1;
      processor->param_stack[1].force_complex_eval = 1;
      if ((NuListGetHead(&reference->conditions) == NULL ||
           FUN_006b3ba0(1, system, &reference->conditions, packet, processor) !=
               NULL) &&
          reference->script != NULL) {
        processor->param_stack[0].is_first_time_state = 1;
        processor->param_stack[0].force_complex_eval = 1;
        entry_condition =
            FUN_006b3ba0(0, system, &reference->script->base_state->conditions,
                         packet, processor);
        if (entry_condition != NULL &&
            entry_condition->next_state != reference->script->base_state) {
          processor->active_refs[processor->active_ref_count] = reference;
          processor->active_ref_count++;
          AIScriptProcessorInit(system, packet, processor, NULL, NULL, NULL, 0,
                                reference->script, entry_condition->next_state);
          return 1;
        }
      }
    }
    if (processor->state != NULL) {
      state_ref_owner = processor->state;
      for (reference =
               (AIREFSCRIPT *)NuListGetHead(&state_ref_owner->ref_scripts);
           reference != NULL;
           reference = (AIREFSCRIPT *)NuListGetNext(
               &state_ref_owner->ref_scripts, &reference->list_node)) {
        processor->param_stack[1].is_first_time_state = 1;
        processor->param_stack[1].force_complex_eval = 1;
        if ((NuListGetHead(&reference->conditions) == NULL ||
             FUN_006b3ba0(1, system, &reference->conditions, packet,
                          processor) != NULL) &&
            reference->script != NULL) {
          processor->param_stack[0].is_first_time_state = 1;
          processor->param_stack[0].force_complex_eval = 1;
          entry_condition = FUN_006b3ba0(
              0, system, &reference->script->base_state->conditions, packet,
              processor);
          if (entry_condition != NULL &&
              entry_condition->next_state != reference->script->base_state) {
            processor->active_refs[processor->active_ref_count] = reference;
            processor->active_ref_count++;
            AIScriptProcessorInit(system, packet, processor, NULL, NULL, NULL,
                                  0, reference->script,
                                  entry_condition->next_state);
            return 1;
          }
        }
      }
    }
  }
  return 0;
}

struct AIACTIONDEF {
  char pad0[4];
  i32 (*eval_fn)(AISYS_s *, AISCRIPTPROCESS_s *, AIPACKET_s *, char **, i32,
                 i32, f32); // 0x04
};
struct AIACTION {
  NULISTLNK link;          // 0x00
  char **params;           // 0x08
  i32 param_count;         // 0x0c
  AIACTIONDEF *definition; // 0x10
};

// GLOBAL: LEGOBATMAN 0x00ad6914
extern void (*ScriptProcessFirstTimeActionFn)(AISYS_s *, AIPACKET_s *,
                                              AISCRIPTPROCESS_s *);

// STUB: LEGOBATMAN 0x006b9ae0
void FUN_006b9ae0(AISYS *system_, APIOBJECT *object, AIPACKET *packet_,
                  AISCRIPTPROCESS_s *processor, f32 elapsed) {
  AISYS_s *system = (AISYS_s *)system_;
  AIPACKET_s *packet = (AIPACKET_s *)packet_;
  i32 index;
  AIREFSCRIPT *reference;
  AIREFSCRIPT **reference_p;
  AICREATURE *creature;
  AIACTION *action;
  i32 first_time;
  f32 old_interrupt_timer;
  AICONDITION *transition;

  if (processor == NULL || processor->script == NULL) {
    return;
  }
  if (*(u16 *)((u8 *)processor->script + 0xc) == 1) {
    AIScriptRelinkGlobal(&processor->script);
    FUN_006b9720((BugPitScriptOwner *)processor,
                 (char *)NuListGetHead(&processor->script->states));
  }
  processor->script_timer += elapsed;
  for (index = 0, reference_p = processor->active_refs;
       index < processor->active_ref_count; index++, reference_p++) {
    reference = *reference_p;
    if (NuListGetHead(&reference->conditions) != NULL &&
        FUN_006b3ba0(1, system, &reference->conditions, packet, processor) ==
            NULL) {
      processor->active_ref_count = index;
      if (index != 0) {
        AIScriptProcessorInit(system, packet, processor, NULL, NULL, NULL, 0,
                              processor->active_refs[index - 1]->script,
                              reference->return_state);
      } else {
        creature = packet_->creature_index == 0xff
                       ? NULL
                       : &system_->creatures[packet_->creature_index];
        AIScriptProcessorInit(system, packet, processor, creature, NULL, NULL,
                              0, processor->base_script,
                              reference->return_state);
      }
      break;
    }
  }
  if (processor->active_ref_count != 0 && processor->next_state == NULL &&
      processor->script->base_state == processor->state) {
    index = processor->active_ref_count - 1;
    reference = processor->active_refs[index];
    processor->active_ref_count = index;
    if (index != 0) {
      AIScriptProcessorInit(system, packet, processor, NULL, NULL, NULL, 0,
                            processor->active_refs[index - 1]->script,
                            reference->return_state);
    } else {
      creature = packet_->creature_index == 0xff
                     ? NULL
                     : &system_->creatures[packet_->creature_index];
      AIScriptProcessorInit(system, packet, processor, creature, NULL, NULL, 0,
                            processor->base_script, reference->return_state);
    }
  }
  if (processor->next_state != NULL) {
    FUN_006b9720((BugPitScriptOwner *)processor, (char *)processor->next_state);
    processor->next_state = NULL;
  } else if (processor->state == NULL) {
    FUN_006b9720((BugPitScriptOwner *)processor,
                 (char *)NuListGetHead(&processor->script->states));
  }
  if (processor->state != NULL) {
    while (processor->action_node != NULL) {
      action = (AIACTION *)processor->action_node;
      if (action->definition != NULL && action->definition->eval_fn != NULL) {
        first_time = 0;
        if (processor->is_first_time_action) {
          processor->action_data_1 = 0;
          processor->action_data_2 = 0;
          processor->action_data_3 = NULL;
          processor->action_data_6 = 0;
          processor->action_data_4 = 0.0f;
          processor->action_data_5 = 0.0f;
          processor->action_data_7 = 0;
          processor->action_timer = 0.0f;
          memset(&processor->path_info, 0, sizeof(processor->path_info));
          processor->action_pos.z = 0.0f;
          processor->action_pos.y = 0.0f;
          processor->action_pos.x = 0.0f;
          if (packet_ != NULL) {
            *((u8 *)packet_ + 0x13f) = 0;
            packet_->goal_path_node = NULL;
            packet_->movement_instruction_parameter = 0.0f;
            packet_->movement_look_target = NULL;
            if (ScriptProcessFirstTimeActionFn != NULL) {
              ScriptProcessFirstTimeActionFn(system, packet, processor);
            }
          }
          processor->is_first_time_action = 0;
          first_time = 1;
        }
        if (action->definition->eval_fn(system, processor, packet,
                                        action->params, action->param_count,
                                        first_time, elapsed) == 0) {
          break;
        }
      } else {
        processor->is_first_time_action = 0;
      }
      if (processor->is_first_time_action) {
        continue;
      }
      if (FUN_006b9670((BugPitScriptOwner *)processor) == 0) {
        break;
      }
    }
  }
  if (FUN_006b9940(processor, system, packet) != 0) {
    return;
  }
  old_interrupt_timer = processor->interrupt_timer;
  if (processor->interrupt_timer > 0.0f) {
    processor->interrupt_timer -= elapsed;
  }
  if (old_interrupt_timer > 0.0f && processor->interrupt_timer <= 0.0f &&
      processor->interrupt_state != NULL) {
    FUN_006b9720((BugPitScriptOwner *)processor,
                 (char *)processor->interrupt_state);
    processor->interrupt_priority = 0;
    processor->interrupt_state = NULL;
    return;
  }
  if (processor->state != NULL) {
    transition = FUN_006b3ba0(0, system, &processor->state->conditions, packet,
                              processor);
    if (transition != NULL) {
      processor->unknown_flag_4 = transition->flags >> 1;
      FUN_006b9720((BugPitScriptOwner *)processor,
                   (char *)transition->next_state);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006b9eb0
void FollowAPIObject(Unk_AIPacketObj *api, void *target_, u8 flags,
                     f32 movement_parameter) {
  FaiObj *object = (FaiObj *)api;
  FaiObj *target = (FaiObj *)target_;
  i32 movement_mode;
  nuvec_s *destination;
  f32 stopping_distance;
#define AIP(o) ((FaiPathInfo *)((o)->ai + 0x158))
  if ((flags & 1) != 0) {
    if (AIP(object)->path != 0 && AIP(object)->path == AIP(target)->path) {
      if ((AIP(target)->flags & 1) == 0 &&
          AIP(object)->connection == AIP(target)->connection) {
        movement_mode = 7;
        destination = (nuvec_s *)(target->ai + 0x14c);
      } else if (AIP(object)->connection != 0 && AIP(target)->connection != 0 &&
                 (*(u32 *)(object->ai + 0x1f0) & 0x100000) == 0 &&
                 (g_aiFollowUnk99e278 > 1 ||
                  (AIP(object)->path->route_matrix
                           [AIP(object)->connection->node_indices[0]]
                           [AIP(target)->connection->node_indices[0]] != 0xff ||
                   AIP(object)->connection->node_indices[0] ==
                       AIP(target)->connection->node_indices[0]))) {
        movement_mode = 1;
        destination = (nuvec_s *)(target->ai + 0x174);
      } else {
        movement_mode = 7;
        destination = (nuvec_s *)(target->ai + 0x14c);
      }
    } else {
      movement_mode = 7;
      destination = (nuvec_s *)(target->ai + 0x14c);
    }
  } else {
    movement_mode = 1;
    destination = (nuvec_s *)(target->ai + 0x174);
  }
  stopping_distance = (flags & 2) != 0 ? 0.0f : *(f32 *)(target->ai + 0x120);
  AIMoveInstruction((AIPACKET_s *)object->ai, destination, stopping_distance,
                    (AIPATHINFO *)AIP(target), movement_mode,
                    movement_parameter);
}

// FUNCTION: LEGOBATMAN 0x006b9fd0
i32 Action_FollowOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 first_time, f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 index = 0; index < param_count; ++index) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[index], "ignore_radius") == 0)
        processor->action_data_1 |= 2;
      else if (NuStrICmp(params[index], "can_go_off_path") == 0)
        processor->action_data_1 |= 1;
      else
        packet->movement_param =
            AIParamToFloatEx(packet, processor, params[index]);
    }
  }
  Unk_AIPacketObj *target = packet->pe4;
  if (target != NULL && target->ai != NULL)
    FollowAPIObject(packet->pd0, target, processor->action_data_1,
                    packet->movement_param);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ba0b0
i32 Action_FollowPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                        AIPACKET_s *packet, char **params, i32 param_count,
                        i32 first_time, f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 index = 0; index < param_count; ++index) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[index], "ignore_radius") == 0)
        processor->action_data_1 |= 2;
      else if (NuStrICmp(params[index], "can_go_off_path") == 0)
        processor->action_data_1 |= 1;
      else
        packet->movement_param =
            AIParamToFloatEx(packet, processor, params[index]);
    }
  }
  // 0x1698: sys->player_1
  Unk_AIPacketObj *player = *(Unk_AIPacketObj **)((u8 *)sys + 0x1698);
  if (player != NULL && player->ai != NULL)
    FollowAPIObject(packet->pd0, player, processor->action_data_1,
                    packet->movement_param);
  return 0;
}

// Inlined into its callers in this file; Batman drops saga's formation case.
static __forceinline void
AIMoveInstructionInline(AIPACKET_s *packet, nuvec_s *destination,
                        f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                        f32 movement_parameter) {
  if (destination != NULL)
    *(nuvec_s *)((u8 *)packet + 0x1b8) = *destination;
  if (path_info != NULL)
    *(AIPATHINFO *)((u8 *)packet + 0x1d0) = *path_info;
  *(f32 *)((u8 *)packet + 0x1c4) = stopping_distance;
  packet->movement_event_flags =
      (packet->movement_event_flags & ~7) | (mode & 7);
  *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}

// FUNCTION: LEGOBATMAN 0x006bad30
i32 Action_RetreatFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                               AIPACKET_s *packet, char **params,
                               i32 param_count, i32 first_time, f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    packet->movement_param = 1.0f;
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn == NULL ||
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) == 0)
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (packet->pe4 != NULL && packet->pe4->ai != NULL) {
    AIMoveInstructionInline(packet, (nuvec_s *)((u8 *)packet->pe4->ai + 0x174),
                            *(f32 *)((u8 *)packet->pe4->ai + 0x120),
                            (AIPATHINFO *)((u8 *)packet->pe4->ai + 0x158), 2,
                            packet->movement_param);
  }
  return 0;
}

f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuRandFloat(void);

// 0x1698/0x169c: sys->player_1/player_2
#define PLAYER(sys, n) (((Unk_AIPacketObj **)((u8 *)(sys) + 0x1698))[n])

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
extern nuvec_s *(*GetAICreatureOriginFn)(AISYS_s *sys, AIPACKET_s *packet);

// FUNCTION: LEGOBATMAN 0x006ba190
i32 Action_Circle(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                  AIPACKET_s *packet, char **params, i32 param_count,
                  i32 first_time, f32 elapsed) {
  nuvec_s difference;
  if (packet == NULL || sys == NULL || PLAYER(sys, 0) == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      char *value;
      if (NuStrICmp(params[i], "ANTICLOCKWISE") == 0)
        packet->circle_clockwise = 0;
      else if (NuStrICmp(params[i], "CLOCKWISE") == 0)
        packet->circle_clockwise = 1;
      else if (NuStrICmp(params[i], "REVERSE") == 0)
        packet->circle_clockwise = !packet->circle_clockwise;
      else if (NuStrICmp(params[i], "facing") == 0)
        processor->action_data_1 |= 1;
      else if (NuStrICmp(params[i], "currentdist") == 0)
        processor->action_data_1 |= 4;
      else if ((value = NuStrIStr(params[i], "locator=")) != NULL) {
        processor->action_data_3 = AIPathFindLocator(sys, value + 8);
        if (processor->action_data_3 != NULL)
          processor->action_data_1 |= 0x10;
      } else if (NuStrIStr(params[i], "current_position") != NULL) {
        processor->action_data_1 |= 8;
        processor->action_pos = *(nuvec_s *)((u8 *)packet + 0x14c);
      } else if (NuStrICmp(params[i], "origin") == 0) {
        if (packet->origin_index != 0xff)
          processor->action_data_1 |= 0x20;
      } else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
    if ((processor->action_data_1 & 0x38) == 0) {
      processor->action_data_1 |= 8;
      processor->action_pos = *(nuvec_s *)((u8 *)packet + 0x14c);
    }
  }
  nuvec_s *position = NULL;
  AIPATHINFO *path = NULL;
  if ((processor->action_data_1 & 8) != 0) {
    path = (AIPATHINFO *)((u8 *)packet + 0x158);
    position = &processor->action_pos;
  } else if ((processor->action_data_1 & 0x10) != 0) {
    u8 *locator = (u8 *)processor->action_data_3;
    path = (AIPATHINFO *)(locator + 0x20);
    position = (nuvec_s *)(locator + 0x10);
  } else if ((processor->action_data_1 & 0x20) != 0) {
    u8 *creature = *(u8 **)((u8 *)sys + 0x224) + packet->origin_index * 0xa8;
    path = (AIPATHINFO *)(creature + 0x30);
    position = GetAICreatureOriginFn != NULL
                   ? GetAICreatureOriginFn(sys, packet)
                   : NULL;
    if (position == NULL)
      position = (nuvec_s *)(creature + 0x20);
  }
  if (path != NULL && position != NULL) {
    if ((processor->action_data_1 & 4) != 0)
      packet->movement_param =
          NuVecXZDist((nuvec_s *)((u8 *)packet + 0x14c), position, &difference);
    AIMoveInstructionInline(packet, position, 0.0f, path, 3,
                            packet->movement_param);
    if ((processor->action_data_1 & 1) != 0)
      packet->look_target = position;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ba4b0
i32 Action_CirclePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                        AIPACKET_s *packet, char **params, i32 param_count,
                        i32 first_time, f32 elapsed) {
  nuvec_s difference;
  if (packet == NULL || sys == NULL || PLAYER(sys, 0) == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[i], "ANTICLOCKWISE") == 0)
        packet->circle_clockwise = 0;
      else if (NuStrICmp(params[i], "CLOCKWISE") == 0)
        packet->circle_clockwise = 1;
      else if (NuStrICmp(params[i], "REVERSE") == 0)
        packet->circle_clockwise = !packet->circle_clockwise;
      else if (NuStrICmp(params[i], "facing") == 0)
        processor->action_data_1 |= 1;
      else if (NuStrICmp(params[i], "can_go_off_path") == 0)
        processor->action_data_1 |= 2;
      else if (NuStrICmp(params[i], "currentdist") == 0)
        processor->action_data_1 |= 4;
      else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (PLAYER(sys, 0) != NULL) {
    if ((processor->action_data_1 & 4) != 0)
      packet->movement_param = NuVecXZDist(
          (nuvec_s *)((u8 *)packet + 0x14c),
          (nuvec_s *)((u8 *)PLAYER(sys, 0)->ai + 0x174), &difference);
    nuvec_s *position = (processor->action_data_1 & 2) != 0
                            ? (nuvec_s *)((u8 *)PLAYER(sys, 0)->ai + 0x14c)
                            : (nuvec_s *)((u8 *)PLAYER(sys, 0)->ai + 0x174);
    AIMoveInstructionInline(packet, position,
                            *(f32 *)((u8 *)PLAYER(sys, 0)->ai + 0x120),
                            (AIPATHINFO *)((u8 *)PLAYER(sys, 0)->ai + 0x158), 3,
                            packet->movement_param);
    if ((processor->action_data_1 & 1) != 0)
      packet->look_target = position;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ba710
i32 Action_CircleOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 first_time, f32 elapsed) {
  nuvec_s difference;
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[i], "ANTICLOCKWISE") == 0)
        packet->circle_clockwise = 0;
      else if (NuStrICmp(params[i], "CLOCKWISE") == 0)
        packet->circle_clockwise = 1;
      else if (NuStrICmp(params[i], "REVERSE") == 0)
        packet->circle_clockwise = !packet->circle_clockwise;
      else if (NuStrICmp(params[i], "RANDOM") == 0) {
        if (NuRandFloat() < 0.5f)
          packet->circle_clockwise = 0;
        else
          packet->circle_clockwise = 1;
      } else if (NuStrICmp(params[i], "facing") == 0)
        processor->action_data_1 |= 1;
      else if (NuStrICmp(params[i], "can_go_off_path") == 0)
        processor->action_data_1 |= 2;
      else if (NuStrICmp(params[i], "currentdist") == 0)
        processor->action_data_1 |= 4;
      else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (packet->pe4 != NULL && packet->pe4->ai != NULL) {
    if ((processor->action_data_1 & 4) != 0)
      packet->movement_param =
          NuVecXZDist((nuvec_s *)((u8 *)packet + 0x14c),
                      (nuvec_s *)((u8 *)packet->pe4->ai + 0x174), &difference);
    nuvec_s *position = (processor->action_data_1 & 2) != 0
                            ? (nuvec_s *)((u8 *)packet->pe4->ai + 0x14c)
                            : (nuvec_s *)((u8 *)packet->pe4->ai + 0x174);
    AIMoveInstructionInline(packet, position,
                            *(f32 *)((u8 *)packet->pe4->ai + 0x120),
                            (AIPATHINFO *)((u8 *)packet->pe4->ai + 0x158), 3,
                            packet->movement_param);
    if ((processor->action_data_1 & 1) != 0)
      packet->look_target = position;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ba970
i32 Action_MoveAwayFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                AIPACKET_s *packet, char **params,
                                i32 param_count, i32 first_time, f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[i], "face") == 0)
        processor->action_data_1 = 1;
      else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  Unk_AIPacketObj *target = packet->pe4;
  if (target != NULL && target->ai != NULL) {
    AIMoveInstructionInline(packet, (nuvec_s *)((u8 *)target->ai + 0x174),
                            *(f32 *)((u8 *)target->ai + 0x120),
                            (AIPATHINFO *)((u8 *)target->ai + 0x158), 2,
                            packet->movement_param);
    if (processor->action_data_1 != 0)
      packet->look_target = &target->pos5c;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x006baab0
// close: orig keeps processor in ebx (count from memory); ours keeps count.
i32 Action_MoveAwayFromPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                              AIPACKET_s *packet, char **params,
                              i32 param_count, i32 first_time, f32 elapsed) {
  i32 i;
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[i], "face") == 0)
        processor->action_data_1 = 1;
      else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (PLAYER(sys, 0) != NULL) {
    u8 *target = (u8 *)PLAYER(sys, 0)->ai;
    AIMoveInstructionInline(
        packet, (nuvec_s *)(target + 0x174), *(f32 *)(target + 0x120),
        (AIPATHINFO *)(target + 0x158), 2, packet->movement_param);
    if (processor->action_data_1 != 0) {
      packet->look_target = &PLAYER(sys, 0)->pos5c;
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x006babf0
// close: same register choice as MoveAwayFromPlayer.
i32 Action_MoveAwayFromPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                               AIPACKET_s *packet, char **params,
                               i32 param_count, i32 first_time, f32 elapsed) {
  i32 i;
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    for (i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(params[i], "face") == 0)
        processor->action_data_1 = 1;
      else
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (PLAYER(sys, 1) != NULL) {
    u8 *target = (u8 *)PLAYER(sys, 1)->ai;
    AIMoveInstructionInline(
        packet, (nuvec_s *)(target + 0x174), *(f32 *)(target + 0x120),
        (AIPATHINFO *)(target + 0x158), 2, packet->movement_param);
    if (processor->action_data_1 != 0) {
      packet->look_target = &PLAYER(sys, 1)->pos5c;
    }
  }
  return 0;
}

// the out-of-line copy (0x006b7110)
extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination,
                                  f32 stopping_distance, AIPATHINFO *path_info,
                                  i32 mode, f32 movement_parameter);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
struct AIPATHNODE_s *AIPathFindNode(AISYS_s *system, struct AIPATH_s *path,
                                    char *name);

struct GTNPATHCNX_s {
  u8 pad0[0x10];
  u8 node_indices[2]; // 0x10
};

struct GTNPATHNODE_s {
  char *name;       // 0x00
  nuvec_s position; // 0x04
  u8 pad10[4];
  f32 radius_squared; // 0x14
  u8 pad18[0x28 - 0x18];
  u8 connection_count; // 0x28
  u8 pad29[0x34 - 0x29];
  GTNPATHCNX_s **connections; // 0x34
  u8 pad38[0x5c - 0x38];
};

struct GTNPATH_s {
  u8 pad0[0x7c];
  GTNPATHNODE_s *nodes; // 0x7c
};

// processor +0x84
struct GTNPATHINFO_s {
  GTNPATH_s *path;          // 0x00
  GTNPATHCNX_s *connection; // 0x04
  u8 direction;             // 0x08
  u8 pad9[0xe - 9];
  u16 flags; // 0x0e
  f32 dist;  // 0x10
  f32 width; // 0x14
};

#define GTN_PATHINFO(p) ((GTNPATHINFO_s *)((u8 *)(p) + 0x84))

// FUNCTION: LEGOBATMAN 0x006baf30
i32 Action_GoToNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                    AIPACKET_s *packet, char **params, i32 param_count,
                    i32 first_time, f32 elapsed) {
  nuvec_s difference;
  i32 index;
  GTNPATHNODE_s *node;
  i32 node_index;
  GTNPATHNODE_s *node_2;
  f32 distance_squared;

  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL) {
    return 1;
  }

  if (first_time != 0) {
    if (param_count != 0) {
      for (index = 1; index < param_count; ++index) {
        if (AIActionParseSpeedFn == NULL ||
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) ==
                0) {
          packet->movement_param =
              AIParamToFloatEx(packet, processor, params[index]);
        }
      }
      processor->action_data_3 =
          AIPathFindNode(sys, (struct AIPATH_s *)packet->path_set, params[0]);
      node = (GTNPATHNODE_s *)processor->action_data_3;
      if (node != NULL && node->connection_count != 0) {
        GTNPATH_s *path = (GTNPATH_s *)packet->path_set;
        node_index = node - path->nodes;
        GTN_PATHINFO(processor)->path = path;
        GTN_PATHINFO(processor)->connection = node->connections[0];
        if (GTN_PATHINFO(processor)->connection->node_indices[0] ==
            node_index) {
          GTN_PATHINFO(processor)->dist = 0.0f;
        } else {
          GTN_PATHINFO(processor)->dist = 1.0f;
        }
        GTN_PATHINFO(processor)->direction = 0;
        GTN_PATHINFO(processor)->flags |= 1;
        GTN_PATHINFO(processor)->width = 0.0f;
        AIMoveInstruction(packet, &node->position, 0.0f,
                          (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                          packet->movement_param);
      } else {
        return 1;
      }
    }
    return 0;
  }

  node_2 = (GTNPATHNODE_s *)processor->action_data_3;
  if (node_2 == NULL) {
    return 1;
  }
  distance_squared = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                    &node_2->position, &difference);
  AIMoveInstruction(packet, &node_2->position, 0.0f,
                    (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                    packet->movement_param);
  if (!(distance_squared < node_2->radius_squared)) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006bae30
i32 Action_RetreatFromNearestOpponent(AISYS_s *sys,
                                      AISCRIPTPROCESS_s *processor,
                                      AIPACKET_s *packet, char **params,
                                      i32 param_count, i32 first_time,
                                      f32 elapsed) {
  if (packet == NULL)
    return 1;
  if (first_time != 0) {
    packet->movement_param = 1.0f;
    for (i32 i = 0; i < param_count; i++) {
      if (AIActionParseSpeedFn == NULL ||
          AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) == 0)
        packet->movement_param = AIParamToFloatEx(packet, processor, params[i]);
    }
  }
  if (packet->pd4 != NULL) {
    u8 *target = (u8 *)packet->pd4->ai;
    AIMoveInstructionInline(
        packet, (nuvec_s *)(target + 0x174), *(f32 *)(target + 0x120),
        (AIPATHINFO *)(target + 0x158), 2, packet->movement_param);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006bb100
i32 Action_GoToNodeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 first_time, f32 elapsed) {
  nuvec_s difference;
  i32 selected;
  GTNPATHNODE_s *node;
  i32 node_index;
  GTNPATHNODE_s *node_2;
  f32 distance_squared;

  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL) {
    return 1;
  }
  if (first_time != 0) {
    if (param_count != 0) {
      selected = (i32)(NuRandFloat() * param_count);
      if (selected >= param_count) {
        selected = param_count - 1;
      }
      processor->action_data_3 = AIPathFindNode(
          sys, (struct AIPATH_s *)packet->path_set, params[selected]);
      node = (GTNPATHNODE_s *)processor->action_data_3;
      if (node != NULL && node->connection_count != 0) {
        GTNPATH_s *path = (GTNPATH_s *)packet->path_set;
        node_index = node - path->nodes;
        GTN_PATHINFO(processor)->path = path;
        GTN_PATHINFO(processor)->connection = node->connections[0];
        if (GTN_PATHINFO(processor)->connection->node_indices[0] ==
            node_index) {
          GTN_PATHINFO(processor)->dist = 0.0f;
        } else {
          GTN_PATHINFO(processor)->dist = 1.0f;
        }
        GTN_PATHINFO(processor)->direction = 0;
        GTN_PATHINFO(processor)->flags |= 1;
        GTN_PATHINFO(processor)->width = 0.0f;
        AIMoveInstruction(packet, &node->position, 0.0f,
                          (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                          packet->movement_param);
      } else {
        return 1;
      }
    }
    return 0;
  }
  node_2 = (GTNPATHNODE_s *)processor->action_data_3;
  if (node_2 == NULL) {
    return 1;
  }
  distance_squared = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                    &node_2->position, &difference);
  AIMoveInstruction(packet, &node_2->position, 0.0f,
                    (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                    packet->movement_param);
  if (!(distance_squared < node_2->radius_squared)) {
    return 0;
  }
  return 1;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// Batman's path cursor is a dword longer, so the timer sits at +0xa0.
#define GTO_TIMER(p) (*(f32 *)((u8 *)(p) + 0xa0))

// AISYS_s +0x224 entries
struct GTOCREATURE_s {
  u8 pad0[0x20];
  nuvec_s pos;          // 0x20
  i32 y_rot;            // 0x2c
  AIPATHINFO path_info; // 0x30
  u8 pad4c[0xa8 - 0x4c];
};

// STUB: LEGOBATMAN 0x006bb2a0
i32 Action_GoToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 elapsed) {
  nuvec_s difference;
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  i32 index;
  char *value;
  GTOCREATURE_s *creature;
  nuvec_s *origin;
  f32 distance_squared;
  f32 range;

  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL || (packet->pd0->flags1f8 & 0x400) == 0 ||
      packet->origin_index == 0xff) {
    return 1;
  }
  creature = &(*(GTOCREATURE_s **)((u8 *)sys + 0x224))[packet->origin_index];
  origin =
      GetAICreatureOriginFn != NULL ? GetAICreatureOriginFn(sys, packet) : NULL;
  if (origin == NULL)
    origin = &creature->pos;

  if (first_time != 0) {
    packet->movement_param = 0.2f;
    if (param_count != 0) {
      for (index = 0; index < param_count; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) !=
                0) {
          continue;
        }
        value = NuStrIStr(params[index], "waittime");
        if (value != NULL) {
          GTO_TIMER(processor) = AIParamToFloatEx(
              packet, processor, value + NuStrLen("waittime") + 1);
        } else if ((value = NuStrIStr(params[index], "mintime")) != NULL) {
          min_time = AIParamToFloatEx(packet, processor,
                                      value + NuStrLen("mintime") + 1);
        } else if ((value = NuStrIStr(params[index], "maxtime")) != NULL) {
          max_time = AIParamToFloatEx(packet, processor,
                                      value + NuStrLen("maxtime") + 1);
        } else if (NuStrICmp(params[index], "xz_rangecheck") == 0) {
          processor->action_data_2 = 1;
        } else if ((value = NuStrIStr(params[index], "goalrange")) != NULL) {
          packet->movement_param = AIParamToFloatEx(
              packet, processor, value + NuStrLen("goalrange") + 1);
        } else {
          packet->movement_param =
              AIParamToFloatEx(packet, processor, params[index]);
        }
      }
    }
    if (GTO_TIMER(processor) == 0.0f) {
      if (max_time > min_time) {
        GTO_TIMER(processor) = NuRandFloat() * (max_time - min_time) + min_time;
      } else {
        GTO_TIMER(processor) = 0.01f;
      }
    }
    AIMoveInstruction(packet, origin, 0.0f, &creature->path_info, 1,
                      packet->movement_param);
    processor->action_pos.x = 0.0f;
    processor->action_pos.y = 0.0f;
    processor->action_pos.z = 1.0f;
    NuVecRotateY(&processor->action_pos, &processor->action_pos,
                 creature->y_rot);
    NuVecAdd(&processor->action_pos, &processor->action_pos, origin);
    return 0;
  }

  AIMoveInstruction(packet, origin, 0.0f, &creature->path_info, 1,
                    packet->movement_param);
  distance_squared = processor->action_data_2 != 0
                         ? NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                          origin, &difference)
                         : NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                        origin, &difference);
  range = packet->movement_param + ai_moveradius;
  range = elapsed * *(f32 *)((u8 *)packet->pd0 + 0x22c) + range;
  if (distance_squared < range * range) {
    packet->look_target = &processor->action_pos;
    if (GTO_TIMER(processor) > 0.0f) {
      GTO_TIMER(processor) -= elapsed;
      if (GTO_TIMER(processor) < 0.0f) {
        GTO_TIMER(processor) = 0.0f;
      }
    } else {
      return 1;
    }
  }
  return 0;
}

// AIGROUP_s rows, 0x38 bytes each
struct AIROW_s {
  AIPATHINFO path_info; // 0x00
  nuvec_s pos;          // 0x1c
  i32 y_rot;            // 0x28
  u8 pad2c[0x31 - 0x2c];
  u8 is_alive; // 0x31
  u8 pad32[2];
  u8 : 1;
  u8 is_turning : 1; // 0x34 bit 1
  u8 pad35[3];
};

struct AIGROUP_s {
  Unk_AIPacketObj *leader; // 0x00
  u8 pad4[2];
  u8 row_count; // 0x06
  u8 pad7;
  u8 count_across; // 0x08
  u8 pad9[0x50 - 9];
  u32 : 2;
  u32 is_reversed : 1;     // 0x50 bit 2
  u32 is_in_formation : 1; // 0x50 bit 3
  u32 is_row_turning : 1;  // 0x50 bit 4
  AIROW_s rows[4];         // 0x54
  u8 pad134[4];
  f32 x_spacing; // 0x138
};

typedef i32 (*AIROWMOVEFN)(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous,
                           Unk_AIPacketObj *leader);
i32 RowMoveWander(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous,
                  Unk_AIPacketObj *leader);
i32 RowMoveTowards(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous,
                   Unk_AIPacketObj *leader);
void AIFormationFollow(AIPACKET_s *packet);

// Takes the group in esi: a static whose callers all live in this TU.
// FUNCTION: LEGOBATMAN 0x006ac0d0
static void FormationMove(AIGROUP_s *group, AIROWMOVEFN move) {
  AIROW_s *previous = NULL;
  i32 turning = 0;
  if (move != NULL && group->is_in_formation) {
    if (group->is_reversed) {
      for (i32 i = group->row_count - 1; i >= 0; --i) {
        AIROW_s *row = &group->rows[i];
        if (row->is_alive) {
          if (move(group, row, previous, group->leader) != 0)
            break;
          if (row->is_turning)
            turning = 1;
          previous = row;
        }
      }
    } else {
      for (i32 i = 0; i < group->row_count; ++i) {
        AIROW_s *row = &group->rows[i];
        if (row->is_alive) {
          if (move(group, row, previous, group->leader) != 0)
            break;
          if (row->is_turning)
            turning = 1;
          previous = row;
        }
      }
    }
  }
  group->is_row_turning = turning;
}

// The whole of AIMoveInstruction, formation case included; constant modes
// other than 1/4/5 fold the group test away.
static __forceinline void AIMoveInstructionFull(AIPACKET_s *packet,
                                                nuvec_s *destination,
                                                f32 stopping_distance,
                                                AIPATHINFO *path_info, i32 mode,
                                                f32 movement_parameter) {
  AIGROUP_s *group = packet->group;
  if (group != NULL && group->is_in_formation) {
    switch (mode) {
    case 1:
      if (group->leader == packet->pd0)
        FormationMove(group, RowMoveTowards);
      AIFormationFollow(packet);
      return;
    case 4:
      if (group->leader == packet->pd0)
        FormationMove(group, RowMoveWander);
      AIFormationFollow(packet);
      return;
    case 5:
      mode = 1;
      break;
    }
  }
  if (destination != NULL)
    *(nuvec_s *)((u8 *)packet + 0x1b8) = *destination;
  if (path_info != NULL)
    *(AIPATHINFO *)((u8 *)packet + 0x1d0) = *path_info;
  *(f32 *)((u8 *)packet + 0x1c4) = stopping_distance;
  packet->movement_mode = mode;
  *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}

// FUNCTION: LEGOBATMAN 0x006b7110
extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination,
                                  f32 stopping_distance, AIPATHINFO *path_info,
                                  i32 mode, f32 movement_parameter) {
  AIGROUP_s *group = packet->group;
  if (group != NULL && group->is_in_formation) {
    switch (mode) {
    case 1:
      if (group->leader == packet->pd0)
        FormationMove(group, RowMoveTowards);
      AIFormationFollow(packet);
      return;
    case 4:
      if (group->leader == packet->pd0)
        FormationMove(group, RowMoveWander);
      AIFormationFollow(packet);
      return;
    case 5:
      mode = 1;
      break;
    }
  }
  if (destination != NULL)
    *(nuvec_s *)((u8 *)packet + 0x1b8) = *destination;
  if (path_info != NULL)
    *(AIPATHINFO *)((u8 *)packet + 0x1d0) = *path_info;
  *(f32 *)((u8 *)packet + 0x1c4) = stopping_distance;
  packet->movement_mode = mode;
  *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}
// STUB: LEGOBATMAN 0x006b71e0
// close: orig hoists one fldz above the column branches and reuses it (as
// FollowPath), and multiplies spacing by the int with fimul; ours fild/fmul.
void AIFormationFollow(AIPACKET_s *packet) {
  AIGROUP_s *group = packet->group;
  if (packet->group_row < group->row_count) {
    AIROW_s *row = &group->rows[packet->group_row];
    u8 column = packet->group_column;
    nuvec_s offset;
    if ((*((u8 *)packet + 0x1f3) & 1) != 0) {
      offset.x =
          (group->count_across & 1) != 0 ? 0.0f : -(0.5f * group->x_spacing);
    } else {
      offset.x = group->x_spacing * ((column + 1) / 2);
      if ((column & 1) != 0)
        offset.x = -offset.x;
    }
    if (group->is_reversed)
      offset.x = -offset.x;
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, row->y_rot);
    nuvec_s destination;
    NuVecAdd(&destination, &offset, &row->pos);
    packet->movement_event_flags |= 8;
    AIMoveInstructionFull(packet, &destination, 0.0f, &row->path_info, 5, 0.0f);
    nuvec_s *look = (nuvec_s *)((u8 *)packet + 0x78);
    look->x = 0.0f;
    look->y = 0.0f;
    look->z = 100.0f;
    NuVecRotateY(look, look, row->y_rot);
    NuVecAdd(look, look, &row->pos);
    packet->look_target = look;
  }
}

// STUB: LEGOBATMAN 0x006b7360
// partial body: only the region around the call to 0x6ac700 (in-TU caller that
// makes its `this` argument travel in eax); the rest is not ported.
void FUN_006b7360(Unk6ac700 *packet) {
  if (FUN_006ac700(packet) < 0) {
    return;
  }
}

// GLOBAL: LEGOBATMAN 0x00ad6920
extern i32 (*AIBigJumpToDestinationFn)(APIOBJECT *, nuvec_s *);

#define GTL_OWNER(p) ((u8 *)(p)->pd0)
#define GTL_ACTION_DATA_1(p) ((p)->action_data_1)
#define GTL_LOCATOR(p) (*(AILOCATOR **)&(p)->action_data_3)
#define GTL_OPPONENT(p) (*(u8 **)((u8 *)(p) + 0xe4))

// STUB: LEGOBATMAN 0x006bb680
i32 Action_GoToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                       AIPACKET_s *packet, char **params, i32 param_count,
                       i32 first_time, f32 elapsed) {
  AILOCATOR *locator;
  nuvec_s distance_vector;
  f32 distance_squared;
  f32 reach_distance;
  i32 use_personal_name = 0;
  i32 use_indexed_name = 0;
  i32 random_locator_count = 0;
  f32 minimum_time = 0.0f;
  f32 maximum_time = 0.0f;
  char locator_name[64];
  i32 index;
  AILOCATOR *locator_2;
  char *value;
  AILOCATOR *locator_3;

  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL ||
      packet->path_set == NULL || packet->path_node == NULL) {
    return 1;
  }

  if (first_time != 0) {
    GTL_ACTION_DATA_1(processor) = 0;
    GTL_LOCATOR(processor) = (AILOCATOR *)processor->locator;

    if (param_count != 0) {
      for (index = 0; index < param_count; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) !=
                0) {
          continue;
        }

        if (NuStrIStr(params[index], "name") != NULL ||
            NuStrIStr(params[index], "teleport") != NULL) {
          ++index;
          if (index < param_count) {
            if (use_indexed_name != 0 &&
                *(i8 *)(GTL_OWNER(packet) + 0x24c) != -1) {
              sprintf(locator_name, "%s_%d", params[index],
                      *(i8 *)(GTL_OWNER(packet) + 0x24c));
            } else if (use_personal_name != 0 &&
                       *(u8 **)(GTL_OWNER(packet) + 0x54) != NULL) {
              sprintf(locator_name, "%s_%s", params[index],
                      *(char **)(*(u8 **)(GTL_OWNER(packet) + 0x54) + 0xc));
            } else if (random_locator_count != 0) {
              sprintf(locator_name, "%s_%d", params[index],
                      NuRand(NULL) % random_locator_count);
            } else {
              sprintf(locator_name, params[index]);
            }

            GTL_LOCATOR(processor) =
                (AILOCATOR *)AIPathFindLocator(sys, locator_name);
          }
          if (NuStrIStr(params[index - 1], "teleport") != NULL) {
            locator_2 = GTL_LOCATOR(processor);
            if (locator_2 == NULL) {
              return 1;
            }
            *(nuvec_s *)(GTL_OWNER(packet) + 0x5c) = locator_2->position;
            return 1;
          }
          continue;
        }

        if (NuStrIStr(params[index], "personal") != NULL) {
          use_personal_name = 1;
          continue;
        }
        if (NuStrIStr(params[index], "indexed") != NULL) {
          use_indexed_name = 1;
          continue;
        }

        value = NuStrIStr(params[index], "random");
        if (value != NULL) {
          random_locator_count = (i32)AIParamToFloatEx(
              packet, processor, value + NuStrLen("random") + 1);
          continue;
        }
        value = NuStrIStr(params[index], "waittime");
        if (value != NULL) {
          GTO_TIMER(processor) = AIParamToFloatEx(
              packet, processor, value + NuStrLen("waittime") + 1);
          continue;
        }
        value = NuStrIStr(params[index], "mintime");
        if (value != NULL) {
          minimum_time = AIParamToFloatEx(packet, processor,
                                          value + NuStrLen("mintime") + 1);
          continue;
        }
        value = NuStrIStr(params[index], "maxtime");
        if (value != NULL) {
          maximum_time = AIParamToFloatEx(packet, processor,
                                          value + NuStrLen("maxtime") + 1);
          continue;
        }
        value = NuStrIStr(params[index], "goalrange");
        if (value != NULL) {
          packet->movement_param = AIParamToFloatEx(
              packet, processor, value + NuStrLen("goalrange") + 1);
          continue;
        }

        if (NuStrICmp(params[index], "on_ground") == 0) {
          GTL_ACTION_DATA_1(processor) |= 1;
        } else if (NuStrICmp(params[index], "xz_rangecheck") == 0) {
          GTL_ACTION_DATA_1(processor) |= 2;
        } else if (NuStrICmp(params[index], "face_opponent") == 0) {
          GTL_ACTION_DATA_1(processor) |= 4;
        } else if (NuStrICmp(params[index], "ignore_path") == 0) {
          GTL_ACTION_DATA_1(processor) |= 8;
        } else if (NuStrICmp(params[index], "must_reach_destination") == 0) {
          GTL_ACTION_DATA_1(processor) |= 0x10;
        } else {
          packet->movement_param =
              AIParamToFloatEx(packet, processor, params[index]);
        }
      }
    }

    if (GTO_TIMER(processor) == 0.0f) {
      if (maximum_time > minimum_time) {
        GTO_TIMER(processor) =
            NuRandFloat() * (maximum_time - minimum_time) + minimum_time;
      } else {
        GTO_TIMER(processor) = 0.01f;
      }
    }

    locator_3 = GTL_LOCATOR(processor);
    if (locator_3 == NULL) {
      return 1;
    }

    if ((GTL_ACTION_DATA_1(processor) & 8) != 0) {
      AIMoveInstructionInline(packet, &locator_3->position, 0.0f,
                              (AIPATHINFO *)&locator_3->path_info, 3,
                              packet->movement_param);
    } else {
      AIMoveInstruction(packet, &locator_3->position, 0.0f,
                        (AIPATHINFO *)&locator_3->path_info, 1,
                        packet->movement_param);
    }

    processor->action_pos.x = 0.0f;
    processor->action_pos.y = 0.0f;
    processor->action_pos.z = 1.0f;
    NuVecRotateY(&processor->action_pos, &processor->action_pos,
                 *(i32 *)((u8 *)locator_3 + 0x1c));
    NuVecAdd(&processor->action_pos, &processor->action_pos,
             &locator_3->position);
    return 0;
  }
  locator = GTL_LOCATOR(processor);
  if (locator == NULL) {
    return 1;
  }

  if ((GTL_ACTION_DATA_1(processor) & 8) != 0) {
    AIMoveInstructionInline(packet, &locator->position, 0.0f,
                            (AIPATHINFO *)&locator->path_info, 3,
                            packet->movement_param);
  } else {
    AIMoveInstruction(packet, &locator->position, 0.0f,
                      (AIPATHINFO *)&locator->path_info, 1,
                      packet->movement_param);
  }

  if ((GTL_ACTION_DATA_1(processor) & 4) != 0 && GTL_OPPONENT(packet) != NULL) {
    packet->look_target = (nuvec_s *)(GTL_OPPONENT(packet) + 0x5c);
  }
  if ((GTL_ACTION_DATA_1(processor) & 1) != 0 &&
      *(u8 *)(GTL_OWNER(packet) + 0x24d) == 0) {
    return 0;
  }

  distance_squared = (GTL_ACTION_DATA_1(processor) & 2) != 0
                         ? NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                          &locator->position, &distance_vector)
                         : NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                        &locator->position, &distance_vector);
  reach_distance = packet->movement_param + ai_moveradius;
  reach_distance =
      elapsed * *(f32 *)(GTL_OWNER(packet) + 0x22c) + reach_distance;
  if (distance_squared < reach_distance * reach_distance) {
    if ((GTL_ACTION_DATA_1(processor) & 4) == 0 ||
        GTL_OPPONENT(packet) == NULL) {
      packet->look_target = &processor->action_pos;
    }
    if (GTO_TIMER(processor) > 0.0f) {
      GTO_TIMER(processor) -= elapsed;
      if (GTO_TIMER(processor) < 0.0f) {
        GTO_TIMER(processor) = 0.0f;
      }
    } else {
      return 1;
    }
  } else if ((*(u32 *)((u8 *)packet + 0x1f0) & 0x400000) != 0 &&
             (GTL_ACTION_DATA_1(processor) & 0x10) != 0 &&
             AIBigJumpToDestinationFn != NULL &&
             AIBigJumpToDestinationFn((APIOBJECT *)GTL_OWNER(packet),
                                      &locator->position) != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006bbe00
i32 Action_FollowPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 elapsed) {
  f32 completion_time = 0.0f;
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  i32 index;
  char *value;
  f64 first_term;
  f32 random;

  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
    return 1;
  }
  if (packet->path_set == NULL || packet->path_node == NULL) {
    return 0;
  }
  if (first_time != 0) {
    *(void **)((u8 *)packet + 0x18c) = NULL;
    for (index = 0; index < param_count; ++index) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
        continue;
      }
      value = NuStrIStr(params[index], "mintime");
      if (value != NULL) {
        min_time = AIParamToFloatEx(packet, processor, value + 8);
        continue;
      }
      value = NuStrIStr(params[index], "maxtime");
      if (value != NULL) {
        max_time = AIParamToFloatEx(packet, processor, value + 8);
        continue;
      }
      GTO_TIMER(processor) = AIParamToFloatEx(packet, processor, params[index]);
    }
    if (max_time > min_time) {
      first_term = (1.0 - NuRandFloat()) * min_time;
      random = NuRandFloat();
      GTO_TIMER(processor) = (f32)(random * max_time + first_term);
    }
  }
  AIMoveInstructionFull(packet, NULL, 0.0f, NULL, 4, packet->movement_param);
  if (GTO_TIMER(processor) > completion_time) {
    GTO_TIMER(processor) -= elapsed;
    return GTO_TIMER(processor) <= completion_time;
  }
  return 0;
}

void FUN_006a9670(AIPACKET_s *packet, struct AIPATHSET_s *path);

// FUNCTION: LEGOBATMAN 0x006bc000
i32 Action_MoveAwayFromNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 elapsed) {
  nuvec_s difference;
  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL)
    return 1;
  if (first_time != 0) {
    if (param_count == 0)
      return 0;
    for (i32 index = 1; index < param_count; ++index) {
      if (AIActionParseSpeedFn == NULL ||
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) == 0)
        packet->movement_param =
            AIParamToFloatEx(packet, processor, params[index]);
    }
    GTNPATHNODE_s *node = (GTNPATHNODE_s *)AIPathFindNode(
        sys, (struct AIPATH_s *)packet->path_set, params[0]);
    processor->action_data_3 = node;
    if (node == NULL || node->connection_count == 0)
      return 1;
    i32 node_index = node - ((GTNPATH_s *)packet->path_set)->nodes;
    FUN_006a9670(packet, packet->path_set);
    GTN_PATHINFO(processor)->connection = node->connections[0];
    if (GTN_PATHINFO(processor)->connection->node_indices[0] == node_index)
      GTN_PATHINFO(processor)->dist = 0.0f;
    else
      GTN_PATHINFO(processor)->dist = 1.0f;
    GTN_PATHINFO(processor)->flags |= 1;
    GTN_PATHINFO(processor)->width = 0.0f;
    GTN_PATHINFO(processor)->direction = 0;
    AIMoveInstructionInline(packet, &node->position, 0.0f,
                            (AIPATHINFO *)GTN_PATHINFO(processor), 2,
                            packet->movement_param);
    return 0;
  }
  GTNPATHNODE_s *node = (GTNPATHNODE_s *)processor->action_data_3;
  if (node != NULL) {
    f32 distance = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                  &node->position, &difference);
    if (!(distance < node->radius_squared)) {
      AIMoveInstructionInline(packet, &node->position, 0.0f,
                              (AIPATHINFO *)GTN_PATHINFO(processor), 2,
                              packet->movement_param);
      return 0;
    }
  }
  return 1;
}

struct BugPitGridX : AIBugPitGrid32 {
  unsigned char pad2c[0x40 - 0x2c];
  void *owner;
  int arg;
};
struct BugPitInitObj {
  unsigned char pad0[0xb0];
  BugPitGridX *grid;
  unsigned char padb4[0xf8 - 0xb4];
  float level;
  void FUN_006bd840(int arg);
};

struct BugPitGrid48X : AIBugPitGrid48 {
  unsigned char pad2c[0x40 - 0x2c];
  void *owner;
  void FUN_006b1bc0();
};
struct BugPitInitObj48 {
  unsigned char pad0[0xb4];
  BugPitGrid48X *grid;
  unsigned char pad1[0xf8 - 0xb8];
  float level;
  void FUN_006bd6c0(float h);
};
struct BugPitV3 {
  float x, y, z;
};
extern "C" int NewRayCast(BugPitV3 *position, BugPitV3 *movement, float radius,
                          int scan_flags);
void NuVecAdd(BugPitV3 *out, BugPitV3 *a, BugPitV3 *b);

// FUNCTION: LEGOBATMAN 0x006bc240
void FUN_006bc240(AISYS *system, APIOBJECT *object, AIPACKET *packet,
                  i32 ground, f32 elapsed) {
  i32 should_find_path =
      (packet->flags & 0x2000000) == 0 &&
      (((object->flags_low & 4) == 0 || (packet->path_info.flags & 1) == 0) ||
       object->supporting_platform_id != -1);

  if (should_find_path) {
    if (packet->path_info.path != 0) {
      if (object->flags_low & 0x80000) {
        FUN_006b6c40(system, object, packet, 0, ground);
      } else {
        FUN_006b6c40(system, object, packet, AIPathDefaultChecks, ground);
      }
    } else {
      packet->last_path_position = object->position;
    }
    packet->flags &= ~0x2000000;
    if ((packet->path_info.flags & 1) == 0) {
      packet->time_off_path += elapsed;
    } else {
      packet->time_off_path = 0.0f;
    }
  } else {
    if (packet->path_info.path != 0 && packet->path_info.connection != 0) {
      AIPATH *path = packet->path_info.path;
      AIPATHNODE *first =
          &path->nodes[packet->path_info.connection->node_indices[0]];
      AIPATHNODE *second =
          &path->nodes[packet->path_info.connection->node_indices[1]];
      if (first->has_special != 0 &&
          (path->updated_node_bits
               [packet->path_info.connection->node_indices[0] / 8] &
           (1 << (packet->path_info.connection->node_indices[0] % 8))) == 0) {
        FUN_006a9f40(system, path, first);
      }
      if (second->has_special != 0 &&
          (packet->path_info.path->updated_node_bits
               [packet->path_info.connection->node_indices[1] / 8] &
           (1 << (packet->path_info.connection->node_indices[1] % 8))) == 0) {
        FUN_006a9f40(system, packet->path_info.path, second);
      }
    }
    if (packet->inside_path_node != -1 && packet->path_info.path != 0) {
      packet->path_info.path->inside_node_bits[packet->inside_path_node / 8] |=
          1 << (packet->inside_path_node % 8);
    }
    packet->flags &= ~0x2000000;
    packet->time_off_path = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006bc410
void AISysProcessCharacter(AISYS *system, APIOBJECT *object, AIPACKET *packet,
                           i32 ground, f32 elapsed, i32 use_three_dimensions,
                           i32 process_ai) {
  AIPACKET *primary = packet;
  AIPACKET *processor = packet->alternate_processor;
  f32 clearance;
  nuvec_s delta;
  f32 distance;
  f32 stopping_clearance;
  f32 scale;
  if (processor == NULL) {
    processor = primary;
  }
  if ((((u8 *)&packet->flags)[2] & 1) == 0) {
    void *saved_state = primary->state;
    void *initial_state = primary->script == NULL
                              ? NULL
                              : AIStateFind("Initialise", primary->script);
    if (initial_state != NULL) {
      FUN_006b9720((BugPitScriptOwner *)primary, (char *)initial_state);
      FUN_006b9ae0(system, object, packet, (AISCRIPTPROCESS_s *)primary, 0.0f);
      FUN_006b9720((BugPitScriptOwner *)primary, (char *)saved_state);
    }
    packet->flags |= 0x00010000u;
  }
  if (process_ai != 0) {
    FUN_006bc240(system, object, packet, ground, elapsed);
    packet->flags &= 0xfff7fbf7u;
    packet->movement_look_target = NULL;
    if ((object->flags_low & 0x80u) != 0 && (object->flags_low & 0x100u) == 0) {
      packet->path_update_flag = 0;
      packet->path_target = NULL;
      packet->movement_destination = object->position;
      packet->flags &= 0x3f0fffffu;
      packet->navigation_flags &= ~1u;
    } else {
      u32 source;
      if (AIRespawnOnPathFn != NULL && AIRespawnOnPathFn(object) != 0) {
        return;
      }
      NuSpecialClear(&object->collision_special);
      object->flags_low &= ~0x00040000u;
      if (system != NULL && processor->script != NULL) {
        FUN_006b9ae0(system, object, packet, (AISCRIPTPROCESS_s *)processor,
                     elapsed);
      }
      packet->flags &= 0x3f0fffffu;
      packet->navigation_flags &= ~1u;
      packet->frame_state = 0;
      if ((packet->flags & 0x10000000u) != 0) {
        switch ((packet->flags >> 26) & 3) {
        case 1:
          if (packet->creature_index != 0xff) {
            AICREATURE *creature = &system->creatures[packet->creature_index];
            AIMoveInstruction((AIPACKET_s *)packet, &creature->position, 0.0f,
                              (AIPATHINFO *)&creature->path_info, 1, 0.0f);
          }
          break;
        case 2:
          if (packet->locator != NULL) {
            AIMoveInstruction((AIPACKET_s *)packet, &packet->locator->position,
                              0.0f, (AIPATHINFO *)&packet->locator->path_info,
                              1, 0.0f);
          }
          break;
        default:
          packet->flags &= ~0x10000000u;
          break;
        }
      }
      AISysCharacterMovement(system, packet, object, ground);
      source = (packet->flags >> 26) & 3;
      if (source != 0 && packet->path_target == NULL &&
          packet->movement_target_radius > 0.0f &&
          (object->motion_flags & 0x400u) != 0) {
        nuvec_s *source_position = NULL;
        switch (source) {
        case 1:
          if (packet->creature_index != 0xff) {
            source_position =
                &system->creatures[packet->creature_index].position;
          }
          break;
        case 2:
          if (packet->locator != NULL) {
            source_position = &packet->locator->position;
          }
          break;
        }
        if (source_position != NULL) {
          f32 distance_squared =
              NuVecXZDistSqr(source_position, &object->position, &delta);
          if ((packet->flags & 0x10000000u) != 0) {
            if (distance_squared < packet->movement_target_radius *
                                       packet->movement_target_radius) {
              packet->flags &= ~0x10000000u;
            }
          } else if (distance_squared > packet->movement_target_radius *
                                            packet->movement_target_radius) {
            if (distance_squared > (packet->movement_target_radius + 0.5) *
                                       (packet->movement_target_radius + 0.5)) {
              packet->flags |= 0x10000000u;
            } else {
              nuvec_s movement_delta;
              f32 object_x = object->position.x;
              movement_delta.x = packet->movement_destination.x - object_x;
              movement_delta.y = 0.0f;
              movement_delta.z =
                  packet->movement_destination.z - object->position.z;
              if (NuVecDot(&movement_delta, &delta) < 0.0f) {
                packet->movement_destination = object->position;
                packet->movement_stopping_distance = 0.0f;
              }
            }
          }
        }
      }
    }
  }
  clearance =
      packet->movement_stopping_distance != 0.0f ? packet->mover_height : 0.0f;
  if (use_three_dimensions != 0) {
    distance =
        NuVecDist(&packet->movement_destination, &object->position, &delta);
    if (distance >
        clearance + packet->mover_height + packet->movement_stopping_distance) {
      scale = AIPathSafeDivide(packet->mover_height, distance);
      NuVecScale(&delta, &delta, scale);
      NuVecAdd(&packet->movement_position, &object->position, &delta);
    } else {
      stopping_clearance = clearance + packet->movement_stopping_distance;
      scale = AIPathSafeDivide(stopping_clearance, distance);
      NuVecScale(&delta, &delta, scale);
      NuVecSub(&packet->movement_position, &packet->movement_destination,
               &delta);
    }
  } else {
    distance =
        NuVecXZDist(&packet->movement_destination, &object->position, &delta);
    if (distance >
        clearance + packet->mover_height + packet->movement_stopping_distance) {
      scale = AIPathSafeDivide(packet->mover_height, distance);
      NuVecScale(&delta, &delta, scale);
      NuVecAdd(&packet->movement_position, &object->position, &delta);
    } else {
      stopping_clearance = clearance + packet->movement_stopping_distance;
      scale = AIPathSafeDivide(stopping_clearance, distance);
      NuVecScale(&delta, &delta, scale);
      NuVecSub(&packet->movement_position, &packet->movement_destination,
               &delta);
    }
  }
}

// STUB: LEGOBATMAN 0x006bd6c0
void BugPitInitObj48::FUN_006bd6c0(float h) {
  grid->owner = this;
  grid->FUN_006b1bc0();
  int n = grid->height * grid->width;
  for (int i = 0; i < n; i++) {
    BugPitGrid48X *g = grid;
    AIBugPitCell48 *cell;
    if (i >= 0 && i < g->cellCount) {
      cell = g->cells + i;
    } else {
      cell = 0;
    }
    if (cell == 0) {
      continue;
    }
    AIVec *c = &g->CellCenterOf(cell);
    float *d = (float *)cell;
    d[0] = c->x;
    d[1] = c->y;
    d[2] = c->z;
    d[3] = c->w;
    ((int *)cell)[5] = 0;
    ((int *)cell)[10] = 0;
    float lv = level;
    d[1] = lv;
    if (h != -1000.0) {
      BugPitV3 origin;
      origin.x = d[0] + 0.0f;
      origin.y = d[1] + 1.0;
      origin.z = 0.0f + d[2];
      BugPitV3 dir;
      dir.x = 0.0f;
      dir.y = -1.0f;
      dir.z = 0.0f;
      BugPitV3 o2 = origin;
      BugPitV3 d2 = dir;
      BugPitV3 r;
      if (NewRayCast(&o2, &d2, 4.0f, 0)) {
        NuVecAdd(&r, &d2, &o2);
        d[1] = r.y + h;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006bd840
void BugPitInitObj::FUN_006bd840(int arg) {
  grid->arg = arg;
  grid->owner = this;
  int n = grid->height * grid->width;
  for (int i = 0; i < n; i++) {
    BugPitGridX *g = grid;
    AIBugPitCell32 *cell;
    if (i >= 0 && i < g->cellCount) {
      cell = g->cells + i;
    } else {
      cell = 0;
    }
    AIVec *c = &g->CellCenterOf(cell);
    AIVec *d = (AIVec *)cell;
    d->x = c->x;
    d->y = c->y;
    d->z = c->z;
    d->w = c->w;
    ((float *)cell)[1] = level;
    cell->cur = 0;
    cell->next = 0;
  }
}

struct BugPitCallee {
  void FUN_006b8ed0(int a, float b, float c);
};
struct BugPitNode {
  BugPitNode *next;
  char pad[0xb0];
  BugPitCallee *obj;
};
struct BugPitList {
  BugPitNode *head;
  void FUN_006bd8f0(int a, float b, float c);
};

// FUNCTION: LEGOBATMAN 0x006bd8f0
void BugPitList::FUN_006bd8f0(int a, float b, float c) {
  for (BugPitNode *n = head; n; n = n->next) {
    n->obj->FUN_006b8ed0(a, b, c);
  }
}

__declspec(align(16)) struct BugPitDrawMtx {
  float m[16];
};
struct BugPitDrawPos {
  float x, y, z;
  char pad[0xc];
  short rot;
};
struct BugPitDrawOwner {
  char pad[0xb0];
  Unk006b94c0Grid *grid;
};
void NuMtxSetRotationY(BugPitDrawMtx *m, int a);
int NuSpecialDrawAt(void *sp, BugPitDrawMtx *mtx);

// STUB: LEGOBATMAN 0x006bd930
void __fastcall BugPitDrawAt(BugPitDrawPos *pos, int edx, void *sp,
                             BugPitDrawOwner *owner) {
  Unk006b94c0Grid *g = owner->grid;
  int i = g->IndexOfPos((const AIVec *)pos);
  AIBugPitCell32 *cell = 0;
  if (i >= 0 && i < g->cellCount)
    cell = g->cells + i;
  if (!cell || !(*(unsigned *)((char *)cell + 0x18) & (unsigned)pos)) {
    BugPitDrawMtx mtx;
    NuMtxSetRotationY(&mtx, pos->rot + 0x8000);
    mtx.m[12] = pos->x;
    mtx.m[13] = pos->y;
    mtx.m[14] = pos->z;
    mtx.m[3] = 0.0f;
    mtx.m[7] = 0.0f;
    mtx.m[11] = 0.0f;
    mtx.m[15] = 1.0f;
    NuSpecialDrawAt(sp, &mtx);
  }
}

struct BugPitG0 : AIBugPitGrid32 {
  void FUN_006b90d0(int a);
};
struct BugPitProcNode {
  char pad0[0x1c];
  BugPitProcNode *next;
  void FUN_006bd2c0(void *owner, float f, void *sp);
};
struct BugPitUpdater {
  char pad0[0xb0];
  BugPitG0 *g0;
  AIBugPitGridProp *g1;
  BugPitProcNode **lists;
  char padbc[0xc8 - 0xbc];
  int count;
  char *specials;
  char padd0[0xec - 0xd0];
  float timer;
  char padf0[0x114 - 0xf0];
  int active;
  void FUN_006bd9c0(int a0, BugPitUpdater **pp, int a2, float a3, float a4);
};
int NuSpecialExistsFn(void *sp);

// FUNCTION: LEGOBATMAN 0x006bd9c0
void BugPitUpdater::FUN_006bd9c0(int a0, BugPitUpdater **pp, int a2, float a3,
                                 float a4) {
  *pp = this;
  if (active) {
    float t = timer - a4;
    timer = t;
    if (t < 0.0f) {
      timer = 0.0f;
    }
    g1->Propagate(a3);
    g0->AdvanceCells();
    g0->FUN_006b90d0(a2);
  }
  for (int i = 0; i < count; i++) {
    if (!NuSpecialExistsFn(specials + i * 12)) {
      return;
    }
    if (active) {
      for (BugPitProcNode *n = lists[i]; n; n = n->next) {
        n->FUN_006bd2c0(*pp, a4, specials + i * 12);
      }
    }
  }
  *pp = 0;
}

struct BugPitFlowNode {
  char pad0[0x1c];
  BugPitFlowNode *next;
  void FUN_006bd510(void *owner, float x, void *lists, void *sp, float g,
                    float a4);
};
struct BugPitFlowOwner {
  char pad0[0xb8];
  BugPitFlowNode **lists;
  float g[3];
  int count;
  char *specials;
  void FUN_006bdac0(int a0, BugPitFlowOwner **pp, int a2, float a3, float a4);
};

// STUB: LEGOBATMAN 0x006bdac0
void BugPitFlowOwner::FUN_006bdac0(int a0, BugPitFlowOwner **pp, int a2,
                                   float a3, float a4) {
  float x = a3 * 3.0;
  *pp = this;
  for (int i = 0; i < count; i++) {
    int k = 0;
    BugPitFlowNode **l = lists;
    for (BugPitFlowNode *n = l[i]; n; n = n->next) {
      n->FUN_006bd510(*pp, x, l, specials + i * 12, g[k], a4);
      k++;
      if (k > 2)
        k = 0;
    }
  }
  g[0] = g[0] + x * a4;
  if (g[0] >= 8.0f)
    g[0] = 0.0f;
  g[1] = g[1] + x * a4;
  if (g[1] >= 8.0f)
    g[1] = 0.0f;
  g[2] = g[2] + x * a4;
  if (g[2] >= 8.0f)
    g[2] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006bde60
void AIBugPitOwnerA::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006be050
void AIBugPitOwnerB::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

// Script condition inits (saga aisys.cpp), reached through the condition
// keyword table.

void *AISysFindArea(AISYS_s *sys, char *name);
struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
void *AIPathFindNode(AISYS_s *sys, void *path, char *name);

struct AIPathSysInit_s {
  u8 path_count; // 0x00
  u8 pad1[8 - 1];
  void *active_path; // 0x08
};

// FUNCTION: LEGOBATMAN 0x006b3ca0
void *Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3cc0
void *Condition_CurrentLocatorIsInit(AISYS_s *sys, char *arg,
                                     AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3ce0
void *Condition_InTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3d00
void *Condition_InLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  // 0x21c: the path system.
  AIPathSysInit_s *path_sys;
  if (sys != NULL &&
      (path_sys = *(AIPathSysInit_s **)((u8 *)sys + 0x21c)) != NULL &&
      path_sys->path_count != 0)
    return AIPathFindNode(sys, path_sys->active_path, arg);
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3d40
void *Condition_PlayerInLevelNodeInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script) {
  // 0x21c: the path system.
  AIPathSysInit_s *path_sys;
  if (sys != NULL &&
      (path_sys = *(AIPathSysInit_s **)((u8 *)sys + 0x21c)) != NULL &&
      path_sys->path_count != 0)
    return AIPathFindNode(sys, path_sys->active_path, arg);
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3d80
void *Condition_LevelNodeRangeInit(AISYS_s *sys, char *arg,
                                   AISCRIPT_s *script) {
  // 0x21c: the path system.
  AIPathSysInit_s *path_sys;
  if (sys != NULL &&
      (path_sys = *(AIPathSysInit_s **)((u8 *)sys + 0x21c)) != NULL &&
      path_sys->path_count != 0)
    return AIPathFindNode(sys, path_sys->active_path, arg);
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3dc0
void *Condition_PlayerInTriggerAreaInit(AISYS_s *sys, char *arg,
                                        AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3de0
void *Condition_BaddyInTriggerAreaInit(AISYS_s *sys, char *arg,
                                       AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3e00
void *Condition_GoodyInTriggerAreaInit(AISYS_s *sys, char *arg,
                                       AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3e20
void *Condition_OpponentInTriggerAreaInit(AISYS_s *sys, char *arg,
                                          AISCRIPT_s *script) {
  return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3e40
void *Condition_OpponentToLocatorInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x006b3e60
void *Condition_PlayerToLocatorInit(AISYS_s *sys, char *arg,
                                    AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

struct AILOCATOR_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
};

// STUB: LEGOBATMAN 0x006b3e80
// close: orig keeps a separate epilogue for the guard return 1 and holds the
// locator in ebx (epilogue puzzle); arg registers differ too.
i32 Action_FaceLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                       AIPACKET_s *packet, char **params, i32 param_count,
                       i32 first_time, f32 elapsed) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      packet->path_set != NULL && packet->path_node != NULL) {
    if (first_time != 0) {
      processor->action_data_3 = processor->locator;
      for (i32 index = 0; index < param_count; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) !=
                0) {
          continue;
        }
        char *value = NuStrIStr(params[index], "name");
        if (value != NULL) {
          ++index;
          processor->action_data_3 =
              AIPathFindLocator(sys, value + NuStrLen("name") + 1);
        }
      }
    }
    AILOCATOR_s *locator = (AILOCATOR_s *)processor->action_data_3;
    if (locator != NULL) {
      packet->look_target = &locator->position;
      return 1;
    }
    return 0;
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ad68e0
extern AISCRIPTPROCESS_s *g_unk00ad68e0;

static void AiSysSetStateDebugee(AISCRIPTPROCESS_s *process) {
  g_unk00ad68e0 = process;
}

// FUNCTION: LEGOBATMAN 0x006b48a0
i32 Action_NotifyStateChange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  i32 enabled = 1;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "false") == 0)
      enabled = 0;
  }
  if (enabled)
    AiSysSetStateDebugee(process);
  else
    AiSysSetStateDebugee(NULL);
  return 1;
}

i32 ConditionsParseLineRunTime(AISYS_s *sys, AIPACKET_s *packet,
                               AISCRIPTPROCESS_s *process, char **args, i32 a);

// 0xb5 bits 0-1: if/else state of the process.
struct AIIfStateB_s {
  u8 state : 2;
};

#define IF_STATE(process) (((AIIfStateB_s *)((u8 *)(process) + 0xb5))->state)

// FUNCTION: LEGOBATMAN 0x006b4910
i32 Action_If(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
              char **args, int argc, int flags, f32 time) {
  if (ConditionsParseLineRunTime(sys, packet, process, args, 0) != 0)
    IF_STATE(process) = 0;
  else
    IF_STATE(process) = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b4960
i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time) {
  if (IF_STATE(process) == 1) {
    if (ConditionsParseLineRunTime(sys, packet, process, args, 0) != 0) {
      IF_STATE(process) = 0;
      return 1;
    }
    IF_STATE(process) = 1;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b49c0
i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time) {
  if (IF_STATE(process) == 0) {
    if (ConditionsParseLineRunTime(sys, packet, process, args, 0) != 0)
      IF_STATE(process) = 0;
    else
      IF_STATE(process) = 1;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006b4a20
i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char **args, int argc, int flags, f32 time) {
  if (IF_STATE(process) != 0 && IF_STATE(process) != 2)
    return Action_If(sys, process, packet, args, argc, flags, time);
  IF_STATE(process) = 2;
  return 1;
}

struct Unk006be150 {
  char pad0[4];
  struct Inner {
    void FUN_006bd8f0(i32 a, f32 b, f32 c);
  } inner;
  void FUN_006be150(i32 a, f32 b, f32 c);
};

// FUNCTION: LEGOBATMAN 0x006be150
void Unk006be150::FUN_006be150(i32 a, f32 b, f32 c) {
  inner.FUN_006bd8f0(a, b, c);
}

struct Unk006be0e0Proc {
  void *base_script;
  void *script;
  char pad8[0x64 - 8];
  i32 active_ref_count;
};
void *AIStateFind(char *name, void *script);
void AIScriptProcessorInit(void *, void *, void *, void *, void *, void *, i32,
                           void *, void *);
void FUN_006b9720(Unk006be0e0Proc *self, void *state);

// FUNCTION: LEGOBATMAN 0x006be0e0
i32 AIScriptSetBaseScriptStateByName(Unk006be0e0Proc *processor, char *name) {
  void *state;
  if (name == NULL || processor == NULL || processor->script == NULL) {
    return 0;
  }
  state = AIStateFind(name, processor->base_script);
  if (state == NULL) {
    return 0;
  }
  if (processor->script == processor->base_script) {
    FUN_006b9720(processor, state);
    return 1;
  }
  AIScriptProcessorInit(NULL, NULL, processor, NULL, NULL, NULL, 0,
                        processor->base_script, state);
  processor->active_ref_count = 0;
  return 1;
}

struct AIBugPitOwnerC {
  unsigned char pad[0x2c];
  void *data;
  int size;
  unsigned char owned;
  void Release();
};

// FUNCTION: LEGOBATMAN 0x006be780
void AIBugPitOwnerC::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

struct AIBugPitOwnerD {
  unsigned char pad[0x2c];
  void *data;
  int size;
  unsigned char owned;
  void Release();
};

// FUNCTION: LEGOBATMAN 0x006be7b0
void AIBugPitOwnerD::Release() {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
}

struct Unk006be820;
struct Unk006be820Pool {
  int count;
  char pad4[0x10];
  int count14;
  char pad18[0x260 - 0x18];
  void *freeHead;
  void Unlink(char *arg, int unused);
  void Delete(Unk006be820 *p) {
    if (p) {
      Unlink((char *)p, 0x60);
      *(void **)p = freeHead;
      freeHead = p;
      count++;
      count14++;
    }
  }
};

struct Unk006be820 {
  void *next;
  char pad4[0x28];
  void *data;
  int size;
  unsigned char owned;
  void *Destroy(unsigned int flags);
};

// STUB: LEGOBATMAN 0x006be820
void *Unk006be820::Destroy(unsigned int flags) {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
  if (flags & 1) {
    if (this)
      ((Unk006be820Pool *)g_memPool)->Delete(this);
  }
  return this;
}

struct Unk006be880 {
  void *next;
  char pad4[0x28];
  void *data;
  int size;
  unsigned char owned;
  void *Destroy(unsigned int flags);
};

// STUB: LEGOBATMAN 0x006be880
void *Unk006be880::Destroy(unsigned int flags) {
  if (owned) {
    g_memPool->Free(data, size, 0);
    data = 0;
  }
  if (flags & 1) {
    Unk006be820Pool *p = (Unk006be820Pool *)g_memPool;
    if (this) {
      p->Unlink((char *)this, 0x60);
      next = p->freeHead;
      p->freeHead = this;
      p->count++;
      p->count14++;
    }
  }
  return this;
}
