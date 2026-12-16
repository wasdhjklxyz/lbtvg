// batman/, file unknown: status screen stages (0x00481070).

#include "../gameapi/sfx_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00478110
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i32 dat_009c61d8[4];
extern i32 dat_00ad1fd0[4];
extern char dat_0093d674[];
void FUN_0065e6e0(char *);

// FUNCTION: LEGOBATMAN 0x00478140
void Status_LoadVec(void) {
  FUN_0065e6e0(dat_0093d674);
  dat_00ad1fd0[3] = dat_009c61d8[1];
  dat_00ad1fd0[0] = dat_009c61d8[2];
  dat_00ad1fd0[2] = dat_009c61d8[0];
  dat_00ad1fd0[1] = dat_009c61d8[3];
}

// FUNCTION: LEGOBATMAN 0x004781a0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004781c0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00478210
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004782d0
static f32 NuCosApprox(i32 angle);

struct STATUS_STAGE_s {
  u8 pad0[0x20];
  i32 state;    // 0x20
  f32 timer;    // 0x24
  f32 duration; // 0x28
};

struct STATUSPACKET_s {
  u8 pad0[0x6c];
  f32 f6c; // 0x6c
  u8 pad1[0xc6 - 0x70];
  char bc6; // 0xc6
};

void SetDrawGoldBrick(STATUSPACKET_s *packet, i32 draw);
void NextStatusStage(STATUSPACKET_s *packet);
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);

void FUN_0064d030(i32 a);

// FUNCTION: LEGOBATMAN 0x0047e790
void FUN_0047e790(i32 unused, i32 a) { FUN_0064d030(a); }

// FUNCTION: LEGOBATMAN 0x00481070
void BonusTime_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt) {
  f32 prev;
  f32 now;
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    stage->duration = 4.0f;
    break;
  case 1:
    SetDrawGoldBrick(packet, packet->bc6);
    prev = stage->timer;
    now = stage->timer + dt;
    stage->timer = now;
    if (stage->duration <= now) {
      NextStatusStage(packet);
      return;
    }
    if (prev < 0.5f && now >= 0.5f) {
      if (packet->f6c != 0.0f)
        PlaySfx("StatusAward", 0);
      else
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    }
    break;
  }
}

struct GIZFLOW_s;
struct FLOWBOX_s;
struct GIZAIMESSAGESYS_s;

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value; // 0x28
};

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, const char *name,
                                  GIZAIMESSAGE_s *def);

struct Unk0064cdd0Entry;
void FUN_006506c0(Unk0064cdd0Entry *entry, u32 *src);
extern char dat_0093d7b0[];
extern char dat_009c621c[];
extern f32 flt_00851120;
void *memset(void *, int, unsigned int);

struct Unk4818e0Player {
  char pad0[0xb2];
  char b2;
  char b3;
  char pad4[0x8];
  u32 flags;
  char pad_c0[8];
  char c8;
};
struct Unk4818e0State {
  char pad0[0x20];
  i32 state;
  f32 t;
  f32 limit;
};
extern f32 flt_0085898c;
i32 MenuAutosaveBusyCheck(void);
i32 TriggerAutoSave(void);
void FUN_004f9aa0(void);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x004818e0
void FUN_004818e0(Unk4818e0State *s, Unk4818e0Player *p, f32 dt) {
  f32 x;
  switch (s->state) {
  case 0:
    s->state = 1;
    s->t = 0.0f;
    s->limit = flt_0085898c;
    return;
  case 1:
    x = dt + s->t;
    s->t = x;
    if (s->limit < x) {
      if (MenuAutosaveBusyCheck() == 0) {
        s->state = 2;
        FUN_004f9aa0();
        if (TriggerAutoSave() == 0) {
          s->state = 3;
          NewMenuBatte(1000, -1, -1);
        }
      }
    }
    return;
  case 2:
  case 3:
    if (MenuAutosaveBusyCheck() == 0) {
      s->state = 4;
      s->t = 0.0f;
      s->limit = 1.0f;
    }
    return;
  case 4:
    x = dt + s->t;
    s->t = x;
    if (s->limit <= x) {
      u32 f = p->flags;
      if (!(f & 0x400) && p->c8 == 0 && !(f & 0x40) && p->b3 == 0 &&
          p->b2 == 0) {
        p->flags = f | 0x1000;
      }
      FUN_0064d030((i32)p);
    }
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x00481af0
void FUN_00481af0(void) {
  u32 buf[12];
  memset(buf, 0, sizeof(buf));
  *(f32 *)&buf[8] = flt_00851120;
  buf[0] = (u32)dat_009c621c;
  buf[1] = 0x4014e7;
  buf[3] = 0x4012da;
  buf[2] = 0x40191a;
  buf[5] = 0x401a41;
  buf[6] = 0x64f380;
  buf[7] = 0x64f480;
  buf[4] = 0x40287e;
  FUN_006506c0((Unk0064cdd0Entry *)dat_0093d7b0, buf);
}

// FUNCTION: LEGOBATMAN 0x00482ed0
void GizAction_SetAIMessage(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            int count) {
  f32 value = 0.0f;
  i32 mode = 0;
  char *name = 0;
  for (i32 index = 0; index < count; index++) {
    char *argument = NuStrIStr(params[index], "Name");
    if (argument != 0)
      name = argument + NuStrLen("Name") + 1;
    else if ((argument = NuStrIStr(params[index], "Val")) != 0) {
      argument += NuStrLen("Val") + 1;
      value = NuAToF(argument);
    } else if ((argument = NuStrIStr(params[index], "increment=")) != 0) {
      argument += NuStrLen("increment=");
      value = NuAToF(argument);
      mode = 1;
    } else if ((argument = NuStrIStr(params[index], "decrement=")) != 0) {
      argument += NuStrLen("decrement=");
      value = NuAToF(argument);
      mode = -1;
    }
  }
  GIZAIMESSAGE_s *message = CheckGizAIMessage(gizaimessagesys, name, 0);
  switch (mode) {
  case 0:
    message->value = value;
    break;
  case 1:
    message->value = message->value + value;
    break;
  case -1:
    message->value = message->value - value;
    break;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_status_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
