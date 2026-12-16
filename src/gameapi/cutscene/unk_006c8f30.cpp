// gameapi/cutscene/unk_006c8f30.cpp: TU of unknown name, found by its
// header-static copies (the functions after them are not matched yet).

#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "cutscene_types.h"

// FUNCTION: LEGOBATMAN 0x006c8f30
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006c8f90
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x006c9000
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x006c9010
static void NuPrimPopCoordSystemInline(void);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006c8f30(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006c8f90(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006c9000(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

struct CsLocType {
  u32 a;
  u32 flags;
  u32 c;
};
struct CsLocator {
  char pad[0x59];
  u8 type_index;
  char pad2[0x0a];
};
struct CsLocSys {
  CsLocator *locators;
  CsLocType *types;
  u8 count;
};
struct CsCamSys {
  char pad[0x20];
  void *focus_state_animation;
};
struct CsLoad {
  i32 version;
  char pad0[0xc];
  CsCamSys *camera_system;
  char pad1[0x8];
  CsLocSys *locator_system;
  char pad2[0x34];
  u16 *focus_indices;
};
struct CsVariptr {
  u32 addr;
};

// FUNCTION: LEGOBATMAN 0x006c9030
void Unk_006c9030(void) {}

struct numtx_s;
void NuMtxSetIdentity(numtx_s *m);
extern i32 g_unk00ad74d0;
extern i32 g_unk00ad7534;
extern i32 g_unk00ad75c4;
extern numtx_s g_unk00ad75f0;

// FUNCTION: LEGOBATMAN 0x006c9050
void Unk_006c9050(i32 v) {
  g_unk00ad74d0 = 0;
  g_unk00ad7534 = 0;
  g_unk00ad75c4 = v;
  NuMtxSetIdentity(&g_unk00ad75f0);
}

struct FlagNodeView {
  FlagNodeView *next;
  char pad0[0x84];
  u32 flags;
};
extern FlagNodeView *g_flagList_ad7534;

// FUNCTION: LEGOBATMAN 0x006c90d0
i32 AnyNodeFlagged(void) {
  for (FlagNodeView *n = g_flagList_ad7534; n != 0; n = n->next) {
    u32 f = n->flags;
    if ((f & 2) && !(f & 4) && !(f & 0x1000) && (f & 0x400)) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006c9130
void CutSceneRemapFocus(CsLoad *scene, CsVariptr *buffer) {
  CsLocator *locator;
  i32 i;
  if ((scene->version & 0xff) < 5 || scene->camera_system == 0 ||
      scene->camera_system->focus_state_animation == 0 ||
      scene->locator_system == 0) {
    return;
  }
  locator = scene->locator_system->locators;
  buffer->addr = (buffer->addr + 1) & ~1;
  scene->focus_indices = (u16 *)buffer->addr;
  for (i = 0; i < scene->locator_system->count; ++i, ++locator) {
    if ((scene->locator_system->types[locator->type_index].flags & 8) != 0) {
      u16 *index = (u16 *)buffer->addr;
      buffer->addr += 2;
      *index = (u16)i;
    }
  }
}

struct ListNodeView {
  ListNodeView *next;
  ListNodeView *prev;
};
extern ListNodeView *g_listA_ad74d0;
extern ListNodeView *g_listB_ad7534;

// STUB: LEGOBATMAN 0x006c91b0
void ListMoveAllToFront(void) {
  ListNodeView *head = g_listB_ad7534;
  ListNodeView *cur = g_listA_ad74d0;
  if (cur != 0) {
    head = g_listB_ad7534;
    do {
      ListNodeView *n = cur;
      cur = cur->next;
      n->next = head;
      if (head != 0) {
        head->prev = n;
      }
      n->prev = 0;
      head = n;
    } while (cur != 0);
    g_listB_ad7534 = head;
    g_listA_ad74d0 = cur;
  }
}

// FUNCTION: LEGOBATMAN 0x006c9210
i32 instNuGCutSceneIsFinished(void *cutscene) {
  i32 flags = *(i32 *)((char *)cutscene + 0x88);
  i32 bit = (flags << 19) >> 31;
  return bit;
}

struct Unk006c9390CutScene {
  u8 pad0[0x88];
  u32 flags0 : 2;
  u32 paused : 1;
};

// FUNCTION: LEGOBATMAN 0x006c9390
void instNuGCutScenePause(Unk006c9390CutScene *cutscene, i32 pause) {
  cutscene->paused = pause;
}

struct Unk006c93b0Sub {
  u8 pad0[8];
  f32 f8;
};

struct Unk006c93b0Aux {
  u8 pad0[9];
  i8 b9;
};

struct Unk006c93b0CutScene {
  u8 pad0[0x58];
  Unk006c93b0Sub *sub;
  u8 pad1[0x88 - 0x5c];
  u32 flags88;
  u32 flags8c;
  f32 f90;
  f32 f94;
  u8 pad2[0x9c - 0x98];
  Unk006c93b0Aux *aux;
};

// FUNCTION: LEGOBATMAN 0x006c93b0
void instNuGCutSceneEndButNotSystems(Unk006c93b0CutScene *cs) {
  cs->f90 = cs->sub->f8;
  cs->f94 = cs->sub->f8;
  cs->flags8c &= ~0x40;
  cs->flags88 = (cs->flags88 & ~2) | 0x1000;
  if (cs->aux && cs->aux->b9 >= 0)
    g_Unk00ad7555 = 0;
}

struct Unk006c9c40Bounds {
  f32 min[3];
  f32 max[3];
};

struct Unk006c9c40Model {
  u8 pad0[0x20];
  Unk006c9c40Bounds *bounds; // 0x20
};

struct Unk006c9c40CutScene {
  u8 pad0[0x58];
  Unk006c9c40Model *model; // 0x58
  u8 pad1[0x60 - 0x5c];
  f32 center[3]; // 0x60
};

void NuVecMtxTransform(f32 *out, f32 *v, f32 *m);

struct CutLoc {
  u8 pad0[0x50];
  void *animation;
  u8 pad54[0x10];
};
struct CutLocSys {
  CutLoc *locators;
  u8 pad4[4];
  u8 count;
};
struct CutRigid {
  u8 pad0[0x4c];
  void *animation;
  void *state_animation;
  u8 pad54[8];
};
struct CutRigidSys {
  CutRigid *rigids;
  u16 count;
};
struct CutChar {
  u8 pad0[0x44];
  void *animation;
  void *face_animation;
  void *extra_animation;
  u8 pad50[0x14];
};
struct CutCharSys {
  CutChar *characters;
  u16 count;
};
struct CutTrig {
  u8 pad0[8];
  void *state_animation;
};
struct CutTrigSys {
  i32 count;
  CutTrig *events;
};
struct CutCam {
  u8 pad0[8];
  void *animation;
  void *state_animation;
  u8 pad10[0xc];
  void *focus_animation;
  void *focus_state_animation;
};
struct CUT_SCENE_LOAD {
  i32 version;
  u8 pad4[4];
  f32 duration;
  u8 padc[4];
  CutCam *camera_system;
  CutRigidSys *rigid_system;
  CutCharSys *character_system;
  CutLocSys *locator_system;
  u8 pad20[4];
  CutTrigSys *trigger_system;
};
#define NULL 0
#define CUT_LOAD_CAMERA_SYSTEM CutCam
#define CUT_LOAD_LOCATOR_SYSTEM CutLocSys
#define CUT_LOAD_RIGID_SYSTEM CutRigidSys
#define CUT_LOAD_CHARACTER_SYSTEM CutCharSys
#define CUT_LOAD_TRIGGER_SYSTEM CutTrigSys
#define CUT_LOAD_LOCATOR CutLoc
#define CUT_LOAD_RIGID CutRigid
#define CUT_LOAD_CHARACTER CutChar

struct SwLoc {
  u8 pad0[0x50];
  void *animation;
  u8 pad54[0x64 - 0x54];
};
struct SwLocSys {
  SwLoc *locators;
  void *types;
  u8 count;
};
struct SwRigid {
  u8 pad0[0x4c];
  void *animation;
  void *state_animation;
  void *locator;
  u8 pad58;
  u8 uses_locator;
  u8 locator_index;
  u8 pad5b;
};
struct SwRigidSys {
  SwRigid *rigids;
  u16 count;
};
struct SwChar {
  u8 pad0[0x44];
  void *animation;
  void *face_animation;
  void *extra_animation;
  u8 pad50[4];
  void *locator;
  u8 pad58[6];
  u8 locator_count;
  u8 pad5f;
  u8 locator_index;
  u8 pad61[3];
};
struct SwCharSys {
  SwChar *characters;
  u16 count;
};
struct SwTrig {
  u8 pad0[8];
  void *state_animation;
};
struct SwTrigSys {
  i32 count;
  SwTrig *events;
};
struct SwScene {
  u8 pad0[0x14];
  SwRigidSys *rigid_system;
  SwCharSys *character_system;
  SwLocSys *locator_system;
  u8 pad20[4];
  SwTrigSys *trigger_system;
  u8 pad28[4];
  u32 filename;
  u32 stream_buffer_0;
  u32 stream_buffer_1;
  u32 flags;
};
struct SwInstance {
  u8 pad0[0x58];
  SwScene *scene;
  SwScene *saved_scene;
  u8 pad60[0x88 - 0x60];
  i32 pad_bits : 28;
  i32 active_stream_buffer : 1;
  u8 pad8c[0xbc - 0x8c];
  SwScene *stream_buffers[2];
};

struct ActInst {
  ActInst *next;
  int pad4;
  char name[1];
};
extern ActInst *active_cutscene_instances;
i32 NuStrICmp(const char *a, const char *b);
void Unk_006c8d40(char *name);

// FUNCTION: LEGOBATMAN 0x006c9500
ActInst *instNuGCutSceneFindActive(char *name) {
  ActInst *instance;
  for (instance = active_cutscene_instances; instance != NULL;
       instance = instance->next) {
    if (NuStrICmp(name, instance->name) == 0) {
      return instance;
    }
  }
  Unk_006c8d40(name);
  return NULL;
}

struct SwBounds {
  u8 pad0[0xc];
  f32 min[3];
  f32 max[3];
};
struct SwClipScene {
  u8 pad0[0x20];
  SwBounds *bounds;
};
struct SwClipInstance {
  u8 pad0[0x18];
  f32 matrix[16];
  SwClipScene *scene;
  u8 pad5c[4];
  f32 center[3];
  u8 pad6c[0x84 - 0x6c];
  f32 radius_squared;
  u32 flags;
};
extern f32 numtx_identity[16];
f32 DistSqrToUnk716a80(f32 *a);
i32 FUN_006f2490(SwBounds *b, f32 *min, f32 *mtx, f32 r, i32 z);

// STUB: LEGOBATMAN 0x006c9620
static void instNuGCutSceneClipTest(SwClipInstance *instance) {
  SwClipScene *scene = instance->scene;
  instance->flags |= 0x400;
  if (scene->bounds == NULL) {
    return;
  }
  if ((instance->flags & 0x200) != 0) {
    f32 distance = DistSqrToUnk716a80(instance->center);
    if (distance > instance->radius_squared) {
      instance->flags &= ~0x400;
      return;
    }
  }
  if ((instance->flags & 0x100) != 0) {
    if ((instance->flags & 0x80) != 0) {
      if (FUN_006f2490(scene->bounds, scene->bounds->min, instance->matrix,
                       0.0f, 0) == 0) {
        instance->flags &= ~0x400;
      }
    } else if (FUN_006f2490(scene->bounds, scene->bounds->min, numtx_identity,
                            0.0f, 0) == 0) {
      instance->flags &= ~0x400;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006c96b0
void CutSceneSwapStreamAsset(SwInstance *instance) {
  SwScene *saved = instance->saved_scene;
  SwScene *scene = instance->stream_buffers[instance->active_stream_buffer & 1];
  SwLocSys *locators;
  SwLocSys *saved_locators;
  SwRigidSys *rigids;
  SwRigidSys *saved_rigids;
  SwCharSys *characters;
  SwCharSys *saved_characters;
  SwTrigSys *triggers;
  i32 i;
  instance->scene = scene;
  scene->filename = saved->filename;
  scene->stream_buffer_0 = saved->stream_buffer_0;
  scene->stream_buffer_1 = saved->stream_buffer_1;
  scene->flags = (scene->flags & ~2U) | (saved->flags & 2);
  saved_locators = saved->locator_system;
  locators = scene->locator_system;
  if (locators != NULL) {
    for (i32 locator = 0; locator < locators->count; ++locator) {
      void *animation = locators->locators[locator].animation;
      locators->locators[locator] = saved_locators->locators[locator];
      locators->locators[locator].animation = animation;
    }
    locators->types = saved_locators->types;
  }
  saved_rigids = saved->rigid_system;
  rigids = scene->rigid_system;
  if (rigids != NULL && rigids->rigids != NULL) {
    for (i = 0; i < rigids->count; ++i) {
      void *animation = rigids->rigids[i].animation;
      void *state_animation = rigids->rigids[i].state_animation;
      rigids->rigids[i] = saved_rigids->rigids[i];
      rigids->rigids[i].animation = animation;
      rigids->rigids[i].state_animation = state_animation;
      if (rigids->rigids[i].locator != NULL &&
          rigids->rigids[i].uses_locator != 0 &&
          rigids->rigids[i].locator_index != 0xff) {
        rigids->rigids[i].locator =
            &scene->locator_system->locators[rigids->rigids[i].locator_index];
      }
    }
  }
  saved_characters = saved->character_system;
  characters = scene->character_system;
  if (characters != NULL) {
    for (i = 0; i < characters->count; ++i) {
      void *animation = characters->characters[i].animation;
      void *face = characters->characters[i].face_animation;
      void *extra = characters->characters[i].extra_animation;
      void *locator = characters->characters[i].locator;
      characters->characters[i] = saved_characters->characters[i];
      characters->characters[i].animation = animation;
      characters->characters[i].face_animation = face;
      characters->characters[i].extra_animation = extra;
      if (locator != NULL && characters->characters[i].locator_count != 0 &&
          characters->characters[i].locator_index != 0xff) {
        characters->characters[i].locator =
            &scene->locator_system
                 ->locators[characters->characters[i].locator_index];
      }
    }
  }
  triggers = scene->trigger_system;
  if (triggers != NULL) {
    SwTrig *from = saved->trigger_system->events;
    SwTrig *to = triggers->events;
    for (i = 0; i < triggers->count; ++i) {
      void *animation = to[i].state_animation;
      to[i] = from[i];
      to[i].state_animation = animation;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006c98e0
// from saga-pc nu2api/cutscene_include.cpp
void copyAnims(CUT_SCENE_LOAD *target, CUT_SCENE_LOAD *source) {
  i32 i;
  CUT_LOAD_CAMERA_SYSTEM *source_camera = source->camera_system;
  CUT_LOAD_CAMERA_SYSTEM *target_camera = target->camera_system;
  CUT_LOAD_LOCATOR_SYSTEM *source_locators;
  CUT_LOAD_LOCATOR_SYSTEM *target_locators;
  CUT_LOAD_RIGID_SYSTEM *source_rigids;
  CUT_LOAD_RIGID_SYSTEM *target_rigids;
  CUT_LOAD_CHARACTER_SYSTEM *source_characters;
  CUT_LOAD_CHARACTER_SYSTEM *target_characters;
  CUT_LOAD_TRIGGER_SYSTEM *source_triggers;
  CUT_LOAD_TRIGGER_SYSTEM *target_triggers;

  if ((target->version & 0xff) >= 5) {
    target_camera->focus_animation = source_camera->focus_animation;
    target_camera->focus_state_animation = source_camera->focus_state_animation;
  }
  if (source_camera->animation != NULL) {
    target_camera->animation = source_camera->animation;
  }
  target_camera->state_animation = source_camera->state_animation;
  source_locators = source->locator_system;
  if (source_locators != NULL) {
    target_locators = target->locator_system;
    if (source_locators->locators != NULL) {
      for (i = 0; i < source_locators->count; ++i) {
        CUT_LOAD_LOCATOR *from = &source_locators->locators[i];
        if (from->animation != NULL) {
          target_locators->locators[i].animation = from->animation;
        }
      }
    }
  }
  source_rigids = source->rigid_system;
  if (source_rigids != NULL) {
    target_rigids = target->rigid_system;
    if (source_rigids->rigids != NULL) {
      for (i = 0; i < source_rigids->count; ++i) {
        CUT_LOAD_RIGID *from = &source_rigids->rigids[i];
        CUT_LOAD_RIGID *to = &target_rigids->rigids[i];
        if (from->animation != NULL) {
          to->animation = from->animation;
        }
        to->state_animation = from->state_animation;
      }
    }
  }
  source_characters = source->character_system;
  if (source_characters != NULL) {
    target_characters = target->character_system;
    if (source_characters->characters != NULL) {
      for (i = 0; i < source_characters->count; ++i) {
        CUT_LOAD_CHARACTER *from = &source_characters->characters[i];
        CUT_LOAD_CHARACTER *to = &target_characters->characters[i];
        if (from->animation != NULL) {
          to->animation = from->animation;
        }
        if (from->face_animation != NULL) {
          to->face_animation = from->face_animation;
        }
        if (from->extra_animation != NULL) {
          to->extra_animation = from->extra_animation;
        }
      }
    }
  }
  source_triggers = source->trigger_system;
  if (source_triggers != NULL) {
    target_triggers = target->trigger_system;
    if (source_triggers->events != NULL) {
      for (i = 0; i < source_triggers->count; ++i) {
        target_triggers->events[i].state_animation =
            source_triggers->events[i].state_animation;
      }
    }
  }
  target->duration = source->duration;
}

struct HoldScene {
  char pad0[8];
  f32 duration;
  char pad1[0x20];
  char *filename;
};
struct HoldInst {
  char pad0[0x58];
  HoldScene *scene;
  char pad1[0x34];
  f32 current_frame;
  void Hold();
};
void Unk_006c8d40(char *name);

void Unk_006c8d50(i32 arg);

struct Unk006c9a80Scene {
  char pad0[0x2c];
  i32 v2c;
};
struct Unk006c9a80Obj {
  char pad0[0x58];
  Unk006c9a80Scene *scene;
  char pad5c[0x88 - 0x5c];
  u32 flags88;
  u32 flags8c;
  char pad90[0xbc - 0x90];
  i32 vbc;
  i32 vc0;
  char padc4[0xec - 0xc4];
  i32 vec;
};

// STUB: LEGOBATMAN 0x006c9a80
i32 FUN_006c9a80(Unk006c9a80Obj *o, i32 arg) {
  i32 e;
  u32 f;
  if ((o->flags8c & 0x80) && arg == 0) {
    goto exit;
  }
  e = o->vec;
  if (e != 0) {
  exit:
    Unk_006c8d50(o->scene->v2c);
    return 0;
  }
  f = o->flags88;
  if (f & 0x10000000) {
    i32 v = o->vc0;
    o->flags88 = f & ~0x10000000;
    o->vec = v;
  } else {
    o->flags88 = f | 0x10000000;
    o->vec = o->vbc;
  }
  Unk_006c8d50(o->scene->v2c);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006c9b20
void HoldInst::Hold() {
  current_frame = scene->duration - 1.0f;
  Unk_006c8d40(scene->filename);
}

struct CutCamFixAnim;
struct CutCamFixState;
struct CutCamFixSys {
  char pad0[4];
  void *cameras;
  CutCamFixAnim *animation;
  CutCamFixState *state_animation;
  char pad10[0x1c - 0x10];
  CutCamFixAnim *focus_animation;
  CutCamFixState *focus_state_animation;
};
struct CutCamFixScene {
  i32 version;
  char pad4[0xc];
  CutCamFixSys *camera_system;
};
extern CutCamFixAnim *FUN_0072c390(CutCamFixAnim *h, u32 base, i32 mode,
                                   u32 extra);
extern CutCamFixState *StateAnimFixPtrs(CutCamFixState *state, i32 delta);

// STUB: LEGOBATMAN 0x006c9bb0
static void CutCameraFixPtrs(CutCamFixScene *scene, i32 string_delta,
                             i32 relocation_delta, i32 mode) {
  CutCamFixSys *system;
  if (scene->camera_system != NULL) {
    system = (CutCamFixSys *)((u32)scene->camera_system + string_delta);
    scene->camera_system = system;
    system->cameras =
        system->cameras ? (void *)((u32)system->cameras + string_delta) : NULL;
    if (relocation_delta != 0) {
      if ((scene->version & 0xff) >= 5) {
        if (system->focus_animation != NULL) {
          system->focus_animation =
              FUN_0072c390(system->focus_animation, relocation_delta, mode, 0);
        }
        system->focus_state_animation =
            StateAnimFixPtrs(system->focus_state_animation, relocation_delta);
      }
      if (system->animation != NULL) {
        system->animation =
            FUN_0072c390(system->animation, relocation_delta, mode, 0);
      }
      system->state_animation =
          StateAnimFixPtrs(system->state_animation, relocation_delta);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006c9c40
static void NuGCutSceneUpdateMtx(Unk006c9c40CutScene *cs, f32 *mtx) {
  if (cs->model->bounds != 0) {
    cs->center[0] =
        (f32)((cs->model->bounds->max[0] + cs->model->bounds->min[0]) * 0.5);
    cs->center[1] =
        (f32)((cs->model->bounds->max[1] + cs->model->bounds->min[1]) * 0.5);
    cs->center[2] =
        (f32)((cs->model->bounds->max[2] + cs->model->bounds->min[2]) * 0.5);
  } else {
    cs->center[0] = 0.0f;
    cs->center[1] = 0.0f;
    cs->center[2] = 0.0f;
  }
  if (mtx != 0)
    NuVecMtxTransform(cs->center, cs->center, mtx);
}

// Keeps the register-convention static above alive until its real callers
// are matched.
void Unk_InlineUser_006c9c40(Unk006c9c40CutScene *cs, f32 *mtx) {
  NuGCutSceneUpdateMtx(cs, mtx);
}
