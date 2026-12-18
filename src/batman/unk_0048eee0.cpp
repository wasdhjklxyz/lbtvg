// batman/unk_0048eee0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0048eee0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0048efa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0048eee0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's GizPanel file (GizPanel_Load ..
// GizPanel_MoveCode); callbacks named by their GizPanel_RegisterGizmo slot.

#include "../nu2api/numath/nuvec.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZPANEL_s {
  u8 pad0[0x40];
  char name[0x10];  // 0x40
  nuvec_s position; // 0x50
  u16 y_rotation;   // 0x5c
  u8 pad5e[0x61 - 0x5e];
  u8 model_variant;       // 0x61
  u8 b62_0 : 1;           // 0x62
  u8 output : 1;          // 0x62 bit 1
  u8 b62_2 : 1;           // 0x62 bit 2
  u8 b62_3 : 1;           // 0x62 bit 3
  u8 b62_4 : 1;           // 0x62 bit 4
  u8 hide_base : 1;       // 0x62 bit 5
  u8 hide_target : 1;     // 0x62 bit 6
  u8 baddie : 1;          // 0x62 bit 7
  u8 alt_model : 1;       // 0x63
  u8 no_shadow_reset : 1; // 0x63 bit 1
  u8 legacy : 1;          // 0x63 bit 2
  u8 pad64[0x70 - 0x64];
  nuvec_s target_offset; // 0x70
  u16 arm_pitch;         // 0x7c
  u16 arm_roll;          // 0x7e
  u8 pad80[0x86 - 0x80];
  i16 platform_id;     // 0x86
  f32 activation_time; // 0x88
  f32 target_scale;    // 0x8c
  f32 anim_time;       // 0x90
} GIZPANEL;

typedef struct GIZPANELSYS_s {
  i32 count;        // 0x00
  GIZPANEL *panels; // 0x04
} GIZPANELSYS;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);

extern "C" void DeletePlatinst(i32 id);
extern "C" i16 NewPlatPickupInst(void *m, i32 type);
extern "C" void PlatInstRotate(i32 id, i32 rotate);

// FUNCTION: LEGOBATMAN 0x0048efd0
static void GizPanel_CreateTerrain(GIZPANEL *panel) {
  if (panel == NULL)
    return;
  if (panel->platform_id != -1)
    DeletePlatinst(panel->platform_id);
  if (panel->model_variant == 0)
    panel->platform_id = NewPlatPickupInst(panel, 7);
  PlatInstRotate(panel->platform_id, 1);
}

i32 EdFileReadInt();
u16 EdFileReadUnsignedShort();
f32 EdFileReadFloat();
char EdFileReadChar();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);

struct Unk0048f030World {
  char pad0[0x51e4];
  GIZPANELSYS *panels;
};

// FUNCTION: LEGOBATMAN 0x0048f030
void FUN_0048f030(Unk0048f030World *w) {
  if (w->panels != 0) {
    for (i32 i = 0; i < w->panels->count; i++) {
      w->panels->panels[i].platform_id = -1;
      GIZPANEL *p = &w->panels->panels[i];
      if (p != 0) {
        if (p->platform_id != -1)
          DeletePlatinst(p->platform_id);
        if (p->model_variant == 0)
          p->platform_id = NewPlatPickupInst(p, 7);
        PlatInstRotate(p->platform_id, 1);
      }
    }
  }
}

// STUB: LEGOBATMAN 0x0048f120
// body matches; the original re-reads gizpanel_sys after the null check and
// shrink-wraps the esi push (nested, split and ternary forms tried).
i32 GizPanels_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZPANELSYS *sys;
  if (world == NULL || world->gizpanel_sys == NULL)
    return 0;
  sys = world->gizpanel_sys;
  if (sys->count != 0)
    return 0;
  i32 version = EdFileReadInt();
  sys->count = EdFileReadInt();
  for (i32 i = 0; i < sys->count; i++) {
    EdFileRead(sys->panels[i].name, EdFileReadInt());
    EdFileReadNuVec(&sys->panels[i].position);
    sys->panels[i].y_rotation = EdFileReadUnsignedShort();
    sys->panels[i].model_variant = EdFileReadChar();
    if (version >= 3)
      sys->panels[i].hide_base = EdFileReadChar();
    if (version >= 4) {
      EdFileReadNuVec(&sys->panels[i].target_offset);
      sys->panels[i].target_scale = EdFileReadFloat();
    } else {
      sys->panels[i].target_offset.x = sys->panels[i].target_offset.y = 0.0f;
      sys->panels[i].target_offset.z = -0.4f;
      sys->panels[i].target_scale = 1.0f;
    }
    if (version >= 5)
      sys->panels[i].hide_target = EdFileReadChar();
    if (version >= 6) {
      sys->panels[i].baddie = EdFileReadChar();
      sys->panels[i].alt_model = EdFileReadChar();
    }
    if (version >= 7)
      sys->panels[i].no_shadow_reset = EdFileReadChar();
    if (version >= 8)
      sys->panels[i].legacy = EdFileReadChar() != 0;
    else
      sys->panels[i].legacy = 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0048f340
void *GizPanels_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->gizpanel_sys = NULL;
  if (world->current_level->max_gizpanels > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->gizpanel_sys = (GIZPANELSYS *)world->buf104.void_ptr;
    world->buf104.addr += sizeof(GIZPANELSYS);
    memset(world->gizpanel_sys, 0, sizeof(GIZPANELSYS));
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->gizpanel_sys->panels = (GIZPANEL *)world->buf104.void_ptr;
    world->buf104.addr +=
        world->current_level->max_gizpanels * sizeof(GIZPANEL);
    memset(world->gizpanel_sys->panels, 0,
           world->current_level->max_gizpanels * sizeof(GIZPANEL));
  }
  return world->gizpanel_sys;
}

// FUNCTION: LEGOBATMAN 0x0048f410
void GizPanel_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo == NULL || gizmo->object == NULL)
    return;
  GIZPANEL *panel = (GIZPANEL *)gizmo->object;
  i32 was_visible = panel->b62_2;
  panel->b62_2 = visible != 0;
  if (panel->b62_2 && !was_visible)
    GizPanel_CreateTerrain(panel);
  else if (!panel->b62_2 && was_visible)
    DeletePlatinst(panel->platform_id);
}

#include "../nu2api/numath/numtx.h"

// TCS layout, from saga-pc legoapi/gizmos/object/hatmachine.h
struct HATMACHINE {       // size 0xa0
  NUMTX matrix;           // 0x00
  char name[16];          // 0x40
  NUVEC position;         // 0x50
  u16 yaw;                // 0x5c
  u8 configured_hat;      // 0x5e
  u8 displayed_hat;       // 0x5f
  i8 animation_state;     // 0x60
  u8 model_letter;        // 0x61
  i8 model_special_index; // 0x62

  union { // size 0x1
    u8 flags;

    struct {                      // size 0x1
      u8 state_bit0 : 1;          // 0x63:0
      u8 state_bit1 : 1;          // 0x63:1
      u8 visible : 1;             // 0x63:2
      u8 enabled : 1;             // 0x63:3
      u8 reserved_state_bits : 4; // 0x63:4
    };
  }; // 0x63

  NUVEC player_position; // 0x64
  NUVEC target_offset;   // 0x70
  u16 terrain_pitch;     // 0x7c
  u16 terrain_roll;      // 0x7e
  i16 platform_id;       // 0x80
  u16 reserved_82;       // 0x82
  f32 hat_delay;         // 0x84
  f32 state_duration;    // 0x88
  f32 state_elapsed;     // 0x8c
  f32 scale;             // 0x90
  f32 animation_time;    // 0x94
  f32 idle_bounce_timer; // 0x98
  u8 reserved_9c[4];     // 0x9c
};

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// from saga-pc legogame/hatmachine.cpp
// FUNCTION: LEGOBATMAN 0x0048f490
extern "C" void Hat_GetAbsTargetPos(HATMACHINE *machine, NUVEC *position) {
  if (machine != NULL && position != NULL) {
    NUVEC offset = machine->target_offset;
    NuVecRotateY(&offset, &offset, machine->yaw);
    offset.x += machine->position.x;
    offset.z += machine->position.z;
    *position = offset;
  }
}

struct SwObjFlags {
  char pad0[0x150];
  u8 flags;
};
struct SwObjInner {
  char pad0[0x24];
  SwObjFlags *f;
};
struct SwObj {
  char pad0[0x54];
  SwObjInner *inner;
};
struct SwOther {
  char pad0[0x61];
  u8 f61;
};
extern "C++" i32 SuperWeirdo(void *object);

// FUNCTION: LEGOBATMAN 0x0048f520
i32 Unk_ObjectWeirdTest(SwObj *obj, SwOther *other) {
  if (other != 0 && obj != 0) {
    if (SuperWeirdo(obj) != 0) {
      return 1;
    }
    if (other->f61 == 0 && (obj->inner->f->flags & 1)) {
      return 1;
    }
  }
  return 0;
}

struct GizPanelModelInfo {
  i32 special_idx; // 0x00
  u8 pad4[0x30 - 4];
  char *sfx; // 0x30
  u8 pad34[0x3c - 0x34];
};
struct GizPanelPlayer {
  u8 pad0[0x80];
  nuvec_s coll_pos; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags; // 0x1fc
  u8 pad200[0x257 - 0x200];
  u8 dead; // 0x257
};
struct GizPanelSpecial {
  u8 pad0[0xe];
  u8 be;
  u8 padf;
};
struct GizPanelWorld {
  u8 pad0[0x2b04];
  GizPanelSpecial *specials; // 0x2b04
  u8 pad2b08[0x51e4 - 0x2b08];
  GIZPANELSYS *sys; // 0x51e4
};
struct nuinstanim_s;
struct nuhspecial_s;
// GLOBAL: LEGOBATMAN 0x0093e71c
extern GizPanelModelInfo g_unk0093e71c[];
// GLOBAL: LEGOBATMAN 0x0093e74c
extern char *g_unk0093e74c;
extern GizPanelPlayer *Player[8];
struct nugscn_s;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x00960e90
extern i32 g_unk00960e90;
extern f32 FRAMETIME;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);
f32 NuGScnInstanceAnimEndFrame(nugscn_s *scene, nuinstanim_s *anim);
void Unk005d52f0(i32 id);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
u16 SeekRot(u16 current, u16 target, f32 rate);
void PlaySfx(char *name, nuvec_s *position);

struct HatFindPanel {
  char pad0[0x62];
  u8 flags;
  char pad63[5];
  f32 f68;
  char pad6c[0x94 - 0x6c];
};
struct HatFindSys {
  i32 count;
  HatFindPanel *panels;
};
struct HatFindWorld {
  char pad0[0x51e4];
  HatFindSys *sys;
};
extern f32 g_unk00851344;
extern const f64 g_unk00851338;
extern "C" i32 Unk_ObjectWeirdTest(void *obj, void *other);

// FUNCTION: LEGOBATMAN 0x0048f5f0
HatFindPanel *FUN_0048f5f0(HatFindWorld *world, nuvec_s *pos, void *obj,
                           f32 *out_dist, i32 check) {
  f32 best = g_unk00851344;
  HatFindPanel *result = NULL;
  if (world != NULL && world->sys != NULL) {
    for (i32 i = 0; i < world->sys->count; i++) {
      HatFindPanel *p = &world->sys->panels[i];
      f32 d;
      if (obj != NULL) {
        if ((p->flags & 8) && (p->flags & 4) && !(p->flags & 3) &&
            p->f68 != g_unk00851338 &&
            (!check || Unk_ObjectWeirdTest(obj, p) != 0)) {
          nuvec_s target;
          ((void (*)(HATMACHINE *, nuvec_s *, i32))Hat_GetAbsTargetPos)(
              (HATMACHINE *)p, &target, 0);
          d = NuVecDistSqr(pos, &target, 0);
        } else {
          continue;
        }
      } else {
        d = NuVecDistSqr(pos, (nuvec_s *)((char *)p + 0x50), 0);
      }
      if (d < best) {
        best = d;
        result = p;
      }
    }
    if (out_dist != NULL) {
      *out_dist = best;
    }
    return result;
  }
  return NULL;
}

// STUB: LEGOBATMAN 0x0048f750
void GizPanel_Update(void *world_pointer, void *unused, f32 delta_time) {
  GizPanelWorld *world = (GizPanelWorld *)world_pointer;
  GIZPANELSYS *system = world->sys;
  GizPanelPlayer *nearest_player = NULL;
  nuvec_s nearest_direction;
  i32 index;
  if (system == NULL) {
    return;
  }
  for (index = 0; index < system->count; ++index) {
    GIZPANEL *panel = &system->panels[index];
    if (panel->b62_0 || panel->output) {
      i32 idx = g_unk0093e71c[panel->model_variant].special_idx;
      if (idx != -1) {
        if (world->specials[idx].be != 0) {
          GizPanelSpecial *sp = &world->specials[idx];
          nuinstanim_s *anim = NuSpecialGetInstAnim((nuhspecial_s *)sp);
          if (anim != NULL) {
            f32 end = NuGScnInstanceAnimEndFrame(things_scene, anim);
            f32 t = *(f32 *)((u8 *)anim + 0x40) * delta_time * 30.0 +
                    panel->anim_time;
            panel->anim_time = t;
            if (end < t) {
              panel->anim_time = 1.0f;
            }
            Unk005d52f0(g_unk00960e90);
          }
        }
      }
    }
    if (panel->b62_3) {
      f32 nearest_distance = 1000000000.0f;
      f32 maximum_distance;
      i32 player_index;
      nearest_player = NULL;
      maximum_distance = panel->b62_4 ? 1.21f : 0.80999994f;
      for (player_index = 0; player_index < 8; ++player_index) {
        GizPanelPlayer *player = Player[player_index];
        if (player != NULL && (player->flags & 0x1000) != 0 &&
            player->dead == 0) {
          nuvec_s position;
          nuvec_s direction;
          f32 distance;
          ((i32 *)&position)[0] = ((i32 *)&panel->position)[0];
          ((i32 *)&position)[1] = ((i32 *)&panel->position)[1];
          ((i32 *)&position)[2] = ((i32 *)&panel->position)[2];
          distance = NuVecDistSqr(&position, &player->coll_pos, &direction);
          if (distance < nearest_distance && distance < maximum_distance) {
            nearest_distance = distance;
            nearest_direction = direction;
            nearest_player = Player[player_index];
          }
        }
      }
    }
    if (panel->output) {
      PlaySfx((&g_unk0093e74c)[panel->model_variant * 15], &panel->position);
    }
    if (nearest_player != NULL) {
      u16 previous_x = panel->arm_pitch;
      u16 previous_y = panel->arm_roll;
      u32 target_y;
      u32 target_x;
      FindAnglesXY(&nearest_direction, (u16 *)&target_x, (u16 *)&target_y);
      *(u16 *)&target_y -= panel->y_rotation;
      if (previous_y <= 0x4000 && (u16)(target_y - 0x4001) <= 0x7ffe) {
        target_y = 0x4000;
      } else if (previous_y >= 0xc000 && target_y > 0x4000 &&
                 target_y < 0xc000) {
        target_y = 0xc000;
      }
      if (previous_x <= 0x4000 && (u16)(target_x - 0x4001) <= 0x7ffe) {
        target_x = (u16)(panel->y_rotation + 0x4000);
      } else if (previous_x >= 0xc000 && target_x > 0x4000 &&
                 target_x < 0xc000) {
        target_x = 0xc000;
      }
      panel->arm_pitch = SeekRot(panel->arm_pitch, target_x, 5.0f);
      panel->arm_roll = SeekRot(panel->arm_roll, target_y, 5.0f);
      if (!panel->b62_4) {
        panel->activation_time = 0.0f;
        panel->b62_4 = 1;
        PlaySfx("DPanelAct", &panel->position);
      } else {
        f32 time = panel->activation_time + FRAMETIME;
        panel->activation_time = time;
        if ((f64)time > (f64)0.8f) {
          panel->activation_time = 0.8f;
        }
      }
    } else {
      panel->arm_pitch = SeekRot(panel->arm_pitch, 0xe000, 10.0f);
      panel->arm_roll = SeekRot(panel->arm_roll, 0, 10.0f);
      if (panel->b62_4) {
        PlaySfx("DPanelDis", &panel->position);
      }
      panel->b62_4 = 0;
      if (panel->activation_time > 0.0f) {
        f32 time = panel->activation_time - delta_time;
        panel->activation_time = time;
        if (time < 0.0f) {
          panel->activation_time = 0.0f;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004906d0
i32 GizPanels_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_gizpanels;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004906f0
void GizPanels_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                         void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL || world->gizpanel_sys == NULL)
    return;
  for (i32 i = 0; i < world->gizpanel_sys->count; i++) {
    if (NuStrLen(world->gizpanel_sys->panels[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->gizpanel_sys->panels[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x00490780
char *GizPanel_GetGizmoName(GIZMO *gizmo) {
  GIZPANEL *panel;
  if (gizmo != NULL && (panel = (GIZPANEL *)gizmo->object) != NULL)
    return panel->name;
  return NULL;
}

#define PANEL_IN_USE 0x1 /* a character works the panel */

// TCS layout, from saga-pc legoapi/gizmos/object/gizpanel.h
typedef struct panel_movement_s { // size 0x90
  NUMTX matrix;                   // 0x00
  char name[16];                  // 0x40
  NUVEC position;                 // 0x50
  u16 y_rotation;                 // 0x5c
  u8 unknown_5e[3];               // 0x5e
  u8 model_variant;               // 0x61

  union { // size 0x1
    u8 flags;

    struct {               // size 0x1
      u8 in_use : 1;       // 0x62:0
      u8 used : 1;         // 0x62:1
      u8 visible : 1;      // 0x62:2
      u8 active : 1;       // 0x62:3
      u8 arm_out : 1;      // 0x62:4
      u8 no_models : 1;    // 0x62:5
      u8 no_target : 1;    // 0x62:6
      u8 alt_animated : 1; // 0x62:7
    };
  }; // 0x62

  union { // size 0x1
    u8 draw_flags;

    struct {                    // size 0x1
      u8 alt_base : 1;          // 0x63:0
      u8 casts_shadow : 1;      // 0x63:1
      u8 no_voice_in_story : 1; // 0x63:2
      u8 : 5;                   // 0x63:3
    };
  }; // 0x63

  NUVEC floor_position; // 0x64
  NUVEC target_offset;  // 0x70
  u16 arm_pitch;        // 0x7c
  u16 arm_roll;         // 0x7e
  u16 arm_x_rotation;   // 0x80
  u16 target_pitch;     // 0x82
  u16 target_roll;      // 0x84
  i16 platform_id;      // 0x86
  f32 activation_time;  // 0x88
  f32 target_scale;     // 0x8c
} PANEL_MOVEMENT;

// from saga-pc legogame/gizpanel.cpp
// FUNCTION: LEGOBATMAN 0x004907a0
extern "C" i32 GizPanel_BeingUsed(PANEL_MOVEMENT *panel) {
  return panel->flags & PANEL_IN_USE;
}

// FUNCTION: LEGOBATMAN 0x004907b0
i32 GizPanel_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  GIZPANEL *panel = (GIZPANEL *)gizmo->object;
  if (panel->b62_3 && panel->b62_2)
    return panel->output;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004907e0
char *GizPanel_GetOutputName(GIZMO *gizmo, i32 output_index) {
  return output_index == 0 ? "Finished" : NULL;
}

// FUNCTION: LEGOBATMAN 0x00490800
i32 GizPanel_GetNumOutputs(GIZMO *gizmo) { return 1; }

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// FUNCTION: LEGOBATMAN 0x00490810
void *GizPanels_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, 0xc);
}

// FUNCTION: LEGOBATMAN 0x00490830
void GizPanels_ClearProgress(void *world, void *progress_ptr) {
  i32 *progress = (i32 *)progress_ptr;
  if (progress != NULL) {
    progress[0] = 0;
    progress[1] = -1;
    progress[2] = -1;
  }
}

void GizPanel_Update(void *world, void *unused, f32 dt);
void GizPanels_Draw(void *world, void *unused, f32 dt);
void *GizPanels_ReserveBufferSpace(void *world);

// GLOBAL: LEGOBATMAN 0x0093e710
i32 panel_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x00490850
void GizPanels_StoreProgress(void *world_ptr, void *unused, void *data) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  u32 *progress = (u32 *)data;
  if (progress == NULL)
    return;
  progress[0] = 0;
  memset(&progress[1], 0xff, 8);
  if (world == NULL || world->gizpanel_sys == NULL ||
      world->gizpanel_sys->panels == NULL)
    return;
  for (i32 i = 0; i < world->gizpanel_sys->count; i++) {
    if (i >= 32)
      break;
    GIZPANEL *panel = &world->gizpanel_sys->panels[i];
    i32 word = i / 32;
    u32 bit = 1 << (i % 32);
    if (panel->output)
      progress[word] |= bit;
    if (!panel->b62_2)
      progress[word + 2] &= ~bit;
    if (!panel->b62_3)
      progress[word + 1] &= ~bit;
  }
}

// GLOBAL: LEGOBATMAN 0x0093e748
extern char *g_unk0093e748;

void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count,
                         i32 max_sfx_count);

// FUNCTION: LEGOBATMAN 0x00490940
void GizPanels_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids,
                           i32 *sfx_count, i32 max_sfx) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->gizpanel_sys == NULL || world->gizpanel_sys->count == 0)
    return;
  if (g_unk0093e748 != NULL)
    AddLevelSfxFromName(g_unk0093e748, sfx_ids, sfx_count, max_sfx);
  if (g_unk0093e74c != NULL)
    AddLevelSfxFromName(g_unk0093e74c, sfx_ids, sfx_count, max_sfx);
}

void GizPanel_Reset(GIZPANEL *panel);

void PlaySfxById(i32 sfx_id, nuvec_s *position);

extern NUVEC nusound_special_positions[5];

i32 GetSfxId(const char *name);

// from saga-pc legogame/gizpanel.cpp
// FUNCTION: LEGOBATMAN 0x004909b0
extern "C" void GizPanel_PlaySfx(char *name, NUVEC *position, i32 player_bits) {
  i16 sfx_id;
  if (name == NULL || position == NULL) {
    return;
  }
  sfx_id = (i16)GetSfxId(name);
  if (sfx_id == -1) {
    return;
  }
  if (player_bits != 0) {
    if ((player_bits & 1) != 0) {
      nusound_special_positions[1] = *position;
      PlaySfxById(sfx_id, &nusound_special_positions[1]);
      nusound_special_positions[1] = nusound_special_positions[0];
    }
    if ((player_bits & 2) != 0) {
      nusound_special_positions[2] = *position;
      PlaySfxById(sfx_id, &nusound_special_positions[2]);
      nusound_special_positions[2] = nusound_special_positions[0];
    }
  } else {
    PlaySfxById(sfx_id, position);
  }
}

struct Obj00490af0Inner {
  u8 pad0[0x62];
  u8 f62;
};

struct Obj00490af0 {
  u8 pad0[0x9bc];
  Obj00490af0Inner *f9bc;
  u8 pad9c0[0x9db - 0x9c0];
  u8 f9db;
};

// FUNCTION: LEGOBATMAN 0x00490af0
void Obj00490af0ClearFlag(Obj00490af0 *o) {
  if (o && o->f9db == 0xb && o->f9bc) {
    o->f9bc->f62 &= 0xfe;
  }
}

extern const f32 g_unk008510bc;
extern const f32 g_unk00851af4;
extern const f32 g_unk0093e70c;
extern nuvec_s ShadNorm;
f32 GameShadow(void *object, nuvec_s *position, f32 probe_height, i32 a);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuMtxSetRotationY(void *m, i32 a);
void NuMtxTranslate(void *m, nuvec_s *v);

// STUB: LEGOBATMAN 0x00491200
void FUN_00491200(char *o) {
  nuvec_s *v64 = (nuvec_s *)(o + 0x64);
  nuvec_s *pos = (nuvec_s *)(o + 0x50);
  nuvec_s t;
  nuvec_s p;
  f32 h;
  *(f32 *)(o + 0x68) = 0.0f;
  *(f32 *)(o + 0x64) = 0.0f;
  *(f32 *)(o + 0x6c) = g_unk008510bc;
  NuVecRotateY(v64, v64, *(u16 *)(o + 0x5c) + 0x8000);
  NuVecAdd(v64, v64, pos);
  t = *(nuvec_s *)(o + 0x70);
  NuVecRotateY(&t, &t, *(u16 *)(o + 0x5c));
  f32 sx = pos->x + t.x;
  f32 sz = pos->z + t.z;
  p.x = sx;
  p.z = sz;
  p.y = pos->y;
  *(f32 *)(o + 0x68) = GameShadow(0, v64, g_unk00851af4, -1);
  h = GameShadow(0, &p, g_unk00851af4, -1);
  *(f32 *)(o + 0x74) = h;
  if (h != g_unk00851338) {
    *(f32 *)(o + 0x74) = h + g_unk0093e70c;
    FindAnglesZX(&ShadNorm, (u16 *)(o + 0x82), (u16 *)(o + 0x84));
  }
  *(u8 *)(o + 0x62) = (*(u8 *)(o + 0x62) & 0xfc) | 0xc;
  *(u16 *)(o + 0x80) = 0;
  *(f32 *)(o + 0x88) = 0.0f;
  *(f32 *)(o + 0x90) = 1.0f;
  NuMtxSetRotationY(o, *(u16 *)(o + 0x5c));
  NuMtxTranslate(o, pos);
}

// FUNCTION: LEGOBATMAN 0x004913b0
void GizPanels_Reset(void *world_ptr, void *unused, void *data) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  u32 *progress = (u32 *)data;
  if (world == NULL)
    return;
  GIZPANELSYS *sys = world->gizpanel_sys;
  if (sys == NULL || sys->panels == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    GIZPANEL *panel = &sys->panels[i];
    GizPanel_Reset(panel);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i % 32);
      if (progress[word] & bit)
        panel->output = 1;
      panel->b62_2 = (progress[word + 2] & bit) != 0;
      panel->b62_3 = (progress[word + 1] & bit) != 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00491500
void GizPanel_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL && gizmo->object != NULL) {
    GIZPANEL *panel = (GIZPANEL *)gizmo->object;
    panel->b62_3 = active != 0;
    if (active)
      GizPanel_Reset(panel);
  }
}

// FUNCTION: LEGOBATMAN 0x00491540
ADDGIZMOTYPE *GizPanel_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x009c8f50
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  panel_gizmotype_id = type_id;
  addtype.name = "Panel";
  addtype.prefix = "";
  addtype.progress_size = 0xc;
  addtype.fns.get_max_gizmos_fn = GizPanels_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizPanels_AddGizmos;
  addtype.fns.late_update_fn = GizPanel_Update;
  addtype.fns.draw_fn = GizPanels_Draw;
  addtype.fns.get_gizmo_name_fn = GizPanel_GetGizmoName;
  addtype.fns.get_output_fn = GizPanel_GetOutput;
  addtype.fns.get_output_name_fn = GizPanel_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizPanel_GetNumOutputs;
  addtype.fns.activate_fn = GizPanel_Activate;
  addtype.fns.set_visibility_fn = GizPanel_SetVisibility;
  addtype.fns.allocate_progress_data_fn = GizPanels_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizPanels_ClearProgress;
  addtype.fns.store_progress_fn = GizPanels_StoreProgress;
  addtype.fns.reset_fn = GizPanels_Reset;
  addtype.fns.reserve_buffer_space_fn = GizPanels_ReserveBufferSpace;
  addtype.fns.load_fn = GizPanels_Load;
  addtype.fns.add_level_sfx_fn = GizPanels_AddLevelSfx;
  return &addtype;
}
