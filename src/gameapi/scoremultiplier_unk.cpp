// gameapi/scoremultiplier_unk.cpp: ScoreMultiplier_* (Mac); file name
// unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"

struct SCOREMULTIPLIER_s {
  u8 pad00[0xa];
  u8 level; // 0x0a
  u8 pad0b;
  f32 timer; // 0x0c
};

// STUB: LEGOBATMAN 0x00635b10
// one register: orig reloads the multiplier into edx for the final timer
// store, ours into eax.
void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount,
                                         i32 max, f32 time) {
  if (object != 0 && object->score_multiplier != 0) {
    if (object->score_multiplier->level <= max) {
      if (object->score_multiplier->level + amount < max) {
        object->score_multiplier->level += amount;
        object->score_multiplier->timer = time;
        return;
      }
      object->score_multiplier->level = max;
    }
    object->score_multiplier->timer = time;
  }
}

extern const f32 g_unk00851af4;
extern const f32 g_unk0086e040;

struct ADDGAMEMSG {
  char *text;
  nuvec_s *position;
  nuvec_s *target_position;
  f32 scale;
  f32 target_scale;
  u8 red;
  u8 green;
  u8 blue;
  u8 pad17;
  u32 flags;
  f32 duration;
  u32 pad20[(0x50 - 0x20) / 4];
};
extern ADDGAMEMSG AddGameMsg_Default;
void *AddGameMsg(ADDGAMEMSG *message);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" int NuSPrintf(char *buf, char *fmt, ...);

// FUNCTION: LEGOBATMAN 0x00635b70
void ScoreMultiplier_DrawGameMessage(GameObject_s *object,
                                     GameObject_s *other) {
  char text[8];
  nuvec_s dir;
  ADDGAMEMSG msg;

  if (object != 0 && object->score_multiplier != 0 &&
      object->score_multiplier->level > 1) {
    NuSPrintf(text, "x%i", object->score_multiplier->level);
    msg = AddGameMsg_Default;
    msg.scale = g_unk008510f4;
    msg.position = &other->v80;
    msg.text = text;
    NuVecSub(&dir, &other->v80, &object->v80);
    NuVecNorm(&dir, &dir);
    NuVecScale(&dir, &dir, g_unk00851af4);
    NuVecAdd(&dir, &dir, msg.position);
    msg.target_position = &dir;
    msg.flags = 0x8017;
    msg.duration = g_unk0086e040;
    AddGameMsg(&msg);
  }
}
