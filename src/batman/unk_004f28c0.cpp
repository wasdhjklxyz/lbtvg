// batman/unk_004f28c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004f28c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004f28e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f29a0
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x004f2b90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004f28c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct CHEAT_s;
extern i32 g_unk009cceb4;
extern CHEAT_s g_unk00937280;
i32 Cheat_IsOn(CHEAT_s *cheat);
u16 GamePad_InputAngle(char *object, void *pad);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
u16 SeekRot(u16 current, u16 target, f32 rate);

struct nuhspecial_s;
struct Unk004f2bc0Slot {
  char *obj;
  i32 a;
  f32 b;
  u16 c;
  char pad[0x30 - 0x12];
};
extern Unk004f2bc0Slot g_unk009cce68[2];
extern f32 g_unk00850fa4, g_unk008514cc, g_unk008570a4, g_unk0085caec,
    g_unk00851400, g_unk008510a4, g_unk008510f4, g_unk00851120, g_unk008515b0;
struct Unk3f {
  f32 x, y, z;
};
extern Unk3f g_unk0095fd38;
char *FUN_0066b920(char *world, i32 value);
i32 Unk006661b0(char *world, nuhspecial_s *special, char *name);

// STUB: LEGOBATMAN 0x004f2bc0
void FUN_004f2bc0(char *world) {
  for (Unk004f2bc0Slot *slot = g_unk009cce68; slot < g_unk009cce68 + 2;
       slot++) {
    char *o = FUN_0066b920(world, 10);
    slot->obj = o;
    if (o == 0)
      continue;
    slot->c = 0;
    slot->b = 0.0f;
    slot->a = 0;
    *(f32 *)(o + 0x84) = 0.0f;
    *(u16 *)(o + 0x54) = *(u16 *)(o + 0x14);
    *(u16 *)(o + 0x1d0) &= 0xfff0;
    *(f32 *)(o + 0x90) = g_unk00850fa4;
    *(f32 *)(o + 0x9c) = g_unk00850fa4;
    *(u8 *)(o + 0x190) = 1;
    *(f32 *)(o + 0x98) = g_unk00850fa4;
    *(u32 *)(o + 0x18) = 0x1a007;
    *(f32 *)(o + 0x94) = g_unk00850fa4;
    *(u32 *)(o + 0x88) = 0;
    *(u32 *)(o + 0x8c) = 0;
    *(f32 *)(o + 0xa0) = g_unk008514cc;
    *(u16 *)(o + 0xa8) = 0;
    *(u32 *)(o + 0xa4) = 0;
    *(f32 *)(o + 0x34) = 1.0f;
    *(u32 *)(o + 0xac) = 0;
    *(f32 *)(o + 0x38) = 1.0f;
    *(u32 *)(o + 0xb0) = 0;
    *(f32 *)(o + 0x3c) = 1.0f;
    *(f32 *)(o + 0x40) = 1.0f;
    *(f32 *)(o + 0x58) = g_unk008570a4;
    *(f32 *)(o + 0x5c) = g_unk008570a4;
    *(f32 *)(o + 0x60) = g_unk008570a4;
    *(f32 *)(o + 0x64) = g_unk0085caec;
    *(f32 *)(o + 0x68) = g_unk008570a4;
    *(f32 *)(o + 0x6c) = g_unk00851400;
    *(f32 *)(o + 0x70) = g_unk008510a4;
    *(f32 *)(o + 0x74) = g_unk008510f4;
    *(f32 *)(o + 0x78) = g_unk008510a4;
    *(f32 *)(o + 0x7c) = 1.0f;
    *(f32 *)(o + 0xb4) = 1.0f;
    *(f32 *)(o + 0x1a0) = 1.0f;
    *(f32 *)(o + 0x1a4) = g_unk0095fd38.x;
    *(f32 *)(o + 0x1a8) = g_unk0095fd38.y;
    *(f32 *)(o + 0x1ac) = g_unk0095fd38.z;
    *(f32 *)(o + 0x18c) = g_unk00851120;
    *(f32 *)(o + 0x188) = g_unk00851120;
    *(u32 *)(o + 0xbc) = 0;
    *(u32 *)(o + 0xc0) = 0;
    *(u32 *)(o + 0xc4) = 0;
    Unk006661b0(world, (nuhspecial_s *)(o + 0xbc), (char *)0x85d3a4);
    *(f32 *)(o + 0xc8) = g_unk008515b0;
  }
}

// FUNCTION: LEGOBATMAN 0x004f4280
i32 FUN_004f4280(char *obj) {
  if (g_unk009cceb4 != 0 && Cheat_IsOn(&g_unk00937280) == 0) {
    char *pad = *(char **)(obj + 0x112c);
    if (*(f32 *)(pad + 0x28) > 0.0f)
      *(u16 *)(obj + 0x5a) = GamePad_InputAngle(obj, pad);
  }
  *(u16 *)(obj + 0x58) =
      TurnRot(*(u16 *)(obj + 0x58), *(u16 *)(obj + 0x5a), 0x8000, 0);
  *(u16 *)(obj + 0x246) =
      SeekRot(*(u16 *)(obj + 0x246), *(u16 *)(obj + 0x58), 10.0f);
  *(u16 *)(obj + 0x5a) = *(u16 *)(obj + 0x58);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004f4330
void Unk_004f4330(void) {}
