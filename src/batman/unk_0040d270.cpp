// batman/unk_0040d270.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0040d270
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0040d290
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0040d2e0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x0040d320
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x0040d4e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0040d5a0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0040d5c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0040d270(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_0040d320(f32 a) { return NuASin(a); }

extern i16 g_unk009363c0;
extern i16 g_unk009364e4;

struct Unk0040e190Inner {
  char pad0[0x208];
  i8 v208;
  char pad1[0x219 - 0x209];
  i8 v219;
};
struct Unk0040e190Ref {
  char pad0[0x24];
  Unk0040e190Inner *inner;
};
struct Unk0040e190Slots {
  char pad0[0x14];
  i32 slots[1];
};
struct Unk0040e190Obj {
  char pad0[0x50];
  Unk0040e190Slots *slots;
  Unk0040e190Ref *ref;
  char pad1[0x9db - 0x58];
  u8 type;
};

struct Slot40d5f0 {
  i32 id;
  char pad4[0x14 - 4];
};

struct Group40d5f0 {
  Slot40d5f0 slots[19];
  char pad17c[0x188 - 0x17c];
  u8 count;
  char pad189[0x190 - 0x189];
};

extern Group40d5f0 DAT_009be678[8];

// STUB: LEGOBATMAN 0x0040d5f0
static bool FUN_0040d5f0(Group40d5f0 *g, i32 id) {
  i32 n;
  if (g != 0) {
    n = 1;
  } else {
    g = DAT_009be678;
    n = 8;
  }
  for (i32 i = 0; i < n; i++, g = (Group40d5f0 *)((char *)g + 0x190)) {
    for (i32 j = 0; j < g->count; j++) {
      if (g->slots[j].id == id) {
        return true;
      }
    }
  }
  return false;
}

// FUNCTION: LEGOBATMAN 0x0040e190
i32 Unk_SelectIndex_0040e190(Unk0040e190Obj *obj) {
  Unk0040e190Inner *inner = obj->ref->inner;
  i32 i = inner->v208;
  if ((obj->type == 0x6b || obj->type == 0x6c || obj->type == 0x46) &&
      i != -1 && obj->slots->slots[i] != 0) {
    return i;
  }
  return inner->v219;
}

struct nuvec_s40eee0 {
  f32 x, y, z;
};
struct Unk0040eee0Obj {
  char pad0[0x158];
  nuvec_s40eee0 vec;
  char pad164[4];
  f32 timer;
  char pad16c[0x18c - 0x16c];
  u8 flags;
};
extern nuvec_s40eee0 v000;
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00851048
extern const f64 g_unk00851048;

extern u32 g_unk00ab0570;
extern u32 g_unk00ab0574;
void NuCameraTransformScreenClip(f32 *screen, f32 *world, i32 count,
                                 void *clip);

struct Vec3_40e510 {
  f32 x, y, z;
};
struct Unk40e510Slot {
  char *ptr;
  u8 kind;
  u8 f5;
  char pad6[14];
};
struct Unk40e510Inner {
  char pad0[0x50];
  char **f50;
  char pad54[0x2c];
  Vec3_40e510 pos80;
  char pad8c[0xbc8 - 0x8c];
  Vec3_40e510 vecs[1];
};
struct Unk40e510 {
  Unk40e510Slot slots[1];
  char pad14[0x164 - 0x14];
  Unk40e510Inner *f164;
  char pad168[0x188 - 0x168];
  u8 f188;
  u8 f189;
};
i32 FUN_0040e190(Unk40e510Inner *p);

// STUB: LEGOBATMAN 0x0040e510
static i32 FUN_0040e510(Unk40e510 *o, i32 idx, Vec3_40e510 *out) {
  if (o->f189 != 0 && o->f188 > 0 && idx == o->f188) {
    Unk40e510Inner *p;
    *out = o->f164->pos80;
    p = o->f164;
    if (*(u8 *)((char *)p + 0x1310) & 0x20) {
      i32 r = FUN_0040e190(p);
      if (r != -1 && *(i32 *)(p->f50 + r + 5) != 0)
        *out = *(Vec3_40e510 *)((char *)p + 0xbc8 + r * 64);
    }
    return 1;
  }
  if (idx < o->f188 && o->slots[idx].f5 == 0) {
    char *q = o->slots[idx].ptr;
    switch (o->slots[idx].kind) {
    case 0:
      *out = *(Vec3_40e510 *)(q + 0x80);
      return 1;
    case 1:
      *out = *(Vec3_40e510 *)(q + 0xc);
      return 1;
    case 2:
      *out = *(Vec3_40e510 *)(q + 0x58);
      return 1;
    case 3:
      *out = *(Vec3_40e510 *)q;
      return 1;
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0040e670
static void FUN_0040e670(char *obj) {
  char *p = *(char **)(obj + 0x1148);
  *(f32 *)(p + 0xe0) = *(f32 *)(obj + 0x10f0);
  *(f32 *)(*(char **)(obj + 0x1148) + 0xe4) = *(f32 *)(obj + 0x10f4);
  *(f32 *)(*(char **)(obj + 0x1148) + 0xe8) = 1.0f;
  if (*(u8 *)(obj + 0x1310) & 0x20) {
    char *q = *(char **)(*(char **)(obj + 0x54) + 0x24);
    u8 c = *(u8 *)(obj + 0x9db);
    i32 idx = *(signed char *)(q + 0x208);
    if ((c == 0x6b || c == 0x6c || c == 0x46) && idx != -1 &&
        (*(i32 **)(obj + 0x50))[5 + idx] != 0) {
    } else {
      idx = *(signed char *)(q + 0x219);
    }
    if (idx != -1 && (*(i32 **)(obj + 0x50))[5 + idx] != 0) {
      NuCameraTransformScreenClip((f32 *)(*(char **)(obj + 0x1148) + 0xe0),
                                  (f32 *)(obj + 0xbc8 + idx * 64), 1, 0);
      *(f32 *)(*(char **)(obj + 0x1148) + 0xe8) = 1.0f;
    }
  }
  u32 *d = (u32 *)(*(char **)(obj + 0x1148) + 0x14c);
  d[0] = *(u32 *)&v000;
  d[1] = g_unk00ab0570;
  d[2] = g_unk00ab0574;
}

struct Unk0040e990Ent {
  i32 f0;
  char pad4[0xc];
  i32 f10;
  char pad14[0xc];
  i16 f20;
  i16 f22;
  u8 f24;
  u8 f25;
  char pad26[0x190 - 0x26];
};
extern Unk0040e990Ent g_unk009be7dc[8];

extern "C" f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern "C" f32 AnimListFrame(void *model, i32 animation, i32 frame);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

// STUB: LEGOBATMAN 0x0040e830
void FUN_0040e830(char *o) {
  char c = *(char *)(o + 0x9db);
  f32 dur;
  *(u32 *)(o + 0x9e4) &= 0xfffdffff;
  *(u8 *)(o + 0x9d9) = 1;
  if (c == 0x4d) {
    *(i16 *)(o + 0x9d0) = 0x65;
  }
  if (c == 0x6b &&
      *(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) + 0x574) != 0) {
    *(i16 *)(o + 0x9d0) = 0x15d;
  }
  if (c == 0x6e &&
      *(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) + 0x588) != 0) {
    *(i16 *)(o + 0x9d0) = 0x162;
  }
  dur = AnimDuration(*(i16 *)(o + 0x15b0), *(i16 *)(o + 0x9d0), 0.0f, 0.0f, 1);
  *(f32 *)(o + 0x998) = dur;
  if (!(dur > 0.0f)) {
    *(f32 *)(o + 0x998) = 0.5f;
  }
  *(u32 *)(o + 0x9e4) &= 0xffffffbf;
  *(f32 *)(o + 0x98c) = dur;
  i32 anim = *(i16 *)(o + 0x9d0);
  if (*(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) + anim * 4) != 0 &&
      AnimListFrame(*(void **)(o + 0x50), anim, 0) == 0.0f) {
    *(u32 *)(o + 0x9e4) &= 0xffffffbf;
  } else {
    *(u32 *)(o + 0x9e4) |= 0x40;
    *(u8 *)(o + 0x1326) = 1;
  }
  GameAudio_PlaySfx(0x7c, o + 0x80, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x0040e990
void Unk_0040e990(void) {
  g_unk009be7dc[0].f25 = 0;
  g_unk009be7dc[0].f24 = 0;
  g_unk009be7dc[0].f0 = 0;
  g_unk009be7dc[0].f20 = 0x1f;
  g_unk009be7dc[0].f22 = 0x20;
  g_unk009be7dc[0].f10 = 0;
  g_unk009be7dc[1].f25 = 0;
  g_unk009be7dc[1].f24 = 0;
  g_unk009be7dc[1].f0 = 0;
  g_unk009be7dc[1].f20 = 0x1f;
  g_unk009be7dc[1].f22 = 0x20;
  g_unk009be7dc[1].f10 = 0;
  g_unk009be7dc[2].f25 = 0;
  g_unk009be7dc[2].f24 = 0;
  g_unk009be7dc[2].f0 = 0;
  g_unk009be7dc[2].f20 = 0x1f;
  g_unk009be7dc[2].f22 = 0x20;
  g_unk009be7dc[2].f10 = 0;
  g_unk009be7dc[3].f25 = 0;
  g_unk009be7dc[3].f24 = 0;
  g_unk009be7dc[3].f0 = 0;
  g_unk009be7dc[3].f20 = 0x1f;
  g_unk009be7dc[3].f22 = 0x20;
  g_unk009be7dc[3].f10 = 0;
  g_unk009be7dc[4].f25 = 0;
  g_unk009be7dc[4].f24 = 0;
  g_unk009be7dc[4].f0 = 0;
  g_unk009be7dc[4].f20 = 0x1f;
  g_unk009be7dc[4].f22 = 0x20;
  g_unk009be7dc[4].f10 = 0;
  g_unk009be7dc[5].f25 = 0;
  g_unk009be7dc[5].f24 = 0;
  g_unk009be7dc[5].f0 = 0;
  g_unk009be7dc[5].f20 = 0x1f;
  g_unk009be7dc[5].f22 = 0x20;
  g_unk009be7dc[5].f10 = 0;
  g_unk009be7dc[6].f25 = 0;
  g_unk009be7dc[6].f24 = 0;
  g_unk009be7dc[6].f0 = 0;
  g_unk009be7dc[6].f20 = 0x1f;
  g_unk009be7dc[6].f22 = 0x20;
  g_unk009be7dc[6].f10 = 0;
  g_unk009be7dc[7].f25 = 0;
  g_unk009be7dc[7].f24 = 0;
  g_unk009be7dc[7].f0 = 0;
  g_unk009be7dc[7].f20 = 0x1f;
  g_unk009be7dc[7].f22 = 0x20;
  g_unk009be7dc[7].f10 = 0;
}

struct Unk40eb00Eff {
  char pad0[0x370];
  i32 e370;
  char pad374[0x384 - 0x374];
  i32 e384;
};
struct Unk40eb00Mid {
  char pad0[8];
  Unk40eb00Eff *p8;
};
struct Unk40eb00World {
  char pad0[0x138];
  Unk40eb00Mid *p138;
};
struct Unk40eb00Plr {
  char pad0[0x15b0];
  u16 chr;
};
extern Unk40eb00World *WORLD;
extern u16 g_unk009363bc;
extern u16 g_unk009364e8;
void _AddVariableShotDebrisEffect(i32 a, i32 b, i32 c, i32 d, i32 e);

// STUB: LEGOBATMAN 0x0040eb00
static void FUN_0040eb00(Unk40eb00Plr *plr, i32 arg) {
  u16 c = plr->chr;
  if (c == g_unk009363bc || c == g_unk009364e8) {
    _AddVariableShotDebrisEffect(WORLD->p138->p8->e384, arg, 3, 0, 0);
  } else {
    _AddVariableShotDebrisEffect(WORLD->p138->p8->e370, arg, 3, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0040eee0
void Unk_0040eee0(Unk0040eee0Obj *o) {
  if (o && (o->flags & 1)) {
    if (o->timer < g_unk00851048) {
      o->timer += FRAMETIME;
    } else {
      o->flags &= 0xfe;
      o->vec = v000;
      o->timer = 0.0f;
    }
  }
}

struct nuvec_s;
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
i32 TerrainPlatId(void);
struct Unk40ef70Ent {
  void *ptr;
  u8 type;
  char pad5[0x14 - 5];
};

// STUB: LEGOBATMAN 0x0040ef70
static i32 Unk_0040ef70(char *o) {
  char tmp2[12];
  char tmp1[12];
  NuVecScale((nuvec_s *)tmp1, (nuvec_s *)(o + 0xd4), FRAMETIME * 2.0f);
  NuVecAdd((nuvec_s *)tmp2, (nuvec_s *)(o + 0xc8), (nuvec_s *)tmp1);
  if (NewRayCastScaleYMask((nuvec_s *)(o + 0xc8), (nuvec_s *)tmp1, 0.0f, 1.0f,
                           0, 0x1f)) {
    i32 id = TerrainPlatId();
    if (*(u8 *)(o + 0x189) != 0 && *(u8 *)(o + 0x18a) >= *(u8 *)(o + 0x188))
      return 1;
    Unk40ef70Ent *e = &((Unk40ef70Ent *)o)[*(u8 *)(o + 0x18a)];
    u8 t = e->type;
    if (t == 0 || t == 1)
      return 1;
    if (t == 2)
      return *(i16 *)((char *)e->ptr + 0x10e) != id;
    if (t == 3)
      return 1;
  }
  return 0;
}

f32 NuFmod(f32 a, f32 b);
void NuMtxSetRotationZ(void *m, i32 a);
void NuMtxRotateY(void *m, i32 a);
void NuMtxPreRotateY(void *m, i32 a);
void NuMtxTranslate(void *m, void *v);
i32 NuSpecialDrawAt(void *sp, void *mtx);
i32 NuSpecialDrawAtAlpha(void *sp, void *mtx, f32 alpha);
extern f32 g_unk00a96028;
extern const f32 g_unk008510a4;

struct Unk40f070Rec {
  i32 rot;
  u16 ry;
  u16 pry;
  i16 s1;
  i16 s2;
  char pad8[1];
  u8 active;
};
struct Unk40f070Sp {
  char pad0[0xe];
  u8 on;
  char padf[1];
};
struct Unk40f070World {
  char pad0[0x2b04];
  Unk40f070Sp *specials;
};

// STUB: LEGOBATMAN 0x0040f070
void FUN_0040f070(void) {
  f32 mtx[16];
  f32 alpha =
      (f32)(NuSinApprox((i32)((NuFmod(g_unk00a96028, 0.5f) * 2.0f) * 65536.0)) *
                0.15 +
            0.85);
  Unk40f070Rec *r = (Unk40f070Rec *)((char *)DAT_009be678 + 0x17c);
  for (i32 i = 8; i != 0; i--, r = (Unk40f070Rec *)((char *)r + 0x190)) {
    if (r->active) {
      NuMtxSetRotationZ(mtx, r->rot);
      NuMtxRotateY(mtx, r->ry);
      NuMtxPreRotateY(mtx, r->pry);
      NuMtxTranslate(mtx, (char *)r - 0xb4);
      if (r->s1 != -1) {
        Unk40f070Sp *sp = &((Unk40f070World *)WORLD)->specials[r->s1];
        if (sp->on) {
          NuSpecialDrawAt(sp, mtx);
        }
      }
      if (r->s2 != -1) {
        Unk40f070Sp *sp = &((Unk40f070World *)WORLD)->specials[r->s2];
        if (sp->on) {
          NuSpecialDrawAtAlpha(sp, mtx, alpha);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040f330
void SelectModeValues(i32 mode, i16 *a, i16 *b) {
  if (mode == g_unk009363c0 || mode == g_unk009364e4) {
    if (a) {
      *a = 0x21;
    }
    if (b) {
      *b = 0x22;
    }
  } else {
    if (a) {
      *a = 0x1f;
    }
    if (b) {
      *b = 0x20;
    }
  }
}

extern "C" i32 NuStrCpy(char *dst, const char *src);
extern char g_unk00851574[];
extern char g_unk00851578[];

// FUNCTION: LEGOBATMAN 0x0040f3a0
void Unk0040f3a0(i32 mode, i32 *a, i32 *b, i32 *c, char *name) {
  if (mode == g_unk009363c0 || mode == g_unk009364e4) {
    *a = 0xff;
    *b = 0;
    *c = 0x1f;
    if (name) {
      NuStrCpy(name, g_unk00851574);
    }
  } else {
    *a = 0xff;
    *b = 0xdf;
    *c = 0;
    if (name) {
      NuStrCpy(name, g_unk00851578);
    }
  }
}

extern "C" void *memset(void *, int, unsigned int);

struct Obj0040f450 {
  u8 pad0[0xb8c];
  i32 fb8c;
  u8 padb90[4];
  void *fb94;
};

// FUNCTION: LEGOBATMAN 0x0040f450
void FUN_0040f450(Obj0040f450 *o) {
  if (o->fb8c != 0) {
    memset(o->fb94, 0, 0x630);
  }
}

struct Unk40f6a0V {
  f32 x, y, z;
};
struct Unk40f6a0Obj {
  u8 pad0[0x80];
  Unk40f6a0V pos80;
  u8 pad8c[0x1fc - 0x8c];
  u32 f1fc;
  u8 pad200[0x257 - 0x200];
  u8 f257;
  u8 pad258[0x278 - 0x258];
  u64 f278;
  u8 pad280[0x9a8 - 0x280];
  Unk40f6a0Obj *f9a8;
  u8 pad9ac[0x1144 - 0x9ac];
  i32 f1144;
};
struct Unk40f6a0World {
  u8 pad0[0x12c];
  i32 f12c;
  u8 pad130[0x2bf8 - 0x130];
  struct Unk40f6a0Sys *f2bf8;
};
struct Unk40f6a0Sys {
  u8 pad0[0x244];
  char *f244;
};
extern Unk40f6a0Obj *Player[8];
extern Unk40f6a0Obj *player;
extern Unk40f6a0Obj *player2;
#define W40F ((Unk40f6a0World *)WORLD)
extern i32 g_unk009ca7bc;
extern i32 g_unk009ca7c0;
extern "C" void *WorldInfo_CurrentlyActive(void);
extern "C" char *AISysFindArea(Unk40f6a0Sys *sys, const char *name);
extern "C" f32 NuVecDistSqr(Unk40f6a0V *a, Unk40f6a0V *b, Unk40f6a0V *d);

struct Unk40f480Sys {
  char pad0[0x5228];
  i32 count;
  char pad522c[4];
  char *ents;
};
struct Unk40f480Obj {
  char pad0[0x80];
  char pos[12];
  char pad8c[0xb94 - 0x8c];
  u32 *mask;
};
extern f32 g_unk00851344;
extern i32 g_unk00a9606c;
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// STUB: LEGOBATMAN 0x0040f480
void Unk_0040f480(Unk40f480Sys *sys, Unk40f480Obj *obj) {
  f32 best = g_unk00851344;
  char *bestEnt = 0;
  i32 bestIdx = -1;
  u32 *mask = obj->mask;
  if (mask != 0) {
    char *e = sys->ents;
    if (e != 0 && sys->count > 0) {
      for (i32 i = 0; i < sys->count; i++, e += 0x12c) {
        if (e[0x123] & 1) {
          mask[i >> 5] |= 1 << (i & 0x1f);
        } else {
          u32 fl = *(u32 *)(e + 0xa0);
          if (!(fl & 1) && (fl & 0x800000) && (fl & 0x4000)) {
            if ((fl & 0x8000) && (e[0xa4] & 1)) {
              u32 u = ((u32 *)obj->mask)[i];
              f32 v = (f32)u;
              if (v < best) {
                best = v;
                bestEnt = e;
                bestIdx = i;
              }
            }
          } else {
            mask[i >> 5] &= ~(1 << (i & 0x1f));
          }
        }
      }
      if (bestEnt != 0) {
        struct {
          f32 x, y, z;
        } tmp;
        mask[bestIdx + 0x10] = g_unk00a9606c;
        u32 bit = 1 << (bestIdx & 0x1f);
        u32 *w = &mask[bestIdx >> 5];
        *w &= ~bit;
        NuVecSub((nuvec_s *)&tmp, (nuvec_s *)(bestEnt + 0x58),
                 (nuvec_s *)obj->pos);
        if (NewRayCastScaleYMask((nuvec_s *)obj->pos, (nuvec_s *)&tmp, 0.0f,
                                 1.0f, 0, 0)) {
          if (*(i16 *)(bestEnt + 0x10e) != -1 &&
              TerrainPlatId() == *(i16 *)(bestEnt + 0x10e))
            *w |= bit;
        } else {
          *w |= bit;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040f6a0
i32 Batarang_UpdateHint(void *hint) {
  WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < 8; i++) {
    Unk40f6a0Obj *p = Player[i];
    i32 fl;
    if (p != 0 && (fl = p->f1fc, (fl & 0x80)) && (fl & 0x1000) &&
        p->f257 == 0 && p->f1144 != 0) {
      if (W40F->f12c == g_unk009ca7bc || W40F->f12c == g_unk009ca7c0) {
        char *area = AISysFindArea(W40F->f2bf8, "SniperArea");
        i32 idx = (area - W40F->f2bf8->f244) >> 6;
        if (area != 0) {
          if (player != 0 && ((1ULL << idx) & player->f278) != 0) {
            return 1;
          }
          if (player2 != 0 && ((1ULL << idx) & player2->f278) != 0) {
            return 1;
          }
        }
      } else {
        if (p->f9a8 == 0) {
          return 1;
        }
        if (NuVecDistSqr(&p->f9a8->pos80, &p->pos80, 0) > 5.0f) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct Unk40fa30Msg {
  char *text;
  void *pos;
  u32 pad8;
  f32 scale;
  u32 pad10;
  u8 r, g, b, a;
  u32 flags;
  char pad1c[0x34];
};
extern Unk40fa30Msg AddGameMsg_Default;
extern f32 g_unk00a96078;
f32 FUN_0068fd60(f32 base, f32 exponent);
void AddGameMsg(Unk40fa30Msg *m);
f32 NuVecDistSqr(void *a, void *b, void *d);

// STUB: LEGOBATMAN 0x0040fa30
void Unk0040fa30(char *obj, Unk40fa30Msg *msg, u8 alpha, f32 scale) {
  i32 b, c, a;
  char name[32];
  Unk0040f3a0(*(i16 *)(obj + 0x15b0), &a, &b, &c, name);
  *msg = AddGameMsg_Default;
  msg->scale = scale;
  msg->r = (u8)a;
  msg->g = (u8)b;
  msg->b = (u8)c;
  msg->text = name;
  msg->flags = 0x1080;
  i32 i = *(i32 *)(*(char **)(obj + 0x1148) + 0x178) - 1;
  if (i > 0) {
    i32 j = i * 2;
    do {
      char *p = i * 12 + *(char **)(obj + 0x1148);
      if (NuVecDistSqr(p + 0xec, p + 0xe0, 0) != 0.0f) {
        msg->pos = *(char **)(obj + 0x1148) + i * 12 + 0xec;
        msg->a = (u8)(FUN_0068fd60(0.75f, (f32)j) *
                      ((g_unk00a96078 * 0.2 + 0.8) * 128.0));
        AddGameMsg(msg);
      }
      j -= 2;
      i--;
    } while (i > 0);
  }
  msg->pos = *(char **)(obj + 0x1148) + 0xe0;
  msg->a = alpha;
  AddGameMsg(msg);
}
