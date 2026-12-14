// gameapi/unk_0062d7c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0062d7c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0062d7c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// from saga-pc legogame/missions.cpp
typedef struct TIMER_s TIMER;
typedef struct MISSIONDATA_s {
  u8 pad[0x18]; // size only, for missions[index] (saga mission.h: 0x18)
} MISSIONDATA;

typedef struct MISSIONSYS_s {
  MISSIONDATA *missions; // 0x00
  MISSIONDATA *mission;  // 0x04 (active mission entry)
  u8 timer[0x1d - 0x08]; // 0x08 TIMER_s
  u8 state;              // 0x1d (1 = MISSION_STATE_ACTIVE)
} MISSIONSYS;

void ResetTimer(TIMER_s *timer, float time);
void Cheats_TurnOff(i32 cheat);

// FUNCTION: LEGOBATMAN 0x0062dd80
void InitMission(MISSIONSYS *system, i32 index) {
  system->mission = &system->missions[index];
  system->state = 1; // MISSION_STATE_ACTIVE
  ResetTimer((TIMER_s *)system->timer, 0.0f);
  Cheats_TurnOff(0);
}
