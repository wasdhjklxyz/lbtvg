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
