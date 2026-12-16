#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00588d80
static void NuVecZeroInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00589050
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005890b0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00588c90
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00588cd0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00588d70
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00588fd0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00588ff0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00589010
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00589030
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// gameapi/, file unknown (between terrain.c and rtleditor.cpp by link order).

// GLOBAL: LEGOBATMAN 0x0095e230
int g_unk_0095e230;

struct nulsthdr_s;
struct nulnkhdr_s;

// GLOBAL: LEGOBATMAN 0x00a37468
extern struct nulsthdr_s *rtl_dynamic_pool;
// GLOBAL: LEGOBATMAN 0x00a3746c
extern int rtl_dynamic_max;
// GLOBAL: LEGOBATMAN 0x00a37470
extern int rtl_dynamic_cnt;

struct nulnkhdr_s *NuLstGetByIdx(struct nulsthdr_s *list, int index);
void NuLstFree(struct nulnkhdr_s *node);

#include "../nu2api/numath/nuvec.h"

// TCS layout, from saga-pc nu2api/numath/nuvec.h
typedef struct BURN_OUT { // size 0x24
  i32 active;             // 0x00
  NUVEC position;         // 0x04
  f32 threshold;          // 0x10
  f32 intensity;          // 0x14
  f32 flare;              // 0x18
  f32 radius;             // 0x1c
  f32 falloff;            // 0x20
} BURN_OUT;

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h
typedef struct BURN_PARAMETERS { // size 0x54
  i32 enabled;                   // 0x00
  f32 start_angle;               // 0x04
  f32 min_intensity;             // 0x08
  f32 end_angle;                 // 0x0c
  f32 max_intensity;             // 0x10
  f32 intensity;                 // 0x14
  i32 intensity_mode;            // 0x18
  f32 dispersion;                // 0x1c
  f32 fragment_glow;             // 0x20
  f32 threshold;                 // 0x24
  i32 source_available;          // 0x28
  f32 source_direction_x;        // 0x2c
  f32 source_direction_y;        // 0x30
  f32 source_direction_z;        // 0x34
  f32 source_inner_radius;       // 0x38
  f32 source_inner_intensity;    // 0x3c
  f32 source_outer_radius;       // 0x40
  f32 source_outer_intensity;    // 0x44
  f32 source_falloff_power;      // 0x48
  f32 source_fade_start;         // 0x4c
  f32 source_fade_end;           // 0x50
} BURN_PARAMETERS;

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct BURN_SET {          // size 0x564
  BURN_PARAMETERS parameters;      // 0x000
  BURN_PARAMETERS parameters_copy; // 0x054
  i32 overshooting_up;             // 0x0a8
  i32 overshooting_down;           // 0x0ac
  i32 settling;                    // 0x0b0
  i32 snap_next;                   // 0x0b4
  f32 normal_rate;                 // 0x0b8
  f32 overshoot_rate;              // 0x0bc
  f32 overshoot_cutin;             // 0x0c0
  f32 overshoot_amount;            // 0x0c4
  f32 overbright_cap;              // 0x0c8
  f32 overdark_cap;                // 0x0cc
  BURN_OUT burnouts[32];           // 0x0d0
  i32 active_count;                // 0x550
  i32 selected_index;              // 0x554
  f32 default_radius;              // 0x558
  f32 default_falloff;             // 0x55c
  i32 loaded;                      // 0x560
} BURN_SET;

// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058af60
void edrtlInitBurnset(BURN_SET *set) {
  i32 i;
  set->parameters.enabled = 1;
  set->parameters.start_angle = 0.0f;
  set->parameters.min_intensity = 0.0f;
  set->parameters.end_angle = 180.0f;
  set->parameters.max_intensity = 1.0f;
  set->parameters.intensity = 0.0f;
  set->parameters.intensity_mode = 0;
  set->parameters.dispersion = 0.0f;
  set->parameters.fragment_glow = 4.0f;
  set->parameters.threshold = 0.0f;
  set->parameters.source_available = 0;
  set->parameters.source_direction_x = 0.577f;
  set->parameters.source_direction_y = 0.577f;
  set->parameters.source_direction_z = 0.577f;
  set->parameters.source_inner_radius = 0.0f;
  set->parameters.source_inner_intensity = 1.0f;
  set->parameters.source_outer_radius = 180.0f;
  set->parameters.source_outer_intensity = 0.0f;
  set->parameters.source_falloff_power = 1.0f;
  set->parameters.source_fade_start = 0.0f;
  set->parameters.source_fade_end = 0.0f;
  set->parameters_copy = set->parameters;
  set->overshooting_up = 0;
  set->overshooting_down = 0;
  set->settling = 0;
  set->snap_next = 1;
  set->normal_rate = 1.0f;
  set->overshoot_rate = 4.0f;
  set->overshoot_cutin = 0.2f;
  set->overshoot_amount = 0.5f;
  set->overbright_cap = 1.9f;
  set->overdark_cap = 0.0f;
  set->active_count = 0;
  set->selected_index = -1;
  set->default_radius = 1.0f;
  set->default_falloff = 0.2f;
  set->loaded = 0;
  for (i = 0; i < 32; ++i) {
    set->burnouts[i].active = 0;
  }
}

// from saga legoapi/render/core/rtl.c
// FUNCTION: LEGOBATMAN 0x0058b230
extern "C" void rtlDynamicFree(int id) {
  if (rtl_dynamic_pool != 0 && id >= 0 && id < rtl_dynamic_max) {
    struct nulnkhdr_s *light = NuLstGetByIdx(rtl_dynamic_pool, id);
    if (light != 0) {
      NuLstFree(light);
      --rtl_dynamic_cnt;
    }
  }
}

#include <stddef.h>

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_LIGHT { // size 0x8c
  NUVEC position;          // 0x00
  NUVEC direction;         // 0x0c
  NUVEC ambient;           // 0x18
  NUVEC colour;            // 0x24
  NUVEC secondary_colour;  // 0x30
  f32 inner_radius;        // 0x3c
  f32 outer_radius;        // 0x40
  f32 parameters[4];       // 0x44
  f32 phase_timer;         // 0x54
  u8 type;                 // 0x58

  union { // size 0x1
    u8 flags;

    struct {                 // size 0x1
      u8 disabled : 1;       // 0x59:0
      u8 cast_shadow : 1;    // 0x59:1
      u8 has_specular : 1;   // 0x59:2
      u8 reserved_flags : 5; // 0x59:3
    };
  }; // 0x59

  i16 pitch;                      // 0x5a
  i16 yaw;                        // 0x5c
  i16 association_mask;           // 0x5e
  i16 exclusion_mask;             // 0x60
  u8 unknown_62[2];               // 0x62
  f32 blend_period;               // 0x64
  u16 user_id;                    // 0x68
  i16 uid;                        // 0x6a
  f32 intensity;                  // 0x6c
  f32 blend_rate;                 // 0x70
  f32 blend;                      // 0x74
  u8 group_id;                    // 0x78
  i8 next_index;                  // 0x79
  i8 previous_index;              // 0x7a
  i8 modifier;                    // 0x7b
  struct RTL_LIGHT *chain_lights; // 0x7c
  i16 led_file;
  /* Placeable::CurrentLedFile when the editor creates it */ // 0x80
  u8 unknown_82[10];                                         // 0x82
} RTL_LIGHT;

// FUNCTION: LEGOBATMAN 0x0058b320
i32 rtlDynamicSetPos(i32 id, NUVEC *position) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL && position != NULL) {
    light->position = *position;
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b4f0
i32 rtlDynamicSetDirection(i32 id, NUVEC *direction) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL && direction != NULL) {
    light->direction = *direction;
    return 1;
  }
  return 0;
}

// Called with 0/1 around level loading; returns the previous value.
// FUNCTION: LEGOBATMAN 0x0058b6d0
int SetUnk0095e230(int value) {
  int old = g_unk_0095e230;
  g_unk_0095e230 = value;
  return old;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0058b6d0(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_0058b6d0(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_unk_0058b6d0(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00589010(f32 *v) { NuVecAddInline(v, v + 4, v + 8); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005890b0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct rtl_fog_migration_s { // size 0x4c
  f32 start;                         // 0x00
  f32 end;                           // 0x04

  union { // size 0x4
    u32 colour;
    u8 colour_bytes[4]; /* r, g, b and the fog alpha (against 128) */
  }; // 0x08

  i32 low_quality_density; // 0x0c

  union { // size 0x4
    u32 low_quality_colour;
    u8 low_quality_colour_bytes[4]; /* r, g, b and the haze density (against
                                       128) */
  }; // 0x10

  i32 type;                // 0x14
  u8 depth_of_field_fstop; // 0x18
  u8 unknown_19[3];        // 0x19
  f32 radius;              // 0x1c
  NUVEC position;          // 0x20
  f32 density;             // 0x2c
  f32 start_psp;           // 0x30
  f32 end_psp;             // 0x34
  i16 led_file;
  /* Placeable::CurrentLedFile when the editor creates it */ // 0x38
  u8 unknown_3a[2];                                          // 0x3a
  f32 density_wii;                                           // 0x3c
  u8 unknown_40[0xc];                                        // 0x40
} RTL_FOG_MIGRATION;

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_SET { // size 0x4f84
  u32 header;            // 0x0000

  union { // size 0x4600
    RTL_LIGHT lights[128];

    /* Version 2 and 3 files kept their fog table in the light slots from 64
     * onwards. */
    struct {                            // size 0x2c80
      RTL_LIGHT low_lights[64];         // 0x0004
      RTL_FOG_MIGRATION legacy_fog[32]; // 0x2304
    };
  }; // 0x0004

  RTL_FOG_MIGRATION fog[32]; // 0x4604
} RTL_SET;

extern RTL_SET *curr_set;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b770
RTL_LIGHT *rtlAlloc(void) {
  i32 i;
  if (curr_set != NULL) {
    for (i = 0; i < 128; ++i) {
      if (curr_set->lights[i].type == 0) {
        return &curr_set->lights[i];
      }
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b940
RTL_FOG_MIGRATION *fogAlloc(void) {
  i32 i;
  if (curr_set != NULL) {
    for (i = 0; i < 32; ++i) {
      if (curr_set->fog[i].type == 0) {
        return &curr_set->fog[i];
      }
    }
  }
  return NULL;
}

extern i32 modifier_cnt;

extern char **modifier_names;

extern f32 *modifiers;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058c410
void rtlSetModifiers(f32 *values, char **names, i32 count) {
  modifiers = values;
  modifier_names = names;
  modifier_cnt = count > 32 ? 32 : count;
}

struct RtlDirectionEntry { // size 0x8c
  u8 pad00[0x5c];
  u8 active; // 0x5c
  u8 pad5d[0x0f];
  u16 user_id; // 0x6c
  u8 pad6e[0x1e];
};

// FUNCTION: LEGOBATMAN 0x0058b0b0
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id) {
  if (entries != NULL) {
    for (i32 i = 0; i < 0x80; i++) {
      if (entries[i].active != 0 && entries[i].user_id == user_id) {
        return i;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0058b0f0
extern "C" i32 rtlGetDirection(RtlDirectionEntry *entries, u32 index,
                               void **out) {
  if (entries != NULL && out != NULL && index <= 0x80) {
    *out = (u8 *)&entries[index] + 0x10;
    return 1;
  }
  return 0;
}
