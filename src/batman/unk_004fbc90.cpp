// batman/unk_004fbc90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004fc0e0
static void NuMtxSetRotationYInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004fc060
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004fc1a0
static void NuMtxRotateYInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x004fbc90
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004fbcb0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x004fbd00
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004fbd40
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x004fbf00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004fbfc0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004fc010
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004fc030
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004fbc90(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_004fbc90(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_004fbc90(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004fbd40(f32 a) { return NuASin(a); }

#include "../nu2api/numath/nuvec.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct TORPEDOPACKET { // size 0x88
  u8 count;                    // 0x00
  u8 flags;                    // 0x01
  u8 ricochet_count;           // 0x02
  u8 pickup_state;             // 0x03
  u8 target_type;              // 0x04
  u8 unknown_05[3];            // 0x05
  f32 pickup_timer;            // 0x08
  f32 ricochet_time;           // 0x0c
  f32 steal_timer;             // 0x10
  u32 pickup_data[5];          // 0x14
  u32 pickup_flags[5];         // 0x28
  NUVEC pickup_positions[5];   // 0x3c
  NUVEC ricochet_position;     // 0x78

  union { // size 0x4 by target_type (TORPEDO_TARGET_*)
    void *target;
    struct GIZMOBLOWUP *target_blowup;
    struct GIZTURRET_s *target_turret;
    struct gizobstacle_s *target_obstacle;
  }; // 0x84
} TORPEDOPACKET;

static TORPEDOPACKET TorpedoPackets[16] = {0};

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc2a0
extern "C" void InitTorpedoPackets(void) {
  memset(TorpedoPackets, 0, sizeof(TorpedoPackets));
}

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc2c0
TORPEDOPACKET *GetTorpedoPacket(void) {
  i32 index;
  for (index = 0; index < 16; ++index) {
    if ((TorpedoPackets[index].flags & 1) == 0) {
      TorpedoPackets[index].flags |= 1;
      return &TorpedoPackets[index];
    }
  }
  return NULL;
}

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc310
void FreeTorpedoPacket(TORPEDOPACKET **packet) {
  i32 index;
  if (packet == NULL || *packet == NULL) {
    return;
  }
  for (index = 0; index < 16; ++index) {
    if (*packet == &TorpedoPackets[index] &&
        (TorpedoPackets[index].flags & 1) != 0) {
      memset(&TorpedoPackets[index], 0, sizeof(TorpedoPackets[index]));
      *packet = NULL;
      return;
    }
  }
}

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                NUVEC *position, NUVEC *direction, f32 unused, i32 player_index,
                f32 speed, f32 lifetime, struct gameobject_s *owner,
                i32 random_types, i32 panel);

extern NUVEC v010;

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc3a0
void DropTorpedoPickups(TORPEDOPACKET *packet, i32 count) {
  i32 index;
  if (packet == NULL || count == 0) {
    return;
  }
  if (count > packet->count) {
    count = packet->count;
  } else if (count < 0) {
    return;
  }
  for (index = 1; index <= count; ++index) {
    AddPickups(0, 0, 1, 0, &packet->pickup_positions[packet->count - index],
               &v010, 5.0f, -1, 1.0f, 2000000.0f, NULL, 1, 0);
  }
  packet->count = (u8)(packet->count - count);
}
