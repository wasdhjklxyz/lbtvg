// gameapi/gamemessages_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005d30c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005d30e0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005d3120
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005d31c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005d31d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct ADDGAMEMSG_s {
  char *text;               // 0x00
  nuvec_s *position;        // 0x04
  nuvec_s *target_position; // 0x08
  f32 scale;                // 0x0c
  f32 target_scale;         // 0x10
  u8 red;                   // 0x14
  u8 green;                 // 0x15
  u8 blue;                  // 0x16
  u8 pad17;
  u32 flags;    // 0x18
  f32 duration; // 0x1c
  f32 f20;
  u16 pad24;
  u16 icon;
  u32 *special;
  u32 score;
  f32 c4;
  f32 c8;
  u32 w38, w3c, w40;
  void *fn44;
  void (*end_fn)(void *);
  u8 player;
  u8 allow_temp;
  u8 b4e;
  u8 b4f;
} ADDGAMEMSG;

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;

void *AddGameMsg(ADDGAMEMSG *message);

struct Unk5d31f0Slot {
  u8 active;
  char pad1[0x117];
};
extern Unk5d31f0Slot g_unk00abe3f4[128];

// FUNCTION: LEGOBATMAN 0x005d31f0
void ClearUnk5d31f0Slots(void) {
  Unk5d31f0Slot *p;
  for (p = g_unk00abe3f4; (i32)p < (i32)(g_unk00abe3f4 + 128); p++) {
    p->active = 0;
  }
}

typedef struct AGMSlot {
  char *text;
  char text_buffer[0x78];
  nuvec_s position_a;
  nuvec_s target_position;
  nuvec_s position;
  nuvec_s start_position;
  f32 scale_initial;
  f32 target_scale;
  f32 scale_start;
  f32 scale_current;
  f32 elapsed;
  f32 duration;
  f32 c4;
  f32 c8;
  f32 scale_multiplier;
  f32 f_d0;
  f32 parameter_d4;
  u32 flags;
  u32 score;
  u16 e0, e2, e4;
  u16 icon;
  u32 special[3];
  u8 red, green, blue, alpha, f8, pad_f9;
  u16 pfa;
  u8 active, has_start, expired, pff, b100, player_index, b102, b103;
  u32 w104, w108, w10c, w110;
  void (*end_fn)(void *);
} AGMSlot;

struct GAMEMESSAGE_s;
extern GAMEMESSAGE_s GameMsgs[];
extern i32 GameMessageIndex;
int NuSpecialExistsFn(void *sp);
int NuStrLen(const char *s);

// STUB: LEGOBATMAN 0x005d3210
void *AddGameMsg(ADDGAMEMSG *message) {
  AGMSlot *slot;
  AGMSlot fallback;
  AGMSlot *GameMessage = (AGMSlot *)GameMsgs;
  i32 temporary = 0;
  f32 best = 1000000.0f;
  f32 value;
  i32 index = GameMessageIndex;
  i32 slot_index = -1;
  i32 count;
  i32 text_index;
  i32 length;
  for (count = 0; count < 128; ++count) {
    slot = &GameMessage[index];
    if (slot->active == 0) {
      GameMessageIndex = index;
      goto found;
    }
    if (!(slot->flags & 0x1000)) {
      if (slot->expired != 0) {
        value = 1.0f;
      } else {
        value = NuFdiv(slot->elapsed, slot->duration);
      }
      if (slot_index == -1 || value > best) {
        best = value;
        slot_index = index;
      }
    }
    ++index;
    if (index == 128) {
      index = 0;
    }
  }
  if (slot_index == -1 && message->allow_temp != 0) {
    slot = &fallback;
    memset(slot, 0, sizeof(AGMSlot));
    temporary = 1;
  } else {
    if (slot_index != -1) {
      GameMessageIndex = slot_index;
    }
    slot = &GameMessage[GameMessageIndex];
  }
found:
  if (slot->active != 0 && slot->score > 0 &&
      (slot->player_index == 0 || slot->player_index == 1) &&
      slot->end_fn != NULL) {
    slot->end_fn(slot);
  }
  slot->text = NULL;
  text_index = 0;
  if (message->special != NULL) {
    if (!NuSpecialExistsFn(message->special)) {
      return NULL;
    }
  } else {
    if (message->text == NULL) {
      return NULL;
    }
    length = NuStrLen(message->text);
    if (message->flags & 0x2000) {
      if (length < 1) {
        return NULL;
      }
      slot->text = message->text;
    } else {
      for (; text_index < 0x77 && text_index < length; ++text_index) {
        slot->text_buffer[text_index] = message->text[text_index];
      }
      if (text_index == 0) {
        return NULL;
      }
    }
  }
  slot->text_buffer[text_index] = 0;
  slot->parameter_d4 = 0.0f;
  slot->position = *message->position;
  slot->position_a = slot->position;
  slot->scale_initial = slot->scale_start = message->scale;
  slot->elapsed = 0.0f;
  if (message->flags & 0x80) {
    slot->duration = 0.0f;
  } else {
    slot->duration = message->duration;
  }
  slot->red = message->red;
  slot->green = message->green;
  slot->blue = message->blue;
  slot->alpha = slot->f8 = message->pad17;
  slot->flags = message->flags;
  if (message->target_position != NULL) {
    slot->target_position = *message->target_position;
  } else {
    slot->target_position = *message->position;
  }
  slot->target_scale = message->target_scale;
  if (slot->flags & 1) {
    slot->has_start = 0;
  } else {
    slot->scale_current = slot->scale_start;
    slot->start_position = slot->position;
    slot->has_start = 1;
    slot->pff = 0;
  }
  slot->expired = 0;
  slot->active = 1;
  slot->b100 = message->b4f;
  slot->icon = message->icon;
  u32 sp2;
  u32 *sp = message->special;
  if (sp != NULL) {
    slot->special[0] = sp[0];
    slot->special[1] = sp[1];
    sp2 = sp[2];
  } else {
    sp2 = 0;
    slot->special[0] = slot->special[1] = sp2;
  }
  slot->special[2] = sp2;
  slot->player_index = message->player;
  slot->score = message->score;
  slot->c4 = message->c4;
  slot->c8 = message->c8;
  slot->e0 = 0;
  slot->e2 = 0;
  slot->e4 = 0;
  slot->pfa = 0;
  slot->w104 = message->w38;
  slot->w108 = message->w3c;
  slot->w10c = message->w40;
  slot->end_fn = message->end_fn;
  slot->w110 = (u32)message->fn44;
  slot->b103 = message->allow_temp;
  slot->b102 = message->b4e;
  slot->f_d0 = message->f20;
  slot->scale_multiplier = 1.0f;
  if (temporary) {
    if (slot->end_fn != NULL) {
      slot->end_fn(slot);
    }
    return NULL;
  }
  return slot;
}

// FUNCTION: LEGOBATMAN 0x005d3640
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration) {
  ADDGAMEMSG message = AddGameMsg_Default;
  message.text = text;
  message.position = position;
  message.target_position = target_position;
  message.scale = scale;
  message.target_scale = target_scale;
  message.red = red;
  message.green = green;
  message.blue = blue;
  message.flags = flags;
  message.duration = duration;
  return AddGameMsg(&message);
}

struct GameObject_s;

typedef struct DETONATOR_s {
  nuvec_s pos; // 0x00
  u32 padc[(0x24 - 0xc) / 4];
  GameObject_s *owner; // 0x24
  u8 pad28;
  u8 flags; // 0x29
  u8 pad2a[0x30 - 0x2a];
  f32 timer;               // 0x30
  GameObject_s *character; // 0x34
  u32 pad38[(0x60 - 0x38) / 4];
} DETONATOR_s;

typedef struct DETONATORSYS_s {
  DETONATOR_s *detonators; // 0x00
  struct {
    u32 pad0[3];
    i16 light; // 0x0c
    u16 pad0e[(0x40 - 0x0e) / 2];
  } bombs[3];    // 0x04, 0x40 each (GetBombLight shl 6, bound 0xc5)
  u8 count;      // 0xc4
  u8 bomb_count; // 0xc5
  u8 padc6[2];
  i16 param_c8;                             // 0xc8
  i16 param_ca;                             // 0xca
  i16 param_cc;                             // 0xcc
  i16 param_ce;                             // 0xce
  void (*callback)(DETONATOR_s *, float &); // 0xd0
} DETONATORSYS_s;

// GLOBAL: LEGOBATMAN 0x00ac6f48
extern DETONATORSYS_s *Detonator;

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

// 0x118 bytes per message; only the fields FindGameMsgs reads are declared.
typedef struct GAMEMESSAGE_s {
  u8 pad000[0x94];
  u8 f94;
  u8 pad95[0xf4 - 0x95];
  u8 active; // 0xf4
  u8 padf5[0xf9 - 0xf5];
  i8 player; // 0xf9
  i8 type;   // 0xfa
  u8 padfb[0x118 - 0xfb];
} GAMEMESSAGE_s;

// GLOBAL: LEGOBATMAN 0x00abe2f8
extern GAMEMESSAGE_s GameMsgs[128];

void NuCameraTransformScreenClip(f32 *screen, f32 *world, i32 count, f32 *mtx);

struct Unk5d39a0Ent {
  f32 pos[3];
  f32 screen[3];
  f32 f14;
  char pad18[0x20 - 0x18];
  f32 radius;
  f32 out24;
  char pad28[0x44 - 0x28];
  u8 flags44;
  char pad45[0x68 - 0x45];
  u8 f68;
  u8 f69;
  u8 pad6a;
  u8 f6b;
  char pad6c[0x118 - 0x6c];
};

// STUB: LEGOBATMAN 0x005d39a0
void FUN_005d39a0(f32 *cam, f32 *dir, f32 *normal) {
  Unk5d39a0Ent *e = (Unk5d39a0Ent *)&GameMsgs[0].f94;
  i32 n;
  f32 world[3];
  f32 scr[3];
  f32 d;
  i32 bits;
  n = 0x80;
  do {
    if (e->f68 != 0 && e->f69 == 0) {
      NuCameraTransformScreenClip(e->screen, e->pos, 1, 0);
      if ((e->pos[1] - cam[1]) * normal[1] + (e->pos[0] - cam[0]) * normal[0] +
              (e->pos[2] - cam[2]) * normal[2] <=
          0.0) {
        e->f6b = 1;
      } else {
        e->f6b = 0;
        if (e->flags44 & 4) {
          world[0] = dir[0] * e->radius + e->pos[0];
          world[1] = dir[1] * e->radius + e->pos[1];
          world[2] = dir[2] * e->radius + e->pos[2];
          NuCameraTransformScreenClip(scr, world, 1, 0);
          d = e->screen[0] - scr[0];
          bits = *(i32 *)&d & 0x7fffffff;
          e->out24 = *(f32 *)&bits * 0.525;
        }
      }
      if ((e->flags44 & 2) == 0) {
        e->f69 = 1;
      }
      e->f14 = 1.0f;
    }
    e++;
  } while (--n != 0);
}

// STUB: LEGOBATMAN 0x005d3f60
// close: orig bases the pointer walk at &message->type (0xfa), ours at
// &message->active (0xf4); index form unrolls instead.
int FindGameMsgs(int type, int unused, int clear, int player,
                 GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out) {
  int count = 0;
  GAMEMESSAGE_s *message = GameMsgs;
  for (int i = 0; i < 128; i++, message++) {
    if (message->active != 0 && message->type == type && message != exclude &&
        (player == -1 || message->player == player)) {
      if (out != 0)
        out[count] = message;
      count++;
      if (clear != 0)
        message->active = 0;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x005d3fd0
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red,
                     unsigned char green, unsigned char blue,
                     float field_0xd4) {
  char text[32];
  sprintf(text, "%i/%i", count, total);

  void *message = position != 0
                      ? AddGameMessage(text, position, 0.6f, 0, 0.8f, red,
                                       green, blue, 0x4023, 1.0f)
                      : AddGameMessage(text, &v001, 0.6f, 0, 0.8f, red, green,
                                       blue, 0x4020, 1.0f);
  if (message != 0) {
    *(float *)((char *)message + 0xd4) = field_0xd4;
    *(float *)((char *)message + 0xd0) = 0.1f;
  }
}

void AddFancyMessageRGB(char *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                        i32 arg5, u8 arg6, u8 arg7, u8 arg8);

struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

// FUNCTION: LEGOBATMAN 0x005d40a0
void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration,
                        i32 message_id, u8 red, u8 green, u8 blue) {
  nuvec_s position;
  f32 doubled_scale;
  f64 half_scale;
  if (message_id != 0) {
    GameAudio_PlaySfx(0x3f, 0, 0, 0);
    GameAudio_PlaySfx(0x39, 0, 0, 0);
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
  }
  doubled_scale = (f64)scale + (f64)scale;
  position.x = x;
  position.y = y;
  position.z = 1.0f;
  half_scale = (f64)doubled_scale * 0.5;
  AddGameMessage(text, &position, doubled_scale, &position,
                 doubled_scale + half_scale, red, green, blue, 0x4020,
                 duration);
  AddGameMessage(text, &position, doubled_scale, &position,
                 doubled_scale - half_scale, red, green, blue, 0x4020,
                 duration);
}

// from saga-pc legoapi/gamemessages.cpp
// FUNCTION: LEGOBATMAN 0x005d41c0
void AddFancyMessage(char *text, float x, float y, float scale, float duration,
                     i32 message_id, i32 colour_type) {
  u8 red;
  u8 green;
  u8 blue;
  red = 0xff;
  if (colour_type != 0) {
    blue = 0xff;
    green = 0xff;
  } else {
    green = 0xbf;
    blue = 0;
  }
  AddFancyMessageRGB(text, x, y, scale, duration, message_id, red, green, blue);
}

struct FancyView_005d4480 {
  char pad0[0xf4];
  u8 f4;
  u8 f5;
  u8 f6;
  u8 f7;
  char pad1[0x100 - 0xf8];
  u8 f100;
};
f32 NuFmod(f32 a, f32 b);
int FUN_0073c990(float v);
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  i32 alignment, i32 red, i32 green, i32 blue, i32 alpha);
extern f32 g_unk00a96028;
extern char *g_unk00a95800;

// STUB: LEGOBATMAN 0x005d4480
void FUN_005d4480(FancyView_005d4480 *v, nuvec_s *pos, f32 scale) {
  i32 alpha = (i64)((NuSinApprox((i32)(u16)(i32)(NuFmod(g_unk00a96028, 0.25f) *
                                                 4.0 * 65536.0)) *
                         0.2 +
                     0.8) *
                    (i32)v->f7);
  u8 g = v->f5;
  u8 r = v->f4;
  u8 b = v->f6;
  u8 al = v->f100;
  FUN_006c2fd0(g_unk00a95800, pos->x, pos->y + pos->z * 0.3, pos->z, scale,
               scale, scale, al, r, g, b, alpha);
}

// FUNCTION: LEGOBATMAN 0x005d5670
void DetonatorSys_RegisterCallbacks(void (*callback)(DETONATOR_s *, float &)) {
  if (Detonator != 0)
    Detonator->callback = callback;
}

// FUNCTION: LEGOBATMAN 0x005d5890
void DetonatorSys_Init(int count, int a, int b, int c, int d, variptr_u *buf,
                       variptr_u end) {
  if (count < 1)
    return;
  buf->addr = (buf->addr + 3) & ~3;
  Detonator = (DETONATORSYS_s *)buf->addr;
  buf->addr = (buf->addr + sizeof(DETONATORSYS_s) + 3) & ~3;
  Detonator->detonators = (DETONATOR_s *)buf->addr;
  Detonator->count = count;
  Detonator->param_c8 = a;
  Detonator->param_ca = b;
  Detonator->param_cc = c;
  Detonator->param_ce = d;
  buf->addr += count * sizeof(DETONATOR_s);
}

// FUNCTION: LEGOBATMAN 0x005d5930
DETONATOR_s *DetonatorSys_GetList(int *count) {
  if (Detonator != 0) {
    if (count != 0)
      *count = Detonator->count;
    return Detonator->detonators;
  }
  if (count != 0)
    *count = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d5970
i16 Detonators_GetBombLight(i16 bomb) {
  if (Detonator != 0 && bomb >= 0 && bomb < Detonator->bomb_count)
    return Detonator->bombs[bomb].light;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005d59a0
void Detonators_Reset() {
  if (Detonator != 0) {
    memset(Detonator->detonators, 0, Detonator->count * sizeof(DETONATOR_s));
  }
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct CHEAT_s {
  u32 pad0[4];
};

// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[];
// GLOBAL: LEGOBATMAN 0x00960b00
extern i32 g_unk00960b00; // the detonator cheat

i32 Cheat_IsOn(CHEAT_s *cheat);

// What FindFreeSlot reads of the thrower: obj->p54->p24->b236.
struct DETTHROWER_s {
  u8 pad0[0x54];
  struct {
    u8 pad0[0x24];
    struct {
      u8 pad0[0x236];
      i8 detonator_type; // 0x236
    } *p24;
  } *p54;
};

// STUB: LEGOBATMAN 0x005d59d0
// close: orig keeps obj in ebx from entry and widens the i16 limit once
// (movsx ebp, ax); ours reloads obj and widens inside the loop (3 tries)
DETONATOR_s *Detonator_FindFreeSlot(GameObject_s *obj) {
  if (Detonator != 0) {
    i32 type = ((DETTHROWER_s *)obj)->p54->p24->detonator_type;
    i16 max;
    if (Cheat_IsOn(&g_unk00936f10[g_unk00960b00]) && type == 0)
      max = type + 6;
    else
      max = type == 2.0f ? 1 : 3;
    i32 owned = 0;
    i32 slot = -1;
    for (i32 i = 0; i < Detonator->count; i++) {
      DETONATOR_s *det = &Detonator->detonators[i];
      if (det->flags & 1) {
        if (det->owner == obj && ++owned == max)
          return 0;
      } else if (slot == -1) {
        slot = i;
      }
    }
    if (slot != -1)
      return &Detonator->detonators[slot];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d5aa0
DETONATOR_s *Detonator_FindNearest(nuvec_s *pos, float range,
                                   GameObject_s *owner) {
  DETONATOR_s *best = 0;
  if (Detonator != 0) {
    DETONATOR_s *d = Detonator->detonators;
    f32 best_dist = range != 0.0f ? range * range : 1.0e9f;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && (owner == 0 || d->owner == owner)) {
        f32 dist = NuVecDistSqr(pos, &d->pos, 0);
        if (dist < best_dist) {
          best_dist = dist;
          best = d;
        }
      }
    }
  }
  return best;
}

// STUB: LEGOBATMAN 0x005d5b60
DETONATOR_s *Detonator_FindOldest(GameObject_s *owner, f32 range) {
  DETONATOR_s *oldest = 0;
  if (Detonator != 0) {
    f32 oldest_time = -1.0f;
    DETONATOR_s *d = Detonator->detonators;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && d->owner == owner && !(oldest_time > d->timer)) {
        if (range < 0.0f || (d->flags & 2) ||
            NuVecDistSqr((nuvec_s *)((char *)d + 0xc),
                         (nuvec_s *)((char *)owner + 0x80), 0) <= range) {
          oldest_time = d->timer;
          oldest = d;
        }
      }
    }
  }
  return oldest;
}

// STUB: LEGOBATMAN 0x005d5c20
// close: orig walks flags (+0x29) and character (+0x34) with two separate
// pointer IVs and an extra callee-saved reg; ours folds them into one.
DETONATOR_s *Detonator_FindCharacterDetonator(GameObject_s *character) {
  if (Detonator != 0) {
    i32 count = Detonator->count;
    DETONATOR_s *list = Detonator->detonators;
    for (i32 i = 0; i < count; i++) {
      if ((list[i].flags & 1) != 0) {
        if (list[i].character == character)
          return &list[i];
      }
    }
  }
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gamemessages_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk5d5f70P {
  char pad0[0x80];
  NUVEC pos;
  char pad8c[0x1dc - 0x8c];
  f32 f1dc;
};
struct Unk5d5f70Obj {
  char pad0[0x2c];
  u16 angle;
  char pad2e[6];
  Unk5d5f70P *p;
  i32 FUN_005d5f70();
};
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern i32 IgnoreWallSplines;

// STUB: LEGOBATMAN 0x005d5f70
i32 Unk5d5f70Obj::FUN_005d5f70() {
  NUVEC b;
  NUVEC a;
  i32 z;
  a = p->pos;
  b.x = b.y = 0.0f;
  b.z = p->f1dc + 0.1;
  NuVecRotateY(&b, &b, angle);
  z = 0;
  i32 r = NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, z, z);
  IgnoreWallSplines = z;
  return r ? z + 1 : z;
}

struct Unk5d6c40Target {
  f32 x;
  char pad4[4];
  f32 z;
  char pad0c[0x2c - 0xc];
  u16 angle;
};
struct Unk5d6c40Obj {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x64 - 0x5c];
};
i32 NuAtan2D(f32 dx, f32 dy);
i32 RotDiff(u16 current, u16 target);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
extern u8 g_unk0096056c;
extern u16 g_unk00961a90;

// STUB: LEGOBATMAN 0x005d6c40
static void Unk_005d6c40(Unk5d6c40Target *t, char *obj) {
  *(u8 *)(obj + 0x9d9) = 0;
  *(u8 *)(obj + 0x9db) = g_unk0096056c;
  FastWeaponIn((GameObject_s *)obj, 0);
  *(u16 *)(obj + 0x9d0) = g_unk00961a90;
  *(Unk5d6c40Target **)(obj + 0x9bc) = t;
  u16 ang =
      (u16)NuAtan2D(t->x - *(f32 *)(obj + 0x5c), t->z - *(f32 *)(obj + 0x64));
  Unk5d6c40Target *p = *(Unk5d6c40Target **)(obj + 0x9bc);
  *(u16 *)(obj + 0x5a) = ang;
  *(f32 *)(obj + 0x958) = p->x - NuSinApprox(ang) * 0.1684;
  *(f32 *)(obj + 0x960) = p->z - NuSinApprox(ang + 0x4000) * 0.1684;
  *(u16 *)(obj + 0x9ca) = (u16)RotDiff(ang, p->angle);
}

// FUNCTION: LEGOBATMAN 0x005d7750
i32 Unk_005d7750(GameObject_s *owner) {
  if (Detonator != 0) {
    DETONATOR_s *d = Detonator->detonators;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && (f64)d->pad28 == 2.0 && owner != 0 &&
          d->owner == owner) {
        return 1;
      }
    }
  }
  return 0;
}
