// gameapi/unk_005b2ce0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005b2df0
static void NuMtxSetRotationYInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005b2e90
static void NuMtxRotateYInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x005b2ce0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005b2d00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b2da0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b2db0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005b2dd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005b2ce0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_005b2ce0(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_005b2ce0(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// The rest of this TU is the Mac's Spinner file (GizSpinner_Load 0x5b30f0 ..
// Spinner_RegisterGizmo 0x5b6b00); callbacks named by their RegisterGizmo
// slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "gameobject_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct SPINNERARM_s {
  numtx_s mtx;     // 0x00
  i16 platform_id; // 0x40
  u8 pad42[2];
} SPINNERARM;

typedef struct SPINNER_s {
  numtx_s mtx;          // 0x00
  char name[0x10];      // 0x40
  nuhspecial_s special; // 0x50
  nuvec_s position;     // 0x5c
  void *parts;          // 0x68
  void *anim_obj;       // 0x6c
  f32 f70;              // 0x70
  u8 pad74[0x7c - 0x74];
  u16 s7c;     // 0x7c
  u16 s7e;     // 0x7e
  u16 s80;     // 0x80
  u16 s82;     // 0x82
  u32 flags84; // 0x84
  u8 pad88;
  u8 b89;  // 0x89
  u8 b8a;  // 0x8a
  u8 type; // 0x8b, arm count
  u16 s8c; // 0x8c
  u8 pad8e[2];
  f32 f90; // 0x90
  u8 pad94[0xa0 - 0x94];
  f32 fa0; // 0xa0
  u8 pada4[0xa8 - 0xa4];
  u8 num_outputs; // 0xa8
  u8 pada9;
  union {
    struct {
      u16 add_gizmo : 1; // 0xaa
      u16 paused : 1;    // 0xaa bit 1
      u16 baa_2 : 1;     // 0xaa bit 2
      u16 baa_3 : 2;     // 0xaa bits 3-4
      u16 baa_5 : 1;     // 0xaa bit 5
      u16 baa_6 : 1;     // 0xaa bit 6
      u16 baa_7 : 1;     // 0xaa bit 7
    };
    i16 flagsaa;  // 0xaa
    u16 uflagsaa; // 0xaa
  };
  i16 platform_id; // 0xac
  u8 padae[2];
  SPINNERARM arms[8]; // 0xb0
  u8 pad2d0[0x2e0 - 0x2d0];
  f32 output_frames[(0x314 - 0x2e0) / 4]; // 0x2e0
} SPINNER;

typedef struct SPINNERPROGRESS_s {
  u8 data[0x100];
} SPINNERPROGRESS;

// GLOBAL: LEGOBATMAN 0x0095fe64
extern char Spinner_OutputNameBuf[];

i32 NuStrLen(const char *s);
i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *dst, const char *src);
char *NuIToA(i32 value, char *buffer, i32 radix);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void *Unk00603df0(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
void *Unk00603bc0(variptr_u *buf, variptr_u *buf_end, void *pool,
                  struct GAMEANIMSYS_s *anim_sys);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
extern nuhspecial_s g_unk00ab05ac;
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern nuhspecial_s thingsSceneBase;
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

struct Unk5b2ff0Obj {
  char pad0[0x50];
  nuhspecial_s special;
  char pad_after[0x78 - 0x50 - sizeof(nuhspecial_s)];
  f32 f78;
  u16 s7c;
  char pad7e[4];
  u16 s82;
  u32 f84;
  char pad88[3];
  u8 b8b;
  u16 s8c;
  char pad8e[6];
  f32 f94;
  f32 f98;
  f32 f9c;
  char pada0[8];
  u8 ba8;
  char pada9[0x2d8 - 0xa9];
  f32 f2d8;
};

// STUB: LEGOBATMAN 0x005b2ff0
static void FUN_005b2ff0(Unk5b2ff0Obj *o) {
  nuvec_s min, max, min2, max2;
  f32 a, b;
  NuSpecialGetBounds(&o->special, &min, &max);
  if (NuSpecialCompare(&thingsSceneBase, &o->special) != 0) {
    NuSpecialGetBounds(&g_unk00ab05ac, &min2, &max2);
    NuVecAdd(&min, &min, &min2);
    NuVecAdd(&max, &max, &max2);
  }
  a = max.x - min.x;
  b = max.z - min.z;
  f32 m = a > b ? a : b;
  u16 cx = o->s82;
  o->f94 = m;
  o->f84 |= 8;
  o->f78 = 1.0f;
  o->b8b = 4;
  o->f2d8 = 1.0f;
  o->s8c = 0;
  o->s7c = cx;
  o->f9c = (f32)(o->f94 * 0.5);
  o->ba8 = 1;
  o->f94 = (f32)(o->f94 * 0.4);
  o->f98 = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x005b39b0
void *GizSpinner_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->spinners = NULL;
  world->spinner_count = 0;
  if (world->current_level->max_spinners != 0) {
    world->spinner_pool =
        Unk00603df0(&world->buf104, &world->bufEnd108, 4,
                    world->current_level->max_spinneranim_objs);
    world->spinners = (SPINNER *)GameBufferAlloc(
        &world->buf104, &world->bufEnd108,
        world->current_level->max_spinners * sizeof(SPINNER));
    for (i32 i = 0; i < world->current_level->max_spinners; i++)
      world->spinners[i].parts =
          Unk00603bc0(&world->buf104, &world->bufEnd108, world->spinner_pool,
                      world->game_anim_sys);
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
  }
  return world->spinners;
}

i32 NuSpecialGetInstanceix(nuhspecial_s *special);
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
void NuMtxSetIdentity(numtx_s *m);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" i16 NewPlatPickupInst(numtx_s *m, i32 type);
extern "C" void PlatInstRotate(i32 id, i32 rotate);
extern "C" i32 NewPlatInst(numtx_s *m, i32 instance);

// GLOBAL: LEGOBATMAN 0x00ab05b8
extern nuhspecial_s thingsSceneBase;
// GLOBAL: LEGOBATMAN 0x0095fe54
extern i32 LEGOTHINGSSCENE_TER_SPINBASE;
// GLOBAL: LEGOBATMAN 0x0095fe58
extern i32 LEGOTHINGSSCENE_TER_SPINARM;

// from saga legoapi/gizmos/door/gizspinner.cpp
// FUNCTION: LEGOBATMAN 0x005b3a90
void GizSpinners_InitTerrain(WORLDINFO_s *world) {
  i32 use_default_terrain = 0;
  if (world->spinners == NULL)
    return;

  for (i32 index = 0; index < world->current_level->max_spinners; ++index) {
    if (world->spinners[index].add_gizmo) {
      i32 instance = NuSpecialGetInstanceix(&world->spinners[index].special);
      FindPlatInst(instance);
      numtx_s matrix;
      NuMtxSetIdentity(&matrix);
      NuMtxSetRotationY(&matrix, 0);
      NuMtxRotateY(&matrix, world->spinners[index].s7c);
      NuMtxTranslate(&matrix, &world->spinners[index].position);
      world->spinners[index].mtx = matrix;

      if (NuSpecialCompare(&world->spinners[index].special, &thingsSceneBase) !=
          0)
        use_default_terrain = 1;
      if (use_default_terrain != 0) {
        if (LEGOTHINGSSCENE_TER_SPINBASE != -1)
          world->spinners[index].platform_id = NewPlatPickupInst(
              &world->spinners[index].mtx, LEGOTHINGSSCENE_TER_SPINBASE);
        else
          world->spinners[index].platform_id = -1;
        for (i32 arm = 0; arm < world->spinners[index].type; ++arm) {
          if (LEGOTHINGSSCENE_TER_SPINARM != -1)
            world->spinners[index].arms[arm].platform_id =
                NewPlatPickupInst(&world->spinners[index].arms[arm].mtx,
                                  LEGOTHINGSSCENE_TER_SPINARM);
          else
            world->spinners[index].arms[arm].platform_id = -1;
          PlatInstRotate(world->spinners[index].arms[arm].platform_id, 1);
        }
      } else {
        world->spinners[index].platform_id =
            (i16)NewPlatInst(&world->spinners[index].mtx, instance);
        for (i32 arm = 0; arm < world->spinners[index].type; ++arm)
          world->spinners[index].arms[arm].platform_id = -1;
      }
    }
  }
}

char *NuSpecialGetName(nuhspecial_s *sp);
i32 NuStrCmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x005b3ce0
SPINNER *GizSpinner_FindBySpecialName(void *world_ptr, char *name) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL || name == NULL)
    return NULL;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    SPINNER *spinner = &world->spinners[i];
    if (spinner != NULL && spinner->add_gizmo &&
        NuStrCmp(NuSpecialGetName(&spinner->special), name) == 0)
      return spinner;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005b3fb0
void GizSpinner_PanelDraw(void *world, void *unused, f32 dt) {}

// FUNCTION: LEGOBATMAN 0x005b3fc0
i32 GizSpinner_GetMaxGizmos(void *world_ptr) {
  return ((WORLDINFO_s *)world_ptr)->current_level->max_spinners;
}

// FUNCTION: LEGOBATMAN 0x005b3fe0
void GizSpinner_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                          void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->spinners == NULL)
    return;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    if (world->spinners[i].add_gizmo && NuStrLen(world->spinners[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->spinners[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005b4070
char *GizSpinner_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((SPINNER *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005b4090
char *GizSpinner_GetOutputName(GIZMO *gizmo, i32 output) {
  SPINNER *spinner = (SPINNER *)gizmo->object;
  if (output < 0 || output > spinner->num_outputs)
    return NULL;
  if (spinner->num_outputs >= 2) {
    f32 pct = (f32)output / (spinner->num_outputs - 1);
    pct *= 100.0f;
    NuIToA((i32)pct, Spinner_OutputNameBuf, 10);
    NuStrCat(Spinner_OutputNameBuf, "%% Complete");
    return Spinner_OutputNameBuf;
  }
  if (spinner->num_outputs != 0) {
    NuStrCpy(Spinner_OutputNameBuf, "100%% Complete");
    return Spinner_OutputNameBuf;
  }
  NuStrCpy(Spinner_OutputNameBuf, "");
  return Spinner_OutputNameBuf;
}

// FUNCTION: LEGOBATMAN 0x005b4140
i32 GizSpinner_GetNumOutputs(GIZMO *gizmo) {
  return ((SPINNER *)gizmo->object)->num_outputs;
}

struct Unk_GameAnimSetNode {
  Unk_GameAnimSetNode *next; // 0x00
  nuhspecial_s special;      // 0x04
};

struct GAMEANIMSET_s {
  u8 pad0[0x18];
  i32 state; // 0x18
  u8 pad1c[0x24 - 0x1c];
  Unk_GameAnimSetNode *nodes; // 0x24
};

i32 GameAnimSet_IsAnimationReset(struct GAMEANIMSET_s *set);
i32 GameAnimSet_GetAveragePos(struct GAMEANIMSET_s *set, nuvec_s *position,
                              i32 frame_selection, i32 include_animated,
                              i32 include_static);

// GLOBAL: LEGOBATMAN 0x009604b4
extern i32 g_unk009604b4;

// FUNCTION: LEGOBATMAN 0x005b4560
i32 GizSpinner_GetState(SPINNER *spinner) {
  if (GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts))
    return 0;
  return (((struct GAMEANIMSET_s *)spinner->parts)->state == 2) + 1;
}

// FUNCTION: LEGOBATMAN 0x005b4590
i32 GizSpinner_LookAtPos(GameObject_s *object, nuvec_s *position) {
  if (object == NULL || position == NULL)
    return 0;
  if (object->b9db != g_unk009604b4)
    return 0;
  SPINNER *spinner = (SPINNER *)object->techno;
  if (spinner == NULL || !spinner->baa_7)
    return 0;
  return GameAnimSet_GetAveragePos((struct GAMEANIMSET_s *)spinner->parts,
                                   position, 2, 1, 1);
}

void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
i32 qrand(void);
void AddGameDebris(void *page, i32 id, nuvec_s *pos);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// GLOBAL: LEGOBATMAN 0x0095fe5c
extern i16 GizSpinnerGDeb_Fail[3];

// FUNCTION: LEGOBATMAN 0x005b45e0
void GizSpinner_PushFail(GameObject_s *object, SPINNER *unused) {
  nuvec_s position;
  NewBuzzFrames(object->p112c->pad0, 1, 0);
  position.x = ((SPINNER *)object->techno)->position.x;
  position.y = ((SPINNER *)object->techno)->position.y +
               (qrand() * (1.0f / 65535.0f) * 0.25f + 0.15f);
  position.z = ((SPINNER *)object->techno)->position.z;
  AddGameDebris(g_unk00960894->p138, GizSpinnerGDeb_Fail[1], &position);
  AddGameDebris(g_unk00960894->p138, GizSpinnerGDeb_Fail[2], &position);
  GameAudio_PlaySfx(0x4c, &((SPINNER *)object->techno)->position, 0, 0);
}

typedef struct SPINNERSAVE_s {
  f32 anim_pos;  // 0x00
  u16 s7e;       // 0x04
  u8 stored : 1; // 0x06
  u8 b6_1 : 1;
  u8 b6_2 : 1;
  u8 b6_3 : 5;
  u8 pad7;
} SPINNERSAVE;

f32 GameAnimSet_GetAnimPos(void *object);

typedef struct SPINNERANIM_s {
  u8 pad0[0x4c];
  f32 frame; // 0x4c
} SPINNERANIM;

typedef struct SPINNERANIMOBJ_s {
  u8 pad0[0x10];
  SPINNERANIM *anim; // 0x10
  u8 pad14[0x18 - 0x14];
  f32 f18; // 0x18
  f32 f1c; // 0x1c
} SPINNERANIMOBJ;

static inline f32 MaxFrameUnk(SPINNERANIMOBJ *obj) {
  return obj->f18 > obj->f1c ? obj->f18 : obj->f1c;
}
static inline f32 MinFrameUnk(SPINNERANIMOBJ *obj) {
  return obj->f18 < obj->f1c ? obj->f18 : obj->f1c;
}

// STUB: LEGOBATMAN 0x005b4150
// differs only by orig's `mov eax, ecx` before each min/max compare (the
// compares read the anim object through eax, the selects through ecx).
static i32 GizSpinner_WithinOutput(SPINNER *spinner) {
  SPINNERANIMOBJ *obj;
  SPINNERANIM *anim;
  if (spinner == NULL || spinner->parts == NULL ||
      (obj = (SPINNERANIMOBJ *)spinner->anim_obj) == NULL ||
      (anim = obj->anim) == NULL)
    return -1;
  f32 hi = MaxFrameUnk(obj);
  f32 lo = MinFrameUnk(obj);
  f32 range = hi - lo + 1.0f;
  f32 tolerance = range / 40.0f;
  i32 i;
  for (i = 0; i < spinner->num_outputs - 1; i++) {
    f32 frame = spinner->output_frames[i];
    if (anim->frame < frame + tolerance && anim->frame > frame - tolerance)
      return i;
  }
  if (anim->frame < range + tolerance && anim->frame > range - tolerance)
    return spinner->num_outputs - 1;
  return -1;
}

struct SpinnerAnimObj5b4870 {
  char pad0[0x68];
  GAMEANIMSET_s *set;
  char pad6c[0x78 - 0x6c];
  f32 f78;

  i16 s7c;
  i16 s7e;
  i16 s80;
  char pad82[2];
  u32 flags;
  char pad88;
  u8 b89;
  char pad8a;
  u8 b8b;
  char pad8c[4];
  f32 f90;
};

i32 GameAnimSet_GetVisibility(GAMEANIMSET_s *set);
i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);
extern f32 g_unk008510d4;

// STUB: LEGOBATMAN 0x005b4870
i32 FUN_005b4870(SpinnerAnimObj5b4870 *p, i32 dir) {
  f32 speed;
  u32 flags;
  flags = p->flags;
  if ((flags & 0x4000) && dir != 0x1e) {
    return 2;
  }
  if ((flags & 0x8000) && dir != 0x1f) {
    return 2;
  }
  if (p->s7c != p->s7e || p->f90 > 0.0f || p->set == 0 || p->b89 != 0xff) {
    return 0;
  }
  if (GameAnimSet_GetVisibility(p->set) != 2) {
    return 1;
  }
  flags = p->flags;
  if (dir == 0x1e) {
    if (flags & 4) {
      goto A;
    }
    goto B;
  } else if (flags & 4) {
    goto B;
  }
A:
  if (GameAnimSet_IsAnimationReset(p->set)) {
    return 2;
  }
  speed = -p->f78;
  flags = p->flags;
  if (dir == 0x1f) {
    goto X;
  }
  goto Y;
B:
  if (p->set->state == 2) {
    return 2;
  }
  speed = p->f78;
  if (dir == 0x1e) {
    goto Y;
  }
X:
  if (flags & 2) {
    flags &= ~1;
  } else {
    flags |= 1;
  }
  goto done;
Y:
  if (flags & 2) {
    flags |= 1;
  } else {
    flags &= ~1;
  }
done:
  p->flags = flags;
  i32 step = 0x10000 / p->b8b;
  if (p->flags & 1) {
    p->s7e = p->s7c + step;
  } else {
    p->s7e = p->s7c - step;
  }
  GameAnimSet_Play(p->set, speed, 1);
  p->f90 = g_unk008510d4;
  p->s80 = p->s7c;
  return 3;
}

// FUNCTION: LEGOBATMAN 0x005b49d0
i32 GizSpinner_FillRingPoints(char *obj, f32 *out, f32 *out2) {
  if (obj == NULL)
    return 0;
  i32 mode = *(u32 *)(obj + 0x84) & 6;
  if (*(u8 *)(obj + 0x8b) == 0)
    return 0;
  f32 h = *(f32 *)(obj + 0x98) + *(f32 *)(obj + 0x60);
  i32 step = 0x10000 / *(u8 *)(obj + 0x8b);
  u16 a = *(u16 *)(obj + 0x8c) + *(u16 *)(obj + 0x82) + *(u16 *)(obj + 0x7c) +
          0x8000;
  i32 ang = a;
  i32 ang2;
  if (mode != 0 && mode != 6)
    ang2 = (u16)(ang - 0x4000);
  else
    ang2 = (u16)(ang + 0x4000);
  i32 i;
  for (i = 0; i < *(u8 *)(obj + 0x8b); i++, ang += step) {
    if (out2 != NULL) {
      out2[i * 3] = NuSinApprox((u16)ang2);
      out2[i * 3 + 1] = 0.0f;
      out2[i * 3 + 2] = NuSinApprox((u16)ang2 + 0x4000);
    }
    if (out != NULL) {
      out[i * 3] =
          NuSinApprox((u16)ang) * *(f32 *)(obj + 0x94) + *(f32 *)(obj + 0x5c);
      out[i * 3 + 1] = h;
      out[i * 3 + 2] = NuSinApprox((u16)ang + 0x4000) * *(f32 *)(obj + 0x94) +
                       *(f32 *)(obj + 0x64);
    }
    ang2 += step;
  }
  return i;
}

// STUB: LEGOBATMAN 0x005b4b20
// differs: orig reads the 0xaa flags as `movzx eax, word; shr eax, n` before
// the bit inserts, ours narrows to 16-bit `mov ax, word; shr ax, n`; also
// `push edi` / `add esi, 6` swapped. Everything else lines up.
void GizSpinner_StoreProgressData(void *world_ptr, void *unused,
                                  void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SPINNERSAVE *save = (SPINNERSAVE *)progress_ptr;
  if (save == NULL || world->spinners == NULL)
    return;
  for (i32 i = 0; i < world->current_level->max_spinners; i++, save++) {
    if (world->spinners[i].add_gizmo) {
      SPINNER *spinner = &world->spinners[i];
      save->stored = 1;
      save->s7e = spinner->s7e;
      save->b6_2 = spinner->paused == 0;
      save->b6_1 = spinner->baa_2 == 0;
      if (GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts))
        save->anim_pos = 0.0f;
      if (((struct GAMEANIMSET_s *)spinner->parts)->state == 2)
        save->anim_pos = 1.0f;
      else if (spinner->parts != NULL)
        save->anim_pos = GameAnimSet_GetAnimPos(spinner->anim_obj);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005b4c10
void *GizSpinner_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(SPINNERPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005b4c30
void GizSpinner_ClearProgress(void *world, void *progress_ptr) {
  SPINNERPROGRESS *progress = (SPINNERPROGRESS *)progress_ptr;
  if (progress != NULL)
    memset(progress, 0, sizeof(SPINNERPROGRESS));
}

void Unk00604b40(void *parts);

i32 GameAnimSet_JumpToEnd(void *set);
void GameAnimSet_JumpToPosUnk00604b80(void *set, f32 pos);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" void NewTerrPlatformsOff(void);
extern "C" i32 ShadowInfo(void);
int NuSpecialExistsFn(nuhspecial_s *sp);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;

// FUNCTION: LEGOBATMAN 0x005b4c50
static void GizSpinner_ResetUnk005b4c50(SPINNER *spinner, SPINNERSAVE *save) {
  if (save != NULL && save->stored) {
    spinner->s7c = save->s7e;
    if (save->anim_pos == 1.0f)
      GameAnimSet_JumpToEnd(spinner->parts);
    else
      GameAnimSet_JumpToPosUnk00604b80(spinner->parts, save->anim_pos);
    if (save->b6_2)
      spinner->flagsaa &= ~2;
    else
      spinner->flagsaa |= 2;
    if (save->b6_1)
      spinner->flagsaa &= ~4;
    else
      spinner->flagsaa |= 4;
  } else {
    spinner->s7c = spinner->s82;
    GameAnimSet_JumpToPosUnk00604b80(spinner->parts, 0.0f);
  }
  spinner->f90 = 0.0f;
  spinner->s7e = spinner->s7c;
  spinner->s80 = spinner->s7c;
  spinner->b89 = 0xff;
  spinner->b8a = GizSpinner_GetState(spinner);
  spinner->flags84 = (spinner->flags84 & ~0x300) | 0x10;
  NuMtxSetRotationY(&spinner->mtx, spinner->s82);
  NuMtxTranslate(&spinner->mtx, &spinner->position);
  NewTerrPlatformsOff();
  if (NuSpecialExistsFn(&spinner->special))
    spinner->fa0 = GameShadow(NULL, &spinner->position, g_unk009ca98c, -1);
  else
    spinner->fa0 = 2000000.0f;
  if (spinner->fa0 != 2000000.0f && ShadowInfo() == 2)
    spinner->flags84 |= 0x800;
}

// FUNCTION: LEGOBATMAN 0x005b4dc0
void GizSpinner_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo == NULL)
    return;
  SPINNER *spinner = (SPINNER *)gizmo->object;
  if (active) {
    if (spinner->paused) {
      spinner->f70 = 0.0f;
      spinner->s7c = spinner->s82;
      Unk00604b40(spinner->parts);
    }
    spinner->flagsaa &= ~0x22;
    spinner->flags84 &= ~0x20;
  } else {
    spinner->paused = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x005b4e20
nuvec_s *GizSpinner_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return NULL;
  return &((SPINNER *)gizmo->object)->position;
}

void SpinnerSetVisibilityUnk005b4e40(SPINNER *spinner, i32 visible);

// FUNCTION: LEGOBATMAN 0x005b5090
void GizSpinner_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    SpinnerSetVisibilityUnk005b4e40((SPINNER *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x005b50b0
void GizSpinner_GetSpinnerPos(SPINNER *spinner, nuvec_s *position) {
  if (position != NULL && spinner != NULL)
    *position = spinner->position;
}

// FUNCTION: LEGOBATMAN 0x005b50e0
i32 GizSpinner_UsingSpecial(GIZMO **out, void *world_ptr, i32 max, char *name) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 type_id = -1;
  i32 count = 0;
  nuhspecial_s special;
  if (out == NULL || world == NULL || world->spinners == NULL)
    return 0;
  NuSpecialFind(world->scn140, &special, name, 0);
  if (NuSpecialExistsFn(&special) == 0)
    return 0;
  SPINNER *spinner = world->spinners;
  for (i32 i = 0; i < world->current_level->max_spinners; i++, spinner++) {
    if (count >= max)
      break;
    if (world->spinners[i].add_gizmo) {
      i32 searching = 1;
      for (Unk_GameAnimSetNode *node = ((GAMEANIMSET_s *)spinner->parts)->nodes;
           node != NULL && searching; node = node->next) {
        if (NuSpecialCompare(&special, &node->special) != 0) {
          GIZMO *gizmo = GizmoFindByName(world->gizmoSys2b0c, type_id, name);
          if (gizmo != NULL) {
            type_id = gizmo->type_id;
            out[count++] = gizmo;
            searching = 0;
          }
        }
      }
    }
  }
  return count;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005b5900
SPINNER *GizSpinner_Find(WORLDINFO_s *world, nuvec_s *position,
                         i32 include_pushed) {
  f32 best = 1.5625f;
  SPINNER *found = NULL;
  nuvec_s spinner_pos;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    SPINNER *spinner = &world->spinners[i];
    if ((spinner->uflagsaa & 1) && !(spinner->uflagsaa & 0x26) &&
        (include_pushed || !(spinner->flags84 & 8))) {
      spinner_pos = spinner->position;
      f32 distance = NuVecDistSqr(position, &spinner_pos, NULL);
      if (distance < best) {
        best = distance;
        found = spinner;
      }
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005b59e0
SPINNER *GizSpinner_FindNearest(nuvec_s *position, WORLDINFO_s *world,
                                f32 *distance_out) {
  f32 best = 1000000000.0f;
  SPINNER *found = NULL;
  nuvec_s spinner_pos;
  if (world->spinners == NULL)
    return NULL;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    SPINNER *spinner = &world->spinners[i];
    if ((spinner->uflagsaa & 1) && !(spinner->uflagsaa & 0x26)) {
      spinner_pos = spinner->position;
      f32 distance = NuVecDistSqr(position, &spinner_pos, NULL);
      if (distance < best) {
        best = distance;
        found = spinner;
      }
    }
  }
  if (distance_out != NULL)
    *distance_out = best;
  return found;
}

// FUNCTION: LEGOBATMAN 0x005b5ac0
i32 GizSpinner_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  SPINNER *spinner = (SPINNER *)gizmo->object;
  if (spinner != NULL)
    return GizSpinner_WithinOutput(spinner) == output;
  return 0;
}

i32 GizSpinner_Load(void *world, void *unused);
void GizSpinners_Update(void *world, void *unused, f32 dt);
void GizSpinner_Draw(void *world, void *unused, f32 dt);
void GizSpinner_BoltHitPlat(void);
void GizSpinner_GetBestBoltTarget(void);
struct BOLT_s;
i32 GizSpinner_HasBoltHit(void *world, void *a, void *b, nuvec_s *position,
                          i32 c, f32 d, nuvec_s *e, nuvec_s *f, BOLT_s *bolt,
                          u32 g, u8 *h);

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

// STUB: LEGOBATMAN 0x005b2f60
static GameObject_s *FUN_005b2f60(void *key) {
  if (g_unk009604b4 == -1)
    return 0;
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *p = Player[i];
    if (p && p->b9db == g_unk009604b4 && p->techno == key)
      return p;
  }
  return 0;
}

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
SPINNER *GizSpinner_FindNearest(nuvec_s *position, WORLDINFO_s *world,
                                f32 *distance);
struct HINT_s;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 FUN_005b49d0(SPINNER *s, nuvec_s *p, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005b6800
f32 GizSpinner_GetNearestTargetPoint(SPINNER *spinner, nuvec_s *origin,
                                     nuvec_s *position, nuvec_s *direction,
                                     i32 check_direction) {
  nuvec_s positions[8];
  nuvec_s directions[8];
  f32 nearest_distance = 1000000000.0f;
  nuvec_s *nearest_position = NULL;
  nuvec_s *nearest_direction = NULL;
  i32 in_front = 0;
  i32 count = FUN_005b49d0(spinner, positions, directions);
  if (count == 0 || origin == NULL) {
    return -1.0f;
  }
  for (i32 i = 0; i < count; ++i) {
    f32 distance = NuVecDistSqr(origin, &positions[i], NULL);
    if (check_direction != 0) {
      u16 angle = spinner->s8c - (0x10000 / spinner->type) * i - spinner->s82 -
                  spinner->s7c + 0x4000;
      nuvec_s offset;
      in_front = 0;
      NuVecSub(&offset, origin, &spinner->position);
      NuVecRotateY(&offset, &offset, angle);
      if (offset.z >= 0.0f) {
        in_front = 1;
      }
    }
    if (distance < nearest_distance) {
      if (check_direction != 0) {
        if (in_front != 0) {
          nearest_distance = distance;
          nearest_position = &positions[i];
          nearest_direction = &directions[i];
        }
      } else {
        nearest_distance = distance;
        nearest_position = &positions[i];
        nearest_direction = &directions[i];
      }
    }
  }
  if (nearest_position == NULL) {
    return -1.0f;
  }
  *position = *nearest_position;
  *direction = *nearest_direction;
  return nearest_distance;
}

// FUNCTION: LEGOBATMAN 0x005b69d0
void GizSpinner_ResetAll(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SPINNERSAVE *save = (SPINNERSAVE *)progress_ptr;
  if (world == NULL || world->spinners == NULL || save == NULL)
    return;
  for (i32 i = 0; i < world->current_level->max_spinners; i++) {
    if (world->spinners[i].add_gizmo)
      GizSpinner_ResetUnk005b4c50(&world->spinners[i], &save[i]);
  }
  GizSpinners_Update(world, NULL, FRAMETIME);
}

// FUNCTION: LEGOBATMAN 0x005b6a70
i32 Spinners_UpdateHint(HINT_s *hint) {
  f32 distance;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world->spinner_count < 1)
    return 0;
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && (Player[i]->b1fc & 0x80)) {
      SPINNER *spinner =
          GizSpinner_FindNearest(&Player[i]->position, world, &distance);
      if (spinner != NULL && (spinner->flags84 & 8) && distance < 2.25f)
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b6af0
i32 GizSpinner_HasBoltHit(void *world, void *a, void *b, nuvec_s *position,
                          i32 c, f32 d, nuvec_s *e, nuvec_s *f, BOLT_s *bolt,
                          u32 g, u8 *h) {
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0095fe74
i32 spinner_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x005b6b00
ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ab05c8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  spinner_gizmotype_id = type_id;
  addtype.name = "Spinner";
  addtype.prefix = "";
  addtype.progress_size = sizeof(SPINNERPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizSpinner_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizSpinner_AddGizmos;
  addtype.fns.early_update_fn = GizSpinners_Update;
  addtype.fns.draw_fn = GizSpinner_Draw;
  addtype.fns.panel_draw_fn = GizSpinner_PanelDraw;
  addtype.fns.get_gizmo_name_fn = GizSpinner_GetGizmoName;
  addtype.fns.get_output_fn = GizSpinner_GetOutput;
  addtype.fns.get_output_name_fn = GizSpinner_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizSpinner_GetNumOutputs;
  addtype.fns.activate_fn = GizSpinner_Activate;
  addtype.fns.set_visibility_fn = GizSpinner_SetVisibility;
  addtype.fns.get_pos_fn = GizSpinner_GetPos;
  addtype.fns.using_special_fn = (GIZMOUSINGSPECIALFN)GizSpinner_UsingSpecial;
  addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)GizSpinner_BoltHitPlat;
  addtype.fns.get_best_bolt_target_fn = (void *)GizSpinner_GetBestBoltTarget;
  addtype.fns.bolt_hit_fn = (void *)GizSpinner_HasBoltHit;
  addtype.fns.allocate_progress_data_fn = GizSpinner_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizSpinner_ClearProgress;
  addtype.fns.store_progress_fn = GizSpinner_StoreProgressData;
  addtype.fns.reset_fn = GizSpinner_ResetAll;
  addtype.fns.reserve_buffer_space_fn = GizSpinner_ReserveBufferSpace;
  addtype.fns.load_fn = GizSpinner_Load;
  return &addtype;
}
