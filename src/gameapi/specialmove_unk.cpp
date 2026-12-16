// gameapi/specialmove_unk.cpp: SpecialMove_* (Mac); file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0062ddd0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0062de70
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0062de80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// 0x9c bytes per special move; only the phase byte is evidenced.
struct SPECIALMOVE_s {
  u8 pad00[0x77];
  u8 layer_bits; // 0x77
  u8 pad78[0x98 - 0x78];
  i8 next_phase; // 0x98, -1 = single phase
  u8 pad99[0x9c - 0x99];
};

// GLOBAL: LEGOBATMAN 0x00acd800
extern SPECIALMOVE_s *SpecialMoves;

// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;

// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 LEGOCONTEXT_SPECIALMOVE2;

// FUNCTION: LEGOBATMAN 0x0062dea0
i32 SpecialMove_HasNextPhase(GameObject_s *object) {
  if (LEGOCONTEXT_SPECIALMOVE != -1 &&
      object->b9db == LEGOCONTEXT_SPECIALMOVE &&
      SpecialMoves[object->special_move].next_phase > 0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062dee0
i32 SpecialMove_IsInMultiPhase(GameObject_s *object) {
  if (object != 0 &&
      (object->b9db == LEGOCONTEXT_SPECIALMOVE ||
       object->b9db == LEGOCONTEXT_SPECIALMOVE2) &&
      object->special_move != -1 &&
      SpecialMoves[object->special_move].next_phase != -1)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062df30
void SpecialMove_AdjustLayerBits(GameObject_s *object, u32 &bits) {
  if (object == 0)
    return;
  if ((LEGOCONTEXT_SPECIALMOVE != -1 &&
       object->b9db == LEGOCONTEXT_SPECIALMOVE) ||
      (LEGOCONTEXT_SPECIALMOVE2 != -1 &&
       object->b9db == LEGOCONTEXT_SPECIALMOVE2))
    bits |= SpecialMoves[object->special_move].layer_bits;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_specialmove_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

typedef struct nufpar_s {
  u32 pad0[0x90c / 4];
  char *line_buf;
  char *word_buf; // 0x910
} NUFPAR;

typedef struct GCDATA_s {
  u8 pad0[0x13c];
  u32 flags13c;
  u8 pad140[0x22b - 0x140];
  i8 weapon22b;
  u8 pad22c[0x240 - 0x22c];
} GCDATA;

extern i32 CHARCOUNT;
extern GCDATA *GCDataList;
i32 NuFParGetWord(NUFPAR *parser);
i32 NuStrICmp(const char *a, const char *b);
i32 CharIDFromName(char *name);
i32 CharVariant_Find(char *name);
i32 ActionFromName(char *name);

// STUB: LEGOBATMAN 0x0062df90
void SpecialMove_ConfigParticipant(NUFPAR *parser, u32 *bits, i16 *action,
                                   i16 *move_action) {
  i32 character = -1;
  i32 variant = -1;
  u8 except = 0;
  u8 all = 0;
  u8 boys = 0;
  u8 girls = 0;
  i32 i;
  while (NuFParGetWord(parser)) {
    if (NuStrICmp(parser->word_buf, "except") == 0) {
      except = 1;
    } else if (NuStrICmp(parser->word_buf, "character") == 0) {
      if (NuFParGetWord(parser))
        character = CharIDFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "variant") == 0) {
      if (NuFParGetWord(parser))
        variant = CharVariant_Find(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "moveaction") == 0) {
      if (NuFParGetWord(parser))
        *move_action = ActionFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "action") == 0) {
      if (NuFParGetWord(parser))
        *action = ActionFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "all") == 0) {
      all = 1;
    } else if (NuStrICmp(parser->word_buf, "All_Girls") == 0) {
      girls = 1;
    } else if (NuStrICmp(parser->word_buf, "All_Boys") == 0) {
      boys = 1;
    }
  }
  if (all) {
    for (i = 0; i < 10; i++)
      bits[i] = (u32)-1;
  }
  if (girls) {
    for (i = 0; i < CHARCOUNT; i++) {
      if (GCDataList[i].flags13c & 0x20000) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
  if (boys) {
    for (i = 0; i < CHARCOUNT; i++) {
      if (!(GCDataList[i].flags13c & 0x20000)) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
  if (character != -1) {
    if (except)
      bits[character / 32] &= ~(1 << (character % 32));
    else
      bits[character / 32] |= (1 << (character % 32));
  }
  if (variant != -1) {
    for (i = 0; i < CHARCOUNT; i++) {
      if (GCDataList[i].weapon22b == variant) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
}

struct SMAnimView_s {
  u8 pad0[4];
  u32 flags4; // 0x04
};
struct SMAnimList_s {
  u8 pad0[8];
  SMAnimView_s **anims; // 0x08
};
struct SMObjView_s {
  u8 pad0[0x50];
  SMAnimList_s *list50; // 0x50
  u8 pad54[0x9db - 0x54];
  i8 b9db;
  u8 pad9dc[2];
  i8 move9de; // 0x9de
};
struct SMMoveView_s {
  i16 anim; // 0x00
  u8 pad2[0x9c - 2];
};

struct SMObjView2_s {
  u8 pad0[0x39];
  u8 b39;
  u8 pad3a[6];
  u16 w40;
  u8 pad42[0x50 - 0x42];
  struct SMList2_s *list50;
  u8 pad54[0x9db - 0x54];
  i8 b9db;
  u8 pad9dc[2];
  i8 move9de;
};
struct SMList2_s {
  u8 pad0[8];
  SMAnimView_s **anims;
  i32 *c;
};
struct SMMove2_s {
  u16 w0;
  u8 pad2[2];
  i16 anim;
  u8 pad6[0x9c - 6];
};
extern i32 g_unk00960528;

// STUB: LEGOBATMAN 0x0062eed0
u32 FUN_0062eed0(SMObjView2_s *obj) {
  if (obj != 0 && obj->b9db == g_unk00960528) {
    SMMove2_s *m = (SMMove2_s *)((char *)SpecialMoves + obj->move9de * 0x9c);
    i32 a = m->anim;
    if (a != -1) {
      SMList2_s *l = obj->list50;
      if (l->c[a] != 0) {
        if (obj->b39 != 0) {
          u16 w = obj->w40;
          if ((i16)w != a && w != m->w0)
            return 0;
        }
        return l->anims[a]->flags4 & 2;
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0062ef40
static i32 SpecialMove_AnimFlag2(SMObjView_s *obj) {
  if (LEGOCONTEXT_SPECIALMOVE != -1 && obj != 0 &&
      obj->b9db == LEGOCONTEXT_SPECIALMOVE) {
    i32 a = ((SMMoveView_s *)SpecialMoves)[obj->move9de].anim;
    return obj->list50->anims[a]->flags4 & 2;
  }
  return 0;
}

struct SMShortView_s {
  i16 value;
  char pad2[0x9c - 2];
};

extern i32 g_unk0096052c;
struct SMObj0062f070 {
  char pad0[0x42];
  u16 w42;
  char pad44[0x9a8 - 0x44];
  SMObj0062f070 *p9a8;
  char pad9ac[0x9d0 - 0x9ac];
  u16 w9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[2];
  i8 b9de;
  char pad9df[0x9e4 - 0x9df];
  u32 f9e4;
};
struct SMMove0062f070 {
  u16 w0;
  u16 w2;
  u16 w4;
  u16 w6;
  char pad8[0x9c - 8];
};

struct SMObj0062ef90 {
  char pad0[8];
  char packet[0x9a8 - 8];
  SMObj0062f070 *p9a8;
  char pad9ac[0x9db - 0x9ac];
  i8 b9db;
  char pad9dc[2];
  i8 b9de;
  char pad9df[0x9e4 - 0x9df];
  u32 f9e4;
};
extern f32 *AnimPlaying(void *packet, i32 animation, i32 target, i32 source);

// FUNCTION: LEGOBATMAN 0x0062ef90
f32 *__fastcall FUN_0062ef90(SMObj0062ef90 *obj) {
  if (obj != 0 && g_unk00960528 != -1) {
    if (g_unk0096052c != -1) {
      if (obj->b9db == g_unk00960528) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        if (obj->f9e4 & 0x400) {
          return AnimPlaying(obj->packet, (i16)m->w4, 1, 1);
        }
        return AnimPlaying(obj->packet, (i16)m->w0, 1, 1);
      } else if (obj->b9db == g_unk0096052c) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        u16 v = m->w6;
        if ((i16)v != -1 && (obj->p9a8->f9e4 & 0x400)) {
          return AnimPlaying(obj->packet, (i16)v, 1, 1);
        }
        return AnimPlaying(obj->packet, (i16)m->w2, 1, 1);
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0062f070
void SpecialMove_PickAnim_0062f070(SMObj0062f070 *obj) {
  if (obj != 0 && g_unk00960528 != -1) {
    if (g_unk0096052c != -1) {
      if (obj->b9db == g_unk00960528) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        if (obj->f9e4 & 0x400) {
          obj->w42 = m->w4;
        } else {
          obj->w42 = m->w0;
        }
      } else if (obj->b9db == g_unk0096052c) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        if (obj->p9a8->f9e4 & 0x400) {
          u16 v = m->w6;
          if (v != 0xffff) {
            obj->w42 = v;
            obj->w9d0 = v;
            return;
          }
        }
        u16 a = m->w2;
        obj->w42 = a;
        u16 b = a;
        obj->w9d0 = b;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062f130
i32 FUN_0062f130(i32 idx) {
  if (idx != -1) {
    return ((SMShortView_s *)SpecialMoves)[idx].value;
  }
  return -1;
}

struct SMFloatView_s {
  char pad0[0x70];
  f32 value;
  char pad74[0x9c - 0x74];
};

// FUNCTION: LEGOBATMAN 0x0062f170
f32 FUN_0062f170(i32 idx) {
  if (idx != -1) {
    return ((SMFloatView_s *)SpecialMoves)[idx].value;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;

extern i32 g_unk0096052c;

// FUNCTION: LEGOBATMAN 0x0062f230
f32 FUN_0062f230(char *obj) {
  if (obj != 0 && (u8)obj[0x9de] != 0xff) {
    char *move = (char *)SpecialMoves + (i8)obj[0x9de] * 0x9c;
    i32 type = (i8)obj[0x9db];
    i32 idx;
    if (type == g_unk00960528) {
      idx = *(i16 *)move;
    } else if (type == g_unk0096052c) {
      idx = *(i16 *)(move + 2);
    } else {
      return 1.0f;
    }
    u8 d = (u8)move[0x99];
    if (d != 0) {
      char *anim = (*(char ***)(*(char **)(obj + 0x50) + 8))[idx];
      return (f32)d / (f32)(i8)anim[0xe];
    }
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0062f2b0
u32 FUN_0062f2b0(char *obj) {
  if (obj != 0 && *(char *)(obj + 0x9db) == g_unk00960528 &&
      *(u8 *)(obj + 0x9de) != 0xff) {
    return (*(u32 *)(obj + 0x9e4) >> 10) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f2e0
u32 FUN_0062f2e0(i32 idx, u32 mask) {
  if (idx != -1) {
    if (mask != 0) {
      return *(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & mask;
    }
    return *(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74);
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 g_unk0096052c;

extern i32 nbaddies_can_see_players;
extern u16 g_unk00936530;
extern i32 g_unk009ca8a8;
struct WorldInfo0062f320 {
  char pad0[0x12c];
  i32 f12c;
};

// FUNCTION: LEGOBATMAN 0x0062f320
i32 SpecialMove_CanUse_0062f320(i32 idx, char *obj, char *player, u32 flags) {
  if (idx != -1) {
    u32 mf = *(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74);
    if ((mf & 0x40) && nbaddies_can_see_players > 1) {
      return 0;
    }
    if ((mf ^ flags) & 0x600) {
      return 0;
    }
    WorldInfo0062f320 *w = (WorldInfo0062f320 *)WorldInfo_CurrentlyActive();
    if (!(*(u16 *)(player + 0x15b0) == g_unk00936530 && w != 0 &&
          w->f12c == g_unk009ca8a8 && !(*(f32 *)(player + 0x1534) > 0.0f) &&
          !(*(u32 *)(player + 0x1410) & 0x4000000))) {
      if (*(u32 *)(player + 0x140c) & 0x80000000) {
        if (!(*(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & 0x1000)) {
          return 0;
        }
      }
    }
    if (*(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & 0x800) {
      if (*(u8 *)(obj + 0x1fc) & 0x80) {
        return 0;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f3e0
i32 FUN_0062f3e0(char *obj) {
  if (obj != 0 && *(char *)(obj + 0x9db) == g_unk0096052c &&
      *(u8 *)(obj + 0x9de) != 0xff) {
    if (*(u16 *)((char *)SpecialMoves + *(char *)(obj + 0x9de) * 0x9c + 0x74) &
        0x20)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f420
extern i32 g_unk00acd804;

void FUN_0062f420(i32 idx, char *obj, f32 *out) {
  if (obj != 0 && out != 0 && idx >= 0 && idx < g_unk00acd804) {
    f32 s = FUN_0062f170(idx);
    u16 a = *(u16 *)(obj + 0x5a);
    out[0] = NuSinApprox(a) * s;
    out[1] = 0.0f;
    out[2] = NuSinApprox(*(u16 *)(obj + 0x5a) + 0x4000) * s;
  }
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern u32 g_unk009623b4;
extern u32 g_unk00aca1f0;
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
i32 NewRayCastScaleYMask(nuvec_s *, nuvec_s *, f32, f32, i32, u32);

// STUB: LEGOBATMAN 0x0062f480
static i32 FUN_0062f480(char *obj, char *other) {
  f32 a[3];
  f32 d[3];
  a[0] = *(f32 *)(obj + 0x5c);
  a[1] = *(f32 *)(obj + 0x1528) * *(f32 *)(obj + 0xa8) + *(f32 *)(obj + 0x60);
  a[2] = *(f32 *)(obj + 0x64);
  if (NuVecDist((nuvec_s *)(other + 0x5c), (nuvec_s *)(obj + 0x5c),
                (nuvec_s *)d) != 0.0f) {
    if (NewRayCastScaleYMask((nuvec_s *)a, (nuvec_s *)d, 0.0f, 1.0f, 0,
                             g_unk00aca1f0 | g_unk009623b4 | 0x5f)) {
      return 1;
    }
  }
  return 0;
}

extern i32 g_unk0096561c;
extern f32 g_unk00965620;
extern i32 g_unk00ac745c;
void ScoreMultiplier_IncrementMultiplier(void *object, i32 amount, i32 max,
                                         f32 time);
void ScoreMultiplier_DrawGameMessage(void *a, void *b);
i32 Player_HasInvincibility(void *object);
void ObjHitObj(void *a, void *target, i32 damage, i32 b, i32 c, i32 context);
void FUN_00636890(void *pos, i32 d, i32 type, i32 b, i32 e);

// STUB: LEGOBATMAN 0x0062fb60
static void FUN_0062fb60(char *obj) {
  i32 m = *(char *)(obj + 0x9de);
  if (m != -1) {
    u32 f = *(u8 *)((char *)SpecialMoves + m * 0x9c + 0x74);
    f &= 0x10;
    if (f != 0) {
      g_unk00ac745c = 1;
    }
  }
  char *p = *(char **)(obj + 0x9a8);
  u8 t = *(u8 *)((char *)SpecialMoves + *(char *)(obj + 0x9de) * 0x9c + 0x98);
  i32 score = (t != 0xff ? 0x5a : 0) + 10;
  if (p != 0 && *(u8 *)(*(char **)(p + 0xb88) + 0xa) > 1) {
    ScoreMultiplier_IncrementMultiplier(p, 1, g_unk0096561c, g_unk00965620);
    ScoreMultiplier_DrawGameMessage(p, obj);
  }
  i32 dmg;
  if ((*(u8 *)(*(char **)(obj + 0x9a8) + 0x1fc) & 0x80) &&
      Player_HasInvincibility(*(char **)(obj + 0x9a8))) {
    dmg = 1;
  } else {
    dmg = -1;
  }
  ObjHitObj(*(char **)(obj + 0x9a8), obj, dmg, 0x1000, 0, 1);
  if (score > 0) {
    FUN_00636890(obj + 0x80, -1, score, 0, 1);
  }
}

// STUB: LEGOBATMAN 0x0062fc50
i32 FUN_0062fc50(char *obj) {
  if (g_unk00960528 != -1 && *(char *)(obj + 0x9db) == g_unk00960528 &&
      *(char *)(obj + 0x9de) != -1 && *(char **)(obj + 0x9a8) != 0 &&
      g_unk0096052c != -1 &&
      *(char *)(*(char **)(obj + 0x9a8) + 0x9db) == g_unk0096052c) {
    i32 m = *(char *)(obj + 0x9de);
    if (m != -1) {
      u32 f = *(u8 *)((char *)SpecialMoves + m * 0x9c + 0x74) & 4;
      if (f != 0) {
        FUN_0062fb60(obj);
      }
    }
    char *other = *(char **)(obj + 0x9a8);
    if (other != 0) {
      *(char *)(other + 0x9db) = -1;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062fce0
void FUN_0062fce0(char *obj) {
  char *other;
  if ((g_unk00960528 != -1 && *(char *)(obj + 0x9db) == g_unk00960528 &&
       *(char *)(obj + 0x9de) != -1) ||
      (g_unk0096052c != -1 && *(char *)(obj + 0x9db) == g_unk0096052c)) {
    *(char *)(obj + 0x9db) = -1;
    other = *(char **)(obj + 0x9a8);
    if (other != 0) {
      if ((g_unk00960528 != -1 && *(char *)(other + 0x9db) == g_unk00960528 &&
           *(char *)(other + 0x9de) != -1) ||
          (g_unk0096052c != -1 && *(char *)(other + 0x9db) == g_unk0096052c)) {
        *(char *)(other + 0x9db) = -1;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006302c0
void FUN_006302c0(char *obj, f32 *out) {
  char *other = *(char **)(obj + 0x9a8);
  if (other != 0) {
    nuvec_s v;
    NuVecSub(&v, (nuvec_s *)(other + 0x5c), (nuvec_s *)(obj + 0x5c));
    if (*(char *)(other + 0x9db) == g_unk00960528 &&
        *(char **)(other + 0x9a8) == obj) {
      out[1] = v.y;
    } else {
      out[1] = 0.0f;
    }
  }
}
