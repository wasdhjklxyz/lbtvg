// gameapi/cutscene/unk_006c8f30.cpp: TU of unknown name, found by its
// header-static copies (the functions after them are not matched yet).

#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"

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

extern u8 g_Unk00ad7555;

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
