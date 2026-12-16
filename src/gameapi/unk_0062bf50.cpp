// gameapi/, file unknown (between rtleditor.cpp and listman_gen.cpp by link
// order).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0062be60
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0062bf00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk0062bf50 {
  unsigned char pad[0xb68];
  int field_b68;
};

struct Unk0062bf20 {
  char pad0[0xc];
  i32 c;
  i32 d;
  f32 f14;
  f32 f18;
  f32 f1c;
  char pad20[4];
  f32 f24;
};

// FUNCTION: LEGOBATMAN 0x0062bf20
void Unk0062bf20_Init(Unk0062bf20 *p) {
  p->f14 = 0.0f;
  p->f18 = 0.0f;
  p->c = 0;
  p->f24 = 0.0f;
  p->d = 0;
  p->f1c = 0.2f;
}

// FUNCTION: LEGOBATMAN 0x0062bf50
bool IsUnk0062bf50Clear(Unk0062bf50 *p) { return p->field_b68 == 0; }

typedef struct MISSIONDATA_s MISSIONDATA;

typedef struct MISSIONSYS_s {
  int unk0;                      // 0x00
  MISSIONDATA *mission;          // 0x04
  unsigned char timer[0x1d - 8]; // 0x08 TIMER_s
  unsigned char active;          // 0x1d
  unsigned char flags;           // 0x1e (bit 0 = pickups, saga-pc missions.h)
  unsigned char party_count;     // 0x1f
  short party[1];                // 0x20 characters required
} MISSIONSYS;

// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS *MissionSys;

struct TIMER_s;
void ResetTimer(TIMER_s *timer, float time);

struct SHADOWMTL_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 1;
  u32 attrib20 : 3;
  u32 attrib23 : 9;
  u8 pad44[0x54 - 0x44];
  f32 f54; // 0x54
  f32 f58; // 0x58
  f32 f5c; // 0x5c
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
  u16 w76; // 0x76
  u8 pad78[0x270 - 0x78];
  u32 flags270; // 0x270
};

// GLOBAL: LEGOBATMAN 0x00acd7f4
extern SHADOWMTL_s *CharShadowMtl;

SHADOWMTL_s *Unk00727dd0(i32 count);
u16 Unk006e6060(char *name, variptr_u *buffer, variptr_u buffer_end);
void NuMtlUpdate(SHADOWMTL_s *mtl);

struct Unk_0062c5b0Entry {
  i32 v[3];
};
extern Unk_0062c5b0Entry g_unk00964bd4[];

struct Unk0062c0f0Target {
  char pad0[0x148];
  u32 flags;
};
struct Unk0062c0f0Obj {
  char pad0[0xb64];
  Unk0062c0f0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};
extern const f32 g_unk00851af4;

struct Unk0062c070Inner {
  char pad0[0x18];
  i32 v18;
};
struct Unk0062c070Target {
  char pad0[0x34];
  Unk0062c070Inner *inner;
  char pad38[0xc8 - 0x38];
  u32 flags;
};
struct Unk0062c070Obj {
  char pad0[0xb64];
  Unk0062c070Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062bff0Target {
  char pad0[0xa0];
  u32 flags;
};
struct Unk0062bff0Obj {
  char pad0[0xb64];
  Unk0062bff0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062bf60Target {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x1544 - 0x258];
  f32 f1544;
};
struct Unk0062bf60Obj {
  char pad0[0xb64];
  Unk0062bf60Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

// STUB: LEGOBATMAN 0x0062bf60
Unk0062bf60Target *FUN_0062bf60(Unk0062bf60Obj *o) {
  Unk0062bf60Target *t = o->target;
  f32 z = 0.0f;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 1) {
    if ((t->flags & 1) && (t->flags & 0x1000) && t->b257 == 0 &&
        z >= t->f1544) {
      return t;
    }
    o->fb6c = z;
    o->target = 0;
    o->fb70 = z;
    o->fb68 = 0;
    o->fb7c = z;
    o->fb74 = 0.2f;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062bff0
Unk0062bff0Target *FUN_0062bff0(Unk0062bff0Obj *o) {
  Unk0062bff0Target *t = o->target;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 2) {
    u32 f = t->flags;
    if ((f & 1) != 0 || (f & 0x4000) == 0 || (f & 0x800000) == 0 ||
        (f & 0x20000000) != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = g_unk00851af4;
      return 0;
    }
    return t;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062c070
Unk0062c070Target *FUN_0062c070(Unk0062c070Obj *o) {
  Unk0062c070Target *t = o->target;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 6) {
    u32 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || t->inner->v18 == 2) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = g_unk00851af4;
      return 0;
    }
    return t;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062c0f0
Unk0062c0f0Target *FUN_0062c0f0(Unk0062c0f0Obj *o) {
  Unk0062c0f0Target *t = o->target;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 4) {
    u32 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = g_unk00851af4;
      return 0;
    }
    return t;
  }
  return 0;
}

struct Unk0062c540Target {
  char pad0[0xb0];
  u8 flags;
};
struct Unk0062c540Obj {
  char pad0[0xb64];
  Unk0062c540Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062c1d0Target {
  char pad0[0x6f];
  u8 flags;
};
struct Unk0062c1d0Obj {
  char pad0[0xb64];
  Unk0062c1d0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

// FUNCTION: LEGOBATMAN 0x0062c1d0
Unk0062c1d0Target *FUN_0062c1d0(Unk0062c1d0Obj *o) {
  Unk0062c1d0Target *t = o->target;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 7) {
    u8 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || (f & 0xc) != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = g_unk00851af4;
      return 0;
    }
    return t;
  }
  return 0;
}

struct Unk0062c450Target {
  char pad0[0x54];
  u16 flags;
};
struct Unk0062c450Obj {
  char pad0[0xb64];
  Unk0062c450Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062c340Target {
  char pad0[0x78];
  f32 f78;
  char pad7c[0x18];
  u16 flags;
};

struct Unk0062c340 {
  char pad0[0xb64];
  Unk0062c340Target *target;
  i32 f68;
  f32 f6c;
  f32 f70;
  f32 f74;
  f32 f78;
  f32 f7c;
  char pad80[2];
  u8 idx;
};

struct Unk0062c340Entry {
  i32 a;
  i32 b;
  i32 c;
};

extern Unk0062c340Entry g_unk0062c340Table[];

struct Unk0062c240Target {
  char pad0[0x71];
  u8 f71;
  char pad72[0xc];
  u16 flags;
};
struct Unk0062c240Obj {
  char pad0[0xb64];
  Unk0062c240Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};
struct Unk0062c240Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x57];
  u8 b257;
  char pad258[0x764];
  Unk0062c240Target *p9bc;
  char pad9c0[0x1b];
  i8 b9db;
  char pad9dc[0xb68];
  f32 f1544;
};
extern i32 g_unk009604c8;
extern i32 g_unk00ab3988;
extern Unk0062c240Player *Player[];

// STUB: LEGOBATMAN 0x0062c240
Unk0062c240Target *FUN_0062c240(Unk0062c240Obj *o) {
  Unk0062c240Target *t = o->target;
  if (t && g_unk00964bd4[o->index].v[0] == 8) {
    Unk0062c240Target *r = t;
    u16 f = r->flags;
    if ((f & 1) && (f & 2) && r->f71 == 0) {
      i32 b = g_unk009604c8;
      if (b != -1) {
        i32 n = g_unk00ab3988;
        for (i32 i = 0; i < n; i++) {
          Unk0062c240Player *p = Player[i];
          if (p != 0 && (p->flags & 1) && (p->flags & 0x1000) && p->b257 == 0 &&
              !(p->f1544 > 0.0f) && p->b9db == b && p->p9bc == r) {
            r = 0;
            break;
          }
        }
      }
      return r;
    }
    o->target = 0;
    o->fb6c = 0.0f;
    o->fb68 = 0;
    o->fb70 = 0.0f;
    o->fb7c = 0.0f;
    o->fb74 = g_unk00851af4;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062c340
Unk0062c340Target *Unk0062c340_Func(Unk0062c340 *p) {
  Unk0062c340Target *t = p->target;
  f32 zero = 0.0f;
  if (t != 0 && g_unk0062c340Table[p->idx].a == 9) {
    u16 fl = t->flags;
    if ((fl & 0x80) && (fl & 0x10) != 0 && (fl & 3) == 0 && t->f78 == zero) {
      return t;
    }
    p->f6c = zero;
    p->target = 0;
    p->f70 = zero;
    p->f68 = 0;
    p->f7c = zero;
    p->f74 = 0.2f;
  }
  return 0;
}

struct Unk0062c3c0Target {
  char pad0[0x3c];
  i32 f3c;
  i32 f40;
  char pad44[0x2c];
  u16 f70;
  char pad72[0x2a];
  u32 flags;
};

struct Unk0062c3c0Obj {
  char pad0[0xb64];
  Unk0062c3c0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  f32 fb78;
  f32 fb7c;
  char pad80[2];
  u8 index;
};

extern i32 GizDig_ObjAnimComplete(void *obj);

// FUNCTION: LEGOBATMAN 0x0062c3c0
Unk0062c3c0Target *FUN_0062c3c0(Unk0062c3c0Obj *o) {
  Unk0062c3c0Target *t = o->target;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 0xa) {
    u32 f = t->flags;
    if ((f & 1) && (f & 2) && t->f70 == 0 && t->f3c == 0 && t->f40 == 0 &&
        GizDig_ObjAnimComplete(t) == 0) {
      return t;
    }
    o->target = 0;
    o->fb6c = 0.0f;
    o->fb68 = 0;
    o->fb70 = 0.0f;
    o->fb7c = 0.0f;
    o->fb74 = g_unk00851af4;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062c450
Unk0062c450Target *FUN_0062c450(Unk0062c450Obj *o) {
  Unk0062c450Target *t = o->target;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 0xb) {
    u16 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || (f & 4) != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = g_unk00851af4;
      return 0;
    }
    return t;
  }
  return 0;
}

struct Unk0062c160Target {
  char pad0[0x26];
  u8 flags;
  char pad27[5];
  u16 f2c;
};
struct Unk0062c160Obj {
  char pad0[0xb64];
  Unk0062c160Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

// FUNCTION: LEGOBATMAN 0x0062c160
Unk0062c160Target *FUN_0062c160(Unk0062c160Obj *o) {
  Unk0062c160Target *t = o->target;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 3) {
    u8 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || t->f2c != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = g_unk00851af4;
      return 0;
    }
    return t;
  }
  return 0;
}

struct Unk0062c4c0Target {
  char pad0[0x8b];
  u8 flags;
};
struct Unk0062c4c0Obj {
  char pad0[0xb64];
  Unk0062c4c0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};
i32 FUN_005a7b30(Unk0062c4c0Target *t);

// FUNCTION: LEGOBATMAN 0x0062c4c0
Unk0062c4c0Target *FUN_0062c4c0(Unk0062c4c0Obj *o) {
  Unk0062c4c0Target *t = o->target;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 0xc) {
    u8 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || FUN_005a7b30(t) == 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = g_unk00851af4;
      return 0;
    }
    return t;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062c540
Unk0062c540Target *FUN_0062c540(Unk0062c540Obj *o) {
  Unk0062c540Target *t = o->target;
  if (t != 0 && g_unk00964bd4[o->index].v[0] == 0xd) {
    u8 f = t->flags;
    if ((f & 2) == 0 || (f & 4) != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = g_unk00851af4;
      return 0;
    }
    return t;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062c5b0
i32 Unk_0062c5b0(char *obj) {
  if (*(i32 *)(obj + 0xb64) != 0 &&
      g_unk00964bd4[*(u8 *)(obj + 0xb82)].v[0] == 0) {
    return 1;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0062c5e0
static char *FUN_0062c5e0(char *obj) {
  if (*(i32 *)(obj + 0xb64) != 0) {
    switch (g_unk00964bd4[*(u8 *)(obj + 0xb82)].v[0]) {
    case 1: {
      char *t = (char *)FUN_0062bf60((Unk0062bf60Obj *)obj);
      if (t != 0)
        return t + 0x80;
      break;
    }
    case 2: {
      char *t = (char *)FUN_0062bff0((Unk0062bff0Obj *)obj);
      if (t != 0) {
        if (*(u8 *)(t + 0xa8) & 8)
          return t + 0x40;
        return t + 0x58;
      }
      break;
    }
    case 3: {
      char *t = (char *)FUN_0062c160((Unk0062c160Obj *)obj);
      if (t != 0)
        return t + 0x10;
      break;
    }
    case 4: {
      char *t = (char *)FUN_0062c0f0((Unk0062c0f0Obj *)obj);
      if (t != 0)
        return t + 0x30;
      break;
    }
    case 6: {
      char *t = (char *)FUN_0062c070((Unk0062c070Obj *)obj);
      if (t != 0)
        return t + 0x28;
      break;
    }
    }
  }
  return 0;
}

#include "../nu2api/numath/nuvec.h"
void *PlayerItemType_FindFromIx(i32 ix);
i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);
i32 TerrainPlatId(void);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern const f32 g_unk00850fa4;
extern const f64 g_unk00851018;

// FUNCTION: LEGOBATMAN 0x0062c690
static int FUN_0062c690(int idx, int target, char *obj) {
  f32 scale = 1.0f;
  i32 plat = -1;
  char *t = (char *)target;
  nuvec_s *p = 0;
  switch (g_unk00964bd4[idx].v[0]) {
  case 1:
    if (t == 0)
      return 1;
    p = (nuvec_s *)(t + 0x80);
    break;
  case 2:
    if (t == 0)
      return 1;
    if (*(u8 *)(t + 0x123) & 1)
      return 1;
    plat = *(i16 *)(t + 0x10e);
    p = (nuvec_s *)(t + 0x58);
    {
      char *item = *(char **)(t + 0xb0);
      if (item != 0) {
        u8 ix = *(u8 *)(item + 0x106);
        if (ix != 0xff) {
          char *type = (char *)PlayerItemType_FindFromIx((i8)ix);
          if (type != 0 && (*(u64 *)(type + 0x30) & 0x80))
            scale = g_unk00850fa4;
        }
      }
    }
    break;
  case 3:
    if (t == 0)
      return 1;
    p = (nuvec_s *)(t + 0x10);
    break;
  case 4:
    if (t == 0)
      return 1;
    p = (nuvec_s *)(t + 0x30);
    break;
  default:
    return 1;
  }
  if (p == 0)
    return 1;
  nuvec_s a;
  nuvec_s d;
  a.x = *(f32 *)(obj + 0x80);
  a.y = (*(f32 *)(obj + 0x194) + *(f32 *)(obj + 0x84)) * g_unk00851018;
  a.z = *(f32 *)(obj + 0x88);
  NuVecSub(&d, p, &a);
  if (scale < 1.0f)
    NuVecScale(&d, &d, scale);
  if (NewRayCastScaleYMask(&a, &d, 0.0f, 1.0f, 0, 0x1f) == 0)
    return 1;
  if (plat == -1 || TerrainPlatId() != plat)
    return 0;
  return 1;
}

// STUB: LEGOBATMAN 0x0062c880
void FUN_0062c880(char *obj, int a, int b) {
  if (a != 0 && *(int *)(obj + 0xb68) == 0) {
    if ((g_unk00964bd4[b].v[1] & 8) &&
        *(unsigned char *)(obj + 0x24c) != 0xff) {
      if (FUN_0062c690(a, b, obj) == 0)
        return;
    }
    *(int *)(obj + 0xb68) = a;
    *(char *)(obj + 0xb83) = (char)b;
  }
}

// FUNCTION: LEGOBATMAN 0x0062d030
void CharShadows_InitMaterial(variptr_u *buffer, variptr_u buffer_end) {
  buffer->addr = (buffer->addr + 3) & ~3;
  CharShadowMtl = Unk00727dd0(1);
  CharShadowMtl->f54 = 1.0f;
  CharShadowMtl->f58 = 1.0f;
  CharShadowMtl->f5c = 1.0f;
  CharShadowMtl->attrib12 = 2;
  CharShadowMtl->z_mode = 1;
  CharShadowMtl->f70 = 0.999f;
  CharShadowMtl->filter_mode = 1;
  CharShadowMtl->attrib20 = 1;
  CharShadowMtl->w76 = 0xff;
  CharShadowMtl->attrib16 = 2;
  CharShadowMtl->tid = Unk006e6060("stuff\\gradient", buffer, buffer_end);
  CharShadowMtl->flags270 |= 0x100000;
  CharShadowMtl->flags270 |= 0x4000;
  NuMtlUpdate(CharShadowMtl);
}

#include "../nu2api/numath/nuvec.h"

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
  NUVEC position;                            // 0x00
  u16 x_rotation;                            // 0x0c
  u16 z_rotation;                            // 0x0e
  f32 opacity;                               // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

// TCS layout, from saga-pc legoapi/characters/motion/charshadows.h
typedef struct CHARACTER_SHADOW_PACKET {  // size 0x64
  CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

// from saga-pc legoapi/charshadows.cpp
// FUNCTION: LEGOBATMAN 0x0062d140
void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet) {
  packet->shadows[0].position.y = 2000000.0f;
  packet->shadows[1].position.y = 2000000.0f;
  packet->shadows[2].position.y = 2000000.0f;
  packet->shadows[3].position.y = 2000000.0f;
  packet->shadows[4].position.y = 2000000.0f;
}

// FUNCTION: LEGOBATMAN 0x0062d7b0
void Unk_0062d7b0(void) {}

// FUNCTION: LEGOBATMAN 0x0062db70
void Mission_Clear(MISSIONSYS *ms) {
  if (ms == 0) {
    ms = MissionSys;
    if (ms == 0) {
      return;
    }
  }
  ms->mission = 0;
  ms->active = 0;
  ResetTimer((TIMER_s *)ms->timer, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x0062dba0
MISSIONDATA *Mission_Active(MISSIONSYS *ms) {
  if (ms == 0) {
    ms = MissionSys;
    if (ms == 0) {
      return 0;
    }
  }
  if (ms->active != 0 && ms->mission != 0) {
    return ms->mission;
  }
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0062bf50(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// from saga legoapi/world/missions.cpp
// FUNCTION: LEGOBATMAN 0x0062dbd0
i32 Mission_CurrentState(MISSIONSYS *ms) {
  if (ms == 0) {
    ms = MissionSys;
    if (ms == 0) {
      return 0;
    }
  }
  if (ms->active != 0 && ms->mission != 0) {
    return (i32)ms->active;
  }
  return 0;
}

i32 Collection_Got(i32 id);

// FUNCTION: LEGOBATMAN 0x0062dc00
i32 Missions_PartyAvailable(MISSIONSYS *ms) {
  i32 i;
  if (ms == 0) {
    ms = MissionSys;
  }
  if (ms != 0) {
    for (i = 0; i < ms->party_count; i++) {
      if (!Collection_Got(ms->party[i])) {
        return 0;
      }
    }
  }
  return 1;
}

#include "gameobject_unk.h"

struct MISSIONDATA_s { // saga-pc legoapi/world/mission.h
  i16 find_character;
};

GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only);

struct UnkMissionEntry {
  char pad[0x10];
  u16 time;
  char pad2[6];
};
struct UnkMissionSysView {
  UnkMissionEntry *missions;
  char pad[0x18];
  u8 count;
};
struct UnkMissionSave {
  f32 best_times[20];
  u8 completed[1];
};

// FUNCTION: LEGOBATMAN 0x0062dc50
i32 Missions_NumCompleted(UnkMissionSysView *system, UnkMissionSave *save,
                          i32 complete) {
  i32 total = 0;
  i32 index;
  if (system == 0) {
    system = (UnkMissionSysView *)MissionSys;
  }
  if (system != 0) {
    for (index = 0; index < system->count; ++index) {
      if (complete != 0) {
        save->completed[index] = 1;
        if (save->best_times[index] == 0.0f) {
          save->best_times[index] = (f32)system->missions[index].time - 1.0f;
        }
      }
      if (save->completed[index] != 0) {
        ++total;
      }
    }
  }
  return total;
}

// FUNCTION: LEGOBATMAN 0x0062dce0
GameObject_s *Mission_FindTarget(MISSIONSYS *ms, u64 *mask) {
  if (ms == 0) {
    ms = MissionSys;
  }
  if (ms != 0) {
    GameObject_s *target =
        FindGameObject(ms->mission->find_character, 0, 0, 1, 0);
    if (mask != 0) {
      u64 value;
      if (target != 0) {
        value = target->collide_mask;
      } else {
        value = 0;
      }
      *mask = value;
    }
    return target;
  }
  if (mask != 0) {
    *mask = 0;
  }
  return 0;
}

// from saga-pc legoapi/missions.cpp
// FUNCTION: LEGOBATMAN 0x0062dd50
i32 Missions_PickupsOff(MISSIONSYS *ms) {
  if (ms == 0) {
    ms = MissionSys;
    if (ms == 0) {
      return 0;
    }
  }
  if (ms->active == 0 || ms->mission == 0 || (ms->flags & 1) != 0) {
    return 0;
  }
  return 1;
}
