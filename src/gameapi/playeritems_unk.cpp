// gameapi/playeritems_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "area_unk.h"
#include "gameapi_types.h"
#include <string.h>

struct PLAYERITEMTYPE_s;

// Types are 0x118 bytes each.
struct PLAYERITEMTYPESYS_s {
  u8 *types; // 0x00
  i32 count; // 0x04
};

// GLOBAL: LEGOBATMAN 0x00ac9ff0
extern PLAYERITEMTYPESYS_s *PlayerItemTypeSys;

// FUNCTION: LEGOBATMAN 0x005ed990
static void Unk005ed990(...) {}
PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene,
                                            variptr_u *buffer,
                                            variptr_u *buffer_end);

// GLOBAL: LEGOBATMAN 0x009629c4
extern i32 g_unk009629c4;
extern AREADATA *ADataList;

// FUNCTION: LEGOBATMAN 0x005ed9a0
void Unk_005ed9a0(void) {}

struct Unk5edb70A {
  char pad0[0xf6];
  u16 f6;
};
struct Unk5edb70B {
  u32 flags;
  u32 f4;
};

// STUB: LEGOBATMAN 0x005edb70
static u32 PlayerItems_CombineFlags(Unk5edb70A *a, Unk5edb70B *b) {
  u32 r = 0;
  if (a)
    r = a->f6;
  if (b && (b->flags & 0x100000))
    r |= b->f4;
  return r;
}

struct UnkItemSlot {
  i32 f0, f4, f8, fc, f10, flags;
};

// GLOBAL: LEGOBATMAN 0x00ac9ce8
extern UnkItemSlot g_unk00ac9ce8[32];

struct Unk5edc20World {
  char pad0[0x120];
  u32 f120;
  char pad124[0x5228 - 0x124];
  u32 f5228;
  char pad522c[4];
  char *f5230;
};
extern Unk5edc20World *WORLD;

struct Unk5edb90Id {
  u32 flags;
  u32 f4;
};

// STUB: LEGOBATMAN 0x005edb90
i32 FUN_005edb90(Unk5edb90Id *out, Unk5edc20World *world, char *item) {
  if (out) {
    out->flags = 0;
    out->f4 = 0;
    if (world == 0)
      world = WORLD;
    if (item && world && world->f5230) {
      out->flags ^= (world->f120 ^ out->flags) & 0x3ff;
      u32 f = out->flags;
      out->flags = f ^ ((((item - world->f5230) / 0x12c) << 10 ^ f) & 0xffc00);
      out->flags |= 0x100000;
      out->f4 = *(u16 *)(item + 0xaa);
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005edc20
char *FUN_005edc20(Unk5edc20World *world, u32 *id) {
  if (world == 0) {
    world = WORLD;
    if (world == 0)
      return 0;
  }
  if (id != 0) {
    u32 v = *id;
    if ((v & 0x100000) && (v & 0x3ff) == world->f120 &&
        ((v >> 10) & 0x3ff) < world->f5228) {
      return world->f5230 + ((v >> 10) & 0x3ff) * 0x12c;
    }
  }
  return 0;
}

extern i32 g_unk00aca008;

// FUNCTION: LEGOBATMAN 0x005edc80
void FUN_005edc80() {
  memset(g_unk00ac9ce8, 0, 0x300);
  g_unk00aca008 = 0;
}

// STUB: LEGOBATMAN 0x005edca0
UnkItemSlot *FUN_005edca0(void) {
  UnkItemSlot *s = g_unk00ac9ce8;
  i32 i = 0;
  i32 one = 1;
  do {
    if (!(s->flags & one)) {
      s->f0 = s->f4 = s->f8 = s->fc = s->f10 = s->flags = 0;
      *(i16 *)((char *)s + 0x12) = -1;
      return s;
    }
    i += one;
    s++;
  } while (i < 32);
  return 0;
}

struct UnkSrcView {
  u32 a;
  u32 b;
};
struct UnkDstView {
  char pad0[4];
  u32 f4;
  u32 f8;
  char pad1[8];
  u16 f14;
};

extern i32 g_unk00aca89c;
extern i32 HIGHGAMEOBJECT;
struct Unk639100Obj;
extern Unk639100Obj *g_unk00ab364c;
extern i32 g_unk00aca008;
extern char *Player[8];
i32 DeletePlatinst(i32 index);

struct Unk005edce0Ent {
  u32 a;
  u32 b;
  u32 c;
  f32 d;
  u16 e;
  u16 id;
  u16 flags;
};

// STUB: LEGOBATMAN 0x005edce0
void FUN_005edce0(void) {
  i32 i;
  if (g_unk00aca89c != 0) {
    g_unk00aca008 = 1;
    char *o = (char *)g_unk00ab364c;
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
      if (*(u8 *)(o + 0x1fc) & 1) {
        u16 pi = *(u16 *)(o + 0xb54);
        if (pi != 0xffff) {
          DeletePlatinst((i16)pi);
          *(u16 *)(o + 0xb54) = 0xffff;
          *(u8 *)(o + 0xb57) = 0;
        }
      }
      o += 0x1648;
    }
  } else {
    g_unk00aca008 = 0;
  }
  u16 *fp = &((Unk005edce0Ent *)g_unk00ac9ce8)[1].flags;
  for (i = 8; i != 0; i--) {
    {
      u16 f = fp[0];
      if ((f & 1) && !(f & 2)) {
        fp[0] = f & 0xfffe;
      }
    }
    {
      u16 f = fp[12];
      if ((f & 1) && !(f & 2)) {
        fp[12] = f & 0xfffe;
      }
    }
    {
      u16 f = fp[24];
      if ((f & 1) && !(f & 2)) {
        fp[24] = f & 0xfffe;
      }
    }
    {
      u16 f = fp[36];
      if ((f & 1) && !(f & 2)) {
        fp[36] = f & 0xfffe;
      }
    }
    fp += 48;
  }
  for (char **pp = Player; pp < Player + 8; pp++) {
    char *pl = *pp;
    if (pl != 0 && (*(u32 *)(pl + 0x1fc) & 1) &&
        (*(u32 *)(pl + 0x1fc) & 0x1000)) {
      NULISTHDR *list = (NULISTHDR *)(pl + 0xb18);
      for (NULISTLNK *n = NuListGetHead(list); n != 0;
           n = NuListGetNext(list, n)) {
        u8 nf = *((u8 *)n + 0x25);
        if ((nf & 1) && !(nf & 2)) {
          continue;
        }
        Unk005edce0Ent *e = (Unk005edce0Ent *)g_unk00ac9ce8;
        i32 k;
        for (k = 0; k < 32; k++, e++) {
          if (!(e->flags & 1)) {
            break;
          }
        }
        if (k >= 32) {
          continue;
        }
        memset(e, 0, 0x18);
        e->id = 0xffff;
        e->flags |= 1;
        e->a = *(u32 *)((u8 *)n + 8);
        e->b = *(u32 *)((u8 *)n + 0xc);
        e->c = *(u32 *)((u8 *)n + 0x10);
        e->id = *(i8 *)(pl + 0x24c);
        e->d = *(f32 *)((u8 *)n + 0x20);
        {
          u8 t = *((u8 *)n + 0x26);
          if (t == 2 || t == 3) {
            e->flags |= 4;
          }
        }
        if (*(void **)(pl + 0xb20) == (void *)n) {
          e->flags |= 8;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005edec0
void FUN_005edec0(UnkSrcView *src) {
  if (src && (src->a & 0x100000)) {
    UnkDstView *d = (UnkDstView *)FUN_005edca0();
    if (d) {
      d->f14 |= 1;
      d->f4 = src->a;
      d->f8 = src->b;
      d->f14 |= 2;
    }
  }
}

struct BTWorld_s;
extern i32 BoltType_FindIDByName(char *name, BTWorld_s *world);

struct Unk5edf00Type {
  char pad0[0x20];
  char name[0x10];
  u64 flags;
  char pad38[0xfb - 0x38];
  u8 id;
  char padFC[0x118 - 0xfc];
};

// STUB: LEGOBATMAN 0x005edf00
void FUN_005edf00(BTWorld_s *world) {
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      for (i32 i = 0; i < area->count; i++) {
        Unk5edf00Type *t = (Unk5edf00Type *)area->types + i;
        if ((t->flags & 1) != 0) {
          t->id = (u8)BoltType_FindIDByName(t->name, world);
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    for (i32 i = 0; i < PlayerItemTypeSys->count; i++) {
      Unk5edf00Type *t = (Unk5edf00Type *)PlayerItemTypeSys->types + i;
      if ((t->flags & 1) != 0) {
        t->id = (u8)BoltType_FindIDByName(t->name, world);
      }
    }
  }
}

extern i32 NuStrICmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x005ee0f0
i16 FUN_005ee0f0(char *name) {
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      u8 *t = area->types;
      for (i16 i = 0; i < area->count; i++, t += 0x118) {
        if (NuStrICmp(name, (char *)t) == 0) {
          return t[0xfe];
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    u8 *t = PlayerItemTypeSys->types;
    for (i16 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x118) {
      if (NuStrICmp(name, (char *)t) == 0) {
        return t[0xfe];
      }
    }
  }
  return -1;
}

extern i32 NuSpecialCompare(void *a, void *b);

// FUNCTION: LEGOBATMAN 0x005ee030
u8 *FUN_005ee030(void *special) {
  if (special == 0) {
    return 0;
  }
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      u8 *t = area->types;
      for (i32 i = 0; i < area->count; i++, t += 0x118) {
        if (NuSpecialCompare(special, t + 0x100) != 0) {
          return t;
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    u8 *t = PlayerItemTypeSys->types;
    for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x118) {
      if (NuSpecialCompare(special, t + 0x100) != 0) {
        return t;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ee1a0
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix) {
  if (ix < 0) {
    return 0;
  }
  PLAYERITEMTYPESYS_s *global = PlayerItemTypeSys;
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      i32 local = ix;
      if (global != 0) {
        local -= global->count;
      }
      if (local >= 0 && local < area->count) {
        return (PLAYERITEMTYPE_s *)(area->types + local * 0x118);
      }
    }
  }
  if (global != 0 && ix < global->count) {
    return (PLAYERITEMTYPE_s *)(global->types + ix * 0x118);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f0250
void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene,
                                  variptr_u *buffer, variptr_u *buffer_end) {
  if (PlayerItemTypeSys != 0)
    Unk005ed990(file);
  PlayerItemTypeSys = PlayerItemTypeSys_Load(file, scene, buffer, buffer_end);
}

struct Unk5f06a0View {
  char pad0[0x238];
  i32 field238;
};

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// STUB: LEGOBATMAN 0x005f0290
void FUN_005f0290(i32 unused, i32 *ids, i32 *count, i32 maximum) {
  i32 ix = 0;
  PLAYERITEMTYPE_s *t = PlayerItemType_FindFromIx(0);
  while (t != 0) {
    u16 *s = (u16 *)t;
    for (i32 k = 0xe6 / 2; k <= 0xf4 / 2; k++) {
      if (s[k] != 0xffff) {
        AddLevelSfxFromId((i16)s[k], ids, count, maximum);
      }
    }
    ix++;
    if (ix < 0) {
      break;
    }
    t = PlayerItemType_FindFromIx(ix);
  }
}

// STUB: LEGOBATMAN 0x005f0480
void FUN_005f0480(u32 *id, u32 flag) {
  u32 z = 0;
  if (id != 0) {
    char *p = FUN_005edc20(WORLD, id);
    if (p != 0) {
      u16 v = *(u16 *)(p + 0x122);
      if (v & 0x20) {
        *(u16 *)(p + 0x122) = v ^ (((flag << 5) ^ v) & 0x20);
      }
      *(u32 *)(p + 0xa0) &= 0xdfffffff;
      id[0] = z;
      id[1] = z;
    }
  }
}

extern f32 FRAMETIME;
extern i32 g_unk00aca8f8;
extern f32 g_unk00ac9fe8;
extern i32 g_unk00ac9fec;

// FUNCTION: LEGOBATMAN 0x005f0420
void FUN_005f0420(void) {
  g_unk00ac9fec = 0;
  if (g_unk00aca8f8 != 0) {
    g_unk00ac9fe8 = 1.0f;
    return;
  }
  f32 z = 0.0f;
  if (g_unk00ac9fe8 > z) {
    g_unk00ac9fe8 = g_unk00ac9fe8 - FRAMETIME;
    if (g_unk00ac9fe8 < z) {
      g_unk00ac9fe8 = z;
      g_unk00ac9fec = 1;
    }
  }
}

struct Unk5f04d0Inner {
  u8 pad0[0x30];
  i32 f30;
  u8 pad34[0xe8 - 0x34];
  u16 fe8;
};
struct Unk5f04d0Obj {
  u8 pad0[0xcc];
  i32 fcc;
  u8 pad0d0[0x104 - 0xd0];
  i32 f104;
  u8 pad108[0x1ac - 0x108];
  i32 f1ac;
  u8 pad1b0[0x20c - 0x1b0];
  u16 f20c;
  u8 pad20e[0x220 - 0x20e];
  i32 f220;
  u8 pad224[0x230 - 0x224];
  i32 f230;
  i32 f234;
  i32 f238;
  u8 pad23c[0x244 - 0x23c];
  Unk5f04d0Inner *f244;
};

extern i32 (*g_unk00ac9ff4)(Unk5f04d0Obj *, i32);
extern const f64 g_unk008513a0;
extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags,
                                      i32 b);
extern "C" void PartRandomizeSeedsUnk(char *p);
extern "C" i32 FUN_005ae160(void);
extern "C" i32 Unk_ObjAction00402685(void *a, void *obj, i32 b, i32 c, i32 d,
                                     i32 e);
extern "C" NUANG NuAngSub(NUANG a, NUANG b);
extern "C" i32 qrand(void);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// STUB: LEGOBATMAN 0x005f04d0
bool FUN_005f04d0(Unk5f04d0Obj *p, i32 v) {
  if (p->f238 == v)
    return true;
  Unk5f04d0Inner *inner = p->f244;
  i32 f30 = inner->f30;
  if (f30 < 0) {
    if (g_unk00ac9ff4) {
      g_unk00ac9ff4(p, v);
      return true;
    }
    return false;
  }
  if (!(f30 & 0x8100)) {
    i32 result = Unk_ObjAction00402685((void *)p->fcc, p, v, p->f220, 1,
                                       (i32)(short)p->f20c);
    if (result == 2) {
      if ((inner->f30 & 0x2020000) != 0) {
        p->f1ac = 0;
        return true;
      }
    }
  }
  if (inner->fe8 != 0xffff) {
    nuvec_s *pos = (nuvec_s *)((u8 *)p + 0x30);
    GameAudio_PlaySfxById((i32)(short)inner->fe8, pos, 0, 0);
  }
  if ((inner->f30 & 0x2020000) == 0) {
    p->f104 |= 0x80;
    PartRandomizeSeedsUnk((char *)p);
  }
  i32 r = qrand();
  i32 r2 = r + (r & 3);
  r2 >>= 2;
  NUANG ang = NuAngSub(0xa000, r2);
  nuvec_s *pos = (nuvec_s *)((u8 *)p + 0x80);
  NuVecRotateY(pos, pos, ang);
  pos->x = pos->x * (f32)g_unk008513a0;
  *(f32 *)((u8 *)p + 0x1c0) = 0.0f;
  pos->y = pos->y * *(f32 *)((u8 *)p + 0x88);
  f32 z = *(f32 *)((u8 *)p + 0x84);
  *(f32 *)((u8 *)p + 0x84) = z < 0.0f ? -z : z;
  p->f1ac = 0;
  return true;
}

// FUNCTION: LEGOBATMAN 0x005f06a0
void SetUnk5f06a0Field238(Unk5f06a0View *p, i32 v) {
  if (p != 0)
    p->field238 = v;
}

struct Unk5f10c0Inner {
  char pad0[0xfb];
  signed char f_fb;
};
struct Unk5f10c0Mid {
  char pad0[8];
  Unk5f10c0Inner *inner;
};
struct Unk5f10c0View {
  char pad0[0xb20];
  Unk5f10c0Mid *mid;
};

struct Unk5f0f60Slot {
  char pad0[0x82];
  u16 f82;
  char pad84[0x24 - 4];
};
struct Unk5f0f60Inner {
  char pad0[0x82];
  Unk5f0f60Slot slots_[1];
};
struct Unk5f0f60Ptr {
  char pad0[2];
  u16 f2;
};
struct Unk5f0f60Node {
  NULISTLNK link;
  char pad8[0x14 - 8];
  Unk5f0f60Ptr *p14;
  char pad18[0x26 - 0x18];
  u8 b26;
};
struct Unk5f0f60Cnt {
  char pad0[0xfd];
  signed char b_fd;
};
struct Unk5f0f60Item {
  char pad0[8];
  Unk5f0f60Cnt *p8;
};

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAtan2D(f32 dx, f32 dy);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
extern f32 FRAMETIME;

struct Unk5f0720 {
  char pad0[0x30];
  nuvec_s pos;
  char pad1[0x80 - 0x3c];
  nuvec_s vel;
  char pad2[0xe8 - 0x8c];
  f32 f_e8;
  char pad3[0x140 - 0xec];
  u16 ang;
  char pad4[0x23d - 0x142];
  u8 flag;
};

// STUB: LEGOBATMAN 0x005f0720
void FUN_005f0720(Unk5f0720 *o) {
  f32 px = o->pos.x;
  f32 py = o->pos.y;
  f32 pz = o->pos.z;
  nuvec_s v;
  nuvec_s n;
  u16 a;
  if (o->flag) {
    n.x = -o->vel.x;
    n.y = -o->vel.y;
    n.z = -o->vel.z;
    a = NuAtan2D(n.x, n.z);
    NuVecRotateY(&v, &n, -(i32)a);
  } else {
    a = NuAtan2D(o->vel.x, o->vel.z);
    NuVecRotateY(&v, &o->vel, -(i32)a);
  }
  u16 b = (u16)(NuAtan2D(-px, v.z) + 0x4000);
  NuMtxSetRotationX((numtx_s *)o, b);
  NuMtxRotateY((numtx_s *)o, a);
  o->ang += (u16)(i32)(FRAMETIME * 131072.0);
  NuMtxPreRotateY((numtx_s *)o, o->ang);
  f32 t = o->vel.x;
  o->pos.x = t * px + px;
  o->pos.y = o->vel.y * t + py;
  o->pos.z = o->vel.z * t + pz;
  o->vel.y = t * o->f_e8 + o->vel.y;
}

// STUB: LEGOBATMAN 0x005f0f60
i32 FUN_005f0f60(u8 *obj, Unk5f0f60Item *item) {
  if (obj != 0 && item != 0) {
    i32 off = 0;
    i32 i = 0;
    for (; i < item->p8->b_fd; i++, off += 0x24) {
      NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
      Unk5f0f60Node *n;
      for (n = (Unk5f0f60Node *)NuListGetHead(list); n != 0;
           n = (Unk5f0f60Node *)NuListGetNext(list, &n->link)) {
        if (item != (Unk5f0f60Item *)n && (n->b26 == 0 || n->b26 == 1) &&
            n->p14 != 0 &&
            (n->p14->f2 & *(u16 *)((u8 *)item->p8 + off + 0x82)) != 0)
          break;
      }
      if (n == 0)
        return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005f10c0
i32 GetUnk5f10c0(Unk5f10c0View *p) {
  if (p != 0 && p->mid != 0 && p->mid->inner != 0)
    return p->mid->inner->f_fb;
  return -1;
}

struct Unk5f10f0Inner {
  char pad0[0x30];
  __int64 f30;
};
struct Unk5f10f0Mid {
  char pad0[8];
  Unk5f10f0Inner *inner;
};
struct Unk5f10f0View {
  char pad0[0xb20];
  Unk5f10f0Mid *mid;
};

// FUNCTION: LEGOBATMAN 0x005f10f0
__int64 GetUnk5f10f0(Unk5f10f0View *p) {
  if (p != 0 && p->mid != 0 && p->mid->inner != 0)
    return p->mid->inner->f30;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f1120
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object) {
  if (object != 0)
    return object->carried_item_flags;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;

// GLOBAL: LEGOBATMAN 0x009604d0
extern i32 LEGOCONTEXT_WEAPONIN;

// GLOBAL: LEGOBATMAN 0x009604d4
extern i32 LEGOCONTEXT_WEAPONOUT;

i32 NuAtan2D(f32 dx, f32 dy);

i32 NuStrICmp(const char *a, const char *b);

struct GIZMOPICKUPSYS_s {
  GIZMOPICKUPTYPE_s *types; // 0x00
};

// GLOBAL: LEGOBATMAN 0x009652e4
extern GIZMOPICKUPSYS_s *GizmoPickupSys;

struct PLAYERITEMTYPE_s {
  u32 pad0[0x30 / 4];
  u64 flags; // 0x30
  u32 pad38[(0xf8 - 0x38) / 4];
  i16 wf8; // 0xf8
};

// Carried-item list nodes: the item's type at +8.

// FUNCTION: LEGOBATMAN 0x005f1140
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, PLAYERITEMTYPE_s *type) {
  if ((type->flags & 0x2000000000ull) != 0 && *((u8 *)obj + 0x24c) != 0xff)
    return 1;
  if ((type->flags & 0x81) != 0)
    return 0;
  if ((*(u64 *)((u8 *)obj + 0xb38) & type->flags) == type->flags) {
    NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
    for (PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list); node != 0;
         node = (PLAYERITEM_s *)NuListGetNext(list, &node->link)) {
      if (node->type == type)
        return 1;
    }
  }
  return 0;
}

struct Unk005f1f50Inner {
  char pad0[0x30];
  u64 flags;
};
struct Unk005f1f50Mid {
  char pad0[8];
  Unk005f1f50Inner *inner;
};
struct Unk005f1f50Obj {
  char pad0[0x9db];
  i8 b9db;
  char pad9dc[0xb20 - 0x9dc];
  Unk005f1f50Mid *mid;
};
extern i32 g_unk00960584;

struct Unk5f1810View {
  char pad0[0xb50];
  u16 field;
};

// FUNCTION: LEGOBATMAN 0x005f11e0
void FUN_005f11e0(u8 *obj) {
  NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
  *(u64 *)(obj + 0xb40) = 0;
  for (u8 *node = (u8 *)NuListGetHead(list); node != 0;
       node = (u8 *)NuListGetNext(list, (NULISTLNK *)node)) {
    if (node[0x26] == 2) {
      *(u64 *)(obj + 0xb40) |= *(u64 *)(*(u8 **)(node + 8) + 0x30);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f1240
__int64 PlayerItems_GetField64(char *p) {
  if (p)
    return *(__int64 *)(p + 0xb40);
  return 0;
}

struct Unk5f1330Mid {
  int pad0[2];
  int f8;
};
struct Unk5f1330Obj {
  char pad0[0xb20];
  Unk5f1330Mid *mid;
};

// FUNCTION: LEGOBATMAN 0x005f1260
PLAYERITEM_s *FUN_005f1260(GameObject_s *obj, u64 mask) {
  NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
  for (PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list); node != 0;
       node = (PLAYERITEM_s *)NuListGetNext(list, &node->link)) {
    if (*((u8 *)node + 0x26) == 2 && (node->type->flags & mask) == mask)
      return node;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f1330
Unk5f1330Mid *PlayerItems_GetMidIfSet(Unk5f1330Obj *p) {
  if (p) {
    Unk5f1330Mid *m = p->mid;
    if (m && m->f8 != 0)
      return m;
  }
  return 0;
}

struct Unk5f1480Inner {
  char pad0[8];
  struct Unk5f1480Flags *p8;
  char pad0c[0x24 - 0xc];
  u8 b24;
};
struct Unk5f1480Flags {
  char pad0[0x30];
  u64 f30;
};
struct Unk5f1480Obj {
  char pad0[0xb20];
  Unk5f1480Inner *inner;
};

struct Unk5f13d0Item {
  char pad0[0x30];
  u64 f30;
  char pad38[0xf6 - 0x38];
  u16 sf6;
};
struct Unk5f13d0Ext {
  u32 flags;
  u32 val;
};
struct Unk5f13d0Node {
  char pad0[8];
  Unk5f13d0Item *item;
  Unk5f13d0Ext ext;
};
struct Unk5f13d0Obj {
  char pad0[0xb18];
  NULISTHDR list;
  char pad_list[0xb38 - 0xb18 - sizeof(NULISTHDR)];
  u64 f38;
  char pad40[0xb50 - 0xb40];
  u16 s50;
  u16 s52;
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

// FUNCTION: LEGOBATMAN 0x005f1380
void FUN_005f1380(char *o) {
  if (o != 0) {
    memset(o, 0, 0x138);
    NULISTHDR *l = (NULISTHDR *)(o + 0xf0);
    char *n = o;
    for (int i = 6; i != 0; i--) {
      NuListAppend(l, (NULISTLNK *)n);
      n += 0x28;
    }
    *(u16 *)(o + 0x134) = 0xffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005f13d0
void FUN_005f13d0(Unk5f13d0Obj *o) {
  if (o != 0) {
    o->f38 = 0;
    o->s50 = 0;
    for (Unk5f13d0Node *n = (Unk5f13d0Node *)NuListGetHead(&o->list); n != 0;
         n = (Unk5f13d0Node *)NuListGetNext(&o->list, (NULISTLNK *)n)) {
      o->f38 |= n->item->f30;
      u32 v = 0;
      Unk5f13d0Ext *e = &n->ext;
      if (n->item != 0) {
        v = n->item->sf6;
      }
      if (e != 0 && (e->flags & 0x100000) != 0) {
        v |= e->val;
      }
      o->s50 |= (u16)v;
      if ((n->item->f30 & 2) != 0) {
        o->s52 |= (u16)v;
      }
    }
    FUN_005f11e0((u8 *)o);
  }
}

// FUNCTION: LEGOBATMAN 0x005f1480
i32 FUN_005f1480(Unk5f1480Obj *o) {
  if (o != 0 && o->inner != 0 && o->inner->p8 != 0 &&
      (o->inner->p8->f30 & 1) != 0) {
    return o->inner->b24 > 0;
  }
  return 0;
}

f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005f14c0
i32 FUN_005f14c0(nuvec_s *a, nuvec_s *b, nuvec_s *out) {
  if (a == NULL || b == NULL || out == NULL) {
    return 0;
  }
  nuvec_s d;
  f32 dist = NuVecXZDist(b, a, &d);
  if (dist > 0.01f) {
    d.y = b->y - a->y;
    out->x = d.x * 1.5 / dist;
    out->z = d.z * 1.5 / dist;
    f32 t = dist / 1.5;
    out->y = (d.y * 2.0 + 5.0 * t * t) / (t * 2.0);
    return 1;
  }
  return 0;
}

extern const f32 g_unk008510a4;

struct Sub2400 {
  char pad0[0x208];
  i8 f208;
};
struct Sub54 {
  char pad0[0x24];
  Sub2400 *f24;
};
struct Sub50 {
  char pad0[0x14];
  i32 f14[1];
};
struct Src005f1580 {
  char pad0[0x50];
  Sub50 *f50;
  Sub54 *f54;
  char pad1[0x80 - 0x58];
  nuvec_s f80;
  char pad2[0xbc8 - 0x8c];
  char fbc8[1];
};
struct Dst005f1580 {
  char pad0[0x30];
  nuvec_s f30;
  char pad1[0x80 - 0x3c];
  nuvec_s f80;
  char pad2[0x10c - 0x8c];
  u32 f10c;
  char pad3[0x148 - 0x110];
  u32 f148;
  char pad4[0x238 - 0x14c];
  Src005f1580 *f238;
  char pad5;
  u8 f23d;
  char pad6[0x248 - 0x23e];
  f32 f248;
};

// FUNCTION: LEGOBATMAN 0x005f1580
i32 FUN_005f1580(Src005f1580 *src, Dst005f1580 *dst) {
  if (src == 0 || dst == 0) {
    return 0;
  }
  i32 idx = src->f54->f24->f208;
  nuvec_s *p;
  if (idx != -1 && src->f50->f14[idx] != 0) {
    p = (nuvec_s *)(src->fbc8 + idx * 0x40);
  } else {
    p = &src->f80;
  }
  dst->f23d = 0;
  if (FUN_005f14c0(&dst->f30, p, &dst->f80) == 0) {
    return 0;
  }
  dst->f148 &= ~2;
  dst->f248 = g_unk008510a4;
  dst->f10c |= 0x400;
  dst->f238 = src;
  dst->f23d = 1;
  return 1;
}

struct V5f1620 {
  char pad0[0x30];
  nuvec_s f30;
  char pad1[0x80 - 0x3c];
  nuvec_s f80;
  char pad2[0xe0 - 0x8c];
  f32 fe0;
  char pad3[0x148 - 0xe4];
  u32 f148;
  char pad4[0x17c - 0x14c];
  f32 f17c;
  char pad5[0x188 - 0x180];
  f32 f188;
  char pad6[0x1dc - 0x18c];
  f32 f1dc;
  char pad7[0x21a - 0x1e0];
  u8 f21a;
  char pad8[0x244 - 0x21b];
  u32 *f244;
  char pad9[0x24c - 0x248];
  u8 f24c;
  char pad10[3];
};
struct V5f1620b {
  char pad0[0x5a];
  u16 f5a;
};
extern f32 g_unk00851344;
extern u8 *Part;
extern i32 MAXPARTS;
extern const f64 g_unk00851bb8;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005f1620
V5f1620 *FUN_005f1620(V5f1620 *ref, f32 range, f32 extra, V5f1620 *only) {
  f32 t;
  f32 d;
  f32 best;
  V5f1620 *result = 0;
  nuvec_s vec;
  if (range > 0.0f)
    best = range * range;
  else
    best = g_unk00851344;
  V5f1620 *part = (V5f1620 *)Part;
  for (i32 i = 0; i < MAXPARTS; i++, part++) {
    if (only != 0) {
      part = only;
      i = MAXPARTS;
    }
    if ((part->f148 & 1) == 0)
      continue;
    if ((part->f21a & 4) == 0 || (part->f21a & 0x10) == 0)
      continue;
    u64 fl = *(u64 *)(part->f244 + 0x30 / 4);
    if ((fl & 0x2000000000ULL) != 0 && ref->f24c != 0xff)
      continue;
    if ((fl & 0x40000000ULL) != 0)
      continue;
    if ((ref->f188 - ref->f17c) * g_unk00851bb8 + ref->f188 < part->f30.y)
      continue;
    if (ref->f17c > part->f30.y)
      continue;
    d = NuVecXZDistSqr(&ref->f80, &part->f30, &vec);
    if (!(d < best))
      continue;
    if (range > 0.0f) {
      t = range + (ref->f1dc + part->fe0);
      if (t * t <= d)
        continue;
      if (extra > 0.0f) {
        t = (ref->f1dc + part->fe0) + extra;
        if (t * t > d)
          continue;
      }
    }
    NuVecRotateY(&vec, &vec, -((V5f1620b *)ref)->f5a);
    if (vec.z >= 0.0f)
      continue;
    best = d;
    result = part;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x005f1810
u16 GetUnk5f1810(Unk5f1810View *p) {
  if (p != 0)
    return p->field;
  return 0;
}

struct Unk5f1f20View {
  char pad0[0xa0];
  u32 flags;
};

// STUB: LEGOBATMAN 0x005f1f20
static i32 Unk5f1f20(Unk5f1f20View *p) {
  if (p != NULL && !(p->flags & 1) && (p->flags & 0x800000) &&
      (p->flags & 0x4000) && !(p->flags & 0x20000000)) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f1f50
void Unk005f1f50(Unk005f1f50Obj *obj) {
  if (g_unk00960584 != -1 && obj->b9db == g_unk00960584) {
    if (obj->mid != 0 && obj->mid->inner != 0 &&
        (obj->mid->inner->flags & 0x8000) != 0) {
      obj->mid = 0;
    }
    obj->b9db = -1;
  }
}

struct Unk005f1fa0Info {
  char pad0[0xde];
  u16 id;
};
struct Unk005f1fa0Ref {
  char pad0[8];
  Unk005f1fa0Info *info;
};
struct Unk005f1fa0Obj {
  char pad0[0x5a];
  u16 angle;
  char pad5c[0x9bc - 0x5c];
  Unk005f1fa0Ref *ref;
  char pad9c0[0x9d0 - 0x9c0];
  u16 id9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 b9d9;
  char pad9da[0x112c - 0x9da];
  void *pad;
};
u16 GamePad_InputAngle(void *object, void *pad);

// FUNCTION: LEGOBATMAN 0x005f1fa0
i32 Unk005f1fa0(Unk005f1fa0Obj *obj) {
  if (obj->b9d9 == 1) {
    if (obj->id9d0 == obj->ref->info->id) {
      obj->angle = GamePad_InputAngle(obj, obj->pad);
    }
    return 1;
  }
  return 0;
}

struct LightList005f2830 {
  NuDynamicLight **lights;
  u8 pad4;
  u8 flag5;
  u8 flag6;
};

struct Unk005f2190Mtx {
  f32 m[16];
};
struct Unk005f2190Item {
  char pad0[4];
  f32 pos[3];
  f32 rot[3];
  Unk005f2190Item *info14;
};
struct Unk005f2190Item14 {
  i16 idx;
};
struct Unk005f2190Info {
  char pad0[0x10];
  f32 rot[3];
  u32 pad1c;
  u8 flags20;
};
struct Unk005f2190Item2 {
  char pad0[0x14];
  Unk005f2190Info *info;
};
struct Unk005f2190Cfg {
  char pad0[0x24];
  i8 *table;
};
struct Unk005f2190Obj {
  char pad0[0x50];
  i32 *slots;
  struct {
    char pad0[0x24];
    char *chr;
  } *cfg;
  char pad58[0xb98 - 0x58];
  Unk005f2190Mtx mtx[1];
};
extern "C" void FUN_00691d10(void *a, void *s);
void NuMtxMulR(void *m, void *m0, void *m1);
void NuMtxTranslate(void *m, void *v);

struct Unk5f1Vec {
  f32 x, y, z;
};
struct Unk5f1Tgt {
  char pad0[8];
  char *p8;
  char pad1[0x58 - 0xc];
  f32 x;
  f32 pad5c;
  f32 z;
};
extern "C" f32 NuVecNorm(Unk5f1Vec *out, Unk5f1Vec *v);
extern "C" i32 AnimSpeedXZ(void *model, i32 animation, f32 *x, f32 *z);
extern "C" f32 AnimSpeedZ(void *model, i32 animation);
extern "C" void NuVecRotateY2(Unk5f1Vec *v, Unk5f1Vec *v0, i32 a);
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x005f1ff0
i32 FUN_005f1ff0(char *o) {
  Unk5f1Vec *vel = (Unk5f1Vec *)(o + 0x1440);
  *(f32 *)(o + 0x1440) = 0.0f;
  *(f32 *)(o + 0x1448) = 0.0f;
  if (*(u8 *)(o + 0x9d9) == 0) {
    Unk5f1Tgt *t = *(Unk5f1Tgt **)(o + 0x9bc);
    if (t != NULL) {
      Unk5f1Vec p;
      if (*(u8 *)(o + 0x9e1) != 0) {
        p.x = t->x;
        p.z = t->z;
      } else {
        Unk5f1Vec d;
        d.x = *(f32 *)(o + 0x5c) - t->x;
        d.y = 0.0f;
        d.z = *(f32 *)(o + 0x64) - t->z;
        NuVecNorm(&d, &d);
        Unk5f1Tgt *t2 = *(Unk5f1Tgt **)(o + 0x9bc);
        d.x = d.x * 0.245f;
        d.z = d.z * 0.245f;
        p.x = t2->x + d.x;
        p.z = t2->z + d.z;
      }
      vel->x = (p.x - *(f32 *)(o + 0x5c)) * 5.0;
      *(f32 *)(o + 0x1448) = (p.z - *(f32 *)(o + 0x64)) * 5.0;
    } else {
      Unk5f1Vec v;
      if (AnimSpeedXZ(*(void **)(o + 0x50), *(i16 *)(o + 0x9d0), &v.x, &v.z)) {
        NuVecRotateY((nuvec_s *)vel, (nuvec_s *)&v, *(u16 *)(o + 0x5a));
      }
    }
  } else if (*(u8 *)(o + 0x9d9) == 1) {
    Unk5f1Tgt *t = *(Unk5f1Tgt **)(o + 0x9bc);
    if (*(u16 *)(o + 0x9d0) == *(u16 *)(t->p8 + 0xde)) {
      f32 s = AnimSpeedZ(*(void **)(o + 0x50), *(i16 *)(o + 0x9d0));
      if (s <= 0.0f) {
        s = *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xac);
      }
      i32 ang = *(u16 *)(o + 0x5a);
      vel->x = NuSinApprox(ang) * s;
      *(f32 *)(o + 0x1448) = NuSinApprox(ang + 0x4000) * s;
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x005f2190
void __fastcall FUN_005f2190(Unk005f2190Obj *self, int dummy,
                             Unk005f2190Item2 *item, Unk005f2190Mtx *out) {
  Unk005f2190Obj *const _t = self;
  if (_t != NULL && item != NULL && out != NULL) {
    i32 idx;
    if (item->info != NULL) {
      idx = *(i8 *)(*(char **)((char *)_t->cfg + 0x24) + *(i16 *)item->info +
                    0x1dc);
    } else {
      idx = *(i8 *)(*(char **)((char *)_t->cfg + 0x24) + 0x208);
    }
    if (idx != -1 && _t->slots[idx + 5] != 0) {
      *out = _t->mtx[idx];
      if (item->info->flags20 & 2) {
        Unk005f2190Mtx tmp;
        FUN_00691d10(&tmp, item->info->rot);
        u32 x = ((u32 *)out->m)[12];
        u32 y = ((u32 *)out->m)[13];
        u32 z = ((u32 *)out->m)[14];
        NuMtxMulR(out, &tmp, out);
        ((u32 *)out->m)[12] = x;
        ((u32 *)out->m)[13] = y;
        ((u32 *)out->m)[14] = z;
      }
      if (item->info->flags20 & 1) {
        NuMtxTranslate(out, (char *)item->info + 4);
      }
    } else {
      *out = *(Unk005f2190Mtx *)((char *)_t + 0xb8);
    }
  }
}

extern f32 g_unk00851344;
extern nuvec_s v001;
extern i32 MAXPARTS;
extern u8 *Part;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 PlayerItems_DontPickUpItemType(void *obj, void *type);

// STUB: LEGOBATMAN 0x005f2270
u8 *FUN_005f2270(u8 *obj, u8 *only) {
  nuvec_s rot;
  nuvec_s diff;
  u8 *result = NULL;
  f32 best;
  i32 i = 0;
  u8 *p;
  NuVecRotateY(&rot, &v001, *(u16 *)(obj + 0x5a));
  p = Part;
  best = g_unk00851344;
  if (MAXPARTS > 0) {
    for (; i < MAXPARTS; i++, p += 0x250) {
      if (only != NULL) {
        p = only;
        i = MAXPARTS;
      }
      if ((*(u32 *)(p + 0x148) & 1) && (*(u32 *)(p + 0x148) & 2) &&
          (p[0x21a] & 4) && *(u8 **)(p + 0x244) != NULL && (p[0x21a] & 0x10)) {
        u8 *type = *(u8 **)(p + 0x244);
        if (!((*(u32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0x148) &
               0x200) &&
              !(*(u32 *)(obj + 0x1418) & 0x400000) &&
              (*(u64 *)(type + 0x30) & 0x200000)) &&
            PlayerItems_DontPickUpItemType(obj, type) == 0) {
          f32 dist = NuVecDistSqr((nuvec_s *)(p + 0x30),
                                  (nuvec_s *)(obj + 0x80), &diff);
          if (best > dist) {
            f32 r = *(f32 *)(obj + 0x1dc) + *(f32 *)(p + 0xe0) + 0.25;
            if (r * r > dist && rot.z * diff.z + rot.x * diff.x > 0.0) {
              best = dist;
              result = p;
            }
          }
        }
      }
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x005f23e0
i32 FUN_005f23e0(char *obj) {
  if (*(u8 *)(obj + 0x9d9) == 7) {
    *(f32 *)(obj + 0x1440) =
        (*(f32 *)(obj + 0x94c) - *(f32 *)(obj + 0x5c)) * 5.0;
    *(f32 *)(obj + 0x1448) =
        (*(f32 *)(obj + 0x954) - *(f32 *)(obj + 0x64)) * 5.0;
    return 1;
  }
  return 0;
}

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

i32 FaceOpponent(GameObject_s *object, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x005f2420
i32 FUN_005f2420(char *obj) {
  u8 m = *(u8 *)(obj + 0x9d9);
  if (m == 3) {
    FaceOpponent((GameObject_s *)obj, 0);
    return 1;
  }
  if (m == 2) {
    if (*(i32 *)(obj + 0x9bc) != 0) {
      char *p = *(char **)(obj + 0x9ac);
      if (p != 0) {
        p += 0x58;
      } else {
        p = *(char **)(obj + 0x9a8);
        if (p != 0) {
          p += 0x80;
        } else {
          if (*(i32 *)(obj + 0x9b0) != 0)
            return 0;
          p = *(char **)(obj + 0x9b4);
          if (p == 0)
            return 0;
          p += 0x10;
        }
      }
      if (p != 0) {
        *(i16 *)(obj + 0x5a) =
            (i16)NuAtan2D(*(f32 *)p - *(f32 *)(obj + 0x5c),
                          *(f32 *)(p + 8) - *(f32 *)(obj + 0x64));
        return 1;
      }
    }
  } else if (m == 1) {
    char *t = *(char **)(obj + 0x9bc);
    if (t != 0 && (*(u8 *)(t + 0x148) & 1)) {
      *(i16 *)(obj + 0x5a) =
          (i16)NuAtan2D(*(f32 *)(t + 0x30) - *(f32 *)(obj + 0x5c),
                        *(f32 *)(t + 0x38) - *(f32 *)(obj + 0x64));
      return 1;
    }
  } else if (m == 0) {
    char *t = *(char **)(obj + 0x9bc);
    if (t != 0) {
      u32 f = *(u32 *)(t + 0xa0);
      if ((f & 0x800000) && (f & 0x4000) && !(f & 1)) {
        *(i16 *)(obj + 0x5a) =
            (i16)NuAtan2D(*(f32 *)(t + 0x58) - *(f32 *)(obj + 0x5c),
                          *(f32 *)(t + 0x60) - *(f32 *)(obj + 0x64));
        return 1;
      }
    }
  } else if (m == 6) {
    char *t = *(char **)(obj + 0x9b8);
    if (t != 0) {
      *(i16 *)(obj + 0x5a) =
          (i16)NuAtan2D(*(f32 *)(t + 0x10) - *(f32 *)(obj + 0x5c),
                        *(f32 *)(t + 0x18) - *(f32 *)(obj + 0x64));
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f27d0
char *FUN_005f27d0(variptr_u *buf, variptr_u *buf_end, i32 count) {
  if (buf == 0 || buf_end == 0 || count == 0)
    return 0;
  char *p = (char *)GameBufferAlloc(buf, buf_end, 8);
  if (p != 0) {
    void *a = GameBufferAlloc(buf, buf_end, count * 4);
    *(void **)p = a;
    if (a != 0) {
      p[4] = (char)count;
      return p;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f2830
void LightList_DestroyAll(LightList005f2830 *list) {
  i32 i = 0;
  if (list != 0) {
    while (list->lights[i] != 0) {
      NuDynamicLight::destroy(list->lights[i]);
      list->lights[i] = 0;
      i++;
    }
    list->flag5 = 0;
    list->flag6 = 0;
  }
}

extern f32 g_unk0096217c[];
extern char GAMERAND[];
f32 NuFloatRand(void *rand);
f32 SeekLinearF(f32 current, f32 target, f32 step);

// FUNCTION: LEGOBATMAN 0x005f2a00
void FUN_005f2a00(f32 step) {
  for (i32 i = 0; i < 4; i++) {
    if (g_unk0096217c[i * 2] == g_unk0096217c[i * 2 + 1]) {
      g_unk0096217c[i * 2] = NuFloatRand(GAMERAND);
    }
    g_unk0096217c[i * 2 + 1] =
        SeekLinearF(g_unk0096217c[i * 2 + 1], g_unk0096217c[i * 2], step);
  }
}

extern float DAT_00962180[][2];

// STUB: LEGOBATMAN 0x005f2a60
u32 FUN_005f2a60(int idx) {
  int i = idx & 0x80000003;
  if (i < 0)
    i = ((i - 1) | 0xfffffffc) + 1;
  u32 r;
  r = (u8)((0x73 - (int)(DAT_00962180[i][0] * -140.0)) >> 0) << 8;
  r |= (u8)(-16 - (int)(DAT_00962180[i][0] * -15.0));
  return (((u32)(int)(DAT_00962180[i][0] * 70.0) | 0xffffff00) << 16) | r;
}
// write it here

// FUNCTION: LEGOBATMAN 0x005f3420
void FUN_005f3420(u8 *obj, u8 *p, u8 v) {
  if (obj != 0 && p != 0) {
    p[0x26] = v;
    FUN_005f11e0(obj);
  }
}

void PlayerItems_RemoveItem(GameObject_s *obj, PLAYERITEM_s *item, i32 drop);

struct Unk5f3520Res {
  char pad0[0x10c];
  u32 f10c;
  char pad110[0x23d - 0x110];
  u8 f23d;
  char pad23e[0x248 - 0x23e];
  f32 f248;
};

struct Unk5f3520Inner {
  char pad0[0x106];
  u8 f106;
};

struct Unk5f3520Target {
  char pad0[0x30];
  nuvec_s f30;
  char pad3c[0xb0 - 0x3c];
  Unk5f3520Inner *fb0;
};

struct Unk5f3520Sub {
  char pad0[0x24];
  struct {
    char pad0[0x208];
    i8 f208;
  } *f24;
};

struct Unk5f3520Src {
  char pad0[0x50];
  struct {
    char pad0[0x14];
    u32 f14[1];
  } *f50;
  Unk5f3520Sub *f54;
};

struct Unk5f3520Type {
  char pad0[0x40];
  f32 f40;
};

Unk5f3520Res *FUN_005f2d70(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f,
                           i32 g, void *h, f32 i);
void FUN_005f0ec0(void *t);

// STUB: LEGOBATMAN 0x005f3520
Unk5f3520Res *FUN_005f3520(Unk5f3520Src *src, Unk5f3520Target *dst) {
  Unk5edb90Id id;
  nuvec_s vec;
  Unk5f3520Type *type;
  if (src && dst && dst->fb0 && dst->fb0->f106 != 0xff) {
    type = (Unk5f3520Type *)PlayerItemType_FindFromIx((i8)dst->fb0->f106);
    if (type && FUN_005edb90(&id, WORLD, (char *)dst)) {
      i32 ix = src->f54->f24->f208;
      nuvec_s *from;
      if (ix != -1 && src->f50->f14[ix] != 0)
        from = (nuvec_s *)((char *)src + ix * 64 + 0xbc8);
      else
        from = (nuvec_s *)((char *)src + 0x80);
      if (FUN_005f14c0(&dst->f30, from, &vec)) {
        Unk5f3520Res *r =
            FUN_005f2d70(0, dst, &vec, type, &id, 1, 0, src, type->f40);
        if (r) {
          FUN_005f0ec0(type);
          r->f10c |= 0x400;
          r->f248 = g_unk008510a4;
          r->f23d = 1;
        }
        return r;
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x005f3670
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop,
                             unsigned __int64 mask) {
  NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
  PLAYERITEM_s *node;
  PLAYERITEM_s *next;
  for (node = (PLAYERITEM_s *)NuListGetHead(list); node != 0; node = next) {
    next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
    u32 f = *((u8 *)node + 0x25) & 1;
    if ((f && a) || (!f && b)) {
      if (mask == 0 || (node->type->flags & mask) != 0)
        PlayerItems_RemoveItem(obj, node, drop);
    }
  }
}

struct nuvec_s;
int PlayerItems_DropItem(GameObject_s *, PLAYERITEM_s *, int, nuvec_s *);

static f32 NuSinApprox(i32 angle);
i32 qrand(void);
extern f32 g_unk0096216c;

// FUNCTION: LEGOBATMAN 0x005f39c0
void PlayerItems_DropItems(GameObject_s *obj, unsigned __int64 need,
                           unsigned __int64 exclude, i32 all, i32 drop) {
  if (obj != 0 && need != 0) {
    NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
    PLAYERITEM_s *node;
    PLAYERITEM_s *next;
    for (node = (PLAYERITEM_s *)NuListGetHead(list); node != 0; node = next) {
      next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
      if (all != 0 || (*((u8 *)node + 0x25) & 1) == 0) {
        unsigned __int64 f = node->type->flags;
        if ((f & need) != 0 && (f & exclude) == 0) {
          if (*((u8 *)obj + 0x24c) == 0xff && (f & 1) != 0) {
            nuvec_s v;
            u16 ang = qrand();
            v.x = NuSinApprox(ang) * g_unk0096216c + *(f32 *)((u8 *)obj + 0x68);
            v.z = NuSinApprox(ang + 0x4000) * g_unk0096216c +
                  *(f32 *)((u8 *)obj + 0x70);
            v.y = g_unk0096216c;
            PlayerItems_DropItem(obj, node, drop, &v);
          } else {
            PlayerItems_DropItem(obj, node, drop, 0);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f3ae0
int PlayerItems_DropCurrent(GameObject_s *obj, int a, nuvec_s *v) {
  if (obj != 0)
    return PlayerItems_DropItem(obj, *(PLAYERITEM_s **)((char *)obj + 0xb20), a,
                                v);
  return 0;
}

struct PlayerItemCountView {
  char pad0[8];
  int f8;
  char pad0c[0x18 - 0xc];
  f32 f18;
  char pad1c[0x24 - 0x1c];
  u8 count;
  u8 flags;
};
struct PlayerItemOwnerView {
  char pad0[0xb20];
  PlayerItemCountView *item;
};
extern f32 g_playeritem_962148;

extern int g_playeritem_960550;
i32 FUN_005f3b10(i32 v);
void ResetAnimPacket(void *packet, i32 animation);

// STUB: LEGOBATMAN 0x005f3b10
static i32 FUN_005f3b10(u8 *obj, u8 *item, i32 a) {
  u8 *type = *(u8 **)(item + 8);
  if (g_playeritem_962148 > 0.0f && ((*(u64 *)(type + 0x30)) & 1) != 0 &&
      (item[0x25] & 1) == 0 && item[0x24] == 0) {
    if (PlayerItems_DropItem((GameObject_s *)obj, (PLAYERITEM_s *)item, 0, 0) !=
        0) {
      return 1;
    }
  }
  type = *(u8 **)(item + 8);
  if (type[0xfd] != 0) {
    i32 idx = FUN_005f0f60(obj, (Unk5f0f60Item *)item);
    if (idx == -1) {
      if (a != 0) {
        if ((item[0x25] & 1) == 0) {
          if (PlayerItems_DropItem((GameObject_s *)obj, (PLAYERITEM_s *)item, 1,
                                   0) == 0) {
            return 0;
          }
        } else {
          return 0;
        }
      }
    } else {
      u8 *slot;
      if (obj != 0) {
        item[0x26] = 0;
        FUN_005f11e0(obj);
      }
      slot = type + idx * 0x24 + 0x80;
      *(u8 **)(item + 0x14) = slot;
      *(f32 *)(item + 0x1c) = *(f32 *)(slot + 0x1c);
    }
  } else {
    if (obj != 0) {
      item[0x26] = 0;
      FUN_005f11e0(obj);
    }
    *(u8 **)(item + 0x14) = 0;
  }
  if (*(u8 **)(obj + 0xb20) == item) {
    *(u8 **)(obj + 0xb20) = 0;
  }
  return 1;
}

// STUB: LEGOBATMAN 0x005f3bf0
void FUN_005f3bf0(u8 *obj) {
  u8 *item;
  if (*(char *)(obj + 0x9db) != g_playeritem_960550) {
    return;
  }
  u8 t = obj[0x9d9];
  if (t == 4) {
    item = *(u8 **)(obj + 0x9bc);
    if (item != NULL && (item[0x27] & 1)) {
      if (FUN_005f3b10(*(char *)(obj + 0x9e1)) == 0) {
        FUN_005f3420(obj, *(u8 **)(obj + 0x9bc), 2);
      }
      *(u8 **)(obj + 0x9bc) = NULL;
    }
    *(char *)(obj + 0x9db) = -1;
    ResetAnimPacket(obj + 8, -1);
  } else if (t == 5) {
    if (*(u8 **)(obj + 0x9bc) != NULL) {
      (*(u8 **)(obj + 0x9bc))[0x26] = 2;
      FUN_005f11e0(obj);
      *(char *)(obj + 0x9db) = -1;
      ResetAnimPacket(obj + 8, -1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f44e0
void PlayerItems_Consume(PlayerItemOwnerView *obj, u8 amount) {
  if (obj == NULL) {
    return;
  }
  if (obj->item == NULL || obj->item->f8 == 0 || (obj->item->flags & 1) ||
      obj->item->count == 0) {
    return;
  }
  obj->item->count -= amount;
  if (obj->item->count <= 0) {
    if (g_playeritem_962148 > 0.0f) {
      obj->item->f18 = g_playeritem_962148;
    } else {
      PlayerItems_DropCurrent((GameObject_s *)obj, 0, NULL);
    }
  }
}

extern int g_playeritem_960550;
int FUN_005f3ca0(GameObject_s *obj, PLAYERITEM_s *item, int a, int b);

struct Unk5f3e70Type {
  char pad0[0x5e];
  u16 mask;
};

// STUB: LEGOBATMAN 0x005f3e70
int PlayerItems_CanAddItem_005f3e70(GameObject_s *obj, Unk5f3e70Type *type,
                                    PLAYERITEM_s *skip) {
  if (obj == 0 || type == 0) {
    return 0;
  }
  int result = 1;
  NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
  PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
  PLAYERITEM_s *next;
  for (; node != 0; node = next) {
    next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
    if (skip != node) {
      u8 k = *((u8 *)node + 0x26);
      if (k == 2 || k == 3) {
        if (type->mask & ((Unk5f3e70Type *)node->type)->mask) {
          if (FUN_005f3ca0(obj, node, 0, 1) == 0) {
            result = 0;
          }
        }
      }
    }
  }
  return result;
}

// STUB: LEGOBATMAN 0x005f4d80
static void FUN_005f4d80(GameObject_s *obj, int flag, int arg) {
  NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
  PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
  PLAYERITEM_s *next;
  for (; node != 0; node = next) {
    next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
    if (!(*((u8 *)node + 0x27) & 2)) {
      if (flag != 0 && (*((char *)obj + 0x9db) != g_playeritem_960550 ||
                        *((u8 *)obj + 0x9d9) != 4)) {
        FUN_005f3ca0(obj, node, 1, arg);
      } else if (flag == 0 || *(PLAYERITEM_s **)((char *)obj + 0x9bc) != node) {
        FUN_005f3ca0(obj, node, 0, arg);
      }
    }
  }
}

struct Unk5f52c0Inner {
  char pad0[0x1cc];
  short ix;
};
struct Unk5f52c0Mid {
  char pad0[0x24];
  Unk5f52c0Inner *inner;
};
struct Unk5f52c0Obj {
  char pad0[0x54];
  Unk5f52c0Mid *mid;
};
struct Unk5f52c0Type {
  char pad0[0x40];
  f32 f40;
};
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);

// FUNCTION: LEGOBATMAN 0x005f52c0
void FUN_005f52c0(GameObject_s *obj, i32 current) {
  PLAYERITEMTYPE_s *type =
      PlayerItemType_FindFromIx(((Unk5f52c0Obj *)obj)->mid->inner->ix);
  if (type != 0) {
    NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
    PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
    PLAYERITEM_s *next;
    for (; node != 0; node = next) {
      next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
      if (type == node->type) {
        PlayerItems_RemoveItem(obj, node, 1);
      }
    }
    PlayerItems_AddItem(obj, type, 0, 1, current, 1,
                        ((Unk5f52c0Type *)type)->f40);
  }
}

// FUNCTION: LEGOBATMAN 0x00635020
u32 GizmoPickups_TotalScore(void *world) {
  Unk_WorldInfo5220 *system = ((WORLDINFO_s *)world)->p5220;
  Unk_WorldInfo5220Entry *pickup = system->list;
  u32 score = 0;
  if (pickup != 0) {
    for (i32 i = 0; i < system->count; ++i, ++pickup)
      score += GizmoPickupSys->types[pickup->type_index].score;
  }
  return score;
}

// FUNCTION: LEGOBATMAN 0x00635070
i32 GizmoPickup_NumberOfType(WORLDINFO_s *world, i32 type_index,
                             char type_code) {
  Unk_WorldInfo5220 *runtime = world->p5220;
  Unk_WorldInfo5220Entry *pickup = runtime->list;
  i32 count = 0;
  if (type_code == 0 && type_index == -1)
    return 0;
  for (i32 index = 0; index < runtime->count; ++index, ++pickup) {
    if (type_code != 0) {
      if (pickup->type_code == type_code)
        count++;
    } else if (pickup->type_index == type_index) {
      count++;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x006350d0
Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name) {
  if (world != 0 && name != 0) {
    Unk_WorldInfo5220Entry *pickup = world->p5220->list;
    if (pickup != 0) {
      for (i32 index = 0; index < world->p5220->count; ++index, ++pickup) {
        if (NuStrICmp(pickup->name, name) == 0)
          return pickup;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00635130
void GizmoPickup_TurnOnPickup(Unk_WorldInfo5220Entry *pickup, i32 on) {
  if (pickup != 0) {
    if (on != 0) {
      pickup->enabled = 1;
      pickup->visible = 1;
      pickup->activated = 1;
    } else {
      pickup->enabled = 0;
      pickup->visible = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00635150
i32 GizmoPickup_BeenTurnedOn(Unk_WorldInfo5220Entry *pickup) {
  return pickup != 0 ? pickup->activated : 0;
}

// FUNCTION: LEGOBATMAN 0x00635170
void GizmoPickups_PostLoad(void *a, void *b) {}

struct Pk635180Ent {
  char pad0[8];
  f32 x;
  f32 y;
  f32 z;
  char pad14[4];
  u16 flags;
  char pad1a[0xb];
  u8 player;
  char pad26[6];
};
struct Pk635180Set {
  Pk635180Ent *ents;
  i32 pad4;
  i32 count;
};
struct Pk635180Area {
  char pad0[0x5220];
  Pk635180Set *set;
};
struct Pk635180Type {
  char pad0[0xf];
  u8 off;
  char pad10[0x24];
  f32 radius;
  char pad38[4];
};
struct Pk635180Sys {
  Pk635180Type *types;
};
extern Pk635180Sys *g_unk009652e4;
extern f32 AreaPickupScale;

// STUB: LEGOBATMAN 0x00635180
Pk635180Ent *FUN_00635180(Pk635180Area *area, i32 player, f32 *centre,
                          f32 *half) {
  Pk635180Set *set = area->set;
  Pk635180Ent *e = set->ents;
  if (e == 0) {
    return 0;
  }
  Pk635180Type *t = &g_unk009652e4->types[player];
  if (t->off == 0) {
    f32 r = t->radius * AreaPickupScale;
    i32 n = set->count;
    f32 minx = centre[0] - r;
    f32 maxx = half[0] + r;
    f32 miny = centre[1] - r;
    f32 maxy = half[1] + r;
    f32 minz = centre[2] - r;
    f32 maxz = half[2] + r;
    for (i32 i = 0; i < n; i++, e++) {
      if (e->player == player && (e->flags & 2) && (e->flags & 4) &&
          !(e->flags & 8) && e->x >= minx && e->x <= maxx && e->z >= minz &&
          e->z <= maxz && e->y >= miny && e->y <= maxy) {
        return e;
      }
    }
  }
  return 0;
}

struct MiniKitMsg {
  char *text;
  char text_buffer[0x90];
  nuvec_s position;
  char pad_a0[0x54];
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  char pad_f8[7];
  u8 parameter_fb;
  u8 parameter_fc;
};
struct MkdLevel {
  char pad[0xdd];
  u8 reflection_range;
};
struct MkdWorld {
  char pad[0x12c];
  MkdLevel *current_level;
};
struct MkdCam {
  char pad[0x11c];
  nuvec_s position;
};
extern const char *g_unk00a957fc;
extern const char *g_unk00a95800;
extern MkdCam *GameCam;
extern "C" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern "C" void NuVecNeg(nuvec_s *out, nuvec_s *v);
extern "C" i32 NuStrCpy(char *dst, const char *src);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
i32 FUN_0073c990(f64 v);
// FUNCTION: LEGOBATMAN 0x00635760
void GameMsg_Draw_MiniKitDetector(MiniKitMsg *message, nuvec_s *position,
                                  f32 scale) {
  f32 excess = g_unk00851344;
  nuvec_s screen = *position;
  i32 clipped = 0;
  f32 y;
  f32 distance;
  i32 alpha;
  if (message->parameter_fb != 0) {
    NuVecNeg(&screen, &screen);
    clipped = 1;
    screen.x = screen.x < 0.0f ? -0.825f : 0.825f;
    screen.y = screen.y < 0.0f ? -0.825f : 0.825f;
  }
  if (screen.x >= 0.825f) {
    excess = screen.x - 0.825f;
    screen.x = 0.825f;
    clipped = 1;
    NuStrCpy(message->text_buffer, ">");
  } else if (screen.x <= -0.825f) {
    excess = -0.825f - screen.x;
    screen.x = -0.825f;
    clipped = 1;
    NuStrCpy(message->text_buffer, "<");
  }
  if (screen.y >= 0.825f) {
    y = screen.y - 0.825f;
    screen.y = 0.825f;
    if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
      clipped = 1;
      NuStrCpy(message->text_buffer,
               g_unk00a957fc != NULL ? g_unk00a957fc : "?");
    }
  } else if (screen.y <= -0.825f) {
    y = -0.825f - screen.y;
    screen.y = -0.825f;
    if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
      clipped = 1;
      NuStrCpy(message->text_buffer,
               g_unk00a95800 != NULL ? g_unk00a95800 : "?");
    }
  }
  distance = NuVecDist(&message->position, &GameCam->position, NULL);
  distance = distance / (f32)((MkdWorld *)WorldInfo_CurrentlyActive())
                            ->current_level->reflection_range;
  if (distance > 1.0f) {
    distance = 1.0f;
  }
  if (distance < 0.25f) {
    alpha = 0x80;
  } else if (distance < 0.75f) {
    alpha = (i32)((1.0f - (distance - 0.25f) * 2.0f) * 64.0f + 64.0f);
  } else {
    alpha = 0x40;
  }
  if (clipped != 0) {
    message->red = 0xff;
    if (message->parameter_fb != 0) {
      message->blue = 0;
      message->green = 0;
    } else {
      message->blue = 0xff;
      message->green = 0xff;
    }
    message->parameter_fc = 0;
  } else {
    message->red = 0;
    message->green = 0xff;
    message->blue = 0;
    message->parameter_fc = 4;
  }
  message->alpha = (u8)alpha;
  FUN_006c2fd0(message->text != NULL ? message->text : message->text_buffer,
               screen.x, screen.y, screen.z, scale, scale, scale,
               message->parameter_fc, message->red, message->green,
               message->blue, alpha);
}

// FUNCTION: LEGOBATMAN 0x00635c80
void ResetCoinPacket(COINPACKET_s *packet) {
  if (packet != 0) {
    packet->scale = 1.0f;
    packet->double_score_timer = 0.0f;
    packet->active = 1;
  }
}

struct LEVELDATA_s {
  u32 pad0[0x64 / 4];
  u32 flags; // 0x64
};

// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;

// FUNCTION: LEGOBATMAN 0x00635de0
i32 CoinsGoToMainTotal() {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world->area != 0 && (world->area->flags & 0x40) != 0)
    return 1;
  if (SuperStory != 0)
    return 1;
  if (world->area != 0 && (world->area->flags & 0x100) != 0)
    return 1;
  if (world->current_level != 0 && (world->current_level->flags & 0x400) != 0)
    return 1;
  return 0;
}

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005ed9b0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005ed9d0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005eda10
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005edab0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005edac0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005edae0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

struct CHARPLATFORM_s {
  nuhspecial_s special; // 0x00
  i16 object_id;        // 0x0c
  i16 platform_id;      // 0x0e
  GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
  nugscn_s *scene; // 0x00
  i32 platform_count;
  CHARPLATFORM_s platforms[1];
};

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 CharIDFromName(char *name);
void NuFParDestroy(NUFPAR *parser);

extern i32 ChallengeMode;
void *Mission_Active(void *ms);
i32 Arcade_GetMode(u32 *flags);

struct Unk00636080Obj {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x13e - 0x3c];
  u16 s13e;
};
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x00636080
void FUN_00636080(Unk00636080Obj *o) {
  nuvec_s pos = o->pos;
  o->s13e = (u16)(i32)((f64)o->s13e + FRAMETIME * 16384.0);
  NuMtxSetRotationY((numtx_s *)o, o->s13e);
  NuMtxTranslate((numtx_s *)o, &pos);
}

extern u32 g_unkab0880;
extern u32 g_unkaca57c;
extern u32 g_unkacd9cc;
i32 FUN_0048da20(char *world, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5,
                 i32 *o6, i32 *o7);

struct Cfg00636110 {
  char pad0[0x7c];
  u32 f7c;
  char pad1[0xb4 - 0x80];
  u32 fb4;
};
struct Obj00636110 {
  char pad0[0x130];
  Cfg00636110 *cfg;
};

// STUB: LEGOBATMAN 0x00636110
void FUN_00636110(Obj00636110 *w) {
  u32 v = 0;
  if (w->cfg != 0) {
    v = w->cfg->fb4;
  }
  if (v == 0) {
    v = g_unkacd9cc;
  }
  if (v != 0) {
    g_unkab0880 = v;
    return;
  }
  v = FUN_0048da20((char *)w, (i32 *)&w, 0, 0, 0, 0, 0, 0);
  g_unkab0880 = v;
  if (g_unkaca57c != 0 && w->cfg != 0 && (w->cfg->f7c & 0x40000) != 0) {
    v = (u32)w;
    g_unkab0880 = v;
  }
  if (v > 1000000) {
    g_unkab0880 = 1000000;
  }
  if (netclient != 0) {
    g_unkab0880 = 1000000;
  }
}

// FUNCTION: LEGOBATMAN 0x006361a0
i32 FUN_006361a0(u32 arg) {
  void *p = *(void **)(arg + 0x130);
  if ((p == 0 || (*(u32 *)((u8 *)p + 0x7c) & 0x140) == 0) && SuperStory == 0 &&
      ChallengeMode == 0 && Mission_Active(0) == 0 &&
      Arcade_GetMode(&arg) != 0) {
    return 0;
  }
  return 1;
}

struct PlatEnt3c {
  char pad0[0x18];
  char name2[0x10];
  char name[8];
  void *g30;
  void *g34;
  u32 f38;
};
struct PlatSys3c {
  PlatEnt3c *items;
  i32 count;
};
struct PlatWorld {
  char pad0[0x2b0c];
  void *gizmo_sys;
  char pad2b10[0x51c8 - 0x2b10];
  PlatSys3c *sys;
};
void *GizmoFindByName(void *gizmo_sys, i32 type_id, char *name);
extern i32 pickup_gizmotype_id;

struct MiniKitScene {
  char pad0[0x54];
  void **anim_data;
};
struct MiniKitSpecial {
  MiniKitScene *scene;
  i32 pad4;
  i32 pad8;
};
struct MiniKitInstAnim {
  char pad0[0x5c];
  u16 anim_index;
};
struct MiniKit {
  MiniKitSpecial special;
  MiniKitInstAnim *inst_anim;
  void *anim_data;
  f32 end_frame;
  char special_name[16];
  char pickup_name[8];
  void *at_gizmo;
  void *pickup;
  u32 flags;
};
struct MiniKitSys {
  MiniKit *items;
  i32 count;
};
struct MiniKitWorld {
  char pad0[0x104];
  u32 buf;
  char pad108[0x140 - 0x108];
  void *scn140;
  char pad144[0x51c8 - 0x144];
  MiniKitSys *minikits;
};
i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" i32 NuStrLen(const char *s);
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C++" void *NuSpecialGetInstAnim(void *sp);
extern "C" float NuAnimEndFrame_0070b990(void *animation_data);

// FUNCTION: LEGOBATMAN 0x00636200
void SpecialMiniKits_Configure(MiniKitWorld *world, char *config) {
  MiniKit *cursor;
  MiniKitSys temporary;
  NUFPAR *parser;
  world->minikits = NULL;
  if (world->scn140 == NULL) {
    return;
  }
  parser = NuFParCreateMem("specialminikits", config, 0xffff);
  if (parser == NULL) {
    return;
  }
  world->buf = (world->buf + 3U) & ~3U;
  memset(&temporary, 0, sizeof(temporary));
  temporary.items = (MiniKit *)world->buf;
  cursor = temporary.items;
  while (NuFParGetLine(parser) != 0 && NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "specialminikit") != 0) {
      continue;
    }
    memset(cursor, 0, sizeof(*cursor));
    cursor->flags |= 1;
    while (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "pickup") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            NuStrLen(parser->word_buf) < (i32)sizeof(cursor->pickup_name)) {
          NuStrCpy(cursor->pickup_name, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "at_object") == 0) {
        if (NuFParGetWord(parser) != 0) {
          NuSpecialFind((nugscn_s *)world->scn140,
                        (nuhspecial_s *)&cursor->special, parser->word_buf, 1);
          cursor->flags &= ~0x20;
        }
      } else if (NuStrICmp(parser->word_buf, "at_gizmo") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            NuStrLen(parser->word_buf) < (i32)sizeof(cursor->special_name)) {
          NuStrCpy(cursor->special_name, parser->word_buf);
          cursor->flags |= 0x20;
        }
      } else if (NuStrICmp(parser->word_buf, "draw_at_start") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 2;
      } else if (NuStrICmp(parser->word_buf, "draw_while_animating") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 4;
      } else if (NuStrICmp(parser->word_buf, "draw_at_end") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 8;
      } else if (NuStrICmp(parser->word_buf, "orientate") == 0) {
        cursor->flags |= 0x10;
      }
    }
    if (cursor->pickup_name[0] == '\0') {
      continue;
    }
    if ((cursor->flags & 0x20) == 0 &&
        NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
    } else if ((cursor->flags & 0x20) == 0 || cursor->special_name[0] == '\0') {
      continue;
    }
    if (NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
      cursor->inst_anim =
          (MiniKitInstAnim *)NuSpecialGetInstAnim(&cursor->special);
      if (cursor->inst_anim != NULL) {
        cursor->anim_data =
            cursor->special.scene->anim_data[cursor->inst_anim->anim_index];
        cursor->end_frame = NuAnimEndFrame_0070b990(cursor->anim_data);
      }
    }
    ++temporary.count;
    ++cursor;
  }
  NuFParDestroy(parser);
  if (temporary.count <= 0) {
    return;
  }
  world->buf = (u32)cursor;
  world->minikits = (MiniKitSys *)world->buf;
  *world->minikits = temporary;
  world->buf = (world->buf + sizeof(MiniKitSys) + 3U) & ~3U;
}

// FUNCTION: LEGOBATMAN 0x00636520
void FUN_00636520(PlatWorld *world) {
  if (world->sys != NULL && ((u8 *)GizmoPickupSys)[0xb] != 0xff) {
    PlatEnt3c *e = world->sys->items;
    for (i32 i = 0; i < world->sys->count; i++, e++) {
      e->g34 = GizmoFindByName(world->gizmo_sys, pickup_gizmotype_id, e->name);
      if (e->f38 & 0x20) {
        e->g30 = GizmoFindByName(world->gizmo_sys, -1, e->name2);
      }
    }
  }
}

struct Unk636d00Sys {
  int a, b, c;
};
struct Unk636d00Obj {
  char pad0[0x5220];
  Unk636d00Sys *sys;
};
void FUN_00636930(Unk636d00Obj *o, int flag, int ecx_arg, int eax_arg);

struct nuvec_s;
extern nuvec_s g_unk0095fd20;
extern f32 g_unk00852224;
int FUN_0048dc20(void);
void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel,
                f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);

// FUNCTION: LEGOBATMAN 0x00636890
void FUN_00636890(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e) {
  if (b != 0) {
    AddPickups(type, 0, b, 0, pos, &g_unk0095fd20, DAT_00850fac, d, 1.0f,
               g_unk00852224, 0, e, 0);
  } else {
    AddPickups(type, FUN_0048dc20(), 0, 0, pos, &g_unk0095fd20, DAT_00850fac, d,
               1.0f, g_unk00852224, 0, e, 0);
  }
}

// STUB: LEGOBATMAN 0x00636d00
void FUN_00636d00(Unk636d00Obj *o) {
  if (o != 0) {
    FUN_00636930(o, 1, o->sys->a, o->sys->c);
    FUN_00636930(o, 0, o->sys->b, 0x40);
  }
}

// from saga legoapi/characters/core/charplatforms.cpp
// FUNCTION: LEGOBATMAN 0x00638f90
void CharPlatforms_Configure(WORLDINFO_s *world, char *config) {
  world->char_platform_sys = NULL;
  if (world->scn140 == NULL)
    return;

  NUFPAR *parser = NuFParCreateMem("CharPlatforms", config, 0xffff);
  if (parser == NULL)
    return;

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  CHARPLATFORMSYS_s *system = (CHARPLATFORMSYS_s *)world->buf104.void_ptr;
  world->char_platform_sys = system;
  system->scene = world->scn140;
  world->char_platform_sys->platform_count = 0;

  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0)
      break;
    if (NuStrICmp(parser->word_buf, "char_platform") != 0 ||
        NuFParGetWord(parser) == 0)
      continue;

    system = world->char_platform_sys;
    CHARPLATFORM_s *platform = &system->platforms[system->platform_count];
    platform->object_id = CharIDFromName(parser->word_buf);
    if (platform->object_id == -1 || NuFParGetWord(parser) == 0)
      continue;
    if (NuSpecialFind(world->scn140, &platform->special, parser->word_buf, 1) ==
        0)
      continue;

    platform->platform_id = -1;
    platform->object = NULL;
    world->char_platform_sys->platform_count++;
  }

  NuFParDestroy(parser);
  if (world->char_platform_sys->platform_count > 0) {
    world->buf104.addr = (world->buf104.addr + sizeof(CHARPLATFORMSYS_s) +
                          (world->char_platform_sys->platform_count - 1) *
                              sizeof(CHARPLATFORM_s) +
                          3) &
                         ~3;
  } else {
    world->char_platform_sys = NULL;
  }
}

struct CharPlatformEntry {
  u8 pad00[2];
  i16 plat_id;
  GameObject_s *object;
  u8 pad08[0x0c];
};

struct CharPlatformSys {
  u8 pad00[4];
  i32 count;
  u8 pad08[0x0c];
  CharPlatformEntry entries[1];
};

struct Unk639100Obj {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x15bc - 0x200];
  i16 plat;
  char pad15be[0x1648 - 0x15be];
};
struct Unk639100Entry {
  char pad0[0xc];
  i16 id;
  i16 plat;
  GameObject_s *object;
};
struct Unk639100Sys {
  char pad0[4];
  i32 count;
  Unk639100Entry entries[1];
};
extern i32 HIGHGAMEOBJECT;
extern Unk639100Obj *g_unk00ab364c;
extern "C" i32 FindPlatInst(i32 instance);
extern i32 NuSpecialGetInstanceix(void *handle);
extern void NuSpecialSetVisibility(void *special, i32 visible);
extern GameObject_s *FindGameObject(i32 a, i32 b, i32 c, i32 d, i32 e);

// FUNCTION: LEGOBATMAN 0x00639100
void FUN_00639100(Unk639100Sys *sys) {
  if (sys != 0) {
    Unk639100Obj *o = g_unk00ab364c;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((o->flags & 1) != 0) {
        o->plat = -1;
      }
    }
    i32 i = 0;
    if (i < sys->count) {
      Unk639100Entry *e = sys->entries;
      do {
        NuSpecialSetVisibility(e, 0);
        e->plat = (i16)FindPlatInst(NuSpecialGetInstanceix(e));
        e->object = 0;
        if (e->plat != -1) {
          GameObject_s *g = FindGameObject(e->id, 0, 0, 0, 1);
          if (g != 0) {
            *(i16 *)((char *)g + 0x15bc) = e->plat;
            e->object = g;
          }
        }
        i++;
        e++;
      } while (i < sys->count);
    }
  }
}

struct Unk6391b0Obj {
  char pad0[0x50];
  char *p50;
  char *p54;
  char pad58[0xb8 - 0x58];
  f32 mtx[16];
  char padf8[0x1fc - 0xf8];
  u32 flags;
  char pad200[0x257 - 0x200];
  char b257;
  char pad258[0x1310 - 0x258];
  u32 f1310;
  char pad1314[0x15bc - 0x1314];
  i16 plat;
  char pad15be[0x1648 - 0x15be];
};
struct Unk6391b0Mtx {
  f32 m[16];
};

extern f32 g_unk00a96020;
extern Unk6391b0Mtx *NuSpecialGetDrawMtx(void *sp);
extern void NuSpecialUpdate(void *sp);

// FUNCTION: LEGOBATMAN 0x006391b0
void FUN_006391b0(Unk639100Sys *sys) {
  if (sys == 0) {
    return;
  }
  for (i32 i = 0; i < sys->count; i++) {
    Unk639100Entry *e = &sys->entries[i];
    if (e->id == -1) {
      continue;
    }
    i32 vis = 0;
    Unk6391b0Obj *o = (Unk6391b0Obj *)g_unk00ab364c;
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
      if ((o->flags & 1) && (o->flags & 0x1000) && o->b257 == 0 &&
          o->plat == e->plat) {
        Unk6391b0Mtx *m = NuSpecialGetDrawMtx(e);
        if (m != 0) {
          f32 *src;
          if ((o->f1310 & 0x20) &&
              *(char *)(*(char **)(o->p54 + 0x24) + 0x222) != -1 &&
              *(i32 *)(o->p50 +
                       *(char *)(*(char **)(o->p54 + 0x24) + 0x222) * 4 +
                       0x14) != 0) {
            src = (f32 *)((char *)o + 0xb98 +
                          *(char *)(*(char **)(o->p54 + 0x24) + 0x222) * 64);
          } else {
            src = o->mtx;
          }
          *m = *(Unk6391b0Mtx *)src;
          f32 t = g_unk00a96020 + g_unk00a96020;
          if (t < 1.0f) {
            m->m[13] = m->m[13] - (1.0f - t);
          }
          NuSpecialUpdate(e);
        }
        vis = 1;
        break;
      }
    }
    NuSpecialSetVisibility(e, vis);
  }
}

// FUNCTION: LEGOBATMAN 0x006392e0
GameObject_s *CharPlatform_FindObjFromPlatID(CharPlatformSys *sys,
                                             i32 plat_id) {
  if (sys == 0) {
    return 0;
  }
  for (i32 i = 0; i < sys->count; i++) {
    if (sys->entries[i].object != 0 && sys->entries[i].plat_id == plat_id) {
      return sys->entries[i].object;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006394f0
i32 FaceOpponent(GameObject_s *object, nuvec_s *position) {
  if (position == 0) {
    GameObject_s *target = object->force_target;
    if (target != 0) {
      if (!(target->flags1fc & 1) || !(target->flags1fc & 0x1000)) {
        return 0;
      }
      if (target->b257 != 0) {
        return 0;
      }
      position = &target->position;
    } else {
      if (object->blowup_target == 0) {
        return 0;
      }
      position = &object->blowup_target->mid_position;
    }
  }
  if (position != 0) {
    object->facing_angle = NuAtan2D(position->x - object->position.x,
                                    position->z - object->position.z);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00639670
void SetWeaponOut(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    object->weapon_scale = 1.0f;
    object->flags130c |= 0x80000;
    object->weapon_scale_state = 0;
  }
}

struct ANIMPACKET_s;
i32 CurrentAnim(ANIMPACKET_s *packet);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// GLOBAL: LEGOBATMAN 0x00ace08c
extern i32 WeaponInOut_NoAIJediSfx;

static __forceinline void FastWeaponOutSfx(GameObject_s *object) {
  if (object->weapon_scale_state == 1)
    return;
  i32 current_animation = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
  if (current_animation != -1) {
    if (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation] !=
            0 &&
        (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation]
             ->flags4 &
         0x100000) != 0)
      return;
  }
  u32 model_flags = object->p54->model_flags;
  if ((model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x53, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else if ((model_flags & 0x80) != 0) {
    GameAudio_PlaySfx(0x5b, &object->v80, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x006396c0
void FastWeaponOut(GameObject_s *object, i32 force_sound) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    if (force_sound != 0 && object->weapon_scale == 0.0f)
      FastWeaponOutSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_scale_state = 1;
  }
}

extern i32 (*Fighting_WeaponOutActionFn)(GameObject_s *);
f32 AnimListFrame(void *model, i32 animation, i32 frame);
extern "C" float NuAnimEndFrame(void *animation_data);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
// FUNCTION: LEGOBATMAN 0x006397b0

void SlowWeaponOut(GameObject_s *object) {
  i32 action;
  f32 end;
  f32 start;
  f32 finish;
  if (g_unk00962144 == 0) {
    if (LEGOCONTEXT_WEAPONOUT != -1 && Fighting_WeaponOutActionFn != NULL) {
      action = Fighting_WeaponOutActionFn(object);
      if (action != -1 && ((void **)object->p50->p0c)[action] != NULL) {
        end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
        start = AnimListFrame(object->p50, action, 0);
        if (start < 1.0f) {
          start = 1.0f;
        }
        if (start >= 1.0f && start < end) {
          finish = AnimListFrame(object->p50, action, 1);
          if (finish > end) {
            finish = end;
          }
          if (finish > start) {
            object->b9db = (i8)LEGOCONTEXT_WEAPONOUT;
            object->s9d0 = (i16)action;
            object->f98c =
                AnimDuration(object->type15b0, (i16)action, 0.0f, 0.0f, 1);
            object->weapon_scale = 0.0f;
            return;
          }
        }
      }
    }
    FastWeaponOut(object, 1);
  }
}

void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 animation);
static __forceinline f32 DecTimer(f32 *p) {
  *p -= FRAMETIME;
  return *p;
}
// STUB: LEGOBATMAN 0x00639900
void WeaponOutCode(GameObject_s *object) {
  f32 start;
  f32 end;
  f32 *time;
  u8 *raw = (u8 *)object;
  if (g_unk00962144 != 0 || LEGOCONTEXT_WEAPONOUT == -1 ||
      object->b9db != LEGOCONTEXT_WEAPONOUT) {
    return;
  }
  if (object->p112c->f28 > 0.0f &&
      (*((u8 *)object->p54->p24 + 0x147) & 1) == 0) {
    if (object->weapon_scale == 0.0f && object->weapon_scale_state != 1) {
      FastWeaponOut(object, 0);
    }
    object->b9db = -1;
    return;
  }
  if ((raw[0x39] && *(i16 *)(raw + 0x3c) != object->s9d0) ||
      (!raw[0x39] && *(i16 *)(raw + 0x3e) != object->s9d0)) {
    object->weapon_scale = 0.0f;
    return;
  }
  start = AnimListFrame(object->p50, object->s9d0, 0);
  if (DecTimer(&object->f98c) <= 0.0f) {
    object->b9db = -1;
    if (object->weapon_scale != 0.0f) {
      return;
    }
  } else {
    if (object->weapon_scale != 0.0f || object->weapon_scale_state == 1 ||
        object->requested_anim != object->s9d0) {
      return;
    }
    time = raw[0x39] ? (f32 *)(raw + 0x1c) : (f32 *)(raw + 8);
    if (!(*time >= start)) {
      return;
    }
  }
  end = AnimListFrame(object->p50, object->s9d0, 1);
  object->weapon_scale_state = 1;
  object->weapon_scale_rate =
      1.0f / AnimDuration(object->type15b0, object->s9d0, start, end, 0);
  if ((object->p54->model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x53, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else {
    GameAudio_PlaySfx(0x5b, &object->v80, 0, 1);
  }
  ResetCharacterIdle(object, 1, object->s162c);
}

// FUNCTION: LEGOBATMAN 0x00639b10
void KeepWeaponOut(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    object->weapon_scale = 1.0f;
    object->flags130c |= 0x80000;
    object->weapon_scale_state = 0;
    object->flags140c |= 0x100;
  }
}

// FUNCTION: LEGOBATMAN 0x00639b50
void SetWeaponIn(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    object->weapon_scale = 0.0f;
    object->flags130c &= ~0x80000;
    object->weapon_scale_state = 0;
  }
}

static __forceinline void FastWeaponInSfx(GameObject_s *object) {
  if (object->weapon_scale_state == 2)
    return;
  i32 current_animation = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
  if (current_animation != -1) {
    if (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation] !=
            0 &&
        (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation]
             ->flags4 &
         0x200000) != 0)
      return;
  }
  u32 model_flags = object->p54->model_flags;
  if ((model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x52, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else if ((model_flags & 0x80) != 0) {
    GameAudio_PlaySfx(0x5a, &object->v80, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00639ba0
void FastWeaponIn(GameObject_s *object, i32 force_sound) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    if (force_sound != 0 && object->weapon_scale == 1.0f)
      FastWeaponInSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_scale_state = 2;
  }
}

void Unk00574270(i32 index);
void Unk005f0480(nuvec_s *pos, i32 drop);
void Unk005f13d0(GameObject_s *obj);
extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

// FUNCTION: LEGOBATMAN 0x005f3440
void PlayerItems_RemoveItem(GameObject_s *obj, PLAYERITEM_s *item, i32 drop) {
  if (obj != 0 && item != 0 && (item->flags & 1) != 0) {
    PLAYERITEMTYPE_s *type = item->type;
    if ((type->flags & 0x8000) != 0 && type->wf8 != -1 &&
        *(i16 *)((u8 *)obj + 0xb54) != -1) {
      Unk00574270(*(i16 *)((u8 *)obj + 0xb54));
      *(i16 *)((u8 *)obj + 0xb54) = -1;
      *((u8 *)obj + 0xb57) = 0;
    }
    if (*(PLAYERITEM_s **)((u8 *)obj + 0xb20) == item)
      *(PLAYERITEM_s **)((u8 *)obj + 0xb20) = 0;
    if (drop != 0)
      Unk005f0480(&item->pos, drop);
    NuListRemove((NULISTHDR *)((u8 *)obj + 0xb18), &item->link);
    memset(item, 0, sizeof(*item));
    NuListAppend((NULISTHDR *)((u8 *)obj + 0xb10), &item->link);
    Unk005f13d0(obj);
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_playeritems_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

extern i32 g_unk00960480;
extern u32 g_unk0095f72c;
extern f32 FRAMETIME;

struct Unk0063a2f0Def {
  char pad0[0x13c];
  u32 flags;
};
struct Unk0063a2f0Inner {
  char pad0[0x24];
  Unk0063a2f0Def *def;
};
struct Unk0063a2f0Obj {
  char pad0[0x54];
  Unk0063a2f0Inner *inner;
  char pad58[0x9db - 0x58];
  i8 b9db;
  char pad9dc[3];
  u8 b9df;
};
struct Unk0063a2f0Slot {
  char pad0[8];
  u64 flags;
};
extern Unk0063a2f0Slot *CInfo;
extern i32 g_unk009604a8;

i32 FUN_004c1bd0(void *);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct Unk0063a2a0Obj {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0x9a8 - 0x8c];
  void *p9a8;
};

struct Unk63a200Sys {
  char pad0[8];
  i32 count;
};
struct Unk63a200Ent {
  i32 a;
  u32 flags;
};
struct Unk63a200Fl {
  char pad0[0xc];
  i32 *flags;
};
struct Unk63a200Obj {
  char pad0[0x50];
  Unk63a200Fl *p50;
  char pad54[0x9d0 - 0x54];
  i16 s9d0;
  char pad9d2[0x12fc - 0x9d2];
  i16 s12fc;
};
extern Unk63a200Sys *apicharsys;
extern Unk63a200Ent *g_unk00942cb0;
i32 qrand(void);

struct Obj0063a110 {
  char pad0[0x11d8];
  f32 f11d8;
  f32 f11dc;
  char pad1[0x130c - 0x11e0];
  u32 f130c;
  char pad2[0x131d - 0x1310];
  u8 f131d;
};

extern i32 (*Fighting_WeaponInActionFn)(GameObject_s *);

// FUNCTION: LEGOBATMAN 0x00639c90
void SlowWeaponIn(GameObject_s *object) {
  i32 action;
  f32 end;
  f32 start;
  f32 finish;
  if (g_unk00962144 == 0) {
    if (LEGOCONTEXT_WEAPONIN != -1) {
      action = -1;
      if (Fighting_WeaponInActionFn != NULL) {
        action = Fighting_WeaponInActionFn(object);
      }
      if (((void **)object->p50->p0c)[action] != NULL) {
        end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
        start = AnimListFrame(object->p50, action, 0);
        if (start < 1.0f) {
          start = 1.0f;
        }
        if (start >= 1.0f && start < end) {
          finish = AnimListFrame(object->p50, action, 1);
          if (finish > end) {
            finish = end;
          }
          if (finish > start) {
            object->b9db = (i8)LEGOCONTEXT_WEAPONIN;
            object->s9d0 = (i16)action;
            object->f98c =
                AnimDuration(object->type15b0, (i16)action, 0.0f, 0.0f, 1);
            object->weapon_scale = 1.0f;
            return;
          }
        }
      }
    }
    FastWeaponIn(object, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a110
void FUN_0063a110(Obj0063a110 *o) {
  if (g_unk00962144 != 0) {
    return;
  }
  switch (o->f131d) {
  case 1:
    o->f11d8 = SeekLinearF(o->f11d8, 1.0f, o->f11dc * FRAMETIME);
    if (o->f11d8 >= 1.0f) {
      o->f130c |= 0x80000;
      o->f131d = 0;
    }
    break;
  case 2:
    o->f11d8 = SeekLinearF(o->f11d8, 0.0f, o->f11dc * FRAMETIME);
    if (o->f11d8 <= 0.0f) {
      o->f130c &= ~0x80000;
      o->f131d = 0;
    }
    break;
  }
}

// STUB: LEGOBATMAN 0x0063a020
void FUN_0063a020(GameObject_s *object) {
  if (g_unk00962144 != 0) {
    return;
  }
  char context = object->b9db;
  if (context != -1 &&
      (context == LEGOCONTEXT_WEAPONOUT || context == LEGOCONTEXT_WEAPONIN)) {
    return;
  }
  i32 anim = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
  if (anim == -1) {
    return;
  }
  Unk_GameObject50_08_204 **tab = (Unk_GameObject50_08_204 **)object->p50->p08;
  if (tab[anim] == 0) {
    return;
  }
  Unk_GameObject50_08_204 **ent = &tab[anim];
  u32 f = (*ent)->flags4;
  if (f & 0x100000) {
    if (!(object->weapon_scale > 0.0f)) {
      return;
    }
    if (*((u8 *)object + 0x38) & 4) {
      if (*((u8 *)object + 0x39) != 0) {
        FastWeaponIn(object, 0);
        return;
      }
    } else if (object->weapon_scale_state == 2) {
      return;
    }
    SetWeaponIn(object);
  } else if (f & 0x200000) {
    if (!(object->weapon_scale < 1.0f)) {
      return;
    }
    if (*((u8 *)object + 0x38) & 4) {
      if (*((u8 *)object + 0x39) != 0) {
        FastWeaponOut(object, 0);
        return;
      }
    } else if (object->weapon_scale_state == 1) {
      return;
    }
    SetWeaponOut(object);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a200
i32 FUN_0063a200(Unk63a200Obj *obj) {
  i32 list[3];
  i32 n = 0;
  i32 i;
  for (i = 0; n < 3 && i < apicharsys->count; i++) {
    if ((g_unk00942cb0[i].flags & 8) && obj->p50->flags[i] != 0) {
      list[n] = i;
      n++;
    }
  }
  if (n == 0)
    return 0;
  i32 v;
  if (n > 1) {
    do {
      v = list[qrand() / (0xffff / n + 1)];
    } while (v == obj->s12fc);
  } else {
    v = list[0];
  }
  obj->s12fc = (i16)v;
  obj->s9d0 = (i16)v;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0063a2a0
void FUN_0063a2a0(Unk0063a2a0Obj *obj) {
  if (obj->p9a8 != NULL && FUN_004c1bd0(obj->p9a8) != 0) {
    GameAudio_PlaySfx(0x54, &obj->v80, GameAudio_GetPlrSfxBits(obj->p9a8), 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a2f0
i32 FUN_0063a2f0(Unk0063a2f0Obj *obj) {
  i32 id = obj->b9db;
  if ((CInfo[id].flags & 0x10000) != 0) {
    return 1;
  }
  if (g_unk0096049c != -1 && id == g_unk0096049c && obj->b9df == 3) {
    return 1;
  }
  if ((obj->inner->def->flags & 0x8000) && g_unk009604a8 != 0 &&
      id == g_unk009604a8) {
    return 1;
  }
  return 0;
}

struct Unk0063a5a0View {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0x9a8 - 0x8c];
  void *p9a8;
  char pad9ac[0x9e4 - 0x9ac];
  u32 f9e4;
  char pad9e8[0x131e - 0x9e8];
  u8 b131e;
  u8 b131f;
};
i32 Player_HasDoubleWeaponDamage(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0063a5a0
void FUN_0063a5a0(Unk0063a5a0View *o, u8 v) {
  o->f9e4 |= 0x40;
  o->b131e |= 5;
  o->b131f = v;
  if (*((u8 *)o + 0x1fc) & 0x80) {
    if (Player_HasDoubleWeaponDamage((GameObject_s *)o) != 0) {
      o->b131f += o->b131f;
    }
  }
  if (o->p9a8 != NULL && FUN_004c1bd0(o->p9a8) != 0) {
    GameAudio_PlaySfx(0x54, &o->v80, GameAudio_GetPlrSfxBits(o->p9a8), 0);
  }
}

struct nuvec_s;
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
extern i32 (*g_unk00ace090)(char *);

// FUNCTION: LEGOBATMAN 0x0063a620
void FUN_0063a620(char *obj) {
  if (g_unk00ace090 != NULL) {
    if (g_unk00ace090(obj) == 2) {
      *(f32 *)(obj + 0x1270) = 0.0f;
      *(u8 *)(obj + 0x9db) = 0xff;
    } else if (g_unk00960480 != -1 && FUN_0063a200((Unk63a200Obj *)obj) != 0) {
      u8 c = (u8)g_unk00960480;
      *(f32 *)(obj + 0x98c) = g_unk00851124;
      *(u8 *)(obj + 0x9db) = c;
      FUN_005a0300(0, obj, NULL, 1);
    } else {
      *(u8 *)(obj + 0x9db) = 0xff;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063a690
void FUN_0063a690(char *obj) {
  if (g_unk00960480 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960480) {
    if (*(f32 *)(obj + 0x98c) > 0.0f) {
      *(f32 *)(obj + 0x98c) = *(f32 *)(obj + 0x98c) - FRAMETIME;
    } else if ((*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f72c) == 0) {
      *(i8 *)(obj + 0x9db) = -1;
    }
  }
}

i32 CollectMatching(Unk5e7600Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask,
                    i16 *out, i32 max);

struct Unk63acd0Inner {
  char pad0[0x14e];
  u8 b14e;
};
struct Unk63acd0Link {
  char pad0[0x24];
  Unk63acd0Inner *p24;
};
struct Unk63acd0Obj {
  char pad0[0x50];
  Unk5e7600Obj *p50;
  Unk63acd0Link *p54;
};

// FUNCTION: LEGOBATMAN 0x0063acd0
i32 FUN_0063acd0(Unk63acd0Obj *obj, i32 idx, Unk5e7600Ent *ents, i32 n,
                 i16 *out, i32 max) {
  if (idx != -1 && n > 0 && (ents[idx].mask & 0x10) &&
      obj->p50->flags[idx] != 0) {
    i32 *flags = obj->p50->flags;
    i32 j = (idx + 1) % n;
    for (i32 k = 0; k < n; k++) {
      if ((ents[j].mask & 0x10) && flags[j] != 0 && (obj->p54->p24->b14e & 1)) {
        *out = (i16)j;
        return 1;
      }
      j = (j + 1) % n;
    }
  }
  return CollectMatching(obj->p50, ents, n, 0x10, out, max);
}

extern i32 g_unk009605b0;
void FUN_005dd5a0(char *obj, f32 *vec, i32 a, f32 f, char *p0, char *p1, i32 b,
                  i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x0063ad70
void FUN_0063ad70(char *obj, char *target, i32 idx) {
  f32 local[3];
  f32 zero = 0.0f;
  i32 has = (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[idx] != 0;
  if (target) {
    if (*(f32 *)(obj + 0x1270) > zero) {
      i32 g = g_unk009605b0;
      if (g != -1) {
        *(f32 *)(obj + 0x1270) = zero;
        *(u8 *)(obj + 0x9db) = (u8)g;
        if (has) {
          *(i16 *)(obj + 0x9d0) = (i16)idx;
        }
      }
      *(i16 *)(obj + 0x5a) =
          (i16)NuAtan2D(*(f32 *)(target + 0x58) - *(f32 *)(obj + 0x5c),
                        *(f32 *)(target + 0x60) - *(f32 *)(obj + 0x64));
      FUN_005dd5a0(obj, local, 1, *(f32 *)(obj + 0x1dc) * 2.0f, obj + 0x178,
                   obj + 0x184, 0, 4, 0);
    }
  }
}
