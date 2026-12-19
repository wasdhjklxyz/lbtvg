// batman/, file unknown: gizmo flow actions (0x00483e20).

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "worldinfo_unk.h"
#include <stddef.h>

struct GIZFLOW_s;
struct FLOWBOX_s;

struct GIZMOSYS_s;
struct GIZFLOW_s {
  GIZMOSYS_s *gizmo_sys; // 0x00
};

struct GIZOBSTACLE_s {
  u8 pad0[0xc8];
  u32 flags_c8_lo : 13;
  u32 stay_open : 1; // 0xc8 bit 13
  u32 stay_shut : 1; // 0xc8 bit 14
  u32 flags_c8_hi : 17;
};

// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
void GizObstacle_JumpToEnd(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayBackwards(GIZOBSTACLE_s *obstacle);

extern nuvec_s v000;
extern WORLDINFO_s *WORLD;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
AISTATE *AIStateFind(char *name, AISCRIPT *script);
i32 CharIDFromName(char *name);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// from saga-pc legogame/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x00483070
void GizAction_SetAIState(GIZFLOW_s *unused0, FLOWBOX_s *unused1, char **params,
                          int count) {
  i32 index;
  i32 object_index;
  f32 range_squared = 0.0f;
  i32 type_count = 0;
  i32 matching_type = 0;
  nuvec_s origin = v000;
  GameObject_s *named_object = NULL;
  char *state_name = NULL;
  i32 types[10];
  for (index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "Character");
    if (value != NULL) {
      named_object = GetNamedGameObject(WORLD->aiSys2bf8, value + 10);
    }
    if ((value = NuStrIStr(params[index], "range")) != NULL) {
      value += NuStrLen("range") + 1;
      range_squared = NuAToF(value);
      range_squared *= range_squared;
    } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
      value += NuStrLen("type") + 1;
      i32 global_type = CharIDFromName(value);
      if (global_type != -1) {
        types[type_count++] = global_type;
      }
    } else if ((value = NuStrIStr(params[index], "State")) != NULL) {
      state_name = value + NuStrLen("State") + 1;
    }
  }

  if (state_name == NULL || (type_count <= 0 && !(range_squared > 0.0f))) {
    if (named_object != NULL) {
      ((AISCRIPTPROCESS_s *)named_object->process290)->next_state = AIStateFind(
          state_name, ((AISCRIPTPROCESS_s *)named_object->process290)->script);
    }
    return;
  }
  if (named_object != NULL) {
    origin = named_object->v80;
  }
  for (object_index = 0; object_index < HIGHGAMEOBJECT; ++object_index) {
    nuvec_s difference;
    f32 distance_squared;
    i32 type_index;
    GameObject_s *object;
    if ((Obj[object_index].flags1fc & 1) == 0 ||
        (Obj[object_index].flags1fc & 0x1000) == 0 ||
        (Obj[object_index].flags1f8 & 0x400) == 0) {
      continue;
    }
    object = &Obj[object_index];
    NuVecSub(&difference, &origin, &object->position);
    distance_squared = difference.x * difference.x +
                       difference.y * difference.y +
                       difference.z * difference.z;
    if (type_count != 0) {
      for (type_index = 0; type_index < type_count; ++type_index) {
        if (object->type15b0 == types[type_index]) {
          matching_type = 1;
        }
      }
      if (matching_type != 0 && range_squared > distance_squared) {
        ((AISCRIPTPROCESS_s *)object->process290)->next_state =
            AIStateFind(state_name, ((AISCRIPTPROCESS_s *)object->p4)->script);
      }
    } else if (range_squared > distance_squared) {
      ((AISCRIPTPROCESS_s *)object->process290)->next_state = AIStateFind(
          state_name, ((AISCRIPTPROCESS_s *)object->process290)->script);
    }
  }
}

struct LEVELDATA_s483510 {
  char pad0[0x62];
  i16 idx;
};
LEVELDATA_s483510 *Level_FindByName(char *name, i32 *idx_out);
void *NewCutScene(void *a, void *cutscene_sys, char *name, i32 b);
void FUN_0060efc0(i32 idx);
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x00483510
void GizActions_FreeplayLevel(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                              char **params, int count) {
  LEVELDATA_s483510 *level = 0;
  LEVELDATA_s483510 *freeplay_level = 0;
  char *cutscene = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "freeplay_level=");
    if (value != 0) {
      value += NuStrLen("freeplay_level=");
      freeplay_level = Level_FindByName(value, 0);
    } else if ((value = NuStrIStr(params[index], "level=")) != 0) {
      value += NuStrLen("level=");
      level = Level_FindByName(value, 0);
    } else if ((value = NuStrIStr(params[index], "cutscene=")) != 0) {
      cutscene = value + NuStrLen("cutscene=");
    }
  }
  if (FreePlay == 0 && cutscene != 0 &&
      NewCutScene(0, *(void **)((u8 *)WORLD + 0x2af0), cutscene, 0) != 0)
    return;
  if (netclient == 0) {
    if (FreePlay != 0 && freeplay_level != 0) {
      FUN_0060efc0(freeplay_level->idx);
      return;
    }
    if (level != 0)
      FUN_0060efc0(level->idx);
  }
}

// from saga legoapi/gizmo/gizmos/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x00483750
void GizActions_PlayObstacle(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                             int count) {
  i32 forwards = 1;
  i32 snap = 0;
  i32 stay_open = 0;
  char *name = 0;
  i32 stay_shut = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "Name");
    if (value != 0) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[index], "BACKWARD") == 0) {
      forwards = 0;
    } else if (NuStrICmp(params[index], "FORWARD") == 0) {
      forwards = 1;
    } else if (NuStrICmp(params[index], "SNAP") == 0) {
      snap = 1;
    } else if (NuStrICmp(params[index], "STAYOPEN") == 0) {
      stay_open = 1;
    } else if (NuStrICmp(params[index], "STAYSHUT") == 0) {
      stay_shut = 1;
    }
  }
  if (name == 0)
    return;
  GIZMO_s *gizmo =
      GizmoFindByName(flow->gizmo_sys, obstacle_gizmotype_id, name);
  GIZOBSTACLE_s *obstacle = gizmo != 0 ? (GIZOBSTACLE_s *)gizmo->object : 0;
  if (obstacle == 0)
    return;
  if (forwards != 0) {
    if (snap != 0)
      GizObstacle_JumpToEnd(obstacle);
    else
      GizObstacle_PlayForwards(obstacle);
  } else if (snap != 0) {
    GizObstacle_JumpToStart(obstacle);
  } else {
    GizObstacle_PlayBackwards(obstacle);
  }
  obstacle->stay_open = stay_open;
  obstacle->stay_shut = stay_shut;
}

void PlayRadio(char *special, char *blowup, i32 loop);

struct GAMEANIMSET_s;
struct GIZSPECIAL_s {
  u8 pad0[0x20];
  GAMEANIMSET_s *anim_set; // 0x20
};
extern i32 gizspecial_gizmotype_id;
void GameAnimSet_JumpToStart(GAMEANIMSET_s *set);
void GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);
void GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 a);

// FUNCTION: LEGOBATMAN 0x00483ae0
// from saga-pc legogame/gizactions.cpp
void GizActions_PlaySpecial(GIZFLOW_s *flow, FLOWBOX_s *unused, char **params,
                            i32 count) {
  i32 i;
  char *name = NULL;
  i32 forward = 1;
  i32 snap = 0;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "Name");
    if (value != NULL) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
      forward = 0;
    } else if (NuStrICmp(params[i], "FORWARD") == 0) {
      forward = 1;
    } else if (NuStrICmp(params[i], "SNAP") == 0) {
      snap = 1;
    }
  }
  if (name != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(flow->gizmo_sys, gizspecial_gizmotype_id, name);
    if (gizmo != NULL) {
      GIZSPECIAL_s *special = (GIZSPECIAL_s *)gizmo->object;
      if (special != NULL) {
        if (forward != 0) {
          if (snap != 0) {
            GameAnimSet_JumpToEnd(special->anim_set);
          } else {
            GameAnimSet_Play(special->anim_set, 1.0f, 0);
          }
        } else if (snap != 0) {
          GameAnimSet_JumpToStart(special->anim_set);
        } else {
          GameAnimSet_Play(special->anim_set, -1.0f, 0);
        }
      }
    }
  }
}

extern i32 force_gizmotype_id;
struct GIZFORCEV {
  u8 pad0[0x28];
  GAMEANIMSET_s *anim_set;
  u8 pad2c[0xa0 - 0x2c];
  u32 runtime_flags;
};
void GizForce_PlayForwards(GIZFORCEV *force);
void GizForce_PlayBackwards(GIZFORCEV *force);

// FUNCTION: LEGOBATMAN 0x00483c90
void GizActions_PlayForce(GIZFLOW_s *flow, FLOWBOX_s *unused, char **params,
                          i32 count) {
  i32 i;
  char *name = NULL;
  i32 forward = 1;
  i32 snap = 0;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "Name");
    if (value != NULL) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
      forward = 0;
    } else if (NuStrICmp(params[i], "FORWARD") == 0) {
      forward = 1;
    } else if (NuStrICmp(params[i], "SNAP") == 0) {
      snap = 1;
    }
  }
  if (name != NULL) {
    GIZMO_s *gizmo = GizmoFindByName(flow->gizmo_sys, force_gizmotype_id, name);
    if (gizmo != NULL) {
      GIZFORCEV *force;
      force = (GIZFORCEV *)gizmo->object;
      if (force != NULL) {
        if (forward != 0) {
          if (snap != 0) {
            force->runtime_flags |= 0x8000;
            GameAnimSet_JumpToEnd(force->anim_set);
          } else {
            GizForce_PlayForwards(force);
          }
        } else if (snap != 0) {
          GameAnimSet_JumpToStart(force->anim_set);
        } else {
          GizForce_PlayBackwards(force);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00483e20
void GizActions_PlayRadio(GIZFLOW_s *flow, FLOWBOX_s *box, char **args,
                          int argc) {
  i32 loop = 1;
  char *special = 0;
  char *blowup = 0;
  char *s;
  i32 i;
  for (i = 0; i < argc; i++) {
    if ((s = NuStrIStr(args[i], "BlowUp=")))
      blowup = s + NuStrLen("BlowUp=");
    else if ((s = NuStrIStr(args[i], "Special=")))
      special = s + NuStrLen("Special=");
    else if (!NuStrICmp(args[i], "FALSE"))
      loop = 0;
  }
  if (special || blowup)
    PlayRadio(special, blowup, loop);
}

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

struct GIZACTIONDEFN_s;
void SetGizActionDefs(GIZACTIONDEFN_s *defs);
extern GIZACTIONDEFN_s g_gizActionDefs;

struct Unk00487280Player;
extern Unk00487280Player *Player[];
struct Unk483f20ItemTable {
  char pad0[4];
  i32 count;
};
extern Unk483f20ItemTable *g_itemTable;
char *FUN_004025a9(void *world, char *name);
i32 Unk_ItemMaskTest(char *item);
char *Unk_NextItem(char *obj);

// FUNCTION: LEGOBATMAN 0x00483f20
void FUN_00483f20(void *flow, void *box, char **params, i32 count) {
  char *name = 0;
  for (i32 i = 0; i < count; i++) {
    char *s = NuStrIStr(params[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name=");
    }
  }
  char *obj = FUN_004025a9(g_unk00960894, name);
  if (obj != 0) {
    char *pp[2];
    pp[0] = Player[0] ? *(char **)((char *)Player[0] + 0x1144) : 0;
    pp[1] = Player[1] ? *(char **)((char *)Player[1] + 0x1144) : 0;
    *(char **)(obj + 0x8c) = Unk_NextItem(*(char **)(obj + 0x8c));
    i32 n = g_itemTable->count;
    for (i32 k = 1; k < n; k++) {
      i32 mask = Unk_ItemMaskTest(*(char **)(obj + 0x8c));
      char *item = *(char **)(obj + 0x8c);
      i32 isp = item && (item == pp[0] || item == pp[1]);
      u16 w = *(u16 *)(obj + 0xae);
      if ((w == *(u16 *)(item + 0x48) || w == *(u16 *)(item + 0x4a)) && mask &&
          !isp) {
        break;
      }
      *(char **)(obj + 0x8c) = Unk_NextItem(item);
    }
  }
}

int NuSpecialExistsFn(nuhspecial_s *sp);
char *NuSpecialGetInstAnim(nuhspecial_s *sp);
void FUN_00632630(void *list, i32 index, void *special);
void SetEntryFlag1(void *list, i32 index, i32 on);

// STUB: LEGOBATMAN 0x00484c00
void GizActions_SetRailSpecial(void *flow, void *box, char **params,
                               i32 count) {
  char *name = 0;
  i32 player_id = -1;
  char *world = (char *)WorldInfo_CurrentlyActive();
  char jump = 0;
  nuhspecial_s special;
  for (i32 i = 0; i < count; i++) {
    char *s = NuStrIStr(params[i], "playerid");
    if (s != 0) {
      player_id = NuAToI(s + NuStrLen("playerid") + 1);
    } else if ((s = NuStrIStr(params[i], "special")) != 0) {
      i32 len = NuStrLen("special");
      name = s + len + 1;
      void *scene = *(void **)(world + 0x140);
      NuSpecialFind((nugscn_s *)scene, &special, name, 0);
    } else if (NuStrICmp(params[i], "jump") == 0) {
      jump = 1;
    }
  }
  if (player_id != -1) {
    if (name != 0) {
      if (NuSpecialExistsFn(&special)) {
        *(f32 *)(NuSpecialGetInstAnim(&special) + 0x4c) = 1.0f;
        FUN_00632630(*(void **)(world + 0x528c), player_id, &special);
      } else {
        FUN_00632630(*(void **)(world + 0x528c), player_id, 0);
      }
    }
    SetEntryFlag1(*(void **)(world + 0x528c), player_id, jump);
  }
}

char *RtlFindEntryByUserId(u32 user_id);
void FUN_0063fc80(void *o, void *s, i32 id);
void Unk_0063fc20(void *o, void *v);
void Light_SetBit0(void *l, i32 on);

// STUB: LEGOBATMAN 0x00484f20
void GizActions_SetRTL(void *flow, void *box, char **params, i32 count) {
  nuvec_s color;
  i32 id = -1;
  i32 on = 0;
  i32 have_color = 0;
  char *s;
  for (i32 i = 0; i < count; i++) {
    s = NuStrIStr(params[i], "rtl_id");
    if (s != 0) {
      id = NuAToI(s + NuStrLen("rtl_id") + 1);
    } else if ((s = NuStrIStr(params[i], "r=")) != 0) {
      color.x = NuAToF(s + NuStrLen("r") + 1);
      have_color = 1;
    } else if ((s = NuStrIStr(params[i], "g=")) != 0) {
      color.y = NuAToF(s + NuStrLen("g") + 1);
      have_color = 1;
    } else if ((s = NuStrIStr(params[i], "b=")) != 0) {
      color.z = NuAToF(s + NuStrLen("b") + 1);
      have_color = 1;
    } else if (NuStrIStr(params[i], "TRUE") != 0) {
      on = 0;
    } else if (NuStrIStr(params[i], "FALSE") != 0) {
      on = 1;
    }
  }
  if (id != -1) {
    char *e = RtlFindEntryByUserId(id);
    if (e != 0) {
      FUN_0063fc80(g_unk00960894, e, id);
      if (have_color) {
        Unk_0063fc20(e, &color);
      }
      Light_SetBit0(e, on);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00485130
void SetGizActionDefsDefault(void) { SetGizActionDefs(&g_gizActionDefs); }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00486010
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004860d0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004860f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct GAMEANIMOBJ_s {
  GAMEANIMOBJ_s *next; // 0x00
  u32 special[3];      // 0x04, nuhspecial_s
  u8 pad10[0x24 - 0x10];
  void *object_data; // 0x24
};

struct GAMEANIMSET_s {
  u8 pad0[0x24];
  GAMEANIMOBJ_s *objects; // 0x24
};

struct GIZFORCE_s {
  char name[0x10];         // 0x00
  nuvec_s v10;             // 0x10
  nuvec_s position;        // 0x1c
  GAMEANIMSET_s *anim_set; // 0x28
  u32 special2c[3];        // 0x2c, nuhspecial_s
  u8 pad38[0x44 - 0x38];
  f32 f44; // 0x44
  u8 pad48[0x4c - 0x48];
  f32 f4c; // 0x4c
  u8 pad50[0x54 - 0x50];
  f32 f54; // 0x54
  u8 pad58[0x5c - 0x58];
  f32 f5c; // 0x5c
  f32 f60; // 0x60
  f32 f64; // 0x64
  u8 pad68[0x6c - 0x68];
  f32 f6c;     // 0x6c
  f32 f70;     // 0x70
  u32 flags74; // 0x74
  u8 pad78[0x7c - 0x78];
  u8 b7c; // 0x7c
  u8 b7d; // 0x7d
  u8 b7e; // 0x7e
  u8 pad7f[0x82 - 0x7f];
  i16 sfx_process;  // 0x82
  i16 sfx_complete; // 0x84
  i16 sfx_return;   // 0x86
  i16 s88;          // 0x88, resolved in PostLoad when flags bit 10 is set
  u16 score;        // 0x8a
  i16 s8c;          // 0x8c
  i16 s8e;          // 0x8e
  nuvec_s v90;      // 0x90
  f32 f9c;          // 0x9c
  union {
    u32 flags; // 0xa0
    struct {
      u32 active : 1;  // bit 0
      u32 visible : 1; // bit 1
    };
  };
};

struct GIZFORCESYS_s {
  GIZFORCE_s *forces; // 0x00
  void *p4;           // 0x04
  void *p8;           // 0x08
  u16 max;            // 0x0c
  u16 count;          // 0x0e
  u8 pad10[0x14 - 0x10];
  void *pool; // 0x14
  u8 pad18[0x158 - 0x18];
};

typedef struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

// GLOBAL: LEGOBATMAN 0x0093e148
extern i32 GizForceSFX_load_version;
// GLOBAL: LEGOBATMAN 0x009c6f3c
extern WORLDINFO_s *GizForceSFX_worldinfo;
// GLOBAL: LEGOBATMAN 0x009c6f38
extern GIZFORCE_s *GizForceSFX_force;
// GLOBAL: LEGOBATMAN 0x0093e14c
extern NUFPCOMJMP GizForceSFX_ConfigKeywords[];

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, NUFPCOMJMP *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

char *NuSpecialGetName(nuhspecial_s *sp);
i32 GetSfxId(char *name);

#include <string.h>
struct Unk486120View {
  char pad0[0xb8c];
  void *buf;
};

// FUNCTION: LEGOBATMAN 0x00486120
void FUN_00486120(Unk486120View *p) {
  if (p->buf != 0) {
    memset(p->buf, 0, 0x630);
  }
}

// FUNCTION: LEGOBATMAN 0x00486150
static GIZFORCE_s *GizForceFindByNameUnk00486150(WORLDINFO_s *world,
                                                 char *name) {
  GIZFORCESYS_s *system = world->giz_force_sys;
  if (system != 0) {
    GIZFORCE_s *force = system->forces;
    for (i32 i = 0; i < system->count; i++, force++) {
      if (force->anim_set != 0) {
        for (GAMEANIMOBJ_s *object = force->anim_set->objects; object != 0;
             object = object->next) {
          char *special_name =
              NuSpecialGetName((nuhspecial_s *)object->special);
          if (special_name != 0 && NuStrICmp(name, special_name) == 0)
            return force;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004861e0
void GizForceSFX_forcename(NUFPAR *parser) {
  GizForceSFX_force = 0;
  if (NuFParGetWord(parser))
    GizForceSFX_force =
        GizForceFindByNameUnk00486150(GizForceSFX_worldinfo, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00486230
void GizForceSFX_processsfx(NUFPAR *parser) {
  if (GizForceSFX_force != 0 && NuFParGetWord(parser) &&
      GizForceSFX_force->sfx_process == -1)
    GizForceSFX_force->sfx_process = GetSfxId(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00486290
void GizForceSFX_completesfx(NUFPAR *parser) {
  if (GizForceSFX_force != 0 && NuFParGetWord(parser) &&
      GizForceSFX_force->sfx_complete == -1)
    GizForceSFX_force->sfx_complete = GetSfxId(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x004862f0
void GizForceSFX_returnsfx(NUFPAR *parser) {
  if (GizForceSFX_force != 0 && NuFParGetWord(parser) &&
      GizForceSFX_force->sfx_return == -1)
    GizForceSFX_force->sfx_return = GetSfxId(parser->word_buf);
}

// from saga legoapi/gizmos/traps/gizforce.cpp
// FUNCTION: LEGOBATMAN 0x00486350
void GizForceSFX_Configure(WORLDINFO_s *world, char *config) {
  if (GizForceSFX_load_version >= 16 || world == 0 ||
      world->giz_force_sys == 0 || world->giz_force_sys->count == 0)
    return;
  GizForceSFX_force = 0;
  GizForceSFX_worldinfo = world;
  NUFPAR *parser = NuFParCreateMem("ForceSFX", config, 0xffff);
  if (parser == 0)
    return;
  NuFParPushCom(parser, GizForceSFX_ConfigKeywords);
  i32 inside = 0;
  while (NuFParGetLine(parser)) {
    while (NuFParGetWord(parser)) {
      if (inside) {
        if (NuStrICmp(parser->word_buf, "forcesfx_end") == 0) {
          inside = 0;
        } else {
          NuFParInterpretWord(parser);
        }
      } else if (NuStrICmp(parser->word_buf, "forcesfx_start") == 0) {
        inside = 1;
      }
    }
  }
  NuFParPopCom(parser);
  NuFParDestroy(parser);
}

struct GIZTURRET_s;
struct GIZMOBLOWUP_s;

// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;

void GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *pos, i32 a,
                    i32 damage);
void GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 a, i32 b, i32 damage,
                       GameObject_s *obj, i32 c);
f32 NuAToF(char *string);

// from saga legoapi/gizmo/gizmos/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x00484590
void GizActions_HitBlowup(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                          int count) {
  i8 gizmo_type = 0;
  i32 damage = 0;
  char *name = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    } else if (NuStrICmp(params[index], "BLOWUP") == 0) {
      gizmo_type = 0;
    } else if (NuStrICmp(params[index], "TURRET") == 0) {
      gizmo_type = 1;
    } else if ((value = NuStrIStr(params[index], "damage=")) != 0) {
      value += NuStrLen("damage=");
      damage = (i32)NuAToF(value);
    }
  }
  if (name == 0 || damage == 0)
    return;
  switch (gizmo_type) {
  case 0: {
    GIZMO_s *gizmo =
        GizmoFindByName(g_unk00960894->gizmoSys2b0c, blowup_gizmotype_id, name);
    if (gizmo != 0 && gizmo->object != 0)
      GizmoBlowupBlowup((GIZMOBLOWUP_s *)gizmo->object, 1, -1, damage, 0, 1);
    break;
  }
  case 1: {
    GIZMO_s *gizmo =
        GizmoFindByName(g_unk00960894->gizmoSys2b0c, turret_gizmotype_id, name);
    if (gizmo != 0 && gizmo->object != 0)
      GizTurrets_Hit(g_unk00960894, (GIZTURRET_s *)gizmo->object, 0, -1,
                     damage);
    break;
  }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gizactions_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The gizmo callbacks (Mac GizForces_* / GizmoForce_*), named by their
// RegisterGizmo 0x48a620 slot.

#include "leveldata_unk.h"
#include <string.h>

typedef struct GIZFORCEPROGRESS_s {
  u32 a0[4];    // 0x00
  u32 a10[4];   // 0x10
  u32 a20[4];   // 0x20
  u32 a30[4];   // 0x30
  u32 a40[4];   // 0x40
  u32 a50[4];   // 0x50
  u32 a60[4];   // 0x60
  u8 a70[0x40]; // 0x70
} GIZFORCEPROGRESS;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void Unk00604f10(void *parts, i32 visible);
void *Unk00603df0(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
void *Unk00603bc0(variptr_u *buf, variptr_u *buf_end, void *pool,
                  struct GAMEANIMSYS_s *anim_sys);
i16 Unk005de820(void *world, i32 id);

i32 EdFileReadInt();
char EdFileReadChar();
i16 EdFileReadShort();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
void GizmoFileReadGameAnimSet(GAMEANIMSET_s *set, void *world,
                              void (*fn)(GAMEANIMOBJ_s *, u8), u8 version,
                              char *type_name, char *name);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);
int NuSpecialFind(void *scene, nuhspecial_s *out, char *name, i32 a);

// FUNCTION: LEGOBATMAN 0x004864a0
// No Mac symbol; strncpy order (dst, src, size) is the one whose caller
// matches (src before dst loads the argument registers the other way round).
static char *GizForceUnk004864a0(char *dst, char *src, i32 size) {
  i32 i = 0;
  char *ret = dst;
  if (dst == NULL || src == NULL)
    return NULL;
  do {
    if (i++ >= size - 1)
      break;
    char c = *src;
    *dst++ = c;
    src++;
    if (c == '_')
      break;
  } while (*src != 0);
  return ret;
}

// FUNCTION: LEGOBATMAN 0x004864f0
static void GizForceUnk004864f0(GIZFORCE_s *force) {
  char name[0x40];
  if (force == NULL)
    return;
  memset(force->special2c, 0, sizeof(force->special2c));
  if (!(force->flags74 & 0x40))
    return;
  for (GAMEANIMOBJ_s *obj = force->anim_set->objects; obj != NULL;
       obj = obj->next) {
    char *special_name = NuSpecialGetName((nuhspecial_s *)obj->special);
    if (special_name != NULL) {
      memset(name, 0, sizeof(name));
      if (GizForceUnk004864a0(name, special_name, sizeof(name))) {
        NuStrCat(name, "b");
        if (NuSpecialFind(*(void **)obj->special,
                          (nuhspecial_s *)force->special2c, name, 1))
          return;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004865d0
static void edgizforce_ReadAnimSetData(GAMEANIMOBJ_s *object, u8 version) {
  if (object == NULL)
    return;
  u32 fallback[2];
  u16 *data = (u16 *)object->object_data;
  if (data == NULL)
    data = (u16 *)fallback;
  if (version > 8)
    data[0] = EdFileReadShort();
}

// FUNCTION: LEGOBATMAN 0x00486610
i32 GizForces_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
  nuvec_s tmp;
  char sfx_name[64];
  char blowup_name[32];
  u8 version = EdFileReadChar();
  GizForceSFX_load_version = version;
  sys->count = EdFileReadShort();
  if (sys->count == 0)
    return 1;
  GIZFORCE_s *force = sys->forces;
  for (i32 i = 0; i < sys->count; i++, force++) {
    EdFileRead(force->name, 0x10);
    EdFileReadNuVec(&force->v10);
    if (version == 1)
      EdFileReadNuVec(&tmp);
    force->f44 = EdFileReadFloat();
    if (version >= 8)
      force->f4c = EdFileReadFloat();
    force->f54 = EdFileReadFloat();
    if (version == 1) {
      EdFileReadNuVec(&tmp);
      EdFileReadShort();
    }
    force->flags74 = EdFileReadInt();
    if (version <= 12)
      force->flags74 |= 0x800;
    force->b7c = EdFileReadChar();
    if (version >= 11) {
      force->b7d = EdFileReadChar();
      if (version == 11 && force->b7d)
        force->b7d = 1 << (force->b7d - 1);
    }
    force->b7e = EdFileReadChar();
    if (version == 1)
      EdFileReadChar();
    GizmoFileReadGameAnimSet(force->anim_set, world, edgizforce_ReadAnimSetData,
                             version, "GizForce", force->name);
    force->f5c = EdFileReadFloat();
    force->f60 = EdFileReadFloat();
    if (version >= 6)
      force->f64 = EdFileReadFloat();
    if (version >= 7)
      force->f70 = EdFileReadFloat();
    else
      force->f70 = 1.0f;
    if (version >= 3)
      force->f6c = EdFileReadFloat();
    force->s88 = -1;
    if (version >= 4) {
      if (version >= 5) {
        i32 len = EdFileReadChar();
        if (len != 0) {
          EdFileRead(blowup_name, len);
          force->s88 = GizmoBlowupGetNameTableId(blowup_name);
          if (force->s88 != -1)
            force->flags |= 0x400;
        }
      } else {
        force->s88 = EdFileReadShort();
      }
      force->score = EdFileReadShort();
      force->s8c = EdFileReadShort();
      force->s8e = EdFileReadShort();
      EdFileReadNuVec(&force->v90);
    }
    if (version >= 10)
      force->f9c = EdFileReadFloat();
    else if (world->area != NULL && (world->area->flags & 1))
      force->f9c = 12.0f;
    else
      force->f9c = 1.75f;
    force->sfx_process = -1;
    force->sfx_complete = -1;
    force->sfx_return = -1;
    if (version >= 14) {
      if (GizmoFileReadName(sfx_name))
        force->sfx_process = GetSfxId(sfx_name);
      if (GizmoFileReadName(sfx_name))
        force->sfx_complete = GetSfxId(sfx_name);
      if (GizmoFileReadName(sfx_name))
        force->sfx_return = GetSfxId(sfx_name);
    }
    if (version <= 14) {
      force->sfx_process = -1;
      force->sfx_complete = -1;
      force->sfx_return = -1;
    }
    if (force->flags74 & 0x40)
      GizForceUnk004864f0(force);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004869f0
void GizForces_PostLoad(void *world, void *sys_ptr) {
  GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  GIZFORCE_s *force = sys->forces;
  for (i32 i = 0; i < sys->count; i++, force++) {
    if (force->flags & 0x400) {
      force->s88 = Unk005de820(world, force->s88);
      force->flags &= ~0x400;
    }
  }
}

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// FUNCTION: LEGOBATMAN 0x00486a60
void GizForces_AddLevelSfx(void *, void *data, i32 *sfx_ids, i32 *sfx_count,
                           i32 max_sfx) {
  GIZFORCESYS_s *force_sys = static_cast<GIZFORCESYS_s *>(data);
  if (force_sys == NULL) {
    return;
  }
  GIZFORCE_s *force = force_sys->forces;
  for (i32 index = 0; index < force_sys->count; ++index, ++force) {
    if (force->sfx_process != -1) {
      AddLevelSfxFromId(force->sfx_process, sfx_ids, sfx_count, max_sfx);
    }
    if (force->sfx_complete != -1) {
      AddLevelSfxFromId(force->sfx_complete, sfx_ids, sfx_count, max_sfx);
    }
    if (force->sfx_return != -1) {
      AddLevelSfxFromId(force->sfx_return, sfx_ids, sfx_count, max_sfx);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00486b30
void *GizForces_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZFORCESYS_s *sys = (GIZFORCESYS_s *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sizeof(GIZFORCESYS_s));
  sys->max = world->current_level->max_force;
  sys->forces = (GIZFORCE_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                              sys->max * sizeof(GIZFORCE_s));
  sys->p8 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
  sys->p4 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
  sys->pool = Unk00603df0(&world->buf104, &world->bufEnd108, 8,
                          (u16)world->current_level->max_force_objects);
  for (i32 i = 0; i < sys->max; i++)
    sys->forces[i].anim_set = (GAMEANIMSET_s *)Unk00603bc0(
        &world->buf104, &world->bufEnd108, sys->pool, world->game_anim_sys);
  world->giz_force_sys = sys;
  return sys;
}

// FUNCTION: LEGOBATMAN 0x00486c60
void GizForce_SetVisibility(GIZFORCE_s *force, i32 visible) {
  if (force != NULL) {
    Unk00604f10(force->anim_set, visible);
    force->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00486cb0
void GizmoForce_SetVisibility(GIZMO_s *gizmo, i32 visible) {
  if (gizmo != NULL)
    GizForce_SetVisibility((GIZFORCE_s *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x00486d00
nuvec_s *GizmoForce_GetPos(GIZMO_s *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZFORCE_s *)gizmo->object)->position;
  return NULL;
}

i32 NuAtan2D(f32 dx, f32 dy);

struct UnkIdData {
  u8 pad0[2];
  u16 id; // 0x02
};
struct UnkIdNode {
  UnkIdNode *next; // 0x00
  u8 pad4[0x24 - 4];
  UnkIdData *data; // 0x24
};
struct UnkIdOwner {
  u8 pad0[0x24];
  UnkIdNode *head; // 0x24
};
struct UnkIdObj {
  u8 pad0[0x28];
  UnkIdOwner *owner; // 0x28
  u8 pad2c[0xa0 - 0x2c];
  u32 flags; // 0xa0
};
struct UnkIdSrc {
  u8 pad0[0x15b8];
  u16 id; // 0x15b8
};

struct Unk00487280Cam {
  char pad0[0x7c];
  u8 flags;
};
struct Unk00487280World {
  char pad0[0x130];
  Unk00487280Cam *cam;
};
struct Unk00487280Player {
  char pad0[0x1fc];
  u8 flags;
  char pad1fd[0xb64 - 0x1fd];
  i32 b64;
  char padb68[4];
  f32 b6c;
  char padb70[0xb82 - 0xb70];
  u8 b82;
};
extern Unk00487280Player *Player[];
extern Unk00487280Player *PlayerEnd;

struct Unk004870b0Vec {
  f32 x, y, z;
};
struct Unk004870b0Node {
  Unk004870b0Node *next;
  char special[4];
};
struct Unk004870b0Inner {
  char pad0[0x24];
  Unk004870b0Node *list;
};
struct Unk004870b0Obj {
  char pad0[0x28];
  Unk004870b0Inner *inner;
};
extern f32 g_unk00851344;
extern f32 g_unk008515ec;
extern "C" void NuSpecialGetBounds(void *special, Unk004870b0Vec *min,
                                   Unk004870b0Vec *max);

struct Unk487050Obj {
  char pad0[0xa0];
  u8 flags;
};
void GizForce_PlayForwardsFn(Unk487050Obj *o);
void GizForce_PlayBackwardsFn(Unk487050Obj *o);

struct Unk486d20Obj {
  char pad0[0x10];
  int v10, v14, v18;
  int v1c, v20, v24;
  int p28;
  char pad2c[0x3c];
  f32 f68;
};
void FUN_00604320(int a, int *vec, f32 *scale, int z, int s, int one, int one2);

// STUB: LEGOBATMAN 0x00486d20
void FUN_00486d20(Unk486d20Obj *o, int s) {
  int *v = &o->v1c;
  o->f68 = 1.0f;
  v[0] = o->v10;
  v[1] = o->v14;
  v[2] = o->v18;
  FUN_00604320(o->p28, v, &o->f68, 0, s, 1, 1);
}

// STUB: LEGOBATMAN 0x00487050
void FUN_00487050(void *unused, Unk487050Obj *o) {
  if (o != 0) {
    if (o->flags & 0x40) {
      GizForce_PlayBackwardsFn(o);
    } else {
      GizForce_PlayForwardsFn(o);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004870b0
static f32 GizForce_GetHeight(Unk004870b0Obj *o) {
  if (o != 0 && o->inner != 0) {
    f32 lo = g_unk00851344;
    f32 hi = g_unk008515ec;
    for (Unk004870b0Node *n = o->inner->list; n != 0; n = n->next) {
      Unk004870b0Vec mn, mx;
      NuSpecialGetBounds(n->special, &mn, &mx);
      if (mn.y < lo)
        lo = mn.y;
      if (mx.y > hi)
        hi = mx.y;
    }
    return hi - lo;
  }
  return 0.0f;
}

struct GfGroup;
struct GfForce {
  u8 pad0[0x40];
  GfGroup *group;
  u8 pad44[0xa0 - 0x44];
  u32 flags;
};
struct GfGroup {
  GfForce *forces[8];
  f32 height;
  u8 pad24[2];
  u8 count;
};
// STUB: LEGOBATMAN 0x00487180
void GizForce_AddToStack(GfForce *force) {
  if ((force->flags & 0x20) == 0 && force->group != 0 &&
      force->group->count < 8) {
    if (force->group->count != 0) {
      GfForce *previous = force->group->forces[force->group->count - 1];
      force->group->height += GizForce_GetHeight((Unk004870b0Obj *)previous);
    }
    force->group->forces[force->group->count] = force;
    ++force->group->count;
    force->flags |= 0x20;
  }
}

// STUB: LEGOBATMAN 0x004871e0
// does not compile yet: C2065: 'GIZFORCE' : undeclared identifier
#if 0
// from saga-pc legogame/gizforce.cpp
void ForceGroupPop(GIZFORCE *force) {
    if ((force->runtime_flags & GIZFORCE_IN_STACK) != 0 && force->group != NULL && force->group->member_count != 0 &&
        force->group->forces[force->group->member_count - 1] == force) {
        /* Clears slot COUNT (not COUNT-1); count8 aliases combined_height. */
        force->group->slot_words[force->group->member_count] = 0;
        --force->group->member_count;
        if (force->group->member_count != 0) {
            GIZFORCE *top = force->group->forces[force->group->member_count - 1];
            force->group->combined_height -= GizForce_GetHeight(top);
        }
        force->runtime_flags &= ~GIZFORCE_IN_STACK;
        GameAnimSet_SetOffset(force->anim_set, &v000);
    }
}
#endif

// STUB: LEGOBATMAN 0x00487280
i32 FUN_00487280() {
  Unk00487280World *w = (Unk00487280World *)WORLD;
  if (w->cam != 0 && (((Unk00487280World *)WORLD)->cam->flags & 0x40)) {
    return 0;
  }
  Unk00487280Player **pp = Player;
  while ((int)pp < (int)&PlayerEnd) {
    Unk00487280Player *p = *pp;
    if (p != 0 && (p->flags & 0x80) && p->b6c > 0.0f && p->b64 != 0 &&
        p->b82 == 0) {
      return 1;
    }
    pp++;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004874c0
i32 Unk_HasMatchingListId(UnkIdObj *obj, UnkIdSrc *src) {
  if ((obj->flags & 0x100) != 0) {
    u16 id = src->id;
    if ((i16)id != -1) {
      UnkIdNode *node = obj->owner->head;
      while (node != NULL) {
        if (node->data->id == id)
          return 1;
        node = node->next;
      }
    }
  }
  return 0;
}

// from saga legoapi/gizmos/traps/gizforce.cpp
// FUNCTION: LEGOBATMAN 0x00487520
u16 GizForces_AngleToForce(nuvec_s *position, GIZFORCE_s *force) {
  return NuAtan2D(force->position.x - position->x,
                  force->position.z - position->z);
}

struct Unk487630View {
  char pad0[0x9db];
  char f9db;
  char pad9dc[0x1618 - 0x9dc];
  void *f1618;
};

// FUNCTION: LEGOBATMAN 0x00487570
i32 Unk_00487570(char *o) {
  if (o && *(char **)(o + 0x28)) {
    char *p = *(char **)(o + 0x28);
    if (*(u8 *)(o + 0xa0) & 0x40) {
      if (*(i32 *)(p + 0x18) != 0)
        return 0;
    } else if (*(i32 *)(p + 0x18) != 2) {
      return 0;
    }
  }
  return 1;
}

struct Sub004875b0 {
  char pad0[0x18];
  i32 state;
};

struct Giz004875b0 {
  char pad0[0x28];
  Sub004875b0 *sub;
  char pad1[0x4c - 0x2c];
  f32 f4c;
  char pad2[0x74 - 0x50];
  u32 f74;
  char pad3[0xa0 - 0x78];
  u32 fa0;
};

// FUNCTION: LEGOBATMAN 0x004875b0
i32 Giz_Check_004875b0(Giz004875b0 *g) {
  if (g->f74 & 2) {
    return 0;
  }
  if (g->f4c > 0.0f && !(g->fa0 & 0x2000)) {
    return 0;
  }
  if ((g->f74 & 0x40) && !(g->fa0 & 0x800)) {
    return 0;
  }
  if (g->sub == NULL) {
    return 1;
  }
  if (g->fa0 & 0x40) {
    if (g->sub->state != 0) {
      return 0;
    }
  } else if (g->sub->state != 2) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00487630
i32 FUN_00487630(Unk487630View *o, void *p) {
  if (p != 0 && o != 0 && o->f9db == 8 && o->f1618 == p)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00487810
i32 GizForces_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_force;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00487830
void GizForces_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                         void *sys_ptr) {
  GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->forces[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->forces[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x004878b0
char *GizmoForce_GetGizmoName(GIZMO_s *gizmo) {
  return gizmo != NULL ? ((GIZFORCE_s *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x004879f0
char *GizmoForce_GetOutputName(GIZMO_s *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "AtEnd";
  case 1:
    return "NotAtStart";
  case 2:
    return "AtStart";
  case 3:
    return "StackComplete";
  case 4:
    return "StackCompleteInOrder";
  case 5:
    return "Destroyed/Thrown";
  case 6:
    return "Complete";
  case 7:
    return "BeingUsed";
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00487a70
i32 GizmoForce_GetNumOutputs(GIZMO_s *gizmo) { return 8; }

// FUNCTION: LEGOBATMAN 0x00487a80
void *GizForces_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZFORCEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x00487aa0
void GizForces_ClearProgress(void *world, void *progress_ptr) {
  GIZFORCEPROGRESS *progress = (GIZFORCEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->a0, 0xff, sizeof(progress->a0));
    memset(progress->a10, 0xff, sizeof(progress->a10));
    memset(progress->a20, 0, sizeof(progress->a20));
    memset(progress->a30, 0, sizeof(progress->a30));
    memset(progress->a40, 0, sizeof(progress->a40));
    memset(progress->a50, 0, sizeof(progress->a50));
    memset(progress->a60, 0, sizeof(progress->a60));
    memset(progress->a70, -1, sizeof(progress->a70));
  }
}

// GLOBAL: LEGOBATMAN 0x0093e144
i32 force_gizmotype_id = -1;

// STUB: LEGOBATMAN 0x00487ca0
static i32 GizUnk00487ca0(void *giz, i32 world, i32 player) { return 0; }

// FUNCTION: LEGOBATMAN 0x00488710
GIZFORCE_s *GizForces_FindForce(WORLDINFO_s *world, char *name) {
  GIZMO_s *gizmo =
      GizmoFindByName(world->gizmoSys2b0c, force_gizmotype_id, name);
  if (gizmo != NULL)
    return (GIZFORCE_s *)gizmo->object;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00488750
u32 GizForce_TotalScore(void *world) {
  u32 total = 0;
  GIZFORCESYS_s *sys = ((WORLDINFO_s *)world)->giz_force_sys;
  if (sys != NULL) {
    GIZFORCE_s *force = sys->forces;
    if (force != NULL) {
      for (i32 i = 0; i < sys->count; i++, force++)
        total += force->score;
    }
  }
  return total;
}

i32 GizForces_Load(void *world, void *sys);
void GizForces_AddLevelSfx(void *world, void *sys, i32 *sfx_ids, i32 *sfx_count,
                           i32 max_sfx);
void GizForces_Update(void *world, void *sys, f32 dt);
void GizForces_Draw(void *world, void *sys, f32 dt);
i32 GizmoForce_GetOutput(GIZMO_s *gizmo, i32 output, i32 b);
void GizmoForce_Activate(GIZMO_s *gizmo, i32 active);
i32 GizmoForce_ActivateRev(GIZMO_s *gizmo, i32 value, i32 query);
void GizForces_BoltHitPlat(void);
void GizForces_GetBestBoltTarget(void);
void GizForces_BoltHit(void);
void GizForces_StoreProgress(void *world, void *sys, void *progress);
void GizForces_Reset(void *world, void *sys, void *progress);

// FUNCTION: LEGOBATMAN 0x0048a620
ADDGIZMOTYPE *GizForce_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x0093e250
  static char *name = "GizForce";
  // GLOBAL: LEGOBATMAN 0x009c8e90
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZFORCEPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizForces_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizForces_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = GizForces_Update;
  addtype.fns.draw_fn = GizForces_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoForce_GetGizmoName;
  addtype.fns.get_output_fn = GizmoForce_GetOutput;
  addtype.fns.get_output_name_fn = GizmoForce_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoForce_GetNumOutputs;
  addtype.fns.activate_fn = GizmoForce_Activate;
  addtype.fns.activate_rev_fn = GizmoForce_ActivateRev;
  addtype.fns.set_visibility_fn = GizmoForce_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoForce_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)GizForces_BoltHitPlat;
  addtype.fns.get_best_bolt_target_fn = (void *)GizForces_GetBestBoltTarget;
  addtype.fns.bolt_hit_fn = (void *)GizForces_BoltHit;
  addtype.fns.allocate_progress_data_fn = GizForces_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizForces_ClearProgress;
  addtype.fns.store_progress_fn = GizForces_StoreProgress;
  addtype.fns.reset_fn = GizForces_Reset;
  addtype.fns.reserve_buffer_space_fn = GizForces_ReserveBufferSpace;
  addtype.fns.load_fn = GizForces_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizForces_PostLoad;
  addtype.fns.add_level_sfx_fn = GizForces_AddLevelSfx;
  force_gizmotype_id = type_id;
  return &addtype;
}
