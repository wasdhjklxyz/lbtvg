// batman/unk_004db8b0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004db8b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004db8b0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <string.h>

extern i32 LevelHackDataSize;

extern f32 LevelHackSendTimer;

extern void *LevelHackData;

extern void *OldLevelHackData;

// FUNCTION: LEGOBATMAN 0x004db8e0
void Unk_004db8e0(void) {}

// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOBATMAN 0x004db8f0
void *SetLevelHack(i32 size) {
  memset(OldLevelHackData, 0, 0x80);
  memset(LevelHackData, 0, 0x80);
  LevelHackSendTimer = 0.0f;
  LevelHackDataSize = size;
  return OldLevelHackData;
}

extern i32 g_unk0096053c;

struct NetCharView {
  char pad0[0x9d0];
  i16 v9d0;
  char pad1[0x9db - 0x9d2];
  char v9db;
};

// FUNCTION: LEGOBATMAN 0x004db940
i32 NetCharMatches(NetCharView *p, i32 v) {
  if (g_unk0096053c != -1 && p && p->v9db == g_unk0096053c && p->v9d0 == v) {
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOBATMAN 0x004db9c0
extern "C" i32 NetPlay_Pack16x2(i16 high, u16 low) {
  return (high << 16) | low;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOBATMAN 0x004db9e0
extern "C" i32 NetPlay_Pack8x4(i8 a, u8 b, u8 c, u8 d) {
  return (((((a << 8) | b) << 8) | c) << 8) | d;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOBATMAN 0x004dba10
extern "C" void NetPlay_Unpack16x2(u32 value, u16 *high, u16 *low) {
  *high = (value >> 16);
  *low = value;
}

// FUNCTION: LEGOBATMAN 0x004dba30
extern "C" void NetPlay_Unpack8x4(i32 value, u8 *a, u8 *b, u8 *c, u8 *d) {
  *a = ((u32)value >> 26) & 0x3f;
  *b = value >> 16;
  *c = value >> 8;
  *d = value;
}

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
class NETMESSAGE {
public:
  class MessageData { // size 0x4b4
  public:
    u8 bytes[0x4b0]; // 0x000
    u32 references;  // 0x4b0

    MessageData();
  };
};

class ThisReturner {
public:
  ThisReturner *GetSelf();
};

// FUNCTION: LEGOBATMAN 0x004dba70
ThisReturner *ThisReturner::GetSelf() { return this; }

// from saga-pc gamelib/util/gamelib_util_types.h
// FUNCTION: LEGOBATMAN 0x004dba90
NETMESSAGE::MessageData::MessageData() { references = 0; }

// FUNCTION: LEGOBATMAN 0x004dbaa0
void Unk_004dbaa0(void) {}
