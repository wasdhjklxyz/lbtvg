#pragma once
// gameapi/area_unk.h: one area's record, ADataList[i] (size 0xbc, LoadAreaData
// and Area_* in area_unk.cpp). Only offsets the matched code reads are named,
// the rest is padding. saga-pc's AREA_DATA (legoapi/lib/hub.h, size 0x9c) is
// NOT this layout: TCS has a u16 flags at 0x7a and index/level_count at
// 0x7c/0x7d; Batman has a u32 flags at 0x7c and index/level_count at
// 0x84/0x85. Starting at 0x84 the TCS fields sit 8 bytes later here
// (challenge_trial_time 0x84 -> 0x8c, minikit_id 0x8a -> 0x92), but not
// all the way down (i98 is at 0x98, not 0xa4), so don't copy saga's names for
// the tail without a read that proves the offset.

#include "../nu2api/nucore/common.h"

typedef struct AREADATA_s {
  char dir[0x40];           // 0x00
  char file[0x20];          // 0x40
  i16 levels[0xe];          // 0x60, level ids into LDataList
  u32 flags;                // 0x7c, bit 0x40: keep area models in cutscenes
  f32 object_scale;         // 0x80, ScaleGameObject's radius multiplier
  u8 index;                 // 0x84
  u8 level_count;           // 0x85
  u8 pad86[0x8c - 0x86];    // 0x86
  u16 challenge_trial_time; // 0x8c
  u8 pad8e[0x92 - 0x8e];    // 0x8e
  i16 minikit_id;           // 0x92
  u8 pad94[0x98 - 0x94];    // 0x94
  i32 true_hero_targets[2]; // 0x98, indexed by FreePlay (TrueHeroBarActive)
  u8 pada0[0xbc - 0xa0];    // 0xa0
} AREADATA;
