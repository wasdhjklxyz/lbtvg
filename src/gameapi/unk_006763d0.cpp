// gameapi/unk_006763d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x006763d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006763d0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's Puzzle file (Puzzle_PreLoad ..
// Puzzle_Draw; Puzzle_RegisterGizmo at 0x678a70); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#pragma intrinsic(memcpy)

typedef struct PUZZLE_s {
  char name[0x10]; // 0x00
  nuvec_s pos;     // 0x10
  u8 pad1c[0x34 - 0x1c];
  nuvec_s v34; // 0x34
  nuvec_s v40; // 0x40
  f32 f4c;     // 0x4c
  u8 pad50[0x54 - 0x50];
  u16 active : 1;  // 0x54
  u16 visible : 1; // 0x54 bit 1
  u16 solved : 1;  // 0x54 bit 2
  u16 b3 : 3;      // 0x54 bits 3-5
  u16 b6 : 4;      // 0x54 bits 6-9
  u8 pad56[0x5a - 0x56];
  u16 s5a; // 0x5a
  u16 s5c; // 0x5c, angle
  u8 pad5e[0x94 - 0x5e];
} PUZZLE;

typedef struct PUZZLESYS_s {
  PUZZLE *puzzles; // 0x00
  i32 count;       // 0x04
  u8 pad8[0x74 - 8];
} PUZZLESYS;

typedef struct PUZZLEPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
} PUZZLEPROGRESS;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// GLOBAL: LEGOBATMAN 0x00968a80
static char *Puzzle_OutputName[1] = {"Solved"};

// FUNCTION: LEGOBATMAN 0x006781b0
void *Puzzle_AllocateProgress(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(PUZZLEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x006781d0
void Puzzle_ClearProgress(void *world, void *progress_ptr) {
  PUZZLEPROGRESS *progress = (PUZZLEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x006781f0
void Puzzle_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  PUZZLEPROGRESS *progress = (PUZZLEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Puzzle_ClearProgress(NULL, progress);
  if (world == NULL)
    return;
  PUZZLE *puzzle = world->puzzle_sys->puzzles;
  if (puzzle != NULL) {
    for (i32 i = 0; i < world->puzzle_sys->count; i++, puzzle++) {
      if (i >= 4)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!puzzle->visible)
        progress->visible[word] &= ~bit;
      if (!puzzle->active)
        progress->active[word] &= ~bit;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern nuvec_s ShadNorm;
extern f32 g_unk009ca98c;
extern const f64 g_unk00851338;
extern const f64 g_unk00851370;
extern f32 g_unk00968a78;
extern u8 g_unk00ad2a70;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(struct GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);

struct PuzzleView {
  u8 pad0[0x34];
  nuvec_s v34;
  u8 pad40[0x50 - 0x40];
  f32 f50;
  u8 pad54[0x56 - 0x54];
  u16 s56;
  u8 pad58[0x5e - 0x58];
  u16 s5e;
  u16 s60;
  u8 b62[9];
  u8 pad6b[0x86 - 0x6b];
  u8 b86[4];
  u8 pad8a;
  u8 b8b;
  u8 b8c;
  u8 b8d;
  u8 pad8e[2];
  u8 b90;
};

// STUB: LEGOBATMAN 0x00678280
void Puzzle_InitShadow(PUZZLE *puzzle) {
  PuzzleView *v = (PuzzleView *)puzzle;
  char order[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, -1};
  char n = 9;
  NewTerrPlatformsOff();
  f32 h = GameShadow(0, &v->v34, g_unk009ca98c, -1);
  v->v34.y = h;
  if (h != g_unk00851338) {
    v->v34.y = h + g_unk00851370;
    FindAnglesZX(&ShadNorm, &v->s5e, &v->s60);
  }
  *(u16 *)((u8 *)puzzle + 0x54) &= 0x3fdb;
  switch ((*(u16 *)((u8 *)puzzle + 0x54) >> 6) & 0xf) {
  case 1:
    v->f50 = g_unk00968a78;
    *(u16 *)((u8 *)puzzle + 0x54) =
        (*(u16 *)((u8 *)puzzle + 0x54) & 0xd3ff) | 0x1000;
    v->b8c = 1;
    v->b8d = 1;
    v->b8b = 0xff;
    g_unk00ad2a70 = 0;
    for (i32 i = 0; i < 9; i++)
      v->b62[i] = i;
    *(u16 *)((u8 *)puzzle + 0x54) |= 0x20;
    v->b8c = 1;
    v->b8d = 1;
    v->b90 = 0;
    *(i32 *)&v->b86[0] = -1;
    for (i32 i = 0; i < 4; i++) {
      i32 k = (char)(qrand() % (0xffff / n + 1));
      v->b86[i] = order[k];
      if (k < n)
        memcpy(&order[k], &order[k + 1], n - k);
      n--;
    }
    v->s56 = 0;
  }
}

// STUB: LEGOBATMAN 0x006784c0
// The b6 |= insert keeps the char in dx (orig ax); all else matches.
i32 Puzzles_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  nuvec_s offset = v000;
  PUZZLE *puzzle;
  i32 version;
  i32 count;
  i32 i;

  if (world->puzzle_sys == NULL || world->puzzle_sys->puzzles == NULL ||
      world->puzzle_sys->count != 0)
    return 0;
  version = EdFileReadInt();
  count = EdFileReadInt();
  world->puzzle_sys->count = 0;
  puzzle = world->puzzle_sys->puzzles;
  for (i = 0; i < count; i++, puzzle++) {
    EdFileRead(puzzle->name, EdFileReadChar());
    EdFileReadNuVec(&puzzle->pos);
    puzzle->f4c = EdFileReadFloat();
    puzzle->b6 |= (u8)EdFileReadChar();
    puzzle->s5a = EdFileReadUnsignedShort();
    puzzle->s5c = EdFileReadUnsignedShort();
    if (version >= 3)
      EdFileReadNuVec(&puzzle->v40);
    else
      puzzle->v40 = puzzle->pos;
    if (version >= 4) {
      EdFileReadNuVec(&puzzle->v34);
    } else {
      offset = v000;
      offset.z = 0.35f;
      NuVecRotateY(&offset, &offset, puzzle->s5c + 0x8000);
      NuVecAdd(&puzzle->v34, &offset, &puzzle->pos);
    }
    world->puzzle_sys->count++;
  }
  for (i = 0; i < world->puzzle_sys->count; i++) {
    puzzle = &world->puzzle_sys->puzzles[i];
    puzzle->active = 1;
    puzzle->visible = 1;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00678740
i32 Puzzle_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  return world != NULL ? world->current_level->max_puzzles : 0;
}

// FUNCTION: LEGOBATMAN 0x00678760
void Puzzle_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                      void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL && world->puzzle_sys != NULL &&
      world->puzzle_sys->puzzles != NULL) {
    for (i32 i = 0; i < world->puzzle_sys->count; i++)
      AddGizmo(gizmo_sys, type_id, NULL, &world->puzzle_sys->puzzles[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x006787c0
char *Puzzle_GetGizmoName(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return (char *)gizmo->object;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006787e0
i32 Puzzle_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL && output_index == 0 &&
      ((PUZZLE *)gizmo->object)->solved)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00678810
char *Puzzle_GetOutputName(GIZMO *gizmo, i32 output_index) {
  if ((u32)output_index <= 0)
    return Puzzle_OutputName[output_index];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00678830
i32 Puzzle_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x00678840
void Puzzle_Activate(GIZMO *gizmo, i32 active) {
  PUZZLE *puzzle = (PUZZLE *)gizmo->object;
  if (active)
    puzzle->active = 1;
  else
    puzzle->active = 0;
}

// FUNCTION: LEGOBATMAN 0x00678860
void Puzzle_SetVisibility(GIZMO *gizmo, i32 visible) {
  ((PUZZLE *)gizmo->object)->visible = visible;
}

// FUNCTION: LEGOBATMAN 0x00678880
i32 Puzzle_GetVisibility(GIZMO *gizmo) {
  if (gizmo != NULL && ((PUZZLE *)gizmo->object)->visible)
    return 1;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00968a64
static char *Puzzle_Prefix = "PZL_";

void Puzzles_Draw(void *world, void *unused, f32 dt);
void Puzzles_Reset(void *world, void *unused, void *progress);
void *Puzzles_ReserveBufferSpace(void *world);
i32 Puzzles_Load(void *world, void *unused);
void Puzzles_X25Unk006763f0(void);
void Puzzles_PostLoadUnk006789c0(void *world, void *unused);

// GLOBAL: LEGOBATMAN 0x00968a84
i32 puzzle_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x00678a70
ADDGIZMOTYPE *Puzzle_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2a78
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.prefix = Puzzle_Prefix;
  addtype.progress_size = 0;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  addtype.name = "Puzzle";
  addtype.fns.get_max_gizmos_fn = Puzzle_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Puzzle_AddGizmos;
  addtype.fns.draw_fn = Puzzles_Draw;
  addtype.fns.get_gizmo_name_fn = Puzzle_GetGizmoName;
  addtype.fns.get_output_fn = Puzzle_GetOutput;
  addtype.fns.get_output_name_fn = Puzzle_GetOutputName;
  addtype.fns.get_num_outputs_fn = Puzzle_GetNumOutputs;
  addtype.fns.activate_fn = Puzzle_Activate;
  addtype.fns.set_visibility_fn = Puzzle_SetVisibility;
  addtype.fns.get_visibility_fn = Puzzle_GetVisibility;
  addtype.fns.allocate_progress_data_fn = Puzzle_AllocateProgress;
  addtype.fns.clear_progress_fn = Puzzle_ClearProgress;
  addtype.fns.store_progress_fn = Puzzle_StoreProgress;
  addtype.fns.reset_fn = Puzzles_Reset;
  addtype.fns.reserve_buffer_space_fn = Puzzles_ReserveBufferSpace;
  addtype.fns.load_fn = Puzzles_Load;
  addtype.fns.pre_load_fn = (GIZMOPOSTLOADFN)Puzzles_X25Unk006763f0;
  addtype.fns.post_load_fn = Puzzles_PostLoadUnk006789c0;
  puzzle_gizmotype_id = type_id;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x00678b90
void Unk_00678b90(void) {}
