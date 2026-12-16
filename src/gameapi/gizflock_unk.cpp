// gameapi/gizflock_unk.cpp: flock_extras config parser, between rtleditor.cpp
// and listman_gen.cpp; Mac puts it in the GizFlock file. File name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "gizmo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00665780
static f32 NuFabs(f32 f);

// FUNCTION: LEGOBATMAN 0x006657d0
f32 NuSinApproxRad_006657d0(f32 angle) {
  f32 t;
  f64 x2;
  f64 x3;
  f64 x5;
  f64 x7;
  f64 x9;

  t = (f32)(angle + 1.5707963705062866);
  angle = NuFabs(t);
  t = (f32)(angle - 3.1415927410125732);
  if (t > 0.0f) {
    angle = (f32)(6.2831854820251465 - angle);
  }
  t = -angle;
  if (t > 0.0f) {
    angle = t;
  }
  angle = (f32)(angle - 1.5707963705062866);
  x2 = angle * angle;
  x3 = angle * x2;
  x5 = x3 * x2;
  x7 = x5 * x2;
  x9 = x7 * x2;
  return angle + (x3 * -0.16666657f) + (x5 * 0.0083330255f) +
         (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))
extern "C" f32 NuFsqrt(f32 f);
extern "C" f32 NuFmin(f32 a, f32 b);
extern "C" f32 NuFmax(f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x006658a0
f32 NuASinRad_006658a0(f32 sin) {
  f32 abs;
  union {
    f32 value;
    u32 bits;
  } magnitude;
  magnitude.value = sin;
  magnitude.bits &= 0x7fffffff;
  abs = magnitude.value;
  f32 sqrt = NuFsqrt(1.0f - sin * sin);
  f32 a = NuFmin(sqrt, abs);
  f32 b = NuFmax((((abs - 0.70710677f) * 3.40282e+38f) < 1.0f
                      ? ((abs - 0.70710677f) * 3.40282e+38f)
                      : 1.0f),
                 -1.0f);
  f32 c = NuFmin(sin * 3.40282e+38f, 1.0f);
  c = NuFmax(c, -1.0f);
  f32 d = b * c + c;
  return (d * 0.785398f + (-1.0f * (b * c * a)) +
          (-0.166667f * (b * c * a) * POW2(b * c * a)) +
          (-0.075f * POW2(b * c * a) * POW3(b * c * a)) +
          (-0.0446429f * POW3(b * c * a) * POW4(b * c * a)) +
          (-0.0303819f * POW4(b * c * a) * POW5(b * c * a)));
}

// FUNCTION: LEGOBATMAN 0x00665a40
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00665a90
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00665ab0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00665a30
static void NuVecZeroInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00665ad0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00665af0
static f32 NuVecDotInline(f32 *a, f32 *b);

#include <math.h>

// FUNCTION: LEGOBATMAN 0x00665b10
f32 NuSqrtSafe(f32 x) {
  if (x <= 0.000001f) {
    return 0.0f;
  }
  return (f32)sqrt(x);
}

// FUNCTION: LEGOBATMAN 0x00665b40
static f32 NuVecMagSqrInline(f32 *v);

typedef struct nufpar_s NUFPAR;

f32 NuFParGetFloat(NUFPAR *parser);

typedef struct GIZFLOCKEXTRA_s {
  u32 pad0;
  f32 anim_speed; // 0x04
} GIZFLOCKEXTRA;

// GLOBAL: LEGOBATMAN 0x00ad258c
extern GIZFLOCKEXTRA *g_unk00ad258c;

extern u8 g_unk00ad2590;

extern "C" f64 FUN_00742510(f64 x);

// STUB: LEGOBATMAN 0x00665c00
static void NuVec3NormaliseUnk(const f32 *src, f32 *dst) {
  f32 len2 = src[0] * src[0] + src[1] * src[1] + src[2] * src[2];
  f32 scale;
  f32 len;
  if (len2 > 1e-6f) {
    len = (f32)FUN_00742510(len2);
    scale = 1.0f;
    if (len > 1e-6f) {
      scale = 1.0f / len;
    }
  } else {
    len = 0.0f;
    scale = 0.0f;
  }
  dst[0] = src[0] * scale;
  dst[1] = src[1] * scale;
  dst[2] = src[2] * scale;
}

// FUNCTION: LEGOBATMAN 0x00665ee0
void SetUnk00ad2590(u8 v) { g_unk00ad2590 = v; }

extern u16 g_unk00ad2594;

// FUNCTION: LEGOBATMAN 0x00665ef0
void SetUnk00ad2594(u16 v) { g_unk00ad2594 = v; }

struct Unk6665f10Inner {
  char pad0[0x34];
  struct {
    void *ptr;
    i32 extra;
  } ents[1];
  char pad1[0x5c - 0x3c];
  u8 count;
};
struct Unk665f10 {
  char pad0[0x4818];
  Unk6665f10Inner *inner;
};
extern void FUN_007325c0(void *p);

// FUNCTION: LEGOBATMAN 0x00665f10
void FUN_00665f10(Unk665f10 *o) {
  if (o != 0) {
    Unk6665f10Inner *in = o->inner;
    if (in != 0) {
      for (i32 i = 0; i < in->count; i++) {
        if (in->ents[i].ptr != 0) {
          FUN_007325c0(in->ents[i].ptr);
          in->ents[i].ptr = 0;
        }
      }
    }
  }
}

// keyword "anim_speed" in table 0x00967db8
// FUNCTION: LEGOBATMAN 0x00665f60
void GizFlock_Config_anim_speed(NUFPAR *parser) {
  g_unk00ad258c->anim_speed = NuFParGetFloat(parser);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gizflock_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
  NuVecZeroInline(v + 80);
}

// The gizmo callbacks (Mac GizFlock_*), named by their RegisterGizmo
// 0x66c150 slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

typedef struct GIZFLOCKCREATURE_s {
  u8 pad0[0x38];
} GIZFLOCKCREATURE;

// Editor waypoints of a flock, 0x60 bytes each.
typedef struct GIZFLOCKPOINT_s {
  nuvec_s pos;    // 0x00
  nuvec_s v0c;    // 0x0c
  f32 f18;        // 0x18
  u8 type;        // 0x1c
  u8 flags;       // 0x1d, 1 moved to the end
  u16 pad1e;      // 0x1e
  u32 name[0x10]; // 0x20
} GIZFLOCKPOINT;

typedef struct sGizFlock {
  char name[0x10];             // 0x00
  GIZFLOCKCREATURE *creatures; // 0x10
  u16 creature_count;          // 0x14
  u16 pad16;
  u32 flags_lo : 16;     // 0x18
  u32 extra_special : 1; // 0x18 bit 16
  u32 char_special : 1;  // 0x18 bit 17
  u32 flags_hi : 14;
  nuvec_s position; // 0x1c
  u8 pad28[0x34 - 0x28];
  f32 f34[4]; // 0x34
  f32 f44[4]; // 0x44
  u16 w54;    // 0x54
  u16 pad56;
  f32 f58[5]; // 0x58
  f32 f6c[5]; // 0x6c
  f32 f80;    // 0x80
  u8 pad84[0x90 - 0x84];
  f32 f90;               // 0x90
  nuvec_s v94;           // 0x94
  f32 fa0;               // 0xa0
  GIZFLOCKPOINT *points; // 0xa4
  u16 point_count;       // 0xa8
  u16 padaa;
  void *pac; // 0xac
  u8 padb0[0xb4 - 0xb0];
  f32 fb4;              // 0xb4
  f32 fb8;              // 0xb8
  nuhspecial_s special; // 0xbc
  f32 anim_speed;       // 0xc8
  u8 padcc[0xd0 - 0xcc];
  u16 char_id; // 0xd0
  u8 padd2[0x188 - 0xd2];
  f32 f188; // 0x188
  f32 f18c; // 0x18c
  u8 b190;  // 0x190
  u8 b191;  // 0x191
  u8 pad192[2];
  nuvec_s v194; // 0x194
  f32 f1a0;     // 0x1a0
  nuvec_s v1a4; // 0x1a4
  u8 pad1b0[0x1d0 - 0x1b0];
  u16 b0 : 1;
  u16 active : 1;    // 0x1d0 bit 1
  u16 triggered : 1; // 0x1d0 bit 2
  u16 finished : 1;  // 0x1d0 bit 3
  u8 pad1d2[0x1d4 - 0x1d2];
} GIZFLOCK;

typedef struct GIZFLOCKEXTRASCENE_s {
  nugscn_s *scene; // 0x00
  f32 anim_speed;  // 0x04
} GIZFLOCKEXTRASCENE;

struct sGizFlockSys {
  GIZFLOCK *flocks; // 0x00
  u16 count;        // 0x04
  u16 pad6;
  GIZFLOCKCREATURE *creatures; // 0x08
  u8 padc[0x18 - 0xc];
  GIZFLOCKPOINT *points; // 0x18
  u16 point_count;       // 0x1c
  u16 pad1e;
  GIZFLOCKPOINT *points_end; // 0x20
  u16 moved_count;           // 0x24
  u16 pad26;
  GIZFLOCKPOINT *points_top; // 0x28
  u8 pad2c[0x30 - 0x2c];
  void *p30;                    // 0x30
  GIZFLOCKEXTRASCENE extras[5]; // 0x34
  u8 extra_count;               // 0x5c
};

typedef struct GIZFLOCKPROGRESS_s {
  u32 a0[1]; // 0x00
  u32 a4[1]; // 0x04
  u32 a8[1]; // 0x08
  u32 ac[1]; // 0x0c
} GIZFLOCKPROGRESS;

i32 NuStrLen(const char *s);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 NuSpecialExistsFn(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x006661b0
i32 Unk006661b0(char *world, nuhspecial_s *special, char *name) {
  char *sys;
  i32 i;
  if (world == NULL || (sys = *(char **)(world + 0x4818)) == NULL) {
    return 0;
  }
  for (i = 0; i < (i32) * (u8 *)(sys + 0x5c); i++) {
    NuSpecialFind(*(nugscn_s **)(sys + 0x34 + i * 8), special, name, 1);
    if (NuSpecialExistsFn(special)) {
      return 1;
    }
  }
  return 0;
}

struct Ent006662d0 {
  char pad0[0x20];
  char name[0x40];
};
struct List006662d0 {
  char pad0[0x18];
  Ent006662d0 *a;
  u16 a_count;
  char pad1e[0x28 - 0x1e];
  Ent006662d0 *b;
  u16 b_count;
};
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
int NuStrCmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x006662d0
Ent006662d0 *FUN_006662d0(char *name) {
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  List006662d0 *l;
  i32 i;
  if (wi != 0) {
    l = *(List006662d0 **)((char *)wi + 0x4818);
    if (l != 0) {
      for (i = 0; i < l->a_count; i++) {
        if (NuStrCmp(l->a[i].name, name) == 0) {
          return &l->a[i];
        }
      }
      for (i = 0; i < l->b_count; i++) {
        if (NuStrCmp(l->b[i].name, name) == 0) {
          return &l->b[i];
        }
      }
      return 0;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00666380
void GizFlock_SetFlag4(char *p, int on) {
  if (p) {
    if (on)
      p[0x1d] |= 4;
    else
      p[0x1d] &= ~4;
  }
}

struct Entry006663a0 {
  u32 pos[3];
  char pad0[0x18 - 12];
  f32 val;
  u8 b1c;
  u8 b1d;
  char pad1[0x60 - 0x1e];
};

struct Pool006663a0 {
  char pad0[4];
  u16 enabled;
  char pad1[0x28 - 6];
  Entry006663a0 *entries;
  u16 used;
  char pad2[0x62 - 0x2e];
  u16 capacity;
};

struct Owner006663a0 {
  char pad0[0x4818];
  Pool006663a0 *pool;
};

// FUNCTION: LEGOBATMAN 0x006663a0
Entry006663a0 *Pool_Add_006663a0(Owner006663a0 *o, Entry006663a0 *src,
                                 f32 val) {
  Pool006663a0 *p;
  if (o && (p = o->pool) && p->enabled && p->used < p->capacity) {
    Entry006663a0 *e = &p->entries[p->used++];
    e->b1d = 0xc;
    e->b1c = 0;
    e->pos[0] = src->pos[0];
    e->pos[1] = src->pos[1];
    e->pos[2] = src->pos[2];
    e->val = val;
    return e;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00666400
i32 GizFlock_GetMaxGizmos(void *world_ptr) {
  return ((WORLDINFO_s *)world_ptr)->current_level->max_flocks;
}

// FUNCTION: LEGOBATMAN 0x00666420
void GizFlock_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  for (i32 i = 0; i < world->gizflock_sys->count; i++) {
    if (NuStrLen(world->gizflock_sys->flocks[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->gizflock_sys->flocks[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x00666560
char *GizFlock_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZFLOCK *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x00666570
i32 GizFlock_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL) {
    GIZFLOCK *flock = (GIZFLOCK *)gizmo->object;
    if (flock->active || b != 0) {
      switch (output) {
      case 0:
        if (flock->triggered)
          return 1;
        break;
      case 1:
        if (flock->finished)
          return 1;
        break;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006665c0
char *GizFlock_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "Triggered";
  case 1:
    return "Finished";
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006665e0
i32 GizFlock_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x006665f0
nuvec_s *GizFlock_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZFLOCK *)gizmo->object)->position;
  return NULL;
}

i32 FUN_0065e690(char *p);
i32 FUN_0065e6a0(char *p, i32 i);
i16 *FUN_0065e6c0(char *p, i32 i);
extern i32 g_unk00ad1fd0;

// STUB: LEGOBATMAN 0x00666610
void FUN_00666610(char *p) {
  if (p != 0) {
    char *s = *(char **)(p + 0x4818);
    if (s != 0) {
      u32 n = FUN_0065e690(p);
      f32 *acc = *(f32 **)(s + 0x30);
      for (u32 i = 0; i < n; i++) {
        if (FUN_0065e6a0(p, i) == g_unk00ad1fd0) {
          i16 *e = FUN_0065e6c0(p, i);
          *acc++ = 0.0f;
          if (e[0] > 1) {
            u32 j = 0;
            while ((i32)(e[0] - 1) != 0) {
              i32 st = e[1];
              char *base = *(char **)(e + 4);
              f32 *a = (f32 *)(base + st * j);
              j++;
              f32 *b = (f32 *)(base + st * j);
              f32 d[3];
              f32 l;
              d[0] = b[0] - a[0];
              d[1] = b[1] - a[1];
              d[2] = b[2] - a[2];
              l = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
              if (l > 1e-6f) {
                l = (f32)FUN_00742510(l);
              } else {
                l = 0.0f;
              }
              *acc++ = l;
              if (!(j < (u32)(i32)e[0] - 1))
                break;
            }
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00666750
void FUN_00666750(char *p, i32 *q) {
  if (p != 0) {
    char *s = *(char **)(p + 0x4818);
    if (s != 0) {
      u32 n = FUN_0065e690(p);
      i32 acc = *(i32 *)(s + 0x30);
      for (u32 i = 0; i < n; i++) {
        if (FUN_0065e6a0(p, i) == g_unk00ad1fd0) {
          i16 *e = FUN_0065e6c0(p, i);
          if ((i16 *)q[0] == e) {
            q[1] = acc;
            return;
          }
          acc += *e * 4;
        }
      }
    }
  }
}

struct Unk006667f0Hdr {
  i16 count;
  i16 stride;
  char pad4[4];
  char *data;
};

struct Unk006667f0Spline {
  Unk006667f0Hdr *hdr;
  f32 *lens;
};

// FUNCTION: LEGOBATMAN 0x006667f0
void FUN_006667f0(Unk006667f0Spline *s, f32 *out, i32 i) {
  f32 zero = 0.0f;
  i32 n = i + 1;
  Unk006667f0Hdr *h = s->hdr;
  if (n == h->count)
    n = 0;
  f32 *len = &s->lens[n];
  if (*len > zero) {
    f32 *p0 = (f32 *)(h->data + h->stride * i);
    f32 *p1 = (f32 *)(h->data + h->stride * n);
    out[0] = p1[0] - p0[0];
    out[1] = p1[1] - p0[1];
    out[2] = p1[2] - p0[2];
    f32 inv = 1.0f / *len;
    out[0] *= inv;
    out[1] *= inv;
    out[2] *= inv;
  } else {
    out[2] = zero;
    out[1] = zero;
    out[0] = zero;
  }
}

// FUNCTION: LEGOBATMAN 0x00667300
void *GizFlock_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZFLOCKPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x00667320
void GizFlock_ClearProgress(void *world, void *progress_ptr) {
  GIZFLOCKPROGRESS *progress = (GIZFLOCKPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->a0[0] = 0xffffffff;
    progress->a4[0] = 0xffffffff;
    progress->a8[0] = 0;
    progress->ac[0] = 0;
  }
}

extern "C" i32 EdFileReadInt(void);
extern "C" u32 EdFileReadUnsignedInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
int NuStrCpy(char *dst, const char *src);
int NuStrCmp(const char *a, const char *b);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
i32 Unk0065e690(WORLDINFO_s *world);
i32 Unk0065e6a0(WORLDINFO_s *world, i32 index);
i16 *Unk0065e6c0(WORLDINFO_s *world, i32 index);
void *Unk0065ecb0(WORLDINFO_s *world, char *name);
void GizFlock_Unk00666610(WORLDINFO_s *world);
void GizFlock_Unk00666750(WORLDINFO_s *world, void **p);
// GLOBAL: LEGOBATMAN 0x00ad1fd0
extern i32 g_unk00ad1fd0;
// GLOBAL: LEGOBATMAN 0x00ad68fc
extern i32 (*g_unk00ad68fc)(i32 id);
// GLOBAL: LEGOBATMAN 0x00ad6904
extern char *(*g_unk00ad6904)(i32 id);

struct Rec00667340 {
  char pad0[0x1d0];
  u8 mask;
  char pad1d1[0x1d4 - 0x1d1];
};
struct Set00667340 {
  Rec00667340 *recs;
  u16 count;
};

// STUB: LEGOBATMAN 0x00667340
void FUN_00667340(i32 enable, Set00667340 *set, u32 *bits) {
  i32 i;
  u8 *p;
  if (bits != 0 && set != 0) {
    bits[0] = 0xffffffff;
    bits[1] = 0xffffffff;
    bits[2] = 0;
    bits[3] = 0;
    if (enable != 0 && set->count != 0) {
      p = &set->recs[0].mask;
      for (i = 0; i < set->count; i++, p += 0x1d4) {
        i32 w = i / 32;
        u32 bit = 1 << (i & 31);
        if (!(*p & 1)) {
          bits[w] &= ~bit;
        }
        if (!(*p & 2)) {
          bits[w + 1] &= ~bit;
        }
        if (*p & 4) {
          bits[w + 2] |= bit;
        }
        if (*p & 8) {
          bits[w + 3] |= bit;
        }
      }
    }
  }
}

// STUB: LEGOBATMAN 0x00667530
static f32 FlockRayHit(f32 *p, f32 *q, f32 *d, f32 a, f32 b, f32 c) {
  f32 v[3];
  f32 t = a + c;
  if (!(t >= b))
    return 0.1f;
  v[0] = p[0] - q[0];
  v[1] = p[1] - q[1];
  v[2] = p[2] - q[2];
  f32 dot = v[0] * d[0] + v[1] * d[1] + v[2] * d[2];
  f32 disc = dot * dot - (v[0] * v[0] + v[1] * v[1] + v[2] * v[2] - b);
  if (disc < 0.000001f)
    return -dot;
  return (f32)FUN_00742510(disc) - dot;
}

// STUB: LEGOBATMAN 0x00667ba0
static void FlockBounce_00667ba0(f32 *vel, f32 *pos, f32 *s, f32 *vec, f32 f) {
  f32 b[3];
  b[0] = vec[0] + f;
  b[1] = vec[1];
  b[2] = vec[2] + f;
  if (vel[0] > 0.0f) {
    f32 t = s[0] + b[0];
    if (pos[0] > t) {
      pos[0] = t;
      vel[0] = -vel[0];
    }
  } else {
    f32 t = s[0] - b[0];
    if (pos[0] < t) {
      pos[0] = t;
      vel[0] = -vel[0];
    }
  }
  if (vel[2] > 0.0f) {
    f32 t = s[2] + b[2];
    if (pos[2] > t) {
      pos[2] = t;
      vel[2] = -vel[2];
    }
  } else {
    f32 t = s[2] - b[2];
    if (pos[2] < t) {
      pos[2] = t;
      vel[2] = -vel[2];
    }
  }
}

void GizFlock_UpdateBoids(GIZFLOCK *flocks, sGizFlockSys *sys);

// STUB: LEGOBATMAN 0x006691c0
static void FUN_006691c0(f32 *p, f32 *q, f32 a, f32 b) {
  f32 dx, dz, l2;
  a = a + b;
  dx = p[0] - q[0];
  dz = p[2] - q[2];
  l2 = dx * dx + dz * dz;
  l2 = a * l2;
  if (l2 >= 0.0f) {
    return;
  }
  if (l2 < 0.000001f) {
    l2 = 0.0f;
  } else {
    l2 = (f32)FUN_00742510(l2);
  }
  a = a / l2;
  dx = dx * a;
  dz = dz * a;
  p[0] = q[0] + dx;
  p[2] = dz + q[2];
}
// STUB: LEGOBATMAN 0x0066b740
void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys) {
  u8 *p = (u8 *)sys;
  if (*(u16 *)(p + 4) != 0) {
    GizFlock_UpdateBoids(*(GIZFLOCK **)p, sys);
  }
  if (*(u16 *)(p + 0x10) != 0) {
    GizFlock_UpdateBoids(*(GIZFLOCK **)(p + 0xc), sys);
  }
  *(u16 *)(p + 0x2c) = 0;
}

void FUN_0066ad60(u8 *);

// STUB: LEGOBATMAN 0x0066b780
void FUN_0066b780(u8 *sys) {
  u16 i, j;
  for (i = 0; (i32)i < *(u16 *)(sys + 4); i++) {
    u8 *e = *(u8 **)sys + i * 0x1d4;
    if (e[0x1d0] & 1)
      FUN_0066ad60(e);
  }
  for (j = 0; (i32)j < *(u16 *)(sys + 0x10); j++) {
    u8 *e = *(u8 **)(sys + 0xc) + j * 0x1d4;
    if (e[0x1d0] & 1)
      FUN_0066ad60(e);
  }
}

// STUB: LEGOBATMAN 0x0066b7f0
// Register allocation: remaining/flocks swap ebx and esi.
static i32 GizFlock_AssignCreatures(WORLDINFO_s *world) {
  sGizFlockSys *sys;
  GIZFLOCKCREATURE *creature;
  i16 remaining;
  i32 i;

  if (world == NULL || (sys = world->gizflock_sys) == NULL)
    return 0;
  remaining = world->current_level->max_flock_creatures;
  creature = sys->creatures;
  for (i = 0; i < sys->count; i++) {
    if (remaining <= 0) {
      sys->flocks[i].creatures = NULL;
      sys->flocks[i].creature_count = 0;
    } else {
      sys->flocks[i].creatures = creature;
      if (sys->flocks[i].creature_count > remaining)
        sys->flocks[i].creature_count = remaining;
      remaining -= sys->flocks[i].creature_count;
      creature += sys->flocks[i].creature_count;
    }
  }
  return 1;
}

struct GizFlockAlloc {
  char pad0[0xc];
  char *items;
  u16 next;
  char pad12[0x5e - 0x12];
  u16 capacity;
};
struct GizFlockAllocOwner {
  char pad0[0x4818];
  GizFlockAlloc *alloc;
};
i32 FUN_0066b8b0(u16 *out);
// STUB: LEGOBATMAN 0x0066b920
char *FUN_0066b920(GizFlockAllocOwner *owner, u16 value) {
  GizFlockAlloc *a = owner->alloc;
  char *item = NULL;
  u16 idx = a->next;
  if (idx < a->capacity) {
    item = a->items + idx * 0x1d4;
    i32 r = FUN_0066b8b0(&value);
    *(i32 *)(item + 0x10) = r;
    if (r == 0) {
      return NULL;
    }
    *(u16 *)(item + 0x14) = value;
    a->next += 1;
  }
  return item;
}

// FUNCTION: LEGOBATMAN 0x0066baf0
static void GizFlock_SortPoints(sGizFlockSys *sys) {
  GIZFLOCKPOINT tmp;
  GIZFLOCKPOINT *last;
  i32 i;
  i32 j;
  i32 k;

  sys->points_end = sys->points_top = &sys->points[sys->point_count];
  last = sys->points_end - 1;
  sys->moved_count = 0;
  for (i = 0; i < sys->point_count; i++) {
    if (sys->points[i].flags & 1) {
      tmp = sys->points[i];
      sys->point_count--;
      for (j = i; j < sys->point_count + sys->moved_count; j++)
        sys->points[j] = sys->points[j + 1];
      *last = tmp;
      sys->points_end--;
      sys->moved_count++;
      for (k = 0; k < sys->count; k++) {
        if (sys->flocks[k].points > &sys->points[i])
          sys->flocks[k].points--;
      }
      i--;
    }
  }
}

// STUB: LEGOBATMAN 0x0066bc00
// Register allocation: loop index/pointer swap esi and edi.
static i32 GizFlock_FindExtraSpecial(WORLDINFO_s *world, nuhspecial_s *special,
                                     char *name, f32 *anim_speed) {
  sGizFlockSys *sys;
  i32 i;

  if (world == NULL || (sys = world->gizflock_sys) == NULL || special == NULL)
    return 0;
  for (i = 0; i < sys->extra_count; i++) {
    if (NuSpecialFind(sys->extras[i].scene, special, name, 1)) {
      *anim_speed = sys->extras[i].anim_speed;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0066bc70
i32 GizFlock_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  sGizFlockSys *sys = (sGizFlockSys *)sys_ptr;
  char name[0x100];
  GIZFLOCK *flock;
  i32 version;
  u32 count;
  u32 total;
  u32 i;
  i32 j;
  i32 n;
  GIZFLOCKPOINT *point;

  if (sys->count == 0) {
    count = Unk0065e690(world);
    total = 0;
    for (i = 0; i < count; i++) {
      if (Unk0065e6a0(world, i) == g_unk00ad1fd0)
        total += *Unk0065e6c0(world, i);
    }
    if (total > 0) {
      sys->p30 = GameBufferAlloc(&world->buf104, &world->bufEnd108, total * 4);
      GizFlock_Unk00666610(world);
    }
    version = EdFileReadInt();
    sys->count = EdFileReadShort();
    point = sys->points;
    flock = sys->flocks;
    for (i = 0; i < sys->count; i++, flock++) {
      n = EdFileReadChar();
      if (n != 0) {
        EdFileRead(flock->name, n);
        flock->name[n] = 0;
      }
      n = EdFileReadChar();
      memset(&flock->special, 0, sizeof(flock->special));
      if (n != 0) {
        EdFileRead(name, n);
        name[n] = 0;
      } else {
        NuStrCpy(name, "Bat_Special");
      }
      if (GizFlock_FindExtraSpecial(world, &flock->special, name,
                                    &flock->anim_speed)) {
        flock->char_special = 0;
        flock->extra_special = 1;
      } else if (g_unk00ad68fc != NULL && g_unk00ad6904 != NULL) {
        i32 id;
        for (j = 0; (id = g_unk00ad68fc(j)) != -1; j++) {
          if (NuStrCmp(name, g_unk00ad6904(id)) == 0) {
            flock->char_id = id;
            flock->extra_special = 0;
            flock->char_special = 1;
            break;
          }
        }
      }
      flock->creature_count = EdFileReadShort();
      *(u32 *)((u8 *)flock + 0x18) = EdFileReadUnsignedInt();
      EdFileReadNuVec(&flock->position);
      flock->f34[0] = EdFileReadFloat();
      flock->f34[1] = EdFileReadFloat();
      flock->f34[2] = EdFileReadFloat();
      flock->f34[3] = EdFileReadFloat();
      if (version > 1) {
        flock->f44[0] = EdFileReadFloat();
        flock->f44[1] = EdFileReadFloat();
        flock->f44[2] = EdFileReadFloat();
        flock->f44[3] = EdFileReadFloat();
      }
      flock->w54 = EdFileReadShort();
      flock->f58[0] = EdFileReadFloat();
      flock->f58[1] = EdFileReadFloat();
      flock->f58[2] = EdFileReadFloat();
      flock->f58[3] = EdFileReadFloat();
      flock->f58[4] = EdFileReadFloat();
      if (version > 1)
        flock->f80 = EdFileReadFloat();
      flock->f6c[0] = EdFileReadFloat();
      flock->f6c[1] = EdFileReadFloat();
      flock->f6c[2] = EdFileReadFloat();
      flock->f6c[3] = EdFileReadFloat();
      flock->f6c[4] = EdFileReadFloat();
      flock->f90 = EdFileReadFloat();
      EdFileReadNuVec(&flock->v94);
      flock->fa0 = EdFileReadFloat();
      n = EdFileReadChar();
      if (n != 0) {
        EdFileRead(name, n);
        name[n] = 0;
        flock->pac = Unk0065ecb0(world, name);
        if (flock->pac != NULL)
          GizFlock_Unk00666750(world, &flock->pac);
      }
      flock->fb4 = EdFileReadFloat();
      flock->fb8 = EdFileReadFloat();
      flock->f188 = EdFileReadFloat();
      flock->f18c = EdFileReadFloat();
      flock->point_count = EdFileReadShort();
      if (flock->point_count != 0) {
        flock->points = point;
        for (j = 0; j < flock->point_count; point++, j++) {
          flock->points[j].type = EdFileReadUnsignedChar();
          flock->points[j].flags = EdFileReadUnsignedChar();
          n = EdFileReadChar();
          if (n != 0) {
            EdFileRead(flock->points[j].name, n);
            flock->points[j].name[n] = 0;
          }
          EdFileReadNuVec(&flock->points[j].pos);
          if (flock->points[j].type == 0)
            flock->points[j].f18 = EdFileReadFloat();
          else if (flock->points[j].type == 1)
            EdFileReadNuVec(&flock->points[j].v0c);
          sys->point_count++;
        }
      }
      flock->b190 = EdFileReadUnsignedChar();
      flock->b191 = EdFileReadUnsignedChar();
      EdFileReadNuVec(&flock->v194);
      if (flock->b190 == 2 || flock->b190 == 3)
        flock->f1a0 = EdFileReadFloat();
      else if (flock->b190 == 4 || flock->b190 == 5)
        EdFileReadNuVec(&flock->v1a4);
    }
    GizFlock_AssignCreatures(world);
    GizFlock_SortPoints(sys);
    return 1;
  }
  return 0;
}

void GizFlock_EarlyUpdate(void *world, void *sys, f32 dt);
void GizFlock_Draw(void *world, void *sys, f32 dt);
void GizFlock_Activate(GIZMO *gizmo, i32 active);
void GizFlock_StoreProgress(void *world, void *unused, void *progress);
void GizFlock_Reset(void *world, void *unused, void *progress);
void *GizFlock_ReserveBufferSpace(void *world);

// GLOBAL: LEGOBATMAN 0x00967db4
i32 flock_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x0066c150
ADDGIZMOTYPE *GizFlock_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2598
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.progress_size = 0;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  flock_gizmotype_id = type_id;
  addtype.name = "GizFlock";
  addtype.prefix = "";
  addtype.fns.get_max_gizmos_fn = GizFlock_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizFlock_AddGizmos;
  addtype.fns.early_update_fn = GizFlock_EarlyUpdate;
  addtype.fns.draw_fn = GizFlock_Draw;
  addtype.fns.get_gizmo_name_fn = GizFlock_GetGizmoName;
  addtype.fns.get_output_fn = GizFlock_GetOutput;
  addtype.fns.get_output_name_fn = GizFlock_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizFlock_GetNumOutputs;
  addtype.fns.activate_fn = GizFlock_Activate;
  addtype.fns.get_pos_fn = GizFlock_GetPos;
  addtype.fns.allocate_progress_data_fn = GizFlock_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizFlock_ClearProgress;
  addtype.fns.store_progress_fn = GizFlock_StoreProgress;
  addtype.fns.reset_fn = GizFlock_Reset;
  addtype.fns.reserve_buffer_space_fn = GizFlock_ReserveBufferSpace;
  addtype.fns.load_fn = GizFlock_Load;
  return &addtype;
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00665a90(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_00665af0(f32 *v) {
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
}
