// gameapi/gizturret_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "gizmo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZTURRET_s {
  u32 pad0[2];
  char name[0x10]; // 0x08
  void *parts;     // 0x18
  u8 pad1c[0x24 - 0x1c];
  nuvec_s position; // 0x24
  nuvec_s v30;      // 0x30
  nuvec_s v3c;      // 0x3c
  nuvec_s v48;      // 0x48
  u8 pad54[0x58 - 0x54];
  i32 i58; // 0x58
  i32 i5c; // 0x5c
  u8 pad60[0x64 - 0x60];
  i32 i64;        // 0x64
  i32 i68;        // 0x68
  i32 i6c;        // 0x6c
  i32 i70;        // 0x70
  nuvec_s v74[6]; // 0x74
  u8 padbc[0xec - 0xbc];
  f32 fec; // 0xec
  f32 ff0; // 0xf0
  f32 ff4; // 0xf4
  u8 padf8[0xfc - 0xf8];
  f32 ffc;      // 0xfc
  f32 f100;     // 0x100
  f32 f104;     // 0x104
  u32 flags108; // 0x108
  i16 s10c;     // 0x10c
  u8 pad10e[0x110 - 0x10e];
  i16 s110;     // 0x110
  i16 s112;     // 0x112
  nuvec_s v114; // 0x114
  f32 f120;     // 0x120
  i16 s124;     // 0x124, resolved in PostLoad when flags bit 8 is set
  i16 sfx126;   // 0x126
  i16 s128;     // 0x128
  i16 sfx12a;   // 0x12a
  u8 pad12c;
  char b12d; // 0x12d
  u8 b12e;   // 0x12e
  u8 b12f;   // 0x12f
  u8 b130;   // 0x130
  u8 shots;  // 0x131
  u8 fired;  // 0x132
  u8 pad133;
  i16 s134; // 0x134
  u8 pad136[0x138 - 0x136];
  i16 sfx138; // 0x138
  u16 b0 : 1;
  u16 active : 1;  // 0x13a bit 1
  u16 visible : 1; // 0x13a bit 2
  u16 b3 : 1;
  u16 b4 : 1;
  u16 b5 : 1;
  u16 b6 : 1;
  u16 b7 : 1;
  u16 b8 : 1;
  u16 b9 : 1;
  u16 b10 : 1;
  u16 b11 : 1;
} GIZTURRET_s;

typedef struct GIZTURRETSYS_s {
  GIZTURRET_s *turrets; // 0x00
  void *pool;           // 0x04
  u16 count;            // 0x08
  u16 max;              // 0x0a
} GIZTURRETSYS_s;

typedef struct GIZTURRETPROGRESS_s {
  u32 visible[2]; // 0x00
  u32 active[2];  // 0x08
  u32 a10[2];     // 0x10
  u32 a18[2];     // 0x18
  u32 a20[2];     // 0x20
  u32 a28[2];     // 0x28
  u8 shots[0x40]; // 0x30
} GIZTURRETPROGRESS;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void Unk00604f10(void *parts, i32 visible);
i16 Unk005de820(void *world, i32 id);
extern "C" int sprintf(char *buf, const char *fmt, ...);

// GLOBAL: LEGOBATMAN 0x00ad1fec
extern char GizTurret_OutputNameBuf[];

typedef struct TURRETANIMOBJ_s {
  struct TURRETANIMOBJ_s *next; // 0x00
  u8 pad4[0x24 - 4];
  u8 *object_data; // 0x24
} TURRETANIMOBJ;

typedef struct TURRETANIMSET_s {
  u8 pad0[0x24];
  TURRETANIMOBJ *objects; // 0x24
} TURRETANIMSET;

struct AREADATA_s {
  u8 pad0[0x7c];
  u32 flags7c; // 0x7c
};

// GLOBAL: LEGOBATMAN 0x00967a18
extern u8 g_unk00967a18; // turret file version

i32 EdFileReadInt();
char EdFileReadChar();
i16 EdFileReadShort();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
void GizmoFileReadGameAnimSet(void *set, void *world,
                              void (*fn)(TURRETANIMOBJ *, u8), u8 version,
                              char *type_name, char *name);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);
extern "C" i32 GetSfxId(char *name);
i32 BoltType_FindIDByName(char *name, void *world);

// FUNCTION: LEGOBATMAN 0x0065fac0
static void GizTurret_ClearUnk0065fac0(GIZTURRET_s *turret) {
  if (turret == NULL)
    return;
  void *parts = turret->parts;
  memset(turret, 0, sizeof(GIZTURRET_s));
  turret->flags108 |= 0x802;
  turret->ffc = 1.0f;
  turret->f100 = 8.0f;
  turret->f104 = 8.0f;
  turret->b0 = 0;
  turret->b11 = 0;
  turret->parts = parts;
  turret->b12f = 1;
  turret->shots = 1;
  turret->sfx12a = -1;
  turret->sfx126 = -1;
  turret->sfx138 = -1;
  turret->b130 = 1;
  turret->s124 = -1;
  turret->b12d = -1;
  if (g_unk00960894->area != NULL && (g_unk00960894->area->flags7c & 1))
    turret->f120 = 12.0f;
  else
    turret->f120 = 1.75f;
}

// FUNCTION: LEGOBATMAN 0x0065fb80
static void GizTurret_ReadAnimSetData(TURRETANIMOBJ *object, u8 version) {
  if (object == NULL || version <= 2)
    return;
  u32 fallback;
  u8 *data = object->object_data;
  if (data == NULL)
    data = (u8 *)&fallback;
  if (g_unk00967a18 > 4) {
    data[0] = EdFileReadChar();
    data[1] = EdFileReadChar();
  } else {
    data[0] = (u8)EdFileReadShort();
  }
}

// FUNCTION: LEGOBATMAN 0x0065fbc0
i32 GizTurrets_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
  char name[0x100];
  u8 version = EdFileReadChar();
  sys->count = EdFileReadShort();
  if (sys->count == 0)
    return 1;
  GIZTURRET_s *turret = sys->turrets;
  for (i32 i = 0; i < sys->count; i++, turret++) {
    GizTurret_ClearUnk0065fac0(turret);
    EdFileRead(turret->name, 0x10);
    GizmoFileReadGameAnimSet(turret->parts, world, GizTurret_ReadAnimSetData,
                             version, "GizTurret", turret->name);
    EdFileReadNuVec(&turret->position);
    EdFileReadNuVec(&turret->v30);
    EdFileReadNuVec(&turret->v3c);
    EdFileReadNuVec(&turret->v48);
    turret->i58 = EdFileReadInt();
    turret->i5c = EdFileReadInt();
    turret->i64 = EdFileReadInt();
    turret->i68 = EdFileReadInt();
    turret->i6c = EdFileReadInt();
    turret->i70 = EdFileReadInt();
    if (version > 1)
      turret->flags108 = EdFileReadInt();
    turret->b130 = EdFileReadChar();
    for (i32 k = 0; k < turret->b130; k++)
      EdFileReadNuVec(&turret->v74[k]);
    turret->fec = EdFileReadFloat();
    turret->ff0 = EdFileReadFloat();
    turret->ff4 = EdFileReadFloat();
    turret->ffc = EdFileReadFloat();
    turret->f100 = EdFileReadFloat();
    turret->f104 = EdFileReadFloat();
    turret->s10c = EdFileReadShort();
    turret->s110 = EdFileReadShort();
    turret->s112 = EdFileReadShort();
    EdFileReadNuVec(&turret->v114);
    if (version >= 6)
      turret->f120 = EdFileReadFloat();
    else if (world->area != NULL && (world->area->flags7c & 1))
      turret->f120 = 12.0f;
    else
      turret->f120 = 1.75f;
    turret->b12f = EdFileReadChar();
    if (version > 3) {
      turret->shots = EdFileReadChar();
      turret->s128 = EdFileReadShort();
    }
    if (GizmoFileReadName(name))
      turret->b12d = BoltType_FindIDByName(name, world);
    if (GizmoFileReadName(name))
      turret->sfx12a = GetSfxId(name);
    if (GizmoFileReadName(name))
      turret->sfx126 = GetSfxId(name);
    if (version >= 7 && GizmoFileReadName(name))
      turret->sfx138 = GetSfxId(name);
    if (GizmoFileReadName(name)) {
      turret->s124 = GizmoBlowupGetNameTableId(name);
      if (turret->s124 != -1)
        turret->b8 = 1;
    }
    turret->s134 = EdFileReadShort();
    if (version <= 4) {
      i32 j = 0;
      for (TURRETANIMOBJ *obj = ((TURRETANIMSET *)turret->parts)->objects;
           obj != NULL; obj = obj->next, j++) {
        u8 *d = obj->object_data;
        if (j == 0)
          d[1] = 1;
        else if (j == 1)
          d[1] = 2;
        else if (d[0] & 1)
          d[1] = 3;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0065ff20
void GizTurrets_PostLoad(void *world, void *sys_ptr) {
  GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  GIZTURRET_s *turret = sys->turrets;
  for (i32 i = 0; i < sys->count; i++, turret++) {
    if (turret->b8) {
      turret->s124 = Unk005de820(world, turret->s124);
      turret->b8 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006600f0
void GizTurret_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
    turret->active = active != 0;
    if (turret->active) {
      turret->b4 = 0;
      turret->b5 = 0;
      turret->fired = 0;
      turret->b12e = turret->b12f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00660150
i32 GizTurret_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo != NULL && gizmo->object != NULL) {
    GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
    if (query & 1) {
      if (turret->active)
        return value;
      turret->b4 = 0;
      return value == 0;
    }
    turret->active = value == 0;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006601c0
static void GizTurret_SetVisible(GIZTURRET_s *turret, i32 visible) {
  if (turret != NULL) {
    Unk00604f10(turret->parts, visible);
    turret->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006601f0
void GizTurret_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    GizTurret_SetVisible((GIZTURRET_s *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x00660230
nuvec_s *GizTurret_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZTURRET_s *)gizmo->object)->position;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00661a70
i32 GizTurrets_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_turrets;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00661a90
void GizTurrets_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                          void *sys_ptr) {
  GIZTURRETSYS_s *sys = (GIZTURRETSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->turrets[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->turrets[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x00661af0
char *GizTurret_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZTURRET_s *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x00661b10
i32 GizTurret_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
  switch (output) {
  case 0:
    if (turret->b4 || turret->b5)
      return 1;
    break;
  case 1:
    if (turret->b7)
      return 1;
    break;
  case 2:
    if (turret->fired >= turret->shots)
      return 1;
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00661b60
char *GizTurret_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "destroyed";
  case 1:
    return "fired";
  case 2:
    if (gizmo->object != NULL) {
      sprintf(GizTurret_OutputNameBuf, "Fired %d Shots",
              ((GIZTURRET_s *)gizmo->object)->shots);
      return GizTurret_OutputNameBuf;
    }
    break;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00661bb0
i32 GizTurret_GetNumOutputs(GIZMO *gizmo) { return 3; }

// FUNCTION: LEGOBATMAN 0x00661bc0
void *GizTurrets_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZTURRETPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x00661be0
void GizTurrets_ClearProgress(void *world, void *progress_ptr) {
  GIZTURRETPROGRESS *progress = (GIZTURRETPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->a10, 0, sizeof(progress->a10));
    memset(progress->a18, 0, sizeof(progress->a18));
    memset(progress->a20, 0, sizeof(progress->a20));
    memset(progress->a28, 0, sizeof(progress->a28));
    memset(progress->shots, 0xff, sizeof(progress->shots));
  }
}

// FUNCTION: LEGOBATMAN 0x00661c30
GIZTURRET_s *GizTurret_FindByName(GIZTURRETSYS_s *system, char *name) {
  GIZTURRET_s *turret = 0;
  if (system != 0 && name != 0) {
    turret = system->turrets;
    for (i32 i = 0; i < system->count; ++i, ++turret) {
      if (NuStrICmp(turret->name, name) == 0) {
        return turret;
      }
    }
  }
  return turret;
}

#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0065f9d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0065fa70
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0065faa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct GIZAIMESSAGE_s {
  NULISTLNK links;     // 0x00
  char name[0x20];     // 0x08
  f32 value;           // 0x28
  i8 output_values[8]; // 0x2c
  i8 output_count;     // 0x34
  u8 field_0x35;
  u16 flags; // 0x36, bit 0 add as gizmo, bit 1 gizmo added
};

struct GIZAIMESSAGESYS_s {
  i32 count;                // 0x00
  GIZAIMESSAGE_s *messages; // 0x04
  NULISTHDR free_list;      // 0x08
  NULISTHDR active_list;    // 0x10
};

// GLOBAL: LEGOBATMAN 0x00967b98
extern char gizaimessage_prefix[];

extern "C" void NuLinkedListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuLinkedListAppend(NULISTHDR *list, NULISTLNK *node);
i32 NuStrNICmp(const char *a, const char *b, i32 n);
i32 NuStrNCpy(char *dst, const char *src, i32 n);
int sprintf(char *buf, const char *fmt, ...);

// from saga legoapi/gizmo/base/gizmessage.cpp
// STUB: LEGOBATMAN 0x006633c0
// body right; orig gives the "return out" path its own /GS epilogue (with a
// dead "mov esi, eax"), ours tail-merges it into the main one.
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *out) {
  GIZAIMESSAGE_s *msg = 0;
  char local[0x20];
  if (sys != 0) {
    msg = out;
    if (out != 0)
      return out;
    if (name != 0) {
      if (NuStrIStr((char *)name, gizaimessage_prefix) != 0) {
        sprintf(local, "%s", name);
      } else {
        if (NuStrLen(name) + NuStrLen(gizaimessage_prefix) + 1 >= 0x20)
          return 0;
        sprintf(local, "%s%s", gizaimessage_prefix, name);
      }
      for (msg = (GIZAIMESSAGE_s *)NuListGetHead(&sys->active_list); msg != 0;
           msg = (GIZAIMESSAGE_s *)NuListGetNext(&sys->active_list,
                                                 &msg->links)) {
        if (NuStrNICmp(local, msg->name, 0x20) == 0)
          break;
      }
      if (msg != 0)
        return msg;
      msg = (GIZAIMESSAGE_s *)NuListGetHead(&sys->free_list);
      if (msg != 0) {
        NuLinkedListRemove(&sys->free_list, &msg->links);
        NuLinkedListAppend(&sys->active_list, &msg->links);
        NuStrNCpy(msg->name, local, 0x20);
      }
    }
  }
  return msg;
}

typedef struct GIZMOSYS_s GIZMOSYS;

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x00967b94
i32 gizaimessage_gizmotype_id = -1;

void AddGizmo(GIZMOSYS *gizmo_sys, i32 type_id, void *a, void *object);

// FUNCTION: LEGOBATMAN 0x00663540
i32 GizAIMessage_GetMaxGizmos(void *world) { return 0x40; }

// FUNCTION: LEGOBATMAN 0x00663550
void GizAIMessage_AddGizmos(GIZMOSYS *gizmo_sys, i32 type_id, void *world,
                            void *unused) {
  if (gizaimessagesys == NULL)
    return;
  GIZAIMESSAGE_s *message =
      (GIZAIMESSAGE_s *)NuListGetHead(&gizaimessagesys->active_list);
  while (message != NULL) {
    if ((message->flags & 1) != 0) {
      AddGizmo(gizmo_sys, gizaimessage_gizmotype_id, NULL, message);
      message->flags |= 2;
    }
    message = (GIZAIMESSAGE_s *)NuListGetNext(&gizaimessagesys->active_list,
                                              &message->links);
  }
}

// FUNCTION: LEGOBATMAN 0x006635b0
char *GizAIMessage_GetName(GIZAIMESSAGE_s *message) {
  return message != NULL ? message->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x006635c0
char *GizAIMessage_GetGizmoName(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return NULL;
  return ((GIZAIMESSAGE_s *)gizmo->object)->name;
}

// FUNCTION: LEGOBATMAN 0x006635e0
i32 GizAIMessage_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
  if (gizmo == NULL || gizmo->object == NULL || (u32)output_index > 7)
    return 0;
  GIZAIMESSAGE_s *message = (GIZAIMESSAGE_s *)gizmo->object;
  return message->value == (f32)message->output_values[output_index];
}

// FUNCTION: LEGOBATMAN 0x00663620
char *GizAIMessage_GetOutputName(GIZMO *gizmo, i32 output_index) {
  // GLOBAL: LEGOBATMAN 0x00ad2114
  static char returnstr[4];
  if (gizmo == NULL || gizmo->object == NULL || (u32)output_index > 7)
    return NULL;
  GIZAIMESSAGE_s *message = (GIZAIMESSAGE_s *)gizmo->object;
  sprintf(returnstr, "%d", (i32)message->output_values[output_index]);
  return returnstr;
}

// FUNCTION: LEGOBATMAN 0x00663660
i32 GizAIMessage_GetNumOutputs(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  return ((GIZAIMESSAGE_s *)gizmo->object)->output_count;
}

// FUNCTION: LEGOBATMAN 0x00663680
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2118
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "Message";
  addtype.prefix = gizaimessage_prefix;
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = GizAIMessage_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizAIMessage_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizAIMessage_GetGizmoName;
  addtype.fns.get_output_fn = GizAIMessage_GetOutput;
  addtype.fns.get_output_name_fn = GizAIMessage_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizAIMessage_GetNumOutputs;
  addtype.fns.activate_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = NULL;
  addtype.fns.clear_progress_fn = NULL;
  addtype.fns.store_progress_fn = NULL;
  addtype.fns.reset_fn = NULL;
  addtype.fns.reserve_buffer_space_fn = NULL;
  addtype.fns.load_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  gizaimessage_gizmotype_id = type_id;
  return &addtype;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gizturret_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

void GizTurrets_LateUpdate(void *world, void *sys, f32 dt);
void GizTurrets_Draw(void *world, void *sys, f32 dt);
void GizTurrets_BoltHitPlat(void);
void GizTurrets_GetBestBoltTarget(void);
void GizTurrets_BoltHit(void);
void GizTurrets_StoreProgress(void *world, void *sys, void *progress);
void GizTurrets_Reset(void *world, void *sys, void *progress);
void *GizTurrets_ReserveBufferSpace(void *world);
i32 GizTurrets_Load(void *world, void *sys);
void GizTurrets_AddLevelSfx(void *world, void *sys, i32 *sfx_ids,
                            i32 *sfx_count, i32 max_sfx);

// GLOBAL: LEGOBATMAN 0x00967a14
i32 turret_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x006628b0
ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00967ad4
  static char *name = "GizTurret";
  // GLOBAL: LEGOBATMAN 0x00ad2010
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZTURRETPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizTurrets_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizTurrets_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = GizTurrets_LateUpdate;
  addtype.fns.draw_fn = GizTurrets_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizTurret_GetGizmoName;
  addtype.fns.get_output_fn = GizTurret_GetOutput;
  addtype.fns.get_output_name_fn = GizTurret_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizTurret_GetNumOutputs;
  addtype.fns.activate_fn = GizTurret_Activate;
  addtype.fns.activate_rev_fn = GizTurret_ActivateRev;
  addtype.fns.set_visibility_fn = GizTurret_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizTurret_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)GizTurrets_BoltHitPlat;
  addtype.fns.get_best_bolt_target_fn = (void *)GizTurrets_GetBestBoltTarget;
  addtype.fns.bolt_hit_fn = (void *)GizTurrets_BoltHit;
  addtype.fns.allocate_progress_data_fn = GizTurrets_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizTurrets_ClearProgress;
  addtype.fns.store_progress_fn = GizTurrets_StoreProgress;
  addtype.fns.reset_fn = GizTurrets_Reset;
  addtype.fns.reserve_buffer_space_fn = GizTurrets_ReserveBufferSpace;
  addtype.fns.load_fn = GizTurrets_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizTurrets_PostLoad;
  addtype.fns.add_level_sfx_fn = GizTurrets_AddLevelSfx;
  turret_gizmotype_id = type_id;
  return &addtype;
}

// TCS layout, from saga-pc legoapi/gizmo/base/gizmessage.h
typedef struct gizaimessage_s { // size 0x38
  NULISTLNK links;              // 0x00
  char name[32];                // 0x08
  f32 value;                    // 0x28
  i8 output_values[8];          // 0x2c
  i8 output_count;              // 0x34
  u8 unknown_35;                // 0x35
  u16 flags;                    // 0x36
} GIZAIMESSAGE;

// TCS layout, from saga-pc legoapi/gizmo/base/gizmessage.h
typedef struct gizaimessagesys_s { // size 0x18
  i32 count;                       // 0x00
  GIZAIMESSAGE *messages;          // 0x04
  NULISTHDR free_list;             // 0x08
  NULISTHDR active_list;           // 0x10
} GIZAIMESSAGESYS;

void *AISysBufferAlloc(VARIPTR *cursor, VARIPTR *end, u32 size);

void ResetGizAIMessageSys(GIZAIMESSAGESYS *sys);

// from saga-pc legoapi/gizmessage.cpp
// FUNCTION: LEGOBATMAN 0x00663770
GIZAIMESSAGESYS *CreateGizAIMessageSys(VARIPTR *buffer, VARIPTR *buffer_end,
                                       i32 count) {
  GIZAIMESSAGESYS *sys = (GIZAIMESSAGESYS *)AISysBufferAlloc(
      buffer, buffer_end, sizeof(GIZAIMESSAGESYS));
  if (sys != NULL) {
    memset(sys, 0, sizeof(GIZAIMESSAGESYS));
    sys->messages = (GIZAIMESSAGE *)AISysBufferAlloc(
        buffer, buffer_end, (u32)count * sizeof(GIZAIMESSAGE));
    if (sys->messages != NULL) {
      sys->count = count;
      ResetGizAIMessageSys(sys);
    }
  }
  return sys;
}
