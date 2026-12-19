// gameapi/unk_00642690.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x00642690
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006426b0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x006426e0
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00642820
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00642690(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_006426e0(f32 a) { return NuASin(a); }

struct Slot00ad1080 {
  u8 active;
  char pad1[0xf];
  void *ptr;
  char pad14[0xc];
};
extern Slot00ad1080 g_unk00ad1080[1];
// STUB: LEGOBATMAN 0x00642ac0
Slot00ad1080 *Unk_00642ac0(void *p) {
  i32 i = 0;
  if (p) {
    for (; i < 1; i++) {
      if (g_unk00ad1080[i].active && g_unk00ad1080[i].ptr == p)
        return &g_unk00ad1080[i];
    }
    return 0;
  }
  return (Slot00ad1080 *)i;
}

struct Unk00ad1080 {
  char active;
  char pad1[7];
  void *p[2];
  char pad2[16];
};

// STUB: LEGOBATMAN 0x00642b00
Unk00ad1080 *FUN_00642b00(void *key) {
  if (!key)
    return 0;
  for (int i = 0; i < 2; i++) {
    if (g_unk00ad1080[i].active &&
        ((*(void **)((char *)&g_unk00ad1080[i] + 0x10) == key ||
          *(void **)((char *)&g_unk00ad1080[i] + 0x14) == key))) {
      return (Unk00ad1080 *)((char *)&g_unk00ad1080[0] + i * 0x20);
    }
  }
  return 0;
}
// write it here

i32 FUN_005cfd10(char *obj);
extern i32 (*g_unk00ad10a0)(char *);

struct Unk00642b70Slot {
  u8 active;
  u8 b1;
  char pad2[2];
  f32 f4;
  void *p[2];
  i32 f10;
  char pad14[0xc];
};
#define g_slots ((Unk00642b70Slot *)g_unk00ad1080)

// STUB: LEGOBATMAN 0x00642b70
static i32 FUN_00642b70(void *key) {
  i32 i;
  i32 which;
  for (i = 0; i < 1; i++) {
    if (g_slots[i].active) {
      if (g_slots[i].p[0] == key) {
        which = 0;
        goto found;
      }
      if (g_slots[i].p[1] == key) {
        which = 1;
        goto found;
      }
    }
  }
  return 0;
found:
  g_slots[i].p[which] = 0;
  g_slots[i].b1 = 0;
  if (g_slots[i].p[which == 0] == 0) {
    g_slots[i].active = 0;
    g_slots[i].f4 = 0.0f;
    g_slots[i].f10 = 0;
  }
  return 1;
}
// write it here

extern f32 g_unk009ca98c;
extern f32 g_unk00850fac;
extern i32 g_unk00ad10a4;
extern u32 ClimbTypes[][7];
extern "C" void NewTerrPlatformsOff(void);
extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
f32 GameShadow(void *object, nuvec_s *position, f32 probe_height, i32 a);
void FUN_00642e40(char *a, char *b, i32 c, i32 d);
void FUN_005d9840(char *a, char *b, i32 c, i32 d, i32 e);
i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b,
                      i32 c);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);

// STUB: LEGOBATMAN 0x00643460
void FUN_00643460(char *obj) {
  char *inner = *(char **)(obj + 0x228);
  i32 layer = -1;
  i32 info = 0;
  char *pos;
  NewTerrPlatformsOff();
  if (GameShadow(0, (nuvec_s *)(pos = obj + 0x30), g_unk009ca98c, -1) !=
      2000000.0) {
    info = ShadowInfo();
    layer = EShadowInfo();
  }
  if ((*(u32 *)(obj + 0x148) & 0x10) ||
      ((u32)info <= 0x1f && (ClimbTypes[info][0] & 0x1001)) || layer == 3 ||
      layer == 6) {
    *(f32 *)(inner + 0xdc) = g_unk00850fac;
    *(u32 *)(inner + 0xa0) |= 0x800000;
    FUN_00642e40(inner, inner + 0x40, *(u16 *)(obj + 0x13e), 0);
    GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
    FUN_005d9840(pos, inner, 1, 3, 0);
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
    return;
  }
  if (g_unk00ad10a4 == 0 && !(*(u8 *)(inner + 0xa8) & 4) &&
      !(*(u32 *)(inner + 0xa0) & 0x40000000)) {
    FUN_00642e40(inner, pos, *(u16 *)(obj + 0x13e), 0);
    return;
  }
  FUN_00642e40(inner, pos, *(u16 *)(obj + 0x13e), 0);
  if ((*(u32 *)(obj + 0x148) & 0x8000) || g_unk00ad10a4 != 0) {
    FUN_005d9840(pos, inner, 0, 0xf, 0);
  }
}

extern f32 g_unk00852224;
extern double g_unk00850ff8;
extern f32 EShadY;
extern u32 ClimbTypes[][7];
void KillPart(void *part, i32 reason);
void FUN_005c1d80(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
                  i32 h);

// FUNCTION: LEGOBATMAN 0x006435c0
void FUN_006435c0(char *obj) {
  f32 shady = g_unk00852224;
  NewTerrPlatformsOff();
  nuvec_s *pos = (nuvec_s *)(obj + 0x30);
  f32 ground = GameShadow(0, pos, g_unk009ca98c, -1);
  if (ground != 2000000.0) {
    shady = EShadY;
    if (shady != 2000000.0) {
      i32 layer = EShadowInfo();
      u32 flags;
      if ((u32)layer <= 0x10 && !((flags = *(u32 *)(obj + 0x148)) & 0x8000) &&
          *(f32 *)(obj + 0x34) < shady) {
        u32 ct = *(volatile u32 *)&ClimbTypes[layer][0];
        if ((ct & 9) != 0 || layer == 9) {
          *(u32 *)(obj + 0x148) = flags | 0x8000;
        }
      }
    }
  }
  FUN_005c1d80(pos, *(f32 *)(obj + 0xe0) * g_unk00850ff8, 0, 0, 0, 0, 0,
               g_unk00851400, 5);
  if (*(f32 *)(obj + 0xfc) >= 6.0f) {
    char *inner = *(char **)(obj + 0x228);
    if (ground != 2000000.0 && shady == 2000000.0) {
      *(f32 *)(obj + 0x34) = ground + *(f32 *)(obj + 0xe0);
    }
    KillPart(obj, 0);
    if (inner) {
      GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00643d10
void FUN_00643d10(char *obj, f32 *out, f32 offset) {
  char *p = *(char **)(*(char **)(obj + 0x54) + 0x24);
  i32 a = *(signed char *)(p + 0x208);
  if (a != -1 && *(i32 *)(*(char **)(obj + 0x50) + a * 4 + 0x14) != 0) {
    u32 *s = (u32 *)(obj + 0xbc8 + (a << 6));
    ((u32 *)out)[0] = s[0];
    ((u32 *)out)[1] = s[1];
    ((u32 *)out)[2] = s[2];
    i32 b = *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x209);
    if (b != -1 && *(i32 *)(*(char **)(obj + 0x50) + b * 4 + 0x14) != 0) {
      char *t = obj + (b << 6);
      out[0] = (*(f32 *)(t + 0xbc8) - out[0]) * 0.5 + out[0];
      out[1] = (*(f32 *)(t + 0xbcc) - out[1]) * 0.5 + out[1];
      out[2] = (*(f32 *)(t + 0xbd0) - out[2]) * 0.5 + out[2];
    }
  } else {
    ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
    ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
    ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
  }
  if (offset != 0.0f) {
    out[0] = NuSinApprox(*(u16 *)(obj + 0x246)) * offset + out[0];
    out[2] = NuSinApprox(*(u16 *)(obj + 0x246) + 0x4000) * offset + out[2];
  }
}

struct nuvec_s;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x00643e20
void FUN_00643e20(char *obj, f32 *out, f32 *add) {
  f32 v[3];
  ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
  ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
  ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
  FUN_00643d10(obj, out, 0.0f);
  if (g_unk00966720 != 0) {
    if (add != 0) {
      NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x958),
                   *(u16 *)(obj + 0x246));
      NuVecAdd((nuvec_s *)add, (nuvec_s *)out, (nuvec_s *)v);
    }
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
    NuVecAdd((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)v);
  }
}

// FUNCTION: LEGOBATMAN 0x00644560
i32 FUN_00644560(char *obj, i32 flag) {
  if (g_unk00ad10a0 != 0 && g_unk00ad10a0(obj) != 0 &&
      (*(u8 *)(obj + 0x1fc + 0) & 0x80)) {
    if (flag == 0 || (*(u8 *)(obj + 0x24d) != 0 && FUN_005cfd10(obj) != 0)) {
      return 1;
    }
  }
  return 0;
}
