#pragma once

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/numath/nuvec.h"
#include "aisys_unk.h"

struct AIAreaOwner_s;

struct AIAREA_s {
  char name[0x10];
  u8 pad_0x10[0x28];
  struct AIAreaOwner_s *owner;
  u8 pad_0x3c[0x4];
};

struct AICREATURE_s {
  u8 pad_0x0[0x20];
  nuvec_s pos;
  u16 y_rot;
  u8 pad_0x2e[0x2];
  AIPATHINFO path_info;
  u8 pad_0x4c[0x4];
  i16 type;
  u8 pad_0x52[0x42];
  f32 view_distance;
  f32 hear_distance;
  f32 max_view_height;
  f32 min_view_height;
  u8 popa4[0xa8 - 0xa4];
};

struct AILOCATORSET_s {
  char name[0x10];
  i8 locator_count;
  u8 pad_0x11[0x3];
  u8 *locator_entries;
  u8 *assigned;
};

extern i32 condition_has_no_goto;
extern i32 g_unk00ad4524;
