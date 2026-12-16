// batman/unk_00415b90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00415b90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00415b90(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk415bc0Info {
  char pad0[0xfb];
  signed char value;
};
struct Unk415bc0Mid {
  char pad0[8];
  Unk415bc0Info *info;
};
struct Unk415bc0Inner {
  char pad0[0x1c4];
  u16 value;
};
struct Unk415bc0Sub {
  char pad0[0x24];
  Unk415bc0Inner *inner;
};
struct Unk415bc0Obj {
  char pad0[0x54];
  Unk415bc0Sub *sub;
};
Unk415bc0Mid *PlayerItems_GetMidIfSet(Unk415bc0Obj *p);

// FUNCTION: LEGOBATMAN 0x00415bc0
i32 PlayerItems_GetSlotValue(Unk415bc0Obj *obj, i32 fallback) {
  if (obj != 0) {
    Unk415bc0Mid *mid = PlayerItems_GetMidIfSet(obj);
    if (mid != 0) {
      signed char v = mid->info->value;
      if (v != -1) {
        return v;
      }
    }
    i16 s = obj->sub->inner->value;
    if (s != -1) {
      return s;
    }
  }
  return fallback;
}
