// gameapi/unk_00636e70.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00636e70
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00636f10
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00636f20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00636e70(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

extern i16 g_unk009618d0;
extern i16 g_unk00961a64;
extern i16 g_unk00961a68;

struct Unk006371b0Aux {
  char pad0[0x28];
  f32 value;
};

struct Unk006371b0 {
  char pad0[0x24d];
  u8 flag;
  char pad24e[0x9d0 - 0x24e];
  i16 result;
  char pad9d2[0x112c - 0x9d2];
  Unk006371b0Aux *aux;
  void Update();
};

struct Unk00637020Entry {
  u32 x, y, z;
  f32 r, r2;
  i32 extra;
};
extern Unk00637020Entry g_unk00acdb90[32];
extern i32 g_unk00acde94;

struct Unk006370f0Ent {
  u32 x, y, z;
  f32 r, r2;
};
struct Unk636f40V3 {
  u32 x, y, z;
};
struct Unk636f40F3 {
  f32 x, y, z;
};
__declspec(align(16)) struct Unk636f40V4 {
  f32 x, y, z, w;
};
struct Unk636f40Inner {
  void FUN_006be150(Unk636f40V4 *p, f32 b, f32 c);
};
struct Unk636f40Aux {
  char pad0[0x30];
  Unk636f40Inner inner;
};
struct Unk636f40World {
  char pad0[0x5290];
  Unk636f40Aux *aux;
};
extern i32 g_unk00acde90;
extern Unk006370f0Ent g_unk00acda50[];
extern f32 g_unk00a96060;
Unk636f40World *WorldInfo_CurrentlyActive(void);
void *FUN_006663a0(void *o, void *src, f32 r);

// STUB: LEGOBATMAN 0x00636f40
void FUN_00636f40(f32 *pos, f32 r) {
  if (pos != 0) {
    if (g_unk00acde90 < 16) {
      i32 i = g_unk00acde90;
      g_unk00acda50[i].x = ((u32 *)pos)[0];
      g_unk00acda50[i].y = ((u32 *)pos)[1];
      u32 z = ((u32 *)pos)[2];
      g_unk00acda50[i].z = z;
      g_unk00acda50[i].r = r;
      f32 r2 = r * r;
      g_unk00acde90 = i + 1;
      g_unk00acda50[i].r2 = r2;
    }
    Unk636f40World *w = WorldInfo_CurrentlyActive();
    if (w != 0) {
      FUN_006663a0(w, pos, r);
    }
    Unk636f40Aux *a = w->aux;
    if (a != 0) {
      Unk636f40V3 t = *(Unk636f40V3 *)pos;
      Unk636f40F3 f;
      f.x = *(f32 *)&t.x;
      f.y = *(f32 *)&t.y;
      Unk636f40V4 v;
      v.x = f.x;
      f.z = *(f32 *)&t.z;
      v.y = f.y;
      v.z = f.z;
      v.w = 1.0f;
      a->inner.FUN_006be150(&v, r, g_unk00a96060);
    }
  }
}

// STUB: LEGOBATMAN 0x00637020
void FUN_00637020(f32 *pos, f32 r, i32 extra) {
  if (pos != 0 && g_unk00acde94 < 32) {
    i32 i = g_unk00acde94;
    g_unk00acdb90[i].x = ((u32 *)pos)[0];
    g_unk00acdb90[i].y = ((u32 *)pos)[1];
    g_unk00acdb90[i].z = ((u32 *)pos)[2];
    g_unk00acdb90[i].r = r;
    f32 r2 = r * r;
    i32 ex = extra;
    g_unk00acde94 = i + 1;
    g_unk00acdb90[i].r2 = r2;
    g_unk00acdb90[i].extra = ex;
  }
}

struct Unk00637080Info {
  char pad0[0x232];
  u8 b232;
};

struct Unk00637080Mid {
  char pad0[0x24];
  Unk00637080Info *info24;
};

struct Unk00637080Obj {
  char pad0[0x54];
  Unk00637080Mid *mid54;
  char pad58[0x24f - 0x58];
  i8 b24f;
  char pad250[0x1418 - 0x250];
  u32 flags1418;
};

extern u32 g_unk0096274c[][7];

// FUNCTION: LEGOBATMAN 0x00637080
static i32 Unk_00637080(Unk00637080Obj *o) {
  if (!(o->flags1418 & 0x100)) {
    u8 b = o->mid54->info24->b232;
    if (b) {
      u32 m = g_unk0096274c[o->b24f][0];
      if (m & 0x700000) {
        if ((m & 0x100000) && (b & 1)) {
          return 1;
        }
        if ((m & 0x200000) && (b & 2)) {
          return 1;
        }
        if ((m & 0x400000) && (b & 4)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

extern u32 g_unk009623cc[][7];
extern i32 g_unk00960e34;
void Unk_005d52f0(i32 id);

// STUB: LEGOBATMAN 0x006370f0
i32 Unk_006370f0(f32 *pos, Unk00637080Obj *o) {
  i32 n = g_unk00acde90;
  if (n != 0) {
    i32 i;
    for (i = 0; i < n; i++) {
      f32 *e = (f32 *)&g_unk00acda50[i].r2;
      f32 dx = pos[0] - e[-4];
      f32 dz = pos[2] - e[-2];
      f32 d = dx * dx + dz * dz;
      if (d < e[0]) {
        if (o != 0 && Unk_00637080(o)) {
          i8 t = *(i8 *)((char *)o + 0x251);
          if (t >= 0) {
            if (t < 0x20 && (g_unk009623cc[t][0] & 0x80000)) {
              Unk_005d52f0(g_unk00960e34);
            }
          }
        }
        return 1;
      }
    }
  }
  return 0;
}
// FUNCTION: LEGOBATMAN 0x006371b0
void Unk006371b0::Update() {
  if (flag) {
    if (aux->value > 0.0f) {
      result = g_unk00961a68;
    } else {
      result = g_unk00961a64;
    }
  } else {
    result = g_unk009618d0;
  }
}

struct Unk00637430Inner {
  char pad0[0xac];
  f32 fac;
};
struct Unk00637430Mid {
  char pad0[0x24];
  Unk00637430Inner *in24;
};
struct Unk00637430Model {
  char pad0[0xc];
  i32 *tab;
};
struct Unk00637430Obj {
  char pad0[0x50];
  Unk00637430Model *model;
  Unk00637430Mid *mid;
  char pad58[2];
  u16 angle;
  char pad5c[0x9d0 - 0x5c];
  u16 anim;
  char pad9d2[0x1440 - 0x9d2];
  f32 f1440;
  char pad1444[4];
  f32 f1448;
};
f32 AnimSpeedZ(void *model, i32 animation);

// STUB: LEGOBATMAN 0x00637430
i32 FUN_00637430(Unk00637430Obj *o) {
  f32 speed;
  u16 a = o->anim;
  if ((i16)a != -1 && o->model->tab[(i16)a] != 0) {
    Unk00637430Model *m = o->model;
    speed = AnimSpeedZ(m, (i16)a);
  } else if (a == (u16)g_unk00961a68) {
    speed = o->mid->in24->fac;
  } else {
    speed = 0.0f;
  }
  o->f1440 = NuSinApprox(o->angle) * speed;
  o->f1448 = NuSinApprox(o->angle + 0x4000) * speed;
  return 0;
}

struct Unk006374f0Obj {
  char pad0[0x5c];
  f32 pos[1];
  char pad60[0x19c - 0x60];
  f32 pos2[1];
  char pad1a0[0x1fc - 0x1a0];
  u32 flags;
  char pad200[0x15b0 - 0x200];
  i16 slot;
  char pad15b2[0x1648 - 0x15b2];
};
extern i32 HIGHGAMEOBJECT;
extern Unk006374f0Obj *g_unk00ab364c;
extern i32 g_unk00acde90;
extern i32 g_unk00acde94;
extern f32 g_unk0085158c;
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(Unk006374f0Obj *object);

// FUNCTION: LEGOBATMAN 0x006374f0
void FUN_006374f0(i32 a, i32 b) {
  Unk006374f0Obj *o = g_unk00ab364c;
  i32 i = 0;
  g_unk00acde90 = 0;
  g_unk00acde94 = 0;
  for (; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->flags & 1) && (o->flags & 0x1000)) {
      if (PlayerItems_GetAllCarriedItemFlags(o) & 0x80) {
        FUN_00636f40(o->pos, 1.0f);
      }
      if (o->slot == a) {
        FUN_00637020(o->pos2, g_unk0085158c, 1);
      } else if (o->slot == b) {
        FUN_00637020(o->pos2, g_unk0085158c, 2);
      }
    }
  }
}
