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
