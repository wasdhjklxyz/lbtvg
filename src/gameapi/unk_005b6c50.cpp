// gameapi/unk_005b6c50.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x005b6c50
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b6cf0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b6d00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005b6c50(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's GizObstacle file (GizObstacles_Load 0x5b6d60
// .. GizObstacles_RegisterGizmo 0x5b9cd0); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "gameobject_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GAMEANIMOBJ_s {
  u8 pad0[0x18];
  i32 state; // 0x18
  u8 pad1c[0x20 - 0x1c];
  u32 flags20;       // 0x20
  void *object_data; // 0x24
} GAMEANIMOBJ;

typedef struct GIZOBSTACLE_s {
  char name[0x10];      // 0x00
  nuvec_s position;     // 0x10
  nuvec_s position2;    // 0x1c
  nuvec_s v28;          // 0x28
  GAMEANIMOBJ *parts;   // 0x34
  GameObject_s *pusher; // 0x38
  u8 pad3c[0x40 - 0x3c];
  char name40[0x10]; // 0x40
  f32 f50;           // 0x50
  f32 f54;           // 0x54
  f32 f58;           // 0x58
  f32 control;       // 0x5c
  f32 f60;           // 0x60
  f32 f64;           // 0x64
  f32 f68;           // 0x68
  f32 f6c;           // 0x6c
  f32 f70;           // 0x70
  f32 f74;           // 0x74
  f32 f78;           // 0x78
  f32 f7c;           // 0x7c
  f32 f80;           // 0x80
  nuvec_s v84;       // 0x84
  u32 flags90;       // 0x90
  i32 i94;           // 0x94
  u8 pad98[0x9c - 0x98];
  u32 i9c;     // 0x9c
  u32 ia0;     // 0xa0
  nuvec_s va4; // 0xa4
  f32 fb0;     // 0xb0
  i16 sb4;     // 0xb4
  i16 sb6;     // 0xb6
  i16 sb8;     // 0xb8
  i16 sba;     // 0xba
  i16 sbc;     // 0xbc, resolved in PostLoad when flags bit 12 is set
  i16 sbe;     // 0xbe
  i16 sfx[2];  // 0xc0
  u8 bc4;      // 0xc4
  u8 bc5;      // 0xc5
  u8 bc6;      // 0xc6
  u8 padc7[0xc8 - 0xc7];
  union {
    u32 flags; // 0xc8
    struct {
      u32 active : 1;            // bit 0
      u32 visible : 1;           // bit 1
      u32 techno_controlled : 1; // bit 2
      u32 push_controlled : 1;   // bit 3
      u32 b4 : 7;
      u32 b11 : 1; // bit 11
      u32 b12 : 1;
      u32 b13 : 1; // bit 13
      u32 b14 : 1; // bit 14
      u32 b15 : 1; // bit 15
      u32 b16 : 1;
      u32 b17 : 1; // bit 17
      u32 b18 : 1; // bit 18
      u32 b19 : 1; // bit 19
      u32 b20 : 1; // bit 20
    };
  };
} GIZOBSTACLE;

typedef struct GIZOBSTACLESYS_s {
  GIZOBSTACLE *obstacles; // 0x00
  void *p4;               // 0x04
  u16 count;              // 0x08
  u16 max;                // 0x0a
  u8 padc[0x10 - 0xc];
  void *pool; // 0x10
} GIZOBSTACLESYS;

typedef struct GIZOBSTACLEPROGRESS_s {
  u32 active[4];  // 0x00
  u32 visible[4]; // 0x10
  u32 a20[4];     // 0x20, flags bit 11
  u32 a30[4];     // 0x30, flags bit 13
  u32 a40[4];     // 0x40, flags bit 14
  u32 a50[4];     // 0x50, flags bit 17
  u32 a60[4];     // 0x60, flags bit 18
  u32 a70[4];     // 0x70, flags bit 19
  u32 a80[4];     // 0x80, flags bit 20
  u32 a90[4];     // 0x90, flags90 bit 21 and f80 > 0
} GIZOBSTACLEPROGRESS;

typedef struct OBSTACLETRIGGER_s {
  i32 type;     // 0x00
  nuvec_s *pos; // 0x04
} OBSTACLETRIGGER;

// GLOBAL: LEGOBATMAN 0x00ab0650
extern OBSTACLETRIGGER GizObstacle_Triggers[16];
// GLOBAL: LEGOBATMAN 0x00ab06d0
extern i32 GizObstacle_TriggerCount;

i32 NuStrLen(const char *s);
int NuStrICmp(const char *a, const char *b);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
void Unk00604f10(void *parts, i32 visible);
void *Unk00603df0(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
void *Unk00603bc0(variptr_u *buf, variptr_u *buf_end, void *pool,
                  struct GAMEANIMSYS_s *anim_sys);
i16 Unk005de820(void *world, i32 id);
void Unk00604a80(GAMEANIMOBJ *parts);
void Unk00604b00(GAMEANIMOBJ *parts);
void Unk00604b40(GAMEANIMOBJ *parts);

i32 EdFileReadInt();
char EdFileReadChar();
i16 EdFileReadShort();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
void GizmoFileReadGameAnimSet(GAMEANIMOBJ *set, void *world,
                              void (*fn)(GAMEANIMOBJ *, u8), u8 version,
                              char *type_name, char *name);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);
extern "C" i32 GetSfxId(char *name);

// GLOBAL: LEGOBATMAN 0x00ab06e0
extern void (*g_unk00ab06e0)(void *world, GIZOBSTACLE *obstacle);
// GLOBAL: LEGOBATMAN 0x00ab06e8
extern void (*g_unk00ab06e8)(GIZOBSTACLE *obstacle, i32 version);

// FUNCTION: LEGOBATMAN 0x005b6d20
static void Gizobstacle_ReadAnimSetData(GAMEANIMOBJ *object, u8 version) {
  if (object == NULL)
    return;
  u16 fallback;
  u16 *data = (u16 *)object->object_data;
  if (data == NULL) {
    fallback = 0;
    data = &fallback;
  }
  if (version > 7)
    data[0] = EdFileReadShort();
  else if (object->flags20 & 2)
    data[0] |= 1;
}

// FUNCTION: LEGOBATMAN 0x005b6d60
i32 GizObstacles_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  char blowup_name[32];
  char sfx_name[64];
  u8 version = EdFileReadChar();
  sys->count = EdFileReadShort();
  if (sys->count != 0) {
    GIZOBSTACLE *obs = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obs++) {
      EdFileRead(obs->name, 0x10);
      EdFileReadNuVec(&obs->position);
      if (version > 1)
        EdFileReadNuVec(&obs->position2);
      else
        obs->position2 = obs->position;
      obs->f50 = EdFileReadFloat();
      obs->f58 = EdFileReadFloat();
      if (version > 2) {
        EdFileReadNuVec(&obs->v84);
        obs->sb8 = EdFileReadShort();
      } else {
        obs->v84.x = 0.25f;
        obs->v84.y = 0.25f;
        obs->v84.z = 0.25f;
      }
      obs->flags90 = EdFileReadInt();
      if (version >= 12)
        obs->i94 = EdFileReadInt();
      if (version == 6) {
        EdFileReadShort();
        EdFileReadChar();
      }
      obs->bc4 = EdFileReadChar();
      obs->bc5 = EdFileReadChar();
      if (version >= 15) {
        obs->f74 = EdFileReadFloat();
        obs->f70 = EdFileReadFloat();
      }
      if (version >= 17)
        obs->f78 = EdFileReadFloat();
      if (version >= 18)
        obs->f7c = EdFileReadFloat();
      else
        obs->f7c = 1.0f;
      if (version >= 7)
        obs->bc6 = EdFileReadChar();
      else
        obs->bc6 = 0xff;
      GizmoFileReadGameAnimSet(obs->parts, world, Gizobstacle_ReadAnimSetData,
                               version, "GizObstacle", obs->name);
      if (version >= 4)
        obs->f60 = EdFileReadFloat();
      else
        obs->f60 = 1.0f;
      if (version >= 5)
        obs->f64 = EdFileReadFloat();
      else
        obs->f64 = obs->f60;
      if (version >= 8)
        obs->f68 = EdFileReadFloat();
      obs->sbc = -1;
      if (version >= 9) {
        if (version >= 10) {
          i32 len = EdFileReadChar();
          if (len != 0) {
            EdFileRead(blowup_name, len);
            obs->sbc = GizmoBlowupGetNameTableId(blowup_name);
            if (obs->sbc != -1)
              obs->flags |= 0x1000;
          }
        } else {
          obs->sbc = EdFileReadShort();
        }
        obs->sbe = EdFileReadShort();
        obs->sb4 = EdFileReadShort();
        obs->sb6 = EdFileReadShort();
        EdFileReadNuVec(&obs->va4);
      }
      if (version >= 11)
        obs->fb0 = EdFileReadFloat();
      else if (world->area != NULL && (world->area->flags & 1))
        obs->fb0 = 12.0f;
      else
        obs->fb0 = 1.75f;
      obs->sfx[0] = -1;
      obs->sfx[1] = -1;
      if (version >= 13) {
        if (GizmoFileReadName(sfx_name))
          obs->sfx[0] = GetSfxId(sfx_name);
      } else if (g_unk00ab06e0 != NULL) {
        g_unk00ab06e0(world, obs);
      }
      if (version >= 14) {
        if (GizmoFileReadName(sfx_name))
          obs->sfx[1] = GetSfxId(sfx_name);
      }
      if (version >= 16) {
        GizmoFileReadName(obs->name40);
        if (obs->name40 != NULL)
          obs->flags |= 0x200000;
      }
      if (version >= 19) {
        obs->i9c = EdFileReadInt();
        obs->ia0 = EdFileReadInt();
      } else {
        obs->i9c = obs->ia0 = 1;
      }
      if (g_unk00ab06e8 != NULL)
        g_unk00ab06e8(obs, version);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005b7110
void GizObstacles_PostLoad(void *world, void *sys_ptr) {
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    if (obstacle->flags & 0x1000) {
      obstacle->sbc = Unk005de820(world, obstacle->sbc);
      obstacle->flags &= ~0x1000;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005b7170
void GizObstacles_AddLevelSfx(void *world, void *sys_ptr, i32 *sfx_ids,
                              i32 *sfx_count, i32 max_sfx) {
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    if (obstacle->sfx[0] != -1)
      AddLevelSfxFromId(obstacle->sfx[0], sfx_ids, sfx_count, max_sfx);
    if (obstacle->sfx[1] != -1)
      AddLevelSfxFromId(obstacle->sfx[1], sfx_ids, sfx_count, max_sfx);
  }
}

// FUNCTION: LEGOBATMAN 0x005b71f0
void *GizObstacles_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sizeof(GIZOBSTACLESYS));
  sys->max = world->current_level->max_obstacles;
  sys->obstacles = (GIZOBSTACLE *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sys->max * sizeof(GIZOBSTACLE));
  sys->p4 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
  sys->pool = Unk00603df0(&world->buf104, &world->bufEnd108, 4,
                          (u16)world->current_level->max_obstacle_objects);
  for (i32 i = 0; i < sys->max; i++)
    sys->obstacles[i].parts = (GAMEANIMOBJ *)Unk00603bc0(
        &world->buf104, &world->bufEnd108, sys->pool, world->game_anim_sys);
  world->giz_obstacle_sys = sys;
  return sys;
}

// FUNCTION: LEGOBATMAN 0x005b72c0
static void GizObstacle_SetVisibilityUnk005b72c0(GIZOBSTACLE *obstacle,
                                                 i32 visible) {
  if (obstacle != NULL) {
    Unk00604f10(obstacle->parts, visible);
    obstacle->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005b72f0
void GizmoObstacle_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    GizObstacle_SetVisibilityUnk005b72c0((GIZOBSTACLE *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x005b7330
nuvec_s *GizmoObstacle_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZOBSTACLE *)gizmo->object)->position;
  return NULL;
}

typedef struct OBSTACLEANIMOBJ_s {
  struct OBSTACLEANIMOBJ_s *next; // 0x00
  nuhspecial_s special;           // 0x04
  struct OBSTACLEANIM_s *anim;    // 0x10
  u8 pad14[0x24 - 0x14];
  i16 *object_data; // 0x24
} OBSTACLEANIMOBJ;

int NuSpecialExistsFn(nuhspecial_s *sp);
i32 Unk_SpecialInstanceIx0070f860(nuhspecial_s *sp);
i16 Unk_FindPlatInst005740a0(i32 ix);
extern "C" i32 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *pos);
i32 Unk_GameAnimSetAveragePos00604200(GAMEANIMOBJ *set, nuvec_s *out, i32 a,
                                      i32 b, i32 c);
void GameAnimSet_EvaluateState(GAMEANIMOBJ *set);
void Unk_GameAnimSet00604320(GAMEANIMOBJ *set, nuvec_s *pos, f32 *radius, i32 a,
                             i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x005b7350
static void GizObstacle_Unk005b7350(GIZOBSTACLE *obstacle, i32 mode) {
  obstacle->v28 = obstacle->position;
  obstacle->f6c = 1.0f;
  Unk_GameAnimSet00604320(obstacle->parts, &obstacle->v28, &obstacle->f6c, 0,
                          mode, 1, 1);
}

// FUNCTION: LEGOBATMAN 0x005b7390
static void GizObstacle_ResetUnk005b7390(GIZOBSTACLE *obstacle,
                                         WORLDINFO_s *world) {
  obstacle->control = 1.0f;
  obstacle->flags = (obstacle->flags & 0xffa01ff3) | 3;
  obstacle->f80 = 0.0f;
  if (obstacle->parts == NULL)
    return;
  for (OBSTACLEANIMOBJ *obj = (OBSTACLEANIMOBJ *)obstacle->parts->object_data;
       obj != NULL; obj = obj->next) {
    i16 *data = obj->object_data;
    data[1] = -1;
    if (world->terrain != NULL && !(data[0] & 1) &&
        NuSpecialExistsFn(&obj->special)) {
      data[1] = Unk_FindPlatInst005740a0(
          Unk_SpecialInstanceIx0070f860(&obj->special));
      if (data[1] != -1) {
        obstacle->flags |= 0x8000;
        if (data[0] & 4)
          obstacle->flags |= 0x400000;
      }
    }
    if (data[0] & 2)
      obstacle->flags |= 0x10000;
  }
  obstacle->sba =
      world->scn140 != NULL
          ? (i16)NuPortalWhichRoom(world->scn140, &obstacle->position)
          : -1;
  if (obstacle->flags90 & 2)
    Unk_GameAnimSetAveragePos00604200(obstacle->parts, &obstacle->position2, 0,
                                      1, 1);
  GameAnimSet_EvaluateState(obstacle->parts);
  obstacle->v28 = obstacle->position;
  obstacle->f6c = 1.0f;
  Unk_GameAnimSet00604320(obstacle->parts, &obstacle->v28, &obstacle->f6c, 0, 2,
                          1, 1);
}

// FUNCTION: LEGOBATMAN 0x005b74e0
void GizObstacles_Reset(void *world_ptr, void *sys_ptr, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  GIZOBSTACLEPROGRESS *progress = (GIZOBSTACLEPROGRESS *)progress_ptr;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    GizObstacle_ResetUnk005b7390(obstacle, world);
    if (progress != NULL && i < 0x80) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      obstacle->visible = (progress->visible[word] & bit) != 0;
      obstacle->active = (progress->active[word] & bit) != 0;
      obstacle->b11 = (progress->a20[word] & bit) != 0;
      obstacle->b13 = (progress->a30[word] & bit) != 0;
      obstacle->b14 = (progress->a40[word] & bit) != 0;
      obstacle->b17 = (progress->a50[word] & bit) != 0;
      obstacle->b18 = (progress->a60[word] & bit) != 0;
      obstacle->b19 = (progress->a70[word] & bit) != 0;
      obstacle->b20 = (progress->a80[word] & bit) != 0;
      if ((obstacle->flags90 & 0x200000) && (progress->a90[word] & bit))
        Unk00604f10(obstacle->parts, 0);
    }
  }
  GizObstacle_TriggerCount = 0;
}

// FUNCTION: LEGOBATMAN 0x005b76b0
void GizObstacle_Stop(GIZOBSTACLE *obstacle) {
  if (obstacle != NULL)
    Unk00604a80(obstacle->parts);
}

i32 GameAnimSet_SetRepeating(GAMEANIMOBJ *set, i32 repeating);
i32 GameAnimSet_Play(GAMEANIMOBJ *set, f32 speed, i32 evaluate_state);

// FUNCTION: LEGOBATMAN 0x005b76d0
void GizObstacle_PlayForwards(GIZOBSTACLE *obstacle) {
  if (obstacle == NULL)
    return;
  GameAnimSet_SetRepeating(obstacle->parts,
                           obstacle->bc4 == 2 && !obstacle->b20);
  if (obstacle->control < 0.0f) {
    GameAnimSet_Play(obstacle->parts, obstacle->control * obstacle->f64, 0);
  } else {
    GameAnimSet_Play(obstacle->parts, obstacle->control * obstacle->f60, 0);
    if (obstacle->bc4 != 4)
      obstacle->f54 = obstacle->f50;
  }
}

// FUNCTION: LEGOBATMAN 0x005b7770
void GizObstacle_PlayBackwards(GIZOBSTACLE *obstacle) {
  if (obstacle == NULL)
    return;
  GameAnimSet_SetRepeating(obstacle->parts,
                           obstacle->bc4 == 2 && !obstacle->b20);
  if (obstacle->control < 0.0f)
    GameAnimSet_Play(obstacle->parts, -obstacle->control * obstacle->f60, 0);
  else
    GameAnimSet_Play(obstacle->parts, -obstacle->control * obstacle->f64, 0);
}

// FUNCTION: LEGOBATMAN 0x005b7800
void GizObstacle_StopLooping(GIZOBSTACLE *obstacle, i32 looping) {
  if (obstacle == NULL)
    return;
  obstacle->b20 = looping;
  GameAnimSet_SetRepeating(obstacle->parts, looping == 0);
}

void GizObstacleUpdate_Proximity(GIZOBSTACLE *obstacle);

// FUNCTION: LEGOBATMAN 0x005b8310
void GizObstacleUpdate_NoTrigger(GIZOBSTACLE *obstacle) {
  if ((obstacle->flags90 & 0x800) || obstacle->b13 ||
      obstacle->parts->state != 0) {
    obstacle->b14 = 1;
    GizObstacleUpdate_Proximity(obstacle);
  }
}

void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 unk);

// FUNCTION: LEGOBATMAN 0x005b8370
void GizObstacle_ShakeUnk005b8370(void) {
  GameCam_NewShake(g_unk0095f624, 1.0f, 1.0f, 1.0f);
}

// FUNCTION: LEGOBATMAN 0x005b8990
void GizObstacles_AddTrigger(nuvec_s *pos, i32 type) {
  if (pos != NULL && GizObstacle_TriggerCount < 16) {
    GizObstacle_Triggers[GizObstacle_TriggerCount].pos = pos;
    GizObstacle_Triggers[GizObstacle_TriggerCount].type = type;
    GizObstacle_TriggerCount++;
  }
}

// FUNCTION: LEGOBATMAN 0x005b89c0
void GizObstacle_SetTechnoControlled(GIZOBSTACLE *obstacle, f32 control) {
  obstacle->techno_controlled = 1;
  obstacle->control = control;
}

// FUNCTION: LEGOBATMAN 0x005b89e0
void GizObstacle_SetPushControlled(GIZOBSTACLE *obstacle, GameObject_s *pusher,
                                   f32 control) {
  if (obstacle->bc4 != 0 || obstacle->parts->state != 2 ||
      (obstacle->flags90 & 0x100)) {
    obstacle->push_controlled = 1;
    obstacle->control = control;
    obstacle->pusher = pusher;
  }
}

void GizObstacles_Update(void *world, void *sys, f32 dt);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005b8a20
GIZOBSTACLE *GizObstacle_FindNearest(GIZOBSTACLESYS *sys, nuvec_s *position,
                                     GameObject_s *use_average,
                                     f32 *distance_out, i32 type) {
  nuvec_s average;
  if (sys != NULL) {
    f32 best = 1000000000.0f;
    GIZOBSTACLE *found = NULL;
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
      if ((type == -1 || obstacle->bc5 == type) && obstacle->visible &&
          obstacle->active && !obstacle->b18) {
        f32 distance;
        if (use_average != NULL && obstacle->parts != NULL) {
          if (!Unk_GameAnimSetAveragePos00604200(obstacle->parts, &average, 2,
                                                 1, 0))
            continue;
          distance = NuVecDistSqr(position, &average, NULL);
        } else {
          distance = NuVecDistSqr(position, &obstacle->position, NULL);
        }
        if (distance < best) {
          best = distance;
          found = obstacle;
        }
      }
    }
    if (distance_out != NULL)
      *distance_out = best;
    return found;
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x00ab06e4
extern void (*g_unk00ab06e4)(void *world, GIZOBSTACLE *obstacle);

void GameAnimSet_DrawReflection(GAMEANIMOBJ *set, i32 axis, f32 offset,
                                i32 unk);

// FUNCTION: LEGOBATMAN 0x005b8b20
void GizObstacles_Draw(void *world_ptr, void *sys_ptr, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  if (sys == NULL)
    return;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    if (obstacle->visible &&
        (obstacle->sba < 0 || world->p2ad8[obstacle->sba] != 0) &&
        !obstacle->b18) {
      if (obstacle->flags90 & 0x40)
        GameAnimSet_DrawReflection(obstacle->parts, 2, obstacle->f68, 0);
      if (g_unk00ab06e4 != NULL)
        g_unk00ab06e4(world, obstacle);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005b8bc0
i32 GizObstacles_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_obstacles;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b8be0
void GizObstacles_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                            void *sys_ptr) {
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->obstacles[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->obstacles[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005b8c40
char *GizmoObstacle_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZOBSTACLE *)gizmo->object)->name : NULL;
}

struct OBSTACLEANIM_s {
  u8 pad0[0x4c];
  f32 frame; // 0x4c
};

// FUNCTION: LEGOBATMAN 0x005b8c50
i32 GizmoObstacle_GetOutput(GIZMO *gizmo, i32 output, i32 force) {
  GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
  if (obstacle == NULL)
    return 0;
  if ((obstacle->visible && obstacle->active) || force) {
    switch (output) {
    case 0:
      if (obstacle->parts != NULL && obstacle->parts->state == 2)
        return 1;
      break;
    case 1:
      if (obstacle->parts != NULL && obstacle->parts->state != 0)
        return 1;
      break;
    case 2:
      if (obstacle->parts != NULL && (obstacle->flags & 0x400))
        return 1;
      break;
    case 3:
      if (obstacle->parts != NULL && obstacle->parts->state == 0)
        return 1;
      break;
    case 4:
      if (obstacle->parts != NULL && obstacle->parts->state == 1)
        return 1;
      break;
    case 5:
      if (obstacle->b18)
        return 1;
    case 6: {
      OBSTACLEANIMOBJ *obj = (OBSTACLEANIMOBJ *)obstacle->parts->object_data;
      if (obj != NULL && obj->anim != NULL &&
          obj->anim->frame >= (f32)obstacle->i9c &&
          obj->anim->frame <= (f32)obstacle->ia0)
        return 1;
    } break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b8d90
char *GizmoObstacle_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "AtEnd";
  case 1:
    return "NotAtStart";
  case 2:
    return "Proximity";
  case 3:
    return "AtStart";
  case 4:
    return "PlayingForward";
  case 5:
    return "Destroyed";
  case 6:
    return "WithinActiveFrames";
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005b8df0
i32 GizmoObstacle_GetNumOutputs(GIZMO *gizmo) { return 7; }

// FUNCTION: LEGOBATMAN 0x005b8e00
void *GizObstacles_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZOBSTACLEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005b8e20
void GizObstacles_ClearProgress(void *world, void *progress_ptr) {
  GIZOBSTACLEPROGRESS *progress = (GIZOBSTACLEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->a20, 0, sizeof(progress->a20));
    memset(progress->a30, 0, sizeof(progress->a30));
    memset(progress->a40, 0, sizeof(progress->a40));
    memset(progress->a50, 0, sizeof(progress->a50));
    memset(progress->a60, 0, sizeof(progress->a60));
    memset(progress->a70, 0, sizeof(progress->a70));
    memset(progress->a80, 0, sizeof(progress->a80));
    memset(progress->a90, 0, sizeof(progress->a90));
  }
}

// FUNCTION: LEGOBATMAN 0x005b8ed0
GIZOBSTACLE *GizObstacle_FindByName(GIZOBSTACLESYS *sys, char *name) {
  if (sys != NULL && name != NULL) {
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
      if (NuStrICmp(obstacle->name, name) == 0)
        return obstacle;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005b8f20
void GizObstacle_JumpToStart(GIZOBSTACLE *obstacle) {
  if (obstacle != NULL && obstacle->parts != NULL)
    Unk00604b40(obstacle->parts);
}

// FUNCTION: LEGOBATMAN 0x005b8f40
void GizObstacle_JumpToEnd(GIZOBSTACLE *obstacle) {
  if (obstacle != NULL && obstacle->parts != NULL)
    Unk00604b00(obstacle->parts);
}

// FUNCTION: LEGOBATMAN 0x005b8f60
void GizObstacles_StoreProgress(void *world, void *sys_ptr,
                                void *progress_ptr) {
  GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
  GIZOBSTACLEPROGRESS *progress = (GIZOBSTACLEPROGRESS *)progress_ptr;
  GizObstacles_ClearProgress(world, progress);
  if (progress == NULL)
    return;
  GIZOBSTACLE *obstacle = sys->obstacles;
  for (i32 i = 0; i < sys->count; i++, obstacle++) {
    if (i >= 128)
      break;
    i32 word = i / 32;
    u32 bit = 1 << (i & 31);
    if (!obstacle->visible)
      progress->visible[word] &= ~bit;
    if (!obstacle->active)
      progress->active[word] &= ~bit;
    if (obstacle->flags & 0x800)
      progress->a20[word] |= bit;
    if (obstacle->flags & 0x2000)
      progress->a30[word] |= bit;
    if (obstacle->flags & 0x4000)
      progress->a40[word] |= bit;
    if (obstacle->flags & 0x20000)
      progress->a50[word] |= bit;
    if (obstacle->flags & 0x40000)
      progress->a60[word] |= bit;
    if (obstacle->flags & 0x80000)
      progress->a70[word] |= bit;
    if (obstacle->flags & 0x100000)
      progress->a80[word] |= bit;
    if ((obstacle->flags90 & 0x200000) && obstacle->f80 > 0.0f)
      progress->a90[word] |= bit;
  }
}

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

void NewBuzz(nupad_s *pad, f32 duration, i32 flags);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x005b9070
i32 GizObstacles_Hit(void *world, GIZOBSTACLE *obstacle, nuvec_s *position,
                     i32 player, i32 unk) {
  if (!obstacle->visible || !obstacle->active || obstacle->b18)
    return 0;
  if (obstacle->flags90 & 0x800) {
    obstacle->b17 = 1;
    if (player != -1 && (Player[player]->b1fc & 0x80))
      NewBuzz(Player[player]->p112c->pad0, 0.1f, 0);
    return 1;
  }
  if (obstacle->flags90 & 0x1000) {
    if (obstacle->sbc != -1) {
      if (obstacle->flags90 & 0x200) {
        if (obstacle->parts != NULL) {
          for (OBSTACLEANIMOBJ *obj =
                   (OBSTACLEANIMOBJ *)obstacle->parts->object_data;
               obj != NULL; obj = obj->next) {
            nuvec_s *pos = NuSpecialGetDrawPos(&obj->special);
            if (pos != NULL)
              GizmoBlowUpTypeBlowUp((WORLDINFO_s *)world, obstacle->sbc, pos);
          }
        }
      } else {
        GizmoBlowUpTypeBlowUp((WORLDINFO_s *)world, obstacle->sbc,
                              &obstacle->v28);
      }
    }
    Unk00604b00(obstacle->parts);
    GizObstacle_Unk005b7350(obstacle, 2);
    Unk00604f10(obstacle->parts, 0);
    obstacle->b18 = 1;
    if (player != -1 && (Player[player]->b1fc & 0x80))
      NewBuzz(Player[player]->p112c->pad0, 0.1f, 0);
    return 1;
  }
  return 0;
}

// Raw views of what the bolt_hit_plat slot reads.
typedef struct BOLT_s {
  u8 pad0[4];
  GameObject_s *owner; // 0x04
  u8 pad8[0x88 - 8];
  nuvec_s position; // 0x88
  u8 pad94[0x100 - 0x94];
  i16 plat_id; // 0x100
  u8 pad102;
  u8 type_id; // 0x103
} BOLT_s;

typedef struct OBSTACLEGIZMOSET_s {
  u32 pad0;
  GIZMO **gizmos; // 0x04
  u32 pad8;
  u16 count; // 0x0c
} OBSTACLEGIZMOSET;

struct BoltTypeKw_s {
  u8 pad0[0x3a];
  u8 b3a; // 0x3a
};

BoltTypeKw_s *BoltType_FindByID(i32 id, void *world);

// FUNCTION: LEGOBATMAN 0x005b91a0
i32 GizObstacles_BoltHitPlat(void *world, void *set_ptr, BOLT_s *bolt,
                             u8 *unk) {
  OBSTACLEGIZMOSET *set = (OBSTACLEGIZMOSET *)set_ptr;
  GIZOBSTACLE *obstacle;
  if (set != NULL) {
    for (i32 i = 0; i < set->count; i++) {
      obstacle = (GIZOBSTACLE *)set->gizmos[i]->object;
      if (obstacle->visible && obstacle->active && obstacle->b15 &&
          !obstacle->b18) {
        OBSTACLEANIMOBJ *obj = (OBSTACLEANIMOBJ *)obstacle->parts->object_data;
        if (obj != NULL) {
          for (; obj != NULL; obj = obj->next) {
            if (obj->object_data[1] == bolt->plat_id)
              goto found;
          }
        }
      }
    }
  }
  return 0;
found:
  BoltTypeKw_s *type = BoltType_FindByID(bolt->type_id, world);
  GizObstacles_Hit(world, obstacle, &bolt->position,
                   bolt->owner != NULL ? bolt->owner->b24c : -1, type->b3a);
  return 1;
}

void GizmoObstacle_Activate(GIZMO *gizmo, i32 active);
i32 GizmoObstacle_ActivateRev(GIZMO *gizmo, i32 value, i32 query);
void GizObstacles_GetBestBoltTarget(void);
void GizObstacles_BoltHit(void);

// GLOBAL: LEGOBATMAN 0x0095ff24
i32 obstacle_gizmotype_id = -1;

struct Unk5b9aaItem {
  char pad[0xbe];
  u16 v;
  char pad1[0xcc - 0xc0];
};
struct Unk5b9aaList {
  Unk5b9aaItem *items;
  char pad[4];
  u16 count;
};
struct Unk5b9aaObj {
  char pad[0x47b4];
  Unk5b9aaList *list;
};

extern char *WORLD;
extern i16 g_unk0096193c;
extern i32 g_unk00aca58c;
extern u8 g_unk00ab0648;
extern f32 g_unk0086a0ac;
extern f32 g_unk008513fc;

// STUB: LEGOBATMAN 0x005b98a0
i32 Unk5b98a0(void) {
  f32 limit = 0.0f;
  char *p = (char *)Obj;
  f32 d;
  limit = g_unk0086a0ac;
  if (g_unk0096193c != -1 && g_unk00aca58c == 0) {
    i32 i;
    i32 bit;
    for (i = 0; i < HIGHGAMEOBJECT; i = bit, p += 0x1648) {
      bit = i + 1;
      if (p != NULL && (*(u8 *)(p + 0x1fc) & bit) && *(u8 *)(p + 0x257) == 0 &&
          *(u8 *)(p + 0x24c) != 0xff &&
          (*(u32 *)(*(char **)(*(char **)(p + 0x54) + 0x24) + 0x13c) &
           0x800000)) {
        GIZOBSTACLE *o = GizObstacle_FindNearest(
            *(GIZOBSTACLESYS **)((char *)WORLD + 0x47b4), (nuvec_s *)(p + 0x80),
            NULL, &d, 7);
        if (!(d <= limit)) {
          d = limit;
        }
        if (o != NULL && (*(u8 *)((char *)o + 0xc8) & bit) &&
            g_unk008513fc > d) {
          g_unk00ab0648 = 0;
          return bit;
        }
        if (g_unk00ab0648 != 0) {
          g_unk00ab0648 = 0;
          return bit;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005b9aa0
i32 FUN_005b9aa0(Unk5b9aaObj *obj) {
  i32 total = 0;
  Unk5b9aaList *list = obj->list;
  if (list != 0) {
    Unk5b9aaItem *it = list->items;
    if (it != 0) {
      i32 n = list->count;
      if (n > 0) {
        do {
          total += it->v;
          it++;
          n--;
        } while (n != 0);
      }
    }
  }
  return total;
}

// FUNCTION: LEGOBATMAN 0x005b9cd0
ADDGIZMOTYPE *GizObstacles_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00960030
  static char *name = "GizObstacle";
  // GLOBAL: LEGOBATMAN 0x00ab06f0
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZOBSTACLEPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizObstacles_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizObstacles_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = GizObstacles_Update;
  addtype.fns.draw_fn = GizObstacles_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoObstacle_GetGizmoName;
  addtype.fns.get_output_fn = GizmoObstacle_GetOutput;
  addtype.fns.get_output_name_fn = GizmoObstacle_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoObstacle_GetNumOutputs;
  addtype.fns.activate_fn = GizmoObstacle_Activate;
  addtype.fns.activate_rev_fn = GizmoObstacle_ActivateRev;
  addtype.fns.set_visibility_fn = GizmoObstacle_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoObstacle_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = GizObstacles_BoltHitPlat;
  addtype.fns.get_best_bolt_target_fn = (void *)GizObstacles_GetBestBoltTarget;
  addtype.fns.bolt_hit_fn = (void *)GizObstacles_BoltHit;
  addtype.fns.allocate_progress_data_fn = GizObstacles_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizObstacles_ClearProgress;
  addtype.fns.store_progress_fn = GizObstacles_StoreProgress;
  addtype.fns.reset_fn = GizObstacles_Reset;
  addtype.fns.reserve_buffer_space_fn = GizObstacles_ReserveBufferSpace;
  addtype.fns.load_fn = GizObstacles_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizObstacles_PostLoad;
  addtype.fns.add_level_sfx_fn = GizObstacles_AddLevelSfx;
  obstacle_gizmotype_id = type_id;
  return &addtype;
}
