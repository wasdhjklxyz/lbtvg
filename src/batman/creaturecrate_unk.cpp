// batman/, file unknown: CreatureCrate_Stop and its TU's NuSinApprox copy.

#include "../gameapi/gameapi_types.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0043a820
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0043a930
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0043a950
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i16 FindGameDebris(void *page, char *name);
void AddGameDebris(void *page, i32 id, nuvec_s *pos);
i32 PARTLookupType(char *name);
void AddFiniteShotPART(i32 type, nuvec_s *pos, i32 count);
void GameCam_Judder(GAMECAMERA_s *cam, f32 amount, i32 a, nuvec_s *pos);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

// Body in nutrig_unk.h: a static that every user TU gets its own copy of.
// FUNCTION: LEGOBATMAN 0x0043a870
static f32 NuSinApprox(i32 angle);

// Keeps the static NuSinApprox copy alive until its real caller is matched.
f32 Unk_CreatureCrate_NuSinApproxUser(i32 angle) { return NuSinApprox(angle); }

// FUNCTION: LEGOBATMAN 0x0043a980
void CreatureCrate_Stop(PART_s *part) {
  GameObject_s *obj = part->objd4;
  if (obj) {
    i16 debris = FindGameDebris(g_unk00960894->p138, "CRATE_POP");
    if (debris != -1)
      AddGameDebris(g_unk00960894->p138, debris, &part->pos);
    i32 type = PARTLookupType("CRATE_PART");
    if (type != -1)
      AddFiniteShotPART(type, &part->pos, 1);
    obj->flags1fc |= 0x1000;
    obj->b3ce = 2;
    GameAudio_PlaySfx(0x83, &part->pos, 0, 0);
    GameCam_Judder(g_unk0095f624, 0.1f, 0, 0);
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_creaturecrate_unk(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct CC_AddPart_s {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  void *obj;
  u32 pad10;
  f32 f14;
  f32 f18;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30;
  void *fn34;
  u32 pad38[(0x50 - 0x38) / 4];
  void *fn50;
  u32 pad54;
  void *fn58;
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;
  u32 pada0[(0xd8 - 0xa0) / 4];
};
struct CC_Part_s {
  u8 pad0[0x1b4];
  u32 f1b4;
  u8 pad1b8[0x1d8 - 0x1b8];
  u32 f1d8;
  u8 pad1dc[0x21c - 0x1dc];
  f32 f21c;
  u8 pad220[0x228 - 0x220];
  u32 f228;
};
struct CC_Obj_s {
  u8 pad0[0x80];
  nuvec_s v80;
  u8 pad8c[0x1fc - 0x8c];
  u32 f1fc;
  u8 pad200[0x3ce - 0x200];
  u8 b3ce;
};
extern CC_AddPart_s Default_ADDPART;
extern i32 g_unk00936e34;
extern f32 g_unk008514cc;
extern f32 FRAMETIME;
extern "C" void g_unk004025f4(void);
extern "C" void g_unk0040162c(void);
extern "C" void g_unk004018c0(void);
CC_Part_s *AddPart(CC_AddPart_s *part);
u32 ObjHitObj_Flags(void *obj);
int NuSpecialExistsFn(nuhspecial_s *sp);
void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);

// STUB: LEGOBATMAN 0x0043ab10
void CreateCrateDebrisPart(CC_Obj_s *obj, f32 y_offset, f32 arg3) {
  nuvec_s zero;
  i32 offset;
  numtx_s mtx;
  CC_AddPart_s part;
  CC_Part_s *p;
  zero.x = 0.0f;
  zero.y = 0.0f;
  zero.z = 0.0f;
  offset = (g_unk00936e34 ? 0xb4 : 0xcd) << 4;
  if (NuSpecialExistsFn(
          (nuhspecial_s *)((u8 *)g_unk00960894->p2b04 + offset))) {
    NuMtxSetTranslation(&mtx, &obj->v80);
    mtx.m31 += y_offset;
    part = Default_ADDPART;
    part.f14 = g_unk008514cc;
    part.f18 = g_unk008514cc;
    part.matrix = &mtx;
    part.velocity = &zero;
    part.time_step = FRAMETIME;
    part.gravity = -2.0f;
    part.special = (nuhspecial_s *)((u8 *)g_unk00960894->p2b04 + offset);
    part.flags = 0x313;
    part.obj = obj;
    part.fn58 = (void *)g_unk004025f4;
    part.fn34 = (void *)g_unk0040162c;
    part.fn50 = (void *)g_unk004018c0;
    p = AddPart(&part);
    if (p != 0) {
      p->f228 = ObjHitObj_Flags(obj);
      if (arg3 <= 0.0f) {
        p->f1b4 = 0;
        p->f1d8 = 0;
        arg3 = 0.0f;
      }
      p->f21c = arg3;
      obj->f1fc &= ~0x1000;
      obj->b3ce = 3;
    }
  }
}

struct PTH_Tab_s {
  char pad0[4];
  u32 f4;
};
struct PTH_P50_s {
  char pad0[8];
  PTH_Tab_s **p8;
  void **pc;
};
struct PTH_Obj_s {
  char pad0[0x50];
  PTH_P50_s *p50;
  char pad54[0x58 - 0x54];
  i16 s58;
  i16 s5a;
  char pad5c[0x80 - 0x5c];
  f32 x80;
  char pad84[4];
  f32 z88;
  char pad8c[0x246 - 0x8c];
  i16 s246;
  char pad248[0x98c - 0x248];
  f32 f98c;
  char pad990[0x9a8 - 0x990];
  PTH_Obj_s *p9a8;
  char pad9ac[0x9d0 - 0x9ac];
  i16 s9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[0x1158 - 0x9dc];
  PTH_Obj_s *p1158;
  char pad115c[0x131c - 0x115c];
  u8 b131c;
  char pad131d[0x140c - 0x131d];
  u32 f140c;
  char pad1410[0x1418 - 0x1410];
  u32 f1418;
  char pad141c[0x15b0 - 0x141c];
  i16 s15b0;
};

struct ANIMPACKET_s;
void SetFlicker(GameObject_s *object, float duration);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 flag);

// STUB: LEGOBATMAN 0x0043c900
void PlayerTakeHit(GameObject_s *obj, GameObject_s *att) {
  PTH_Obj_s *object = (PTH_Obj_s *)obj;
  PTH_Obj_s *attacker = (PTH_Obj_s *)att;
  i32 animation;
  i32 n;
  i32 list[8];
  i32 state;
  if (*(u8 *)&((char *)object)[0x1fc] & 0x80) {
    return;
  }
  u8 variant = object->b131c;
  animation = -1;
  n = 0;
  if (variant == 1) {
    if (object->p50->pc[0x3e] != 0) {
      animation = 0x3e;
    }
  }
  if (variant != 1) {
    u32 mask;
    PTH_P50_s *p;
    void *a;
    void *b;
    void *c;
    void *d;
    if (attacker != 0 && attacker->b9db == 0x26 && attacker->p9a8 == object) {
      mask = attacker->p50->p8[attacker->s9d0]->f4 & 0x1c000000;
    } else {
      mask = 0;
    }
    p = object->p50;
    a = p->pc[0x3d];
    if (a != 0 && (mask == 0 || (p->p8[0x3d]->f4 & mask & 0x1c000000))) {
      list[n++] = 0x3d;
    }
    b = p->pc[0x3e];
    if (b != 0 && (mask == 0 || (p->p8[0x3e]->f4 & mask & 0x1c000000))) {
      list[n++] = 0x3e;
    }
    c = p->pc[0x165];
    if (c != 0 && (mask == 0 || (p->p8[0x165]->f4 & mask & 0x1c000000))) {
      list[n++] = 0x165;
    }
    d = p->pc[0xb8];
    if (d != 0 && (mask == 0 || (p->p8[0xb8]->f4 & mask & 0x1c000000))) {
      list[n++] = 0xb8;
    }
    if (n <= 0) {
      if (a != 0) {
        list[n++] = 0x3d;
      }
      if (b != 0) {
        list[n++] = 0x3e;
      }
      if (c != 0) {
        list[n++] = 0x165;
      }
      if (d != 0) {
        list[n++] = 0xb8;
      }
    }
    if (n > 0) {
      animation = list[qrand() / (0xffff / n + 1)];
    }
  }
  state = object->b9db;
  if (state == g_unk0096052c) {
    SetFlicker(obj, 0.4f);
    return;
  }
  if (animation != -1 && (g_unk00960578 == -1 || (state != g_unk00960578 &&
                                                  !(object->f1418 & 0x4000)))) {
    i32 saved = object->b131c;
    f32 duration;
    if (object->b9db == 0x1b && object->p9a8 != 0 &&
        object->p9a8->b9db == 0x1c) {
      object->p9a8->b9db = (i8)0xff;
    }
    if ((object->f1418 & 0x800) ||
        (object->p1158 != 0 && (object->p1158->f1418 & 0x800))) {
      Player_ClearContext(obj, 1);
    }
    Player_ResetContexts(obj);
    object->b9db = 0x15;
    object->s9d0 = (i16)animation;
    ResetAnimPacket((ANIMPACKET_s *)((char *)object + 8), animation);
    duration = AnimDuration(object->s15b0, object->s9d0, 0.0f, 0.0f, 1);
    object->f98c = duration;
    if (duration <= 0.0f) {
      object->f98c = 1.0f;
    }
    object->b131c = (u8)saved;
    SetFlicker(obj, 0.4f);
    if (attacker != 0) {
      object->s58 = object->s5a = object->s246 = (i16)NuAtan2D(
          attacker->x80 - object->x80, attacker->z88 - object->z88);
    }
  } else {
    if (object->f140c & 0x80000000) {
      Player_ClearContext(obj, 1);
      Player_ResetContexts(obj);
    }
  }
}

// STUB: LEGOBATMAN 0x0043cd40
// does not compile yet: C2039: 'apiobj' : is not a member of 'GameObject_s'
#if 0
// from saga legoapi/items/objects/game_obj.cpp
i32 StunGameObject(GameObject_s *object, GameObject_s *attacker, float duration, i32 flags) {
    if (object->apiobj.field_0x27c != -1)
        return 0;

    void **animations = object->apiobj.character_model->model_data_b;
    i32 candidates[5];
    i32 candidate_count = 0;
    if (animations[0xa7] != 0 && animations[0xaa] != 0)
        candidates[candidate_count++] = 0xa7;
    if (animations[0xa8] != 0 && animations[0xab] != 0)
        candidates[candidate_count++] = 0xa8;
    if (animations[0xa9] != 0 && animations[0xac] != 0)
        candidates[candidate_count++] = 0xa9;

    if ((flags & 0x200) == 0) {
        if (animations[0x3d] != 0)
            candidates[candidate_count++] = 0x3d;
        if (attacker != 0 && attacker->apiobj.player_controlled && animations[0xb9] != 0)
            candidates[candidate_count++] = 0xb9;
    }

    i32 animation = 1;
    if (candidate_count != 0)
        animation = candidates[qrand() / (0xffff / candidate_count + 1)];
    if (animation == -1)
        return 0;

    object->context_animation = animation;
    const u8 saved_e31 = object->field_0xe31;
    object->external_force.z = AnimSpeed(object->apiobj.character_model, object->context_animation);
    if (object->context_animation != 0x3d && object->context_animation != 0xb9) {
        if (object->external_force.z <= 0.0f)
            object->external_force.z = 1.0f;
        else if (object->external_force.z <= 0.8f)
            object->external_force.z = 0.8f;
    }

    ResetAnimPacket(&object->apiobj.anim_packet, -1);
    Player_ClearContext(object, 1);
    Player_ResetContexts(reinterpret_cast<PLAYERPACKET_s *>(object->player_packet));
    object->character_context = 0x5a;
    object->field_0x768 = duration;
    object->field_0x7a3 = 0;

    if (attacker != 0) {
        const u16 angle = NuAtan2D(attacker->apiobj.collision_position.x - object->apiobj.collision_position.x,
                                   attacker->apiobj.collision_position.z - object->apiobj.collision_position.z);
        object->apiobj.field_0x276 = angle;
        object->apiobj.movement_facing_angle = angle;
        object->apiobj.facing_angle = angle;
    }

    const i16 stun_animation = object->context_animation;
    if (object->apiobj.character_model->model_data_b[stun_animation] != 0 &&
        (static_cast<CHARACTERANIM_s *>(object->apiobj.character_model->model_data_a[stun_animation])->flags & 2) !=
            0) {
        object->context_animation_timer = static_cast<f32>(qrand()) * (1.0f / 65535.0f) * 0.5f + 1.0f;
    } else {
        object->context_animation_timer =
            AnimDuration(object->id, stun_animation, 0.0f, 0.0f, stun_animation != 0xb9);
        if (object->context_animation_timer <= 0.0f)
            object->context_animation_timer = 0.6f;
    }

    if (attacker != 0) {
        object->apiobj.movement_facing_angle =
            NuAtan2D(-(object->apiobj.collision_position.x - attacker->apiobj.collision_position.x),
                     -(object->apiobj.collision_position.z - attacker->apiobj.collision_position.z));
    }

    object->field_0xe31 = saved_e31;
    return (object->context_animation == 0xb9) + 1;
}
#endif
