// nu2api/numusic/sfx_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nucore/common.h"
#include "numusic_types.h"
#include <string.h>

typedef struct nusoundinfo_s {
  char *sfx_name; // 0x00
  u32 pad4[3];
  i16 next; // 0x10
  u16 pad12;
  u32 pad14[(0x40 - 0x14) / 4];
} NUSOUNDINFO;

extern "C" u32 CRC_ProcessStringIgnoreCase(const char *str);
i32 NuStrNICmp(const char *a, const char *b, i32 n);

// GLOBAL: LEGOBATMAN 0x009f7a30
extern i16 *g_soundMap;
// GLOBAL: LEGOBATMAN 0x00a0f7e4
extern NUSOUNDINFO *g_soundInfo;
extern "C" u32 *g_crc_table; // crc_unk.c

// FUNCTION: LEGOBATMAN 0x00558d90
// close: block layout only; orig puts the map/flag "return -1" inline and
// does not align the loop head, this moves it to the end and pads the loop.
i32 GetSfxId(const char *name) {
  if (name == 0)
    return -1;
  NUSOUNDINFO *info = g_soundInfo;
  if (info == 0)
    return -1;
  i16 *map = g_soundMap;
  if (map == 0)
    return -1;
  if (g_crc_table == 0)
    return -1;
  i32 index = map[CRC_ProcessStringIgnoreCase(name) & 0xff];
  if (index != -1) {
    do {
      if (NuStrNICmp(name, info[index].sfx_name, 32) == 0) {
        return index;
      }
      info = g_soundInfo;
      index = info[index].next;
    } while (index != -1);
  }
  return -1;
}

#include "../numath/nuvec.h"

void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

extern f32 debris_render_global_time;

void Unk_00557d10(const char *name);

// FUNCTION: LEGOBATMAN 0x00558e20
i32 FindSfxByName(const char *name, i32 n) {
  if (g_soundInfo == 0) {
    return -1;
  }
  i32 i = 0;
  do {
    if (NuStrNICmp(name, g_soundInfo[i].sfx_name, n) == 0) {
      return i;
    }
    i++;
  } while (i < 1600);
  Unk_00557d10(name);
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00558ea0
void SetSfxGlobalF32(f32 v) { debris_render_global_time = v; }

// FUNCTION: LEGOBATMAN 0x00558ee0
i32 GetSfxFlag15(i32 id) {
  if (id == -1 || g_soundInfo == 0)
    return -1;
  return (g_soundInfo[id].pad4[0] >> 15) & 1;
}

struct SfxPlayInfo {
  char *name;       // 0x00
  u32 sample_flags; // 0x04
  i32 pitch;        // 0x08
  i8 priority;      // 0x0c
  u8 pad0d[5];
  i16 volume; // 0x12
  u16 group;  // 0x14
  u16 pad16;
  f32 pan;             // 0x18
  f32 pitch_rnd;       // 0x1c
  f32 volume_rnd;      // 0x20
  f32 falloff_near;    // 0x24
  f32 falloff_far;     // 0x28
  f32 buzz_timer;      // 0x2c
  i32 rumble_strength; // 0x30
  f32 rumble_sustain;  // 0x34
  f32 rumble_release;  // 0x38
  u8 pad3c[4];
};

struct SfxListenerView {
  u8 pad0[0x20];
  nuvec_s forward; // 0x20
  f32 pad2c;
  nuvec_s position; // 0x30
};

i32 GroupBuffer_GetSample(i32 group_id, i32 sequential);
void *FUN_00533d90(void);
extern "C" f32 numusicGetDuckVolume();
unsigned int NuRandIntSeeded(unsigned int *seed);
float NuRandFloatSeeded(unsigned int *seed);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuSoundPlay3dLoopSfx(const float *pos, int chan, int vol, int p4, int p5,
                          float p6, int p7, float p8, float p9);
void NuSoundUnk00535360(const float *pos, int chan, int vol, int p4, int p5,
                        float p6, int p7, float p8, float p9, int p10);
void NuSoundUnk00535470(int p1, int p2, int p3, int p4, int p5, float p6,
                        int p7, float p8, float p9);
void NuSoundUnk005352a0(int chan, int vol, int p3, int p4, float p5, int p6,
                        float p7, float p8, int p9);
void NuSoundUnk00535320(int p1, int p2, int p3, int p4, float p5, int p6,
                        float p7, float p8);

// GLOBAL: LEGOBATMAN 0x0094eaac
extern f32 g_nuSoundFadeStart;
// GLOBAL: LEGOBATMAN 0x0094eaa8
extern f32 g_nuSoundFadeEnd;
// GLOBAL: LEGOBATMAN 0x0095da18
extern f32 g_masterVolume;
// GLOBAL: LEGOBATMAN 0x0095da1c
extern f32 g_audioFadeLevel;
// GLOBAL: LEGOBATMAN 0x0095d914
extern u32 g_nuSoundSeed;
// GLOBAL: LEGOBATMAN 0x009e7bd8
extern f32 g_nuSoundListenerPos[];
// GLOBAL: LEGOBATMAN 0x00a2957c
extern nuvec_s g_listenerLoopPosition;

#define SFX_INFO(i) (((SfxPlayInfo *)g_soundInfo)[i])

// from saga-pc gameapi/gameliball.cpp
// STUB: LEGOBATMAN 0x00558f10
// close: 1368 vs 1377 B; stack slots and register allocation differ
void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch) {
  SfxListenerView *listener;
  i32 priority;
  i32 sample_id;
  i32 voice_volume;
  i32 pitch_parameter;
  i32 volume_left;
  i32 volume_right;
  i32 loop;
  i32 rumble_strength;
  f32 pan;
  f32 buzz_timer;
  f32 rumble_sustain;
  f32 rumble_release;
  f32 saved_fade_start = 0.0f;
  f32 saved_fade_end = 0.0f;
  f32 volume_scale;

  if (sfx_id == -1) {
    return;
  }

  if (g_soundInfo == 0 || (SFX_INFO(sfx_id).sample_flags & 0xc0000) != 0) {
    return;
  }

  priority = SFX_INFO(sfx_id).priority;
  if ((i16)SFX_INFO(sfx_id).group != -1) {
    sfx_id = GroupBuffer_GetSample((i16)SFX_INFO(sfx_id).group,
                                   (SFX_INFO(sfx_id).sample_flags >> 16) & 1);
  }

  sample_id = (i32)(SFX_INFO(sfx_id).sample_flags << 17) >> 17;
  pitch_parameter = (i32)((f64)SFX_INFO(sfx_id).pitch * 3763.0 / 44100.0);
  pan = SFX_INFO(sfx_id).pan;
  buzz_timer = SFX_INFO(sfx_id).buzz_timer;
  rumble_strength = SFX_INFO(sfx_id).rumble_strength;
  rumble_sustain = SFX_INFO(sfx_id).rumble_sustain;
  loop = (SFX_INFO(sfx_id).sample_flags >> 15) & 1;
  rumble_release = SFX_INFO(sfx_id).rumble_release;

  if (SFX_INFO(sfx_id).falloff_near != 0.0f ||
      SFX_INFO(sfx_id).falloff_far != 0.0f) {
    saved_fade_start = g_nuSoundFadeStart;
    saved_fade_end = g_nuSoundFadeEnd;
    g_nuSoundFadeStart = saved_fade_start * SFX_INFO(sfx_id).falloff_near * 0.5;
    g_nuSoundFadeEnd = SFX_INFO(sfx_id).falloff_far * saved_fade_end / 15.0;
  }

  listener = (SfxListenerView *)FUN_00533d90();
  if (((u32)position < (u32)g_nuSoundListenerPos ||
       (u32)position > (u32)g_nuSoundListenerPos + 0x30) &&
      position != NULL) {
    if ((position->x - listener->position.x) *
                (position->x - listener->position.x) +
            (position->y - listener->position.y) *
                (position->y - listener->position.y) +
            (position->z - listener->position.z) *
                (position->z - listener->position.z) >
        g_nuSoundFadeEnd * g_nuSoundFadeEnd) {
      if (SFX_INFO(sfx_id).falloff_near != 0.0f ||
          SFX_INFO(sfx_id).falloff_far != 0.0f) {
        g_nuSoundFadeStart = saved_fade_start;
        g_nuSoundFadeEnd = saved_fade_end;
      }
      return;
    }
  }

  if (pitch != 1.0f) {
    pitch_parameter =
        (i32)((f64)pitch * SFX_INFO(sfx_id).pitch * 3763.0 / 44100.0);
  }
  if (volume != 1.0f) {
    if (volume > 1.0f) {
      volume = 1.0f;
    }
    volume_scale = (f32)SFX_INFO(sfx_id).volume * volume;
  } else {
    volume_scale = (f32)SFX_INFO(sfx_id).volume;
  }
  if ((SFX_INFO(sfx_id).sample_flags & 0x400000) == 0) {
    volume_scale *= g_audioFadeLevel;
    volume_scale *= numusicGetDuckVolume();
  }
  voice_volume = (i32)(volume_scale * g_masterVolume);

  if (SFX_INFO(sfx_id).pitch_rnd != 0.0f) {
    f32 pitch_variation =
        NuRandFloatSeeded(&g_nuSoundSeed) * SFX_INFO(sfx_id).pitch_rnd;
    f32 pitch_scale;
    if ((NuRandIntSeeded(&g_nuSoundSeed) & 1u) != 0) {
      pitch_scale = 1.0f + pitch_variation;
    } else {
      pitch_scale = (f32)(1.0 - (f64)pitch_variation * 0.5);
    }
    pitch_parameter = (i32)(pitch_parameter * pitch_scale);
    if ((SFX_INFO(sfx_id).sample_flags & 0x8000) != 0) {
      pitch_parameter = -pitch_parameter;
    }
  }
  if (SFX_INFO(sfx_id).volume_rnd != 0.0f) {
    f32 volume_factor =
        1.0f + NuRandFloatSeeded(&g_nuSoundSeed) * SFX_INFO(sfx_id).volume_rnd;
    voice_volume = (i32)((f64)volume_factor * (f64)voice_volume);
  }

  if ((u32)sample_id <= 1599u) {
    if (position != NULL) {
      if (loop != 0) {
        NuSoundPlay3dLoopSfx((const float *)position, sample_id, voice_volume,
                             voice_volume, pitch_parameter, buzz_timer,
                             rumble_strength, rumble_sustain, rumble_release);
      } else if (priority != 0) {
        NuSoundUnk00535360((const float *)position, sample_id, voice_volume,
                           voice_volume, pitch_parameter, buzz_timer,
                           rumble_strength, rumble_sustain, rumble_release,
                           priority);
      } else {
        NuSoundUnk00535470((i32)position, sample_id, voice_volume, voice_volume,
                           pitch_parameter, buzz_timer, rumble_strength,
                           rumble_sustain, rumble_release);
      }
    } else {
      volume_left =
          pan < 0.0f ? voice_volume : (i32)((1.0f - pan) * voice_volume);
      volume_right =
          pan > 0.0f ? voice_volume : (i32)((1.0f + pan) * voice_volume);
      if (loop != 0) {
        listener = (SfxListenerView *)FUN_00533d90();
        g_listenerLoopPosition = listener->position;
        NuVecAdd(&g_listenerLoopPosition, &g_listenerLoopPosition,
                 &listener->forward);
        NuSoundPlay3dLoopSfx((const float *)&g_listenerLoopPosition, sample_id,
                             volume_left, volume_right, pitch_parameter,
                             buzz_timer, rumble_strength, rumble_sustain,
                             rumble_release);
      } else {
        if (priority != 0) {
          NuSoundUnk005352a0(sample_id, volume_left, volume_right,
                             pitch_parameter, buzz_timer, rumble_strength,
                             rumble_sustain, rumble_release, priority);
        } else {
          NuSoundUnk00535320(sample_id, volume_left, volume_right,
                             pitch_parameter, buzz_timer, rumble_strength,
                             rumble_sustain, rumble_release);
        }
      }
    }
  }

  if (SFX_INFO(sfx_id).falloff_near != 0.0f ||
      SFX_INFO(sfx_id).falloff_far != 0.0f) {
    g_nuSoundFadeStart = saved_fade_start;
    g_nuSoundFadeEnd = saved_fade_end;
  }
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x00559480
void PlaySfxAndSetVolume(char *name, nuvec_s *position, f32 volume) {
  i32 id = GetSfxId(name);
  if (id != -1) {
    PlaySfxByIdEx(id, position, volume, 1.0f);
  }
}

typedef struct nufpar_s {
  u32 pad0[0x910 / 4];
  char *word_buf; // 0x910
} NUFPAR;

i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrCpy(char *dst, const char *src);
void NuStrNCpy(char *dst, const char *src, i32 n);
void *NuSoundParseReverbEffect(NUFPAR *parser, void *buffer, void *ptr);
void *NuSoundCreateReverbEffect(void *buffer, void *ptr);
i32 GroupBuffer_MakeGroup(i32 sfx_id);

typedef struct SoundGroup {
  i16 first_sample;
  i16 sample_count;
  i16 field_0x4;
  i16 field_0x6;
} SoundGroup;

typedef struct reverbdef_s {
  char name[0x20]; // 0x00
  void *effect;    // 0x20
} REVERBDEF;

// GLOBAL: LEGOBATMAN 0x00a28b48
static f32 g_audioVersion;
// GLOBAL: LEGOBATMAN 0x009e81c8
extern SoundGroup g_groups[];
// GLOBAL: LEGOBATMAN 0x009e8a08
extern i16 g_groupBuffer[];
// GLOBAL: LEGOBATMAN 0x00a28b38
extern i32 g_lenGroupBuffer;
// GLOBAL: LEGOBATMAN 0x00a28c60
extern i32 num_reverb_defs;
// GLOBAL: LEGOBATMAN 0x009f5f00
extern REVERBDEF reverb_defs[];
// GLOBAL: LEGOBATMAN 0x009e8948
extern char reverb_buffer[];
// GLOBAL: LEGOBATMAN 0x009f7800
extern char reverb_ptr[];
// GLOBAL: LEGOBATMAN 0x00a28b60
extern char g_audioBasePath[];
// GLOBAL: LEGOBATMAN 0x0095da20
extern char audioCom[];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005594c0
void PlaySfxAndSetPitch(char *name, NUVEC *position, f32 pitch) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00559500
void PlaySfxAndSetVolumeAndPitch(char *name, NUVEC *position, f32 volume,
                                 f32 pitch) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxByIdEx(sfx_id, position, volume, pitch);
  }
}

struct SfxEntryView {
  char *name; // 0x00
  u32 flags;  // 0x04
  i32 f08;    // 0x08
  u8 f0c;     // 0x0c
  u8 pad0d[5];
  u16 f12; // 0x12
  u16 f14; // 0x14
  u16 f16; // 0x16
  f32 f18; // 0x18
  f32 f1c; // 0x1c
  f32 f20; // 0x20
  f32 f24; // 0x24
  f32 f28; // 0x28
  f32 f2c; // 0x2c
  i32 f30; // 0x30
  f32 f34; // 0x34
  f32 f38; // 0x38
  u8 pad3c[4];
};

// GLOBAL: LEGOBATMAN 0x009f7a34
extern SfxEntryView *g_soundInfoDefaults;
// GLOBAL: LEGOBATMAN 0x00a28b34
extern i32 g_soundNameIndex;
// GLOBAL: LEGOBATMAN 0x00a02fa0
extern char g_soundNames[];

// FUNCTION: LEGOBATMAN 0x00559540
void SfxResetEntry(i32 id) {
  if (g_soundInfo == 0) {
    return;
  }
#define SFXE ((SfxEntryView *)g_soundInfo)[id]
  SFXE.flags |= 0x7fff;
  SFXE.name = g_soundNames + g_soundNameIndex * 32;
  SFXE.f08 = 0x5622;
  SFXE.f0c = 0;
  SFXE.f18 = 0.0f;
  SFXE.flags &= 0xffbfffff;
  SFXE.f12 = 0x3fff;
  SFXE.f1c = 0.0f;
  SFXE.f20 = 0.0f;
  SFXE.f14 = 0xffff;
  SFXE.flags &= 0xffff7fff;
  SFXE.flags &= 0xfffeffff;
  SFXE.flags &= 0xfffdffff;
  SFXE.flags &= 0xfffbffff;
  SFXE.flags &= 0xffefffff;
  SFXE.f24 = 0.0f;
  SFXE.f28 = 0.0f;
  SFXE.f2c = 0.0f;
  SFXE.f30 = 0;
  SFXE.f34 = 0.0f;
  SFXE.f38 = 0.0f;
  SFXE.f16 = 0;
  SFXE.flags &= 0xffdfffff;
  g_soundInfoDefaults[id] = SFXE;
#undef SFXE
}

// keyword "Audio" in table 0x0095da20
// FUNCTION: LEGOBATMAN 0x00559690
void fnAudioAudio(NUFPAR *fpar) { g_audioVersion = NuFParGetFloat(fpar); }

// keyword "Group" in table 0x0095da20
// FUNCTION: LEGOBATMAN 0x0055a060
void fnAudioGroup(NUFPAR *fpar) {
  i32 first = 1;
  i32 group_id = -1;

  while (NuFParGetWord(fpar) != 0) {
    i32 sfx_id = GetSfxId(fpar->word_buf);
    if (first) {
      if (sfx_id == -1) {
        return;
      }
      group_id = GroupBuffer_MakeGroup(sfx_id);
      first = 0;
    } else {
      sfx_id = GetSfxId(fpar->word_buf);
      if (sfx_id != -1 && g_lenGroupBuffer != 1200) {
        g_groupBuffer[g_lenGroupBuffer++] = sfx_id;
        g_groups[group_id].sample_count++;
        g_groups[group_id].field_0x4 = 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0055a100
void fnReverb(NUFPAR *fpar) {
  NuFParGetWord(fpar);
  if (num_reverb_defs < 0x40) {
    NuStrNCpy(reverb_defs[num_reverb_defs].name, fpar->word_buf, 0x20);
    void *effect = NuSoundParseReverbEffect(fpar, reverb_buffer, reverb_ptr);
    if (effect != 0 ||
        (effect = NuSoundCreateReverbEffect(reverb_buffer, reverb_ptr)) != 0) {
      reverb_defs[num_reverb_defs++].effect = effect;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0055a200
void fnIfPlatform(NUFPAR *fpar) {
  i32 match = 0;
  NuFParGetWord(fpar);
  while (fpar->word_buf[0] != '\0' && fpar->word_buf[0] != ';') {
    if (NuStrICmp(fpar->word_buf, "WINPC") == 0) {
      match = 1;
    }
    NuFParGetWord(fpar);
  }
  if (!match) {
    NuFParPushCom(fpar, audioCom);
  }
}

// FUNCTION: LEGOBATMAN 0x0055a270
void fnBasePath(NUFPAR *fpar) {
  NuFParGetWord(fpar);
  NuStrCpy(g_audioBasePath, fpar->word_buf);
}

#define NUSOUND3_TAG_END 1 /* ends the list */

#define NUSOUND3_TAG_NONE 0 /* no value */

#define NUSOUND3_TAG_VOLUME 6 /* both channels */

#define NUSOUND3_TAG_SAMPLE                                                    \
  3 /* a single sample (first, and last = first + 1) */

#define NUSOUND3_TAG_STREAM 2 /* the stream index */

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct music_playback_s { // size 0x24
  i16 state;                      // 0x00
  i16 requested_track;            // 0x02
  i16 primary_stream;             // 0x04
  i16 current_track;              // 0x06
  i16 transition_frames;          // 0x08
  i16 queued_track;               // 0x0a
  i16 secondary_stream;           // 0x0c
  i16 resume_frames;              // 0x0e
  u8 pause_requested;             // 0x10
  u8 restore_requested;           // 0x11
  u8 stream_ready;                // 0x12
  u8 stream_ready_secondary;      // 0x13
  f32 seek_offset;                // 0x14
  f32 transition;                 // 0x18
  u16 update_delay;               // 0x1c
  i16 resume_track;               // 0x1e
  void *track_data;               // 0x20
} MUSICPLAYBACK;

extern MUSICPLAYBACK Music;

i32 NuSound3PlayStereoV(i32 token, ...);

void NuSound3Update(void);

void NuSound3StopStereoStream(i32 index);

extern i32 NOMUSIC;

extern i32 NOSOUND;

void NuSound3SetSFXPitch(i32 pitch);

void NuSound3StopSFX(void);

typedef struct sfxent_s {
  i32 a, b, c, d, e, f, g;
} SFXENT;
extern char g_reverbBase[];
extern char *g_reverbBufPtr;
extern char g_audioCom2[];
// GLOBAL: LEGOBATMAN 0x00a0f9b8
extern SFX_FILE_INFO *g_sfxFileInfo;
extern i32 g_sfxEntIdx;
extern i32 g_sfxFlag;
extern char g_sfxClear[];
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
void NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void FUN_00534c90(SFX_FILE_INFO *e, i32 a, i32 b);
void NuSoundUnk00535970(char *p, i32 n);
void FUN_005360e0(void);

// FUNCTION: LEGOBATMAN 0x0055a2a0
void LoadAudioConfig(char *filename, i32 a, i32 b) {
  NUFPAR *fpar;
  i32 count;
  g_reverbBufPtr = g_reverbBase;
  num_reverb_defs = 0;
  fpar = NuFParCreate(filename);
  if (fpar != 0) {
    NuFParPushCom(fpar, g_audioCom2);
    while (NuFParGetLine(fpar) != 0) {
      NuFParGetWord(fpar);
      if (*fpar->word_buf != 0) {
        NuFParInterpretWord(fpar);
      }
    }
    NuFParDestroy(fpar);
  }
  count = g_sfxEntIdx;
  g_sfxFileInfo[count].filename = 0;
  g_sfxFileInfo[count].pitch = 0;
  g_sfxFileInfo[count].static_sample = 0;
  g_sfxFileInfo[count].index = -1;
  FUN_00534c90(g_sfxFileInfo, a, b);
  memset(g_sfxClear, 0, 0xc8);
  if (g_sfxFlag == 0) {
    NuSoundUnk00535970(g_sfxClear, 100);
  }
  FUN_005360e0();
}

// GLOBAL: LEGOBATMAN 0x00a28b44
extern i32 g_sfxFileCount;
// GLOBAL: LEGOBATMAN 0x00a28b40
extern SFX_FILE_INFO *g_sfxFileTable;
// GLOBAL: LEGOBATMAN 0x00a28b30
extern i32 g_numSfxNames;
// GLOBAL: LEGOBATMAN 0x00a0fa50
extern char g_sfxFilenameSlots[][64];
// GLOBAL: LEGOBATMAN 0x0095d918
extern char g_sfxConfigFilename[];
// GLOBAL: LEGOBATMAN 0x00a0f8f0
extern u16 g_globalSfxBits[];
// GLOBAL: LEGOBATMAN 0x009e9468
extern u16 g_sfxBits[];
extern "C" void CRC_Init(VARIPTR *cursor, VARIPTR end);
void NuMemCpy(void *destination, const void *source, u32 count);

// FUNCTION: LEGOBATMAN 0x0055a3b0
void InitSfx(VARIPTR *cursor, VARIPTR end, const char *file) {
  i32 i;
  i32 sample;
  cursor->addr = (cursor->addr + 3) & ~3u;
  g_soundMap = (i16 *)cursor->void_ptr;
  cursor->addr += 0x200;
  g_sfxFileInfo = (SFX_FILE_INFO *)((cursor->addr + 3) & ~3u);
  cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(SFX_FILE_INFO);
  memset(g_sfxFileInfo, 0, 1600 * sizeof(SFX_FILE_INFO));
  g_soundInfo = (NUSOUNDINFO *)((cursor->addr + 3) & ~3u);
  cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(NUSOUNDINFO);
  memset(g_soundInfo, 0, 1600 * sizeof(NUSOUNDINFO));
  g_soundInfoDefaults = (SfxEntryView *)((cursor->addr + 3) & ~3u);
  cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(NUSOUNDINFO);
  memset(g_soundInfoDefaults, 0, 1600 * sizeof(NUSOUNDINFO));
  CRC_Init(cursor, end);
  for (i = 0; i < 256; ++i) {
    g_soundMap[i] = -1;
  }
  g_sfxEntIdx = 0;
  g_soundNameIndex = 0;
  for (i = 0; i < g_sfxFileCount; ++i) {
    g_sfxFileInfo[i] = g_sfxFileTable[i];
    g_sfxFileInfo[i].index = i;
    NuStrCpy(g_sfxFilenameSlots[i], g_sfxFileInfo[i].filename);
    ++g_sfxEntIdx;
    ++g_numSfxNames;
    g_sfxFileInfo[i].filename = g_sfxFilenameSlots[i];
  }
  g_sfxFileInfo[i].filename = 0;
  g_sfxFileInfo[i].pitch = 0;
  g_sfxFileInfo[i].static_sample = 0;
  g_sfxFileInfo[i].index = -1;
  NuStrCpy(g_sfxConfigFilename, file);
  LoadAudioConfig((char *)file, (i32)cursor, end.addr);
  memset(g_globalSfxBits, 0, 200);
  if (g_soundInfo != 0) {
    for (i = 0; i < g_soundNameIndex; ++i) {
      if (g_soundInfo[i].pad4[0] & 0x20000) {
        sample = ((i32)(g_soundInfo[i].pad4[0] << 17)) >> 17;
        g_globalSfxBits[sample >> 4] |= (u16)(1 << (sample & 15));
      }
    }
  }
  NuMemCpy(g_sfxBits, g_globalSfxBits, 200);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a600
void PauseGameAudio(i32 ignored) {
  if (NOSOUND == 0) {
    NuSound3StopSFX();
    NuSound3SetSFXPitch(0);
  }
}

#include <stddef.h>

// TCS layout, from saga-pc legoapi/render/core/gameliball.h

int NuStrLen(const char *s);

extern i32 SfxFileCount;

extern SFX_FILE_INFO *SfxFileTable;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a650
void SfxSetFileTable(SFX_FILE_INFO *records) {
  i32 index;

  SfxFileTable = records;
  SfxFileCount = 0;
  if (records == NULL) {
    return;
  }

  index = 0;
  while (records[index].filename != NULL) {
    NuStrLen(records[index].filename);
    index++;
    SfxFileCount++;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a710
void PlayAMusic(i32 stream, i32 track, i32 volume, i32 one_shot) {
  if (NOSOUND == 0 && NOMUSIC == 0) {
    NuSound3StopStereoStream(stream);
    NuSound3Update();
    NuSound3PlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track,
                        NUSOUND3_TAG_VOLUME, volume,
                        one_shot != 0 ? 12 : NUSOUND3_TAG_NONE,
                        NUSOUND3_TAG_END);
    NuSound3Update();
    Music.secondary_stream = (i16)stream;
    Music.transition_frames = 0;
  }
}

extern "C" f32 NuFsqrt(f32 f);

#define NUSOUND3_TAG_START_OFFSET 10 /* a double */

#define MUSIC_PLAYBACK_DUAL_STREAM_PENDING 13

#define MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP 12

#define MUSIC_PLAYBACK_DUAL_STREAM 11

#define MUSIC_PLAYBACK_STOPPED 0

#define MUSIC_PLAYBACK_PLAYING 4

// FUNCTION: LEGOBATMAN 0x0055a6a0
static void MusicPlayStream(i32 stream, i32 track, i32 volume, f32 seek_offset,
                            i32 one_shot) {
  if (NOSOUND == 0 && NOMUSIC == 0) {
    NuSound3StopStereoStream(stream);
    NuSound3Update();
    NuSound3PlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track,
                        NUSOUND3_TAG_VOLUME, volume, NUSOUND3_TAG_START_OFFSET,
                        seek_offset, one_shot != 0 ? 12 : NUSOUND3_TAG_NONE,
                        NUSOUND3_TAG_END);
    NuSound3Update();
    Music.secondary_stream = (i16)stream;
    Music.transition_frames = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a820
void ResetPreSeek(void) {
  if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM) {
    Music.current_track = -1;
  } else {
    Music.queued_track = -1;
    Music.requested_track = -1;
    Music.pause_requested = 0;
  }
  Music.seek_offset = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a860
void MusicPreSeek(i32 track) {
  if (NOSOUND != 0 || NOMUSIC != 0 || track < 0) {
    return;
  }
  if (track <= SfxFileCount - 1 &&
      (Music.state == MUSIC_PLAYBACK_PLAYING ||
       Music.state == MUSIC_PLAYBACK_STOPPED) &&
      (Music.requested_track != track || Music.pause_requested != 0)) {
    Music.resume_track = (i16)track;
    Music.queued_track = (i16)track;
    Music.requested_track = (i16)track;
    (&Music.stream_ready)[Music.primary_stream] = 0;
    if (Music.transition_frames < 0x40 &&
        Music.state != MUSIC_PLAYBACK_STOPPED) {
      Music.pause_requested = 1;
    } else {
      Music.pause_requested = 0;
      MusicPlayStream(1 - Music.primary_stream, track, 0, Music.seek_offset, 1);
      Music.seek_offset = 0.0f;
    }
  }
  if (track <= SfxFileCount - 1 &&
      (Music.state == MUSIC_PLAYBACK_DUAL_STREAM ||
       Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
       Music.state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) &&
      (Music.current_track != track || Music.pause_requested != 0)) {
    Music.current_track = (i16)track;
    Music.queued_track = (i16)track;
    Music.requested_track = (i16)track;
    Music.state = MUSIC_PLAYBACK_DUAL_STREAM;
    (&Music.stream_ready)[Music.primary_stream] = 0;
    if (Music.transition_frames >= 0x40) {
      Music.pause_requested = 0;
      MusicPlayStream(Music.primary_stream, track, 0, Music.seek_offset, 1);
      Music.seek_offset = 0.0f;
      Music.transition_frames = 0;
    } else {
      Music.pause_requested = 1;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a9f0
void MusicPreSeekNow(i32 track) {
  if (track < 0 || track > SfxFileCount - 1) {
    return;
  }
  Music.queued_track = (i16)track;
  Music.requested_track = (i16)track;
  (&Music.stream_ready)[Music.primary_stream] = 0;
  Music.pause_requested = 0;
  MusicPlayStream(1 - Music.primary_stream, track, 0, Music.seek_offset, 1);
  Music.seek_offset = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ac40
void SoundStopMusic(void) {
  if (NOSOUND == 0 && NOMUSIC == 0) {
    NuSound3StopStereoStream(0);
    NuSound3StopStereoStream(1);

    Music.transition = 0.0f;
    Music.state = MUSIC_PLAYBACK_STOPPED;
    Music.requested_track = -1;
    Music.current_track = -1;
    Music.queued_track = -1;
    Music.primary_stream = 0;
    Music.transition_frames = 0;
    Music.pause_requested = 0;
    Music.resume_frames = 0;
    Music.stream_ready = 0;
    Music.stream_ready_secondary = 0;
    Music.update_delay = 0;
    Music.restore_requested = 0;
    Music.resume_track = -1;
  }
}

i32 NuSoundGetStereoStreamStatus(i32 stream);

void Unk_00535a00(void);
void FUN_00536140(void);
void FUN_005360e0(void);

// FUNCTION: LEGOBATMAN 0x0055acd0
void FUN_0055acd0(void) {
  SoundStopMusic();
  Unk_00535a00();
  FUN_00536140();
  FUN_005360e0();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055acf0
i32 PlayingCutMusic(void) {
  u8 *delay = &(&Music.stream_ready)[1 - Music.primary_stream];
  if (*delay != 0) {
    --*delay;
    return 0;
  }
  if (NOSOUND != 0 || NOMUSIC != 0) {
    return 0;
  }
  return NuSoundGetStereoStreamStatus(1 - Music.primary_stream) != 2;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ad40
void ClearLinkedCutSceneMusic(void *context) {
  if (context == NULL || context == Music.track_data) {
    Music.track_data = NULL;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ad60
void SetLinkedCutSceneMusic(void *context, i32 state) {
  Music.track_data = context;
  if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM ||
      Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
      Music.state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    Music.state = state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING
                      ? MUSIC_PLAYBACK_DUAL_STREAM_PENDING
                      : MUSIC_PLAYBACK_DUAL_STREAM;
  }
}

#define MUSIC_PLAYBACK_CROSSFADE_FAST_START 10

#define MUSIC_PLAYBACK_CROSSFADE_FAST 9

#define MUSIC_PLAYBACK_CROSSFADE_START 8

#define MUSIC_PLAYBACK_CROSSFADE 7

#define MUSIC_PLAYBACK_SWAP_FADE_FAST 6

#define MUSIC_PLAYBACK_SWAP_FADE 5

void NuSound3ResumeStereoStream(i32 index);

extern i32 PCStereoChannel1B;

void NuSound3PauseStereoStream(i32 index);

void NuSound3CancelCheckStereo(void);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055af60
void PauseGameMusic(void) {
  if (NOMUSIC == 0 && NOSOUND == 0 && PCStereoChannel1B != -1 &&
      Music.state != MUSIC_PLAYBACK_DUAL_STREAM &&
      Music.state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP &&
      Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    NuSound3CancelCheckStereo();
    NuSound3PauseStereoStream(Music.primary_stream);
    switch (Music.state) {
    case MUSIC_PLAYBACK_SWAP_FADE:
    case MUSIC_PLAYBACK_SWAP_FADE_FAST:
    case MUSIC_PLAYBACK_CROSSFADE:
    case MUSIC_PLAYBACK_CROSSFADE_START:
    case MUSIC_PLAYBACK_CROSSFADE_FAST:
    case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
      NuSound3PauseStereoStream(1 - Music.primary_stream);
      break;
    }
  }
  Music.restore_requested = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055afe0
void RestoreGameMusic(void) {
  if ((NOMUSIC == 0 || NOSOUND == 0) && PCStereoChannel1B != -1) {
    if (Music.transition_frames <= 0x18) {
      Music.restore_requested = 1;
      return;
    }
    if (Music.state != MUSIC_PLAYBACK_DUAL_STREAM &&
        Music.state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP &&
        Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
      NuSound3ResumeStereoStream(Music.primary_stream);
      switch (Music.state) {
      case MUSIC_PLAYBACK_SWAP_FADE:
      case MUSIC_PLAYBACK_SWAP_FADE_FAST:
      case MUSIC_PLAYBACK_CROSSFADE:
      case MUSIC_PLAYBACK_CROSSFADE_START:
      case MUSIC_PLAYBACK_CROSSFADE_FAST:
      case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
        NuSound3ResumeStereoStream(1 - Music.primary_stream);
        break;
      }
    }
  }
}

void NuSound3PauseStereoStream(i32 index);

void NuSound3CancelCheckStereo(void);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b160
void StopAltGameMusic(void) {
  NuSound3CancelCheckStereo();
  NuSound3PauseStereoStream(1 - Music.primary_stream);
  Music.update_delay = 0;
  Music.queued_track = -1;
  Music.requested_track = -1;
  if (Music.resume_track >= 0) {
    MusicPreSeek(Music.resume_track);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b1b0
void PauseGameCut(void) {
  struct music_playback_s *music;
  if (NOMUSIC != 0 || NOSOUND != 0 || PCStereoChannel1B == -1) {
    return;
  }

  music = &Music;
  if (music->state != MUSIC_PLAYBACK_DUAL_STREAM &&
      music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    return;
  }
  NuSound3CancelCheckStereo();
  NuSound3PauseStereoStream(1 - music->primary_stream);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b200
void RestoreGameCut(void) {
  MUSICPLAYBACK *music = &Music;

  if (NOMUSIC != 0 && NOSOUND != 0) {
    return;
  }
  if (PCStereoChannel1B == -1) {
    return;
  }
  if (music->state != MUSIC_PLAYBACK_DUAL_STREAM &&
      music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    return;
  }
  NuSound3ResumeStereoStream(1 - music->primary_stream);
}

void NuSound3FlushLoops(void);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b250
void PauseGameSfx(void) {
  NuSound3StopSFX();
  NuSound3FlushLoops();
  NuSound3SetSFXPitch(0);
}

extern "C" void NuSound3SetStreamVolume(i32 stream, i32 vol);
extern f32 MusicVolume;
struct INSTNUGCUTSCENE {
  char pad0[0x88];
  u32 flags_88;
};
#define NUGCUTSCENE_INST_PLAYING 2
// FUNCTION: LEGOBATMAN 0x0055b660
void SoundUpdate(f32 frame_time) {
  if (Music.update_delay != 0 || frame_time == 0.0f) {
    return;
  }
  switch (Music.state) {
  case MUSIC_PLAYBACK_CROSSFADE_START:
  case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
    if (NuSoundGetStereoStreamStatus(Music.primary_stream) != 2) {
      Music.state = MUSIC_PLAYBACK_CROSSFADE;
    }
    break;
  case MUSIC_PLAYBACK_SWAP_FADE:
  case MUSIC_PLAYBACK_SWAP_FADE_FAST:
  case MUSIC_PLAYBACK_CROSSFADE:
  case MUSIC_PLAYBACK_CROSSFADE_FAST:
    if (Music.state == MUSIC_PLAYBACK_CROSSFADE_FAST ||
        Music.state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
      Music.transition = frame_time + frame_time + Music.transition;
    } else {
      Music.transition = frame_time * 0.2f + Music.transition;
    }
    if (Music.transition >= 1.0f) {
      Music.transition = 1.0f;
      if (Music.state == MUSIC_PLAYBACK_SWAP_FADE ||
          Music.state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
        NuSound3PauseStereoStream(1 - Music.primary_stream);
      } else {
        NuSound3StopStereoStream(1 - Music.primary_stream);
      }
      Music.state = MUSIC_PLAYBACK_PLAYING;
      Music.transition_frames = 0;
    }
    if (Music.current_track != -1) {
      NuSound3SetStreamVolume(
          Music.primary_stream,
          (i32)((f32)SfxFileTable[Music.current_track].index *
                Music.transition * MusicVolume));
    }
    if (Music.queued_track != -1) {
      NuSound3SetStreamVolume(
          1 - Music.primary_stream,
          (i32)((f32)SfxFileTable[Music.queued_track].index *
                (1.0f - Music.transition) * MusicVolume));
    }
    break;
  case MUSIC_PLAYBACK_DUAL_STREAM:
  case MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP:
  case MUSIC_PLAYBACK_DUAL_STREAM_PENDING:
    if ((Music.track_data != NULL &&
         (((INSTNUGCUTSCENE *)Music.track_data)->flags_88 &
          NUGCUTSCENE_INST_PLAYING) != 0) ||
        NuSoundGetStereoStreamStatus(1 - Music.primary_stream) == 2) {
      Music.resume_frames = 0;
    } else {
      if (Music.resume_frames < 0x40) {
        Music.resume_frames++;
      }
      if (Music.resume_frames > 8 && Music.current_track != -1 &&
          Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING &&
          NuSoundGetStereoStreamStatus(Music.primary_stream) != 2 &&
          Music.pause_requested == 0) {
        if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP) {
          Music.state = MUSIC_PLAYBACK_STOPPED;
          NuSound3StopStereoStream(1 - Music.primary_stream);
          NuSound3StopStereoStream(Music.primary_stream);
        } else {
          Music.state = MUSIC_PLAYBACK_PLAYING;
          NuSound3StopStereoStream(1 - Music.primary_stream);
          NuSound3ResumeStereoStream(Music.primary_stream);
        }
        Music.transition = 1.0f;
        NuSound3SetStreamVolume(
            Music.primary_stream,
            (i32)((f32)SfxFileTable[Music.current_track].index * MusicVolume));
        NuSound3Update();
        Music.transition_frames = 0;
        Music.requested_track = -1;
      }
    }
    if (NuSoundGetStereoStreamStatus(Music.secondary_stream) != 2) {
      if (Music.transition_frames < 0x80) {
        Music.transition_frames++;
      }
      if (Music.transition_frames > 0x40 && Music.pause_requested != 0) {
        MusicPreSeek(Music.requested_track);
      }
    }
    break;
  case MUSIC_PLAYBACK_PLAYING:
    if (NuSoundGetStereoStreamStatus(Music.secondary_stream) != 2) {
      if (Music.transition_frames < 0x80) {
        Music.transition_frames++;
      }
      if (Music.transition_frames > 0x40 && Music.pause_requested != 0) {
        MusicPreSeek(Music.requested_track);
      }
      if (Music.transition_frames > 0x18 && Music.restore_requested != 0) {
        RestoreGameMusic();
        Music.restore_requested = 0;
      }
    }
    break;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ba40
i32 SolveQuadratic(f32 a, f32 b, f32 c, f32 *first, f32 *second) {
  f64 four_ac;
  f64 b_squared;
  f32 root;
  if (a == 0.0f) {
    if (b == 0.0f) {
      return 0;
    }
    *first = *second = -c / b;
    return 1;
  }
  four_ac = 4.0 * a * c;
  b_squared = (f64)b * b;
  if (four_ac > b_squared) {
    return 0;
  }
  if (four_ac == b_squared) {
    *first = *second = -b / (a * 2.0f);
    return 1;
  }
  root = NuFsqrt(b_squared - four_ac);
  *first = (-b - root) / (a * 2.0f);
  *second = (root - b) / (a * 2.0f);
  return 1;
}

#include <stdlib.h>

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
struct debris_particle_s { // size 0x20
  NUVEC position;          // 0x00
  f32 start_time;          // 0x0c
  NUVEC momentum;          // 0x10
  f32 inverse_lifetime;    // 0x1c
};

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct debris_particle_s DEBRISPARTICLE;

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct debris_info_s { // size 0x428
  char name[16];               // 0x000
  u8 category;                 // 0x010
  i8 page;                     // 0x011
  u8 cutscene_only;            // 0x012
  u8 disabled;                 // 0x013
  i16 max_particles;           // 0x014
  i16 frequency;               // 0x016
  f32 emission_start_offset;   // 0x018
  f32 emission_period;         // 0x01c
  f32 emission_period_random;  // 0x020
  f32 emission_pause;          // 0x024
  f32 emission_pause_random;   // 0x028
  i8 generator_type;           // 0x02c
  i8 momentum_adjustment_type; // 0x02d
  i8 particle_type;            // 0x02e
  u8 status;                   // 0x02f
  f32 fade_delay;              // 0x030
  f32 cut_on;                  // 0x034
  f32 clip_extent;             // 0x038
  f32 sound_range;             // 0x03c
  f32 sound_range_override;    // 0x040
  f32 camera_cutoff_radius;    // 0x044
  f32 momentum_base;           // 0x048
  f32 momentum_random_x;       // 0x04c
  f32 rotor_speed_x;           // 0x050
  f32 rotor_speed_y;           // 0x054
  NUVEC emitter_random_extent; // 0x058
  NUVEC emitter_velocity;      // 0x064

  f32 file_parameters[12]; // 0x070

  f32 gravity;           // 0x0a0
  f32 particle_lifetime; // 0x0a4
  i16 texture_frames;    // 0x0a8
  i8 texture_rows;       // 0x0aa
  i8 frame_divisor;      // 0x0ab

  union { // size 0x4
    f32 rate;
    u32 packed_rate;
  } animation_rate; // 0x0ac

  f32 jib_x_frequency;                      // 0x0b0
  f32 jib_x_amplitude;                      // 0x0b4
  f32 jib_y_frequency;                      // 0x0b8
  f32 jib_y_amplitude;                      // 0x0bc
  DEBRIS_COLOUR_KEY colour_keys[8];         // 0x0c0
  DEBRIS_FLOAT_KEY alpha_keys[8];           // 0x100
  f32 particle_parameter_a;                 // 0x140
  f32 particle_parameter_b;                 // 0x144
  f32 min_size;                             // 0x148
  f32 max_size;                             // 0x14c
  DEBRIS_FLOAT_KEY width_keys[8];           // 0x150
  DEBRIS_FLOAT_KEY height_keys[8];          // 0x190
  f32 min_rotation;                         // 0x1d0
  f32 max_rotation;                         // 0x1d4
  DEBRIS_FLOAT_KEY rotation_keys[8];        // 0x1d8
  DEBRIS_FLOAT_KEY scale_keys[8];           // 0x218
  DEBRIS_FLOAT_KEY extra_keys[8];           // 0x258
  f32 texture_u0;                           // 0x298
  f32 texture_v0;                           // 0x29c
  f32 texture_u1;                           // 0x2a0
  f32 texture_v1;                           // 0x2a4
  struct debris_part_header_s *native_data; // 0x2a8
  f32 last_render_time;                     // 0x2ac
  DEBRIS_FLOAT_KEY collision_keys[8];       // 0x2b0
  i8 process_spheres;                       // 0x2f0
  i8 time_group;                            // 0x2f1
  u8 collision_flags;                       // 0x2f2
  u8 use_explicit_clip_box;                 // 0x2f3
  f32 thinning;                             // 0x2f4
  NUVEC particle_box;                       // 0x2f8
  f32 torus_radius1;                        // 0x304
  f32 torus_radius2;                        // 0x308
  f32 torus_lifetime;                       // 0x30c
  DEBRIS_FLOAT_KEY torus_keys1[8];          // 0x310
  DEBRIS_FLOAT_KEY torus_keys2[8];          // 0x350
  DEBRIS_FLOAT_KEY torus_keys3[8];          // 0x390
  i16 particle_keys[8];                     // 0x3d0
  i32 sound_data[12];                       // 0x3e0
  i8 trail_count;                           // 0x410
  i8 radial_segments;                       // 0x411
  i8 camera_facing;                         // 0x412
  u8 unknown_413;                           // 0x413
  f32 trail_time;                           // 0x414
  f32 scale_in_time;                        // 0x418
  f32 radial_floor;                         // 0x41c
  f32 scale;                                // 0x420
  i32 base_effect_index;                    // 0x424
} DEBRIS_INFO;

// TCS layout, from saga-pc gameapi/edptl.h
typedef struct debris_key_s DEBRISKEY;

extern volatile i32 g_unk00a28c74;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

// FUNCTION: LEGOBATMAN 0x0055bb40
void FUN_0055bb40() {
  while (g_unk00a28c74 != 0)
    Sleep(1);
  g_unk00a28c74 = 1;
}
// write it here

extern DEBRIS_INFO *g_debrisInfo_a28cbc;

struct Unk0055bb80Entry {
  char pad0[0x185];
  char flag;
  char pad1[0x330 - 0x186];
};
extern Unk0055bb80Entry *g_unk00a28cc0;

// FUNCTION: LEGOBATMAN 0x0055bb80
void FUN_0055bb80(i32 index) {
  if (g_unk00a28cc0[index].flag != 0) {
    do {
      Sleep(1);
    } while (g_unk00a28cc0[index].flag != 0);
  }
  g_unk00a28cc0[index].flag = 1;
}

// FUNCTION: LEGOBATMAN 0x0055bbe0
void DebrisInfoLock(i32 index) {
  if (g_debrisInfo_a28cbc[index].disabled != 0) {
    do {
      Sleep(1);
    } while (g_debrisInfo_a28cbc[index].disabled != 0);
  }
  g_debrisInfo_a28cbc[index].disabled = 1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055cc30
void GenDebMomAdjFromPosAll(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle) {
  particle->momentum.x = particle->position.x * (f64)5.4f;
  particle->momentum.y = particle->position.y * (f64)5.4f;
  particle->momentum.z = particle->position.z * (f64)5.4f;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055cc60
void GenDebMomAdjFromPosRev(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle) {
  particle->momentum.x = -particle->position.x;
  particle->momentum.z = -particle->position.z;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ccc0
void GenDebMomAdjFromPosRevTree(DEBRISKEY *key, DEBRIS_INFO *effect,
                                DEBRISPARTICLE *particle) {
  particle->momentum.x += particle->position.x * -(f64)0.6f;
  particle->momentum.z += particle->position.z * -(f64)0.6f;
  particle->position.y -= NuFsqrt(particle->position.x * particle->position.x +
                                  particle->position.z * particle->position.z) *
                          (f64)0.4f;
  particle->inverse_lifetime =
      64.0 / ((f32)rand() * effect->particle_lifetime / 1503238528.0 +
              effect->particle_lifetime);
}

#include "../numath/numtx.h"

// TCS layout, from saga-pc gameapi/edptl.h
typedef struct debris_render_chunk_s {            // size 0x64
  struct debris_particle_chunk_s *particle_chunk; // 0x00
  struct debris_info_s *effect;                   // 0x04
  DEBRISKEY *key;                                 // 0x08
  NUMTX effect_orientation;                       // 0x0c
  NUVEC position;                                 // 0x4c
  struct debris_render_chunk_s *previous;         // 0x58
  struct debris_render_chunk_s *next;             // 0x5c
  u16 render_priority;                            // 0x60
  u8 fields_062[2];                               // 0x62
} DEBRIS_RENDER_CHUNK;

extern u32 debris_trash_size;

extern i32 EDPP_MAX_DMADEBTYPES;

extern i32 debrischunksglass;

extern i32 debrischunks;

extern u32 debris_trash_space;

struct CopyMtl {
  char pad0[0x40];
  u32 attr;
  u32 flags;
  char pad48[0xc];
  f32 dx, dy, dz;
  char pad60[0x10];
  f32 opacity;
  u16 tex;
  u16 prio;
};
CopyMtl *NuMtlCreate3D(i32 count);
void NuMtlUpdate(CopyMtl *mtl);
// FUNCTION: LEGOBATMAN 0x0055cd50
CopyMtl *CreateCopyMat(CopyMtl *source, i32 enable_uv_mode, i32 alpha_mode,
                       i32 depth_mode, i32 filter_mode) {
  CopyMtl *material;
  CopyMtl *original = source;
  if (source == NULL) {
    return NULL;
  }
  material = NuMtlCreate3D(1);
  material->dx = 1.0f;
  material->dy = 1.0f;
  material->dz = 1.0f;
  material->opacity = 0.999f;
  material->attr =
      (material->attr & 0xffff2fc0) |
      ((((((u32)depth_mode & 3) << 10) | ((u32)filter_mode & 3)) | 0x200)
       << 4) |
      ((u32)alpha_mode & 15);
  if (enable_uv_mode != 0) {
    material->flags |= 4;
  }
  material->attr = (material->attr & 0xfffff5ff) | 0x500;
  material->tex = original->tex;
  material->prio = original->prio;
  material->flags = (material->flags & 0xfffffffd) | 1;
  NuMtlUpdate(material);
  return material;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ce00
void DebrisReserveTrashableSpace(VARIPTR *buffer, VARIPTR end, i32 chunk_count,
                                 i32 glass_chunk_count) {
  if (debris_trash_space == 0) {
    u32 start = (buffer->addr + 0x7f) & ~0x7f;
    buffer->addr = start;
    debrischunks = chunk_count;
    debrischunksglass = glass_chunk_count;
    debris_trash_space = start;
    buffer->addr += EDPP_MAX_DMADEBTYPES * 0xa4c + chunk_count * 0x430 +
                    glass_chunk_count * 0x1b0;
    debris_trash_size = buffer->addr - start;
  }
}

struct debris_chunk_control_s;
struct debris_particle_chunk_s;
extern i32 debris_setup_called;
extern char *debris_chunk_controls;
extern struct debris_chunk_control_s **freechunkcontrols;
extern struct debris_particle_chunk_s **freedebchunks;
extern struct debris_particle_chunk_s **freedebchunksglass;
extern DEBRIS_RENDER_CHUNK *ParticleChunkToRender;
extern i32 freedebchkptr;
extern i32 freedebchkptrg;
extern struct debris_part_header_s **DmaDebTypes;
extern struct debris_chunk_control_s *debris_chunk_control_stack[2];
extern i32 freechunkcontrolsptr;
extern struct debris_render_chunk_s *ParticleChunkRenderStack[5];
struct debris_particle_chunk_s *CreateDmaParticleSet(void *memory, i32 *size);
struct debris_particle_chunk_s *CreateDmaParticleSetGlass(void *memory,
                                                          i32 *size);
struct debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size);

// FUNCTION: LEGOBATMAN 0x0055ce60
// from saga-pc gameapi/gameliball.cpp
void DebrisTrashableSetup(VARIPTR *buffer, VARIPTR *end) {
  u32 cursor;
  i32 i;
  i32 size;
  if (debris_setup_called == 0) {
    return;
  }
  cursor = debris_trash_space;
  if (cursor == 0) {
    if (buffer == NULL) {
      return;
    }
    buffer->addr = (buffer->addr + 0xf) & ~0xf;
    cursor = buffer->addr;
  }
  memset(debris_chunk_controls, 0,
         (debrischunks + debrischunksglass) * 2 * 0x2c);
  memset(freechunkcontrols, 0, (debrischunks + debrischunksglass) * 2 * 4);
  memset(freedebchunks, 0, debrischunks * 4);
  memset(freedebchunksglass, 0, debrischunksglass * 4);
  memset(ParticleChunkToRender, 0, (debrischunks + debrischunksglass) * 0x64);
  for (i = 0; i < debrischunks; ++i) {
    freedebchunks[i] = CreateDmaParticleSet((void *)cursor, &size);
    cursor += size;
  }
  for (i = 0; i < debrischunksglass; ++i) {
    freedebchunksglass[i] = CreateDmaParticleSetGlass((void *)cursor, &size);
    cursor += size;
  }
  freedebchkptr = 0;
  freedebchkptrg = 0;
  for (i = 0; i < EDPP_MAX_DMADEBTYPES; ++i) {
    DmaDebTypes[i] = CreateDmaPartEffectList((void *)cursor, &size);
    cursor += size;
  }
  if (debris_trash_space == 0) {
    debris_trash_space = buffer->addr;
    debris_trash_size = cursor - buffer->addr;
    buffer->addr = cursor;
  }
  debris_chunk_control_stack[0] = NULL;
  debris_chunk_control_stack[1] = NULL;
  for (i = 0; i < (debrischunks + debrischunksglass) * 2; ++i) {
    freechunkcontrols[i] =
        (struct debris_chunk_control_s *)(debris_chunk_controls + i * 0x2c);
  }
  freechunkcontrolsptr = 0;
  for (i = 0; i < (debrischunks + debrischunksglass); ++i) {
    ParticleChunkToRender[i].particle_chunk = NULL;
    ParticleChunkToRender[i].effect = NULL;
    ParticleChunkToRender[i].key = NULL;
    ParticleChunkToRender[i].previous = NULL;
    ParticleChunkToRender[i].next = NULL;
  }
  for (i = 0; i < 5; ++i) {
    ParticleChunkRenderStack[i] = NULL;
  }
}

// STUB: LEGOBATMAN 0x0055d150
// close: all bytes but esi/edi swapped (orig: chunk priority in esi)
void AddChunkToRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                           DEBRIS_RENDER_CHUNK **stack) {
  DEBRIS_RENDER_CHUNK *current;
  DEBRIS_RENDER_CHUNK *next;
  chunk->next = NULL;
  chunk->previous = NULL;
  current = *stack;
  if (current == NULL) {
    *stack = chunk;
    return;
  }
  next = current->next;
  if (chunk->render_priority > current->render_priority) {
    chunk->next = current;
    current->previous = chunk;
    *stack = chunk;
    return;
  }
  if (chunk->render_priority == current->render_priority &&
      (u32)chunk->effect <= (u32)current->effect) {
    chunk->next = current;
    current->previous = chunk;
    *stack = chunk;
    return;
  }
  while (next != NULL && (chunk->render_priority < next->render_priority ||
                          (chunk->render_priority == next->render_priority &&
                           (u32)chunk->effect > (u32)next->effect))) {
    current = next;
    next = next->next;
  }
  current->next = chunk;
  chunk->previous = current;
  if (next != NULL) {
    chunk->next = next;
    next->previous = chunk;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d1d0
void RemoveChunkFromRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                                DEBRIS_RENDER_CHUNK **stack) {
  if (*stack == chunk) {
    DEBRIS_RENDER_CHUNK *next = chunk->next;
    *stack = next;
    if (next != NULL) {
      next->previous = NULL;
    }
  } else if (chunk->previous != NULL) {
    chunk->previous->next = chunk->next;
    if (chunk->next != NULL) {
      chunk->next->previous = chunk->previous;
    }
  }
  chunk->previous = NULL;
  chunk->next = NULL;
}

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct debris_chunk_control_s {           // size 0x2c
  struct debris_particle_chunk_s *particle_chunk; // 0x00
  f32 expiry_time;                                // 0x04
  i32 active;                                     // 0x08
  struct debris_key_s *owner;                     // 0x0c
  struct debris_chunk_control_s *next;            // 0x10
  i32 particle_index;                             // 0x14
  f32 collision_time;                             // 0x18
  i16 effect_index;                               // 0x1c
  i16 frame;                                      // 0x1e
  i16 rotation_y;                                 // 0x20
  i16 unknown_022;                                // 0x22
  f32 collision_plane;                            // 0x24
  f32 restitution;                                // 0x28
} DEBRIS_CHUNK_CONTROL;

// TCS layout, from saga-pc legoapi/legoapi_types.h

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef void (*DEBRISMOMENTUMADJUSTER)(struct debris_key_s *,
                                       struct debris_info_s *,
                                       struct debris_particle_s *);

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct debris_particle_s *(*DEBRISGENERATOR)(struct debris_key_s *,
                                                     struct debris_info_s *,
                                                     f32);

// TCS layout, from saga-pc gameapi/edptl.h
struct debris_key_s {                                  // size 0x330
  NUMTX clip_matrix;                                   // 0x000
  NUMTX effect_orientation;                            // 0x040
  NUMTX emitter_orientation;                           // 0x080
  NUMTX particle_orientation;                          // 0x0c0
  struct debris_particle_chunk_s *particle_chunks[32]; // 0x100
  i16 allocated_chunk_count;                           // 0x180
  i16 effect_index;                                    // 0x182
  u8 finite;                                           // 0x184
  u8 allocation_locked;                                // 0x185
  i16 particle_count;                                  // 0x186
  i16 controlled_chunk_count;                          // 0x188
  i16 particle_cursor;                                 // 0x18a
  i16 previous_allocated_chunk_count;                  // 0x18c
  i16 previous_particle_count;                         // 0x18e
  NUVEC position;                                      // 0x190
  NUVEC emission_position;                             // 0x19c
  NUVEC momentum;                                      // 0x1a8
  NUVEC emitter_momentum;                              // 0x1b4
  DEBRISGENERATOR generator;                           // 0x1c0
  DEBRISMOMENTUMADJUSTER momentum_adjuster;            // 0x1c4
  DEBRISKEY *previous;                                 // 0x1c8
  DEBRISKEY *next;                                     // 0x1cc
  i16 emitter_rotation_x;                              // 0x1d0
  i16 emitter_rotation_y;                              // 0x1d2
  i32 finite_count;                                    // 0x1d4
  i16 emission_disabled;                               // 0x1d8
  u8 orientation_flags;                                // 0x1da
  u8 unknown_1db;                                      // 0x1db
  f32 previous_emission_time;                          // 0x1dc
  f32 emission_time;                                   // 0x1e0
  f32 emission_end_time;                               // 0x1e4
  DEBRIS_PROCESS_SPHERE process_spheres[8];            // 0x1e8
  i16 sphere_index;                                    // 0x2c8
  i16 sphere_skip_count;                               // 0x2ca
  f32 sphere_next_time;                                // 0x2cc
  i32 trigger_first;                                   // 0x2d0
  i32 trigger_second;                                  // 0x2d4
  f32 switch_variable;                                 // 0x2d8
  i16 reflection_x;                                    // 0x2dc
  i16 reflection_y;                                    // 0x2de
  f32 collision_plane;                                 // 0x2e0
  f32 reflection_scale;                                // 0x2e4
  i16 collision_timers[4];                             // 0x2e8
  i16 render_group;                                    // 0x2f0
  i16 portal_room;                                     // 0x2f2
  u8 status;                                           // 0x2f4
  u8 process_collision_sound;                          // 0x2f5
  u8 visible;                                          // 0x2f6
  u8 draw_enabled;                                     // 0x2f7
  i8 timed_flags;                                      // 0x2f8
  u8 runtime_created;                                  // 0x2f9
  u8 custom_facing;                                    // 0x2fa
  u8 unknown_2fb;                                      // 0x2fb
  struct NUGSCN_s *gscene;                             // 0x2fc

  union { // size 0x4
    f32 orientation_dirty;
    f32 clip_radius;
  }; // 0x300

  NUVEC clip_min;       // 0x304
  NUVEC clip_max;       // 0x310
  f32 cutoff_distance;  // 0x31c
  f32 last_update_time; // 0x320
  f32 emission_epoch;   // 0x324
  u16 render_priority;  // 0x328
  i16 allocation_index; // 0x32a
  void *user_data;      // 0x32c
};

struct debris_particle_chunk_s {
  char pad0[0x20];
  DEBRISPARTICLE particles[32];
};
void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m);
float NuRandFloatSeeded(unsigned int *seed);
extern u32 debrisseed;
extern void FUN_006eea60(DEBRIS_INFO *);

// FUNCTION: LEGOBATMAN 0x0055bc40
// from saga-pc gameapi/gameliball.cpp
DEBRISPARTICLE *GenDebIndex(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  DEBRISPARTICLE *particle =
      effect->particle_type == 7
          ? &key->particle_chunks[key->particle_cursor / 12]
                 ->particles[key->particle_cursor % 12]
          : &key->particle_chunks[key->particle_cursor / 32]
                 ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NUVEC random_position;
  NUVEC displacement;
  NuVecScale(&displacement, &effect->emitter_velocity,
             time - key->emission_time);

  random_position.x =
      NuRandFloatSeeded(&debrisseed) * 2.0f * effect->emitter_random_extent.x -
      effect->emitter_random_extent.x;
  random_position.y =
      NuRandFloatSeeded(&debrisseed) * 2.0f * effect->emitter_random_extent.y -
      effect->emitter_random_extent.y;
  random_position.z =
      NuRandFloatSeeded(&debrisseed) * 2.0f * effect->emitter_random_extent.z -
      effect->emitter_random_extent.z;
  FUN_006928c0(&random_position, &random_position, &key->emitter_orientation);
  particle->position.x = random_position.x + displacement.x;
  particle->position.y = random_position.y + displacement.y;
  particle->position.z = random_position.z + displacement.z;

  random_position.x =
      NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x -
      effect->momentum_random_x;
  random_position.y =
      (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_x -
       effect->rotor_speed_x) +
      effect->momentum_base;
  random_position.z =
      NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_y -
      effect->rotor_speed_y;
  FUN_006928c0(&random_position, &random_position, &key->emitter_orientation);
  particle->momentum.x = random_position.x;
  particle->momentum.y = random_position.y;
  particle->momentum.z = random_position.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;

  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *trail_particle =
        effect->particle_type == 7
            ? &key->particle_chunks[key->particle_cursor / 12]
                   ->particles[key->particle_cursor % 12]
            : &key->particle_chunks[key->particle_cursor / 32]
                   ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *trail_particle = *particle;
    trail_particle->start_time +=
        static_cast<f32>(trail + 1) * effect->trail_time;
  }

  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

void FUN_00684ad0(NUVEC *out, NUVEC *v, i32 a);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x0055bf20
DEBRISPARTICLE *GenDebIndexRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                  float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]
                                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
  i32 angle_y = static_cast<i32>(
      (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_x -
       effect->rotor_speed_x) +
      effect->emitter_random_extent.y);
  i32 angle_z = static_cast<i32>(
      (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_y -
       effect->rotor_speed_y) +
      effect->emitter_random_extent.z);
  NUVEC vector;
  vector.y = effect->scale_in_time != 0.0f &&
                     effect->scale_in_time > globaltime - key->last_update_time
                 ? (globaltime - key->last_update_time) /
                       effect->scale_in_time * effect->emitter_random_extent.x
                 : effect->emitter_random_extent.x;
  vector.z = 0.0f;
  vector.x = 0.0f;
  FUN_00684ad0(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.y =
      (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x -
       effect->momentum_random_x) +
      effect->momentum_base;
  vector.z = 0.0f;
  vector.x = 0.0f;
  FUN_00684ad0(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]
                                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);

// FUNCTION: LEGOBATMAN 0x0055c210
DEBRISPARTICLE *GenDebIndexRadialRotor(DEBRISKEY *key, DEBRIS_INFO *effect,
                                       float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]
                                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
  NUVEC displacement;
  NuVecScale(&displacement, &effect->emitter_velocity,
             time - key->emission_time);
  NuVecAdd(&displacement, &displacement, &effect->emitter_random_extent);
  i32 angle_y = static_cast<i32>(displacement.y +
                                 static_cast<f32>(key->emitter_rotation_x));
  i32 angle_z = static_cast<i32>(displacement.z +
                                 static_cast<f32>(key->emitter_rotation_y));
  NUVEC vector;
  vector.y = displacement.x;
  vector.z = 0.0f;
  vector.x = 0.0f;
  FUN_00684ad0(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.y =
      (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x -
       effect->momentum_random_x) +
      effect->momentum_base;
  vector.z = 0.0f;
  vector.x = 0.0f;
  FUN_00684ad0(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]
                                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  if (effect->rotor_speed_x == 0.0f) {
    key->emitter_rotation_x = 0;
  } else {
    key->emitter_rotation_x +=
        static_cast<i16>(static_cast<i32>(effect->rotor_speed_x));
  }
  if (effect->rotor_speed_y == 0.0f) {
    key->emitter_rotation_y = 0;
  } else {
    key->emitter_rotation_y +=
        static_cast<i16>(static_cast<i32>(effect->rotor_speed_y));
  }
  return particle;
}

extern "C" f32 NuSinApprox(i32 angle);
extern "C" i32 NuASin(f32 sine);

// FUNCTION: LEGOBATMAN 0x0055c540
DEBRISPARTICLE *GenDebIndexImprovedRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                          float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]
                                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
  NUVEC displacement;
  NuVecScale(&displacement, &effect->emitter_velocity,
             time - key->emission_time);
  NuVecAdd(&displacement, &displacement, &effect->emitter_random_extent);
  i32 random_angle =
      static_cast<i32>(NuRandFloatSeeded(&debrisseed) * 65536.0 - 32768.0);
  f32 lower_sine =
      NuSinApprox(static_cast<i32>(displacement.z - effect->rotor_speed_y));
  f32 upper_sine =
      NuSinApprox(static_cast<i32>(effect->rotor_speed_y + displacement.z));
  f32 sine =
      NuRandFloatSeeded(&debrisseed) * (upper_sine - lower_sine) + lower_sine;
  i32 angle_z = static_cast<i16>(NuASin(sine));
  i32 angle_y = static_cast<i32>(displacement.y) +
                static_cast<i32>(static_cast<f32>(random_angle) *
                                 effect->rotor_speed_x * 0.000030517578125);
  NUVEC vector;
  vector.x = displacement.x;
  vector.z = 0.0f;
  vector.y = 0.0f;
  FUN_00684ad0(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x =
      (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x -
       effect->momentum_random_x) +
      effect->momentum_base;
  vector.z = 0.0f;
  vector.y = 0.0f;
  FUN_00684ad0(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]
                                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0055c890
DEBRISPARTICLE *GenDebIndexRadialStar(DEBRISKEY *key, DEBRIS_INFO *effect,
                                      float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]
                                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
  NUVEC vector;
  i32 angle_y = static_cast<i32>(
      (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_x -
       effect->rotor_speed_x) +
      effect->emitter_random_extent.y);
  i32 angle_z = static_cast<i32>(
      (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_y -
       effect->rotor_speed_y) +
      effect->emitter_random_extent.z);
  if (effect->scale_in_time != 0.0f &&
      effect->scale_in_time > globaltime - key->last_update_time) {
    vector.y = (globaltime - key->last_update_time) / effect->scale_in_time *
               effect->emitter_random_extent.x;
  } else {
    vector.y = effect->emitter_random_extent.x;
  }
  i32 segment_angle = 0x10000 / effect->radial_segments;
  f32 fraction =
      static_cast<f32>((angle_y + 0x10000) % segment_angle) / segment_angle;
  i32 phase = static_cast<i32>(fraction * 32768.0);
  fraction = 1.0f - NuSinApprox(phase);
  fraction = (1.0f - effect->radial_floor) * fraction + effect->radial_floor;
  vector.y = fraction * vector.y;
  vector.z = 0.0f;
  vector.x = 0.0f;
  FUN_00684ad0(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.y =
      (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x -
       effect->momentum_random_x) +
      effect->momentum_base;
  vector.z = 0.0f;
  vector.x = 0.0f;
  FUN_00684ad0(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]
                                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

extern i32 debris_sort_this_stack;

extern struct debris_render_chunk_s *ParticleChunkRenderStack[5];

extern i32 debris_update_this_stack;

extern i32 debris_update_delay;

// FUNCTION: LEGOBATMAN 0x0055d220
void RemoveParticleChunkFromRenderStack(struct debris_render_chunk_s *chunk) {
  struct debris_render_chunk_s **p;
  for (p = ParticleChunkRenderStack;
       (i32)p < (i32)(ParticleChunkRenderStack + 5); p++) {
    if (*p == chunk) {
      *p = chunk->next;
      if (*p != NULL) {
        (*p)->previous = NULL;
      }
      chunk->previous = NULL;
      chunk->next = NULL;
    }
  }
  if (chunk->previous != NULL) {
    chunk->previous->next = chunk->next;
    if (chunk->next != NULL) {
      chunk->next->previous = chunk->previous;
    }
  }
  chunk->previous = NULL;
  chunk->next = NULL;
}

extern i32 g_unk0095df3c;

// FUNCTION: LEGOBATMAN 0x0055d280
void SortDebrisRenderStack(void) {
  i32 stack_index;
  i32 start;
  DEBRIS_RENDER_CHUNK *chunk;
  if (--g_unk0095df3c > 0) {
    return;
  }
  g_unk0095df3c = 6;
  stack_index = debris_sort_this_stack;
  start = stack_index;
  if (ParticleChunkRenderStack[stack_index] == NULL) {
    do {
      if (++stack_index >= 5) {
        stack_index = 0;
      }
      if (stack_index == start) {
        break;
      }
    } while (ParticleChunkRenderStack[stack_index] == NULL);
    debris_sort_this_stack = stack_index;
  }
  chunk = ParticleChunkRenderStack[stack_index];
  while (chunk != NULL) {
    DEBRIS_RENDER_CHUNK *next = chunk->next;
    if (next == NULL) {
      return;
    }
    if (chunk->render_priority < next->render_priority ||
        (chunk->render_priority == next->render_priority &&
         (u32)chunk->effect > (u32)next->effect)) {
      break;
    }
    chunk = chunk->next;
  }
  if (chunk != NULL) {
    chunk = chunk->next;
    if (chunk != NULL) {
      RemoveChunkFromRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
      AddChunkToRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d330
void UpdateDebrisRenderStackPriority(void) {
  i32 stack_index;
  i32 start;
  DEBRIS_RENDER_CHUNK *chunk;
  if (--debris_update_delay > 0) {
    return;
  }
  debris_update_delay = 6;
  stack_index = debris_update_this_stack;
  start = stack_index;
  if (ParticleChunkRenderStack[stack_index] == NULL) {
    do {
      if (++stack_index >= 5) {
        stack_index = 0;
      }
      if (stack_index == start) {
        break;
      }
    } while (ParticleChunkRenderStack[stack_index] == NULL);
    debris_update_this_stack = stack_index;
    if (ParticleChunkRenderStack[stack_index] == NULL) {
      return;
    }
  }
  for (chunk = ParticleChunkRenderStack[debris_sort_this_stack]; chunk != NULL;
       chunk = chunk->next) {
    DEBRISKEY *key = chunk->key;
    if (key != NULL) {
      if (key->timed_flags != 0) {
        f32 priority = key->render_priority + key->cutoff_distance * 25.0;
        if (priority > 65535.0) {
          priority = 65535.0f;
        }
        chunk->render_priority = (u16)(i32)priority;
      } else {
        chunk->render_priority = key->render_priority;
      }
    }
  }
}

extern struct debris_key_s *debkeydata;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d440
i32 DebAlloc(void) {
  i32 i;
  i32 slot;
  if (freedebkeyptr >= maxdebkeys) {
    return -1;
  }

  slot = freedebkeys[freedebkeyptr++];
  for (i = 0; i < 32; ++i) {
    debkeydata[slot].particle_chunks[i] = NULL;
  }
  debkeydata[slot].allocated_chunk_count = 0;
  debkeydata[slot].particle_cursor = 0;
  debkeydata[slot].particle_count = 0;
  debkeydata[slot].previous_allocated_chunk_count = 0;
  debkeydata[slot].previous_particle_count = 0;
  debkeydata[slot].controlled_chunk_count = 0;
  debkeydata[slot].portal_room = -1;
  debkeydata[slot].gscene = NULL;
  debkeydata[slot].status = 1;
  debkeydata[slot].visible = 1;
  debkeydata[slot].draw_enabled = 1;
  debkeydata[slot].user_data = NULL;
  debkeydata[slot].allocation_index = slot;
  debkeydata[slot].custom_facing = 0;
  return slot;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d560
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control,
                            DEBRIS_CHUNK_CONTROL **stack) {
  while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
    stack = &(*stack)->next;
  }
  control->next = *stack;
  *stack = control;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d5a0
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control,
                                 DEBRIS_CHUNK_CONTROL **stack) {
  DEBRIS_CHUNK_CONTROL **link = stack;
  while (*link != NULL) {
    if (*link == control) {
      *link = control->next;
      break;
    }
    link = &(*link)->next;
  }
  control->next = NULL;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct debris_particle_chunk_s DEBRIS_PARTICLE_CHUNK;

extern i32 freechunkcontrolsptr;

extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;

extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d5e0
void RemoveAnyChunkControls(DEBRIS_PARTICLE_CHUNK *chunk) {
  i32 i;
  for (i = 0; i < 2; ++i) {
    DEBRIS_CHUNK_CONTROL *control = debris_chunk_control_stack[i];
    while (control != NULL) {
      DEBRIS_CHUNK_CONTROL *next = control->next;
      if (control->particle_chunk == chunk) {
        RemoveChunkControlFromStack(control, &debris_chunk_control_stack[i]);
        freechunkcontrols[--freechunkcontrolsptr] = control;
        control->particle_chunk = NULL;
      }
      control = next;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d650
void DebrisStatusAlwaysOff(i32 *handle) {
  if (*handle != -1) {
    debkeydata[*handle].status = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d670
void DebrisStatusAlwaysOn(i32 *handle) {
  if (*handle != -1) {
    debkeydata[*handle].status = 2;
  }
}

void DebFreeChunksInstantly(i32 *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d690
void DebrisStatusNormal(i32 *handle) {
  if (*handle != -1) {
    debkeydata[*handle].status = 1;
  }
}

extern struct debris_info_s **debtab;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d6b0
void DebrisTypeStatusAlwaysOff(i32 type) {
  if (type != -1) {
    debtab[type]->status = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d6d0
void DebrisTypeStatusAlwaysOn(i32 type) {
  if (type != -1) {
    debtab[type]->status = 2;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d6f0
void DebrisTypeStatusNormal(i32 index) {
  if (index != -1) {
    debtab[index]->status = 1;
  }
}

extern i32 freeDmaDebType;

extern i32 debinf_count;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d710
void DebrisTypesReleaseDmaData(void) {
  i32 i;
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] != NULL && debtab[i]->native_data != NULL) {
      DmaDebTypes[--freeDmaDebType] = debtab[i]->native_data;
      debtab[i]->native_data = NULL;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0055d780
void DebFreeChunksInstantly(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  if (debkeydata[*handle].effect_index == 0) {
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  if (debkeydata[*handle].allocated_chunk_count == 0) {
    return;
  }
  FUN_0055bb40();
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
    freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
        debkeydata[*handle].particle_chunks[i];
    if (effect->particle_type == 7) {
      freechunkcontrols[freechunkcontrolsptr]->active = 9;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->active = 2;
    }
    freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
    if (effect->time_group == 4) {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time = panelglobaltime;
      panel_time = 1;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time = globaltime;
      panel_time = 0;
    }
    control = freechunkcontrols[freechunkcontrolsptr];
    AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    ++freechunkcontrolsptr;
  }
  g_unk00a28c74 = 0;
  for (i = 0; i < debrischunks + debrischunksglass; ++i) {
    if (ParticleChunkToRender[i].particle_chunk ==
        debkeydata[*handle].particle_chunks[0]) {
      if (debkeydata[*handle].visible != 0) {
        RemoveChunkFromRenderStack(
            &ParticleChunkToRender[i],
            &ParticleChunkRenderStack[effect->time_group]);
      }
      ParticleChunkToRender[i].particle_chunk = NULL;
      ParticleChunkToRender[i].effect = NULL;
    }
  }
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    debkeydata[*handle].particle_chunks[i] = NULL;
  }
  debkeydata[*handle].particle_count = 0;
  debkeydata[*handle].allocated_chunk_count = 0;
  debkeydata[*handle].previous_particle_count = 0;
  debkeydata[*handle].previous_allocated_chunk_count = 0;
  debkeydata[*handle].controlled_chunk_count = 0;
  debkeydata[*handle].particle_cursor = 0;
}

// FUNCTION: LEGOBATMAN 0x0055dab0
void DebFreeOrphansInstantly(DEBRIS_INFO *effect) {
  i32 i;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  FUN_0055bb40();
  for (i = 0; i < debrischunks + debrischunksglass; ++i) {
    if (ParticleChunkToRender[i].key == NULL &&
        ParticleChunkToRender[i].effect == effect) {
      RemoveAnyChunkControls(ParticleChunkToRender[i].particle_chunk);
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
          ParticleChunkToRender[i].particle_chunk;
      if (effect->particle_type == 7) {
        freechunkcontrols[freechunkcontrolsptr]->active = 9;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->active = 2;
      }
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      if (effect->time_group == 4) {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time = panelglobaltime;
        panel_time = 1;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time = globaltime;
        panel_time = 0;
      }
      control = freechunkcontrols[freechunkcontrolsptr];
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
      ++freechunkcontrolsptr;
      RemoveChunkFromRenderStack(&ParticleChunkToRender[i],
                                 &ParticleChunkRenderStack[effect->time_group]);
      ParticleChunkToRender[i].particle_chunk = NULL;
      ParticleChunkToRender[i].effect = NULL;
    }
  }
  g_unk00a28c74 = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dc80
void DebFreeAllChunksInstantly(void) {
  i32 i;
  for (i = 0; i < maxdebkeys; ++i) {
    i32 handle;
    if (debkeydata[i].effect_index == 0) {
      continue;
    }
    handle = i;
    DebFreeChunksInstantly(&handle);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dcd0
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z) {
  if (handle != -1) {
    debkeydata[handle].position.x = x;
    debkeydata[handle].position.y = y;
    debkeydata[handle].position.z = z;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dd30
void DebrisEmitterMomentum(i32 handle, f32 x, f32 y, f32 z) {
  if (handle != -1) {
    debkeydata[handle].emitter_momentum.x = x;
    debkeydata[handle].emitter_momentum.y = y;
    debkeydata[handle].emitter_momentum.z = z;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dd80
void DebrisParticleMomentum(i32 handle, f32 x, f32 y, f32 z) {
  if (handle != -1) {
    debkeydata[handle].momentum.x = x;
    debkeydata[handle].momentum.y = y;
    debkeydata[handle].momentum.z = z;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ddd0
void DebrisPosOrientationMtx(i32 handle, NUMTX *source) {
  if (handle != -1) {
    debkeydata[handle].effect_orientation = *source;
    debkeydata[handle].position.x = source->m30;
    debkeydata[handle].position.y = source->m31;
    debkeydata[handle].position.z = source->m32;
    debkeydata[handle].effect_orientation.m30 = 0.0f;
    debkeydata[handle].effect_orientation.m31 = 0.0f;
    debkeydata[handle].effect_orientation.m32 = 0.0f;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055de60
void DebrisOrientationMtx(i32 handle, NUMTX *source) {
  if (handle != -1) {
    debkeydata[handle].effect_orientation = *source;
    debkeydata[handle].effect_orientation.m30 = 0.0f;
    debkeydata[handle].effect_orientation.m31 = 0.0f;
    debkeydata[handle].effect_orientation.m32 = 0.0f;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dec0
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source) {
  if (handle != -1) {
    debkeydata[handle].emitter_orientation = *source;
    debkeydata[handle].emitter_orientation.m30 = 0.0f;
    debkeydata[handle].emitter_orientation.m31 = 0.0f;
    debkeydata[handle].emitter_orientation.m32 = 0.0f;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055df30
void DebrisReflectionOrientation(i32 handle, i16 x, i16 y, f32 plane,
                                 f32 scale) {
  if (handle != -1) {
    debkeydata[handle].reflection_x = x;
    debkeydata[handle].reflection_y = y;
    debkeydata[handle].collision_plane = plane;
    debkeydata[handle].reflection_scale = scale;
  }
}

#define DEBRIS_GENERATOR_RADIAL_ROTOR 7 /* GenDebIndexRadialRotor */

#define DEBRIS_DRAW_PANEL 4 /* timed by panelglobaltime */

float NuRandFloatSeeded(unsigned int *seed);

extern u32 debrisseed;

extern struct debris_info_s **debtab;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055df90
i32 DebrisGetParticleCount(i32 handle) {
  if (handle == -1) {
    return 0;
  }
  return debkeydata[handle].allocated_chunk_count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dfc0
void DebrisStartOffsetEx(DEBRISKEY *key, f32 offset) {
  i32 frame_count = (i32)(60.0 * offset);
  DEBRIS_INFO *effect;
  f32 now;
  f32 start;
  f32 interval;
  if (key == NULL) {
    return;
  }
  effect = debtab[key->effect_index];
  now = effect->time_group == DEBRIS_DRAW_PANEL ? panelglobaltime : globaltime;

  if (effect->emission_period_random == 0.0f &&
      effect->emission_pause_random == 0.0f) {
    interval = effect->emission_period + effect->emission_pause;
    start = (f32)((i32)(now / interval)) * interval;
    if (effect->generator_type == DEBRIS_GENERATOR_RADIAL_ROTOR &&
        effect->emission_pause == 0.0f) {
      key->emitter_rotation_x =
          (i16)((i32)(effect->rotor_speed_x * (f32)frame_count));
      key->emitter_rotation_y =
          (i16)((i32)(effect->rotor_speed_y * (f32)frame_count));
      key->emission_time = start + interval;
    } else {
      key->emission_time = start + offset + interval;
    }
    while (now < key->emission_time) {
      key->emission_time -= interval;
    }
  } else {
    key->emission_time = now;
  }
  key->emission_end_time =
      NuRandFloatSeeded(&debrisseed) * effect->emission_period_random +
      (effect->emission_period + key->emission_time);
  key->previous_emission_time = -10.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e130
void DebrisStartOffset(i32 handle, f32 offset) {
  DebrisStartOffsetEx(debkeydata + handle, offset);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e160
void DebrisSetTrigger(i32 handle, i32 first, i32 second, f32 third) {
  if (handle != -1) {
    debkeydata[handle].trigger_first = first;
    debkeydata[handle].trigger_second = second;
    debkeydata[handle].switch_variable = third;
  }
}

extern struct debris_key_s *debris_keystack;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e1b0
void DebrisSetGroupID(i32 handle, i16 group) {
  if (handle != -1) {
    debkeydata[handle].render_group = group;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e1e0
void DebrisSetPriority(i32 handle, i16 priority, u8 automatic) {
  if (handle != -1) {
    debkeydata[handle].timed_flags = automatic;
    if (automatic == 0) {
      debkeydata[handle].render_priority = priority;
    }
  }
}

#define DEBRIS_PARTICLE_GLASS 7

#define DEBRIS_PARTICLE_SUBTRACTIVE 3

#define DEBRIS_PARTICLE_MODULATIVE 2

#define DEBRIS_PARTICLE_ADDITIVE 0

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e220
u16 DebrisQueryPriority(i32 effect_index) {
  if (effect_index >= 0 && effect_index < debinf_count &&
      debtab[effect_index] != NULL) {
    switch (debtab[effect_index]->particle_type) {
    case DEBRIS_PARTICLE_ADDITIVE:
      return 20000;
    case DEBRIS_PARTICLE_MODULATIVE:
      return 40000;
    case DEBRIS_PARTICLE_SUBTRACTIVE:
      return 30000;
    case DEBRIS_PARTICLE_GLASS:
      return 10000;
    }
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e290
void DebrisSetDrawFlag(i32 handle, i8 draw_flag) {
  if (handle != -1) {
    debkeydata[handle].draw_enabled = draw_flag;
  }
}

struct NUGSCN_s;
i16 NuPortalWhichRoom(NUGSCN_s *scene, NUVEC *pos);
// FUNCTION: LEGOBATMAN 0x0055e2c0
void DebrisSetRoomID(i32 handle, NUGSCN_s *scene) {
  if (scene != NULL) {
    debkeydata[handle].portal_room =
        NuPortalWhichRoom(scene, &debkeydata[handle].position);
    debkeydata[handle].gscene =
        debkeydata[handle].portal_room != -1 ? scene : NULL;
  } else {
    debkeydata[handle].portal_room = -1;
    debkeydata[handle].gscene = NULL;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e350
void DebrisSetDetailLevels(i32 handle, i32 detail_levels) {
  debkeydata[handle].orientation_flags = (u8)detail_levels;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e370
void AddDebrisEffectToStack(DEBRISKEY *key) {
  if (debris_keystack != NULL) {
    debris_keystack->next = key;
  }
  key->previous = debris_keystack;
  debris_keystack = key;
}

// FUNCTION: LEGOBATMAN 0x0055e3a0
void RemoveDebrisEffectFromStack(DEBRISKEY *key) {
  if (key->next == NULL) {
    debris_keystack = key->previous;
    if (debris_keystack != NULL) {
      debris_keystack->next = NULL;
    }
  } else {
    key->next->previous = key->previous;
    if (key->previous != NULL) {
      key->previous->next = key->next;
    }
  }
  key->next = NULL;
  key->previous = NULL;
}

extern f32 debris_render_panel_time;

void DebrisTimeSlip(i32);

extern f32 debris_render_global_time;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e410
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite) {
  if (time >= key->sphere_next_time) {
    if (key->sphere_skip_count > 0) {
      --key->sphere_skip_count;
      return;
    }
    key->process_spheres[key->sphere_index].time = time;
    key->process_spheres[key->sphere_index].position.x =
        key->position.x + particle->position.x;
    key->process_spheres[key->sphere_index].position.y =
        key->position.y + particle->position.y;
    key->process_spheres[key->sphere_index].position.z =
        key->position.z + particle->position.z;
    key->process_spheres[key->sphere_index].momentum = particle->momentum;
    if (++key->sphere_index >= effect->process_spheres) {
      key->sphere_index = 0;
    }
    if (finite != 0) {
      key->sphere_skip_count = key->sphere_index;
    }
    key->sphere_next_time =
        time + effect->particle_lifetime / (f32)effect->process_spheres;
  }
}

#include "../numath/numtx_inline_unk.h"
static __inline f32 DebrisFabs(f32 value) {
  u32 bits = *(u32 *)&value & 0x7fffffff;
  return *(f32 *)&bits;
}
#define DebrisMtxCopyPrivate(d, s) NuMtxCopyInline((f32 *)(d), (f32 *)(s))
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

extern i32 g_unk00a28cd0;

// FUNCTION: LEGOBATMAN 0x0055e560
void SetUnk00a28cd0(i32 v) { g_unk00a28cd0 = v; }

// FUNCTION: LEGOBATMAN 0x0055e570
// from saga-pc gameapi/gameliball.cpp
void DebrisDrawCalculateClipBoxes(DEBRIS_INFO *effect, DEBRISKEY *key) {
  NUMTX matrix;
  f32 padding;
  f32 radius;
  NUVEC extent;
  NUVEC minimum;
  DebrisMtxCopyPrivate(&matrix, &key->effect_orientation);
  NuMtxTranslate(&matrix, &key->position);
  extent.x = (DebrisFabs(effect->emitter_velocity.x) *
                  (effect->emission_period_random + effect->emission_period) +
              effect->momentum_random_x * effect->particle_lifetime) +
             effect->emitter_random_extent.x;
  extent.y = (DebrisFabs(effect->emitter_velocity.y) *
                  (effect->emission_period_random + effect->emission_period) +
              (DebrisFabs(effect->momentum_base) + effect->rotor_speed_x) *
                  effect->particle_lifetime) +
             effect->emitter_random_extent.y;
  extent.z = (DebrisFabs(effect->emitter_velocity.z) *
                  (effect->emission_period_random + effect->emission_period) +
              effect->rotor_speed_y * effect->particle_lifetime) +
             effect->emitter_random_extent.z;
  NuVecMtxRotate(&extent, &extent, &key->emitter_orientation);
  if (extent.x < 0.0f) {
    extent.x = -extent.x;
  }
  if (extent.y < 0.0f) {
    extent.y = -extent.y;
  }
  if (extent.z < 0.0f) {
    extent.z = -extent.z;
  }
  padding = 0.0001f * effect->max_size;
  /* Rounds after each padding pass. */
  extent.x += padding;
  extent.y += padding;
  extent.z += padding;
  extent.x = (f32)(extent.x + (f64)0.2f);
  extent.y = (f32)(extent.y + (f64)0.2f);
  extent.z = (f32)(extent.z + (f64)0.2f);
  minimum.x = -extent.x;
  minimum.y = -extent.y;
  minimum.z = -extent.z;
  if (effect->gravity > 0.0f) {
    extent.y += (effect->gravity * effect->particle_lifetime) *
                effect->particle_lifetime;
  } else if (effect->gravity < 0.0f) {
    minimum.y += (effect->gravity * effect->particle_lifetime) *
                 effect->particle_lifetime;
  }
  radius = MAX(MAX(extent.x, extent.z), MAX(extent.y, -minimum.y));
  key->clip_radius = radius;
  key->clip_min = minimum;
  key->clip_max = extent;
  DebrisMtxCopyPrivate(&key->clip_matrix, &matrix);
}

void LinkDmaParticalSets(struct debris_particle_chunk_s **chunks, i32 count);
extern i16 *freedebkeys;

// from saga-pc gameapi/gameliball.cpp
// STUB: LEGOBATMAN 0x0055e860
// close: 2234 vs 2338 B; loop entry guard / register allocation differ
void DebrisProcessControlChunks(i32 panel_time) {
  const f32 now = panel_time == 1 ? panelglobaltime : globaltime;
  DEBRIS_CHUNK_CONTROL *control;
  i32 i;

  FUN_0055bb40();
  control = debris_chunk_control_stack[panel_time];
  for (; control != NULL && control->expiry_time <= now;
       control = debris_chunk_control_stack[panel_time]) {
    debris_chunk_control_stack[panel_time] = control->next;
    control->next = NULL;

    if (control->active == 5) {
      DEBRIS_INFO *effect = debtab[control->effect_index];
      if (effect != NULL) {
        DEBRISPARTICLE *particle =
            &control->particle_chunk->particles[control->particle_index];
        f32 old_term = particle->momentum.y * control->collision_time;
        f32 bounce = particle->momentum.y +
                     effect->gravity * control->collision_time * 2.0f;
        f32 new_term;
        f32 height;
        f32 first;
        f32 second;
        bounce = -control->restitution * bounce;
        particle->momentum.y =
            bounce - effect->gravity * control->collision_time * 2.0f;
        new_term = particle->momentum.y * control->collision_time;
        height = particle->position.y - (new_term - old_term);
        particle->position.y = height;
        height -= control->collision_plane;
        if (SolveQuadratic(effect->gravity, particle->momentum.y, height,
                           &first, &second) != 0) {
          if (MAX(first, second) < effect->particle_lifetime) {
            const f32 interval = MAX(first, second) - control->collision_time;
            control->collision_time = MAX(first, second);
            if (!(interval <= 0.02f)) {
              control->expiry_time += interval;
              AddChunkControlToStack(control,
                                     &debris_chunk_control_stack[panel_time]);
              continue;
            }
          }
        }
      }
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
      continue;
    }

    if (control->active == 6) {
      NUVEC normal = {1.0f, 0.0f, 0.0f};
      DEBRISPARTICLE *particle =
          &control->particle_chunk->particles[control->particle_index];
      f32 value;
      f32 old_x;
      f32 old_z;
      f32 new_z;
      NuVecRotateY(&normal, &normal, control->rotation_y);
      value = particle->momentum.x * normal.x + particle->momentum.z * normal.z;
      value = -(value * (control->restitution + 1.0));
      old_x = particle->momentum.x * control->collision_time;
      old_z = particle->momentum.z * control->collision_time;
      particle->momentum.x = value * normal.x + particle->momentum.x;
      value = value * normal.z + particle->momentum.z;
      particle->momentum.z = value;
      new_z = value * control->collision_time;
      value = particle->momentum.x * control->collision_time;
      particle->position.x = particle->position.x - (value - old_x);
      particle->position.z = particle->position.z - (new_z - old_z);
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
      continue;
    }

    if (control->active == 3) {
      --freedebchkptr;
      freedebchunks[freedebchkptr] = control->particle_chunk;
      for (i = 0; i < 32; ++i) {
        control->particle_chunk->particles[i].start_time = 10000000000.0f;
        control->particle_chunk->particles[i].inverse_lifetime = 128.0f;
      }
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
      continue;
    }

    if (control->active == 8) {
      --freedebchkptrg;
      freedebchunksglass[freedebchkptrg] = control->particle_chunk;
      for (i = 0; i < 12; ++i) {
        control->particle_chunk->particles[i].start_time = 10000000000.0f;
        control->particle_chunk->particles[i].inverse_lifetime = 128.0f;
      }
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
      continue;
    }

    if (control->active == 2) {
      LinkDmaParticalSets(&control->particle_chunk, 1);
      control->active = 3;
      control->expiry_time += 0.1f;
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
      continue;
    }

    if (control->active == 9) {
      LinkDmaParticalSets(&control->particle_chunk, 1);
      control->active = 8;
      control->expiry_time += 0.1f;
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
      continue;
    }

    if (control->active == 0 || control->active == 7) {
      for (i = 0; i < debrischunks + debrischunksglass; ++i) {
        if (ParticleChunkToRender[i].particle_chunk ==
            control->particle_chunk) {
          RemoveChunkFromRenderStack(
              &ParticleChunkToRender[i],
              &ParticleChunkRenderStack[ParticleChunkToRender[i]
                                            .effect->time_group]);
          ParticleChunkToRender[i].particle_chunk = NULL;
          ParticleChunkToRender[i].effect = NULL;
          ParticleChunkToRender[i].key = NULL;
          break;
        }
      }
      control->expiry_time += 0.1f;
      if (control->active == 0) {
        control->active = 2;
      } else if (control->active == 7) {
        control->active = 9;
      }
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
      continue;
    }

    if (control->active == 1) {
      DEBRIS_INFO *effect = debtab[control->owner->effect_index];
      i32 chunk_index = 0;
      for (i = 0; i < control->owner->allocated_chunk_count; ++i) {
        if (control->owner->particle_chunks[i] == control->particle_chunk) {
          chunk_index = i;
          break;
        }
      }
      for (i = chunk_index; i < control->owner->allocated_chunk_count - 1;
           ++i) {
        control->owner->particle_chunks[i] =
            control->owner->particle_chunks[i + 1];
      }
      control->owner
          ->particle_chunks[control->owner->allocated_chunk_count - 1] = NULL;
      --control->owner->allocated_chunk_count;
      --control->owner->previous_allocated_chunk_count;
      --control->owner->controlled_chunk_count;

      if (control->owner->allocated_chunk_count > 0) {
        if (effect->particle_type == 7) {
          control->owner->particle_count -= 12;
          control->owner->previous_particle_count -= 12;
          if (control->owner->particle_cursor > (chunk_index + 1) * 12) {
            control->owner->particle_cursor -= 12;
          }
        } else {
          control->owner->particle_count -= 32;
          control->owner->previous_particle_count -= 32;
          if (control->owner->particle_cursor > (chunk_index + 1) * 32) {
            control->owner->particle_cursor -= 32;
          }
        }
      } else {
        control->owner->particle_count = 0;
        control->owner->previous_particle_count = 0;
      }
      if (control->owner->allocated_chunk_count > 0) {
        LinkDmaParticalSets(control->owner->particle_chunks,
                            control->owner->allocated_chunk_count);
      } else {
        for (i = 0; i < 8; ++i) {
          if (effect->particle_keys[i] != -1 &&
              &debkeydata[effect->particle_keys[i]] == control->owner) {
            control->owner->effect_index = 0;
            control->owner->allocation_index = -1;
            --freedebkeyptr;
            freedebkeys[freedebkeyptr] = effect->particle_keys[i];
            effect->particle_keys[i] = -1;
          }
        }
        control->owner->particle_chunks[0] = NULL;
      }

      if (chunk_index == 0) {
        for (i = 0; i < debrischunks + debrischunksglass; ++i) {
          if (ParticleChunkToRender[i].particle_chunk ==
              control->particle_chunk) {
            ParticleChunkToRender[i].particle_chunk =
                control->owner->particle_chunks[0];
            if (control->owner->allocated_chunk_count == 0) {
              RemoveChunkFromRenderStack(
                  &ParticleChunkToRender[i],
                  &ParticleChunkRenderStack[effect->time_group]);
              ParticleChunkToRender[i].effect = NULL;
              ParticleChunkToRender[i].key = NULL;
            }
            break;
          }
        }
      }

      control->expiry_time += 0.1f;
      control->active = effect->particle_type == 7 ? 9 : 2;
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
      continue;
    }
  }
  g_unk00a28c74 = 0;
}

extern f32 g_debrisSetterF32;

// FUNCTION: LEGOBATMAN 0x0055f190
void SetDebrisF32(f32 v) { g_debrisSetterF32 = v; }

struct debris_part_header_s {
  char pad0[0x14];
  f32 last_render_time; // 0x14
};

// from saga-pc gameapi/gameliball.cpp
// STUB: LEGOBATMAN 0x0055f1a0
// close: 875 vs 963 B; float spill temps and register allocation differ
void DebrisTimeSlip(i32 group) {
  DEBRIS_CHUNK_CONTROL *control;
  i32 i;
  i32 chunk_index;
  i32 particle_index;
  i32 glass;
  if (group == 0) {
    globaltime = debris_render_global_time;
    for (control = debris_chunk_control_stack[0]; control != NULL;
         control = control->next) {
      control->expiry_time -= 800.0;
    }
  } else if (group == 1) {
    panelglobaltime = debris_render_panel_time;
    for (control = debris_chunk_control_stack[1]; control != NULL;
         control = control->next) {
      control->expiry_time -= 800.0;
    }
  }
  for (i = 0; i < maxdebkeys; ++i) {
    DEBRIS_INFO *effect = debtab[debkeydata[i].effect_index];
    if ((effect->time_group == 4 && group == 1) ||
        (effect->time_group != 4 && group == 0)) {
      glass = effect->particle_type == 7;
      debkeydata[i].last_update_time -= 800.0;
      debkeydata[i].emission_epoch -= 800.0;
      debkeydata[i].emission_time -= 800.0;
      debkeydata[i].previous_emission_time -= 800.0;
      debkeydata[i].emission_end_time -= 800.0;
      for (chunk_index = 0; chunk_index < 32; ++chunk_index) {
        if (debkeydata[i].particle_chunks[chunk_index] != NULL) {
          if (glass) {
            for (particle_index = 0; particle_index < 12; ++particle_index) {
              debkeydata[i]
                  .particle_chunks[chunk_index]
                  ->particles[particle_index]
                  .start_time -= 800.0f;
            }
          } else {
            for (particle_index = 0; particle_index < 32; ++particle_index) {
              debkeydata[i]
                  .particle_chunks[chunk_index]
                  ->particles[particle_index]
                  .start_time -= 800.0f;
            }
          }
        }
      }
    }
  }
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] != NULL && ((debtab[i]->time_group == 4 && group == 1) ||
                              (debtab[i]->time_group != 4 && group == 0))) {
      debtab[i]->last_render_time -= 800.0;
      if (debtab[i]->native_data != NULL) {
        debtab[i]->native_data->last_render_time -= 800.0;
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f570
void DebrisProcessTimeSlip(void) {
  if (debris_render_global_time < globaltime - 1.0) {
    DebrisTimeSlip(0);
  } else if (globaltime > 900.0) {
    debris_render_global_time -= 800.0;
  }
  if (debris_render_panel_time < panelglobaltime - 1.0) {
    DebrisTimeSlip(1);
  } else if (panelglobaltime > 900.0) {
    debris_render_panel_time -= 800.0;
  }
}

extern i32 globalframes;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f610
void DebrisFreeOldestDmaDebTypeTable(void) {
  i32 i;
  i32 oldest = 0;
  f32 oldest_age = 0.0f;
  f32 age;
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] != NULL && debtab[i]->native_data != NULL) {
      age = (debtab[i]->time_group == DEBRIS_DRAW_PANEL ? panelglobaltime
                                                        : globaltime) -
            debtab[i]->last_render_time;
      if (age > oldest_age) {
        oldest_age = age;
        oldest = i;
      }
    }
  }
  if (oldest != 0) {
    DmaDebTypes[--freeDmaDebType] = debtab[oldest]->native_data;
    debtab[oldest]->native_data = NULL;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f850
void DebrisResetGlobalTime(void) {
  globalframes = 0;
  panelglobaltime = 0.0f;
  debris_render_panel_time = 0.0f;
  globaltime = 0.0f;
  debris_render_global_time = 0.0f;
}

#define DEBRIS_GENERATOR_NORMAL 0
#define DEBRIS_GENERATOR_SPHEROID 8
#define DEBRIS_GENERATOR_BOUNCE_Y 9
#define DEBRIS_GENERATOR_BOUNCE_XZ 10
#define DEBRIS_GENERATOR_RADIAL 6
#define DEBRIS_GENERATOR_IMPROVED_RADIAL 11
#define DEBRIS_GENERATOR_STAR_RADIAL 12
extern void FUN_006eea60(DEBRIS_INFO *);
// FUNCTION: LEGOBATMAN 0x0055f880
// from saga-pc gameapi/gameliball.cpp
void DebrisReScale(i32 effect_index, f32 scale) {
  DEBRIS_INFO *effect;
  i32 i;
  u8 generator;
  if (effect_index < 0 || effect_index >= debinf_count) {
    return;
  }
  effect = debtab[effect_index];
  if (effect == NULL) {
    return;
  }
  for (i = 0; i < 8; ++i) {
    effect->width_keys[i].value *= scale;
    effect->height_keys[i].value *= scale;
  }
  effect->min_size *= scale;
  effect->max_size *= scale;
  effect->momentum_base *= scale;
  effect->gravity *= scale;
  generator = (u8)effect->generator_type;
  if (generator == DEBRIS_GENERATOR_NORMAL ||
      generator == DEBRIS_GENERATOR_SPHEROID ||
      generator == DEBRIS_GENERATOR_BOUNCE_Y ||
      generator == DEBRIS_GENERATOR_BOUNCE_XZ) {
    effect->emitter_random_extent.x *= scale;
    effect->emitter_random_extent.y *= scale;
    effect->emitter_random_extent.z *= scale;
    effect->momentum_random_x *= scale;
    effect->rotor_speed_x *= scale;
    effect->rotor_speed_y *= scale;
  } else if (generator == DEBRIS_GENERATOR_RADIAL ||
             generator == DEBRIS_GENERATOR_RADIAL_ROTOR ||
             generator == DEBRIS_GENERATOR_IMPROVED_RADIAL ||
             generator == DEBRIS_GENERATOR_STAR_RADIAL) {
    effect->emitter_random_extent.x *= scale;
    effect->momentum_random_x *= scale;
  }
  effect->jib_x_amplitude *= scale;
  effect->jib_y_amplitude *= scale;
  FUN_006eea60(effect);
}

struct DebColView {
  char pad0[0xc4];
  u8 col[8][8];
};

// FUNCTION: LEGOBATMAN 0x0055fa60
void DebrisReColour(i32 index, i32 r, i32 g, i32 b) {
  if (index >= 0 && index < debinf_count) {
    DebColView *e = (DebColView *)debtab[index];
    if (e != NULL) {
      f32 fr = (f32)r / 255.0;
      f32 fg = (f32)g / 255.0;
      f32 fb = (f32)b / 255.0;
      for (i32 i = 0; i < 8; i++) {
        e->col[i][0] = (u8)(e->col[i][0] * fr);
        e->col[i][1] = (u8)(e->col[i][1] * fg);
        e->col[i][2] = (u8)(e->col[i][2] * fb);
      }
      FUN_006eea60((DEBRIS_INFO *)e);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055fb90
DEBRIS_INFO *DebrisGetInfo(i32 index) {
  if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
    return debtab[index];
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055fbc0
f32 DebrisGetCycleTime(i32 index) {
  if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
    DEBRIS_INFO *info = debtab[index];
    return info->emission_period_random + info->emission_period +
           info->emission_pause + info->emission_pause_random;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0055fc00
extern i32 edpp_page_used[];
i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore) {
  i32 i;

  if (name == NULL) {
    return -1;
  }

  if ((u8)page <= 7 && edpp_page_used[page] != 0) {
    for (i = 1; i < debinf_count; ++i) {
      if (i != ignore && debtab[i] != NULL && debtab[i]->page == page &&
          NuStrICmp(debtab[i]->name, name) == 0) {
        return i;
      }
    }
  }

  for (i = 1; i < debinf_count; ++i) {
    if (i != ignore && debtab[i] != NULL &&
        ((debtab[i]->page == 0 && edpp_page_used[0] != 0) ||
         (debtab[i]->page == 1 && edpp_page_used[1] != 0)) &&
        NuStrICmp(debtab[i]->name, name) == 0) {
      return i;
    }
  }

  for (i = 1; i < debinf_count; ++i) {
    if (i != ignore && debtab[i] != NULL &&
        edpp_page_used[debtab[i]->page] != 0 &&
        NuStrICmp(debtab[i]->name, name) == 0) {
      return i;
    }
  }
  return -1;
}
