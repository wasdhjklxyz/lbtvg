// gameapi/unk_0063feb0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0063feb0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063ff50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0063feb0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// TCS layout, from saga-pc legoapi/menus/screens/store.h
struct COLLECTID {              // size 0x1c
  i16 id;                       // 0x00
  u8 type;                      // 0x02
  u8 area_index;                // 0x03
  u32 price;                    // 0x04
  u8 can_buy;                   // 0x08
  u8 counts_towards_completion; // 0x09
  u16 gold_bricks;              // 0x0a

  union { // size 0x10
    char cheat_code[16];

    struct {               // size 0x10
      u8 grid_reserved[8]; // 0x0c
      f32 grid_x;          // 0x14
      f32 grid_y;          // 0x18
    };
  }; // 0x0c
};

// TCS layout, from saga-pc legoapi/items/base/collection.h
struct COLLECTION_s {     // size 0x18
  struct COLLECTID *list; // 0x00
  u16 count_x;            // 0x04
  u16 count_y;            // 0x06
  void *unknown_8;        // 0x08
  void *field_c;          // 0x0c
  f32 unknown_10;         // 0x10
  f32 unknown_14;         // 0x14
};

struct CollectEntry_s {
  i16 id;
  char pad2[0x1c - 2];
};
struct GCDataView_s {
  char pad0[0x1c8];
  i16 s1c8;
  char pad1ca[0x240 - 0x1ca];
};
extern CollectEntry_s *g_unk00ad0bf4;
extern GCDataView_s *GCDataList;

// FUNCTION: LEGOBATMAN 0x0063ff70
i32 Collection_FindIndex(i32 id, CollectEntry_s *list, i32 count) {
  if (id == -1)
    return -1;
  if (list && list != g_unk00ad0bf4) {
    for (i32 i = 0; i < count; i++) {
      if (list[i].id == id)
        return i;
    }
    return -1;
  }
  if (!g_unk00ad0bf4)
    return -1;
  return GCDataList[id].s1c8;
}

typedef struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

struct CollectCfg_s {
  i16 id;        // 0x00
  u8 type;       // 0x02
  u8 area_index; // 0x03
  i32 price;     // 0x04
  u8 flags;      // 0x08, bit0 debug, bit1 buy, bit2 counts
  u8 pad9;
  u16 gold_bricks;     // 0x0a
  char cheat_code[16]; // 0x0c
};

extern "C" int abs(int);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrLen(const char *s);
i32 NuStrCpy(char *dst, const char *src);
void NuStrUpr(char *dst, const char *src);
i32 CharIDFromName(char *name);
void *Area_FindByName(char *name, i32 *index_dest);
void CollectionConfigDiagnostic(char *file, ...);
extern i32 g_unk00ad0bf0;
extern i32 g_unk00ad0bf8;

// FUNCTION: LEGOBATMAN 0x0063ffe0
void Collection_Configure(char *file, VARIPTR *buffer, VARIPTR *end) {
  NUFPAR *parser = NuFParCreate(file);
  CollectCfg_s *entry;
  i32 area;
  if (parser == 0) {
    CollectionConfigDiagnostic(file);
    return;
  }

  entry = (CollectCfg_s *)((buffer->addr + 3) & ~3u);
  buffer->void_ptr = entry;
  g_unk00ad0bf4 = (CollectEntry_s *)entry;
  g_unk00ad0bf0 = 0;
  g_unk00ad0bf8 = 0;

  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0 ||
        NuStrICmp(parser->word_buf, "collect") != 0 ||
        NuFParGetWord(parser) == 0) {
      continue;
    }
    entry->id = (i16)CharIDFromName(parser->word_buf);
    if (entry->id == -1) {
      continue;
    }
    if (Collection_FindIndex(entry->id, g_unk00ad0bf4, g_unk00ad0bf0) != -1) {
      CollectionConfigDiagnostic(file, parser->word_buf);
      continue;
    }

    entry->flags &= 0xf8;
    entry->price = 0;
    entry->gold_bricks = 0;
    entry->type = 0;
    entry->area_index = 0xff;
    entry->cheat_code[0] = '\0';

    while (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "story") == 0) {
        entry->type = 1;
      } else if (NuStrICmp(parser->word_buf, "area_complete") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            Area_FindByName(parser->word_buf, &area) != 0) {
          entry->type = 2;
          entry->area_index = (u8)area;
        }
      } else if (NuStrICmp(parser->word_buf, "supercounter_complete") == 0) {
        entry->type = 0xc;
        entry->area_index = (u8)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "all_episodes_complete") == 0) {
        entry->type = 3;
      } else if (NuStrICmp(parser->word_buf, "all_hero_episodes_complete") ==
                 0) {
        entry->type = 4;
      } else if (NuStrICmp(parser->word_buf, "any_hero_episode_complete") ==
                 0) {
        entry->type = 5;
      } else if (NuStrICmp(parser->word_buf, "all_villain_episodes_complete") ==
                 0) {
        entry->type = 6;
      } else if (NuStrICmp(parser->word_buf, "any_villain_episode_complete") ==
                 0) {
        entry->type = 7;
      } else if (NuStrICmp(parser->word_buf, "100_percent") == 0) {
        entry->type = 0xb;
      } else if (NuStrICmp(parser->word_buf, "gold_bricks") == 0) {
        entry->type = 0xa;
        entry->gold_bricks = (u16)abs(NuFParGetInt(parser));
      } else if (NuStrICmp(parser->word_buf, "all_minikits_complete") == 0) {
        entry->type = 8;
      } else if (NuStrICmp(parser->word_buf, "minikit") == 0) {
        entry->type = 9;
      } else if (NuStrICmp(parser->word_buf, "buy_in_shop") == 0) {
        entry->flags |= 2;
        entry->price = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "cheat_code") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) == 6) {
          NuStrCpy(entry->cheat_code, parser->word_buf);
          NuStrUpr(entry->cheat_code, entry->cheat_code);
        }
      } else if (NuStrICmp(parser->word_buf, "debug") == 0 ||
                 NuStrICmp(parser->word_buf, "debug_only") == 0) {
        entry->flags |= 1;
      }
    }
    if ((entry->type != 0 || (entry->flags & 2) != 0) && entry->type != 0xb) {
      entry->flags |= 4;
      ++g_unk00ad0bf8;
    }
    if ((entry->flags & 1) == 0) {
      ++entry;
      ++g_unk00ad0bf0;
    }
  }
  NuFParDestroy(parser);
  if (g_unk00ad0bf0 > 0) {
    buffer->void_ptr = entry;
  } else {
    g_unk00ad0bf4 = 0;
    CollectionConfigDiagnostic(file);
  }
}

struct Unk640420View {
  CollectEntry_s *list; // 0x00
  u16 count_x;          // 0x04
  u16 count_y;          // 0x06
  void *p8;             // 0x08
  void *pc;             // 0x0c
  f32 f10;              // 0x10
  u16 w14;              // 0x14
  u8 b16;               // 0x16
};

// STUB: LEGOBATMAN 0x00640420
void Collection_Init(void *a, void *b, Unk640420View *c, u16 count, f32 f) {
  i32 i;
  i32 n;
  c->f10 = f;
  c->list = g_unk00ad0bf4;
  c->b16 &= ~1;
  c->pc = a;
  c->count_x = count;
  n = g_unk00ad0bf0;
  c->p8 = b;
  c->count_y = n;
  c->w14 = n;
  for (i = 0; i < c->count_y; i++) {
    GCDataList[c->list[i].id].s1c8 = (u16)i;
  }
}

// from saga-pc legoapi/collection.cpp
// FUNCTION: LEGOBATMAN 0x00640700
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y) {
  i32 i;

  for (i = 0; i < collection->count_y; i++) {
    if (collection->list[i].id == id) {
      *x = ((float *)&collection->list[i].cheat_code[8])[0];
      *y = ((float *)&collection->list[i].cheat_code[8])[1];
      return;
    }
  }
}

struct AreaSaveView {
  char pad0[3];
  u8 b3;
  char pad4[8];
};
struct Rec6 {
  char pad0[4];
  u8 b4;
  char pad5;
};
struct CompletionView {
  char pad0[2];
  u8 b2;
};
extern "C" i32 FUN_00648e40(u8 mask, i32 *total);
extern "C" i32 AreaCheck_006477f0(char *p, u32 mask);
extern "C" i32 Game_100PercentComplete();
extern u8 *Game_CharacterSave;
extern AreaSaveView *Game_AreaSave;
extern CompletionView *Game_CompletionSave;
extern i32 g_unk00ab096c;
extern Rec6 *g_unk00ab09b0;
extern i32 g_unk00ab09b4;

// STUB: LEGOBATMAN 0x00640760
COLLECTID *Collection_GetUnlocked(i32 id) {
  i32 total;
  i32 idx;
  i32 n;
  CollectEntry_s *list;
  COLLECTID *e;
  i32 r;
  n = g_unk00ad0bf0;
  list = g_unk00ad0bf4;
  idx = Collection_FindIndex(id, list, n);
  if (idx == -1) {
    return 0;
  }
  if (Game_CharacterSave && (Game_CharacterSave[id] & 2)) {
    return (COLLECTID *)g_unk00ad0bf4 + idx;
  }
  e = (COLLECTID *)list + idx;
  switch (e->type) {
  case 0:
    return (COLLECTID *)g_unk00ad0bf4 + idx;
  case 2: {
    i32 a = (signed char)e->area_index;
    if (a == -1) {
      return 0;
    }
    r = Game_AreaSave[a].b3;
    break;
  }
  case 3: {
    i32 a = (signed char)e->area_index;
    if (g_unk00ab096c == 0 || g_unk00ab09b0 == 0 || a >= g_unk00ab09b4) {
      return (COLLECTID *)g_unk00ad0bf4 + idx;
    }
    r = g_unk00ab09b0[a].b4 & 1;
    break;
  }
  case 4:
    if (FUN_00648e40(0, &total) != total) {
      return 0;
    }
    return (COLLECTID *)g_unk00ad0bf4 + idx;
  case 5:
    if (FUN_00648e40(1, &total) != total) {
      return 0;
    }
    return (COLLECTID *)g_unk00ad0bf4 + idx;
  case 6:
    if (FUN_00648e40(1, 0) <= 0) {
      return 0;
    }
    return (COLLECTID *)g_unk00ad0bf4 + idx;
  case 7:
    if (FUN_00648e40(2, &total) != total) {
      return 0;
    }
    return (COLLECTID *)g_unk00ad0bf4 + idx;
  case 8:
    if (FUN_00648e40(2, 0) <= 0) {
      return 0;
    }
    return (COLLECTID *)g_unk00ad0bf4 + idx;
  case 9:
    r = AreaCheck_006477f0((char *)Game_AreaSave, 0);
    break;
  case 11:
    if (Game_CompletionSave == 0) {
      return 0;
    }
    if ((u16)Game_CompletionSave->b2 < e->gold_bricks) {
      return 0;
    }
    return (COLLECTID *)g_unk00ad0bf4 + idx;
  case 12:
    r = Game_100PercentComplete();
    break;
  default:
    return 0;
  }
  if (r == 0) {
    return 0;
  }
  return (COLLECTID *)g_unk00ad0bf4 + idx;
}
