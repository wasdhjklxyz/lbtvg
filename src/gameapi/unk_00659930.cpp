// gameapi/unk_00659930.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stdlib.h>

// FUNCTION: LEGOBATMAN 0x00659930
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00659950
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006599f0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00659a00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00659930(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk0065a0a0Entry {
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  char pad[0x18];
};
extern Unk0065a0a0Entry g_unk00ad1d60[];

struct Unk0065a0a0Obj {
  char pad0[0x5c];
  f32 f5c;
  f32 pad60;
  f32 f64;
  char pad68[0x24c - 0x68];
  char kind;
  char pad24d[0x1440 - 0x24d];
  f32 o1440;
  f32 pad1444;
  f32 o1448;
};

extern double g_unk00851078;

struct Unk00659cc0Sys;
struct Unk00659cc0World {
  char pad0[0x2b0c];
  Unk00659cc0Sys *gizmoSys;
};
struct Unk00659cc0Data {
  char pad0[0xc4];
  char f_c4;
};
typedef void *(*Unk00659cc0Fn)(void *, void *);
extern Unk00659cc0Fn g_unk00ad1d58;
extern i32 obstacle_gizmotype_id;
extern Unk00659cc0World *g_unk00960894;
void *GizmoFindByData(Unk00659cc0Sys *sys, i32 type_id, void *data);
i32 GizmoGetOutput(Unk00659cc0Sys *sys, void *gizmo, i32 a, i32 b);

struct Unk659c10Inner {
  char pad0[0x84];
  u32 flags;
};
struct Unk659c10Obj {
  char pad0[0x5a];
  i16 f5a;
  char pad5c[0x9bc - 0x5c];
  Unk659c10Inner *f9bc;
  char pad9c0[0x9db - 0x9c0];
  char b9db;
};
extern i32 g_unk009604b4;
extern i32 g_unk009675c4;
i32 FUN_00659a20(Unk659c10Obj *obj, i32 *out_angle, i32 *out_type,
                 i32 *out_diff, i32 force);

struct Unk659a20Pad {
  char pad0[0x28];
  f32 f28;
};
struct Unk659a20Obj {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x24c - 0x5c];
  u8 b24c;
  char pad24d[0x8b4 - 0x24d];
  f32 f8b4;
  f32 f8b8;
  f32 f8bc;
  char b8c0;
  char pad8c1[0x9d0 - 0x8c1];
  u16 h9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[0x9df - 0x9dc];
  u8 b9df;
  char pad9e0[0x112c - 0x9e0];
  Unk659a20Pad *f112c;
  char pad1130[0x1414 - 0x1130];
  u32 f1414;
  char pad1418[0x15c0 - 0x1418];
  u8 b15c0;
};
struct Unk659a20Climb {
  u32 flags;
  char pad4[0x1c - 4];
};
extern i32 g_unk009604bc;
extern i32 g_unk009604b8;
extern i32 g_unk0096049c;
extern i32 g_unk00961928;
extern i32 g_unk0096192c;
extern Unk659a20Climb ClimbTypes[];
i32 ClimbType_Allowed(void *obj, u32 type);
u16 GamePad_InputAngle(void *object, void *pad);
i32 RotDiff(u16 current, u16 target);
i32 NuAtan2D(f32 dx, f32 dy);

// STUB: LEGOBATMAN 0x00659a20
i32 FUN_00659a20(Unk659c10Obj *o, i32 *out_angle, i32 *out_type, i32 *out_diff,
                 i32 force) {
  Unk659a20Obj *obj = (Unk659a20Obj *)o;
  i32 special;
  if ((g_unk009604bc != -1 && obj->b9db == g_unk009604bc) ||
      (g_unk009604b8 != -1 && obj->b9db == g_unk009604b8) ||
      (g_unk0096049c != -1 && obj->b9db == g_unk0096049c && obj->b9df == 9)) {
    special = 1;
  } else {
    special = 0;
  }
  if (obj->b24c == 0xff && !(obj->f1414 & 0xc0000))
    goto fail;
  if (0.0f < obj->f112c->f28 && !special)
    goto fail;
  if (obj->b15c0 == 0)
    goto fail;
  if (ClimbType_Allowed(obj, obj->b8c0))
    goto fail;
  {
    char t = obj->b8c0;
    if (t >= 0 && t < 0x20) {
      if (ClimbTypes[t].flags & 0x800000)
        goto fail;
    }
    double fa = NuFabs(obj->f8b8);
    if (!(NuSinApprox(0x78e3) > fa))
      goto fail;
    u16 cur;
    if (special) {
      cur = obj->f5a;
    } else {
      cur = GamePad_InputAngle(obj, obj->f112c);
    }
    u16 target = NuAtan2D(obj->f8b4, obj->f8bc);
    i32 diff = RotDiff(cur, target);
    if (out_diff)
      *out_diff = diff;
    if (!force && abs(diff) <= 0x4e38) {
      if (abs(diff) <= 0x1555)
        goto fail;
      u16 h = obj->h9d0;
      if (h == 0xffff)
        goto fail;
      if (h != (u16)g_unk0096192c && h != (u16)g_unk00961928)
        goto fail;
    }
    if (out_angle)
      *(u16 *)out_angle = target;
    if (out_type)
      *out_type = obj->b8c0;
    return 1;
  }
fail:
  if (out_type)
    *out_type = -1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00659c10
void FUN_00659c10(Unk659c10Obj *obj) {
  i32 base;
  if (FUN_00659a20(obj, &base, 0, 0, 0)) {
    i32 v = 0;
    if (obj->f9bc && g_unk009604b4 != -1 && obj->b9db == g_unk009604b4) {
      u32 fl = obj->f9bc->flags;
      if (fl & 0x40) {
        v = g_unk009675c4;
        if (fl & 1) {
          v = -v;
        }
      }
    }
    obj->f5a = base + ((v + 180) << 16) / 360;
  }
}

// FUNCTION: LEGOBATMAN 0x00659cc0
i32 FUN_00659cc0(void *a, Unk00659cc0Data *data, void **out) {
  void **dst = out;
  if (dst == 0) {
    dst = (void **)&out;
  }
  if (g_unk00ad1d58 == 0 || (*dst = g_unk00ad1d58(a, data)) != 0) {
    if (GizmoGetOutput(g_unk00960894->gizmoSys,
                       GizmoFindByData(g_unk00960894->gizmoSys,
                                       obstacle_gizmotype_id, data),
                       0, 1) == 0 ||
        data->f_c4 != 0) {
      return 1;
    }
  }
  return 0;
}

struct Unk659fb0Info {
  char pad0[8];
  u64 flags;
};
struct Unk659fb0Inner {
  char pad0[0xaa];
  u8 faa;
};
struct Unk659fb0Obj {
  char pad0[0x9bc];
  Unk659fb0Inner *f9bc;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
  char pad9dc[0x1250 - 0x9dc];
  f32 f1250;
};
extern Unk659fb0Info *CInfo;
extern i32 g_unk009604bc;
extern i32 g_unk009604a4;
void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);
void FUN_00659c90(Unk659fb0Obj *obj);

// STUB: LEGOBATMAN 0x00659fb0
void FUN_00659fb0(Unk659fb0Obj *obj) {
  i32 id = obj->b9db;
  if (CInfo[id].flags & 0x2000) {
    f32 zero = 0.0f;
    if (g_unk009604bc != -1 && id == g_unk009604bc) {
      GameCam_Blend(0, 0.5f, zero, 1);
      obj->f1250 = zero;
      obj->b9db = (i8)0xff;
      return;
    }
    if (g_unk009604b4 != -1 && id == g_unk009604b4) {
      if (obj->f9bc && (obj->f9bc->faa & 0x80)) {
        GameCam_Blend(0, 1.0f, zero, 1);
        obj->f1250 = zero;
        obj->b9db = (i8)0xff;
        return;
      }
    } else if (g_unk009604a4 != -1 && id == g_unk009604a4) {
      FUN_00659c90(obj);
      obj->f1250 = zero;
      obj->b9db = (i8)0xff;
      return;
    }
    obj->b9db = (i8)0xff;
    obj->f1250 = zero;
  }
}

// FUNCTION: LEGOBATMAN 0x0065a0a0
int FUN_0065a0a0(Unk0065a0a0Obj *obj) {
  char k = obj->kind;
  if (k == 0 || k == 1) {
    Unk0065a0a0Entry *e = &g_unk00ad1d60[k];
    if (e->a > 0.0f) {
      obj->o1440 = (e->b - obj->f5c) * 5.0;
      obj->o1448 = (e->d - obj->f64) * 5.0;
    }
  }
  return 0;
}
