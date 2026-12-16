// gameapi/unk_005cf5c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005cf5c0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005cf660
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005cf670
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005cf5c0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

extern i16 g_unk009618c8;
extern i16 g_unk009618b8;

// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x009618d0
extern i16 g_unk009618d0;

extern "C" f32 NuFsqrt(f32 f);

extern i32 g_unk00ac7454;
extern f32 g_unk00965608;
i32 FUN_0063a750(char *obj, i32 a, f32 b, f32 c);
void NewBuzzFrames(void *pad, i32 frames, i32 c);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// STUB: LEGOBATMAN 0x005cf690
static void Unk005cf690(char *obj) {
  if ((*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x148) & 0x200) &&
      !(*(u32 *)(obj + 0x1418) & 0x400000)) {
    i32 sfx;
    g_unk00ac7454 = 1;
    if (FUN_0063a750(obj, *(i32 *)(obj + 0x9a8), 1.0f, 1.0f)) {
      NewBuzzFrames(**(void ***)(obj + 0x112c), 2, 0);
      sfx = 0x70;
    } else {
      NewBuzzFrames(**(void ***)(obj + 0x112c), 1, 0);
      sfx = 0x71;
    }
    GameAudio_PlaySfx(sfx, (nuvec_s *)(obj + 0x80),
                      GameAudio_GetPlrSfxBits(obj), 0);
    g_unk00ac7454 = 0;
  } else {
    FUN_0063a750(obj, *(i32 *)(obj + 0x9a8), g_unk00965608, g_unk00965608);
  }
}

struct Unk5cf760Obj;
void FUN_00645490(Unk5cf760Obj *o);
void PlayJumpSfx(void *object_, i32 type);
void ResetAnimPacket(void *packet, i32 animation);

// FUNCTION: LEGOBATMAN 0x005cf760
void FUN_005cf760(char *obj, i32 type, i32 sfx) {
  FUN_00645490((Unk5cf760Obj *)obj);
  i32 g = g_unk0096049c;
  if (g != -1) {
    *(f32 *)(obj + 0x98c) = 0.0f;
    *(u8 *)(obj + 0x9db) = (u8)g;
    *(u8 *)(obj + 0x9df) = (u8)type;
    *(i16 *)(obj + 0x9d0) = *(i16 *)(obj + 0x1640);
    i32 c = (type == 4 || type == 3);
    *(f32 *)(obj + 0x9a4) = *(f32 *)(obj + 0x17c);
    *(f32 *)(obj + 0x9a0) = 0.0f;
    *(u32 *)(obj + 0x9e4) =
        ((c & 1) << 16) | (*(u32 *)(obj + 0x9e4) & 0xfff26fff);
    *(u8 *)(obj + 0x9e0) = 1;
    if (sfx != -1) {
      GameAudio_PlaySfx(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
    } else if ((u8)type != 6 && (u8)type != 7) {
      PlayJumpSfx(obj, 0);
    }
    *(f32 *)(obj + 0x978) = 0.0f;
  }
  *(u8 *)(obj + 0x24d) = 0;
  *(i16 *)(obj + 0x159c) = 0;
  *(f32 *)(obj + 0x6c) =
      *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xc0);
  *(u32 *)(obj + 0x130c) |= 0x400000;
  *(f32 *)(obj + 0x11e4) = 0.0f;
  *(f32 *)(obj + 0x11c8) = 0.0f;
  *(i32 *)(obj + 0x11b8) = 0;
  ResetAnimPacket(obj + 8, -1);
  *(i16 *)(obj + 0x244) = 0;
  *(i16 *)(obj + 0x248) = 0;
  *(u8 *)(obj + 0x15c2) = 2;
}

// STUB: LEGOBATMAN 0x005cf890
void Unk005cf890(char *obj, f32 a) {
  f32 t = a - (*(f32 *)(obj + 0x17c) - *(f32 *)(obj + 0x9a4));
  f32 s;
  if (t > 0.0f) {
    f32 *p = (f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24));
    s = NuFsqrt(p[0xb8 / 4] * -2.0 * t);
    if (*(i32 *)&s == 0 && !(*(f32 *)(obj + 0x6c) < t))
      return;
  } else if (*(i32 *)&s == 0) {
    return;
  }
  *(f32 *)(obj + 0x6c) = t;
}
// FUNCTION: LEGOBATMAN 0x005cf920
void Unk005cf920(char *obj) {
  i32 v = g_unk0096049c;
  if (v != -1) {
    *(u8 *)(obj + 0x9db) = (u8)v;
    *(u8 *)(obj + 0x9df) = 0;
    *(i16 *)(obj + 0x9d0) = g_unk009618d0;
    *(f32 *)(obj + 0x978) = 0.0f;
    u32 f = *(u32 *)(obj + 0x9e4);
    f = (f & 0xfff6afff) | 0x48000;
    *(u8 *)(obj + 0x9e0) = 2;
    *(u32 *)(obj + 0x9e4) = f;
    *(i32 *)(obj + 0x11b8) = 0;
  } else {
    *(i32 *)(obj + 0x11b8) = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005cf990
i32 Unk005cf990(char *obj) {
  i16 a = g_unk009618c8;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  a = g_unk009618b8;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  return *(i16 *)(obj + 0x1640);
}

extern i16 g_unk009618cc;
extern i16 g_unk009618c0;

// FUNCTION: LEGOBATMAN 0x005cf9e0
i32 Unk005cf9e0(char *obj) {
  i16 a = g_unk009618cc;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  a = g_unk009618c0;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  return *(i16 *)(obj + 0x1642);
}

struct Unk005cfd70Info {
  char pad0[8];
  u64 flags;
};
extern Unk005cfd70Info *CInfo;
struct Unk005cfd70Res {
  char pad0[0xc];
  i32 *list;
};
extern i16 g_unk009618d0;

extern i32 g_unk00960520;
extern i32 g_unk009604a4;

struct Unk5cfc30Inner {
  char pad0[0x24];
  char *p24;
};

struct Unk5cfc30Arr {
  char pad0[0x14];
  i32 slots[1];
};

struct Unk5cfc30Obj {
  char pad0[0x50];
  Unk5cfc30Arr *p50;
  Unk5cfc30Inner *p54;
  char pad58[4];
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x80 - 0x68];
  f32 f80;
  char pad84[4];
  f32 f88;
  char pad8c[0x21c - 0x8c];
  f32 f21c;
  char pad220[0x258 - 0x220];
  u8 b258;
  char pad259[0xbc8 - 0x259];
  f32 slots[1];
};

extern i32 (*g_unk00abe2e4)(Unk5cfc30Obj *);

struct V3_5cfa30 {
  f32 x, y, z;
};
struct GameObject_s;
void Player_ClearContext(GameObject_s *obj, i32 mode);
void Player_ResetContexts(GameObject_s *obj);
void PlayJumpSfx(GameObject_s *object_, i32 type);
extern "C" f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
void _ResetAnimPacket(void *packet, i32 animation);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
extern i32 g_unk009604a0;
extern i16 (*g_unk00960bd4)(GameObject_s *);

// STUB: LEGOBATMAN 0x005cfa30
i32 StartBigJump(GameObject_s *object, V3_5cfa30 *destination, i32 mode,
                 f32 height, f32 duration_scale, i32 animation, i32 use_dest) {
  char *obj = (char *)object;
  if (g_unk009604a0 == -1) {
    return 0;
  }
  if ((*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x200000) != 0) {
    return 0;
  }
  Player_ClearContext(object, 0);
  Player_ResetContexts(object);
  *(u8 *)(obj + 0x9da) = (u8)animation;
  *(u8 *)(obj + 0x9db) = (u8)g_unk009604a0;
  *(u8 *)(obj + 0x9d9) = 1;
  *(i16 *)(obj + 0x9d0) = g_unk00960bd4(object);
  f32 dur = _AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x9d0), 0.0f,
                          0.0f, 0);
  *(f32 *)(obj + 0x998) = dur;
  if (*(f32 *)(obj + 0x998) == 0.0f) {
    *(f32 *)(obj + 0x998) = 1.0f;
    *(i16 *)(obj + 0x9d0) = g_unk009618d0;
  } else {
    _ResetAnimPacket(obj + 8, -1);
  }
  dur = *(f32 *)(obj + 0x998) * duration_scale;
  *(f32 *)(obj + 0x998) = dur;
  V3_5cfa30 *ext = (V3_5cfa30 *)(obj + 0x94c);
  *ext = *(V3_5cfa30 *)(obj + 0x5c);
  *(f32 *)(obj + 0x98c) = 0.0f;
  *(V3_5cfa30 *)(obj + 0x958) = *destination;
  *(V3_5cfa30 **)(obj + 0x9bc) = use_dest ? destination : 0;
  *(f32 *)(obj + 0x95c) -= *(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8);
  *(i16 *)(obj + 0x246) = *(i16 *)(obj + 0x58) = *(i16 *)(obj + 0x5a) =
      (i16)NuAtan2D(destination->x - ext->x, destination->z - ext->z);
  *(u32 *)(obj + 0x1410) =
      (*(u32 *)(obj + 0x1410) & ~0x20000) | ((mode & 1) << 17);
  PlayJumpSfx(object, 2);
  *(u32 *)(obj + 0x480) |= 0x2000000;
  *(i32 *)(obj + 0x418) = 0;
  *(f32 *)(obj + 0x1434) = height;
  if (height < 0.0f) {
    *(f32 *)(obj + 0x1434) = 0.0f;
  }
  *(u32 *)(obj + 0x9e4) &= ~0x200;
  return 1;
}

// STUB: LEGOBATMAN 0x005cfc30
void FUN_005cfc30(Unk5cfc30Obj *obj, f32 *p, f32 *out) {
  if (g_unk00abe2e4 != 0 && g_unk00abe2e4(obj) != 0) {
    p[0] = obj->f80;
    p[2] = obj->f88;
  } else {
    i32 idx = (i8)obj->p54->p24[0x1f8];
    if (idx != -1 && obj->b258 != 0 && obj->p50 != 0 &&
        obj->p50->slots[idx] != 0) {
      char *m = (char *)obj + idx * 64;
      p[0] = *(f32 *)(m + 0xbc8);
      p[2] = *(f32 *)(m + 0xbd0);
    } else {
      p[0] = obj->f5c;
      p[2] = obj->f64;
    }
  }
  p[1] = obj->f21c;
  if (out != 0) {
    i32 idx = (i8)obj->p54->p24[0x1f9];
    f32 *src = p;
    if (idx != -1 && obj->b258 != 0 && obj->p50 != 0 &&
        obj->p50->slots[idx] != 0) {
      src = &obj->slots[idx * 16];
    }
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
  }
}

// FUNCTION: LEGOBATMAN 0x005cfd10
i32 FUN_005cfd10(char *obj) {
  i32 id = *(i8 *)(obj + 0x9db);
  if ((CInfo[id].flags & 0x1004) != 0) {
    if (g_unk00960520 == -1 || id != g_unk00960520 ||
        *(u8 *)(obj + 0x9d9) >= 1) {
      if (g_unk009604a4 == -1 || id != g_unk009604a4) {
        return 1;
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x005cfd70
i32 Unk005cfd70(char *obj) {
  i16 a;
  if ((CInfo[*(i8 *)(obj + 0x9db)].flags & 8) != 0 &&
      (a = g_unk009618d0) != -1 &&
      (*(Unk005cfd70Res **)(obj + 0x50))->list[a] != 0) {
    return 1;
  }
  return 0;
}

extern i16 g_unk009619bc;
struct GameObject_s;
void PlayJumpSfx(GameObject_s *object_, i32 type);
void NewRumble(void *pad, f32 strength, i32 a);

extern i32 g_unk00960504;
extern f32 g_unk00851af4;
extern "C" f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
void _ResetAnimPacket(void *packet, i32 animation);

// FUNCTION: LEGOBATMAN 0x005cfdc0
i32 FUN_005cfdc0(char *obj) {
  f32 zero = 0.0f;
  i16 a = *(i16 *)(obj + 0x1642);
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    i32 b = g_unk00960504;
    if (b != -1) {
      if (!(*(f32 *)(*(char **)(obj + 0x112c) + 0x28) != zero)) {
        *(i16 *)(obj + 0x9d0) = a;
        *(u8 *)(obj + 0x9db) = (u8)b;
        *(f32 *)(obj + 0x98c) =
            _AnimDuration(*(i16 *)(obj + 0x15b0), a, zero, zero, 1);
        *(f32 *)(obj + 0x11c4) = 0.2f;
        _ResetAnimPacket(obj + 8, -1);
        return 1;
      }
    }
  }
  *(u8 *)(obj + 0x9db) = 0xff;
  return 0;
}

extern i32 g_unk009604d8;
extern i16 g_unk00961954;
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 flag);
void ResetAnimPacket(void *packet, i32 animation);
void PlayJumpSfx(void *object_, i32 type);

// STUB: LEGOBATMAN 0x005d0080
i32 FUN_005d0080(char *obj) {
  f32 zero = 0.0f;
  f32 d;
  i16 a;
  i32 b = g_unk009604d8;
  if (b != -1 && g_unk00961954 != -1 &&
      *(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + g_unk00961954 * 4) !=
          0) {
    *(u8 *)(obj + 0x9db) = (u8)b;
    ResetAnimPacket(obj + 8, -1);
    a = g_unk00961954;
    *(i16 *)(obj + 0x9d0) = a;
    d = AnimDuration(*(i16 *)(obj + 0x15b0), a, zero, zero, 1);
    *(f32 *)(obj + 0x98c) = d;
    if (d <= zero) {
      *(f32 *)(obj + 0x98c) = 1.0f;
    }
    *(u32 *)(obj + 0x130c) |= 0x400000;
    *(f32 *)(obj + 0x11e4) = d;
    *(u32 *)(obj + 0x9e4) &= 0xffff7fff;
    *(f32 *)(obj + 0x11c8) = d;
    PlayJumpSfx(obj, 2);
    return 1;
  }
  return 0;
}

struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;
extern f32 FRAMETIME;
extern i32 g_unk0095f728;
i32 CurrentAnim(void *packet);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, void *source);

// STUB: LEGOBATMAN 0x005d0160
void FUN_005d0160(char *obj) {
  f32 zero = 0.0f;
  if (g_unk009604d8 != -1) {
    if (*(i8 *)(obj + 0x9db) == g_unk009604d8) {
      if ((*(u32 *)(obj + 0x130c) & 0x400000) &&
          !(*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f728)) {
        *(u32 *)(obj + 0x130c) &= ~0x400000;
      }
      i16 a = *(i16 *)(obj + 0x9d0);
      if (*(i32 *)(a * 4 + *(char **)(*(char **)(obj + 0x50) + 0xc)) != 0) {
        if (CurrentAnim(obj + 8) != *(i16 *)(obj + 0x9d0)) {
          return;
        }
      }
      f32 t = *(f32 *)(obj + 0x98c) - FRAMETIME;
      *(f32 *)(obj + 0x98c) = t;
      if (0.0f < t) {
        return;
      }
      *(u8 *)(obj + 0x9db) = 0xff;
      if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x13c) &
          0x800000) {
        GameCam_Judder(GameCam, 0.25f, 0, obj + 0x80);
        NewRumble(*(void **)(*(char **)(obj + 0x112c)), 0.3f, 0);
      }
      if ((*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f728) &&
          !(*(u32 *)(obj + 0x130c) & 0x400000)) {
        FUN_005d0080(obj);
        return;
      }
      *(f32 *)(obj + 0x68) = 0.0f;
      *(f32 *)(obj + 0x70) = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005d02a0
i32 FUN_005d02a0(char *obj, f32 a) {
  if (g_unk0096049c != -1) {
    u32 v;
    *(u8 *)(obj + 0x9db) = (u8)g_unk0096049c;
    *(u8 *)(obj + 0x9df) = 4;
    *(i16 *)(obj + 0x9d0) = g_unk009619bc;
    *(f32 *)(obj + 0x98c) = 0.0f;
    if (*(u8 *)(obj + 0x1fc) & 0x80) {
      *(u32 *)(obj + 0x140c) |= 0x8000;
    }
    *(f32 *)(obj + 0x6c) = a;
    *(u8 *)(obj + 0x9e0) = 0;
    PlayJumpSfx((GameObject_s *)obj, 4);
    NewRumble(**(void ***)(obj + 0x112c), 0.5f, 0);
    v = *(u32 *)(obj + 0x9e4);
    *(f32 *)(obj + 0x978) = 0.0f;
    v &= 0xfff7ffff;
    v |= 0x50000;
    *(u32 *)(obj + 0x9e4) = v;
    return 1;
  }
  return 0;
}

extern i32 g_unk00960478;
extern i16 g_unk00961978;
struct nuvec_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x005d0350
i32 FUN_005d0350(char *obj) {
  if (g_unk00960478 != -1 && *(u8 *)(obj + 0x251) != 0x1a) {
    *(u8 *)(obj + 0x9db) = (u8)g_unk00960478;
    i16 id = g_unk00961978;
    *(f32 *)(obj + 0x98c) = 0.0f;
    *(f32 *)(obj + 0x998) = 0.4f;
    *(i16 *)(obj + 0x9d0) = id;
    *(u8 *)(obj + 0x9d9) = 0;
    *(i32 *)(obj + 0x9bc) = 0;
    if (*(u8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x14f) & 1) {
      GameAudio_PlaySfx(0xb6, (nuvec_s *)(obj + 0x80),
                        1 << *(u8 *)(obj + 0x24c), 0);
    } else {
      GameAudio_PlaySfx(0xb4, (nuvec_s *)(obj + 0x80),
                        1 << *(u8 *)(obj + 0x24c), 0);
    }
    return 1;
  }
  return 0;
}

struct ClimbEnt005d0ab0 {
  u32 flags;
  char pad[24];
};
extern ClimbEnt005d0ab0 ClimbTypes[];
extern f32 g_unk00960bc8;
extern f32 g_unk00960bcc;
extern i16 g_unk00961a40;
void FUN_005cf890(char *obj, f32 a, i32 b);

extern f32 AnimSpeedZ(void *model, i32 animation);
extern f32 g_unk00abe2f0;
extern f32 g_unk008510a4;

// STUB: LEGOBATMAN 0x005d0910
i32 FUN_005d0910(char *obj) {
  i32 anim = *(i16 *)(obj + 0x9d0);
  f32 speed;
  if (*(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + anim * 4) != 0) {
    speed = AnimSpeedZ(*(void **)(obj + 0x50), anim);
  } else if (*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x2000) {
    speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xac);
  } else {
    speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0);
  }
  u32 bit = (*(u32 *)(obj + 0x1fc) >> 7) & 1;
  if (bit == 0) {
    f32 r = *(f32 *)(*(char **)(obj + 0x112c) + 0x28) /
            *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0);
    speed = r * speed;
  }
  i32 held = *(i32 *)(obj + 0x9bc);
  if (held != 0) {
    speed = (f32)(speed * 0.25);
  }
  u16 angle;
  if (g_unk00abe2f0 != 0.0f) {
    angle = *(u16 *)(obj + 0x58);
  } else {
    angle = *(u16 *)(obj + 0x5a);
  }
  *(f32 *)(obj + 0x1440) = NuSinApprox(angle) * speed;
  *(f32 *)(obj + 0x1448) = NuSinApprox(angle + 0x4000) * speed;
  if (held == 0) {
    if (bit != 0) {
      *(f32 *)(obj + 0x1444) = -0.5f;
    } else if (*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x2000) {
      *(f32 *)(obj + 0x1444) = -2.0f;
    } else {
      *(f32 *)(obj + 0x1444) = -0.375f;
    }
    if (g_unk008510a4 > *(volatile f32 *)(obj + 0x98c)) {
      *(f32 *)(obj + 0x1444) =
          *(f32 *)(obj + 0x98c) * 2.0f * *(f32 *)(obj + 0x1444);
    }
  }
  return 1;
}

// STUB: LEGOBATMAN 0x005d0ab0
i32 FUN_005d0ab0(char *obj) {
  i32 g = g_unk0096049c;
  if (g == -1) {
    return 0;
  }
  if ((*(u8 *)(obj + 0x24d) & 2) && *(i8 *)(obj + 0x251) >= 0 &&
      *(i8 *)(obj + 0x251) < 0x20 &&
      (ClimbTypes[*(i8 *)(obj + 0x251)].flags & 0x40000)) {
    i32 r;
    if (*(i8 *)(obj + 0x9db) == g && *(f32 *)(obj + 0x978) > 0.0f) {
      r = 1;
    } else {
      r = 0;
    }
    Player_ClearContext((GameObject_s *)obj, 0);
    FUN_005cf760(obj, 0, -1);
    *(u32 *)(obj + 0x9e4) |= 0x40000;
    i16 a = g_unk00961a40;
    if (a != -1 &&
        *(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + (i32)a * 4) != 0) {
      *(i16 *)(obj + 0x9d0) = a;
    }
    if ((*(u8 *)(obj + 0x1fc) & 0x80) &&
        !(g_unk0095f728 & *(u32 *)(*(char **)(obj + 0x112c) + 4)) && !r) {
      FUN_005cf890(obj, g_unk00960bcc, 1);
      GameAudio_PlaySfx(0x95, (nuvec_s *)(obj + 0x19c), r, r);
      return r + 1;
    }
    FUN_005cf890(obj, g_unk00960bc8, 1);
    GameAudio_PlaySfx(0x96, (nuvec_s *)(obj + 0x19c), 0, 0);
    return 1;
  }
  return 0;
}
