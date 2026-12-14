// gameapi/unk_0062d7c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0062d7c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0062d7c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "../nu2api/numath/nuvec.h"

struct MISSIONDATA_s { // size 0x18 (saga-pc legoapi/world/mission.h)
  i16 find_character;
  i16 level;
  i16 name_id;
  i16 text_id;
  i32 bounty;
  i32 alternate_bounty;
  u16 time;
  i8 index;
  u8 unknown_13[5];
};
struct MISSIONSAVE_s;
typedef struct MISSIONDATA_s MISSIONDATA;
typedef struct MISSIONSAVE_s MISSIONSAVE;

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

struct MISSIONSYS_s {
  MISSIONDATA *missions;       // mission table
  MISSIONDATA *active_mission; // 0x04 (pointer to the active mission entry)
  TIMER timer;                 // 0x08
  MISSIONSAVE *mission_save;   // 0x18
  u8 count;                    // 0x1c
  u8 state;                    // 0x1d (mission state)
  u8 flags;                    // 0x1e
  u8 character_count;          // 0x1f
  i16 character_ids[8];        // 0x20
};
typedef struct MISSIONSYS_s MISSIONSYS;

void ResetTimer(TIMER_s *, float);

void Cheats_TurnOff(i32 cheat);

// FUNCTION: LEGOBATMAN 0x0062dd80
void InitMission(MISSIONSYS *system, i32 index) {
  system->active_mission = &system->missions[index];
  system->state = 1; /* MISSION_STATE_ACTIVE */
  ResetTimer(&system->timer, 0.0f);
  Cheats_TurnOff(0);
}
