// gameapi/techno_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include <stdio.h>
#include <stdlib.h>

extern i32 LEGOCONTEXT_TECHNO;
// FUNCTION: LEGOBATMAN 0x005a7c80
char *Unk_005a7c80(char *obj) {
  if (LEGOCONTEXT_TECHNO != -1 && obj) {
    char *o = *(char **)(obj + 0x70);
    if (o && *(signed char *)(o + 0x9db) == LEGOCONTEXT_TECHNO &&
        *(char **)(o + 0x9bc) == obj)
      return o;
  }
  return 0;
}

struct nupad_s;
struct nuvec_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void Unk_005d52f0(i32 id);
extern i32 g_unk00960df8;

struct ViewA_005a7d20 {
  char pad0[0x78];
  char *p78;
  char pad1[0x8b - 0x7c];
  u8 f8b;
};

struct ViewB_005a7d20 {
  char pad0[0x1fc];
  u32 flags1fc;
  char pad1[0x112c - 0x200];
  nupad_s **pad112c;
};

struct TechnoSteerView {
  char pad0[0x5c];
  f32 x5c;
  char pad60[4];
  f32 x64;
  f32 x68, x6c, x70;
  char pad74[0x9bc - 0x74];
  TechnoSteerView *target; // 0x9bc
  char pad9c0[0x1440 - 0x9c0];
  f32 out0, out1, out2; // 0x1440
};

// FUNCTION: LEGOBATMAN 0x005a7cc0
i32 FUN_005a7cc0(TechnoSteerView *obj) {
  TechnoSteerView *t = obj->target;
  if (t != 0 && (*(u8 *)(*(char **)((char *)t + 0x78) + 0x12) & 0x80)) {
    obj->x70 = 0.0f;
    obj->x6c = 0.0f;
    obj->x68 = 0.0f;
    obj->out2 = 0.0f;
    obj->out1 = 0.0f;
    obj->out0 = 0.0f;
    return 0;
  }
  obj->out0 = (t->x5c - obj->x5c) * 5.0;
  obj->out2 = (t->x64 - obj->x64) * 5.0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7d20
void FUN_005a7d20(ViewA_005a7d20 *a, ViewB_005a7d20 *b) {
  a->f8b |= 0x10;
  NewBuzzFrames(*b->pad112c, 2, 0);
  PlaySfxById(*(short *)(a->p78 + 0x9c), (nuvec_s *)((char *)b + 0x80));
  if (b->flags1fc & 0x80) {
    Unk_005d52f0(g_unk00960df8);
  }
}

struct nuhspecial_s;
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo);
void FUN_005a65a0(char *obj);
struct TechnoWorldView {
  char pad0[0x2b0c];
  GIZMOSYS_s *gizmo_sys;
};
extern TechnoWorldView *WORLD;

// FUNCTION: LEGOBATMAN 0x005a7dd0
void *FUN_005a7dd0(char *obj) {
  if (obj == 0) {
    return 0;
  }
  if (*(void **)(obj + 0xb8) == 0) {
    FUN_005a65a0(obj);
  }
  switch (*(u8 *)(obj + 0x83)) {
  case 1:
    return *(char **)(obj + 0xb8) + 0x80;
  case 2:
    return NuSpecialGetPos(*(nuhspecial_s **)(obj + 0xb8));
  case 3:
    return GizmoGetPos(WORLD->gizmo_sys, *(GIZMO **)(obj + 0xb8));
  }
  return 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005a8e00
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005a8c90
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005a8cb0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a8d50
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a8d60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005a8d80
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005a8da0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005a8dc0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x005a8de0
static void NuVec4NormInline(f32 *out, f32 *v);

struct TECHNO_s {
  u8 pad0[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0xb8 - 0x84];
  void *controlled_object; // 0xb8
};

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// GLOBAL: LEGOBATMAN 0x00960558
extern i32 LEGOCONTEXT_TECHNO;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x005a7bd0
i32 Techno_FindOperator(void *target, Unk_GameObject112c **pad,
                        GameObject_s **operator_object) {
  if (LEGOCONTEXT_TECHNO == -1)
    return 0;
  for (i32 index = 0; index < 8; ++index) {
    if (Player[index] != 0 && Player[index]->b9db == LEGOCONTEXT_TECHNO &&
        Player[index]->techno != 0) {
      TECHNO_s *techno = Player[index]->techno;
      if ((techno->target_mode == 2 &&
           NuSpecialCompare((nuhspecial_s *)target,
                            (nuhspecial_s *)techno->controlled_object) != 0) ||
          Player[index]->techno->controlled_object == target) {
        if (pad != 0) {
          *pad = Player[index]->p112c;
        }
        if (operator_object != 0) {
          *operator_object = Player[index];
        }
        return 1;
      }
    }
  }
  return 0;
}

// Material view for the rope setup (bitfields as in menu_unk.cpp).
struct GRAPPLEMTL_s {
  u32 head; // 0x00
  u8 pad4[0x40 - 4];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 13;
  u8 pad44[0x70 - 0x44];
  f32 f70; // 0x70
  u16 tid; // 0x74
};

// GLOBAL: LEGOBATMAN 0x00a984c0
extern GRAPPLEMTL_s *GrappleMtls[4];

GRAPPLEMTL_s *NuMtlCreate(i32 count);
void NuMtlUpdate(GRAPPLEMTL_s *mtl);
void Unk007280b0(GRAPPLEMTL_s *mtl);
i32 Unk006e6060(char *name, variptr_u *buffer, variptr_u buffer_end);

struct Unk5a9830Inner {
  char pad0[0xa0];
  u32 flags;
};
struct Unk5a9830Obj {
  char pad0[0x198];
  Unk5a9830Inner **pp;
};

extern i32 g_unk0096049c;
extern i32 g_unk009604e0;
extern i32 g_unk009604e4;
extern i32 g_unk009604e8;
extern i32 HIGHGAMEOBJECT;
extern char *g_unk00ab364c;

// FUNCTION: LEGOBATMAN 0x005a9640
char *FindGameObjectByOwner(i32 a, char *skip, i32 c) {
  if (g_unk009604e0 == -1 || g_unk009604e4 == -1 || g_unk009604e8 == -1)
    return 0;
  char *obj = g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
    u32 fl = *(u32 *)(obj + 0x1fc);
    if ((fl & 1) && (fl & 0x1000) && skip != obj) {
      i8 id = *(i8 *)(obj + 0x9db);
      if (id != -1 &&
          (id == g_unk009604e0 || id == g_unk009604e4 || id == g_unk009604e8) &&
          *(i32 *)(obj + 0x9bc) == a)
        return obj;
      if (c != 0 && *(i32 *)(obj + 0x3ec) == c && g_unk0096049c != -1 &&
          id == g_unk0096049c)
        return obj;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a9700
static i32 FindTwoGameObjects(char **out, i32 a, char *skip, i32 c) {
  if (g_unk009604e0 == -1 || g_unk009604e4 == -1 || g_unk009604e8 == -1)
    return 0;
  if (out != 0) {
    out[1] = 0;
    out[0] = 0;
  }
  i32 n = 0;
  char *obj = g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
    u32 fl = *(u32 *)(obj + 0x1fc);
    if ((fl & 1) && (fl & 0x1000) && skip != obj) {
      i8 id = *(i8 *)(obj + 0x9db);
      if (id != -1 &&
          (id == g_unk009604e0 || id == g_unk009604e4 || id == g_unk009604e8) &&
          *(i32 *)(obj + 0x9bc) == a) {
        if (out != 0)
          out[n] = obj;
        n++;
      }
      if (n < 2) {
        if (c != 0 && *(i32 *)(obj + 0x3ec) == c && g_unk0096049c != -1 &&
            *(i8 *)(obj + 0x9db) == g_unk0096049c) {
          if (out != 0)
            out[n] = obj;
          n++;
        }
      }
      if (n == 2) {
        if (c == 0 && out != 0) {
          char *p = out[1];
          char *q = out[0];
          if (*(f32 *)(p + 0x988) < *(f32 *)(q + 0x988)) {
            out[0] = p;
            out[1] = q;
          }
        }
        return 2;
      }
    }
  }
  return n;
}

// STUB: LEGOBATMAN 0x005a9830
static Unk5a9830Inner *Unk5a9830(Unk5a9830Obj *o) {
  if (o->pp != 0) {
    Unk5a9830Inner *i = *o->pp;
    if (i != 0 && (i->flags & 0x4000) != 0 && (i->flags & 1) == 0)
      return i;
  }
  return 0;
}

extern f32 g_unk00851344;
extern const f64 g_unk00851018;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk5a9b80Ent {
  u8 pad0[0x24];
  f32 f24;
  f32 f28;
  f32 f2c;
  f32 f30;
  f32 f34;
  f32 f38;
  u8 pad3c[0x19c - 0x3c];
};
struct Unk5a9b80Obj {
  u8 pad0[0x51f4];
  Unk5a9b80Ent *ents;
  i32 count;
};

extern const f64 g_unk008513a0;
extern u8 g_unk00a984b8[];
struct Unk5a9ab0Tech {
  u8 pad0[0x1dc];
  f32 f1dc;
  u8 pad1e0[0x24d - 0x1e0];
  u8 b24d;
};
void FUN_005a9860(i32 count, void *pos, i32 zero, void **out, f32 *dist,
                  i32 one);

// STUB: LEGOBATMAN 0x005a9ab0
void *FUN_005a9ab0(Unk5a9b80Obj *obj, void *pos, Unk5a9ab0Tech *t,
                   f32 *out_dist, i32 one) {
  void *found;
  f32 d;
  if (obj->ents == 0) {
    return 0;
  }
  found = 0;
  if (t) {
    d = t->f1dc;
    if (!t->b24d && *(i32 *)g_unk00a984b8 == 0) {
      d = d + d;
    }
    d = d + g_unk008513a0;
    d = d * d;
  } else {
    d = g_unk00851344;
  }
  FUN_005a9860(obj->count, pos, (i32)t, &found, &d, one);
  if (t) {
    FUN_005a9860(4, pos, (i32)t, &found, &d, one);
  }
  if (out_dist) {
    *out_dist = d;
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005a9b80
Unk5a9b80Ent *FUN_005a9b80(Unk5a9b80Obj *obj, nuvec_s *pos) {
  nuvec_s center;
  Unk5a9b80Ent *found = 0;
  f32 best = g_unk00851344;
  Unk5a9b80Ent *e = obj->ents;
  i32 i;
  if (e == 0) {
    return 0;
  }
  for (i = 0; i < obj->count; i++, e++) {
    f32 d;
    f64 h = g_unk00851018;
    center.x = (e->f30 + e->f24) * h;
    center.y = (e->f34 + e->f28) * h;
    center.z = (e->f38 + e->f2c) * h;
    d = NuVecDistSqr(&center, pos, 0);
    if (d < best) {
      best = d;
      found = e;
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005aa1f0
void InitGrappleMtls(variptr_u *buffer, variptr_u *buffer_end) {
  char name[0x20];
  if (GrappleMtls[0] != 0)
    GrappleMtls[0]->head = 0x04040404;
  for (i32 i = 0; i < 4; i++) {
    GRAPPLEMTL_s *mtl = NuMtlCreate(1);
    if (mtl != 0) {
      mtl->f70 = 1.0f;
      mtl->filter_mode = 1;
      mtl->alpha_mode = 1;
      mtl->attrib8 = 0;
      mtl->attrib10 = 0;
      mtl->attrib12 = 2;
      mtl->z_mode = 0;
      mtl->attrib16 = 2;
      sprintf(name, "stuff\\Rope%i", i + 1);
      buffer->addr = (buffer->addr + 0xf) & ~0xf;
      i32 tid = Unk006e6060(name, buffer, *buffer_end);
      if (tid == 0) {
        Unk007280b0(mtl);
      } else {
        mtl->tid = tid;
        GrappleMtls[i] = mtl;
        NuMtlUpdate(mtl);
      }
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_techno_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_techno_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// The Grapple gizmo callbacks (Mac Grapples_*), named by their
// RegisterGizmo 0x5ab830 slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GRAPPLEROPEPOINT_s {
  nuvec_s pos; // 0x00
  u8 padc[0x24 - 0xc];
} GRAPPLEROPEPOINT;

typedef struct GRAPPLE_s {
  char name[0x10];         // 0x00
  nuvec_s position;        // 0x10
  u8 has_terrain_platform; // 0x1c
  u8 pad1d;
  u16 active : 1;                  // 0x1e
  u16 visible : 1;                 // 0x1e bit 1
  u16 disabled : 1;                // 0x1e bit 2
  u16 reversed : 1;                // 0x1e bit 3
  u16 b4 : 1;                      // 0x1e bit 4
  u16 no_special : 1;              // 0x1e bit 5
  u16 b6 : 2;                      // 0x1e bits 6-7
  u16 b8 : 8;                      // 0x1f
  u16 y_rotation;                  // 0x20
  u16 x_rotation;                  // 0x22
  nuvec_s ground_position;         // 0x24
  nuvec_s hook_position;           // 0x30
  nuvec_s shadow_probe_position;   // 0x3c
  u16 ground_x_rotation;           // 0x48
  u16 ground_z_rotation;           // 0x4a
  f32 f4c;                         // 0x4c
  f32 rope_length;                 // 0x50
  void *attached_object;           // 0x54
  f32 f58;                         // 0x58
  GRAPPLEROPEPOINT rope_points[6]; // 0x5c
  nuvec_s target_rope_points[6];   // 0x134
  nuhspecial_s display_special;    // 0x17c
  char name2[0x10];                // 0x188
  struct GIZMO_s *gizmo;           // 0x198
} GRAPPLE;

typedef struct GRAPPLEPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
} GRAPPLEPROGRESS;

i32 NuStrLen(const char *s);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
i32 Grapple_OccupiedUnk005a9640(GRAPPLE *grapple, i32 a, i32 b);
void Grapples_Update(void *world, void *unused, f32 dt);
void Grapples_Draw(void *world, void *unused, f32 dt);

i32 EdFileReadInt();
int NuSpecialExistsFn(nuhspecial_s *sp);
u16 EdFileReadUnsignedShort();
f32 EdFileReadFloat();
char EdFileReadChar();
u8 EdFileReadUnsignedChar();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x005a8e30
i32 Grapples_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char special_name[256];
  if (world->grapple_count == 0) {
    i32 version = EdFileReadInt();
    world->grapple_count = EdFileReadInt();
    for (i32 index = 0; index < world->grapple_count; index++) {
      EdFileRead(world->grapples[index].name, 16);
      EdFileReadNuVec(&world->grapples[index].position);
      if (version >= 2) {
        world->grapples[index].y_rotation = EdFileReadUnsignedShort();
      } else {
        EdFileReadUnsignedShort();
        world->grapples[index].y_rotation = EdFileReadUnsignedShort();
      }
      if (version >= 3)
        world->grapples[index].f4c = EdFileReadFloat();
      else
        world->grapples[index].f4c = 1.0f;
      if (version >= 4) {
        world->grapples[index].disabled = EdFileReadChar() != 0;
        world->grapples[index].rope_length = EdFileReadFloat();
      } else {
        world->grapples[index].disabled = 0;
        world->grapples[index].rope_length = 2.0f;
      }
      if (version >= 5)
        world->grapples[index].x_rotation = EdFileReadUnsignedShort();
      else
        world->grapples[index].x_rotation = 0;
      if (version >= 6)
        world->grapples[index].reversed = EdFileReadChar() != 0;
      else
        world->grapples[index].reversed = 0;
      memset(&world->grapples[index].display_special, 0, sizeof(nuhspecial_s));
      if (version >= 7) {
        i32 name_length = EdFileReadUnsignedChar();
        if (name_length > 0) {
          EdFileRead(special_name, name_length);
          special_name[name_length] = '\0';
          NuSpecialFind(world->scn140, &world->grapples[index].display_special,
                        special_name, 1);
        }
      }
      if (version >= 8)
        world->grapples[index].no_special = EdFileReadChar();
      else if (NuSpecialExistsFn(&world->grapples[index].display_special))
        world->grapples[index].no_special = 0;
      else
        world->grapples[index].no_special = 1;
      if (version >= 9)
        world->grapples[index].b6 = EdFileReadChar();
      else
        world->grapples[index].b6 = 0;
      if (version >= 10)
        EdFileRead(world->grapples[index].name2, 16);
      else
        world->grapples[index].name2[0] = '\0';
      if (version >= 11)
        world->grapples[index].b8 = EdFileReadChar();
      else
        world->grapples[index].b8 = 0x80;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a9160
void *Grapples_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->grapples = NULL;
  world->grapple_count = 0;
  if (world->current_level->max_grapples > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->grapples = (GRAPPLE *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_grapples * sizeof(GRAPPLE);
  }
  return world->grapples;
}

// FUNCTION: LEGOBATMAN 0x005a91b0
static void Grapple_ResetRopePoints(GRAPPLE *grapple) {
  f32 segment_length = grapple->rope_length / 6.0f;
  for (i32 i = 0; i < 6; i++) {
    grapple->target_rope_points[i].x = grapple->hook_position.x;
    grapple->target_rope_points[i].y =
        grapple->hook_position.y - (segment_length * (f32)i + segment_length);
    grapple->target_rope_points[i].z = grapple->hook_position.z;
  }
}

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

// FUNCTION: LEGOBATMAN 0x005a92b0
static void Grapple_ResetShadow(GRAPPLE *grapple, nuvec_s *offset,
                                nuvec_s *position, i32 has_terrain_platform) {
  if (offset != NULL) {
    NuVecRotateX(&grapple->hook_position, offset, grapple->x_rotation);
    NuVecRotateY(&grapple->hook_position, &grapple->hook_position,
                 grapple->y_rotation);
    NuVecAdd(&grapple->hook_position, &grapple->hook_position, position);
  } else {
    grapple->hook_position = *position;
  }
  grapple->position = *position;
  grapple->shadow_probe_position.x = grapple->hook_position.x;
  grapple->shadow_probe_position.y = grapple->hook_position.y - 0.1f;
  grapple->shadow_probe_position.z = grapple->hook_position.z;
  grapple->ground_position.x = grapple->hook_position.x;
  grapple->ground_position.z = grapple->hook_position.z;
  if (!has_terrain_platform)
    NewTerrPlatformsOff();
  f32 ground = GameShadow(NULL, &grapple->hook_position, 0.0f, -1);
  grapple->ground_position.y = ground;
  if (ground != 2000000.0) {
    grapple->ground_position.y = ground + 0.005f;
    FindAnglesZX(&ShadNorm, &grapple->ground_x_rotation,
                 &grapple->ground_z_rotation);
  }
}

// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;

// STUB: LEGOBATMAN 0x005a9390
// call site follows Grapple_ResetShadow's ebx convention; rope clamp also
// differs.
static void Grapple_Reset(GRAPPLE *grapple, nuvec_s *offset) {
  Grapple_ResetShadow(grapple, offset, &grapple->position,
                      grapple->has_terrain_platform);
  if (grapple->ground_position.y != 2000000.0) {
    f32 available =
        grapple->hook_position.y - (grapple->ground_position.y + 0.1f);
    if (grapple->rope_length > available) {
      if (0.7f > available)
        grapple->rope_length = 0.7f;
      else
        grapple->rope_length = available;
    }
  }
  Grapple_ResetRopePoints(grapple);
  for (i32 i = 0; i < 6; i++)
    grapple->rope_points[i].pos = grapple->target_rope_points[i];
  grapple->f58 = 0.0f;
  grapple->active = 1;
  grapple->visible = 1;
  grapple->has_terrain_platform = 0;
  if (grapple->name2[0] != '\0') {
    grapple->gizmo = GizmoFindByName(WorldInfo_CurrentlyActive()->gizmoSys2b0c,
                                     -1, grapple->name2);
    if (grapple->gizmo != NULL &&
        grapple->gizmo->type_id != blowup_gizmotype_id)
      grapple->gizmo = NULL;
  }
}

extern "C" int NuSPrintf(char *buf, char *fmt, ...);

// GLOBAL: LEGOBATMAN 0x0095fc14
extern nuvec_s GrapplePointOffset;
// GLOBAL: LEGOBATMAN 0x00a97e48
extern GRAPPLE DynamicGrapple[4];
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern f32 g_unk00851344;

// STUB: LEGOBATMAN 0x005a9c40
GRAPPLE *DynamicGrapple_FindNearest(nuvec_s *pos) {
  f32 best = g_unk00851344;
  GRAPPLE *result = 0;
  i32 n = 4;
  GRAPPLE *g = DynamicGrapple;
  do {
    if (g->attached_object != 0) {
      f32 d = NuVecDistSqr(pos, &g->position, 0);
      if (d < best) {
        best = d;
        result = g;
      }
    }
    g++;
  } while (--n != 0);
  return result;
}

i32 NuStrICmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x005a9cb0
GRAPPLE *DynamicGrapple_FindByName(char *name) {
  if (name == NULL)
    return NULL;
  GRAPPLE *g = DynamicGrapple;
  for (i32 i = 0; i < 4; i++, g++) {
    if (g->attached_object != NULL && NuStrICmp(g->name, name) != 0)
      return g;
  }
  return NULL;
}

// STUB: LEGOBATMAN 0x005a9520
// progress bit insert and the dynamic-grapple loop allocate differently.
void Grapples_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
  if (world == NULL)
    return;
  GRAPPLE *grapple = world->grapples;
  if (grapple != NULL) {
    for (i32 index = 0; index < world->grapple_count; index++, grapple++) {
      Grapple_Reset(&world->grapples[index], &GrapplePointOffset);
      if (progress != NULL && index < 32) {
        i32 word = index / 32;
        u32 bit = 1 << (index & 31);
        grapple->visible = (progress->visible[word] & bit) != 0;
        grapple->active = (progress->active[word] & bit) != 0;
      }
    }
  }
  for (i32 i = 0; i < 4; i++) {
    GRAPPLE *dynamic = &DynamicGrapple[i];
    NuSPrintf(dynamic->name, "dynamic%i", i + 1);
    dynamic->active = 1;
    dynamic->visible = 0;
    dynamic->y_rotation = 0;
    dynamic->attached_object = NULL;
    dynamic->has_terrain_platform = 1;
  }
}

struct Unk5aa2b0V {
  f32 x, y, z;
};
f32 *FUN_007163b0();
// FUNCTION: LEGOBATMAN 0x005aa2b0
void CameraFacingMtx(f32 *m, f32 *pos) {
  f32 *vp = (f32 *)FUN_007163b0();
  Unk5aa2b0V v;
  Unk5aa2b0V w;
  v.x = -vp[0];
  v.y = 0.0f;
  v.z = -vp[8];
  NuVecNorm((nuvec_s *)&v, (nuvec_s *)&v);
  m[0] = v.x;
  m[1] = v.y;
  m[2] = v.z;
  m[4] = 0.0f;
  m[5] = 1.0f;
  m[6] = 0.0f;
  w.x = -vp[2];
  w.y = 0.0f;
  w.z = -vp[10];
  NuVecNorm((nuvec_s *)&w, (nuvec_s *)&w);
  m[8] = w.x;
  m[9] = w.y;
  m[10] = w.z;
  m[11] = 0.0f;
  m[7] = 0.0f;
  m[3] = 0.0f;
  m[15] = 1.0f;
  m[12] = pos[0];
  m[13] = pos[1];
  m[14] = pos[2];
}

struct Pair_005aabd0 {
  i32 a, b;
};
i32 FUN_005a9700(char *entry, i32 x, i32 y, Pair_005aabd0 *out);
void FUN_005aa370(i32 a, i32 b);

// STUB: LEGOBATMAN 0x005aabd0
void FUN_005aabd0(char *world) {
  char *e = *(char **)(world + 0x51f4);
  Pair_005aabd0 p;
  if (e != 0) {
    for (i32 i = 0; i < *(i32 *)(world + 0x51f8); i++) {
      u16 f = *(u16 *)(e + 0x1e);
      if ((f & 4) && (f & 1) && (f & 2)) {
        if (FUN_005a9700(e, 0, 0, &p) > 0) {
          FUN_005aa370(p.a, p.b);
        }
      }
      e += 0x19c;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005aac40
void Grapple_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    GRAPPLE *grapple = (GRAPPLE *)gizmo->object;
    grapple->active = active != 0;
    if (grapple->active)
      grapple->f58 = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005aac70
void Grapple_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((GRAPPLE *)gizmo->object)->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x005aac90
i32 Grapples_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_grapples;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005aacb0
void Grapples_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->grapple_count; i++) {
    if (NuStrLen(world->grapples[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->grapples[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005aad20
char *Grapple_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GRAPPLE *)gizmo->object)->name : NULL;
}

// STUB: LEGOBATMAN 0x005aad30
// The original keeps two calls; case 2 pushes eax (known 0), so its
// arguments are some expression we have not guessed.
i32 Grapple_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  GRAPPLE *grapple = (GRAPPLE *)gizmo->object;
  if (grapple->visible && grapple->active) {
    switch (output) {
    case 1:
      if (Grapple_OccupiedUnk005a9640(grapple, 0, 0))
        return 1;
      break;
    case 2:
      if (Grapple_OccupiedUnk005a9640(grapple, 0, 0))
        return 1;
      break;
    default:
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005aad80
char *Grapple_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 1:
    return "Occupied";
  case 2:
    return "Occupied By 2";
  }
  return "Active";
}

// FUNCTION: LEGOBATMAN 0x005aada0
i32 Grapple_GetNumOutputs(GIZMO *gizmo) { return 3; }

// FUNCTION: LEGOBATMAN 0x005aadb0
void *Grapples_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GRAPPLEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005aadd0
void Grapples_ClearProgress(void *world, void *progress_ptr) {
  GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005aadf0
void Grapples_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Grapples_ClearProgress(NULL, progress);
  if (world != NULL && world->grapples != NULL) {
    GRAPPLE *grapple = world->grapples;
    for (i32 i = 0; i < world->grapple_count; i++, grapple++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!grapple->visible)
        progress->visible[word] &= ~bit;
      if (!grapple->active)
        progress->active[word] &= ~bit;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0095fc30
i32 grapple_gizmotype_id = -1;

struct Unk5aae80Plr {
  u8 pad0[0x80];
  u8 pos80[0x17c];
  u32 flags1fc;
  u8 pad200[0x257 - 0x200];
  u8 b257;
};
extern Unk5aae80Plr *g_unk00ab3960[8];
extern const f32 g_unk008513fc;
void FUN_005a9860(i32 count, void *pos, i32 zero, void **out, f32 *dist,
                  i32 one);

// STUB: LEGOBATMAN 0x005aae80
i32 FUN_005aae80(void) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world->grapple_count == 0) {
    return 0;
  }
  for (i32 pp = (i32)g_unk00ab3960; pp < (i32)&g_unk00ab3960[8]; pp += 4) {
    Unk5aae80Plr *p = *(Unk5aae80Plr **)pp;
    if (p && (p->flags1fc & 0x80) && (p->flags1fc & 0x1000) && !p->b257) {
      void *ents = world->grapples;
      if (ents) {
        void *found = 0;
        f32 dist = g_unk00851344;
        FUN_005a9860(world->grapple_count, (char *)p + 0x80, 0, &found, &dist,
                     1);
        if (found && g_unk008513fc > dist) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ab830
ADDGIZMOTYPE *Grapples_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x0095fd04
  static char *name = "Grapple";
  // GLOBAL: LEGOBATMAN 0x00a984d8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GRAPPLEPROGRESS);
  addtype.fns.get_max_gizmos_fn = Grapples_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Grapples_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = Grapples_Update;
  addtype.fns.draw_fn = Grapples_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Grapple_GetGizmoName;
  addtype.fns.get_output_fn = Grapple_GetOutput;
  addtype.fns.get_output_name_fn = Grapple_GetOutputName;
  addtype.fns.get_num_outputs_fn = Grapple_GetNumOutputs;
  addtype.fns.activate_fn = Grapple_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = Grapple_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Grapples_AllocateProgressData;
  addtype.fns.clear_progress_fn = Grapples_ClearProgress;
  addtype.fns.store_progress_fn = Grapples_StoreProgress;
  addtype.fns.reset_fn = Grapples_Reset;
  addtype.fns.reserve_buffer_space_fn = Grapples_ReserveBufferSpace;
  addtype.fns.load_fn = Grapples_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  grapple_gizmotype_id = type_id;
  return &addtype;
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_005a8d80(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_005a8de0(f32 *v) { NuVec4NormInline(v, v + 4); }

struct GrappleAngleObj {
  u8 pad[0x20];
  u16 angle; // 0x20
};

i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x005ab950
GRAPPLE *DynamicGrapple_Attach(void *object, u8 value) {
  for (i32 i = 0; i < 4; i++) {
    if (DynamicGrapple[i].attached_object == object)
      return &DynamicGrapple[i];
  }
  for (i32 i = 0; i < 4; i++) {
    if (DynamicGrapple[i].attached_object == NULL) {
      DynamicGrapple[i].visible = 1;
      DynamicGrapple[i].b4 = 1;
      DynamicGrapple[i].attached_object = object;
      DynamicGrapple[i].pad1d = value;
      return &DynamicGrapple[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005ab9d0
GRAPPLE *DynamicGrapple_Detach(void *object) {
  for (i32 i = 0; i < 4; i++) {
    if (DynamicGrapple[i].attached_object == object) {
      DynamicGrapple[i].visible = 0;
      DynamicGrapple[i].attached_object = NULL;
      return &DynamicGrapple[i];
    }
  }
  return NULL;
}

struct Unk5aba20Inner {
  u8 pad0[0x1e];
  u8 flags1e;
  u8 pad1f[0x28 - 0x1f];
  f32 f28;
  u8 pad2c[0x40 - 0x2c];
  f32 f40;
  u8 pad44[0x50 - 0x44];
  f32 f50;
};
struct Unk5aba20 {
  u8 pad0[0x17c];
  f32 f17c;
  u8 pad180[0x188 - 0x180];
  f32 f188;
  u8 pad18c[0x194 - 0x18c];
  f32 f194;
  u8 pad198[0x1a0 - 0x198];
  f32 f1a0;
  u8 pad1a4[0x9bc - 0x1a4];
  Unk5aba20Inner *p9bc;
  f32 Calc();
};

// GLOBAL: LEGOBATMAN 0x008510a8
extern const f64 g_unk008510a8;
// GLOBAL: LEGOBATMAN 0x00851338
extern const f64 g_unk00851338;
// GLOBAL: LEGOBATMAN 0x008522a0
extern const f64 g_unk008522a0;
// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;

// FUNCTION: LEGOBATMAN 0x005aba20
f32 Unk5aba20::Calc() {
  f32 t = f188 - f17c + p9bc->f28 + g_unk008510a8;
  f32 r;
  if (p9bc->f28 != g_unk00851338) {
    r = p9bc->f40 - t;
    if (r < 0.0f) {
      r = 0.0f;
    }
  } else {
    r = g_unk008522a0 - t;
  }
  if (p9bc->flags1e & 4) {
    f32 v = p9bc->f50 - (g_unk008510a8 + (f194 - f1a0) * g_unk00851018);
    if (v < r) {
      r = v;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x005abae0
static u16 Grapple_QuantizeAngle(GrappleAngleObj *obj, u16 angle) {
  if (abs(RotDiff(angle, (u16)(obj->angle + 0x4000))) <= 0x4000) {
    return obj->angle + 0x4000;
  }
  return obj->angle - 0x4000;
}

void Unk_InlineUser_Grapple_005abae0(GrappleAngleObj *obj, u16 angle,
                                     u16 *out) {
  out[0] = Grapple_QuantizeAngle(obj, angle);
}

struct GrappleSelView {
  char pad0[0x9bc];
  struct GrappleSelA *a;
  char pad1[0x112c - 0x9c0];
  struct GrappleSelB *b;
};
struct GrappleSelA {
  char pad0[0x1e];
  u8 flags;
  char pad1;
  u16 target;
};
struct GrappleSelB {
  char pad0[0x26];
  u16 base;
};

struct Unk5abb10Inner {
  u8 pad0[0x28];
  f32 f28;
};
struct Unk5abb10 {
  u8 pad0[0x5a];
  u16 s5a;
  u8 pad5c[0x68 - 0x5c];
  f32 f68;
  u8 pad6c[0x70 - 0x6c];
  f32 f70;
  u8 pad74[0x9bc - 0x74];
  GrappleAngleObj *p9bc;
  u8 pad9c0[0x9ca - 0x9c0];
  u16 s9ca;
  u8 pad9cc[0x112c - 0x9cc];
  Unk5abb10Inner *p112c;
};
extern i32 g_unk0095fc20;
i32 NuAtan2D(f32 dx, f32 dy);

// STUB: LEGOBATMAN 0x005abb10
void Unk_005abb10(Unk5abb10 *obj) {
  if (0.0f < obj->p112c->f28) {
    obj->s9ca = obj->s5a;
  } else if (obj->f68 != 0.0f || obj->f70 != 0.0f) {
    obj->s9ca = NuAtan2D(obj->f68, obj->f70);
  } else {
    obj->s9ca = obj->s5a;
  }
  if (g_unk0095fc20 == 1) {
    obj->s9ca = Grapple_QuantizeAngle(obj->p9bc, obj->s9ca);
  }
}

struct Unk5abdf0Obj {
  char pad0[0x50];
  void *model;
  char pad54[0x1fc - 0x54];
  u32 flags;
  char pad200[0x9d0 - 0x200];
  u16 anim;
};
extern i16 g_unk00961960, g_unk00961964;
extern f32 AnimSpeedZ(void *model, i32 animation);
extern u64 Cheats_CheckFlags(u64 flags);

// STUB: LEGOBATMAN 0x005abdf0
static void Unk5abdf0(Unk5abdf0Obj *o, f32 *out1, f32 *out2) {
  f32 s;
  if (out1 != 0) {
    if (g_unk00961960 != -1 && o->anim == (u16)g_unk00961960 &&
        (s = AnimSpeedZ(o->model, (i16)o->anim), s > 0.0f)) {
      if (!(0.5f <= s)) {
        s = 0.5f;
      }
    } else {
      s = 1.0f;
    }
    if ((o->flags & 0x80) && Cheats_CheckFlags(2) != 0) {
      s = s + s;
    }
    *out1 = s;
  }
  if (out2 != 0) {
    if (g_unk00961964 != -1 && o->anim == (u16)g_unk00961964 &&
        (s = AnimSpeedZ(o->model, (i16)o->anim), s > 0.0f)) {
      if (!(0.5f <= s)) {
        s = 0.5f;
      }
    } else {
      s = 0.75f;
    }
    if ((o->flags & 0x80) && Cheats_CheckFlags(2) != 0) {
      s = s + s;
    }
    *out2 = s;
  }
}

// STUB: LEGOBATMAN 0x005abf20
static u16 Grapple_SelectAngle(GrappleSelView *obj, u16 angle) {
  GrappleSelB *b = obj->b;
  GrappleSelA *a = obj->a;
  u32 base = b->base;
  if ((a->flags & 8) && RotDiff(angle, a->target) < 0) {
    base += 0xc000;
  } else {
    base += 0x4000;
  }
  return (u16)base;
}

u16 Unk_InlineUser_Grapple_005abf20(GrappleSelView *obj, u16 angle) {
  return Grapple_SelectAngle(obj, angle);
}

struct TechnoView_005ade50 {
  char pad0[0x9d9];
  u8 a;
  char pad1[0x15c2 - 0x9da];
  u8 b;
};

struct TechnoView_005adb00 {
  char pad0[0x998];
  f32 f998;
  char pad1[0x9d9 - 0x99c];
  u8 a;
  char pad2[0x9db - 0x9da];
  signed char id;
};
extern i32 g_unk009604e0;
extern i32 g_unk009604e4;
extern i32 g_unk009604e8;

struct TechnoView_005ac110 {
  char pad0[0x9bc];
  struct {
    char pad[0x20];
    u16 target;
  } *p9bc;
  char pad1[0x9cc - 0x9c0];
  u16 f9cc;
  char pad2[0x9e4 - 0x9ce];
  u32 flags;
};

struct TechnoView_005abf70 {
  char pad0[0x5a];
  u16 f5a;
  char pad1[0x9bc - 0x5c];
  struct {
    char pad[0x1e];
    u8 flags1e;
    char pad1[1];
    u16 target;
    char pad2[0x4c - 0x22];
    f32 f4c;
  } *p9bc;
  char pad2[0x9e4 - 0x9c0];
  u32 flags;
  char pad3[0x112c - 0x9e8];
  struct {
    char pad[0x28];
    f32 f28;
  } *p112c;
  char pad4[0x15be - 0x1130];
  u8 f15be;
};
extern i32 g_95fc34;

// STUB: LEGOBATMAN 0x005abf70
static void FUN_005abf70(TechnoView_005abf70 *t, u16 target, u16 angle, i32 *o1,
                         i32 *o2, i32 *o3, i32 *o4) {
  i32 a = 0;
  i32 b = 0;
  i32 r1 = 0;
  i32 r2 = 0;
  i32 d = RotDiff(0, target);
  u8 f = t->f15be;
  if (f & 1) {
    r1 = 1;
  } else if (f & 2) {
    r2 = 1;
  } else {
    i32 ad = abs(d);
    if (ad <= 0x2000) {
      r1 = 1;
    } else if (ad >= 0x6000) {
      r2 = 1;
    } else {
      f32 z = 0.0f;
      u32 bit = (t->p9bc->flags1e >> 2) & 1;
      if (bit && !(z != t->p9bc->f4c)) {
      } else if (!bit && g_95fc34 != r1) {
      } else if (d > 0) {
        b = 1;
        if (!(z < t->p112c->f28)) {
          u16 n = t->p9bc->target - 0x4000;
          t->flags &= 0xffdfffff;
          t->f5a = n;
          if (RotDiff(angle, n) < 0) {
            t->f5a += 0x8000;
            t->flags |= 0x200000;
          }
          t->flags |= 0x40;
        }
      } else {
        a = 1;
        if (!(z < t->p112c->f28)) {
          u16 n = t->p9bc->target + 0x4000;
          t->flags |= 0x200000;
          t->f5a = n;
          if (RotDiff(angle, n) > 0) {
            t->f5a += 0x8000;
            t->flags &= 0xffdfffff;
          }
          t->flags |= 0x40;
        }
      }
    }
  }
  if (t->p9bc->flags1e & 8) {
    r2 = 0;
    r1 = 0;
  }
  *o1 = r1;
  *o2 = r2;
  *o3 = a;
  *o4 = b;
}

// STUB: LEGOBATMAN 0x005ac110
static void FUN_005ac110(TechnoView_005ac110 *t, u16 angle, i32 flag) {
  if (flag) {
    t->flags |= 0x800000;
    t->f9cc = 0xa000;
  } else {
    t->flags &= 0xff7fffff;
    t->f9cc = 0xe000;
  }
  if (abs(RotDiff(angle, t->p9bc->target)) >= 0x4000) {
    t->flags |= 0x10000000;
  } else {
    t->flags &= 0xefffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005adb00
i32 FUN_005adb00(TechnoView_005adb00 *t) {
  signed char id = t->id;
  if (id != -1 &&
      (id == g_unk009604e0 || id == g_unk009604e4 || id == g_unk009604e8)) {
    u8 a = t->a;
    if (a == 1 || (a == 0 && t->f998 >= 0.5f)) {
      return 1;
    }
  }
  return 0;
}

i32 FUN_0073c990(f32 v);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

// STUB: LEGOBATMAN 0x005adb60
void FUN_005adb60(char *self, nuvec_s *out) {
  char *tgt = *(char **)(self + 0x9bc);
  Pair_005aabd0 p;
  FindTwoGameObjects((char **)&p, (i32)tgt, 0, 0);
  if (p.b != 0 && self == (char *)p.b) {
    NuVecSub(out, (nuvec_s *)(p.a + 0x190), (nuvec_s *)(tgt + 0x30));
    NuVecNorm(out, out);
    NuVecScale(out, out, *(f32 *)(self + 0x988));
    NuVecAdd(out, out, (nuvec_s *)(*(char **)(self + 0x9bc) + 0x3c));
  } else {
    out->x = 0.0f;
    out->y = -*(f32 *)(self + 0x988);
    out->z = 0.0f;
    f32 s = NuSinApprox(*(u16 *)(self + 0x9cc));
    i32 n = ((i32)(*(u8 *)(self + 0x9da) << 16)) / 360;
    NuVecRotateX(
        out, out,
        FUN_0073c990(s * n * *(f32 *)(*(char **)(self + 0x9bc) + 0x4c)));
    NuVecRotateY(out, out, *(u16 *)(self + 0x9ca));
    NuVecAdd(out, out, (nuvec_s *)(*(char **)(self + 0x9bc) + 0x3c));
  }
}

extern u16 g_unk00961974;
extern i32 g_unk009604e0;
i32 qrand(void);

// STUB: LEGOBATMAN 0x005adc70
i32 FUN_005adc70(char *self) {
  if (g_unk00961974 != 0xffff && *(u16 *)(self + 0x9d0) == g_unk00961974) {
    char *t = *(char **)(self + 0x9bc);
    *(f32 *)(self + 0x1440) =
        (*(f32 *)(t + 0x24) - *(f32 *)(self + 0x5c)) * 7.0;
    *(f32 *)(self + 0x1448) =
        (*(f32 *)(t + 0x2c) - *(f32 *)(self + 0x64)) * 7.0;
    return 0;
  }
  u8 m = *(u8 *)(self + 0x9d9);
  if (m == 1 && *(i8 *)(self + 0x9db) == g_unk009604e0) {
  L:
    *(f32 *)(self + 0x1440) =
        (*(f32 *)(self + 0x94c) - *(f32 *)(self + 0x190)) * 20.0;
    *(f32 *)(self + 0x1444) =
        (*(f32 *)(self + 0x950) - *(f32 *)(self + 0x194)) * 20.0;
    *(f32 *)(self + 0x1448) =
        (*(f32 *)(self + 0x954) - *(f32 *)(self + 0x198)) * 20.0;
    return 1;
  }
  if (m == 2)
    goto L;
  nuvec_s v;
  FUN_005adb60(self, &v);
  *(f32 *)(self + 0x1440) = (v.x - *(f32 *)(self + 0x190)) * 5.0;
  *(f32 *)(self + 0x1444) = (v.y - *(f32 *)(self + 0x194)) * 5.0;
  *(f32 *)(self + 0x1448) = (v.z - *(f32 *)(self + 0x198)) * 5.0;
  char *t = *(char **)(self + 0x9bc);
  if (t != 0 && (*(u8 *)(t + 0x1e) & 4) && *(u8 *)(self + 0x9da) == 0) {
    f32 amp = (f32)(*(f32 *)(self + 0x988) * 0.075);
    f64 sa = NuSinApprox(*(u16 *)(self + 0x9cc)) * amp;
    *(f32 *)(self + 0x1440) =
        (f32)(sa +
              ((f64)qrand() * 1.5259021893143654e-05 - 0.5) *
                  0.10000000149011612 +
              *(f32 *)(self + 0x1440));
    f32 c = NuSinApprox(*(u16 *)(self + 0x9cc) + 0x4000);
    *(f32 *)(self + 0x1448) =
        (f32)(((f64)qrand() * 1.5259021893143654e-05 - 0.5) *
                  0.10000000149011612 +
              c * amp + *(f32 *)(self + 0x1448));
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005ade50
void Techno_SetUnk15c2(TechnoView_005ade50 *t) {
  if (t->a != 1) {
    t->b = 2;
  }
}

struct Unk005ade70Inner {
  char pad0[0x30];
  f32 x;
  f32 y;
  f32 z;
};
struct Unk005ade70 {
  char pad0[0x988];
  f32 yoff;
  char pad1[0x9bc - 0x98c];
  Unk005ade70Inner *inner;
};

// FUNCTION: LEGOBATMAN 0x005ade70
i32 Unk_005ade70(Unk005ade70 *o, f32 *out) {
  out[0] = o->inner->x;
  out[1] = o->inner->y - o->yoff;
  out[2] = o->inner->z;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005adeb0
void FUN_005adeb0(char *o, f32 *out) {
  if (*(u8 *)(o + 0x9d9) == 1 && *(i8 *)(o + 0x9db) == g_unk009604e0) {
    out[0] = *(f32 *)(o + 0x94c);
    out[1] = *(f32 *)(o + 0x950) - (*(f32 *)(o + 0x188) - *(f32 *)(o + 0x17c));
    out[2] = *(f32 *)(o + 0x954);
  } else {
    ((u32 *)out)[0] = *(u32 *)(o + 0x5c);
    ((u32 *)out)[1] = *(u32 *)(o + 0x60);
    ((u32 *)out)[2] = *(u32 *)(o + 0x64);
  }
}

// STUB: LEGOBATMAN 0x005adf10
void FUN_005adf10(char *obj, f32 *out) {
  char *t = *(char **)(obj + 0x9bc);
  struct {
    char *a;
    char *b;
  } p;
  if (FUN_005a9700(t, 0, 0, (Pair_005aabd0 *)&p) == 2 && p.b == obj) {
    f32 *s = (f32 *)(p.a + 0x190);
    out[0] = s[0];
    out[1] = s[1];
    out[2] = s[2];
  } else {
    f32 *s = (f32 *)(t + 0x30);
    out[0] = s[0];
    out[1] = s[1];
    out[2] = s[2];
  }
}
