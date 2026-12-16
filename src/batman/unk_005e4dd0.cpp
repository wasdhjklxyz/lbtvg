
// The rest of this TU is the Mac's Tubes file (Tubes_Load ..
// Tubes_RegisterGizmo 0x5e5d70); callbacks named by their RegisterGizmo slot.

#include "../gameapi/gizmo_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct TUBE_s {
  char name[0x10];  // 0x00
  u32 special[3];   // 0x10, nuhspecial_s
  nuvec_s position; // 0x1c
  f32 f28;          // 0x28
  f32 height;       // 0x2c
  f32 radius;       // 0x30
  f32 f34;          // 0x34
  f32 top;          // 0x38
  f32 radius_sq;    // 0x3c
  u8 pad40[0x44 - 0x40];
  u8 active : 1;  // 0x44
  u8 visible : 1; // 0x44 bit 1
  u8 b2 : 1;
  u8 reversed : 1; // 0x44 bit 3
  u8 b4 : 1;       // 0x44 bit 4
  u8 b5 : 1;       // 0x44 bit 5
  u8 pad45[0x50 - 0x45];
} TUBE;

typedef struct TUBEPROGRESS_s {
  u32 visible[1]; // 0x00
  u32 active[1];  // 0x04
} TUBEPROGRESS;

i32 NuStrLen(const char *s);
void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// GLOBAL: LEGOBATMAN 0x009617e4
static char *Tube_OutputName = "Active";

i32 EdFileReadInt();
char EdFileReadChar();
f32 EdFileReadFloat();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);
int NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005e4f80
i32 Tubes_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 i = 0;
  if (world->tube_count == 0) {
    i32 version = EdFileReadInt();
    world->tube_count = EdFileReadInt();
    TUBE *tube = world->tubes;
    for (i = 0; i < world->tube_count; i++, tube++) {
      EdFileRead(tube->name, 0x10);
      EdFileReadNuVec(&tube->position);
      tube->height = EdFileReadFloat();
      tube->radius = EdFileReadFloat();
      if (version >= 2)
        tube->b2 = EdFileReadChar() != 0;
      else
        tube->b2 = 0;
      tube->f34 = 1.25f;
      if (version >= 3) {
        i32 len = EdFileReadChar();
        if (len != 0) {
          char name[0x100] = {0};
          EdFileRead(name, len);
          NuSpecialFind(world->scn140, (nuhspecial_s *)world->tubes[i].special,
                        name, 0);
          if (!NuSpecialExistsFn((nuhspecial_s *)world->tubes[i].special))
            memset(world->tubes[i].special, 0, sizeof(world->tubes[i].special));
        }
      }
      if (version >= 4)
        tube->b4 = EdFileReadChar() != 0;
      else
        tube->b4 = 0;
      if (version >= 5) {
        tube->b5 = EdFileReadChar() != 0;
        tube->f28 = EdFileReadFloat();
      } else {
        tube->b5 = 0;
        tube->f28 = 0.0f;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e5140
void *Tubes_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->tubes = NULL;
  world->tube_count = 0;
  if (world->current_level->max_tubes > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->tubes = (TUBE *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_tubes * sizeof(TUBE);
  }
  return world->tubes;
}

// FUNCTION: LEGOBATMAN 0x005e5190
void Tube_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((TUBE *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x005e51b0
i32 Tube_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  TUBE *tube = (TUBE *)gizmo->object;
  if (query & 1)
    return value != tube->reversed;
  if (value) {
    tube->active = 0;
    tube->reversed = 1;
    return 1;
  }
  tube->reversed = 0;
  tube->active = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e5210
void Tube_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((TUBE *)gizmo->object)->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x005e5250
void Tubes_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (world == NULL)
    return;
  TUBE *tube = world->tubes;
  if (tube == NULL)
    return;
  for (i32 i = 0; i < world->tube_count; i++, tube++) {
    tube->top = tube->height + tube->position.y;
    tube->active = 1;
    tube->visible = 1;
    tube->radius_sq = tube->radius * tube->radius;
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      tube->visible = (progress->visible[word] & bit) != 0;
      tube->active = (progress->active[word] & bit) != 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e5300
void Tubes_Draw(void *world, void *unused, f32 dt) {}

// FUNCTION: LEGOBATMAN 0x005e5310
i32 Tubes_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_tubes;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e5330
void Tubes_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                     void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->tube_count; i++) {
    if (NuStrLen(world->tubes[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->tubes[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005e53a0
char *Tube_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((TUBE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005e53b0
i32 Tube_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  TUBE *tube = (TUBE *)gizmo->object;
  if (tube->visible && tube->active)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e53d0
char *Tube_GetOutputName(GIZMO *gizmo, i32 output) { return Tube_OutputName; }

// FUNCTION: LEGOBATMAN 0x005e53e0
i32 Tube_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x005e53f0
void *Tubes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TUBEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005e5410
void Tubes_ClearProgress(void *world, void *progress_ptr) {
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005e5430
void Tubes_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Tubes_ClearProgress(NULL, progress);
  if (world != NULL && world->tubes != NULL) {
    TUBE *tube = world->tubes;
    for (i32 i = 0; i < world->tube_count; i++, tube++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!tube->visible)
        progress->visible[word] &= ~bit;
      if (!tube->active)
        progress->active[word] &= ~bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e54b0
nuvec_s *Tube_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((TUBE *)gizmo->object)->position;
}

i32 Tubes_Load(void *world, void *unused);
void Tubes_Update(void *world, void *unused, f32 dt);

struct BitsObj005e57f0 {
  u8 pad0[0x48];
  u32 bits[1];
};

struct Unk005e54c0A {
  char pad0[0x30];
  f32 f30;
  char pad34[4];
  f32 f38;
  char pad3c[0x90 - 0x3c];
  f32 f90;
  char pad94[0x9c - 0x94];
  f32 f9c;
  char pada0[0xe0 - 0xa0];
  f32 fe0;
};
struct Unk005e54c0B {
  char pad0[0x1c];
  f32 f1c;
  f32 f20;
  f32 f24;
  char pad28[0x30 - 0x28];
  f32 f30;
  char pad34[4];
  f32 f38;
  char pad3c[0x44 - 0x3c];
  u32 flags;
};

// FUNCTION: LEGOBATMAN 0x005e54c0
i32 FUN_005e54c0(Unk005e54c0A *a, Unk005e54c0B *b, f32 *out, i32 force) {
  if (a == 0 || b == 0 || (b->flags & 0x20))
    return 0;
  if (force == 0) {
    if (a->f9c < b->f20)
      return 0;
    if (a->f90 > b->f38)
      return 0;
  }
  f32 dx = a->f30 - b->f1c;
  f32 dz = a->f38 - b->f24;
  f32 d2 = dx * dx + dz * dz;
  f32 r = a->fe0 + b->f30;
  if (d2 > r * r)
    return 0;
  if (out != 0)
    *out = d2;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e57f0
void BitsObj005e57f0Set(BitsObj005e57f0 *o, i32 idx) {
  o->bits[idx / 32] |= 1 << (idx & 0x1f);
}

// FUNCTION: LEGOBATMAN 0x005e5820
i32 BitsObj005e57f0Test(BitsObj005e57f0 *o, i32 idx) {
  return (o->bits[idx / 32] & (1 << (idx & 0x1f))) != 0;
}

struct Unk5e5a20Link {
  char pad0[0x44];
  u32 flags;
};
struct Unk5e5a20Obj {
  char pad0[0x9bc];
  Unk5e5a20Link *link;
  char pad9c0[0x9db - 0x9c0];
  signed char slot;
};
extern i32 g_unk00960474;
extern i32 g_unk00960478;

// FUNCTION: LEGOBATMAN 0x005e5a20
int FUN_005e5a20(Unk5e5a20Obj *o) {
  if (g_unk00960474 != -1 && o->slot == g_unk00960474 && o->link != 0 &&
      (o->link->flags & 0x10) == 0) {
    return 1;
  }
  if (g_unk00960478 != -1 && o->slot == g_unk00960478 && o->link != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e5d70
ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00961890
  static char *name = "Tube";
  // GLOBAL: LEGOBATMAN 0x00ac7500
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(TUBEPROGRESS);
  addtype.fns.get_max_gizmos_fn = Tubes_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Tubes_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = Tubes_Update;
  addtype.fns.draw_fn = Tubes_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Tube_GetGizmoName;
  addtype.fns.get_output_fn = Tube_GetOutput;
  addtype.fns.get_output_name_fn = Tube_GetOutputName;
  addtype.fns.get_num_outputs_fn = Tube_GetNumOutputs;
  addtype.fns.activate_fn = Tube_Activate;
  addtype.fns.activate_rev_fn = Tube_ActivateRev;
  addtype.fns.set_visibility_fn = Tube_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Tube_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Tubes_AllocateProgressData;
  addtype.fns.clear_progress_fn = Tubes_ClearProgress;
  addtype.fns.store_progress_fn = Tubes_StoreProgress;
  addtype.fns.reset_fn = Tubes_Reset;
  addtype.fns.reserve_buffer_space_fn = Tubes_ReserveBufferSpace;
  addtype.fns.load_fn = Tubes_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  return &addtype;
}

i32 qrand(void);

struct Unk5e7600Obj {
  char pad0[0xc];
  i32 *flags;
};

struct Unk5e7600Ent {
  i32 a;
  u32 mask;
};

struct Unk5e6150Obj {
  char pad0[0x150c];
  nuvec_s *target;
  nuvec_s pos;
  f32 f151c;
  f32 f1520;
  char pad1524[0x1591 - 0x1524];
  i8 prio;
};

// FUNCTION: LEGOBATMAN 0x005e6150
extern double g_unk008514b0;
void FUN_005e6150(Unk5e6150Obj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                  f32 a6) {
  if (target != 0) {
    if (o->target == 0 || (target != o->target && prio >= o->prio)) {
      i32 q = qrand();
      o->target = target;
      o->prio = prio;
      f32 r = (f32)((f64)q * g_unk008514b0);
      f32 v = (1.0f - r) * a5 + r * a6;
      o->f151c = v + a4;
      o->f1520 = v;
    }
    o->pos = *o->target;
  } else {
    o->f151c = 0.0f;
    o->target = 0;
    o->f1520 = 0.0f;
    o->prio = 0;
  }
}

struct Unk5e6220Inner {
  char pad0[0x24];
  char *p24;
};

struct Unk5e6220B {
  char pad0[0x54];
  Unk5e6220Inner *p54;
};

// FUNCTION: LEGOBATMAN 0x005e6220
void FUN_005e6220(Unk5e6150Obj *a, Unk5e6220B *b) {
  if (a != 0 && b != 0 && b->p54 != 0) {
    i32 idx = (i8)b->p54->p24[0x214];
    if (idx != -1)
      FUN_005e6150(a, (nuvec_s *)((char *)b + idx * 64 + 0xbc8), 3, 1.0f, 0.0f,
                   0.0f);
    else
      FUN_005e6150(a, (nuvec_s *)((char *)b + 0x80), 3, 1.0f, 0.0f, 0.0f);
  }
}

struct Unk5e71b0Info {
  char pad0[8];
  u64 flags;
};
extern Unk5e71b0Info *CInfo;
struct Unk5e71b0Inner {
  char pad0[4];
  u32 f4;
  char pad8[0x1c];
  char *f24;
};
struct Unk5e71b0Obj {
  char pad0[0x54];
  Unk5e71b0Inner *f54;
  char pad58[0x983];
  i8 b9db;
};
void FUN_005e6750(Unk5e71b0Obj *);
void FUN_005e6280(Unk5e71b0Obj *);
void FUN_005e6c80(Unk5e71b0Obj *);

// STUB: LEGOBATMAN 0x005e71b0
void FUN_005e71b0(Unk5e71b0Obj *o) {
  if ((CInfo[o->b9db].flags & 0x200000) == 0) {
    Unk5e71b0Inner *p = o->f54;
    if (*(u32 *)(p->f24 + 0x148) & 0x400)
      FUN_005e6750(o);
    else if (p->f4 & 0x20000)
      FUN_005e6280(o);
    else
      FUN_005e6c80(o);
  }
}

// FUNCTION: LEGOBATMAN 0x005e7600
i32 CollectMatching(Unk5e7600Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask,
                    i16 *out, i32 max) {
  i32 found = 0;
  for (i32 i = 0; i < n; i++) {
    if (mask == 0 || (ents[i].mask & mask) == mask) {
      if (obj->flags[i] != 0 && found < max) {
        out[found] = (i16)i;
        found++;
      }
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005e7660
i32 PickRandomExcluding_005e7660(i16 *list, i32 count, i32 exclude) {
  i32 v;
  if (list == 0 || count < 1) {
    return -1;
  }
  if (count == 1) {
    return list[0];
  }
  do {
    v = list[qrand() / (0xffff / count + 1)];
  } while (exclude != -1 && v == exclude);
  return v;
}

struct Unk005e7ab0Entry {
  short a;
  unsigned short b;
};
extern Unk005e7ab0Entry *g_unk00ac7580;
extern int g_unk00ac7584;

struct Unk5e7900Obj {
  char pad0[8];
  char packet[0x50 - 8];
  void *model;
  char pad54[0x9d0 - 0x54];
  i16 anim;
};
f32 AnimListFrame(void *model, i32 animation, i32 frame);
f32 *AnimPlaying(void *packet, i32 animation, i32 target, i32 source);

struct Unk5e76b0Ent {
  i16 f0;
  char pad2[2];
  i16 anim;
  char pad6[2];
  f32 lo;
  f32 hi;
  char pad10[4];
  u32 flags;
  char pad18[0x2c - 0x18];
};
struct Unk5e76b0Sub {
  char pad0[0x28];
  Unk5e76b0Ent *list;
};
struct Unk5e76b0Obj {
  char pad0[8];
  char packet[0x4c];
  Unk5e76b0Sub *sub;
};
extern "C" i32 CurrentAnim(void *packet);

// STUB: LEGOBATMAN 0x005e76b0
i32 FUN_005e76b0(Unk5e76b0Obj *o) {
  if (o->sub->list == 0)
    return 0;
  i32 cur = CurrentAnim(o->packet);
  if (cur == -1)
    return 0;
  f32 *pt = AnimPlaying(o->packet, cur, 1, 0);
  if (pt == 0)
    return 0;
  f32 t = *pt;
  Unk5e76b0Ent *e = o->sub->list;
  if (e->f0 == -1)
    return 0;
  for (; e->f0 != -1; e++) {
    if (e->anim != cur)
      continue;
    if (e->flags & 0x10000000) {
      if ((t < e->hi && e->lo <= e->hi && e->lo <= t) ||
          (e->lo <= t && t >= e->hi) || (e->lo < e->hi && e->hi >= t))
        return 1;
    } else if (e->flags & 0x20000000) {
      if ((t < e->hi && e->lo <= e->hi && e->lo <= t) ||
          (e->lo <= t && t >= e->hi) || (e->lo < e->hi && e->hi >= t))
        return -1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e7900
i32 Unk_AnimState(Unk5e7900Obj *c, f32 *out) {
  f32 frame = AnimListFrame(c->model, c->anim, 2);
  f32 *p;
  if (out != NULL) {
    *out = frame;
  }
  if (frame > 0.0f) {
    p = AnimPlaying(c->packet, c->anim, 1, 0);
    if (p != NULL && *p >= frame) {
      return 2;
    }
    return 0;
  }
  return 1;
}

struct Unk5e7980Fpar {
  char pad0[0x910];
  char *word;
};
extern "C" Unk5e7980Fpar *NuFParCreate(char *filename);
extern "C" int NuFParGetLine(Unk5e7980Fpar *parser);
extern "C" int NuFParGetWord(Unk5e7980Fpar *parser);
extern "C" void NuFParDestroy(Unk5e7980Fpar *parser);
extern "C" int NuAToI(const char *s);
extern "C" int NuStrICmp(const char *a, const char *b);
extern "C" short ActionFromName(char *name);

// STUB: LEGOBATMAN 0x005e7980
void Unk_LoadActionIndex(char *filename, char **arena) {
  *arena = (char *)(((u32)*arena + 3) & ~3);
  g_unk00ac7580 = (Unk005e7ab0Entry *)*arena;
  g_unk00ac7584 = 0;
  if (filename) {
    Unk5e7980Fpar *parser = NuFParCreate(filename);
    if (parser) {
      while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser) && NuStrICmp(parser->word, "index") == 0 &&
            NuFParGetWord(parser)) {
          int index = NuAToI(parser->word);
          if (index > 0) {
            g_unk00ac7580[g_unk00ac7584].b = (u16)index;
            if (NuFParGetWord(parser)) {
              short action = ActionFromName(parser->word);
              g_unk00ac7580[g_unk00ac7584].a = action;
              if (action != -1) {
                g_unk00ac7584++;
              }
            }
          }
        }
      }
      NuFParDestroy(parser);
      if (g_unk00ac7584 > 0) {
        *arena = (char *)(g_unk00ac7580 + g_unk00ac7584);
        return;
      }
      g_unk00ac7580 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e7ab0
int FUN_005e7ab0(int key) {
  int i;
  if (g_unk00ac7580) {
    for (i = 0; i < g_unk00ac7584; i++) {
      if (g_unk00ac7580[i].b == key)
        return g_unk00ac7580[i].a;
    }
  }
  return -1;
}
