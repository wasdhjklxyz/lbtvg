// gameapi/, file unknown: cut scene script keyword parsers
// (0x00618d00..0x0061a040), reached through the CS_ keyword table.

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "area_unk.h"
#include "gameapi_types.h"

#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00618710
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00618730
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s NUFPAR;

i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

struct CUTSCENEPLAYEROBJ_s {
  nuhspecial_s special; // 0x00
  u8 flags;             // 0x0c: 1 show, 2 hide, 4 anim end
  u8 padd[3];
};

struct instnugcutscene_s {
  u8 pad0[0x88];
  u32 flags88; // 0x88: 2 playing, 8 loop
  u8 pad8c[0x90 - 0x8c];
  f32 current_frame; // 0x90
  u8 pad94[0x98 - 0x94];
  f32 rate; // 0x98
};

struct CUTINFO_s {
  void *scene;                        // 0x00
  struct instnugcutscene_s *instance; // 0x04
  char name[0x40];                    // 0x08
  CUTSCENEPLAYEROBJ_s *state_entries; // 0x48
  u8 state_count;                     // 0x4c
  u8 unknown_4d;
  u8 pad4e;
  u8 end_flags; // 0x4f
  u32 flags;    // 0x50
  u8 pad54[0x58 - 0x54];
  f32 previous_frame;    // 0x58
  f32 current_frame;     // 0x5c
  f32 frames_per_second; // 0x60
  f32 burnout_threshold; // 0x64
  f32 burnout_intensity; // 0x68
  f32 burnout_flare;     // 0x6c
  f32 near_clip;         // 0x70
  struct {
    i16 id;   // 0x00
    u8 flags; // 0x02
    u8 pad3;
    f32 frame;           // 0x04
    f32 x, y, z;         // 0x08
  } sfx[6];              // 0x74
  u16 far_clip;          // 0xec
  u16 map_overlay_count; // 0xee
  struct CUTSCENEMAPOVERLAY_s {
    f32 start_time;         // 0x00
    f32 end_time;           // 0x04
    i32 start_location;     // 0x08
    i32 end_location;       // 0x0c
    f32 fade_time;          // 0x10
    f32 max_alpha;          // 0x14
  } *map_overlays;          // 0xf0
  i16 goto_level;           // 0xf4
  i16 skip_level;           // 0xf6
  i16 suit_character;       // 0xf8
  u8 linked_audio;          // 0xfa
  u8 blob_shadow_alpha;     // 0xfb
  u8 blob_shadow_fadenear;  // 0xfc
  u8 blob_shadow_fadefar;   // 0xfd
  u8 reflect_range;         // 0xfe
  i8 render_group;          // 0xff
  char door_name[0x10];     // 0x100
  char next_cutscene[0x40]; // 0x110
  struct CUTINFO_texanim_s {
    f32 frame;             // 0x00
    i32 index;             // 0x04
  } texture_animations[4]; // 0x150
  struct {
    f32 time, r, g, b;
  } fades[2];          // 0x170
  u8 fade_type[2];     // 0x190
  u16 subtitle_count;  // 0x192
  void *subtitle_data; // 0x194
  i32 music_handle;    // 0x198
  f32 stop_debris;     // 0x19c
  f32 unknown_1a0;     // 0x1a0, cleared on start, read by CS_fade_factor
  f32 fade_up_time;    // 0x1a4
  f32 fade_down_time;  // 0x1a8
};

// GLOBAL: LEGOBATMAN 0x00acb77c
static CUTINFO_s *CS_CutInfo;

struct nufpar_s {
  unsigned char pad0[0x910];
  char *word_buf; // 0x910
};

i32 NuFParGetWord(NUFPAR *parser);
f32 NuAToF(char *string);

// GLOBAL: LEGOBATMAN 0x00acb75c
static i32 g_unk00acb75c;

// GLOBAL: LEGOBATMAN 0x0096397c
extern f32 g_unk0096397c;

extern void *g_unk00acb71c;
extern f32 g_unk00963988;
extern double g_unk00851460;
// FUNCTION: LEGOBATMAN 0x00618760
f32 CS_fade_factor(f32 a) {
  if (a <= 0.0f) {
    return 0.0f;
  }
  if (g_unk00851124 > a) {
    return *(f32 *)((char *)g_unk00acb71c + 0x1a0) / g_unk00851460;
  }
  f32 t = (f32)(g_unk00963988 - g_unk00851460);
  if (t < a) {
    return (f32)(1.0 - (a - t) / g_unk00851460);
  }
  return 1.0f;
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, u32 alpha);
void FUN_004024dc(char *buf);
i32 FUN_0073c990(f32 v);
extern i32 g_unk00acb7f0;
extern f32 g_unk0096398c;
extern f32 g_unk00963990;
extern u32 g_unk00963994;
extern f32 g_unk00963998;
extern const f32 g_unk008510a4;
extern const f32 g_unk00858ae4;

// STUB: LEGOBATMAN 0x006187e0
void CS_DrawSubtitle(void) {
  char buf[0x40];
  if (g_unk00acb71c != 0 && *(f32 *)((char *)g_unk00acb71c + 0x1a0) > 0.0f &&
      g_unk00acb7f0 != 0) {
    FUN_004024dc(buf);
    SmartTextEx(
        buf, g_unk0096398c, g_unk00963990, 1.0f, g_unk008510a4, g_unk008510a4,
        g_unk008510a4, g_unk00963994, 255, 255, 255, g_unk00858ae4, 1, 0, 0,
        FUN_0073c990(
            (f32)(g_unk00963998 * 128.0 *
                  CS_fade_factor(*(f32 *)((char *)g_unk00acb71c + 0x1a0)))));
  }
}

struct CutNameEntry_unk {
  char *directory;
  const char *name;
  i16 id;
  i16 pad2;
};
extern CutNameEntry_unk *g_unk00acb7f4;
extern i32 g_unk00acb7f8;
struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void Unk_00618700(char *, char *, char *);
void NuMemCpy(void *dst, const void *src, u32 n);

// FUNCTION: LEGOBATMAN 0x006188c0
void CutScenes_ConfigureList(char *filename, VARIPTR *buffer, VARIPTR end) {
  CutNameEntry_unk entries[1000];
  char file[128];
  char path[128];
  NUFPAR *fp;
  char *cursor;
  u32 size;
  i32 duplicate;
  i32 level;
  i32 i;
  i32 done;
  g_unk00acb7f4 = 0;
  g_unk00acb7f8 = 0;
  fp = NuFParCreate(filename);
  if (fp == 0) {
    return;
  }
  buffer->addr = (buffer->addr + 3) & ~3U;
  cursor = buffer->char_ptr;
  while (g_unk00acb7f8 < 1000 && NuFParGetLine(fp) != 0) {
    if (NuFParGetWord(fp) == 0 ||
        NuStrICmp(fp->word_buf, "cutscene_start") != 0) {
      continue;
    }
    path[0] = '\0';
    file[0] = '\0';
    entries[g_unk00acb7f8].id = -1;
    done = 0;
    while (done == 0 && NuFParGetLine(fp) != 0 && NuFParGetWord(fp) != 0) {
      if (NuStrICmp(fp->word_buf, "cutscene_end") == 0) {
        done = 1;
        if (path[0] == '\0' || file[0] == '\0' ||
            entries[g_unk00acb7f8].id == -1) {
          continue;
        }
        duplicate = 0;
        i = 0;
        while (i < g_unk00acb7f8 && duplicate == 0) {
          if (NuStrICmp(path, entries[i].directory) == 0 &&
              NuStrICmp(file, entries[i].name) == 0 &&
              entries[g_unk00acb7f8].id == entries[i].id) {
            duplicate = 1;
          } else {
            ++i;
          }
        }
        if (duplicate != 0) {
          Unk_00618700(path, file,
                       (char *)LDataList + entries[g_unk00acb7f8].id * 0x150 +
                           0x40);
        } else {
          entries[g_unk00acb7f8].directory = cursor;
          NuStrCpy(cursor, path);
          cursor += NuStrLen(path);
          *cursor++ = '\0';
          entries[g_unk00acb7f8].name = cursor;
          NuStrCpy(cursor, file);
          cursor += NuStrLen(file);
          *cursor++ = '\0';
          ++g_unk00acb7f8;
        }
      } else if (NuStrICmp(fp->word_buf, "dir") == 0 ||
                 NuStrICmp(fp->word_buf, "path") == 0) {
        if (NuFParGetWord(fp) != 0 && NuStrLen(fp->word_buf) < 0x80) {
          NuStrCpy(path, fp->word_buf);
        }
      } else if (NuStrICmp(fp->word_buf, "file") == 0 ||
                 NuStrICmp(fp->word_buf, "filename") == 0) {
        if (NuFParGetWord(fp) != 0 && NuStrLen(fp->word_buf) < 0x40) {
          NuStrCpy(file, fp->word_buf);
        }
      } else if (NuStrICmp(fp->word_buf, "level") == 0 ||
                 NuStrICmp(fp->word_buf, "in_level") == 0) {
        if (NuFParGetWord(fp) != 0) {
          Level_FindByName(fp->word_buf, &level);
          entries[g_unk00acb7f8].id = (i16)level;
        }
      }
    }
  }
  NuFParDestroy(fp);
  if (g_unk00acb7f8 > 0) {
    buffer->addr = ((u32)cursor + 3) & ~3U;
    g_unk00acb7f4 = (CutNameEntry_unk *)buffer->void_ptr;
    size = g_unk00acb7f8 * sizeof(CutNameEntry_unk);
    NuMemCpy(g_unk00acb7f4, entries, size);
    buffer->addr += size;
  }
}

// FUNCTION: LEGOBATMAN 0x00618d00
void CS_fpsec(NUFPAR *parser) {
  CS_CutInfo->frames_per_second = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00618f10
void CS_in_game(NUFPAR *parser) {
  CS_CutInfo->flags = (CS_CutInfo->flags & ~3) | 0x800;
}

// FUNCTION: LEGOBATMAN 0x00618f30
void CS_blobshadow_alpha(NUFPAR *parser) {
  i32 alpha = NuFParGetInt(parser);
  if (alpha > 0xfe)
    alpha = 0xfe;
  else if (alpha < 0)
    alpha = 0;
  CS_CutInfo->blob_shadow_alpha = alpha;
}

// FUNCTION: LEGOBATMAN 0x00618f70
void CS_blobshadow_fadenear(NUFPAR *parser) {
  CS_CutInfo->blob_shadow_fadenear = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00618f90
void CS_blobshadow_fadefar(NUFPAR *parser) {
  CS_CutInfo->blob_shadow_fadefar = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00618fb0
void CS_reflect_range(NUFPAR *parser) {
  CS_CutInfo->reflect_range = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00618fd0
void CS_render_group(NUFPAR *parser) {
  CS_CutInfo->render_group = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00618ff0
void CS_deb_page(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "level") == 0)
      CS_CutInfo->flags |= 8;
    else
      CS_CutInfo->flags &= ~8;
  }
}

// FUNCTION: LEGOBATMAN 0x00619060
void CS_fade_up_at_start(NUFPAR *parser) {
  CS_CutInfo->fade_up_time = g_unk0096397c;
  if (NuFParGetWord(parser) != 0)
    CS_CutInfo->fade_up_time = NuAToF(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x006190a0
void CS_fade_down_at_end(NUFPAR *parser) {
  CS_CutInfo->fade_down_time = g_unk0096397c;
  if (NuFParGetWord(parser) != 0)
    CS_CutInfo->fade_down_time = NuAToF(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00619030
void CS_stop_debris(NUFPAR *parser) {
  CS_CutInfo->stop_debris = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00619150
void CS_burnout_threshold(NUFPAR *parser) {
  CS_CutInfo->burnout_threshold = NuFParGetFloat(parser);
  CS_CutInfo->flags |= 0x80;
}

// FUNCTION: LEGOBATMAN 0x00619170
void CS_burnout_intensity(NUFPAR *parser) {
  CS_CutInfo->burnout_intensity = NuFParGetFloat(parser);
  CS_CutInfo->flags |= 0x80;
}

// FUNCTION: LEGOBATMAN 0x00619190
void CS_burnout_flare(NUFPAR *parser) {
  CS_CutInfo->burnout_flare = NuFParGetFloat(parser);
  CS_CutInfo->flags |= 0x80;
}

// FUNCTION: LEGOBATMAN 0x00618d20
void CS_no_fog(NUFPAR *parser) { CS_CutInfo->flags |= 4; }

// FUNCTION: LEGOBATMAN 0x00618d30
void CS_draw_world(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0)
      CS_CutInfo->flags |= 2;
    else if (NuStrICmp(parser->word_buf, "off") == 0)
      CS_CutInfo->flags &= ~2;
  }
}

// FUNCTION: LEGOBATMAN 0x00618d90
void CS_draw_gizmo_sys(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0)
      CS_CutInfo->flags |= 0x8000;
    else if (NuStrICmp(parser->word_buf, "off") == 0)
      CS_CutInfo->flags &= ~0x8000;
  }
}

// FUNCTION: LEGOBATMAN 0x00618df0
void CS_update_gizmo_flow(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0)
      CS_CutInfo->flags |= 0x20000;
    else if (NuStrICmp(parser->word_buf, "off") == 0)
      CS_CutInfo->flags &= ~0x20000;
  }
}

// FUNCTION: LEGOBATMAN 0x00618e50
void CS_always_load(NUFPAR *parser) { CS_CutInfo->flags |= 0x10000; }

// FUNCTION: LEGOBATMAN 0x00618e60
void CS_unskippable(NUFPAR *parser) { CS_CutInfo->flags |= 0x40000; }

// FUNCTION: LEGOBATMAN 0x00619050
void CS_snap_out(NUFPAR *parser) { CS_CutInfo->flags |= 0x10; }

// FUNCTION: LEGOBATMAN 0x006190e0
void CS_cam_only(NUFPAR *parser) { CS_CutInfo->flags |= 0x20; }

// FUNCTION: LEGOBATMAN 0x006190f0
void CS_wipe_out(NUFPAR *parser) { CS_CutInfo->flags |= 0x100; }

// FUNCTION: LEGOBATMAN 0x00619100
void CS_new_mode(NUFPAR *parser) { CS_CutInfo->flags |= 0x400; }

// FUNCTION: LEGOBATMAN 0x00619110
void CS_replace_players(NUFPAR *parser) { CS_CutInfo->flags |= 0x40; }

// FUNCTION: LEGOBATMAN 0x00619120
void CS_looping(NUFPAR *parser) { CS_CutInfo->flags |= 0x200; }

// FUNCTION: LEGOBATMAN 0x00619130
void CS_start_cam(NUFPAR *parser) { CS_CutInfo->flags |= 0x2000; }

// FUNCTION: LEGOBATMAN 0x00619140
void CS_super_widescreen(NUFPAR *parser) { CS_CutInfo->flags |= 0x4000; }

// FUNCTION: LEGOBATMAN 0x006191b0
void CS_go_through_door(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x10)
    NuStrCpy(CS_CutInfo->door_name, parser->word_buf);
}

extern NuMusic music_man;

// FUNCTION: LEGOBATMAN 0x00619200
void CS_sfx(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    CS_CutInfo->music_handle = music_man.GetTrackHandle(0x10, parser->word_buf);
}

i32 GetSfxId(const char *name);

// FUNCTION: LEGOBATMAN 0x00619240
void CS_play_sfx(NUFPAR *fp) {
  if (NuFParGetWord(fp) == 0)
    return;
  i32 sfx_id = GetSfxId(fp->word_buf);
  if (sfx_id == -1)
    return;
  i32 slot;
  for (slot = 0; slot < 6 && CS_CutInfo->sfx[slot].id != -1; ++slot) {
  }
  if (slot >= 6)
    return;
  CS_CutInfo->sfx[slot].id = sfx_id;
  CS_CutInfo->sfx[slot].flags &= ~1;
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "frame") == 0) {
      CS_CutInfo->sfx[slot].frame = NuFParGetFloat(fp);
      if (CS_CutInfo->sfx[slot].frame < 1.0f)
        CS_CutInfo->sfx[slot].frame = 1.0f;
    } else if (NuStrICmp(fp->word_buf, "pos") == 0) {
      if (NuFParGetFloat(fp) == 0.0f)
        continue;
      CS_CutInfo->sfx[slot].x = NuAToF(fp->word_buf);
      if (NuFParGetFloat(fp) == 0.0f)
        continue;
      CS_CutInfo->sfx[slot].y = NuAToF(fp->word_buf);
      if (NuFParGetFloat(fp) == 0.0f)
        continue;
      CS_CutInfo->sfx[slot].z = NuAToF(fp->word_buf);
      CS_CutInfo->sfx[slot].flags |= 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006194f0
void CS_next_cut_scene(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x40 &&
      NuStrICmp(parser->word_buf, CS_CutInfo->next_cutscene) != 0) {
    NuStrCpy(CS_CutInfo->next_cutscene, parser->word_buf);
    CS_CutInfo->linked_audio = 1;
  }
}

i32 CharIDFromName(char *name);

// FUNCTION: LEGOBATMAN 0x00618e70
void CS_replace_suits(NUFPAR *parser) {
  CS_CutInfo->flags |= 0x80000;
  while (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "no_offsets") == 0) {
      CS_CutInfo->flags |= 0x100000;
    } else if (NuStrICmp(parser->word_buf, "only") == 0) {
      if (NuFParGetWord(parser) != 0)
        CS_CutInfo->suit_character = CharIDFromName(parser->word_buf);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00619570
void CS_level_intro(NUFPAR *parser) { CS_CutInfo->flags |= 0x1000; }

// FUNCTION: LEGOBATMAN 0x00619580
void CS_nearclip(NUFPAR *parser) {
  CS_CutInfo->near_clip = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006195a0
void CS_farclip(NUFPAR *parser) {
  CS_CutInfo->far_clip = (u16)NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x006195c0
void CS_hold_audio(NUFPAR *parser) { CS_CutInfo->linked_audio = 1; }

// FUNCTION: LEGOBATMAN 0x0061a020
void CS_playonce(NUFPAR *parser) { CS_CutInfo->end_flags |= 1; }

// FUNCTION: LEGOBATMAN 0x0061a030
void CS_nextcutscene_inplayablelevel(NUFPAR *parser) {
  CS_CutInfo->end_flags |= 2;
}

typedef struct LEVELDATA_s {
  u8 pad0[0x62];
  i16 hub_level; // 0x62
  u32 flags;     // 0x64
  u8 pad68[0x150 - 0x68];
} LEVELDATA;

LEVELDATA *Level_FindByName(char *name, i32 *idx_out);
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest);

// GLOBAL: LEGOBATMAN 0x00aca8b4
extern LEVELDATA *g_unk00aca8b4;
extern LEVELDATA *LDataList;
extern AREADATA *ADataList;
// GLOBAL: LEGOBATMAN 0x00acb720
extern i32 CS_area;

// FUNCTION: LEGOBATMAN 0x006193f0
static void CS_level(NUFPAR *parser, i16 *dest) {
  i32 level_index;
  i32 status_index;
  if (NuFParGetWord(parser) == 0)
    return;
  if (g_unk00aca8b4 != 0 && NuStrICmp(parser->word_buf, "hub") == 0)
    level_index = g_unk00aca8b4->hub_level;
  else
    Level_FindByName(parser->word_buf, &level_index);
  if (level_index != -1 && (LDataList[level_index].flags & 0x1000000) &&
      CS_area != -1) {
    Area_FindStatusLevel(&ADataList[CS_area], &status_index);
    if (status_index != -1)
      level_index = status_index;
  }
  *dest = (i16)level_index;
}

// FUNCTION: LEGOBATMAN 0x006194b0
void CS_goto_level(NUFPAR *parser) {
  CS_level(parser, &CS_CutInfo->goto_level);
}

// FUNCTION: LEGOBATMAN 0x006194d0
void CS_skipto_level(NUFPAR *parser) {
  CS_level(parser, &CS_CutInfo->skip_level);
}

// GLOBAL: LEGOBATMAN 0x00acb79c
static i32 g_unk00acb79c;

// GLOBAL: LEGOBATMAN 0x00acb738
static i32 CS_texanimcount;

// STUB: LEGOBATMAN 0x006195d0
// close: orig stores the GetFloat result straight to frame and re-reads it
// for the 1.0 compare; ours rounds through a stack temp (4 spellings tried).
void CS_tex_anim(NUFPAR *fp) {
  if (CS_texanimcount < 4) {
    i32 index = NuFParGetInt(fp);
    CS_CutInfo->texture_animations[CS_texanimcount].index = index;
    if (index != -1) {
      CUTINFO_s::CUTINFO_texanim_s *animation =
          &CS_CutInfo->texture_animations[CS_texanimcount];
      animation->frame = NuFParGetFloat(fp);
      if (animation->frame >= 1.0f)
        CS_texanimcount++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00619630
static void CS_fade(NUFPAR *parser, i32 type) {
  f32 f;
  if (g_unk00acb79c < 2) {
    f = NuFParGetFloat(parser);
    CS_CutInfo->fades[g_unk00acb79c].time = f;
    if (f >= 0.0f) {
      f = NuFParGetFloat(parser);
      CS_CutInfo->fades[g_unk00acb79c].r = f;
      if (f >= 0.0f) {
        f = NuFParGetFloat(parser);
        CS_CutInfo->fades[g_unk00acb79c].g = f;
        if (f >= 0.0f) {
          f = NuFParGetFloat(parser);
          CS_CutInfo->fades[g_unk00acb79c].b = f;
          if (f >= 0.0f) {
            CS_CutInfo->fade_type[g_unk00acb79c] = type;
            g_unk00acb79c++;
          }
        }
      }
    }
  }
}

struct CS_WORLDINFO_s {
  u8 pad0[0x140];
  struct nugscn_s *current_gscn; // 0x140
};

// GLOBAL: LEGOBATMAN 0x00acb790
extern CS_WORLDINFO_s *CS_worldinfo;

i32 NuSpecialFind(struct nugscn_s *scene, void *out, char *name, i32 a);

// GLOBAL: LEGOBATMAN 0x00acb768
extern VARIPTR *CS_buffptr;

// FUNCTION: LEGOBATMAN 0x00619e20
void CS_map_overlay(NUFPAR *fp) {
  if (CS_CutInfo->map_overlays == 0)
    CS_CutInfo->map_overlays =
        (CUTINFO_s::CUTSCENEMAPOVERLAY_s *)CS_buffptr->addr;
  CUTINFO_s::CUTSCENEMAPOVERLAY_s *overlay =
      &CS_CutInfo->map_overlays[CS_CutInfo->map_overlay_count];
  overlay->start_time = 0.0f;
  overlay->end_time = 0.0f;
  overlay->start_location = -1;
  overlay->end_location = -1;
  overlay->fade_time = 0.0f;
  overlay->max_alpha = 0.0f;
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "start_location") == 0) {
      overlay->start_location = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "end_location") == 0) {
      overlay->end_location = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "start_time") == 0) {
      overlay->start_time = NuFabs(NuFParGetFloat(fp));
    } else if (NuStrICmp(fp->word_buf, "end_time") == 0) {
      overlay->end_time = NuFabs(NuFParGetFloat(fp));
    } else if (NuStrICmp(fp->word_buf, "fade_time") == 0) {
      overlay->fade_time = NuFabs(NuFParGetFloat(fp));
    } else if (NuStrICmp(fp->word_buf, "max_alpha") == 0) {
      overlay->max_alpha = NuFabs(NuFParGetFloat(fp));
    }
  }
  if (overlay->end_time > overlay->start_time && overlay->fade_time >= 0.0f &&
      overlay->max_alpha > 0.0f && overlay->start_location >= 0 &&
      overlay->end_location >= 0) {
    if (overlay->fade_time * 2.0f > overlay->end_time - overlay->start_time)
      overlay->fade_time = 0.0f;
    CS_buffptr->addr += sizeof(CUTINFO_s::CUTSCENEMAPOVERLAY_s);
    CS_CutInfo->map_overlay_count++;
  }
}

// FUNCTION: LEGOBATMAN 0x0061a040
void CS_cutsceneplayerobj(NUFPAR *fp) {
  if (CS_CutInfo->state_count >= 0x20 || NuFParGetWord(fp) == 0)
    return;
  if (NuSpecialFind(CS_worldinfo->current_gscn,
                    &CS_CutInfo->state_entries[CS_CutInfo->state_count].special,
                    fp->word_buf, 1) == 0)
    return;
  CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~1;
  CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~2;
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "on") == 0) {
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags |= 1;
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~2;
    } else if (NuStrICmp(fp->word_buf, "off") == 0) {
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~1;
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags |= 2;
    } else if (NuStrICmp(fp->word_buf, "end_anim") == 0 ||
               NuStrICmp(fp->word_buf, "endanim") == 0 ||
               NuStrICmp(fp->word_buf, "anim_end") == 0 ||
               NuStrICmp(fp->word_buf, "animend") == 0) {
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~1;
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~2;
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags |= 4;
    }
  }
  CS_CutInfo->state_count++;
}

// FUNCTION: LEGOBATMAN 0x00619720
void CS_fadescreen(NUFPAR *parser) { CS_fade(parser, 0); }

// FUNCTION: LEGOBATMAN 0x00619740
void CS_fadefog(NUFPAR *parser) { CS_fade(parser, 1); }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_cutscene_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

typedef CUTINFO_s CUTINFO;

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct cutsys_s {      // size 0xc
  CUTINFO **records;   // 0x0
  i32 count;           // 0x4
  u32 *character_bits; // 0x8
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct cutsys_s CUTSYS;

struct CutLevelProgress {
  u8 pad0[0x2800];
  u8 flags; // 0x2800
  u8 pad2801[0x2824 - 0x2801];
  u32 progress_state; // 0x2824
};

struct CutWorld {
  u8 pad0[0x12c];
  struct LEVELDATA_s *current_level; // 0x12c
  u8 pad130[0x134 - 0x130];
  CutLevelProgress *level_progress; // 0x134
  u8 pad138[0x2af0 - 0x138];
  CUTSYS *cutscene_sys; // 0x2af0
};

struct CutLoadEnt {
  char pad0[0x40];
  i32 f40;
  char pad44[0xc];
  i32 f50;
  i32 f54;
  u8 f58pad[4];
  u8 flags5c;
  u8 pad5d;
  u8 f5e;
  u8 pad5f;
  u8 f60;
};
struct CutLoadChars {
  CutLoadEnt *characters;
  u16 count;
};
struct CutLoadSys {
  char pad0[0x18];
  CutLoadChars *chars; // 0x18
  i32 **f1c;           // 0x1c
};
i32 Unk_00618700(char *name);
extern i32 FUN_0061a460(i32 a, i32 b, i32 *out);

// GLOBAL: LEGOBATMAN 0x009639a0
extern char CutScene_ConfigKeywords[];
// GLOBAL: LEGOBATMAN 0x00acb718
static VARIPTR *CS_buffend;
extern i32 g_unk00acb7e0;
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
void NuFParDestroy(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
void NuFParInterpretWord(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x0061a230
static void CutScene_Configure(CUTINFO_s *cut, char *name, VARIPTR *buf,
                               VARIPTR *buf_end) {
  struct StateSlot {
    u32 a, b, c, d;
  } states[32];
  CS_buffend = buf_end;
  CS_CutInfo = cut;
  CS_buffptr = buf;
  for (i32 i = 0; i < 6; ++i) {
    cut->sfx[i].id = -1;
  }
  cut->frames_per_second = 30.0f;
  cut->state_entries = (CUTSCENEPLAYEROBJ_s *)states;
  cut->burnout_threshold = 1.0f;
  cut->state_count = 0;
  cut->burnout_intensity = 0.0f;
  cut->burnout_flare = 0.0f;
  cut->music_handle = -1;
  cut->linked_audio = 0;
  cut->blob_shadow_alpha = 0xff;
  cut->render_group = 2;
  cut->goto_level = -1;
  cut->skip_level = -1;
  cut->blob_shadow_fadenear = 0xff;
  cut->blob_shadow_fadefar = 0xff;
  cut->reflect_range = 0xff;
  cut->door_name[0] = 0;
  cut->next_cutscene[0] = 0;
  cut->flags = 3;
  if (g_unk00acb7e0 != 0) {
    cut->flags = 0x28003;
  }
  cut->end_flags &= 0xfc;
  cut->near_clip = 0.0f;
  cut->far_clip = 0;
  for (i32 i = 0; i < 4; ++i) {
    cut->texture_animations[i].index = -1;
  }
  for (i32 i = 0; i < 2; ++i) {
    cut->fades[i].b = 0.0f;
    cut->fades[i].g = 0.0f;
    cut->fades[i].r = 0.0f;
    cut->fades[i].time = 0.0f;
  }
  cut->subtitle_data = NULL;
  cut->stop_debris = 0.0f;
  cut->subtitle_count = 0;
  cut->fade_up_time = 0.0f;
  cut->map_overlays = NULL;
  cut->fade_down_time = 0.0f;
  cut->map_overlay_count = 0;
  cut->unknown_4d = 0;
  cut->suit_character = -1;
  NUFPAR *fp = NuFParCreate(name);
  if (fp == NULL) {
    Unk_00618700(name);
    return;
  }
  CS_texanimcount = 0;
  g_unk00acb79c = 0;
  NuFParPushCom(fp, CutScene_ConfigKeywords);
  while (NuFParGetLine(fp) != 0) {
    if (NuFParGetWord(fp) != 0) {
      NuFParInterpretWord(fp);
    }
  }
  NuFParDestroy(fp);
  CUTINFO_s *current = CS_CutInfo;
  if (current->blob_shadow_fadenear > current->blob_shadow_fadefar) {
    current->blob_shadow_fadenear = current->blob_shadow_fadefar;
  }
  if (current->subtitle_data != NULL && current->subtitle_count <= 0) {
    current->subtitle_data = NULL;
  }
  if (current->state_count > 0) {
    buf->addr = (buf->addr + 3) & ~3U;
    current->state_entries = (CUTSCENEPLAYEROBJ_s *)buf->void_ptr;
    u32 bytes = current->state_count * sizeof(CUTSCENEPLAYEROBJ_s);
    NuMemCpy(current->state_entries, states, bytes);
    buf->addr += bytes;
  } else {
    current->state_entries = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x0061a680
static void FUN_0061a680(CutLoadEnt *e, CUTSYS *sys, CutLoadSys *ls) {
  i32 idx;
  e->flags5c |= 2;
  e->f50 = FUN_0061a460(e->f40, e->flags5c & 2, &idx);
  if (e->f50 == 0) {
    Unk_00618700((char *)e->f40);
  } else if (idx != -1) {
    sys->character_bits[idx / 32] |= 1 << (idx & 31);
  }
  i32 **pp = ls->f1c;
  if (e->f5e != 0 && e->f54 < 0xff) {
    e->f60 = (u8)e->f54;
    e->f54 = e->f54 * 100 + (i32)*pp;
  } else {
    e->f60 = 0xff;
  }
}

// GLOBAL: LEGOBATMAN 0x00acb794
static CUTSYS *CS_cutsys;

// STUB: LEGOBATMAN 0x0061a710
void CutScene_Cb_0061a710(void *p) {
  CutLoadSys *scene = (CutLoadSys *)p;
  CutLoadChars *system = scene->chars;
  for (i32 i = 0; i < system->count; ++i) {
    FUN_0061a680(&system->characters[i], CS_cutsys, scene);
  }
}

extern i32 g_unk00acb820;
extern i32 g_unk00acb7f8;
extern void (*g_unk00acb7dc)(char *, i32, i32);
void NuStrLwr(char *dst, const char *src);
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
extern f32 g_unk00a95fe4;
extern struct nugscn_s *g_unk00a958c8;
i32 InStory(void);
void *FUN_006ce9a0(char *path, VARIPTR *buf, VARIPTR *buf_end, i32 zero);
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra, i32 mode);
void NuGCutSceneFixUpExtra(void *asset, void *gscene);
struct instnugcutscene_s *FUN_006ceef0(void *scene, i32 a, i32 b, char *name,
                                       VARIPTR *buf, i32 c, i32 d);

// STUB: LEGOBATMAN 0x0061a760
static CUTSYS *CutScenesLoadListed(struct nugscn_s *gscn1,
                                   struct nugscn_s *gscn2, i32 fixup_mode,
                                   VARIPTR *buf, VARIPTR *buf_end, i32 area,
                                   i32 level, CS_WORLDINFO_s *world) {
  CUTSYS *sys;
  void *initial;
  CUTINFO_s *cut;
  CUTINFO_s *entries[32];
  char path[128];
  char config_path[128];
  initial = buf->void_ptr;
  CS_area = area;
  sys = (CUTSYS *)(((u32)initial + 3) & ~3U);
  buf->addr = ((u32)sys + 15) & ~3U;
  sys->count = 0;
  sys->character_bits = buf->u32_ptr;
  CS_worldinfo = world;
  buf->addr = (buf->addr + ((g_unk00acb820 + 31) / 32) * 4 + 3) & ~3U;
  CS_cutsys = sys;
  for (i32 i = 0; i < g_unk00acb7f8; ++i) {
    if (g_unk00acb7f4[i].id != level) {
      continue;
    }
    void *mark = buf->void_ptr;
    entries[sys->count] = (CUTINFO_s *)mark;
    buf->addr = (buf->addr + sizeof(CUTINFO_s) + 3) & ~3U;
    cut = entries[sys->count];
    NuStrCpy(path, "cut\\");
    NuStrCat(path, g_unk00acb7f4[i].directory);
    NuStrCat(path, "\\");
    NuStrCat(path, (char *)g_unk00acb7f4[i].name);
    NuStrCpy(config_path, path);
    NuStrCat(config_path, ".txt");
    CutScene_Configure(cut, config_path, buf, buf_end);
    if ((cut->flags & 0x10800) != 0 || InStory() != 0 ||
        (*((u8 *)LDataList + level * 0x150 + 0x64) & 0xe0) != 0) {
      NuStrCpy(config_path, path);
      NuStrCat(config_path, ".cu2");
      cut->scene = FUN_006ce9a0(config_path, buf, buf_end, 0);
      if (cut->scene != NULL) {
        NuStrCpy(cut->name, (char *)g_unk00acb7f4[i].name);
        if (cut->skip_level == -1) {
          cut->skip_level = cut->goto_level;
        }
        NuGCutSceneFixUp(cut->scene, gscn1, 0, fixup_mode);
        NuGCutSceneFixUpExtra(cut->scene, gscn2);
        NuGCutSceneFixUpExtra(cut->scene, g_unk00a958c8);
        cut->instance = FUN_006ceef0(cut->scene, 0, 0,
                                     (char *)g_unk00acb7f4[i].name, buf, 0, 0);
        if (cut->instance != NULL) {
          cut->instance->rate = cut->frames_per_second * g_unk00a95fe4;
          buf->addr = (buf->addr + 15) & ~15U;
        }
        ++sys->count;
        continue;
      }
    }
    buf->void_ptr = mark;
  }
  if (sys->count <= 0) {
    buf->void_ptr = initial;
    return NULL;
  }
  sys->records = (CUTINFO_s **)buf->void_ptr;
  NuMemCpy(sys->records, entries, sys->count * 4);
  buf->addr = (buf->addr + sys->count * 4 * sys->count + 3) & ~3U;
  return sys;
}

// STUB: LEGOBATMAN 0x0061aa60
CUTSYS *CutScenes_Load(char *config, struct nugscn_s *gscn1,
                       struct nugscn_s *gscn2, i32 param1, VARIPTR *buf,
                       VARIPTR *buf_end, i32 param2, i32 param3,
                       CS_WORLDINFO_s *world) {
  NUFPAR *fp;
  CUTSYS *sys;
  void *initial;
  CUTINFO_s *cut;
  char name[128];
  char full_path[128];
  char config_name[128];
  CUTINFO_s *entries[32];

  if (g_unk00acb7f4 != NULL && g_unk00acb7f8 > 0) {
    return CutScenesLoadListed(gscn1, gscn2, param1, buf, buf_end, param2,
                               param3, world);
  }
  if (config == NULL) {
    return NULL;
  }

  fp = NuFParCreateMem("cutscenes", config, 0xffff);
  if (fp == NULL) {
    return NULL;
  }

  initial = buf->void_ptr;
  sys = (CUTSYS *)((buf->addr + 3) & ~3U);
  buf->addr = ((u32)sys + 15) & ~3U;
  sys->character_bits = buf->u32_ptr;
  CS_area = param2;
  CS_worldinfo = world;
  CS_cutsys = sys;
  buf->addr = (buf->addr + ((g_unk00acb820 + 31) / 32) * 4 + 3) & ~3U;

  while (NuFParGetLine(fp) != 0) {
    if (NuFParGetWord(fp) == 0 || NuStrICmp(fp->word_buf, "cutscene") != 0 ||
        sys->count >= 32 || NuFParGetWord(fp) == 0) {
      continue;
    }

    void *mark = buf->void_ptr;
    entries[sys->count] = (CUTINFO_s *)mark;
    buf->addr = (buf->addr + sizeof(CUTINFO_s) + 3) & ~3U;
    cut = entries[sys->count];
    NuStrLwr(name, fp->word_buf);
    i32 dot = NuStrLen(name) - 1;
    while (dot > 0 && name[dot] != '.') {
      --dot;
    }
    if (name[dot] == '.') {
      name[dot] = '\0';
    }

    if (name[0] == 'c' && name[1] == 'u' && name[2] == 't' && name[3] == '\\') {
      NuStrCpy(name, name + 4);
    }
    NuStrCpy(config_name, name);
    if (g_unk00acb7dc != NULL) {
      g_unk00acb7dc(config_name, param2, param3);
    }
    NuStrCpy(full_path, "cut\\");
    NuStrCat(full_path, config_name);
    NuStrCat(full_path, ".txt");
    CutScene_Configure(cut, full_path, buf, buf_end);
    NuStrCpy(full_path, "cut\\");
    NuStrCat(full_path, name);
    NuStrCat(full_path, ".txt");

    if ((cut->flags & 0x10800) != 0 || InStory() != 0 ||
        (*((u8 *)LDataList + param3 * 0x150 + 0x64) & 0xe0) != 0) {
      buf->addr = (buf->addr + 63) & ~63U;
      NuStrCpy(full_path, "cut\\");
      NuStrCat(full_path, name);
      NuStrCat(full_path, ".cu2");
      cut->scene = FUN_006ce9a0(full_path, buf, buf_end, 0);
      if (cut->scene == NULL) {
        NuStrCpy(full_path, "cut\\");
        NuStrCat(full_path, name);
        NuStrCat(full_path, ".cut");
        cut->scene = FUN_006ce9a0(full_path, buf, buf_end, 0);
      }
      if (cut->scene != NULL) {
        i32 separator = NuStrLen(name) - 1;
        while (separator >= 0 && name[separator] != '\\') {
          --separator;
        }
        if (separator < 0) {
          NuStrCpy(cut->name, name);
        } else {
          NuStrCpy(cut->name, name + separator + 1);
        }
        NuGCutSceneFixUp(cut->scene, gscn1, 0, param1);
        NuGCutSceneFixUpExtra(cut->scene, gscn2);
        NuGCutSceneFixUpExtra(cut->scene, g_unk00a958c8);
        cut->instance = FUN_006ceef0(cut->scene, 0, 0, name, buf, 0, 0);
        if (cut->instance != NULL) {
          cut->instance->rate = cut->frames_per_second * g_unk00a95fe4;
          buf->addr = (buf->addr + 15) & ~15U;
        }
        sys->count++;
        continue;
      }
    }
    buf->void_ptr = mark;
  }
  NuFParDestroy(fp);
  if (sys->count > 0) {
    sys->records = (CUTINFO_s **)buf->void_ptr;
    u32 size = sys->count * sizeof(CUTINFO_s *);
    NuMemCpy(sys->records, entries, size);
    buf->addr = (buf->addr + sys->count * size + 3) & ~3U;
    return sys;
  }
  buf->void_ptr = initial;
  return NULL;
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061afb0
void *CutScene_FindInst(CUTSYS *system, char *name) {
  if (system == NULL) {
    return NULL;
  }
  for (i32 index = 0; index < system->count; ++index) {
    if (NuStrICmp(system->records[index]->name, name) == 0) {
      return system->records[index]->instance;
    }
  }
  return NULL;
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061b000
CUTINFO *CutScene_Find(CUTSYS *system, char *name) {
  i32 index;

  if (system != NULL && name != NULL) {
    for (index = 0; index < system->count; ++index) {
      if (NuStrICmp(system->records[index]->name, name) == 0) {
        return system->records[index];
      }
    }
  }
  return NULL;
}

void NuGCutSceneDestroy(void *);

void instNuGCutSceneDestroy(struct instnugcutscene_s *);

extern void *g_unk00acb71c;
extern void *g_unk00acb73c[];
extern i32 g_unk00acb7b4;

extern u32 texanimbits;

struct CutRbDef {
  char pad0[0x40];
  char *name;
  char pad1[0xc];
  void *model;
  char pad2[0x10];
};
struct CutRbDefSys {
  CutRbDef *characters;
  u16 count;
};
struct CutRbState {
  void *model;
  char pad0[0x10];
  u8 flags;
  char pad1[0x0];
};
struct CutRbStateSys {
  CutRbState *characters;
};
struct CutRbScene {
  char pad0[0x18];
  CutRbDefSys *character_system;
};
struct CutRbInst {
  char pad0[0xa4];
  CutRbStateSys *character_instance;
};
struct CutRbInfo {
  CutRbScene *scene;
  CutRbInst *instance;
};
struct CutRbSys {
  CutRbInfo **records;
  i32 count;
};
void *CutSceneFindModel(char *name, u32 flags, void *unused);
// FUNCTION: LEGOBATMAN 0x0061b050
void CutSceneRebindPlayerCharactersPrivate(CutRbSys *system) {
  if (system == 0) {
    return;
  }
  for (i32 i = 0; i < system->count; ++i) {
    CutRbInfo *cut = system->records[i];
    if (cut->instance != 0) {
      CutRbDefSys *definitions = cut->scene->character_system;
      CutRbStateSys *states = cut->instance->character_instance;
      if (definitions != 0 && states != 0) {
        for (i32 j = 0; j < definitions->count; ++j) {
          CutRbDef *definition = &definitions->characters[j];
          CutRbState *state = &states->characters[j];
          if (state->model == (void *)1) {
            if ((state->flags & 2) != 0) {
              state->model = 0;
            } else {
              state->model =
                  CutSceneFindModel(definition->name, state->flags & 2, 0);
            }
            definition->model = state->model;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061b130
static void CutSceneResetTextureAnimationsPrivate(CUTINFO *cut) {
  for (i32 i = 0; i < 4; ++i) {
    i32 index = cut->texture_animations[i].index;
    if (index != -1) {
      texanimbits &= ~(1U << index);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061b1a0
static void CutSceneUpdateTextureAnimationsPrivate(CUTINFO *cut) {
  for (i32 i = 0; i < 4; ++i) {
    i32 index = cut->texture_animations[i].index;
    if (index != -1) {
      if ((texanimbits & (1U << index)) == 0 &&
          cut->instance->current_frame >= cut->texture_animations[i].frame) {
        texanimbits |= (1U << index);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061b340
static i32 CutScenePlayOncePrivate(CutWorld *world, CUTINFO *cut) {
  CUTSYS *system = world->cutscene_sys;
  i16 index = -1;
  if (system != NULL) {
    for (i32 i = 0; i < system->count; ++i) {
      if (system->records[i] == cut) {
        index = i;
      }
    }
    if (world->level_progress != NULL) {
      u32 bit = 1 << index;
      if (index != -1 && (cut->end_flags & 1) != 0 &&
          (world->level_progress->progress_state & bit) != 0) {
        return 1;
      }
      world->level_progress->progress_state |= bit;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0061b3b0
void *CutScene_QueueRequest(void *info, CUTSYS *system, char *name) {
  if (info == NULL) {
    if (system == NULL || name == NULL) {
      return NULL;
    }
    info = CutScene_Find(system, name);
    if (info == NULL) {
      return NULL;
    }
  }
  if (g_unk00acb7b4 < 8 && !(*(u8 *)(*(i32 *)((char *)info + 4) + 0x88) & 2)) {
    g_unk00acb73c[g_unk00acb7b4] = info;
    g_unk00acb7b4++;
    return info;
  }
  return NULL;
}

// STUB: LEGOBATMAN 0x0061b410
i32 CutScene_PlayingOrRequested(void *cutscene) {
  i32 i;
  if (cutscene != NULL) {
    if (cutscene == g_unk00acb71c) {
      return 1;
    }
    for (i = 0; i < g_unk00acb7b4; i++) {
      if (cutscene == g_unk00acb73c[i]) {
        return 1;
      }
    }
    return 0;
  }
  if (g_unk00acb71c == NULL && g_unk00acb7b4 == 0) {
    return 0;
  }
  return 1;
}

void instNuGCutSceneStop(struct instnugcutscene_s *);

struct CutsceneHolder_unk {
  int pad0;
  struct instnugcutscene_s *inst;
};

extern i32 g_unk00acb798;
extern i32 g_unk00acb728;
extern f32 g_unk00aca83c;
extern f32 g_unk00aca890;
void SetUnk00a28cd0(i32 v);
void PcSetFlag009d58f8(u8 v);

struct Unk0061b460List {
  i32 *items;
  i32 count;
};
struct Unk0061b460Inner {
  char pad0[0x2824];
  u32 mask;
};
struct Unk0061b460World {
  char pad0[0x134];
  Unk0061b460Inner *inner;
  char pad138[0x2af0 - 0x138];
  Unk0061b460List *list;
};
Unk0061b460World *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x0061b460
i32 FUN_0061b460(i32 *key) {
  Unk0061b460List *list = WorldInfo_CurrentlyActive()->list;
  if (list && key) {
    i32 found = -1;
    i32 count = list->count;
    i32 i = 0;
    i32 *p;
    if (count > 0) {
      p = list->items;
      for (; i < count; i++, p++) {
        if (*p == (i32)key) {
          found = i;
        }
      }
    }
    if (found != -1) {
      return (WorldInfo_CurrentlyActive()->inner->mask & (1 << found)) != 0;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0061b4d0
static void SetStopCutFlags(CUTINFO *cut) {
  CUTSTOPGAME = 1;
  g_unk00acb71c = cut;
  g_unk00acb798 = cut->flags & 2;
  g_unk00acb728 = cut->flags & 4;
  SetUnk00a28cd0(cut->render_group);
  g_unk00aca83c = 0.0f;
  g_unk00aca890 = 0.0f;
  PcSetFlag009d58f8(1);
}

// FUNCTION: LEGOBATMAN 0x0061b540
void FUN_0061b540(CutsceneHolder_unk *h) {
  if (h != NULL) {
    instNuGCutSceneStop(h->inst);
  }
}

// FUNCTION: LEGOBATMAN 0x0061b560
void Unk_0061b560(void) {}

// FUNCTION: LEGOBATMAN 0x0061b570
// from saga-pc legoapi/cutscenes.cpp
void CutScenes_Stop(CUTSYS *system) {
  if (system == NULL) {
    return;
  }
  for (i32 i = 0; i < system->count; ++i) {
    struct instnugcutscene_s *instance = system->records[i]->instance;
    if (instance != NULL) {
      instNuGCutSceneStop(instance);
    }
  }
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061b5b0
void CutScenes_Destroy(CUTSYS *system) {
  i32 i;
  if (system == NULL) {
    return;
  }
  for (i = 0; i < system->count; ++i) {
    if (system->records[i]->instance != NULL) {
      instNuGCutSceneDestroy(system->records[i]->instance);
      system->records[i]->instance = NULL;
    }
  }
  for (i = 0; i < system->count; ++i) {
    if (system->records[i]->scene != NULL) {
      NuGCutSceneDestroy(system->records[i]->scene);
      system->records[i]->scene = NULL;
    }
  }
}

// TCS layout, from saga-pc legoapi/cutscenes/cutscenes.h
typedef struct cut_player_clip_config_s { // size 0x44
  i16 level_id;                           // 0x00
  u8 type;                                // 0x02
  i8 guest_episode;                       // 0x03
  char name[64];                          // 0x04
} CUT_PLAYER_CLIP_CONFIG;

// TCS layout, from saga-pc legoapi/cutscenes/cutscenes.h
typedef struct CUT_PLAYER_ACTIVE { // size 0x20
  CUT_PLAYER_CLIP_CONFIG *clips;   // 0x00
  CUT_PLAYER_CLIP_CONFIG *active;  // 0x04
  u16 clip_count;                  // 0x08
  i16 return_door;                 // 0x0a
  i16 *clip_text;                  // 0x0c
  i16 *intro_text;                 // 0x10
  i16 *midtro_text;                // 0x14
  i16 *outro_text;                 // 0x18
  i16 *ending_text;                // 0x1c
} CUT_PLAYER_ACTIVE;

extern struct CUT_PLAYER_ACTIVE *CutScenePlayer;

struct GIZMOSYS_s;
void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
extern f32 FRAMETIME;

extern char *g_unkaca56c;
extern char *g_unkaca894;
extern char *g_unkaca8c0;
i32 FUN_00648e40(u8 mask, i32 *total);

extern char *g_unk00aca8a8;
extern f32 g_unk00a97d70;
extern i32 g_unk00aca89c;

// FUNCTION: LEGOBATMAN 0x0061b620
i32 FUN_0061b620(char *a, char *b) {
  char *p = *(char **)(a + 0x12c);
  if (p != g_unk00aca8a8 && !(*(u32 *)(p + 0x64) & 0x1000400) &&
      g_unk00a97d70 == 0.0f && NewMode == 0 && g_unk00aca89c == 0 && b != 0 &&
      !(*(u32 *)(b + 0x50) & 0x40000)) {
    if (g_unk00acb71c == b && g_unk00acb788 != 0 && g_unk00acb75c != 0) {
      return 0;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0061b7a0
static char *FUN_0061b7a0(char *obj) {
  char *p = *(char **)(obj + 0x130);
  i32 total;
  if (p != g_unkaca56c && (*(u32 *)(p + 0x7c) & 0x4000) &&
      g_unkaca56c != NULL && FUN_00648e40(1, &total) == total) {
    return g_unkaca894 + *(i16 *)(g_unkaca56c + 0x60) * 0x150;
  }
  return g_unkaca8c0;
}

extern i32 g_unk00acb7ac;
extern u8 g_unk00acb724;
extern f32 g_unk00acb780;
extern f32 g_unk00acb7a0;
extern f32 g_unk00acb734;
extern f32 g_unk00acb730;
void SetLevelLights(void *set, f32 scale);
void NuGCutSceneSysRender(i32 paused);
void FUN_006f04f0(void *scene);

// STUB: LEGOBATMAN 0x0061b7f0
void FUN_0061b7f0(char *w) {
  if (*(i32 *)(w + 0x2af0) != 0 && g_unk00acb7ac > 0) {
    SetLevelLights(*(void **)(w + 0x2af4), 1.0f);
    char *c = (char *)g_unk00acb71c;
    if (c != NULL) {
      g_unk00acb780 = (f32) * (u8 *)(c + 0xfc);
      g_unk00acb724 = *(u8 *)(c + 0xfb);
      g_unk00acb7a0 = (f32) * (u8 *)(c + 0xfd);
      g_unk00acb734 = (f32) * (u8 *)(c + 0xfe);
    } else {
      char *p = *(char **)(w + 0x12c);
      g_unk00acb780 = (f32) * (u8 *)(p + 0xd9);
      g_unk00acb724 = *(u8 *)(p + 0xa9);
      g_unk00acb7a0 = (f32) * (u8 *)(p + 0xda);
      g_unk00acb734 = (f32) * (u8 *)(p + 0xdd);
    }
    g_unk00acb730 = g_unk00acb734 * g_unk00acb734;
    NuGCutSceneSysRender(Paused);
    if (g_unk00acb798 != 0 && *(i32 *)(w + 0x140) != 0) {
      SetLevelLights(*(void **)(w + 0x2af4), 1.0f);
      FUN_006f04f0(*(void **)(w + 0x140));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061b920
void CutScene_DrawGizmos(char *world) {
  GIZMOSYS_s *gizmo_sys;
  if (world != NULL && (gizmo_sys = *(GIZMOSYS_s **)(world + 0x2b0c)) != NULL &&
      g_unk00acb71c != NULL &&
      (*(u32 *)((char *)g_unk00acb71c + 0x50) & 0x8000)) {
    GizmoSysDraw(gizmo_sys, world, FRAMETIME);
  }
}

struct GCutscene;
typedef void (*GCutsceneCallback)(void *);
typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t,
                                      void *user);
extern i32 g_unk00963964;
extern i32 g_unk00963b88;
void Unk_006c9050(i32 v);
void GCutsceneSetCallback_ad7590(GCutsceneItemCallback fn);
void GCutsceneSetCallback_ad7598(GCutsceneCallback fn);
void GCutsceneSetCallback_ad759c(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75a4(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75a8(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75b4(GCutsceneCallback fn);
void CutScene_Cb_0061bb10(int index, GCutscene *cs, float t, void *user);
void CutScene_Cb_0061b320(void *p);
void CutScene_Cb_0061b750(void *p);
void CutScene_Cb_0061b290(void *p);
void CutScene_Cb_0061b9d0(void *p);

extern int g_cutSceneLoadingInstance_ad7578;
extern int g_streamCutIssued_acb7fc;
void bgLoadStreamCutScene_0061b970(void *);
void bgAckStreamCutScene_0061b960(void *);
void *bgPostRequest(void *fn, void *param, void *data, int size);
void NuGCutSceneSysPostBackgroundLoad_006c91b0();

// STUB: LEGOBATMAN 0x0061b990
void CutScenes_BGLoadManager() {
  int v;
  if (g_cutSceneLoadingInstance_ad7578 != 0 &&
      (v = g_streamCutIssued_acb7fc) == 0) {
    g_streamCutIssued_acb7fc = 1;
    bgPostRequest((void *)bgLoadStreamCutScene_0061b970,
                  (void *)bgAckStreamCutScene_0061b960, (void *)v, v);
  }
  NuGCutSceneSysPostBackgroundLoad_006c91b0();
}

struct CamResetView;
extern CamResetView *GameCam;
struct Unk0061b9d0Mtx {
  f32 m[16];
};
struct Unk0061b9d0Surf {
  u32 pad0;
  u32 flags;
  u32 pad8[5];
};
extern Unk0061b9d0Surf TerSurface[32];
extern i32 (*g_unk00acb800)();
extern f32 g_unk00acb730;
extern f32 g_unk009ca98c;
f32 NuVecDistSqr(void *a, void *b, void *d);
f32 GameShadow(void *object, void *position, f32 probe_height, i32 mask);
extern "C" i32 ShadowInfo(void);
char *NuSpecialGetName(void *sp);
i32 LevelObject_FindIndexFromName_RefOnly(char *name);
i32 LevelObject_GetReflection(i32 index);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);
i32 NuSpecialDrawAt(void *sp, void *mtx);

// STUB: LEGOBATMAN 0x0061b9d0
void CutScene_Cb_0061b9d0(void *p) {
  char *world = (char *)WorldInfo_CurrentlyActive();
  if (g_unk00acb800 != 0 && g_unk00acb800() != 0) {
    void *pos = (char *)p + 0x30;
    if (NuVecDistSqr(pos, (char *)GameCam + 0xe8, 0) < g_unk00acb730) {
      f32 shadow = GameShadow(0, pos, g_unk009ca98c, -1);
      if (shadow != 2000000.0) {
        u32 idx = ShadowInfo();
        if (idx <= 0x20 && (TerSurface[idx].flags & 2)) {
          Unk0061b9d0Mtx mtx = *(Unk0061b9d0Mtx *)p;
          void *sp;
          i32 i;
          mtx.m[1] = -mtx.m[1];
          mtx.m[5] = -mtx.m[5];
          mtx.m[9] = -mtx.m[9];
          mtx.m[13] = shadow - (mtx.m[13] - shadow);
          i = LevelObject_FindIndexFromName_RefOnly(NuSpecialGetName(p));
          if (i == -1 || (i = LevelObject_GetReflection(i)) == -1 ||
              (sp = (void *)(i * 16 + *(char **)(world + 0x2b04))) == 0)
            sp = p;
          NuRndrStartReflectionRender(0);
          NuSpecialDrawAt(sp, &mtx);
          NuRndrEndReflectionRender();
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061cc40
void CutScenes_InitSystem(i32 system) {
  g_unk00963964 = system;
  Unk_006c9050((i32)&g_unk00963b88);
  GCutsceneSetCallback_ad7590(CutScene_Cb_0061bb10);
  GCutsceneSetCallback_ad759c(CutScene_Cb_0061a710);
  GCutsceneSetCallback_ad75a8(CutScene_Cb_0061b320);
  GCutsceneSetCallback_ad75a4(CutScene_Cb_0061b750);
  GCutsceneSetCallback_ad7598(CutScene_Cb_0061b290);
  GCutsceneSetCallback_ad75b4(CutScene_Cb_0061b9d0);
}

extern char **TTab;

struct CSSubEntry {
  i16 text;
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  u8 align;
  u8 pad7;
  f32 start;
  f32 end;
  f32 x;
  f32 y;
  f32 xs;
  f32 ys;
  f32 z;
  f32 fade;
};

// STUB: LEGOBATMAN 0x0061cca0
void CS_DrawSubtitles(void) {
  char *c = (char *)g_unk00acb71c;
  if (c != 0) {
    CSSubEntry *e = *(CSSubEntry **)(c + 0x194);
    if (e != 0) {
      for (u16 i = 0; i < *(u16 *)(c + 0x192); i++, e++) {
        if (*(f32 *)(c + 0x5c) >= e->start && *(f32 *)(c + 0x5c) <= e->end) {
          f32 f = 1.0f;
          if (e->fade > 0.0f) {
            f32 a = e->start + e->fade;
            if (*(f32 *)(c + 0x5c) < a) {
              f = (*(f32 *)(c + 0x5c) - e->start) / (a - e->start);
            } else {
              a = e->end - e->fade;
              if (a <= *(f32 *)(c + 0x5c)) {
                f = 1.0f - (*(f32 *)(c + 0x5c) - a) / (e->end - a);
              }
            }
          }
          SmartTextEx(TTab[e->text], e->x, e->y, e->z, e->xs, e->ys, e->z,
                      e->align, e->red, e->green, e->blue, e->z, 1, 0, 0,
                      FUN_0073c990((f32)e->alpha * f));
          c = (char *)g_unk00acb71c;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061d160
i32 CutScene_FindNameId(const char *name) {
  i32 i;
  for (i = 0; i < g_unk00acb7f8; i++) {
    if (NuStrICmp(name, g_unk00acb7f4[i].name) == 0) {
      return g_unk00acb7f4[i].id;
    }
  }
  return -1;
}

struct CfgClip_unk {
  i16 level_id;
  u8 type;
  u8 flag3;
  char name[64];
  i16 text_id;
  i8 b46;
  i8 b47;
};

struct CfgPlayer_unk {
  CfgClip_unk *clips;
  void *active;
  u16 clip_count;
  i16 *texts[7];
};

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 Unk_00618700(char *name);
i32 FUN_00674860(const char *name);
i32 NuStrLen(const char *s);
void NuMemCpy(void *destination, const void *source, u32 count);
AREADATA *Area_FindByName(char *name, i32 *indexDest);
extern int (*g_cutAccept_acb808)(CfgClip_unk *);
extern void *g_CutsceneValue_00acb804;

// FUNCTION: LEGOBATMAN 0x0061d1b0
void CutScenePlayer_Configure(char *file, VARIPTR *buffer, VARIPTR *end,
                              i16 *a4, i16 *a5, i16 *a6, i16 *a7, i16 *a8,
                              i16 *a9, i16 *a10) {
  NUFPAR *fp;
  CfgPlayer_unk player;
  CfgClip_unk *clip;
  i32 level;
  i32 wii;

  fp = NuFParCreate(file);
  if (fp == NULL) {
    Unk_00618700(file);
    return;
  }
  buffer->addr = (buffer->addr + 3) & ~3U;
  player.clips = (CfgClip_unk *)buffer->void_ptr;
  player.active = NULL;
  player.clip_count = 0;
  player.texts[0] = a4;
  player.texts[1] = a5;
  player.texts[2] = a6;
  player.texts[3] = a7;
  player.texts[4] = a8;
  player.texts[5] = a9;
  player.texts[6] = a10;
  while (NuFParGetLine(fp)) {
    clip = &player.clips[player.clip_count];
    clip->level_id = -1;
    clip->type = 0;
    clip->flag3 = 0;
    clip->name[0] = 0;
    clip->b46 = -1;
    clip->text_id = -1;
    clip->b47 = -1;
    wii = 0;
    if (!NuFParGetWord(fp) || NuStrICmp(fp->word_buf, "clip") != 0) {
      continue;
    }
    while (NuFParGetWord(fp)) {
      if (NuStrICmp(fp->word_buf, "movie") == 0) {
        if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 64) {
          i8 c = (i8)FUN_00674860(fp->word_buf);
          clip->b46 = c;
          if (c != -1) {
            NuStrCpy(clip->name, fp->word_buf);
          }
        }
      } else if (NuStrICmp(fp->word_buf, "text_id") == 0) {
        clip->text_id = (i16)NuFParGetInt(fp);
      } else if (NuStrICmp(fp->word_buf, "in_level") == 0) {
        if (NuFParGetWord(fp)) {
          if (Level_FindByName(fp->word_buf, &level) != NULL) {
            clip->level_id = (i16)level;
          } else {
            Unk_00618700(fp->word_buf);
          }
        }
      } else if (NuStrICmp(fp->word_buf, "name") == 0) {
        if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 64) {
          clip->b46 = -1;
          NuStrCpy(clip->name, fp->word_buf);
          if (clip->level_id == -1) {
            clip->level_id = (i16)CutScene_FindNameId(clip->name);
          }
        }
      } else if (NuStrICmp(fp->word_buf, "intro") == 0) {
        clip->type = 0;
      } else if (NuStrICmp(fp->word_buf, "midtro") == 0) {
        clip->type = 1;
      } else if (NuStrICmp(fp->word_buf, "outro") == 0) {
        clip->type = 2;
      } else if (NuStrICmp(fp->word_buf, "ending") == 0) {
        clip->type = 3;
      } else if (NuStrICmp(fp->word_buf, "episode_intro") == 0) {
        clip->type = 4;
      } else if (NuStrICmp(fp->word_buf, "episode_outro") == 0) {
        clip->type = 5;
      } else if (NuStrICmp(fp->word_buf, "debug") == 0) {
        clip->type = 6;
      } else if (NuStrICmp(fp->word_buf, "always_available") == 0 ||
                 NuStrICmp(fp->word_buf, "open") == 0) {
        clip->flag3 = 4;
      } else if (NuStrICmp(fp->word_buf, "check") == 0) {
        if (NuFParGetWord(fp)) {
          if (NuStrICmp(fp->word_buf, "off") == 0) {
            clip->flag3 = 4;
          } else if (NuStrICmp(fp->word_buf, "hero_complete") == 0) {
            clip->flag3 = 1;
          } else if (NuStrICmp(fp->word_buf, "villain_complete") == 0) {
            clip->flag3 = 2;
          } else if (NuStrICmp(fp->word_buf, "100_percent") == 0) {
            clip->flag3 = 3;
          } else if (NuStrICmp(fp->word_buf, "area") == 0) {
            clip->flag3 = 0;
            if (NuFParGetWord(fp)) {
              if (Area_FindByName(fp->word_buf, &level) != NULL) {
                clip->b47 = (i8)level;
              }
            }
          }
        }
      } else if (NuStrICmp(fp->word_buf, "wii_only") == 0) {
        wii = 1;
      }
    }
    if ((clip->level_id != -1 || clip->b46 != -1) && wii == 0 &&
        clip->type != 6 &&
        (g_cutAccept_acb808 == NULL || g_cutAccept_acb808(clip) != 0)) {
      ++player.clip_count;
    }
  }
  NuFParDestroy(fp);
  if (player.clip_count > 0) {
    buffer->void_ptr = player.clips + player.clip_count;
    NuMemCpy(buffer->void_ptr, &player, sizeof(player));
    u32 a = buffer->addr;
    g_CutsceneValue_00acb804 = (void *)a;
    buffer->addr = a + sizeof(player);
  } else {
    Unk_00618700(file);
  }
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061d710
void CutScenePlayer_Reset(void) {
  if (CutScenePlayer != NULL) {
    CutScenePlayer->active = NULL;
  }
}

extern void *g_CutsceneValue_00acb804;
// FUNCTION: LEGOBATMAN 0x0061d730
void *CutScenePlayer_Active_0061d730(void) { return g_CutsceneValue_00acb804; }

// FUNCTION: LEGOBATMAN 0x0061d740
i32 CutScenePlayer_GetId_0061d740(void) {
  char *p = (char *)g_CutsceneValue_00acb804;
  if (p) {
    return *(u16 *)(p + 8);
  }
  return 0;
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061d760
void *CutScenePlayer_Active(void) {
  return CutScenePlayer != NULL ? CutScenePlayer->active : NULL;
}

// TCS layout, from saga-pc legoapi/text_tables.h
typedef struct CUT_PLAYER_INST_ANIM {
  u8 unknown_00[0x4c];
  f32 time;
  u32 flags;
} CUT_PLAYER_INST_ANIM;

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

struct FadeSystem {
  i32 SetFade(FADETYPE const &type, u32 frames);
};
extern FadeSystem g_unk00a97d6c;
struct Unk61d8d0Table {
  char *entries;
  char *cur;
  u16 count;
  u8 padA;
};
extern Unk61d8d0Table *g_unk00acb804;
extern char *WORLD;
extern i32 g_unk00aca89c;
extern i32 g_unk009686d4;
extern i32 g_unk00ab0884;
extern i32 FreePlay;
void FUN_0060f100(void *cur, i32 b, i32 c, i32 d);

struct Unk61d770Area {
  char pad0[0x7c];
  u8 f7c;
  char pad7d[0x8e - 0x7d];
  i8 f8e;
  char pad8f[0xbc - 0x8f];
};
struct Unk61d770Save {
  char pad0[3];
  u8 b3;
  char pad4[8];
};
extern Unk61d770Save *Game_AreaSave;
extern "C" i32 Game_100PercentComplete();
i32 Episode_CountOpenAreas(void *list, i32 *num_done);
extern char *EDataList;

// STUB: LEGOBATMAN 0x0061d770
i32 FUN_0061d770(i32 index) {
  Unk61d8d0Table *t = g_unk00acb804;
  if (t != NULL && index >= 0 && index < t->count) {
    char *e = t->entries + index * 0x48;
    if (e[2] == 6)
      return 1;
    u8 k = e[3];
    if (k == 4)
      return 1;
    if (k == 3) {
      if (Game_100PercentComplete() == 0)
        return 0;
    } else if (k == 1 || k == 2) {
      u8 bl = (k != 1) + 1;
      for (i32 i = 0; i < EPISODECOUNT; i++) {
        char *ep = (char *)EDataList + i * 0x20;
        if (ep[0x1b] & bl) {
          if (Episode_CountOpenAreas(ep, 0) == 0)
            return 0;
        }
      }
    } else if (k == 0) {
      i32 a;
      if ((u8)e[0x47] != 0xff) {
        a = (i8)e[0x47];
      } else {
        a = *(i16 *)e;
        if (a == -1)
          return 0;
        a = ((i8 *)LDataList)[a * 0x150 + 0xab];
      }
      if (a == -1)
        return 0;
      Unk61d770Area *ar = (Unk61d770Area *)ADataList + a;
      if (ar->f7c & 2) {
        i32 x = ar->f8e;
        if (x == -1)
          return 0;
        if (Episode_CountOpenAreas((char *)EDataList + x * 0x20, 0) == 0)
          return 0;
        return 2;
      }
      Unk61d770Save *s = Game_AreaSave;
      if (s != NULL) {
        if (s[a].b3 != 0)
          return 1;
      }
      return 0;
    }
    return 1;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0061d8d0
i32 FUN_0061d8d0(i32 index) {
  Unk61d8d0Table *t = g_unk00acb804;
  if (t != NULL && index >= 0 && index < t->count) {
    char *e = t->entries + index * 0x48;
    if (e[0x46] != -1) {
      g_unk00aca89c = *(i32 *)(WORLD + 0x12c);
      g_unk009686d4 = (i8)t->entries[index * 0x48 + 0x46];
    } else {
      FADETYPE type;
      FUN_0060f100(&LDataList[*(i16 *)e], -1, -1, 1);
      t = g_unk00acb804;
      t->cur = t->entries + index * 0x48;
      t->padA = 1;
      type.type = 6;
      g_unk00a97d6c.SetFade(type, 2);
      g_unk00ab0884 = 0;
      FreePlay = 0;
      return 1;
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0061d990
// does not compile yet: C2065: 'TTab' : undeclared identifier
#if 0
// from saga-pc legoapi/cutscenes.cpp
void CutScenePlayer_GetText(i32 id, char *title, char *subtitle, i32 mode) {
        CUT_PLAYER_CLIP_CONFIG *clips;
        i32 area_id;
        i32 episode;
        if (CutScenePlayer == NULL) {
            if (title != NULL) {
                NuStrCpy(title, "?");
            }
            if (subtitle != NULL) {
                NuStrCpy(subtitle, "?");
            }
            return;
        }
        if (title != NULL) {
            if (CutScenePlayer->clip_text != NULL) {
                sprintf(title, TTab[*CutScenePlayer->clip_text], id + 1);
            } else {
                sprintf(title, "Clip %i", id + 1);
            }
            if (mode != 0) {
                clips = CutScenePlayer->clips;
                switch (clips[id].type) {
                    case 0:
                        if (CutScenePlayer->intro_text != NULL) {
                            NuStrCat(title, " - ");
                            NuStrCat(title, TTab[*CutScenePlayer->intro_text]);
                        }
                        break;
                    case 1:
                        if (CutScenePlayer->midtro_text != NULL) {
                            NuStrCat(title, " - ");
                            NuStrCat(title, TTab[*CutScenePlayer->midtro_text]);
                        }
                        break;
                    case 2:
                        if (CutScenePlayer->outro_text != NULL) {
                            NuStrCat(title, " - ");
                            NuStrCat(title, TTab[*CutScenePlayer->outro_text]);
                        }
                        break;
                    case 3:
                        if (CutScenePlayer->ending_text != NULL) {
                            NuStrCat(title, " - ");
                            NuStrCat(title, TTab[*CutScenePlayer->ending_text]);
                        }
                        break;
                }
            }
        }
        if (subtitle != NULL) {
            area_id = LDataList[CutScenePlayer->clips[id].id_id].area_index;
            if (area_id == -1) {
                NuStrCpy(subtitle, "?");
                return;
            }
            if ((ADataList[area_id].flags & AREAFLAG_ENDING_AREA) != 0) {
                episode = (i8)LDataList[CutScenePlayer->clips[id].id_id].episode;
                if (episode == -1) {
                    NuStrCpy(subtitle, "?");
                    return;
                }
                NuStrCpy(subtitle, TTab[EDataList[episode].text_id]);
            } else {
                NuStrCpy(subtitle, TTab[ADataList[area_id].name_id]);
            }
        }
    }
#endif

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061dca0
void CutScenePlayer_SetObjects(CUTINFO *owner) {
  // MATCH-EXCEPTION: owner->state_entries at each use; a local copy lets VC8
  // pack the end frame into the dead parameter slot.
  i32 i;
  if (CutScenePlayer == NULL || CutScenePlayer->active == NULL) {
    return;
  }
  if (owner->state_entries == NULL) {
    return;
  }
  for (i = 0; i < owner->state_count; ++i) {
    u8 flags = owner->state_entries[i].flags;
    if ((flags & 1) != 0) {
      NuSpecialSetVisibility(&owner->state_entries[i].special, 1);
    } else if ((flags & 2) != 0) {
      NuSpecialSetVisibility(&owner->state_entries[i].special, 0);
    } else if ((flags & 4) != 0) {
      f32 time = NuSpecialGetAnimEndFrame(&owner->state_entries[i].special);
      CUT_PLAYER_INST_ANIM *animation =
          (CUT_PLAYER_INST_ANIM *)NuSpecialGetInstAnim(
              &owner->state_entries[i].special);
      if (animation != NULL) {
        animation->flags |= 1;
        animation->time = time;
      }
    }
  }
}

struct CutsceneEntry_s {
  i32 pad0;
  void *ptr;
  char pad8[0x64];
};
struct CutsceneOwner_s {
  char pad0[0x5398];
  CutsceneEntry_s *entries;
  i32 count;
};
void FUN_00732690(void *p);

// FUNCTION: LEGOBATMAN 0x0061e040
void FUN_0061e040(CutsceneOwner_s *o) {
  for (i32 i = 0; i < o->count; i++) {
    FUN_00732690(o->entries[i].ptr);
  }
}

extern void (*g_unk00acb7c4)(CUTINFO *);
extern u32 g_unk0096399c;
extern u32 g_unk00adf68c;
// GLOBAL: LEGOBATMAN 0x00acb784
static i32 g_unk00acb784;
extern i32 g_unk00acb7a4;
void Panel_Clear(void);
void PauseGameAudio(i32 ignored);
void SetLinkedCutSceneMusic(void *context, i32 state);
void GameFog_Reset(void);
void Unk_006cf0c0(struct instnugcutscene_s *p);
void instNuGCutSceneStart(struct instnugcutscene_s *instance);
void instNuGCutScenePause(struct instnugcutscene_s *cutscene, i32 paused);

// FUNCTION: LEGOBATMAN 0x0061e080
static i32 CutScene_Start(CutWorld *world, CUTINFO *cut) {
  if (cut == NULL || cut->instance == NULL ||
      CutScenePlayOncePrivate(world, cut) != 0) {
    return 0;
  }
  Unk_006cf0c0(cut->instance);
  if (g_unk00acb7c4 != NULL) {
    g_unk00acb7c4(cut);
  }
  if (CutScenePlayer != NULL && CutScenePlayer->active != NULL) {
    CutScenePlayer_SetObjects(cut);
  }
  f32 rate = cut->frames_per_second * FRAMETIME;
  cut->instance->rate = rate;
  instNuGCutSceneStart(cut->instance);
  if ((cut->flags & 0x200) != 0) {
    cut->instance->flags88 |= 8;
  } else {
    cut->instance->flags88 &= ~8;
  }
  cut->end_flags &= ~4;
  cut->previous_frame = 0.0f;
  cut->current_frame = 0.0f;
  cut->unknown_1a0 = 0.0f;
  if (cut->music_handle != -1) {
    if (!music_man.SelectTrackByHandle(16, cut->music_handle)) {
      Unk_00618700((char *)cut->music_handle);
    }
    i32 status = music_man.PlayTrack(16, 1);
    g_unk0096399c = g_unk00adf68c;
    if (status != 1) {
      status = Unk_00618700((char *)status);
    }
    cut->instance->rate = 0.0f;
    if ((cut->flags & 1) != 0 && status == 1) {
      g_unk00acb788 = 1;
      PauseGameAudio(0);
      g_unk00acb75c = 1;
    } else {
      g_unk00acb75c = 0;
    }
  } else {
    PauseGameAudio(0);
    SetLinkedCutSceneMusic(cut->instance, cut->linked_audio != 0 ? 13 : 11);
    rate = cut->frames_per_second * FRAMETIME;
    cut->instance->rate = rate;
    if ((cut->flags & 1) == 0) {
      return 1;
    }
    g_unk00acb788 = 0;
    g_unk00acb75c = 0;
  }
  if ((cut->flags & 1) == 0) {
    return 1;
  }
  Panel_Clear();
  i32 i;
  for (g_unk00acb784 = i = 0; i < world->cutscene_sys->count; ++i) {
    if ((world->cutscene_sys->records[i]->instance->flags88 & 2) != 0) {
      if (world->cutscene_sys->records[i] != cut &&
          world->cutscene_sys->records[i]->instance != NULL &&
          (world->cutscene_sys->records[i]->flags & 1) != 0) {
        world->cutscene_sys->records[i]->instance->rate = 0.0f;
        instNuGCutSceneStop(world->cutscene_sys->records[i]->instance);
      } else {
        world->cutscene_sys->records[i]->instance->rate = 0.0f;
        instNuGCutScenePause(world->cutscene_sys->records[i]->instance, 1);
      }
    }
  }
  SetStopCutFlags(cut);
  g_unk00a97d4c = 1.0f;
  g_unk00acb7ac = 1;
  g_unk00acb7a4 = 0;
  GameFog_Reset();
  CutSceneResetTextureAnimationsPrivate(cut);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0061e300
void CutScenes_Start(CutWorld *world) {
  for (i32 i = 0; i < g_unk00acb7b4; ++i) {
    CutScene_Start(world, (CUTINFO *)g_unk00acb73c[i]);
  }
  g_unk00acb7b4 = 0;
}

struct CamResetView;
extern CamResetView *GameCam;
void FUN_005a26f0(CamResetView *cam);
void FUN_006d1200(void *p);
extern i32 CutInstEndCount;
extern i32 g_unk00acb72c;
extern void *g_unk00acb76c[];
extern i32 g_unk00a97da0;

extern i32 g_unk009c5a58;
extern i32 g_unk00acb7b0;
extern CUTINFO *(*g_unk00acb7d4)(CutWorld *);

// FUNCTION: LEGOBATMAN 0x0061e350
void CutScenes_Reset(CutWorld *world) {
  CutSceneRebindPlayerCharactersPrivate((CutRbSys *)world->cutscene_sys);
  g_unk00a97d4c = 0.0f;
  g_unk00acb71c = NULL;
  g_unk00acb788 = 0;
  g_unk00acb75c = 0;
  if (world->cutscene_sys != NULL && g_unk009c5a58 != 0 &&
      ((world->current_level->flags & 0xe0) != 0 ||
       world->level_progress == NULL ||
       (world->level_progress->flags & 2) == 0)) {
    CUTINFO *cut = NULL;
    CUTSYS *system = world->cutscene_sys;
    if (CutScenePlayer != NULL) {
      CUT_PLAYER_CLIP_CONFIG *clip = CutScenePlayer->active;
      if (clip != NULL && system->count > 0) {
        if (clip->name[0] != 0) {
          cut = CutScene_Find(system, clip->name);
        }
        if (cut == NULL) {
          system = world->cutscene_sys;
          cut = system->records[0];
        }
      }
    }
    if (cut == NULL && g_unk00acb7d4 != NULL) {
      cut = g_unk00acb7d4(world);
    }
    if (cut == NULL) {
      system = world->cutscene_sys;
      for (i32 i = 0; cut == NULL && i < system->count;) {
        CUTINFO *record = system->records[i];
        if ((record->flags & 0x1000) != 0 &&
            (g_unk00acb7b0 == 0 ||
             (world->current_level->flags & 0x4e2) != 2)) {
          cut = record;
        } else {
          ++i;
        }
      }
    }
    if (cut != NULL && CutScene_Start(world, cut) != 0) {
      g_unk00a97d4c = 1.0f;
    }
  }
  g_unk00acb7b4 = 0;
  g_unk00acb7a4 = 0;
  g_unk00acb7b0 = 0;
}

// FUNCTION: LEGOBATMAN 0x0061e4a0
void FUN_0061e4a0() {
  if (g_unk00acb804 != NULL && g_unk00acb804->cur != NULL &&
      g_unk00aca89c != 0 && (*(u32 *)(g_unk00aca89c + 0x64) & 0x1000000)) {
    FADETYPE type;
    type.type = 6;
    g_unk00a97d6c.SetFade(type, 2);
    g_unk00a97da0 = 1;
    return;
  }
  if (CutInstEndCount > 0) {
    for (i32 i = 0; i < CutInstEndCount; i++) {
      FUN_006d1200(g_unk00acb76c[i]);
      if (i == g_unk00acb72c) {
        CUTSTOPGAME = 0;
        g_unk00acb71c = NULL;
        FUN_005a26f0(GameCam);
        PcSetFlag009d58f8(0);
      }
    }
  }
}

// Partial body: only the per-cutscene loop that reaches the static helper.
// STUB: LEGOBATMAN 0x0061e550
void CutScenes_Update(CutWorld *world, i32 arg) {
  for (i32 i = 0; i < world->cutscene_sys->count; ++i) {
    CUTINFO *cut = world->cutscene_sys->records[i];
    if (cut->instance != NULL && (cut->instance->flags88 & 2) != 0) {
      CutSceneUpdateTextureAnimationsPrivate(cut);
    }
  }
  g_unk00aca89c = (i32)FUN_0061b7a0((char *)world);
}
