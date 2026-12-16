// batman/unk_00501900.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00501900
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00501900(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Node00501bd0 {
  Node00501bd0 *next;
  char pad[0x20];
  struct {
    char pad[2];
    u16 id;
  } *info;
};
struct Mid00501bd0 {
  char pad[0x24];
  Node00501bd0 *head;
};
struct Top00501bd0 {
  char pad[0x34];
  Mid00501bd0 *mid;
};
struct Obj00501bd0 {
  char pad[0x15b0];
  u16 key;
};
extern u16 dat_009363e4;
extern u16 dat_00936498;
extern Top00501bd0 *dat_009ca128;
extern Top00501bd0 *dat_009ca12c;

struct Unk00501a40Obj {
  char pad[0xd8];
  void *f_d8;
};
struct Unk00501a40Gizmo {
  void *first;
};
struct Unk00501a40World {
  char pad[0x2b0c];
  void *gizmoSys;
};
struct GameObject_s;
extern Unk00501a40World *WORLD;
extern Unk00501a40Gizmo *g_unk009ca180[];
extern GameObject_s *g_unk009c9fd0[];
void GizmoActivate(void *gizmo_sys, void *gizmo, i32 active, i32 b);
i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b,
                      i32 c);
void FUN_00505100(void *p, int a, int b, int c, f32 d, int e, int f, f32 g);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00501a40
void Unk00501a40(Unk00501a40Obj *obj) {
  void *v = obj->f_d8;
  if (v == 0)
    return;
  for (i32 i = 0; i < 2; i++) {
    if (g_unk009ca180[i] != 0 && g_unk009ca180[i]->first == v) {
      GizmoActivate(WORLD->gizmoSys, g_unk009ca180[i], 1, 1);
      GizmoBlowupBlowup(g_unk009ca180[i]->first, 1, -1, 1, 0, 1);
      if (g_unk009c9fd0[i] != 0) {
        FUN_00505100(g_unk009c9fd0[i], -1, -1, 1, 0.0f, 0, 0, 0.0f);
        KillGameObject(g_unk009c9fd0[i], 2, 0);
      }
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00501bd0
void FUN_00501bd0(Obj00501bd0 *obj, i32 *out, i32 *count) {
  Top00501bd0 *t;
  if (obj->key == dat_009363e4) {
    t = dat_009ca128;
  } else if (obj->key == dat_00936498) {
    t = dat_009ca12c;
  } else {
    return;
  }
  if (t == 0) {
    return;
  }
  Mid00501bd0 *m = t->mid;
  if (m == 0) {
    return;
  }
  for (Node00501bd0 *n = m->head; n != 0; n = n->next) {
    if (*count >= 0x20) {
      break;
    }
    u16 id = n->info->id;
    if (id != 0xffff) {
      out[*count] = (i16)id;
      (*count)++;
    }
  }
}
