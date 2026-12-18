#pragma once
// NuMusic, the music player (music_man): the one definition. Grown toward
// saga-pc's TCS layout (nu2api/numusic/numusic.h, size 0x1e4); a field is
// named only where matched Batman code confirms its offset. Types and member
// declarations only: an inline body here changes codegen in every TU that
// sees it (brain/vc8/inlining-and-tu.md).

#include "../nucore/common.h"

struct nufpar_s;
struct nusound_filename_info_s;

struct NuMusic {
  struct Track {
    char *filenames[2];  // 0x00, [1] from NOMUSIC
    char *ident;         // 0x08
    i32 file_indexes[2]; // 0x0c
    u32 clazz;           // 0x14
    f32 *entry_times;    // 0x18
    i32 entry_count;     // 0x1c
    i32 entry_index;     // 0x20
    f32 start_offset;    // 0x24
    i32 pitch;           // 0x28
    f32 duck_volume;     // 0x2c
    f32 duck_fade;       // 0x30
    f32 attenuation;     // 0x34
    u32 flags;           // 0x38, 1 = no duck, 2 = looping

    void ManageEntryTime();
    void SetEntryTime(f32 time);
  };

  struct Voice {      // size 0x34
    i32 stream_index; // 0x00
    Track *tracks[2]; // 0x04
    i32 track_sub[2]; // 0x0c
    i32 track_index;  // 0x14
    i32 status;       // 0x18
    f32 gain;         // 0x1c
    u8 pad20[4];      // 0x20, TCS volume: only Process (unported) uses it
    f32 last_volume;  // 0x24
    f32 fade_rate;    // 0x28
    f32 play_time;    // 0x2c
    u32 flags_word;   // 0x30, 1 = stop at fade-out, 2 = paused

    void SetStatusFn(i32 new_status, i32 tag);
    i32 Load(Track *track, i32 subtrack);
    i32 Cue();
    i32 Play();
    i32 Unload();
  };

  struct Album {          // size 0x24
    char *name;           // 0x00
    Track *tracks_source; // 0x04
    i32 tracks_count;     // 0x08
    Track *tracks[6];     // 0x0c, by class index

    Track *GetTrack(u32 class_mask);
    i32 GetTracks(u32 class_mask, Track **out_tracks);
    void Initialise();
  };

  Album *albums;                            // 0x000
  i32 album_count;                          // 0x004
  Track *tracks;                            // 0x008
  i32 track_count;                          // 0x00c
  f32 *indexes;                             // 0x010
  i32 index_count;                          // 0x014
  i32 pitch_default;                        // 0x018
  Album *current_album;                     // 0x01c
  Track *current_track;                     // 0x020
  char current_path[0x100];                 // 0x024
  u8 strict;                                // 0x124
  u8 pad125[3];                             // 0x125
  char *string_pool_start;                  // 0x128
  char *string_pool_end;                    // 0x12c
  Voice voices[2];                          // 0x130
  f32 master_volume;                        // 0x198
  f32 fader_current;                        // 0x19c
  f32 fader_target;                         // 0x1a0
  f32 fader_rate;                           // 0x1a4
  f32 duck_gain;                            // 0x1a8
  f32 duck_current;                         // 0x1ac
  f32 duck_rate;                            // 0x1b0
  f32 class_volumes[6];                     // 0x1b4
  f32 global_attenuation;                   // 0x1cc
  i32 track_index;                          // 0x1d0, picks Track::filenames[]
  char *language;                           // 0x1d4
  Album *album;                             // 0x1d8
  struct nusound_filename_info_s *fileinfo; // 0x1dc
  i32 file_count;                           // 0x1e0

  NuMusic();
  ~NuMusic();

  void InitVoiceManager();
  char *RemovePath(char *path);
  char *FindString(const char *str);
  char *AllocString(const char *str);
  void SubstituteString(char *dst, char *src, char *find, char *subst);
  i32 FindOrCreateSoundFile(struct nusound_filename_info_s *files, i32 *count,
                            const char *name, i32 streaming, i32 pitch);
  void BuildSoundTable(VARIPTR *cursor, VARIPTR end);
  void InitData(const char *file, VARIPTR *cursor, VARIPTR end);
  i32 Initialise(const char *file, char *language, VARIPTR *cursor,
                 VARIPTR end);

  static void GlobalParseErrorFn(struct nufpar_s *parser);
  static void TrackParseErrorFn(struct nufpar_s *parser);
  void ParseTrack(i32 track_class, struct nufpar_s *parser);

  void xIndex(struct nufpar_s *parser);
  void xNoDuck(struct nufpar_s *parser);
  void xLooping(struct nufpar_s *parser);
  void xNonLooping(struct nufpar_s *parser);
  void xPath(struct nufpar_s *parser);
  void xStrict(struct nufpar_s *parser);
  void xIdent(struct nufpar_s *parser);
  void xNoMusic(struct nufpar_s *parser);
  void xDuck(struct nufpar_s *parser);
  void xAttenuation(struct nufpar_s *parser);
  void xAlbum(struct nufpar_s *parser);
  void xAction(struct nufpar_s *parser);
  void xQuiet(struct nufpar_s *parser);
  void xOverlay(struct nufpar_s *parser);
  void xSignature(struct nufpar_s *parser);
  void xCutscene(struct nufpar_s *parser);
  void xNoMusicC(struct nufpar_s *parser);
  void xGlobalAttenuation(struct nufpar_s *parser);

  static void xsIndex(struct nufpar_s *parser, void *thisptr);
  static void xsNoDuck(struct nufpar_s *parser, void *thisptr);
  static void xsLooping(struct nufpar_s *parser, void *thisptr);
  static void xsNonLooping(struct nufpar_s *parser, void *thisptr);
  static void xsPath(struct nufpar_s *parser, void *thisptr);
  static void xsStrict(struct nufpar_s *parser, void *thisptr);
  static void xsIdent(struct nufpar_s *parser, void *thisptr);
  static void xsNoMusic(struct nufpar_s *parser, void *thisptr);
  static void xsDuck(struct nufpar_s *parser, void *thisptr);
  static void xsAttenuation(struct nufpar_s *parser, void *thisptr);
  static void xsAlbum(struct nufpar_s *parser, void *thisptr);
  static void xsAction(struct nufpar_s *parser, void *thisptr);
  static void xsQuiet(struct nufpar_s *parser, void *thisptr);
  static void xsOverlay(struct nufpar_s *parser, void *thisptr);
  static void xsSignature(struct nufpar_s *parser, void *thisptr);
  static void xsCutscene(struct nufpar_s *parser, void *thisptr);
  static void xsNoMusicC(struct nufpar_s *parser, void *thisptr);
  static void xsGlobalAttenuation(struct nufpar_s *parser, void *thisptr);

  void SetFader(f32 target, f32 fade_seconds);
  void SetMasterVolume(f32 volume);
  i32 GetAlbumHandle(const char *name);
  i32 SetAlbum(i32 handle);
  i32 SetAlbum(const char *name);
  static i32 ClassToIX(u32 class_mask);
  const char *ClassToName(u32 class_mask);
  void SetClassVolume(u32 class_mask, f32 volume);
  void Debug(i32 unused, i32 y);
  void GetSoundFiles(struct nusound_filename_info_s **files, i32 *count);
  i32 PauseTrack(u32 class_mask);
  i32 ResumeTrack(u32 class_mask);
  i32 SelectTrackByHandle(u32 class_mask, i32 handle);
  i32 GetTrackHandle(u32 class_mask, const char *name);
  i32 GetStatus(u32 class_mask, i32 *per_class_status);
  i32 SelectTrack(u32 class_mask, const char *name);
  Voice *FindVoiceByTrack(Track *track);
  Voice *FindVoiceByClass(u32 class_mask);
  Voice *FindVoiceByClassAndStatus(u32 class_mask, u32 status);
  Voice *FindIdleVoice();
  i32 StopAll(i32 mode);
  i32 StopTrack(u32 class_mask, i32 fade);
  i32 SetTrackEntryTimeByClass(u32 class_mask, f32 time);
  i32 PlayTrack(u32 class_mask);
  i32 PlayTrack(u32 class_mask, u32 prepare_only);
  i32 PlayTrackI(u32 class_mask, u32 prepare_only);
  i32 CueTrack(u32 class_mask);
  void Process(f32 delta);
  f32 GetDuck();
  static NuMusic *GetPlayer();
  void NoMusic(i32 no_music);
};

// GLOBAL: LEGOBATMAN 0x00a95dc0
extern NuMusic music_man;
