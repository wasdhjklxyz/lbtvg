// gameapi/lighting_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0063d930
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063d9d0
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x0063db60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0063db80
static void NuVec4NormInline(f32 *out, f32 *v);

#include "../nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h
typedef struct PC_GLOBAL_LIGHTING_STATE { // size 0x78
  NUVEC ambient;                          // 0x00
  NUVEC direction[3];                     // 0x0c
  NUVEC intensity[3];                     // 0x30
  NUVEC specular_direction;               // 0x54
  i32 specular_direction_missing;         // 0x60
  NUVEC4 specular_intensity;              // 0x64
  i32 specular_intensity_present;         // 0x74
} PC_GLOBAL_LIGHTING_STATE;

i32 NuRndrSetDirectionalLightsPS(const NUVEC *, const NUVEC *, const NUVEC *,
                                 const NUVEC *, const NUVEC *, const NUVEC *);

i32 NuRndrSetAmbientLightPS(const NUVEC *colour);

extern PC_GLOBAL_LIGHTING_STATE PCGlobalLightingState;

static i32 LightingSetAmbientLight(NUVEC *ambient) {
  PCGlobalLightingState.ambient = *ambient;
  return NuRndrSetAmbientLightPS(ambient);
}

static void ZeroLightSetupPrivate(NUVEC *direction0, NUVEC *colour0,
                                  NUVEC *direction1, NUVEC *colour1,
                                  NUVEC *direction2, NUVEC *colour2) {
  PCGlobalLightingState.direction[0] = *direction0;
  PCGlobalLightingState.direction[1] = *direction1;
  PCGlobalLightingState.direction[2] = *direction2;
  PCGlobalLightingState.intensity[0] = *colour0;
  PCGlobalLightingState.intensity[1] = *colour1;
  PCGlobalLightingState.intensity[2] = *colour2;
  NuRndrSetDirectionalLightsPS(direction0, colour0, direction1, colour1,
                               direction2, colour2);
}

class NuShadowLightManagerUnk {
public:
  void AddUnk0070a420(void *light);
};
extern NuShadowLightManagerUnk nuspecial_shadow_manager;
extern i32 g_unk029f2b68;
struct Unk_0063dda0Obj {
  char pad0[6];
  char on;
  char pad1[0x12e8 - 7];
  i32 v;
  void Activate(i32 value);
};

struct Light63dba0 {
  char pad0[0x10];
  f32 pos[4];
  f32 dir[4];
  char pad30[0xe0 - 0x30];
  void SetLookAt(f32 *a, f32 *b, i32 c);
};
void NuMtxLookAtD3D(void *m, f32 *from, f32 *to, i32 c);

// STUB: LEGOBATMAN 0x0063dba0
void Light63dba0::SetLookAt(f32 *a, f32 *b, i32 c) {
  nuvec_s d;
  d.y = b[1] - a[1];
  d.z = b[2] - a[2];
  d.x = b[0] - a[0];
  dir[0] = d.x;
  dir[1] = d.y;
  dir[2] = d.z;
  dir[3] = 0.0f;
  NuVecNorm((nuvec_s *)dir, (nuvec_s *)dir);
  nuvec_s p;
  p.y = a[1];
  p.z = a[2];
  dir[3] = 1.0f;
  p.x = a[0];
  pos[0] = p.x;
  pos[1] = p.y;
  pos[2] = p.z;
  pos[3] = 1.0f;
  NuMtxLookAtD3D((char *)this + 0xe0, a, b, c);
}

struct Unk63dc90Obj {
  void SetParam(i32 id, f32 v);
};

// STUB: LEGOBATMAN 0x0063dc90
void Unk63dc90Obj::SetParam(i32 id, f32 v) {
  char *p = (char *)this;
  switch (id) {
  case 0:
    *(f32 *)(p + 0x160) = v;
    break;
  case 1:
    *(f32 *)(p + 0x164) = v;
    break;
  case 2:
    *(f32 *)(p + 0x168) = v;
    break;
  case 3:
    *(f32 *)(p + 0x16c) = v;
    break;
  case 8:
    *(f32 *)(p + 0x250) = v;
    break;
  case 9:
    *(f32 *)(p + 0x520) = v;
    break;
  case 12:
    *(f32 *)(p + 0x244) = v;
    break;
  case 13:
    *(f32 *)(p + 0x514) = v;
    break;
  case 16:
    *(f32 *)(p + 0x240) = v;
    break;
  case 17:
    *(f32 *)(p + 0x510) = v;
    break;
  case 19:
    *(f32 *)(p + 0x170) = v;
    break;
  case 20:
    *(f32 *)(p + 0x174) = v;
    break;
  }
}
// FUNCTION: LEGOBATMAN 0x0063dda0
void Unk_0063dda0Obj::Activate(i32 value) {
  if (on) {
    nuspecial_shadow_manager.AddUnk0070a420(this);
    v = value;
    g_unk029f2b68 = 1;
  }
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063dde0
void SetLights(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1,
               NUVEC *direction1, NUVEC *colour2, NUVEC *direction2,
               NUVEC *ambient) {
  ZeroLightSetupPrivate(direction0, colour0, direction1, colour1, direction2,
                        colour2);
  LightingSetAmbientLight(ambient);
}

extern NUVEC APIObjectZeroMomentumPC;

extern NUVEC LightingUnitDirection;

extern void FUN_0058bf70(void *a, i32 b);
extern void FUN_0058dce0(void *a, void *b, void *c, i32 d, i32 e, f32 f, i32 g);

extern char LevelLightingData[];
extern f32 LevelLightingAmbient[3];
extern nuvec_s g_unk029f3d50;
f32 Unk_0058cba0(char *p);
void Unk_0058cbc0(char *p, f32 v);
void FUN_0058c4f0(char *obj);
void FUN_0063de30(void *a, f32 b);
void FUN_0063df30(void *a, f32 b);
struct LvlAmbient4 {
  f32 x, y, z, w;
};
i32 NuRndrSetAmbientLightSpecular(const LvlAmbient4 *colour);

struct Unk63de30Buf {
  int d[0xbb];
};
extern void FUN_0058c440(void *a);

// FUNCTION: LEGOBATMAN 0x0063de30
void FUN_0063de30(void *a, f32 b) {
  Unk63de30Buf local = *(Unk63de30Buf *)a;
  f32 *p = (f32 *)&local;
  p[0x2c] *= b;
  p[0x2d] *= b;
  p[0x2e] *= b;
  p[0x2f] *= b;
  p[0x30] *= b;
  p[0x31] *= b;
  p[0x32] *= b;
  p[0x33] *= b;
  p[0x34] *= b;
  p[0x3e] *= b;
  p[0x3f] *= b;
  p[0x40] *= b;
  FUN_0058c440(&local);
}

extern void FUN_0058c4b0(void *a);

// FUNCTION: LEGOBATMAN 0x0063df30
void FUN_0063df30(void *a, f32 b) {
  Unk63de30Buf local = *(Unk63de30Buf *)a;
  f32 *p = (f32 *)&local;
  p[0x2c] *= b;
  p[0x2d] *= b;
  p[0x2e] *= b;
  p[0x2f] *= b;
  p[0x30] *= b;
  p[0x31] *= b;
  p[0x32] *= b;
  p[0x33] *= b;
  p[0x34] *= b;
  p[0x3e] *= b;
  p[0x3f] *= b;
  p[0x40] *= b;
  FUN_0058c4b0(&local);
}

// FUNCTION: LEGOBATMAN 0x0063e030
void SetLevelLights(void *set, f32 scale) {
  f32 old_specular = Unk_0058cba0(LevelLightingData);
  LvlAmbient4 ambient;
  FUN_0058bf70(LevelLightingData, 1);
  FUN_0058dce0(set, LevelLightingData, &g_unk029f3d50, 0, 0x10, 1.0f, 2);
  FUN_0063df30(LevelLightingData, scale);
  FUN_0058dce0(set, LevelLightingData, &g_unk029f3d50, 0, 0x10, 1.0f, 0);
  if (Unk_0058cba0(LevelLightingData) == 0.0f) {
    Unk_0058cbc0(LevelLightingData, old_specular);
  }
  FUN_0063de30(LevelLightingData, scale);
  FUN_0058c4f0(LevelLightingData);
  ambient.x = LevelLightingAmbient[0] * scale;
  ambient.y = LevelLightingAmbient[1] * scale;
  ambient.z = LevelLightingAmbient[2] * scale;
  ambient.w = 128.0f;
  NuRndrSetAmbientLightSpecular(&ambient);
}

// FUNCTION: LEGOBATMAN 0x0063e260
void FUN_0063e260(void *c, void *b, void *a) {
  FUN_0058bf70(b, 1);
  if (c != NULL) {
    FUN_0058dce0(a, b, c, 0, -1, 1.0f, 0);
  }
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063e2d0
void SetZeroLights(void) {
  NUVEC black = {0, 0, 0};
  ZeroLightSetupPrivate(&LightingUnitDirection, &black, &LightingUnitDirection,
                        &black, &LightingUnitDirection, &black);
  LightingSetAmbientLight(&APIObjectZeroMomentumPC);
}

void NuLightSpotFadeSet(u32 fade);

// GLOBAL: LEGOBATMAN 0x0094c09c
extern i32 g_shadowMethod;

// GLOBAL: LEGOBATMAN 0x0094c0a4
extern u8 g_shadowsEnabled;

struct nulight_s;

// GLOBAL: LEGOBATMAN 0x00ad0bcc
extern nulight_s *PCShadowCurrentLight;

void NuSpecialAddShadowLight(nulight_s *light);

struct ShadowLightView {
  char pad0[4];
  char flag;
};
struct ShadowModeView {
  char pad0[0xd4];
  int mode;
};
struct ShadowObjView {
  char pad0[0x12c];
  ShadowModeView *info;
};

extern void *Player[];
struct Unk63f480Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x7fc - 0x200];
  nuvec_s pos;
  f32 f808;
};
extern nuvec_s nuvec_zero;
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

extern i32 SetUnk0095e230(i32 value);
extern void FUN_0058c440(void *a);
struct Unk2ec {
  int d[0xbb];
};
// FUNCTION: LEGOBATMAN 0x0063e330
void FUN_0063e330(void *c, f32 f, void *a, void *buf) {
  Unk2ec local;
  if (buf == NULL) {
    buf = &local;
  }
  memset(buf, 0, 0x2ec);
  FUN_0058bf70(buf, 1);
  SetUnk0095e230(0);
  FUN_0058dce0(a, buf, c, 0, -1, f, 0);
  SetUnk0095e230(1);
  FUN_0058c440(buf);
}

struct PcShadowLightView {
  i32 f0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[0x119];
  f32 mtx[16];
};
extern "C" PcShadowLightView *FUN_00735140(void);
extern "C" void NuDynamicLightSetParameterf(void *light, i32 idx, f32 v);
extern "C" void NuMtxSetOrthoBlend(f32 *mtx, f32 l, f32 r, f32 b, f32 t, f32 n,
                                   f32 f);
extern const f32 g_unk0085aa48, g_unk00852334, g_unk008510bc, g_unk00851af4,
    g_unk00867c08, g_unk0086e154, g_unk0085ca60, g_unk0086e150;

struct LgoWorld140 {
  char pad0[0x20c];
  void *f20c;
};
struct WorldView140 {
  char pad0[0x140];
  LgoWorld140 *p140;
  char pad144[0x5380 - 0x144];
  f32 amb[3];
  f32 scale;
};
struct LgoObj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x530 - 0x8c];
  char packet[0xb0];
  nuvec_s pk_intensity[3];
  nuvec_s pk_direction[3];
  nuvec_s pk_ambient;
  char pad634[0x81c - 0x634];
  nuvec_s st_ambient;
  nuvec_s st_intensity[3];
  nuvec_s st_direction[3];
  char pad870[0x1410 - 0x870];
  u32 flags;
};
extern WorldView140 *WORLD;
extern "C" i32 FUN_00703d20(void *a, void *b, void *c, void *d);
f32 SeekValF(f32 current, f32 target, f32 rate);
extern f32 g_unk00850fac;

// FUNCTION: LEGOBATMAN 0x0063e5d0
void LightGameObject(LgoObj *object, void *set) {
  i32 index;
  FUN_0058bf70(object->packet, 1);
  if (WORLD->p140 != NULL && WORLD->p140->f20c != NULL) {
    if (FUN_00703d20(WORLD->p140->f20c, &object->pos, object->pk_intensity,
                     object->pk_direction) != 0) {
      object->pk_intensity[0].x *= WORLD->scale;
      object->pk_intensity[0].y *= WORLD->scale;
      object->pk_intensity[0].z *= WORLD->scale;
      object->pk_intensity[1].x *= WORLD->scale;
      object->pk_intensity[1].y *= WORLD->scale;
      object->pk_intensity[1].z *= WORLD->scale;
      object->pk_intensity[2].x *= WORLD->scale;
      object->pk_intensity[2].y *= WORLD->scale;
      object->pk_intensity[2].z *= WORLD->scale;
      object->pk_ambient.x = WORLD->amb[0];
      object->pk_ambient.y = WORLD->amb[1];
      object->pk_ambient.z = WORLD->amb[2];
    } else {
      FUN_0058dce0(set, object->packet, &object->pos, 0, -1, 1.0f, 0);
    }
  } else {
    FUN_0058dce0(set, object->packet, &object->pos, 0, -1, 1.0f, 0);
  }
  if (object->flags & 0x800) {
    object->st_ambient = object->pk_ambient;
  } else {
    object->st_ambient.x =
        SeekValF(object->st_ambient.x, object->pk_ambient.x, g_unk00850fac);
    object->st_ambient.y =
        SeekValF(object->st_ambient.y, object->pk_ambient.y, g_unk00850fac);
    object->st_ambient.z =
        SeekValF(object->st_ambient.z, object->pk_ambient.z, g_unk00850fac);
  }
  for (index = 0; index < 3; ++index) {
    if (object->flags & 0x800) {
      object->st_intensity[index] = object->pk_intensity[index];
      object->st_direction[index] = object->pk_direction[index];
    } else {
      object->st_intensity[index].x =
          SeekValF(object->st_intensity[index].x, object->pk_intensity[index].x,
                   g_unk00850fac);
      object->st_intensity[index].y =
          SeekValF(object->st_intensity[index].y, object->pk_intensity[index].y,
                   g_unk00850fac);
      object->st_intensity[index].z =
          SeekValF(object->st_intensity[index].z, object->pk_intensity[index].z,
                   g_unk00850fac);
      object->st_direction[index].x =
          SeekValF(object->st_direction[index].x, object->pk_direction[index].x,
                   g_unk00850fac);
      object->st_direction[index].y =
          SeekValF(object->st_direction[index].y, object->pk_direction[index].y,
                   g_unk00850fac);
      object->st_direction[index].z =
          SeekValF(object->st_direction[index].z, object->pk_direction[index].z,
                   g_unk00850fac);
    }
    if (object->st_direction[index].x != 0.0f ||
        object->st_direction[index].y != 0.0f ||
        object->st_direction[index].z != 0.0f) {
      NuVecNorm(&object->st_direction[index], &object->st_direction[index]);
    } else {
      object->st_direction[index] = object->pk_direction[index];
    }
  }
  object->flags &= ~0x800u;
}

// STUB: LEGOBATMAN 0x0063f340
void FUN_0063f340(void) {
  PcShadowLightView *l = FUN_00735140();
  f32 v = g_unk0085aa48;
  *(PcShadowLightView **)&PCShadowCurrentLight = l;
  l->b5 = 0;
  ((PcShadowLightView *)PCShadowCurrentLight)->b6 = 1;
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0, v);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 1, g_unk00852334);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 2, g_unk008510bc);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 3, g_unk00851af4);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0xe, g_unk00867c08);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0xb, g_unk00867c08);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0x12, g_unk00867c08);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0x10, g_unk00867c08);
  NuMtxSetOrthoBlend((((PcShadowLightView *)PCShadowCurrentLight)->f0 = 0,
                      ((PcShadowLightView *)PCShadowCurrentLight)->mtx),
                     g_unk0086e150, g_unk0085ca60, g_unk0086e150, g_unk0085ca60,
                     0.0f, g_unk0086e154);
}

// STUB: LEGOBATMAN 0x0063f480
static i32 FUN_0063f480(nuvec_s *out, f32 *min_val) {
  *out = nuvec_zero;
  *min_val = -1.0f;
  i32 n = 0;
  for (i32 i = 0; i < 2; i++) {
    Unk63f480Player *p = (Unk63f480Player *)Player[i];
    if (p != 0 && (p->flags & 0x80) != 0) {
      NuVecAdd(out, out, &p->pos);
      f32 v = (*min_val < p->f808) ? *min_val : p->f808;
      n++;
      *min_val = v;
    }
  }
  if (n > 0) {
    NuVecScale(out, out, 1.0f / (f32)n);
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x0063f540
void ShadowLightSetFlag(ShadowObjView *obj) {
  switch (obj->info->mode) {
  case 0: {
    ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
    if (l != NULL) {
      l->flag = 1;
    }
    break;
  }
  case 2: {
    ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
    if (l != NULL) {
      l->flag = 0;
    }
    break;
  }
  }
}

struct Shadow73b470View {
  void FUN_0073b470(void *p);
};
int NuSpecialSetClipping(int enabled, int state);
void NuSpecialClearShadowLights(void);
void NuSpecialClearShadowClipTestResults(void);
void NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);

// FUNCTION: LEGOBATMAN 0x0063faa0
void FUN_0063faa0(void) {
  if (g_shadowsEnabled != 0 && g_shadowMethod == 2 &&
      PCShadowCurrentLight != NULL &&
      ((ShadowLightView *)PCShadowCurrentLight)->flag != 0) {
    int old = NuSpecialSetClipping(1, 1);
    NuSpecialClearShadowLights();
    NuSpecialAddShadowLight(PCShadowCurrentLight);
    NuSpecialClearShadowClipTestResults();
    NuRndrBeginScene(1);
    ((Unk_0063dda0Obj *)PCShadowCurrentLight)->Activate(0);
    if (WORLD->p140 != NULL) {
      ((Shadow73b470View *)PCShadowCurrentLight)->FUN_0073b470(WORLD->p140);
    }
    NuSpecialSetClipping(0, old);
    NuRndrEndScene();
    NuSpecialClearShadowLights();
  }
}

// from saga legoapi/render/light/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063fb40
void EnableShadowMapRendering(i32) {
  if (g_shadowsEnabled != 0 && g_shadowMethod == 2)
    NuSpecialAddShadowLight(PCShadowCurrentLight);
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063fb80
extern "C" void SetSpotLightMode(void) { NuLightSpotFadeSet(0x80808080); }

// TCS layout, from saga-pc legoapi/menus/screens/store.h
struct COLLECTID {              // size 0x1c
  i16 id;                       // 0x00
  u8 type;                      // 0x02
  u8 area_index;                // 0x03
  u32 price;                    // 0x04
  u8 can_buy;                   // 0x08
  u8 counts_towards_completion; // 0x09
  u16 gold_bricks;              // 0x0a

  union { // size 0x10
    char cheat_code[16];

    struct {               // size 0x10
      u8 grid_reserved[8]; // 0x0c
      f32 grid_x;          // 0x14
      f32 grid_y;          // 0x18
    };
  }; // 0x0c
};

i32 AddToCollection(i32);

static COLLECTID *CollectList = 0;

static i32 CollectCount = 0;

struct LightView_0063fc00 {
  char pad0[0x59];
  u8 flags;
};

struct RtlWorldView {
  char pad0[0x2af4];
  char *entries;
};
extern "C" i32 rtlFindByUserId(char *entries, u32 user_id);

// FUNCTION: LEGOBATMAN 0x0063fbc0
char *RtlFindEntryByUserId(u32 user_id) {
  char *entries = ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries;
  i32 idx = rtlFindByUserId(
      ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries, user_id);
  if (idx == -1) {
    return 0;
  }
  return entries + idx * 0x8c + 4;
}

// FUNCTION: LEGOBATMAN 0x0063fc00
void Light_SetBit0(LightView_0063fc00 *l, i32 on) {
  if (on) {
    l->flags |= 1;
  } else {
    l->flags &= ~1;
  }
}

struct Unk_0063fc20Vec {
  i32 x, y, z;
};
struct Unk_0063fc20Obj {
  char pad0[0x18];
  Unk_0063fc20Vec a;
  Unk_0063fc20Vec b;
};

// FUNCTION: LEGOBATMAN 0x0063fc20
void Unk_0063fc20(Unk_0063fc20Obj *o, Unk_0063fc20Vec *v) {
  o->a = *v;
  o->b = *v;
}

struct Unk_0063fc80Set {
  Unk_0063fc20Vec v[8];
  char flags[4];
  char ids[4];
  i32 count;
};
struct Unk_0063fc80Owner {
  char pad0[0x2b00];
  Unk_0063fc80Set *set;
};
struct Unk_0063fc80Src {
  char pad0[0x18];
  Unk_0063fc20Vec a;
  Unk_0063fc20Vec b;
  char pad1[0x59 - 0x30];
  u8 f59;
};

// FUNCTION: LEGOBATMAN 0x0063fc80
void FUN_0063fc80(Unk_0063fc80Owner *o, Unk_0063fc80Src *s, i32 id) {
  if (o->set) {
    for (i32 i = 0; i < o->set->count; i++) {
      if (o->set->ids[i] == id) {
        return;
      }
    }
    o->set->ids[o->set->count] = (char)id;
    o->set->v[o->set->count] = s->a;
    o->set->v[o->set->count + 4] = s->b;
    o->set->flags[o->set->count] = s->f59 & 1;
    o->set->count++;
  }
}

struct Unk63fd30Data {
  char pad0[0x68];
  i32 count;
};
struct Unk63fd30Owner {
  char pad0[0x2b00];
  char *data;
};

// STUB: LEGOBATMAN 0x0063fd30
void FUN_0063fd30(Unk63fd30Owner *owner) {
  if (owner->data != 0) {
    i32 i;
    for (i = 0; i < ((Unk63fd30Data *)owner->data)->count; i++) {
      char *light = 0;
      char c = owner->data[i + 0x64];
      if (c != 0) {
        i32 id = c;
        char *entries = ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries;
        i32 idx = rtlFindByUserId(
            ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries, id);
        if (idx != -1) {
          light = entries + idx * 0x8c + 4;
          if (light != 0) {
            *(nuvec_s *)(light + 0x24) =
                *(nuvec_s *)(owner->data + i * 12 + 0x30);
            *(nuvec_s *)(light + 0x18) = *(nuvec_s *)(owner->data + i * 12);
            if (owner->data[i + 0x60] != 0) {
              light[0x59] |= 1;
            } else {
              light[0x59] &= ~1;
            }
          }
        }
      }
    }
    memset(owner->data, 0, 0x6c);
  }
}

// FUNCTION: LEGOBATMAN 0x0063fea0
void Unk_0063fea0(void) {}

i32 Collection_Got(i32 id);
extern i32 CHARCOUNT;
struct Unk006409e0Char {
  u8 pad0[0x1c8];
  i16 s1c8;
  u8 pad1ca[0x240 - 0x1ca];
};
extern Unk006409e0Char *GCDataList;
extern u8 *Game_CharacterSave;
extern i32 g_unk00ad0bf4;

static inline i32 Unk006409e0InList(i32 id) {
  if (id == -1 || g_unk00ad0bf4 == 0)
    return -1;
  return GCDataList[id].s1c8;
}

extern i32 g_unk00ad0bf0;
struct CHARACTERDATA_s;
extern CHARACTERDATA_s *CDataList;

// FUNCTION: LEGOBATMAN 0x00640950
i32 FUN_00640950(i32 a, u32 mask) {
  if (g_unk00ad0bf4 == 0) {
    return 0;
  }
  for (i32 i = 0; i < g_unk00ad0bf0; i++) {
    i32 id = *(i16 *)((char *)g_unk00ad0bf4 + i * 0x1c);
    if (a == -1 || *((i8 *)GCDataList + id * 0x240 + 0x22b) == a) {
      if (mask == 0 ||
          (*(u32 *)((char *)CDataList + id * 0x48 + 4) & mask) == mask) {
        if (Collection_Got(id) != 0) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006409e0
i32 FUN_006409e0(i32 id) {
  if (id > 0 && id < CHARCOUNT && Unk006409e0InList(id) != -1 &&
      Collection_Got(id) == 0) {
    if (Game_CharacterSave != 0) {
      Game_CharacterSave[id] |= 2;
      Game_CharacterSave[id] |= 1;
    }
    return 1;
  }
  return 0;
}

// from saga-pc legoapi/collection.cpp
// FUNCTION: LEGOBATMAN 0x00640a50
extern "C" void CollectAllCharacters(i32 only_story) {
  i32 i;

  for (i = 0; i < CollectCount; i++) {
    if (only_story == 0 || CollectList[i].type == 1) {
      AddToCollection(CollectList[i].id);
    }
  }
}

struct Unk640aa0List {
  char *entries;
  char pad4[2];
  u16 count;
};

// FUNCTION: LEGOBATMAN 0x00640aa0
i32 FUN_00640aa0(Unk640aa0List *list, u32 mask, u32 value, i16 *out, i32 *first,
                 i32 *second) {
  i32 n = 0;
  if (first != NULL) {
    *first = -1;
  }
  if (second != NULL) {
    *second = -1;
  }
  for (i32 i = 0; i < list->count; i++) {
    i32 id = *(i16 *)(list->entries + i * 0x1c);
    if ((*(u32 *)((char *)CDataList + id * 0x48 + 4) & mask) == value &&
        Collection_Got(id) != 0) {
      if (out != NULL) {
        out[n] = (i16)id;
      }
      n++;
      if (first != NULL) {
        if (*first == -1) {
          *first = id;
        } else if (second != NULL && *second == -1) {
          *second = id;
        }
      }
    }
  }
  if (out != NULL) {
    out[n] = -1;
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x00640b60
int DivCeil(int a, int b) {
  int q = a / b;
  if (a % b != 0)
    q++;
  return q;
}

// FUNCTION: LEGOBATMAN 0x00641800
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00641820
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00641850
static i32 NuASin(f32 sin);

struct NuDynamicLight {
  static void destroy(NuDynamicLight *light);
};

void rtlDynamicFree(i32 id);

i32 NuFileExists(char *name);
void *rtlLoadSet(char *file, variptr_u *buffer, variptr_u buffer_end);
void *edrtlBurnoutLoad(char *file, variptr_u *buffer, variptr_u buffer_end);

// FUNCTION: LEGOBATMAN 0x0063e3b0
void LoadLights(WORLDINFO_s *world, char *path) {
  char filename[256];
  sprintf(filename, "%s.rtl", path);
  if (NuFileExists(filename)) {
    world->rtl_set = rtlLoadSet(filename, &world->buf104, world->bufEnd108);
  } else {
    world->rtl_set =
        rtlLoadSet("levels\\default.rtl", &world->buf104, world->bufEnd108);
  }
  sprintf(filename, "%s.bur", path);
  world->burnset = edrtlBurnoutLoad(filename, &world->buf104, world->bufEnd108);
}

i32 rtlDynamicAlloc(void);
void rtlDynamicSetType(i32 id, i32 type);
void rtlDynamicEnable(i32 id, i32 enable);

// FUNCTION: LEGOBATMAN 0x0063e470
void InitGameObjectLights(void) {
  for (i32 i = 0; i < 64; ++i) {
    Obj[i].dynamic_light_id = -1;
    for (i32 j = 0; j < 2; j++) {
      if (Obj[i].lights[j].light != 0) {
        NuDynamicLight::destroy(Obj[i].lights[j].light);
        Obj[i].lights[j].light = 0;
      }
    }
  }
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      object->dynamic_light_id = rtlDynamicAlloc();
      if (object->dynamic_light_id != -1) {
        rtlDynamicSetType(object->dynamic_light_id, 2);
        rtlDynamicEnable(object->dynamic_light_id, 0);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063e540
void FreeGameObjectLights() {
  i32 i = 0;
  GameObject_s *object = Obj;
  for (; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      if (object->dynamic_light_id != -1) {
        rtlDynamicFree(object->dynamic_light_id);
        object->dynamic_light_id = -1;
      }
      for (i32 j = 0; j < 2; j++) {
        if (object->lights[j].light != 0) {
          NuDynamicLight::destroy(object->lights[j].light);
          object->lights[j].light = 0;
        }
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00ad0c18
extern nuhspecial_s snake_hspecials[3];
// GLOBAL: LEGOBATMAN 0x00ad0c40
extern u32 snakebodies[0x440 / 4];

struct CHARACTERDATA_s {
  u32 pad0;
  u32 flags; // 0x04
  u32 pad8[(0x48 - 8) / 4];
};

struct AREASAVE_s {
  u8 pad0[6];
  u8 minikit_complete; // 0x06
  u8 pad7[0xc - 7];
};

struct Unk00acb82c {
  u8 pad0[0x1c8];
  i16 s1c8; // 0x1c8
  u8 pad1ca[0x240 - 0x1ca];
};

i32 AreaFromMiniKitID(i32 minikitId);

// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA_s *CDataList;
// GLOBAL: LEGOBATMAN 0x00aca594
extern AREASAVE_s *Game_AreaSave;
// GLOBAL: LEGOBATMAN 0x00acb830
extern u8 *Game_CharacterSave;
// GLOBAL: LEGOBATMAN 0x00ad0bf4
extern i32 g_unk00ad0bf4;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern Unk00acb82c *g_unk00acb82c;

static inline i32 Unk_InList(i32 id) {
  if (id == -1 || g_unk00ad0bf4 == 0)
    return -1;
  return g_unk00acb82c[id].s1c8;
}

// FUNCTION: LEGOBATMAN 0x006408d0
i32 Collection_Got(i32 id) {
  i32 result;
  i32 area;
  if ((CDataList[id].flags & 0x4000000) &&
      (area = AreaFromMiniKitID(id)) != -1) {
    if (Game_AreaSave == 0 || Game_AreaSave[area].minikit_complete == 0)
      return 0;
    result = 2;
  } else {
    if (Game_CharacterSave != 0 && (Game_CharacterSave[id] & 1) == 0)
      return 0;
    result = 1;
  }
  if (Unk_InList(id) == -1)
    return 0;
  return result;
}

// FUNCTION: LEGOBATMAN 0x006419d0
void InitSnakes(WORLDINFO_s *world) {
  memset(snakebodies, 0, sizeof(snakebodies));
  NuSpecialFind(world->scn140, &snake_hspecials[0], "Snake_bit_1", 1);
  NuSpecialFind(world->scn140, &snake_hspecials[1], "Snake_bit_2", 1);
  NuSpecialFind(world->scn140, &snake_hspecials[2], "Snake_bit_3", 1);
}

i32 edppLoadPage(char *path, i32 a, nugscn_s *scene);
void *InitGameDebris(variptr_u *buffer, variptr_u *buffer_end, i32 count,
                     i32 flags, char **debris_name, i32 page);

struct LightingWorld_s {
  char pad0[0x152c];
  f32 f152c;
  char pad1[0x15f0 - 0x1530];
  void *p15f0;
};

// FUNCTION: LEGOBATMAN 0x00641ad0
void LightingWorldFreeBuf(LightingWorld_s *w) {
  if (w != 0 && w->p15f0 != 0) {
    memset(w->p15f0, 0, 0x110);
    w->p15f0 = 0;
  }
}

struct SnakeBitsView {
  f32 pos[3];
  i32 pad0c;
  i32 ang0;
  i32 ang1;
  char pad18[0x108 - 0x18];
  f32 scale;
  u16 count;
};
extern f32 g_unk00966530;
i32 NuAngAdd(i32 a, i32 b);
void FUN_006921e0(NUMTX *m, i32 *a);
void NuMtxPreScale(NUMTX *m, NUVEC *s);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);

// STUB: LEGOBATMAN 0x00641da0
#define SBP ((SnakeBitsView *)w->p15f0)
void FUN_00641da0(LightingWorld_s *w) {
  if (w != 0 && w->p15f0 != 0) {
    i32 i = 0;
    i32 off = 0;
    for (; i < SBP->count; i++, off += 0x18) {
      w->f152c = SBP->scale;
      i32 ang[2];
      NUMTX m;
      ang[1] = NuAngAdd(*(i32 *)((u8 *)SBP + off + 0x10), 0x8000);
      ang[0] = *(i32 *)((u8 *)SBP + off + 0x14);
      FUN_006921e0(&m, ang);
      if (1.0f != SBP->scale) {
        NUVEC s;
        s.x = s.y = s.z = SBP->scale;
        NuMtxPreScale(&m, &s);
      }
      m.m30 = *(f32 *)((u8 *)SBP + off) + m.m30;
      m.m31 =
          (SBP->scale * g_unk00966530 + *(f32 *)((u8 *)SBP + off + 4)) + m.m31;
      m.m32 = *(f32 *)((u8 *)SBP + off + 8) + m.m32;
      i32 j;
      if (i == SBP->count - 1) {
        j = 2;
      } else {
        j = i % 2;
      }
      if (NuSpecialExistsFn(&snake_hspecials[j])) {
        NuSpecialDrawAt(&snake_hspecials[j], &m);
      }
    }
  }
}
#undef SBP

// FUNCTION: LEGOBATMAN 0x006423a0
void Particles_Load(WORLDINFO_s *world, char **debris_name, i32 count,
                    i32 flags) {
  char path[0x100];

  world->page_pp = -1;
  sprintf(path, "%s.ptl", world->config_file);
  if (NuFileExists(path) != 0) {
    world->page_pp = edppLoadPage(path, 1, world->scn140);
  }

  world->p138 = InitGameDebris(&world->buf104, &world->bufEnd108, count, flags,
                               debris_name, world->page_pp);
}

extern "C" void PlatOnOff(i32 index, i32 enabled);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlayGruntSfx(GameObject_s *object);

// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
  u32 pad0[0x58 / 4];
  nuvec_s pos; // 0x58
  u32 pad64[(0xa0 - 0x64) / 4];
  u32 flags; // 0xa0
  u32 pada4[(0x10c - 0xa4) / 4];
  u16 pad10c;
  i16 platform; // 0x10e
  u32 pad110[(0x120 - 0x110) / 4];
  u16 pad120;
  u16 flags122; // 0x122
};

#define SUPERCARRY_OBJ(o) ((SUPERCARRYOBJ_s *)(o)->techno)

void edppClearPage(i8);

void edppStopPage(i8);

extern i32 DEBPAGE_AREA;

// from saga-pc legoapi/particles.cpp
// FUNCTION: LEGOBATMAN 0x00642460
void Particles_LoadAreaPage(char *path) {
  DEBPAGE_AREA = -1;
  if (NuFileExists(path) != 0) {
    DEBPAGE_AREA = edppLoadPage(path, 1, 0);
  }
}

// from saga-pc legoapi/particles.cpp
// FUNCTION: LEGOBATMAN 0x00642490
void Particles_DumpAreaPage() {
  if (DEBPAGE_AREA != -1) {
    edppStopPage((i8)(DEBPAGE_AREA));
    edppClearPage((i8)(DEBPAGE_AREA));
    DEBPAGE_AREA = -1;
  }
}

extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
extern "C" void DebrisStatusAlwaysOn(i32 *handle);
extern "C" void DebrisStatusAlwaysOff(i32 *handle);
struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct UnkWorldPage {
  char pad0[0x2adc];
  u8 page; // 0x2adc
};

struct UnkWorldPage2 {
  char pad0[0x2adc];
  u8 page;
  char pad1[7];
  i32 startPage;
};
extern i32 g_unk009665ec;
void FUN_005818d0(i32 v);
void SetUnk00a28cd0(i32 v);
extern "C" void edanimStartPage(i32 page);

// FUNCTION: LEGOBATMAN 0x006424c0
void FUN_006424c0(UnkWorldPage2 *w) {
  if (g_unk009665ec != -1) {
    FUN_005818d0(g_unk009665ec);
  }
  if (*(i32 *)&w->page != -1) {
    FUN_005818d0(w->page);
  }
  SetUnk00a28cd0(1);
  if (w->startPage >= 0) {
    edanimStartPage(w->startPage);
  }
}

extern "C" void edanimStopPage(i32 page);
void FUN_005819e0(i32 v);
void DebFreeAllCreatedEffects(void);
extern i32 g_unk009665e8;
extern i32 g_unk009665e4;

// FUNCTION: LEGOBATMAN 0x00642510
void FUN_00642510(UnkWorldPage2 *w) {
  if (w->startPage != -1) {
    edanimStopPage(w->startPage);
  }
  if (*(i32 *)&w->page != -1) {
    FUN_005819e0(w->page);
  }
  if (g_unk009665e8 != -1) {
    FUN_005819e0(g_unk009665e8);
  }
  if (g_unk009665e4 != -1) {
    FUN_005819e0(g_unk009665e4);
  }
  if (g_unk009665ec != -1) {
    FUN_005819e0(g_unk009665ec);
  }
  DebFreeAllCreatedEffects();
}

// FUNCTION: LEGOBATMAN 0x00642590
void Particles_SetDebrisAlwaysOn(char *name, i32 on) {
  i32 handle = LookupDebrisEffectPageOnly(
      name, ((UnkWorldPage *)WorldInfo_CurrentlyActive())->page);
  if (handle != -1) {
    if (on != 0)
      DebrisStatusAlwaysOn(&handle);
    else
      DebrisStatusAlwaysOff(&handle);
  }
}

struct Unk6425e0Cam {
  char pad0[0x110];
  f32 f110, f114, f118;
  u32 v[3];
};
struct Unk6425e0Fx {
  char pad0[8];
  i32 (*effects)[5];
};
struct Unk6425e0P138 {
  char pad0[8];
  i32 *effects;
};
struct Unk6425e0Obj {
  char pad0[0x12c];
  struct {
    char pad0[0x64];
    u32 flags;
  } *p12c;
  char pad1[8];
  Unk6425e0P138 *p138;
};
extern Unk6425e0Cam *GameCam;
extern f32 FRAMETIME;
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x006425e0
void FUN_006425e0(Unk6425e0Obj *o, i32 i) {
  if (o->p12c->flags & 0x4000) {
    f32 t[3];
    ((u32 *)t)[0] = GameCam->v[0];
    ((u32 *)t)[1] = GameCam->v[1];
    ((u32 *)t)[2] = GameCam->v[2];
    t[0] = GameCam->f110 * 2.0 + t[0];
    t[1] = GameCam->f114 * 2.0 + t[1];
    t[2] = GameCam->f118 * 2.0 + t[2];
    AddVariableShotDebrisEffectTimed1(o->p138->effects[i * 5], t, 0x3c,
                                      FRAMETIME, 0, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006445b0
void SuperCarry_PickUpBlowUp(GameObject_s *obj) {
  SUPERCARRY_OBJ(obj)->flags122 |= 1;
  SUPERCARRY_OBJ(obj)->flags |= 0x20000000;
  *(u32 *)((u8 *)obj + 0x9e4) &= ~0x20000000;
  SUPERCARRY_OBJ(obj)->flags &= ~0x800000;
  SUPERCARRY_OBJ(obj)->flags &= ~0x4000;
  PlatOnOff(SUPERCARRY_OBJ(obj)->platform, 0);
  NewBuzzFrames(obj->p112c->pad0, 1, 0);
  GameAudio_PlaySfx(0x92, &SUPERCARRY_OBJ(obj)->pos, 0, 0);
  PlayGruntSfx(obj);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_lighting_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_00641850(f32 a) { return NuASin(a); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_0063db80(f32 *v) { NuVec4NormInline(v, v + 4); }

struct Unk644650Gizmo {
  char pad0[0xa0];
  u32 f_a0;
};
struct Unk644650Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x9bc - 0x200];
  Unk644650Gizmo *gizmo;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
};
extern i32 LEGOCONTEXT_SUPERCARRY;
extern i32 g_unk00ab3988;
extern void GizmoBlowup_SetVisibility(Unk644650Gizmo *blowup, i32 visible);

// FUNCTION: LEGOBATMAN 0x00644650
void FUN_00644650(void) {
  if (LEGOCONTEXT_SUPERCARRY != -1) {
    for (i32 i = 0; i < g_unk00ab3988; i++) {
      Unk644650Player *p = (Unk644650Player *)Player[i];
      if (p != 0 && (p->flags & 1) != 0 && (p->flags & 0x1000) != 0 &&
          p->b9db == LEGOCONTEXT_SUPERCARRY) {
        if (p->gizmo != 0) {
          p->gizmo->f_a0 &= ~0x20000000;
          p->gizmo->f_a0 &= ~0x40000000;
          p->gizmo->f_a0 |= 0x800000;
          GizmoBlowup_SetVisibility(p->gizmo, 1);
        }
        p->b9db = -1;
      }
    }
  }
}

struct SCSlot {
  u8 used;
  u8 b1;
  u8 pad2[2];
  f32 f4;
  void *p[2];
  void *blowup;
  char pad14[0xc];
};
extern SCSlot g_unk00ad1080[1];
extern i16 g_unk0096197c;
extern u16 g_unk00961980;
extern i32 g_unk00966720;
extern "C" f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
i32 NuAtan2D(f32 dx, f32 dy);
void NuMtxRotateY(numtx_s *m, i32 a);
i32 FUN_005f5350(GameObject_s *obj, void *blowup, i32 a);
SCSlot *FUN_00642ac0(void *blowup);
u16 FUN_00642c00(GameObject_s *obj, void *a, i32 angle, void *b, void *c,
                 void *d, f32 *e);

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

// STUB: LEGOBATMAN 0x00644700
void SuperCarry_Start(GameObject_s *obj, void *blowup, i32 immediate) {
  f32 f = 0.0f;
  SCSlot *s = 0;
  i32 idx = -1;
  i32 angle;
  if ((OF(OF(OF(obj, void *, 0x54), void *, 0x24), u32, 0x148) & 0x80000000) &&
      (OF(blowup, u8, 0xa8) & 4))
    return;
  OF(obj, u32, 0x9e4) &= 0xdfffffff;
  void *other = Player[0];
  if (other == obj)
    other = Player[1];
  if (!(OF(blowup, u8, 0xa8) & 2) && other &&
      OF(other, i8, 0x9db) == LEGOCONTEXT_SUPERCARRY &&
      OF(other, void *, 0x9bc) == blowup)
    return;
  if (FUN_005f5350(obj, blowup, 0))
    return;
  if (OF(blowup, u8, 0xa8) & 2) {
    s = FUN_00642ac0(blowup);
    if (s) {
      if (s->p[0]) {
        if (s->p[1])
          return;
      }
      idx = (s->p[0] == 0);
      if (idx != -1) {
        angle = OF(s->p[idx], u16, 0x9ca);
        goto have_angle;
      }
    } else {
      i32 i = 0;
      SCSlot *e = g_unk00ad1080;
      while (e->used) {
        e++;
        i++;
        if (!(e < g_unk00ad1080 + 1))
          return;
      }
      s = &g_unk00ad1080[i];
      if (s == 0)
        return;
      s->used = 1;
      s->p[0] = obj;
      s->blowup = blowup;
    }
  }
  angle = (u16)NuAtan2D(OF(blowup, f32, 0x20), OF(blowup, f32, 0x28));
have_angle:
  if (g_unk00966720) {
    u16 r = FUN_00642c00(obj, (char *)OF(blowup, void *, 0xb0) + 0x30, angle,
                         (char *)obj + 0x94c, (char *)obj + 0x958,
                         (char *)obj + 0x9ca, &f);
    if (idx == -1) {
      OF(obj, u16, 0x5a) = r - OF(obj, u16, 0x9ca);
    } else {
      OF(obj, u16, 0x5a) = -OF(s->p[idx], u16, 0x5a);
      OF(obj, u16, 0x9ca) = -OF(s->p[idx], u16, 0x9ca);
    }
  } else {
    NuMtxRotateY((numtx_s *)blowup, 0x8000 - OF(obj, u16, 0x5a));
    OF(obj, u32, 0x94c) = OF(blowup, u32, 0);
    OF(obj, u32, 0x950) = OF(blowup, u32, 4);
    OF(obj, u32, 0x954) = OF(blowup, u32, 8);
    OF(obj, u32, 0x958) = OF(blowup, u32, 0x10);
    OF(obj, u32, 0x95c) = OF(blowup, u32, 0x14);
    OF(obj, u32, 0x960) = OF(blowup, u32, 0x18);
    OF(obj, u32, 0x964) = OF(blowup, u32, 0x20);
    OF(obj, u32, 0x968) = OF(blowup, u32, 0x24);
    OF(obj, u32, 0x96c) = OF(blowup, u32, 0x28);
  }
  if (s) {
    if (idx != -1) {
      s->p[idx == 0] = obj;
      s->b1 = 1;
    } else {
      s->f4 = f;
    }
  }
  OF(obj, u32, 0x9e4) &= 0xffbfffbf;
  OF(obj, void *, 0x9bc) = blowup;
  OF(obj, u8, 0x9db) = (u8)LEGOCONTEXT_SUPERCARRY;
  OF(obj, u32, 0x9a8) = 0;
  OF(obj, u8, 0x9df) = 0;
  OF(blowup, u32, 0xa0) &= 0xefffffff;
  f32 *pos = (f32 *)((char *)OF(obj, void *, 0x9bc) + 0x58);
  if (immediate == 0 && g_unk0096197c != -1 &&
      OF(OF(obj, void *, 0x50), void **, 0xc)[g_unk0096197c] != 0) {
    OF(obj, u8, 0x9d9) = 0;
    OF(obj, i16, 0x9d0) = g_unk0096197c;
    f32 d = AnimDuration(OF(obj, i16, 0x15b0), g_unk0096197c, 0.0f, 0.0f, 1);
    OF(obj, f32, 0x98c) = d;
    if (d <= 0.0f)
      OF(obj, f32, 0x98c) = 0.5f;
    OF(obj, u16, 0x5a) =
        NuAtan2D(pos[0] - OF(obj, f32, 0x80), pos[2] - OF(obj, f32, 0x88));
  } else {
    OF(obj, u8, 0x9d9) = 2;
    OF(obj, f32, 0x98c) = 0.0f;
    OF(obj, u16, 0x9d0) = g_unk00961980;
    if (immediate == 0) {
      if (!(OF(blowup, u8, 0xa8) & 2) || idx != -1)
        SuperCarry_PickUpBlowUp(obj);
    }
  }
  void *p24 = OF(OF(obj, void *, 0x54), void *, 0x24);
  if (OF(p24, u32, 0x13c) & 0x100)
    OF(obj, f32, 0x988) = OF(p24, f32, 0x108);
  else
    OF(obj, f32, 0x988) = 0.5f;
}
