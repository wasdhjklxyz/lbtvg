// gameapi/, file unknown: saga legoapi/render/core/screen.cpp
// (NeedScreenGrab, DrawStillScreen), 0x5a5990..

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005a3aa0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a3b40
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a3b50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005a3b70
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x005a3be0
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x005a3bf0
static void NuPrimPopCoordSystemInline(void);

#include "fade_unk.h"

struct numtl_s;

// Fade class inline members (fade_unk.h), emitted here in class order: ctor,
// dtor, GetFadeType, scalar deleting dtor.

// FUNCTION: LEGOBATMAN 0x005a3c10
FadeBase::FadeBase() : info(NULL) {}

// FUNCTION: LEGOBATMAN 0x005a3c20
FadeBase::~FadeBase() {}

// SYNTHETIC: LEGOBATMAN 0x005a3c30 FadeBase::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3c50
Fade::Fade() {}

// FUNCTION: LEGOBATMAN 0x005a3c60
Fade::~Fade() {}

// FUNCTION: LEGOBATMAN 0x005a3c70
i32 Fade::GetFadeType() const { return 0; }

// SYNTHETIC: LEGOBATMAN 0x005a3c80 Fade::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3ca0
BlackWipe::BlackWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3cb0
BlackWipe::~BlackWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3cc0
i32 BlackWipe::GetFadeType() const { return 1; }

// SYNTHETIC: LEGOBATMAN 0x005a3cd0 BlackWipe::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3cf0
StillScreenWipe::StillScreenWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3d00
StillScreenWipe::~StillScreenWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3d10
i32 StillScreenWipe::GetFadeType() const { return 2; }

// SYNTHETIC: LEGOBATMAN 0x005a3d20 StillScreenWipe::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3d40
CrossFade::CrossFade() {}

// FUNCTION: LEGOBATMAN 0x005a3d50
CrossFade::~CrossFade() {}

// FUNCTION: LEGOBATMAN 0x005a3d60
i32 CrossFade::GetFadeType() const { return 5; }

// SYNTHETIC: LEGOBATMAN 0x005a3d70 CrossFade::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3d90
BlackCrossFade::BlackCrossFade() {}

// FUNCTION: LEGOBATMAN 0x005a3da0
BlackCrossFade::~BlackCrossFade() {}

// FUNCTION: LEGOBATMAN 0x005a3db0
i32 BlackCrossFade::GetFadeType() const { return 6; }

// SYNTHETIC: LEGOBATMAN 0x005a3dc0 BlackCrossFade::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3de0
SpinWipe::SpinWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3df0
SpinWipe::~SpinWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3e00
i32 SpinWipe::GetFadeType() const { return 4; }

// SYNTHETIC: LEGOBATMAN 0x005a3e10 SpinWipe::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3e30
StillScreen::StillScreen() {}

// FUNCTION: LEGOBATMAN 0x005a3e40
StillScreen::~StillScreen() {}

// FUNCTION: LEGOBATMAN 0x005a3e50
i32 StillScreen::GetFadeType() const { return 3; }

// SYNTHETIC: LEGOBATMAN 0x005a3e60 StillScreen::`scalar deleting destructor'

// GLOBAL: LEGOBATMAN 0x0095f8f0
Fade g_unk0095f8f0;
// GLOBAL: LEGOBATMAN 0x0095f8f8
BlackWipe g_unk0095f8f8;
// GLOBAL: LEGOBATMAN 0x0095f900
StillScreenWipe g_unk0095f900;
// GLOBAL: LEGOBATMAN 0x0095f908
StillScreen g_unk0095f908;
// GLOBAL: LEGOBATMAN 0x0095f910
SpinWipe g_unk0095f910;
// GLOBAL: LEGOBATMAN 0x0095f918
CrossFade g_unk0095f918;
// GLOBAL: LEGOBATMAN 0x0095f920
BlackCrossFade g_unk0095f920;

// GLOBAL: LEGOBATMAN 0x00a97d2c
u8 ScreenGrabNeeded;

// GLOBAL: LEGOBATMAN 0x00a97c54
extern f32 MainRenderTime;
// GLOBAL: LEGOBATMAN 0x00a97bfc
extern numtl_s *pause_rndr_mtl;
// GLOBAL: LEGOBATMAN 0x00a97db0
extern i32 g_unk00a97db0; // screen rect x
// GLOBAL: LEGOBATMAN 0x00a97db4
extern i32 g_unk00a97db4; // screen rect y
// GLOBAL: LEGOBATMAN 0x0095f9f8
extern i32 g_unk0095f9f8; // screen rect width
// GLOBAL: LEGOBATMAN 0x0095f9fc
extern i32 g_unk0095f9fc; // screen rect height

i32 NuRndrBeginScene(i32 flags);
void *NuVpGetCurrentViewport();
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrRectUV2di(i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0,
                     f32 u1, f32 v1, i32 colour, numtl_s *material);
void NuRndrGradRectUV2di(i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0,
                         f32 u1, f32 v1, i32 *colours, numtl_s *material);
void NuRndrEndScene();

#include "../nu2api/nu3d/nuspecial.h"

#include "../nu2api/numath/numtx.h"

#include "../nu2api/numath/nuvec.h"

i32 NuSpecialDrawAtAlpha(nuhspecial_s *, NUMTX *, f32);

void NuMtxSetScale(numtx_s *m, nuvec_s *s);

int NuSpecialExistsFn(nuhspecial_s *sp);

extern nuhspecial_s FadeLoop_ObjHSpecial;

extern struct NUGSCN_s *FadeLoop_ObjScene;

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a3ef0
void FadeLoop_DrawObj(float alpha) {
  if (FadeLoop_ObjScene != NULL && NuSpecialExistsFn(&FadeLoop_ObjHSpecial)) {
    NUVEC scale = {0.125f, 0.125f, 0.125f};
    NUMTX matrix;
    NuMtxSetScale(&matrix, &scale);
    matrix.m32 = 1.0f;
    NuSpecialDrawAtAlpha(&FadeLoop_ObjHSpecial, &matrix, alpha);
  }
}

#include "../nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nuvisibilityresult_s {                 // size 0x2c
  i32 instance_count;                                 // 0x00
  struct nuvisioctree_s *octree;                      // 0x04
  struct NUGSCN_s *source_scene;                      // 0x08
  struct visibility_occlusion_grid_s *occlusion_data; // 0x0c
  u8 unknown_10[4];                                   // 0x10
  struct visibility_instance_tree_s *instance_tree;   // 0x14
  void *portal_marker;                                // 0x18
  u8 *portal_bits;                                    // 0x1c
  u8 *clip_results;                                   // 0x20
  u8 *instance_tree_bits;                             // 0x24
  u32 flags;                                          // 0x28
} NUVISIBILITYRESULT;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nugscn_instance_bounds_s { // size 0x20
  NUVEC4 center;                          // 0x00
  NUVEC4 extent;                          // 0x10
} NUGSCN_INSTANCE_BOUNDS;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct NUGSCN_s {                                    // size 0x20c
  i32 *texture_ids;                                          // 0x000
  i32 texture_count;                                         // 0x004
  struct nutexdim_s **textures;                              // 0x008
  struct numtl_s **materials;                                // 0x00c
  i32 material_count;                                        // 0x010
  i32 num_objects;                                           // 0x014
  struct nugobj_s **objects;                                 // 0x018
  i32 num_instances;                                         // 0x01c
  struct nuinstance_s *instances;                            // 0x020
  i32 special_count;                                         // 0x024
  struct nuspecial_legacy_s *specials;                       // 0x028
  u32 unknown_002c;                                          // 0x02c
  i32 spline_count;                                          // 0x030
  struct nugspline_s *splines;                               // 0x034
  u32 unknown_0038[2];                                       // 0x038
  struct NUGSCN_s **additional_scenes;                       // 0x040
  i32 frame_reset_marker;                                    // 0x044
  i16 num_instance_animations;                               // 0x048
  i16 num_instance_animation_data;                           // 0x04a
  struct nuinstanim_s *instance_animations;                  // 0x04c
  struct numtx_s *instance_animation_matrices;               // 0x050
  void **instance_animation_data;                            // 0x054
  i32 num_instance_ids;                                      // 0x058
  void *instance_ids;                                        // 0x05c
  i32 num_texture_anims;                                     // 0x060
  struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x064
  u16 *texture_anim_ids;                                     // 0x068
  i32 max_portals;                                           // 0x06c
  struct NUPORTAL *portals;                                  // 0x070
  i32 num_rooms;                                             // 0x074
  struct NUGSCNROOM_s *rooms;                                // 0x078
  u32 unknown_007c[8];                                       // 0x07c
  struct NUPORTAL_FRUSTUM *portal_frusta[16];                // 0x09c
  i32 num_portal_frusta;                                     // 0x0dc
  i32 camera_room;                                           // 0x0e0
  i32 portal_depth;                                          // 0x0e4
  u32 unknown_e8[2];                                         // 0x0e8
  i32 sphere_count;                                          // 0x0f0
  i32 portal_instance_count;                                 // 0x0f4
  struct NUPORTALSPHERE *portal_spheres;                     // 0x0f8
  NUGSCN_INSTANCE_BOUNDS *portal_boxes;                      // 0x0fc
  u32 unknown_100[4];                                        // 0x100
  struct nudisplay_list_s *display_list;                     // 0x110
  u32 unknown_0114[3];                                       // 0x114
  NUVISIBILITYRESULT visibility;                             // 0x120
  u32 unknown_014c[3];                                       // 0x14c
  i32 shader_texture_animation_enabled;                      // 0x158
  u32 unknown_015c[3];                                       // 0x15c
  i32 character_version_selector;                            // 0x168
  u32 unknown_016c[0x19];                                    // 0x16c
  struct SCENE_FIXUP_NATIVE *native_scene;                   // 0x1d0

  struct {                                       // size 0xc
    u8 *data;                                    // 0x1d4
    u32 size;                                    // 0x1d8
    u32 unknown_08;                              // 0x1dc
  } ingest;                                      // 0x1d4
  struct nugscn_anim_lookup_s *end_frame_lookup; // 0x1e0
  u32 unknown_01e4[4];                           // 0x1e4
  u32 legacy_format;                             // 0x1f4
  u32 unknown_01f8[5];                           // 0x1f8
} NUGSCN;

void NuGScnUpdate(NUGSCN *scene, f32 delta);

extern struct NUGSCN_s *backdrop_scene;

// GLOBAL: LEGOBATMAN 0x00a97cfc
extern f32 g_backdropColourTarget0;
// GLOBAL: LEGOBATMAN 0x00a97d00
extern f32 g_backdropColourTarget1;
// GLOBAL: LEGOBATMAN 0x00a97d04
extern f32 g_backdropColourTarget2;
// GLOBAL: LEGOBATMAN 0x00a97d08
extern f32 g_backdropColourTarget3;
// GLOBAL: LEGOBATMAN 0x00a97d0c
extern f32 g_backdropColourTarget4;
// GLOBAL: LEGOBATMAN 0x0095f838
extern f32 g_backdropColourBlend;

struct FADEMTL_s {
  u8 pad0[0x40];
  u32 b0 : 4;
  u32 b4 : 2;
  u32 b6 : 2;
  u32 b8 : 2;
  u32 b10 : 2;
  u32 b12 : 2;
  u32 b14 : 2;
  u32 b16 : 2;
  u32 b18 : 1;
  u8 pad1[0x70 - 0x44];
  f32 opacity;
  u16 texture_id;
  u16 sort_priority;
};
FADEMTL_s *NuMtlCreate(i32 count);
void NuMtlUpdate(FADEMTL_s *mtl);
// GLOBAL: LEGOBATMAN 0x00a97ce8
extern FADEMTL_s *g_unk00a97ce8;
// GLOBAL: LEGOBATMAN 0x00a97cec
extern FADEMTL_s *g_unk00a97cec;
// GLOBAL: LEGOBATMAN 0x00a97cf0
extern FADEMTL_s *g_unk00a97cf0;

// FUNCTION: LEGOBATMAN 0x005a3f60
extern "C" void CreateFadeMaterials(void) {
  g_unk00a97ce8 = NuMtlCreate(1);
  g_unk00a97ce8->b14 = 3;
  g_unk00a97ce8->b4 = 1;
  g_unk00a97ce8->b16 = 2;
  g_unk00a97ce8->b8 = 1;
  g_unk00a97ce8->b10 = 1;
  g_unk00a97ce8->b18 = 1;
  g_unk00a97ce8->b0 = 3;
  NuMtlUpdate(g_unk00a97ce8);

  g_unk00a97cec = NuMtlCreate(1);
  g_unk00a97cec->b14 = 3;
  g_unk00a97cec->b4 = 1;
  g_unk00a97cec->b16 = 2;
  g_unk00a97cec->b8 = 1;
  g_unk00a97cec->b10 = 1;
  g_unk00a97cec->b18 = 1;
  g_unk00a97cec->b0 = 1;
  NuMtlUpdate(g_unk00a97cec);

  g_unk00a97cf0 = NuMtlCreate(1);
  g_unk00a97cf0->b14 = 3;
  g_unk00a97cf0->b8 = 1;
  g_unk00a97cf0->b10 = 1;
  g_unk00a97cf0->b4 = 1;
  g_unk00a97cf0->b16 = 2;
  g_unk00a97cf0->b18 = 1;
  g_unk00a97cf0->opacity = 1.0f;
  g_unk00a97cf0->b0 = 1;
  g_unk00a97cf0->texture_id = 0;
  g_unk00a97cf0->sort_priority = 0x7ffe;
  NuMtlUpdate(g_unk00a97cf0);
}

// FUNCTION: LEGOBATMAN 0x005a4140
void BackDrop_ClearColourTargets(void) {
  g_backdropColourTarget0 = 0.0f;
  g_backdropColourTarget1 = 0.0f;
  g_backdropColourTarget2 = 0.0f;
  g_backdropColourTarget3 = 0.0f;
  g_backdropColourTarget4 = 0.0f;
  g_backdropColourBlend = 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00a97d10
extern f32 g_unk00a97d10;
// GLOBAL: LEGOBATMAN 0x00a97d14
extern f32 g_unk00a97d14;
// GLOBAL: LEGOBATMAN 0x00a97d18
extern f32 g_unk00a97d18;
// GLOBAL: LEGOBATMAN 0x00a97d1c
extern f32 g_unk00a97d1c;
// GLOBAL: LEGOBATMAN 0x00a97d20
extern f32 g_unk00a97d20;
// GLOBAL: LEGOBATMAN 0x0095f83c
extern f32 g_unk0095f83c;
// GLOBAL: LEGOBATMAN 0x00a97d24
extern f32 g_unk00a97d24;
// GLOBAL: LEGOBATMAN 0x00867c08
extern const f32 g_unk00867c08; // 0.0001f

// FUNCTION: LEGOBATMAN 0x005a4170
void BackDrop_ResetColours(void) {
  g_unk00a97d10 = 0.0f;
  g_unk00a97d14 = 0.0f;
  g_unk00a97d18 = 0.0f;
  g_unk00a97d1c = 0.0f;
  g_unk00a97d20 = 0.0f;
  g_unk0095f83c = 0.0f;
  g_unk00a97d24 = g_unk00867c08;
  g_backdropColourTarget0 = 0.0f;
  g_backdropColourTarget1 = 0.0f;
  g_backdropColourTarget2 = 0.0f;
  g_backdropColourTarget3 = 0.0f;
  g_backdropColourTarget4 = 0.0f;
  g_backdropColourBlend = 0.0f;
}

extern i32 g_unk00a97d28;
extern f32 FRAMETIME;
extern "C" i32 qrand(void);
f32 SeekLinearF(f32 current, f32 target, f32 step);
#define RenderBackdropBlack g_unk00a97d28
#define RenderBackdropTopR g_unk00a97d10
#define RenderBackdropTopG g_unk00a97d14
#define RenderBackdropTopB g_unk00a97d18
#define RenderBackdropBottomR g_unk00a97d1c
#define RenderBackdropBottomG g_unk00a97d20
#define RenderBackdropBottomB g_unk0095f83c
#define RenderBackdropWait g_unk00a97d24
#define RenderBackdropTargetTopR g_backdropColourTarget0
#define RenderBackdropTargetTopG g_backdropColourTarget1
#define RenderBackdropTargetTopB g_backdropColourTarget2
#define RenderBackdropTargetBottomR g_backdropColourTarget3
#define RenderBackdropTargetBottomG g_backdropColourTarget4
#define RenderBackdropTargetBottomB g_backdropColourBlend
// FUNCTION: LEGOBATMAN 0x005a41d0
// from saga-pc legoapi/screen.cpp
void BackDrop_UpdateColours(i32 instant) {
  if (RenderBackdropBlack) {
    RenderBackdropTopR = 0.0f;
    RenderBackdropTopG = 0.0f;
    RenderBackdropTopB = 0.0f;
    RenderBackdropBottomR = 0.0f;
    RenderBackdropBottomG = 0.0f;
    RenderBackdropBottomB = 0.0f;
    return;
  }
  if (RenderBackdropWait > 0.0f) {
    RenderBackdropWait -= FRAMETIME;
    if (!(RenderBackdropWait <= 0.0f)) {
      return;
    }
    if (instant) {
      RenderBackdropTargetTopB = 0.0f;
      RenderBackdropTargetTopG = 0.0f;
      RenderBackdropTargetTopR = 0.0f;
      RenderBackdropTargetBottomB = 0.0f;
      RenderBackdropTargetBottomG = 0.0f;
      RenderBackdropTargetBottomR = 0.0f;
    } else {
      BackDrop_ClearColourTargets();
    }
    return;
  }
  if (RenderBackdropTopR == RenderBackdropTargetTopR &&
      RenderBackdropTopG == RenderBackdropTargetTopG &&
      RenderBackdropTopB == RenderBackdropTargetTopB &&
      RenderBackdropBottomR == RenderBackdropTargetBottomR &&
      RenderBackdropBottomG == RenderBackdropTargetBottomG &&
      RenderBackdropBottomB == RenderBackdropTargetBottomB) {
    RenderBackdropWait =
        (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 2.5 + 2.5);
    return;
  }
  {
    f32 step = (f32)(FRAMETIME * 10.0);
    RenderBackdropTopR =
        SeekLinearF(RenderBackdropTopR, RenderBackdropTargetTopR, step);
    RenderBackdropTopG =
        SeekLinearF(RenderBackdropTopG, RenderBackdropTargetTopG, step);
    RenderBackdropTopB =
        SeekLinearF(RenderBackdropTopB, RenderBackdropTargetTopB, step);
    RenderBackdropBottomR =
        SeekLinearF(RenderBackdropBottomR, RenderBackdropTargetBottomR, step);
    RenderBackdropBottomG =
        SeekLinearF(RenderBackdropBottomG, RenderBackdropTargetBottomG, step);
    RenderBackdropBottomB =
        SeekLinearF(RenderBackdropBottomB, RenderBackdropTargetBottomB, step);
  }
}

extern nuhspecial_s RenderBackdropSpecials[4];
NUGSCN *NuGScnRead(VARIPTR *buf, VARIPTR buf_end, char *path);
int NuSpecialFind(NUGSCN *scene, nuhspecial_s *out, char *name, int flag);
extern "C" void *memset(void *, int, unsigned int);

// FUNCTION: LEGOBATMAN 0x005a4410
void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end) {
  NUGSCN *scene = (NUGSCN *)backdrop_scene;
  if (scene == NULL) {
    scene = NuGScnRead(buffer, *end, path);
    backdrop_scene = scene;
  }
  memset(RenderBackdropSpecials, 0, sizeof(RenderBackdropSpecials));
  if (scene == NULL) {
    return;
  }
  NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[0], "ball1", 1);
  NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[1], "ball2", 1);
  NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[2], "ball3", 1);
  NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[3], "ball4", 1);
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a44b0
void BackDrop_Update(f32 dt) {
  if (backdrop_scene != NULL) {
    NuGScnUpdate(backdrop_scene, (f32)(dt * 60.0));
  }
}

void NuGScnRemove(NUGSCN *);

extern nuhspecial_s g_unk00a97bc0[4];
extern i32 g_unk00a97cf8;
extern const f64 g_unk00852278;
extern void (*g_unk00a97d48)(f32 *);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005a44e0
void ScreenSpecialsDrawJitter(f32 alpha, i32 flag) {
  if (g_unk00a97cf8 != 0) {
    if (flag == 0 && g_unk00a97d48 != NULL) {
      g_unk00a97d48(&alpha);
    }
    if (alpha > 0.0f) {
      nuhspecial_s *sp;
      for (sp = g_unk00a97bc0; (i32)sp < (i32)&g_unk00a97bc0[4]; sp++) {
        if (NuSpecialExistsFn(sp)) {
          NUMTX mtx = *NuSpecialGetDrawMtx(sp);
          NuSpecialDrawAtAlpha(sp, &mtx, alpha);
          NUVEC p = *(NUVEC *)&mtx.m30;
          u16 ang = (u16)qrand();
          for (i32 i = 3; i != 0; i--) {
            mtx.m30 = NuSinApprox((u16)ang) * g_unk00852278 + p.x;
            mtx.m31 = NuSinApprox((u16)ang + 0x4000) * g_unk00852278 + p.y;
            mtx.m32 = p.z;
            NuSpecialDrawAtAlpha(sp, &mtx, alpha);
            ang += 0x5555;
          }
        }
      }
    }
  }
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a4600
void BackDrop_Dump(void) {
  if (backdrop_scene != NULL) {
    NuGScnRemove(backdrop_scene);
  }
}

// GLOBAL: LEGOBATMAN 0x00a97c44
i32 GameFogSnap;

// GLOBAL: LEGOBATMAN 0x00a97bf8
f32 GameFogDuration;

// GLOBAL: LEGOBATMAN 0x00a97bf4
void *GameFogSet;

// GLOBAL: LEGOBATMAN 0x00a97bf0
f32 GameFogTime;

struct Unk005a46b0Obj {
  char pad0[0x53b8];
  i32 count;
  char *specials;
};
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

struct Unk005a4620Obj {
  char pad0[0x104];
  char *pos;
  char *end;
  char pad10c[0x140 - 0x10c];
  void *f140;
  char pad144[0x53b8 - 0x144];
  i32 count;
  char *specials;
};
extern "C" void NuMemCpy(void *destination, const void *source, u32 count);
extern i32 FUN_0070f130(void *a, void *buf, i32 b, i32 c, i32 d);
extern i32 g_unk00a97da4;
extern i32 g_unk00a97da8;

// STUB: LEGOBATMAN 0x005a4620
void Unk_LoadSpecials(Unk005a4620Obj *obj, i32 arg) {
  i32 buf[0xc0];
  if (obj->specials == 0) {
    i32 n = FUN_0070f130(obj->f140, buf, arg, 0x40, 0);
    char *p = obj->pos;
    i32 size = n * 12;
    g_unk00a97da8 = n;
    g_unk00a97da4 = size;
    if ((u32)(p + n) < (u32)obj->end) {
      obj->specials = obj->pos;
      obj->pos += size;
      NuMemCpy(obj->specials, buf, size);
      obj->count = g_unk00a97da8;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a46b0
void HideAllSpecials(Unk005a46b0Obj *obj) {
  if (obj->specials != 0) {
    for (i32 i = 0; i < obj->count; i++) {
      NuSpecialSetVisibility(obj->specials + i * 12, 0);
    }
  }
}

extern f32 g_unk00a97cb8;
void FUN_00409140(void);
void *NuSpecialGetDrawMtx(void *sp);
i32 NuSpecialDrawAt(void *sp, void *mtx);

// FUNCTION: LEGOBATMAN 0x005a4700
void FUN_005a4700(char *obj) {
  if (*(char **)(obj + 0x53bc) != 0) {
    f32 saved = g_unk00a97cb8;
    g_unk00a97cb8 = 0.0f;
    FUN_00409140();
    i32 i = 0;
    if (*(i32 *)(obj + 0x53b8) > 0) {
      i32 off = 0;
      do {
        void *m = NuSpecialGetDrawMtx(*(char **)(obj + 0x53bc) + off);
        NuSpecialDrawAt(*(char **)(obj + 0x53bc) + off, m);
        i++;
        off += 12;
      } while (i < *(i32 *)(obj + 0x53b8));
    }
    g_unk00a97cb8 = saved;
    FUN_00409140();
  }
}

extern f32 g_unk00a97cb4;
extern struct nucamera_s *pNuCam;

// FUNCTION: LEGOBATMAN 0x005a4780
void FUN_005a4780(nuhspecial_s *sp) {
  numtx_s mtx;
  nuvec_s scale;
  scale.x = scale.y = scale.z =
      (f32)(((f32 *)pNuCam)[0x50 / 4] * (f64)0.1f * 0.5);
  NuMtxSetScale(&mtx, &scale);
  f32 *c = (f32 *)pNuCam;
  mtx.m30 = c[0x30 / 4];
  mtx.m31 = c[0x34 / 4];
  mtx.m32 = c[0x38 / 4];
  f32 sv8 = g_unk00a97cb8;
  f32 svc = g_unk00a97cb4;
  g_unk00a97cb8 = 0.0f;
  FUN_00409140();
  NuSpecialDrawAt(sp, &mtx);
  g_unk00a97cb8 = sv8;
  g_unk00a97cb4 = svc;
  FUN_00409140();
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a4820
void GameFog_Reset(void) {
  GameFogSnap = 1;
  GameFogDuration = 0.0f;
  GameFogSet = 0;
  GameFogTime = 0.0f;
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a51e0
void KeepPointOnScreen(NUVEC *position, NUVEC *velocity) {
  if ((f64)position->x < (f64)-0.85f) {
    position->x = -0.85f;
    if (velocity != NULL) {
      velocity->x = 0.0f;
    }
  } else if ((f64)position->x > (f64)0.85f) {
    position->x = 0.85f;
    if (velocity != NULL) {
      velocity->x = 0.0f;
    }
  }
  if ((f64)position->y < (f64)-0.85f) {
    position->y = -0.85f;
    if (velocity != NULL) {
      velocity->y = 0.0f;
    }
  } else if ((f64)position->y > (f64)0.85f) {
    position->y = 0.85f;
    if (velocity != NULL) {
      velocity->y = 0.0f;
    }
  }
}

struct Unk5a5280Cam {
  char pad0[0x214];
  char id;
};
extern Unk5a5280Cam *GameCam;
extern i32 g_unk00acb7e8;
extern i32 CUTSTOPGAME;
extern i32 g_unk0095f628;
extern i32 g_unk0095f62c;
extern i32 g_unk00acb110;
extern f32 g_unk00a97d4c;

// FUNCTION: LEGOBATMAN 0x005a5280
void FUN_005a5280(void) {
  f32 target;
  if (g_unk00acb7e8 != 0) {
    g_unk00acb7e8 = 0;
    g_unk00a97d4c = 0.0f;
    return;
  }
  if (CUTSTOPGAME != 0 ||
      (g_unk0095f628 != -1 && GameCam->id == g_unk0095f628) ||
      (g_unk0095f62c != -1 && GameCam->id == g_unk0095f62c &&
       g_unk00acb110 != 0)) {
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  g_unk00a97d4c = SeekLinearF(g_unk00a97d4c, target, FRAMETIME * 2.0f);
}

struct PauseMtlView {
  char pad0[0x40];
  u32 flags40;
  char pad44[0x70 - 0x44];
  f32 f70;
  i16 s74;
  i16 s76;
  char pad78[0xb4 - 0x78];
  i32 i_b4;
  char padb8[0xc8 - 0xb8];
  i32 i_c8;
  char padcc[0x15c - 0xcc];
  u8 b15c;
  char pad15d[0x1f0 - 0x15d];
  u32 flags1f0;
};

extern "C" i32 FUN_007284b0(i32 a, i32 b);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern "C" PauseMtlView *NuMtlCreate3D(i32 count);
void NuMtlUpdate(PauseMtlView *mtl);
extern i32 g_unk00a97d58;
extern i32 g_unk00a97d34;

extern "C" i32 FUN_0073c990(f32 v);
struct Unk5a5330Flags {
  char pad0[0x50];
  int flags;
};
struct Unk5a5330Inner {
  Unk5a5330Flags **ppp;
};
struct Unk5a5330Ref {
  Unk5a5330Flags **inner;
  int kind;
};
struct Unk5a5330World {
  char pad0[0x12c];
  int f12c;
  char pad130[0x2af0 - 0x130];
  Unk5a5330Ref *ref;
};
extern Unk5a5330World *WORLD;
extern int g_unk00aca8a8;
extern Unk5a5330Flags *g_unk00acb71c;
extern const f32 g_unk00869e78;
extern const f32 g_unk0085ce5c;
extern const f32 g_unk00851b14;
extern const f64 g_unk00851380;
extern const f64 g_unk00851018;
extern const f64 g_unk008513f0;
extern const f64 g_unk00851418;
extern const f64 g_unk00869e70;
void FUN_0071af80(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);
void FUN_0061ce10(void *p);

// STUB: LEGOBATMAN 0x005a5330
void FUN_005a5330(i32 a, i32 b) {
  if (WORLD->f12c != g_unk00aca8a8 && 0.0f < g_unk00a97d4c) {
    NuRndrBeginScene(1);
    f32 f;
    if ((g_unk00acb71c && (g_unk00acb71c->flags & 0x4000)) ||
        (WORLD->ref && WORLD->ref->kind == 1 &&
         ((*WORLD->ref->inner)->flags & 0x4000)))
      f = g_unk00869e78;
    else
      f = g_unk0085ce5c;
    if (b)
      f = (f * g_unk00851380 - g_unk00851018) / g_unk008513f0;
    if (g_unk00851b14 > f)
      f = g_unk00851b14;
    i32 s = FUN_0073c990(g_unk00a97d4c * g_unk00851418);
    i32 h = FUN_0073c990(NuSinApprox(s) * (f * g_unk00869e70));
    FUN_0071af80(-10, -10, 0x2814, h + 10, 0x80ffffff, g_unk00a97ce8);
    FUN_0071af80(-10, 0xe20 - h, 0x2814, h + 10, 0x80ffffff, g_unk00a97ce8);
    if (g_unk00acb71c)
      FUN_0061ce10(g_unk00acb71c);
    NuRndrEndScene();
  }
}

// STUB: LEGOBATMAN 0x005a5470
void FUN_005a5470(i32 a, i32 b) {
  g_unk00a97d58 = FUN_007284b0(a, b);
  i32 plane = NuMtlSetCurrentRenderPlane(0x14);
  PauseMtlView *m = NuMtlCreate3D(1);
  m->f70 = 1.0f;
  m->s74 = g_unk00a97d58;
  m->flags40 &= 0xfffee5d1;
  m->flags1f0 &= 0xffffcfff;
  m->flags40 |= 0x6e511;
  m->flags1f0 |= 0x40800;
  pause_rndr_mtl = (numtl_s *)m;
  m->s76 = 0x7fff;
  m->i_b4 = 0x1000;
  m->i_c8 = -1;
  m->b15c = 1;
  NuMtlUpdate(m);
  NuMtlSetCurrentRenderPlane(plane);
  g_unk00a97d34 = 0;
}

struct PauseFadeView {
  u8 direction;
  char pad[3];
  f32 fade;
};
extern PauseFadeView FadeSys;
extern "C" i32 FUN_0073c990(f32 v);
// FUNCTION: LEGOBATMAN 0x005a5510
// from saga-pc legoapi/screen.cpp
extern "C" void DrawPauseScreenWipe(void) {
  i32 x;
  i32 y;
  i32 width;
  i32 height;
  f32 u0;
  f32 v0;
  f32 u1;
  f32 v1;

  NuRndrBeginScene(1);
  x = -0x20;
  u0 = 0.0f;
  v0 = 0.0f;
  u1 = 1.0f;
  v1 = 1.0f;
  y = -0xc;
  width = 0x2814;
  height = 0xe08;
  {
    u32 colours_left[4];
    u32 colours_right[4];
    u32 colours_top[4];
    u32 colours_bottom[4];
    if ((FadeSys.direction & 3) != 0) {
      if ((FadeSys.direction & 1) != 0) {
        colours_left[0] = 0x808080;
        colours_left[1] = 0x80808080;
        colours_left[2] = 0x808080;
        colours_left[3] = 0x80808080;
        x = (i32)((1.0f - FadeSys.fade) * 10260.0f);
        u0 = 1.0f - FadeSys.fade;
        width -= x;
        NuRndrGradRectUV2di(x - 0x402, y, 0x402, height, u0 - 0.1f, 0.0f, u0,
                            1.0f, (i32 *)colours_left, pause_rndr_mtl);
      } else {
        colours_right[0] = 0x80808080;
        colours_right[1] = 0x808080;
        colours_right[2] = 0x80808080;
        colours_right[3] = 0x808080;
        width = (i32)(FadeSys.fade * 10260.0f);
        u1 = FadeSys.fade;
        NuRndrGradRectUV2di(width - 0x20, -0xc, 0x402, 0xe08, u1, 0.0f,
                            u1 + 0.1f, 1.0f, (i32 *)colours_right,
                            pause_rndr_mtl);
      }
    } else if ((FadeSys.direction & 0xc) != 0) {
      if ((FadeSys.direction & 4) != 0) {
        colours_top[0] = 0x808080;
        colours_top[1] = 0x808080;
        colours_top[2] = 0x80808080;
        colours_top[3] = 0x80808080;
        y = (i32)((1.0f - FadeSys.fade) * 3592.0f);
        v0 = 1.0f - FadeSys.fade;
        height -= y;
        NuRndrGradRectUV2di(-0x20, y - 0x167, 0x2814, 0x167, 0.0f, v0 - 0.1f,
                            1.0f, v0, (i32 *)colours_top, pause_rndr_mtl);
      } else {
        colours_bottom[0] = 0x80808080;
        colours_bottom[1] = 0x80808080;
        colours_bottom[2] = 0x808080;
        colours_bottom[3] = 0x808080;
        height = (i32)(FadeSys.fade * 3592.0f);
        v1 = FadeSys.fade;
        NuRndrGradRectUV2di(-0x20, height - 0xc, 0x2814, 0x167, 0.0f, v1, 1.0f,
                            v1 + 0.1f, (i32 *)colours_bottom, pause_rndr_mtl);
      }
    }
  }
  NuRndrRectUV2di(x, y, width, height, u0, v0, u1, v1, (i32)0x80808080,
                  pause_rndr_mtl);
  NuRndrEndScene();
}

// FUNCTION: LEGOBATMAN 0x005a5990
void NeedScreenGrab(i32 needed) { ScreenGrabNeeded = needed != 0; }

// FUNCTION: LEGOBATMAN 0x005a59a0
u8 IsScreenGrabNeeded(void) { return ScreenGrabNeeded; }

// FUNCTION: LEGOBATMAN 0x005a59b0
void DrawStillScreen(i32 clear) {
  NuRndrBeginScene(1);
  NuVpGetCurrentViewport();
  if (clear != 0)
    NuRndrClear(0x500, 0, 1.0f);
  if (MainRenderTime < 1.0f) {
    i32 colour = ((i32)(MainRenderTime * 128.0f) << 24) | 0x808080;
    i32 colours[4] = {colour, colour, colour, colour};
    NuRndrGradRectUV2di(g_unk00a97db0, g_unk00a97db4, g_unk0095f9f8,
                        g_unk0095f9fc, 0.0f, 0.0f, 1.0f, 1.0f, colours,
                        pause_rndr_mtl);
  } else {
    NuRndrRectUV2di(g_unk00a97db0, g_unk00a97db4, g_unk0095f9f8, g_unk0095f9fc,
                    0.0f, 0.0f, 1.0f, 1.0f, 0x80808080, pause_rndr_mtl);
  }
  NuRndrEndScene();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_screen_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005a3b70(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005a3be0(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" f32 ScreenPauseFadeSpeed;

extern f32 FRAMETIME;

extern "C" f32 pause_fade;

extern i32 NetPaused;

extern i32 Paused;

extern i32 screendump;

extern i32 editor_active;

// FUNCTION: LEGOBATMAN 0x005a5ab0
numtl_s *GetPauseRndrMtl(void) { return pause_rndr_mtl; }

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a5ac0
extern "C" void DrawPauseFade(void) {
  if (editor_active != 0 || screendump != 0) {
    return;
  }
  if (Paused == 0 && NetPaused == 0) {
    pause_fade = MAX(pause_fade - FRAMETIME * ScreenPauseFadeSpeed, 0.0f);
  } else {
    pause_fade = MIN(FRAMETIME * ScreenPauseFadeSpeed + pause_fade, 1.0f);
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nucamera.h
typedef struct nucamera_s { // size 0x78
  NUMTX mtx;                // 0x00
  f32 fov;                  // 0x40
  f32 aspect;               // 0x44
  f32 near_clip;            // 0x48
  f32 far_clip;             // 0x4c
  f32 projection_offset_x;  // 0x50
  f32 projection_offset_y;  // 0x54
  f32 projection_scale_x;   // 0x58
  f32 projection_scale_y;   // 0x5c
  f32 near_clip_override;   // 0x60
  f32 far_clip_override;    // 0x64
  f32 portal_nearclip;      // 0x68
  NUVEC scale;              // 0x6c
} NUCAMERA;

void BackDrop_Draw(f32, i32);

void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 alpha);

extern i32 back_rgba[2];

void NuCameraSet(NUCAMERA *camera);

extern NUMTX NuMtxSetIdentityTemplate;

extern struct nucamera_s *pNuCam;

struct FadeMtlOpaque;
void NuRndrGradRect2di(i32 x, i32 y, i32 w, i32 h, u32 *colours,
                       FADEMTL_s *mtl);
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, i32 colour, void *mtl);
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;
// GLOBAL: LEGOBATMAN 0x00a97d6c
extern u8 g_unk00a97d6c;
// GLOBAL: LEGOBATMAN 0x00a97d74
extern f32 g_unk00a97d74;
// GLOBAL: LEGOBATMAN 0x00ab05a4
extern void *SolidMtl;

// STUB: LEGOBATMAN 0x005a5dc0
extern "C" void DrawFadeScreenWipe(void) {
  i32 x = 0;
  i32 y = 0;
  i32 width;
  i32 height;
  i32 gradient_position;
  i32 skip_solid;
  f32 edge;
  u32 colours[4];

  NuRndrBeginScene(1);
  skip_solid = g_unk00a97d70 < 0.0f;
  width = 0x280;
  height = 0xe0;
  if ((g_unk00a97d6c & 3) != 0) {
    if ((g_unk00a97d6c & 1) != 0) {
      if (g_unk00a97d74 > 0.0f) {
        edge = g_unk00a97d70;
        colours[0] = 0x80000000u;
        colours[1] = 0;
        colours[2] = 0x80000000u;
        colours[3] = 0;
        x = 0;
        width = (i32)(edge * 640.0);
        gradient_position = width;
      } else {
        edge = 1.0f - g_unk00a97d70;
        colours[0] = 0;
        colours[1] = 0x80000000u;
        colours[2] = 0;
        colours[3] = 0x80000000u;
        x = (i32)(edge * 640.0);
        width -= x;
        gradient_position = (i32)(edge * 640.0 - 64.0);
      }
    } else {
      if (g_unk00a97d74 > 0.0f) {
        edge = 1.0f - g_unk00a97d70;
        colours[0] = 0;
        colours[1] = 0x80000000u;
        colours[2] = 0;
        colours[3] = 0x80000000u;
        x = (i32)(edge * 640.0);
        width -= x;
        gradient_position = (i32)(edge * 640.0 - 64.0);
      } else {
        edge = g_unk00a97d70;
        colours[0] = 0x80000000u;
        colours[1] = 0;
        colours[2] = 0x80000000u;
        colours[3] = 0;
        x = 0;
        width = (i32)(edge * 640.0);
        gradient_position = width;
      }
    }
    NuRndrGradRect2di(gradient_position - 0x10, -0x10, 0x50, 0xf0, colours,
                      g_unk00a97cec);
  } else if ((g_unk00a97d6c & 0xc) != 0) {
    if ((g_unk00a97d6c & 4) != 0) {
      if (g_unk00a97d74 > 0.0f) {
        edge = g_unk00a97d70;
        colours[0] = 0x80000000u;
        colours[1] = 0x80000000u;
        colours[2] = 0;
        colours[3] = 0;
        y = 0;
        height = (i32)(edge * 224.0);
        gradient_position = height;
      } else {
        edge = 1.0f - g_unk00a97d70;
        colours[0] = 0;
        colours[1] = 0;
        colours[2] = 0x80000000u;
        colours[3] = 0x80000000u;
        y = (i32)(edge * 224.0);
        height -= y;
        gradient_position = (i32)(edge * 224.0 - 22.0);
      }
    } else {
      if (g_unk00a97d74 > 0.0f) {
        edge = 1.0f - g_unk00a97d70;
        colours[0] = 0;
        colours[1] = 0;
        colours[2] = 0x80000000u;
        colours[3] = 0x80000000u;
        y = (i32)(edge * 224.0);
        height -= y;
        gradient_position = (i32)(edge * 224.0 - 22.0);
      } else {
        edge = g_unk00a97d70;
        colours[0] = 0x80000000u;
        colours[1] = 0x80000000u;
        colours[2] = 0;
        colours[3] = 0;
        y = 0;
        height = (i32)(edge * 224.0);
        gradient_position = height;
      }
    }
    NuRndrGradRect2di(-0x10, gradient_position - 0x10, 0x290, 0x26, colours,
                      g_unk00a97cec);
  }
  if (skip_solid == 0) {
    NuRndrRect2di(x - 0x10, y - 0x10, width + 0x10, height + 0x10, 0, SolidMtl);
  }
  NuRndrEndScene();
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a5fb0
extern "C" void NoRender(void) {
  pNuCam->mtx = NuMtxSetIdentityTemplate;
  NuCameraSet(pNuCam);
  NuRndrBeginScene(1);
  if (back_rgba[0] == back_rgba[1]) {
    NuRndrClear(0xf00, back_rgba[0], 1.0f);
  } else {
    NuRndrGradClear(0xf00, back_rgba[0], back_rgba[1], 1.0f);
  }
  if (MainRenderTime != 1.0f) {
    BackDrop_Draw(1.0f - MainRenderTime, 0);
  }
  NuRndrEndScene();
}

extern i32 g_unk0095f834;
extern i32 g_unk00a97d3c;
extern i32 g_unk00a97d9c;
extern NUMTX numtx_identity;
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void FUN_006f1e80(i32 a);
struct FadeSystem {
  void Draw();
};

// FUNCTION: LEGOBATMAN 0x005a6050
void FUN_005a6050(i32 frames) {
  if (g_unk0095f834 == 0) {
    return;
  }
  if (g_unk00a97d3c != 0) {
    pNuCam->mtx = numtx_identity;
    FUN_006f1e80((i32)pNuCam);
    do {
      NuFrameBegin();
      NuRndrBeginScene(1);
      NuRndrClear(0xb00, 0, 1.0f);
      ScreenSpecialsDrawJitter(1.0f, 1);
      NuRndrEndScene();
      NuFrameEnd();
    } while (--frames > 0);
    g_unk00a97d3c = 0;
    return;
  }
  if (g_unk00a97d9c != -1) {
    do {
      NuFrameBegin();
      ((FadeSystem *)&g_unk00a97d6c)->Draw();
      FRAMETIME = NuFrameEnd();
    } while (--frames > 0);
    return;
  }
  do {
    NuFrameBegin();
    NuRndrBeginScene(1);
    NuRndrClear(0xb00, 0, 1.0f);
    NuRndrEndScene();
    NuFrameEnd();
  } while (--frames > 0);
}

// FUNCTION: LEGOBATMAN 0x005a63b0
void Unk_005a63b0(void) {}
