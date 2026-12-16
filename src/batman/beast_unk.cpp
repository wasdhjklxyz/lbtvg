// batman/, file unknown (between Move_CHARACTER and Move_BEAST).

#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"

void PartStop_Flickerer(PART_s *part);

// FUNCTION: LEGOBATMAN 0x004ccf20
void PartStop_Poo(PART_s *part) {
  PartStop_Flickerer(part);
  PlaySfx("lego_PLOP", &part->pos);
}

struct CHEAT_s {
  u32 pad0[4];
};

// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[];

i32 Cheat_IsOn(CHEAT_s *cheat);
i32 qrand(void);
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);

typedef struct CHARCONTEXTINFO_s {
  u8 pad0[8];
  unsigned __int64 flags; // 0x08, 0x10: the context owns the animation
} CHARCONTEXTINFO;

// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;

struct BeastView {
  u8 pad0[0x42];
  i16 anim; // 0x42
  u8 pad1[0x50 - 0x44];
  u8 *p50;
  u8 *p54;
  u8 pad2[0x112c - 0x58];
  u8 *p112c;
  u8 pad3[0x1630 - 0x1130];
  u16 a1630;
  u16 a1632;
};

// STUB: LEGOBATMAN 0x004cd5e0
static void Beast_ChooseAnim(BeastView *obj) {
  i32 *table = *(i32 **)(obj->p50 + 0xc);
  u16 a = obj->a1630;
  u16 b = obj->a1632;
  i32 has_a = table[(i16)a] != 0;
  i32 has_b = table[(i16)b] != 0;
  if (has_a) {
    if (has_b) {
      u8 *p24 = *(u8 **)(obj->p54 + 0x24);
      if ((*(f32 *)(p24 + 0xb0) + *(f32 *)(p24 + 0xac)) * 0.5 <
          *(f32 *)(obj->p112c + 0x28))
        obj->anim = b;
      else
        obj->anim = a;
    } else
      obj->anim = a;
  } else if (has_b)
    obj->anim = b;
}

struct Unk4cdfd0Anim {
  char pad0[8];
  u32 f8[1];
};
struct Unk4cdfd0Info {
  char pad0[8];
  u32 **anims;
};
struct Unk4cdfd0Obj {
  char pad0[8];
  char packet[0x48];
  Unk4cdfd0Info *info;
  char pad54[0x10f0];
  i32 f1144;
  char pad1148[0x8c];
  f32 f11d4;
  char pad11d8[0x3d8];
  u16 f15b0;
};
extern f32 FRAMETIME;
extern u16 g_unk00936454;
i32 CurrentAnim(void *packet);
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Unk4cdef0Obj {
  char pad0[0x80];
  f32 v80[3];
  char pad8c[0x94c - 0x8c];
  u32 v94c[3];
  char pad958[0x98c - 0x958];
  f32 f98c;
  char pad990[0x9db - 0x990];
  u8 b9db;
};
f32 NuVecDistSqr(void *a, void *b, void *d);
void FUN_004cdb70(Unk4cdef0Obj *o, void *p);
void FUN_004bd3b0();

struct Unk4cd9a0Obj {
  char pad0[0x80];
  f32 v80[3];
  char pad8c[0x98 - 0x8c];
  f32 v98[3];
  char padA4[0x1e8 - 0xa4];
  u64 f1e8;
  u64 f1f0;
  char pad1f8[4];
  u8 f1fc;
  char pad1fd[0x24c - 0x1fd];
  u8 b24c;
  char pad24d[0x1158 - 0x24d];
  i32 f1158;
  char pad115c[0x154c - 0x115c];
  f32 f154c;
  char pad1550[0x15c7 - 0x1550];
  i8 b15c7;
};
struct Unk4cd9a0Ent {
  char pad0[0x12c];
  i32 f12c;
};
struct Unk4cd9a0Sys {
  char pad0[8];
  Unk4cd9a0Ent *ent;
};
struct Unk4cd9a0World {
  char pad0[0x138];
  Unk4cd9a0Sys *sys;
};
extern Unk4cd9a0World *WORLD;
extern Unk4cd9a0Obj *Player[2];
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, f32 *pos, i32 a, i32 b, i32 c);
void ObjHitObj(void *a, void *b, i32 c, i32 d, i32 e, i32 f);

// STUB: LEGOBATMAN 0x004cd9a0
void FUN_004cd9a0(Unk4cd9a0Obj *obj) {
  if (obj->b15c7 > 1) {
    if (obj->f1158 != 0 && obj->b24c == 0xff) {
      u8 mask = 0x80;
      for (i32 i = 0; i < 2; i++) {
        Unk4cd9a0Obj *p = Player[i];
        if (p != 0 && (p->f1fc & mask) && p->f1158 != 0 &&
            (p->f1f0 & obj->f1e8) != 0) {
          if (0.0f < obj->f154c) {
            continue;
          }
          ObjHitObj(p, obj, 1, 1, 0, 1);
        }
      }
    }
    return;
  }
  i32 effect = WORLD->sys->ent->f12c;
  if (effect != -1) {
    i32 n = ParticlesPerSecond(5.0f, FRAMETIME);
    while (n > 0) {
      f32 r = (f32)qrand() * 1.5259021893143654e-05;
      f32 pos[3];
      pos[0] = (obj->v98[0] - obj->v80[0]) * r + obj->v80[0];
      pos[1] = (obj->v98[1] - obj->v80[1]) * r + obj->v80[1];
      pos[2] = (obj->v98[2] - obj->v80[2]) * r + obj->v80[2];
      AddVariableShotDebrisEffect(effect, pos, 1, 0, 0);
      n--;
    }
  }
}

// STUB: LEGOBATMAN 0x004cdef0
void FUN_004cdef0(Unk4cdef0Obj *obj, u32 *pos, f32 range) {
  if (pos != 0) {
    if (obj->b9db != 0x40) {
      obj->f98c = 0.0f;
    }
    obj->b9db = 0x40;
    obj->v94c[0] = pos[0];
    obj->v94c[1] = pos[1];
    obj->v94c[2] = pos[2];
  }
  if (obj->b9db == 0x40) {
    FUN_004cdb70(obj, obj->v94c);
    obj->f98c = obj->f98c + FRAMETIME;
    f32 d = NuVecDistSqr(obj->v80, obj->v94c, 0);
    if (d > range * 1.5 && obj->f98c > 3.0f) {
      obj->b9db = 0xff;
      FUN_004bd3b0();
    }
  }
}

// STUB: LEGOBATMAN 0x004cdfd0
void FUN_004cdfd0(Unk4cdfd0Obj *obj) {
  if (obj->f1144 != 0) {
    i32 anim = CurrentAnim(obj->packet);
    if (anim != -1) {
      f32 step = FRAMETIME * 5.0;
      u32 flags = obj->info->anims[anim][1];
      obj->f11d4 = SeekLinearF(obj->f11d4,
                               (flags & 0x100000)   ? 0.0f
                               : (flags & 0x200000) ? 1.0f
                                                    : 1.0f,
                               step);
    }
  } else if (obj->f15b0 == g_unk00936454) {
    obj->f11d4 = 1.0f;
  }
}

// STUB: LEGOBATMAN 0x004ce720
// does not compile yet: C2065: 'GAMEOBJECT' : undeclared identifier
#if 0
// from saga-pc legogame/move.cpp
void TractorBeamCode(GAMEOBJECT *object) {
    f32 range;
    f32 range_squared;
    i32 index;
    if (object == NULL || WORLD->area == NULL || (WORLD->area->flags & AREAFLAG_VEHICLE_AREA) == 0) {
        return;
    }
    if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) {
        return;
    }
    if (!TractorBeamEnabled && !(object->player.powerup_time > 0.0f)) {
        return;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0) {
        return;
    }
    range = object->bounds_radius * 10.0;
    range_squared = range * range;
    for (index = 0; index < HIGHGAMEOBJECT; ++index) {
        GAMEOBJECT *candidate = &Obj[index];
        NUVEC direction;
        f32 distance;
        f32 collision_range;
        f32 collision_squared;
        if (candidate == NULL || (candidate->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 ||
            (candidate->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
            (candidate->character_data->model_flags & CHARACTER_MODEL_BADDIE) == 0 ||
            (candidate->flags_ef8_word & APIOBJECT_TRENCH_BADDIE) != 0 || (candidate->portal_flags & APIOBJECT_BOSS) != 0 ||
            candidate->player_index != -1 || candidate->ground_flags != 0) {
            continue;
        }
        distance = NuVecDistSqr(&candidate->collision_position, &object->collision_position, &direction);
        collision_range = candidate->bounds_radius + object->bounds_radius;
        collision_squared = collision_range * collision_range;
        if (distance <= collision_squared) {
            ObjHitObj(NULL, candidate, -1, 0, 0, 1);
            NewRumble(object->player.pad->bound_pad, 0.5f, 0);
            NewBuzz(object->player.pad->bound_pad, 0.1f, 0);
            continue;
        }
        if (range_squared > distance) {
            u16 z;
            u16 y;
            f32 seek_rate;
            GetRotationAngles(&direction, &z, &y);
            AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[128].effect, &object->position, 90, FRAMETIME, z, y, NULL);
            seek_rate = (1.0 + NuTrigTable[(i32)((1.0 - distance / range_squared) * 16384.0 + 32768.0 + 0x4000) >> 1 & 0x7fff]) * 25.0;
            NuVecNeg(&direction, &direction);
            NuVecAdd(&direction, &direction, &object->velocity);
            SeekVec(&candidate->velocity, &candidate->velocity, &direction, seek_rate);
            direction.x = 1.0e9f;
            direction.y = 1.0e9f;
            direction.z = 1.0e9f;
            DisorientateCode(candidate, &direction, range);
        }
    }
    PlaySfx("env_tractorbeam_lp", &object->collision_position);
}
#endif

// from saga legoapi/characters/motion/gameanim.cpp
// FUNCTION: LEGOBATMAN 0x004cf7c0
void Animate_CANNON(GameObject_s *obj) {
  if ((CInfo[obj->b9db].flags & 0x10) != 0)
    obj->requested_anim = obj->s9d0;
  else
    obj->requested_anim = obj->s162c;
}

// FUNCTION: LEGOBATMAN 0x004cf810
void Animate_DEFAULT(GameObject_s *obj) { obj->requested_anim = obj->s162c; }

struct Unk4cfe00Info {
  char pad0[0x28];
  f32 f28;
  char pad2c[0x5a - 0x2c];
  u8 b5a;
};
void FUN_0040207c(GameObject_s *obj);

struct MoveUnk4cc9f0Obj {
  void Update();
};
struct Unk4cfe00Info;
i32 Unk005cfd70(char *obj);
i32 FUN_004cab90(void);
struct Unk4cfbb0Sub {
  char pad0[0x14];
  i32 f14;
};
struct Unk4cfbb0Res {
  char pad0[0xc];
  Unk4cfbb0Sub *p;
};

// STUB: LEGOBATMAN 0x004cfbb0
void FUN_004cfbb0(GameObject_s *obj) {
  if ((CInfo[obj->b9db].flags & 0x10) != 0) {
    obj->requested_anim = obj->s9d0;
    return;
  }
  if (obj->b9db == 0x1e &&
      (*(Unk4cfbb0Res **)((char *)obj + 0x50))->p->f14 != 0) {
    obj->requested_anim = 5;
    return;
  }
  ((MoveUnk4cc9f0Obj *)obj)->Update();
  if (Unk005cfd70((char *)obj) != 0) {
    obj->requested_anim = 5;
    FUN_004cab90();
  } else {
    if (obj->requested_anim != 5) {
      Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x112c);
      if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
        Beast_ChooseAnim((BeastView *)obj);
      }
    }
    FUN_004cab90();
  }
}

// FUNCTION: LEGOBATMAN 0x004cfe00
void Animate_SpecialHalf(GameObject_s *obj) {
  Unk4cfe00Info *info;
  obj->requested_anim = obj->s162c;
  info = *(Unk4cfe00Info **)((char *)obj + 0x112c);
  if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
    obj->requested_anim = *(u16 *)((char *)obj + 0x1630);
  }
  FUN_0040207c(obj);
}

// FUNCTION: LEGOBATMAN 0x004cfe50
void Cheat_SpecialHits(float damage, nuvec_s *position) {
  char *hits[14] = {"Pow!",   "Smack!", "Bing!",   "KaPow!", "Krakt!",
                    "Zowie!", "Clank!", "Crunch!", "Zap!",   "Slap!",
                    "Zoink!", "Splat!", "Biff!",   "Crack!"};
  if (damage != 0.0f && Cheat_IsOn(&g_unk00936f10[8]))
    AddGameMessage(hits[qrand() / (0xffff / 14 + 1)], position, 0.0f, 0, 2.0f,
                   0xff, 0xff, 0xff, 0x47, 0.2f);
}
