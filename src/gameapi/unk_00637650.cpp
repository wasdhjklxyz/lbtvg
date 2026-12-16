// gameapi/unk_00637650.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006375b0
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00637650
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00637660
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00637650(f32 *v, f32 a, i32 i) {
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00637650(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
}

#include "gameobject_unk.h"

#include "../nu2api/numath/nuvec.h"

// TCS layout, from saga-pc legoapi/actions/character/tagging.h
typedef struct tag_transfer_s { // size 0x38
  GameObject_s *source;         // 0x00
  NUVEC previous[3];            // 0x04
  f32 height_fraction[3];       // 0x28
  f32 elapsed;                  // 0x34
} TAG_TRANSFER;

static TAG_TRANSFER Tag_Transfer[2];

static const f32 Tag_TransferResetTimer = 0.5f;

extern i32 g_unk00ace070;

extern i32 g_unk00965484;
extern f32 g_unk00ace06c;

// FUNCTION: LEGOBATMAN 0x00637680
void SetUnk00637680(i32 mode, f32 a, i32 b) {
  g_unk00965484 = mode;
  if (mode == 2) {
    g_unk00ace06c = a;
    g_unk00ace070 = b;
  } else {
    g_unk00ace070 = b;
  }
}

// FUNCTION: LEGOBATMAN 0x006376b0
i32 GetUnk00ace070() { return g_unk00ace070; }

extern i32 g_unk009c9f50;
extern i32 g_unk009c9f54;

// FUNCTION: LEGOBATMAN 0x006376c0
void Unk006376c0(char *obj) {
  if (*(u32 *)(obj + 0x1fc) & 0x80) {
    if (g_unk009c9f54 == 0) {
      g_unk009c9f54 = 1;
    } else if (g_unk009c9f54 == 1) {
      g_unk009c9f54 = 2;
    }
    g_unk009c9f50 = 1;
  }
}

struct TagEntry00637c00 {
  char *obj;
  char pad4[0x14 - 4];
  char name[0x10];
  u16 w24;
  u8 b26;
  i8 b27;
  i8 b28;
  char pad29[3];
};
struct TagWorldInner00637c00 {
  char pad0[0x64];
  u32 f64;
  char pad68[0xd8 - 0x68];
  i8 b_d8;
};
struct TagWorld00637c00 {
  char pad0[0x12c];
  TagWorldInner00637c00 *p12c;
};
extern TagEntry00637c00 g_unk00acde98[8];
extern i32 g_unk00ace068;
extern TagWorld00637c00 *WORLD;
int NuStrNCpy(char *dst, const char *src, int n);

extern "C" void *memset(void *, int, unsigned int);

i32 Collection_Got(i32 id);
f32 NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
struct Unk637a70Info {
  i32 pad0[2];
  u64 f8;
};
extern Unk637a70Info *CInfo;
extern i32 g_unk0096058c;
extern i32 g_unk00960590;
extern char *g_unk00ace07c;
extern const f32 g_unk0085948c;

extern i32 g_unk00965484;
extern i32 g_unk00ab3648;
extern char *g_unk00ab364c;
extern f32 g_unk00965488;
extern const f32 g_unk0086e0c8;
extern char *Player[];
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

// STUB: LEGOBATMAN 0x00637880
char *FUN_00637880(char *me) {
  f32 thresh;
  if (g_unk0096058c != -1 && *(i8 *)(me + 0x9db) == g_unk0096058c) {
    thresh = g_unk0086e0c8;
  } else {
    thresh = g_unk00965488 * g_unk00965488;
  }
  f32 dist2 = thresh;
  f32 dist1 = dist2;
  char *best1 = 0;
  i32 off = 0;
  char *best2 = 0;
  i32 n;
  if (g_unk00965484 == 3) {
    n = g_unk00ab3648;
  } else {
    n = 8;
  }
  i32 i;
  for (i = 0; i < n; i++, off += 0x1648) {
    char *o;
    if (g_unk00965484 == 3) {
      o = g_unk00ab364c + off;
    } else {
      o = Player[i];
    }
    if (o != 0 && (*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) &&
        o != me && *(u8 *)(o + 0x257) == 0 && !(*(u8 *)(o + 0x9ed) & 2) &&
        (g_unk0096058c == -1 || *(i8 *)(o + 0x9db) != g_unk0096058c) &&
        (g_unk00960590 == -1 || *(i8 *)(o + 0x9db) != g_unk00960590) &&
        !(CInfo[*(i8 *)(o + 0x9db)].f8 & 0x8800ULL) &&
        !(*(u8 *)(o + 0x1414) & 0x10)) {
      NUVEC d;
      f32 dist = NuVecDistSqr((NUVEC *)(me + 0x5c), (NUVEC *)(o + 0x5c), &d);
      if (dist1 > dist) {
        NuVecRotateY(&d, &d, -*(u16 *)(me + 0x246));
        if (0.0f > d.z) {
          dist1 = dist;
          best1 = o;
        }
      }
      if (g_unk00ace070 & 0x10) {
        if (dist2 > dist) {
          dist2 = dist;
          best2 = o;
        }
      }
    }
  }
  if (best1)
    return best1;
  return best2;
}

// STUB: LEGOBATMAN 0x00637a70
char *FUN_00637a70(char *src) {
  i32 off = 0;
  i32 i = 0;
  char *best = 0;
  i32 n = HIGHGAMEOBJECT;
  for (; i < n; i++, off += 0x1648) {
    char *o = (char *)Obj + off;
    if (o != 0 && (*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) &&
        o != src && *(u8 *)(o + 0x257) == 0 && !(*(u8 *)(o + 0x9ed) & 2) &&
        (g_unk0096058c == -1 || *(i8 *)(o + 0x9db) != g_unk0096058c) &&
        (g_unk00960590 == -1 || *(i8 *)(o + 0x9db) != g_unk00960590) &&
        !(CInfo[*(i8 *)(o + 0x9db)].f8 & 0x8800ULL) &&
        !(*(u8 *)(o + 0x1414) & 0x10) && Collection_Got(*(i16 *)(o + 0x15b0))) {
      NUVEC d;
      if (NuVecDistSqr((NUVEC *)(src + 0x5c), (NUVEC *)(o + 0x5c), &d) < 1.2f) {
        best = o;
        if (g_unk00ace07c == 0 ||
            *(i16 *)(o + 0x15b0) != *(i16 *)(g_unk00ace07c + 0x15b0)) {
          g_unk00ace07c = src;
          return o;
        }
      }
    }
  }
  g_unk00ace07c = src;
  return best;
}

// FUNCTION: LEGOBATMAN 0x00637be0
void ClearTakeOverObjectSys(void) {
  memset(g_unk00acde98, 0, 0x160);
  g_unk00ace068 = 0;
}

// FUNCTION: LEGOBATMAN 0x00637c00
void FUN_00637c00(char *obj) {
  if (!(*(u8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x13c) & 0x80) &&
      (*(u32 *)(obj + 0x1f8) & 0x4000) && !(WORLD->p12c->f64 & 0x100000)) {
    i32 v = WORLD->p12c->b_d8;
    if (g_unk00ace068 < 8 && (*(u32 *)(obj + 0x1f8) & 0x400)) {
      i32 i;
      for (i = 0; i < g_unk00ace068; i++) {
        if (g_unk00acde98[i].obj == obj) {
          return;
        }
      }
      g_unk00acde98[i].obj = obj;
      char *p = *(char **)(obj + 0x294);
      if (p != 0 && *(char **)(p + 8) != 0) {
        NuStrNCpy(g_unk00acde98[i].name, *(char **)(p + 8), 16);
      }
      g_unk00acde98[i].w24 = *(u16 *)(obj + 0x15b0);
      g_unk00acde98[i].b26 = *(u8 *)(obj + 0x3c8);
      g_unk00acde98[i].b27 = v;
      g_unk00acde98[i].b28 = v;
      g_unk00ace068++;
    }
  }
}

extern i32 netclient;
extern u64 g_unk0095fd48;
extern i32 g_unk009604c0;
struct Unk00637cf0Area {
  char pad0[0x108];
  u64 mask;
};
extern Unk00637cf0Area *g_unk00acaff8;
extern "C" i8 Area_CharIDInCurrentList(i32 character_id);

struct Unk00637cf0Ent {
  char *obj;
  i32 v4;
  i32 v8;
  i32 vc;
  i32 v10;
  char pad14[0x14];
  u8 b28;
  u8 b29;
  u8 b2a;
  char pad2b;
};

// STUB: LEGOBATMAN 0x00637cf0
void FUN_00637cf0(void) {
  if (netclient == 0) {
    i32 v = WORLD->p12c->b_d8;
    Unk00637cf0Ent *e = (Unk00637cf0Ent *)g_unk00acde98;
    for (i32 i = 0; i < g_unk00ace068; i++, e++) {
      char *obj = e->obj;
      if (obj != 0) {
        e->v4 = *(i32 *)(obj + 0x1b4);
        e->v8 = *(i32 *)(obj + 0x1b8);
        e->vc = *(i32 *)(obj + 0x1bc);
        e->v10 = *(u16 *)(obj + 0x246);
        char *p = *(char **)(obj + 0x1158);
        i32 ok = 0;
        if (p != 0 && g_unk009604c0 != -1 &&
            *(i8 *)(p + 0x9db) == g_unk009604c0 &&
            *(u8 *)(obj + 0x24c) != 0xff && g_unk00acaff8 != 0 &&
            g_unk00acaff8->mask != 0) {
          if (g_unk00acaff8->mask == g_unk0095fd48) {
            ok = 1;
          } else {
            u8 id = Area_CharIDInCurrentList(*(i16 *)(obj + 0x15b0));
            if (id < 0x3f && (((u64)1 << id) & g_unk00acaff8->mask) != 0)
              ok = 1;
          }
        }
        if (ok) {
          e->b2a = *(u8 *)(e->obj + 0x24c);
        } else {
          e->b2a = 0xff;
        }
        char *o2 = e->obj;
        e->b29 = *(u8 *)(o2 + 0x15c7);
        if (e->b29 == 0 && *(u8 *)(o2 + 0x15c6) != 0)
          e->b29 = *(u8 *)(o2 + 0x15c6);
        e->b28 = v;
      }
    }
  }
}

// from saga-pc legoapi/tagging.cpp
// FUNCTION: LEGOBATMAN 0x00638080
void Tag_ResetTransfers(void) {
  Tag_Transfer[0].elapsed = Tag_TransferResetTimer;
  Tag_Transfer[1].elapsed = Tag_TransferResetTimer;
}

struct TagObjDef {
  char pad0[0x144];
  u32 flags;
};
struct TagObjInner {
  char pad0[0x24];
  TagObjDef *def;
};
struct TagObjList {
  char pad0[0xc];
  i32 *entries;
};
struct TagObj {
  char pad0[0x50];
  TagObjList *list;
  TagObjInner *inner;
};

extern i32 g_unk00960530;
extern i16 g_unk009619e8;

extern i32 HIGHGAMEOBJECT;
extern char *dat_00ab364c;

i32 qrand(void);
struct Unk006380a0Entry {
  void *src;
  nuvec_s pts[3];
  f32 r[3];
  f32 f34;
};
extern Unk006380a0Entry g_unk00acdff8[2];
struct Unk006380a0Src {
  char pad0[0x80];
  f32 f80;
  char pad84[4];
  f32 f88;
  char pad8c[0x17c - 0x8c];
  f32 f17c;
  char pad180[8];
  f32 f188;
};
struct Unk006380a0Player {
  char pad0[0x24c];
  i8 b24c;
};

// FUNCTION: LEGOBATMAN 0x006380a0
void FUN_006380a0(Unk006380a0Src *s, Unk006380a0Player *p) {
  if (g_unk00ace070 & 2) {
    if (p->b24c == 0 || p->b24c == 1) {
      g_unk00acdff8[p->b24c].src = s;
      g_unk00acdff8[p->b24c].f34 = 0.0f;
      for (i32 i = 0; i < 3; i++) {
        g_unk00acdff8[p->b24c].r[i] =
            (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.4f + 0.4f);
        f32 r = g_unk00acdff8[p->b24c].r[i];
        nuvec_s *pt = &g_unk00acdff8[p->b24c].pts[i];
        pt->x = s->f80;
        pt->z = s->f88;
        f32 a = s->f17c;
        pt->y = a + (s->f188 - a) * r;
      }
    }
  }
}

extern f32 g_unk0096549c;
extern "C" f32 NuFsqrt(f32 f);
struct Unk00638420Inner {
  char padb8[0xb8];
  f32 fb8;
  char padbc[0xc8 - 0xbc];
  f32 fc8;
};
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void PlayGruntSfx(void *object);

// FUNCTION: LEGOBATMAN 0x00638420
void FUN_00638420(char *obj, char *target) {
  u16 a = qrand();
  f32 s = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.09f + 0.01f);
  *(f32 *)(obj + 0x68) = NuSinApprox(a) * s;
  *(f32 *)(obj + 0x70) = NuSinApprox(a + 0x4000) * s;
  FUN_005cf760(obj, 0, -1);
  *(f32 *)(obj + 0x68) = 0.0f;
  *(u8 *)(obj + 0x9ed) |= 1;
  *(f32 *)(obj + 0x70) = 0.0f;
  *(char **)(obj + 0x11b8) = target;
  *(i32 *)(*(char **)(obj + 0x112c) + 4) = 0;
  *(i32 *)(*(char **)(obj + 0x112c) + 8) = 0;
  f32 h = *(f32 *)(target + 0x194);
  if ((*(u32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0x144) &
       0x20000000) &&
      g_unk00960530 != -1 && *(i8 *)(target + 0x9db) == g_unk00960530) {
    h += g_unk0096549c;
    PlayGruntSfx(target);
  }
  h -= *(f32 *)(obj + 0x1a0);
  h += 0.1f;
  Unk00638420Inner *c = *(Unk00638420Inner **)(*(char **)(obj + 0x54) + 0x24);
  if (h > c->fc8) {
    *(f32 *)(obj + 0x6c) = NuFsqrt((f32)(c->fb8 * -2.0 * h));
  }
}

// FUNCTION: LEGOBATMAN 0x00638560
void FUN_00638560(char *target) {
  if (target != 0 && (*(u8 *)(target + 0x140f) & 1) == 0) {
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
      char *o = dat_00ab364c + i * 0x1648;
      if (o != 0 && (*(u8 *)(o + 0x1580) & 8) == 0) {
        u32 f = *(u32 *)(o + 0x1fc);
        if ((f & 1) != 0 && (f & 0x1000) != 0 &&
            *(char **)(o + 0x115c) == target) {
          *(char **)(o + 0x115c) = 0;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006385d0
i32 TagHasEntry(TagObj *obj) {
  if (g_unk00960530 != -1 && (obj->inner->def->flags & 0x20000000) &&
      g_unk009619e8 != -1 && obj->list->entries[g_unk009619e8] != 0) {
    return 1;
  }
  return 0;
}

struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
extern "C" f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
extern void (*g_unk00ace080)(char *);
// FUNCTION: LEGOBATMAN 0x00638620
i32 FUN_00638620(char *obj, char *player) {
  if (!TagHasEntry((TagObj *)obj)) {
    return 0;
  }
  if (player != 0) {
    NewRumble(**(nupad_s ***)(player + 0x112c), 0.6f, 0);
  }
  *(u8 *)(obj + 0x9db) = (u8)g_unk00960530;
  *(i16 *)(obj + 0x9d0) = g_unk009619e8;
  *(f32 *)(obj + 0x998) = _AnimDuration(*(i16 *)(obj + 0x15b0),
                                        *(i16 *)(obj + 0x9d0), 0.0f, 0.0f, 1);
  *(u32 *)(obj + 0x9e4) &= 0xffffffbf;
  *(f32 *)(obj + 0x98c) = 0.0f;
  if (g_unk00ace080 != 0) {
    g_unk00ace080(obj);
  }
  return 1;
}

extern "C" f32 *AnimPlaying(void *packet, i32 animation, i32 target,
                            i32 source);
extern "C" f32 AnimListFrame(void *model, i32 animation, i32 frame);
extern f32 FRAMETIME;
extern i32 g_unk0096049c;
extern i32 g_unk00960e4c;
extern char *Player[];
void FUN_0040215d(char *obj, i32 a);
void Unk_005d52f0(i32 id);

// FUNCTION: LEGOBATMAN 0x006386f0
void FUN_006386f0(char *obj, i32 flag) {
  if (g_unk00960530 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960530) {
    i32 playing = 0;
    f32 *p = AnimPlaying(obj + 8, *(i16 *)(obj + 0x9d0), 1, 0);
    if (p != 0) {
      f64 d = *p;
      if (AnimListFrame(*(void **)(obj + 0x50), *(i16 *)(obj + 0x9d0), 0) <=
          d) {
        playing = 1;
      }
    }
    f32 t = FRAMETIME + *(f32 *)(obj + 0x98c);
    *(f32 *)(obj + 0x98c) = t;
    if ((t >= *(f32 *)(obj + 0x998) &&
         (*(i8 *)(obj + 0x9db) = -1, !(*(u32 *)(obj + 0x9e4) & 0x40))) ||
        playing) {
      i32 idx = *(i8 *)(obj + 0x24c);
      *(u32 *)(obj + 0x9e4) |= 0x40;
      FUN_0040215d(obj, 1);
      if (idx != -1) {
        char *pl = Player[idx];
        if (pl != 0 && g_unk0096049c != -1 &&
            *(i8 *)(pl + 0x9db) == g_unk0096049c) {
          i32 a = *(u16 *)(pl + 0x5a);
          char *q = *(char **)(pl + 0x54);
          *(f32 *)(pl + 0x68) =
              NuSinApprox(a) * *(f32 *)(*(char **)(q + 0x24) + 0xb0);
          *(f32 *)(pl + 0x70) =
              NuSinApprox(a + 0x4000) * *(f32 *)(*(char **)(q + 0x24) + 0xb0);
          *(f32 *)(pl + 0x133c) = 0.0f;
          Unk_005d52f0(g_unk00960e4c);
        }
      }
    }
  } else if (*(u8 *)(obj + 0x9db) == 0xff && flag != 0) {
    FUN_00638620(obj, *(char **)(obj + 0x1158));
  }
}
