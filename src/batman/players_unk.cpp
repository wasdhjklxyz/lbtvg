// batman/, file unknown: player activation (0x0043d430); saga keeps these in
// legoapi/characters/core/players.cpp.

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);

i32 qrand(void);

void NuVecRotateZ(NUVEC *out, NUVEC *input, NUANG angle);

struct Unk43d5b0 {
  char pad0[0x50];
  char **p50;
  char pad54[0x98c - 0x54];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 s9d0;
  char pad9d2[0x9db - 0x9d2];
  char c9db;
  char pad9dc[0x15b0 - 0x9dc];
  i16 s15b0;
};

f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);

// FUNCTION: LEGOBATMAN 0x0043d5b0
void FUN_0043d5b0(Unk43d5b0 *p) {
  p->c9db = -1;
  if (*(i32 *)(p->p50[3] + 0x200) != 0) {
    p->c9db = 0x41;
    p->s9d0 = 0x80;
    p->f98c = _AnimDuration(p->s15b0, 0x80, 0.0f, 0.0f, 1);
    p->f998 = 0.0f;
  }
}

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043d880
void SetKillPartMom(NUVEC *momentum) {
  momentum->x = 0.0f;
  momentum->y = 1.0f;
  momentum->z = 0.0f;
  NuVecRotateZ(momentum, momentum, qrand());
  NuVecRotateX(momentum, momentum, qrand());
}

struct Unk43eb20Stat {
  char pad0[0x12c];
  f32 thresh;
};
struct Unk43eb20Tgt {
  char pad0[0x54];
};
struct Unk43eb20Hold {
  char pad0[0x24];
  Unk43eb20Stat *stat;
};
struct Unk43eb20Tgt2 {
  char pad0[0x54];
  Unk43eb20Hold *hold;
};
struct Unk43eb20Obj {
  char pad0[0x24c];
  u8 b24c;
  char pad1[0x9db - 0x24d];
  char b9db;
  char pad2[0x140c - 0x9dc];
  u32 f140c;
  char pad3[0x1418 - 0x1410];
  u32 f1418;
};
extern i32 g_unk00960578;

void FUN_00505100(void *p, int a, int b, int c, f32 d, int e, int f, f32 g);
struct Unk43eab0Obj {
  char pad0[0x1160];
  void *f1160;
};

struct Unk43d9d0Fx {
  char pad0[0x960];
  i32 f960;
};
struct Unk43d9d0P8 {
  char pad0[8];
  Unk43d9d0Fx *p8;
};
struct Unk43d9d0World {
  char pad0[0x138];
  Unk43d9d0P8 *p138;
};
struct Unk43d9d0Obj {
  f32 mtx[12];
  f32 px, py, pz;
  char pad3c[0x80 - 0x3c];
  f32 dx, dy, dz;
  char pad8c[0x140 - 0x8c];
  u16 f140;
};
extern f32 FRAMETIME;
extern Unk43d9d0World *g_unk43d9d0World;
void NuMtxRotateZ(void *m, i32 a);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);

// STUB: LEGOBATMAN 0x0043d9d0
static void FUN_0043d9d0(Unk43d9d0Obj *o, f32 f) {
  f32 t[3];
  t[0] = o->dx * f + o->px;
  NuMtxRotateZ(o, o->f140);
  t[1] = o->dy * f + o->py;
  t[2] = o->dz * f + o->pz;
  o->px = t[0];
  o->py = t[1];
  o->pz = t[2];
  AddVariableShotDebrisEffectTimed1(g_unk43d9d0World->p138->p8->f960, t, 10,
                                    FRAMETIME, 0, 0, 0);
}

extern i32 g_unk0093ae68;
extern f32 g_unk0093af4c;
extern f32 g_unk0093af50[];
void NuMtxPreTranslate(void *m, void *t);
extern "C" void AddVariableShotDebrisEffectTimed3(i32 effect, void *pos,
                                                  f32 *vec, i32 count, f32 time,
                                                  i32 a, i32 b);

// STUB: LEGOBATMAN 0x0043da90
void FUN_0043da90(Unk43d9d0Obj *o, f32 f) {
  f32 v[3];
  *(i32 *)((char *)o + 0x134) = g_unk0093ae68;
  o->f140 = (u16)((f32)g_unk0093ae68 * FRAMETIME);
  NuMtxPreTranslate(o, g_unk0093af50);
  FUN_0043d9d0(o, f);
  v[0] = o->dx * g_unk0093af4c;
  v[1] = o->dy * g_unk0093af4c;
  v[2] = o->dz * g_unk0093af4c;
  AddVariableShotDebrisEffectTimed3(g_unk43d9d0World->p138->p8->f960, &o->px, v,
                                    10, FRAMETIME, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x0043eab0
void FUN_0043eab0(Unk43eab0Obj *o, int a, f32 f) {
  FUN_00505100(o, -1, -1, a, f, 0, 0, 0.0f);
  if (o->f1160)
    FUN_00505100(o->f1160, -1, -1, a, f, 0, 0, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x0043eb20
i32 FUN_0043eb20(u32 flags, Unk43eb20Obj *o, Unk43eb20Tgt2 *t) {
  if (t && (flags & 0x40) && o->b24c == 0xff && (o->f140c & 0x80000000) == 0) {
    char c = o->b9db;
    if (c != 0x74 && c != 0x30) {
      if (g_unk00960578 == -1 ||
          (c != g_unk00960578 && (o->f1418 & 0x4000) == 0)) {
        f32 r = (f32)(qrand() * 1.52587890625e-05 * 100.0);
        if (!(r > t->hold->stat->thresh)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005c39c0
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005c39f0
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005c3e00
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x005c3e70
static void NuPrim2DAddUVInline(f32 u, f32 v);
// FUNCTION: LEGOBATMAN 0x005c3e90
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005bba70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// The players TU's sin/cos copies (callers 0x5c1d80 and LoseHitPoints; the
// copies sit before SetPlayerIDs, which is in gameapi/gameobjects_unk.cpp).
// FUNCTION: LEGOBATMAN 0x005c11d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c1270
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c3660
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x005c38a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005c3920
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Header static (copies at 0x5129a0, 0x5145f0, 0x60fc10, 0x671e10): dst =
// a * b with an affine result (column 3 = 0, 0, 0, 1), through a 16-byte
// aligned temporary.
// STUB: LEGOBATMAN 0x005c3b60
// differs: x87 operand order in some products (the open NuMtxMul puzzle).
static void MtxMulAffineUnk005c3b60(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = a[0] * b[0] + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + b[1] * a[0] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + b[2] * a[0] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + a[7] * b[12];
  t[5] = a[5] * b[5] + b[1] * a[4] + a[6] * b[9] + a[7] * b[13];
  t[6] = a[5] * b[6] + b[2] * a[4] + a[6] * b[10] + a[7] * b[14];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + b[1] * a[8] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + b[2] * a[8] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + b[1] * a[12] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + b[2] * a[12] + a[14] * b[10] + a[15] * b[14];
  t[15] = 0.0f;
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

void Player_ClearContext(GameObject_s *obj, i32 a);
void Player_ResetContexts(GameObject_s *obj);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);

// FUNCTION: LEGOBATMAN 0x0043d430
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by) {
  f32 saved;
  AISCRIPTPROCESS_s *process;
  if (obj->b9db != 0x17 || obj->f98c < time) {
    saved = obj->f11cc;
    Player_ClearContext(obj, 1);
    if (obj->b9db != 0x3e) {
      Player_ResetContexts(obj);
      obj->f11cc = saved;
      process = (AISCRIPTPROCESS_s *)obj->process290;
      obj->b9db = 0x17;
      if (AIScriptSetBaseScriptStateByName(process, "BeenDeactivated"))
        AIScriptProcess(g_unk00960894->aiSys2bf8, obj, process, process,
                        FRAMETIME);
      if (obj->p50->p0c->p204 && !(obj->p50->p08->p204->flags4 & 2))
        obj->s9d0 = 0x81;
      else if (obj->p50->p0c->p104)
        obj->s9d0 = 0x41;
      else
        obj->s9d0 = obj->s162c;
      obj->f98c = time;
      obj->f998 = 0.0f;
      obj->b9df = 0;
      obj->f988 = 0.0f;
      NewBuzz(obj->p112c->pad0, 0.1f, 0);
      return 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);

// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;

char EdFileReadChar();

void EdFileRead(void *buf, i32 len);

// Empty debug hooks (0x5bba50 and 0x5bba60 are lone `ret`s); the Mac has
// _NuError and _NuDebugMsg at this spot.
static void NuErrorUnk005bba50(...) {}
static void NuDebugMsgUnk005bba60(...) {}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bba90
i32 GizmoFileReadName(char *name) {
  i32 name_length = EdFileReadChar();
  if (name_length != 0) {
    EdFileRead(name, name_length);
    return 1;
  }
  return 0;
}

struct GIZMO_s;

// Default_ADDGIZMOTYPE's output callbacks.
// FUNCTION: LEGOBATMAN 0x005bbac0
static i32 DefaultGizmo_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) { return 0; }

// FUNCTION: LEGOBATMAN 0x005bbad0
static char *DefaultGizmo_GetOutputName(GIZMO_s *gizmo, i32 output) {
  return "default";
}

// FUNCTION: LEGOBATMAN 0x005bbae0
static i32 DefaultGizmo_GetNumOutputs(GIZMO_s *gizmo) { return 1; }

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bbaf0
void *GizmoBufferAlloc(variptr_u *buffer, variptr_u *buffer_end, i32 size) {
  void *ptr = NULL;
  if (buffer != NULL && buffer_end != NULL) {
    if (buffer->addr + size < buffer_end->addr) {
      ptr = (void *)((buffer->addr + 15) & ~15);
      buffer->addr = ((buffer->addr + 15) & ~15) + size;
      memset(ptr, 0, size);
    } else {
      NuErrorUnk005bba50();
    }
  } else {
    NuErrorUnk005bba50();
  }
  return ptr;
}

typedef struct GIZMOTYPE_s {
  char name[0x20];   // 0x00
  char prefix[8];    // 0x20
  i16 progress_size; // 0x28
  u16 pad2a;
  GIZMOFNS fns;  // 0x2c
  void **buffer; // 0x9c
} GIZMOTYPE;

typedef struct GIZMOTYPES_s {
  i32 count;        // 0x00
  i32 unk4;         // 0x04
  GIZMOTYPE *types; // 0x08
} GIZMOTYPES;

// GLOBAL: LEGOBATMAN 0x00ab07f4
extern GIZMOTYPES *gizmotypes;

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);

// GLOBAL: LEGOBATMAN 0x00960118
ADDGIZMOTYPE Default_ADDGIZMOTYPE = {
    NULL,
    NULL,
    -1,
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, DefaultGizmo_GetOutput,
     DefaultGizmo_GetOutputName, DefaultGizmo_GetNumOutputs}};

i32 NuStrCpy(char *dst, const char *src);
int NuStrNCpy(char *dst, const char *src, int n);
int NuStrICmp(const char *a, const char *b);

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bbb40
void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end,
                        REGISTERGIZMOTYPEFN *register_gizmo_type_fns,
                        i32 unknown) {
  i32 ntypes = 0;
  if (gizmotypes != NULL) {
    NuErrorUnk005bba50();
    return;
  }
  if (register_gizmo_type_fns == NULL || *register_gizmo_type_fns == NULL)
    return;
  while (register_gizmo_type_fns[ntypes] != NULL)
    ntypes++;
  if (ntypes == 0)
    return;
  gizmotypes =
      (GIZMOTYPES *)GizmoBufferAlloc(buffer, buffer_end, sizeof(GIZMOTYPES));
  if (gizmotypes == NULL)
    return;
  gizmotypes->unk4 = unknown;
  gizmotypes->types = (GIZMOTYPE *)GizmoBufferAlloc(buffer, buffer_end,
                                                    ntypes * sizeof(GIZMOTYPE));
  if (gizmotypes->types == NULL)
    return;
  gizmotypes->count = ntypes;
  GIZMOTYPE *gizmo = gizmotypes->types;
  for (i32 n = 0; n < gizmotypes->count; n++, gizmo++) {
    ADDGIZMOTYPE *addgizmo = register_gizmo_type_fns[n](n);
    if (*addgizmo->prefix != '\0' && n > 0) {
      for (i32 i = 0; i < n; i++) {
        GIZMOTYPE *other = &gizmotypes->types[i];
        if (other->prefix[0] != '\0' &&
            NuStrICmp(addgizmo->prefix, other->prefix) == 0)
          NuErrorUnk005bba50(addgizmo->name, other->name);
      }
    }
    NuStrCpy(gizmo->name, addgizmo->name);
    NuStrNCpy(gizmo->prefix, addgizmo->prefix, sizeof(gizmo->prefix));
    gizmo->progress_size = addgizmo->progress_size;
    gizmo->fns.get_max_gizmos_fn = addgizmo->fns.get_max_gizmos_fn;
    gizmo->fns.add_gizmos_fn = addgizmo->fns.add_gizmos_fn;
    gizmo->fns.early_update_fn = addgizmo->fns.early_update_fn;
    gizmo->fns.late_update_fn = addgizmo->fns.late_update_fn;
    gizmo->fns.draw_fn = addgizmo->fns.draw_fn;
    gizmo->fns.panel_draw_fn = addgizmo->fns.panel_draw_fn;
    gizmo->fns.get_gizmo_name_fn = addgizmo->fns.get_gizmo_name_fn;
    gizmo->fns.get_output_fn = addgizmo->fns.get_output_fn;
    gizmo->fns.get_output_name_fn = addgizmo->fns.get_output_name_fn;
    gizmo->fns.get_num_outputs_fn = addgizmo->fns.get_num_outputs_fn;
    gizmo->fns.activate_fn = addgizmo->fns.activate_fn;
    gizmo->fns.activate_rev_fn = addgizmo->fns.activate_rev_fn;
    gizmo->fns.set_visibility_fn = addgizmo->fns.set_visibility_fn;
    gizmo->fns.get_visibility_fn = addgizmo->fns.get_visibility_fn;
    gizmo->fns.get_pos_fn = addgizmo->fns.get_pos_fn;
    gizmo->fns.using_special_fn = addgizmo->fns.using_special_fn;
    gizmo->fns.bolt_hit_plat_fn = addgizmo->fns.bolt_hit_plat_fn;
    gizmo->fns.get_best_bolt_target_fn = addgizmo->fns.get_best_bolt_target_fn;
    gizmo->fns.bolt_hit_fn = addgizmo->fns.bolt_hit_fn;
    gizmo->fns.allocate_progress_data_fn =
        addgizmo->fns.allocate_progress_data_fn;
    gizmo->fns.clear_progress_fn = addgizmo->fns.clear_progress_fn;
    gizmo->fns.store_progress_fn = addgizmo->fns.store_progress_fn;
    gizmo->fns.reset_fn = addgizmo->fns.reset_fn;
    gizmo->fns.reserve_buffer_space_fn = addgizmo->fns.reserve_buffer_space_fn;
    gizmo->fns.load_fn = addgizmo->fns.load_fn;
    gizmo->fns.pre_load_fn = addgizmo->fns.pre_load_fn;
    gizmo->fns.post_load_fn = addgizmo->fns.post_load_fn;
    gizmo->fns.add_level_sfx_fn = addgizmo->fns.add_level_sfx_fn;
    if (gizmo->fns.allocate_progress_data_fn != NULL && gizmotypes->unk4 != 0) {
      gizmo->buffer =
          (void **)GizmoBufferAlloc(buffer, buffer_end, gizmotypes->unk4 * 4);
      if (gizmo->buffer != NULL) {
        for (i32 i = 0; i < gizmotypes->unk4; i++)
          gizmo->buffer[i] =
              gizmo->fns.allocate_progress_data_fn(buffer, buffer_end);
      }
    }
  }
}

typedef struct GIZMOSET_s {
  GIZMOTYPE *type; // 0x00
  i32 count;       // 0x04
  i32 max_count;   // 0x08
  GIZMO *gizmos;   // 0x0c
  void *data;      // 0x10
} GIZMOSET;

struct GIZMOSYS_s {
  GIZMOSET *sets;  // 0x00
  char *error_log; // 0x04
  u16 flags;       // 0x08
};

// GLOBAL: LEGOBATMAN 0x00960114
extern i32 gizmoerrorlogsize;

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x005bbdd0
GIZMOSYS_s *CreateGizmoSys(void *world, variptr_u *buf, variptr_u *buf_end) {
  GIZMOSYS_s *gizmo_sys = NULL;
  if (gizmotypes != NULL) {
    gizmo_sys =
        (GIZMOSYS_s *)GizmoBufferAlloc(buf, buf_end, sizeof(GIZMOSYS_s));
    if (gizmo_sys != NULL) {
      gizmo_sys->sets = (GIZMOSET *)GizmoBufferAlloc(
          buf, buf_end, gizmotypes->count * sizeof(GIZMOSET));
      if (gizmo_sys->sets != NULL) {
        GIZMOTYPE *type = gizmotypes->types;
        GIZMOSET *set = gizmo_sys->sets;
        for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
          set->type = type;
          if (type->fns.get_max_gizmos_fn != NULL)
            set->max_count = type->fns.get_max_gizmos_fn(world);
          if (set->max_count != 0)
            set->gizmos = (GIZMO *)GizmoBufferAlloc(
                buf, buf_end, set->max_count * sizeof(GIZMO));
          if (type->fns.reserve_buffer_space_fn != NULL)
            set->data = type->fns.reserve_buffer_space_fn(world);
        }
      }
      if (gizmoerrorlogsize != 0)
        gizmo_sys->error_log =
            (char *)GizmoBufferAlloc(buf, buf_end, gizmoerrorlogsize);
    }
  }
  return gizmo_sys;
}

// Register-convention statics (sys in edx), only called by LoadGizmoSys.
// FUNCTION: LEGOBATMAN 0x005bbf10
static void GizmoSysUnk005bbf10(GIZMOSYS_s *gizmo_sys, void *world) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.pre_load_fn != NULL)
      type->fns.pre_load_fn(world, set->data);
  }
}

// FUNCTION: LEGOBATMAN 0x005bbf70
static void GizmoSysPostLoadUnk005bbf70(GIZMOSYS_s *gizmo_sys, void *world) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.post_load_fn != NULL)
      type->fns.post_load_fn(world, set->data);
  }
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005bbfd0
void AddLevelSfxGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, i32 *sfx_ids,
                         i32 *sfx_count, i32 max_sfx_count) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.add_level_sfx_fn != NULL)
      type->fns.add_level_sfx_fn(world, set->data, sfx_ids, sfx_count,
                                 max_sfx_count);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc040
void GizmoSysClearLevelProgress(void *world, i32 progress_index) {
  if (gizmotypes == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  for (i32 i = 0; i < gizmotypes->count; i++, type++) {
    if (type->fns.clear_progress_fn != NULL)
      type->fns.clear_progress_fn(world,
                                  type->buffer != NULL && progress_index >= 0 &&
                                          progress_index < gizmotypes->unk4
                                      ? type->buffer[progress_index]
                                      : NULL);
  }
}

// from saga legoapi/gizmo/base/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x005bc0a0
void GizmoSysStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                           i32 progress_index) {
  GizmoSysClearLevelProgress(world, progress_index);
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.store_progress_fn != NULL) {
      if (type->buffer != NULL && progress_index >= 0)
        type->fns.store_progress_fn(world, set->data,
                                    type->buffer[progress_index]);
      else
        type->fns.store_progress_fn(world, set->data, NULL);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005bc130
void GizmoSysReset(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.reset_fn != NULL) {
      if (type->buffer != NULL && progress_index >= 0)
        type->fns.reset_fn(world, set->data, type->buffer[progress_index]);
      else
        type->fns.reset_fn(world, set->data, NULL);
    }
  }
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bc1b0
void GizmoSysEarlyUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.early_update_fn != NULL)
      type->fns.early_update_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc220
void GizmoSysLateUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.late_update_fn != NULL)
      type->fns.late_update_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc290
void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.draw_fn != NULL)
      type->fns.draw_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc300
void GizmoSysPanelDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.panel_draw_fn != NULL)
      type->fns.panel_draw_fn(world, set->data, delta_time);
  }
}

i32 NuStrCmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x005bc370
i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name) {
  if (gizmotypes != 0 && gizmo_sys != 0 && name != 0) {
    for (i32 i = 0; i < gizmotypes->count; i++) {
      if (NuStrCmp(gizmotypes->types[i].name, name) == 0) {
        return i;
      }
    }
  }

  return -1;
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bc3d0
i32 ResetGizmoType(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
  if (type_id == -1 && name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id != -1) {
    GIZMOSET *set = &gizmo_sys->sets[type_id];
    set->count = 0;
    memset(set->gizmos, 0, set->max_count * sizeof(GIZMO));
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bc430
GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return NULL;
  if (name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id >= 0 && type_id < gizmotypes->count) {
    GIZMOSET *set = &gizmo_sys->sets[type_id];
    if (set->count < set->max_count) {
      GIZMO *gizmo = &set->gizmos[set->count];
      if (gizmo != NULL) {
        if (object != NULL)
          gizmo->object = object;
        gizmo->user_index = 0;
        gizmo->type_id = (u8)type_id;
        set->count++;
        return gizmo;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc4a0
GIZMO *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data) {
  if (gizmotypes != NULL && gizmo_sys != NULL && data != NULL) {
    if (type_id >= 0 && type_id <= gizmotypes->count) {
      GIZMOTYPE &type = gizmotypes->types[type_id];
      GIZMOSET &set = gizmo_sys->sets[type_id];
      if (type.fns.get_gizmo_name_fn != NULL) {
        GIZMO *gizmo = set.gizmos;
        for (i32 i = 0; i < set.count; ++i, ++gizmo) {
          if (gizmo->object == data)
            return gizmo;
        }
        return NULL;
      }
    } else {
      GIZMOTYPE *type = gizmotypes->types;
      GIZMOSET *set = gizmo_sys->sets;
      for (i32 type_index = 0; type_index < gizmotypes->count;
           ++type_index, ++type, ++set) {
        if (type->fns.get_gizmo_name_fn != NULL) {
          GIZMO *gizmo = set->gizmos;
          for (i32 i = 0; i < set->count; ++i, ++gizmo) {
            if (gizmo->object == data)
              return gizmo;
          }
        }
      }
    }
  }
  return NULL;
}

int NuStrICmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x005bc570
GIZMO *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
  if (gizmotypes != 0 && gizmo_sys != 0 && name != 0) {
    if (type_id >= 0 && type_id <= gizmotypes->count) {
      GIZMOTYPE &type = gizmotypes->types[type_id];
      GIZMOSET &set = gizmo_sys->sets[type_id];
      if (type.fns.get_gizmo_name_fn != 0) {
        GIZMO *gizmo = set.gizmos;
        for (i32 i = 0; i < set.count; ++i, ++gizmo) {
          char *gizmo_name = type.fns.get_gizmo_name_fn(gizmo);
          if (NuStrICmp(gizmo_name, name) == 0) {
            return gizmo;
          }
        }
      }
    } else {
      GIZMOTYPE *type = gizmotypes->types;
      GIZMOSET *set = gizmo_sys->sets;
      for (i32 type_index = 0; type_index < gizmotypes->count;
           ++type_index, ++type, ++set) {
        if (type->fns.get_gizmo_name_fn != 0) {
          GIZMO *gizmo = set->gizmos;
          for (i32 gizmo_index = 0; gizmo_index < set->count;
               ++gizmo_index, ++gizmo) {
            char *gizmo_name = type->fns.get_gizmo_name_fn(gizmo);
            if (NuStrICmp(gizmo_name, name) == 0) {
              return gizmo;
            }
          }
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bc670
char *GizmoGetName(GIZMO *gizmo) {
  GIZMOTYPES *types = gizmotypes;
  if (types == NULL || gizmo == NULL || gizmo->type_id >= types->count)
    return NULL;
  GIZMOGETGIZMONAMEFN get_name =
      types->types[gizmo->type_id].fns.get_gizmo_name_fn;
  if (get_name == NULL)
    return NULL;
  return get_name(gizmo);
}

// FUNCTION: LEGOBATMAN 0x005bc6b0
i32 GizmoGetNumOutputs(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL)
    return 0;
  if (gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_num_outputs_fn == NULL)
    return 1;
  return gizmotypes->types[gizmo->type_id].fns.get_num_outputs_fn(gizmo);
}

// FUNCTION: LEGOBATMAN 0x005bc700
i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 a, i32 b) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL)
    return 0;
  if (gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_output_fn == NULL)
    return 0;
  return gizmotypes->types[gizmo->type_id].fns.get_output_fn(gizmo, a, b);
}

// FUNCTION: LEGOBATMAN 0x005bc750
char *GizmoGetOutputName(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 output) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL)
    return NULL;
  if (gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_output_name_fn == NULL)
    return "default";
  return gizmotypes->types[gizmo->type_id].fns.get_output_name_fn(gizmo,
                                                                  output);
}

// FUNCTION: LEGOBATMAN 0x005bc7a0
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 active, i32 b) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL ||
      gizmo->type_id >= gizmotypes->count)
    return;
  if (gizmotypes->types[gizmo->type_id].fns.activate_fn == NULL)
    return;
  GIZMOTYPE *type = &gizmotypes->types[gizmo->type_id];
  if (active != 0 && type->fns.set_visibility_fn != NULL)
    type->fns.set_visibility_fn(gizmo, 1);
  type->fns.activate_fn(gizmo, active);
}

// FUNCTION: LEGOBATMAN 0x005bc800
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 visible,
                        i32 b) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL ||
      gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.set_visibility_fn == NULL)
    return;
  if (visible == 0 && gizmotypes->types[gizmo->type_id].fns.activate_fn != NULL)
    gizmotypes->types[gizmo->type_id].fns.activate_fn(gizmo, visible);
  gizmotypes->types[gizmo->type_id].fns.set_visibility_fn(gizmo, visible);
}

// FUNCTION: LEGOBATMAN 0x005bc870
i32 GizmoGetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL ||
      gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_visibility_fn == NULL)
    return 0;
  return gizmotypes->types[gizmo->type_id].fns.get_visibility_fn(gizmo);
}

// FUNCTION: LEGOBATMAN 0x005bc8b0
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
  if (gizmotypes != NULL && gizmo != NULL) {
    GIZMOGETPOSFN get_pos = gizmotypes->types[gizmo->type_id].fns.get_pos_fn;
    if (get_pos != NULL)
      return get_pos(gizmo);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc8f0
i32 GizmoGetGizmosUsingSpecial(GIZMOSYS_s *gizmo_sys, void *world,
                               GIZMO **result, i32 capacity, char *name) {
  i32 count = 0;
  if (gizmo_sys != NULL && gizmotypes != NULL && result != NULL) {
    for (i32 i = 0; i < gizmotypes->count && count < capacity; i++) {
      i32 (*using_special)(void *, void *, i32, char *) =
          gizmotypes->types[i].fns.using_special_fn;
      if (using_special != NULL) {
        i32 added =
            using_special(result + count, world, capacity - count, name);
        if (added == -1) {
          count = capacity;
        } else {
          count += added;
          if (count > capacity) {
            NuErrorUnk005bba50();
            return capacity;
          }
        }
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x005bc980
i32 GizmoGetGuid(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) { return -1; }

// FUNCTION: LEGOBATMAN 0x005bced0
i32 GizmoIsNameUnique(GIZMOSYS_s *gizmo_sys, char *name) {
  if (gizmo_sys != NULL && name != NULL) {
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 type_index = 0; type_index < gizmotypes->count;
         ++type_index, ++type, ++set) {
      if (type->fns.get_gizmo_name_fn == NULL)
        continue;
      GIZMO *gizmo = set->gizmos;
      for (i32 gizmo_index = 0; gizmo_index < set->count;
           ++gizmo_index, ++gizmo) {
        if (NuStrICmp(name, type->fns.get_gizmo_name_fn(gizmo)) == 0)
          return 0;
      }
    }
  }
  return 1;
}

unsigned char NuToUpper(unsigned char c);

// FUNCTION: LEGOBATMAN 0x005bcf60
i32 GizmoNameUsesPrefix(char *name, char *prefix) {
  if (name == NULL || prefix == NULL)
    return 0;
  while (*name != '\0') {
    if (NuToUpper(*name) != NuToUpper(*prefix))
      return 0;
    ++prefix;
    ++name;
  }
  return 1;
}

i32 NuStrLen(const char *s);

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bcfc0
i32 GizmoGetUniqueName(GIZMOSYS_s *gizmo_sys, char *prefix, char *name,
                       char *result, i32 result_size) {
  i32 suffix_number = 1;
  if (gizmo_sys != NULL && name != NULL && result != NULL) {
    for (i32 type_index = 0; type_index < gizmotypes->count; ++type_index) {
      if (NuStrICmp(prefix, gizmotypes->types[type_index].prefix) != 0 &&
          GizmoNameUsesPrefix(name, gizmotypes->types[type_index].prefix))
        return 0;
    }
    char suffix[16];
    char shortened_name[64];
    i32 name_length = NuStrLen(name);
    for (; suffix_number < 999; ++suffix_number) {
      sprintf(suffix, "%d", suffix_number);
      i32 suffix_length = NuStrLen(suffix);
      if (name_length + suffix_length >= result_size) {
        name_length = result_size - suffix_length;
        if (name_length <= 0)
          return 0;
        NuStrNCpy(shortened_name, name, name_length);
        name = shortened_name;
      }
      sprintf(result, "%s%s", name, suffix);
      if (GizmoIsNameUnique(gizmo_sys, result))
        return 1;
    }
  }
  return 0;
}

struct BOLT_s;

// FUNCTION: LEGOBATMAN 0x005bd130
i32 GizmoSys_BoltHitPlat(GIZMOSYS_s *gizmo_sys, void *world, BOLT_s *bolt,
                         unsigned char *hit) {
  if (gizmotypes != NULL && gizmo_sys != NULL && bolt != NULL) {
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
      if (type->fns.bolt_hit_plat_fn != NULL &&
          type->fns.bolt_hit_plat_fn(world, set->data, bolt, hit) != 0)
        return 1;
    }
  }
  return 0;
}

// Register-convention static (sys in esi), inlined into LoadGizmoSys.
// FUNCTION: LEGOBATMAN 0x005bd1b0
static void GizmoSysUnk005bd1b0(GIZMOSYS_s *gizmo_sys) {
  if (gizmo_sys != NULL && gizmo_sys->error_log != NULL)
    memset(gizmo_sys->error_log, 0, gizmoerrorlogsize);
  gizmo_sys->flags &= ~3;
}

int NuStrNCat(char *dst, const char *src, int n);

// Register-convention static: text in edi, gizmo_sys on the stack (ebx is
// never a parameter register, see common.h). The two length locals put
// gizmo_sys in ebx instead of esi.
// FUNCTION: LEGOBATMAN 0x005bd1e0
static void GizmoSys_WriteToErrorLog(GIZMOSYS_s *gizmo_sys, char *text) {
  if (gizmo_sys == NULL || gizmo_sys->error_log == NULL || text == NULL)
    return;
  i32 log_len = NuStrLen(gizmo_sys->error_log);
  i32 text_len = NuStrLen(text);
  if (log_len + text_len < gizmoerrorlogsize)
    NuStrNCat(gizmo_sys->error_log, text, gizmoerrorlogsize);
  else
    gizmo_sys->flags |= 1;
}

struct nugscn_s;
struct nuhspecial_s;
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bd230
i32 Gizmo_FindNuSpecial(nugscn_s *scene, nuhspecial_s *special, char *name,
                        i32 flags, GIZMOSYS_s *gizmo_sys, char *prefix,
                        char *suffix) {
  if (NuSpecialFind(scene, special, name, flags) != 0)
    return 1;
  if (gizmo_sys == NULL || gizmo_sys->error_log == NULL ||
      (gizmo_sys->flags & 4) == 0)
    return 0;
  GizmoSys_WriteToErrorLog(gizmo_sys, name);
  if (prefix != NULL) {
    GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
    GizmoSys_WriteToErrorLog(gizmo_sys, prefix);
  }
  if (suffix != NULL) {
    GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
    GizmoSys_WriteToErrorLog(gizmo_sys, suffix);
  }
  GizmoSys_WriteToErrorLog(gizmo_sys, "\n");
  return 0;
}

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 EdFileReadInt(void);
extern "C" i32 EdFileClose(void);

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x005bd2d0
void LoadGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, char *config_file) {
  char gizmo_name[32];
  char path[256];
  if (gizmo_sys == NULL)
    return;
  GizmoSysUnk005bbf10(gizmo_sys, world);
  gizmo_sys->flags |= 4;
  GizmoSysUnk005bd1b0(gizmo_sys);
  if (gizmotypes != NULL) {
    sprintf(path, "%s.giz", config_file);
    EdFileSetMedia(1);
    if (EdFileOpen(path, 0) != 0) {
      EdFileReadInt();
      i32 name_length = EdFileReadInt();
      while (name_length != 0) {
        if (name_length > 31)
          NuErrorUnk005bba50();
        memset(gizmo_name, 0, sizeof(gizmo_name));
        EdFileRead(gizmo_name, name_length);
        NuDebugMsgUnk005bba60(gizmo_name);
        i32 data_length = EdFileReadInt();
        i32 type_id = GizmoGetTypeIDByName(gizmo_sys, gizmo_name);
        if (type_id >= 0 && data_length > 0 && type_id < gizmotypes->count &&
            gizmotypes->types[type_id].fns.load_fn != NULL) {
          GIZMOSET *set = &gizmo_sys->sets[type_id];
          if (gizmotypes->types[type_id].fns.load_fn(world, set->data) != 0) {
            NuDebugMsgUnk005bba60(gizmo_name);
            name_length = EdFileReadInt();
            continue;
          }
        }
        NuDebugMsgUnk005bba60(gizmo_name);
        while (data_length != 0) {
          EdFileReadChar();
          data_length--;
        }
        name_length = EdFileReadInt();
      }
      EdFileClose();
    }
  }
  GizmoSysPostLoadUnk005bbf70(gizmo_sys, world);
  gizmo_sys->flags &= ~4;
}

struct GIZFLOW_s {
  u8 pad0[0xd];
  u8 pointers_need_reset; // 0x0d
};

void ResetGizFlowPointers(GIZFLOW_s *giz_flow);

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x005bd480
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW_s *giz_flow,
                       void *world) {
  if (gizmotypes != NULL && gizmo_sys != NULL) {
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 type_id = 0; type_id < gizmotypes->count;
         ++type_id, ++set, ++type) {
      ResetGizmoType(gizmo_sys, type_id, NULL);
      if (type->fns.add_gizmos_fn != NULL)
        type->fns.add_gizmos_fn(gizmo_sys, type_id, world, set->data);
    }
  }
  if (giz_flow != NULL && giz_flow->pointers_need_reset != 0)
    ResetGizFlowPointers(giz_flow);
}

// from saga legoapi/gizmo/base/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x005bd530
i32 GizmoTypeGetProgress(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index,
                         i32 type_id, char *name, void **result) {
  if (type_id == -1 && name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id == -1)
    return 0;
  GIZMOTYPE *type = &gizmotypes->types[type_id];
  if (type->buffer != NULL && progress_index >= 0 &&
      progress_index < gizmotypes->unk4)
    *result = type->buffer[progress_index];
  else
    *result = NULL;
  if (type->progress_size == -1) {
    NuErrorUnk005bba50();
    return 0;
  }
  return type->progress_size;
}

// from saga legoapi/gizmo/base/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x005bd5b0
void GizmoTypeStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                            i32 progress_index, i32 type_id, char *name) {
  if (type_id == -1 && name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id == -1)
    return;
  GIZMOTYPE *type = &gizmotypes->types[type_id];
  GIZMOSET *set = &gizmo_sys->sets[type_id];
  void *progress;
  if (type->buffer != NULL && progress_index >= 0 &&
      progress_index < gizmotypes->unk4)
    progress = type->buffer[progress_index];
  else
    progress = NULL;
  if (type->fns.clear_progress_fn != NULL)
    type->fns.clear_progress_fn(world, progress);
  if (type->fns.store_progress_fn != NULL)
    type->fns.store_progress_fn(world, set->data, progress);
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bd640
void GizmoActivateReverse(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 reverse,
                          i32 visibility, i32 c) {
  i32 command = 2;
  if (visibility != 0)
    command = 6;
  if (gizmo == NULL || gizmotypes == NULL ||
      gizmotypes->types[gizmo->type_id].fns.activate_rev_fn == NULL)
    return;
  command |= 1;
  if (gizmotypes->types[gizmo->type_id].fns.activate_rev_fn(gizmo, reverse,
                                                            command) == 0)
    return;
  command &= ~1;
  gizmotypes->types[gizmo->type_id].fns.activate_rev_fn(gizmo, reverse,
                                                        command);
  if (visibility != 0)
    GizmoSetVisibility(gizmo_sys, gizmo, reverse == 0, 1);
}

// FUNCTION: LEGOBATMAN 0x005c1860
GameObject_s *Player_FindByID(i32 id) {
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *object = Player[i];
    if (object != 0 && (object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
        object->type15b0 == id)
      return object;
  }
  return 0;
}

typedef struct PLAYERSTARTENTRY_s {
  nuvec_s *pos;
  u32 pad4[3];
} PLAYERSTARTENTRY;

// GLOBAL: LEGOBATMAN 0x00ab3710
extern PLAYERSTARTENTRY PlayerStart[8];

// FUNCTION: LEGOBATMAN 0x005c18b0
nuvec_s *Player_StartPos(GameObject_s *obj) {
  i32 index;
  if (obj->b24c >= 0 && obj->b24c < 8) {
    index = obj->b24c;
  } else {
    index = obj->b259;
  }
  index %= 8;
  return PlayerStart[index].pos != 0 ? PlayerStart[index].pos
                                     : PlayerStart[0].pos;
}

struct CHARACTERDATA_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x16 - 8];
  i16 icon_special; // 0x16
  u8 pad18[0x48 - 0x18];
};

// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA_s *CDataList;

struct Unk00a94740Entry {
  u8 pad0[0xc];
  i32 *abilities; // 0x0c
  u8 pad10[0x6c - 0x10];
};

struct Unk00a94740 {
  i32 count; // 0x00, AvailableToPlayer loop bound
  u8 pad4[0x18 - 4];
  Unk00a94740Entry *entries; // 0x18
  i16 *character_entry;      // 0x1c, -1 = none
};

// GLOBAL: LEGOBATMAN 0x00a94740
extern Unk00a94740 *g_unk00a94740;
// GLOBAL: LEGOBATMAN 0x00961a44
extern i16 g_unk00961a44;

// FUNCTION: LEGOBATMAN 0x005c1aa0
i32 CanPullLevers(i32 character_id) {
  u32 flags = CDataList[character_id].model_flags;
  if ((flags & 0x01000010) == 0x01000010)
    return 0;
  if (flags & 0x00040088)
    return 1;
  if (g_unk00961a44 != 0) {
    i16 entry = g_unk00a94740->character_entry[character_id];
    if (entry != -1 &&
        g_unk00a94740->entries[entry].abilities[g_unk00961a44] != 0)
      return 1;
  }
  return 0;
}

void Unk005cc1a0(GameObject_s *object, i32 a);
void Unk00659fb0(GameObject_s *object);
void Unk00606d20(GameObject_s *object);
void Unk00645490(GameObject_s *object);
void Unk0062fc50(GameObject_s *object);
void Unk0066d9c0(GameObject_s *object);
void Unk005f1f50(GameObject_s *object);
void Unk005ba400(GameObject_s *object);
void Unk005fed80(GameObject_s *object);

// GLOBAL: LEGOBATMAN 0x00ab39a8
extern void (*Player_ClearContextFn)(GameObject_s *object, i32 mode);

// FUNCTION: LEGOBATMAN 0x005c1b10
void Player_ClearContext(GameObject_s *object, i32 mode) {
  Unk005cc1a0(object, 0);
  Unk00659fb0(object);
  if (Player_ClearContextFn != 0)
    Player_ClearContextFn(object, mode);
  Unk00606d20(object);
  Unk00645490(object);
  Unk0062fc50(object);
  object->flags1310 &= ~0x6000;
  Unk0066d9c0(object);
  Unk005f1f50(object);
  Unk005ba400(object);
  Unk005fed80(object);
}

// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;

i32 qrand(void);
void ReleaseTakeOver(GameObject_s *object, i32 unk);

// FUNCTION: LEGOBATMAN 0x005c1b80
void Player_ResetContexts(GameObject_s *object) {
  object->f9e8 = 0.0f;
  object->b9ec = -1;
  if (object->flags130c & 0x80000)
    object->weapon_scale = 1.0f;
  else
    object->weapon_scale = 0.0f;
  object->weapon_scale_rate = 5.0f;
  object->f11cc = 0.0f;
  object->weapon_scale_state = 0;
  object->f11d4 = 0.0f;
  object->b9db = -1;
  object->f11c4 = 0.0f;
  object->b9e0 = 0;
  object->b9df = 0;
  object->p112c->flags5a &= ~4;
  object->p112c->flags5a &= ~0x10;
  object->flags130c &= ~0x400;
  object->i11bc = 0;
  object->i11b0 = 0;
  i32 r = qrand();
  object->f11f0 = 0.0f;
  object->f1204 = 0.0f;
  object->f1208 = 0.0f;
  object->f11d0 = 0.0f;
  object->b132b = r / 0x8000;
  object->f1228 = 0.0f;
  object->f123c = 0.0f;
  object->s12fc = -1;
  object->s1300 = -1;
  object->s1302 = -1;
  object->s9d2 = 0;
  object->b9d8 = 0;
  object->b131c = 0;
  if (object->b9db == g_unk009604c0)
    ReleaseTakeOver(object, 1);
  object->f1250 = 0.0f;
  object->f1264 = 0.0f;
  object->f1270 = 0.0f;
  object->f1274 = 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ab39ac
extern void (*SetPlayerControlFn)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00ab399c
extern f32 g_unk00ab399c[2];

struct Flags1fc {
  u32 low : 7;
  u32 active : 1; // bit 7
  u32 high : 24;
};

// FUNCTION: LEGOBATMAN 0x005c1cc0
void SetPlayerControl(GameObject_s *object, i32 on) {
  ((Flags1fc *)&object->flags1fc)->active = on;
  if (SetPlayerControlFn != 0)
    SetPlayerControlFn(object);
  if ((object->flags1fc & 0x80) && (object->b24c == 0 || object->b24c == 1))
    g_unk00ab399c[object->b24c] = 0.0f;
}

struct GAMECAMERA_s {
  u8 pad0[0x1fc];
  u16 input_yaw; // 0x1fc
};

// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;

i32 RotDiff(u16 current, u16 target);

// STUB: LEGOBATMAN 0x005c1d20
// close: orig loads pad->input_angle into ecx before obj->u246 and adds the
// camera yaw from memory; ours loads the camera yaw first.
i32 MovingBackwards(GameObject_s *object) {
  Unk_GameObject112c *pad = object->p112c;
  if (pad->operator_data != 0 && pad->f28 != 0.0f) {
    i32 difference =
        RotDiff(pad->input_angle + GameCam->input_yaw, object->u246);
    if (difference < -0x4000 || difference > 0x4000)
      return 1;
  }
  return 0;
}

float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// Mac body compared: furthest active player, optionally with an ability bit.
// FUNCTION: LEGOBATMAN 0x005c21b0
bool FindFurthestPlayerFromVec(nuvec_s *position, GameObject_s **found,
                               f32 &distance, bool check_ability, u32 ability) {
  *found = NULL;
  distance = 0.0f;
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && (Player[i]->b1fc & 0x80)) {
      f32 d = NuVecDistSqr(&Player[i]->position, position, NULL);
      if (d > distance || *found == NULL) {
        if (!check_ability || (Player[i]->p54->p24->flags13c & ability)) {
          distance = d;
          *found = Player[i];
        }
      }
    }
  }
  return *found ? true : false;
}

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

struct HINT_s {
  u8 pad0[0x16];
  u8 b16; // 0x16, PlayerToggle_UpdateHint: nonzero = no toggle hint
};

// FUNCTION: LEGOBATMAN 0x005c2b40
i32 PlayerToggle_UpdateHint(HINT_s *hint) {
  if ((g_unk00960894->area != NULL && (g_unk00960894->area->flags & 0x40)) ||
      hint->b16 != 0 || FreePlay == 0 ||
      (player != NULL && (player->b1fc & 0x80) && player->p1158 != NULL) ||
      (player2 != NULL && (player2->b1fc & 0x80) && player2->p1158 != NULL))
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005c2bb0
i32 Players_BothActive() {
  if (Player[0] != 0 && (Player[0]->flags1fc & 0x80) && Player[1] != 0 &&
      (Player[1]->flags1fc & 0x80)) {
    return 1;
  }
  return 0;
}

typedef struct CHEAT_s {
  u32 pad0[4];
} CHEAT_s;

// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[];
// GLOBAL: LEGOBATMAN 0x00960b08
extern i32 g_unk00960b08;
// GLOBAL: LEGOBATMAN 0x00960674
extern i32 g_unk00960674;
// GLOBAL: LEGOBATMAN 0x00960678
extern i32 g_unk00960678;

i32 Cheat_IsOn(CHEAT_s *cheat);

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

struct Unk_GameObject1144 {
  u8 pad0[0x14];
  u8 flags14; // 0x14
};

// GLOBAL: LEGOBATMAN 0x00960b10
extern i32 g_unk00960b10;

// FUNCTION: LEGOBATMAN 0x005c2be0
i32 Player_HasInvincibility(GameObject_s *object) {
  if (Cheats_CheckFlags(0x80) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2c20
i32 Player_HasFastBuild(GameObject_s *player) {
  if (Cheats_CheckFlags(0x4000) != 0)
    return 1;
  if (player != 0 && player->f1278 > 0.0f)
    return 1;
  return (player->p54->p24->b150 >> 1) & 1;
}

// FUNCTION: LEGOBATMAN 0x005c2c70
i32 Player_HasDeflectBolts(GameObject_s *object) {
  if (Cheats_CheckFlags(0x80000) != 0)
    return 1;
  if (object->p1144 != 0 && (object->p1144->flags14 & 4) &&
      g_unk00960b10 != 0 && Cheat_IsOn(&g_unk00936f10[g_unk00960b10]))
    return 1;
  if (object->f1278 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2ce0
i32 Player_HasDoubleBoltDamage(GameObject_s *object) {
  if (Cheats_CheckFlags(2) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

typedef struct BOLT_s {
  u8 pad0[0xf0];
  unsigned __int64 flags; // 0xf0
} BOLT_s;

// FUNCTION: LEGOBATMAN 0x005c2d10
i32 Player_HasDoubleBoltDamage_FromBolt(BOLT_s *bolt) {
  i32 player;
  if (bolt->flags & 1)
    player = 0;
  else if (bolt->flags & 2)
    player = 1;
  else
    return 0;
  return Player_HasDoubleBoltDamage(Player[player]);
}

// FUNCTION: LEGOBATMAN 0x005c2d90
i32 Player_HasDoubleWeaponDamage(GameObject_s *object) {
  if (Cheats_CheckFlags(0x400) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2dd0
i32 Player_HasFastDig(GameObject_s *object) {
  if (Cheats_CheckFlags(0x8000000) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2e10
i32 Player_HasFastMech(GameObject_s *object) {
  if (Cheats_CheckFlags(0x10000000) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005c2e50
i32 ActivePlayerInRange(nuvec_s *position, float range_squared,
                        float *distance_squared) {
  f32 distance;
  i32 i;
  for (i = 0; i < 8; i++) {
    if (Player[i] != 0 && (Player[i]->flags1fc & 0x80) &&
        (distance = NuVecDistSqr(&Player[i]->v80, position, 0)) <
            range_squared) {
      if (distance_squared != 0)
        *distance_squared = distance;
      return 1;
    }
  }
  return 0;
}

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
  u8 pad0[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x22b - 0x140];
  i8 weapon22b; // 0x22b
  u8 pad22c[0x240 - 0x22c];
} GCDATA;

// GLOBAL: LEGOBATMAN 0x00acb82c
extern GCDATA *GCDataList;

i32 InStory(void);
i32 HasFlagsUnk00641360(u32 flags);

// FUNCTION: LEGOBATMAN 0x005c2ed0
i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144,
                      i32 weapon, i32 (*fn)(GAMECHARACTERDATA_s *),
                      i32 require_all) {
  i32 i;
  for (i = 0; i < 8; i++) {
    GameObject_s *obj = Player[i];
    Unk_GameObject54 *cd;
    if (obj == NULL || (cd = obj->p54) == NULL)
      continue;
    if (flags1144 != 0) {
      if (obj->p1144 != NULL &&
          (*(u32 *)&obj->p1144->flags14 & flags1144) == flags1144) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (character_flags != 0) {
      if ((cd->model_flags & character_flags) == character_flags) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (ability_flags != 0) {
      if ((cd->p24->flags13c & ability_flags) == ability_flags) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (weapon != -1) {
      if (((GCDATA *)cd->p24)->weapon22b == weapon) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (fn != NULL) {
      if (fn((GCDATA *)cd->p24))
        return 1;
    } else if (require_all)
      return 1;
  }
  if (!InStory()) {
    for (i = 0; i < g_unk00a94740->count; i++) {
      if (g_unk00a94740->character_entry[i] == -1)
        continue;
      if ((GCDataList[i].flags13c & 0x80000000) && !Cheats_CheckFlags(0x100))
        continue;
      if (flags1144 != 0) {
        if (HasFlagsUnk00641360(flags1144)) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (character_flags != 0) {
        if ((CDataList[i].model_flags & character_flags) == character_flags) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (ability_flags != 0) {
        if ((GCDataList[i].flags13c & ability_flags) == ability_flags) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (weapon != -1) {
        if (GCDataList[i].weapon22b == weapon) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (fn != NULL) {
        if (fn(&GCDataList[i]))
          return 1;
      } else if (require_all)
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c30e0
i32 GetMaxHitPoints(GameObject_s *obj) {
  if (obj->b24c != -1 && g_unk00960b08 != -1 &&
      Cheat_IsOn(&g_unk00936f10[g_unk00960b08]))
    return g_unk00960678;
  return g_unk00960674;
}

// FUNCTION: LEGOBATMAN 0x005c3120
void SetHitPoints(GameObject_s *obj, i32 hp) {
  obj->current_hp = (u8)hp;
  if ((i8)hp > (i32)(u32)obj->hitpoints) {
    obj->current_hp = obj->hitpoints;
  }
}

// FUNCTION: LEGOBATMAN 0x005c3150
void Players_UpdateHitPoints(void) {
  i32 maxhp;
  i32 i;
  if (g_unk00960b08 != -1 && Cheat_IsOn(&g_unk00936f10[g_unk00960b08]))
    maxhp = g_unk00960678;
  else
    maxhp = g_unk00960674;
  for (i = 0; i < 8; i++) {
    if (Player[i] != 0) {
      if (maxhp > Player[i]->hitpoints)
        Player[i]->current_hp =
            Player[i]->current_hp * maxhp / Player[i]->hitpoints;
      Player[i]->hitpoints = (u8)maxhp;
      if (Player[i]->current_hp > Player[i]->hitpoints)
        Player[i]->current_hp = Player[i]->hitpoints;
    }
  }
}

struct GAMEMESSAGE_s {
  u8 pad000[0x101];
  i8 player; // 0x101, 0/1 = that player's pad, else all players
};

// 0x60 bytes per player; only the pad pointer is evidenced.
struct Unk00a96388 {
  nupad_s *pad; // 0x00
  u8 pad04[0x60 - 4];
};

// GLOBAL: LEGOBATMAN 0x00a96388
extern Unk00a96388 g_unk00a96388[];

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);

// FUNCTION: LEGOBATMAN 0x005c32c0
void LoseHP_EndDelay(GAMEMESSAGE_s *message) {
  i8 player = message->player;
  if (player != 0 && player != 1)
    NewRumbleAllPlayers(0.0f, 0.0f, 1, 0);
  else
    NewBuzzFrames(g_unk00a96388[player].pad, 1, 0);
}

// Mac: struct HEARTPOS (0x18 bytes: the heart LoseHitPoints sends flying).
typedef struct HEARTPOS_s {
  u32 pad00[3];
  f32 scale; // 0x0c
  u32 pad10;
  i32 index; // 0x14, 16-byte entry in WORLD->p2b04
} HEARTPOS;

typedef struct ADDGAMEMSG_s {
  char *text;       // 0x00
  void *position;   // 0x04
  void *target;     // 0x08
  f32 scale;        // 0x0c
  f32 target_scale; // 0x10
  u8 red;           // 0x14
  u8 green;         // 0x15
  u8 blue;          // 0x16
  u8 alpha;         // 0x17
  u32 flags;        // 0x18
  f32 duration;     // 0x1c
  f32 delay;        // 0x20
  u32 pad24;
  void *p28; // 0x28
  u32 pad2c[3];
  void (*end_fn)(GAMEMESSAGE_s *); // 0x38
  u32 pad3c[4];
  i8 player; // 0x4c
  u8 b4d;
  u16 w4e;
} ADDGAMEMSG;

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x009cca6c
extern f32 g_unk009cca6c;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x0094380c
extern f32 g_unk0094380c;
// GLOBAL: LEGOBATMAN 0x009606a4
extern f32 PANEL_HITPOINTSX;
// GLOBAL: LEGOBATMAN 0x009606a8
extern f32 PANEL_HEARTY;
// GLOBAL: LEGOBATMAN 0x009606ac
extern f32 HEARTSIZE;
// GLOBAL: LEGOBATMAN 0x009606b8
extern f32 BOSSHEARTY;
// GLOBAL: LEGOBATMAN 0x009606bc
extern f32 BOSSHEARTSIZE;
// GLOBAL: LEGOBATMAN 0x00960710
extern f32 LOSEHEARTMSGTIME;
// GLOBAL: LEGOBATMAN 0x00960714
extern f32 LOSEHEARTMSGSCALE2;
// GLOBAL: LEGOBATMAN 0x00ab39c4
extern GameObject_s *drawbosshitpoints;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;

void *AddGameMsg(ADDGAMEMSG *message);
i32 CanDrawCoins(WORLDINFO_s *world);
i32 DrawHitPoints(GameObject_s *obj, f32 x, f32 y, f32 size, f32 a, i32 type,
                  f32 scale, i32 b, HEARTPOS *pos);

// Close: frame slots differ (bob shares y's slot, not scale's) and the
// target_scale fmul takes [esi+0xc] as fld instead of memory operand.
// STUB: LEGOBATMAN 0x005c3310
void LoseHitPoints(GameObject_s *obj, i32 count) {
  ADDGAMEMSG msg;
  HEARTPOS heart;
  HEARTPOS *pos;
  f32 bob, x, y, size, scale, delay;
  i32 coins, type, player;

  if (count < 1)
    return;
  delay = 0.0f;
  msg = AddGameMsg_Default;
  bob = g_unk0094380c + (STATSPOSY - g_unk0094380c) *
                            NuSinApprox((i32)(g_unk009cca6c * 16384.0f));
  coins = CanDrawCoins(WORLD);
  heart.index = -1;
  if (obj == Player[0] && (obj->flags1fc & 0x80)) {
    player = 0;
    x = -PANEL_HITPOINTSX;
    pos = &heart;
    type = 2;
    if (coins)
      y = bob;
    else
      y = PANEL_HEARTY + bob;
    size = HEARTSIZE;
    scale = 1.0f;
    if (Paused && pause_i_pad != player)
      scale = 0.5f;
  } else if (obj == Player[1] && (obj->flags1fc & 0x80)) {
    player = 1;
    x = PANEL_HITPOINTSX;
    pos = &heart;
    type = 8;
    if (coins)
      y = bob;
    else
      y = PANEL_HEARTY + bob;
    size = HEARTSIZE;
    scale = 1.0f;
    if (Paused && pause_i_pad != player)
      scale = 0.5f;
  } else if ((obj->flags140c & 0x80000000) && obj == drawbosshitpoints) {
    x = 0.0f;
    pos = &heart;
    type = 0;
    y = BOSSHEARTY;
    size = BOSSHEARTSIZE;
    scale = 1.0f;
    player = -1;
  } else {
    pos = NULL;
  }
  for (; count > 0; count--) {
    if (obj->current_hp <= 0)
      return;
    if (pos != NULL) {
      if (DrawHitPoints(obj, x, y, size, 1.0f, type, scale, 1, pos) == 2) {
        void *gm;
        msg.position = pos;
        msg.p28 = (u8 *)WORLD->p2b04 + pos->index * 16;
        msg.scale = pos->scale;
        msg.target_scale = pos->scale * LOSEHEARTMSGSCALE2;
        msg.flags = 0x1c020;
        msg.alpha = 0x80;
        msg.duration = LOSEHEARTMSGTIME;
        msg.end_fn = LoseHP_EndDelay;
        msg.delay = delay;
        msg.player = player;
        gm = AddGameMsg(&msg);
        if (gm != NULL && delay == 0.0f)
          LoseHP_EndDelay((GAMEMESSAGE_s *)gm);
        delay += 0.1f;
      }
    }
    obj->current_hp--;
  }
}

// FUNCTION: LEGOBATMAN 0x005c35b0
i32 CanPullLeversUnk005c35b0(i32 character_id) {
  if (GCDataList[character_id].flags13c & 0x10)
    return 0;
  return CanPullLevers(character_id) != 0;
}

typedef struct STATUSCOLLECT_s {
  u16 completion_points; // 0x00
  u8 gold_bricks;        // 0x02
  u8 flags;              // 0x03, 1: 100%, 2: all gold bricks
} STATUSCOLLECT_s;

// GLOBAL: LEGOBATMAN 0x00ab08ac
extern STATUSCOLLECT_s *Game_CompletionSave;
// GLOBAL: LEGOBATMAN 0x00ab39c0
extern i32 g_unk00ab39c0;

// The two customisable character ids (saga CharacterCustomiser).
struct Unk00acad34 {
  u8 pad0[0x84];
  i16 id_weirdo1; // 0x84
  i16 id_weirdo2; // 0x86
};
// GLOBAL: LEGOBATMAN 0x00acad34
extern Unk00acad34 *g_unk00acad34;

// saga misc/supportall.cpp body (player, 100% flag, customiser ids) behind
// one more Batman global; Mac file order puts SuperWeirdo here.
// FUNCTION: LEGOBATMAN 0x005c35e0
i32 SuperWeirdo(GameObject_s *object) {
  if (g_unk00ab39c0 != 0 && (object->b1fc & 0x80) &&
      Game_CompletionSave != NULL && (Game_CompletionSave->flags & 1) &&
      g_unk00acad34 != NULL &&
      (object->type15b0 == g_unk00acad34->id_weirdo1 ||
       object->type15b0 == g_unk00acad34->id_weirdo2))
    return 1;
  return 0;
}

extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index);

struct IDMTL_s {
  u8 pad0[0x74];
  u16 tid; // 0x74
};

struct VuVec;
struct numtl_s;

struct IDVEC_s {
  f32 x, y, z, w;
};

struct IDVEC2_s;
struct InteractiveDisplay {
  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  void RenderRectangle(VuVec const &pos, f32 width, f32 height,
                       u32 const &colour, numtl_s *mtl, f32 depth) const;
  void RenderSquare(VuVec const &pos, f32 size, u32 const &colour, numtl_s *mtl,
                    f32 depth) const;
  i32 Unk005c3ed0(WORLDINFO_s *world);
  void UpdateWhiteNoise(f32 dt);
  void RenderWhiteNoise(f32 alpha) const;
  void UpdateInGameSurfaceData();

  // vtable 0x0085d75c, see src/batman/unk_004f6ca0.cpp
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual f32 GetDisplayAspectRatio() const;                               // 17
  virtual void LoadSettings(char *name);                                   // 18
  virtual f32 GetTextScaleMultiplier() const;                              // 19
  virtual void Vfn20();                                                    // 20
  virtual i32 IsCameraTransitioning() const;                               // 21

  void UpdateBackgroundAlpha(f32 dt);
  void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character,
                                 i32 alt) const;
  void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
  void Unk005c3f20(const IDVEC_s &v);
  static const char *Unk005c3f50();
  char *Unk005c3f60();
  IDMTL_s *Unk005c3f70() const;
  char *Unk005c3f80();
  void RenderStrobePattern();
  u8 Unk005c3f90() const;
  void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl,
                   f32 depth, i32 flag);
  void Unk005c3fd0(void *a, void *b);

  u8 pad4[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  nuhspecial_s special90;     // 0x090
  u8 pad09c[0x100 - 0x9c];
  IDVEC_s v100; // 0x100
  u8 pad110[0x200 - 0x110];
  IDVEC_s v200; // 0x200
  IDVEC_s v210; // 0x210
  f32 f220;     // 0x220
  i32 i224;     // 0x224
  i32 i228;     // 0x228
  f32 f22c;     // 0x22c
  u8 pad230[0x234 - 0x230];
  f32 f234;                  // 0x234
  f32 f238;                  // 0x238, strobe phase
  char texture_name_a[0x40]; // 0x23c
  char texture_name_b[0x40]; // 0x27c
  IDMTL_s *mtl_a;            // 0x2bc
  IDMTL_s *mtl_b;            // 0x2c0
  IDMTL_s *interlace_mtl;    // 0x2c4
  IDMTL_s *strobe_mtl;       // 0x2c8
  IDMTL_s *white_noise_mtl;  // 0x2cc
  u16 noise[50];             // 0x2d0
  f32 f334;                  // 0x334
  f32 f338;                  // 0x338
  i32 i33c;                  // 0x33c
};

struct IDWorldScene_s {
  u8 pad0[0x140];
  nugscn_s *scene; // 0x140
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005c3ed0
i32 InteractiveDisplay::Unk005c3ed0(WORLDINFO_s *world) {
  nuhspecial_s *sp = &special90;
  if (!NuSpecialExistsFn(sp) || ((IDWorldScene_s *)world)->scene != sp->scene) {
    if (!NuSpecialFind(((IDWorldScene_s *)world)->scene, sp, transition_name,
                       1))
      return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005c4080
void *InteractiveDisplay::GetFirstSpecialMaterial(nugscn_s *scene, char *name) {
  nuhspecial_s special;
  NuSpecialFind(scene, &special, name, 0);
  return NuSpecialGetMtl(&special, 0);
}

class DynamicTextureManager {
public:
  u16 Unk0067aae0(char *name, WORLDINFO_s *world);
};

// GLOBAL: LEGOBATMAN 0x00ad2d78
extern DynamicTextureManager g_unk00ad2d78;

void NuMtlUpdate(IDMTL_s *mtl);

// FUNCTION: LEGOBATMAN 0x005c3f20
void InteractiveDisplay::Unk005c3f20(const IDVEC_s &v) {
  v100.x = v.x;
  v100.y = v.y;
  v100.z = v.z;
  v100.w = v.w;
}

// FUNCTION: LEGOBATMAN 0x005c3f50
const char *InteractiveDisplay::Unk005c3f50() {
  return "stuff/interactivedisplay/common/interlacepattern";
}

// FUNCTION: LEGOBATMAN 0x005c3f60
char *InteractiveDisplay::Unk005c3f60() { return texture_name_a; }

// FUNCTION: LEGOBATMAN 0x005c3f70
IDMTL_s *InteractiveDisplay::Unk005c3f70() const { return mtl_a; }

// FUNCTION: LEGOBATMAN 0x005c3f80
char *InteractiveDisplay::Unk005c3f80() { return texture_name_b; }

// FUNCTION: LEGOBATMAN 0x005c3f90
u8 InteractiveDisplay::Unk005c3f90() const { return (u8)(f234 * 128.0f); }

void Unk00716660(void *a, void *b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x005c3fd0
void InteractiveDisplay::Unk005c3fd0(void *a, void *b) {
  Unk00716660(a, b, 1, 0);
}

// FUNCTION: LEGOBATMAN 0x005c3ff0
void InteractiveDisplay::DumpLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (GetUsesInterlacePattern() && interlace_mtl != 0) {
      interlace_mtl->tid = 0;
      NuMtlUpdate(interlace_mtl);
    }
    if (mtl_a != 0) {
      mtl_a->tid = 0;
      NuMtlUpdate(mtl_a);
    }
    if (mtl_b != 0) {
      mtl_b->tid = 0;
      NuMtlUpdate(mtl_b);
    }
    i228 = 0;
  }
}

extern WORLDINFO_s *WORLD;

float NuRandFloat(void);
unsigned int NuRandInt(void);

void __stdcall FUN_005c40b0(f32 *out, f32 *in);
void NuCameraTransformScreenClip(f32 *screen, f32 *world, i32 count, f32 *mtx);

// STUB: LEGOBATMAN 0x005c4550
void __stdcall FUN_005c4550(f32 *screen, f32 x, f32 y, f32 z) {
  __declspec(align(16)) f32 out[4];
  __declspec(align(16)) f32 in[4];
  in[0] = x;
  in[1] = y;
  in[2] = z;
  in[3] = 1.0f;
  FUN_005c40b0(out, in);
  NuCameraTransformScreenClip(screen, out, 1, 0);
}

void __stdcall FUN_005c4310(f32 *out, f32 x, f32 y, f32 z);

// FUNCTION: LEGOBATMAN 0x005c45a0
void __stdcall FUN_005c45a0(f32 x, f32 y, f32 z) {
  __declspec(align(16)) f32 out[4];
  FUN_005c4310(out, x, y, z);
  (*g_unk029dcd34)->x = out[0];
  (*g_unk029dcd34)->y = out[1];
  (*g_unk029dcd34)->z = out[2];
  (*g_unk029dcd34)++;
  g_unk029dcd38++;
}

// STUB: LEGOBATMAN 0x005c4610
int FUN_005c4610(float *a, float *b) {
  float d[4];
  d[0] = b[0] - a[0];
  d[1] = b[1] - a[1];
  d[2] = b[2] - a[2];
  d[3] = b[3] - a[3];
  if (1.0f > a[0] || 1.0f > a[1]) {
    if (0.0f <= b[0] || 0.0f <= b[1]) {
      return 1;
    }
  } else {
    return 1;
  }
  if (0.0f > b[0]) {
    b[0] = 0.0f;
    b[2] = (1.0f - a[0]) * d[2] / d[0] + a[2];
  }
  if (0.0f > b[1]) {
    b[1] = 0.0f;
    b[3] = (1.0f - a[1]) * d[3] / d[1] + a[3];
  }
  if (1.0f > a[0]) {
    a[0] = 1.0f;
    a[2] = b[2] - b[0] * d[2] / d[0];
  }
  if (1.0f > a[1]) {
    a[1] = 1.0f;
    a[3] = b[3] - b[1] * d[3] / d[1];
  }
  return 0;
}
// write it here

// STUB: LEGOBATMAN 0x005c4740
void Unk_RotateScaledAround(f32 *v, f32 *c, i32 angle, f32 k) {
  v[0] -= c[0];
  v[1] -= c[1];
  f32 xk = v[0] * k;
  v[0] = xk;
  f32 a = NuSinApprox(angle + 0x4000);
  f32 b = NuSinApprox(angle);
  f32 nx = xk * a - b * v[1];
  v[1] = b * v[0] + v[1] * a;
  v[0] = nx / k;
  v[0] = v[0] + c[0];
  v[1] = v[1] + c[1];
}

struct UnkCamView {
  virtual void v0();
};
extern f32 g_unk960870, g_unk960874, g_unk960878, g_unk96087c;

// STUB: LEGOBATMAN 0x005c4b20
void UnkCamBuild(UnkCamView *self, f32 *p, f32 a, f32 b, i32 **q, i32 r,
                 f32 s) {}

// FUNCTION: LEGOBATMAN 0x005c55a0
void FUN_005c55a0(i32 unused, f32 *dir, f32 *p1, f32 *p2) {
  f32 t;
  __declspec(align(16)) f32 v[3];
  p2[2] = p1[2];
  t = p1[1] + p2[1];
  t = t * 0.5;
  t = (t - p2[1]) / dir[1];
  v[0] = dir[0] * t;
  v[1] = dir[1] * t;
  v[2] = dir[2] * t;
  p2[0] = p2[0] + v[0];
  p2[1] = p2[1] + v[1];
  p2[2] = p2[2] + v[2];
  v[0] = dir[0] * t;
  v[1] = dir[1] * t;
  v[2] = dir[2] * t;
  p1[0] = p1[0] - v[0];
  p1[1] = p1[1] - v[1];
  p1[2] = p1[2] - v[2];
}

struct NearestPlayerView {
  char pad0[0xb0];
  NUVEC pos;
  f32 NearestPlayerDist();
};

// STUB: LEGOBATMAN 0x005c6270
f32 NearestPlayerView::NearestPlayerDist() {
  f32 a = 0.0f;
  NUVEC p;
  __declspec(align(16)) NUVEC d;
  if (Player[0]) {
    p = Player[0]->position;
    d.x = pos.x - p.x;
    d.y = pos.y - p.y;
    d.z = pos.z - p.z;
    a = NuFsqrt(d.x * d.x + d.y * d.y + d.z * d.z);
  }
  if (Player[1]) {
    p = Player[1]->position;
    d.x = pos.x - p.x;
    d.y = pos.y - p.y;
    d.z = pos.z - p.z;
    f32 b = NuFsqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (Player[0]) {
      if (b > a) {
        return a;
      }
    }
    a = b;
  }
  return a;
}

extern f64 g_unk00851018;
extern f64 g_unk0085e5e0;
extern f64 g_unk008543d8;
extern f64 g_unk0086a1e8;
extern f64 g_unk00866ad0;
extern f64 g_unk00851528;
f32 *NuCameraGetAxes(void);
i32 FUN_0073c990(f64 v);

struct __declspec(align(16)) Unk005c63c0V {
  f32 x, y, z, w;
};

// STUB: LEGOBATMAN 0x005c63c0
void __stdcall FUN_005c63c0(f32 *m, f32 *out) {
  f32 s1 =
      NuSinApprox(0x4000 - (i32)((f32)(NuCameraGetAxes()[16] * g_unk00851018) *
                                 g_unk0085e5e0));
  f32 r = NuSinApprox((i32)((f32)(NuCameraGetAxes()[16] * g_unk00851018) *
                            g_unk008543d8)) /
          s1;
  Unk005c63c0V v[2];
  v[0].x = r * g_unk0086a1e8;
  v[0].y = r;
  v[1].x = r * g_unk00866ad0;
  v[1].y = r * g_unk00851528;
  f32 *p = &v[0].x;
  m[0] = p[0];
  m[1] = p[1];
  m[2] = 1.0f;
  m[3] = 1.0f;
  m[8] = v[1].x;
  m[9] = v[1].y;
  m[10] = 1.0f;
  m[11] = 1.0f;
  NuVec4Copy(m + 4, m + 8);
  m[5] = m[1];
  NuVec4Copy(m + 12, m);
  m[13] = m[9];
  memcpy(out, NuCameraGetAxes(), 64);
}

// FUNCTION: LEGOBATMAN 0x005c65f0
void InteractiveDisplay::UpdateWhiteNoise(f32 dt) {
  if (GetUsesWhiteNoise()) {
    for (i32 i = 0; i < 50; i++) {
      noise[i] = 0;
      if (!(f334 < 1.0f && NuRandFloat() > f334))
        noise[i] = (i32)(NuRandInt() >> 25) * 64 / 128 + 64;
    }
  }
}

class DynamicMaterialManager {
public:
  void *GetMaterial(char const *a, char const *b, int c);
  static i32 IsDynamicMaterial(numtl_s *mtl);
};

struct IDSTROBEMTL_s {
  u8 pad0[0x54];
  f32 r, g, b;
};

struct IDVEC2_s {
  f32 x, y;
};

// STUB: LEGOBATMAN 0x005c6c80
void InteractiveDisplay::RenderStrobePattern() {
  IDSTROBEMTL_s *m = (IDSTROBEMTL_s *)strobe_mtl;
  u8 b = 16, g = 16, r = 16;
  if (m != 0 && !DynamicMaterialManager::IsDynamicMaterial((numtl_s *)m)) {
    b = (u8)(m->r * 16.0);
    g = (u8)(m->g * 16.0);
    r = (u8)(m->b * 16.0);
  }
  f32 t = -0.2f;
  do {
    IDVEC2_s pos = {0.0f, 0.0f};
    IDVEC2_s size = {1.0f, 1.0f};
    f32 y = t + f238;
    pos.y = y;
    size.y = y + 0.075;
    Unk005c47e0(&pos, &size, ((0x400 | r) << 8 | g) << 8 | b,
                (numtl_s *)strobe_mtl, f22c, 0);
    t = t + 0.2;
  } while (t < 1.2);
}

// FUNCTION: LEGOBATMAN 0x005c6de0
void InteractiveDisplay::UpdateBackgroundAlpha(f32 dt) { f234 = 1.0f; }

// Raw view of the WORLDINFO_s special table (0x2b04): 16-byte entries.
struct IDSPECIAL_s {
  nuhspecial_s special;
  u32 pad;
};

struct IDWORLD_s {
  u8 pad0[0x2b04];
  IDSPECIAL_s *specials; // 0x2b04
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005c5d80
void *InteractiveDisplay::GetCharacterIconMaterial(WORLDINFO_s *world,
                                                   i32 character,
                                                   i32 alt) const {
  void *mtl = 0;
  i32 index = CDataList[character].icon_special;
  if (alt)
    index++;
  if (index != -1 &&
      NuSpecialExistsFn(&((IDWORLD_s *)world)->specials[index].special))
    mtl = NuSpecialGetMtl(&((IDWORLD_s *)world)->specials[index].special, 0);
  return mtl;
}

// FUNCTION: LEGOBATMAN 0x005c5df0
void *InteractiveDisplay::GetFrameMaterial(WORLDINFO_s *world,
                                           i32 index) const {
  void *mtl = 0;
  if (index > -1 &&
      NuSpecialExistsFn(&((IDWORLD_s *)world)->specials[index].special))
    mtl = NuSpecialGetMtl(&((IDWORLD_s *)world)->specials[index].special, 0);
  return mtl;
}

// FUNCTION: LEGOBATMAN 0x005c64e0
i32 InteractiveDisplay::IsVisible() const {
  if (WORLD == 0)
    return 0;
  if (NuStrICmp(level_name, (char *)WORLD) != 0)
    return 0;
  if (i228 == 0)
    return 0;
  if (i224 == 0)
    return 0;
  if ((v200.x < -1.0f && v210.x < -1.0f) || (v200.x > 1.0f && v210.x > 1.0f) ||
      (v200.y < -1.0f && v210.y < -1.0f) || (v200.y > 1.0f && v210.y > 1.0f) ||
      (v200.z < 0.0f && v210.z < 0.0f) || (v200.z > 1.0f && v210.z > 1.0f))
    return 0;
  return 1;
}

struct VUFNT;
VUFNT *NuQFntDuplicate(VUFNT *font, i32 flags, i32 render_plane, variptr_u *buf,
                       variptr_u *buf_end);

// GLOBAL: LEGOBATMAN 0x00ab39cc
extern VUFNT *InteractiveDisplayQFont3DZ;
// GLOBAL: LEGOBATMAN 0x00ad7434
extern VUFNT *g_unk00ad7434;

// GLOBAL: LEGOBATMAN 0x00ad2af8
extern DynamicMaterialManager g_dynamicMaterialManager;

// FUNCTION: LEGOBATMAN 0x005c71d0
void InteractiveDisplay::InitializePerm(char *name, variptr_u *buf,
                                        variptr_u *end) {
  if (InteractiveDisplayQFont3DZ == 0 && g_unk00ad7434 != 0)
    InteractiveDisplayQFont3DZ =
        NuQFntDuplicate(g_unk00ad7434, 0x4c, 2, buf, end);
  if (GetUsesWhiteNoise())
    white_noise_mtl = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(0, 0, 4);
  if (GetUsesStrobePattern())
    strobe_mtl = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(0, 0, 6);
  if (GetUsesInterlacePattern())
    interlace_mtl = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(
        "stuff/interactivedisplay/common/interlacepattern", level_name, 5);
  mtl_a = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(texture_name_a,
                                                          level_name, 1);
  if (GetUsesOverlayTexture())
    mtl_b = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(texture_name_b,
                                                            level_name, 7);
  f238 = 0.0f;
  i224 = 0;
  i228 = 0;
  f338 = 1000.0f;
  i33c = 0;
  f220 = 1.0f;
  f334 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x005c7300
void InteractiveDisplay::InitializeLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (GetUsesInterlacePattern() && interlace_mtl != 0) {
      interlace_mtl->tid = g_unk00ad2d78.Unk0067aae0(
          "stuff/interactivedisplay/common/interlacepattern", world);
      NuMtlUpdate(interlace_mtl);
    }
    if (mtl_a != 0) {
      mtl_a->tid = g_unk00ad2d78.Unk0067aae0(texture_name_a, world);
      NuMtlUpdate(mtl_a);
    }
    if (mtl_b != 0) {
      mtl_b->tid = g_unk00ad2d78.Unk0067aae0(texture_name_b, world);
      NuMtlUpdate(mtl_b);
    }
    i224 = 0;
    i228 = Unk005c3ed0(world);
    f338 = 1000.0f;
    i33c = 0;
    f334 = 1.0f;
  }
}

struct Unk005c7400Vec4 {
  f32 x, y, z, w;
};
void __stdcall FUN_005c5660(Unk005c7400Vec4 *v, i32 n, i32 a, f32 f, f32 g,
                            i32 b, i32 c, i32 d, i32 e, i32 h, i32 i);

// STUB: LEGOBATMAN 0x005c7400
void __stdcall Unk005c7400(Unk005c7400Vec4 *a, Unk005c7400Vec4 *b, f32 f, i32 c,
                           i32 d, i32 e, i32 g) {
  __declspec(align(16)) f32 v[8];
  v[0] = a->x;
  v[1] = a->y;
  v[2] = a->z;
  v[3] = a->w;
  v[4] = b->x;
  v[5] = b->y;
  v[6] = b->z;
  v[7] = b->w;
  FUN_005c5660((Unk005c7400Vec4 *)v, 2, 1, f, 1.0f, d, c, 0, 0, e, g);
}

// FUNCTION: LEGOBATMAN 0x005c7480
void InteractiveDisplay::Render() { RenderWhiteNoise(1.0f); }

// FUNCTION: LEGOBATMAN 0x005c7fa0
void InteractiveDisplay::Update(f32 dt) {
  UpdateInGameSurfaceData();
  f234 = 1.0f;
  UpdateWhiteNoise(dt);
  if (GetUsesStrobePattern()) {
    f238 += dt * 0.2f;
    f238 = f238 > 0.2f ? 0.0f : f238;
  }
  if (IsInteractiveMode() != i33c) {
    f338 = 0.0f;
    i33c = IsInteractiveMode();
  } else {
    f338 += dt;
  }
}

// Mac order: RenderRectangle(VuVec const&, float, float, ...), RenderSquare.
// FUNCTION: LEGOBATMAN 0x005c4c30
void InteractiveDisplay::RenderSquare(VuVec const &pos, f32 size,
                                      u32 const &colour, numtl_s *mtl,
                                      f32 depth) const {
  RenderRectangle(pos, size, size, colour, mtl, depth);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_players_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  v[5] = NuFsign(a);
  NuVec4Copy(v + 4, v);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_players_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
  MtxMulAffineUnk005c3b60(v, v + 16, v + 32);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_players_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005c3e00(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005c3e70(f32 *v, i32 i) {
  NuPrim2DAddUVInline(v[0], v[1]);
  NuPrim2DAddXYZInline(v[0], v[1], v[2]);
}
