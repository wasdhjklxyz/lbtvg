// batman/flight_unk.cpp: the Flight level scripts (Mac: Flight_Init,
// Flight_Reset, Flight_Update, Flight_A/B/C_*), 0x510ff0..; file name
// unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <string.h>

typedef struct FLIGHTWORLD_s WORLDINFO;

typedef struct GIZAIMESSAGE_s GIZAIMESSAGE;
typedef struct GIZAIMESSAGESYS_s GIZAIMESSAGESYS;

typedef struct FLIGHTOBJ_s {
  u8 pad0[0x80];
  f32 v80[3]; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x24d - 0x200];
  i8 b24d; // 0x24d
  u8 pad24e[0x15b0 - 0x24e];
  i16 type15b0; // 0x15b0
  u8 pad15b2[0x15c7 - 0x15b2];
  i8 current_hp; // 0x15c7
  u8 pad15c8[0x1600 - 0x15c8];
  i16 s1600; // 0x1600
} FLIGHTOBJ;

typedef struct FLIGHTEFFECTS_s {
  u8 pad0[0xa78];
  i32 smoke; // 0xa78
  u8 pada7c[0xa8c - 0xa7c];
  i32 fire; // 0xa8c
} FLIGHTEFFECTS;

typedef struct FLIGHTP138_s {
  u8 pad0[8];
  FLIGHTEFFECTS *effects; // 0x08
} FLIGHTP138;

typedef struct FLIGHTDATA_s {
  u8 pad0[0xc8];
  GIZAIMESSAGE *mad_turret1; // 0xc8
  GIZAIMESSAGE *mad_turret2; // 0xcc
  FLIGHTOBJ *boss_chopper;   // 0xd0
} FLIGHTDATA;

typedef struct FLIGHTWORLD_s {
  u8 pad0[0x12c];
  void *area; // 0x12c
  u8 pad130[0x138 - 0x130];
  FLIGHTP138 *p138; // 0x138
  u8 pad13c[0x2bf8 - 0x13c];
  void *ai_sys; // 0x2bf8
} FLIGHTWORLD;

// GLOBAL: LEGOBATMAN 0x009cee28
extern FLIGHTDATA FlightData;

void Flight_Reset(WORLDINFO *world);
void Flight_Update(WORLDINFO *world);

// FUNCTION: LEGOBATMAN 0x00510ff0
void Flight_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

struct nuhspecial_s {
  void *a;
  void *b;
  void *c;
  void *d;
};
struct V3 {
  f32 x, y, z;
};
struct FLIGHTTURRETENT {
  void *turret;
  void *blowup;
  u16 count;
  void *vecs;
  u16 zero;
  i32 pad;
};
struct FLIGHTDATA_b {
  u8 pad0[0x4c];
  i32 count;
  u8 pad50[0x74 - 0x50];
  FLIGHTTURRETENT ent[4];
  u8 paddc[0xe8 - 0xdc];
  i32 vcount;
  u8 pade8[0xec - 0xe8];
  f32 vecs[31];
};
extern i32 g_unk009ca8b8;
extern u8 g_unk00961c48;
extern FLIGHTDATA_b FlightData_b;
int NuSPrintf(char *buf, char *fmt, ...);
int NuSpecialFind(void *scene, nuhspecial_s *out, char *name, int flags);
int NuSpecialExistsFn(nuhspecial_s *sp);
f32 *NuSpecialGetPos(nuhspecial_s *sp);
void *GizTurret_FindByName(void *system, char *name);
void *GizmoBlowUp_FindByName(WORLDINFO *world, char *name);

// STUB: LEGOBATMAN 0x00511010
void Flight_Reset(WORLDINFO *world) {
  char name[16];
  nuhspecial_s sp;
  i32 i;
  f32 *dst;
  if (world == 0 || *(i32 *)((char *)world + 0x2b0c) == 0)
    return;
  memset(&FlightData_b, 0, 0xd4);
  if (*(i32 *)((char *)world + 0x12c) == g_unk009ca8b8) {
    dst = FlightData_b.vecs;
    i = 0;
    do {
      i++;
      NuSPrintf(name, "MAD_turret%02d", i);
      NuSpecialFind(*(void **)((char *)world + 0x140), &sp, name, 0);
      if (NuSpecialExistsFn(&sp)) {
        V3 *p = (V3 *)NuSpecialGetPos(&sp);
        *(V3 *)dst = *p;
        FlightData_b.vcount++;
      }
      dst += 3;
    } while (--i);
  }
  i = 1;
  do {
    NuSPrintf(name, "turret%d", i);
    void *sys = *(void **)((char *)world + 0x47cc);
    if (sys != 0) {
      FLIGHTTURRETENT *e =
          (FLIGHTTURRETENT *)&FlightData_b.vecs[2 + (i - 1) * 6];
      e->turret = GizTurret_FindByName(sys, name);
      if (e->turret != 0) {
        NuSPrintf(name, "scare_bup%d", i);
        e->blowup = GizmoBlowUp_FindByName(world, name);
        if (e->blowup != 0) {
          e->count = (u16)FlightData_b.vcount;
          e->vecs = &FlightData_b.vecs[2];
          e->zero = 0;
          FlightData_b.count++;
          *((u8 *)e->turret + 0x12d) = g_unk00961c48;
        }
      }
    }
    i++;
  } while (--i);
}

// STUB: LEGOBATMAN 0x005111f0
void Flight_Update(WORLDINFO *world) {
  ((u32 *)&FlightData)[1] = 1;
  ((u32 *)&FlightData)[2] = 2;
  ((u32 *)&FlightData)[3] = 3;
  ((u32 *)&FlightData)[4] = 4;
  ((u32 *)&FlightData)[5] = 5;
  ((u32 *)&FlightData)[6] = 6;
  ((u32 *)&FlightData)[7] = 7;
  ((u32 *)&FlightData)[8] = 8;
  ((u32 *)&FlightData)[9] = 9;
  ((u32 *)&FlightData)[10] = 10;
  ((u32 *)&FlightData)[11] = 11;
  ((u32 *)&FlightData)[12] = 12;
  ((u32 *)&FlightData)[13] = 13;
  ((u32 *)&FlightData)[14] = 14;
  ((u32 *)&FlightData)[15] = 15;
  ((u32 *)&FlightData)[16] = 16;
  ((u32 *)&FlightData)[17] = 17;
  ((u32 *)&FlightData)[18] = 18;
  ((u32 *)&FlightData)[19] = 19;
  ((u32 *)&FlightData)[20] = 20;
  ((u32 *)&FlightData)[21] = 21;
  ((u32 *)&FlightData)[22] = 22;
  ((u32 *)&FlightData)[23] = 23;
  ((u32 *)&FlightData)[24] = 24;
  ((u32 *)&FlightData)[25] = 25;
  ((u32 *)&FlightData)[26] = 26;
  ((u32 *)&FlightData)[27] = 27;
  ((u32 *)&FlightData)[28] = 28;
  ((u32 *)&FlightData)[29] = 29;
  ((u32 *)&FlightData)[30] = 30;
  ((u32 *)&FlightData)[31] = 31;
  ((u32 *)&FlightData)[32] = 32;
  ((u32 *)&FlightData)[33] = 33;
  ((u32 *)&FlightData)[34] = 34;
  ((u32 *)&FlightData)[35] = 35;
  ((u32 *)&FlightData)[36] = 36;
  ((u32 *)&FlightData)[37] = 37;
  ((u32 *)&FlightData)[38] = 38;
  ((u32 *)&FlightData)[39] = 39;
  ((u32 *)&FlightData)[40] = 40;
  ((u32 *)&FlightData)[41] = 41;
  ((u32 *)&FlightData)[42] = 42;
  ((u32 *)&FlightData)[43] = 43;
  ((u32 *)&FlightData)[44] = 44;
  ((u32 *)&FlightData)[45] = 45;
  ((u32 *)&FlightData)[46] = 46;
  ((u32 *)&FlightData)[47] = 47;
  ((u32 *)&FlightData)[48] = 48;
  ((u32 *)&FlightData)[49] = 49;
  ((u32 *)&FlightData)[50] = 50;
  ((u32 *)&FlightData)[51] = 51;
  ((u32 *)&FlightData)[52] = 52;
  ((u32 *)&FlightData)[53] = 53;
  ((u32 *)&FlightData)[54] = 54;
  ((u32 *)&FlightData)[55] = 55;
  ((u32 *)&FlightData)[56] = 56;
  ((u32 *)&FlightData)[57] = 57;
  ((u32 *)&FlightData)[58] = 58;
  ((u32 *)&FlightData)[59] = 59;
  ((u32 *)&FlightData)[60] = 60;
  ((u32 *)&FlightData)[61] = 61;
  ((u32 *)&FlightData)[62] = 62;
  ((u32 *)&FlightData)[63] = 63;
  ((u32 *)&FlightData)[64] = 64;
  ((u32 *)&FlightData)[65] = 65;
  ((u32 *)&FlightData)[66] = 66;
  ((u32 *)&FlightData)[67] = 67;
  ((u32 *)&FlightData)[68] = 68;
  ((u32 *)&FlightData)[69] = 69;
  ((u32 *)&FlightData)[70] = 70;
  ((u32 *)&FlightData)[71] = 71;
  ((u32 *)&FlightData)[72] = 72;
  ((u32 *)&FlightData)[73] = 73;
  ((u32 *)&FlightData)[74] = 74;
  ((u32 *)&FlightData)[75] = 75;
  ((u32 *)&FlightData)[0x80] = 1;
  ((u16 *)&FlightData)[0x100] = 1;
  ((u16 *)&FlightData)[0x102] = 1;
}

// FUNCTION: LEGOBATMAN 0x005115b0
void Flight_A_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

// FUNCTION: LEGOBATMAN 0x005115d0
void Flight_A_Reset(WORLDINFO *world) { Flight_Reset(world); }

// FUNCTION: LEGOBATMAN 0x005115e0
void Flight_A_Update(WORLDINFO *world) { Flight_Update(world); }

// FUNCTION: LEGOBATMAN 0x005115f0
void Flight_B_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

// FUNCTION: LEGOBATMAN 0x00511610
void Flight_B_Reset(WORLDINFO *world) { Flight_Reset(world); }

// FUNCTION: LEGOBATMAN 0x00511620
void Flight_B_Update(WORLDINFO *world) { Flight_Update(world); }

// FUNCTION: LEGOBATMAN 0x00511630
void Flight_C_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x00961c54
extern i16 g_unk00961c54;

GIZAIMESSAGE *CheckGizAIMessage(GIZAIMESSAGESYS *sys, char const *name,
                                GIZAIMESSAGE *message);
FLIGHTOBJ *AIFindObjectUnk0044c930(void *ai_sys, char *name);

// FUNCTION: LEGOBATMAN 0x00511650
void Flight_C_Reset(WORLDINFO *world) {
  Flight_Reset(world);
  FlightData.mad_turret1 = CheckGizAIMessage(gizaimessagesys, "MadTurret1", 0);
  FlightData.mad_turret2 = CheckGizAIMessage(gizaimessagesys, "MadTurret2", 0);
  FlightData.boss_chopper =
      AIFindObjectUnk0044c930(world->ai_sys, "policeBossChopper");
  if (FlightData.boss_chopper != NULL)
    FlightData.boss_chopper->s1600 = g_unk00961c54;
}

// GLOBAL: LEGOBATMAN 0x00960894
extern FLIGHTWORLD *WORLD;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x005116d0
void Flight_C_Update(WORLDINFO *world) {
  Flight_Update(world);
  if (FlightData.boss_chopper != NULL &&
      (FlightData.boss_chopper->flags1fc & 0x1000) &&
      FlightData.boss_chopper->current_hp <= 4) {
    AddVariableShotDebrisEffectTimed1(WORLD->p138->effects->smoke,
                                      FlightData.boss_chopper->v80, 0x1e,
                                      FRAMETIME, 0, 0, 0);
    if (FlightData.boss_chopper->current_hp <= 2)
      AddVariableShotDebrisEffectTimed1(WORLD->p138->effects->fire,
                                        FlightData.boss_chopper->v80, 0x1e,
                                        FRAMETIME, 0, 0, 0);
  }
}

// GLOBAL: LEGOBATMAN 0x009ca8a8
extern void *g_unk009ca8a8; // the crane level's area

// FUNCTION: LEGOBATMAN 0x005117b0
i32 TurnOnCraneDirtyHack() { return WORLD->area == g_unk009ca8a8; }

// GLOBAL: LEGOBATMAN 0x00936538
extern i16 g_unk00936538; // character id the hack applies to

// FUNCTION: LEGOBATMAN 0x005117d0
i32 CraneDirtyHackCheck(FLIGHTOBJ *obj, FLIGHTOBJ *other) {
  if (obj != NULL && other != NULL && other->type15b0 == g_unk00936538)
    return 1;
  return obj->b24d;
}
