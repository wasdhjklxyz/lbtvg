// batman/unk_005be5b0.cpp: TU of unknown name, found by its header-static
// copies; saga keeps this code in legoapi/items/base/game_object.cpp (Mac:
// ClearGameObjects .. GameObjectRotation).

#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x005be5b0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005be680
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005be5b0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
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

// from saga legoapi/characters/core/players.cpp
// FUNCTION: LEGOBATMAN 0x005bebf0
i32 UnderPlayerControl(GameObject_s *object) {
  if (object->b1fc & 0x80)
    return 1;
  if (object->p1158 != NULL && (object->p1158->b1fc & 0x80))
    return 1;
  return 0;
}
