// nu2api/nu3d/nuspecial_unk.cpp: NuSpecial* handle API, between the
// nuanim_gen.cpp (0x0070b350) and nutexanm_gen.cpp (0x00711580) anchors.

#include "nuspecial.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

int NuStrICmp(const char *a, const char *b);
float NuVecMag(nuvec_s *v);
// Instance-scene search; name unknown.
int NuSpecialFindUnk0070eda0(nugscn_s *scene, nuhspecial_s *out, char *name,
                             int flag);

// FUNCTION: LEGOBATMAN 0x0070ee40
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name) {
  int i;
  nuspecial_s *sp;
  if (!scene || !name) {
    out->scene = 0;
    out->special = 0;
    out->display_special = 0;
    return 0;
  }
  if (scene->display_list)
    return NuSpecialFindUnk0070eda0(scene, out, name, 1);
  sp = scene->specials;
  for (i = 0; i < scene->numspecial; i++, sp++) {
    if (NuStrICmp(name, sp->name) == 0) {
      out->scene = scene;
      out->special = sp;
      out->display_special = 0;
      return 1;
    }
  }
  out->scene = 0;
  out->special = 0;
  out->display_special = 0;
  return 0;
}

// STUB: LEGOBATMAN 0x0070eee0
// does not compile yet: C2065: 'NUGSCN' : undeclared identifier
#if 0
// from saga-pc nu2api/nu3d_includes.cpp
i32 NuSpecialFindMultiWC(NUGSCN *scene, nuhspecial_s *dest, char (*wildcards)[20], char *pattern, i32 capacity, i32 flags) {
        i32 count = 0;
        if (scene != NULL) {
            NUSPECIAL_LEGACY *special;
            NUDISPLAY_SPECIAL *display_special;
            i32 index;
            if (scene->display_list != NULL) {
                return NuSpecialFindMultiWCDisplay(scene, dest, wildcards, pattern, capacity, flags);
            }
            special = scene->specials;
            display_special = NULL;
            for (index = 0; index < scene->special_count; ++index, ++special, ++display_special) {
                i32 result;
                if (wildcards != NULL) {
                    result = NuStrICmpWC(pattern, special->name, *wildcards);
                } else {
                    result = NuStrICmpWC(pattern, special->name, NULL);
                }
                if (result == 0) {
                    if (dest != NULL) {
                        dest->scene = scene;
                        dest->special = (NUMTX *)special;
                        dest->display_special = scene->display_list != NULL ? display_special : NULL;
                        ++dest;
                    }
                    if (wildcards != NULL) {
                        ++wildcards;
                    }
                    if (++count >= capacity) {
                        return count;
                    }
                }
            }
            if (flags != 0 && special_debug != 0) {
                PCSpecialEmptyHandler(pattern);
            }
            return count;
        }
        PCSpecialEmptyHandler();
        return 0;
    }
#endif

extern int special_debug;
char *NuStrIStr(char *text, char *substring);
void FUN_006fced0(...);
int NuSpecialFindMulti(nugscn_s *scene, char *pattern, int capacity, int flags);

// STUB: LEGOBATMAN 0x0070f130
int NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern,
                        int capacity, int flags) {
  NUDISPLAYSPECIAL *display_special = NULL;
  int count = 0;
  if (scene != NULL) {
    nuspecial_s *special;
    int index;
    if (scene->display_list != NULL)
      return NuSpecialFindMulti(scene, pattern, capacity, flags);
    special = scene->specials;
    for (index = 0; index < scene->numspecial;
         index++, special++, display_special++) {
      if (NuStrIStr(special->name, pattern) != NULL) {
        dest->scene = scene;
        dest->special = special;
        dest->display_special =
            scene->display_list != NULL ? display_special : NULL;
        count++;
        dest++;
        if (count >= capacity)
          return count;
      }
    }
    if (flags != 0 && special_debug != 0)
      FUN_006fced0(pattern);
    return count;
  }
  FUN_006fced0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f250
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp) {
  if (sp->display_special)
    return (nuvec_s *)&sp->display_special->instance_mtx.m30;
  if (sp->special)
    return &sp->special->pos;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f270
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp) {
  nuinstance_s *info;
  nuinstanim_s *anim;
  if (sp->display_special) {
    anim = sp->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim)
      return (nuvec_s *)&anim->mtx.m30;
    return (nuvec_s *)&sp->display_special->draw_mtx.m30;
  }
  if (sp->special) {
    info = sp->special->instance;
    if (info->animation)
      return (nuvec_s *)&info->animation->mtx.m30;
    return (nuvec_s *)&info->mtx.m30;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f2b0
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp) {
  if (sp->display_special != 0)
    return (numtx_s *)sp->display_special;
  return (numtx_s *)sp->special;
}

// FUNCTION: LEGOBATMAN 0x0070f2c0
void NuSpecialSetMtx(nuhspecial_s *sp, numtx_s *matrix) {
  if (sp->display_special != 0)
    sp->display_special->instance_mtx = *matrix;
  else
    *(numtx_s *)sp->special = *matrix;
}

// FUNCTION: LEGOBATMAN 0x0070f2e0
void *NuSpecialGetAppData(nuhspecial_s *sp) {
  if (sp->display_special != 0)
    return sp->display_special->app_data;
  return sp->special->app_data;
}

// FUNCTION: LEGOBATMAN 0x0070f300
void NuSpecialSetAppData(nuhspecial_s *sp, void *data) {
  if (sp->display_special != 0)
    sp->display_special->app_data = data;
  else
    sp->special->app_data = data;
}

// FUNCTION: LEGOBATMAN 0x0070f330
char *NuSpecialGetName(nuhspecial_s *sp) {
  if (sp == 0)
    return 0;
  if (sp->display_special != 0)
    return sp->display_special->name;
  return sp->special != 0 ? sp->special->name : 0;
}

// GLOBAL: LEGOBATMAN 0x029f3f1c
void *nuspecial_vertex_states;

// GLOBAL: LEGOBATMAN 0x00b102d4
extern int nurender_global_id;

// GLOBAL: LEGOBATMAN 0x00b102e4
extern unsigned short nurender_vertex_groups_id;

// FUNCTION: LEGOBATMAN 0x0070f360
void NuSpecialVertexStates(void *states) {
  nuspecial_vertex_states = states;
  ++nurender_global_id;
  ++nurender_vertex_groups_id;
}

// GLOBAL: LEGOBATMAN 0x029f3f18
unsigned int nuspecial_vertex_offsets;

// GLOBAL: LEGOBATMAN 0x029f3f14
int nuspecial_vertex_noffsets;

// FUNCTION: LEGOBATMAN 0x0070f380
void NuSpecialVertexOffsets(int count, unsigned int offsets) {
  nuspecial_vertex_offsets = offsets;
  nuspecial_vertex_noffsets = count;
}

// FUNCTION: LEGOBATMAN 0x0070f3a0
int NuSpecialExistsFn(nuhspecial_s *sp) {
  if (sp && (sp->special || sp->display_special))
    return 1;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x029f3f10
extern unsigned int nuspecial_draw_state;

// GLOBAL: LEGOBATMAN 0x029f3f68
extern void **nurndr_forced_mtl_table;

// GLOBAL: LEGOBATMAN 0x029f3f6c
extern int nurndr_nforced_mtls;

// FUNCTION: LEGOBATMAN 0x0070f3c0
void NuSpecialMtlMap(int count, void **materials) {
  if (count == 0) {
    nurndr_forced_mtl_table = 0;
    nuspecial_draw_state &= ~4;
  } else {
    nuspecial_draw_state |= 4;
    nurndr_forced_mtl_table = materials;
    nurndr_nforced_mtls = count;
  }
}

// GLOBAL: LEGOBATMAN 0x029f3f64
void *nurndr_forced_mtl;

// FUNCTION: LEGOBATMAN 0x0070f3f0
void NuSpecialForceMtl(void *material) {
  if (material != 0) {
    nuspecial_draw_state |= 8;
    nurndr_forced_mtl = material;
  } else {
    nuspecial_draw_state &= ~8;
    nurndr_forced_mtl = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0070f420
void NuSpecialMtl(void *material) { nurndr_forced_mtl = material; }

// GLOBAL: LEGOBATMAN 0x009a247c
extern float nuspecial_const_alpha;

// GLOBAL: LEGOBATMAN 0x009a2480
extern nuvec_s nuspecial_const_tint;

// GLOBAL: LEGOBATMAN 0x029f3f08
int nuspecial_const_alpha_enabled;

// GLOBAL: LEGOBATMAN 0x029f3f0c
int nuspecial_const_tint_enabled;

void NuRndrSetConstColourUnk006eb920(int alpha_enabled, int tint_enabled,
                                     float alpha, nuvec_s *tint);

// FUNCTION: LEGOBATMAN 0x0070f430
void NuSpecialConstAlpha(int enabled, float alpha) {
  if (enabled != 0) {
    nuspecial_const_alpha = alpha;
    nuspecial_draw_state |= 1;
  } else {
    enabled = 0;
    nuspecial_draw_state &= ~1;
  }
  nuspecial_const_alpha_enabled = enabled;
  NuRndrSetConstColourUnk006eb920(nuspecial_const_alpha_enabled,
                                  nuspecial_const_tint_enabled,
                                  nuspecial_const_alpha, &nuspecial_const_tint);
}

// STUB: LEGOBATMAN 0x0070f480
// one swap: orig zeroes ecx before the draw_state &= ~2, ours after.
void NuSpecialConstTint(int enabled, nuvec_s *tint) {
  if (enabled != 0) {
    nuspecial_const_tint_enabled = enabled;
    nuspecial_const_tint = *tint;
    nuspecial_draw_state |= 2;
  } else {
    enabled = 0;
    nuspecial_draw_state &= ~2;
    nuspecial_const_tint_enabled = enabled;
  }
  NuRndrSetConstColourUnk006eb920(nuspecial_const_alpha_enabled,
                                  nuspecial_const_tint_enabled,
                                  nuspecial_const_alpha, &nuspecial_const_tint);
}

// from saga nu2api/nu3d/nuspecial.cpp
// STUB: LEGOBATMAN 0x0070f510
// close: logic matches; orig keeps the handle in eax and the legacy/display
// pointers in ecx, ours swaps them (3 tries)
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible) {
  nuhspecial_s *special = (nuhspecial_s *)special_ptr;
  if (special == NULL || special->scene == NULL)
    return;
  if (special->special != NULL) {
    if (special->special->instance != NULL)
      special->special->instance->visible = visible;
    if (visible != 0)
      special->special->flags |= 0x200;
    else
      special->special->flags &= ~0x200;
  } else {
    NUDISPLAYSPECIAL *display = special->display_special;
    if (display != NULL) {
      if (visible != 0) {
        display->flags |= 0x202;
        if (special->scene->display_list->instance_visibility_enabled & 1)
          special->scene->display_list
              ->visibility_flags[display->instance_ix] |= 1;
      } else {
        display->flags &= ~2;
        special->display_special->flags &= ~0x200;
        if (special->scene->display_list->instance_visibility_enabled & 1)
          special->scene->display_list
              ->visibility_flags[display->instance_ix] &= ~1;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0070f5d0
void NuSpecialSetCollision(nuhspecial_s *sp, int on) {
  if (sp && sp->scene) {
    if (sp->special) {
      if (on)
        sp->special->flags |= 0x200;
      else
        sp->special->flags &= ~0x200;
    } else if (sp->display_special) {
      if (on)
        sp->display_special->flags |= 0x200;
      else
        sp->display_special->flags &= ~0x200;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0070f630
int NuSpecialGetCollision(nuhspecial_s *sp) {
  if (sp && sp->scene) {
    if (sp->special)
      return sp->special->flags & 0x200;
    if (sp->display_special)
      return sp->display_special->flags & 0x200;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f670
int NuSpecialGetVisibilityFn(nuhspecial_s *sp) {
  if (sp->scene) {
    if (sp->special)
      return sp->special->instance->flags & 1;
    if (sp->display_special)
      return (sp->display_special->flags >> 1) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f6a0
void NuSpecialSetNoVisiTest(nuhspecial_s *special, int enabled) {
  if (special->scene == 0)
    return;
  if (special->special != 0) {
    special->special->instance->no_visibility_test = enabled;
    return;
  }
  if (special->display_special == 0)
    return;
  if (enabled != 0)
    special->display_special->flags |= 0x80;
  else
    special->display_special->flags &= ~0x80;
}

// FUNCTION: LEGOBATMAN 0x0070f6f0
int NuSpecialGetNoVisiTestFn(nuhspecial_s *special) {
  if (special->scene == 0)
    return 0;
  if (special->special != 0)
    return special->special->instance->no_visibility_test;
  NUDISPLAYSPECIAL *display = special->display_special;
  return display != 0 ? display->flags & 0x80 : 0;
}

// FUNCTION: LEGOBATMAN 0x0070f730
void NuSpecialSetOnScreen(nuhspecial_s *special, int enabled) {
  if (special->scene == 0)
    return;
  if (special->special != 0) {
    special->special->instance->on_screen = enabled;
    return;
  }
  if (special->display_special == 0)
    return;
  if (enabled != 0)
    special->display_special->flags |= 4;
  else
    special->display_special->flags &= ~4;
}

// STUB: LEGOBATMAN 0x0070f780
// register pick only: orig keeps the handle in ecx, ours in eax.
int NuSpecialGetOnScreenFn(nuhspecial_s *special) {
  nuspecial_s *legacy;
  if (special->scene == 0 || (legacy = special->special) == 0)
    return 1;
  return legacy->instance->on_screen;
}

// FUNCTION: LEGOBATMAN 0x0070f7b0
int NuSpecialGetNumSpecials(nugscn_s *scene) {
  if (scene->numspecial != 0)
    return scene->numspecial;
  if (scene->display_list != 0 && scene->display_list->nspecials != 0)
    return scene->display_list->nspecials;
  return 0;
}

// 0x006fced0 is a lone `ret` (debug report compiled out); extern here keeps
// the call (the static copy below is only seen after this function).
void NuErrorUnk006fced0(void);

// FUNCTION: LEGOBATMAN 0x0070f7d0
int NuSpecialGetFirst(nugscn_s *scene, nuhspecial_s *special, int flags) {
  if (scene->specials != 0) {
    special->scene = scene;
    special->special = scene->specials;
    special->display_special = 0;
    return 1;
  }
  if (scene->display_list->nspecials != 0) {
    special->scene = scene;
    special->special = 0;
    special->display_special = scene->display_list->specials;
    return 1;
  }
  special->scene = 0;
  special->special = 0;
  special->display_special = 0;
  if (flags != 0)
    NuErrorUnk006fced0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f830
void NuSpecialGetNext(nuhspecial_s *special) {
  if (special->special != 0)
    special->special++;
  else if (special->display_special != 0)
    special->display_special++;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070f860
i32 NuSpecialGetInstanceix(nuhspecial_s *handle) {
  i32 i;
  if (handle->special != NULL) {
    for (i = 0; i < handle->scene->instance_count; ++i) {
      if (&handle->scene->instances[i] ==
          ((nuspecial_s *)handle->special)->instance) {
        return i;
      }
    }
    return -1;
  }
  if (handle->display_special != NULL) {
    return handle->display_special->instance_ix;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0070f8b0
int NuSpecialNumMtls(nuhspecial_s *special) {
  int count = 0;
  nuspecial_s *legacy = special->special;
  if (legacy != 0) {
    nugobject_s *object =
        special->scene->objects[legacy->instance->object_index];
    while (object->next != 0)
      object = object->next;
    for (numtllink_s *link = object->materials; link != 0; link = link->next)
      ++count;
    return count;
  }
  if (special->display_special != 0) {
    NUDISPLAYSPECIAL *display = special->display_special;
    int level = 0;
    while (display->clip_range[level] != 0.0f)
      ++level;
    return display->clip_objects[level].f0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f930
extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index) {
  nuspecial_s *legacy = special->special;
  if (legacy != 0) {
    nugobject_s *object =
        special->scene->objects[legacy->instance->object_index];
    while (object->next != 0)
      object = object->next;
    numtllink_s *link = object->materials;
    while (index != 0) {
      if (link == 0)
        return 0;
      --index;
      link = link->next;
    }
    return link->material;
  } else if (special->display_special != 0) {
    NUDISPLAYSPECIAL *display = special->display_special;
    int level = 0;
    while (display->clip_range[level] != 0.0f)
      ++level;
    return special->scene->display_list
        ->mtls[display->clip_objects[level].material_ids[index]];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f9e0
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max) {
  if (special->special != 0) {
    nugobject_s *object =
        special->scene->objects[special->special->instance->object_index];
    while (object->next != 0)
      object = object->next;
    *min = object->min;
    *max = object->max;
  } else if (special->display_special != 0) {
    min->x = special->display_special->min.x;
    min->y = special->display_special->min.y;
    min->z = special->display_special->min.z;
    max->x = special->display_special->max.x;
    max->y = special->display_special->max.y;
    max->z = special->display_special->max.z;
  }
}

// FUNCTION: LEGOBATMAN 0x0070fb20
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius) {
  nuvec_s *c;
  if (sp->special) {
    *radius = sp->scene->objects[sp->special->instance->object_index]->radius;
    c = &sp->scene->objects[sp->special->instance->object_index]->center;
    *center = *c;
  } else {
    c = &sp->display_special->center;
    *center = *c;
    *radius = sp->display_special->radius;
  }
}

// FUNCTION: LEGOBATMAN 0x0070fba0
float NuSpecialGetOriginRadius(nuhspecial_s *sp) {
  if (sp->special)
    return sp->scene->objects[sp->special->instance->object_index]
        ->origin_radius;
  return NuVecMag(&sp->display_special->center) + sp->display_special->radius;
}

// FUNCTION: LEGOBATMAN 0x0070fbf0
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp) {
  nuinstanim_s *anim;
  if (sp->special) {
    anim = sp->special->instance->animation;
    if (anim)
      return &anim->mtx;
    return &sp->special->instance->mtx;
  }
  if (sp->display_special) {
    anim = sp->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim)
      return &anim->mtx;
    return &sp->display_special->draw_mtx;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fc30
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special) {
  if (special->special != 0)
    return (numtx_s *)special->special->instance;
  if (special->display_special != 0)
    return &special->display_special->draw_mtx;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fc50
void NuSpecialSetInstanceMtx(nuhspecial_s *special, numtx_s *matrix) {
  if (special != 0 && special->scene != 0 && special->special != 0)
    *(numtx_s *)special->special->instance = *matrix;
}

// FUNCTION: LEGOBATMAN 0x0070fce0
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp) {
  nuinstanim_s *anim;
  if (sp->special)
    return sp->special->instance->animation;
  if (sp->display_special) {
    anim = sp->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim)
      return anim;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fd10
int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b) {
  if (a->special && a->special == b->special)
    return 1;
  if (a->display_special && a->display_special == b->display_special)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fd40
void NuSpecialClear(nuhspecial_s *special) {
  special->scene = 0;
  special->special = 0;
  special->display_special = 0;
}

// GLOBAL: LEGOBATMAN 0x009a248c
extern int nuspecial_clip_state;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuprim_vertex_group_source_s { // size 0x8
  u8 count;                                   // 0x0
  u8 block_count;                             // 0x1
  u8 flags;                                   // 0x2
  u8 unknown_03;                              // 0x3
  i8 *values;                                 // 0x4
} NUPRIM_VERTEX_GROUP_SOURCE;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fd50
NUPRIM_VERTEX_GROUP_SOURCE *NuVertexStatesCreate(VARIPTR *buffer, i32 count) {
  NUPRIM_VERTEX_GROUP_SOURCE *states;
  i32 blocks;
  i32 size;
  i32 i;
  states = (NUPRIM_VERTEX_GROUP_SOURCE *)((buffer->addr + 3) & ~3);
  buffer->addr = ((buffer->addr + 3) & ~3) + sizeof(NUPRIM_VERTEX_GROUP_SOURCE);
  states->count = (u8)count;
  states->flags = 0;
  blocks = count / 16;
  if (count % 16 != 0) {
    ++blocks;
  }
  states->block_count = (u8)blocks;
  states->values = (i8 *)((buffer->addr + 15) & ~15);
  size = blocks * 16;
  buffer->addr = ((buffer->addr + 15) & ~15) + size;
  for (i = 0; i < size; ++i) {
    states->values[i] = 0;
  }
  return states;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fdd0
void NuVertexStatesSetGroupState(NUPRIM_VERTEX_GROUP_SOURCE *states, i32 group,
                                 i32 value) {
  states->values[group] = (i8)value;
}

// FUNCTION: LEGOBATMAN 0x0070fdf0
int NuSpecialSetClipping(int enabled, int state) {
  int previous = nuspecial_clip_state;
  if (enabled == 0)
    nuspecial_clip_state = -1;
  else
    nuspecial_clip_state = state;
  return previous;
}

struct nulight_s {
  unsigned char pad0[4];
  unsigned char enabled; // 0x04
  unsigned char pad5;
  unsigned char casts_shadow; // 0x06
  unsigned char pad7[0x12e0 - 7];
  int shadow_active; // 0x12e0
};

class NuShadowLightManagerUnk {
public:
  void AddUnk0070a420(nulight_s *light);
};

// GLOBAL: LEGOBATMAN 0x029e6380
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

// GLOBAL: LEGOBATMAN 0x029e6514
extern int nuspecial_nshadowlights;

// GLOBAL: LEGOBATMAN 0x029edc84
extern nulight_s *nuspecial_shadowlights[4];

// GLOBAL: LEGOBATMAN 0x029f1964
extern int nuspecial_shadowLightHaveClipOverrides;

// GLOBAL: LEGOBATMAN 0x029ee850
extern int nuspecial_shadowLightClipOverrides[4];

// FUNCTION: LEGOBATMAN 0x0070fe20
void NuSpecialAddShadowLight(nulight_s *light) {
  if (nuspecial_nshadowlights < 4 && light->enabled != 0 &&
      light->shadow_active == 0 && light->casts_shadow != 0) {
    light->shadow_active = 1;
    nuspecial_shadowlights[nuspecial_nshadowlights++] = light;
    nuspecial_shadowLightHaveClipOverrides = 0;
    nuspecial_shadow_manager.AddUnk0070a420(light);
  }
}

// FUNCTION: LEGOBATMAN 0x0070fed0
void NuSpecialClearShadowLights(void) {
  for (int i = 0; i != nuspecial_nshadowlights; i++)
    nuspecial_shadowlights[i]->shadow_active = 0;
  nuspecial_shadowLightHaveClipOverrides = 0;
  nuspecial_nshadowlights = 0;
}

// FUNCTION: LEGOBATMAN 0x0070ff10
int NuSpecialGetActiveShadowLights(void) { return nuspecial_nshadowlights; }

// FUNCTION: LEGOBATMAN 0x0070ff20
int NuSpecialHasActiveShadowLights(void) { return nuspecial_nshadowlights > 0; }

// FUNCTION: LEGOBATMAN 0x0070ff30
nulight_s *NuSpecialGetShadowLight(int index) {
  return nuspecial_shadowlights[index];
}

// FUNCTION: LEGOBATMAN 0x0070ff40
int NuSpecialHaveShadowClipTestResults(void) {
  return nuspecial_shadowLightHaveClipOverrides;
}

// FUNCTION: LEGOBATMAN 0x0070ff50
int NuSpecialGetShadowClipTestResult(int index) {
  if (nuspecial_shadowLightHaveClipOverrides == 0)
    return -1;
  return nuspecial_shadowLightClipOverrides[index];
}

// FUNCTION: LEGOBATMAN 0x0070ff70
void NuSpecialClearShadowClipTestResults(void) {
  nuspecial_shadowLightHaveClipOverrides = 0;
}

// FUNCTION: LEGOBATMAN 0x0070ff80
void NuSpecialSetShadowClipTestResultsOff(void) {
  nuspecial_shadowLightHaveClipOverrides = 1;
  nuspecial_shadowLightClipOverrides[0] = 0;
  nuspecial_shadowLightClipOverrides[1] = 0;
  nuspecial_shadowLightClipOverrides[2] = 0;
  nuspecial_shadowLightClipOverrides[3] = 0;
}

// 0x006fced0 again: static and empty, but called with a pointer argument, so
// VC8 keeps the call and knows it clobbers nothing.
static void NuDebugUnk006fced0(...) {}

// FUNCTION: LEGOBATMAN 0x0070ffb0
void NuSplineList(nugscn_s *scene) {
  if (scene != 0) {
    nugspline_s *spline = scene->splines;
    for (int i = 0; i < scene->numsplines; i++, spline++)
      NuDebugUnk006fced0(i, spline->name);
  }
}

// FUNCTION: LEGOBATMAN 0x0070ffe0
nugspline_s *NuSplineFind(nugscn_s *scene, char *name) {
  int i;
  nugspline_s *s;
  if (scene) {
    s = scene->splines;
    for (i = 0; i < scene->numsplines; i++, s++) {
      if (NuStrICmp(name, s->name) == 0)
        return s;
    }
  }
  return 0;
}

char *NuStrIStr(char *str, const char *sub);
int NuStrNICmp(const char *a, const char *b, int n);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710030
i32 NuSplineFindAllSub(nugscn_s *scene, char *name, nugspline_s **results,
                       i32 capacity) {
  i32 count;
  nugspline_s *spline;
  i32 index;
  if (capacity <= 0 || scene == NULL) {
    return 0;
  }
  count = 0;
  spline = scene->splines;
  for (index = 0; index < scene->numsplines; ++spline, ++index) {
    if (NuStrIStr(spline->name, name) != NULL) {
      results[count++] = spline;
      if (count >= capacity) {
        return count;
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00710090
int NuSplineFindAllBeg(nugscn_s *scene, char *name, nugspline_s **results,
                       int capacity) {
  if (capacity <= 0 || scene == 0)
    return 0;
  int count = 0;
  nugspline_s *spline = scene->splines;
  for (int i = 0; i < scene->numsplines; spline++, i++) {
    if (NuStrNICmp(name, spline->name, -1) == 0) {
      results[count++] = spline;
      if (count >= capacity)
        break;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x007100f0
nugspline_s *NuSplineFindNextBeg(nugscn_s *scene, char *name,
                                 nugspline_s *previous) {
  if (scene == 0)
    return 0;
  nugspline_s *spline = previous + 1;
  if (previous == 0)
    spline = scene->splines;
  nugspline_s *end = scene->splines + scene->numsplines;
  for (; spline < end; spline++) {
    if (NuStrNICmp(name, spline->name, -1) == 0)
      return spline;
  }
  return 0;
}

extern u32 NuQFntMode;

extern u32 NuQFntModeStack[16];

extern i32 NuQFntModeStackIndex;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007101d0
void NuQFntPushPrintMode(u32 mode) {
  if (NuQFntModeStackIndex < 16) {
    NuQFntModeStack[NuQFntModeStackIndex++] = NuQFntMode;
  }
  NuQFntMode = mode;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710210
void NuQFntPopPrintMode(void) {
  if (NuQFntModeStackIndex > 0) {
    NuQFntMode = NuQFntModeStack[--NuQFntModeStackIndex];
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vucharidx_s { // size 0x4
  u16 unicode;               // 0x0
  u16 index;                 // 0x2
} VUCHARIDX;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufntchar_s { // size 0xc
  f32 x;                     // 0x0
  f32 y;                     // 0x4
  f32 width;                 // 0x8
} VUFNTCHAR;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
struct vufnt_s {                              // size 0x4c
  u8 unknown_0000[6];                         // 0x00
  u16 flags;                                  // 0x06
  i32 size;                                   // 0x08
  i32 glyph_count;                            // 0x0c
  i32 unicode_count;                          // 0x10
  f32 height;                                 // 0x14
  f32 baseline;                               // 0x18
  f32 space_width;                            // 0x1c
  i32 mode;                                   // 0x20
  f32 ic_gap;                                 // 0x24
  void *legacy_font;                          // 0x28
  f32 *x_scale;                               // 0x2c
  f32 *y_scale;                               // 0x30
  VUFNTCHAR *glyphs;                          // 0x34
  VUCHARIDX *unicode_map;                     // 0x38
  void *hdr;                                  // 0x3c
  struct numtl_s *material;                   // 0x40
  u32 *color_abgr;                            // 0x44
  struct nuqfnt_render_data_s *platform_data; // 0x48
};

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

extern VUFNT *system_qfont;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710240
void NuQFntSetICGap(VUFNT *font, f32 ic_gap) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->ic_gap = ic_gap;
  }
}

extern f32 nuqfnt_space_width;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710260
void NuQFntSetSpaceWidth(VUFNT *font, f32 width) { nuqfnt_space_width = width; }

#define NUQFNT_CS_UNIT_Y_DOWN 4 /* unit scale, y down */

#define NUQFNT_CS_640X224                                                      \
  3 /* a 640 by 224 screen, y down from the top left                           \
     */

#define NUQFNT_CS_HALF_HEIGHT 2 /* unit width, half height */

extern f32 qfnt_height_scale;

extern f32 qfnt_len_scale;

extern f32 qfnt_offscale_y;

extern f32 qfnt_offscale_x;

extern f32 qfnt_rezscale_h;

extern f32 qfnt_rezscale_w;

extern i32 nuqfnt_cs_mode;
extern float g_NuSpecialF_009a6dc8;
extern float g_NuSpecialF_009a6dcc;
// FUNCTION: LEGOBATMAN 0x00710270
float NuSpecialGetF_00710270(void) { return g_NuSpecialF_009a6dc8; }

// FUNCTION: LEGOBATMAN 0x00710280
float NuSpecialGetF_00710280(void) { return g_NuSpecialF_009a6dcc; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710290
i32 NuQFntSetCoordinateSystem(i32 mode) {
  i32 previous = nuqfnt_cs_mode;
  nuqfnt_cs_mode = mode;
  switch (mode) {
  case NUQFNT_CS_HALF_HEIGHT:
    qfnt_rezscale_w = 1.0f;
    qfnt_rezscale_h = 0.5f;
    qfnt_offscale_x = 1.0f;
    qfnt_offscale_y = 1.0f;
    qfnt_len_scale = 1.0f;
    qfnt_height_scale = 1.0f;
    break;
  case NUQFNT_CS_640X224:
    qfnt_rezscale_w = 320.0f;
    qfnt_rezscale_h = -112.0f;
    qfnt_offscale_x = 320.0f;
    qfnt_offscale_y = 112.0f;
    qfnt_len_scale = 0.003125f;
    qfnt_height_scale = -0.008928572f;
    break;
  case NUQFNT_CS_UNIT_Y_DOWN:
    qfnt_rezscale_w = 1.0f;
    qfnt_rezscale_h = 1.0f;
    qfnt_offscale_x = 0.0f;
    qfnt_offscale_y = 0.0f;
    qfnt_len_scale = 1.0f;
    qfnt_height_scale = -1.0f;
    break;
  default:
    qfnt_rezscale_w = 0.0625f;
    qfnt_rezscale_h = 0.0625f;
    qfnt_offscale_x = 0.0f;
    qfnt_offscale_y = 0.0f;
    qfnt_len_scale = 16.0f;
    qfnt_height_scale = 16.0f;
    break;
  }
  return previous;
}

extern i32 NuQFntCSModeStack[16];

extern i32 NuQFntCSModeStackIndex;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710390
void NuQFntPushCoordinateSystem(i32 mode) {
  if (NuQFntCSModeStackIndex < 16) {
    NuQFntCSModeStack[NuQFntCSModeStackIndex++] = nuqfnt_cs_mode;
  }
  NuQFntSetCoordinateSystem(mode);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007103c0
void NuQFntPopCoordinateSystem(void) {
  if (NuQFntCSModeStackIndex > 0) {
    NuQFntSetCoordinateSystem(NuQFntCSModeStack[--NuQFntCSModeStackIndex]);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007103f0
u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode) {
  i32 middle = count / 2;
  i32 low;
  i32 high;
  if (unicode > map[count - 1].unicode) {
    return 0xffff;
  }
  low = 0;
  high = count - 1;
  while (map[middle].unicode != unicode) {
    if (high == low + 1) {
      if (map[high].unicode == unicode) {
        return map[high].index;
      }
      if (map[low].unicode == unicode) {
        return map[low].index;
      }
      return 0xffff;
    }
    if (map[middle].unicode > unicode) {
      high = middle;
      middle = (low + high) >> 1;
    } else if (map[middle].unicode < unicode) {
      low = middle;
      middle = (low + high) >> 1;
    } else if (high == low) {
      return 0xffff;
    }
  }
  return map[middle].index;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710490
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0xffff;
  }
  return UnicodeToIndexFast(font->unicode_map, font->unicode_count, character);
}

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007104c0
void NuQFntEncodeUnicodeString(VUFNT *font, u16 *text) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    while (*text != 0) {
      *text = UnicodeToIndexFast(font->unicode_map, font->unicode_count, *text);
      if (*text == 0xffff) {
        *text = '?';
      }
      ++text;
    }
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710510
void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return;
  }
  while (*text != '\0') {
    u16 character;
    text = (char *)NuUnicodeCharFromUTF8(&character, (u8 *)text);
    *encoded = NuQFntEncodeUnicodeChar(font, character);
    if (*encoded == 0xffff) {
      *encoded = NuQFntEncodeUnicodeChar(font, '?');
    }
    ++encoded;
  }
  *encoded = 0;
}

struct QFntGlyphUnk {
  char pad0[8];
  f32 width;
};
struct QFntViewUnk {
  char pad0[0x24];
  f32 spacing;
  char pad1[4];
  f32 *x_scale;
  char pad2[4];
  QFntGlyphUnk *glyphs;
};
extern QFntViewUnk *g_unk029f3f30;
extern f32 g_unk029f3f2c;
extern u8 g_unk029f3f38;
extern f32 g_NuSpecialF_009a6dc8;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

// STUB: LEGOBATMAN 0x007105a0
f32 NuQFntStringWidthUnk(QFntViewUnk *font, u16 *str) {
  f32 zero;
  f32 sum;
  f32 w;
  u16 c;
  if (font == NULL) {
    font = g_unk029f3f30;
    if (font == NULL) {
      return 0.0f;
    }
  }
  zero = 0.0f;
  sum = *font->x_scale;
  c = *str;
  if (c != 0) {
    do {
      i32 ch = c;
      str++;
      switch (ch) {
      case 0x20:
        if (g_unk029f3f2c == 0.0f) {
          w = g_unk029f3f2c;
        } else {
          w = font->glyphs[ch].width;
        }
        break;
      case 0x30:
      case 0x31:
      case 0x32:
      case 0x33:
      case 0x34:
      case 0x35:
      case 0x36:
      case 0x37:
      case 0x38:
      case 0x39:
        if (g_unk029f3f38 & 1) {
          w = font->glyphs[NuQFntEncodeUnicodeChar((VUFNT *)font, '0')].width;
        } else {
          w = font->glyphs[ch].width;
        }
        break;
      case 0xffff:
        w = zero;
        break;
      default:
        w = font->glyphs[ch].width;
        break;
      }
      c = *str;
      w += font->spacing;
      f32 sp = font->spacing;
      sum = w + sp + sum;
    } while (c != 0);
  }
  return g_NuSpecialF_009a6dc8 * zero * sum;
}

struct QFntUtf8Unk {
  char pad0[0x10];
  i32 unicode_count; // 0x10
  char pad14[0x24 - 0x14];
  f32 spacing; // 0x24
  char pad28[4];
  f32 *x_scale; // 0x2c
  char pad30[4];
  QFntGlyphUnk *glyphs;   // 0x34
  VUCHARIDX *unicode_map; // 0x38
};

// STUB: LEGOBATMAN 0x007106b0
f32 NuQFntStringWidthUTF8Unk(QFntUtf8Unk *font, char *str) {
  f32 scale;
  f32 sum;
  f32 w;
  u16 c;
  u16 idx;
  if (font == NULL) {
    font = (QFntUtf8Unk *)g_unk029f3f30;
    if (font == NULL) {
      return 0.0f;
    }
  }
  sum = 0.0f;
  scale = *font->x_scale;
  while (*str != 0) {
    str = (char *)NuUnicodeCharFromUTF8(&c, (u8 *)str);
    idx = UnicodeToIndexFast(font->unicode_map, font->unicode_count, c);
    if (idx == 0xffff) {
      idx = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
    }
    switch (c) {
    case 0x20:
      if (g_unk029f3f2c != 0.0f) {
        w = g_unk029f3f2c;
      } else {
        w = font->glyphs[idx].width;
      }
      break;
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      if (g_unk029f3f38 & 1) {
        w = font->glyphs[NuQFntEncodeUnicodeChar((VUFNT *)font, '0')].width;
      } else {
        w = font->glyphs[idx].width;
      }
      break;
    default:
      w = font->glyphs[idx].width;
      break;
    }
    f32 sp = font->spacing;
    sum = w + sp + sum;
  }
  return g_NuSpecialF_009a6dc8 * sum * scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007107d0
f32 NuQFntHeight(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return *font->y_scale * font->height * qfnt_height_scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710800
f32 NuQFntBaseline(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return *font->y_scale * font->baseline * qfnt_height_scale;
}

extern f32 qfnt_justify_stretch;

extern f32 qfnt_justify_squash;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710830
void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch) {
  qfnt_justify_squash = 1.0f > squash ? 1.0f : squash;
  qfnt_justify_stretch = 1.0f > stretch ? 1.0f : stretch;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710880
void NuQFntSetRS(void *stream, VUFNT *font) { font->mode = 1; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007108b0
void NuQFntSetScaleRS(void *stream, VUFNT *font, f32 x_scale, f32 y_scale) {
  *font->x_scale = x_scale;
  if ((NuQFntMode & 4) != 0) {
    *font->y_scale = y_scale;
    return;
  }
  *font->y_scale = (f32)(y_scale * 0.5);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710900
void NuQFntSet(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->mode = 1;
    nuqfnt_space_width = font->space_width;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710930
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    *font->x_scale = x_scale;
    if ((NuQFntMode & 4) != 0) {
      *font->y_scale = y_scale;
    } else {
      *font->y_scale = (f32)(y_scale * 0.5);
    }
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuqfnt_render_data_s { // size 0x58
  u32 colour;                         // 0x00
  f32 x;                              // 0x04
  f32 y;                              // 0x08
  f32 z;                              // 0x0c
  NUMTX matrix;                       // 0x10
  f32 x_scale;                        // 0x50
  f32 y_scale;                        // 0x54
} NUQFNT_RENDER_DATA;

typedef void NUQFNT;

typedef struct rndrstream_s RNDRSTREAM;

void NuQFntSetMtxRS(RNDRSTREAM *stream, NUQFNT *font, NUMTX *mtx);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710980
void NuQFntSetMtx(VUFNT *font, NUMTX *mtx) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->platform_data->matrix = *mtx;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007109b0
void NuQFntSetColour(VUFNT *font, u32 colour) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->platform_data->colour = colour;
  }
}

// FUNCTION: LEGOBATMAN 0x007109d0
f32 NuQFntVPrintUnk(QFntUtf8Unk *font, const char *fmt, va_list args) {
  char buf[1024];
  vsprintf(buf, fmt, args);
  return NuQFntStringWidthUTF8Unk(font, buf);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710a30
void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z) {
  if (nuqfnt_cs_mode != 4) {
    x = x * qfnt_rezscale_w + qfnt_offscale_x;
    y = y * qfnt_rezscale_h + qfnt_offscale_y - font->baseline * *font->y_scale;
  }
  font->platform_data->x = x;
  font->platform_data->y = y;
  font->platform_data->z = z;
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
struct TEXTURE_ANIM_PROGRAM {     // size 0x1bc
  TEXTURE_ANIM_PROGRAM *next;     // 0x000
  TEXTURE_ANIM_PROGRAM *previous; // 0x004
  char name[32];                  // 0x008
  i32 on_signal[32];              // 0x028
  i32 off_signal[32];             // 0x0a8
  u32 on_mask;                    // 0x128
  u32 off_mask;                   // 0x12c
  i16 label_ids[32];              // 0x130
  i16 label_offsets[32];          // 0x170
  i32 label_count;                // 0x1b0
  i16 instruction_count;          // 0x1b4
  i16 flags;                      // 0x1b6
  u16 mask;                       // 0x1b8
  i16 instructions[1];            // 0x1ba
};

#define NUQFNT_MODE_2D 0x2

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710a90
void NuAccumulateDifference(i32 a, i32 b, i32 *total) { *total += a - b; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710e10
void NuQFntSet2d(VUFNT *font) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSet(font);
  NuQFntPopPrintMode();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710e80
void NuQFntSetScale2d(VUFNT *font, f32 x_scale, f32 y_scale) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSetScale(font, x_scale, y_scale);
  NuQFntPopPrintMode();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710f10
void NuQFntSetColour2d(VUFNT *font, u32 colour) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSetColour(font, colour);
  NuQFntPopPrintMode();
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
typedef struct PC_TEXTURE_ANIM_LIST {    // size 0xc
  void *first;                           // 0x0
  struct PC_TEXTURE_ANIM_LIST *next;     // 0x4
  struct PC_TEXTURE_ANIM_LIST *previous; // 0x8
} PC_TEXTURE_ANIM_LIST;

// TCS layout, from saga-pc nu2api/numath/nurand.h
typedef struct nunrand_s { // size 0x4
  i32 value;               // 0x0
} NURAND;

extern NURAND texanim_rand;

static u32 nta_sig_on = 0;

static u32 nta_sig_off = 0;

static u32 nta_sig_old = 0;

static i32 xdeflabtabcnt = 0;

extern PC_TEXTURE_ANIM_LIST *ntal_first;

static PC_TEXTURE_ANIM_LIST *ntal_free = 0;

static PC_TEXTURE_ANIM_LIST TextureAnimationListBuffer[64] = {0};

static void *GHGTextureProgramsPC = 0;

// FUNCTION: LEGOBATMAN 0x00710ff0
void Unk_00710ff0(void) {}

// FUNCTION: LEGOBATMAN 0x00711090
void Unk_00711090(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007111c0
void NuTexAnimProgSysInit(void) {
  i32 i;
  GHGTextureProgramsPC = NULL;
  for (i = 0; i < 63; i++) {
    TextureAnimationListBuffer[i].next = &TextureAnimationListBuffer[i + 1];
  }
  TextureAnimationListBuffer[63].next = NULL;
  ntal_free = TextureAnimationListBuffer;
  ntal_first = NULL;
  xdeflabtabcnt = 0;
  nta_sig_old = 0;
  nta_sig_off = 0;
  nta_sig_on = 0;
  texanim_rand.value = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711230
TEXTURE_ANIM_PROGRAM *NuTexAnimProgFind(const char *name) {
  TEXTURE_ANIM_PROGRAM *program;
  for (program = (TEXTURE_ANIM_PROGRAM *)GHGTextureProgramsPC; program != NULL;
       program = program->next) {
    if (NuStrICmp(name, program->name) == 0) {
      break;
    }
  }
  return program;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007112b0
void NuTexAnimProgInit(TEXTURE_ANIM_PROGRAM *program) {
  i32 i;
  if (program == NULL) {
    return;
  }
  for (i = 0; i < 32; ++i) {
    program->off_signal[i] = -1;
    program->on_signal[i] = -1;
  }
  program->instruction_count = 0;
  program->on_mask = 0;
  program->off_mask = 0;
  program->name[0] = 0;
  program->label_count = 0;
  program->flags &= ~1;
  program->mask = 1;
}

#define TEXANIM_OP_XREF 17

#define TEXANIM_OP_END 16

#define TEXANIM_OP_UNTILTEX 15

#define TEXANIM_OP_REPEND 14

#define TEXANIM_OP_REPEAT 13

#define TEXANIM_OP_RET 12

#define TEXANIM_OP_BTEX 11

#define TEXANIM_OP_GOSUB 10

#define TEXANIM_OP_GOTO 9

#define TEXANIM_OP_RATE 7

#define TEXANIM_OP_WAIT 4

#define TEXANIM_OP_TEXADJR 3

#define TEXANIM_OP_TEXADJ 2

#define TEXANIM_OP_TEXR 1

#define TEXANIM_OP_TEX 0

static i32 TextureAnimationLabelOffsetsPrivate[64] = {0};

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

void NuFileClose(int file);

int NuFileWrite(int file, void *data, int size);

int NuFileOpen(char *path, int mode);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711390
void NuTexAnimProgWrite(char *path, TEXTURE_ANIM_PROGRAM *program) {
  NUFILE file = NuFileOpen(path, 1);
  if (file != 0) {
    NuFileWrite(file, program,
                sizeof(*program) + program->instruction_count * 2);
    NuFileClose(file);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711480
void NuTexAnimProgAssembleEnd(TEXTURE_ANIM_PROGRAM *program) {
  i16 index = 0;
  while (index < program->instruction_count) {
    switch (program->instructions[index]) {
    case TEXANIM_OP_TEX:
      index += 2;
      break;
    case TEXANIM_OP_TEXR:
      index += 2;
      break;
    case TEXANIM_OP_TEXADJ:
      index += 4;
      break;
    case TEXANIM_OP_TEXADJR:
      index += 5;
      break;
    case TEXANIM_OP_WAIT:
      index += 3;
      break;
    case TEXANIM_OP_RATE:
      index += 3;
      break;
    case TEXANIM_OP_GOTO:
      program->instructions[index + 1] = (i16)
          TextureAnimationLabelOffsetsPrivate[program->instructions[index + 1]];
      index += 2;
      break;
    case TEXANIM_OP_GOSUB:
      program->instructions[index + 1] = (i16)
          TextureAnimationLabelOffsetsPrivate[program->instructions[index + 1]];
      index += 2;
      break;
    case TEXANIM_OP_BTEX:
      program->instructions[index + 3] = (i16)
          TextureAnimationLabelOffsetsPrivate[program->instructions[index + 3]];
      index += 4;
      break;
    case TEXANIM_OP_RET:
      ++index;
      break;
    case TEXANIM_OP_REPEAT:
      index += 3;
      break;
    case TEXANIM_OP_REPEND:
      ++index;
      break;
    case TEXANIM_OP_UNTILTEX:
      index += 3;
      break;
    case TEXANIM_OP_END:
      ++index;
      break;
    case TEXANIM_OP_XREF:
      index += 2;
      break;
    }
  }
}
