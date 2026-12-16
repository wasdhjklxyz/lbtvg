// gameapi/unk_006573a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x006573a0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006573c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006573a0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

#include "../nu2api/nu3d/nuspecial.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/pulses.cpp
typedef struct PULSE {  // size 0x34
  nuhspecial_s special; // 0x00
  f32 on_time;          // 0x0c
  f32 off_time;         // 0x10
  f32 timer;            // 0x14
  f32 start_wait;       // 0x18
  u16 active;           // 0x1c
  u16 disabled;         // 0x1e
  char gizmo_name[16];  // 0x20
  void *gizmo;          // 0x30
} PULSE;

// TCS layout, from saga-pc legoapi/pulses.cpp
struct level_sfx_pulse_prefix_s {  // size 0x20
  PULSE *pulses;                   // 0x00
  u16 pulse_count;                 // 0x04
  i16 sfx_turn_on;                 // 0x06
  i16 sfx_turn_off;                // 0x08
  i16 sfx_on_loop;                 // 0x0a
  i16 sfx_off_loop;                // 0x0c
  i16 sfx_hit_player;              // 0x0e
  f32 collide_radius;              // 0x10
  f32 hit_direction_line;          // 0x14
  f32 hit_direction_radius_origin; // 0x18
  i16 debris_hit_player;           // 0x1c
  u8 radial_hit_direction;         // 0x1e
  u8 unknown_1f;                   // 0x1f
};

// TCS layout, from saga-pc legoapi/items/fx/pulses.h
typedef struct level_sfx_pulse_prefix_s LEVEL_SFX_PULSE;

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);
struct GIZMOSYS_s;
struct GIZMO_s;
struct WORLDINFO_s;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

struct WorldView2b0c {
  u8 pad[0x2b0c];
  GIZMOSYS_s *gizmo_sys;
};

// FUNCTION: LEGOBATMAN 0x00657910
void Pulses_Reset(LEVEL_SFX_PULSE *system) {
  i32 i;
  if (system == NULL) {
    return;
  }
  for (i = 0; i < system->pulse_count; ++i) {
    NuSpecialSetVisibility(&system->pulses[i].special, 0);
    system->pulses[i].disabled = 0;
    system->pulses[i].active = 0;
    system->pulses[i].timer = system->pulses[i].start_wait;
    if (system->pulses[i].gizmo_name[0] != '\0') {
      system->pulses[i].gizmo = GizmoFindByName(
          ((WorldView2b0c *)WorldInfo_CurrentlyActive())->gizmo_sys, -1,
          system->pulses[i].gizmo_name);
    }
  }
}

// from saga-pc legoapi/pulses.cpp
// FUNCTION: LEGOBATMAN 0x00657d90
void Pulses_AddSfx(LEVEL_SFX_PULSE *system, i32 *ids, i32 *count,
                   i32 capacity) {
  if (system == NULL) {
    return;
  }
  if (system->sfx_on_loop != -1) {
    AddLevelSfxFromId(system->sfx_on_loop, ids, count, capacity);
  }
  if (system->sfx_off_loop != -1) {
    AddLevelSfxFromId(system->sfx_off_loop, ids, count, capacity);
  }
  if (system->sfx_turn_on != -1) {
    AddLevelSfxFromId(system->sfx_turn_on, ids, count, capacity);
  }
  if (system->sfx_turn_off != -1) {
    AddLevelSfxFromId(system->sfx_turn_off, ids, count, capacity);
  }
  if (system->sfx_hit_player != -1) {
    AddLevelSfxFromId(system->sfx_hit_player, ids, count, capacity);
  }
}
