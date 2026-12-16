// gameapi/unk_005f8a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005f8a20
static f32 NuFabs(f32 f);

// FUNCTION: LEGOBATMAN 0x005f8a40
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f8ae0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f8af0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005f8a40(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_005f8a40(f32 *v, f32 a, i32 i) { v[2] = NuFabs(a); }

// from saga-pc legoapi/surfaces.cpp
// FUNCTION: LEGOBATMAN 0x005f8b10
void SurfaceMaskOn(u32 *surface_mask) { *surface_mask = 0x20; }

struct SurfaceInfo005f8fb0 {
  u32 flags;
  char pad[0x18];
};
extern SurfaceInfo005f8fb0 g_surfaceInfo005f8fb0[];

struct Obj005f8fb0 {
  char pad0[0x84];
  f32 a;
  char pad1[0x220 - 0x88];
  f32 b;
  char pad2[0x24f - 0x224];
  char surface;
};

// FUNCTION: LEGOBATMAN 0x005f8b20
void FUN_005f8b20(int *p) { *p = 0; }

struct WorldOffsetInner {
  char pad0[0xe0];
  f32 off_x;
  f32 off_z;
};
struct WorldOffsetView {
  char pad0[0x12c];
  WorldOffsetInner *inner;
  char pad1[0x5304 - 0x130];
  i32 enabled;
};
WorldOffsetView *WorldInfo_CurrentlyActive(void);

extern u32 LAYER_HOVERIGNORE;
extern u32 g_unkaca1e8;
extern u32 g_unkaca1ec;
struct Ent005f8b30 {
  u8 flags;
  char pad[0x1b];
};
extern Ent005f8b30 g_unk009623cc[];

// STUB: LEGOBATMAN 0x005f8b30
void FUN_005f8b30() {
  u32 a = 0;
  u32 b = 0;
  i32 i;
  LAYER_HOVERIGNORE = 0x10;
  g_unkaca1e8 = a;
  g_unkaca1ec = b;
  for (i = 0; i < 32; i += 4) {
    if (g_unk009623cc[i].flags & 4) {
      a |= 1 << i;
    } else {
      b |= 1 << i;
    }
    if (g_unk009623cc[(i + 1)].flags & 4) {
      a |= 1 << (i + 1);
    } else {
      b |= 1 << (i + 1);
    }
    if (g_unk009623cc[(i + 2)].flags & 4) {
      a |= 1 << (i + 2);
    } else {
      b |= 1 << (i + 2);
    }
    if (g_unk009623cc[(i + 3)].flags & 4) {
      a |= 1 << (i + 3);
    } else {
      b |= 1 << (i + 3);
    }
  }
  g_unkaca1ec = b;
  g_unkaca1e8 = a;
}

struct Unk5f8e80View {
  char pad0[0x60];
  f32 f60;
  char pad64[0x6c - 0x64];
  f32 f6c;
  char pad70[0x84 - 0x70];
  f32 f84;
  char pad88[0x9c - 0x88];
  f32 f9c;
  char pada0[0xa8 - 0xa0];
  f32 fa8;
  char padac[0x17c - 0xac];
  f32 f17c;
  char pad180[0x21c - 0x180];
  f32 f21c;
  char pad220[0x1524 - 0x220];
  f32 f1524;
};

extern f64 g_unk008510a8;
// FUNCTION: LEGOBATMAN 0x005f8e80
i32 Unk_005f8e80(Unk5f8e80View *o, i32 mode) {
  i32 r = 0;
  if (o->f21c != 2000000.0) {
    char *w = (char *)WorldInfo_CurrentlyActive();
    if (!(*(u32 *)(*(char **)(w + 0x12c) + 0x64) & 0x40000)) {
      f64 d = g_unk008510a8;
      if (mode == 2) {
        f32 v = o->f17c - o->f1524 * o->fa8 + d;
        o->f60 = v;
        o->f9c = v;
        o->f84 = v;
      }
      if (mode == 0 || !(o->f1524 * o->fa8 + o->f60 > o->f21c + d)) {
        r = 1;
        f32 v = o->f21c - o->f1524 * o->fa8 + d;
        o->f60 = v;
        o->f9c = v;
        o->f84 = v;
      }
      o->f6c = -1.0f;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x005f8f70
i32 WorldApplyOffset(f32 *pos) {
  WorldOffsetView *w = WorldInfo_CurrentlyActive();
  if (w != 0 && w->enabled != 0) {
    pos[0] = w->inner->off_x + pos[0];
    pos[2] = w->inner->off_z + pos[2];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f8fb0
i32 Obj_CheckSurfaceHeight(Obj005f8fb0 *obj) {
  char s = obj->surface;
  if (s != 9) {
    if (s < 0) {
      return 0;
    }
    if (s >= 0x11) {
      return 0;
    }
    if (!(g_surfaceInfo005f8fb0[s].flags & 8)) {
      return 0;
    }
  }
  if (obj->a <= obj->b) {
    return 1;
  }
  return 0;
}

extern char g_unk009623b8[], g_unk00962738[];
extern u8 *g_unk00aca200, *g_unk00aca204;
void NuMemCpy(void *destination, const void *source, u32 count);

struct Unk5f9060View {
  char pad0[0x60];
  f32 f60;
  char pad64[0x220 - 0x64];
  f32 f220;
  char pad224[0x24f - 0x224];
  char f24f;
};

struct Unk5f9000Entry {
  u32 flags;
  char pad4[0x1c - 4];
};
extern Unk5f9000Entry g_unk0096274c[];

struct Unk5f9000View {
  char pad0[0x17c];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x220 - 0x18c];
  f32 f220;
  char pad224[0x24f - 0x224];
  char f24f;
};

// STUB: LEGOBATMAN 0x005f9000
i32 Unk_005f9000(Unk5f9000View *o) {
  signed char t = o->f24f;
  if ((t == 9 || (t >= 0 && t < 0x11 && (g_unk0096274c[t].flags & 8))) &&
      !(o->f188 < o->f220) && !(o->f17c > o->f220))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f9060
i32 FUN_005f9060(Unk5f9060View *o) {
  if (o->f24f == 6 && o->f60 < o->f220)
    return 1;
  return 0;
}

i32 NuStrICmp(const char *a, const char *b);

struct Unk5f9090View {
  char pad0[0x80];
  char v80[0xc];
  char pad8c[0x1e0 - 0x8c];
  f32 f1e0;
  char pad1e4[0x21c - 0x1e4];
  f32 f21c;
  f32 f220;
};

void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

// STUB: LEGOBATMAN 0x005f9090
void FUN_005f9090(Unk5f9090View *o, i32 flag) {
  f32 d = o->f220 - o->f21c;
  i32 r;
  if (d >= 0.0f && o->f1e0 * 0.6666667f > d) {
    r = 1;
  } else {
    r = 0;
  }
  i32 sfx = flag == 0 ? (r != 0) * 2 + 0x65 : (r != 0) * 2 + 0x66;
  GameAudio_PlaySfx(sfx, o->v80, 0, 0);
}

extern f32 FRAMETIME;

// STUB: LEGOBATMAN 0x005f9110
void FUN_005f9110(nuvec_s *a, nuvec_s *b, nuvec_s *out, i32 mode) {
  f32 ny = -b->y;
  f32 nx = -b->x;
  f32 nz = -b->z;
  f32 t = a->y * ny + a->x * nx + a->z * nz;
  if (mode == 2) {
    t = FRAMETIME * 0.015 + t;
  } else if (mode == 1) {
    t = t - FRAMETIME * 0.006;
  } else if (mode == 3) {
    t = t - FRAMETIME * 0.05;
  }
  f32 s = t;
  out->x = a->x * s + b->x;
  out->y = a->y * s + b->y;
  out->z = a->z * s + b->z;
}

// FUNCTION: LEGOBATMAN 0x005f91b0
i32 FindNameInTable(const char *name) {
  for (i32 i = 0; i < 32; i++) {
    if (NuStrICmp(g_unk009623b8 + i * 0x1c, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005f91f0
i32 FindNameInTable2(const char *name) {
  for (i32 i = 0; i < 17; i++) {
    if (NuStrICmp(g_unk00962738 + i * 0x1c, name) == 0) {
      return i;
    }
  }
  return -1;
}

// STUB: LEGOBATMAN 0x005f9580
void CopyTables_005f9580(u8 **cursor) {
  u8 *p = (u8 *)(((u32)*cursor + 3) & ~3);
  g_unk00aca200 = *cursor = p;
  NuMemCpy(p, g_unk009623b8, 0x380);
  p = (u8 *)(((u32)*cursor + 0x383) & ~3);
  g_unk00aca204 = *cursor = p;
  NuMemCpy(p, g_unk00962738, 0x1dc);
  *cursor += 0x1dc;
}

extern u32 g_climbTypes_9623cc[][7];
extern i32 (*g_climbCallback_ac74f4)(void *obj);

// FUNCTION: LEGOBATMAN 0x005f98d0
void FUN_005f98d0(char *obj) {
  if (g_unk00aca200 != 0 && g_unk00aca204 != 0) {
    NuMemCpy(g_unk009623b8, g_unk00aca200, 0x380);
    if (*(char **)(obj + 0x5390) != 0) {
      NuMemCpy(g_unk009623b8, *(char **)(obj + 0x5390), 0x380);
    }
    NuMemCpy(g_unk00962738, g_unk00aca204, 0x1dc);
    if (*(char **)(obj + 0x5394) != 0) {
      NuMemCpy(g_unk00962738, *(char **)(obj + 0x5394), 0x1dc);
    }
  }
}

// STUB: LEGOBATMAN 0x005f9950
static i32 ClimbTypeAllowed(u32 type, void *obj) {
  if (type <= 0x1f && (g_climbTypes_9623cc[type][0] & 0x400)) {
    if (type != 5 || g_climbCallback_ac74f4 == 0 ||
        g_climbCallback_ac74f4(obj) != 0) {
      return 1;
    }
  }
  return 0;
}

struct Unk005f9e70Entry {
  f32 v[7];
};
extern Unk005f9e70Entry g_unk009623c8[];
extern f32 g_unk00960afc;
extern i32 g_unk00aca574;
extern u64 Cheats_CheckFlags(u64 flags);

struct GameObject_s;
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
i32 NuAtan2D(f32 dx, f32 dy);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

struct Obj005f9ce0 {
  char pad0[0x5a];
  u16 ang;
  char pad1[0x1e0 - 0x5c];
  f32 f1e0;
  char pad2[0x24d - 0x1e4];
  u8 b24d;
  char pad3[0x94c - 0x24e];
  f32 vx;
  char pad4[4];
  f32 vz;
  char pad5[0x1440 - 0x958];
  f32 ox;
  char pad6[4];
  f32 oz;
};

// FUNCTION: LEGOBATMAN 0x005f9ce0
i32 FUN_005f9ce0(Obj005f9ce0 *o, u16 a2, f32 a3, f32 a4, f32 a5) {
  u16 ang = o->ang;
  f32 dist;
  nuvec_s v;
  if (NuFabs(o->vx) > 0.001f || NuFabs(o->vz) > 0.001f) {
    if (o->b24d != 0) {
      dist = 0.0f;
    } else {
      GameObjectNearFloor((GameObject_s *)o, 1.0f, &dist);
    }
    if (dist < o->f1e0) {
      ang = (u16)NuAtan2D(o->vx, o->vz);
    }
  }
  o->ox = NuSinApprox(ang) * a4;
  o->oz = NuSinApprox(ang + 0x4000) * a4;
  if (a3 > 0.0f) {
    dist = a4 * a5;
    v.x = NuSinApprox(a2) * dist;
    v.z = NuSinApprox(a2 + 0x4000) * dist;
    NuVecRotateY(&v, &v, -ang);
    v.z = 0.0f;
    NuVecRotateY(&v, &v, ang);
    o->ox = o->ox + v.x;
    o->oz = v.z + o->oz;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f9e70
void FUN_005f9e70(char *obj, f32 *vec) {
  if (*(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x251) != 0xff &&
      (*(u32 *)(obj + 0x1414) & 0x2000) == 0) {
    f32 s;
    if (g_unk00aca574 == 0 && Cheats_CheckFlags(0x20000000ULL) != 0 &&
        (*(u32 *)(obj + 0x140c) & 0x80000000) == 0) {
      s = g_unk00960afc;
    } else {
      s = g_unk009623c8[*(i8 *)(obj + 0x251)].v[0];
    }
    if (s != 1.0f) {
      vec[0] *= s;
      vec[2] *= s;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005fa130
void Unk_005fa130(void) {}
