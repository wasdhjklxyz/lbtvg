// gameapi/unk_005fcc40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x005fcc40
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005fcc60
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x005fcc90
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x005fcdf0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005fce90
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005fcea0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005fcec0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x00969650
extern f32 g_unk00969650[8];

// FUNCTION: LEGOBATMAN 0x005fcee0
static void NuMtxSetRotationZInline(f32 *m, i32 a) {
  f32 cosx = NuSinApprox(a + 0x4000);
  f32 sinx = NuSinApprox(a);
  m[0] = cosx;
  m[1] = sinx;
  m[2] = 0.0f;
  m[3] = 0.0f;
  m[4] = -sinx;
  m[5] = cosx;
  m[6] = 0.0f;
  m[7] = 0.0f;
  m[8] = g_unk00969650[0];
  m[9] = g_unk00969650[1];
  m[10] = g_unk00969650[2];
  m[11] = g_unk00969650[3];
  m[12] = g_unk00969650[4];
  m[13] = g_unk00969650[5];
  m[14] = g_unk00969650[6];
  m[15] = g_unk00969650[7];
}

void Unk_InlineUser_005fcee0(f32 *m, i32 a) { NuMtxSetRotationZInline(m, a); }

// FUNCTION: LEGOBATMAN 0x005fcf70
static void NuMtxRotateXInline(f32 *m, i32 a);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005fcc40(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's ZipUp file (saga
// legoapi/props/objects/zipup.cpp, ZipUps_Load .. ZipUps_RegisterGizmo
// 0x5ff7f0); callbacks named by their RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include "gameobject_unk.h"
#include <stddef.h>

typedef struct ZIPUP_s {
  numtx_s lower_mtx;      // 0x00
  numtx_s upper_mtx;      // 0x40
  char name[0x10];        // 0x80
  nuvec_s lower_position; // 0x90
  nuvec_s hook_origin;    // 0x9c
  nuvec_s upper_position; // 0xa8
  u16 hook_x_rotation;    // 0xb4
  u16 hook_y_rotation;    // 0xb6
  nuvec_s hook_position;  // 0xb8
  u8 padc4[0xdc - 0xc4];
  GameObject_s *occupant; // 0xdc
  u8 pade0[0xe2 - 0xe0];
  u16 direction;    // 0xe2
  u16 facing_angle; // 0xe4
  u8 pade6[0xe8 - 0xe6];
  u16 config0 : 1;
  u16 config1 : 1;
  u16 config2 : 1;
  u16 has_upper : 1; // 0xe8 bit 3
  u16 config4 : 1;
  u16 config5 : 1;
  u16 active : 1;  // 0xe8 bit 6
  u16 visible : 1; // 0xe8 bit 7
  u16 in_use : 1;  // 0xe8 bit 8
  u16 b9 : 1;
  u16 b10 : 1; // 0xe8 bit 10
  u8 pade9[0xec - 0xea];
  f32 lower_ground_height; // 0xec
  f32 upper_ground_height; // 0xf0
  u16 lower_x_rotation;    // 0xf4
  u16 upper_x_rotation;    // 0xf6
  u16 lower_z_rotation;    // 0xf8
  u16 upper_z_rotation;    // 0xfa
  i16 lower_sfx;           // 0xfc
  i16 upper_sfx;           // 0xfe
  u8 lower_b100;           // 0x100
  u8 upper_b101;           // 0x101
  u8 pad102[0x104 - 0x102];
} ZIPUP;

typedef struct ZIPUPPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
} ZIPUPPROGRESS;

typedef struct ZIPUPSTATE_s {
  u8 pad0[0x0c];
  nuvec_s hook_offset; // 0x0c
  u8 pad18[0x30 - 0x18];
  u32 flags; // 0x30
  i16 sfx;   // 0x34
} ZIPUPSTATE;

i32 NuStrLen(const char *s);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
i32 Unk005c2ed0(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f);
i16 Unk00573e30(numtx_s *mtx, i32 sfx);
void Unk00574270(i32 handle);
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
i32 NuAtan2D(f32 dx, f32 dy);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

// GLOBAL: LEGOBATMAN 0x00962aac
extern ZIPUPSTATE *ZipUp_State;

// GLOBAL: LEGOBATMAN 0x00962ab8
static char *ZipUp_OutputNames[2] = {"Active", "InUse"};

// FUNCTION: LEGOBATMAN 0x005fd040
static void ZipUp_RestartSfx(ZIPUP *zipup) {
  if (zipup->lower_sfx != -1) {
    Unk00574270(zipup->lower_sfx);
    zipup->lower_sfx = -1;
  }
  if (zipup->upper_sfx != -1) {
    Unk00574270(zipup->upper_sfx);
    zipup->upper_sfx = -1;
  }
  if (zipup->config5 && ZipUp_State->sfx != -1) {
    if (zipup->lower_b100 != 2 && zipup->lower_sfx == -1)
      zipup->lower_sfx = Unk00573e30(&zipup->lower_mtx, ZipUp_State->sfx);
    if (zipup->has_upper && zipup->upper_b101 != 2 && zipup->upper_sfx == -1)
      zipup->upper_sfx = Unk00573e30(&zipup->upper_mtx, ZipUp_State->sfx);
  }
}

// FUNCTION: LEGOBATMAN 0x005fd100
i32 ZipUp_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo == NULL)
    return 0;
  ZIPUP *zipup = (ZIPUP *)gizmo->object;
  if (zipup == NULL)
    return 0;
  if (query & 1)
    return value != zipup->direction;
  if (value) {
    zipup->direction = 1;
    zipup->active = 0;
    return 1;
  }
  zipup->active = 1;
  zipup->direction = 0;
  return 1;
}

i32 EdFileReadInt();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
u16 EdFileReadUnsignedShort();
u8 EdFileReadUnsignedChar();

// FUNCTION: LEGOBATMAN 0x005fd160
i32 ZipUps_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 i = 0;
  if (world->zipup_count == 0) {
    i32 version = EdFileReadInt();
    world->zipup_count = EdFileReadInt();
    for (i = 0; i < world->zipup_count; i++) {
      EdFileRead(world->zipups[i].name, 0x10);
      EdFileReadNuVec(&world->zipups[i].lower_position);
      EdFileReadNuVec(&world->zipups[i].hook_origin);
      EdFileReadNuVec(&world->zipups[i].upper_position);
      world->zipups[i].hook_x_rotation = EdFileReadUnsignedShort();
      world->zipups[i].hook_y_rotation = EdFileReadUnsignedShort();
      world->zipups[i].config0 = EdFileReadUnsignedChar() != 0;
      world->zipups[i].config1 = EdFileReadUnsignedChar() != 0;
      world->zipups[i].has_upper = EdFileReadUnsignedChar() != 0;
      if (version >= 2)
        world->zipups[i].config4 = EdFileReadUnsignedChar() != 0;
      else
        world->zipups[i].config4 = 1;
      if (version >= 3)
        world->zipups[i].config5 = EdFileReadUnsignedChar() != 0;
      else
        world->zipups[i].config5 = 0;
      if (version >= 4)
        world->zipups[i].config2 = EdFileReadUnsignedChar() != 0;
      else
        world->zipups[i].config2 = 1;
      if (version >= 5)
        world->zipups[i].b10 = EdFileReadUnsignedChar() != 0;
      else
        world->zipups[i].b10 = 0;
      if (version >= 6) {
        world->zipups[i].lower_b100 = EdFileReadUnsignedChar();
        world->zipups[i].upper_b101 = EdFileReadUnsignedChar();
      } else {
        world->zipups[i].lower_b100 = 0;
        world->zipups[i].upper_b101 = 0;
      }
      world->zipups[i].lower_sfx = -1;
      world->zipups[i].upper_sfx = -1;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005fd440
void ZipUps_InitTerrain(WORLDINFO_s *world) {
  for (i32 i = 0; i < world->zipup_count; i++)
    ZipUp_RestartSfx(&world->zipups[i]);
}

// FUNCTION: LEGOBATMAN 0x005fd490
void *ZipUps_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->zipups = NULL;
  world->zipup_count = 0;
  if (world->current_level->max_zipups > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->zipups = (ZIPUP *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_zipups * sizeof(ZIPUP);
  }
  return world->zipups;
}

// FUNCTION: LEGOBATMAN 0x005fd4e0
static void ZipUp_ResetUnk005fd4e0(ZIPUP *zipup) {
  NuVecRotateX(&zipup->hook_position, &ZipUp_State->hook_offset,
               zipup->hook_x_rotation);
  NuVecRotateY(&zipup->hook_position, &zipup->hook_position,
               zipup->hook_y_rotation);
  NuVecAdd(&zipup->hook_position, &zipup->hook_origin, &zipup->hook_position);
  if (zipup->config5 && ZipUp_State->sfx != -1) {
    zipup->lower_ground_height = zipup->lower_position.y;
    zipup->lower_z_rotation = 0;
    zipup->lower_x_rotation = 0;
    zipup->upper_ground_height = zipup->upper_position.y;
    zipup->upper_z_rotation = 0;
    zipup->upper_x_rotation = 0;
  } else {
    NewTerrPlatformsOff();
    zipup->lower_ground_height =
        GameShadow(NULL, &zipup->lower_position, g_unk009ca98c, -1);
    if (zipup->lower_ground_height != 2000000.0) {
      zipup->lower_ground_height += 0.005f;
      FindAnglesZX(&ShadNorm, &zipup->lower_x_rotation,
                   &zipup->lower_z_rotation);
    }
    NewTerrPlatformsOff();
    zipup->upper_ground_height =
        GameShadow(NULL, &zipup->upper_position, g_unk009ca98c, -1);
    if (zipup->upper_ground_height != 2000000.0) {
      zipup->upper_ground_height += 0.005f;
      FindAnglesZX(&ShadNorm, &zipup->upper_x_rotation,
                   &zipup->upper_z_rotation);
    }
  }
  zipup->facing_angle =
      NuAtan2D(zipup->upper_position.x - zipup->lower_position.x,
               zipup->upper_position.z - zipup->lower_position.z);
  zipup->in_use = 0;
  zipup->occupant = NULL;
  zipup->active = 1;
  zipup->visible = 1;
  NuMtxSetRotationY(&zipup->lower_mtx, zipup->facing_angle);
  NuMtxTranslate(&zipup->lower_mtx, &zipup->lower_position);
  NuMtxSetRotationY(&zipup->upper_mtx, zipup->facing_angle + 0x8000);
  NuMtxTranslate(&zipup->upper_mtx, &zipup->upper_position);
}

// FUNCTION: LEGOBATMAN 0x005fd6e0
void ZipUps_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
  if (world == NULL)
    return;
  ZIPUP *zipup = world->zipups;
  if (zipup == NULL)
    return;
  for (i32 i = 0; i < g_unk00960894->zipup_count; i++, zipup++) {
    ZipUp_ResetUnk005fd4e0(zipup);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      zipup->visible = (progress->visible[word] & bit) != 0;
      zipup->active = (progress->active[word] & bit) != 0;
    }
  }
}

struct Unk5fead0Inner {
  char pad0[0x1ec];
  i8 idx1ec;
  char pad1ed[0x1f0 - 0x1ed];
  i8 idx1f0;
  char pad1f1[0x20a - 0x1f1];
  i8 idx20a;
};
struct Unk5fead0Mid {
  char pad0[0x24];
  Unk5fead0Inner *inner;
};
struct Unk5fead0Tbl {
  char pad0[0x14];
  i32 flag[1];
};
struct Unk5fead0Obj {
  char pad0[0x50];
  Unk5fead0Tbl *tbl;
  Unk5fead0Mid *mid;
  char pad58[0x80 - 0x58];
  f32 x80, y84, z88;
  char pad8c[0xb0 - 0x8c];
  f32 yb0;
  char padb4[0x258 - 0xb4];
  u8 flag258;
};

struct Unk5fd7a0Ent {
  char pad0[0x24 * 4];
  f32 pos[9];
  char pad_b4[0xe8 - 0xb4];
  u16 flags;
  f32 lim[2];
  char pad_f4[0x104 - 0xf4];
};
struct Unk5fd7a0Mid {
  char pad0[0x24];
  struct {
    char pad0[0x148];
    u32 flags;
  } *inner;
};
struct Unk5fd7a0Obj {
  char pad0[0x54];
  Unk5fd7a0Mid *mid;
};
struct Unk5fd7a0World {
  char pad0[0x4798];
  Unk5fd7a0Ent *ents;
  i32 count;
};
struct Unk5fd7a0Vec {
  f32 x, y, z;
};
extern "C" f32 NuVecDistSqr(void *a, void *b, void *d);
extern f64 g_unk00851338;

// STUB: LEGOBATMAN 0x005fd7a0
Unk5fd7a0Ent *FUN_005fd7a0(Unk5fd7a0World *world, void *pos, f32 radius,
                           f32 *out_dist, i32 *out_slot, u8 *obj) {
  Unk5fd7a0Ent *e = world->ents;
  f32 best;
  i32 i;
  Unk5fd7a0Ent *result;
  if (e == NULL) {
    return NULL;
  }
  best = radius + 0.25;
  result = NULL;
  i = 0;
  best = best * best;
  if (world->count > 0) {
    do {
      if (obj != NULL) {
        u32 fl = e->flags;
        if (!(fl & 0x40) || !(fl & 0x80)) {
          goto next;
        }
        if (fl & 0x20) {
          if (!(((Unk5fd7a0Obj *)obj)->mid->inner->flags & 0x200)) {
            goto next;
          }
          if (!(*(u32 *)(obj + 0x1418) & 0x400000)) {
            goto run;
          }
          goto next;
        } else {
          if (((Unk5fd7a0Obj *)obj)->mid->inner->flags & 0x200) {
            if (!(*(u32 *)(obj + 0x1418) & 0x400000)) {
              goto next;
            }
          }
          if (!(fl & 2) && obj[0x24c] != 0xff) {
            goto next;
          }
        }
      }
    run: {
      i32 k;
      for (k = 0; k < 3; k++) {
        Unk5fd7a0Vec v;
        f32 d;
        if (obj != NULL) {
          if (k == 1) {
            continue;
          }
          if (k == 2 && !(e->flags & 8)) {
            continue;
          }
          if (e->lim[k != 0] == g_unk00851338) {
            v.y = e->pos[k * 3 + 1];
          } else {
            v.y = *(f32 *)((u8 *)e + 0xec + (k != 0) * 4);
          }
        } else {
          v.y = e->pos[k * 3 + 1];
        }
        v.x = e->pos[k * 3];
        v.z = e->pos[k * 3 + 2];
        d = NuVecDistSqr(pos, &v, 0);
        if (d < best) {
          best = d;
          result = e;
          if (out_slot != NULL) {
            *out_slot = k;
          }
        }
      }
    }
    next:
      i++;
      e++;
    } while (i < world->count);
  }
  if (out_dist != NULL) {
    *out_dist = best;
  }
  return result;
}

// STUB: LEGOBATMAN 0x005fead0
static void FUN_005fead0(Unk5fead0Obj *obj, f32 *out) {
  Unk5fead0Inner *in = obj->mid->inner;
  i32 idx = in->idx20a;
  if ((idx == -1 || obj->tbl->flag[idx] == 0 || obj->flag258 == 0) &&
      ((idx = in->idx1f0) == -1 || obj->tbl->flag[idx] == 0 ||
       obj->flag258 == 0) &&
      ((idx = in->idx1ec) == -1 || obj->tbl->flag[idx] == 0 ||
       obj->flag258 == 0)) {
    out[0] = obj->x80;
    out[1] = obj->yb0 + obj->y84;
    out[2] = obj->z88;
    return;
  }
  f32 *p = (f32 *)((char *)obj + idx * 64 + 0xbc8);
  out[0] = p[0];
  out[1] = p[1];
  out[2] = p[2];
}

// FUNCTION: LEGOBATMAN 0x005feb80
void ZipUps_Update(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  ZipUp_State->flags &= ~2;
  ZIPUP *zipup = world->zipups;
  if (zipup == NULL)
    return;
  if (Unk005c2ed0(0x100000, 0, 0, -1, 0, 0))
    ZipUp_State->flags |= 2;
  for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
    if (zipup->occupant != NULL && zipup->occupant->b9db == -1) {
      zipup->occupant->flags9e4 &= ~0x20;
      zipup->in_use = 0;
      zipup->occupant->techno = NULL;
      zipup->occupant = NULL;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0096055c
extern i32 g_unk0096055c; // the zipup special move

// FUNCTION: LEGOBATMAN 0x005fed80
void ZipUp_Release(GameObject_s *obj) {
  if (obj->b9db == g_unk0096055c && obj->techno != NULL) {
    ((ZIPUP *)obj->techno)->in_use = 0;
    obj->techno = NULL;
  }
}

void ZipUps_Draw(void *world, void *unused, f32 dt);

struct ZipDrawView {
  char pad0[0x90];
  nuvec_s pos[2];
  char pad1[0xec - 0xa8];
  f32 y[2];
  u16 rotx[2];
  u16 rotz[2];
};
struct ZipDrawWorld {
  char pad0[0x2b04];
  char *specials;
};
void NuMtxRotateZ(numtx_s *m, i32 a);
void NuMtxRotateX(numtx_s *m, i32 a);
i32 NuSpecialDrawAtAlpha(void *handle, numtx_s *matrix, f32 alpha);

// STUB: LEGOBATMAN 0x005fedc0
static void ZipUp_DrawPart(ZipDrawView *z, i32 idx, i32 slot, u16 angle,
                           ZipDrawWorld *world, f32 alpha) {
  numtx_s mtx;
  nuvec_s v;
  if (slot == -1)
    return;
  slot <<= 4;
  if (world->specials[slot + 0xe] == 0)
    return;
  i32 b = idx != 0;
  NuMtxSetRotationY(&mtx, angle);
  NuMtxRotateZ(&mtx, z->rotz[b]);
  NuMtxRotateX(&mtx, z->rotx[b]);
  v.x = z->pos[idx].x;
  v.y = z->y[b];
  v.z = z->pos[idx].z;
  NuMtxTranslate(&mtx, &v);
  NuSpecialDrawAtAlpha(world->specials + slot, &mtx, alpha);
}

// FUNCTION: LEGOBATMAN 0x005ff4c0
void ZipUp_Activate(GIZMO *gizmo, i32 active) {
  ZIPUP *zipup = (ZIPUP *)gizmo->object;
  if (active) {
    zipup->direction = 0;
    zipup->active = 1;
  } else {
    zipup->active = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005ff4f0
static void ZipUp_SetVisible(ZIPUP *zipup, i32 visible) {
  zipup->visible = visible != 0;
  if (zipup->visible) {
    if (ZipUp_State->sfx == -1)
      return;
    if (zipup->lower_sfx == -1 && zipup->lower_b100 != 2)
      zipup->lower_sfx = Unk00573e30(&zipup->lower_mtx, ZipUp_State->sfx);
    if (zipup->has_upper && zipup->upper_sfx == -1 && zipup->upper_b101 != 2)
      zipup->upper_sfx = Unk00573e30(&zipup->upper_mtx, ZipUp_State->sfx);
  } else {
    if (zipup->lower_sfx != -1) {
      Unk00574270(zipup->lower_sfx);
      zipup->lower_sfx = -1;
    }
    if (zipup->upper_sfx != -1) {
      Unk00574270(zipup->upper_sfx);
      zipup->upper_sfx = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ff5e0
void ZipUp_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL) {
    ZIPUP *zipup = (ZIPUP *)gizmo->object;
    if (zipup != NULL)
      ZipUp_SetVisible(zipup, visible);
  }
}

// FUNCTION: LEGOBATMAN 0x005ff600
i32 ZipUps_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_zipups;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ff620
void ZipUps_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                      void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->zipup_count; i++) {
    if (NuStrLen(world->zipups[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->zipups[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005ff690
char *ZipUp_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((ZIPUP *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005ff6b0
void *ZipUps_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(ZIPUPPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005ff6d0
void ZipUps_ClearProgress(void *world, void *progress_ptr) {
  ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005ff6f0
void ZipUps_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  ZipUps_ClearProgress(NULL, progress);
  if (world != NULL && world->zipups != NULL) {
    ZIPUP *zipup = world->zipups;
    for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!zipup->visible)
        progress->visible[word] &= ~bit;
      if (!zipup->active)
        progress->active[word] &= ~bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ff780
char *ZipUp_GetOutputName(GIZMO *gizmo, i32 output) {
  if ((u32)output <= 1)
    return ZipUp_OutputNames[output];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005ff7a0
i32 ZipUp_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x005ff7b0
i32 ZipUp_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  if (gizmo != NULL) {
    ZIPUP *zipup = (ZIPUP *)gizmo->object;
    switch (output) {
    case 0:
      if (zipup->active)
        return 1;
      break;
    case 1:
      if (zipup->in_use)
        return 1;
      break;
    }
  }
  return 0;
}

i32 ZipUps_Load(void *world, void *unused);

// GLOBAL: LEGOBATMAN 0x00962ab0
i32 zipup_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x005ff7f0
ADDGIZMOTYPE *ZipUps_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00962b6c
  static char *name = "ZipUp";
  // GLOBAL: LEGOBATMAN 0x00aca5b8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(ZIPUPPROGRESS);
  addtype.fns.get_max_gizmos_fn = ZipUps_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = ZipUps_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = ZipUps_Update;
  addtype.fns.draw_fn = ZipUps_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = ZipUp_GetGizmoName;
  addtype.fns.get_output_fn = ZipUp_GetOutput;
  addtype.fns.get_output_name_fn = ZipUp_GetOutputName;
  addtype.fns.get_num_outputs_fn = ZipUp_GetNumOutputs;
  addtype.fns.activate_fn = ZipUp_Activate;
  addtype.fns.activate_rev_fn = ZipUp_ActivateRev;
  addtype.fns.set_visibility_fn = ZipUp_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = ZipUps_AllocateProgressData;
  addtype.fns.clear_progress_fn = ZipUps_ClearProgress;
  addtype.fns.store_progress_fn = ZipUps_StoreProgress;
  addtype.fns.reset_fn = ZipUps_Reset;
  addtype.fns.reserve_buffer_space_fn = ZipUps_ReserveBufferSpace;
  addtype.fns.load_fn = ZipUps_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  zipup_gizmotype_id = type_id;
  return &addtype;
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_005fcc90(f32 a) { return NuASin(a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005fcf70(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
}

struct Unk5ff920Mtl {
  char pad0[0x40];
  u32 flags40;
  char pad44[0x70 - 0x44];
  f32 f70;
  i16 s74;
};
extern Unk5ff920Mtl *g_unk00aca5b0;
Unk5ff920Mtl *NuMtlCreate3D(i32 count);
void NuMtlUpdate(Unk5ff920Mtl *mtl);
void NuStrCat(char *dst, const char *src);
i32 FUN_006e6060(char *path, VARIPTR *buffer, void *tex);

// FUNCTION: LEGOBATMAN 0x005ff920
void FUN_005ff920(char *name, VARIPTR *buffer, void **tex) {
  char path[0x40] = "stuff\\";
  g_unk00aca5b0 = 0;
  if (name != 0) {
    NuStrCat(path, name);
    buffer->addr = (buffer->addr + 0xf) & ~0xf;
    i32 id = FUN_006e6060(path, buffer, *tex);
    if (id == 0) {
      g_unk00aca5b0 = 0;
      return;
    }
    g_unk00aca5b0 = NuMtlCreate3D(1);
    g_unk00aca5b0->flags40 &= 0xfffffcff;
    g_unk00aca5b0->flags40 &= 0xfffff3ff;
    g_unk00aca5b0->f70 = 1.0f;
    g_unk00aca5b0->flags40 &= 0xffff3fff;
    g_unk00aca5b0->flags40 &= 0xfffffff0;
    g_unk00aca5b0->flags40 = (g_unk00aca5b0->flags40 & 0xffffffdf) | 0x10;
    g_unk00aca5b0->flags40 &= 0xfffcffff;
    g_unk00aca5b0->s74 = (i16)id;
    NuMtlUpdate(g_unk00aca5b0);
  }
}
