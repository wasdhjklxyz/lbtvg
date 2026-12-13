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
