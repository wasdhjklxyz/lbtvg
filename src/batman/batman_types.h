#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct AIAREA_s;
struct KNOWNJOYPADMAPPINGS;

struct AIAreaOwner_s {
  u8 pad0[0x244];
  AIAREA_s *areas; // 0x244
};

typedef struct CHARCONTEXTINFO_s {
  u8 pad0[8];
  unsigned __int64 flags; // 0x08, 0x10: the context owns the animation
} CHARCONTEXTINFO;

class InputRemapClass {
public:
  u8 pad_0x0[0x1];
  i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6,
                       int a7, char *brackets);
  void FUN_00522d00();
  i32 FUN_00523c30(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2,
                   u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
  void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
  void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

struct MoveUnk4cc9f0Obj {
  void Update();
};

typedef struct STATUSCOLLECT_s {
  u16 completion_points; // 0x00
  u8 gold_bricks;        // 0x02
  u8 flags;              // 0x03, 1: 100%, 2: all gold bricks
} STATUSCOLLECT_s;

struct Unk00acad34 {
  u8 pad0[0x84];
  i16 id_weirdo1; // 0x84
  i16 id_weirdo2; // 0x86
};

typedef float f32;

extern CHEAT_s g_unk00937260;
extern char g_unk00851578[];
extern char g_unk009cabdc[];
extern char g_unk009d1340[];
extern f32 g_unk00851120;
extern f32 g_unk00a96078;
extern i32 Text_Language;
extern i32 g_unk0094d3a4;
extern i32 g_unk0094d3a8;
extern i32 g_unk0094d3ac;
extern i32 g_unk00960578;
extern i32 g_unk009c5a04;
extern i32 g_unk009ca868;
extern i32 saveload_autosave;
extern int g_unk009d5900;
extern void *g_unk009d58fc;
