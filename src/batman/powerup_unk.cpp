// batman/, file unknown: power-up pickups (0x0048d650).

#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0048b650
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0048b6a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0048b760
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0048b780
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;

extern struct nuvec_s g_unk009c59e4;
void NuVecAdd(struct nuvec_s *out, struct nuvec_s *a, struct nuvec_s *b);

i32 qrand(void);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);
extern f32 FRAMETIME;
extern i32 VehicleArea;
extern i32 g_unk00960a28;
extern i16 g_unk00960a2c[];

// FUNCTION: LEGOBATMAN 0x0048b7b0
void FUN_0048b7b0(char *world, nuvec_s *pos) {
  if (VehicleArea == 0) {
    if (ParticlesPerSecond(10.0f, FRAMETIME) > 0) {
      AddGameDebris(*(void **)(world + 0x138),
                    g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)], pos);
    }
  }
}

void ConstantRumble(void *obj, f32 a, f32 b);

struct Unk0048d800World;
extern Unk0048d800World *WORLD;
struct Unk48b910Msg {
  char *text;
  void *position;
  void *target;
  f32 scale;
  f32 target_scale;
  u32 pad14[2];
  u32 w1c;
  f32 delay;
  u32 pad24;
  u32 pad28;
  void *p2c;
  u32 pad30[4];
  u32 pad40[4];
};
struct Unk48b910Vec {
  f32 x, y, z;
};
extern Unk48b910Msg AddGameMsg_Default;
extern f32 g_unk00943814, STATSPOSY;
extern f32 g_unk00851108, g_unk00851124;
f32 FUN_00507640(i32 a);
void *AddGameMsg(Unk48b910Msg *m);

// STUB: LEGOBATMAN 0x0048b910
static void FUN_0048b910(i32 flag) {
  Unk48b910Vec v;
  Unk48b910Msg msg;
  v.x = flag ? g_unk00943814 : -g_unk00943814;
  v.y = FUN_00507640(flag) + STATSPOSY;
  v.z = 1.0f;
  msg = AddGameMsg_Default;
  msg.target = &v;
  msg.scale = 0.6f;
  msg.target_scale = 0.0f;
  msg.w1c = 0x20;
  msg.delay = 0.3f;
  *(i16 *)((char *)&msg + 0x26) = 0x23;
  msg.p2c = (void *)(*(char **)((char *)WORLD + 0x2b04) + 0x230);
  AddGameMsg(&msg);
}

// FUNCTION: LEGOBATMAN 0x0048bc50
void PowerupTimerTick(char *obj) {
  if (*(f32 *)(obj + 0x1278) > 0.0f) {
    f32 t = *(f32 *)(obj + 0x1278) - FRAMETIME;
    *(f32 *)(obj + 0x1278) = t;
    if (t <= 0.0f) {
      GameAudio_PlaySfx(0x75, 0, 0, 0);
      return;
    }
    GameAudio_PlaySfx(0x74, 0, 0, 0);
    ConstantRumble(obj, (f32)((qrand() * (f64)(1.0f / 65535.0f)) * 0.5), 0.0f);
  }
}

struct Unk0048d210Mtx {
  f32 m[16];
};
struct Unk0048d210Vec {
  f32 x, y, z;
};
struct Unk0048d210Obj {
  char pad0[0x100];
  f32 f100;
  char pad104[0x148 - 0x104];
  u32 flags148;
  char pad14c[4];
  char special150[4];
};
extern f32 g_unk0093e5b4;
extern f32 g_unk0093e5bc;
void NuMtxPreScale(Unk0048d210Mtx *m, Unk0048d210Vec *s);
i32 NuSpecialDrawAt(void *sp, Unk0048d210Mtx *mtx);

void FUN_0048be60(i32 id, void *p);

struct Unk0048d800World;
extern Unk0048d800World *WORLD;
struct Unk48be60Tbl {
  char pad0[8];
  i32 *ids;
};
struct Unk48be60Plr {
  char pad0[0x7c];
  u32 flags;
};
struct Unk48be60World {
  char pad0[0x130];
  Unk48be60Plr *player;
  char pad134[4];
  Unk48be60Tbl *tbl;
};
extern f32 g_unk0093e344;
extern "C" void AddVariableShotDebrisEffect(i32 effect, f32 time, i32 count,
                                            i32 a, i32 b);

// STUB: LEGOBATMAN 0x0048be60
static void Unk48be60(i32 id) {
  Unk48be60World *W = (Unk48be60World *)WORLD;
  i32 effect = W->tbl->ids[id * 5];
  if (effect != -1) {
    f32 rate;
    if (W->player != 0 && (W->player->flags & 0x104) == 4) {
      rate = g_unk0093e344 * 0.5;
    } else {
      rate = g_unk0093e344;
    }
    f32 t = FRAMETIME;
    i32 n = ParticlesPerSecond(rate, t);
    if (n > 0) {
      AddVariableShotDebrisEffect(effect, t, n, 0, 0);
    }
  }
}

// STUB: LEGOBATMAN 0x0048bf10
void FUN_0048bf10(void *unused, char *obj) {
  u16 f = *(u16 *)(obj + 0x18);
  if ((f & 0x10) && (f & 0x20)) {
    FUN_0048be60(0x16, obj + 8);
  }
}

extern f64 g_unk00851408;
extern f32 g_unk0093e5b8;
i32 FUN_0073c990(f32 v);

extern f32 g_unk0094381c, g_unk00943820, g_unk00943818, g_unk00851120,
    g_unk009cca80;
extern i32 g_unkaca420;
extern u8 *g_unk009c59cc;
void FUN_0048c8e0(void *);

struct WORLDINFO_s;
struct CoinMsg {
  char *text;
  void *position;
  void *target;
  f32 scale;
  f32 target_scale;
  u8 col[4];
  u32 flags;
  f32 duration;
  u32 pad20;
  i16 pad24;
  i16 icon;
  void *special;
  u32 score;
  u32 pad30[4];
  void *update_fn;
  u32 pad44;
  void *end_fn;
  u8 player_index;
  u8 pad4d[3];
};
struct CoinPickupType {
  i16 first_model_id;
  u16 score;
  char pad4[56];
};
struct CoinPlayerView {
  char pad0[0x1fc];
  u8 flags_1fc;
};
struct CoinMultPacket {
  char pad0[0xa];
  u8 multiplier;
};
struct CoinObjView {
  char pad0[0x24c];
  i8 player_index;
  char pad24d[0xb88 - 0x24d];
  CoinMultPacket *packet;
};
struct CoinWorldArea {
  char pad0[0x7c];
  u32 flags;
};
struct CoinWorldView {
  char pad0[0x130];
  CoinWorldArea *area;
  char pad134[0x2b04 - 0x134];
  char *level_objects;
};
struct CHEAT_s;
extern CoinPlayerView *g_unkab3960[2];
extern f32 DoubleScoreTime;
extern f32 g_unkacd9c4[];
extern f32 g_unk00943808, g_unk009437f0, g_unk009437f4, g_unk00943800,
    g_unk009437fc, g_unk009652c8, g_unk0096530c, g_unk009cca7c, g_unkab0848;
extern CoinPickupType g_unk0093e358[];
extern u32 g_unk009cca68;
extern i32 g_unk009c5a04, g_unk009c5a00, g_unk00960b0c;
extern char g_unk00936f10[];
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
void NewBuzz(void *pad, f32 duration, i32 mode);
void NewBuzzFrames(void *pad, i32 frames, i32 flags);
i32 Cheat_IsOn(CHEAT_s *cheat);
void PlaySfx(char *name, nuvec_s *position);
i32 CoinsGoToMainTotal(void);
void ScoreMultiplier_IncrementMultiplier(void *obj, i32 a, i32 b, f32 c);
void GameMsg_DrawAdjustNewPos_CoinToTotal(void *);
void EndScoreMessage(void *);

// STUB: LEGOBATMAN 0x0048c2e0
void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position,
                             i32 type_index, i32 model_variant,
                             GameObject_s *object, i32 ignored) {
  i32 player_index;
  i32 player0_active;
  i32 player1_active;
  i32 main_total;
  i32 model_id;
  i32 multiplier;
  Unk48b910Vec target;
  f32 target_scale;
  CoinMsg message;
  char text[8];
  Unk48b910Vec tp;
  if (object != 0) {
    player_index = ((CoinObjView *)object)->player_index;
  } else {
    player0_active =
        g_unkab3960[0] != 0 && (g_unkab3960[0]->flags_1fc & 0x80) != 0;
    player1_active =
        g_unkab3960[1] != 0 && (g_unkab3960[1]->flags_1fc & 0x80) != 0;
    if (player0_active && player1_active) {
      player_index = qrand() / 32768;
    } else if (player0_active) {
      player_index = 0;
    } else if (player1_active) {
      player_index = 1;
    } else {
      return;
    }
  }
  if (player_index != 0 && player_index != 1) {
    return;
  }
  switch (type_index) {
  case 2:
  case 3:
    if (object != 0) {
      if (((CoinWorldView *)world)->area != 0 &&
          (((CoinWorldView *)world)->area->flags & 0x104) == 4) {
        NewBuzzFrames(**(void ***)((char *)object + 0x112c), 1, 0);
      } else {
        NewBuzz(**(void ***)((char *)object + 0x112c), 0.1f, 0);
      }
    }
    break;
  }
  if (DoubleScoreTime > 0.0f || type_index == 2 || type_index == 3) {
    PlaySfx("PickupCoinB", position);
  } else {
    PlaySfx("PickupCoin", position);
  }
  if (CoinsGoToMainTotal()) {
    target.x = g_unkacd9c4[player_index];
    main_total = 1;
    target.y = g_unk00943808;
    g_unk009cca7c = (f32)(g_unk009652c8 + 1.0);
    target_scale = g_unk0096530c;
  } else {
    target.x = player_index == 1 ? g_unk009437f0 : -g_unk009437f0;
    main_total = 0;
    target.y = g_unk009437f4 + g_unk00943808;
    g_unkab0848 = (f32)(g_unk009652c8 + 1.0);
    target_scale = g_unk00943800;
  }
  target.z = 1.0f;
  model_id = g_unk0093e358[type_index].first_model_id + model_variant;
  if (model_id == -1 ||
      ((CoinWorldView *)world)->level_objects[model_id * 16 + 0xe] == 0) {
    return;
  }
  message = *(CoinMsg *)&AddGameMsg_Default;
  message.icon = (i16)model_id;
  message.special = ((CoinWorldView *)world)->level_objects + message.icon * 16;
  message.player_index = (i8)player_index;
  message.score = g_unk0093e358[type_index].score;
  multiplier = 0;
  if (object != 0 && ((CoinObjView *)object)->packet != 0) {
    i32 req = 0;
    if (g_unk009cca68 & (1 << player_index)) {
      req = ((CoinObjView *)object)->packet->multiplier > 5
                ? ((CoinObjView *)object)->packet->multiplier
                : 5;
    } else if (g_unk00960b0c != -1 &&
               Cheat_IsOn((CHEAT_s *)(g_unk00936f10 + g_unk00960b0c * 16))) {
      req = ((CoinObjView *)object)->packet->multiplier > 3
                ? ((CoinObjView *)object)->packet->multiplier
                : 3;
    } else if (((CoinObjView *)object)->packet->multiplier > 1) {
      req = ((CoinObjView *)object)->packet->multiplier;
    }
    if (req > 0) {
      if (g_unk009c5a04 == 0 && g_unk009c5a00 == 0) {
        multiplier = ((CoinObjView *)object)->packet->multiplier;
        message.score = multiplier * message.score;
        ScoreMultiplier_IncrementMultiplier(object, 1, req, 0.5f);
      } else {
        message.score = message.score + message.score;
      }
    }
    if (*(f32 *)((char *)object + 0x1278) > 0.0f) {
      message.score = message.score + message.score;
    }
  }
  if (main_total) {
    message.update_fn = (void *)GameMsg_DrawAdjustNewPos_CoinToTotal;
  }
  message.scale = g_unk009437fc * AreaPickupScale;
  message.position = position;
  message.target = &target;
  message.target_scale = target_scale;
  message.flags = 0x2012d;
  message.duration = g_unk009652c8;
  message.end_fn = (void *)EndScoreMessage;
  AddGameMsg((Unk48b910Msg *)&message);
  if (multiplier > 0) {
    NuSPrintf(text, "x%i", multiplier);
    message = *(CoinMsg *)&AddGameMsg_Default;
    message.scale = 1.5f;
    tp.x = ((nuvec_s *)position)->x;
    tp.y = (f32)(((nuvec_s *)position)->y + 0.1);
    tp.z = ((nuvec_s *)position)->z;
    message.duration = 0.25f;
    message.text = text;
    message.position = position;
    message.target = &tp;
    message.flags = 0x8057;
    if (type_index == 3) {
      message.col[0] = 0xff;
      message.col[1] = 0x5f;
      message.col[2] = 0xff;
    } else if (type_index == 2) {
      message.col[0] = 0x5f;
      message.col[1] = 0x7f;
      message.col[2] = 0xff;
    } else if (type_index == 1) {
      message.col[0] = 0xff;
      message.col[1] = 0xdf;
      message.col[2] = 0;
    } else {
      message.col[0] = message.col[1] = message.col[2] = 0xdf;
    }
    AddGameMsg((Unk48b910Msg *)&message);
  }
}

// FUNCTION: LEGOBATMAN 0x0048c970
void FUN_0048c970(nuvec_s *pos) {
  AddGameDebris(*(void **)((char *)WORLD + 0x138), (VehicleArea != 0) + 9, pos);
  GameAudio_PlaySfx(0x38, pos, 3, 0);
  i32 i = *(i32 *)((char *)WORLD + 0x124);
  if (i == -1 || !(g_unk009c59cc[i * 12 + 0x77df] & 1)) {
    Unk48b910Vec v;
    Unk48b910Msg msg;
    v.x = g_unk0094381c;
    v.y = g_unk00943820;
    v.z = 1.0f;
    msg = AddGameMsg_Default;
    *(i16 *)((char *)&msg + 0x26) = 0xb4;
    *(char **)((char *)&msg + 0x28) =
        *(char **)((char *)WORLD + 0x2b04) + 0xb40;
    msg.scale = AreaPickupScale;
    msg.target_scale = g_unk00943818;
    *(f32 *)((char *)&msg + 0x1c) = 1.0f;
    msg.position = pos;
    msg.target = &v;
    *(u32 *)((char *)&msg + 0x3c) = 0x647b60;
    *(u32 *)((char *)&msg + 0x48) = 0x48c8e0;
    *(u8 *)((char *)&msg + 0x4d) = 1;
    *(u32 *)((char *)&msg + 0x18) = 0x2112d;
    AddGameMsg(&msg);
    g_unk009cca80 = g_unk00851120;
    if (*(i32 *)((char *)WORLD + 0x124) != -1)
      g_unkaca420 = 1;
  }
}

// STUB: LEGOBATMAN 0x0048d120
void FUN_0048d120(char *o) {
  struct V3 {
    f32 x, y, z;
  };
  V3 a = *(V3 *)(o + 0xc8);
  f32 a0 = a.x, a1 = a.y, a2 = a.z;
  char *t = *(char **)(o + 0xd8);
  f32 s = 1.0f - *(f32 *)(o + 0x100) / g_unk0093e5b4;
  *(f32 *)(o + 0x30) = a0 + (*(f32 *)(t + 0x80) - a0) * s;
  f32 w = NuSinApprox(FUN_0073c990((f32)(s * g_unk00851408))) * g_unk0093e5b8;
  *(f32 *)(o + 0x34) = a1 + (*(f32 *)(t + 0x84) - a1) * s + w;
  *(f32 *)(o + 0x38) = a2 + (*(f32 *)(t + 0x88) - a2) * s;
}

// FUNCTION: LEGOBATMAN 0x0048d210
i32 FUN_0048d210(Unk0048d210Obj *o) {
  Unk0048d210Vec v;
  v.x = (1.0f - o->f100 / g_unk0093e5b4) * g_unk0093e5bc;
  if (v.x > 0.0f) {
    Unk0048d210Mtx m = *(Unk0048d210Mtx *)o;
    v.z = v.x;
    v.y = v.x;
    NuMtxPreScale(&m, &v);
    if (NuSpecialDrawAt(o->special150, &m)) {
      o->flags148 |= 0x600;
    }
  }
  return 0;
}

struct Unk48d2c0Add {
  u32 pad0;
  void *matrix;
  void *velocity;
  u32 padc[(0x14 - 0xc) / 4];
  f32 f14;
  f32 f18;
  f32 gravity;
  u32 pad20;
  void *special;
  u32 f28;
  u32 flags;
  u32 pad30;
  u32 f34;
  u32 pad38;
  void *f3c;
  void *f40;
  u32 pad44[(0x4c - 0x44) / 4];
  u32 f4c;
  void *f50;
  u32 pad54[(0x58 - 0x54) / 4];
  void *f58;
  u32 pad5c[(0x98 - 0x5c) / 4];
  f32 f98;
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8[(0xd0 - 0xb8) / 4];
  f32 fd0;
  u32 padd4;
};
struct Unk48d2c0World {
  char pad0[0x2b04];
  char *f2b04;
};
extern Unk48d2c0Add Default_ADDPART;
extern f32 g_unk0093e53c;
extern f32 g_unk0093e55c;
extern f32 g_unk00850fac;
extern f32 AreaPickupGravity;
void *WorldInfo_CurrentlyActive(void);
void *AddPart(Unk48d2c0Add *part);

// FUNCTION: LEGOBATMAN 0x0048d2c0
void FUN_0048d2c0(void *a, void *b, f32 c, f32 d) {
  Unk48d2c0Add p;
  Unk48d2c0World *w = (Unk48d2c0World *)WorldInfo_CurrentlyActive();
  p = Default_ADDPART;
  p.f14 = g_unk0093e53c * 4.0;
  p.f18 = 4.0 * g_unk0093e55c;
  p.matrix = a;
  p.velocity = b;
  p.f28 = 0x6c;
  p.special = w->f2b04 + 0x6c0;
  p.gravity = AreaPickupGravity;
  if (p.gravity == 0.0f) {
    p.fade_time = g_unk00850fac;
  } else {
    p.f50 = (void *)0x5f7cc0;
  }
  p.f98 = d;
  p.f40 = (void *)0x5f8a00;
  if (VehicleArea == 0) {
    p.f40 = (void *)0x5f8a10;
  }
  p.f58 = (void *)0x401ac3;
  p.f4c = 0;
  p.flags = 0x256;
  if (p.gravity == 0.0f) {
    p.f34 = 0x48cf80;
  }
  p.time_step = FRAMETIME;
  p.fd0 = c;
  char *r = (char *)AddPart(&p);
  if (r != 0) {
    *(u16 *)(r + 0x13e) = qrand();
    *(u8 *)(r + 0x216) = 3;
    *(f32 *)(r + 0x224) = NuSinApprox(0x4000) * 4.0;
  }
}

// FUNCTION: LEGOBATMAN 0x0048d460
void AddOffsetToVec80(char *obj) {
  struct nuvec_s *v = (struct nuvec_s *)(obj + 0x80);
  NuVecAdd(v, &g_unk009c59e4, v);
}

struct Unk0048d800Mtx;
struct PART_s;
void PartStop_Flickerer(PART_s *part);
i32 FUN_005f7d00(Unk0048d800Mtx *m);
void FUN_00401a0a(void);
void FUN_00636080(void);
void FUN_005f8a00(void);
void FUN_005f8a10(void);
void FUN_0048cf80(void);
i32 FUN_006338d0(void *o);
extern f32 g_unk0093e488;
extern f32 g_unk0093e4a8;

// FUNCTION: LEGOBATMAN 0x0048d480
void FUN_0048d480(void *a, void *b, void *c, f32 d, f32 e) {
  Unk48d2c0Add p;
  Unk48d2c0World *w = (Unk48d2c0World *)WorldInfo_CurrentlyActive();
  if (a == 0) {
    return;
  }
  p = Default_ADDPART;
  p.f14 = g_unk0093e488 * d;
  p.f18 = d * g_unk0093e4a8;
  p.gravity = AreaPickupGravity;
  p.matrix = b;
  p.velocity = c;
  p.f28 = 0xaa;
  p.special = w->f2b04 + 0xaa0;
  p.f98 = e;
  p.f40 = (void *)FUN_005f8a00;
  if (VehicleArea == 0) {
    p.f40 = (void *)FUN_005f8a10;
  }
  p.f4c = (u32)FUN_00636080;
  p.f3c = (void *)FUN_00401a0a;
  p.flags = 0x256;
  if (FUN_006338d0(w) != 0 &&
      (VehicleArea != 0 ||
       !(*(u32 *)(*(char **)((char *)w + 0x130) + 0x7c) & 0x100))) {
    p.flags |= 0x400;
    p.f34 = (u32)FUN_0048d120;
    *(void **)((char *)&p + 0x10) = a;
    p.fade_time = g_unk0093e5b4;
    p.f58 = (void *)FUN_0048d210;
  } else {
    p.f50 = (void *)PartStop_Flickerer;
    p.f58 = (void *)FUN_005f7d00;
    if (p.gravity == 0.0f) {
      p.f34 = (u32)FUN_0048cf80;
    }
  }
  p.time_step = FRAMETIME;
  p.fd0 = d;
  char *r = (char *)AddPart(&p);
  if (r != 0) {
    *(u16 *)(r + 0x13e) = qrand();
  }
}

// FUNCTION: LEGOBATMAN 0x0048d650
// The early returns are written as !(mag >= lo) / !(vol > 0.0f): the
// NaN-aware `test ah, 0x41/5; jp` forms.
void PowerUp_ImpactPart(PART_s *part) {
  f32 lo = AreaPickupScale * 0.1f;
  f32 hi = AreaPickupScale * 2.5f;
  f32 mag = NuVecMag(&part->v80);
  f32 vol;
  if (mag >= hi) {
    vol = 1.0f;
  } else {
    if (!(mag >= lo))
      return;
    vol = (mag - lo) / (hi - lo);
    if (!(vol > 0.0f))
      return;
  }
  PlaySfxAndSetVolume("Gungan_BlueOrbBounce", &part->pos, vol);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_powerup_unk(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

i32 qrand(void);

extern u8 CoinTab[4];

struct Unk0048dd90Obj {
  char pad0[0x16];
  u8 v16;
  char pad17[0x25 - 0x17];
  u8 v25;
};

extern u8 g_unk0048dd90Tab[];

struct Unk0048d800Mtx {
  f32 m[16];
};
struct Unk0048d800Sub {
  char pad0[0xb30];
  char special[0xe];
  u8 drawflag;
};
struct Unk0048d800World {
  char pad0[0x2b04];
  Unk0048d800Sub *sub;
};
extern Unk0048d800World *WORLD;
i32 FUN_005f7d00(Unk0048d800Mtx *m);
i32 NuSpecialDrawAt(void *sp, Unk0048d800Mtx *mtx);

f32 NuFmod(f32 a, f32 b);
void NuMtxSetRotationY(void *m, i32 a);
void NuMtxTranslate(void *m, nuvec_s *v);
void *WorldInfo_CurrentlyActive(void);
extern f32 g_unk00a96020;

struct Unk0048d720Obj {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x13e - 0x3c];
  u16 f13e;
};

// FUNCTION: LEGOBATMAN 0x0048d720
void FUN_0048d720(Unk0048d720Obj *o) {
  nuvec_s pos = o->pos;
  o->f13e = (u16)(i32)(NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
  NuMtxSetRotationY(o, o->f13e);
  NuMtxTranslate(o, &pos);
  FUN_0048b7b0((char *)WorldInfo_CurrentlyActive(), &pos);
  PlaySfx("Grv_GuardWeaponLp", &pos);
}

// FUNCTION: LEGOBATMAN 0x0048d800
i32 FUN_0048d800(Unk0048d800Mtx *m) {
  i32 r = FUN_005f7d00(m);
  if (r != 0) {
    if (WORLD->sub->drawflag != 0) {
      Unk0048d800Mtx tmp = *m;
      NuSpecialDrawAt(WORLD->sub->special, &tmp);
    }
  }
  return r;
}

u32 GizmoPickups_TotalScore(void *world);
u32 GizmoBlowups_TotalScore(void *world);
u32 GizBuildIts_TotalScore(void *world);
i32 FUN_004028c4(void *world);
i32 FUN_005b9aa0(void *world);
i32 TurretSumCounts(void *world);
i32 FUN_00401aaf(void);

extern f32 g_unk0093e578;
extern f32 g_unk0093e598;
// FUNCTION: LEGOBATMAN 0x0048d870
void FUN_0048d870(void *a, void *b, f32 c, f32 d) {
  Unk48d2c0Add p;
  Unk48d2c0World *w = (Unk48d2c0World *)WorldInfo_CurrentlyActive();
  p = Default_ADDPART;
  p.f14 = g_unk0093e578 * c;
  p.f18 = g_unk0093e598 * c;
  p.gravity = AreaPickupGravity;
  p.matrix = a;
  p.velocity = b;
  p.f28 = 0xb2;
  p.special = w->f2b04 + 0xb20;
  p.f98 = d;
  p.f40 = (void *)0x5f8a00;
  if (VehicleArea == 0) {
    p.f40 = (void *)0x5f8a10;
  }
  p.f4c = 0x48d720;
  p.f3c = (void *)0x48d650;
  p.flags = 0x256;
  p.f50 = (void *)0x5f7cc0;
  p.f58 = (void *)0x48d800;
  if (p.gravity == 0.0f) {
    p.f34 = 0x48cf80;
  }
  p.time_step = FRAMETIME;
  p.fd0 = c;
  char *r = (char *)AddPart(&p);
  if (r != 0) {
    *(u16 *)(r + 0x13e) =
        (u16)(i32)(NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
  }
}

// FUNCTION: LEGOBATMAN 0x0048da20
i32 FUN_0048da20(char *world, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5,
                 i32 *o6, i32 *o7) {
  i32 total = GizmoPickups_TotalScore(world);
  if (o1)
    *o1 = total;
  i32 v = GizmoBlowups_TotalScore(world);
  total += v;
  if (o2)
    *o2 = v;
  v = GizBuildIts_TotalScore(world);
  total += v;
  if (o3)
    *o3 = v;
  v = FUN_004028c4(world);
  total += v;
  if (o4)
    *o4 = v;
  v = FUN_005b9aa0(world);
  total += v;
  if (o5)
    *o5 = v;
  v = TurretSumCounts(world);
  total += v;
  if (o6)
    *o6 = v;
  char *w = *(char **)(world + 0x130);
  v = (w && (*(u32 *)(w + 0x7c) & 0x100)) ? FUN_00401aaf() : 0;
  total += v;
  if (o7)
    *o7 = v;
  return total;
}

struct PowerObjView {
  char pad0[0x54];
  char *p54;
  char pad58[0x68 - 0x58];
  nuvec_s v68;
  char pad74[0x1322 - 0x74];
  u8 b1322;
  char pad1323[0x15c6 - 0x1323];
  u8 b15c6;
  i8 b15c7;
};
i32 AddGameDebrisMom(void *system, i32 type, nuvec_s *position, i32 a,
                     nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NewBuzz(void *pad, f32 duration, i32);

// FUNCTION: LEGOBATMAN 0x0048db00
void FUN_0048db00(PowerObjView *obj, nuvec_s *pos) {
  nuvec_s tmp;
  if ((obj->b15c7 > 0 && obj->b15c7 < obj->b15c6) ||
      (obj->b15c7 > 0 && obj->b15c7 < obj->b15c6)) {
    obj->b15c7++;
  }
  if (obj->b1322 < 4) {
    obj->b1322++;
  }
  if (*(u32 *)(obj->p54 + 4) & 0x2000) {
    NuVecScale(&tmp, &obj->v68, 0.5f);
    AddGameDebrisMom(*(void **)((char *)WORLD + 0x138), 10, pos, 15, &tmp);
  } else {
    AddGameDebris(*(void **)((char *)WORLD + 0x138), 9, pos);
  }
  GameAudio_PlaySfx(0x3a, pos, 0, 0);
  NewBuzz(**(void ***)((char *)obj + 0x112c), 0.1f, 0);
}

extern char *Player[2];
extern u8 *Part;
extern i32 MAXPARTS;
extern u8 *g_unk009c59cc;
extern i8 *g_unk00936e68;
extern i32 g_unk009c59d4;
struct CHEAT_s;
extern CHEAT_s g_unk00937260;
i32 Cheat_IsOn(CHEAT_s *cheat);

// STUB: LEGOBATMAN 0x0048dc20
i32 FUN_0048dc20(void) {
  i32 a = 0;
  i32 total = 0;
  char *p = Player[0];
  if (p != 0 && p[0x257] == 0) {
    i32 c = (u8)p[0x15c6];
    if (c > 0) {
      a = c - (i8)p[0x15c7];
      total = c;
    }
  }
  p = Player[1];
  if (p != 0 && p[0x257] == 0) {
    i32 c = (u8)p[0x15c6];
    if (c > 0) {
      a += c - (i8)p[0x15c7];
      total += c;
    }
  }
  if (total == 0) {
    return 0;
  }
  if (a > 0) {
    i32 n = MAXPARTS;
    if (n > 0) {
      u8 *part = Part + 0x142;
      do {
        if ((part[6] & 1) && *(u16 *)part == 0xaa) {
          a--;
        }
        part += 0x250;
        n--;
      } while (n != 0);
    }
  }
  u8 lvl = g_unk009c59cc[1];
  i32 t = 8;
  if (lvl > 5) {
    t = 9;
  }
  a += t - lvl;
  if (a > total) {
    a = total;
  } else if (a < 0) {
    a = 0;
  }
  i32 r = (a << 16) / total;
  if (Cheat_IsOn(&g_unk00937260)) {
    i32 m = *(i8 *)(g_unk00936e68 + (g_unk009c59d4 * 4 + 1));
    if (m == 1) {
      r = r / 2;
      i32 q;
      q = qrand();
      return q < r;
    }
    if (m == -1) {
      r += r;
    }
  }
  return qrand() < r;
}

// FUNCTION: LEGOBATMAN 0x0048dd90
void FUN_0048dd90(i32 id, Unk0048dd90Obj *o) {
  if ((u32)(id - 0x96) <= 3) {
    o->v25 = 0;
    o->v16 = (u8)(id - 0x96);
  } else if ((u32)(id - 0x9e) <= 3) {
    o->v25 = 1;
    o->v16 = (u8)(id - 0x9e);
  } else if ((u32)(id - 0xa6) <= 3) {
    o->v25 = 2;
    o->v16 = (u8)(id - 0xa6);
  } else {
    o->v25 = 3;
    o->v16 = (u8)(id - 0xb8);
  }
  u8 n = g_unk0048dd90Tab[o->v25 * 0x3c];
  if (n > 0) {
    o->v16 = (u8)(o->v16 % n);
  } else {
    o->v16 = 0;
  }
}

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048de30
i32 GetRandomCoinType() { return CoinTab[qrand() / 16384]; }

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048de50
extern "C" i32 IsACoinType(i32 type) {
  i32 i;
  for (i = 0; i < 4; ++i) {
    if (CoinTab[i] == type) {
      return 1;
    }
  }
  return 0;
}

struct CHEAT_s;
extern CHEAT_s g_unk00937260;
extern i32 BonusArea;
extern f32 DoubleScoreTime;
extern i8 *g_unk00936e68;
extern i32 g_unk009c59d4;
extern "C" i32 Player_HasInvincibility(GameObject_s *object);
i32 Cheat_IsOn(CHEAT_s *cheat);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
i32 FUN_006338d0(void *o);
struct Unk0048df00Obj {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    struct {
      char pad0[0x13c];
      u32 flags;
    } *p24;
  } *p54;
  char pad58[0xb88 - 0x58];
  u32 *pb88;
};

// FUNCTION: LEGOBATMAN 0x0048df00
u32 FUN_0048df00(Unk0048df00Obj *obj, i32 type) {
  if (Player_HasInvincibility((GameObject_s *)obj) != 0) {
    return 0;
  }
  if (obj->p54->p24->flags & 0x8000) {
    return 0;
  }
  if (obj->pb88 == 0) {
    return 0;
  }
  i32 half = FUN_006338d0(WORLD);
  u32 amount;
  switch (type) {
  case 1:
    amount = 0x7d0 + (BonusArea != 0 ? 0x59d8 : 0);
    break;
  case 2:
    amount = 0x3e8 + (BonusArea != 0 ? 0x2cec : 0);
    break;
  default:
    amount = 0;
    break;
  }
  if (Cheat_IsOn(&g_unk00937260)) {
    i32 m = g_unk00936e68[g_unk009c59d4 * 4];
    if (m == 1) {
      amount += amount;
    } else if (m == -1) {
      amount >>= 1;
    }
  }
  if (half != 0) {
    amount >>= 1;
  }
  i32 rem = (i32)(amount - amount / 10 * 10);
  if (rem > 0) {
    amount -= rem;
  }
  if (amount > *obj->pb88) {
    amount = *obj->pb88;
    *obj->pb88 = 0;
  } else if (amount > 0) {
    *obj->pb88 -= amount;
  }
  if (Cheats_CheckFlags(0x7c) != 0 || DoubleScoreTime > 0.0f) {
    amount = 0;
  }
  if (half != 0) {
    amount = 0;
  }
  return amount;
}

struct PupPickupView {
  char pad0[8];
  char position[14];
  unsigned char model_variant;
};
void GizmoPickup_CollectCoin(void *world, void *pos, int type, int variant,
                             void *object, int flags);

// FUNCTION: LEGOBATMAN 0x0048e400
void Pup_CollectCoin(void *world, PupPickupView *pickup, int type, void *object,
                     int flags) {
  GizmoPickup_CollectCoin(world, &pickup->position, type, pickup->model_variant,
                          object, flags);
}

extern unsigned char DAT_0093e5a0[4];
struct Vec3Tmp {
  float x, y, z;
};
void FUN_005f7f40(Vec3Tmp *out, int a, float f);
void FUN_00401217(int a, int b, Vec3Tmp *v, float f1, float f2, int c);

extern char *Player[2];
extern i32 netclient;
extern "C" void FUN_00401de8(i32 a, void *out);

// FUNCTION: LEGOBATMAN 0x0048e510
void FUN_0048e510(char *obj) {
  char buf[0x2c];
  if (netclient == 0 && (*(u32 *)(obj + 0x148) & 0x200)) {
    char *p = Player[0];
    i32 ea = p && (p[0x1fc] & 0x80);
    i32 eb = Player[1] && (Player[1][0x1fc] & 0x80);
    if (ea) {
      if (eb) {
        p = Player[qrand() / 0x8000];
      }
    } else if (eb) {
      p = Player[1];
    } else {
      return;
    }
    if (p) {
      FUN_00401de8(*(i16 *)(obj + 0x142), buf);
      GizmoPickup_CollectCoin(WORLD, obj + 0x30, *(u8 *)(buf + 0x25),
                              *(u8 *)(buf + 0x16), p, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0048ee10
void FUN_0048ee10(unsigned char *counts, int a2, int a3, float f4, float f5,
                  float f6) {
  for (int i = 0; i < 4; i++) {
    int idx = DAT_0093e5a0[i];
    for (int j = 0; j < counts[idx]; j++) {
      Vec3Tmp v;
      FUN_005f7f40(&v, a2, f4);
      FUN_00401217(idx, a3, &v, f5, f6, 1);
    }
  }
}
