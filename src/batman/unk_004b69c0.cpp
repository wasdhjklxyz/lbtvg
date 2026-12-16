// batman/unk_004b69c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004b69c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004b69e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004b69c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

struct MISSIONSYS {
  u8 pad00[0x1c];
  u8 count; // 0x1c
};

f32 SeekValF(f32 current, f32 target, f32 rate);

extern f32 MissionIconGap;  // 0x0094162c
extern f32 MissionIconStep; // 0x00941630

static i32 MissionMenuSelection;   // 0x009cb024
static f32 MissionIconTargetX[20]; // 0x009cafd0
static f32 MissionIconX[20];       // 0x009caf80

struct TIMER;
struct MENU;
extern u8 LevLock[];
extern f32 LevTime[];
extern i32 g_unk0099e384;
struct GAMEMENU_e0 {
  char pad[0xe0];
};
extern GAMEMENU_e0 GameMenu[];
extern TIMER JoinInTimer;
void MenuRememberCursor(void *menu);
void MenuReset(void);
void ResetTimer(TIMER *timer, f32 reset_time);

// FUNCTION: LEGOBATMAN 0x004b6a10
void EndMissionsMenu() {
  LevLock[3] = 1;
  LevTime[3] = 0.6f;
  MenuRememberCursor(&GameMenu[g_unk0099e384]);
  MenuReset();
  ResetTimer(&JoinInTimer, 0.0f);
}

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOBATMAN 0x004b6a70
static void UpdateMissionIconX(MISSIONSYS *system, i32 initialize) {
  i32 index;
  f32 x;
  for (index = 0; index < system->count; ++index) {
    if (index < MissionMenuSelection) {
      x = 0.0f - MissionIconGap -
          (MissionMenuSelection - index) * MissionIconStep;
    } else if (index == MissionMenuSelection) {
      x = 0.0f;
    } else {
      x = 0.0f + MissionIconGap +
          (index - MissionMenuSelection) * MissionIconStep;
    }
    MissionIconTargetX[index] = x;
    if (initialize != 0) {
      MissionIconX[index] = x;
    } else {
      MissionIconX[index] = SeekValF(MissionIconX[index], x, 5.0f);
    }
  }
}

// Keeps UpdateMissionIconX alive until its real callers are matched.
void Unk_Caller_004b6a70(MISSIONSYS *system) { UpdateMissionIconX(system, 1); }

struct MS_MISSION {
  u8 pad00[0x10];
  u16 time;
  u8 pad12[6];
};
struct MS_ACTIVE {
  u8 pad00[0x12];
  i8 index;
};
struct MS_SYS {
  MS_MISSION *missions;
  MS_ACTIVE *active_mission;
  u8 pad08[0x15];
  u8 state;
};
extern MS_SYS *MissionSys;
extern i32 MenuStopDraw;
extern i32 menu_flash;
extern f32 g_unk00a96020;
extern f32 g_unk00a95fd0;
extern f32 STATSPOSY;
extern char **TTab;
extern i16 g_unk009cd70c;
f32 NuFmod(f32 a, f32 b);
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                          f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                          u8 green, u8 blue, f32 max_width, i32 max_lines);

// FUNCTION: LEGOBATMAN 0x004b76b0
void MenuDrawEndMission(MENU *menu) {
  char text[32];
  i32 index;
  f32 remaining;
  if (MenuStopDraw != 0) {
    return;
  }
  if (MissionSys->state == 2) {
    if ((f64)NuFmod(g_unk00a96020, 0.3f) < (f64)0.2f) {
      index = MissionSys->active_mission->index;
      remaining = (f32)(i32)MissionSys->missions[index].time - g_unk00a95fd0;
      if (remaining < 0.0f) {
        remaining = 0.0f;
      }
      Text_MakeTime(remaining, 0, 1, 1, text);
      Text3D(text, 0.0f, STATSPOSY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
    }
  } else {
    i32 colour_a = 255;
    i32 colour_b = 63;
    if (menu_flash != 0) {
      colour_a = 191;
      colour_b = 31;
    }
    SmartText(TTab[g_unk009cd70c], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0,
              colour_a, colour_b, 0, 1.7f, 1);
  }
}

struct Unk4b7890Obj {
  char pad0[0x1d];
  u8 mode;
};
struct Unk4b7890Player {
  char pad0[0x1fc];
  u32 b1fc;
};
i32 qrand(void);
void SetBonusWinner(i32 player);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);
void ClearUnk5d31f0Slots(void);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern i32 netclient;
extern i32 BonusWinFlag;
extern i32 BonusWinner;
extern Unk4b7890Player *Player[];

// FUNCTION: LEGOBATMAN 0x004b7890
void FUN_004b7890(Unk4b7890Obj *obj, i32 mode, i32 b) {
  if (netclient == 0 || b == 0) {
    obj->mode = mode;
    SetBonusWinner(qrand() / 0x8000);
    if (Player[BonusWinner] == 0 || !(Player[BonusWinner]->b1fc & 0x80))
      BonusWinner = BonusWinner == 0;
    BonusWinFlag = 0;
    NewMenuBatte(9, -1, -1);
    ClearUnk5d31f0Slots();
    if (mode == 3)
      GameAudio_PlaySfx(0x39, 0, 0, 0);
  }
}

struct Unk4b7950Arg {
  char pad0[4];
  i16 *p4;
  f32 f8;
  char padc[0x11];
  u8 mode;
};
struct Unk4b7950Obj {
  char pad0[0x1e8];
  u32 f1e8;
  u32 f1ec;
  u32 f1f0;
  u32 f1f4;
  char pad1f8[4];
  u8 b1fc;
};
i32 GetMenuID();
extern f32 g_unk00851400;
extern i32 HIGHGAMEOBJECT;
extern char *Obj;
extern "C" Unk4b7950Obj *FindGameObject(i32 id, u32 a, u32 b, u32 c, u32 d);

// STUB: LEGOBATMAN 0x004b7950
void FUN_004b7950(Unk4b7950Arg *arg) {
  Unk4b7950Obj *o = FindGameObject(*arg->p4, 0, 0, 1, 0);
  if (!(g_unk00851400 > arg->f8) && GetMenuID() != 9) {
    u32 lo, hi;
    if (o) {
      lo = o->f1e8;
      hi = o->f1ec;
    } else {
      lo = 0;
      hi = 0;
      char *p = Obj + 0x1fc;
      for (i32 n = HIGHGAMEOBJECT; n > 0; n--, p += 0x1648) {
        u32 fl = *(u32 *)p;
        if ((fl & 1) && (fl & 0x1000) && *(u8 *)(p + 0x5b) == 0 &&
            *(u8 *)(p + 0x50) == 0xff) {
          lo |= *(u32 *)(p - 0x14);
          hi |= *(u32 *)(p - 0x10);
        }
      }
    }
    Unk4b7950Obj **pp = (Unk4b7950Obj **)Player;
    for (; pp < (Unk4b7950Obj **)&Player[2]; pp++) {
      Unk4b7950Obj *pl = *pp;
      if (pl && (pl->b1fc & 0x80) && ((pl->f1f0 & lo) | (pl->f1f4 & hi)))
        goto found;
    }
    return;
  found:
    if (netclient != 0)
      return;
    arg->mode = 2;
    SetBonusWinner(qrand() / 0x8000);
    if (Player[BonusWinner] == 0 || !(Player[BonusWinner]->b1fc & 0x80))
      BonusWinner = BonusWinner == 0;
    BonusWinFlag = 0;
    NewMenuBatte(9, -1, -1);
    ClearUnk5d31f0Slots();
  }
}
