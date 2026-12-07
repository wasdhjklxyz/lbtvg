// batman/unk_005be5b0.cpp: TU of unknown name, found by its header-static
// copies; saga keeps this code in legoapi/items/base/game_object.cpp (Mac:
// ClearGameObjects .. GameObjectRotation).

#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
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
