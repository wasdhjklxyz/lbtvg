// gameapi/unk_005b2ce0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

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
  u8 pad8c[0x90 - 0x8c];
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

typedef struct GIZMO_s {
  void *object; // 0x00
  u8 pad4[2];
  u8 type_id; // 0x06
} GIZMO;

typedef struct ADDGIZMOTYPE_s {
  char *name;        // 0x00
  char *prefix;      // 0x04
  u16 progress_size; // 0x08
  void *fns[0x1c];   // 0x0c
} ADDGIZMOTYPE;

// GLOBAL: LEGOBATMAN 0x00960118
extern ADDGIZMOTYPE Default_ADDGIZMOTYPE;
// GLOBAL: LEGOBATMAN 0x0095fe64
extern char Spinner_OutputNameBuf[];

i32 NuStrLen(const char *s);
i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *dst, const char *src);
char *NuIToA(i32 value, char *buffer, i32 radix);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GameBufferAllocProgressUnk005bbaf0(VARIPTR *buf, VARIPTR *buf_end,
                                         i32 size);
void *Unk00603df0(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
void *Unk00603bc0(variptr_u *buf, variptr_u *buf_end, void *pool,
                  struct GAMEANIMSYS_s *anim_sys);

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
  return GameBufferAllocProgressUnk005bbaf0(buf, buf_end,
                                            sizeof(SPINNERPROGRESS));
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

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
SPINNER *GizSpinner_FindNearest(nuvec_s *position, WORLDINFO_s *world,
                                f32 *distance);
struct HINT_s;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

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
  addtype.fns[3] = NULL;
  addtype.fns[11] = NULL;
  addtype.fns[13] = NULL;
  addtype.fns[25] = NULL;
  addtype.fns[26] = NULL;
  addtype.fns[27] = NULL;
  spinner_gizmotype_id = type_id;
  addtype.name = "Spinner";
  addtype.prefix = "";
  addtype.progress_size = sizeof(SPINNERPROGRESS);
  addtype.fns[0] = (void *)GizSpinner_GetMaxGizmos;
  addtype.fns[1] = (void *)GizSpinner_AddGizmos;
  addtype.fns[2] = (void *)GizSpinners_Update;
  addtype.fns[4] = (void *)GizSpinner_Draw;
  addtype.fns[5] = (void *)GizSpinner_PanelDraw;
  addtype.fns[6] = (void *)GizSpinner_GetGizmoName;
  addtype.fns[7] = (void *)GizSpinner_GetOutput;
  addtype.fns[8] = (void *)GizSpinner_GetOutputName;
  addtype.fns[9] = (void *)GizSpinner_GetNumOutputs;
  addtype.fns[10] = (void *)GizSpinner_Activate;
  addtype.fns[12] = (void *)GizSpinner_SetVisibility;
  addtype.fns[14] = (void *)GizSpinner_GetPos;
  addtype.fns[15] = (void *)GizSpinner_UsingSpecial;
  addtype.fns[16] = (void *)GizSpinner_BoltHitPlat;
  addtype.fns[17] = (void *)GizSpinner_GetBestBoltTarget;
  addtype.fns[18] = (void *)GizSpinner_HasBoltHit;
  addtype.fns[19] = (void *)GizSpinner_AllocateProgressData;
  addtype.fns[20] = (void *)GizSpinner_ClearProgress;
  addtype.fns[21] = (void *)GizSpinner_StoreProgressData;
  addtype.fns[22] = (void *)GizSpinner_ResetAll;
  addtype.fns[23] = (void *)GizSpinner_ReserveBufferSpace;
  addtype.fns[24] = (void *)GizSpinner_Load;
  return &addtype;
}
