// batman/unk_005be5b0.cpp: TU of unknown name, found by its header-static
// copies; saga keeps this code in legoapi/items/base/game_object.cpp (Mac:
// ClearGameObjects .. GameObjectRotation).

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x005be5b0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005be5d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005be670
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005be680
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005be5b0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct APIOBJECTSYS_s;
void APIObjectDestroyAll(APIOBJECTSYS_s *system);

// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;

// from saga legoapi/items/base/game_object.cpp
// FUNCTION: LEGOBATMAN 0x005be6a0
void ClearGameObjects(APIOBJECTSYS_s *api_object_sys) {
  memset(Obj, 0, sizeof(GameObject_s) * 64);
  APIObjectDestroyAll(api_object_sys);
  HIGHGAMEOBJECT = 0;
}

// Recounts HIGHGAMEOBJECT (saga writes this loop inline in AddGameObject and
// RemoveGameObject; both call it here).
// FUNCTION: LEGOBATMAN 0x005be6d0
void GameObjectsUnk005be6d0() {
  HIGHGAMEOBJECT = 0;
  for (i32 i = 0; i < 64; i++) {
    if (Obj[i].b1fc & 1)
      HIGHGAMEOBJECT = i + 1;
  }
}

struct APIOBJECT;
APIOBJECT *APIObjectCreate(APIOBJECTSYS_s *system);
void APIObjectDestroy(APIOBJECTSYS_s *system, APIOBJECT *object);

// Same body as the Mac AddGameObject() (APIObjectCreate, the 0x1001 flags,
// the 2000000 heights, the HIGHGAMEOBJECT recount).
// FUNCTION: LEGOBATMAN 0x005be740
GameObject_s *AddGameObject() {
  GameObject_s *object = (GameObject_s *)APIObjectCreate(
      (APIOBJECTSYS_s *)g_unk00960894->api_object_sys);
  if (object != NULL) {
    object->scale = 1.0f;
    object->f152c = 1.0f;
    object->flags1fc |= 0x1001;
    object->sock_id = -1;
    object->f1548 = 2000000.0f;
    object->b15c2 = 2;
    object->collide_mask = (unsigned __int64)1 << object->b259;
    object->u1584 = 1;
    object->f21c = object->f220 = object->f224 = 2000000.0f;
    object->b250 = -1;
    object->b24f = -1;
    object->surface = -1;
    GameObjectsUnk005be6d0();
    object->objptr = object;
    object->ai_owner = object;
    object->p4 = (Unk_GameObject4 *)object->process290;
    object->area_mask = 0;
    return object;
  }
  return NULL;
}

struct NuDynamicLight {
  static void destroy(NuDynamicLight *light);
};
extern "C" void rtlDynamicFree(int id);
void DestroySnakeBody(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x005be820
void RemoveGameObject(GameObject_s *object, i32 unused) {
  if (object == NULL)
    return;
  GameObject_s *other = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, other++) {
    other->collide_with &= ~object->collide_mask;
    other->mask270 &= ~((unsigned __int64)1 << object->b259);
    other->mask13c8 &= ~((unsigned __int64)1 << object->b259);
    other->mask13d0 &= ~((unsigned __int64)1 << object->b259);
    if (other->last_takeover == object)
      other->last_takeover = NULL;
  }
  if (object->p112c != NULL)
    object->p112c->flags5a &= ~1;
  for (i32 j = 0; j < 2; j++) {
    if (object->lights[j].light != NULL) {
      NuDynamicLight::destroy(object->lights[j].light);
      object->lights[j].light = NULL;
    }
  }
  if (object->dynamic_light_id != -1) {
    rtlDynamicFree(object->dynamic_light_id);
    object->dynamic_light_id = -1;
  }
  DestroySnakeBody(object);
  APIObjectDestroy((APIOBJECTSYS_s *)g_unk00960894->api_object_sys,
                   (APIOBJECT *)object);
  GameObjectsUnk005be6d0();
}

// GLOBAL: LEGOBATMAN 0x00ab3650
extern void (*g_unk00ab3650)(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x005be980
void GameObjectDimensions(GameObject_s *object) {
  if (object->b15c1 > 0 && object->f11cc == 1.0f &&
      object->p54->p24->collision_locator != -1 &&
      object->p50->locator_present[object->p54->p24->collision_locator] !=
          NULL &&
      object->b258 != 0) {
    f32 radius = object->p54->p24->collision_radius * object->f152c;
    object->height = radius;
    object->radius = radius;
  } else {
    object->radius = object->collision_radius;
    object->height = object->collision_height;
  }
  if (g_unk00ab3650 != NULL)
    g_unk00ab3650(object);
}

struct AREADATA_s {
  u8 pad0[0x80];
  f32 f80; // 0x80, ScaleGameObject: radius multiplier
};

// FUNCTION: LEGOBATMAN 0x005bea10
void ScaleGameObject(GameObject_s *object) {
  if (object->b24c != -1 && g_unk00960894->area != NULL)
    object->scaled_radius =
        object->p54->radius2c * object->scale * g_unk00960894->area->f80;
  else
    object->scaled_radius = object->p54->radius2c * object->scale;
  object->collision_radius = object->f1530 * object->scale;
  object->collision_height =
      object->collision_radius * object->collision_y_scale;
  object->scaled_height =
      (object->p54->top38 - object->p54->bottom34) * object->f152c;
}

// from saga legoapi/characters/motion/camera.cpp
// FUNCTION: LEGOBATMAN 0x005beaa0
void GetTopBot(GameObject_s *object) {
  Unk_GameObject54 *character = object->p54;
  object->bottom1524 = character->bottom34;
  f32 top = character->top38;
  object->top1528 = top;
  if (object->f1530 == 0.0f)
    object->collision_y_scale = 0.0f;
  else
    object->collision_y_scale =
        (top - object->bottom1524) / (object->f1530 * 2.0f);
}

extern "C" void TerrainPlatGetMtx(i32 index, numtx_s **previous,
                                  numtx_s **current);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;

// FUNCTION: LEGOBATMAN 0x005beb00
void SetToLastSafePos(GameObject_s *object) {
  nuvec_s position;
  if (object->safe_platform_id != -1) {
    numtx_s *previous = NULL;
    numtx_s *current = NULL;
    TerrainPlatGetMtx(object->safe_platform_id, &previous, &current);
    position = *(nuvec_s *)&current->m30;
    position.y += 5.0f;
    f32 height = GameShadow(NULL, &position, g_unk009ca98c, -1);
    if (height != 2000000.0f)
      position.y = height;
  } else {
    position = object->last_safe_position;
  }
  object->v8c = position;
  object->saved_position = object->position = object->v8c;
}

// from saga legoapi/characters/core/players.cpp
// FUNCTION: LEGOBATMAN 0x005bebf0
i32 UnderPlayerControl(GameObject_s *object) {
  if (object->b1fc & 0x80)
    return 1;
  if (object->p1158 != NULL && (object->p1158->b1fc & 0x80))
    return 1;
  return 0;
}

typedef struct CHARCONTEXTINFO_s {
  u8 pad0[8];
  unsigned __int64 flags; // 0x08
} CHARCONTEXTINFO;

// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;

// FUNCTION: LEGOBATMAN 0x005bec20
GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only) {
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
    if (!(object->flags1fc & 1))
      continue;
    if (vehicle_only != 0 && !(object->flags1fc & 0x1000))
      continue;
    if (required_flags != 0 &&
        (object->flags1f8 & required_flags) != required_flags)
      continue;
    if (character_id != -1 && object->type15b0 != character_id)
      continue;
    if (alive_only != 0 &&
        (object->b257 != 0 || (CInfo[object->b9db].flags & 0x8000)))
      continue;
    if (non_level_only != 0 && object->platform_id != -1)
      continue;
    return object;
  }
  return NULL;
}

// saga legoapi/items/objects/gameobjects.cpp, without first_match (Mac
// signature has 11 parameters)
// FUNCTION: LEGOBATMAN 0x005bece0
GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude,
                                    u32 required_flags, f32 radius,
                                    f32 extra_radius, i32 animation,
                                    i32 character_id, i32 player_index,
                                    f32 *distance_squared, i32 horizontal_only,
                                    i32 (*filter)(GameObject_s *)) {
  f32 radius_squared = radius * radius;
  GameObject_s *nearest = NULL;
  f32 nearest_distance = 100000000.0f;
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
    if (!(object->flags1fc & 1) || !(object->flags1fc & 0x1000) ||
        object->b257 != 0 || (object->flags130c & 0x20) ||
        (CInfo[object->b9db].flags & 0x8000))
      continue;
    if (character_id != -1 && object->type15b0 != character_id)
      continue;
    if (player_index >= 0) {
      if (player_index < 2) {
        if (object->b24c != player_index)
          continue;
      } else if (player_index == 99) {
        if (object->b24c == -1)
          continue;
      } else if (player_index == 100) {
        if (object->b24c != -1)
          continue;
      }
    }
    if (exclude && object == exclude)
      continue;
    if (required_flags &&
        (object->p54->model_flags & required_flags) != required_flags)
      continue;
    if (animation != -1 && ((void **)object->p50->p0c)[animation] == NULL)
      continue;
    if (filter && !filter(object))
      continue;
    f32 x = object->v80.x - position->x;
    f32 y = object->v80.y - position->y;
    f32 z = object->v80.z - position->z;
    f32 distance;
    if (horizontal_only)
      distance = x * x + z * z;
    else
      distance = x * x + y * y + z * z;
    if (exclude) {
      if (radius_squared <= 0.0f || distance < radius_squared) {
        f32 combined_radius =
            exclude->collision_radius + object->collision_radius + extra_radius;
        if (distance < combined_radius * combined_radius &&
            distance < nearest_distance) {
          nearest_distance = distance;
          nearest = object;
        }
      }
    } else if ((radius_squared <= 0.0f || distance < radius_squared) &&
               distance < nearest_distance) {
      nearest_distance = distance;
      nearest = object;
    }
  }
  if (nearest && distance_squared)
    *distance_squared = nearest_distance;
  return nearest;
}

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005bef30
GameObject_s *FindNearestBoss(nuvec_s *position, f32 range,
                              GameObject_s *exclude) {
  range *= range;
  GameObject_s *nearest = NULL;
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
        object->b257 == 0 && !(object->flags130c & 0x20) && object != exclude &&
        (object->flags140c & 0x80000000) &&
        !(CInfo[object->b9db].flags & 0x8000)) {
      f32 distance = NuVecXZDistSqr(&object->position, position, NULL);
      if (distance < range) {
        range = distance;
        nearest = object;
      }
    }
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x005bf000
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance) {
  if (!(height > 0.0f))
    height = 0.0f;
  f32 tolerance = height * 0.025f;
  f32 bottom = object->bottom1524 * object->scale + object->position.y;
  if (object->f21c != 2000000.0f) {
    f32 top = object->top1528 * object->scale + object->position.y;
    if (top >= object->f21c) {
      f32 radius_tolerance = object->collision_radius / 0.225f * tolerance;
      if (tolerance > radius_tolerance)
        radius_tolerance = tolerance;
      f32 floor_distance = bottom - object->f21c;
      if (distance != NULL)
        *distance = floor_distance;
      if (floor_distance < radius_tolerance)
        return 1;
      return 0;
    }
  }
  if (distance != NULL)
    *distance = 2000000.0f;
  return 0;
}
struct GAMECAMERA_s {
  u8 pad0[0x11c];
  nuvec_s pos; // 0x11c
  u8 pad128[0x1bc - 0x128];
  f32 blend_time;     // 0x1bc
  f32 blend_duration; // 0x1c0
};

f32 NuFsqrt(f32 f);

// FUNCTION: LEGOBATMAN 0x005bf0f0
void GameObjectToCameraDistances() {
  nuvec_s camera = g_unk0095f624->pos;
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      f32 dx = camera.x - object->position.x;
      f32 dy = camera.y - object->position.y;
      f32 dz = camera.z - object->position.z;
      object->camera_distance = NuFsqrt(dx * dx + dy * dy + dz * dz);
    }
  }
}

// volatile: every product reads FRAMETIME as the fmul/fadd memory operand
// (GameObjectOrigin, UpdateLastSafePosition); a plain extern is CSE'd and
// loaded first.
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern volatile f32 FRAMETIME;
// A character-context id (saga LEGOCONTEXT_*; which one is not proven).
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// Mac order between GameObjectToCameraDistances and PortalGameObject; saga
// body, but Batman's origin is always position + previous_velocity * dt.
// STUB: LEGOBATMAN 0x005bf1c0
// All but two lines: `top` loads v80.y then fadds height; the original loads
// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object) {
  object->flags1f8 |= 0x100;
  i32 locator;
  if (object->b15c1 > 0 &&
      (locator = object->p54->p24->model_origin_locator) != -1 &&
      object->p50 != NULL && object->p50->locator_present[locator] != NULL) {
    if (object->flags1310 & 0x20) {
      object->v80.x = object->locator_mtx[locator].m[12] +
                      object->previous_velocity.x * FRAMETIME;
      object->v80.y =
          object->locator_mtx[locator].m[13] +
          object->previous_velocity.y * FRAMETIME +
          (object->bottom1524 + object->top1528) * object->scale * 0.5f;
      object->v80.z = object->locator_mtx[locator].m[14] +
                      object->previous_velocity.z * FRAMETIME;
    } else {
      object->v80.x = 0.0f;
      object->v80.y = -object->bottom1524;
      object->v80.z = 0.0f;
      NuVecMtxRotate(&object->v80, &object->v80,
                     (numtx_s *)((u8 *)object + 0xb8));
      NuVecAdd(&object->v80, &object->v80, &object->position);
    }
    object->v80.x += object->previous_velocity.x * FRAMETIME;
    object->v80.y += object->previous_velocity.y * FRAMETIME;
    object->v80.z += object->previous_velocity.z * FRAMETIME;
  } else if (object->b15c1 > 0 && object->f11cc == 1.0f &&
             object->p54->p24->collision_locator != -1 &&
             object->p50
                     ->locator_present[object->p54->p24->collision_locator] !=
                 NULL &&
             object->b258 != 0) {
    object->v80 =
        *(nuvec_s *)&object->locator_mtx[object->p54->p24->collision_locator]
             .m[12];
  } else {
    object->flags1f8 ^= 0x100;
    object->v80.x =
        object->position.x + object->previous_velocity.x * FRAMETIME;
    object->v80.y =
        object->position.y + object->previous_velocity.y * FRAMETIME +
        (object->bottom1524 + object->top1528) * object->scale * 0.5f;
    object->v80.z =
        object->position.z + object->previous_velocity.z * FRAMETIME;
  }
  object->collision_min.x = object->v80.x - object->radius;
  object->collision_max.x = object->v80.x + object->radius;
  object->collision_min.z = object->v80.z - object->radius;
  object->collision_max.z = object->v80.z + object->radius;
  f32 bottom = object->v80.y - object->height;
  object->collision_min.y = bottom;
  f32 top = object->v80.y + object->height;
  object->collision_max.y = top;
  object->upper_position.x =
      object->position.x + object->previous_velocity.x * FRAMETIME;
  object->upper_position.y = top;
  object->upper_position.z =
      object->position.z + object->previous_velocity.z * FRAMETIME;
  object->lower_position.x =
      object->position.x + object->previous_velocity.x * FRAMETIME;
  object->lower_position.y = bottom;
  object->lower_position.z =
      object->position.z + object->previous_velocity.z * FRAMETIME;
  object->collision_origin.x =
      object->position.x + object->previous_velocity.x * FRAMETIME;
  object->collision_origin.y = bottom + object->previous_velocity.y * FRAMETIME;
  object->collision_origin.z =
      object->position.z + object->previous_velocity.z * FRAMETIME;
  ((AIPACKET_s *)object->process290)->pos14c = object->collision_origin;
  if (g_unk00960494 != -1 && object->b9db == g_unk00960494 &&
      object->b9dd == 5) {
    ((AIPACKET_s *)object->process290)->pos14c = object->v958;
    return;
  }
  unsigned __int64 flags = CInfo[object->b9db].flags;
  if (flags & 0x2000000000) {
    ((AIPACKET_s *)object->process290)->pos14c.y = object->f950;
  } else if ((flags & 0x80000) && !(object->flags9e4 & 0x800)) {
    ((AIPACKET_s *)object->process290)->pos14c.y += (f32)(top - bottom);
  } else if (flags & 0x100000) {
    ((AIPACKET_s *)object->process290)->pos14c = object->position;
  } else {
    ((AIPACKET_s *)object->process290)->pos14c.y =
        ((AIPACKET_s *)object->process290)->pos14c.y -
        object->terrain_origin_floor_offset;
    if (((AIPACKET_s *)object->process290)->pos14c.y < object->f21c &&
        object->f21c < object->collision_origin.y + object->scaled_height)
      ((AIPACKET_s *)object->process290)->pos14c.y = object->f21c;
  }
}

struct nugscn_s;
i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x005c02c0
void PortalGameObject(GameObject_s *object, i32 enabled, i32 update_room,
                      i16 room, nugscn_s *scene) {
  if (enabled != 0) {
    object->portal_update_room = update_room;
    object->portal_enabled = 1;
    if (room != -1)
      object->room = room;
    else
      object->room =
          scene != NULL ? NuPortalWhichRoom(scene, &object->v80) : -1;
  } else {
    object->portal_enabled = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

void InitSurfaceInfo(GameObject_s *object);
void SetObjOnSurface(GameObject_s *object, i32 a);
void AISysGetCharacterPathPos(AISYS_s *sys, GameObject_s *object, void *ai,
                              i32 a, i32 b);

// Mac order between PortalGameObject and UpdateLastSafePosition; saga body.
// FUNCTION: LEGOBATMAN 0x005c0340
void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle,
                     AIPATHINFO *path_info, i32 set_on_surface) {
  object->position = *position;
  object->u246 = angle;
  object->yaw58 = angle;
  object->facing_angle = angle;
  object->v80 = object->position;
  object->v98 = object->position;
  plr_lastpos = object->v80;
  object->v8c = object->v80;
  object->respawn_position = object->position;
  object->last_safe_position = object->position;
  object->saved_position = object->position;
  object->reset_velocity = v000;
  object->velocity = object->reset_velocity;
  InitSurfaceInfo(object);
  if (set_on_surface != 0)
    SetObjOnSurface(object, 0);
  if (path_info != NULL)
    *(AIPATHINFO *)((u8 *)object + 0x3e8) = *path_info;
  else
    AISysGetCharacterPathPos(g_unk00960894->aiSys2bf8, object,
                             object->process290, 0xff, 1);
}

// Batman's character-context ids (saga LEGOCONTEXT_*; which is which is not
// proven).
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;
// GLOBAL: LEGOBATMAN 0x009604c4
extern i32 g_unk009604c4;
// GLOBAL: LEGOBATMAN 0x00960524
extern i32 g_unk00960524;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;

struct TERRSURFACE_s {
  f32 f0;
  u32 flags; // 0x04
  u32 pad8[5];
};

// GLOBAL: LEGOBATMAN 0x009623c8
extern TERRSURFACE_s TerSurface[32];
// GLOBAL: LEGOBATMAN 0x00962748
extern TERRSURFACE_s TerLayer[17];
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00963244
extern i32 LevSafePlatID[2];
// GLOBAL: LEGOBATMAN 0x00ab3654
extern i32 (*LastSafePosExtraFn)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
i32 NoLayerKill(GameObject_s *object);

// Inlined into UpdateLastSafePosition three times (saga
// ClearLastSafeTakeoverSource).
static __forceinline void ClearLastSafeTakeoverSource(GameObject_s *object) {
  if (object->last_takeover != NULL && !(object->flags1580 & 8) &&
      (g_unk009604c4 == -1 || object->b9db != g_unk009604c4) &&
      (g_unk009604c0 == -1 || object->b9db != g_unk009604c0))
    object->last_takeover = NULL;
}

// Mac order between SnapCreaturePos and GameObjectSetCanUse; saga body (saga
// keeps it in move.cpp) with ClearLastSafeTakeoverSource inlined.
// FUNCTION: LEGOBATMAN 0x005c04c0
void UpdateLastSafePosition(GameObject_s *object) {
  object->flags1414 &= ~0x1000000;
  if (object->b257 == 0 &&
      (g_unk00960488 == -1 || object->b9db != g_unk00960488) &&
      !(object->b1fc & 4)) {
    object->v1c0 = object->position;
    GameObject_s *terrain_object = object->p1158 != NULL &&
                                           g_unk009604c0 != -1 &&
                                           object->b9db == g_unk009604c0
                                       ? object->p1158
                                       : object;
    i8 surface = terrain_object->surface;
    i32 unsafe;
    if (surface != -1 && (TerSurface[surface].flags & 0x8e041)) {
      unsafe = 1;
    } else {
      i8 layer = terrain_object->b24f;
      if (layer != -1 && ((TerLayer[layer].flags & 1) || layer == 9))
        unsafe = 1;
      else if (TerLayer[layer].flags & 0x700000)
        unsafe = 1;
      else
        unsafe = 0;
    }
    if (unsafe && VehicleArea != 0 && BonusArea != 0 &&
        terrain_object->p54->p24->fbc > 0.0f)
      unsafe = 0;
    do {
      if (object->flags1414 & 0x20)
        break;
      char context = object->b9db;
      if (CInfo[context].flags & 0x800000000)
        break;
      if (object->b24d == 0 &&
          (context == -1 ||
           (context != g_unk009604c0 && context != g_unk00960524 &&
            context != g_unk009604c4 && context != g_unk00960574)) &&
          VehicleArea == 0) {
        u32 flags = object->p54->model_flags;
        if (((flags & 0x2000) == 0 || !(object->p54->p24->fbc > 0.0f)) &&
            ((flags & 0x8000) == 0 || object->b131c != 1))
          break;
      }
      if (object->f21c == 2000000.0f)
        break;
      i16 platform = object->s15b8;
      i16 shadow_platform;
      if (!((platform == -1 || platform == LevSafePlatID[0] ||
             platform == LevSafePlatID[1]) &&
            ((shadow_platform = object->supporting_platform_id) == -1 ||
             shadow_platform == LevSafePlatID[0] ||
             shadow_platform == LevSafePlatID[1])) &&
          (LastSafePosExtraFn == NULL || !LastSafePosExtraFn(object)))
        break;
      if (!(object->lower_position.y > object->f21c - 0.1f) || unsafe)
        break;
      object->flags1414 |= 0x1000000;
      object->last_safe_position = object->position;
      object->fall_recovery_timer = 0.0f;
      if ((((AIPATHINFO *)((u8 *)object + 0x3e8))->flags & 1) &&
          (((u32 *)((AIPATHINFO *)((u8 *)object + 0x3e8))->connection)[1] |
           ((u32 *)((AIPATHINFO *)((u8 *)object + 0x3e8))->connection)[0]) ==
              0) {
        ClearLastSafeTakeoverSource(object);
        object->respawn_position = object->position;
        object->flags1fc |= 0x2000;
      }
      if ((object->b24c == 0 || object->b24c == 1) && object->f1238 <= 0.0f &&
          GameCam->blend_time >= GameCam->blend_duration &&
          object->sock_id != -1) {
        ClearLastSafeTakeoverSource(object);
        object->last_safe_camera_position = object->position;
      }
      goto done;
    } while (0);
    {
      i8 edge_layer;
      if ((object->b1fc & 0x80) && (edge_layer = object->b24f) != -1 &&
          (TerLayer[edge_layer].flags & 1) && !NoLayerKill(object)) {
        if (object->fall_recovery_timer <= 0.0f)
          object->fall_hover_height = object->position.y;
        object->fall_recovery_timer += FRAMETIME;
      } else {
        object->fall_recovery_timer = 0.0f;
      }
      if (g_unk00960894->current_level->flags & 0x40000)
        object->last_safe_position = object->position;
    }
  }
done:
  if (!(object->flags1414 & 0x4000000) && !(object->flags1fc & 0x80) &&
      (g_unk00960524 == -1 || object->b9db != g_unk00960524) &&
      (object->flags1fc & 0x2000)) {
    if (((AIPATHINFO *)((u8 *)object + 0x3e8))->flags & 1)
      ClearLastSafeTakeoverSource(object);
    object->last_safe_position = object->respawn_position;
  }
  object->flags1414 &= ~0x20;
}

// FUNCTION: LEGOBATMAN 0x005c09c0
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action,
                         u8 action2, f32 parameter) {
  object->can_use_object = target;
  object->use_action_parameter = parameter;
  object->use_action = action;
  object->use_action2 = action2;
}

// GLOBAL: LEGOBATMAN 0x00aca8f8
extern i32 g_unk00aca8f8;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

struct BTWorld_s;
struct BoltTypeKw_s {
  u8 pad0[0x58];
  unsigned __int64 flags; // 0x58
  u8 pad60[0x64 - 0x60];
  f32 target_dist_near; // 0x64, squared
  f32 target_dist_mid;  // 0x68, squared
  u16 target_deg_near;  // 0x6c
  u16 target_deg_mid;   // 0x6e
  u16 target_deg_far;   // 0x70
};
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
i32 Arcade_GetMode(u32 *flags);

struct Unk_WorldApiObjSys {
  u8 pad0[8];
  unsigned __int64 line_of_sight[64]; // 0x8, bit per object index
};

i32 Unk0062f3e0(GameObject_s *object);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
i32 NuAtan2D(f32 dx, f32 dy);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// Mac order (GameObjectSetCanUse, GameObj_GetName, TargetGameObject,
// GameObjectGetRealPos) and Mac signature (12 parameters); saga body with
// Batman's bolt-type cones, a minimum range and a single-target mode.
// STUB: LEGOBATMAN 0x005c09f0
// Everything but block placement: the original puts the any_side arm of the
// model_mask if/else inline and tail-merges both arms' `je continue`; ours
// moves that arm to the end of the function (ternary, == 0 first, goto and
// nested forms tried).
GameObject_s *TargetGameObject(GameObject_s *object, nuvec_s *position,
                               nuvec_s *direction, f32 radius,
                               f32 range_squared, u32 model_mask,
                               i32 directional, i32 require_drawn, i32 bolt_id,
                               f32 min_range_squared, GameObject_s *only,
                               i32 any_side) {
  GameObject_s *previous = NULL;
  nuvec_s aim = *direction;
  if (g_unk00aca8f8 != 0)
    return NULL;
  BoltTypeKw_s *bolt =
      bolt_id != -1 ? BoltType_FindByID(bolt_id, (BTWorld_s *)g_unk00960894)
                    : NULL;
  f32 nearest_distance = range_squared;
  GameObject_s *best = NULL;
  nuvec_s min;
  nuvec_s max;
  min.x = position->x - radius;
  min.z = position->z - radius;
  max.x = position->x + radius;
  max.z = position->z + radius;
  if (directional != 0) {
    aim = *direction;
    if (bolt != NULL && (bolt->flags & 0x20000)) {
      aim.y = 0.0f;
      NuVecNorm(&aim, &aim);
    }
  }
  if (Arcade_GetMode(NULL) == 0)
    any_side = 1;
  f32 near_distance;
  f32 mid_distance;
  f32 near_angle;
  u16 mid_angle;
  u16 far_angle;
  if (bolt != NULL) {
    near_distance = bolt->target_dist_near;
    mid_distance = bolt->target_dist_mid;
    near_angle = bolt->target_deg_near;
    mid_angle = bolt->target_deg_mid;
    far_angle = bolt->target_deg_far;
  } else {
    near_distance = 6.25f;
    mid_angle = 0x2000;
    far_angle = 0x1555;
    mid_distance = 100.0f;
    near_angle = 10922.0f;
  }
  GameObject_s *target = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, target++) {
    if (only != NULL) {
      target = only;
      i = HIGHGAMEOBJECT;
    }
    if (target == object || !(target->flags1fc & 0x1000) || target->b257 != 0 ||
        (require_drawn != 0 && target->b254 == 0) || (target->flags1414 & 8))
      continue;
    if (bolt != NULL && (bolt->flags & 0x1000000000) &&
        !(target->flags140c & 0x80000000))
      continue;
    if (g_unk009604c0 != -1 && target->b9db == g_unk009604c0)
      continue;
    if (g_unk00960524 != -1 && target->b9db == g_unk00960524)
      continue;
    if (g_unk009604c4 != -1 && target->b9db == g_unk009604c4)
      continue;
    if (CInfo[target->b9db].flags & 0x8000)
      continue;
    if (model_mask != 0) {
      if (!(target->p54->model_flags & model_mask))
        continue;
    } else if (any_side == 0 &&
               !((target->flags1f8 ^ object->flags1f8) & 0x10001))
      continue;
    if (any_side == 0 && (object->b1fc & 0x80) &&
        !(target->flags1414 & 0x2000000) &&
        !(((Unk_WorldApiObjSys *)g_unk00960894->api_object_sys)
              ->line_of_sight[object->b259] &
          ((unsigned __int64)1 << target->b259)))
      continue;
    if (Unk0062f3e0(target))
      continue;
    if (target->v80.x < min.x || target->v80.x > max.x ||
        target->v80.z < min.z || target->v80.z > max.z)
      continue;
    if ((object->i1164 == 2 || object->i1164 == 1) &&
        (object->coupled_trailer == target ||
         target->coupled_trailer == object))
      continue;
    nuvec_s delta;
    f32 distance = NuVecDistSqr(&target->v80, position, &delta);
    if (distance < nearest_distance && distance > min_range_squared) {
      if (directional == 0)
        NuVecRotateY(
            &aim, &v001,
            NuAtan2D(target->v80.x - position->x, target->v80.z - position->z));
      if (bolt != NULL && (bolt->flags & 0x20000))
        delta.y = 0.0f;
      NuVecNorm(&delta, &delta);
      f32 dot = NuVecDot(&delta, &aim);
      u16 angle = distance < near_distance && directional != 0
                      ? (u16)near_angle
                      : (mid_distance > distance ? mid_angle : far_angle);
      if (dot > NuCosApprox(angle)) {
        if (target == object->target1150)
          previous = target;
        else {
          nearest_distance = distance;
          best = target;
        }
      }
    }
  }
  if (best == NULL && previous != NULL)
    best = previous;
  return best;
}

// FUNCTION: LEGOBATMAN 0x005c0f30
void GameObjectGetRealPos(GameObject_s *object, nuvec_s *position) {
  position->x = object->position.x;
  position->y = object->bottom1524 * object->scale + object->position.y +
                (object->collision_max.y - object->collision_min.y) * 0.5f;
  position->z = object->position.z;
}

// FUNCTION: LEGOBATMAN 0x005c0f70
void SetFlicker(GameObject_s *object, float duration) {
  object->flicker_time = duration;
  object->flags1310 &= ~0x380000;
}

struct CHARACTERDATA_s {
  i32 name_id; // 0x00
  u8 pad4[0xc - 4];
  char *file; // 0x0c
  u8 pad10[0x48 - 0x10];
};

// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA_s *CDataList;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *txt_UNKNOWN;
// GLOBAL: LEGOBATMAN 0x00a9581c
extern i16 *g_unk00a9581c;

// The two weirdo character ids (saga's id_WEIRDO1/id_WEIRDO2).
struct Unk00acad34 {
  u8 pad0[0x84];
  i16 id_weirdo1; // 0x84
  i16 id_weirdo2; // 0x86
};
// GLOBAL: LEGOBATMAN 0x00acad34
extern Unk00acad34 *g_unk00acad34;

// saga's Game.customizer[i] fields
struct Unk0060ff90 {
  u8 pad0[0x18];
  char name[0x20];   // 0x18
  u8 use_saved_name; // 0x38
};
Unk0060ff90 *Unk0060ff90(i32 index, i32 b);

struct Unk_GameObject1144 {
  u8 pad0[0x10];
  i16 *p10; // 0x10, text id of the " (...)" suffix
  i32 i14;  // 0x14
};

i32 Text_GetMaxOverallStrings(void);
int NuStrCpy(char *dst, const char *src);
void NuStrCat(char *dst, const char *src);

// STUB: LEGOBATMAN 0x005c0f90
// Everything up to the CDataList blocks matches. The original computes
// model * 0x48 with lea + three adds and re-reads name_id after the < 0
// test (check-then-reload) in both blocks; a raw byte offset
// (`(char *)CDataList + model * 0x48`) gets the adds (25 -> 22 lines) but
// not the reload or the eax/ecx/edx picks.
char *GameObj_GetName(i32 model, GameObject_s *object, char *buffer,
                      i32 use_file_name) {
  if (object != NULL) {
    if (!(object->flags1418 & 0x800) && object->p1158 != NULL &&
        object->p1158->p54->name_id != -1)
      model = object->p1158->type15b0;
    else
      model = object->type15b0;
  } else if (model == -1) {
    return txt_UNKNOWN;
  }
  if (buffer != NULL && g_unk00acad34 != NULL) {
    i32 index = -1;
    if (model == g_unk00acad34->id_weirdo1) {
      if (Unk0060ff90(0, 0)->use_saved_name)
        index = 0;
    } else if (model == g_unk00acad34->id_weirdo2) {
      if (Unk0060ff90(1, 0)->use_saved_name)
        index = 1;
    }
    if (index != -1) {
      NuStrCpy(buffer, Unk0060ff90(index, 0)->name);
      i32 i = 11;
      while (i >= 0 && buffer[i] == ' ') {
        buffer[i] = '\0';
        --i;
      }
      if (i < 0)
        NuStrCpy(buffer, "?");
      return buffer;
    }
  }
  if (use_file_name && buffer != NULL) {
    CHARACTERDATA_s *data = &CDataList[model];
    if (data->name_id < 0 || data->name_id >= Text_GetMaxOverallStrings() ||
        TTab[data->name_id] == NULL ||
        (g_unk00a9581c != NULL && data->name_id == *g_unk00a9581c)) {
      NuStrCpy(buffer, data->file);
      return buffer;
    }
  }
  i32 name_id = CDataList[model].name_id;
  if (name_id < 0 || name_id >= Text_GetMaxOverallStrings() ||
      TTab[name_id] == NULL)
    return txt_UNKNOWN;
  if (object != NULL && buffer != NULL && object->p1144 != NULL &&
      object->p1144->i14 != 0 && object->p1144->p10 != NULL &&
      *object->p1144->p10 > 0 && TTab[*object->p1144->p10] != NULL) {
    NuStrCpy(buffer, TTab[name_id]);
    NuStrCat(buffer, " (");
    NuStrCat(buffer, TTab[*object->p1144->p10]);
    NuStrCat(buffer, ")");
    return buffer;
  }
  return TTab[name_id];
}
