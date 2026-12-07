// batman/unk_005bd720.cpp: TU of unknown name; saga keeps this code in
// legoapi/menus/screens/gamestructure.cpp (Mac: PauseGame .. Game_Configure).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

// Header statics: this TU's copies (Game_Configure inlines NuFabs).
// FUNCTION: LEGOBATMAN 0x005bd700
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005bd720
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005bd720(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

void Cheats_TurnOff(i32 cheat);

// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00ab0940
extern i32 NetPaused;

struct MusicManager {
  void SetFader(f32 volume, f32 time);
  void PauseTrack(i32 classes);
  void ResumeTrack(i32 classes);
  i32 GetTrackHandle(u32 classes, const char *name);
};

// GLOBAL: LEGOBATMAN 0x00a95dc0
extern MusicManager music_man;

class InteractiveDisplay;
class InteractiveDisplayManager {
public:
  static InteractiveDisplay *GetTransitioningDisplay();
};

void Unk0070a4c0(i32 a);
void NuSound3StopRumble(void);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);
typedef struct TIMER_s TIMER;
void ResetTimer(TIMER *timer, f32 reset_time);
struct nuvec_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void Unk0051f530(i32 pad_index);

// GLOBAL: LEGOBATMAN 0x00ad7400
extern i32 memcard_autosaveenabled;
// GLOBAL: LEGOBATMAN 0x00ad73a4
extern i32 memcard_autosavedisabled;
// GLOBAL: LEGOBATMAN 0x0096308c
extern i32 g_unk0096308c;
// GLOBAL: LEGOBATMAN 0x00a95fc0
extern TIMER PauseTimer;
// GLOBAL: LEGOBATMAN 0x00a96008
extern f32 DoubleScoreTime;
// GLOBAL: LEGOBATMAN 0x00a9600c
extern TIMER JoinInTimer;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x0096069c
extern f32 TOGGLEHOLDTIME;
// GLOBAL: LEGOBATMAN 0x00ab0948
extern void (*PauseGame_ExtraCodeFn)(void);
// GLOBAL: LEGOBATMAN 0x00ab0944
extern i32 g_unk00ab0944;

// from saga legoapi/menus/screens/gamestructure.cpp
// FUNCTION: LEGOBATMAN 0x005bd740
void PauseGame(i32 pad_index) {
  if (InteractiveDisplayManager::GetTransitioningDisplay() != NULL)
    return;
  Paused = 1;
  Unk0070a4c0(1);
  music_man.SetFader(0.0f, 0.5f);
  music_man.PauseTrack(0x10);
  NuSound3StopRumble();
  if (memcard_autosaveenabled != 0 && memcard_autosavedisabled != 0)
    NewMenuBatte(0x3f3, 0, -1);
  else
    NewMenuBatte(g_unk0096308c, 0, -1);
  ResetTimer(&PauseTimer, 0.0f);
  GameAudio_PlaySfx(0x49, NULL, 0, 0);
  DoubleScoreTime = 0.0f;
  ResetTimer(&JoinInTimer, 0.0f);
  pause_i_pad = pad_index;
  Unk0051f530(pad_index);
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL) {
      Player[i]->f120c = 0.0f;
      Player[i]->f1234 = TOGGLEHOLDTIME;
      Player[i]->f1400 = 0.0f;
    }
  }
  if (PauseGame_ExtraCodeFn != NULL)
    PauseGame_ExtraCodeFn();
  g_unk00ab0944 = 1;
}

void NeedScreenGrab(i32 needed);

// GLOBAL: LEGOBATMAN 0x00acb7b8
extern i32 CutInstEndCount;
// GLOBAL: LEGOBATMAN 0x00963090
extern i32 g_unk00963090;

// from saga legoapi/menus/screens/gamestructure.cpp
// FUNCTION: LEGOBATMAN 0x005bd980
void NetworkSyncPause() {
  if (Paused == 0)
    NeedScreenGrab(1);
  Paused = 1;
  CutInstEndCount = 0;
  Unk0070a4c0(1);
  NewMenuBatte(g_unk00963090, 0, -1);
  ResetTimer(&PauseTimer, 0.0f);
  music_man.SetFader(0.0f, 0.5f);
  music_man.PauseTrack(0x10);
  NuSound3StopRumble();
  DoubleScoreTime = 0.0f;
  ResetTimer(&JoinInTimer, 0.0f);
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL) {
      Player[i]->f120c = 0.0f;
      Player[i]->f1234 = TOGGLEHOLDTIME;
      Player[i]->f1400 = 0.0f;
    }
  }
  if (PauseGame_ExtraCodeFn != NULL)
    PauseGame_ExtraCodeFn();
}

struct GAMEMENU_s {
  u8 pad0[0xe0];
};

// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 GameMenuLevel;
// GLOBAL: LEGOBATMAN 0x00ab094c
extern void (*ResumeGame_ExtraCodeFn)(void);

void MenuRememberCursor(GAMEMENU_s *menu);
void MenuReset(void);
void Unk005d50e0(void);
void Unk00647eb0(void);

// from saga legoapi/menus/screens/gamestructure.cpp
// FUNCTION: LEGOBATMAN 0x005bdb90
void ResumeGame(i32 play_sound) {
  Paused = 0;
  NetPaused = 0;
  Unk0070a4c0(0);
  MenuRememberCursor(&GameMenu[GameMenuLevel]);
  MenuReset();
  music_man.SetFader(1.0f, 0.5f);
  music_man.ResumeTrack(0x10);
  if (play_sound != 0)
    GameAudio_PlaySfx(0x4a, NULL, 0, 0);
  if (ResumeGame_ExtraCodeFn != NULL)
    ResumeGame_ExtraCodeFn();
  Unk005d50e0();
  Unk00647eb0();
}

// FUNCTION: LEGOBATMAN 0x005bdc20
void ClearPause() {
  Paused = 0;
  NetPaused = 0;
}

// GLOBAL: LEGOBATMAN 0x009c5a10
extern i32 NewMode;
// GLOBAL: LEGOBATMAN 0x009608ac
extern i32 reset_load;

// FUNCTION: LEGOBATMAN 0x005bdc30
void NewGameMode() {
  NewMode = 1;
  reset_load = 1;
}

typedef struct OPTIONSSAVE_s {
  u8 pad0[0xd];
  u8 brightness; // 0x0d, tenths
} OPTIONSSAVE_s;

// GLOBAL: LEGOBATMAN 0x00ab0578
extern OPTIONSSAVE_s *Game_OptionsSave;

f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void NuVideoSetBrightness(float value);

// FUNCTION: LEGOBATMAN 0x005bdc40
void RestoreOptions() {
  SetSfxVolumeFromOptions0059f430(Game_OptionsSave);
  SetMusicVolumeFromOptions0059f3c0(Game_OptionsSave);
  if (Game_OptionsSave != NULL)
    NuVideoSetBrightness((f32)Game_OptionsSave->brightness / 10.0f);
}

// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;
// GLOBAL: LEGOBATMAN 0x00960304
extern i32 SuperStoryEpisode;
// GLOBAL: LEGOBATMAN 0x00a96030
extern TIMER SuperStoryTimer;
// GLOBAL: LEGOBATMAN 0x00ab0858
extern i32 SuperStoryScore;
// GLOBAL: LEGOBATMAN 0x00ab0884
extern i32 g_unk00ab0884;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x005bdc90
void InitSuperStory(i32 episode) {
  SuperStory = 1;
  SuperStoryEpisode = episode;
  ResetTimer(&SuperStoryTimer, 0.0f);
  SuperStoryScore = 0;
  g_unk00ab0884 = 0;
  FreePlay = 0;
  Cheats_TurnOff(0);
}

typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);

// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;

// FUNCTION: LEGOBATMAN 0x005bdcd0
i32 InStory() {
  if (FreePlay != 0 || ChallengeMode != 0 || Mission_Active(0) != 0 ||
      Arcade != 0) {
    return 0;
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ad31bc
extern i32 g_unk00ad31bc;
// GLOBAL: LEGOBATMAN 0x00ab39e8
extern WORLDINFO_s WorldInfo[];
// GLOBAL: LEGOBATMAN 0x00a958b4
extern nugscn_s *g_unk00a958b4;
// GLOBAL: LEGOBATMAN 0x00a958cc
extern nugscn_s *big_icon_scene;
// GLOBAL: LEGOBATMAN 0x00a958c8
extern nugscn_s *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x00a958c4
extern nugscn_s *vehicle_scene;

void WorldInfo_Dump(WORLDINFO_s *world);
void DumpAreaData(i32 mode, i32 last_area);
void NuGScnRemove(nugscn_s *scene);
void BackDrop_Dump();

// FUNCTION: LEGOBATMAN 0x005bdd10
i32 Game_Exit(i32 last_area) {
  if (g_unk00ad31bc != 0) {
    if (WorldInfo[0].i114 != 0)
      WorldInfo_Dump(&WorldInfo[0]);
    if (WorldInfo[1].i114 != 0)
      WorldInfo_Dump(&WorldInfo[1]);
    DumpAreaData(1, last_area);
    if (g_unk00a958b4 != NULL)
      NuGScnRemove(g_unk00a958b4);
    if (big_icon_scene != NULL)
      NuGScnRemove(big_icon_scene);
    if (area_scene != NULL)
      NuGScnRemove(area_scene);
    if (things_scene != NULL)
      NuGScnRemove(things_scene);
    if (vehicle_scene != NULL)
      NuGScnRemove(vehicle_scene);
    BackDrop_Dump();
    return last_area;
  }
  return 0;
}

struct AREADATA_s {
  u8 pad0[0x7c];
  u32 flags; // 0x7c
  u8 pad80[0x8c - 0x80];
  u16 challenge_trial_time; // 0x8c
  u8 pad8e[0x98 - 0x8e];
  i32 i98[2]; // 0x98, indexed by FreePlay (TrueHeroBarActive)
  u8 pada0[0xbc - 0xa0];
};

typedef struct AREASAVE_s {
  u8 done[2]; // indexed by FreePlay (TrueHeroBarActive)
  u8 pad2;
  u8 area_complete; // 0x03
  u8 pad4[0xc - 4];
} AREASAVE_s;

// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 GAMEDEMO;
// GLOBAL: LEGOBATMAN 0x00aca594
extern AREASAVE_s *Game_AreaSave;
// GLOBAL: LEGOBATMAN 0x00aca430
extern i32 g_unk00aca430;
// GLOBAL: LEGOBATMAN 0x00aca43c
extern i32 g_unk00aca43c;

i32 CutScenePlayer_Active(void);
LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);

// FUNCTION: LEGOBATMAN 0x005bddc0
LEVELDATA_s *CanSaveAndExit(WORLDINFO_s *world) {
  if (GAMEDEMO == 0 && SuperStory == 0 && world->area != NULL &&
      (world->area->flags & 0x146) == 0 && Mission_Active(NULL) == NULL &&
      ChallengeMode == 0 && Arcade == 0 && CutScenePlayer_Active() == 0 &&
      Game_AreaSave != NULL && Game_AreaSave[world->i124].area_complete != 0 &&
      (g_unk00aca430 > 0 || g_unk00aca43c != 0))
    return Area_FindStatusLevel(world->area, NULL);
  return NULL;
}

typedef struct STATUSCOLLECT_s {
  u16 completion_points; // 0x00
  u8 gold_bricks;        // 0x02
  u8 flags;              // 0x03, 1: 100%, 2: all gold bricks
} STATUSCOLLECT_s;

// GLOBAL: LEGOBATMAN 0x00ab08ac
extern STATUSCOLLECT_s *Game_CompletionSave;
// GLOBAL: LEGOBATMAN 0x00ab0904
extern i32 COMPLETIONPOINTS;
// GLOBAL: LEGOBATMAN 0x00ab0930
extern i32 GOLDBRICKPOINTS;
// GLOBAL: LEGOBATMAN 0x00ab0960
extern void (*Game_100PercentFn)(void);
// GLOBAL: LEGOBATMAN 0x00ab0964
extern void (*Game_AllGoldBricksFn)(void);

// FUNCTION: LEGOBATMAN 0x005bde60
void AddToCompletionPoints(u32 points) {
  if (Game_CompletionSave != NULL &&
      Game_CompletionSave->completion_points < COMPLETIONPOINTS) {
    Game_CompletionSave->completion_points += points;
    if (Game_CompletionSave->completion_points >= COMPLETIONPOINTS) {
      Game_CompletionSave->completion_points = COMPLETIONPOINTS;
      if ((Game_CompletionSave->flags & 1) == 0) {
        if (Game_100PercentFn != NULL)
          Game_100PercentFn();
        Game_CompletionSave->flags |= 1;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005bdec0
i32 Game_100PercentComplete() {
  if (Game_CompletionSave != NULL && (Game_CompletionSave->flags & 1))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bdee0
void AddToGoldBricks() {
  if (GOLDBRICKPOINTS > 0 && Game_CompletionSave != NULL &&
      Game_CompletionSave->gold_bricks < GOLDBRICKPOINTS) {
    Game_CompletionSave->gold_bricks++;
    if (Game_CompletionSave->gold_bricks == GOLDBRICKPOINTS &&
        (Game_CompletionSave->flags & 2) == 0) {
      if (Game_AllGoldBricksFn != NULL)
        Game_AllGoldBricksFn();
      Game_CompletionSave->flags |= 2;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005bdf30
i32 Game_GotAllGoldBricks() {
  if (Game_CompletionSave != NULL && (Game_CompletionSave->flags & 2))
    return 1;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ad7390
extern i32 memcard_autosaveneeded;
// GLOBAL: LEGOBATMAN 0x00ad73a0
extern i32 memcard_autosaveinprogress;

// FUNCTION: LEGOBATMAN 0x005bdf50
i32 Game_AutoSaving() {
  if (memcard_autosaveneeded != 0 || memcard_autosaveinprogress != 0)
    return 1;
  return 0;
}

struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x00a96370
extern i32 LookAtBoth;

// FUNCTION: LEGOBATMAN 0x005bdf70
void SetBonusWinner(i32 player) {
  BonusWinner = player;
  GameCam_Blend(GameCam, 1.5f, 0.0f, 1);
  LookAtBoth = 1;
}

// GLOBAL: LEGOBATMAN 0x00ab085c
extern TIMER ChallengeTimer;
// GLOBAL: LEGOBATMAN 0x00aca434
extern i32 g_unk00aca434;

// FUNCTION: LEGOBATMAN 0x005bdfb0
void InitChallenge(i32 area) {
  ChallengeMode = 1;
  ResetTimer(&ChallengeTimer, 0.0f);
  Cheats_TurnOff(0);
  g_unk00aca434 = 0;
}

i32 qrand(void);
void ResetGameMessages(void);

// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
// GLOBAL: LEGOBATMAN 0x00ab088c
extern i32 BonusWinFlag;
// GLOBAL: LEGOBATMAN 0x009630c0
extern i32 g_unk009630c0;

// from saga legoapi/world/missions.cpp
// FUNCTION: LEGOBATMAN 0x005bdfe0
void EndChallenge(i32 mode, i32 b) {
  if (netclient == 0 || b == 0) {
    ChallengeMode = mode;
    SetBonusWinner(qrand() / 0x8000);
    if (Player[BonusWinner] == NULL || !(Player[BonusWinner]->b1fc & 0x80))
      BonusWinner = BonusWinner == 0;
    BonusWinFlag = 0;
    NewMenuBatte(g_unk009630c0, -1, -1);
    ResetGameMessages();
    if (mode == 3)
      GameAudio_PlaySfx(0x39, NULL, 0, 0);
  }
}

typedef struct MENU_s {
  f32 menu_time; // 0x00
} MENU_s;

void CompleteLevel(WORLDINFO_s *world);
void PlaySfx(char *name, nuvec_s *position);

// from saga legoapi/menus/screens/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x005be0a0
void MenuUpdateEndChallenge(MENU_s *menu) {
  if (menu->menu_time >= 5.0f) {
    CompleteLevel(g_unk00960894);
  } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
    PlaySfx("Victory", NULL);
    BonusWinFlag = 1;
  }
}

f32 NuFmod(f32 a, f32 b);
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                          f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                          u8 green, u8 blue, f32 max_width, i32 max_lines);
void DrawMiniKitCount(f32 time, f32 scale, i32 count, i32 max);

// GLOBAL: LEGOBATMAN 0x00ad72c8
extern i32 MenuStopDraw;
// GLOBAL: LEGOBATMAN 0x00a96020
extern TIMER GameTimer;
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA_s *ADataList;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x00a95880
extern i16 *g_unk00a95880;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00aca438
extern i32 g_unk00aca438;
// GLOBAL: LEGOBATMAN 0x00ad10c8
extern f32 MiniKitScale;
// GLOBAL: LEGOBATMAN 0x00ad10dc
extern f32 minikittime;

struct TIMER_s {
  f32 time_elapsed;
};

// from saga legoapi/menus/screens/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x005be100
void MenuDrawEndChallenge(MENU_s *menu) {
  if (MenuStopDraw != 0)
    return;
  if (ChallengeMode == 2) {
    if (NuFmod(GameTimer.time_elapsed, 0.3f) < 0.2f) {
      char text[64];
      f32 remaining =
          (f32)(i32)ADataList[g_unk00960894->i124].challenge_trial_time -
          ChallengeTimer.time_elapsed;
      if (remaining < 0.0f)
        remaining = 0.0f;
      Text_MakeTime(remaining, 0, 1, 1, text);
      Text3D(text, 0.0f, STATSPOSY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
    }
  } else if (g_unk00a95880 != NULL) {
    i32 red = 255;
    i32 green = 63;
    if (menu_flash != 0) {
      red = 191;
      green = 31;
    }
    SmartText(TTab[*g_unk00a95880], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0,
              red, green, 0, 1.7f, 1);
  }
  DrawMiniKitCount(minikittime, MiniKitScale, g_unk00aca438, 10);
}

typedef struct nufpar_s {
  u32 pad0[0x90c / 4];
  char *line_buf; // 0x90c
  char *word_buf; // 0x910
} NUFPAR;

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 NuStrLen(const char *s);
i32 NuStrCpy(char *dst, const char *src);

// GLOBAL: LEGOBATMAN 0x00ab0970
extern char VersionName[64];

// FUNCTION: LEGOBATMAN 0x005be2a0
void LoadVersionName(char *file) {
  NUFPAR *parser = NuFParCreate(file);
  if (parser != NULL) {
    if (NuFParGetLine(parser) != 0 && NuStrLen(parser->line_buf) < 64)
      NuStrCpy(VersionName, parser->line_buf);
    NuFParDestroy(parser);
  }
}

// GLOBAL: LEGOBATMAN 0x00ab090c
extern i32 g_unk00ab090c;

// FUNCTION: LEGOBATMAN 0x005be300
i32 TrueHeroBarActive() {
  i32 mode = GAMEDEMO == 0 ? FreePlay : 0;
  if (SuperStory == 0 && ChallengeMode == 0 && Mission_Active(NULL) == NULL &&
      Arcade == 0 && g_unk00960894->area != NULL &&
      (g_unk00960894->area->flags & 0x76) == 0x10 && Game_AreaSave != NULL) {
    if (g_unk00ab090c != 0) {
      if (Game_AreaSave[g_unk00960894->i124].done[mode] != 0)
        return 0;
    } else if (Game_AreaSave[g_unk00960894->i124].done[0] != 0 ||
               Game_AreaSave[g_unk00960894->i124].done[1] != 0) {
      return 0;
    }
    return g_unk00960894->area->i98[mode];
  }
  return 0;
}

typedef struct SUPERCOUNTER {
  u8 data[0x51c];
} SUPERCOUNTER;

i32 SuperCounterConfig_ParseLine(SUPERCOUNTER *counter, NUFPAR *parser);
void SuperCounterConfig_Reset(SUPERCOUNTER *counter);
i32 NuStrICmp(const char *a, const char *b);

// GLOBAL: LEGOBATMAN 0x00ab096c
extern SUPERCOUNTER *g_unk00ab096c;
// GLOBAL: LEGOBATMAN 0x00ab09b4
extern i32 g_unk00ab09b4;
// GLOBAL: LEGOBATMAN 0x0096549c
extern f32 g_unk0096549c;
// GLOBAL: LEGOBATMAN 0x0095ed7c
extern i32 g_unk0095ed7c;
// GLOBAL: LEGOBATMAN 0x0095ed80
extern i32 g_unk0095ed80;
// GLOBAL: LEGOBATMAN 0x0095ed84
extern i32 g_unk0095ed84;
// GLOBAL: LEGOBATMAN 0x0095ed88
extern i32 g_unk0095ed88;
// GLOBAL: LEGOBATMAN 0x0095ed8c
extern i32 g_unk0095ed8c;
// GLOBAL: LEGOBATMAN 0x0095ed90
extern i32 g_unk0095ed90;
// GLOBAL: LEGOBATMAN 0x00adf738
extern f32 g_unk00adf738;

// FUNCTION: LEGOBATMAN 0x005be3a0
void Game_Configure(char *file, variptr_u *buf, variptr_u buf_end,
                    i32 max_supercounters) {
  NUFPAR *parser = NuFParCreate(file);
  i32 in_supercounter = 0;
  if (parser != NULL) {
    i32 supercounter_count = 0;
    g_unk00ab096c = NULL;
    g_unk00ab09b4 = max_supercounters;
    if (max_supercounters > 0) {
      buf->addr = (buf->addr + 3) & ~3;
      g_unk00ab096c = (SUPERCOUNTER *)buf->addr;
      i32 size = g_unk00ab09b4 * sizeof(SUPERCOUNTER);
      memset(g_unk00ab096c, 0, size);
      buf->addr += size;
    }
    while (NuFParGetLine(parser) != 0) {
      if (NuFParGetWord(parser) == 0)
        continue;
      if (in_supercounter) {
        i32 result = SuperCounterConfig_ParseLine(
            &g_unk00ab096c[supercounter_count], parser);
        if (result != 0) {
          if (result == 2)
            supercounter_count++;
          in_supercounter = 0;
        }
      } else if (NuStrICmp(parser->word_buf, "supercounter_start") == 0) {
        if (g_unk00ab096c != NULL && supercounter_count < g_unk00ab09b4) {
          SuperCounterConfig_Reset(&g_unk00ab096c[supercounter_count]);
          in_supercounter = 1;
        }
      } else if (NuStrICmp(parser->word_buf, "buck_clearance") == 0) {
        g_unk0096549c = NuFabs(NuFParGetFloat(parser));
      } else if (NuStrICmp(parser->word_buf, "music") == 0) {
        if (NuFParGetWord(parser) != 0) {
          g_unk0095ed7c = g_unk0095ed80 =
              music_man.GetTrackHandle(1, parser->word_buf);
          g_unk0095ed84 = g_unk0095ed88 =
              music_man.GetTrackHandle(2, parser->word_buf);
          g_unk0095ed8c = g_unk0095ed90 =
              music_man.GetTrackHandle(0x20, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "specular_spread_scale") == 0) {
        g_unk00adf738 = NuFabs(NuFParGetFloat(parser));
      }
    }
    NuFParDestroy(parser);
  }
}
