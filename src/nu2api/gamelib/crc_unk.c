// nu2api/gamelib/crc_unk.c: CRC-32 (MSB first) over the table built by
// CRC_Init; after ref/saga/src/gamelib/crc/crc.cpp. File name unproven; it
// sits between the vorbis lsp.c and the sfx code, as on the Mac. C: the
// Mac symbols are unmangled. Probably one TU with its neighbours: the Mac
// unity has NuError/NuWarning/NuDebugMsg, NuSinApprox, CRC_*, then SfxBit*,
// and the PC NuSinApprox copy (0x557ef0) and the register-arg static matrix
// helpers right before CRC_Init are called from as far as 0x57d660.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00557fc0
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00558020
static void NuMtxRotateXInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005580f0
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005581c0
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00557d20
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00557d40
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00557d80
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00557db0
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00557ef0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00557f90
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00557fa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define CRC32_POLY 0x04c11db7

// GLOBAL: LEGOBATMAN 0x00a28b5c
i32 g_crc_initialised;
// GLOBAL: LEGOBATMAN 0x00a0f9c0
u32 *g_crc_table;

// FUNCTION: LEGOBATMAN 0x00558290
void CRC_Init(VARIPTR *buffer_start) {
  u32 i;
  u32 crc;
  u32 top;
  i32 j;

  if (g_crc_initialised != 0)
    return;
  g_crc_table = (u32 *)((buffer_start->addr + 3) & ~3);
  buffer_start->addr = ((buffer_start->addr + 3) & ~3) + 0x400;
  for (i = 0; i < 0x100; i++) {
    crc = i << 24;
    for (j = 0; j < 8; j++) {
      top = crc >> 31;
      crc <<= 1;
      if (top != 0)
        crc ^= CRC32_POLY;
    }
    g_crc_table[i] = crc;
  }
  g_crc_initialised = 1;
}

// FUNCTION: LEGOBATMAN 0x00558370
u32 CRC_Process(const void *data, u32 size) {
  u32 crc = 0;
  u32 i;

  for (i = 0; i < size; i++)
    crc = (crc << 8) ^ g_crc_table[((const u8 *)data)[i] ^ (crc >> 24)];
  return crc;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005583b0
u32 CRC_ProcessString(const char *str) {
  u32 reg = 0;
  u32 top;

  while (*str != '\0') {
    top = (reg >> 24) ^ *str++;
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005583f0
u32 CRC_ProcessStringN(const char *str, u32 size) {
  u32 reg = 0;
  u32 i;
  u32 top;

  i = 0;
  while (str[i] != '\0' && i < size) {
    top = (reg >> 24) ^ str[i++];
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// from saga-pc gameapi/gameliball.cpp (SfxNameHash there)
// FUNCTION: LEGOBATMAN 0x00558440
u32 CRC_ProcessStringIgnoreCase(const char *str) {
  u32 reg = 0;
  u32 i = 0;
  u32 top;
  char c;

  while (str[i] != '\0') {
    top = reg >> 24;
    c = str[i++];
    if (c >= 'a' && c <= 'z') {
      c -= 'a' - 'A';
    }
    top ^= c;
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// from saga-pc gameapi/gameliball.cpp (SfxNameHashN there)
// FUNCTION: LEGOBATMAN 0x00558480
u32 CRC_ProcessStringNIgnoreCase(const char *str, u32 size) {
  u32 reg = 0;
  u32 i = 0;
  u32 top;
  char c;

  while (str[i] != '\0' && i < size) {
    top = reg >> 24;
    c = str[i++];
    if (c >= 'a' && c <= 'z') {
      c -= 'a' - 'A';
    }
    top ^= c;
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_crc_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_crc_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_00557db0(f32 a) { return NuASin(a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00558020(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

#include "../nucore/common.h"

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct SFX_GROUP { // size 0x8
  i16 first_sample;        // 0x0
  i16 sample_count;        // 0x2
  i16 cursor;              // 0x4
  i16 unknown_0006;        // 0x6
} SFX_GROUP;

extern u32 nusound_seed;

extern i16 NuSound3GroupSampleIds[512];

extern SFX_GROUP NuSound3Groups[128];

extern u16 SfxBits[100];

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005584d0
void SetSfxBit_OnEx(i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      SfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558500
void SetSfxBit_OffEx(i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      SfxBits[word] &= (u16)(0xffff - (1u << (sfx_id & 0xf)));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558540
i32 SfxBitEx(i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      if (SfxBits[word] & (u16)(1 << (sfx_id & 0xf))) {
        return 1;
      }
      return 0;
    }
  }
  return -1;
}

typedef struct SOUNDINFO_00558580 {
  char pad0[4];
  i32 sfx_id : 15;
  char pad1[0x38];
} SOUNDINFO_00558580;

extern SOUNDINFO_00558580 *g_soundInfo;

// FUNCTION: LEGOBATMAN 0x00558580
void SetSfxBitOnByIndex(i32 index) {
  i32 sfx_id;
  i32 word;
  if (index >= 0 && g_soundInfo != 0) {
    sfx_id = g_soundInfo[index].sfx_id;
    if ((u32)sfx_id <= 0x63f) {
      word = sfx_id / 16;
      if (word < 100) {
        SfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558800
void SfxBitsSetAll(u16 *bits) { memset(bits, -1, 200); }

extern u16 g_unk009e9468[100];
void NuMemCpy(void *destination, const void *source, u32 count);

// FUNCTION: LEGOBATMAN 0x00558820
void SfxBitsCopyFromGlobal(u16 *bits) { NuMemCpy(bits, g_unk009e9468, 200); }

// FUNCTION: LEGOBATMAN 0x00558840
void SfxBitsCopyToGlobal(u16 *bits) { NuMemCpy(g_unk009e9468, bits, 200); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558860
void SfxBitMaskTable(u16 *bits, const u16 *mask) {
  i32 index;
  for (index = 0; index < 100; index++) {
    bits[index] &= mask[index];
  }
}

extern u16 g_unk00a0f8f0[100];

// FUNCTION: LEGOBATMAN 0x005588c0
void SfxBitsCopyGlobalToGlobal(void) {
  NuMemCpy(g_unk009e9468, g_unk00a0f8f0, 200);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005588e0
void PrepareSounds(const u16 *sounds) {
  i32 index;
  for (index = 0; index < 100; index++) {
    SfxBits[index] |= sounds[index];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558940
void PrepareAllSounds(void) {
  i32 index;
  for (index = 0; index < 100; index++) {
    SfxBits[index] = 0xffff;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558960
void MaskSounds(const u16 *mask) {
  i32 index;
  for (index = 0; index < 100; index++) {
    SfxBits[index] &= mask[index];
  }
}

extern i32 g_numGroups;
extern i32 g_lenGroupBuffer;

typedef struct SOUNDINFO_00558c20 {
  char pad0[0x14];
  i16 group;
  char pad1[0x2a];
} SOUNDINFO_00558c20;

extern SOUNDINFO_00558c20 *g_soundInfoGroups;

// FUNCTION: LEGOBATMAN 0x00558c20
i32 AddSoundGroup(i32 sound_index) {
  i32 n = g_numGroups;
  if (n != 0xf0 && g_soundInfoGroups != 0 && g_lenGroupBuffer != 0x4b0) {
    NuSound3Groups[n].first_sample = (i16)g_lenGroupBuffer;
    NuSound3Groups[n].sample_count = 1;
    NuSound3Groups[g_numGroups].cursor = 0;
    g_soundInfoGroups[sound_index].group = (i16)n;
    NuSound3GroupSampleIds[g_lenGroupBuffer] = (i16)sound_index;
    g_lenGroupBuffer++;
    return g_numGroups++;
  }
  return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558ca0
i32 GroupBuffer_InGroup(i32 group_id, i32 sample_id) {
  i32 index = NuSound3Groups[group_id].first_sample;
  i32 group_end = index + NuSound3Groups[group_id].sample_count;

  for (; index < group_end; index++) {
    if (NuSound3GroupSampleIds[index] == sample_id) {
      return 1;
    }
  }
  return 0;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558ce0
i32 GroupBuffer_GetSample(i32 group_id, i32 sequential) {
  SFX_GROUP *group = &NuSound3Groups[group_id];
  i32 first_sample = group->first_sample;
  i32 sample_count = group->sample_count;

  if (sequential != 0) {
    i32 cursor = group->cursor;
    i32 next_cursor = (u16)group->cursor + 1;
    group->cursor = (i16)next_cursor;
    if (group->cursor >= sample_count) {
      group->cursor = 0;
    }
    return NuSound3GroupSampleIds[first_sample + cursor];
  }

  nusound_seed = NuRandIntSeeded(&nusound_seed);
  if (sample_count == 0) {
    sample_count = 1;
  }
  return NuSound3GroupSampleIds[first_sample +
                                ((nusound_seed >> 16) % sample_count)];
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558d60
i32 GroupBuffer_GetNumInGroup(i32 group_id) {
  return NuSound3Groups[group_id].sample_count;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558d70
i32 GroupBuffer_GetSampleByIndex(i32 group_id, i32 sample_index) {
  return NuSound3GroupSampleIds[NuSound3Groups[group_id].first_sample +
                                sample_index];
}
