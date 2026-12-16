// gameapi/gamestatus_lsw_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0064c3e0
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x0064c4b0
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0064c200
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0064c240
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0064c2e0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0064c2f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0064c310
static void NuMtxRotateXInline(f32 *m, i32 a);

extern i32 g_unk00ad12b8;
extern i32 g_unk00ad12bc;

// STUB: LEGOBATMAN 0x0064c5a0
void Unk_0064c5a0(char *o) {
  i32 i = *(signed char *)(o + 0xc6);
  if (*(char *)(o + i + 0xfe) != 0) {
    i32 *p = *(i32 **)(o + 0x138);
    g_unk00ad12b8 = i;
    i32 v = p[8];
    g_unk00ad12bc = v;
  }
}

struct Unk0064cdd0Entry {
  char pad0[0xc];
  i32 id;
  char pad1[0x2c - 0x10];
};
extern Unk0064cdd0Entry *g_unk00ad1880;

// STUB: LEGOBATMAN 0x0064cdd0
Unk0064cdd0Entry *Unk_0064cdd0(i32 id) {
  Unk0064cdd0Entry *e = g_unk00ad1880;
  i32 i = 0;
  if (e->id != -1) {
    i32 cur = e->id;
    do {
      if (cur == id) {
        return &e[i];
      }
      i++;
      cur = e[i].id;
    } while (cur != -1);
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0064ce30
// heavy x87 (two rumble channels kept on the FPU stack); not attempted
#if 0
struct STATUSPACKET_s {
    STATUSPACKET_LSW_s *lsw_packet;                               // 0x00
    i32 (*init_callback)(WORLDINFO_s *, STATUSPACKET_s *);        // 0x04
    i32 (*finish_callback)(WORLDINFO_s *, STATUSPACKET_s *, i32); // 0x08
    void (*reset_callback)(STATUSPACKET_s *);                     // 0x0c
    void (*draw_background_callback)(STATUSPACKET_s *);           // 0x10
    AREADATA_s *area;                                             // 0x14
    EPISODEDATA *episode;                                         // 0x18
    u32 *score;                                                   // 0x1c
    struct MISSIONDATA_s *mission;                                // 0x20
    f32 player0_rumble_amount;                                    // 0x24
    f32 player0_rumble_time;                                      // 0x28
    f32 player0_rumble_duration;                                  // 0x2c
    f32 player0_buzz_amount;                                      // 0x30
    u8 player0_rumble_priority;                                   // 0x34
    undefined field_0x35[0x38 - 0x35];
    f32 player1_rumble_amount;   // 0x38
    f32 player1_rumble_time;     // 0x3c
    f32 player1_rumble_duration; // 0x40
    f32 player1_buzz_amount;     // 0x44
    u8 player1_rumble_priority;  // 0x48
    u8 field_0x49[3];
    f32 area_time;          // 0x4c
    f32 collected_score;    // 0x50
    f32 true_hero_target;   // 0x54
    f32 true_hero_percent;  // 0x58
    f32 previous_best_time; // 0x5c
    f32 new_best_time;      // 0x60
    f32 elapsed_time;       // 0x64
    f32 field_0x68;
    u32 previous_best_score; // 0x6c
    u32 new_best_score;      // 0x70
    u32 original_score;      // 0x74
    u32 reward_score;        // 0x78
    u32 time_reward_score;   // 0x7c
    u32 final_reward_score;  // 0x80
    u32 coins_remaining[2];  // 0x84
    u32 coins_collected[2];  // 0x8c
    i32 new_minikits;        // 0x94
    u32 field_0x98;
    u16 player0_model; // 0x9c
    u16 player1_model; // 0x9e
    i16 area_id;       // 0xa0
    i8 episode_id;     // 0xa2
    u8 field_0xa3;
    union {
        u8 player_active[2];
        struct {
            u8 player0_active;
            u8 player1_active;
        };
    };
    u8 challenge_state;   // 0xa6
    u8 mission_state;     // 0xa7
    f32 superstory_time;  // 0xa8
    u32 superstory_score; // 0xac
    union {
        u8 field_0xb0;
        struct {
            u8 : 2;
            u8 true_hero_complete : 1;
            u8 next_area_unlocked : 1;
            u8 new_minikit_complete : 1;
            u8 bonus_winner : 1;
            u8 free_play : 1;
            u8 vehicle_area : 1;
        };
    };
    union {
        u8 mode_flags; // 0xb1
        struct {
            u8 bonus_mode : 1;
            u8 super_bonus_mode : 1;
            u8 super_story_mode : 1;
            u8 saved_and_exited : 1;
            u8 continue_story : 1;
            u8 : 3;
        };
    };
    u8 status_flags;          // 0xb2
    u8 minikit_count;         // 0xb3
    u8 minikit_max;           // 0xb4
    u8 stage_count;           // 0xb5
    i8 current_gold_brick;    // 0xb6
    u8 save_state;            // 0xb7
    u8 prompt_choice;         // 0xb8
    u8 newly_completed;       // 0xb9
    u8 previous_completion;   // 0xba
    u8 previous_gold_bricks;  // 0xbb
    u8 displayed_gold_bricks; // 0xbc
    u8 field_0xbd;
    i8 field_0xbe;
    u8 field_0xbf[7];
    i8 stage_types[0xee - 0xc6]; // 0xc6
    u8 gold_brick_enabled[40];   // 0xee
    i16 next_area;               // 0x116
    i8 chapter;                  // 0x118
    u8 field_0x119[3];
    struct STATUS_STAGE_s *previous_stage_2; // 0x11c
    struct STATUS_STAGE_s *previous_stage;   // 0x120
    struct STATUS_STAGE_s *stage;            // 0x124
    struct STATUS_STAGE_s *next_stage;       // 0x128
    undefined field_0x12c[0x14c - 0x12c];
};

typedef uint8_t u8;
typedef u8 undefined;

STATUSPACKET_s StatusPacket;

// from saga legoapi/menus/screens/gamestatus_lsw.cpp
void NewStatusRumbleBuzz(i32 player, float amount, float buzz, i32 priority) {
    if (!(amount > 0.0f)) {
        if (StatusPacket.player0_active != 0 && (player == 0 || player == -1)) {
            goto player0_buzz;
        }
        if (StatusPacket.player1_active != 0 && (player == 1 || player == -1)) {
            goto player1_buzz;
        }
        return;
    }

    if (StatusPacket.player0_active != 0 && (player == 0 || player == -1)) {
        if (StatusPacket.player0_rumble_time <= 0.0f || amount > StatusPacket.player0_rumble_time /
                                                                     StatusPacket.player0_rumble_duration *
                                                                     StatusPacket.player0_rumble_amount) {
            StatusPacket.player0_rumble_amount = amount;
            StatusPacket.player0_rumble_duration = amount;
            StatusPacket.player0_rumble_time = amount;
        }
    player0_buzz:
        if (buzz > StatusPacket.player0_buzz_amount) {
            StatusPacket.player0_buzz_amount = buzz;
        }
        if (priority > 0) {
            const i32 old_priority = StatusPacket.player0_rumble_priority;
            ++priority;
            if (priority > old_priority) {
                StatusPacket.player0_rumble_priority = static_cast<u8>(priority);
            }
        }
    }

    if (StatusPacket.player1_active != 0 && (player == 1 || player == -1)) {
        if (StatusPacket.player1_rumble_time <= 0.0f || amount > StatusPacket.player1_rumble_time /
                                                                     StatusPacket.player1_rumble_duration *
                                                                     StatusPacket.player1_rumble_amount) {
            StatusPacket.player1_rumble_amount = amount;
            StatusPacket.player1_rumble_duration = amount;
            StatusPacket.player1_rumble_time = amount;
        }
    player1_buzz:
        if (buzz > StatusPacket.player1_buzz_amount) {
            StatusPacket.player1_buzz_amount = buzz;
        }
        if (priority > 0) {
            const i32 old_priority = StatusPacket.player1_rumble_priority;
            ++priority;
            if (priority > old_priority) {
                StatusPacket.player1_rumble_priority = static_cast<u8>(priority);
            }
        }
    }
}
#endif

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gamestatus_lsw_unk(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_gamestatus_lsw_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_0064c310(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

void AddToGoldBricks();
extern i32 g_unk00ad12a8;

struct RumbleSlot64cf80 {
  f32 f0;
  f32 f1;
  f32 f2;
  f32 f3;
  u8 b;
  u8 pad[3];
};
struct PadSlot64cf80 {
  void *pad;
  char pad4[0x5c];
};
struct RUMBLE_PACKET_RESOURCE;
extern RumbleSlot64cf80 g_unk00ad18d8[];
extern u8 g_unk00ad1958[];
extern PadSlot64cf80 g_unk00a96388[];
extern char *Game_OptionsSave;
extern double g_unk00850fd8;
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);
i32 FUN_0073c990(f32 v);
void NuPadSetMotors(void *pad, i32 a, i32 b);

// STUB: LEGOBATMAN 0x0064cf80
void Unk_UpdateAllRumble() {
  i32 i;
  for (i = 0; i < 2; i++) {
    RumbleSlot64cf80 *r = &g_unk00ad18d8[i];
    UpdateRumble((RUMBLE_PACKET_RESOURCE *)r);
    if (Game_OptionsSave[i] && g_unk00ad1958[i]) {
      i32 v = 0;
      if (r->f1 > 0.0f)
        v = FUN_0073c990(r->f1 * r->f0 * 255.0 / r->f2);
      if (0.0f != r->f3 && r->b <= 0)
        NuPadSetMotors(g_unk00a96388[i].pad, 0, v);
      else
        NuPadSetMotors(g_unk00a96388[i].pad, 1, v);
    } else {
      NuPadSetMotors(g_unk00a96388[i].pad, 0, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0064d1c0
i32 Unk_AddBrickEntry(char *obj, i16 val) {
  i32 n = g_unk00ad12a8;
  if (n < 16) {
    *(i16 *)(obj + n * 2 + 0x140) = val;
    g_unk00ad12a8 = n + 1;
  }
  AddToGoldBricks();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0064d1f0
void Unk_PushPair(char *obj, u8 a, u8 b) {
  *(u8 *)(obj + *(u8 *)(obj + 0xc5) + 0xd6) = a;
  *(u8 *)(obj + *(u8 *)(obj + 0xc5) + 0xfe) = b;
  *(u8 *)(obj + 0xc5) += 1;
}

extern const f32 g_unk008510a4;
extern const f32 g_unk00966b48, g_unk00966b4c;
extern int g_unk00ad1274;
extern f32 g_unk00ad1278, g_unk00ad1280;

struct Unk0064d220Obj {
  int f0, f4, f8;
  void (*cb)(Unk0064d220Obj *);
  int f10, f14, f18, f1c;
  char pad20[0x74 - 0x20];
  f32 f74;
  char pad78[0x160 - 0x78];
};
extern "C" void *memset(void *, int, unsigned int);

// STUB: LEGOBATMAN 0x0064d220
void Unk_ResetObj(Unk0064d220Obj *o) {
  int f0 = o->f0, f4 = o->f4, f8 = o->f8;
  f32 f74 = o->f74;
  int f10 = o->f10, f14 = o->f14, f18 = o->f18, f1c = o->f1c;
  void (*cb)(Unk0064d220Obj *) = o->cb;
  if (cb != 0)
    cb(o);
  memset(o, 0, 0x160);
  o->f74 = f74;
  o->f8 = f8;
  o->f10 = f10;
  o->cb = cb;
  o->f0 = f0;
  o->f4 = f4;
  o->f14 = f14;
  o->f18 = f18;
  o->f1c = f1c;
}

struct V4_64e720 {
  f32 x, y, z, w;
};
struct Obj64e720 {
  char pad0[0xac];
  i16 anim[2];
  u8 flags[2];
};
extern f32 g_unk00943810;
extern f32 g_unk00943814;
extern i32 g_unk00967724;
extern i32 g_unk00967728;
extern const f32 g_unk008510d4;
void FUN_0061f8f0(i32 a, i32 b, V4_64e720 v, i32 c, f32 d, f32 e, i32 f, i32 g);

// STUB: LEGOBATMAN 0x0064e720
void FUN_0064e720(Obj64e720 *o, f32 a, f32 b) {
  for (i32 i = 0; i < 2; i++) {
    f32 x;
    i32 c;
    if (i == 0) {
      x = -g_unk00943814;
      c = g_unk00967724;
    } else {
      x = g_unk00943814;
      c = g_unk00967728;
    }
    f32 k;
    if (o->flags[i] != 0) {
      k = 1.0f;
    } else {
      k = g_unk008510d4;
    }
    V4_64e720 v;
    v.x = x;
    v.y = a;
    v.z = 0.0f;
    v.w = g_unk00943810;
    FUN_0061f8f0(o->anim[i], 0, v, c, k * b, k * b, 1, 0);
  }
}

// STUB: LEGOBATMAN 0x0064e810
int FUN_0064e810(int unused, f32 *p) {
  if (p[9] > p[10]) {
    p[9] = 0.0f;
    g_unk00ad1274 += 1;
    g_unk00ad1278 = g_unk008510a4;
    g_unk00ad1280 = 1.0f;
    return 1;
  }
  f32 l = p[10] - g_unk00966b48;
  if (!(l - g_unk00966b4c > p[9]) && p[9] <= l) {
    g_unk00ad1280 = (p[10] - p[9] - g_unk00966b48) / l;
  }
  return 0;
}

struct Unk0064f380Entry {
  char pad0[8];
  u8 flags;
};
extern i16 g_unk00aca274[];
extern i16 g_unk00ad1260[];
extern u8 *Game_CharacterSave;
extern Unk0064f380Entry *g_unk00ad0bd8;
extern u16 g_unk00ad0bde;
extern u32 g_unk00ab08d0;
i32 Unk_00401b68(void *a);
i32 Collection_FindIndex(i32 id, void *list, i32 count);
void AddToCompletionPoints(u32 points);

// FUNCTION: LEGOBATMAN 0x0064f380
int FUN_0064f380(u8 *p) {
  int n = 0;
  if (g_unk00aca274[0] != -1) {
    i16 *src = g_unk00aca274;
    for (; *src != -1; src++) {
      if (n >= 7)
        break;
      i32 id = *src;
      int k = 0;
      if (n > 0) {
        for (; k < n; k++) {
          if (g_unk00ad1260[k] == id)
            break;
        }
      }
      if (k == n) {
        if (Game_CharacterSave == 0 || (Game_CharacterSave[id] & 1) == 0 ||
            Unk_00401b68(p) != 0) {
          i32 idx = Collection_FindIndex(id, g_unk00ad0bd8, g_unk00ad0bde);
          if (idx != -1) {
            u8 *fl = (u8 *)g_unk00ad0bd8 + idx * 28 + 8;
            if ((*fl & 2) == 0) {
              g_unk00ad1260[n++] = (i16)id;
              if (*fl & 4)
                AddToCompletionPoints(g_unk00ab08d0);
            }
          }
        }
      }
    }
  }
  g_unk00ad1260[n] = -1;
  if (n != 0) {
    p[p[0xc5] + 0xd6] = 0x23;
    p[p[0xc5] + 0xfe] = 0;
    p[0xc5] += 1;
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x006506b0
void Unk_006506b0(void) {}

extern u32 g_unk00ad18a8, g_unk00ad18ac, g_unk00ad18b0, g_unk00ad18b4;
extern u32 g_unk00ad18b8, g_unk00ad18bc, g_unk00ad18c0, g_unk00ad18c4;
extern f32 g_unk00ad191c;

// FUNCTION: LEGOBATMAN 0x006506c0
void FUN_006506c0(Unk0064cdd0Entry *entry, u32 *src) {
  g_unk00ad1880 = entry;
  g_unk00ad18a8 = src[0];
  g_unk00ad18ac = src[1];
  g_unk00ad18b0 = src[2];
  g_unk00ad18b4 = src[3];
  g_unk00ad18b8 = src[4];
  g_unk00ad18bc = src[5];
  g_unk00ad18c0 = src[6];
  g_unk00ad18c4 = src[7];
  g_unk00ad191c = ((f32 *)src)[8];
}

// FUNCTION: LEGOBATMAN 0x006511f0
void Unk_006511f0(void) {}
