// gameapi/arcade_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "gameapi_types.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00648080
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00648120
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct TIMER_s {
  union {
    struct {
      f32 time_elapsed;
      f32 last_time_elapsed;
      f32 time_elapsed_mod_seconds;
    };
    NUVEC elapsed_components;
  };
  i32 update_count;
};
typedef struct TIMER_s TIMER;

i32 Arcade;

i32 Arcade_BothPlayersActive();

static f32 Arcade_NeedTwoPlayers_Scale = 1.0f;

f32 FRAMETIME;

float SeekLinearF(float current, float target, float step);

TIMER GameTimer;

void GameAudio_PlaySfx(i32, nuvec_s *, i32, i32);

struct ARCADE_MODE_s {
  i16 *text;
  i32 target;
  i32 field8_0x8;
};

struct ARCADEITEM_s {
  i16 *level_text;
  i8 level;
  u8 level_count;
  u16 pad_06;
  i16 *mode_text;
  char field_c_0xc;
  u8 mode_count;
  u16 pad_0e;
  i16 *play_text;
  i8 play;
  u8 play_count;
  u16 pad_16;
};

ARCADE_MODE_s Arcade_Mode[];

ARCADEITEM_s ArcadeItem;

i32 Players_BothActive();

// FUNCTION: LEGOBATMAN 0x00648140
bool ArcadeBothPlayersActive(void) { return Players_BothActive() != 0; }

struct ArcLevel {
  char pad0[0x84];
  u8 idx;
};
struct ArcSave {
  char b[12];
};
extern signed char g_unk0093f548;
extern ArcSave *Game_AreaSave;
// FUNCTION: LEGOBATMAN 0x00648170
ArcLevel *FUN_00648170(i32 *out, ArcLevel **tbl[]) {
  ArcLevel *l = *tbl[g_unk0093f548];
  if (l && Game_AreaSave && Game_AreaSave[l->idx].b[2] != 0)
    return l;
  if (out)
    *out = 1;
  return 0;
}

// from saga legoapi/menus/screens/arcade.cpp
// FUNCTION: LEGOBATMAN 0x006481b0
i32 Arcade_GetMode(u32 *flags) {
  if (Arcade == 0) {
    if (flags != NULL) {
      *flags = 0;
    }
    return -1;
  }
  if (flags != NULL) {
    *flags = Arcade_Mode[ArcadeItem.field_c_0xc].field8_0x8;
  }
  return ArcadeItem.field_c_0xc;
}

// name is a Mac pairing hint (order): verify
// from saga legoapi/menus/screens/arcade.cpp
// FUNCTION: LEGOBATMAN 0x006481f0
void Arcade_ResetPanel() { Arcade_NeedTwoPlayers_Scale = 1.0f; }

// from saga legoapi/menus/screens/arcade.cpp
// FUNCTION: LEGOBATMAN 0x00648200
void Arcade_UpdatePanel(i32 paused) {
  if (Arcade == 0 || paused != 0 || Arcade_BothPlayersActive()) {
    Arcade_NeedTwoPlayers_Scale = 1.0f;
  } else {
    Arcade_NeedTwoPlayers_Scale =
        SeekLinearF(Arcade_NeedTwoPlayers_Scale, 1.0f, FRAMETIME);
    if (static_cast<i32>(GameTimer.time_elapsed * 2.0f) !=
        static_cast<i32>(GameTimer.last_time_elapsed * 2.0f)) {
      GameAudio_PlaySfx(0x48, NULL, 0, 0); // saga (TCS) plays 0x35
    }
  }
}

i32 Players_BothActive();
void Arcade_AwardPoint(i32 player_index, i32 a, i32 extra);

// GLOBAL: LEGOBATMAN 0x00aca440
extern i32 Arcade_PlayerKills[2];

#if 0
f32 NuFmod(f32 a, f32 b);

f32 NuTrigTable[NUTRIGTABLE_COUNT];

char **TTab;

i16 tARCADE_NEEDTWOPLAYERS;

void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                     u8 green, u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, u32 alpha);

// from saga legoapi/menus/screens/arcade.cpp
// STUB: LEGOBATMAN 0x00648290
// heavy x87; Batman calls a sine helper FUN_00648080 and reads the text id via
// a pointer at 0xad117c
void Arcade_DrawPanel(i32 paused) {
    if (Arcade == 0 || paused != 0 || Arcade_BothPlayersActive()) {
        return;
    }
    f32 phase = NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    i32 angle = static_cast<i32>((phase + phase) * 65536.0f);
    i32 alpha = static_cast<i32>((NuTrigTable[(angle >> 1) & 0x7fff] * 0.2f + 0.8f) * 128.0f);
    f32 scale = Arcade_NeedTwoPlayers_Scale * 0.6f;
    SmartTextEx(TTab[tARCADE_NEEDTWOPLAYERS], 0.0f, -0.55f, 1.0f, scale, scale, scale, 0, 255, 0, 0,
                Arcade_NeedTwoPlayers_Scale * 1.7f, 1, NULL, 0, alpha);
}
#endif

struct ArcMsg {
  char *text;
  NUVEC *position;
  NUVEC *target_position;
  f32 scale;
  f32 target_scale;
  i32 pad14;
  u32 flags;
  f32 duration;
  char pad20[8];
  void *special;
  char pad2c[0x23];
  u8 slot_flags;
};
struct ArcObj {
  char pad0[0xe];
  u8 active;
  char pad1;
};
struct ArcWorld {
  char pad0[0x2b04];
  ArcObj *level_objects;
};
struct ArcCData {
  char pad0[0x16];
  i16 icon_model;
  char pad18[0x30];
};
struct ArcGCData {
  char pad0[0x22b];
  u8 variant;
  char pad22c[0x240 - 0x22c];
};
struct ArcPlayer;
extern ArcPlayer *Player[2];
extern ArcMsg AddGameMsg_Default;
extern ArcCData *CDataList;
extern ArcGCData *GCDataList;
extern ArcWorld *WORLD;
extern i32 g_unk00ad1168[2];
extern i32 g_unk00ad1170[2];
extern i32 g_unk0093f4dc[];
extern signed char g_unk0093f558;
extern i32 g_unk009630a4;
extern f32 g_unk00966918;
extern i32 g_unk009631b0;
extern i32 g_unk009631ac;
extern void *GameCam;
i32 qrand(void);
void SetBonusWinner(i32 player);
void NewMenuBatte(i32, i32, i32);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flag);
void GameCam_Judder(void *camera, f32 amount, i32 axis, NUVEC *source);
void GameCam_NewShake(void *camera, f32 amount, f32 duration, f32 extra);
void *AddGameMsg(ArcMsg *message);
extern "C" int NuSPrintf(char *buf, char *fmt, ...);

// FUNCTION: LEGOBATMAN 0x00648390
void Arcade_AwardPoint(i32 player_index, i32 reset_score, i32 unused) {
  ArcMsg message = AddGameMsg_Default;
  NUVEC position;
  char text[32];
  i32 earned;
  i32 goal;
  i32 icon;
  i32 character_id;
  if (reset_score != 0) {
    g_unk00ad1170[player_index] = 0;
    earned = 1;
  } else {
    if (BonusWinner != -1) {
      return;
    }
    if (Players_BothActive()) {
      earned = 1;
      goal = g_unk0093f4dc[g_unk0093f558];
      g_unk00ad1168[player_index]++;
      if (goal > 0 && g_unk00ad1168[player_index] >= goal) {
        SetBonusWinner(player_index);
        BonusWinFlag = 0;
        NewMenuBatte(g_unk009630a4, -1, -1);
        g_unk00ad1170[player_index]++;
      }
    } else {
      earned = 0;
      GameAudio_PlaySfx(0x45, NULL, 0, 0);
      NewRumbleAllPlayers(0.0f, 0.2f, 0, 1);
    }
  }
  if (earned != 0) {
    GameCam_Judder(NULL, qrand() < 0x8000 ? -0.6f : 0.6f, 2, 0);
    NewRumbleAllPlayers(1.0f, 0.1f, 0, 1);
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
    GameAudio_PlaySfx(0x3f, NULL, 0, 0);
    GameAudio_PlaySfx(0x39, NULL, 0, 0);
  }
  if (reset_score != 0) {
    NuSPrintf(text, "%i", g_unk00ad1170[player_index]);
  } else {
    NuSPrintf(text, "%i", g_unk00ad1168[player_index]);
  }
  if (player_index == 0) {
    position.x = -0.015f;
    message.slot_flags = 8;
  } else {
    position.x = 0.015f;
    message.slot_flags = 2;
  }
  position.y = STATSPOSY;
  position.z = 1.0f;
  message.text = text;
  message.target_position = message.position = &position;
  message.scale = 0.7f;
  message.target_scale = 2.1f;
  message.flags = 0x4028;
  message.duration = 2.0f;
  AddGameMsg(&message);
  if (reset_score != 0) {
    return;
  }
  if (earned == 0) {
    Arcade_NeedTwoPlayers_Scale = 1.5f;
    return;
  }
  character_id = *(i16 *)((char *)Player[player_index] + 0x15b0);
  icon = CDataList[character_id].icon_model;
  if (icon == -1) {
    return;
  }
  if (GCDataList[character_id].variant == 0 && icon != g_unk009631b8) {
    icon++;
  }
  position.x = 0.0f;
  position.y = g_unk00966918;
  position.z = 1.0f;
  message = AddGameMsg_Default;
  message.scale = 0.333f;
  message.target_scale = 0.555f;
  message.position = &position;
  message.special = &WORLD->level_objects[icon];
  message.flags = 0x14120;
  message.duration = 2.5f;
  AddGameMsg(&message);
  {
    i32 marker = player_index == 0 ? g_unk009631b0 : g_unk009631ac;
    if (WORLD->level_objects[marker].active != 0) {
      message.special = &WORLD->level_objects[marker];
      AddGameMsg(&message);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006486e0
void Arcade_PlayerKilled(i32 player_index, i32 extra) {
  if ((player_index == 0 || player_index == 1) &&
      (Arcade_Mode[ArcadeItem.field_c_0xc].field8_0x8 & 1) != 0) {
    if (Players_BothActive()) {
      ++Arcade_PlayerKills[player_index];
      Arcade_AwardPoint(player_index, 0, extra);
    } else {
      Arcade_AwardPoint(player_index, 0, 0);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_arcade_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct ArcPlayerB88 {
  u32 count;
  f32 f4;
};
struct ArcPlayer {
  char pad0[0xb88];
  ArcPlayerB88 *b88;
};
struct ArcThreshold {
  u32 threshold;
  u32 flags;
  u32 pad;
};
extern ArcThreshold g_unk0093f4f4[];
extern signed char g_unk0093f550;
extern ArcPlayer *Player[2];
extern f32 g_unk00966914;

extern u32 g_unk00aca448[];
void PlaySfx(char *name, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x00648740
void Arcade_PadLight(i32 p) {
  if ((p == 0 || p == 1) && (g_unk0093f4f4[g_unk0093f550].flags & 2)) {
    if (Players_BothActive()) {
      g_unk00aca448[p] += 1;
      PlaySfx("env_padLight_on", NULL);
      if (Player[p] && Player[p]->b88) {
        Player[p]->b88->f4 = 1.5f;
      }
      if (g_unk00aca448[p] >= g_unk0093f4f4[g_unk0093f550].threshold) {
        Arcade_AwardPoint(p, 0, 0);
        g_unk00aca448[0] = 0;
        g_unk00aca448[1] = 0;
        if (Player[p == 0] && Player[p == 0]->b88) {
          Player[p == 0]->b88->f4 = 1.5f;
        }
      }
    } else {
      GameAudio_PlaySfx(0x45, NULL, 0, 0);
      if (Player[p] && Player[p]->b88) {
        Player[p]->b88->f4 = 1.5f;
      }
      g_unk00966914 = 1.5f;
    }
  }
}

// STUB: LEGOBATMAN 0x00648850
void FUN_00648850(i32 p, i32 *out, i32 value) {
  i32 p2;
  i32 *out_local2 = out;
  i32 p22 = p;
  ArcPlayer *value22;
  i32 *out_local = out_local2;
  i32 value_local2;
  i32 value_local = value_local2;
  value_local2 = value;
  p2 = p22;
  if (!(((p2 == 0 || p2 == 1) && (g_unk0093f4f4[g_unk0093f550].flags & 4)))) {
  } else {
    if (Players_BothActive()) {
      if (Player[p2] && Player[p2]->b88 &&
          Player[p2]->b88->count >= g_unk0093f4f4[g_unk0093f550].threshold) {
        ArcPlayer *temp5;
        ArcPlayer *temp7;
        ArcPlayer *value29;
        Arcade_AwardPoint(p2, 0, 0);
        value22 = Player[0];
        if (*Player && value22->b88) {
          ArcPlayerB88 *temp3;
          temp3 = value22->b88;

          temp3->count = 0;
        }
        temp5 = Player[1];
        value29 = temp5;
        if (value29 && value29->b88) {
          value29->b88->count = 0;
        }
        temp7 = Player[p2 == 0];
        if (temp7 && Player[p2 == 0]->b88) {
          ArcPlayerB88 *temp10;

          temp10 = (Player[p2 == 0]->b88);
          temp10->f4 = 1.5f;
        }
      }
    } else {
      i32 v = value;
      g_unk00966914 = 1.25f;
      *out_local = value_local;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00648940
void Unk_00648940(void) {}
