// batman/unk_004b5e80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004b5e80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004b5e80(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk4b5eb0View {
  char pad0[0x148];
  u32 flags;
};

// FUNCTION: LEGOBATMAN 0x004b5eb0
u32 GetUnk4b5eb0Flag(Unk4b5eb0View *p) {
  if (p != 0)
    return (p->flags >> 26) & 1;
  return 0;
}

struct Unk4b5ed0Vec {
  f32 x, y, z;
};
struct Unk4b5ed0Slot {
  Unk4b5ed0Vec pos;
  char pad[0x40 - 12];
};
struct Unk4b5ed0Data {
  char pad0[0x214];
  i8 slot214;
};
struct Unk4b5ed0Mid {
  char pad0[0x24];
  Unk4b5ed0Data *data;
};
struct Unk4b5ed0Obj {
  char pad0[0x54];
  Unk4b5ed0Mid *mid;
  char pad58[0x190 - 0x58];
  Unk4b5ed0Vec pos190;
  char pad19c[0xbc8 - 0x19c];
  Unk4b5ed0Slot slots[1];
};

// FUNCTION: LEGOBATMAN 0x004b5ed0
void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, Unk4b5ed0Vec *out) {
  i8 s = obj->mid->data->slot214;
  if (s != -1) {
    *out = obj->slots[s].pos;
  } else {
    *out = obj->pos190;
  }
}

struct GameObject_s;
void ReleaseTakeOver(GameObject_s *obj, i32 a);
struct Unk4b63e0View {
  char pad0[0x9db];
  char kind;
};

struct Unk4b63a0View {
  char pad0[0x9db];
  char kind;
};

void Lever_Release(GameObject_s *obj);
f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
struct Unk4b62e0Mid {
  char pad0[0x564];
  i32 f564;
};
struct Unk4b62e0P50 {
  char pad0[0xc];
  Unk4b62e0Mid *mid;
};
// FUNCTION: LEGOBATMAN 0x004b62e0
void FUN_004b62e0(GameObject_s *obj) {
  char *o = (char *)obj;
  u32 flags = *(u32 *)(o + 0x1418);
  u32 t = (*(u32 *)(o + 0x1fc) ^ (flags >> 11)) & 2;
  *(u32 *)(o + 0x1fc) ^= t;
  *(i32 *)(o + 0x115c) = 0;
  if ((flags >> 11) & 1) {
    *(u32 *)(o + 0x1418) = flags & ~0x800;
    Lever_Release(obj);
    if ((*(Unk4b62e0Mid **)(*(char **)(o + 0x50) + 0xc))->f564 != 0) {
      *(char *)(o + 0x9db) = 0x77;
      *(u16 *)(o + 0x9d0) = 0x159;
      *(f32 *)(o + 0x98c) =
          _AnimDuration(*(i16 *)(o + 0x15b0), 0x159, 0.0f, 0.0f, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004b63a0
void ReleaseTakeOverIfFlagged(GameObject_s *obj) {
  u32 flags = *(u32 *)((char *)obj + 0x1418);
  if ((flags & 0x800) || ((Unk4b63a0View *)obj)->kind == 'j' ||
      ((Unk4b63a0View *)obj)->kind == 'w') {
    ReleaseTakeOver(obj, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x004b63e0
void FUN_004b63e0(Unk4b63e0View *p) {
  char c = p->kind;
  if (c == 'j' || c == 'w') {
    ReleaseTakeOver((GameObject_s *)p, 1);
  }
}

void TakeOverGameObject(GameObject_s *obj, GameObject_s *target, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x004b6410
i32 FUN_004b6410(GameObject_s *a, GameObject_s *b) {
  char *pa = (char *)a;
  char *pb = (char *)b;
  char c;
  TakeOverGameObject(a, b, 1, 1);
  u32 f = *(u32 *)(pa + 0x1fc);
  u32 t = (f << 11) ^ *(u32 *)(pa + 0x1418);
  *(u8 *)(pa + 0x9db) = 0x6a;
  *(u16 *)(pa + 0x9d0) = 0x118;
  *(u32 *)(pa + 0x1418) ^= t & 0x1000;
  *(u32 *)(pa + 0x1fc) = f | 2;
  *(u32 *)(pb + 0x1418) |= 0x800;
  if (*(i32 *)(*(char **)(*(char **)(pb + 0x50) + 0xc) + 0x568) != 0) {
    *(char *)(pb + 0x9db) = 0x77;
    *(u16 *)(pb + 0x9d0) = 0x15a;
    *(f32 *)(pb + 0x98c) =
        _AnimDuration(*(i16 *)(pb + 0x15b0), 0x15a, 0.0f, 0.0f, 1);
  }
  c = *(char *)(pa + 0x1f8) & 5;
  *(char *)(pa + 0x15ae) = c;
  *(u32 *)(pa + 0x1f8) = (~(i32)c & *(u32 *)(pa + 0x1f8)) | 4;
  c = *(char *)(pb + 0x1f8) & 5;
  *(char *)(pb + 0x15ae) = c;
  *(u32 *)(pb + 0x1f8) = (~(i32)c & *(u32 *)(pb + 0x1f8)) | 4;
  *(char *)(pb + 0x15c7) = 3;
  return 1;
}
