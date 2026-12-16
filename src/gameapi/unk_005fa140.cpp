// gameapi/unk_005fa140.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stdlib.h>

// FUNCTION: LEGOBATMAN 0x005fa140
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005fa140(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

typedef struct nufpar_s {
  u32 pad0[0x910 / 4];
  char *word_buf; // 0x910
} NUFPAR;

typedef struct AREAX {
  char dir[0x40];
  char file[0x20];
  i16 levels[12];
  i16 name_id;
  u8 minikits_required;
  u8 pad7b;
  u32 flags;
  f32 mass;
  u8 index;
  u8 level_count;
  i8 cheat;
  u8 pad87;
  u32 pad88;
  u16 trial_time;
  u8 pad8e[2];
  i16 pad90;
  i16 minikit_id;
  i16 boss_id;
  u8 pad96[2];
  u32 pad98;
  u32 pad9c;
  i16 text_id;
  u8 padA2;
  u8 padA3;
  u32 padA4;
  u32 padA8;
  u32 padAC;
  u8 padB0[4];
  u32 coin_total;
  f32 icon_scale;
} AREAX;

extern i16 g_unk009629c8;
extern i16 g_unk009629cc;

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrLen(const char *s);
i32 NuStrCpy(char *dst, const char *src);
i32 NuAToI(const char *s);
i32 CharIDFromName(char *name);
void *Level_FindByName(char *name, i32 *idx_out);
i32 Cheat_FindByName(char *name);
void Cheat_SetArea(i32 cheat, i32 area_id);
void Unk_005fa130(char *path);

extern AREAX *ADataList;
extern i32 g_unk00aca598;
extern i32 g_unk00aca59c;
i32 InStory(void);

// FUNCTION: LEGOBATMAN 0x005fa160
i32 FUN_005fa160(i32 area) {
  if (area > -1) {
    if (g_unk00aca598 != 0 && !InStory()) {
      return 0;
    }
    if (g_unk00aca59c != 0 && (ADataList[area].flags & 0x40)) {
      return 0;
    }
    if (ADataList[area].flags & 0x400000) {
      return 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005fa1c0
AREAX *Areas_ConfigureList(char *path, variptr_u *buffer, variptr_u *buffer_end,
                           i32 max_count, i32 *count_out) {
  NUFPAR *parser;
  i32 index;
  i32 area_count;
  i32 in_area;
  AREAX *area_base;
  AREAX *area;

  parser = NuFParCreate(path);
  if (parser == 0) {
    Unk_005fa130(path);
    if (count_out != 0) {
      *count_out = 0;
    }
    return 0;
  }

  area_base = (AREAX *)((*(u32 *)buffer + 3) & ~3u);
  *(AREAX **)buffer = area_base;
  area = area_base;
  area_count = 0;
  in_area = 0;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (parser->word_buf[0] == '\0') {
      continue;
    }

    if (in_area != 0) {
      if (NuStrICmp(parser->word_buf, "area_end") == 0) {
        in_area = 0;
        if (area->dir[0] != '\0' && area->file[0] != '\0' &&
            area->level_count > 0 && (area->flags & 0x20) == 0) {
          ++area_count;
          ++area;
        }
      } else if (NuStrICmp(parser->word_buf, "psp_only") == 0) {
      } else if (NuStrICmp(parser->word_buf, "dir") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x40) {
          NuStrCpy(area->dir, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "file") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x20) {
          NuStrCpy(area->file, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "level") == 0) {
        if (area->level_count >= 12 || NuFParGetWord(parser) == 0) {
          continue;
        }
        Level_FindByName(parser->word_buf, &index);
        if (index != -1) {
          i32 slot;

          for (slot = 0; slot < area->level_count; ++slot) {
            if (area->levels[slot] == index) {
              break;
            }
          }
          if (slot == area->level_count) {
            area->levels[area->level_count] = (i16)index;
            ++area->level_count;
          }
        }
      } else if (NuStrICmp(parser->word_buf, "single_buffer") == 0) {
        area->flags |= 8;
      } else if (NuStrICmp(parser->word_buf, "minikit") == 0) {
        area->flags |= 0x10;
        if (NuFParGetWord(parser) != 0) {
          area->minikit_id = (i16)CharIDFromName(parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "boss") == 0) {
        if (NuFParGetWord(parser) != 0) {
          area->boss_id = (i16)CharIDFromName(parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "test_area") == 0) {
        area->flags |= 0x20;
      } else if (NuStrICmp(parser->word_buf, "hub_area") == 0) {
        area->flags |= 0x40;
      } else if (NuStrICmp(parser->word_buf, "override_things_scene") == 0) {
        area->flags |= 0x400;
      } else if (NuStrICmp(parser->word_buf, "vehicle_area") == 0 ||
                 NuStrICmp(parser->word_buf, "driving_vehicle_area") == 0) {
        area->flags = (area->flags & 0xffe7ffff) | 1;
      } else if (NuStrICmp(parser->word_buf, "flying_vehicle_area") == 0) {
        area->flags = (area->flags & 0xffefffff) | 0x80001;
      } else if (NuStrICmp(parser->word_buf, "floating_vehicle_area") == 0) {
        area->flags = (area->flags & 0xfff7ffff) | 0x100001;
      } else if (NuStrICmp(parser->word_buf, "ending_area") == 0) {
        area->flags |= 2;
      } else if (NuStrICmp(parser->word_buf, "bonus_area") == 0) {
        area->flags |= 4;
      } else if (NuStrICmp(parser->word_buf, "super_bonus_area") == 0) {
        area->flags |= 0x104;
      } else if (NuStrICmp(parser->word_buf, "nocharactercollision") == 0 ||
                 NuStrICmp(parser->word_buf, "nocharactercollisions") == 0 ||
                 NuStrICmp(parser->word_buf, "no_character_collision") == 0 ||
                 NuStrICmp(parser->word_buf, "no_character_collisions") == 0) {
        area->flags |= 0x80;
      } else if (NuStrICmp(parser->word_buf, "nopickupgravity") == 0 ||
                 NuStrICmp(parser->word_buf, "no_pickup_gravity") == 0) {
        area->flags |= 0x200;
      } else if (NuStrICmp(parser->word_buf, "no_gold_brick") == 0) {
        area->flags |= 0x800;
      } else if (NuStrICmp(parser->word_buf, "no_completion_points") == 0) {
        area->flags |= 0x2000;
      } else if (NuStrICmp(parser->word_buf, "never_add_coins") == 0) {
        area->flags |= 0x40000;
      } else if (NuStrICmp(parser->word_buf, "no_freeplay") == 0) {
        area->flags |= 0x1000;
      } else if (NuStrICmp(parser->word_buf, "hero_area") == 0 ||
                 NuStrICmp(parser->word_buf, "hero") == 0) {
        area->flags |= 0x4000;
      } else if (NuStrICmp(parser->word_buf, "villain_area") == 0 ||
                 NuStrICmp(parser->word_buf, "villain") == 0) {
        area->flags |= 0x8000;
      } else if (NuStrICmp(parser->word_buf, "pickups_to_panel") == 0) {
        area->flags |= 0x200000;
      } else if (NuStrICmp(parser->word_buf, "enable_characterbuffergrow") ==
                 0) {
        area->flags |= 0x10000;
      } else if (NuStrICmp(parser->word_buf, "disable_characterbuffershrink") ==
                 0) {
        area->flags &= 0xfffdffff;
      } else if (NuStrICmp(parser->word_buf, "super_character_buffer") == 0) {
        area->flags |= 0x400000;
      } else if (NuStrICmp(parser->word_buf, "no_hubexit_cutscene") == 0) {
        area->flags |= 0x800000;
      } else if (NuStrICmp(parser->word_buf, "coin_total") == 0) {
        area->coin_total = abs(NuFParGetInt(parser));
        if (area->coin_total > 0xee6b2800) {
          area->coin_total = 0xee6b2800;
        }
      } else if (NuStrICmp(parser->word_buf, "name_id") == 0 ||
                 NuStrICmp(parser->word_buf, "name") == 0) {
        area->name_id = (i16)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "text_id") == 0 ||
                 NuStrICmp(parser->word_buf, "text") == 0) {
        area->text_id = (i16)NuFParGetInt(parser);
        if (NuFParGetWord(parser) != 0) {
          area->padA2 = (u8)abs(NuAToI(parser->word_buf));
        }
      } else if (NuStrICmp(parser->word_buf, "timetrial_time") == 0) {
        area->trial_time = (u16)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "redbrick_cheat") == 0 ||
                 NuStrICmp(parser->word_buf, "redbrick_extra") == 0) {
        if (NuFParGetWord(parser) != 0) {
          area->cheat = (i8)Cheat_FindByName(parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "minikits_required") == 0) {
        area->minikits_required = (u8)abs(NuFParGetInt(parser));
      } else if (NuStrICmp(parser->word_buf, "change_mass") == 0 ||
                 NuStrICmp(parser->word_buf, "mass") == 0) {
        area->mass = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "icon_scale") == 0) {
        area->icon_scale = NuFParGetFloat(parser);
      }
      continue;
    }

    if (NuStrICmp(parser->word_buf, "area_start") == 0 &&
        area_count < max_count) {
      in_area = 1;
      area->dir[0] = '\0';
      area->file[0] = '\0';
      area->levels[0] = -1;
      area->name_id = -1;
      area->flags = 0x20000;
      area->index = (u8)area_count;
      area->level_count = 0;
      area->cheat = -1;
      area->pad87 = 0;
      area->pad88 = 0;
      area->padA3 = 0;
      area->padA4 = 0;
      area->trial_time = 0;
      area->pad8e[0] = 0xff;
      area->pad8e[1] = 0xff;
      area->pad90 = -1;
      area->minikit_id = -1;
      area->boss_id = -1;
      area->pad98 = 0;
      area->pad9c = 0;
      area->text_id = -1;
      area->padA2 = 1;
      area->padA8 = 0;
      area->padAC = 0;
      area->coin_total = 0;
      area->mass = 1.0f;
      area->icon_scale = 1.0f;
    }
  }

  NuFParDestroy(parser);
  if (area_count > 0) {
    *(AREAX **)buffer = area;
    if (count_out != 0) {
      *count_out = area_count;
    }
    for (index = 0; index < area_count; ++index) {
      if (area_base[index].trial_time == 0 &&
          (area_base[index].flags & 0x100) == 0) {
        if ((area_base[index].flags & 4) != 0) {
          area_base[index].trial_time = g_unk009629c8;
        } else if ((area_base[index].flags & 0x10) != 0) {
          area_base[index].trial_time = g_unk009629cc;
        }
      }
      if (area_base[index].cheat != -1) {
        Cheat_SetArea(area_base[index].cheat, index);
      }
      if ((area_base[index].flags & 4) != 0) {
        area_base[index].flags &= 0xffffffef;
      }
    }
    return area_base;
  }
  Unk_005fa130(path);
  return 0;
}
