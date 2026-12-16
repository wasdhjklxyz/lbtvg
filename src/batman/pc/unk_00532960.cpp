// batman/pc/unk_00532960.cpp: TU of unknown name, the game-side OpenAutomate
// glue (OpenAutomate::SetOptions 0x532ee0 is in it), found by its
// header-static copy. The oa* SDK client after it (openautomate_unk.cpp) is a
// separate TU: it passes an argument in ebx, impossible with common.h.

#include "../../nu2api/numath/nuinline_unk.h"

extern u8 PCDeviceStateCacheEnabled;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOBATMAN 0x00531660
extern "C" void PCDeviceToggleStateCache(void) {
  PCDeviceStateCacheEnabled = PCDeviceStateCacheEnabled == 0;
}

struct PC_DEVICE_STATE_CACHE {
  PC_DEVICE_STATE_CACHE();
  void Invalidate();
};
// FUNCTION: LEGOBATMAN 0x005318b0
PC_DEVICE_STATE_CACHE::PC_DEVICE_STATE_CACHE() { Invalidate(); }

// STUB: LEGOBATMAN 0x005318c0
// does not compile yet: C2411: 'word0' : illegal struct/union member in 'second
// operand'
#if 0
#endif

extern i32 g_unk0094e494;

struct Unk00531ff0VersionInfo {
  u32 size;
  u32 major;
  char rest[0x8c];
};
typedef i32(__stdcall *Unk00531ff0GetVersionFn)(Unk00531ff0VersionInfo *);
extern Unk00531ff0GetVersionFn g_unk_02a1791c;

// FUNCTION: LEGOBATMAN 0x00531ff0
i32 FUN_00531ff0(void) {
  Unk00531ff0VersionInfo info;
  i32 result = 0;
  info.size = 0x94;
  if (g_unk_02a1791c(&info)) {
    result = info.major >= 6;
  }
  return result;
}

i32 FUN_00532160(u32 *out);
i32 FUN_00532210(u32 *out);

extern "C" void *memset(void *, int, unsigned int);
typedef void *(__stdcall *Unk532160CreateDCFn)(const char *, void *, void *,
                                               void *);
typedef i32(__stdcall *Unk532160ExtEscapeFn)(void *, i32, i32, void *, i32,
                                             void *);
typedef i32(__stdcall *Unk532160DeleteDCFn)(void *);
extern Unk532160CreateDCFn g_unk_02a17818;
extern Unk532160ExtEscapeFn g_unk_02a17814;
extern Unk532160DeleteDCFn g_unk_02a1781c;

struct Unk532160Buf {
  u32 in[0x14];
  u32 out[0x50];
};

// STUB: LEGOBATMAN 0x00532160
i32 FUN_00532160(u32 *out) {
  Unk532160Buf b;
  i32 zero = 0;
  b.in[0] = 0x10;
  b.in[1] = 0x400134;
  b.in[2] = zero;
  b.in[3] = zero;
  b.in[4] = 0x40;
  b.in[5] = 1;
  memset(b.out, zero, 0x140);
  void *dc =
      g_unk_02a17818("DISPLAY", (void *)zero, (void *)zero, (void *)zero);
  i32 r = g_unk_02a17814(dc, 0x7306, 0x50, b.in, 0x140, b.out);
  g_unk_02a1781c(dc);
  if (r == zero) {
    u32 v = b.out[1];
    *out = v;
    return 1;
  }
  return r - r;
}

// FUNCTION: LEGOBATMAN 0x00532460
u32 FUN_00532460(void) {
  u32 v;
  i32 ok;
  if (FUN_00531ff0() == 1) {
    ok = FUN_00532210(&v);
  } else {
    ok = FUN_00532160(&v);
  }
  if (!ok || v == 0)
    v = 1;
  return v;
}

// FUNCTION: LEGOBATMAN 0x00532494
i32 GetUnk0094e494() { return g_unk0094e494; }

// FUNCTION: LEGOBATMAN 0x00532840
int Unk00532840(void) { return -3; }

// FUNCTION: LEGOBATMAN 0x00532960
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copy above alive until its real callers are
// matched.
void Unk_InlineUser_00532960(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk_005329c0 {
  i32 FUN_005329c0();
  char pad[0x475];
  u8 a;
  u8 b;
};
// FUNCTION: LEGOBATMAN 0x005329c0
i32 Unk_005329c0::FUN_005329c0() {
  if (b && a)
    return 1;
  return 0;
}

struct NUTIME_ {
  u32 low;
  i32 high;
};
extern NUTIME_ g_unk009d6d0c;
void NuTimeGet(NUTIME_ *t);
void NuTimeSub(NUTIME_ *t, NUTIME_ *a, NUTIME_ *b);
f32 NuTimeSeconds(NUTIME_ *t);
extern "C" void oaDisplayFrame(double t);
// FUNCTION: LEGOBATMAN 0x00533400
void FUN_00533400() {
  NUTIME_ now;
  NUTIME_ diff;
  NuTimeGet(&now);
  NuTimeSub(&diff, &now, &g_unk009d6d0c);
  oaDisplayFrame(NuTimeSeconds(&diff));
}
