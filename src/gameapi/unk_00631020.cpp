// gameapi/unk_00631020.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00631020
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00631020(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct GCData00631be0 {
  char pad0[0x13c];
  u32 flags13c;
  char pad1[0x14c - 0x140];
  u32 flags14c;
  char pad2[0x1b6 - 0x150];
  u16 sfx;
  char pad3[0x240 - 0x1b8];
};

extern GCData00631be0 *GCDataList;
i32 GameAudio_GetSfxId(i32 id);

struct Unk631040Inner {
  char pad0[0x20];
  f32 f20, f24, f28, f2c;
};
struct Unk631040Mid {
  char pad0[0x24];
  Unk631040Inner *inner;
};
struct Unk631040Obj {
  char pad0[0x54];
  Unk631040Mid *mid;
  char pad58[0x19c - 0x58];
  f32 pos[3];
  char pad1a8[0x246 - 0x1a8];
  u16 rot;
};
struct nuvec_s {
  f32 x, y, z;
};
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// STUB: LEGOBATMAN 0x00631040
void Unk631040(Unk631040Obj *obj, f32 *m, nuvec_s *out) {
  f32 local[12];
  if (m == 0)
    m = local;
  m[0] = -obj->mid->inner->f20;
  m[1] = 0.0f;
  m[2] = obj->mid->inner->f24;
  m[3] = obj->mid->inner->f20;
  m[4] = 0.0f;
  m[5] = obj->mid->inner->f24;
  m[6] = obj->mid->inner->f28;
  m[7] = 0.0f;
  m[8] = obj->mid->inner->f2c;
  m[9] = -obj->mid->inner->f28;
  m[10] = 0.0f;
  m[11] = obj->mid->inner->f2c;
  if (out != 0) {
    i32 off = (i32)m - (i32)out;
    for (i32 i = 4; i != 0; i--) {
      NuVecRotateY(out, (nuvec_s *)(off + (i32)out), obj->rot);
      NuVecAdd(out, out, (nuvec_s *)obj->pos);
      out++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00631be0
i32 GCData_GetSfxId(i32 index) {
  if ((i16)GCDataList[index].sfx != -1) {
    return (i16)GCDataList[index].sfx;
  }
  if ((GCDataList[index].flags13c & 0x100000) &&
      !(GCDataList[index].flags14c & 0x100)) {
    return GameAudio_GetSfxId(0x6e);
  }
  return 0;
}

extern i32 g_unk009605ac;
extern i32 g_unk00960574;
struct Unk631c30Obj {
  char pad0[0x9d9];
  u8 b9d9;
  char pad9da;
  signed char b9db;
};

// FUNCTION: LEGOBATMAN 0x00631c30
i32 FUN_00631c30(Unk631c30Obj *o) {
  if (o->b9db != -1) {
    if (o->b9db == g_unk009605ac) {
      return 1;
    }
    if (o->b9db == g_unk00960574 && o->b9d9 == 2) {
      return 1;
    }
  }
  return 0;
}

struct Anim631c70 {
  u8 n;
  char pad1[0x13];
  i32 a[5];
  i32 b[16];
};
struct Obj631c70 {
  char pad0[0x58];
  u16 f58;
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
  char pad248[0x114c - 0x248];
  Anim631c70 *anim;
  char pad1150[0x1254 - 0x1150];
  f32 f1254;
  char pad1258[0x1304 - 0x1258];
  u16 f1304;
  u16 f1306;
  u16 f1308;
  char pad130a[6];
  u32 flags;
};
// FUNCTION: LEGOBATMAN 0x00631c70
void FUN_00631c70(Obj631c70 *obj) {
  obj->flags &= ~8u;
  obj->f58 = obj->f5a = obj->f246 = obj->f58 + 0x8000;
  if (obj->anim) {
    for (i32 i = 0; i < obj->anim->n; i++) {
      obj->anim->a[i] += 0x8000;
      i32 *q = &obj->anim->a[i];
      obj->anim->b[i] = 0x8000 - obj->anim->b[i];
    }
  }
  obj->flags &= ~0x10u;
  obj->f1254 = 1.0f;
  obj->f1306 = 0;
  obj->f1304 = 0;
  obj->f1308 = 0;
}
