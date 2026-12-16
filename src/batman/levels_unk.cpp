// batman/, per-level files unknown: small level Init/Reset functions.

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct TRENCHRUN_s {
  GameObject_s *objects[3];
  NUVEC position;
  u8 reserved_0x18[8];
};

// GLOBAL: LEGOBATMAN 0x009ceacc
TRENCHRUN_s trenchrun;

struct NuDynamicLight {
  static void destroy(NuDynamicLight *light);
};
// GLOBAL: LEGOBATMAN 0x009cecf4
extern NuDynamicLight *g_unk_009cecf4;

struct GIZAIMESSAGE_s;
extern GIZAIMESSAGE_s *g_unk009ca264;
struct Unk00503f10View {
  char pad0[0x28];
  f32 value;
};

struct Unk503870Entry {
  u8 flag;
  u8 pad[7];
};
extern Unk503870Entry g_unk009ce874[];
extern i32 g_unk009ce9ec;
extern i32 g_unk009cea00;
extern u16 g_unk0093644c;
void FUN_004e07b0(u16 *a, NUVEC *b, f32 *c, i32 n, i32 d, i32 e);

// STUB: LEGOBATMAN 0x00503870
void FUN_00503870(void) {
  f32 a[10];
  u16 b[10];
  NUVEC c;
  i32 i;
  i32 n;
  i32 count;

  n = g_unk009ce9ec;
  if (n != 0) {
    count = 0;
    g_unk009cea00 = 0;
    if (n > 0) {
      for (i = 0; i < n; i++) {
        a[i] = 1.0f;
      }
      for (i = 0; i < n; i++) {
        b[i] = g_unk0093644c;
      }
      for (i = 0; i < n; i++) {
        if (g_unk009ce874[i].flag == 0) {
          count++;
        }
      }
      g_unk009cea00 = count;
    }
    FUN_004e07b0(b, &c, a, count, 0, 0);
  }
}

struct PlayerView_0060cfb0;
extern PlayerView_0060cfb0 *Player[];
extern GIZMOBLOWUP_s *g_unk009ca23c;
extern u16 g_unk00936540;
extern u32 g_unk0095f72c;
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b,
                      i32 c);
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00503d50
void FUN_00503d50(void) {
  for (char **pp = (char **)Player; (i32)pp < (i32)((char **)Player + 2);
       pp++) {
    if (*pp != NULL && *(u8 *)(*pp + 0x257) == 0 &&
        (*(u32 *)(*pp + 0x1fc) & 0x1000) &&
        *(u16 *)(*pp + 0x15b0) == g_unk00936540 &&
        (*(u32 *)(*(char **)(*pp + 0x112c) + 4) & g_unk0095f72c)) {
      for (i32 i = 0; i < 8; i++) {
        if ((&g_unk009ca23c)[i] != NULL) {
          f32 dist;
          nuvec_s dir;
          nuvec_s d;
          dist = NuVecDist((nuvec_s *)((char *)(&g_unk009ca23c)[i] + 0x58),
                           (nuvec_s *)(*pp + 0x80), &d);
          dir.x = NuSinApprox(*(u16 *)(*pp + 0x5a));
          dir.z = NuSinApprox(*(u16 *)(*pp + 0x5a) + 0x4000);
          dir.y = 0.0f;
          if (dist < *(f32 *)((char *)(&g_unk009ca23c)[i] + 0xb4) + 0.1f &&
              NuVecDot(&dir, &d) > 0.0f) {
            GizmoBlowupBlowup((&g_unk009ca23c)[i], 3, -1, 10, 0, 0);
            break;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00503f10
i32 FUN_00503f10(void) {
  Unk00503f10View *m = (Unk00503f10View *)g_unk009ca264;
  if (m != NULL && m->value == 1.0f) {
    return 1;
  }
  return 0;
}

struct Unk504740V3 {
  f32 x, y, z;
};
struct Unk504740Obj {
  char pad0[0x3c8];
  u8 idx;
};
struct Unk504740Part {
  char pad0[0x30];
  Unk504740V3 pos;
  char pad3c[0xd4 - 0x3c];
  Unk504740Obj *obj;
};
struct Unk504740Loc {
  char pad0[0x10];
  Unk504740V3 pos;
};
AILOCATOR_s *GetPlantLocator(char *name);
void GameCam_HitJudder(void);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void PlaySfx(char *name, nuvec_s *position);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);

struct FactoryObsInfo {
  char pad0[0xa];
  u8 flag;
};
struct FactoryObs {
  char pad0[0x34];
  FactoryObsInfo *info;
  char pad38[0xc8 - 0x38];
  u32 flags;
};
FactoryObs *GizObstacle_FindByName(GIZOBSTACLESYS_s *sys, char *name);
void *AIAntinodeCreateSingleFrame(NUVEC *position, f32 radius);
// GLOBAL: LEGOBATMAN 0x009ca128
static FactoryObs *g_fa0;
// GLOBAL: LEGOBATMAN 0x009ca12c
static FactoryObs *g_fa1;
// GLOBAL: LEGOBATMAN 0x009ca130
static FactoryObs *g_fa2;
// GLOBAL: LEGOBATMAN 0x009ca134
static FactoryObs *g_fa3;

#define FACT_ACT(o) ((o) && ((o)->flags & 1) && ((o)->flags & 2))

// FUNCTION: LEGOBATMAN 0x00503f40
void Factory_A_Update(WORLDINFO_s *world) {
  if (g_fa0 == 0) {
    g_fa0 = GizObstacle_FindByName(world->giz_obstacle_sys, "obstavle8");
  }
  if (g_fa1 == 0) {
    g_fa1 = GizObstacle_FindByName(world->giz_obstacle_sys, "G_Icecream");
  }
  if (g_fa2 == 0) {
    g_fa2 = GizObstacle_FindByName(world->giz_obstacle_sys, "DomeB");
  }
  if (g_fa3 == 0) {
    g_fa3 = GizObstacle_FindByName(world->giz_obstacle_sys, "obstGFloor");
  }
  if ((FACT_ACT(g_fa0) && (g_fa0->info->flag & 1)) ||
      (FACT_ACT(g_fa1) && (g_fa1->info->flag & 1)) ||
      (FACT_ACT(g_fa2) && (g_fa2->info->flag & 1)) ||
      (FACT_ACT(g_fa3) && (g_fa3->info->flag & 1))) {
    NUVEC pos;
    pos.x = -3.28f;
    pos.y = -3.5f;
    pos.z = -0.95f;
    AIAntinodeCreateSingleFrame(&pos, 1.01f);
  }
}

// STUB: LEGOBATMAN 0x00504740
void PartImpact_Seed(Unk504740Part *part) {
  Unk504740Obj *o = part->obj;
  char *base = (char *)WorldInfo_CurrentlyActive()->aiSys2bf8;
  char *e = *(char **)(base + 0x224) + o->idx * 0xa8;
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
  Unk504740V3 *pp = &part->pos;
  PlaySfx("GreenManGrow", (nuvec_s *)pp);
  Unk504740Loc *loc = (Unk504740Loc *)GetPlantLocator(e);
  Unk504740V3 p;
  p.x = pp->x;
  p.y = pp->y + 0.5;
  p.z = pp->z;
  f32 h = GameShadow(0, (nuvec_s *)&p, 2.0f, 0);
  if (h != 1000000000.0) {
    loc->pos = p;
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)&p);
  }
}

struct Unk504850Spec {
  char pad0[8];
  u8 count;
  char pad9[0x24 - 9];
  char *items;
};
struct Unk504850Giz {
  char pad0[0x10];
  Unk504850Spec *spec;
};
struct Unk504850Msg {
  char pad0[0x28];
  f32 value;
};
struct GIZBUILDIT;
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
struct Unk00503f10View;
extern Unk00503f10View *g_unk009ca268;
extern Unk504850Giz *g_unk009c9fc0;
extern Unk504850Giz *g_unk009c9fc4;
extern Unk504850Giz *g_unk009c9fc8;
void GizBuildit_SetVisibility(GIZBUILDIT *buildit, i32 visible);
extern const f32 k504850Two;
#define UNK504850_SHOW(G)                                                      \
  if (!(k504850Two <= ((Unk504850Msg *)g_unk009ca268)->value)) {               \
    i32 i;                                                                     \
    for (i = 0; i < (G)->spec->count; i++) {                                   \
      NuSpecialSetVisibility((G)->spec->items + i * 0x28 + 4, 1);              \
    }                                                                          \
  } else {                                                                     \
    GizBuildit_SetVisibility((GIZBUILDIT *)(G), 1);                            \
  }

// STUB: LEGOBATMAN 0x00504850
void PartKill_BlackSeed(void *part, i32 a2) {
  PlaySfx("Inflate_Short", (nuvec_s *)((char *)part + 0x30));
  if (((Unk504850Msg *)g_unk009ca264)->value == 0.0f) {
    UNK504850_SHOW(g_unk009c9fc0)
  } else if (((Unk504850Msg *)g_unk009ca264)->value == 1.0f) {
    UNK504850_SHOW(g_unk009c9fc4)
  } else {
    UNK504850_SHOW(g_unk009c9fc8)
  }
}

// FUNCTION: LEGOBATMAN 0x00509140
void Unk_DestroyLight_00509140(void *) {
  if (g_unk_009cecf4 != NULL) {
    NuDynamicLight::destroy(g_unk_009cecf4);
  }
}

struct Unk509160State {
  char pad0[0x50];
  f32 f50;
  char pad54[0xc];
  u16 h60;
  u16 h62;
  char pad64[0xc];
};
extern Unk509160State g_unk009cec88;
struct Unk509160Light {
  i32 mode;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[0x29];
  f32 f30;
  f32 f34;
  char pad38[0x10];
  NUVEC pos;
};
struct Unk5103a0Obj;
Unk5103a0Obj *FUN_0072afd0(void);
extern Unk509160Light *g_unk009cecf4_light;

// FUNCTION: LEGOBATMAN 0x00509160
void FUN_00509160(void) {
  NUVEC v;
  memset(&g_unk009cec88, 0, 0x70);
  g_unk009cec88.f50 = 10.0f;
  g_unk009cec88.h62 |= 3;
  g_unk009cec88.h60 = 0xc000;
  if (g_unk_009cecf4 != NULL) {
    NuDynamicLight::destroy(g_unk_009cecf4);
  }
  v.x = 0.0f;
  v.y = 0.0f;
  v.z = 2.0f;
  g_unk009cecf4_light = (Unk509160Light *)FUN_0072afd0();
  g_unk009cecf4_light->b5 = 1;
  g_unk009cecf4_light->b6 = 0;
  g_unk009cecf4_light->mode = 1;
  NUVEC *p = &g_unk009cecf4_light->pos;
  *p = v;
  Unk509160Light *l = g_unk009cecf4_light;
  l->f30 = 1.0f;
  l->f34 = 1.5f;
}

struct Fun509410Part {
  char pad0[0x30];
  f32 x, y, z;
  char pad1[0x44];
  f32 f80, f84, f88;
  char pad2[0x74];
  f32 f100, f104;
  char pad3[0x40];
  u32 flags148;
  char pad4[0xca];
  u8 b216;
};
struct Fun509410Cam {
  char pad0[0x60];
  f32 f60;
};
struct Fun509410Entry {
  char pad0[0x44];
  u8 flags;
  char pad1[0xb];
};
struct Fun509410World {
  char pad0[0x47a0];
  Fun509410Entry *entries;
  u32 count;
};
extern i32 g_unk009cec98;
extern Fun509410Cam *g_unk009cec9c;
i32 FUN_005e54c0(void *a, void *b, f32 *out, i32 force);
void KillPart(void *part, i32 reason);

// STUB: LEGOBATMAN 0x00509410
void FUN_00509410(Fun509410Part *p) {
  if (p == NULL) {
    return;
  }
  if (p->b216 != 0) {
    struct __declspec(align(16)) V3 {
      f32 x, y, z;
    } v;
    struct W3 {
      f32 a, b, c;
    };
    *(W3 *)&v = *(W3 *)&p->x;
    v.y = v.y + 1.0;
    f32 *d = (f32 *)((char *)g_unk_009cecf4 + 0x10);
    d[0] = v.x;
    d[1] = v.y;
    d[2] = v.z;
    d[3] = 1.0f;
  }
  if (g_unk009cec98 == 0) {
    return;
  }
  Fun509410World *w = (Fun509410World *)WorldInfo_CurrentlyActive();
  if (w == NULL) {
    return;
  }
  Fun509410Entry *e = w->entries;
  if (e == NULL) {
    return;
  }
  for (u32 i = 0; i < w->count; i++, e++) {
    if (e->flags & 2) {
      if (FUN_005e54c0(p, e, 0, 1)) {
        if (e->flags & 1) {
          if (p->f100 < p->f104 - 0.4) {
            p->f80 = 0.0f;
            p->f88 = 0.0f;
            p->flags148 &= ~2u;
            if (p->y < g_unk009cec9c->f60 + 0.2) {
              p->f84 = 1.0f;
              if (p->b216 == 0) {
                g_unk009cec98 = 2;
              }
            } else {
              p->f84 = 0.1f;
              if (p->b216 == 0) {
                if (p->y > g_unk009cec9c->f60 + 0.2) {
                  KillPart(p, 0);
                }
              }
            }
          }
        } else {
          p->f84 = -1.5f;
        }
      }
    }
  }
}

// from saga legoapi/world/levels/episodeIV.cpp
// FUNCTION: LEGOBATMAN 0x0050a340
void DeathStarBattleDReset(WORLDINFO_s *) {
  memset(&trenchrun, 0, sizeof(trenchrun));
}

extern void *g_unk00acb71c;
extern u8 g_unk009f7808[4];

// FUNCTION: LEGOBATMAN 0x0050a880
extern i32 spinner_gizmotype_id;
extern u8 g_unk009cec7c;
extern GIZMO_s *g_unk009ca180;
void Spinner2_Init(WORLDINFO_s *wi) {
  g_unk009ca180 =
      GizmoFindByName(wi->gizmoSys2b0c, spinner_gizmotype_id, "spinner2");
  g_unk009cec7c = 1;
}

// FUNCTION: LEGOBATMAN 0x0050a920
void FUN_0050a920(void) {
  if (g_unk00acb71c != NULL) {
    g_unk009f7808[0] = 0;
    g_unk009f7808[1] = 0;
    g_unk009f7808[2] = 0;
    g_unk009f7808[3] = 0;
  }
}

struct View_00510220 {
  char pad0[0x28];
  f32 f28;
};
extern View_00510220 *g_unk009cef58;
extern const char *g_unk009cef4c;

struct Unk0050b6a0Obj {
  char pad0[4];
  u8 f4;
  char pad5[0x1b];
  f32 v[4];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
};
// GLOBAL: LEGOBATMAN 0x009cec68
extern Unk0050b6a0Obj *g_unk009cec68;
// GLOBAL: LEGOBATMAN 0x009cec6c
extern Unk0050b6a0Obj *g_unk009cec6c;
// GLOBAL: LEGOBATMAN 0x00945620
extern f32 g_unk00945620;
// GLOBAL: LEGOBATMAN 0x00945624
extern f32 g_unk00945624;
// GLOBAL: LEGOBATMAN 0x00945628
extern f32 g_unk00945628;
static i32 NuASin(f32 sin);

static inline void Unk0050b6a0Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009370a0;
extern f32 g_unk0085158c;
extern double g_unk00851558;
void FUN_004013ca(void *a, void *b, i32 c);
u8 *FUN_00402496(void *a, i32 b, f32 c);
void *GizmoGetPos(void *gizmo_sys, void *gizmo);
f32 NuVecXZDist(void *a, void *b, void *d);
void GizObstacle_PlayForwards(void *obstacle);
extern void **g_unk009cec60;

// FUNCTION: LEGOBATMAN 0x0050b410
void FUN_0050b410(u8 *obj) {
  if (obj != NULL) {
    if (*(u8 **)(obj + 0xd4) != NULL) {
      FUN_004013ca(*(u8 **)(obj + 0xd4), obj + 0x30, 1);
    }
    u8 *p = *(u8 **)(obj + 0xd4);
    i32 id = 0x227;
    if (p != NULL && (p[0x1fc] & 0x80) && Cheat_IsOn(&g_unk009370a0)) {
      id = 0x1227;
    }
    u8 *r = FUN_00402496(obj + 0x30, id, g_unk0085158c);
    if (r != NULL) {
      u8 *q = *(u8 **)(obj + 0xd4);
      if (q != NULL) {
        u8 c = q[0x24c];
        if (c == 0 || c == 1) {
          r[0x33] = c;
        }
      }
    }
    struct {
      f32 x, y, z;
    } tmp;
    void *pos =
        GizmoGetPos(*(void **)((char *)WorldInfo_CurrentlyActive() + 0x2b0c),
                    g_unk009cec60);
    if (NuVecXZDist(pos, obj + 0x30, &tmp) < g_unk00851558) {
      GizObstacle_PlayForwards(*g_unk009cec60);
    }
  }
}

extern "C" void NuMtxSetIdentity(numtx_s *m);
extern "C" void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
struct Unk50b530Part {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc[2];
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void (*impact_fn)(PART_s *);
  void (*collide)(PART_s *);
  void (*kill_fn)(PART_s *);
  u32 pad48[2];
  u32 pad50;
  u32 pad54[(0x9c - 0x54) / 4];
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8[(0xd4 - 0xb8) / 4];
  u8 flicker;
  u8 padd5;
  u16 padd6;
};
extern Unk50b530Part Default_ADDPART;
extern nuvec_s g_unk009cec1c;
extern nuhspecial_s g_unk009cec54;
extern f32 FRAMETIME;
extern const f64 g_unk008522a0;
extern const f64 g_unk008513c0;
extern f32 g_unk008514d0;
extern f32 g_unk00851b50;
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
PART_s *AddPart(Unk50b530Part *part);
void FUN_005f7bb0(PART_s *part);
void FUN_005f8a10(PART_s *part);
void FUN_004024aa(PART_s *part);

// STUB: LEGOBATMAN 0x0050b530
void FUN_0050b530(void) {
  nuvec_s vel;
  Unk50b530Part params = Default_ADDPART;
  nuvec_s centre;
  numtx_s matrix;
  NuMtxSetIdentity(&matrix);
  NuMtxSetTranslation(&matrix, &g_unk009cec1c);
  matrix.m31 = matrix.m31 + g_unk008522a0;
  params.matrix = &matrix;
  vel.y = 0.0f;
  vel.y = g_unk008514d0;
  vel.x = 0.0f;
  vel.z = 0.0f;
  params.velocity = &vel;
  NuSpecialGetRadius(&g_unk009cec54, &centre, &params.start_radius);
  params.end_radius = params.start_radius;
  params.special = &g_unk009cec54;
  params.padc[0] = 0;
  params.start_radius = params.start_radius * g_unk008513c0;
  params.padc[1] = 0;
  params.gravity = g_unk008514d0;
  params.flicker = 1;
  params.pad50 = 0;
  params.time_step = FRAMETIME;
  params.flags = 0x8800393;
  params.fade_time = g_unk00851b50;
  params.flicker = 1;
  params.impact_fn = FUN_005f7bb0;
  params.collide = FUN_005f8a10;
  params.kill_fn = FUN_004024aa;
  AddPart(&params);
}

// STUB: LEGOBATMAN 0x0050b6a0
void Unk_0050b6a0() {
  Unk0050b6a0Set(g_unk009cec68->v, 0.0f, 0.00001f, 0.99999f, 1.0f);
  g_unk009cec68->f4 = 1;
  Unk0050b6a0Obj *o = g_unk009cec68;
  o->f38 = (f32)(i16)(0x4000 - NuASin(g_unk00945628)) * 0.0054931640625;
  o->f40 = 1.0f;
  g_unk009cec68->f30 = g_unk00945620;
  g_unk009cec68->f34 = g_unk00945624;
  Unk0050b6a0Set(g_unk009cec6c->v, 0.0f, 0.00001f, 0.99999f, 1.0f);
  g_unk009cec6c->f4 = 1;
  o = g_unk009cec6c;
  o->f38 = (f32)(i16)(0x4000 - NuASin(g_unk00945628)) * 0.0054931640625;
  o->f40 = 1.0f;
  g_unk009cec6c->f30 = g_unk00945620;
  g_unk009cec6c->f34 = g_unk00945624;
}

// FUNCTION: LEGOBATMAN 0x00510220
void FUN_00510220() {
  View_00510220 *p = g_unk009cef58;
  if (p != NULL) {
    if (p->f28 == 1.0f) {
      g_unk009cef4c = "1/3";
    }
    if (p->f28 == 2.0f) {
      g_unk009cef4c = "2/3";
    }
    if (p->f28 == 3.0f) {
      g_unk009cef4c = "3/3";
    }
  }
}

struct Unk5103a0Obj {
  i32 i0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  char pad20[0x10];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  i32 v48[3];
};
extern Unk5103a0Obj *g_unk009cefb8;
extern f32 g_unk00945728, g_unk0094572c, g_unk00945730, g_unk00945734;
extern f32 g_unk00945738, g_unk0094573c;
extern i32 g_unk0094574c, g_unk00945750, g_unk00945754;
Unk5103a0Obj *FUN_0072afd0(void);
i32 FUN_0050be00(f32 sin);

// STUB: LEGOBATMAN 0x005103a0
void FUN_005103a0(void) {
  g_unk009cefb8 = 0;
  g_unk009cefb8 = FUN_0072afd0();
  g_unk009cefb8->b5 = 1;
  g_unk009cefb8->b6 = 0;
  g_unk009cefb8->i0 = 2;
  f32 y = g_unk00945738;
  f32 z = g_unk0094573c;
  f32 *v = g_unk009cefb8->v10;
  v[0] = g_unk00945734;
  v[1] = y;
  v[2] = z;
  v[3] = 1.0f;
  i32 *w = g_unk009cefb8->v48;
  w[0] = g_unk0094574c;
  w[1] = g_unk00945750;
  w[2] = g_unk00945754;
  Unk5103a0Obj *o = g_unk009cefb8;
  i16 a = 0x4000 - FUN_0050be00(g_unk00945730);
  o->f38 = (f32)a * 0.0054931640625;
  o->f40 = 1.0f;
  g_unk009cefb8->f30 = g_unk00945728;
  g_unk009cefb8->f34 = g_unk0094572c;
}

struct Unk510930Obj {
  char pad0[0xa0];
  u8 flags : 1;
};
extern Unk00503f10View *g_unk009ca268;
extern Unk510930Obj *g_unk009ced94;
extern Unk510930Obj *g_unk009cefc4;
extern Unk510930Obj *g_unk009cedf0;
extern char g_unk009ca300[];

// STUB: LEGOBATMAN 0x00510930
void FUN_00510930(void) {
  u8 flags[3];
  u16 vols[3];
  vols[0] = 0xffff;
  vols[1] = 0xffff;
  vols[2] = 0xffff;
  flags[0] = 0;
  flags[1] = 0;
  flags[2] = 0;
  if (g_unk009ca268 != NULL && g_unk009ca268->value > 0.0f) {
    if (g_unk009ced94 != NULL && g_unk009ced94->flags) {
      flags[0] = g_unk009ced94->flags;
    }
    if (g_unk009cefc4 != NULL && g_unk009cefc4->flags) {
      flags[1] = g_unk009cefc4->flags;
    }
    if (g_unk009cedf0 != NULL && g_unk009cedf0->flags) {
      flags[2] = g_unk009cedf0->flags;
    }
    FUN_004e07b0(vols, (NUVEC *)flags, NULL, 3, (i32)g_unk009ca300, 0);
  }
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00512780
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00512800
static void NuMtxSetTransInline(f32 *m, f32 *v);

// GLOBAL: LEGOBATMAN 0x009ca23c
GIZMOBLOWUP_s *g_unk009ca23c;
// GLOBAL: LEGOBATMAN 0x009ca264
GIZAIMESSAGE_s *g_unk009ca264;
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x009ce9f0
AILOCATOR_s *g_unk009ce9f0[4];
// GLOBAL: LEGOBATMAN 0x009ce960
extern nuhspecial_s g_unk009ce960;
// GLOBAL: LEGOBATMAN 0x009ce994
extern nuhspecial_s g_unk009ce994;
// GLOBAL: LEGOBATMAN 0x009ce7a4
extern nuhspecial_s g_unk009ce7a4;
// GLOBAL: LEGOBATMAN 0x009ce8c4
extern nuhspecial_s g_unk009ce8c4;
// GLOBAL: LEGOBATMAN 0x009ca180
GIZMO_s *g_unk009ca180;
// GLOBAL: LEGOBATMAN 0x0095fb5c
extern i32 g_unk0095fb5c;

void Unk005f8b20(void *p);
void Unk005f8b10(void *p);
extern u8 g_unk009623b4;
extern u8 g_unk00aca1f8;

// WORLDINFO +0x5220: 0x2c-byte records.
struct AABRESETITEM_s {
  u8 pad0[0x17];
  u8 kind;  // 0x17
  u8 flags; // 0x18
  u8 pad19[0x24 - 0x19];
  u8 active; // 0x24
  u8 pad25[0x2c - 0x25];
};

struct AABRESETLIST_s {
  AABRESETITEM_s *items; // 0x00
  u32 pad4;
  i32 count; // 0x08
};

// GLOBAL: LEGOBATMAN 0x009ce74c
extern u8 g_unk009ce74c;
// GLOBAL: LEGOBATMAN 0x009ce74d
extern u8 g_unk009ce74d;
// GLOBAL: LEGOBATMAN 0x009ce74e
extern u8 g_unk009ce74e;
// GLOBAL: LEGOBATMAN 0x009ce74f
extern u8 g_unk009ce74f;
// GLOBAL: LEGOBATMAN 0x009ce780
extern u8 g_unk009ce780;
// GLOBAL: LEGOBATMAN 0x009ce760
extern i32 g_aabGhostCount;
// GLOBAL: LEGOBATMAN 0x009ce764
extern void *g_aabGhosts[7];

extern "C" int NuSPrintf(char *buf, char *fmt, ...);
void *Unk0044c930(AISYS_s *sys, char *name);

#define AAB_LIST(w) (*(AABRESETLIST_s **)((u8 *)(w) + 0x5220))

// STUB: LEGOBATMAN 0x005013a0
// close: item/temp registers swapped eax-ecx in the reset loop, 3 tries
void ArkhamAsylum_B_Reset(WORLDINFO_s *world) {
  char name[12];
  AABRESETITEM_s *item = AAB_LIST(world)->items;
  g_unk009ce74f = 0;
  g_unk009ce74c = 0;
  g_unk009ce74e = 0;
  g_unk009ce74d = 0;
  g_unk009ce780 = 0;
  for (i32 i = 0; item != NULL && i < AAB_LIST(world)->count; i++, item++) {
    if ((item->flags & 8) == 0 && (u8)(item->kind - 1) <= 2)
      item->active = 0;
  }
  g_aabGhostCount = 0;
  for (i32 i = 0; i < 7; i++) {
    NuSPrintf(name, "GHOST%d", i + 1);
    g_aabGhosts[i] = Unk0044c930(world->aiSys2bf8, name);
    if (g_aabGhosts[i] == NULL)
      break;
    g_aabGhostCount++;
  }
}

// FUNCTION: LEGOBATMAN 0x005088e0
void NastySewersC_Init(WORLDINFO_s *wi) {
  g_unk009ca23c = GizmoBlowUp_FindByName(wi, "sonar_mirror1");
}

// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 g_unk00967aec; // gizmo type of the tread elec bits
// GLOBAL: LEGOBATMAN 0x009cec2c
extern nuhspecial_s g_unk009cec2c;
// GLOBAL: LEGOBATMAN 0x009cec38
extern nuhspecial_s g_unk009cec38;
// GLOBAL: LEGOBATMAN 0x009cec64
extern u8 *g_unk009cec64;

i32 Unk005bc700(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a3, i32 a4);
void Unk0050b6a0();
void Unk0050b7f0(WORLDINFO_s *world);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

// FUNCTION: LEGOBATMAN 0x0050bb30
void EvilArctic_C_Update(WORLDINFO_s *world) {
  GIZMO_s *tread1 =
      GizmoFindByName(world->gizmoSys2b0c, g_unk00967aec, "qaz_tread1_elecbit");
  GIZMO_s *tread2 =
      GizmoFindByName(world->gizmoSys2b0c, g_unk00967aec, "qaz_tread2_elecbit");
  GizmoFindByName(world->gizmoSys2b0c, g_unk00967aec, "qaz_tread3_elecbit");
  GizmoFindByName(world->gizmoSys2b0c, g_unk00967aec, "qaz_tread4_elecbit");
  Unk0050b6a0();
  if (Unk005bc700(world->gizmoSys2b0c, tread1, 0, 0) &&
      Unk005bc700(world->gizmoSys2b0c, tread2, 0, 0)) {
    g_unk009cec64[4] = 1;
    Unk0050b7f0(world);
    return;
  }
  NuSpecialSetVisibility(&g_unk009cec2c, 0);
  NuSpecialSetVisibility(&g_unk009cec38, 0);
  g_unk009cec64[4] = 0;
}

// FUNCTION: LEGOBATMAN 0x005101b0
void Fairground_C_Reset(WORLDINFO_s *wi) {
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "BossFightPhase", 0);
}

// STUB: LEGOBATMAN 0x005026f0
// original defers one add esp,0x40 across the first six calls; ordering of the
// stores differs
void FortBloxHero_B_Init(WORLDINFO_s *wi) {
  g_unk009ce9f0[0] = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_1");
  g_unk009ce9f0[1] = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_2");
  g_unk009ce9f0[2] = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_3");
  g_unk009ce9f0[3] = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_4");
  NuSpecialFind(wi->scn140, &g_unk009ce960, "Coils_Lane1", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce994, "Coils_Lane2", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce7a4, "Coils_Lane3", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce8c4, "Coils_Lane4", 0);
  g_unk009ca264 = CheckGizAIMessage(gizaimessagesys, "InLaserRoom", 0);
}

// STUB: LEGOBATMAN 0x00502b60
// same stack-cleanup grouping difference as FortBloxHero_B_Init
void FortBloxHero_B_Reset(WORLDINFO_s *wi) {
  g_unk009ce9f0[0] = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_1");
  g_unk009ce9f0[1] = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_2");
  g_unk009ce9f0[2] = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_3");
  g_unk009ce9f0[3] = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_4");
  NuSpecialFind(wi->scn140, &g_unk009ce960, "Coils_Lane1", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce994, "Coils_Lane2", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce7a4, "Coils_Lane3", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce8c4, "Coils_Lane4", 0);
}

// FUNCTION: LEGOBATMAN 0x00504100
void BotanicGardens_B_Reset(WORLDINFO_s *wi) {
  Unk005f8b20(&g_unk009623b4);
  Unk005f8b10(&g_unk00aca1f8);
  g_unk009ca180 = GizmoFindByName(wi->gizmoSys2b0c, g_unk0095fb5c, "techno1");
  g_unk009ca23c = GizmoBlowUp_FindByName(wi, "bomb_dropb1");
}

// FUNCTION: LEGOBATMAN 0x00504680
AILOCATOR_s *GetPlantLocator(char *name) {
  AILOCATOR_s *locator = NULL;
  if (NuStrICmp(name, "Plant1") == 0)
    locator =
        AIPathFindLocator(WorldInfo_CurrentlyActive()->aiSys2bf8, "SEED1");
  else if (NuStrICmp(name, "Plant2") == 0)
    locator =
        AIPathFindLocator(WorldInfo_CurrentlyActive()->aiSys2bf8, "SEED2");
  else if (NuStrICmp(name, "Plant3") == 0)
    locator =
        AIPathFindLocator(WorldInfo_CurrentlyActive()->aiSys2bf8, "SEED3");
  return locator;
}

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "leveldata_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00500e50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00500e80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00500ea0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00500ee0
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x005010a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005025a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00502660
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00512750
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// GLOBAL: LEGOBATMAN 0x00aca8a4
i32 LEVELCOUNT;

// GLOBAL: LEGOBATMAN 0x00aca894
LEVELDATA *LDataList = 0;

typedef struct MENU_s {
  u32 pad0[0x94 / 4];
  f32 draw_x; // 0x94
} MENU;

// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00aca81c
extern i32 PauseMenus_Align;
// GLOBAL: LEGOBATMAN 0x00aca820
extern f32 PauseMenus_X;
// GLOBAL: LEGOBATMAN 0x00ad735c
extern i32 dme_align;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern u8 MenuA;

void DrawMenuEntryEx(MENU *menu, char *text, i32 alpha);

// GLOBAL: LEGOBATMAN 0x00960048
extern i32 g_unk00960048; // gizmo type id of levers

class InteractiveDisplayBase {
public:
  void InitializePerm(char *name, variptr_u *buffer, variptr_u *buffer_end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
};

struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

struct ANIMPACKET_s {
  u8 pad[0x48];
};

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

struct numtl_s;
class DynamicMaterialManager {
public:
  static i32 IsDynamicMaterial(numtl_s *mtl);
  void *GetMaterial(char const *a, char const *b, int c);
};

// GLOBAL: LEGOBATMAN 0x00ad2af8
extern DynamicMaterialManager g_dynamicMaterialManager;
// GLOBAL: LEGOBATMAN 0x00960684
extern u8 g_unk00960684[];
// GLOBAL: LEGOBATMAN 0x0096068c
extern u8 g_unk0096068c[];

class SecurityCamera : public InteractiveDisplayBase {
public:
  // GLOBAL: LEGOBATMAN 0x00945bf4
  static f32 m_noFocusCameraTime;

  enum SecurityCameraType {};
  void ActivateLevel(WORLDINFO_s *world);
  void InitializeLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  static i32 AllowPlayerDropOut();
  static i32 AreVillainLevelsAvailable();
  void InitializePerm(SecurityCameraType type, variptr_u *buffer,
                      variptr_u *buffer_end);

  u8 pad0[0x10];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  nuhspecial_s screen;        // 0x090
  u8 pad09c[0x23c - 0x9c];
  char background_name[0x40]; // 0x23c
  char frame_name[0x40];      // 0x27c
  u8 pad2bc[0x340 - 0x2bc];
  ANIMPACKET_s anim340; // 0x340
  ANIMPACKET_s anim388; // 0x388
  u8 *p3d0;             // 0x3d0
  u8 pad3d4[0x3e4 - 0x3d4];
  f32 f3e4;     // 0x3e4
  f32 f3e8;     // 0x3e8
  i32 kind;     // 0x3ec, 1 = hologram
  void *mtl3f0; // 0x3f0
  void *mtl3f4; // 0x3f4
  u8 b3f8;      // 0x3f8
  u8 pad3f9[3];
  GIZMO_s *lever; // 0x3fc
  i32 i400;       // 0x400
};

struct VuVector {
  f32 x, y, z, w;
};

struct VuMtx {
  f32 m[12];
  f32 t[4]; // 0x30

  void SetTranslation(const VuVector &v);
};

// STUB: LEGOBATMAN 0x005129a0
static void FUN_005129a0(f32 *dst, f32 *a, f32 *b) {
  f32 t[16];
  t[0] = a[0] * b[0] + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

// FUNCTION: LEGOBATMAN 0x00512bd0
void VuMtx::SetTranslation(const VuVector &v) {
  const f32 *src = &v.x;
  for (int i = 0; i < 4; i++) {
    t[i] = src[i];
  }
  t[3] = 1.0f;
}

struct Unk00512e70 {
  char pad0[0x27c];
  char name[1];
  void SetName(const char *s);
};

struct numtl_s;
struct Unk00512cf0Mtl {
  char pad0[0x54];
  f32 r;
  f32 g;
  f32 b;
};

static void FUN_005129a0(f32 *dst, f32 *a, f32 *b);

// STUB: LEGOBATMAN 0x00512c90
u32 __stdcall FUN_00512c90(u32 a, u32 b) {
  FUN_005129a0((f32 *)a, (f32 *)a, (f32 *)a);
  return a;
}

// FUNCTION: LEGOBATMAN 0x00512cf0
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, Unk00512cf0Mtl *mtl, i32 flag) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  if (mtl != 0 && (!dyn || flag != 0)) {
    r = (u8)(i32)(mtl->r * (f32)r);
    g = (u8)(i32)(mtl->g * (f32)g);
    b = (u8)(i32)(mtl->b * (f32)b);
  }
  return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
}

// FUNCTION: LEGOBATMAN 0x00512e70
void Unk00512e70::SetName(const char *s) { NuStrCpy(name, s); }

struct Unk00513130Chars {
  char pad0[0x18];
  char *items;
  i16 *map;
};
struct Unk00513130 {
  char pad0[0x340];
  char arr340[2][0x48];
  i32 *ids;
  char *a[2];
  char *b[2];
  void Update(f32 x);
};
extern Unk00513130Chars *g_unk00a94740;
extern char *g_unk00acb81c;
extern const f64 g_unk008522b0;
extern f32 FRAMETIME;
extern void __cdecl FUN_0059ab00(char *a, char *b, f32 c, f32 d, f32 e, f32 f);

// FUNCTION: LEGOBATMAN 0x00513130
void Unk00513130::Update(f32 x) {
  for (i32 i = 0; i < 2; i++) {
    a[i] = 0;
    b[i] = 0;
    if (ids != 0) {
      i32 id = ids[i];
      if (id >= 0) {
        i16 s = g_unk00a94740->map[id];
        if (s >= 0) {
          char *item = g_unk00a94740->items + s * 0x6c;
          a[i] = item;
          b[i] = g_unk00acb81c + id * 0x48;
          if (a[i] != 0 && b[i] != 0) {
            FUN_0059ab00(a[i], arr340[i], FRAMETIME * g_unk008522b0, 0.0f, x,
                         0.0f);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005133f0
void *FUN_005133f0(const char *a, const char *b, int c) {
  return g_dynamicMaterialManager.GetMaterial(a, b, c);
}

// FUNCTION: LEGOBATMAN 0x00513430
void SecurityCamera::InitializePerm(SecurityCameraType type, variptr_u *buffer,
                                    variptr_u *buffer_end) {
  kind = type;
  NuStrCpy(level_name, "levels\\batcave\\batcave_a");
  if (kind == 1) {
    NuStrCpy(background_name,
             "Stuff\\interactivedisplay\\securitycamera\\bg_seevillains");
    NuStrCpy(frame_name, "Stuff\\interactivedisplay\\frames\\frame_hero");
    if (transition_name[0] == 0)
      NuStrCpy(transition_name, "transition_monitor1");
    p3d0 = g_unk0096068c;
  } else {
    NuStrCpy(background_name,
             "Stuff\\interactivedisplay\\securitycamera\\bg_seeheroes");
    NuStrCpy(frame_name, "Stuff\\interactivedisplay\\frames\\frame_villain");
    if (transition_name[0] == 0)
      NuStrCpy(transition_name, "transition_monitor2");
    p3d0 = g_unk00960684;
  }
  mtl3f4 = g_dynamicMaterialManager.GetMaterial(
      "Stuff\\interactivedisplay\\securitycamera\\icon_play", level_name, 4);
  mtl3f0 = g_dynamicMaterialManager.GetMaterial(NULL, level_name, 3);
  InteractiveDisplayBase::InitializePerm("", buffer, buffer_end);
  b3f8 = 0;
  lever = NULL;
}

// FUNCTION: LEGOBATMAN 0x00512fe0
void SecurityCamera::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    lever = GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk00960048,
                            kind == 1 ? "hologram_lever" : "projectorLever");
    lever = (lever != NULL && ((u8 *)lever)[6] == g_unk00960048) ? lever : NULL;
  }
}

struct SCMTL_s {
  u8 pad0[0x40];
  u32 flags; // 0x40
  u8 pad44[0x54 - 0x44];
  struct {
    f32 x, y, z;
  } v54; // 0x54
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
  u8 pad76[0xb8 - 0x76];
  u16 tid_b8; // 0xb8
};

void NuMtlUpdate(SCMTL_s *mtl);
extern "C" SCMTL_s *NuSpecialGetMtl(nuhspecial_s *special, int index);

class HiresTextureManager {
public:
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;
};

// FUNCTION: LEGOBATMAN 0x00513580
void SecurityCamera::InitializeLevel(WORLDINFO_s *world) {
  InteractiveDisplayBase::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    SCMTL_s *mtl = NuSpecialGetMtl(&screen, 0);
    if (mtl != NULL) {
      mtl->flags |= 0xc000;
      NuMtlUpdate(mtl);
    }
    if (mtl3f4 != NULL) {
      ((SCMTL_s *)mtl3f4)->tid =
          HiresTextureManager::m_oSingleton.GetTexture_Internal(
              "Stuff\\interactivedisplay\\securitycamera\\icon_play", world);
      NuMtlUpdate((SCMTL_s *)mtl3f4);
    }
    ResetAnimPacket(&anim340, 1);
    ResetAnimPacket(&anim388, 1);
    f3e4 = f3e8 = 1.0f;
    b3f8 = 0;
    lever = NULL;
    m_noFocusCameraTime = 1000.0f;
    i400 = 0;
  }
}

class InteractiveDisplay;

class InteractiveDisplayManager {
public:
  static InteractiveDisplay *GetTransitioningDisplay();
  static InteractiveDisplay *GetCameraTarget();
};

char *NuStrIStr(char *str, const char *sub);
i32 Episode_CountOpenAreas(i32 episode, i32 area);

// FUNCTION: LEGOBATMAN 0x00512f80
i32 SecurityCamera::AllowPlayerDropOut() {
  if (g_unk00960894 != NULL && NuStrIStr((char *)g_unk00960894, "batcave_a")) {
    if (m_noFocusCameraTime < 5.0f)
      return 0;
    if (InteractiveDisplayManager::GetTransitioningDisplay() != NULL)
      return 0;
    return InteractiveDisplayManager::GetCameraTarget() == NULL;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00513070
void SecurityCamera::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplayBase::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (mtl3f4 != NULL) {
      ((SCMTL_s *)mtl3f4)->tid = 0;
      NuMtlUpdate((SCMTL_s *)mtl3f4);
    }
    lever = NULL;
    m_noFocusCameraTime = 1000.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005130e0
i32 SecurityCamera::AreVillainLevelsAvailable() {
  if (Episode_CountOpenAreas(3, -1))
    return 1;
  if (Episode_CountOpenAreas(4, -1))
    return 1;
  return Episode_CountOpenAreas(5, -1) != 0;
}

i32 Unk006004d0(char *class_name);
void *Unk00600530(char *class_name, i32 index);

struct SHOPMENU_s {
  void Unk00511aa0(WORLDINFO_s *world, i32 a2, i32 a3);

  void **icons; // 0x00
  u32 pad4;
  f32 f8; // 0x08
  u32 padc[(0x1c - 0xc) / 4];
  f32 f1c; // 0x1c
  u32 pad20[(0x28 - 0x20) / 4];
};

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
class InteractiveDisplay {
public:
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual void Vfn17();                                                    // 17
  virtual void LoadSettings(char *name);                                   // 18

  void RenderWhiteNoise(f32 alpha) const;
  void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
};

void NuGScnRemove(nugscn_s *scene);

class ShopComputer : public InteractiveDisplay {
public:
  static i32 IsAnyMenuChanging();
  i32 IsMenuChanging();
  void RenderWhiteNoise() const;
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  static void parse_reversedirection(struct nufpar_s *fp);
  static void parse_levelpath(struct nufpar_s *fp);
  static void parse_bgimagefilename(struct nufpar_s *fp);
  static void parse_overlayimagefilename(struct nufpar_s *fp);
  static void parse_specialobjectname(struct nufpar_s *fp);
  static void parse_villainmode(struct nufpar_s *fp);
  void LoadSettings(char *name);
  void FUN_00515200(i32 a, char *s, i32 f);
  void FUN_00515540();

  u8 pad4[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  u8 pad090[0x230 - 0x90];
  i32 reverse_direction; // 0x230
  u8 pad234[0x23c - 0x234];
  char bg_name[0x40];      // 0x23c
  char overlay_name[0x40]; // 0x27c
  u8 pad2bc[0x340 - 0x2bc];
  i32 villain_mode; // 0x340
  i32 i344;         // 0x344
  u8 pad348[0x37c - 0x348];
  f32 f37c;                // 0x37c
  f32 f380;                // 0x380
  void *mtl384;            // 0x384
  nugscn_s *icons_scene;   // 0x388
  SHOPMENU_s menu_data[7]; // 0x38c
  SHOPMENU_s *menu;        // 0x4a4
  f32 f4a8;                // 0x4a8
  u8 pad4ac[0x4b0 - 0x4ac];
  f32 f4b0; // 0x4b0
  f32 f4b4; // 0x4b4
  i32 i4b8; // 0x4b8
  i32 i4bc; // 0x4bc
  i32 i4c0; // 0x4c0
  i32 i4c4; // 0x4c4
  i32 i4c8; // 0x4c8
  f32 f4cc; // 0x4cc
  u8 pad4d0[4];
  f32 f4d4;         // 0x4d4
  f32 white_noise;  // 0x4d8
  f32 f4dc[6];      // 0x4dc
  SCMTL_s *mtls[9]; // 0x4f4
  SCMTL_s *mtl518;  // 0x518
  SCMTL_s *mtl51c;  // 0x51c
};

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

i32 Unk004e8d00(i32 menu, WORLDINFO_s *world); // entries in a shop menu
// GLOBAL: LEGOBATMAN 0x009631a8
extern i32 g_unk009631a8; // frame special index

// GLOBAL: LEGOBATMAN 0x00945ce4
extern char *g_shopIconNames[];

struct InteractiveDisplayStatics {
  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
};

typedef struct nufpar_s {
  unsigned char pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

i32 NuFParGetWord(NUFPAR *parser);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void Unk00514330(char *name); // empty in the release build

// GLOBAL: LEGOBATMAN 0x009cf618
extern ShopComputer *g_unk009cf618; // the shop computer being parsed
// GLOBAL: LEGOBATMAN 0x00945d00
extern u8 g_unk00945d00[]; // ShopComputer keyword table

// FUNCTION: LEGOBATMAN 0x00514330
void Unk_00514330(void) {}

extern char *GetUnk009ccca8Ptr();
extern char *GetUnk009ccc48Ptr();

// FUNCTION: LEGOBATMAN 0x00515540
void ShopComputer::FUN_00515540() {
  i32 a = (i32)GetUnk009ccca8Ptr();
  char *s = GetUnk009ccc48Ptr();
  if (s && NuStrLen(s)) {
    FUN_00515200(a, s, 0);
    return;
  }
  FUN_00515200(a, 0, 1);
}

// FUNCTION: LEGOBATMAN 0x005166a0
void ShopComputer::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
  f37c = 0.0f;
  f380 = 0.0f;
  i344 = 0;
  f4b4 = 0.0f;
  villain_mode = 0;
  f4b0 = 100.0f;
  memset(&i4b8, 0, 16);
  LoadSettings(name);
  InteractiveDisplay::InitializePerm(name, buf, end);
  mtl518 = (SCMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "characterFrameMaterial", level_name, 2);
  mtl51c = (SCMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "characterFrameMaterial", level_name, 4);
  for (i32 i = 0; i < 9; i++) {
    char mtl_name[32];
    NuSPrintf(mtl_name, "characterIconMaterial%i", i);
    mtls[i] = (SCMTL_s *)g_dynamicMaterialManager.GetMaterial(mtl_name,
                                                              level_name, 3);
  }
  mtl384 = g_dynamicMaterialManager.GetMaterial(0, 0, 4);
  f4a8 = 0.5f;
  icons_scene = 0;
  menu = menu_data;
  i4c8 = 0;
}

// FUNCTION: LEGOBATMAN 0x005163f0
void ShopComputer::RenderWhiteNoise() const {
  if (white_noise > 0.001f)
    InteractiveDisplay::RenderWhiteNoise(white_noise);
}

// FUNCTION: LEGOBATMAN 0x00516420
void ShopComputer::parse_reversedirection(NUFPAR *fp) {
  g_unk009cf618->reverse_direction = 1;
}

// FUNCTION: LEGOBATMAN 0x00516440
void ShopComputer::parse_levelpath(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->level_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005164a0
void ShopComputer::parse_bgimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->bg_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00516500
void ShopComputer::parse_overlayimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->overlay_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00516560
void ShopComputer::parse_specialobjectname(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40 &&
      g_unk009cf618->transition_name[0] == 0)
    NuStrCpy(g_unk009cf618->transition_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005165c0
void ShopComputer::parse_villainmode(NUFPAR *fp) {
  g_unk009cf618->villain_mode = 1;
}

// FUNCTION: LEGOBATMAN 0x005165e0
void ShopComputer::LoadSettings(char *name) {
  NUFPAR *fp = NuFParCreate(name);
  if (fp == NULL) {
    Unk00514330(name);
    return;
  }
  g_unk009cf618 = this;
  NuFParPushCom(fp, g_unk00945d00);
  while (NuFParGetLine(fp)) {
    if (NuFParGetWord(fp))
      NuFParInterpretWord(fp);
  }
  NuFParDestroy(fp);
  g_unk009cf618 = NULL;
}

// STUB: LEGOBATMAN 0x00514bd0
// close: only "pop ebp" is scheduled one store earlier than the orig (3
// store orders tried)
void ShopComputer::InitializeLevel(WORLDINFO_s *world) {
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    menu_data[0].Unk00511aa0(world, 6, 0);
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    icons_scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff\\interactivedisplay\\shopcomputer\\icons\\computer_icons.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    if (icons_scene != NULL) {
      for (i32 i = 0; g_shopIconNames[i] != NULL; i++)
        menu_data[0].icons[i] =
            InteractiveDisplayStatics::GetFirstSpecialMaterial(
                icons_scene, g_shopIconNames[i]);
    }
    f4d4 = 0.0f;
    i4c8 = 0;
    f4cc = 0.0f;
    menu = menu_data;
    f4dc[0] = 1.0f;
    f4dc[1] = 1.0f;
    f4dc[2] = 1.0f;
    f4dc[3] = 1.0f;
    f4dc[4] = 1.0f;
    f4dc[5] = 1.0f;
  }
}

// STUB: LEGOBATMAN 0x00514d10
// one instruction off: the icon store is scheduled after "push ebx" in the orig
// (store order, buffer scope, ternary tried)
void ShopComputer::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0 && i4c8++ == 0) {
    menu_data[1].Unk00511aa0(world, Unk004e8d00(0, world), 0);
    menu_data[2].Unk00511aa0(world, Unk004e8d00(1, world), 0);
    menu_data[3].Unk00511aa0(world, Unk004e8d00(2, world), 0);
    menu_data[4].Unk00511aa0(world, 0, 0);
    menu_data[5].Unk00511aa0(world, Unk004e8d00(4, world), 0);
    menu_data[6].Unk00511aa0(world, Unk004e8d00(5, world), 0);
    for (i32 i = 0; i < 6; i++) {
      SHOPMENU_s *sub = &menu_data[i + 1];
      for (i32 j = 0; j < Unk004e8d00(i, world); j++) {
        char name[32];
        NuSPrintf(name, "%s_%i", g_shopIconNames[i], j);
        void *icon = InteractiveDisplayStatics::GetFirstSpecialMaterial(
            icons_scene, name);
        if (icon == NULL)
          icon = menu_data[0].icons[i];
        sub->f1c = 1.0f;
        sub->icons[j] = icon;
        sub->f8 = 0.0f;
      }
    }
    SCMTL_s *frame = (SCMTL_s *)GetFrameMaterial(world, g_unk009631a8);
    if (frame != NULL) {
      mtl51c->tid = frame->tid_b8;
      mtl518->tid = mtl51c->tid;
      mtl51c->v54 = frame->v54;
      mtl518->v54 = mtl51c->v54;
      mtl51c->f70 = frame->f70;
      mtl518->f70 = mtl51c->f70;
      NuMtlUpdate(mtl518);
      NuMtlUpdate(mtl51c);
    }
    f4d4 = 0.0f;
    i344 = 0;
    f4cc = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00515010
void ShopComputer::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplay::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (icons_scene != NULL) {
      NuGScnRemove(icons_scene);
      icons_scene = NULL;
    }
    if (mtl518 != NULL) {
      mtl518->tid = 0;
      NuMtlUpdate(mtl518);
    }
    if (mtl51c != NULL) {
      mtl51c->tid = 0;
      NuMtlUpdate(mtl51c);
    }
    for (i32 i = 0; i < 9; i++) {
      mtls[i]->tid = 0;
      NuMtlUpdate(mtls[i]);
    }
    i4c8 = 0;
  }
}

// STUB: LEGOBATMAN 0x005150f0
// the shared "return 0" tail lands at the end instead of after the first test
// (early-return, nested and single-condition forms tried)
i32 ShopComputer::IsMenuChanging() {
  if (IsInteractiveMode() && menu != NULL &&
      (!(menu->f1c < 0.001f) || !(menu->f8 > (f64)0.999f)))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00515150
i32 ShopComputer::IsAnyMenuChanging() {
  i32 count = Unk006004d0("ShopComputer");
  for (i32 i = 0; i < count; i++) {
    ShopComputer *shop = (ShopComputer *)Unk00600530("ShopComputer", i);
    if (shop != NULL && shop->IsInteractiveMode()) {
      SHOPMENU_s *menu = shop->menu;
      if (menu != NULL && (!(menu->f1c < 0.001f) || !(menu->f8 > (f64)0.999f)))
        return 1;
    }
  }
  return 0;
}

struct Unk517cd0Menu {
  char pad0[8];
  f32 f8;
};
struct Unk517cd0 {
  char pad0[0x4a4];
  Unk517cd0Menu *menu;
  void FUN_00517cd0(void *arg);
};
void __stdcall FUN_00516e90(void *a, f32 b, f32 c, f32 d, f32 e, f32 f);

// FUNCTION: LEGOBATMAN 0x00517cd0
void Unk517cd0::FUN_00517cd0(void *arg) {
  f32 v = menu ? menu->f8 : 0.0f;
  if (arg)
    FUN_00516e90(arg, 0.5f, 0.85f, 0.06000000238418579f, 0.008f, v);
}

struct __declspec(align(16)) Unk517d90Vec {
  f32 x, y, z, w;
};
struct Unk517d90 {
  char pad0[0x22c];
  f32 f22c;
  char pad230[0x4a4 - 0x230];
  Unk517cd0Menu *menu;
  i32 FUN_005c6020(char *text, Unk517d90Vec *v, f32 s, i32 a, i32 b, i32 c,
                   i32 d, i32 e, i32 f, i32 g);
  i32 FUN_00401bdb(i32 a, i32 b, i32 c);
  void FUN_00401334(i32 a);
  void FUN_00517d90();
};
extern i16 *DAT_00ac6f24;
extern const f64 g_unk00851038;
extern const f32 g_unk0085f7d4;
extern const f64 g_unk0085f7c8;
extern char **TTab;
i32 FUN_004021a8();
i32 FUN_00401ff5();
i32 FUN_00402810();

// FUNCTION: LEGOBATMAN 0x00517d90
void Unk517d90::FUN_00517d90() {
  if (DAT_00ac6f24 != 0 && *DAT_00ac6f24 >= 0) {
    Unk517d90Vec v;
    v.x = 0.5f;
    v.y = 0.75f;
    v.z = 0.0f;
    v.w = 1.0f;
    f22c = (f32)(f22c + g_unk00851038);
    i32 alpha;
    *(u8 *)&alpha = menu ? (u8)(i32)(menu->f8 * 128.0) : 0;
    i32 r = FUN_005c6020(TTab[*DAT_00ac6f24], &v, g_unk0085f7d4, 0, 0x80, 0x80,
                         0x80, alpha, 0x38, 1);
    v.y = v.y - (f32)r * g_unk0085f7c8;
    FUN_005c6020(TTab[*DAT_00ac6f24], &v, g_unk0085f7d4, 0, 0x80, 0x80, 0x80,
                 alpha, 0x38, 0);
  } else {
    i32 a = FUN_004021a8();
    i32 b = FUN_00401ff5();
    i32 c = FUN_00402810();
    if (c < 0 || FUN_00401bdb(a, b, 1) != 0)
      FUN_00401334(FUN_00402810());
  }
}

// FUNCTION: LEGOBATMAN 0x0060cea0
void GameDrawMenuEntry(MENU_s *menu, char *text) {
  if (Paused != 0) {
    dme_align = PauseMenus_Align;
    menu->draw_x = PauseMenus_X;
  }
  DrawMenuEntryEx(menu, text, MenuA);
}

struct Unk00ad69e4 {
  i16 menu;
  u16 pad2;
  u32 pad4[(0xe0 - 4) / 4];
};

struct Unk0099e4e0 {
  i32 id;
  u32 pad4[(0x1c - 4) / 4];
};

// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
// GLOBAL: LEGOBATMAN 0x00ad69e4
extern Unk00ad69e4 g_unk00ad69e4[];
// GLOBAL: LEGOBATMAN 0x0099e4e0
extern Unk0099e4e0 g_unk0099e4e0[];

// FUNCTION: LEGOBATMAN 0x0060cee0
i32 GetMenuID() {
  i16 menu = g_unk00ad69e4[g_unk0099e384].menu;
  if (menu == -1) {
    return -1;
  }
  return g_unk0099e4e0[menu].id;
}

// STUB: LEGOBATMAN 0x0060cf10
i32 GetPrevMenuID() {
  i32 i = g_unk0099e384;
  if (i <= 1) {
    return -1;
  }
  i--;
  i16 menu = g_unk00ad69e4[i].menu;
  if (menu == -1) {
    return -1;
  }
  return g_unk0099e4e0[menu].id;
}

struct PlayerView_0060cfb0 {
  char pad0[0x1fc];
  u32 flags;
  char pad1[0x15b0 - 0x200];
  u16 w;
};
extern PlayerView_0060cfb0 *Player[];
extern u16 g_unk00aca814[];
extern u8 g_unk00aca818[];
extern u8 g_unk00aca81a[];

// FUNCTION: LEGOBATMAN 0x0060cfb0
void FUN_0060cfb0() {
  i32 i = 0;
  do {
    PlayerView_0060cfb0 *p = Player[i];
    if (p != NULL) {
      g_unk00aca814[i] = p->w;
      g_unk00aca818[i] = (p->flags >> 7) & 1;
    } else {
      g_unk00aca814[i] = 0xffff;
      g_unk00aca818[i] = 0;
    }
    g_unk00aca81a[i] = 0;
    i++;
  } while (i < 2);
}

// FUNCTION: LEGOBATMAN 0x0060cf50
i32 FUN_0060cf50(i32 id) {
  i32 i = g_unk0099e384 - 1;
  if (i > 0) {
    Unk00ad69e4 *p = &g_unk00ad69e4[i];
    do {
      i16 menu = p->menu;
      if (menu >= 0 && g_unk0099e4e0[menu].id == id) {
        return 1;
      }
      i--;
      p--;
    } while (i > 0);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060d010
void Unk_0060d010(void) {}

// FUNCTION: LEGOBATMAN 0x0060d6c0
LEVELDATA *Level_FindByName(char *name, i32 *idx_out) {
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (NuStrICmp(LDataList[i].name, name) == 0) {
      if (idx_out != 0) {
        *idx_out = i;
      }

      return &LDataList[i];
    }
  }

  if (idx_out != 0) {
    *idx_out = -1;
  }

  return 0;
}

typedef struct nufpcomjmp_s {
  char *name;
  void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
void NuFParPushCom2(NUFPAR *parser, nufpcomjmp_s *a, nufpcomjmp_s *b);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00aca828
extern LEVELDATA *levelconfig_ldata;
// GLOBAL: LEGOBATMAN 0x0096324c
extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[];

typedef void (*LEVELFIXUPFN)(void);

// Batman's table carries ten callbacks (saga has seven), copied to
// LEVELDATA +0x68..+0x8c.
typedef struct LEVELFIXUP {
  char *name;
  LEVELDATA **level;
  LEVELFIXUPFN fns[10]; // 0x08
} LEVELFIXUP;

// from saga legoapi/world/level.cpp
// FUNCTION: LEGOBATMAN 0x0060d7a0
void Levels_FixUp(LEVELFIXUP *fixup) {
  if (fixup == NULL) {
    return;
  }
  for (; fixup->name != NULL; fixup++) {
    if (fixup->level == NULL || *fixup->level != NULL) {
      continue;
    }
    LEVELDATA *level = Level_FindByName(fixup->name, NULL);
    *fixup->level = level;
    if (level == NULL) {
      continue;
    }
    if (fixup->fns[0] != NULL) {
      level->fns[0] = fixup->fns[0];
    }
    if (fixup->fns[1] != NULL) {
      level->fns[1] = fixup->fns[1];
    }
    if (fixup->fns[2] != NULL) {
      level->fns[2] = fixup->fns[2];
    }
    if (fixup->fns[3] != NULL) {
      level->fns[3] = fixup->fns[3];
    }
    if (fixup->fns[4] != NULL) {
      level->fns[4] = fixup->fns[4];
    }
    if (fixup->fns[5] != NULL) {
      level->fns[5] = fixup->fns[5];
    }
    if (fixup->fns[6] != NULL) {
      level->fns[6] = fixup->fns[6];
    }
    if (fixup->fns[7] != NULL) {
      level->fns[7] = fixup->fns[7];
    }
    if (fixup->fns[8] != NULL) {
      level->fns[8] = fixup->fns[8];
    }
    if (fixup->fns[9] != NULL) {
      level->fns[9] = fixup->fns[9];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060d920
void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer,
                            nufpcomjmp_s *keywords) {
  NUFPAR *parser = NuFParCreateMem("levelbeforeload", buffer, 0xffff);
  if (parser == 0) {
    return;
  }

  levelconfig_ldata = level;
  NuFParPushCom2(parser, LevelConfig_BeforeLoad_GenericKeywords, keywords);
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      NuFParInterpretWord(parser);
    }
  }
  NuFParDestroy(parser);
}

f32 NuFParGetFloat(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x0060e510
void LC_AL_conveyor(NUFPAR *fp) {
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "xspeed") == 0) {
      levelconfig_ldata->conveyor_x_speed = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "zspeed") == 0) {
      levelconfig_ldata->conveyor_z_speed = NuFParGetFloat(fp);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00963278
extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[];

// FUNCTION: LEGOBATMAN 0x0060e5b0
void LevelConfig_AfterLoad(LEVELDATA *level, char *buffer,
                           nufpcomjmp_s *keywords) {
  NUFPAR *parser = NuFParCreateMem("levelafterload", buffer, 0xffff);
  if (parser == 0) {
    return;
  }

  levelconfig_ldata = level;
  NuFParPushCom2(parser, LevelConfig_AfterLoad_GenericKeywords, keywords);
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      NuFParInterpretWord(parser);
    }
  }
  NuFParDestroy(parser);

  if (level->blob_shadow_fade_near > level->blob_shadow_fade_far) {
    level->blob_shadow_fade_near = level->blob_shadow_fade_far;
  }
  level->flags |= 1;
}

typedef struct LEVELOBJECT {
  u8 kind;
  u8 pad_01;
  u16 reflection;
  char *name;
} LEVELOBJECT;

// GLOBAL: LEGOBATMAN 0x00aca8e0
extern i32 LEVELOBJECTCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca8e4
static i32 LEVELOBJECTMAX;
// GLOBAL: LEGOBATMAN 0x00aca8ec
extern char *ExtraLevelObject_NameTable;
// GLOBAL: LEGOBATMAN 0x00aca8f4
extern i32 ExtraLevelObject_NameTableIndex;
// GLOBAL: LEGOBATMAN 0x00aca8f0
extern i32 ExtraLevelObject_NameTableSize;
// GLOBAL: LEGOBATMAN 0x00aca8dc
extern LEVELOBJECT *ObjTabList;
// GLOBAL: LEGOBATMAN 0x00aca8e8
extern i32 EXTRALEVELOBJECTCOUNT;

struct LEVELSPLINE {
  struct nugscn_s **scene;
  const char *name;
  u16 min_points;
  u16 max_points;
  i16 level;
  i16 area;
};

// GLOBAL: LEGOBATMAN 0x00aca8d4
extern LEVELSPLINE *LevSplList;
// GLOBAL: LEGOBATMAN 0x00aca8d8
extern i32 LEVELSPLINECOUNT;
// GLOBAL: LEGOBATMAN 0x00963188
extern i32 levspl_i_start;
// GLOBAL: LEGOBATMAN 0x0096318c
extern i32 levspl_i_startcam;

// FUNCTION: LEGOBATMAN 0x0060e640
void LevelSplines_InitForGame(LEVELSPLINE *splines) {
  LevSplList = splines;
  LEVELSPLINECOUNT = 0;

  if (splines == 0) {
    return;
  }

  for (LEVELSPLINE *spline = splines; spline->name != 0; ++spline) {
    if (levspl_i_start == -1 && NuStrICmp(spline->name, "start") == 0) {
      levspl_i_start = LEVELSPLINECOUNT;
    } else if (levspl_i_startcam == -1 &&
               NuStrICmp(spline->name, "start_cam") == 0) {
      levspl_i_startcam = LEVELSPLINECOUNT;
    }
    ++LEVELSPLINECOUNT;
  }
}

// GLOBAL: LEGOBATMAN 0x00963198
extern i32 LEVOBJREF_FIRSTOBJ;
// GLOBAL: LEGOBATMAN 0x0096319c
extern i32 LEVOBJREF_LASTOBJ;
// GLOBAL: LEGOBATMAN 0x009631a0
extern i32 LEVOBJREF_FIRSTREFOBJ;
// GLOBAL: LEGOBATMAN 0x009631a4
extern i32 LEVOBJREF_LASTREFOBJ;

void FUN_0060d010(i32 size);

// from saga legoapi/world/levelobjects.cpp
// FUNCTION: LEGOBATMAN 0x0060e8e0
// LEVELOBJECTMAX is a file static (Mac: local bss); as an extern its store
// was scheduled the same wherever it stood.
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end,
                              i32 max, i32 name_table_size) {
  LEVOBJREF_FIRSTOBJ = -1;
  LEVOBJREF_LASTOBJ = -1;
  LEVOBJREF_FIRSTREFOBJ = -1;
  LEVOBJREF_LASTREFOBJ = -1;
  LEVELOBJECTMAX = max;
  ObjTabList = tab;
  LEVELOBJECTCOUNT = 0;

  for (; tab->kind != 0xff; ++tab, ++LEVELOBJECTCOUNT) {
    if (tab->reflection == 1) {
      LEVOBJREF_LASTOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTOBJ == -1) {
        LEVOBJREF_FIRSTOBJ = LEVELOBJECTCOUNT;
      }
    }
    if (tab->reflection == 2) {
      LEVOBJREF_LASTREFOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTREFOBJ == -1) {
        LEVOBJREF_FIRSTREFOBJ = LEVELOBJECTCOUNT;
      }
    }
  }

  const i32 object_range = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ;
  const i32 reflection_range = LEVOBJREF_LASTREFOBJ - LEVOBJREF_FIRSTREFOBJ;
  if (reflection_range < object_range) {
    LEVOBJREF_LASTOBJ = LEVOBJREF_FIRSTOBJ + reflection_range;
  } else if (reflection_range > object_range) {
    LEVOBJREF_LASTREFOBJ = LEVOBJREF_FIRSTREFOBJ + object_range;
  }

  if (name_table_size > 0) {
    u8 *table = buf->u8_ptr;
    ExtraLevelObject_NameTable = (char *)table;
    table += name_table_size;
    buf->u8_ptr = table;
    if (table < buf_end->u8_ptr) {
      ExtraLevelObject_NameTableSize = name_table_size;
      return;
    }
    ExtraLevelObject_NameTableSize = name_table_size;
    FUN_0060d010(name_table_size);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e9c0
i32 LevelObject_AddExtra(char *name, i32 kind) {
  if (LEVELOBJECTCOUNT >= LEVELOBJECTMAX)
    return 0;
  if (ExtraLevelObject_NameTable == 0)
    return 0;
  i32 nameLen = NuStrLen(name);
  i32 index = ExtraLevelObject_NameTableIndex;
  if (index + nameLen + 1 >= ExtraLevelObject_NameTableSize)
    return 0;
  ObjTabList[LEVELOBJECTCOUNT].kind = (u8)kind;
  char *nameDest = ExtraLevelObject_NameTable + index;
  ObjTabList[LEVELOBJECTCOUNT].name = nameDest;
  LEVELOBJECTCOUNT++;
  EXTRALEVELOBJECTCOUNT++;
  NuStrCpy(nameDest, name);
  ExtraLevelObject_NameTableIndex += nameLen + 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0060ec80
i32 LevelObject_FindIndexFromName(char *name) {
  if (ObjTabList == 0)
    return -1;
  for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// GLOBAL: LEGOBATMAN 0x00aa0568
extern char ConfigBuffer[];

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);
i32 Text_StripComments(char *in, char *out, i32 flag);

struct Unk60ecd0Sp {
  char pad0[0xc];
  u16 inst;
  char pade[2];
};
struct Unk60ecd0Scene {
  char pad0[0x2964];
  int f2964;
  char pad2968[0x2b04 - 0x2968];
  Unk60ecd0Sp *specials;
};
extern "C" int NuSpecialExistsFn(void *sp);
extern "C" i32 NuSpecialGetInstanceix(void *handle);
extern "C" i32 FindPlatInst(i32 instance);

// FUNCTION: LEGOBATMAN 0x0060ecd0
void FUN_0060ecd0(Unk60ecd0Scene *scene) {
  i32 i;
  if (ObjTabList != 0) {
    for (i = 0; i < LEVELOBJECTCOUNT; i++) {
      scene->specials[i].inst = 0xffff;
      if (scene->f2964 != 0 && NuSpecialExistsFn(&scene->specials[i]) != 0 &&
          ObjTabList[i].kind == 1) {
        scene->specials[i].inst =
            FindPlatInst(NuSpecialGetInstanceix(&scene->specials[i]));
      }
    }
  }
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060eda0
char *LevelObject_FindNameFromIndex(i32 index) {
  char *name = "";
  if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
    return name;
  }
  name = ObjTabList[index].name;
  return name;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060edd0
i32 LevelObject_GetReflection(i32 index) {
  if (index != -1 && index >= LEVOBJREF_FIRSTOBJ &&
      index <= LEVOBJREF_LASTOBJ) {
    return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
  }
  return index;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060ee00
i32 LevelObject_FindIndexFromName_RefOnly(char *name) {
  i32 end;
  i32 i;
  if (ObjTabList == NULL) {
    return -1;
  }
  if (LEVOBJREF_FIRSTOBJ == -1) {
    return -1;
  }
  end = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ + 1;
  for (i = LEVOBJREF_FIRSTOBJ; i < end; ++i) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060ee60
void Level_LoadConfigFile(WORLDINFO_s *world) {
  char name[128];

  ConfigBuffer[0] = '\0';
  NuSPrintf(name, "%s.txt", world->config_file);

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  i32 bytesRead = NuFileLoadBuffer(name, world->buf104.void_ptr, 0x10000);
  world->config_count = bytesRead;
  if (bytesRead > 0) {
    ((char *)world->buf104.void_ptr)[bytesRead] = '\0';
    bytesRead =
        Text_StripComments((char *)world->buf104.void_ptr, ConfigBuffer, 1);
    world->config_count = bytesRead;
  }
}

i32 NuFParGetInt(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x0060d8b0
void LC_BL_mipmapmode(NUFPAR *parser) {
  levelconfig_ldata->mipmapmode = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d8e0
void LC_BL_max_ter_groups(NUFPAR *parser) {
  levelconfig_ldata->max_ter_groups = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d900
void LC_BL_max_ter_platforms(NUFPAR *parser) {
  levelconfig_ldata->max_ter_platforms = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da30
void LC_AL_backr_top(NUFPAR *parser) {
  levelconfig_ldata->backr_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da50
void LC_AL_backg_top(NUFPAR *parser) {
  levelconfig_ldata->backg_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da70
void LC_AL_backb_top(NUFPAR *parser) {
  levelconfig_ldata->backb_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da90
void LC_AL_backr_bottom(NUFPAR *parser) {
  levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dab0
void LC_AL_backg_bottom(NUFPAR *parser) {
  levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dad0
void LC_AL_backb_bottom(NUFPAR *parser) {
  levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc20
void LC_AL_hover_height(NUFPAR *parser) {
  levelconfig_ldata->hover_height = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc40
void LC_AL_blobshadow_alpha(NUFPAR *parser) {
  levelconfig_ldata->blobshadow_alpha = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc60
void LC_AL_blobshadow_fadenear(NUFPAR *parser) {
  levelconfig_ldata->blob_shadow_fade_near = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc80
void LC_AL_blobshadow_fadefar(NUFPAR *parser) {
  levelconfig_ldata->blob_shadow_fade_far = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dca0
void LC_AL_reflect_range(NUFPAR *parser) {
  levelconfig_ldata->reflect_range = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dcc0
void LC_AL_reflect_y(NUFPAR *parser) {
  levelconfig_ldata->reflect_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e0f0
void LC_AL_cam_tilt(NUFPAR *parser) {
  levelconfig_ldata->cam_tilt = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e110
void LC_AL_raycaststep(NUFPAR *parser) {
  levelconfig_ldata->raycaststep = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e130
void LC_AL_plat_scan_dist(NUFPAR *parser) {
  levelconfig_ldata->plat_scan_dist = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e150
void LC_AL_waterripple_startcol_r(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e170
void LC_AL_waterripple_startcol_g(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e190
void LC_AL_waterripple_startcol_b(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1b0
void LC_AL_waterripple_startcol_a(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1d0
void LC_AL_waterripple_endcol_r(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1f0
void LC_AL_waterripple_endcol_g(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e210
void LC_AL_waterripple_endcol_b(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e230
void LC_AL_waterripple_endcol_a(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e250
void LC_AL_waterripple_life(NUFPAR *parser) {
  levelconfig_ldata->waterripple_life = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e340
void LC_AL_cam_look_rot_mul_x(NUFPAR *parser) {
  levelconfig_ldata->cam_look_rot_mul_x = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e360
void LC_AL_cam_look_rot_mul_y(NUFPAR *parser) {
  levelconfig_ldata->cam_look_rot_mul_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e380
void LC_AL_campos_seek(NUFPAR *parser) {
  levelconfig_ldata->campos_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e3a0
void LC_AL_camang_seek(NUFPAR *parser) {
  levelconfig_ldata->camang_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e3c0
void LC_AL_shadowtype(NUFPAR *parser) {
  levelconfig_ldata->shadowtype = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e590
void LC_AL_char_clip_dist(NUFPAR *parser) {
  levelconfig_ldata->char_clip_dist = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d9a0
void LC_AL_backr(NUFPAR *parser) {
  levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backr_top = levelconfig_ldata->backr_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060d9d0
void LC_AL_backg(NUFPAR *parser) {
  levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backg_top = levelconfig_ldata->backg_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060da00
void LC_AL_backb(NUFPAR *parser) {
  levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backb_top = levelconfig_ldata->backb_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060d8d0
void LC_BL_fix_strobing_anims(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x100;
}

// FUNCTION: LEGOBATMAN 0x0060dd20
void LC_AL_metal(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x1000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x1000;
}

// FUNCTION: LEGOBATMAN 0x0060dd70
void LC_AL_in_space(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x40000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x40000;
}

// FUNCTION: LEGOBATMAN 0x0060ddc0
void LC_AL_override_nopickupgravity(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x400000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x400000;
}

// FUNCTION: LEGOBATMAN 0x0060ded0
void LC_AL_pickups_to_panel(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x80000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x80000;
}

// FUNCTION: LEGOBATMAN 0x0060df20
void LC_AL_forget_takeovers(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x100000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x100000;
}

// FUNCTION: LEGOBATMAN 0x0060df70
void LC_AL_narrow_socks(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x200000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x200000;
}

// FUNCTION: LEGOBATMAN 0x0060dfc0
void LC_AL_camera_rain(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x4000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x4000;
}

// FUNCTION: LEGOBATMAN 0x0060e010
void LC_AL_terrain_rain(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x8000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x8000;
}

// FUNCTION: LEGOBATMAN 0x0060e060
void LC_AL_double_score(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x800;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x800;
}

// FUNCTION: LEGOBATMAN 0x0060e0b0
void LC_AL_flat_terrain(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x10;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x10;
}

i32 GetSfxId(char *name);

extern NuMusic music_man;

// FUNCTION: LEGOBATMAN 0x0060daf0
void LC_AL_farclip_hack(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.1f)
    v = 0.1f;
  else if (v > 50.0f)
    v = 50.0f;
  levelconfig_ldata->farclip_hack = v;
}

// FUNCTION: LEGOBATMAN 0x0060db70
void LC_AL_farclip(NUFPAR *parser) {
  i32 v = NuFParGetInt(parser);
  if (v < 10)
    v = 10;
  else if (v > 20000)
    v = 20000;
  levelconfig_ldata->farclip = v;
}

// FUNCTION: LEGOBATMAN 0x0060dbb0
void LC_AL_nearclip(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.001f)
    v = 0.001f;
  else if (v > 1.0f)
    v = 1.0f;
  levelconfig_ldata->nearclip = v;
}

// FUNCTION: LEGOBATMAN 0x0060de10
void LC_AL_hidden_icons(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0) {
      levelconfig_ldata->flags &= ~0x800000;
      return;
    }
    if (NuStrICmp(parser->word_buf, "off") == 0)
      levelconfig_ldata->flags |= 0x800000;
  }
}

// FUNCTION: LEGOBATMAN 0x0060de70
void LC_AL_underwater_hidden_icons(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0) {
      levelconfig_ldata->flags |= 0x10000000;
      return;
    }
    if (NuStrICmp(parser->word_buf, "off") == 0)
      levelconfig_ldata->flags &= ~0x10000000;
  }
}

// FUNCTION: LEGOBATMAN 0x0060e270
void LC_AL_cam_pullback_dist(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.0f)
    v = 0.0f;
  levelconfig_ldata->cam_pullback_dist = v;
}

// FUNCTION: LEGOBATMAN 0x0060e2c0
void LC_AL_cam_lateral_dist(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.0f)
    v = 0.0f;
  levelconfig_ldata->cam_lateral_dist = v;
}

// FUNCTION: LEGOBATMAN 0x0060e310
void LC_AL_cam_look_rot_mul(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  levelconfig_ldata->cam_look_rot_mul_y = v;
  levelconfig_ldata->cam_look_rot_mul_x = v;
}

// FUNCTION: LEGOBATMAN 0x0060e3e0
void LC_AL_music(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    levelconfig_ldata->music_tracks[0][0] =
        music_man.GetTrackHandle(1, parser->word_buf);
    levelconfig_ldata->music_tracks[1][0] =
        music_man.GetTrackHandle(2, parser->word_buf);
    levelconfig_ldata->music_tracks[2][0] =
        music_man.GetTrackHandle(0x20, parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e460
void LC_AL_music_other(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    levelconfig_ldata->music_tracks[0][1] =
        music_man.GetTrackHandle(1, parser->word_buf);
    levelconfig_ldata->music_tracks[1][1] =
        music_man.GetTrackHandle(2, parser->word_buf);
    levelconfig_ldata->music_tracks[2][1] =
        music_man.GetTrackHandle(0x20, parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e4e0
void LC_AL_sfx_ambient(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    levelconfig_ldata->sfx_ambient = GetSfxId(parser->word_buf);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_levels_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  NuVec4Copy(v + 4, v);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_levels_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_00500ee0(f32 a) { return NuASin(a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00512800(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

struct Unk0060efa0Vt {
  char pad0[0x80];
  void (*callback)(void *);
};
struct Unk0060efa0Obj {
  char pad0[0x12c];
  Unk0060efa0Vt *vt;
};

extern f32 DoubleScoreTime;
extern f32 g_unk00a96020;
extern f32 g_unk00a96024;
extern i32 g_unk00aca418;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, void *position, f32 volume);
u64 Cheats_CheckFlags(u64 flags);

struct Unk0060ef10Vt {
  char pad0[0x78];
  void (*callback)(void *);
};
struct Unk0060ef10Obj {
  char pad0[0x12c];
  Unk0060ef10Vt *vt;
};
// FUNCTION: LEGOBATMAN 0x0060ef10
void FUN_0060ef10(Unk0060ef10Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
  if (DoubleScoreTime > 0.0f) {
    i32 a = (i32)(g_unk00a96020 * 2.0);
    i32 b = (i32)(g_unk00a96024 * 2.0);
    if (a != b) {
      GameAudio_PlaySfxAndSetVolume(0x48, 0, DoubleScoreTime);
    }
  }
  if (g_unk00aca418 == 0 && Cheats_CheckFlags(0x2000) != 0) {
    g_unk00aca418 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0060efa0
void FUN_0060efa0(Unk0060efa0Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
}

// STUB: LEGOBATMAN 0x0060efc0
extern i32 g_unk00ab39dc;
extern i32 g_unk00ab39e0;
extern LEVELDATA *g_unk00aca89c;
void Level_SetCurrent(i32 idx) {
  LEVELDATA *p = LDataList + idx;
  i32 v = g_unk00ab39dc;
  g_unk00aca89c = p;
  if (v != -1)
    g_unk00ab39e0 = 1;
}

struct AREADATA;
extern i32 g_unk00a97d5c;
extern i32 FreePlay;
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest);

// STUB: LEGOBATMAN 0x0060eff0
void FUN_0060eff0(AREADATA *area) {
  g_unk00a97d5c = 1;
  LEVELDATA *p = g_unk00aca89c;
  if (p == NULL || ((p->flags & 0xe0) != 0 && FreePlay != 0)) {
    p = Area_FindStatusLevel((AREADATA *)((int *)area)[0x130 / 4], NULL);
    g_unk00aca89c = p;
  }
  i32 v = g_unk00ab39dc;
  if (v != -1)
    g_unk00ab39e0 = 1;
}

struct Unk5dfbd0;
Unk5dfbd0 *FUN_005dfbd0(i32 id);
extern u8 g_unk00aca880[];
extern f32 g_unk_00aca840;
extern f32 FRAMETIME;

struct Unk60f100Sub {
  char pad0[0x7c];
  u8 flags;
};
struct Unk60f100World {
  char pad0[0x130];
  Unk60f100Sub *sub;
};
struct Unk60f100Mission {
  char pad0[0x12];
  i8 v;
};
extern void (*g_unk00ac6f40)(void);
extern i32 g_unk00ab39e4;
extern i32 g_unk00ab39d0;
extern Unk60f100World *WORLD;
extern i32 g_unk009cae34;
extern i32 g_unk00963274;
extern i32 g_unk00aca900;
extern i32 SuperStory;
extern i32 SuperStoryEpisode;
extern i32 g_unk0096389c;
extern i32 g_unk009638a0;
extern i32 g_unk00aca8a0;
void Unk_00719d90Set(i32 v);
void Door_Reset();
Unk60f100Mission *Mission_Active(void *ms);

// FUNCTION: LEGOBATMAN 0x0060f100
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c) {
  if (g_unk00ac6f40 != NULL) {
    g_unk00ac6f40();
  }
  if (g_unk00ab39e4 == 0) {
    Unk_00719d90Set(1);
    g_unk00ab39d0 = 1;
    g_unk00ab39e4 = 1;
  }
  Door_Reset();
  g_unk00aca89c = cur;
  g_unk009cae34 = 1;
  g_unk00963274 = b;
  g_unk00aca900 = c;
  g_unk00aca8a0 = 0;
  if (WORLD->sub == NULL || !(WORLD->sub->flags & 0x40)) {
    if (SuperStory != 0) {
      g_unk0096389c = SuperStoryEpisode;
    } else {
      Unk60f100Mission *m = Mission_Active(NULL);
      if (m != NULL && g_unk00aca89c != NULL &&
          (*(u32 *)((u8 *)g_unk00aca89c + 0x64) & 0x1000000)) {
        g_unk009638a0 = m->v;
      }
    }
  }
}

extern i32 Players_AveragePos(nuvec_s *position, void *socket_position);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C" f32 NuFsqrt(f32 f);
extern void *FUN_00615490(WORLDINFO_s *world, i32 a, i32 b, nuvec_s *pos);
extern i32 g_unk009608a0;

// FUNCTION: LEGOBATMAN 0x0060f1d0
void LevelStreaming_DoorOverride(WORLDINFO_s *world, LEVELDATA_s *level,
                                 f32 radius, f32 *distance) {
  nuvec_s position;
  if (level != NULL && Players_AveragePos(&position, NULL) != 0) {
    u8 *door =
        (u8 *)FUN_00615490(world, -1, *(i16 *)((u8 *)level + 0x62), &position);
    if (door != NULL) {
      f32 distance_squared =
          NuVecDistSqr(&position, (nuvec_s *)(door + 0xd4), NULL);
      if (distance_squared < radius * radius) {
        g_unk009608a0 = *(i16 *)((u8 *)level + 0x62);
        if (distance != NULL) {
          *distance = NuFsqrt(distance_squared);
        }
      }
    }
  }
}

// STUB: LEGOBATMAN 0x0060f420
static i32 FUN_0060f420(i32 id, f32 t, i32 idx) {
  switch (g_unk00aca880[idx]) {
  case 0:
    if (FUN_005dfbd0(id) != 0) {
      if (0.0f < t) {
        g_unk00aca880[idx] = 1;
      } else {
        g_unk00aca880[idx] = 2;
        return 1;
      }
    }
    break;
  case 1:
    g_unk_00aca840 += FRAMETIME;
    if (g_unk_00aca840 >= t) {
      g_unk00aca880[idx] = 2;
      return 1;
    }
    break;
  }
  return 0;
}

extern i32 g_unk00aca950;
extern i32 g_unk00aca8b4;
extern LEVELDATA *g_unk00aca8ac;
extern i32 g_unk00aca954;
extern i32 g_unk00aca8a0;
extern i32 g_unk009686d4;
extern char *g_unk00936e90;
void FUN_006748a0(const char *name, char *bik, char *sub);
i32 NuFileExists(char *name);

struct Unk60f560Entry {
  i32 *key;
  u32 mask;
  u16 idx;
};
struct Unk60f560Obj {
  char pad0[0x12c];
  char *f12c;
  char *f130;
};
extern Unk60f560Entry *g_unk00aca90c;
extern i8 *GameCam;
extern char **TTab;
extern u16 *g_unk00a9581c;

// STUB: LEGOBATMAN 0x0060f560
char *FUN_0060f560(Unk60f560Obj *obj) {
  Unk60f560Entry *e = g_unk00aca90c;
  if (e) {
    i8 c = GameCam[1];
    if (c >= 0 && c < 32) {
      u32 bit = 1 << c;
      if (e->key) {
        i32 v = *(i32 *)&obj->f12c;
        for (; e->key; e++) {
          if (v == *e->key && (e->mask & bit) && e->idx != 0xffff &&
              (!g_unk00a9581c || e->idx != *g_unk00a9581c) &&
              TTab[(i16)e->idx] != 0)
            return TTab[(i16)e->idx];
        }
      }
    }
  }
  char *o = obj->f12c;
  u16 i = *(u16 *)(o + 0x60);
  if (i != 0xffff && (!g_unk00a9581c || i != *g_unk00a9581c)) {
    char **p = &TTab[(i16)i];
    if (*p != 0)
      return *p;
  }
  if (obj->f130) {
    u16 j = *(u16 *)(obj->f130 + 0x78);
    if (j != 0xffff && (!g_unk00a9581c || j != *g_unk00a9581c)) {
      char **p = &TTab[(i16)j];
      if (*p != 0)
        return *p;
    }
  }
  return o + 0x40;
}

// FUNCTION: LEGOBATMAN 0x0060f830
void FUN_0060f830() {
  char buf[128];
  i32 v = g_unk00aca950;
  if (v == 0) {
    v = g_unk00aca8b4;
  }
  g_unk00aca89c = g_unk00aca8ac;
  if (v != 0 && g_unk00936e90 != 0) {
    FUN_006748a0(g_unk00936e90, buf, 0);
    if (NuFileExists(buf) != 0) {
      g_unk00aca89c = (LEVELDATA *)v;
      g_unk009686d4 = 2;
      g_unk00aca8a0 = g_unk00aca954;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f8d0
void Unk_0060f8d0(void) {}

struct Unk_00509130 {
  char pad[0x6c];
  int field_6c;
  Unk_00509130 *Clear6c(void);
};
// FUNCTION: LEGOBATMAN 0x00509130
Unk_00509130 *Unk_00509130::Clear6c(void) {
  field_6c = 0;
  return this;
}
