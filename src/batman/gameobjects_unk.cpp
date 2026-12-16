// batman/gameobjects_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004a3530
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004a33f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004a34b0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004a34d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004a3500
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);

struct __declspec(align(16)) NUVEC4 {
  f32 x, y, z, w;

  NUVEC4() {}
  NUVEC4(const nuvec_s &v);
  f32 Length() const;
  nuvec_s operator-(const NUVEC4 &o) const;
};

// FUNCTION: LEGOBATMAN 0x004a3570
NUVEC4::NUVEC4(const nuvec_s &v) {
  f32 vy = v.y;
  f32 vz = v.z;
  x = v.x;
  y = vy;
  z = vz;
  w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004a35b0
f32 NUVEC4::Length() const { return NuFsqrt(x * x + y * y + z * z); }

// FUNCTION: LEGOBATMAN 0x004a35f0
nuvec_s NUVEC4::operator-(const NUVEC4 &o) const {
  NUVEC4 a;
  nuvec_s out;
  out.x = x - o.x;
  out.y = y - o.y;
  out.z = z - o.z;
  a.x = out.x;
  return out;
}

#if 0
#include "../gameapi/gameobject_unk.h"

struct GAMECHARACTERDATA_s {
    MAKELAYERLISTFN make_layer_list; // 0x00
    GAMECHARACTERLAYER_s *layers;    // 0x04
    union {
        u32 field_0x08;
        i8 *layer_lookup;
    };
    f32 field_0x0c;
    f32 field_0x10;
    union {
        f32 field_0x14;
        f32 tiptoe_speed;
    };
    union {
        f32 field_0x18;
        f32 walk_speed;
    };
    union {
        f32 movement_speed;
        f32 run_speed; // 0x1c, ordinary directional top speed
    };
    union {
        f32 field_0x20;
        f32 backwards_speed_multiplier;
    };
    union {
        f32 field_0x24;
        f32 gravity;
    };
    f32 field_0x28;
    union {
        f32 field_0x2c;
        f32 jump_speed;
    };
    union {
        f32 field_0x30;
        f32 jump_duration;
    };
    union {
        f32 field_0x34;
        f32 jump_height;
    };
    union {
        f32 field_0x38;
        f32 second_jump_speed;
    };
    union {
        f32 field_0x3c;
        f32 second_jump_duration;
    };
    union {
        f32 field_0x40;
        f32 second_jump_height;
    };
    union {
        f32 field_0x44;
        f32 velocity_seek_rate;
    };
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    f32 viewdistance;  // 0x64
    f32 heardistance;  // 0x68
    f32 maxviewheight; // 0x6c
    f32 minviewheight; // 0x70
    union {
        f32 field_0x74;
        f32 turn_rate;
    };
    f32 field_0x78;
    f32 field_0x7c;
    f32 field_0x80;
    f32 field_0x84;
    f32 field_0x88;
    f32 field_0x8c;
    u32 flags_090;
    union {
        u32 field_0x94;
        u8 flags_094[4];
    };
    union {
        u32 field_0x98;
        u8 flags_098[4];
    };
    u32 layer_mask_special; // 0x9c
    u32 layer_mask;         // 0xa0, high-detail hierarchy render-part visibility mask
    u32 layer_mask_medium;  // 0xa4
    u32 layer_mask_low;     // 0xa8
    u32 layer_mask_dead;    // 0xac
    u32 ride_layers_off;    // 0xb0
    f32 field_0xb4;
    f32 field_0xb8;
    union {
        f32 field_0xbc;
        f32 ai_update_distance_0;
    };
    union {
        f32 field_0xc0;
        f32 ai_update_distance_1;
    };
    union {
        u32 field_0xc4;
        f32 ai_update_distance_2;
    };
    union {
        u32 field_0xc8;
        f32 ai_update_distance_3;
    };
    union {
        u32 field_0xcc;
        struct {
            u8 ai_update_interval_0;
            u8 ai_update_interval_1;
            u8 ai_update_interval_2;
            u8 ai_update_interval_3;
        };
    };
    union {
        struct {
            u32 field_0xd0;
            u32 field_0xd4;
            u32 field_0xd8;
        };
        i16 sfx_misc[6];
    };
    union {
        u32 field_0xdc;
        struct {
            i16 sfx_die;
            i16 sfx_hurt;
        };
    };
    union {
        u32 field_0xe0;
        struct {
            i16 sfx_grunt;
            i16 sfx_engine;
        };
    };
    union {
        u32 field_0xe4;
        struct {
            i16 sfx_shoot;
            i16 sfx_footstep;
        };
    };
    union {
        u32 field_0xe8;
        struct {
            i16 sfx_chatter;
            i16 sfx_sabre;
        };
    };
    union {
        u32 field_0xec;
        struct {
            i16 weapon_model;
            union {
                i16 field_0xee;
                u16 score;
            };
        };
    };
    union {
        u32 field_0xf0;
        struct {
            u16 shadow_locators;
            u16 thrust_locators;
        };
    };
    u8 hitpoints; // 0xf4
    u8 field_0xf5;
    u8 field_0xf6;
    u8 field_0xf7;
    union {
        u32 field_0xf8;
        i8 weapon_joints[4];
    };
    union {
        u32 field_0xfc;
        i8 weapon_shoot_joints[4];
    };
    union {
        struct {
            u32 field_0x100;
            u32 field_0x104;
        };
        i8 streak_joints[4][2];
    };
    union {
        u32 field_0x108;
        struct {
            i8 hand_locators[2];
            i8 grapple_locators[2];
        };
    };
    union {
        u32 field_0x10c;
        struct {
            i8 rocket_locator;
            i8 shield_locator;
            i8 head_locator;
            i8 collision_locator;
        };
    };
    union {
        u32 field_0x110;
        struct {
            i8 thingy_locator;
            i8 helmet_locator;
            i8 throw_locator;
            i8 ride_locator;
        };
    };
    union {
        u16 field_0x114;
        struct {
            i8 poo_locator;
            i8 hair_layer;
        };
    };
    union {
        u8 field275_0x116;
        u8 uses_weapon_action;
    };
    u8 field_0x117;
    union {
        u32 field_0x118;
        struct {
            i8 head_joint;
            i8 cloak_joint;
            i8 cloak_joint_2;
            i8 place_locator;
        };
    };
    union {
        u16 field_0x11c;
        struct {
            i8 cape_layer;
            i8 extra_character_locator;
        };
    };
    u8 field_0x11e;
    u8 layer_count; // 0x11f
};
typedef struct GAMECHARACTERDATA_s GAMECHARACTERDATA;

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    };
    union {
        f32 previous_time;
        f32 field_0x04;
    };
    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c
    union {
        f32 blend_source_time;
        f32 time;
    };
    union {
        f32 blend_target_time;
        f32 time2;
    };
    u8 pad_0x18[0x20 - 0x18];
    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20
    u8 pad_0x24[0x30 - 0x24];
    union {
        u8 flags;
        u8 field_0x30;
    };
    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36
    union {
        i16 previous_animation;
        i16 field_0x38;
    };
    union {
        i16 requested_animation;
        i16 field_0x3a;
    };
    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f[0x42 - 0x3f];
    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42
    f32 field_0x44; // 0x44
};

i32 CurrentAnim(ANIMPACKET_s *packet);

i16 id_BUGGY, id_GYROCOPTER, id_BANTHA, id_BOMARRMONK, id_DEWBACK;

i16 id_ATAT, id_SPEEDERBIKE;

i16 id_HEAVYREPEATINGCANNON, id_BIGGUN, id_TROOPERCANNON, id_STAP2, id_CLONEWALKER;

// from saga legoapi/items/objects/gameobjects.cpp
// STUB: LEGOBATMAN 0x004a3630
// skipped: esi/edi register arguments (static helper of a same-TU caller);
// match with its caller.
static void TakeOver_SetAction(GameObject_s *rider, GameObject_s *vehicle) {
    i32 action;
    if (vehicle->id == id_BUGGY)
        action = 0x70;
    else if (vehicle->id == id_GYROCOPTER)
        action = 0x83;
    else if (static_cast<GAMECHARACTERDATA *>(vehicle->apiobj.character_data->field11_0x24)->field275_0x116 == 12) {
        action = CurrentAnim(&vehicle->apiobj.anim_packet) == 3 || CurrentAnim(&vehicle->apiobj.anim_packet) == 0x17
                     ? 0xc4
                     : 0xc3;
    } else if (vehicle->id == id_BANTHA || vehicle->id == id_BOMARRMONK)
        action = 0x70;
    else if (vehicle->id == id_DEWBACK)
        action = 0x83;
    else if (vehicle->id == id_LANDSPEEDER || vehicle->id == id_FLASHSPEEDER)
        action = 0x84;
    else if (vehicle->id == id_TAUNTAUN)
        action = 0x86;
    else if (vehicle->id == id_SPEEDERBIKE)
        action = 0xc0;
    else if (vehicle->id == id_HEAVYREPEATINGCANNON || vehicle->id == id_BIGGUN)
        action = 0xc1;
    else if (vehicle->id == id_TROOPERCANNON) {
        action = rider->apiobj.character_model->model_data_b[0xc2] != NULL ? 0xc2 : 0xc1;
    } else if (vehicle->id == id_STAP2)
        action = 0xc1;
    else if (vehicle->id == id_CLONEWALKER)
        action = 0xc0;
    else {
        rider->context_animation = 0x6c;
        return;
    }
    rider->context_animation = rider->apiobj.character_model->model_data_b[action] != NULL ? action : 0x6c;
}
#endif

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gameobjects_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_gameobjects_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_004a3500(f32 *v) { NuVecSubInline(v, v + 4, v + 8); }

struct Vec3_004a3fc0 {
  f32 x, y, z;
};

struct Inner_004a3fc0 {
  char pad0[0x21a];
  char slot;
};

struct Mid_004a3fc0 {
  char pad0[0x24];
  Inner_004a3fc0 *inner;
};

struct Tab_004a3fc0 {
  char pad0[0x14];
  i32 present[1];
};

struct Obj_004a3fc0 {
  char pad0[0x50];
  Tab_004a3fc0 *tab;
  Mid_004a3fc0 *mid;
  char pad1[4];
  f32 f5c;
  char pad2[4];
  f32 f64;
  char pad3[0x194 - 0x68];
  f32 f194;
  char pad4[0xbc8 - 0x198];
  struct {
    Vec3_004a3fc0 v;
    char pad[0x40 - 12];
  } slots[1];
};

extern struct GameObject_s *g_unk00ab3960[8];
extern "C" i32 FUN_00401c12(char *a, char *b, i32 c, i32 d, i32 e);
void SetPlayerControl(struct GameObject_s *object, i32 on);

#define UNK4A3E80_OK(o, a)                                                     \
  ((o) && (*(u32 *)((o) + 0x1fc) & 1) && (*(u32 *)((o) + 0x1fc) & 0x1000) &&   \
   (o) != (a) && *(u8 *)((o) + 0x257) == 0 &&                                  \
   ((*(u32 *)((o) + 0x1fc) & 0x80) == 0) && !(*(u8 *)((o) + 0x9ed) & 2))

// STUB: LEGOBATMAN 0x004a3e80
i32 FUN_004a3e80(char *a, char *b, i32 c) {
  i32 av, bv;
  if (!UNK4A3E80_OK(b, a)) {
    struct GameObject_s **pp = g_unk00ab3960;
    for (;;) {
      b = (char *)*pp;
      if (UNK4A3E80_OK(b, a)) {
        break;
      }
      pp++;
      if ((i32)pp >= (i32)(g_unk00ab3960 + 8)) {
        return 0;
      }
    }
  }
  av = (*(u32 *)(a + 0x1fc) >> 7) & 1;
  bv = (*(u32 *)(b + 0x1fc) >> 7) & 1;
  i32 r = FUN_00401c12(a, b, 0, 0, c);
  if (r == 2) {
    u8 fl = *(u8 *)(a + 0x9ed);
    *(f32 *)(a + 0x9e8) = g_unk00851400;
    *(char **)(a + 0x9f0) = b;
    fl &= 0xf7;
    fl |= 4;
    *(u8 *)(a + 0x9ed) = fl;
    return 0;
  }
  if (r != 0) {
    SetPlayerControl((struct GameObject_s *)b, av);
    SetPlayerControl((struct GameObject_s *)a, bv);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004a3fc0
void Obj_GetSlotPos_004a3fc0(Obj_004a3fc0 *o, Vec3_004a3fc0 *out) {
  i32 s = o->mid->inner->slot;
  if (s != -1 && o->tab->present[s] != 0) {
    *out = o->slots[s].v;
  } else {
    out->x = o->f5c;
    out->y = o->f194;
    out->z = o->f64;
  }
}

struct Obj_004a4040 {
  char pad0[0x58];
  i16 s58;
  i16 s5a;
  Vec3_004a3fc0 v5c;
  char pad1[0xb8 - 0x68];
  char mtx[0x244 - 0xb8];
  i16 s244;
  i16 s246;
  i16 s248;
  char pad2[0x1158 - 0x24a];
  Obj_004a3fc0 *p1158;
};
struct Obj_004a4040Src {
  char pad0[0x58];
  i16 s58;
};
extern "C" void NuMtxSetTranslation(void *m, void *v);
extern "C" void NuMtxPreRotateY(void *m, i32 a);
void GameObjectOrigin(void *);

// STUB: LEGOBATMAN 0x004a4040
static void FUN_004a4040(Obj_004a4040 *o, Vec3_004a3fc0 *v) {
  if (o->p1158 != 0) {
    if (v != 0) {
      o->v5c = *v;
    } else {
      Obj_GetSlotPos_004a3fc0(o->p1158, &o->v5c);
    }
    o->s244 = 0;
    o->s248 = 0;
    o->s246 = ((Obj_004a4040Src *)o->p1158)->s58;
    o->s58 = ((Obj_004a4040Src *)o->p1158)->s58;
    o->s5a = ((Obj_004a4040Src *)o->p1158)->s58;
    NuMtxSetTranslation(o->mtx, &o->v5c);
    NuMtxPreRotateY(o->mtx, (u16)o->s246);
  }
  GameObjectOrigin(o);
}

extern struct GameObject_s *g_unk00ab3960[8];
void ReleaseTakeOver(struct GameObject_s *obj, i32 a);

// FUNCTION: LEGOBATMAN 0x004a4720
void ReleaseAllTakeOvers(void) {
  i32 index;
  for (index = 0; index < 8; ++index) {
    if (g_unk00ab3960[index] != NULL) {
      ReleaseTakeOver(g_unk00ab3960[index], 0);
    }
  }
}

void TakeOverGameObject2(struct GameObject_s *rider,
                         struct GameObject_s *vehicle, i32 blend_camera);
void TakeOver2GetIn(struct GameObject_s *rider, struct GameObject_s *vehicle);

extern "C" void FUN_00637c00(char *obj);
i32 FUN_0040132f(char *a, char *b, i32 c, i32 d);
extern f32 g_unk0096548c;

void TakeOver_SetAction(struct GameObject_s *rider,
                        struct GameObject_s *vehicle);
extern f32 g_unk00965494;
extern f32 g_unk008510a4;
extern f32 g_unk008514cc;
extern void *g_unk0095f624;
void FUN_0040222f(char *obj, i32 a);
void ReleaseBuildIt(struct GameObject_s *player, i32 blend);
void FUN_00659fb0(char *obj);
void Player_ResetContexts(struct GameObject_s *object);
void SetWeaponIn(struct GameObject_s *object);
void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);
void NewBuzzFrames(void *pad, i32 frames, i32);
void GameCam_Judder(void *camera, f32 amount, i32 axis, void *source);

// STUB: LEGOBATMAN 0x004a4750
i32 TakeOverStart_004a4750(char *obj, char *other, i32 blend) {
  FUN_0040222f(obj, 0);
  ReleaseBuildIt((GameObject_s *)obj, 0);
  FUN_00659fb0(obj);
  Player_ResetContexts((GameObject_s *)obj);
  if ((*(u32 *)(obj + 0x140c) & 0x100) == 0) {
    SetWeaponIn((GameObject_s *)obj);
  }
  *(char **)(obj + 0x1158) = other;
  *(char **)(other + 0x1158) = obj;
  *(i32 *)(obj + 0x13bc) = 0;
  *(i32 *)(other + 0x13bc) = 0;
  GameObject_s *vehicle = *(GameObject_s **)(obj + 0x1158);
  *(char **)(obj + 0x115c) = other;
  *(char *)(obj + 0x9db) = 0x3b;
  TakeOver_SetAction((GameObject_s *)obj, vehicle);
  *(f32 *)(obj + 0x125c) = g_unk00965494;
  *(Vec3_004a3fc0 *)(obj + 0x94c) = *(Vec3_004a3fc0 *)(obj + 0x5c);
  if (blend != 0) {
    GameCam_Blend(g_unk0095f624, g_unk008510a4, 0.0f, 1);
  }
  NewBuzzFrames(**(void ***)(other + 0x112c), 2, 0);
  GameCam_Judder(g_unk0095f624, g_unk008514cc, 0, 0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004a48a0
void FUN_004a48a0(char *a, char *b, i32 c) {
  if (a && (a[0x1fc] & 1)) {
    if (b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1158) == 0 &&
        *(i32 *)(b + 0x1158) == 0) {
      i32 r;
      if (a[0x1414] & 0x10) {
        r = FUN_0040132f(a, b, c, 1);
      } else {
        FUN_00637c00(b);
        r = FUN_00401c12(a, b, 1, c, 1);
      }
      if (r == 2) {
        a[0x9ed] |= 4;
        *(f32 *)(a + 0x9e8) = g_unk0096548c;
        a[0x9ed] |= 8;
        *(char **)(a + 0x9f0) = b;
      }
    }
  }
}

extern char *g_unk00ab364c;
extern i32 HIGHGAMEOBJECT;
extern f32 g_unk008510a4;
extern "C" f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
struct ANIMPACKET_s;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void PlayJumpSfx(struct GameObject_s *object_, i32 type);

// STUB: LEGOBATMAN 0x004a4970
void FUN_004a4970(char *a, char *b) {
  i32 i;
  char *o = g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    if ((*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) &&
        o[0x9db] == 0x3c && *(char **)(o + 0x9a8) == b) {
      return;
    }
    o += 0x1648;
  }
  if (a && (a[0x1fc] & 1) && b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1158) == 0 &&
      *(i32 *)(b + 0x1158) == 0) {
    a[0x9db] = 0x3c;
    *(f32 *)(a + 0x998) =
        *(i32 *)(*(char **)(*(char **)(a + 0x50) + 0xc) +
                 *(i16 *)(a + 0x1640) * 4) != 0
            ? (ResetAnimPacket((ANIMPACKET_s *)(a + 8), -1),
               *(i16 *)(a + 0x9d0) = *(u16 *)(a + 0x1640),
               AnimDuration(*(i16 *)(a + 0x15b0), *(i16 *)(a + 0x1640), 0.0f,
                            0.0f, 1))
            : (*(i16 *)(a + 0x9d0) = 5, g_unk008510a4);
    *(f32 *)(a + 0x98c) = 0.0f;
    *(i32 *)(a + 0x94c) = *(i32 *)(a + 0x5c);
    *(i32 *)(a + 0x950) = *(i32 *)(a + 0x60);
    *(i32 *)(a + 0x954) = *(i32 *)(a + 0x64);
    *(u16 *)(a + 0x9ca) = *(u16 *)(a + 0x246);
    *(char **)(a + 0x9a8) = b;
    *(i32 *)(a + 0x13bc) = 0;
    *(i32 *)(b + 0x13bc) = 0;
    PlayJumpSfx((struct GameObject_s *)a, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x004a4b30
void TakeOverGameObject(struct GameObject_s *rider,
                        struct GameObject_s *vehicle, i32 blend_camera,
                        i32 immediate) {
  if (immediate != 0) {
    TakeOverGameObject2(rider, vehicle, blend_camera);
  } else {
    TakeOver2GetIn(rider, vehicle);
  }
}

// FUNCTION: LEGOBATMAN 0x004a6260
void Unk_004a6260(void) {}
