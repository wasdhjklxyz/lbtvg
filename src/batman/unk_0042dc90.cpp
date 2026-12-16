// batman/unk_0042dc90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

struct Cam0042ce40 {
  char pad0[0x58];
  f32 far_clip_override;
};
extern Cam0042ce40 global_camera;
extern i32 VehicleArea;
extern f32 DrawGameObjectsVehicleFarClip;
extern f32 DrawGameObjectsFarClip;
extern "C" void NuCameraSet(void *cam);
extern "C" void DrawGameObjectsDraw(i32 a);

// FUNCTION: LEGOBATMAN 0x0042ce40
void DrawGameObjects() {
  const f32 saved_far_clip = global_camera.far_clip_override;
  global_camera.far_clip_override =
      VehicleArea != 0 ? DrawGameObjectsVehicleFarClip : DrawGameObjectsFarClip;
  if (global_camera.far_clip_override > saved_far_clip) {
    global_camera.far_clip_override = saved_far_clip;
  }
  NuCameraSet(&global_camera);
  DrawGameObjectsDraw(0);
  global_camera.far_clip_override = saved_far_clip;
  NuCameraSet(&global_camera);
}

struct GameObject_s;
struct CharSysSpawnView {
  char pad0[0x1c];
  i16 *char_map;
};
extern CharSysSpawnView *apicharsys;
GameObject_s *AddGameObject();
void FUN_0040277a(GameObject_s *obj, u32 idx, void *arg);

// FUNCTION: LEGOBATMAN 0x0042d1c0
GameObject_s *FUN_0042d1c0(u32 idx, void *arg) {
  if (idx <= 0x147 && apicharsys->char_map[idx] != -1) {
    GameObject_s *obj = AddGameObject();
    if (obj == 0) {
      return 0;
    }
    FUN_0040277a(obj, idx, arg);
    return obj;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0042dc90
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042dd50
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042dd70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0042dc90(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk42de40V3 {
  f32 x, y, z;
};
struct Unk42de40Flags {
  int pad0;
  unsigned int flags;
};
struct Unk42de40 {
  char pad0[0x54];
  Unk42de40Flags *fl;
  char pad58[4];
  Unk42de40V3 pos;
  f32 f68;
  f32 f6c;
  char pad70[0x24d - 0x70];
  char f24d;
  char pad24e[0x98c - 0x24e];
  f32 timer;
  char pad990[8];
  f32 limit;
  char pad99c[0x9db - 0x99c];
  unsigned char type;
};
extern f32 FRAMETIME;
extern Unk42de40 *Player[8];
extern Unk42de40 *g_unk00ab3964;
extern const f32 g_unk00852304;

// FUNCTION: LEGOBATMAN 0x0042de40
void FUN_0042de40(Unk42de40 *o) {
  if (o->type == 0x23 || o->type == 0x24) {
    o->timer = o->timer + FRAMETIME;
    if (o->timer >= o->limit) {
      if (o->type == 0x24) {
        Unk42de40 *p = Player[0];
        if (o == p)
          p = g_unk00ab3964;
        o->pos = p->pos;
      }
      o->type = 0xff;
      if (!(o->fl->flags & 0x2000)) {
        o->f6c = g_unk00852304;
        o->f24d = 0;
      }
    }
  }
}

struct Unk42e480 {
  char pad0[0x98c];
  f32 a;
  char pad1[0x998 - 0x990];
  f32 b;
  char pad2[0x9db - 0x99c];
  char kind;
};

struct Unk42def0Fl {
  char pad0[0xbc];
  f32 f_bc;
};
struct Unk42def0Mid {
  char pad0[0x24];
  Unk42def0Fl *p24;
};
struct Unk42def0B {
  char pad0[0x54];
  Unk42def0Mid *f54;
  char pad1[0x9db - 0x58];
  u8 f9db;
};
struct Unk42def0A {
  char pad0[0x1fc];
  u32 f1fc;
};
struct Unk42def0C {
  char pad0[0x24d];
  u8 f24d;
  char pad1[0x9ed - 0x24e];
  u8 f9ed;
  char pad2[0x131c - 0x9ee];
  u8 f131c;
  char pad3[0x140c - 0x131d];
  u32 f140c;
};
extern "C" void FUN_004a3e80(void *a, void *b, i32 c);

// FUNCTION: LEGOBATMAN 0x0042def0
void FUN_0042def0() {
  Unk42de40 **a = Player;
  for (i32 ii = 0; ii < 2; ii++) {
    Unk42de40 **i = &Player[ii];
    if (*i != 0 && !(((Unk42def0A *)*i)->f1fc & 0x1000)) {
      for (i32 jj = 2; jj < 8; jj++) {
        Unk42de40 *o = Player[jj];
        if (o != 0 && !(((Unk42def0C *)o)->f9ed & 2) &&
            !(((Unk42def0C *)o)->f140c & 0x40000000) &&
            ((Unk42def0B *)o)->f9db != 0x24 &&
            ((Unk42def0B *)o)->f9db != 0x1f) {
          if (((Unk42def0C *)o)->f24d != 0 ||
              (((Unk42def0C *)o)->f131c == 1 &&
               (((Unk42def0B *)o)->f54->p24->f_bc > 0.0f))) {
            FUN_004a3e80(*i, o, 1);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0042e480
f32 FUN_0042e480(Unk42e480 *o) {
  if (o->kind == 0x23) {
    return NuSinApprox((i32)(o->a / o->b * 16384.0));
  }
  if (o->kind == 0x24) {
    return NuSinApprox(0x4000 - (i32)(o->a / o->b * -16384.0));
  }
  return 1.0f;
}
