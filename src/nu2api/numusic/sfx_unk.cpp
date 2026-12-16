// nu2api/numusic/sfx_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nucore/common.h"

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

// STUB: LEGOBATMAN 0x00558d90
// close: block layout only; orig puts the map/flag "return -1" inline and
// does not align the loop head, this moves it to the end and pads the loop.
i32 GetSfxId(const char *name) {
  if (name == 0)
    return -1;
  NUSOUNDINFO *info = g_soundInfo;
  if (info == 0)
    return -1;
  i16 *map = g_soundMap;
  if (map == 0 || g_crc_table == 0)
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
typedef struct sfx_file_info_s { // size 0x1c
  const char *filename;          // 0x00
  i32 pitch;                     // 0x04
  i32 static_sample;             // 0x08
  i32 index;                     // 0x0c
  u32 unknown_10[3];             // 0x10
} SFX_FILE_INFO;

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
typedef struct debris_float_key_s { // size 0x8
  f32 time;                         // 0x0
  f32 value;                        // 0x4
} DEBRIS_FLOAT_KEY;

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct debris_colour_key_s { // size 0x8
  f32 time;                          // 0x0
  u8 red;                            // 0x4
  u8 green;                          // 0x5
  u8 blue;                           // 0x6
  u8 alpha_unused;                   // 0x7
} DEBRIS_COLOUR_KEY;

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
typedef struct debris_process_sphere_s { // size 0x1c
  NUVEC position;                        // 0x00
  NUVEC momentum;                        // 0x0c
  f32 time;                              // 0x18
} DEBRIS_PROCESS_SPHERE;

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

extern i32 debris_sort_this_stack;

extern struct debris_render_chunk_s *ParticleChunkRenderStack[5];

extern i32 debris_update_this_stack;

extern i32 debris_update_delay;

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

extern i16 *freedebkeys;

extern i32 maxdebkeys;

extern i32 freedebkeyptr;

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

extern struct debris_part_header_s **DmaDebTypes;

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

extern f32 globaltime;

extern f32 panelglobaltime;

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
