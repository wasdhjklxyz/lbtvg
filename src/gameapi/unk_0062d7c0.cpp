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

#include <string.h>
typedef struct nufpar_s {
  unsigned char pad0[0x910];
  char *word_buf;
} NUFPAR;
i32 NuFParGetWord(NUFPAR *parser);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 NuStrICmp(const char *a, const char *b);
i32 CharIDFromName(char *name);
struct LEVELDATA_s;
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
void NuMemCpy(void *destination, const void *source, u32 count);
void Unk_0062d7b0(char *file);
// FUNCTION: LEGOBATMAN 0x0062d7e0
MISSIONSYS *Missions_Configure(char *file, VARIPTR *buffer_start,
                               VARIPTR *buffer_end, MISSIONSAVE *save) {
  NUFPAR *parser;
  MISSIONSYS temporary;
  MISSIONSYS *destination;
  MISSIONDATA *mission;
  i32 character;
  parser = NuFParCreate(file);
  if (parser == 0) {
    Unk_0062d7b0(file);
    return 0;
  }
  memset(&temporary, 0, sizeof(temporary));
  temporary.flags |= 1;
  buffer_start->addr = (buffer_start->addr + 3) & ~3u;
  temporary.missions = (MISSIONDATA *)buffer_start->void_ptr;
  mission = temporary.missions;
  temporary.mission_save = save;
  while (temporary.count < 20 && NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "party") == 0) {
      while (temporary.character_count < 8 && NuFParGetWord(parser) != 0) {
        character = CharIDFromName(parser->word_buf);
        if (character != -1) {
          temporary.character_ids[temporary.character_count] = (i16)character;
          ++temporary.character_count;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "pickups") == 0) {
      if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
          temporary.flags |= 1;
        } else if (NuStrICmp(parser->word_buf, "off") == 0) {
          temporary.flags &= 0xfe;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "mission") == 0) {
      mission->find_character = -1;
      mission->level = -1;
      mission->name_id = -1;
      mission->bounty = 100000;
      mission->alternate_bounty = 100000;
      mission->text_id = -1;
      mission->time = 180;
      mission->index = temporary.count;
      while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "find") == 0) {
          if (NuFParGetWord(parser) != 0) {
            mission->find_character = (i16)CharIDFromName(parser->word_buf);
          }
        } else if (NuStrICmp(parser->word_buf, "in_level") == 0) {
          if (NuFParGetWord(parser) != 0 &&
              Level_FindByName(parser->word_buf, &character) != 0) {
            mission->level = (i16)character;
          }
        } else if (NuStrICmp(parser->word_buf, "time") == 0) {
          mission->time = (u16)NuFParGetInt(parser);
          if (mission->time < 3) {
            mission->time = 3;
          }
        } else if (NuStrICmp(parser->word_buf, "bounty") == 0) {
          mission->bounty = NuFParGetInt(parser);
          mission->alternate_bounty = NuFParGetInt(parser);
        } else if (NuStrICmp(parser->word_buf, "name_id") == 0) {
          mission->name_id = (i16)NuFParGetInt(parser);
        } else if (NuStrICmp(parser->word_buf, "text_id") == 0) {
          mission->text_id = (i16)NuFParGetInt(parser);
        }
      }
      if (mission->find_character != -1 && mission->level != -1) {
        ++temporary.count;
        ++mission;
        buffer_start->addr += sizeof(MISSIONDATA);
      }
    }
  }
  NuFParDestroy(parser);
  if (temporary.count <= 0) {
    return 0;
  }
  buffer_start->addr = (buffer_start->addr + 3) & ~3u;
  destination = (MISSIONSYS *)buffer_start->void_ptr;
  NuMemCpy(destination, &temporary, sizeof(temporary));
  buffer_start->addr = (buffer_start->addr + sizeof(temporary) + 3) & ~3u;
  return destination;
}

// FUNCTION: LEGOBATMAN 0x0062dd80
void InitMission(MISSIONSYS *system, i32 index) {
  system->active_mission = &system->missions[index];
  system->state = 1; /* MISSION_STATE_ACTIVE */
  ResetTimer(&system->timer, 0.0f);
  Cheats_TurnOff(0);
}

// FUNCTION: LEGOBATMAN 0x0062ddc0
void Unk_0062ddc0(void) {}
