// batman/unk_004e26d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004e26d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004e2790
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004e27b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004e26d0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// GLOBAL: LEGOBATMAN 0x009ccafc
extern char g_Unk_009ccafc_bytes[2];

// FUNCTION: LEGOBATMAN 0x004e27f0
void Unk_Shift_004e27f0(void) {
  g_Unk_009ccafc_bytes[0] = g_Unk_009ccafc_bytes[1];
  g_Unk_009ccafc_bytes[1] = 0;
}

#ifndef NULL
#define NULL 0
#endif
struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009370a0;
struct nuvec_s;
struct GameObject_s;
i32 ObjHitObj_Flags(GameObject_s *object);
u8 *FUN_00402496(void *a, i32 b, f32 c);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 b);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x004e2810
void FUN_004e2810(u8 *desc, u8 *target, u8 *owner) {
  if (desc != NULL && target != NULL) {
    i32 i;
    for (i = 0; i < 3; i++) {
      u16 e = *(u16 *)(desc + 0x10c + i * 2);
      i32 handle = -1;
      if (e != 0xffff) {
        AddFiniteShotDebrisEffect(&handle, (i16)e, (nuvec_s *)(target + 0x30),
                                  1);
      }
      e = *(u16 *)(desc + 0x112 + i * 2);
      if (e != 0xffff) {
        AddFiniteShotPART((i16)e, (nuvec_s *)(target + 0x30), 1);
      }
    }
    u16 s = *(u16 *)(desc + 0xec);
    if (s != 0xffff) {
      GameAudio_PlaySfxById((i16)s, (nuvec_s *)(target + 0x30), 0, 0);
      return;
    }
    u64 fl = *(u64 *)(desc + 0x30);
    if ((fl & 0x100) == 0) {
      GameAudio_PlaySfx(0x51, (nuvec_s *)(target + 0x30), 0, 0);
      return;
    }
    if ((fl & 0x1000) != 0) {
      i32 flags = 0;
      if (*(u16 *)(desc + 0xc8) == 0x55) {
        if (owner != NULL) {
          flags = 0x200;
          if ((owner[0x1fc] & 0x80) && Cheat_IsOn(&g_unk009370a0))
            flags = 0x1200;
        } else
          flags = 0x200;
      }
      if (owner != NULL)
        flags |= ObjHitObj_Flags((GameObject_s *)owner);
      u8 *r = FUN_00402496(target + 0x30, flags, 0.5f);
      if (r != NULL && owner != NULL) {
        u8 c = owner[0x24c];
        if (c == 0 || c == 1)
          r[0x33] = c;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004e3370
int Unk_ReturnZero_004e3370() { return 0; }

extern short g_Unk_009ccafc;
// FUNCTION: LEGOBATMAN 0x004e27e0
void Unk_ClearShort_004e27e0(void) { g_Unk_009ccafc = 0; }
