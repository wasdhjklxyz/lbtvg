// gameapi/losehat_unk.cpp: LoseHat (Mac); file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0065b9e0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0065ba00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0065baa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Hat drop at a locator matrix; name unknown.
void Unk0065c0b0(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b);

struct HatPartView {
  char pad0[0x100];
  f32 f100;
  char pad104[0x240 - 0x104];
  u32 f240;
};
struct HatObjView {
  char pad0[8];
  char packet[0x50 - 8];
  void *model;
  char pad54[0x98c - 0x54];
  f32 timer;
  char pad990[0x9bc - 0x990];
  HatPartView *part;
  char pad9c0[0x9d0 - 0x9c0];
  short anim;
  char pad9d2[0x9d8 - 0x9d2];
  unsigned char flag;
  char pad9d9[2];
  signed char slot;
  char pad9dc[0x1574 - 0x9dc];
  u32 f1574;
};
extern i32 DAT_009605a0;
extern f32 FRAMETIME;
f32 AnimListFrame(void *model, i32 animation, i32 frame);
f32 *AnimPlaying(void *packet, i32 animation, i32 target, i32 source);
void KillPart(void *part, i32 reason);

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAngSub(i32 a, i32 b);
void PartRandomizeSeedsUnk(char *p);

// STUB: LEGOBATMAN 0x0065bac0
void FUN_0065bac0(char *p) {
  *(u32 *)(p + 0x10c) |= 0x80;
  PartRandomizeSeedsUnk(p);
  i32 ang = NuAngSub(0xa000, qrand() / 4);
  f32 *v = (f32 *)(p + 0x80);
  NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, ang);
  f64 q = 0.25;
  v[0] *= q;
  *(u32 *)(p + 0x1c0) = 0;
  *(f32 *)(p + 0x88) *= q;
  *(f32 *)(p + 0x84) = NuFabs(*(f32 *)(p + 0x84));
}

struct HatAddPart {
  void *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc_0;
  u32 padc_1;
  f32 f14;
  f32 f18;
  f32 gravity;
  u32 pad20;
  char *special;
  u32 pad28;
  u32 flags;
  u32 pad30_0;
  u32 pad30_1;
  u32 pad30_2;
  void (*f3c)(void *);
  void (*f40)(void *);
  u32 pad44;
  void (*f48)(void *);
  u32 pad4c;
  void (*f50)(void *);
  u32 pad54;
  void (*f58)(void *);
  u32 pad5c_0;
  u32 pad5c_1;
  u32 pad5c_2;
  u32 pad5c_3;
  u32 pad5c_4;
  u32 pad5c_5;
  u32 pad5c_6;
  u32 pad5c_7;
  u32 pad5c_8;
  u32 pad5c_9;
  u32 pad5c_10;
  u32 pad5c_11;
  u32 pad5c_12;
  u32 pad5c_13;
  u32 pad5c_14;
  u32 pad5c_15;
  f32 time_step;
  u32 owner_byte;
  u32 pada4_0;
  u32 pada4_1;
  u32 pada4_2;
  u32 pada4_3;
  u32 pada4_4;
  u32 pada4_5;
  u32 pada4_6;
  u32 pada4_7;
  u32 pada4_8;
  u32 pada4_9;
  u32 pada4_10;
  u32 pada4_11;
  u8 fd4;
  u8 padd5a;
  u8 padd5b;
  u8 padd5c;
};
extern HatAddPart Default_ADDPART;
extern f32 DAT_008514cc;
extern f32 DAT_00854284;
void *AddPart(HatAddPart *p);
void FUN_00684ad0(nuvec_s *out, nuvec_s *v, i32 a);
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void FUN_0065bb40(void *);
void FUN_005f7cc0(void *);
void FUN_0065bed0(void *);
void FUN_005f7bb0(void *);
void FUN_005f8a10(void *);

// FUNCTION: LEGOBATMAN 0x0065c0b0
void Unk0065c0b0(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b) {
  HatObjView *o = (HatObjView *)object;
  nuvec_s dir;
  if (mtx == 0 || o == 0 || o->f1574 == 0)
    return;
  if (vel == 0) {
    dir.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 1.0f;
    FUN_00684ad0(&dir, &dir, qrand());
    NuVecRotateX(&dir, &dir, qrand());
    vel = &dir;
  }
  HatAddPart params = Default_ADDPART;
  params.f14 = DAT_008514cc;
  params.f18 = DAT_008514cc;
  params.gravity = DAT_00854284;
  params.matrix = mtx;
  params.velocity = vel;
  params.flags = 0x42d2;
  params.special = *(char **)(o->f1574 + 0x24) + 0x14;
  params.time_step = FRAMETIME;
  params.f48 = (void (*)(void *))FUN_0065bb40;
  params.owner_byte = *(u8 *)((char *)o + 0x259);
  params.fd4 = 0x22;
  params.f50 = FUN_005f7cc0;
  params.f58 = FUN_0065bed0;
  params.f3c = FUN_005f7bb0;
  params.f40 = FUN_005f8a10;
  char *r = (char *)AddPart(&params);
  if (r != 0)
    *(u32 *)(r + 0x240) = o->f1574;
}

// FUNCTION: LEGOBATMAN 0x0065c1e0
void HatTimerUpdate(HatObjView *o) {
  if (o->slot != DAT_009605a0)
    return;
  o->timer = o->timer - FRAMETIME;
  if (o->part != 0)
    o->part->f100 = DAT_00850fac;
  f32 a = AnimListFrame(o->model, o->anim, 0);
  f32 b = AnimListFrame(o->model, o->anim, 1);
  f32 *p = AnimPlaying(o->packet, o->anim, 1, 0);
  if ((a > 1.0f && p != 0 && *p >= a) || o->timer <= 0.0f) {
    if (o->part != 0) {
      o->f1574 = o->part->f240;
      KillPart(o->part, 2);
      o->part = 0;
    }
    if (o->timer <= 0.0f)
      o->slot = -1;
  }
  if (o->flag == 0) {
    if (b > 1.0f && p != 0 && *p >= b)
      o->flag = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0065c320
void LoseHat(GameObject_s *object) {
  if (object->hat == 0)
    return;
  i32 locator = object->p54->p24->hat_locator;
  if (locator != -1 && object->p50->locator_present[locator] != 0) {
    Unk0065c0b0(&object->locator_mtx[locator], 0, object, 1);
    object->hat = 0;
    return;
  }
  locator = object->p54->p24->hat_locator2;
  if (locator != -1 && object->p50->locator_present[locator] != 0)
    Unk0065c0b0(&object->locator_mtx[locator], 0, object, 1);
  object->hat = 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_losehat_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}
