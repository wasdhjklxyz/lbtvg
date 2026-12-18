// gameapi/ai/aisys/AIBugPit.cpp: certain range 0x006b1220..0x006be490.

#include "AIBugPit.h"
#include "../../../nu2api/nu3d/nu3d_types.h"
#include "../../../nu2api/nucore/nustring.h"
#include "../ai_types.h"
#include "../aisys_unk.h"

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
i32 AIBugSearchLinks(AIBugCtx_c240 *ctx, AIBugNode_c240 *node, int *target) {
  i32 i;
  for (i = 0; i < node->count; i++) {
    AIBugEntry_c240 *e = ctx->table->entries + node->links[i][1];
    i32 r = 0;
    if (e->count > (unsigned char)r) {
      do {
        if (*e->list == target)
          return 1;
        r = AIBugSearchLinks(ctx, node, target);
        if (r)
          return 1;
        i++;
      } while (e->count > (unsigned char)r);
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

// STUB: LEGOBATMAN 0x006ac2b0
static void AIBugNearestNode(Unk6ac2b0Obj *o, Unk6ac2b0Node *n, nuvec_s *pos) {
  f32 best = 3.402823466e+38f;
  i32 count = 4;
  if (n->b7a != 0 && (o->f1f4 & 4)) {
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
        f32 d = NuVecDistSqr((nuvec_s *)(n->p7c + links[o->b142][0] * 0x5c + 4),
                             pos, 0);
        if (best > d) {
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
      f32 d = NuVecDistSqr((nuvec_s *)(n->p7c + o->b142 * 0x5c + 4), pos, 0);
      if (best > d) {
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

// STUB: LEGOBATMAN 0x006ac4a0
i32 Unk6ac4a0::Init() {
  Unk6ac4a0Entry *e = &ctx->entries[b143];
  if (e->count == 0)
    return 0;
  i1b8 = e->i4;
  i1bc = e->i8;
  i1c0 = e->ic;
  f1c4 = 0.0f;
  f32 x = e->f10 - 1.0f;
  f1c8 = (1.0f < x) ? x : 1.0f;
  i1d0 = 0;
  p1d4 = 0;
  b1d8 = 0;
  i1dc = 0;
  f1e0 = 0;
  i1e4 = 0;
  i1e8 = 0;
  i1d0 = (i32)ctx;
  p1d4 = e->ptrs[0];
  b1d8 = e->ptrs[0]->b10 == b143;
  f1e0 = (e->ptrs[0]->b10 == b143) ? 0.0f : 1.0f;
  return 1;
}

void FUN_006ac2b0(i32 *p);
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
  i32 i = 0;
  i32 *node = 0;
  f32 da = NuVecDistSqr(&o->inner->pos, &a->pos, 0) - a->f14;
  f64 dd = da;
  f32 db = NuVecDistSqr(&o->inner->pos, &b->pos, 0) - b->f14;
  if (db > dd) {
    a = b;
  }
  if (a->b30 < o->graph->count) {
    BugRouteLink6ac580 *l = &ctx->map->links[o->graph->table[a->b30].link];
    i32 n = l->count;
    for (i32 k = 0; k < n; k++) {
      if (l->list[k] == o->i1d0) {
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

// STUB: LEGOBATMAN 0x006ac700
i32 FUN_006ac700(Unk6ac700 *o) {
  Unk6ac700Ctx *c = o->ctx;
  if (c == o->i1d0 && o->i1d4 != 0) {
    return 0;
  }
  FUN_006ac2b0(&o->i1b8);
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

extern "C" void *memset(void *, int, unsigned int);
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
void FUN_006b3020(void *out, void *pak, void *a1, char *path, void *a2,
                  void *a3);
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
  FUN_006b3020(&script, pak, a1, path, a2, a3);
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

// STUB: LEGOBATMAN 0x006b3ba0
BugPitScanNode *FUN_006b3ba0(i32 idx, void *a, void *list, void *packet,
                             u8 *proc) {
  BugPitScanNode *n;
  if (proc != NULL && list != NULL) {
    n = (BugPitScanNode *)NuListGetHead((Unk6acb00Hdr *)list);
    while (n != NULL) {
      if (n->field_1c != 0 && FUN_006b2650(a, proc, packet, n, idx) != 0) {
        if ((n->flags & 1) == 0)
          goto found;
      } else {
      again:
        if ((n->flags & 1) != 0) {
          n = (BugPitScanNode *)NuListGetNext((NULISTHDR *)list,
                                              (NULISTLNK *)n);
          if (n == NULL)
            break;
          if (proc[idx * 20 + 0x38] != 0 && (n->flags & 8) != 0) {
            ((f32 *)proc)[idx * 5 + 10 + n->slot] = AIParamToFloatEx(
                (AIPACKET_s *)packet, (AISCRIPTPROCESS_s *)proc, n->str);
            n->value = ((f32 *)proc)[idx * 5 + 10 + n->slot];
          }
          goto again;
        }
      }
      n = (BugPitScanNode *)NuListGetNext((NULISTHDR *)list, (NULISTLNK *)n);
    }
    FUN_006b3b20(n, packet, proc);
    proc[idx * 20 + 0x38] = 0;
  }
  return NULL;
found:
  FUN_006b3b20(n, packet, proc);
  proc[idx * 20 + 0x38] = 0;
  return n;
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

// STUB: LEGOBATMAN 0x006b4470
// close: orig puts the "set" arm out of line with its own epilogue and
// falls through the "clear" arm; ours the reverse (3 branch shapes tried).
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
        if (length != 0.0f &&
            connection->horizontal_distance >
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

static inline void AIScriptClearInterrupt(AISCRIPTPROCESS_s *processor,
                                          char *state_name) {
  if (processor->interrupt_state != 0) {
    if (NuStrCmp(state_name, processor->interrupt_state->name) == 0) {
      processor->interrupt_timer = 0.0f;
      processor->interrupt_priority = 0;
      processor->interrupt_id = 0;
      processor->interrupt_state = 0;
    }
  }
}

// STUB: LEGOBATMAN 0x006b47e0
// callee-saved pushes are lazy per check in the original (ebp=processor,
// ebx=count, separate epilogues); ours pushes both up front
i32 Action_ClearInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 is_first_time, f32 dt) {
  char *state_name = 0;
  if (is_first_time && processor != 0 && param_count > 0) {
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "state");
      if (value != 0)
        state_name = value + 6;
    }
    if (state_name != 0)
      AIScriptClearInterrupt(processor, state_name);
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
  if (PLAYER(sys, 0) == NULL)
    return 0;
  u8 *target = (u8 *)PLAYER(sys, 0)->ai;
  AIMoveInstructionInline(
      packet, (nuvec_s *)(target + 0x174), *(f32 *)(target + 0x120),
      (AIPATHINFO *)(target + 0x158), 2, packet->movement_param);
  if (processor->action_data_1 != 0)
    packet->look_target = &PLAYER(sys, 0)->pos5c;
  return 0;
}

// STUB: LEGOBATMAN 0x006babf0
// close: same register choice as MoveAwayFromPlayer.
i32 Action_MoveAwayFromPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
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
  if (PLAYER(sys, 1) == NULL)
    return 0;
  u8 *target = (u8 *)PLAYER(sys, 1)->ai;
  AIMoveInstructionInline(
      packet, (nuvec_s *)(target + 0x174), *(f32 *)(target + 0x120),
      (AIPATHINFO *)(target + 0x158), 2, packet->movement_param);
  if (processor->action_data_1 != 0)
    packet->look_target = &PLAYER(sys, 1)->pos5c;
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

// STUB: LEGOBATMAN 0x006baf30
// close: only the epilogue sharing differs (orig keeps the first_time
// return 0 separate and merges param_count==0 with the final one).
i32 Action_GoToNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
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
    processor->action_data_3 =
        AIPathFindNode(sys, (struct AIPATH_s *)packet->path_set, params[0]);
    GTNPATHNODE_s *node = (GTNPATHNODE_s *)processor->action_data_3;
    if (node == NULL || node->connection_count == 0)
      return 1;
    {
      GTNPATH_s *path = (GTNPATH_s *)packet->path_set;
      i32 node_index = node - path->nodes;
      GTN_PATHINFO(processor)->path = path;
      GTN_PATHINFO(processor)->connection = node->connections[0];
      if (GTN_PATHINFO(processor)->connection->node_indices[0] == node_index)
        GTN_PATHINFO(processor)->dist = 0.0f;
      else
        GTN_PATHINFO(processor)->dist = 1.0f;
      GTN_PATHINFO(processor)->flags |= 1;
      GTN_PATHINFO(processor)->width = 0.0f;
      GTN_PATHINFO(processor)->direction = 0;
      AIMoveInstruction(packet, &node->position, 0.0f,
                        (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                        packet->movement_param);
    }
    return 0;
  }
  GTNPATHNODE_s *node = (GTNPATHNODE_s *)processor->action_data_3;
  if (node == NULL)
    return 1;
  f32 distance_squared = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                        &node->position, &difference);
  AIMoveInstruction(packet, &node->position, 0.0f,
                    (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                    packet->movement_param);
  if (distance_squared < node->radius_squared)
    return 1;
  return 0;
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

// STUB: LEGOBATMAN 0x006bb100
// close: GoToNode's epilogue puzzle (orig keeps two "return 0" tails).
i32 Action_GoToNodeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 first_time, f32 elapsed) {
  nuvec_s difference;
  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL)
    return 1;
  if (first_time != 0) {
    if (param_count != 0) {
      i32 selected = (i32)(NuRandFloat() * param_count);
      if (selected >= param_count)
        selected = param_count - 1;
      processor->action_data_3 = AIPathFindNode(
          sys, (struct AIPATH_s *)packet->path_set, params[selected]);
      GTNPATHNODE_s *node = (GTNPATHNODE_s *)processor->action_data_3;
      if (node == NULL || node->connection_count == 0)
        return 1;
      GTNPATH_s *path = (GTNPATH_s *)packet->path_set;
      i32 node_index = node - path->nodes;
      GTN_PATHINFO(processor)->path = path;
      GTN_PATHINFO(processor)->connection = node->connections[0];
      if (GTN_PATHINFO(processor)->connection->node_indices[0] == node_index)
        GTN_PATHINFO(processor)->dist = 0.0f;
      else
        GTN_PATHINFO(processor)->dist = 1.0f;
      GTN_PATHINFO(processor)->flags |= 1;
      GTN_PATHINFO(processor)->width = 0.0f;
      GTN_PATHINFO(processor)->direction = 0;
      AIMoveInstruction(packet, &node->position, 0.0f,
                        (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                        packet->movement_param);
      return 0;
    }
  } else {
    GTNPATHNODE_s *node = (GTNPATHNODE_s *)processor->action_data_3;
    if (node == NULL)
      return 1;
    f32 distance_squared = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                          &node->position, &difference);
    AIMoveInstruction(packet, &node->position, 0.0f,
                      (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                      packet->movement_param);
    if (distance_squared < node->radius_squared)
      return 1;
  }
  return 0;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern f32 ai_moveradius;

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
// close: logic lines up; orig keeps creature in ebp and pushes ebx before
// the first_time branch, ours puts creature in ebx (decl order, typed
// struct tried).
i32 Action_GoToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 elapsed) {
  GTOCREATURE_s *creature;
  nuvec_s *origin;
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  nuvec_s difference;
  if (packet == NULL || packet->pd0 == NULL || packet->path_set == NULL ||
      packet->path_node == NULL || (packet->pd0->flags1f8 & 0x400) == 0 ||
      packet->origin_index == 0xff)
    return 1;
  creature = &(*(GTOCREATURE_s **)((u8 *)sys + 0x224))[packet->origin_index];
  origin =
      GetAICreatureOriginFn != NULL ? GetAICreatureOriginFn(sys, packet) : NULL;
  if (origin == NULL)
    origin = &creature->pos;

  if (first_time != 0) {
    packet->movement_param = 0.2f;
    if (param_count != 0) {
      for (i32 index = 0; index < param_count; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0)
          continue;
        char *value = NuStrIStr(params[index], "waittime");
        if (value != NULL)
          GTO_TIMER(processor) = AIParamToFloatEx(
              packet, processor, value + NuStrLen("waittime") + 1);
        else if ((value = NuStrIStr(params[index], "mintime")) != NULL)
          min_time = AIParamToFloatEx(packet, processor,
                                      value + NuStrLen("mintime") + 1);
        else if ((value = NuStrIStr(params[index], "maxtime")) != NULL)
          max_time = AIParamToFloatEx(packet, processor,
                                      value + NuStrLen("maxtime") + 1);
        else if (NuStrICmp(params[index], "xz_rangecheck") == 0)
          processor->action_data_2 = 1;
        else if ((value = NuStrIStr(params[index], "goalrange")) != NULL)
          packet->movement_param = AIParamToFloatEx(
              packet, processor, value + NuStrLen("goalrange") + 1);
        else
          packet->movement_param =
              AIParamToFloatEx(packet, processor, params[index]);
      }
    }
    if (GTO_TIMER(processor) == 0.0f) {
      if (max_time > min_time)
        GTO_TIMER(processor) = NuRandFloat() * (max_time - min_time) + min_time;
      else
        GTO_TIMER(processor) = 0.01f;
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
  f32 distance_squared;
  if (processor->action_data_2 != 0)
    distance_squared =
        NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c), origin, &difference);
  else
    distance_squared =
        NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c), origin, &difference);
  f32 range = ai_moveradius + packet->movement_param;
  range += *(f32 *)((u8 *)packet->pd0 + 0x22c) * elapsed;
  if (distance_squared < range * range) {
    packet->look_target = &processor->action_pos;
    if (GTO_TIMER(processor) > 0.0f) {
      f32 remaining_time = GTO_TIMER(processor) - elapsed;
      GTO_TIMER(processor) = remaining_time;
      if (remaining_time < 0.0f)
        GTO_TIMER(processor) = 0.0f;
    } else
      return 1;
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

// STUB: LEGOBATMAN 0x006bbe00
// close: orig keeps the 0.0f (completion_time, stopping distance) live on
// the x87 stack from entry, ours re-materialises it with fldz (3 tries).
i32 Action_FollowPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 elapsed) {
  f32 completion_time = 0.0f;
  f32 min_time = completion_time;
  f32 max_time = completion_time;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  if (packet->path_set == NULL || packet->path_node == NULL)
    return 0;
  if (first_time != 0) {
    *(void **)((u8 *)packet + 0x18c) = NULL;
    for (i32 index = 0; index < param_count; ++index) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0)
        continue;
      char *value = NuStrIStr(params[index], "mintime");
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
    if (max_time > min_time)
      GTO_TIMER(processor) =
          NuRandFloat() * max_time + (1.0f - NuRandFloat()) * min_time;
  }
  AIMoveInstructionFull(packet, NULL, 0.0f, NULL, 4, packet->movement_param);
  if (!(GTO_TIMER(processor) > completion_time))
    return 0;
  GTO_TIMER(processor) -= elapsed;
  return completion_time >= GTO_TIMER(processor);
}

void AISysCharacterSetPath(AIPACKET_s *packet, struct AIPATHSET_s *path);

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
    AISysCharacterSetPath(packet, packet->path_set);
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
