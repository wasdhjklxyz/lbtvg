// batman/unk_0048a7c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"

// FUNCTION: LEGOBATMAN 0x0048a7c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0048a7c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

void Unk_0048aea0(void *world, void *obstacle);
void Unk_00401b7c(void *world, void *obstacle);

extern void (*g_unk00ab06d8)(void *world, void *obstacle);
extern void (*g_unk00ab06e4)(void *world, void *obstacle);

void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);
f32 FUN_0068fd60(f32 base, f32 exponent);
void FUN_005d4480();
extern char *WORLD;
extern f32 AreaPickupScale;
extern const f32 g_unk00960c94;
extern i8 g_unk009ce749;

// STUB: LEGOBATMAN 0x0048af80
void Unk0048af80(void *unused, char *obj) {
  if ((*(u8 *)(obj + 0x94) & 2) && (*(u8 *)(obj + 0xc8) & 1) &&
      *(i32 *)(*(char **)(obj + 0x34) + 0x18) != 2 &&
      !(*(u8 *)(obj + 0x98) & 1)) {
    Transform_DrawTarget(g_unk009ce749, 0, (nuvec_s *)(obj + 0x28),
                         (f32)(*(f32 *)(obj + 0x6c) * 1.4), 0.4f);
  }
  if ((*(u8 *)(obj + 0x94) & 0x10) && (*(u8 *)(obj + 0xc8) & 1) &&
      *(i32 *)(*(char **)(obj + 0x34) + 0x18) != 2) {
    u32 pos[3];
    pos[0] = *(u32 *)(obj + 0x28);
    pos[1] = *(u32 *)(obj + 0x2c);
    pos[2] = *(u32 *)(obj + 0x30);
    f32 scale;
    if (*(char **)(WORLD + 0x130) != 0) {
      scale = *(f32 *)(*(char **)(WORLD + 0x130) + 0xb8);
    } else {
      scale = AreaPickupScale;
    }
    char *m = (char *)AddGameMessage(g_unk00936e70, (nuvec_s *)pos,
                                     scale * g_unk00960c94, 0, 0.0f, 0, 0x7f,
                                     0xff, 0x10c7, 0.0f);
    if (m != 0) {
      *(void **)(m + 0x110) = (void *)FUN_005d4480;
      *(u8 *)(m + 0xf4) = 0;
      *(u8 *)(m + 0xf5) = 0x7f;
      *(u8 *)(m + 0xf6) = 0xff;
      *(u8 *)(m + 0xf7) = (u8)(FUN_0068fd60(0.75f, 1.0f) *
                               ((g_unk00a96078 * 0.2 + 0.8) * 128.0));
    }
  }
  *(u32 *)(obj + 0x98) = 0;
}

// FUNCTION: LEGOBATMAN 0x0048b190
void InitObstacleCallbacks(void) {
  g_unk00ab06d8 = Unk_0048aea0;
  g_unk00ab06e4 = Unk_00401b7c;
}
