// gameapi/unk_00648950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x00648950
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00648950(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct EpNufpar {
  char pad0[0x910];
  char *word;
};
struct EpArea {
  char pad0[0x7c];
  u32 flags;
};
struct EpisodeRec {
  i16 name_id;
  i16 text_id;
  i16 area_ids[10];
  u8 area_count;
  u8 regular_areas;
  u8 index;
  u8 flags;
  EpArea *intro_area;
};
extern "C++" {
EpNufpar *NuFParCreate(char *filename);
i32 NuFParGetLine(EpNufpar *parser);
i32 NuFParGetWord(EpNufpar *parser);
i32 NuFParGetInt(EpNufpar *parser);
void NuFParDestroy(EpNufpar *parser);
i32 NuStrICmp(const char *a, const char *b);
EpArea *Area_FindByName(char *name, i32 *indexDest);
}
void Unk_00648940(char *);

// STUB: LEGOBATMAN 0x00648970
EpisodeRec *Episodes_ConfigureList(char *path, VARIPTR *buffer,
                                   VARIPTR *buffer_end, i32 max_count,
                                   i32 *count_out) {
  EpNufpar *parser = NuFParCreate(path);
  EpisodeRec *episode_base;
  EpisodeRec *episode;
  i32 episode_count;
  i32 in_episode;

  if (parser == 0) {
    Unk_00648940(path);
    if (count_out != 0) {
      *count_out = 0;
    }
    return 0;
  }

  buffer->addr = (buffer->addr + 3) & ~3u;
  episode_base = (EpisodeRec *)buffer->void_ptr;
  episode = episode_base;
  episode_count = 0;
  in_episode = 0;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (parser->word[0] == '\0') {
      continue;
    }

    if (in_episode) {
      if (NuStrICmp(parser->word, "episode_end") == 0) {
        in_episode = 0;
        if (episode->area_count > 0) {
          episode_count++;
          episode++;
        }
      } else if (NuStrICmp(parser->word, "area") == 0) {
        if (episode->area_count < 10 && NuFParGetWord(parser) != 0) {
          EpArea *area;
          i32 area_index;
          i32 prior_episode_index;
          i32 area_slot;
          i32 found;

          area = Area_FindByName(parser->word, &area_index);
          if (area_index != -1) {
            for (area_slot = 0; area_slot < episode->area_count; area_slot++) {
              if (episode->area_ids[area_slot] == area_index) {
                break;
              }
            }

            if (area_slot == episode->area_count) {
              found = 0;
              for (prior_episode_index = 0;
                   found == 0 && prior_episode_index < episode_count;
                   prior_episode_index++) {
                for (area_slot = 0;
                     found == 0 &&
                     area_slot < episode_base[prior_episode_index].area_count;
                     area_slot++) {
                  if (((i16 *)&episode_base[prior_episode_index])[area_slot +
                                                                  2] ==
                      area_index) {
                    found = 1;
                    break;
                  }
                }
              }

              if (found == 0) {
                episode->area_ids[episode->area_count] = (i16)area_index;
                episode->area_count++;
                if ((area->flags & 6) == 0) {
                  episode->regular_areas++;
                }
              }
            }
          }
        }
      } else if (NuStrICmp(parser->word, "name_id") == 0) {
        episode->name_id = (i16)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word, "text_id") == 0) {
        episode->text_id = (i16)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word, "hero_episode") == 0 ||
                 NuStrICmp(parser->word, "hero") == 0) {
        episode->flags |= 1;
      } else if (NuStrICmp(parser->word, "villain_episode") == 0 ||
                 NuStrICmp(parser->word, "villain") == 0) {
        episode->flags |= 2;
      } else if (NuStrICmp(parser->word, "intro_area") == 0) {
        if (NuFParGetWord(parser) != 0) {
          episode->intro_area = Area_FindByName(parser->word, 0);
        }
      }
    } else if (NuStrICmp(parser->word, "episode_start") == 0 &&
               episode_count < max_count) {
      in_episode = 1;
      ((u32 *)episode)[0] = 0;
      ((u32 *)episode)[1] = 0;
      ((u32 *)episode)[2] = 0;
      ((u32 *)episode)[3] = 0;
      ((u32 *)episode)[4] = 0;
      ((u32 *)episode)[5] = 0;
      ((u32 *)episode)[6] = 0;
      episode->area_count = 0;
      episode->regular_areas = 0;
      episode->name_id = -1;
      episode->text_id = -1;
      episode->index = (u8)episode_count;
      episode->flags = 0;
      episode->intro_area = 0;
    }
  }

  NuFParDestroy(parser);
  if (episode_count > 0) {
    buffer->void_ptr = episode;
    if (count_out != 0) {
      *count_out = episode_count;
    }
    return episode_base;
  }
  Unk_00648940(path);
  return 0;
}

struct Unk00648d80Area {
  char pad0[0x7c];
  u32 flags;
  char pad80[4];
  u8 index;
  char pad85[0xbc - 0x85];
};
struct Unk00648d80Obj {
  char pad0[4];
  i16 ids[10];
  u8 count;
};
extern Unk00648d80Area *ADataList;

struct EpLevelEntry {
  i32 pad0;
  i16 levels[10];
  u8 level_count;
  char pad19[0x20 - 0x19];
};
extern EpLevelEntry *EDataList;

// FUNCTION: LEGOBATMAN 0x00648d00
i32 FindEpisodeOfLevel(i32 level, i32 *level_index_out) {
  for (i32 i = 0; i < EPISODECOUNT; i++) {
    EpLevelEntry *e = &EDataList[i];
    for (i32 j = 0; j < e->level_count; j++) {
      if (e->levels[j] == level) {
        if (level_index_out != 0) {
          *level_index_out = j;
        }
        return i;
      }
    }
  }
  if (level_index_out != 0) {
    *level_index_out = -1;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00648d80
i32 FUN_00648d80(Unk00648d80Obj *o, u32 mask, u32 value) {
  i32 i;
  for (i = 0; i < o->count; i++) {
    Unk00648d80Area *a = &((Unk00648d80Area *)ADataList)[o->ids[i]];
    if ((a->flags & mask) == value) {
      return a->index;
    }
  }
  return -1;
}

struct AreaSaveEntry00648de0 {
  char pad0[3];
  char done;
  char pad1[8];
};
extern AreaSaveEntry00648de0 *Game_AreaSave;

struct AreaList00648de0 {
  char pad0[4];
  short idx[10];
  char pad1[1];
  u8 count;
};

// FUNCTION: LEGOBATMAN 0x00648de0
int Episode_CountOpenAreas(AreaList00648de0 *list, int *num_done) {
  int n = 0;
  if (list && Game_AreaSave) {
    int i;
    for (i = 0; i < list->count; i++) {
      if (Game_AreaSave[list->idx[i]].done) {
        n++;
      }
    }
    if (num_done) {
      *num_done = n;
    }
    return n == list->count;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00648e40
i32 FUN_00648e40(u8 mask, i32 *total) {
  i32 done = 0;
  i32 dummy;
  if (total == 0) {
    total = &dummy;
  }
  *total = 0;
  for (i32 i = 0; i < EPISODECOUNT; i++) {
    if (mask == 0 || (*((u8 *)EDataList + i * 0x20 + 0x1b) & mask) == mask) {
      (*total)++;
      AreaList00648de0 *l = (AreaList00648de0 *)&EDataList[i];
      i32 n = 0;
      if (l && Game_AreaSave) {
        i32 j;
        for (j = 0; j < l->count; j++) {
          if (Game_AreaSave[l->idx[j]].done) {
            n++;
          }
        }
        if (n == l->count) {
          done++;
        }
      }
    }
  }
  return done;
}

// STUB: LEGOBATMAN 0x00648f60
// does not compile yet: C2061: syntax error : identifier 'COLLECTION_AREA_SAVE'
#if 0
// from saga-pc legoapi/episodes.cpp
i32 Episode_CountOpenAreas(i32 episode_index, i32 area_index, COLLECTION_AREA_SAVE *saves) {
    i32 open = 0;
    EpCompleteCount = EpCompleteTotal = 0;
    EpMiniKitCount = EpMiniKitTotal = 0;
    EpCharKitCount = EpCharKitTotal = 0;
    EpBuildUpCount = EpBuildUpTotal = 0;
    EpStoryBuildUpCount = EpStoryBuildUpTotal = 0;
    EpFreePlayBuildUpCount = EpFreePlayBuildUpTotal = 0;
    EpRedBrickCount = EpRedBrickTotal = 0;
    EpGoldBrickCount = EpGoldBrickTotal = 0;
    if (episode_index == -1) {
        return 0;
    }
    if (EpisodeGoldBrickForSuperStory != 0) {
        EpGoldBrickTotal = 1;
        if (EpisodeSave != 0 && EpisodeSave[episode_index].superstory_complete != 0) {
            EpGoldBrickCount = 1;
        }
    }
    EPISODEDATA *episode = &EDataList[episode_index];
    for (i32 i = 0; i < episode->area_count; ++i) {
        i32 id = episode->area_ids[i];
        if (area_index != -1 && id != area_index) {
            continue;
        }
        if (&ADataList[id] == HUB_ADATA || (ADataList[id].flags & (AREAFLAG_ENDING_AREA | AREAFLAG_TEST_AREA)) != 0) {
            continue;
        }
        if ((ADataList[id].flags & AREAFLAG_SUPER_BONUS) != 0) {
            if (EpisodeGoldBrickForSuperBonus != 0) {
                ++EpGoldBrickTotal;
                if (saves[i].area_complete != 0) {
                    ++EpGoldBrickCount;
                }
            }
            continue;
        }
        if ((ADataList[id].flags & AREAFLAG_BONUS_AREA) != 0) {
            ++EpGoldBrickTotal;
            if ((f64)saves[id].challenge_time < (f64)ADataList[id].challenge_trial_time) {
                ++EpGoldBrickCount;
            }
            continue;
        }
        COLLECTION_AREA_SAVE *save = &saves[id];
        ++EpCompleteTotal;
        EpMiniKitTotal += 10;
        if (save->complete != 0) {
            ++open;
        }
        ++EpGoldBrickTotal;
        if (save->area_complete != 0) {
            ++EpCompleteCount;
            ++EpGoldBrickCount;
        }
        if ((ADataList[id].flags & AREAFLAG_MINIKIT) == 0) {
            continue;
        }
        ++EpGoldBrickTotal;
        if (save->minikit_complete != 0) {
            ++EpGoldBrickCount;
        }
        EpMiniKitCount += save->minikit_count;
        if (HubBothTrueJediGoldBricks != 0) {
            ++EpBuildUpTotal;
            ++EpGoldBrickTotal;
            if (save->story_complete != 0) {
                ++EpBuildUpCount;
                ++EpGoldBrickCount;
                ++EpStoryBuildUpCount;
            }
            ++EpBuildUpTotal;
            ++EpGoldBrickTotal;
            if (save->freeplay_complete != 0) {
                ++EpBuildUpCount;
                ++EpGoldBrickCount;
                ++EpFreePlayBuildUpCount;
            }
        } else {
            ++EpBuildUpTotal;
            ++EpGoldBrickTotal;
            if (save->story_complete != 0 || save->freeplay_complete != 0) {
                ++EpBuildUpCount;
                ++EpGoldBrickCount;
            }
        }
        ++EpRedBrickTotal;
        if (save->red_brick_complete != 0) {
            ++EpRedBrickCount;
        }
        ++EpCharKitTotal;
        if (EpisodeGoldBrickForChallenge != 0) {
            ++EpGoldBrickTotal;
        }
        if (save->challenge_complete != 0) {
            ++EpCharKitCount;
            if (EpisodeGoldBrickForChallenge != 0) {
                ++EpGoldBrickCount;
            }
        }
    }
    return open;
}
#endif
