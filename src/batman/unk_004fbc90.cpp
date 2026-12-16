// batman/unk_004fbc90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004fc0e0
static void NuMtxSetRotationYInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004fc060
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004fc1a0
static void NuMtxRotateYInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x004fbc90
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004fbcb0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x004fbd00
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004fbd40
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x004fbf00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004fbfc0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004fc010
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004fc030
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004fbc90(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_004fbc90(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_004fbc90(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004fbd40(f32 a) { return NuASin(a); }

#include "../nu2api/numath/nuvec.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct TORPEDOPACKET { // size 0x88
  u8 count;                    // 0x00
  u8 flags;                    // 0x01
  u8 ricochet_count;           // 0x02
  u8 pickup_state;             // 0x03
  u8 target_type;              // 0x04
  u8 unknown_05[3];            // 0x05
  f32 pickup_timer;            // 0x08
  f32 ricochet_time;           // 0x0c
  f32 steal_timer;             // 0x10
  u32 pickup_data[5];          // 0x14
  u32 pickup_flags[5];         // 0x28
  NUVEC pickup_positions[5];   // 0x3c
  NUVEC ricochet_position;     // 0x78

  union { // size 0x4 by target_type (TORPEDO_TARGET_*)
    void *target;
    struct GIZMOBLOWUP *target_blowup;
    struct GIZTURRET_s *target_turret;
    struct gizobstacle_s *target_obstacle;
  }; // 0x84
} TORPEDOPACKET;

static TORPEDOPACKET TorpedoPackets[16] = {0};

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc2a0
extern "C" void InitTorpedoPackets(void) {
  memset(TorpedoPackets, 0, sizeof(TorpedoPackets));
}

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc2c0
TORPEDOPACKET *GetTorpedoPacket(void) {
  i32 index;
  for (index = 0; index < 16; ++index) {
    if ((TorpedoPackets[index].flags & 1) == 0) {
      TorpedoPackets[index].flags |= 1;
      return &TorpedoPackets[index];
    }
  }
  return NULL;
}

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc310
void FreeTorpedoPacket(TORPEDOPACKET **packet) {
  i32 index;
  if (packet == NULL || *packet == NULL) {
    return;
  }
  for (index = 0; index < 16; ++index) {
    if (*packet == &TorpedoPackets[index] &&
        (TorpedoPackets[index].flags & 1) != 0) {
      memset(&TorpedoPackets[index], 0, sizeof(TorpedoPackets[index]));
      *packet = NULL;
      return;
    }
  }
}

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                NUVEC *position, NUVEC *direction, f32 unused, i32 player_index,
                f32 speed, f32 lifetime, struct gameobject_s *owner,
                i32 random_types, i32 panel);

extern NUVEC v010;

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc3a0
void DropTorpedoPickups(TORPEDOPACKET *packet, i32 count) {
  i32 index;
  if (packet == NULL || count == 0) {
    return;
  }
  if (count > packet->count) {
    count = packet->count;
  } else if (count < 0) {
    return;
  }
  for (index = 1; index <= count; ++index) {
    AddPickups(0, 0, 1, 0, &packet->pickup_positions[packet->count - index],
               &v010, 5.0f, -1, 1.0f, 2000000.0f, NULL, 1, 0);
  }
  packet->count = (u8)(packet->count - count);
}

struct Unk004fc450Obj {
  char pad[0x15b0];
  u16 f15b0;
};
extern u16 g_unk00936474;

// FUNCTION: LEGOBATMAN 0x004fc450
i32 Unk_004fc450(Unk004fc450Obj *obj) {
  if (obj != 0 && obj->f15b0 == g_unk00936474) {
    return 1;
  }
  return 3;
}

struct nuvec_s;
struct nuhspecial_s;
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" f32 NuSpecialGetOriginRadius(nuhspecial_s *sp);

// STUB: LEGOBATMAN 0x004fc480
static nuvec_s *Unk_004fc480(u8 type, f32 *radius, char *obj) {
  if (obj == 0) {
    return 0;
  }
  switch (type) {
  case 1:
    if (radius) {
      *radius = *(f32 *)(obj + 0xb4);
    }
    return (nuvec_s *)(obj + 0x58);
  case 2:
    if (radius) {
      *radius = NuSpecialGetOriginRadius(
          (nuhspecial_s *)(*(char **)(obj + 0x1c) + 4));
    }
    return NuSpecialGetDrawPos((nuhspecial_s *)(*(char **)(obj + 0x1c) + 4));
  case 3:
    if (radius) {
      *radius = *(f32 *)(obj + 0x6c);
    }
    return (nuvec_s *)(obj + 0x28);
  case 4:
    if (radius) {
      *radius = *(f32 *)(obj + 0x1dc);
    }
    return (nuvec_s *)(obj + 0x80);
  }
  return 0;
}

struct Unk004fdf00World {
  char pad0[0x2b04];
  char *p;
};
extern Unk004fdf00World *WORLD;
struct Unk004fdf00Mtx {
  f32 m[16];
};
extern "C" int FUN_005f7d00(void *);
extern void NuMtxPreScaleU(void *m, f32 s);
extern int NuSpecialDrawAt(void *sp, void *mtx);

extern "C" int GizObstacles_Hit(void *world, void *obstacle, void *position,
                                void *dir, int a);
extern int GizTurrets_Hit(void *world, void *turret, void *position, void *dir,
                          int a);
extern int GizmoBlowupBlowup(void *blowup, int effects, int hit_type, int a,
                             int b, int c);

// STUB: LEGOBATMAN 0x004fc520
int FUN_004fc520(void *obj, void *dir, void *pos, u8 type) {
  if (obj != NULL) {
    switch (type) {
    case 1:
      return GizmoBlowupBlowup(obj, 1, 0x0b, 1, 0, 1);
    case 2:
      return GizTurrets_Hit(WORLD, obj, pos, dir, -1);
    case 3:
      return GizObstacles_Hit(WORLD, obj, pos, dir, -1);
    }
  }
  return 0;
}

struct Unk004fd8e0Obj {
  char pad0[1];
  u8 f1;
  char pad2[2];
  u8 type;
  char pad5[0x84 - 5];
  char *target;
};
struct Unk004fd8e0Owner {
  char pad0[4];
  char *f4;
  char pad8[0x88 - 8];
  f32 pos[3];
};
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" f32 NuVecMagSqr(nuvec_s *v);

// STUB: LEGOBATMAN 0x004fd8e0
void Unk_004fd8e0(Unk004fd8e0Owner *owner, Unk004fd8e0Obj *o) {
  f32 radius;
  f32 diff[3];
  if (o != NULL) {
    if (o->target != NULL) {
      nuvec_s *p = Unk_004fc480(o->type, &radius, o->target);
      if (p != NULL) {
        NuVecSub((nuvec_s *)diff, p, (nuvec_s *)owner->pos);
        if ((f64)radius * (f64)radius > (f64)NuVecMagSqr((nuvec_s *)diff)) {
          char *t = owner->f4;
          i32 id = t ? *(i8 *)(t + 0x24c) : -1;
          FUN_004fc520(o->target, (void *)id, 0, o->type);
        }
      }
      o->f1 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004fdf00
int Unk_004fdf00(Unk004fdf00Mtx *mtx) {
  int r = FUN_005f7d00(mtx);
  if (r != 0) {
    if (WORLD->p[0x6ee] != 0) {
      Unk004fdf00Mtx tmp = *mtx;
      NuMtxPreScaleU(&tmp, 4.0f);
      NuSpecialDrawAt(WORLD->p + 0x6e0, &tmp);
    }
  }
  return r;
}
