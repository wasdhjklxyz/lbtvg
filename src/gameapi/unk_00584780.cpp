// gameapi/unk_00584780.cpp: particle kill/lookup (saga parts.cpp); a separate
// TU from parts_unk.cpp: KillPart calls AddScaledFiniteShotDebrisEffect
// instead of inlining it. File name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "gameobject_unk.h"
#include <stddef.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00583910
static void NuMtxCopyInline(f32 *dst, f32 *src);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005837c0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005838f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position,
                                     NUVEC *orientation, NUVEC *momentum,
                                     i32 count, f32 scale);
void DebFreeInstantly(void *key);
void rtlDynamicFree(i32 handle);

extern "C" i32 NewRayCast(NUVEC *position, NUVEC *movement, f32 radius,
                          i32 scan_flags);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);
extern NUVEC PartImpactNormalPrivate;

// FUNCTION: LEGOBATMAN 0x00583980
i32 PartRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 flags) {
  i32 hit = NewRayCast(position, movement, radius, flags);
  NewRayCastGetImpactNormal(&PartImpactNormalPrivate);
  return hit;
}

extern u32 partseed;
// FUNCTION: LEGOBATMAN 0x00583f00
void PartSetSeed(u32 seed) { partseed = seed; }

extern PART_s *Part;
extern i32 MAXPARTS;

extern i32 g_unk0095e14c;

// FUNCTION: LEGOBATMAN 0x00583f30
void PartsClear(void) {
  if (Part != NULL) {
    memset(Part, 0, MAXPARTS * 0x250);
  }
  g_unk0095e14c = 0;
}

u32 NuRandIntSeeded(u32 *seed);
f32 NuRandFloatSeeded(u32 *seed);

// FUNCTION: LEGOBATMAN 0x005841f0
void PartRandomizeSeedsUnk(char *p) {
  for (i32 i = 0; i < 2; i++) {
    do {
      p[i + 0x146] = (char)(NuRandIntSeeded(&partseed) % 0xffff / 21845 + 1);
    } while (i == 1 && p[0x147] == p[0x146]);
    *(i32 *)(p + i * 4 + 0x134) =
        (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * 65536.0);
  }
}

// FUNCTION: LEGOBATMAN 0x00584270
void FUN_00584270(char *p) {
  *(i32 *)(p + 0x128) =
      (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * *(i32 *)(p + 0x11c)) +
      *(i32 *)(p + 0x110);
  *(i32 *)(p + 0x12c) =
      (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * *(i32 *)(p + 0x120)) +
      *(i32 *)(p + 0x114);
  *(i32 *)(p + 0x130) =
      (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * *(i32 *)(p + 0x124)) +
      *(i32 *)(p + 0x118);
}

// FUNCTION: LEGOBATMAN 0x005845c0
void PartsRunCallback_005845c0(void) {
  PART_s *part = Part;
  for (i32 i = 0; i < MAXPARTS; i++, part++) {
    if ((part->flags148 & 1) != 0) {
      void (*fn)(PART_s *) = *(void (**)(PART_s *))((char *)part + 0x1c8);
      if (fn != NULL) {
        fn(part);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00584780
void KillPart(PART_s *part, i32 reason) {
  if ((part->flags148 & 1) == 0)
    return;
  part->flags148 &= ~1;
  if ((part->flags10c & 0x20000) != 0 && part->debris_key != NULL)
    DebFreeInstantly(part->debris_key);
  if (part->lighting_template != NULL) {
    rtlDynamicFree(*part->lighting_template);
    *part->lighting_template = -1;
  }
  if (part->kill_callback != NULL)
    part->kill_callback(part, reason);
  if (reason != 6 && part->kill_effect != -1) {
    i32 key = -1;
    AddScaledFiniteShotDebrisEffect(&key, part->kill_effect, &part->pos, 0, 0,
                                    1, part->kill_effect_scale);
  }
}

struct PARTTYPE_s {
  char name[0x10]; // 0x00
  u8 pad10[0x90 - 0x10];
  i16 effect_ids[8]; // 0x90
  u8 pada0[0xb2 - 0xa0];
  i8 page; // 0xb2
  u8 padb3[0xcc - 0xb3];
  f32 emission_rate; // 0xcc
  u8 padd0[0xec - 0xd0];
  f32 emission_period;        // 0xec
  f32 emission_period_random; // 0xf0
  f32 emission_pause;         // 0xf4
  f32 emission_pause_random;  // 0xf8
  u8 padfc[0x16c - 0xfc];
  f32 f16c;
  f32 f170;
  u8 pad174[0x198 - 0x174];
};

// GLOBAL: LEGOBATMAN 0x00a295b0
extern PARTTYPE_s part_types[128];

// GLOBAL: LEGOBATMAN 0x00a361b0
extern PART_s *Part;

// GLOBAL: LEGOBATMAN 0x0095e148
extern i32 MAXPARTS;

// FUNCTION: LEGOBATMAN 0x00584830
void KillAllParts(void) {
  PART_s *part = Part;
  if (part != NULL) {
    for (i32 i = 0; i < MAXPARTS; i++, part++) {
      if ((part->flags148 & 1) != 0)
        KillPart(part, 0);
    }
  }
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00584870
PART_s *FindPart(nuvec_s *position, i32 player, void *owner) {
  if (Part == NULL)
    return NULL;
  PART_s *result = NULL;
  f32 nearest = 1000000.0f;
  PART_s *part = Part;
  for (i32 i = 0; i < MAXPARTS; ++i, ++part) {
    if ((part->flags148 & 1) != 0 &&
        (player == -1 || part->force_player_mask == player) &&
        (owner == NULL || part->objd4 == owner)) {
      if (position == NULL)
        return part;
      f32 distance = NuVecDistSqr(position, &part->pos, NULL);
      if (distance < nearest) {
        nearest = distance;
        result = part;
      }
    }
  }
  return result;
}

i32 NuStrNICmp(const char *a, const char *b, i32 n);

// GLOBAL: LEGOBATMAN 0x00a37408
void *PartRTL;

// FUNCTION: LEGOBATMAN 0x00584930
void SetPartRTLSet(u32 rtl_set) { PartRTL = (void *)rtl_set; }

struct PartEmitView {
  nuvec_s pos;
  i32 effect_id;
  char name[0x1c];
  i16 r2c;
  i16 r2e;
  i16 r30;
  char page;
  char trig;
  i32 shots;
  char pad38[5];
  char state;
  char pad3e[2];
  f32 dist;
  i16 r44;
  i16 r46;
  char pad48[0x24];
};
extern i32 g_unk00a37414;
// GLOBAL: LEGOBATMAN 0x00a36280
extern PartEmitView part_emits[40];
// GLOBAL: LEGOBATMAN 0x00a3740c
extern f32 partglobaltime;
// GLOBAL: LEGOBATMAN 0x0095e15c
extern u32 partseed;
f32 NuRandFloatSeeded(u32 *seed);
struct Unk584940Emit {
  char pad0[0xc];
  i32 type;
  char pad10[0x20 - 0x10];
  f32 f20;
  f32 f24;
  f32 f28;
  char pad2c[0x38 - 0x2c];
  f32 f38;
  char pad3c[0x6c - 0x3c];
};
i32 FUN_0073c990(f32 v);

// FUNCTION: LEGOBATMAN 0x00584940
void FUN_00584940(i32 index, f32 offset) {
  if (index == -1)
    return;
  Unk584940Emit *e = &((Unk584940Emit *)part_emits)[index];
  if (e->type == -1)
    return;
  PARTTYPE_s *t = &part_types[e->type];
  if (t->emission_period_random == 0.0f && t->emission_pause_random == 0.0f) {
    f32 total = t->emission_pause + t->emission_period;
    f32 s = total * (i32)(partglobaltime / total);
    s = s + offset;
    e->f24 = s;
    e->f28 = e->f24 + t->emission_period;
    while (e->f24 < partglobaltime && e->f28 < partglobaltime) {
      if (e->f24 >= e->f28)
        e->f28 = t->emission_period + e->f24;
      else
        e->f24 = t->emission_pause + e->f28;
    }
  } else {
    e->f24 = partglobaltime;
    e->f28 = NuRandFloatSeeded(&partseed) * t->emission_period_random +
             (t->emission_period + e->f24);
  }
  f32 inv = 1.0f / t->emission_rate;
  if (e->f28 < partglobaltime) {
    e->f20 = e->f24 - inv;
    e->f38 = partglobaltime;
  } else {
    e->f20 = inv * (i32)(partglobaltime / inv);
    e->f38 = partglobaltime;
  }
}

// FUNCTION: LEGOBATMAN 0x00584ac0
i32 PARTLookupType(char *name) {
  if (name == NULL || name[0] == 0)
    return -1;
  for (i32 i = 0; i < 128; ++i) {
    if (NuStrNICmp(name, part_types[i].name, 16) == 0)
      return i;
  }
  return -1;
}

struct PARTEMIT_s {
  i32 effect_id; // 0x00
  u8 pad04[0x14 - 0x04];
  f32 time_20; // 0x14
  f32 time_24; // 0x18
  f32 time_28; // 0x1c
  u8 pad20[0x26 - 0x20];
  char page; // 0x26
  u8 pad27[1];
  i32 shots_remaining; // 0x28
  u8 pad2c[0x34 - 0x2c];
  f32 time_34; // 0x34
  u8 pad38[0x6c - 0x38];
};

// GLOBAL: LEGOBATMAN 0x00a3628c
extern PARTEMIT_s part_slots[40];

i32 NuStrNCmp(const char *a, const char *b, i32 n);

// FUNCTION: LEGOBATMAN 0x00584b10
i32 PARTLookupTypePageOnly(char *name, i32 page) {
  if (name == NULL || name[0] == 0)
    return -1;
  if ((u32)(page - 1) <= 6) {
    for (i32 i = 0; i < 128; ++i) {
      if (part_types[i].page == page &&
          NuStrNICmp(name, part_types[i].name, 16) == 0)
        return i;
    }
  }
  for (i32 i = 0; i < 128; ++i) {
    if (part_types[i].page == 0 && NuStrNCmp(name, part_types[i].name, 16) == 0)
      return i;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00584bc0
i32 GetPartCount(void) {
  i32 count = 0;
  for (i32 i = 0; i < 40; ++i) {
    if (part_slots[i].effect_id != -1)
      ++count;
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00584c10
i32 GetMaxPartTypes(void) { return 0x80; }

// FUNCTION: LEGOBATMAN 0x00584c20
char *GetPartName(i32 index) {
  if (part_types[index].name[0] == 0)
    return NULL;
  return part_types[index].name;
}

// FUNCTION: LEGOBATMAN 0x00584c50
f32 PARTGetTotalOnTime(i32 index) {
  if (index >= 0)
    return part_types[index].emission_period +
           part_types[index].emission_period_random;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00584c80
f32 PARTGetTotalOffTime(i32 index) {
  if (index >= 0)
    return part_types[index].emission_pause +
           part_types[index].emission_pause_random;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00a3740c
extern f32 partglobaltime;
// GLOBAL: LEGOBATMAN 0x0095e15c
extern u32 partseed;

i32 AddPARTEffect(i32 effect, nuvec_s *position);
f32 NuRandFloatSeeded(u32 *seed);

void FUN_00584940(i32 index, f32 offset);

// STUB: LEGOBATMAN 0x00584cb0
i32 AddPARTEffect(i32 effect, nuvec_s *position) {
  if (g_unk00a37414 >= 40)
    return -1;
  if (part_types[effect].effect_ids[0] == -1)
    return -1;
  PartEmitView *e;
  for (i32 i = 0; i < 40; ++i) {
    if (part_slots[i].effect_id == -1) {
      e = &part_emits[i];
      e->pos = *position;
      e->effect_id = effect;
      NuStrNCpy(e->name, part_types[effect].name, 16);
      FUN_00584940(i, 0.0f);
      e->dist = 9999.9f;
      ++g_unk00a37414;
      e->r30 = 0;
      e->r2e = 0;
      e->r2c = 0;
      e->page = part_types[effect].page;
      e->shots = 0;
      e->trig = 0;
      e->r44 = 0;
      e->r46 = 0;
      e->state = 1;
      return i;
    }
  }
  return -1;
}

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x00584e60
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count) {
  if (effect == -1)
    return effect;
  if (part_types[effect].effect_ids[0] == -1)
    return -1;
  i32 index = AddPARTEffect(effect, position);
  if (index != -1) {
    part_slots[index].shots_remaining = count;
    part_slots[index].time_24 = partglobaltime;
    part_slots[index].time_28 = partglobaltime +
                                part_types[effect].emission_period +
                                NuRandFloatSeeded(&partseed) *
                                    part_types[effect].emission_period_random;
    part_slots[index].time_20 =
        partglobaltime - 1.0f / part_types[effect].emission_rate;
  }
  return index;
}

// STUB: LEGOBATMAN 0x00584f00
// close: orig bases its pointer walk at &part->source_special (0x14c) and
// zeroes ecx inside the hit block; ours bases at 0x148 and hoists the zero.
void KillPartsByScene(void *scene) {
  PART_s *part = Part;
  for (i32 index = 0; index < MAXPARTS; ++index, ++part) {
    if ((part->flags148 & 1) != 0 && part->source_special != NULL &&
        part->special.scene == scene) {
      memset(&part->special, 0, sizeof(part->special));
      part->flags148 &= ~1;
      part->source_special = NULL;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0095e164
extern i32 edpart_load_particle_page;

#include "../nu2api/numath/nuvec4.h"

#include "gameobject_unk.h"

#include "../nu2api/nu3d/nuspecial.h"

#include "../nu2api/nu3d/nugscn_unk.h"

char *NuSpecialGetName(nuhspecial_s *sp);

int NuSpecialExistsFn(nuhspecial_s *sp);

void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);

i32 NuGScnNumSpecials(NUGSCN *);

extern char PartNullInstanceName[14];

// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00584f60
i32 edpartLookupObjectInScene(char *name, NUGSCN *scene) {
  nuhspecial_s special;
  i32 count;
  i32 i;
  char *special_name;
  if (name[0] == 0) {
    return -1;
  }
  if (NuStrNCmp(name, PartNullInstanceName, 16) == 0) {
    return 9999;
  }
  if (scene == NULL) {
    return -1;
  }
  count = NuGScnNumSpecials(scene);
  for (i = 0; i < count; ++i) {
    NuGScnGetSpecial(&special, scene, i);
    if (NuSpecialExistsFn(&special)) {
      special_name = NuSpecialGetName(&special);
      if (NuStrNCmp(name, special_name, 16) == 0) {
        return i;
      }
    }
  }
  return -1;
}

extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);

i32 LookupDebrisEffect(char *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00585020
i32 LookupDebrisEffectOnLoadPage(char *name) {
  if (edpart_load_particle_page == -1) {
    return LookupDebrisEffect(name);
  }
  return LookupDebrisEffectPageOnly(name, edpart_load_particle_page);
}

// FUNCTION: LEGOBATMAN 0x00585040
void edpartSetParticlePage(i32 page) { edpart_load_particle_page = page; }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00584780(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_00584780(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

extern NUGSCN *edbits_base_scene;

// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00585050
i32 edpartLookupObject(char *name) {
  if (edbits_base_scene == NULL) {
    return -1;
  }
  return edpartLookupObjectInScene(name, edbits_base_scene);
}

extern i32 part_emits_used;

i32 edpartLoadPageEx(char *path, i8 mode, struct NUGSCN_s **scenes,
                     i32 scene_count);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00585da0
i32 edpartLoadPage(char *path, i8 mode, NUGSCN *scene) {
  return edpartLoadPageEx(path, mode, &scene, 1);
}

// FUNCTION: LEGOBATMAN 0x00585dc0
void edpartStartPage(char page) {
  extern i32 edpart_page_stop[];
  for (i32 i = 0; i < 40; i++) {
    if (part_slots[i].effect_id != -1 && part_slots[i].page == page) {
      part_slots[i].time_34 = 9999.9f;
    }
  }
  edpart_page_stop[page] = 1;
}

// FUNCTION: LEGOBATMAN 0x00585e00
void edpartStopPage(char page) {
  extern i32 edpart_page_stop[];
  edpart_page_stop[page] = 0;
}

extern i32 g_unk00a29590[];
extern i32 g_unk00a37410;
extern i32 g_unk00a37414;
extern i32 g_unk00a37360[];
extern i32 g_unk00a361c0[];
extern i32 g_unk00a37380[];
void FUN_00584f00(i32 a);

// FUNCTION: LEGOBATMAN 0x00585e20
void FUN_00585e20(char page) {
  i32 pg = page;
  if (g_unk00a29590[pg] != 0) {
    g_unk00a29590[pg] = 0;
  }
  char *p = (char *)part_types;
  while ((i32)p < (i32)&part_types[128]) {
    if (p[0xb2] == page && p[0] != 0) {
      p[0] = 0;
      *(i16 *)(p + 0x90) = -1;
      g_unk00a37410--;
    }
    p += 0x198;
  }
  char *s = (char *)part_slots;
  while ((i32)s < (i32)&part_slots[40]) {
    if (s[0x26] == page && *(i32 *)s != -1) {
      *(i32 *)s = -1;
      g_unk00a37414--;
    }
    s += 0x6c;
  }
  for (i32 i = 0; i < 32; i++) {
    if (g_unk00a361c0[i] == pg) {
      FUN_00584f00(g_unk00a37380[i]);
      g_unk00a37380[i] = 0;
      g_unk00a361c0[i] = -1;
    }
  }
  g_unk00a37360[pg] = 0;
}

// FUNCTION: LEGOBATMAN 0x00585ee0
void FUN_00585ee0(i32 index, f32 scale) {
  char *p = (char *)&part_types[index];
  *(f32 *)(p + 0xb4) *= scale;
  *(f32 *)(p + 0xb8) *= scale;
  *(f32 *)(p + 0xc4) *= scale;
  *(f32 *)(p + 0xc8) *= scale;
  *(f32 *)(p + 0xd4) *= scale;
  *(f32 *)(p + 0xd8) *= scale;
  *(f32 *)(p + 0xdc) *= scale;
  *(f32 *)(p + 0xe0) *= scale;
  *(f32 *)(p + 0xe4) *= scale;
  *(f32 *)(p + 0xe8) *= scale;
  *(f32 *)(p + 0x15c) *= scale;
}

// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00586770
void edpartDestroy(i32 index) {
  if (part_slots[index].effect_id != -1) {
    --part_emits_used;
    part_slots[index].effect_id = -1;
  }
}

void AddVariableShotPARTEffect(i32, NUVEC *, f32, f32, NUMTX *);

i32 CreateScaledPARTEffect(i32, f32);

extern i32 g_unk00a37418;
extern i32 g_unk00a3741c;

// FUNCTION: LEGOBATMAN 0x005867a0
void FUN_005867a0(void) {
  g_unk00a3741c++;
  if (g_unk00a3741c > 5) {
    i32 idx = g_unk00a37418;
    g_unk00a3741c = 0;
    if (part_types[idx].effect_ids[0] != -1) {
      if (partglobaltime > part_types[idx].f16c + 5.0) {
        if (part_types[idx].f170 != 1.0f) {
          i32 used = g_unk00a37414;
          char *s = (char *)part_slots;
          while ((i32)s < (i32)&part_slots[40]) {
            i32 e = *(i32 *)s;
            if (e == idx && e != -1) {
              *(i32 *)s = -1;
              used--;
            }
            s += 0x6c;
          }
          g_unk00a37410--;
          g_unk00a37414 = used;
          part_types[idx].name[0] = 0;
          part_types[idx].effect_ids[0] = -1;
        }
      }
    }
    idx++;
    g_unk00a37418 = idx;
    if (idx >= 0x80) {
      g_unk00a37418 = 0;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x00588c30
void AddScaledVariableShotPARTEffect(i32 effect, NUVEC *position, f32 rate,
                                     f32 time, NUMTX *orientation, f32 scale) {
  i32 scaled = CreateScaledPARTEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotPARTEffect(scaled, position, rate, time, orientation);
  }
}

// FUNCTION: LEGOBATMAN 0x00588c70
void Unk_00588c70(void) {}
