// nu2api/numusic/numusic_unk.cpp: NuMusic, the music player (saga-pc
// nu2api/nusound_music.cpp); between nusound.cpp and oggreader.cpp by link
// order, file name unproven.

#include "numusic_unk.h"
#include "../nucore/common.h"
#include "../nucore/nustring.h"
#include "../numath/nuinline_unk.h"
#include <stddef.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00536270
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s {
  u8 pad0[8];
  char name[0x100]; // 0x08
  u8 pad108[0x910 - 0x108];
  char *word_buf; // 0x910
  u8 pad914[0x91c - 0x914];
  i32 line_num; // 0x91c
} NUFPAR;

i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloatRDP(NUFPAR *parser);
typedef void (*NUFPCOMFN)(NUFPAR *parser);
NUFPCOMFN NuFParSetInterpreterErrorHandler(NUFPCOMFN handler);
i32 NuFParPushComCTX(NUFPAR *parser, void *commands);
void NuFParPopCom(NUFPAR *parser);
void NuFParInterpretWordCTX(NUFPAR *parser, void *ctx);

// NuMusic::Voice::status: the NuMusicVoiceStatusText names.
#define NUMUSIC_VOICE_IDLE_PENDING 0
#define NUMUSIC_VOICE_IDLE 1
#define NUMUSIC_VOICE_PAUSED_PENDING 2
#define NUMUSIC_VOICE_PAUSED 3
#define NUMUSIC_VOICE_SEEKING_PENDING 4
#define NUMUSIC_VOICE_SEEKING 5
#define NUMUSIC_VOICE_PLAYPENDING 6
#define NUMUSIC_VOICE_PLAYING 7

// Empty in this build: the error hook (a table is full, a second Initialise,
// a parse error).
// FUNCTION: LEGOBATMAN 0x00536250
static void Unk00536250(...) {}

// name is a pairing hint (saga-pc-guess): verify
// Empty in this build; called with the name when a track lookup fails.
// FUNCTION: LEGOBATMAN 0x00536260
extern "C" void PCMusicTrackNotFound(...) {}

extern "C" {
void NuSound3PauseStereoStream(i32 index);
void NuSound3ResumeStereoStream(i32 index);
}

// GLOBAL: LEGOBATMAN 0x009e7c14
static NuMusic *the_music_player = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536290
f32 NuMusic::GetDuck() {
  if (this != NULL)
    return duck_current;
  return 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005362b0
NuMusic::NuMusic() {
  albums = NULL;
  album_count = 0;
  fileinfo = NULL;
  file_count = 0;
  track_index = 0;
  for (i32 i = 0; i < 6; i++)
    class_volumes[i] = 1.0f;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536310
void NuMusic::NoMusic(i32 no_music) {
  if (this != NULL && the_music_player != NULL)
    track_index = no_music != 0;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536330
void NuMusic::InitVoiceManager() {
  Voice *voice;
  i32 i;
  for (i = 0, voice = voices; i < 2; ++i, ++voice) {
    memset(voice, 0, sizeof(*voice));
    voice->flags_word &= ~1U;
    voice->fade_rate = 0.0f;
    voice->gain = 1.0f;
    voice->stream_index = i;
    voice->status = NUMUSIC_VOICE_IDLE;
    voice->last_volume = -1.0f;
    voice->play_time = 0.0f;
  }
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536380
NuMusic::Voice *NuMusic::FindVoiceByTrack(Track *track) {
  i32 index;
  if (track != NULL) {
    for (index = 0; index < 2; index++) {
      if (voices[index].tracks[voices[index].track_index] == track)
        return &voices[index];
    }
  }
  return NULL;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005363d0
NuMusic::Voice *NuMusic::FindVoiceByClass(u32 class_mask) {
  i32 index;
  for (index = 0; index < 2; index++) {
    Track *track = voices[index].tracks[voices[index].track_index];
    if (track != NULL && track->clazz == class_mask)
      return &voices[index];
  }
  return NULL;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536420
NuMusic::Voice *NuMusic::FindVoiceByClassAndStatus(u32 class_mask, u32 status) {
  i32 index;
  for (index = 0; index < 2; index++) {
    Track *track = voices[index].tracks[voices[index].track_index];
    if (track != NULL && track->clazz == class_mask &&
        (u32)voices[index].status == status)
      return &voices[index];
  }
  return NULL;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536490
NuMusic::Voice *NuMusic::FindIdleVoice() {
  i32 index;
  for (index = 0; index < 2; index++) {
    if (voices[index].status == NUMUSIC_VOICE_IDLE)
      return &voices[index];
  }
  for (index = 0; index < 2; index++) {
    if (voices[index].status == NUMUSIC_VOICE_PAUSED)
      return &voices[index];
  }
  return NULL;
}

extern const char *NuMusicVoiceStatusText[8];

// FUNCTION: LEGOBATMAN 0x005364e0
void NuMusic::Voice::SetStatusFn(i32 new_status, i32 tag) {
  if (new_status != status) {
    PCMusicTrackNotFound(tag, stream_index, NuMusicVoiceStatusText[status],
                         NuMusicVoiceStatusText[new_status]);
    play_time = 0.0f;
    status = new_status;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536520
void NuMusic::Track::ManageEntryTime() {
  if (entry_count != 0) {
    entry_index = (entry_index + 1) % entry_count;
    start_offset = entry_times[entry_index];
  } else {
    start_offset = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536550
void NuMusic::Track::SetEntryTime(f32 time) { start_offset = time; }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536560
i32 NuMusic::ClassToIX(u32 class_mask) {
  for (i32 index = 0; index < 6; index++) {
    if (class_mask == (1u << index))
      return index;
  }
  return -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536590
NuMusic::Track *NuMusic::Album::GetTrack(u32 class_mask) {
  i32 index = ClassToIX(class_mask);
  if (index != -1)
    return tracks[index];
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005365d0
i32 NuMusic::Album::GetTracks(u32 class_mask, Track **out_tracks) {
  i32 count = 0;
  i32 index;
  for (index = 0; index < 6; index++) {
    if ((class_mask & (1u << index)) != 0) {
      out_tracks[index] = tracks[index];
      count++;
    } else {
      out_tracks[index] = NULL;
    }
  }
  return count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536660
void NuMusic::Album::Initialise() {
  i32 class_index;
  for (class_index = 0; class_index < 6; class_index++) {
    i32 track_index;
    tracks[class_index] = NULL;
    for (track_index = 0; track_index < tracks_count; track_index++) {
      if (tracks_source[track_index].clazz == (1u << class_index)) {
        tracks[class_index] = &tracks_source[track_index];
        break;
      }
    }
  }
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005366d0
const char *NuMusic::ClassToName(u32 class_mask) { return "UNKNOWN"; }

extern "C" int NuSoundUnk00535660(int which);

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005366e0
i32 NuMusic::StopAll(i32 mode) {
  Voice *voice;
  i32 voice_index;

  PCMusicTrackNotFound(mode);
  for (voice_index = 0, voice = voices; voice_index < 2;
       ++voice_index, ++voice) {
    if (voice->status != NUMUSIC_VOICE_IDLE_PENDING &&
        voice->status != NUMUSIC_VOICE_IDLE) {
      NuSoundUnk00535660(voice->stream_index * 2);
      voice->SetStatusFn(NUMUSIC_VOICE_IDLE, 0x398);
      voice->track_index = 0;
      memset(voice->tracks, 0, sizeof(voice->tracks));
      voice->fade_rate = 0.0f;
      voice->gain = 0.0f;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00536780
i32 NuMusic::StopTrack(u32 class_mask, i32 fade) {
  i32 changed = 0;
  Track *tracks[6];
  i32 track_index;
  Voice *voice;
  if (this == NULL)
    return 0;
  if (the_music_player == NULL)
    return 0;
  if (album == NULL)
    return 0;
  if (album->GetTracks(class_mask, tracks) != 0) {
    for (track_index = 0; track_index < 6; track_index++) {
      if (tracks[track_index] != NULL) {
        voice = FindVoiceByTrack(tracks[track_index]);
        if (voice != NULL) {
          if (voice->status == NUMUSIC_VOICE_PLAYPENDING ||
              voice->status == NUMUSIC_VOICE_PLAYING) {
            if ((fade & 1) != 0) {
              voice->flags_word |= 1;
              voice->fade_rate = -1.0f;
            } else {
              NuSoundUnk00535660(voice->stream_index * 2);
              voice->SetStatusFn(0, 0x3c9);
            }
            changed = 1;
          } else if (voice->status == NUMUSIC_VOICE_PAUSED_PENDING ||
                     voice->status == NUMUSIC_VOICE_PAUSED) {
            NuSoundUnk00535660(voice->stream_index * 2);
            voice->SetStatusFn(0, 0x3cf);
            changed = 1;
          }
        }
      }
    }
  }
  return changed;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536860
i32 NuMusic::PauseTrack(u32 class_mask) {
  i32 changed = 0;
  Track *tracks_to_pause[6];
  i32 track_index;
  Voice *voice;
  if (this == NULL)
    return 0;
  if (the_music_player == NULL)
    return 0;
  if (album == NULL)
    return 0;
  if (album->GetTracks(class_mask, tracks_to_pause) != 0) {
    for (track_index = 0; track_index < 6; track_index++) {
      if (tracks_to_pause[track_index] != NULL) {
        voice = FindVoiceByTrack(tracks_to_pause[track_index]);
        if (voice != NULL &&
            (voice->status == NUMUSIC_VOICE_PLAYPENDING ||
             voice->status == NUMUSIC_VOICE_PLAYING) &&
            (voice->flags_word & 2) == 0) {
          NuSound3PauseStereoStream(voice->stream_index * 2);
          voice->flags_word |= 2;
          changed = 1;
        }
      }
    }
  }
  return changed;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536900
i32 NuMusic::ResumeTrack(u32 class_mask) {
  i32 changed = 0;
  Track *tracks_to_resume[6];
  i32 track_index;
  Voice *voice;
  if (this == NULL)
    return 0;
  if (the_music_player == NULL)
    return 0;
  if (album == NULL)
    return 0;
  if (album->GetTracks(class_mask, tracks_to_resume) != 0) {
    for (track_index = 0; track_index < 6; track_index++) {
      if (tracks_to_resume[track_index] != NULL) {
        voice = FindVoiceByTrack(tracks_to_resume[track_index]);
        if (voice != NULL &&
            (voice->status == NUMUSIC_VOICE_PLAYPENDING ||
             voice->status == NUMUSIC_VOICE_PLAYING) &&
            (voice->flags_word & 2) != 0) {
          NuSound3ResumeStereoStream(voice->stream_index * 2);
          voice->flags_word &= ~2U;
          changed = 1;
        }
      }
    }
  }
  return changed;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005369a0
i32 NuMusic::SelectTrackByHandle(u32 class_mask, i32 handle) {
  if (this != NULL && the_music_player != NULL && album != NULL) {
    i32 class_index = ClassToIX(class_mask);
    if (class_index >= 0 && class_index < 6) {
      if (handle != -1) {
        i32 track_index = handle & 0x7ff;
        i32 handle_album_index = handle >> 11;
        if (handle_album_index == (album - albums)) {
          if (track_index >= 0 && track_index < album->tracks_count) {
            album->tracks[class_index] = &album->tracks_source[track_index];
            return 1;
          }
        } else if (handle_album_index == album_count) {
          if (track_index >= 0 && track_index < track_count) {
            album->tracks[class_index] = &tracks[track_index];
            return 1;
          }
        }
      } else {
        // clears the slot but still reports failure
        album->tracks[class_index] = NULL;
      }
    }
  }
  return 0;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536a80
i32 NuMusic::GetTrackHandle(u32 class_mask, const char *name) {
  i32 index;
  if (this == NULL)
    return -1;
  if (the_music_player == NULL)
    return -1;
  if (album != NULL) {
    if (name != NULL) {
      for (index = 0; index < album->tracks_count; index++) {
        if (album->tracks_source[index].clazz == class_mask &&
            album->tracks_source[index].ident != NULL &&
            NuStrICmp(album->tracks_source[index].ident, name) == 0)
          return ((album - albums) << 11) | index;
      }
      PCMusicTrackNotFound(name);
    } else {
      index = ClassToIX(class_mask);
      if (index == -1 || album->tracks[index] == NULL)
        return -1;
      return (album->tracks[index] - album->tracks_source) |
             ((album - albums) << 11);
    }
  }
  if (name != NULL) {
    for (i32 extra = 0; extra < track_count; extra++) {
      if (tracks[extra].clazz == class_mask && tracks[extra].ident != NULL &&
          NuStrICmp(tracks[extra].ident, name) == 0)
        return (album_count << 11) | extra;
    }
    PCMusicTrackNotFound(name);
  }
  return -1;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536bf0
i32 NuMusic::GetStatus(u32 class_mask, i32 *per_class_status) {
  i32 result;
  i32 voice_status;
  i32 voice_index;
  i32 index;
  Voice *voice;
  if (this == NULL)
    return 0;
  if (the_music_player == NULL)
    return 0;
  voice_status = 0;
  result = 0;
  if (per_class_status != NULL) {
    for (index = 0; index < 6; index++)
      per_class_status[index] = 0;
  }
  for (voice_index = 0, voice = voices; voice_index < 2;
       voice_index++, voice++) {
    if (voice->tracks[voice->track_index] != NULL &&
        (voice->tracks[voice->track_index]->clazz & class_mask) != 0) {
      switch (voice->status) {
      case NUMUSIC_VOICE_IDLE:
        voice_status = 0;
        break;
      case NUMUSIC_VOICE_IDLE_PENDING:
      case NUMUSIC_VOICE_PAUSED_PENDING:
      case NUMUSIC_VOICE_SEEKING_PENDING:
      case NUMUSIC_VOICE_SEEKING:
      case NUMUSIC_VOICE_PLAYPENDING:
        voice_status = 1;
        break;
      case NUMUSIC_VOICE_PAUSED:
        voice_status = 2;
        break;
      case NUMUSIC_VOICE_PLAYING:
        voice_status = 4;
        break;
      }
      result |= voice_status;
      index = ClassToIX(voice->tracks[voice->track_index]->clazz);
      if (per_class_status != NULL && index != -1)
        per_class_status[index] |= voice_status;
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00536cd0
void NuMusic::GlobalParseErrorFn(NUFPAR *parser) {
  Unk00536250(parser->word_buf, parser->line_num, parser->name);
}

// FUNCTION: LEGOBATMAN 0x00536cf0
void NuMusic::TrackParseErrorFn(NUFPAR *parser) {
  Unk00536250(parser->word_buf, parser->line_num, parser->name);
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536d10
void NuMusic::xIndex(NUFPAR *parser) {
  if (index_count >= 0x800)
    Unk00536250();
  indexes[index_count] = NuFParGetFloatRDP(parser);
  current_track->entry_count++;
  index_count++;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536d50
void NuMusic::xNoDuck(NUFPAR *parser) { current_track->flags |= 1; }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536d60
void NuMusic::xLooping(NUFPAR *parser) { current_track->flags |= 2; }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536d70
void NuMusic::xNonLooping(NUFPAR *parser) { current_track->flags &= ~2; }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536d80
char *NuMusic::RemovePath(char *path) {
  char *last = NULL;
  for (char *p = path; *p != '\0'; p++) {
    if (*p == '\\' || *p == '/')
      last = p;
  }
  if (last != NULL)
    return last + 1;
  return path;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536dc0
void NuMusic::xPath(NUFPAR *parser) {
  NuFParGetWord(parser);
  NuStrCpy(current_path, parser->word_buf);
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536df0
void NuMusic::xStrict(NUFPAR *parser) {
  strict = 1;
  NuFParSetInterpreterErrorHandler(GlobalParseErrorFn);
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536e10
char *NuMusic::FindString(const char *str) {
  for (char *p = string_pool_start; p < string_pool_end; p += NuStrLen(p) + 1) {
    if (NuStrICmp(p, str) == 0)
      return p;
  }
  return NULL;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536e60
char *NuMusic::AllocString(const char *str) {
  char *ptr = FindString(str);
  if (ptr == 0) {
    ptr = string_pool_end;
    string_pool_end += NuStrLen(str) + 1;
    NuStrCpy(ptr, str);
  }
  return ptr;
}

int NuStrNCpy(char *dst, const char *src, int n);

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536ea0
void NuMusic::SubstituteString(char *dst, char *src, char *find, char *subst) {
  char *hit;
  while ((hit = NuStrIStr(src, find)) != NULL) {
    NuStrNCpy(dst, src, hit - src + 1);
    dst += hit - src;
    NuStrCpy(dst, subst);
    src = hit + NuStrLen(find);
    dst += NuStrLen(subst);
  }
  NuStrCpy(dst, src);
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// TCS layout, from saga-pc nu2api/nusound/nusound.h
struct nusound_filename_info_s { // size 0x1c
  char *filename;                // 0x00
  i32 pitch;                     // 0x04
  i32 static_sample;             // 0x08
  i32 index;                     // 0x0c
  i32 stream_handle;             // 0x10
  i32 unknown_14;                // 0x14
  i32 unknown_18;                // 0x18
};

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536f20
i32 NuMusic::FindOrCreateSoundFile(nusound_filename_info_s *files, i32 *count,
                                   const char *name, i32 streaming, i32 pitch) {
  if (name == NULL)
    return -1;
  i32 index = 0;
  for (; index < *count; ++index) {
    if (NuStrICmp(files[index].filename, name) == 0)
      return index;
  }
  files[index].filename = (char *)name;
  files[index].pitch = pitch;
  files[index].static_sample = streaming == 0;
  files[index].index = index;
  files[index].stream_handle = 0;
  ++*count;
  return index;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00536fa0
void NuMusic::BuildSoundTable(VARIPTR *cursor, VARIPTR end) {
  i32 count;
  i32 i;
  fileinfo = (nusound_filename_info_s *)cursor->void_ptr;
  count = 0;
  for (i = 0; i < track_count; ++i) {
    // bit 1 of the track flags is read as a signed one-bit field (0 or -1)
    tracks[i].file_indexes[0] = FindOrCreateSoundFile(
        fileinfo, &count, tracks[i].filenames[0],
        (i32)(tracks[i].flags << 30) >> 31, tracks[i].pitch);
    tracks[i].file_indexes[1] = FindOrCreateSoundFile(
        fileinfo, &count, tracks[i].filenames[1],
        (i32)(tracks[i].flags << 30) >> 31, tracks[i].pitch);
  }
  fileinfo[count].filename = NULL;
  fileinfo[count].pitch = 0;
  fileinfo[count].static_sample = 0;
  fileinfo[count].index = -1;
  count++;
  cursor->void_ptr = &fileinfo[count];
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005372e0
i32 NuMusic::GetAlbumHandle(const char *name) {
  i32 i;
  if (this == NULL)
    return 0;
  if (the_music_player == NULL)
    return 0;
  for (i = 0; i < album_count; i++) {
    if (NuStrICmp(albums[i].name, name) == 0)
      return i + 0x12345678;
  }
  return 0;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00537340
i32 NuMusic::SetAlbum(i32 handle) {
  if (this != NULL && the_music_player != NULL && handle >= 0x12345678) {
    i32 index = handle - 0x12345678;
    if (index < album_count) {
      album = &albums[index];
      return 1;
    }
  }
  return 0;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00537380
i32 NuMusic::Initialise(const char *file, char *language_, VARIPTR *cursor,
                        VARIPTR end) {
  if (the_music_player != NULL)
    Unk00536250();
  language = language_;
  the_music_player = this;
  pitch_default = 0x1000;
  current_path[0] = 0;
  strict = 0;
  InitVoiceManager();
  InitData(file, cursor, end);
  master_volume = 1.0f;
  fader_current = 1.0f;
  fader_target = 1.0f;
  album = albums;
  fader_rate = 0.0f;
  duck_gain = 1.0f;
  duck_current = 1.0f;
  duck_rate = 0.5f;
  global_attenuation = 1.0f;
  return 1;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00537420
void NuMusic::SetMasterVolume(f32 volume) {
  if (this == NULL || the_music_player == NULL)
    return;
  master_volume = MAX(0.0f, MIN(1.0f, volume));
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005374b0
void NuMusic::SetFader(f32 target, f32 fade_seconds) {
  if (this == NULL || the_music_player == NULL)
    return;
  if (fade_seconds != 0.0f) {
    fader_rate = 1.0f / fade_seconds;
    fader_target = target;
    return;
  }
  fader_target = target;
  fader_current = target;
  fader_rate = 0.0f;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00537510
void NuMusic::SetClassVolume(u32 class_mask, f32 volume) {
  if (this == NULL || the_music_player == NULL)
    return;
  volume = MAX(0.0f, MIN(1.0f, volume));
  if ((class_mask & 0x01) != 0)
    class_volumes[0] = volume;
  if ((class_mask & 0x02) != 0)
    class_volumes[1] = volume;
  if ((class_mask & 0x04) != 0)
    class_volumes[2] = volume;
  if ((class_mask & 0x08) != 0)
    class_volumes[3] = volume;
  if ((class_mask & 0x10) != 0)
    class_volumes[4] = volume;
  if ((class_mask & 0x20) != 0)
    class_volumes[5] = volume;
}

typedef struct vufnt_s VUFNT;
extern VUFNT *system_qfont;
extern "C" void NuSound3GetStreamInfo(i32 stream_index, void *info);
void NuQFntPushPrintMode(u32 mode);
void NuQFntPushCoordinateSystem(i32 mode);
void NuQFntSet(VUFNT *font);
void NuQFntSetPointSize(VUFNT *font, f32 width, f32 height);
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format,
                   ...);
f32 NuQFntHeight(VUFNT *font);
void NuQFntPopPrintMode();

extern "C" {
// GLOBAL: LEGOBATMAN 0x0094eb94
const char *NuMusicVoiceStatusText[8] = {
    "IDLE_PENDING",    "IDLE",    "PAUSED_PENDING", "PAUSED",
    "SEEKING_PENDING", "SEEKING", "PLAYPENDING",    "PLAYING"};
// GLOBAL: LEGOBATMAN 0x0094ebb4
u32 NuMusicDebugColour = 0x80ffffff;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005375d0
void NuMusic::Debug(i32 unused, i32 y) {
  const char *class_names[] = {"INVALID", "QUIET",    "ACTION", "SIGNATURE",
                               "OVERLAY", "CUTSCENE", "NOMUSIC"};
  struct StreamPlaybackInfo { // size 0x10
    u32 unknown_0000[3];
    f32 playback_position; // 0x0c
  } stream_info;

  NuQFntPushPrintMode(2);
  NuQFntPushCoordinateSystem(1);
  NuQFntSet(system_qfont);
  NuQFntSetPointSize(system_qfont, 1.0f, 1.0f);
  NuQFntSetScale(system_qfont, 0.8f, 0.8f);
  NuQFntSetColour(system_qfont, NuMusicDebugColour);
  for (i32 i = 0; i < 2; i++) {
    NuSound3GetStreamInfo(voices[i].stream_index * 2, &stream_info);
    NuQFntPrintEx(system_qfont, 4800, y, 0x10, "VOICE:%d", i);
    y += (i32)NuQFntHeight(system_qfont);
    if (voices[i].tracks[voices[i].track_index] != NULL) {
      NuQFntPrintEx(
          system_qfont, 4800, y, 0x10, "TRACK:%s",
          voices[i]
              .tracks[voices[i].track_index]
              ->filenames[voices[i].track_sub[voices[i].track_index]]);
      y += (i32)NuQFntHeight(system_qfont);
      NuQFntPrintEx(
          system_qfont, 4800, y, 0x10, "CLASS:%s",
          class_names
              [ClassToIX(voices[i].tracks[voices[i].track_index]->clazz) + 1]);
    } else {
      NuQFntPrintEx(system_qfont, 4800, y, 0x10, "TRACK:NONE");
      y += (i32)NuQFntHeight(system_qfont);
      NuQFntPrintEx(system_qfont, 4800, y, 0x10, "CLASS:NONE");
    }
    y += (i32)NuQFntHeight(system_qfont);
    NuQFntPrintEx(system_qfont, 4800, y, 0x10, "STATUS:%s",
                  NuMusicVoiceStatusText[voices[i].status]);
    y += (i32)NuQFntHeight(system_qfont);
    NuQFntPrintEx(system_qfont, 4800, y, 0x10, "VOLUME:%f (%f)", voices[i].gain,
                  voices[i].last_volume);
    y += (i32)NuQFntHeight(system_qfont);
    NuQFntPrintEx(system_qfont, 4800, y, 0x10, "FADE:%f", voices[i].fade_rate);
    y += (i32)NuQFntHeight(system_qfont);
    NuQFntPrintEx(system_qfont, 4800, y, 0x10, "POS:%f",
                  stream_info.playback_position);
    y += (i32)NuQFntHeight(system_qfont);
  }
  NuQFntPopPrintMode();
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005378d0
void NuMusic::GetSoundFiles(nusound_filename_info_s **files, i32 *count) {
  if (this != NULL) {
    if (files != NULL)
      *files = fileinfo;
    if (count != NULL)
      *count = file_count;
  } else {
    if (files != NULL)
      *files = NULL;
    if (count != NULL)
      *count = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00537920
extern "C" f32 numusicGetDuckVolume() {
  f32 volume;
  if (the_music_player != NULL)
    volume = the_music_player->duck_current;
  else
    volume = 1.0f;
  return volume;
}

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct sfx_file_info_s { // size 0x1c
  const char *filename;          // 0x00
  i32 pitch;                     // 0x04
  i32 static_sample;             // 0x08
  i32 index;                     // 0x0c
  u32 unknown_10[3];             // 0x10
} SFX_FILE_INFO;

i32 NuSound3InitV(VARIPTR *, VARIPTR, i32, i32, ...);

extern int g_nuSoundInitialised;
extern "C" int _NuSoundInitPS(int *params);
extern float g_nuSoundListenerPos[3];
extern float g_nuSoundUnk009e7be4[12];
extern float g_nuSoundMaxFloat;

// STUB: LEGOBATMAN 0x00537950
int NuSoundInitV(int a, int b, int c, int key, ...) {
  int params[10];
  int *ap;
  if (g_nuSoundInitialised) {
    return 1;
  }
  params[0] = a;
  params[1] = b;
  params[2] = c;
  params[3] = 0;
  params[4] = 0x40;
  params[5] = 0;
  params[6] = 0x1fff;
  params[7] = 1;
  params[8] = 0;
  params[9] = 0;
  g_nuSoundListenerPos[0] = g_nuSoundMaxFloat;
  g_nuSoundListenerPos[1] = g_nuSoundMaxFloat;
  g_nuSoundListenerPos[2] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[0] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[1] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[2] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[3] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[4] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[5] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[6] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[7] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[8] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[9] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[10] = g_nuSoundMaxFloat;
  g_nuSoundUnk009e7be4[11] = g_nuSoundMaxFloat;
  ap = &key;
  while (key != 0) {
    switch (key) {
    case 1:
      params[3] = *++ap;
      break;
    case 2:
      params[4] = *++ap + 0x10;
      break;
    case 3:
      params[5] = *++ap;
      break;
    case 4:
      params[6] = *++ap;
      break;
    case 5:
      params[7] = *++ap;
      break;
    case 6:
      params[8] = *++ap;
      params[9] = *++ap;
      break;
    }
    key = *++ap;
  }
  return _NuSoundInitPS(params);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00537ac0
extern "C" i32 NuSound3InitTable(SFX_FILE_INFO *samples, i32 sample_count,
                                 i32 device_parameter) {
  VARIPTR end;
  end.void_ptr = NULL;
  return NuSound3InitV(NULL, end, device_parameter, 1, samples, 2, sample_count,
                       0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00537af0
extern "C" i32 NuSound3InitDefault(SFX_FILE_INFO *samples) {
  VARIPTR end;
  end.void_ptr = NULL;
  return NuSound3InitV(NULL, end, 3, 1, samples, 2, 400, 0);
}

f32 NuExp10(f32 x);

#include <stdarg.h>
extern int g_nuSoundInitialised;
struct UnkNuSoundRequest;
void NuSoundUnk00535780(UnkNuSoundRequest *req);

struct UnkStereoPacket {
  i32 option11;
  i32 reserved;
  i32 stream_index;
  i32 first_sample;
  i32 last_sample;
  i32 volume_left;
  i32 volume_right;
  i32 option9_mode;
  f32 start_offset;
};

// FUNCTION: LEGOBATMAN 0x00537b10
extern "C" i32 NuSoundPlayStereoV(i32 token, ...) {
  va_list arguments;
  UnkStereoPacket packet;
  if (g_nuSoundInitialised == 0) {
    return 0;
  }
  packet.stream_index = 0;
  packet.reserved = -1;
  packet.first_sample = packet.last_sample = -1;
  packet.volume_left = packet.volume_right = 0x3fff;
  packet.option9_mode = -1;
  packet.start_offset = 0.0f;
  va_start(arguments, token);
  while (token != 1) {
    switch (token) {
    case 0:
      break;
    case 2:
      packet.stream_index = va_arg(arguments, i32);
      break;
    case 3:
      packet.first_sample = va_arg(arguments, i32);
      packet.last_sample = packet.first_sample + 1;
      break;
    case 4:
      packet.first_sample = va_arg(arguments, i32);
      break;
    case 5:
      packet.last_sample = va_arg(arguments, i32);
      break;
    case 6:
      packet.volume_left = packet.volume_right = va_arg(arguments, i32);
      break;
    case 7:
      packet.volume_left = va_arg(arguments, i32);
      break;
    case 8:
      packet.volume_right = va_arg(arguments, i32);
      break;
    case 9:
      packet.option9_mode = va_arg(arguments, i32);
      break;
    case 10:
      packet.start_offset = (f32)va_arg(arguments, f64);
      break;
    case 11:
      packet.option11 = va_arg(arguments, i32);
      break;
    case 12:
      packet.option9_mode = 0;
      break;
    default:
      Unk00536250();
      break;
    }
    token = va_arg(arguments, i32);
  }
  PCMusicTrackNotFound(packet.stream_index, packet.option9_mode);
  if (packet.last_sample == -1) {
    packet.last_sample = packet.first_sample + 1;
  }
  va_end(arguments);
  NuSoundUnk00535780((UnkNuSoundRequest *)&packet);
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// Uncalled out of line: the attenuation parsers inline it.
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00537d00
f32 NuMusicDecibelsToGain(f32 decibels) {
  if (decibels <= -100.0)
    return 0.0f;
  if (decibels >= 0.0f)
    return 1.0f;
  return NuExp10((f32)(decibels / 20.0));
}

extern "C" int NuSoundUnk00535660(int which);

// FUNCTION: LEGOBATMAN 0x00537d50
i32 NuMusic::Voice::Load(Track *track, i32 subtrack) {
  if (track == tracks[track_index]) {
    return 0;
  }
  track_index = track->clazz == 8;
  NuSoundUnk00535660(stream_index * 2);
  tracks[track_index] = track;
  track_sub[track_index] = subtrack;
  flags_word &= ~2;
  if (status != NUMUSIC_VOICE_IDLE) {
    PCMusicTrackNotFound(0xea, stream_index, NuMusicVoiceStatusText[status],
                         NuMusicVoiceStatusText[NUMUSIC_VOICE_IDLE]);
    play_time = 0.0f;
    status = NUMUSIC_VOICE_IDLE;
  }
  return 1;
}

i32 FUN_00537b10(i32 tag, ...);

// FUNCTION: LEGOBATMAN 0x00537de0
i32 NuMusic::Voice::Unload() {
  if (tracks[track_index] != NULL && track_index != 0) {
    if (tracks[track_index]->clazz == 8) {
      track_index--;
      if (tracks[track_index] != NULL) {
        gain = 0.0f;
        NuSoundUnk00535660(stream_index * 2);
        i32 result = FUN_00537b10(
            2, stream_index, 3,
            tracks[track_index]->file_indexes[track_sub[track_index]], 9, 0, 6,
            0, 10, (f64)tracks[track_index]->start_offset, 1);
        last_volume = 0.0f;
        tracks[track_index]->ManageEntryTime();
        if (result != 0) {
          SetStatusFn(NUMUSIC_VOICE_SEEKING_PENDING, 0x10b);
          return 1;
        }
      } else {
        SetStatusFn(NUMUSIC_VOICE_IDLE_PENDING, 0x10f);
        tracks[track_index] = NULL;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00537eb0
i32 NuMusic::Voice::Cue() {
  if (tracks[track_index] == NULL) {
    return -4;
  }
  if (tracks[track_index]->file_indexes[track_sub[track_index]] == -1) {
    return -4;
  }
  if (status == NUMUSIC_VOICE_PLAYPENDING || status == NUMUSIC_VOICE_PLAYING ||
      status == NUMUSIC_VOICE_SEEKING_PENDING ||
      status == NUMUSIC_VOICE_SEEKING) {
    return -5;
  }
  i32 result =
      FUN_00537b10(2, stream_index, 3,
                   tracks[track_index]->file_indexes[track_sub[track_index]], 9,
                   0, 6, 0, 10, (f64)tracks[track_index]->start_offset, 1);
  last_volume = 0.0f;
  tracks[track_index]->ManageEntryTime();
  if (result != 0) {
    SetStatusFn(NUMUSIC_VOICE_SEEKING_PENDING, 0x136);
    return 1;
  }
  return -6;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005386c0
i32 NuMusic::SetTrackEntryTimeByClass(u32 class_mask, f32 time) {
  Album *selected_album;
  i32 index;
  if (this == NULL)
    return 0;
  if (the_music_player == NULL)
    return 0;
  selected_album = album;
  if (selected_album != NULL) {
    index = ClassToIX(class_mask);
    if (index != -1) {
      selected_album->tracks[index]->start_offset = MAX(0.0f, time);
      return 1;
    }
  }
  return 0;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00538730
i32 NuMusic::CueTrack(u32 class_mask) {
  Track *track;
  i32 selected_subtrack;
  Voice *voice;
  if (this == NULL)
    return -1;
  if (the_music_player == NULL)
    return -1;
  if (album == NULL)
    return -2;
  track = album->GetTrack(class_mask);
  if (track != NULL) {
    selected_subtrack = track_index;
    if (track->file_indexes[selected_subtrack] == -1)
      return -3;
    if (FindVoiceByTrack(track) != NULL)
      return 1;
    if (track->clazz == 8) {
      voice = FindVoiceByClass(8);
      if (voice != NULL) {
        if (voice->status == NUMUSIC_VOICE_PLAYPENDING ||
            voice->status == NUMUSIC_VOICE_PLAYING)
          return -5;
        if (voice->Load(track, selected_subtrack) != 0)
          return voice->Cue();
      }
    }
    voice = FindIdleVoice();
    if (voice == NULL || voice->Load(track, track_index) == 0)
      return -5;
    return voice->Cue();
  }
  return -3;
}

// STUB: LEGOBATMAN 0x00538810
i32 NuMusic::PlayTrackI(u32 class_mask, u32 prepare_only) {
  Track *track;
  Voice *voice;
  if (this == NULL)
    return -1;
  if (the_music_player == NULL)
    return -1;
  if (album == NULL)
    return -2;
  track = album->GetTrack(class_mask);
  if (track == NULL || track->file_indexes[track_index] == -1)
    return -3;
  u32 clazz = track->clazz;
  if (clazz != 0x10) {
    if (FindVoiceByClassAndStatus(0x10, NUMUSIC_VOICE_PLAYPENDING) != NULL ||
        FindVoiceByClassAndStatus(0x10, NUMUSIC_VOICE_PLAYING) != NULL)
      return CueTrack(class_mask);
  }
  voice = FindVoiceByTrack(track);
  if (voice != NULL)
    return voice->Play();
  if (clazz == 8) {
    voice = FindVoiceByClass(clazz);
    if (voice != NULL) {
      if (voice->status == NUMUSIC_VOICE_IDLE ||
          voice->status == NUMUSIC_VOICE_PAUSED) {
        if (voice->Load(track, track_index) != 0)
          return voice->Play();
      }
      return -5;
    }
  }
  if (track->clazz == 0x10)
    StopAll(0);
  voice = FindIdleVoice();
  if (voice == NULL || voice->Load(track, track_index) == 0)
    return -5;
  return voice->Play();
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00538930
i32 NuMusic::SelectTrack(u32 class_mask, const char *name) {
  if (this == NULL)
    return 0;
  if (the_music_player == NULL)
    return 0;
  return SelectTrackByHandle(class_mask, GetTrackHandle(class_mask, name));
}

// FUNCTION: LEGOBATMAN 0x00538970
void NuMusic::xsIndex(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xIndex(parser);
}

// FUNCTION: LEGOBATMAN 0x005389b0
void NuMusic::xsNoDuck(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xNoDuck(parser);
}

// FUNCTION: LEGOBATMAN 0x005389c0
void NuMusic::xsLooping(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xLooping(parser);
}

// FUNCTION: LEGOBATMAN 0x005389d0
void NuMusic::xsNonLooping(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xNonLooping(parser);
}

// FUNCTION: LEGOBATMAN 0x00538ea0
void NuMusic::xsPath(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xPath(parser);
}

// FUNCTION: LEGOBATMAN 0x00538ed0
void NuMusic::xsStrict(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xStrict(parser);
}

// FUNCTION: LEGOBATMAN 0x005390d0
void NuMusic::xsIdent(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xIdent(parser);
}

// FUNCTION: LEGOBATMAN 0x005390e0
void NuMusic::xsNoMusic(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xNoMusic(parser);
}

// FUNCTION: LEGOBATMAN 0x005390f0
void NuMusic::xsDuck(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xDuck(parser);
}

// FUNCTION: LEGOBATMAN 0x00539100
void NuMusic::xsAttenuation(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xAttenuation(parser);
}

// FUNCTION: LEGOBATMAN 0x00539110
void NuMusic::xsAlbum(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xAlbum(parser);
}

// FUNCTION: LEGOBATMAN 0x00539120
void NuMusic::xsAction(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xAction(parser);
}

// FUNCTION: LEGOBATMAN 0x00539140
void NuMusic::xsQuiet(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xQuiet(parser);
}

// FUNCTION: LEGOBATMAN 0x00539160
void NuMusic::xsOverlay(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xOverlay(parser);
}

// FUNCTION: LEGOBATMAN 0x00539180
void NuMusic::xsSignature(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xSignature(parser);
}

// FUNCTION: LEGOBATMAN 0x005391a0
void NuMusic::xsCutscene(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xCutscene(parser);
}

// FUNCTION: LEGOBATMAN 0x005391c0
void NuMusic::xsNoMusicC(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xNoMusicC(parser);
}

// FUNCTION: LEGOBATMAN 0x005391e0
void NuMusic::xsGlobalAttenuation(NUFPAR *parser, void *thisptr) {
  ((NuMusic *)thisptr)->xGlobalAttenuation(parser);
}

// FUNCTION: LEGOBATMAN 0x005389e0
void NuMusic::xIdent(NUFPAR *parser) {
  NuFParGetWord(parser);
  current_track->ident = AllocString(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00538a40
void NuMusic::xNoMusic(NUFPAR *parser) {
  NuFParGetWord(parser);
  char buf[256];
  SubstituteString(buf, parser->word_buf, "$lang", language);
  current_track->filenames[1] = AllocString(buf);
}

// FUNCTION: LEGOBATMAN 0x00538af0
void NuMusic::xDuck(NUFPAR *parser) {
  current_track->duck_volume = NuFParGetFloatRDP(parser);
  if (current_track->duck_volume < 0.0f)
    current_track->duck_volume =
        NuMusicDecibelsToGain(current_track->duck_volume);
  current_track->duck_fade = NuFParGetFloatRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00538be0
void NuMusic::xAttenuation(NUFPAR *parser) {
  current_track->attenuation = NuFParGetFloatRDP(parser);
  if (current_track->attenuation < 0.0f)
    current_track->attenuation =
        NuMusicDecibelsToGain(current_track->attenuation);
}

// track keyword table
extern u8 track_jmp_tab[];

// FUNCTION: LEGOBATMAN 0x00538c90
void NuMusic::ParseTrack(i32 track_class, NUFPAR *parser) {
  NUFPCOMFN prev_handler = NULL;
  if (track_count >= 0x800)
    Unk00536250();
  current_track = &tracks[track_count++];
  if (current_album != NULL)
    current_album->tracks_count++;
  memset(current_track, 0, sizeof(Track));
  current_track->entry_times = indexes + index_count;
  current_track->clazz = track_class;
  current_track->pitch = pitch_default;
  current_track->duck_volume = 1.0f;
  current_track->duck_fade = 1.0f;
  current_track->attenuation = 1.0f;
  if (track_class == 4 || track_class == 8 || track_class == 0x10)
    current_track->flags &= ~2;
  else
    current_track->flags |= 2;
  char path[256];
  char buf[256];
  NuFParGetWord(parser);
  NuStrCpy(buf, current_path);
  NuStrCat(buf, parser->word_buf);
  SubstituteString(path, buf, "$lang", language);
  current_track->filenames[0] = AllocString(path);
  current_track->ident = RemovePath(current_track->filenames[0]);
  if (strict)
    prev_handler = NuFParSetInterpreterErrorHandler(TrackParseErrorFn);
  NuFParPushComCTX(parser, track_jmp_tab);
  while (*parser->word_buf != '\0' && *parser->word_buf != ';') {
    NuFParGetWord(parser);
    NuFParInterpretWordCTX(parser, this);
  }
  NuFParPopCom(parser);
  if (strict)
    NuFParSetInterpreterErrorHandler(prev_handler);
}

// FUNCTION: LEGOBATMAN 0x00538ff0
void NuMusic::xGlobalAttenuation(NUFPAR *parser) {
  global_attenuation = NuFParGetFloatRDP(parser);
  if (global_attenuation < 0.0f)
    global_attenuation = NuMusicDecibelsToGain(global_attenuation);
}

// FUNCTION: LEGOBATMAN 0x00538ef0
void NuMusic::xAlbum(NUFPAR *parser) {
  if (album_count > 0x200)
    Unk00536250();
  current_album = &albums[album_count++];
  current_album->tracks_source = &tracks[track_count];
  current_album->tracks_count = 0;
  NuFParGetWord(parser);
  current_album->name = AllocString(parser->word_buf);
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00538f90
void NuMusic::xAction(NUFPAR *parser) { ParseTrack(2, parser); }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00538fa0
void NuMusic::xQuiet(NUFPAR *parser) { ParseTrack(1, parser); }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00538fb0
void NuMusic::xOverlay(NUFPAR *parser) { ParseTrack(8, parser); }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00538fc0
void NuMusic::xSignature(NUFPAR *parser) { ParseTrack(4, parser); }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00538fd0
void NuMusic::xCutscene(NUFPAR *parser) { ParseTrack(0x10, parser); }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00538fe0
void NuMusic::xNoMusicC(NUFPAR *parser) { ParseTrack(0x20, parser); }

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x00539080
i32 NuMusic::SetAlbum(const char *name) {
  i32 handle;
  if (this == NULL)
    return 0;
  if (the_music_player == NULL)
    return 0;
  handle = GetAlbumHandle(name);
  if (handle != 0)
    SetAlbum(handle);
  return handle;
}

// saga-pc calls PlayTrack(class_mask, 0), a wrapper that inlines to this.
// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOBATMAN 0x005391f0
i32 NuMusic::PlayTrack(u32 class_mask) { return PlayTrackI(class_mask, 0); }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_numusic_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// FUNCTION: LEGOBATMAN 0x00539210
void Unk_00539210(void) {}
