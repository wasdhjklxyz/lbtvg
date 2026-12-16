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

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a44b0
void BackDrop_Update(f32 dt) {
  if (backdrop_scene != NULL) {
    NuGScnUpdate(backdrop_scene, (f32)(dt * 60.0));
  }
}

void NuGScnRemove(NUGSCN *);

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

// FUNCTION: LEGOBATMAN 0x005a5990
void NeedScreenGrab(i32 needed) { ScreenGrabNeeded = needed != 0; }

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
