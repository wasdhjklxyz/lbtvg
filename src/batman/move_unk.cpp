// batman/move_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

#include "../gameapi/gameobject_unk.h"

// GLOBAL: LEGOBATMAN 0x009cb09c
static GameObject_s *ForceBackObj = NULL;

// GLOBAL: LEGOBATMAN 0x009cb0a0
static NUVEC *ForceBackPos = NULL;

// GLOBAL: LEGOBATMAN 0x009cb064
static f32 ForceBackRadius = 0.0f;

// GLOBAL: LEGOBATMAN 0x009cb068
static f32 ForceBackRadius2 = 0.0f;

// GLOBAL: LEGOBATMAN 0x009cb0a4
static i32 ForceBackType = 0;

// STUB: LEGOBATMAN 0x004c70e0
// does not compile yet: C2065: 'GAMEOBJECT' : undeclared identifier
#if 0
// from saga-pc legogame/move.cpp
void DrawLightningBolts(GAMEOBJECT *object, GAMEOBJECT *target, i32 lightning_index) {
    NUVEC origins[2];
    NUVEC target_position;
    NUVEC reflected_origin;
    NUVEC reflected_target;
    NUVEC delta;
    f32 height;
    f32 distance;
    f32 plane;
    i32 random;
    i32 index;
    ForceLightning_Origin(object, &origins[0], &origins[1]);
    target_position.x = target->collision_position.x;
    target_position.z = target->collision_position.z;
    height = target->upper_position.y - target->lower_position.y;
    for (index = 0; index < 2; index++) {
        if ((f64)origins[index].y != 1000000000.0) {
            random = qrand();
            target_position.y = target->lower_position.y + height * 0.25 + (height * 0.5) * (random * (1.0f / 65535.0f));
            distance = NuVecDist(&target_position, &origins[index], &delta);
            NuLgtLaser(lightning_type, lightning_sizew[lightning_index], lightning_sizel[lightning_index],
                       lightning_sizewab[lightning_index], &origins[index], &delta, lightning_col[lightning_index],
                       lightning_endw[lightning_index], distance);
            PlaySfx("ForceLightningLp", &target->collision_position);
            if (object->reflection_active != 0 && object->reflection_enabled == 2) {
                reflected_origin = origins[index];
                reflected_target = target_position;
                if ((f64)WORLD->current_level->reflection_y != 2000000.0) {
                    plane = WORLD->current_level->reflection_y;
                } else {
                    plane = object->reflection_height;
                }
                reflected_origin.y = plane - (reflected_origin.y - plane);
                reflected_target.y = plane - (reflected_target.y - plane);
                distance = NuVecDist(&reflected_target, &reflected_origin, &delta);
                NuLgtLaser(lightning_type, lightning_sizew[1], lightning_sizel[1], lightning_sizewab[1], &reflected_origin, &delta,
                           lightning_col[1], lightning_endw[1], distance);
            }
        }
    }
}
#endif

struct Obj005dfb50;
i32 FUN_005dfb50(Obj005dfb50 *obj);

struct MvInner {
  char pad0[0x13c];
  u8 b13c;
  char pad13d[0x144 - 0x13d];
  u32 f144;
};
struct MvLink {
  char pad0[4];
  u32 f4;
  char pad8[0x24 - 8];
  MvInner *p24;
};
struct MvObj {
  char pad0[0x54];
  MvLink *p54;
  char pad58[0x1fc - 0x58];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  char pad24d[0x257 - 0x24d];
  u8 b257;
  char pad258[0x140c - 0x258];
  u32 f140c;
};

// FUNCTION: LEGOBATMAN 0x004c8d40
static u32 Move_CanGrab(MvObj *o, MvObj *a, MvObj *b) {
  if ((o->f1fc & 1) && (o->f1fc & 0x1000) && o->b257 == 0 && o != a && o != b &&
      o->b24c == 0xff && !(o->f140c & 0x80000000) &&
      FUN_005dfb50((Obj005dfb50 *)o) == 0) {
    MvLink *l = o->p54;
    if ((l->f4 & 0x4002010) == 0x10 && !(l->p24->b13c & 0x40)) {
      return ~(l->p24->f144 >> 21) & 1;
    }
  }
  return 0;
}

struct MvFaceTarget {
  char pad0[0x9db];
  u8 b9db;
  char pad9dc[0x130c - 0x9dc];
  u32 f130c;
};
struct MvFaceObj {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x68 - 0x5c];
  f32 f68;
  char pad6c[4];
  f32 f70;
  char pad74[0x9a8 - 0x74];
  MvFaceTarget *p9a8;
  char pad9ac[0x9df - 0x9ac];
  u8 b9df;
};

// GLOBAL: LEGOBATMAN 0x00937060
extern char g_unk00937060;
i32 Cheat_IsOn(void *cheat);
i32 FaceOpponent(void *object, void *position);
i32 NuAtan2D(f32 dx, f32 dy);

// FUNCTION: LEGOBATMAN 0x004c95d0
i32 Move_FaceTarget(MvFaceObj *o) {
  MvFaceTarget *t = o->p9a8;
  if (t != 0 && t->b9db == 0x1b && !(t->f130c & 0x80) && !(t->f130c & 0x300) &&
      (o->f68 != 0.0f || o->f70 != 0.0f)) {
    o->f5a = (u16)(NuAtan2D(o->f68, o->f70) + 0x8000);
    if (o->b9df == 4 && Cheat_IsOn(&g_unk00937060)) {
      o->f5a += 0x8000;
    }
    return 0;
  }
  FaceOpponent(o, 0);
  return 0;
}

struct MvPair {
  char pad0[0x9a8];
  MvFaceTarget *p9a8;
  char pad9ac[0x9db - 0x9ac];
  u8 b9db;
  char pad9dc[0x9df - 0x9dc];
  u8 b9df;
};

// FUNCTION: LEGOBATMAN 0x004c9690
i32 Move_CanGrabPair(MvPair *a, MvPair *b) {
  if (a->b9db == 0x1c) {
    if (a->b9df == 0) {
      MvFaceTarget *t = a->p9a8;
      if (t != 0 && t->b9db == 0x1b && !(t->f130c & 0x300) &&
          !(t->f130c & 0x80)) {
        if (Move_CanGrab((MvObj *)b, (MvObj *)a, (MvObj *)t))
          return 1;
      }
    }
  } else if (b->b9db == 0x1c && b->b9df == 0) {
    MvFaceTarget *t = b->p9a8;
    if (t != 0 && t->b9db == 0x1b && !(t->f130c & 0x300) &&
        !(t->f130c & 0x80)) {
      if (Move_CanGrab((MvObj *)a, (MvObj *)b, (MvObj *)t))
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004c9cf0
void ClearForceBack() {
  ForceBackObj = NULL;
  ForceBackPos = NULL;
}

// FUNCTION: LEGOBATMAN 0x004c9d00
// from saga-pc legogame/move.cpp (exact there, same size)
void SetForceBack(GameObject_s *object, NUVEC *position, f32 radius, i32 type) {
  ForceBackObj = object;
  ForceBackPos = object != NULL ? &object->v80 : position;
  ForceBackRadius = radius;
  ForceBackRadius2 = radius * radius;
  ForceBackType = type;
}

struct Unk004cb750Src {
  char pad0[0x58];
  u32 pos[3];
};
struct Unk004cb750Obj {
  char pad0[0x1108];
  u32 pos[3];
  u32 dir[3];
  char pad1114[0x1150 - 0x1120];
  Unk004cb750Src *area;
  char pad1154[0x130c - 0x1154];
  u32 flags;
};
extern u32 v000[3];
extern void *VehicleArea;

struct Unk004caa70Lim {
  char pad0[0xa8];
  f32 a8;
  f32 ac;
  f32 b0;
};
struct Unk004caa70Inner {
  char pad0[0x24];
  Unk004caa70Lim *lim;
};
struct Unk004caa70Tbl {
  char pad0[0xc];
  i32 *table;
};
struct Unk004caa70 {
  char pad0[0x42];
  i16 state;
  char pad44[0x50 - 0x44];
  Unk004caa70Tbl *tbl;
  Unk004caa70Inner *inner;
  char pad58[0x162e - 0x58];
  i16 s0;
  i16 s1;
  i16 s2;
  void Pick(f32 x, i32 flag);
};

struct nuhspecial_s;
struct DrawMtx {
  f32 m[16];
};
int NuSpecialExistsFn(nuhspecial_s *sp);
void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
DrawMtx *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuMtxSetTranslation(DrawMtx *m, NUVEC *v);
void NuMtxPreScale(DrawMtx *m, NUVEC *s);
void NuSpecialSetDrawMtx(nuhspecial_s *sp, DrawMtx *m);
void NuSpecialUpdate(nuhspecial_s *sp);
// FUNCTION: LEGOBATMAN 0x004c9d50
void DrawForceBackEffect(nuhspecial_s *special) {
  if (special == NULL || !NuSpecialExistsFn(special)) {
    return;
  }
  if (ForceBackObj != NULL && ForceBackType != 3) {
    DrawMtx matrix;
    NUVEC position;
    NUVEC scale;
    NuSpecialSetVisibility(special, 1);
    matrix = *NuSpecialGetDrawMtx(special);
    position.x = *(f32 *)((char *)ForceBackObj + 0x19c);
    position.y = 0.005f + *(f32 *)((char *)ForceBackObj + 0x21c);
    position.z = *(f32 *)((char *)ForceBackObj + 0x1a4);
    scale.x = scale.y = scale.z = ForceBackRadius;
    NuMtxSetTranslation(&matrix, &position);
    NuMtxPreScale(&matrix, &scale);
    NuSpecialSetDrawMtx(special, &matrix);
    NuSpecialUpdate(special);
  } else {
    NuSpecialSetVisibility(special, 0);
  }
}

// STUB: LEGOBATMAN 0x004caa70
void Unk004caa70::Pick(f32 x, i32 flag) {
  if (flag != 0 && (inner->lim->ac + inner->lim->a8) * 0.5 >= x) {
    state = s0;
  } else if ((inner->lim->b0 + inner->lim->ac) * 0.5 >= x) {
    state = s1;
  } else {
    state = s2;
  }
  for (i32 i = 0; tbl->table[state] == 0 && i < 3; i++) {
    if (state == s0) {
      state = s1;
    } else if (state == s1) {
      state = s2;
    } else if (state == s2) {
      state = s1;
    }
  }
}

struct Unk4cb620World {
  char pad0[0x12c];
  i32 f12c;
};
extern Unk4cb620World *WORLD;
extern i32 g_unk009ca868;
extern u16 g_unk00936490;
f32 Bolt_ObjTargetPosYAdjust(void *object);

// FUNCTION: LEGOBATMAN 0x004cb620
i32 FUN_004cb620(char *a, char *b) {
  if (WORLD->f12c == g_unk009ca868 && *(u16 *)(a + 0x15b0) == g_unk00936490 &&
      (*(u32 *)(b + 0x140c) & 0x80000000) != 0) {
    *(u32 *)(a + 0x1108) = *(u32 *)(b + 0x190);
    *(u32 *)(a + 0x110c) = *(u32 *)(b + 0x194);
    *(u32 *)(a + 0x1110) = *(u32 *)(b + 0x198);
  } else {
    *(u32 *)(a + 0x1108) = *(u32 *)(b + 0x80);
    *(u32 *)(a + 0x110c) = *(u32 *)(b + 0x84);
    *(u32 *)(a + 0x1110) = *(u32 *)(b + 0x88);
  }
  if ((*(u32 *)(*(char **)(a + 0x54) + 4) & 0x2000) == 0 &&
      (*(u8 *)(a + 0x1f8) & 1) != 0) {
    *(f32 *)(a + 0x110c) = Bolt_ObjTargetPosYAdjust(b) + *(f32 *)(a + 0x110c);
  }
  *(u32 *)(a + 0x1114) = v000[0];
  *(u32 *)(a + 0x1118) = v000[1];
  *(u32 *)(a + 0x111c) = v000[2];
  *(u32 *)(a + 0x130c) |= 0x800;
  *(char **)(a + 0x1150) = VehicleArea ? 0 : b;
  return 1;
}
// FUNCTION: LEGOBATMAN 0x004cb750
i32 FUN_004cb750(Unk004cb750Obj *obj, Unk004cb750Src *src) {
  obj->pos[0] = src->pos[0];
  obj->pos[1] = src->pos[1];
  obj->pos[2] = src->pos[2];
  obj->dir[0] = v000[0];
  obj->dir[1] = v000[1];
  obj->dir[2] = v000[2];
  obj->flags |= 0x800;
  obj->area = VehicleArea ? 0 : src;
  return 1;
}

struct Unk004cb7e0Src {
  char pad0[0x30];
  u32 pos[3];
  char pad3c[0x80 - 0x3c];
  u32 dir[3];
};

// STUB: LEGOBATMAN 0x004cb7e0
i32 FUN_004cb7e0(Unk004cb750Obj *obj, Unk004cb7e0Src *src) {
  u32 x = src->pos[0];
  obj->pos[0] = x;
  obj->pos[1] = src->pos[1];
  obj->pos[2] = src->pos[2];
  obj->dir[0] = src->dir[0];
  obj->dir[1] = src->dir[1];
  obj->dir[2] = src->dir[2];
  obj->flags |= 0x800;
  obj->area = VehicleArea ? 0 : (Unk004cb750Src *)src;
  return 1;
}

// STUB: LEGOBATMAN 0x004cb870
static i32 FUN_004cb870(char *obj, char *other, i32 a, i32 b) {
  u32 v =
      (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x148) >> 2) & 1;
  if (other != 0 && *(u16 *)(other + 0xc8) == 0x56) {
    v = 1;
  }
  if (b == 0 && obj[0x24d] == 0 && *(i32 *)(obj + 0x1164) != 2) {
    if (obj[0x9db] != 0 || a == 0 || v != 0) {
      return 0;
    }
  }
  char c = obj[0x9db];
  if (c == 0x25) {
    return 0;
  }
  if (c == 0 && (*(u8 *)(obj + 0x9e0) > 1 || *(u8 *)(obj + 0x9df) != c)) {
    return 0;
  }
  return 1;
}

extern const f64 g_unk00851048;
extern const f32 g_unk008510d4;
extern const f64 g_unk00851338;

struct MoveUnk4cc9f0Obj {
  void Update();
};

extern f32 g_unk00942e90;
extern const f32 g_unk0085425c;
extern f32 FRAMETIME;

struct MoveUnk4cc880Obj {
  void Update();
};

// STUB: LEGOBATMAN 0x004cc880
void MoveUnk4cc880Obj::Update() {
  char *obj = (char *)this;
  u32 flags = *(u32 *)(obj + 0x9e4);
  u32 bit = (flags >> 15) & 1;
  if (bit) {
    if (obj[0x9df] == 8 &&
        *(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + 0x2d8) != 0) {
      *(u16 *)(obj + 0x42) = 0xb6;
      return;
    }
    if (*(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + 0x14) != 0) {
      *(u16 *)(obj + 0x42) = 5;
      return;
    }
  }
  u16 s = *(u16 *)(obj + 0x9d0);
  *(u16 *)(obj + 0x42) = s;
  if (bit == 0 && s != 0x49) {
    u8 c = obj[0x9df];
    if (c == 0 || c == 1 || c == 6 || c == 7 || c == 9) {
      if (obj[0x39] == 0 && *(u16 *)(obj + 0x3e) == s && (obj[0x38] & 1)) {
        if (g_unk00942e90 > 0.0f) {
          *(f32 *)(obj + 0x11c8) = *(f32 *)(obj + 0x11c8) + FRAMETIME;
        } else {
          *(u32 *)(obj + 0x9e4) = flags | 0x8000;
        }
      } else {
        *(f32 *)(obj + 0x11c8) = 0.0f;
      }
      if (g_unk00942e90 > 0.0f && *(f32 *)(obj + 0x11c8) >= g_unk00942e90) {
        if (*(f32 *)(obj + 0x1230) == g_unk00851338 ||
            g_unk0085425c < *(f32 *)(obj + 0x1230)) {
          *(u32 *)(obj + 0x9e4) |= 0x8000;
        }
      }
    }
  }
}

// STUB: LEGOBATMAN 0x004cc9f0
void MoveUnk4cc9f0Obj::Update() {
  char *obj = (char *)this;
  *(u16 *)(obj + 0x42) = 5;
  if (obj[0x9db] == 0x2b) {
    return;
  }
  u8 flag = obj[0x24d];
  if (flag == 0 && !(*(f32 *)(obj + 0x11c0) > 0.0f) &&
      *(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + 0x14) != 0) {
    if (!(*(f32 *)(obj + 0x123c) < g_unk00851048) ||
        *(f32 *)(obj + 0x1230) == g_unk00851338 ||
        *(f32 *)(obj + 0x1230) >= g_unk008510d4 ||
        *(f32 *)(obj + 0x6c) >= 0.0f) {
      return;
    }
  }
  if (*(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xbc) > 0.0f &&
      flag == 0 &&
      *(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + 0x14) != 0) {
    return;
  }
  *(u16 *)(obj + 0x42) = *(u16 *)(obj + 0x162c);
}

extern void FUN_005cfe60(char *obj, i32 v);

// STUB: LEGOBATMAN 0x004ccb30
static void FUN_004ccb30(char *obj) {
  if (*(u8 *)(obj + 0x9db) == 0xff && *(u8 *)(obj + 0x131c) == 0) {
    if (*(u8 *)(obj + 0x24d) == 0) {
      return;
    }
    if (*(u8 *)(obj + 0x24e) == 0 && !(0.0f < *(f32 *)(obj + 0x127c))) {
      if (*(f32 *)(obj + 0x123c) < g_unk00851048 &&
          (*(u32 *)(obj + 0x1310) & 0x2000) == 0) {
        goto done;
      }
      if ((*(u32 *)(obj + 0x1310) & 0x2000) == 0) {
        if (0.0f == *(f32 *)(*(char **)(obj + 0x112c) + 0x28)) {
          FUN_005cfe60(obj, -1);
        } else if ((*(u8 *)(obj + 0x1fc) & 0x80) == 0 &&
                   *(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + 0x164) !=
                       0) {
          FUN_005cfe60(obj, -1);
        }
      } else {
        FUN_005cfe60(obj, -1);
      }
    }
  }
done:
  if (*(u8 *)(obj + 0x24d) != 0) {
    *(u32 *)(obj + 0x1310) &= 0xffffdfff;
  }
}
