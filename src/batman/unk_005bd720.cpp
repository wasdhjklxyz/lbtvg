// batman/unk_005bd720.cpp: TU of unknown name; saga keeps this code in
// legoapi/menus/screens/gamestructure.cpp (Mac: PauseGame .. Game_Configure).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x005bd720
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005bd720(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

typedef struct TIMER_s TIMER;
void ResetTimer(TIMER *timer, f32 reset_time);
void Cheats_TurnOff(i32 cheat);

// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00ab0940
extern i32 NetPaused;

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
};

typedef struct AREASAVE_s {
  u8 pad0[3];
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
