// gameapi/gizdig_unk.cpp: dig gizmo sound configuration (GizDigSFX_*);
// file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0063ae60
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0063ae80
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063af20
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063af30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s {
  u8 pad0[0x910];
  char *word_buf; // 0x910
} NUFPAR;

typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

struct GAMEANIMOBJ_s {
  GAMEANIMOBJ_s *next; // 0x00
  u32 special[3];      // 0x04, nuhspecial_s
  void *p10;           // 0x10
  void *p14;           // 0x14
  u8 pad18[0x24 - 0x18];
  void *object_data; // 0x24
};

struct GAMEANIMSET_s {
  u8 pad0[0x18];
  i32 state; // 0x18
  u8 pad1c[0x24 - 0x1c];
  GAMEANIMOBJ_s *objects; // 0x24
};

struct GIZDIG_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  u8 pad1c[0x28 - 0x1c];
  nuvec_s v28;             // 0x28
  GAMEANIMSET_s *anim_set; // 0x34
  void *p38;               // 0x38
  u8 pad3c[0x44 - 0x3c];
  f32 f44; // 0x44
  f32 f48; // 0x48
  f32 f4c; // 0x4c
  u8 pad50[0x58 - 0x50];
  u32 flags58; // 0x58
  u8 pad5c[0x70 - 0x5c];
  u16 u70; // 0x70
  u16 u72; // 0x72
  u16 u74; // 0x74
  u16 u76; // 0x76
  u8 pad78[0x7a - 0x78];
  i16 sfx_process; // 0x7a
  i16 s7c;         // 0x7c, resolved in PostLoad when flags bit 11 is set
  u16 score;       // 0x7e
  i16 s80;         // 0x80
  i16 s82;         // 0x82
  nuvec_s v84;     // 0x84
  f32 f90;         // 0x90
  u8 pad94[0x98 - 0x94];
  u8 b98; // 0x98
  u8 pad99[0x9c - 0x99];
  union {
    u32 flags; // 0x9c
    struct {
      u32 active : 1;  // bit 0
      u32 visible : 1; // bit 1
    };
  };
};

struct GIZDIGSYS_s {
  GIZDIG_s *digs; // 0x00
  void *p4;       // 0x04
  void *p8;       // 0x08
  u16 max;        // 0x0c
  u16 count;      // 0x0e
  u8 pad10[0x14 - 0x10];
  void *pool; // 0x14
  void *p18;  // 0x18
};

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, NUFPCOMJMP *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
char *NuSpecialGetName(nuhspecial_s *sp);
i32 GetSfxId(char *name);

// GLOBAL: LEGOBATMAN 0x009656e0
extern i32 GizDigSFX_load_version;
// GLOBAL: LEGOBATMAN 0x00aced24
extern WORLDINFO_s *GizDigSFX_worldinfo;
// GLOBAL: LEGOBATMAN 0x00aced20
extern GIZDIG_s *GizDigSFX_dig;
// GLOBAL: LEGOBATMAN 0x009656e4
extern NUFPCOMJMP GizDigSFX_ConfigKeywords[];

// FUNCTION: LEGOBATMAN 0x0063af70
static GIZDIG_s *GizDigFindByNameUnk0063af70(WORLDINFO_s *world, char *name) {
  GIZDIGSYS_s *system = world->giz_dig_sys;
  if (system != 0) {
    GIZDIG_s *dig = system->digs;
    for (i32 i = 0; i < system->count; i++, dig++) {
      if (dig->anim_set != 0) {
        for (GAMEANIMOBJ_s *object = dig->anim_set->objects; object != 0;
             object = object->next) {
          char *special_name =
              NuSpecialGetName((nuhspecial_s *)object->special);
          if (special_name != 0 && NuStrICmp(name, special_name) == 0)
            return dig;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063afe0
void GizDigSFX_digname(NUFPAR *parser) {
  GizDigSFX_dig = 0;
  if (NuFParGetWord(parser))
    GizDigSFX_dig =
        GizDigFindByNameUnk0063af70(GizDigSFX_worldinfo, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x0063b020
void GizDigSFX_processsfx(NUFPAR *parser) {
  if (GizDigSFX_dig != 0 && NuFParGetWord(parser) &&
      GizDigSFX_dig->sfx_process == -1)
    GizDigSFX_dig->sfx_process = GetSfxId(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x0063b070
void GizDigSFX_completesfx(NUFPAR *parser) {}

// FUNCTION: LEGOBATMAN 0x0063b080
void GizDigSFX_returnsfx(NUFPAR *parser) {}

// FUNCTION: LEGOBATMAN 0x0063b090
void GizDigSFX_Configure(WORLDINFO_s *world, char *config) {
  if (GizDigSFX_load_version >= 1 || world == 0 || world->giz_dig_sys == 0 ||
      world->giz_dig_sys->count == 0)
    return;
  GizDigSFX_dig = 0;
  GizDigSFX_worldinfo = world;
  NUFPAR *parser = NuFParCreateMem("digSFX", config, 0xffff);
  if (parser == 0)
    return;
  NuFParPushCom(parser, GizDigSFX_ConfigKeywords);
  i32 inside = 0;
  while (NuFParGetLine(parser)) {
    while (NuFParGetWord(parser)) {
      if (inside) {
        if (NuStrICmp(parser->word_buf, "digsfx_end") == 0) {
          inside = 0;
        } else {
          NuFParInterpretWord(parser);
        }
      } else if (NuStrICmp(parser->word_buf, "digsfx_start") == 0) {
        inside = 1;
      }
    }
  }
  NuFParPopCom(parser);
  NuFParDestroy(parser);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gizdig_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The gizmo callbacks (Mac GizDigs_* / GizmoDig_*), named by their
// RegisterGizmo 0x63c750 slot.

#include "../batman/leveldata_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZDIGPROGRESS_s {
  u32 active[4];  // 0x00
  u32 visible[4]; // 0x10
  u32 a20[4];     // 0x20, flags bit 10
  u32 a30[4];     // 0x30, flags bit 12
  u32 a40[4];     // 0x40, flags bit 15
} GIZDIGPROGRESS;

// GLOBAL: LEGOBATMAN 0x009604cc
extern i32 g_unk009604cc; // the dig special move

i32 NuStrLen(const char *s);
int NuStrICmp(const char *a, const char *b);
i32 NuAtan2D(f32 dx, f32 dy);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
void Unk00604f10(void *parts, i32 visible);
void Unk00604b40(GAMEANIMSET_s *parts);
void Unk00603cf0(GAMEANIMSET_s *parts);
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
void GizDigUnk0063b1e0(GIZDIG_s *dig);

// FUNCTION: LEGOBATMAN 0x0063b1a0
static char *CopyUntilUnderscore(const char *src, char *dst, i32 max) {
  char *ret = dst;
  i32 i = 0;
  if (dst == 0 || src == 0) {
    return 0;
  }
  do {
    i32 prev = i;
    i++;
    if (prev >= max - 1) {
      break;
    }
    char c = *src;
    *dst = c;
    dst++;
    src++;
    if (c == '_') {
      break;
    }
  } while (*src != 0);
  return ret;
}

// STUB: LEGOBATMAN 0x0063b1e0
void GizDigUnk0063b1e0(GIZDIG_s *dig) {
  char buf[0x40];
  if (dig != NULL && (*(u8 *)((char *)dig + 0x58) & 0x40)) {
    void **node = *(void ***)(*(char **)((char *)dig + 0x34) + 0x24);
    for (; node != NULL; node = (void **)*node) {
      char *name = NuSpecialGetName((nuhspecial_s *)(node + 1));
      if (name != NULL) {
        memset(buf, 0, 0x40);
        if (CopyUntilUnderscore(name, (char *)buf + 0, 0x40) != NULL) {
          NuStrCat(buf, "");
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063b270
static void edgizdig_ReadAnimSetData(GAMEANIMOBJ_s *object, u8 version) {
  if (object == NULL)
    return;
  u32 fallback[0x33];
  u16 *data = (u16 *)object->object_data;
  if (data == NULL)
    data = (u16 *)fallback;
  data[0] = EdFileReadShort();
}

// FUNCTION: LEGOBATMAN 0x0063b2a0
i32 GizDigs_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  char blowup_name[32];
  char sfx_name[64];
  i32 total = 0;
  u8 version = EdFileReadChar();
  GizDigSFX_load_version = version;
  sys->count = EdFileReadShort();
  if (sys->count != 0) {
    GIZDIG_s *dig = sys->digs;
    for (i32 i = 0; i < sys->count; i++, dig++) {
      EdFileRead(dig->name, 0x10);
      EdFileReadNuVec(&dig->position);
      if (version >= 17)
        EdFileReadNuVec(&dig->v28);
      dig->f44 = EdFileReadFloat();
      dig->flags58 = EdFileReadInt();
      GizmoFileReadGameAnimSet(dig->anim_set, world, edgizdig_ReadAnimSetData,
                               version, "GizDig", dig->name);
      dig->f48 = EdFileReadFloat();
      dig->f4c = EdFileReadFloat();
      dig->s7c = -1;
      i32 len = EdFileReadChar();
      if (len != 0) {
        EdFileRead(blowup_name, len);
        dig->s7c = GizmoBlowupGetNameTableId(blowup_name);
        if (dig->s7c != -1)
          dig->flags |= 0x800;
      }
      dig->score = EdFileReadShort();
      dig->s80 = EdFileReadShort();
      dig->s82 = EdFileReadShort();
      EdFileReadNuVec(&dig->v84);
      dig->f90 = EdFileReadFloat();
      dig->sfx_process = -1;
      if (GizmoFileReadName(sfx_name))
        dig->sfx_process = GetSfxId(sfx_name);
      dig->u74 = EdFileReadShort();
      dig->u76 = EdFileReadShort();
      if (version >= 18)
        dig->u72 = EdFileReadShort();
      if (dig->flags58 & 0x40)
        GizDigUnk0063b1e0(dig);
      dig->b98 = 0;
      dig->p38 = &((void **)sys->p18)[total];
      for (GAMEANIMOBJ_s *obj = dig->anim_set->objects; obj != NULL;
           obj = obj->next) {
        if (obj->p14 != NULL && obj->p10 != NULL) {
          ((void **)dig->p38)[dig->b98] = obj;
          dig->b98++;
          total++;
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0063b4c0
void GizDigs_PostLoad(void *world, void *sys_ptr) {
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  GIZDIG_s *dig = sys->digs;
  for (i32 i = 0; i < sys->count; i++, dig++) {
    if (dig->flags & 0x800) {
      dig->s7c = Unk005de820(world, dig->s7c);
      dig->flags &= ~0x800;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063b520
void GizDigs_AddLevelSfx(void *world, void *sys_ptr, i32 *sfx_ids,
                         i32 *sfx_count, i32 max_sfx) {
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  GIZDIG_s *dig = sys->digs;
  for (i32 i = 0; i < sys->count; i++, dig++) {
    if (dig->sfx_process != -1)
      AddLevelSfxFromId(dig->sfx_process, sfx_ids, sfx_count, max_sfx);
  }
}

// FUNCTION: LEGOBATMAN 0x0063b580
void *GizDigs_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sizeof(GIZDIGSYS_s));
  sys->max = world->current_level->maxdig;
  sys->digs = (GIZDIG_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                          sys->max * sizeof(GIZDIG_s));
  sys->p8 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
  sys->p4 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
  sys->pool = Unk00603df0(&world->buf104, &world->bufEnd108, 0xcc,
                          world->current_level->maxdig_objects);
  sys->p18 = GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x200);
  for (i32 i = 0; i < 128; i++)
    sys->digs[i].anim_set = (GAMEANIMSET_s *)Unk00603bc0(
        &world->buf104, &world->bufEnd108, sys->pool, world->game_anim_sys);
  world->giz_dig_sys = sys;
  return sys;
}

// FUNCTION: LEGOBATMAN 0x0063b660
void GizmoDig_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo == NULL)
    return;
  GIZDIG_s *dig = (GIZDIG_s *)gizmo->object;
  if (active && !dig->active)
    Unk00604b40(dig->anim_set);
  dig->active = active != 0;
  if (active) {
    dig->flags &= ~0x200a0;
    dig->u70 = 0;
    dig->u76 = 0;
    if (dig->flags58 & 8)
      dig->flags &= ~0x400;
    dig->flags &= ~0xf000;
    Unk00603cf0(dig->anim_set);
  }
}

// FUNCTION: LEGOBATMAN 0x0063b6f0
void GizDig_SetVisibility(GIZDIG_s *dig, i32 visible) {
  if (dig != NULL) {
    Unk00604f10(dig->anim_set, visible);
    dig->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0063b730
void GizmoDig_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    GizDig_SetVisibility((GIZDIG_s *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x0063b770
nuvec_s *GizmoDig_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZDIG_s *)gizmo->object)->position;
  return NULL;
}

void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *m, i32 flag);
// FUNCTION: LEGOBATMAN 0x0063b790
void FUN_0063b790(u8 *obj) {
  struct {
    f32 m[16];
  } mtx;
  *(u32 *)(obj + 0x40) = 0;
  *(u32 *)(obj + 0x9c) = (*(u32 *)(obj + 0x9c) & 0xfff4697f) | 3;
  *(f32 *)(obj + 0x6c) = NuSinApprox(0x6000);
  *(u16 *)(obj + 0x76) = 0;
  u8 *a = *(u8 **)(obj + 0x34);
  if (a != NULL) {
    u8 *n = *(u8 **)(a + 0x24);
    while (n != NULL) {
      memset(*(void **)(n + 0x24), 0, 0xcc);
      EvalAnim((nuhspecial_s *)(n + 4), *(f32 *)(n + 0x18), (numtx_s *)&mtx, 1);
      EvalAnim((nuhspecial_s *)(n + 4), *(f32 *)(n + 0x1c), (numtx_s *)&mtx, 1);
      n = *(u8 **)n;
    }
  }
  *(u16 *)(obj + 0x70) = 0;
}

struct FUN_0063b840_fl {
  u32 b0 : 1;
  u32 b1 : 1;
  u32 p2 : 8;
  u32 b10 : 1;
  u32 p11 : 1;
  u32 b12 : 1;
  u32 p13 : 2;
  u32 b15 : 1;
  u32 p16 : 5;
  u32 b21 : 1;
};
struct FUN_0063b840_hdr {
  u8 *objs;
  char pad4[0xa];
  u16 count;
};
// FUNCTION: LEGOBATMAN 0x0063b840
void FUN_0063b840(void *unused, FUN_0063b840_hdr *hdr, u32 *bits) {
  if (hdr == NULL)
    return;
  u8 *obj = hdr->objs;
  u8 *a = *(u8 **)(obj + 0x34);
  u8 *b = *(u8 **)(a + 0x24);
  if (b != NULL)
    *(f32 *)(*(u8 **)(b + 0x24) + 0xc4) = 1.0f;
  for (i32 i = 0; i < hdr->count; i++, obj += 0xa0) {
    FUN_0063b790(obj);
    if (bits != NULL && i < 128) {
      FUN_0063b840_fl *f = (FUN_0063b840_fl *)(obj + 0x9c);
      i32 w = i / 32;
      u32 m = 1 << (i & 31);
      f->b1 = (bits[w + 4] & m) != 0;
      f->b0 = (bits[w] & m) != 0;
      f->b10 = (bits[w + 8] & m) != 0;
      f->b12 = (bits[w + 12] & m) != 0;
      f->b15 = (bits[w + 16] & m) != 0;
      f->b21 = 0;
    }
  }
}

struct Unk0063b970Ctx {
  char pad0[0x47c0];
  struct Unk0063b970Sys *sys;
};
struct Unk0063b970Obj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x194 - 0x8c];
  f32 f194;
  char pad198[0x1a0 - 0x198];
  f32 f1a0;
  char pad1a4[0x1dc - 0x1a4];
  f32 f1dc;
};
struct Unk0063b970Elem {
  char pad0[0x10];
  nuvec_s pos;
  f32 f1c;
};
struct Unk0063b970Elem2 {
  char pad0[0x10];
  nuvec_s pos;
  char pad1c[0x6c - 0x1c];
  f32 f6c;
  u16 h70;
  u16 h72;
  char pad74[0x9c - 0x74];
  u32 flags;
};
struct Unk0063b970Sys {
  Unk0063b970Elem2 *elems;
  char pad4[0xe - 4];
  u16 count;
};
struct Unk0063b970Player {
  char pad0[0x9bc];
  void *p9bc;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
};

extern Unk0063b970Player *Player[8];
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// STUB: LEGOBATMAN 0x0063b970
static Unk0063b970Elem2 *FUN_0063b970(Unk0063b970Obj *obj, Unk0063b970Ctx *ctx,
                                      i32 mode, i32 id) {
  Unk0063b970Elem2 *result = NULL;
  if (ctx->sys == NULL || obj == NULL)
    return NULL;
  f32 hi = obj->f1a0;
  f32 lo = obj->f194;
  nuvec_s vec = obj->pos;
  f32 best = 1000000.0f;
  Unk0063b970Elem2 *e = ctx->sys->elems;
  for (i32 i = 0; i < ctx->sys->count; i++, e++) {
    if (id != -1 && id != e->h72 && id != 2)
      continue;
    if (mode == 3) {
      if (!(e->flags & 2) || !(e->flags & 1) || e->h70 != 0)
        continue;
    } else if (mode != 2) {
      if (!(e->flags & 2) || !(e->flags & 1))
        continue;
      if (mode == 1) {
        if (e->h70 != 0 || g_unk009604cc == -1)
          continue;
        i32 j;
        for (j = 0; j < 8; j++) {
          if (Player[j] != NULL && Player[j]->b9db == g_unk009604cc &&
              Player[j]->p9bc == e)
            break;
        }
        if (j < 8)
          continue;
      }
    }
    f32 r = e->f6c;
    if (lo < e->pos.y - r && hi <= e->pos.y + r) {
      r = obj->f1dc + e->f6c;
      f32 dist = NuVecXZDistSqr(&e->pos, &vec, NULL);
      f32 r2 = r * r;
      if (r2 > dist && best > dist) {
        best = dist;
        result = e;
      }
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x0063bb60
void GizDigs_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->giz_dig_sys == NULL)
    return;
  GIZDIG_s *dig = world->giz_dig_sys->digs;
  for (i32 i = 0; i < world->giz_dig_sys->count; i++, dig++)
    dig->flags &= ~0x200000;
}

struct Unk0063c2e0Data {
  char pad0[2];
  u16 id;
};
struct Unk0063c2e0Node {
  Unk0063c2e0Node *next;
  char pad4[0x20];
  Unk0063c2e0Data *data;
};
struct Unk0063c2e0Anim {
  char pad0[0x24];
  Unk0063c2e0Node *head;
};
struct Unk0063c2e0A {
  char pad0[0x34];
  Unk0063c2e0Anim *anim;
  char pad38[0x9c - 0x38];
  u32 flags;
};
struct Unk0063c2e0B {
  char pad0[0x15b8];
  u16 id;
};

// FUNCTION: LEGOBATMAN 0x0063c2e0
i32 Unk0063c2e0(Unk0063c2e0A *a, Unk0063c2e0B *b) {
  if (a->flags & 0x200) {
    u16 id = b->id;
    if ((i16)id != -1) {
      for (Unk0063c2e0Node *n = a->anim->head; n != 0; n = n->next) {
        if (n->data->id == id) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063c330
i32 GizDigs_AngleTodig(nuvec_s *pos, GIZDIG_s *dig) {
  return NuAtan2D(dig->position.x - pos->x, dig->position.z - pos->z);
}

// FUNCTION: LEGOBATMAN 0x0063c370
i32 GizDig_AnimComplete(GIZDIG_s *dig) {
  if (dig != NULL && dig->anim_set != NULL) {
    if (dig->flags & 0x80) {
      if (dig->anim_set->state != 0)
        return 0;
    } else if (dig->anim_set->state != 2) {
      return 0;
    }
  }
  return 1;
}

struct DigAnimView_s {
  u8 pad0[0x18];
  i32 state; // 0x18
};

struct DigUserView_s {
  u8 pad0[0x34];
  DigAnimView_s *anim_set; // 0x34
  u8 pad38[0x58 - 0x38];
  u32 flags58; // 0x58
  u8 pad5c[0x9c - 0x5c];
  u32 flags9c; // 0x9c
};

// FUNCTION: LEGOBATMAN 0x0063c3a0
i32 GizDig_ObjAnimComplete(DigUserView_s *obj) {
  if (obj->flags58 & 2)
    return 0;
  if (obj->flags58 & 0x40) {
    if (!(obj->flags9c & 0x1000))
      return 0;
  }
  if (obj->anim_set != NULL) {
    if (obj->flags9c & 0x80) {
      if (obj->anim_set->state != 0)
        return 0;
    } else if (obj->anim_set->state != 2) {
      return 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0063c3f0
i32 GizDig_GameObjUsingdig(GameObject_s *obj, GIZDIG_s *dig) {
  if (dig != NULL && obj != NULL && obj->b9db == g_unk009604cc &&
      obj->dig == dig)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063c420
i32 GizDigs_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->maxdig;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063c440
void GizDigs_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                       void *sys_ptr) {
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->digs[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->digs[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0063c4a0
char *GizmoDig_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZDIG_s *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0063c4b0
i32 GizmoDig_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  GIZDIG_s *dig = (GIZDIG_s *)gizmo->object;
  if (((dig->visible || dig->s7c != -1) && dig->active) || b != 0) {
    switch (output) {
    case 0:
      if (dig->anim_set != NULL && dig->anim_set->state == 2)
        return 1;
      break;
    case 1:
      if (dig->anim_set != NULL && dig->anim_set->state != 0)
        return 1;
      break;
    case 2:
      if (dig->anim_set != NULL && dig->anim_set->state == 0)
        return 1;
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063c520
char *GizmoDig_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "AtEnd";
  case 1:
    return "NotAtStart";
  case 2:
    return "AtStart";
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0063c550
i32 GizmoDig_GetNumOutputs(GIZMO *gizmo) { return 3; }

// FUNCTION: LEGOBATMAN 0x0063c560
void *GizDigs_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZDIGPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0063c580
void GizDigs_ClearProgress(void *world, void *progress_ptr) {
  GIZDIGPROGRESS *progress = (GIZDIGPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->a20, 0, sizeof(progress->a20));
    memset(progress->a30, 0, sizeof(progress->a30));
    memset(progress->a40, 0, sizeof(progress->a40));
  }
}

// FUNCTION: LEGOBATMAN 0x0063c5d0
void GizDigs_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  GIZDIGPROGRESS *progress = (GIZDIGPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  memset(progress->active, 0xff, sizeof(progress->active));
  memset(progress->visible, 0xff, sizeof(progress->visible));
  memset(progress->a20, 0, sizeof(progress->a20));
  memset(progress->a30, 0, sizeof(progress->a30));
  memset(progress->a40, 0, sizeof(progress->a40));
  GIZDIG_s *dig = sys->digs;
  for (i32 i = 0; i < sys->count; i++, dig++) {
    if (i >= 128)
      break;
    i32 word = i / 32;
    u32 bit = 1 << (i & 31);
    if (!dig->visible)
      progress->visible[word] &= ~bit;
    if (!dig->active)
      progress->active[word] &= ~bit;
    if (dig->flags & 0x400)
      progress->a20[word] |= bit;
    if (dig->flags & 0x1000)
      progress->a30[word] |= bit;
    if (dig->flags & 0x8000)
      progress->a40[word] |= bit;
  }
}

// FUNCTION: LEGOBATMAN 0x0063c6b0
GIZDIG_s *GizDigs_FindDig(WORLDINFO_s *world, char *name) {
  if (world->giz_dig_sys != NULL) {
    GIZDIG_s *dig = world->giz_dig_sys->digs;
    for (i32 i = 0; i < world->giz_dig_sys->count; i++, dig++) {
      if (NuStrICmp(dig->name, name) == 0)
        return dig;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0063c710
u32 GizDig_TotalScore(void *world) {
  u32 total = 0;
  GIZDIGSYS_s *sys = ((WORLDINFO_s *)world)->giz_dig_sys;
  if (sys != NULL) {
    GIZDIG_s *dig = sys->digs;
    if (dig != NULL) {
      for (i32 i = 0; i < sys->count; i++, dig++)
        total += dig->score;
    }
  }
  return total;
}

i32 GizDigs_Load(void *world, void *sys);
void GizDigs_Reset(void *world, void *sys, void *progress);
void GizDigs_LateUpdate(void *world, void *sys, f32 dt);
void GizDigs_Draw(void *world, void *sys, f32 dt);

// GLOBAL: LEGOBATMAN 0x009656d8
i32 dig_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x0063c750
ADDGIZMOTYPE *GizDig_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x009657c8
  static char *name = "GizDig";
  // GLOBAL: LEGOBATMAN 0x00aced58
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZDIGPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizDigs_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizDigs_AddGizmos;
  addtype.fns.early_update_fn = GizDigs_EarlyUpdate;
  addtype.fns.late_update_fn = GizDigs_LateUpdate;
  addtype.fns.draw_fn = GizDigs_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoDig_GetGizmoName;
  addtype.fns.get_output_fn = GizmoDig_GetOutput;
  addtype.fns.get_output_name_fn = GizmoDig_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoDig_GetNumOutputs;
  addtype.fns.activate_fn = GizmoDig_Activate;
  addtype.fns.set_visibility_fn = GizmoDig_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoDig_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.allocate_progress_data_fn = GizDigs_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizDigs_ClearProgress;
  addtype.fns.store_progress_fn = GizDigs_StoreProgress;
  addtype.fns.reset_fn = GizDigs_Reset;
  addtype.fns.reserve_buffer_space_fn = GizDigs_ReserveBufferSpace;
  addtype.fns.load_fn = GizDigs_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizDigs_PostLoad;
  addtype.fns.add_level_sfx_fn = GizDigs_AddLevelSfx;
  dig_gizmotype_id = type_id;
  return &addtype;
}

struct DigPlayerData {
  char pad0[0x72];
  i16 mode;
};
struct DigObjView {
  char pad0[0x1fc];
  u8 flags;
  char pad1[0x9bc - 0x1fd];
  DigPlayerData *player;
};
i32 Player_HasFastDig(GameObject_s *object);
i32 Player_HasFastMech(GameObject_s *object);
extern f32 g_unk00aced18;

struct Unk63c870Tbl {
  char pad0[0xc];
  i32 *flags;
};
struct Unk63c870Ptr {
  char pad0[0x50];
  Unk63c870Tbl *tbl;
};
struct Unk63c870Obj {
  char pad0[0x50];
  Unk63c870Tbl *tbl;
  char pad1[0x9d0 - 0x54];
  i16 sfx;
};
extern i16 g_unk00961a6c;
extern i16 g_unk00961a70;
extern i16 g_unk00961a74;
extern i16 g_unk00961a78;
i32 qrand(void);

// STUB: LEGOBATMAN 0x0063c870
static void FUN_0063c870(Unk63c870Obj *o) {
  i32 list[4];
  i32 n = 0;
  i32 *flags = o->tbl->flags;
  if (flags[g_unk00961a6c] != 0) {
    list[n++] = g_unk00961a6c;
  }
  if (flags[g_unk00961a70] != 0) {
    list[n++] = g_unk00961a70;
  }
  if (flags[g_unk00961a74] != 0) {
    list[n++] = g_unk00961a74;
  }
  if (flags[g_unk00961a78] != 0) {
    list[n++] = g_unk00961a78;
  }
  if (n != 0) {
    i32 r = qrand() / (0xffff / n + 1);
    if (list[r] == o->sfx) {
      r = (r + 1) % n;
    }
    o->sfx = (i16)list[r];
  } else {
    o->sfx = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x0063c920
f32 GizDig_GetSpeed(DigObjView *obj) {
  if ((obj->flags & 0x80) && Player_HasFastDig((GameObject_s *)obj) &&
      obj->player->mode == 0)
    return 3.0f;
  if ((obj->flags & 0x80) && Player_HasFastMech((GameObject_s *)obj) &&
      obj->player->mode == 1)
    return 3.0f;
  return g_unk00aced18 + 1.0;
}
