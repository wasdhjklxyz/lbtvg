// gameapi/apiobject_unk.cpp: saga keeps these in
// legoapi/items/base/apiobject.cpp; Batman file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include <stddef.h>
#include <string.h>

struct ANIMPACKET_s {
  union {
    f32 current_time;
    f32 field_0x00;
  };
  union {
    f32 previous_time;
    f32 field_0x04;
  };
  f32 blend_elapsed;  // 0x08
  f32 blend_duration; // 0x0c
  union {
    f32 blend_source_time;
    f32 time;
  };
  union {
    f32 blend_target_time;
    f32 time2;
  };
  u32 pad_0x18[(0x20 - 0x18) / 4];
  union {
    f32 field_0x20;
    f32 time_secondary;
  }; // 0x20
  u32 pad_0x24[(0x30 - 0x24) / 4];
  union {
    u8 flags;
    u8 field_0x30;
  };
  u8 blending;           // 0x31
  i16 blend_animation_a; // 0x32
  i16 blend_animation_b; // 0x34
  i16 animation_index;   // 0x36
  union {
    i16 previous_animation;
    i16 field_0x38;
  };
  union {
    i16 requested_animation;
    i16 field_0x3a;
  };
  u8 blend_source_reversed; // 0x3c
  u8 blend_target_reversed; // 0x3d
  u8 current_reversed;      // 0x3e
  u8 pad_0x3f;
  u16 pad_0x40;
  union {
    i16 overlay_animation; // -1 when no overlay is active
    u16 frame;
  }; // 0x42
  f32 field_0x44; // 0x44
};

struct CHARACTERANIM_s {
  char *name;       // 0x00
  u32 flags;        // 0x04
  i16 animation_id; // 0x08
  u8 pad0a;
  u8 stop_frame; // 0x0b
  u32 pad0c[(0x1c - 0x0c) / 4];
  f32 speed_x;        // 0x1c
  f32 action_speed;   // 0x20
  u8 event_frames[4]; // 0x24
};

struct CHARACTERDATA {
  i32 name_id;                 // 0x00
  u32 model_flags;             // 0x04
  char *dir;                   // 0x08
  char *name;                  // 0x0c
  CHARACTERANIM_s *animations; // 0x10
  i16 animation_count;         // 0x14
  i16 icon_model;              // 0x16
  void *move_fn;               // 0x18
  void *animate_fn;            // 0x1c
  void *post_animate_fn;       // 0x20
  void *game_character;        // 0x24
  void *effects;               // 0x28
  f32 scaled_radius;           // 0x2c
  f32 collision_radius;        // 0x30
  f32 bottom;                  // 0x34
  f32 top;                     // 0x38
  f32 model_scale;             // 0x3c
  u32 ai_path_capabilities;    // 0x40
  u32 extra_flags;             // 0x44
};

struct CHARACTERMODEL_s {
  u32 pad00;
  struct NUHGOBJ *hierarchy; // 0x04
  void **model_data_a;       // 0x08
  void **model_data_b;       // 0x0c
};

struct APICHARACTERMODEL {
  u16 model_id;                // 0x00
  u8 flags;                    // 0x02
  u8 field_0x3;                // 0x03
  void *hierarchy;             // 0x04
  void **model_data_a;         // 0x08
  void **model_data_b;         // 0x0c
  void **model_data_c;         // 0x10
  u8 points_of_interest[0x50]; // 0x14
  u8 pad64[0x6c - 0x64];
};

struct APICHARDATA {
  u32 pad00;
  u32 model_flags; // 0x04
  u8 pad08[0x48 - 0x08];
};

struct APICHARACTERSYS_s {
  i32 character_count; // 0x00
  u32 pad04;
  i32 model_id_capacity;     // 0x08
  i32 permanent_model_count; // 0x0c
  i32 loaded_model_count;    // 0x10
  u32 pad14;
  APICHARACTERMODEL *models; // 0x18
  i16 *playermodelids;       // 0x1c
  APICHARDATA *char_data;    // 0x20
};

// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARACTERSYS_s *apicharsys;

f32 NuAnimEndFrame(void *anim);

// FUNCTION: LEGOBATMAN 0x00595fb0
f32 AnimEndFrame(CHARACTERMODEL_s *model, i32 animation) {
  if (model != 0 && animation >= 0 &&
      animation < apicharsys->model_id_capacity &&
      model->model_data_b[animation] != 0)
    return NuAnimEndFrame(model->model_data_b[animation]);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00595ff0
u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation) {
  if (animation != -1 && model->model_data_b[animation] != 0)
    return ((CHARACTERANIM_s *)model->model_data_a[animation])->flags;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0095ea5c
static i32 AnimBlendMode = 1;

// FUNCTION: LEGOBATMAN 0x00596020
void SetAnimBlendMode(i32 mode) { AnimBlendMode = mode; }

// FUNCTION: LEGOBATMAN 0x00596030
i32 GetAnimBlendMode(void) { return AnimBlendMode; }

struct APIOBJECT {
  u8 pad000[0x1fc];
  u32 flags; // 0x1fc, bit 0 = in use
  u8 pad200[0x259 - 0x200];
  u8 index; // 0x259
};

struct APIOBJECTSYS_s {
  u32 object_size;                    // 0x00
  APIOBJECT *objects;                 // 0x04
  unsigned __int64 line_of_sight[64]; // 0x08
  u8 pad208[0x218 - 0x208];
};

void *AISysBufferAlloc(variptr_u *buf, variptr_u *buf_end, u32 size);

// FUNCTION: LEGOBATMAN 0x00596040
APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end) {
  APIOBJECTSYS_s *system =
      (APIOBJECTSYS_s *)AISysBufferAlloc(buf, buf_end, sizeof(APIOBJECTSYS_s));
  if (system != 0) {
    memset(system, 0, sizeof(*system));
    if (size != 0) {
      system->objects = (APIOBJECT *)AISysBufferAlloc(buf, buf_end, size * 64);
      if (system->objects != 0) {
        system->object_size = size;
        memset(system->objects, 0, size * 64);
      }
    }
  }
  return system;
}

// FUNCTION: LEGOBATMAN 0x005960e0
APIOBJECT *APIObjectCreate(APIOBJECTSYS_s *system) {
  i32 index;
  APIOBJECT *object;
  if (system != 0 && system->object_size != 0) {
    object = system->objects;
    for (index = 0; index < 64;
         ++index, object = (APIOBJECT *)((u8 *)object + system->object_size)) {
      if ((object->flags & 1) == 0) {
        memset(object, 0, system->object_size);
        object->flags |= 1;
        object->index = index;
        return object;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00596130
void APIObjectRemoveFromLOSTable(APIOBJECTSYS_s *system, APIOBJECT *source,
                                 APIOBJECT *target) {
  if (source != 0) {
    system->line_of_sight[source->index] &=
        ~((unsigned __int64)1 << target->index);
  } else {
    system->line_of_sight[target->index] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00596180
void APIObjectDestroy(APIOBJECTSYS_s *system, APIOBJECT *object) {
  if (system == 0 || object == 0 || system->object_size == 0)
    return;
  if (system->line_of_sight != 0) {
    APIOBJECT *other = system->objects;
    for (i32 i = 0; i < 64; i++) {
      if ((other->flags & 1) != 0)
        APIObjectRemoveFromLOSTable(system, other, object);
      other = (APIOBJECT *)((u8 *)other + system->object_size);
    }
    APIObjectRemoveFromLOSTable(system, 0, object);
  }
  memset(object, 0, system->object_size);
}

// FUNCTION: LEGOBATMAN 0x005961f0
void APIObjectDestroyAll(APIOBJECTSYS_s *system) {
  if (system != 0)
    memset(system->objects, 0, system->object_size * 64);
}

u32 NuRandInt(void);

#include "gameobject_unk.h"

extern "C" f32 NuFsqrt(f32 f);

i32 NewRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags);

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);

f32 APIObjectSafeDivide(f32 a, f32 b);

void NuVecAdd(NUVEC *dst, const NUVEC *a, const NUVEC *b);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/apiobject.c
// FUNCTION: LEGOBATMAN 0x00596210
i32 QuickNewRayCast(NUVEC *position, NUVEC *movement, f32 radius,
                    i32 scan_flags, f32 max_distance, f32 step) {
  f32 distance;
  i32 hit;
  NUVEC direction;
  NUVEC travelled;
  NUVEC current;
  NUVEC segment;
  if (step > 0.0f) {
    distance = movement->x * movement->x + movement->y * movement->y +
               movement->z * movement->z;
    if (distance > max_distance * max_distance) {
      return 0;
    }
    if (distance < step * step) {
      return NewRayCast(position, movement, radius, scan_flags);
    }
    distance = NuFsqrt(distance);
    NuVecScale(&direction, movement, APIObjectSafeDivide(1.0f, distance));
    travelled.z = travelled.y = travelled.x = 0.0f;
    current = *position;
    while (distance > 0.0f) {
      if (distance >= step) {
        NuVecScale(&segment, &direction, step);
        distance -= step;
      } else {
        NuVecScale(&segment, &direction, distance);
        distance = 0.0f;
      }
      hit = NewRayCast(&current, &segment, radius, scan_flags);
      if (hit != 0) {
        NuVecAdd(movement, &travelled, &segment);
        return hit;
      }
      NuVecAdd(&current, &current, &segment);
      NuVecAdd(&travelled, &travelled, &segment);
    }
    return 0;
  } else {
    return NewRayCast(position, movement, radius, scan_flags);
  }
}

// from saga-pc gameapi/apiobject.c
// FUNCTION: LEGOBATMAN 0x005968b0
void APIObjectVelocities(GameObject_s *object) {
  f32 horizontal_squared;
  f32 absolute_velocity;
  u32 bits;

  if (object->velocity.x == 0.0f && object->velocity.z == 0.0f) {
    object->horizontal_velocity_magnitude = 0.0f;
    absolute_velocity = object->velocity.y;
    bits = *(u32 *)&absolute_velocity & 0x7fffffff;
    object->velocity_magnitude = *(f32 *)&bits;
    return;
  }

  horizontal_squared = object->velocity.x * object->velocity.x +
                       object->velocity.z * object->velocity.z;
  object->horizontal_velocity_magnitude = NuFsqrt(horizontal_squared);
  if (object->velocity.y == 0.0f) {
    object->velocity_magnitude = object->horizontal_velocity_magnitude;
  } else {
    object->velocity_magnitude =
        NuFsqrt(object->velocity.y * object->velocity.y + horizontal_squared);
  }
}

extern f32 MINFORCEAPART;
extern f32 MAXFORCEAPART;
f32 NuVecDot(NUVEC *a, NUVEC *b);
f32 NuVecNorm(NUVEC *out, NUVEC *v);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
#define U64_PAIR(x) (x)

// STUB: LEGOBATMAN 0x00596960
i32 APIObjectCollision(GameObject_s *first, GameObject_s *second) {
  NUVEC first_component;
  NUVEC normal;
  i32 unused;
  f32 value;
  f32 radius_sum;
  f32 first_dot;
  f32 first_speed;
  f32 second_radius;
  f32 force;
  f32 first_weight;
  f32 second_weight;
  i32 already_touching;
  NUVEC *first_position = &first->v98;
  NUVEC *second_position = &second->v98;
  f32 second_speed;
  f32 second_dot;
  NUVEC second_component;
  NUVEC average;
  if ((U64_PAIR(first->collide_with) & U64_PAIR(second->collide_mask)) != 0 ||
      (U64_PAIR(second->collide_with) & U64_PAIR(first->collide_mask)) != 0) {
    already_touching = 1;
  } else {
    already_touching = 0;
  }
  U64_PAIR(first->collide_with) |= U64_PAIR(second->collide_mask);
  U64_PAIR(second->collide_with) |= U64_PAIR(first->collide_mask);
  second_radius = second->scaled_radius;
  radius_sum = first->scaled_radius + second_radius;
  value = radius_sum;
  if (value > 0.0f) {
    first_weight = first->scaled_radius / value * 2.0f;
    second_weight = 2.0f - first_weight;
  } else {
    first_weight = second_weight = 1.0f;
  }
  if (already_touching == 0) {
    if ((first->flags1f8 & 0x80) != 0) {
      return 2;
    }
    if ((second->flags1f8 & 0x80) != 0) {
      return 2;
    }
    NuVecSub(&normal, second_position, first_position);
    NuVecNorm(&normal, &normal);
    first_speed = NuFsqrt(first->velocity.x * first->velocity.x +
                          first->velocity.y * first->velocity.y +
                          first->velocity.z * first->velocity.z);
    if (first_speed == 0.0f) {
      value = 0.0f;
    } else {
      value = 1.0f / first_speed;
    }
    first_component.x = value * first->velocity.x;
    first_component.y = value * first->velocity.y;
    first_component.z = value * first->velocity.z;
    second_speed = NuFsqrt((second->velocity.z * second->velocity.z) +
                           ((second->velocity.y * second->velocity.y) +
                            (second->velocity.x * second->velocity.x)));
    if (second_speed == 0.0f) {
      value = 0.0f;
    } else {
      value = 1.0f / second_speed;
    }
    second_component.x = second->velocity.x * value;
    second_component.y = second->velocity.y * value;
    second_component.z = second->velocity.z * value;
    first_dot = NuVecDot(&first_component, &normal);
    second_dot = NuVecDot(&second_component, &normal);
    value = first_dot * first_speed;
    first_component.x = normal.x * value;
    first_component.y = normal.y * value;
    first_component.z = normal.z * value;
    value = second_dot * second_speed;
    second_component.x = normal.x * value;
    second_component.y = normal.y * value;
    second_component.z = normal.z * value;
    if (first->dont_push != 0 && second->dont_push == 0) {
      second->velocity.x +=
          (first_component.x - second_component.x) * first_weight * 2.0f;
      second->velocity.y +=
          (first_component.y - second_component.y) * first_weight * 2.0f;
      second->velocity.z +=
          (first_component.z - second_component.z) * first_weight * 2.0f;
    } else if (first->dont_push == 0 && second->dont_push != 0) {
      first->velocity.x +=
          (second_component.x - first_component.x) * second_weight * 2.0f;
      first->velocity.y +=
          (second_component.y - first_component.y) * second_weight * 2.0f;
      first->velocity.z +=
          (second_component.z - first_component.z) * second_weight * 2.0f;
    } else {
      first->velocity.x +=
          (second_component.x - first_component.x) * second_weight;
      first->velocity.y +=
          (second_component.y - first_component.y) * second_weight;
      first->velocity.z +=
          (second_component.z - first_component.z) * second_weight;
      second->velocity.x +=
          (first_component.x - second_component.x) * first_weight;
      second->velocity.y +=
          (first_component.y - second_component.y) * first_weight;
      second->velocity.z +=
          (first_component.z - second_component.z) * first_weight;
    }
    return 2;
  }
  if ((first->flags1f8 & 0x80) != 0) {
    return 1;
  }
  if ((second->flags1f8 & 0x80) != 0) {
    return 1;
  }
  average.x = 0.5f * (second->velocity.x + first->velocity.x);
  average.y = 0.5f * (second->velocity.y + first->velocity.y);
  average.z = 0.5f * (second->velocity.z + first->velocity.z);
  if (first_position->x != second_position->x ||
      first_position->y != second_position->y ||
      first_position->z != second_position->z) {
    NuVecSub(&normal, second_position, first_position);
    NuVecNorm(&normal, &normal);
    value = NuFsqrt(average.x * average.x + average.y * average.y +
                    average.z * average.z);
    if (value < MINFORCEAPART) {
      value = MINFORCEAPART;
    } else if (value > MAXFORCEAPART) {
      value = MAXFORCEAPART;
    }
    force = 3.0f;
    value = value * (3.0 / 2.1f);
    NuVecScale(&normal, &normal, value);
    if (first->dont_push != 0 && second->dont_push == 0) {
      NuVecAdd(&second->velocity, &average, &normal);
      NuVecAdd(&second->velocity, &average, &normal);
    } else if (first->dont_push == 0 && second->dont_push != 0) {
      NuVecSub(&first->velocity, &average, &normal);
      NuVecSub(&first->velocity, &average, &normal);
    } else {
      NuVecSub(&first->velocity, &average, &normal);
      NuVecAdd(&second->velocity, &average, &normal);
    }
  }
  return 1;
}

static f32 NuSinApprox(i32 angle);
f32 NuRandFloat(void);

struct Unk596f10Obj {
  char pad0[0x68];
  f32 f68;
  char pad6c[4];
  f32 f70;
  char pad74[0x1fc - 0x74];
  u32 flags1fc;
  f32 f200;
  char pad204[4];
  f32 f208;
};

// STUB: LEGOBATMAN 0x00596f10
static void FUN_00596f10(Unk596f10Obj *a, Unk596f10Obj *b) {
  i32 angle = (u16)(i32)(NuRandFloat() * 65536.0);
  u32 abit = (a->flags1fc >> 1) & 1;
  if (abit && !(b->flags1fc & 2)) {
    f32 s = NuSinApprox(angle) * 4.0;
    b->f68 = s;
    f32 c = NuSinApprox(angle + 0x4000) * 4.0;
    b->f70 = c;
    b->f200 = s;
    b->f208 = c;
    a->f200 = a->f68;
    a->f208 = a->f70;
  } else if (!abit && (b->flags1fc & 2)) {
    f32 s = NuSinApprox(angle) * 4.0;
    a->f68 = s;
    f32 c = NuSinApprox(angle + 0x4000) * 4.0;
    a->f70 = c;
    a->f200 = s;
    a->f208 = c;
    b->f200 = b->f68;
    b->f208 = b->f70;
  } else {
    f32 s = NuSinApprox(angle) * 2.0f;
    a->f68 = s;
    f32 c = NuSinApprox(angle + 0x4000) * 2.0f;
    a->f70 = c;
    a->f200 = s;
    a->f208 = c;
    b->f68 = -s;
    b->f70 = -a->f70;
    b->f200 = b->f68;
    b->f208 = b->f70;
  }
}

// FUNCTION: LEGOBATMAN 0x00597d60
i32 ParticlesPerFrame(f32 particles_per_frame, f32 frame_time) {
  i32 scaled_count =
      (i32)(frame_time * 60.0f * (particles_per_frame * 65536.0f));
  i32 count = 0;
  while (scaled_count >= 0x10000) {
    scaled_count -= 0x10000;
    ++count;
  }
  if ((i32)(NuRandInt() >> 16) < scaled_count)
    ++count;
  return count;
}

// FUNCTION: LEGOBATMAN 0x00597db0
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time) {
  return ParticlesPerFrame(particles_per_second / 60.0f, frame_time);
}

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00595ea0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00595ec0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00595f00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00595fa0
static f32 NuCosApprox(i32 angle);

struct APIDEBRISENTRY_s {
  i32 effect;      // 0x00
  char name[0x10]; // 0x04
};

struct APIDEBRISSYS_s {
  i32 named_count;           // 0x00
  i32 capacity;              // 0x04
  APIDEBRISENTRY_s *entries; // 0x08
};

// FUNCTION: LEGOBATMAN 0x00597e10
i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name) {
  for (i32 index = debris_sys->named_count; index < debris_sys->capacity;
       ++index) {
    if (NuStrICmp(name, debris_sys->entries[index].name) == 0)
      return index;
  }
  return -1;
}

struct DEBRISTYPE_s {
  char name[16]; // 0x00
};

// GLOBAL: LEGOBATMAN 0x00a28cb4
extern i32 EDPP_MAX_TYPES;

// GLOBAL: LEGOBATMAN 0x00a28cb8
extern DEBRISTYPE_s **debtab;

i32 LookupDebrisEffectPage(char *name, i32 page);
i32 LookupDebrisEffectPageOnly(char *name, i32 page);

// FUNCTION: LEGOBATMAN 0x00597e60
APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count,
                               i32 flags, char **names, i32 page) {
  APIDEBRISSYS_s *sys = (APIDEBRISSYS_s *)((cursor->addr + 0xf) & ~0xf);
  cursor->addr = (cursor->addr + 0xf) & ~0xf;
  cursor->addr += sizeof(*sys);
  if (sys != 0) {
    memset(sys, 0, sizeof(*sys));
    sys->capacity = count;
    sys->named_count = flags;
    sys->entries = (APIDEBRISENTRY_s *)((cursor->addr + 0xf) & ~0xf);
    cursor->addr = (cursor->addr + 0xf) & ~0xf;
    cursor->addr += count * sizeof(*sys->entries);
    if (sys->entries != 0) {
      memset(sys->entries, -1, count * sizeof(*sys->entries));

      i32 i;
      for (i = 0; i < sys->named_count; i++) {
        NuStrCpy(sys->entries[i].name, names[i]);
        sys->entries[i].effect = -1;
        sys->entries[i].effect =
            LookupDebrisEffectPage(sys->entries[i].name, page);
      }
      for (i32 j = 1; i < sys->capacity && j < EDPP_MAX_TYPES; j++) {
        sys->entries[i].effect = -1;
        if (debtab[j] != 0) {
          NuStrCpy(sys->entries[i].name, debtab[j]->name);
          sys->entries[i].effect =
              LookupDebrisEffectPageOnly(sys->entries[i].name, page);
          i++;
        }
      }
      for (; i < sys->capacity; i++)
        sys->entries[i].effect = -1;
      return sys;
    }
  }
  return 0;
}

void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);

// FUNCTION: LEGOBATMAN 0x00597fc0
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1) {
    i32 handle = -1;
    AddFiniteShotDebrisEffect(&handle, system->entries[type].effect, position,
                              1);
    return 1;
  }
  return 0;
}

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, nuvec_s *position,
                                nuvec_s *emitter_momentum,
                                nuvec_s *particle_momentum, i32 count);

// FUNCTION: LEGOBATMAN 0x00598010
i32 AddGameDebrisMomentum(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                          nuvec_s *emitter_momentum,
                          nuvec_s *particle_momentum) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1) {
    i32 handle = -1;
    AddFiniteShotDebrisEffect2(&handle, system->entries[type].effect, position,
                               emitter_momentum, particle_momentum, 1);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00598070
i32 AddGameDebrisXYZ(APIDEBRISSYS_s *system, i32 type, f32 x, f32 y, f32 z) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1) {
    i32 handle = -1;
    nuvec_s position = {x, y, z};
    AddFiniteShotDebrisEffect(&handle, system->entries[type].effect, &position,
                              1);
    return 1;
  }
  return 0;
}

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);

// FUNCTION: LEGOBATMAN 0x005980e0
i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, u16 z_rotation, u16 y_rotation) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1 && count > 0) {
    AddVariableShotDebrisEffect(system->entries[type].effect, position, count,
                                z_rotation, y_rotation);
    return 1;
  }
  return 0;
}

void AddVariableShotDebrisEffectMtx3(i32 effect, nuvec_s *position,
                                     nuvec_s *momentum, i32 count,
                                     numtx_s *orientation, numtx_s *matrix);

// GLOBAL: LEGOBATMAN 0x00ad3b60
extern nuvec_s nuvec_zero;

void NuMtxSetRotationX(numtx_s *m, i32 angle);
void NuMtxMulR(numtx_s *out, numtx_s *a, numtx_s *b);

// FUNCTION: LEGOBATMAN 0x00598130
i32 AddGameDebrisMtx(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, numtx_s *matrix) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1 && count > 0) {
    numtx_s orientation;
    NuMtxSetRotationX(&orientation, 0x4000);
    NuMtxMulR(&orientation, &orientation, matrix);
    AddVariableShotDebrisEffectMtx3(system->entries[type].effect, position,
                                    &nuvec_zero, count, &orientation,
                                    &numtx_identity);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005981c0
i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, nuvec_s *momentum) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1 && count > 0) {
    nuvec_s zero = {0.0f, 0.0f, 0.0f};
    if (momentum == 0)
      momentum = &zero;
    AddVariableShotDebrisEffectMtx3(system->entries[type].effect, position,
                                    momentum, count, 0, 0);
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x02a14dc8
void (*APIObjPlaySfxByIdFn)(i32, nuvec_s *);

// FUNCTION: LEGOBATMAN 0x00598230
void SetAPIObjPlaySfxByIdFn(void (*play_sfx)(i32, nuvec_s *)) {
  APIObjPlaySfxByIdFn = play_sfx;
}

// FUNCTION: LEGOBATMAN 0x00598d80
void APICharacterModelReset(APICHARACTERMODEL *model) {
  model->flags &= 0xfe;
  model->model_id = 0;
  model->field_0x3 = 0;
  model->hierarchy = 0;
  if (apicharsys->model_id_capacity != 0) {
    memset(model->model_data_a, 0,
           apicharsys->model_id_capacity * sizeof(void *));
    memset(model->model_data_b, 0,
           apicharsys->model_id_capacity * sizeof(void *));
    memset(model->model_data_c, 0,
           apicharsys->model_id_capacity * sizeof(void *));
  }
  memset(model->points_of_interest, 0, sizeof(model->points_of_interest));
}

struct Unk598e00Entry {
  char pad0[0x30];
  i32 value;
};
struct Unk598e00Sys {
  char pad0[0x24];
  char *names;
  char pad1[4];
  i32 count;
};
extern Unk598e00Sys *g_unk00a94740;
extern i32 g_unk00a94744;
extern i32 g_unk00a94748;
extern "C" int NuStrCmp(const char *a, const char *b);

// STUB: LEGOBATMAN 0x00598e00
static i32 FUN_00598e00(char *name, char *buf, i32 flag) {
  if (name[0] == 'c' && name[1] == 'h' && name[2] == 'a' && name[3] == 'r' &&
      name[4] == 's' && name[5] == '\\') {
    name += 6;
  }
  i32 len = 0;
  while (name[len] != 0) {
    buf[len] = name[len];
    len++;
  }
  buf[len] = 0;
  if (flag == 0) {
    len -= g_unk00a94744;
    buf[len] = 'a';
  } else {
    len -= g_unk00a94748;
    buf[len] = 'b';
  }
  buf[len + 1] = 0;
  Unk598e00Entry *e = (Unk598e00Entry *)g_unk00a94740->names;
  for (i32 i = 0; i < g_unk00a94740->count; i++, e++) {
    if (NuStrCmp(buf, (char *)e) == 0) {
      return e->value;
    }
  }
  return 0;
}

struct Unk598eb0Sys {
  char pad0[0x14];
  i32 capacity;
  char pad18[0x24 - 0x18];
  char *entries;
  i32 f28;
  i32 f2c;
  i32 f30;
};
void *FUN_007398c0(void *block, int tag);
#define SYS598EB0 ((Unk598eb0Sys *)g_unk00a94740)

// STUB: LEGOBATMAN 0x00598eb0
void *FUN_00598eb0(void *block, i32 flag, i32 tag, char *name) {
  char buf[0x40];
  if (FUN_00598e00(name, buf, 0) != 0)
    return 0;
  Unk598eb0Sys *s = SYS598EB0;
  if (s->f2c >= s->capacity) {
    s->f30 += 1;
    return 0;
  }
  char *e = s->entries + s->f2c * 0x34;
  NuStrCpy(e, buf);
  void *r = FUN_007398c0(block, tag);
  *(void **)(e + 0x30) = r;
  if (r != 0) {
    if (flag != 0)
      SYS598EB0->f28 += 1;
    SYS598EB0->f2c += 1;
    SYS598EB0->f30 += 1;
  }
  return *(void **)(e + 0x30);
}

void *FUN_00737880(char *name, i32 *block, i32 tag);
i32 NuFileExists(char *name);

// STUB: LEGOBATMAN 0x00598f60
static void *FUN_00598f60(char *name, i32 *block, i32 flag, i32 unused,
                          i32 which, i32 tag) {
  char buf[0x40];
  if (FUN_00598e00(name, buf, which) != 0)
    return 0;
  if (!NuFileExists(name))
    return 0;
  Unk598eb0Sys *s = SYS598EB0;
  if (s->f2c >= s->capacity) {
    s->f30 += 1;
    return 0;
  }
  char *e = s->entries + s->f2c * 0x34;
  NuStrCpy(e, buf);
  *block = (*block + 3) & ~3;
  void *r = FUN_00737880(name, block, tag);
  *(void **)(e + 0x30) = r;
  if (r != 0) {
    if (flag != 0)
      SYS598EB0->f28 += 1;
    SYS598EB0->f2c += 1;
    SYS598EB0->f30 += 1;
  }
  return *(void **)(e + 0x30);
}

// FUNCTION: LEGOBATMAN 0x00599090
void APIResetCharacterRemap(void) {
  for (i32 i = 0; i < apicharsys->character_count; ++i) {
    if ((apicharsys->char_data[i].model_flags & 2) == 0)
      apicharsys->playermodelids[i] = -1;
  }
}

struct Unk599260Idx {
  char pad0[8];
  i16 index;
};
void *FUN_00737650(u16 tag, char **pp);

struct Unk5990d0Entry {
  char *name;
  u32 flags;
  i16 idx;
};
struct Unk5990d0Tab {
  char pad0[8];
  void **a;
  void **b;
  void **c;
};
extern i32 DAT_00a9475c;
extern char DAT_00869030[];

// STUB: LEGOBATMAN 0x005990d0
void FUN_005990d0(void *unused, char *str, Unk5990d0Tab *tab, Unk5990d0Entry *e,
                  i32 flag, i32 a3, i32 a4) {
  char buf[0x50];
  if (DAT_00a9475c == 0)
    return;
  u32 f = e->flags;
  if (flag != 0) {
    if ((f & 1) == 0)
      return;
  } else if ((f & 1) != 0)
    return;
  if ((f & 0x400) != 0)
    return;
  if ((f & 0xc) == 0)
    return;
  if (tab->a[e->idx] != 0 || tab->b[e->idx] != 0 || tab->c[e->idx] != 0)
    return;
  if (f & 4) {
    NuStrCpy(buf, DAT_00869030);
    NuStrCat(buf, e->name);
    NuStrCat(buf, str);
    tab->b[e->idx] = FUN_00598f60(buf, (i32 *)a3, a4, 0, 0, 0);
  }
  if (e->flags & 8) {
    NuStrCpy(buf, DAT_00869030);
    NuStrCat(buf, e->name);
    NuStrCat(buf, str);
    tab->c[e->idx] = FUN_00598f60(buf, (i32 *)a3, a4, 0, 1, 0);
  }
  if (tab->b[e->idx] != 0 || tab->c[e->idx] != 0)
    tab->a[e->idx] = e;
}

// STUB: LEGOBATMAN 0x00599260
static void FUN_00599260(char *name, char *h, u16 tag, Unk599260Idx *idx,
                         i32 flag, char *sys) {
  char buf[0x40];
  char *hp = h;
  char *esi = h + 4;
  if ((*(u32 *)esi & 0xffffff00) != 0x414e4900)
    esi = h;
  if (*(u8 *)(esi + 0x12) == 0) {
    FUN_00737650(tag, &hp);
    *(u8 *)(esi + 0x12) = 1;
  }
  (*(char ***)(sys + 0xc))[idx->index] = esi;
  Unk598eb0Sys *s = SYS598EB0;
  if (s->f2c < s->capacity) {
    char *e = s->entries + s->f2c * 0x34;
    FUN_00598e00(name, buf, 0);
    *(void **)(e + 0x30) = (*(char ***)(sys + 0xc))[idx->index];
    NuStrCpy(e, buf);
    if (flag != 0)
      SYS598EB0->f28 += 1;
    SYS598EB0->f2c += 1;
    SYS598EB0->f30 += 1;
  } else {
    s->f30 += 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0059a050
APICHARACTERMODEL *APICharacterLoaded(i32 character_id) {
  if (character_id != -1) {
    i16 model_index = apicharsys->playermodelids[character_id];
    if (model_index != -1)
      return &apicharsys->models[model_index];
  }
  return 0;
}

void NuHGobjDestroy(void *hierarchy);

// FUNCTION: LEGOBATMAN 0x0059a080
void APIDumpCharacterModels(i32 mode) {
  for (i32 i = mode != 0 ? 0 : apicharsys->permanent_model_count;
       i < apicharsys->loaded_model_count; i++) {
    if (apicharsys->models[i].hierarchy != 0)
      NuHGobjDestroy(apicharsys->models[i].hierarchy);
  }
}

// FUNCTION: LEGOBATMAN 0x0059a0d0
i16 FindAnimIX(CHARACTERDATA *character, char *name) {
  if (character != 0) {
    CHARACTERANIM_s *animation = character->animations;
    while (animation != 0 && animation->name != 0) {
      if (NuStrICmp(name, animation->name) == 0)
        return animation->animation_id;
      ++animation;
    }
  }
  return -1;
}

struct NUHGOBJ {
  u8 pad000[0x190];
  i32 render_count; // 0x190
};

// FUNCTION: LEGOBATMAN 0x0059a270
i32 MakeLayerList_Index(CHARACTERMODEL_s *model, i16 *layers, u32 mask) {
  if (model == 0)
    return 0;
  i32 count = 0;
  u32 layer_bit = 1;
  for (i32 layer = 0; layer < 32 && model->hierarchy->render_count > layer;
       ++layer) {
    if ((mask & layer_bit) != 0) {
      *layers++ = (i16)layer;
      ++count;
    }
    layer_bit <<= 1;
  }
  return count;
}

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct CHARACTERANIM_CONFIG { // size 0x4c
  char *name;                         // 0x00
  u32 flags;                          // 0x04
  i16 action_id;                      // 0x08
  u8 load_group;                      // 0x0a
  u8 priority;                        // 0x0b
  u8 minimum_repetitions;             // 0x0c
  u8 maximum_repetitions;             // 0x0d
  u8 unknown_0e[2];                   // 0x0e
  f32 blend_in_time;                  // 0x10
  f32 blend_out_time;                 // 0x14
  f32 playback_rate;                  // 0x18
  f32 movement_speed;                 // 0x1c
  f32 movement_rate_cap;              // 0x20
  f32 action_speed;                   // 0x24

  union { // size 0x10

    struct {             // size 0x10
      f32 event_frame_1; // 0x28
      f32 event_frame_2; // 0x2c
      f32 event_frame_3; // 0x30
      f32 event_frame_4; // 0x34
    };

    f32 event_frames[4];
  }; // 0x28

  f32 stop_frame;         // 0x38
  NUVEC root_translation; // 0x3c
  u16 misc_flags;         // 0x48
  u8 locator;             // 0x4a
  u8 unknown_4b;          // 0x4b
} CHARACTERANIM_CONFIG;

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct CHARACTER_MODEL_LAYERS { // size 0x54
  i16 model_id;                         // 0x00
  u8 area : 1;                          // 0x02:0
  u8 state;                             // 0x03
  struct NUHGOBJ_EVAL *hierarchy;       // 0x04

  union { // size 0x4
    struct CHARACTER_ANIMATION_LOCATOR **animations;
    CHARACTERANIM_CONFIG **animation_configs;
  }; // 0x08

  union { // size 0x4
    void **action_animations;
    void **model_data_b;
  }; // 0x0c
  struct NUANIMDATA2 **model_data_c; // 0x10
  void *points_of_interest[16];      // 0x14
} CHARACTER_MODEL_LAYERS;

struct NUHGOBJ_EVAL;
void NuHGobjPOIMtx(NUHGOBJ_EVAL *object, u8 index, NUMTX *world_matrix,
                   NUMTX *joint_matrices, NUMTX *result);

struct PoiLayersAt59a2c0 {
  char pad0[4];
  NUHGOBJ_EVAL *eval;
  char pad8[0x14 - 8];
  void *poi[20];
};

// FUNCTION: LEGOBATMAN 0x0059a2c0
void FUN_0059a2c0(PoiLayersAt59a2c0 *layers, NUMTX *world, NUMTX *joints,
                  nuvec_s *vecs, NUMTX *mtxs) {
  NUMTX tmp;
  nuvec_s *vec;
  if (vecs != 0 || mtxs != 0) {
    i32 i;
    NUMTX *mtx = mtxs;
    vec = vecs;
    for (i = 0; i < 20; i++, vec++, mtx++) {
      if (layers->poi[i] != 0) {
        NuHGobjPOIMtx(layers->eval, (u8)i, world, joints, &tmp);
        if (vecs != 0) {
          *vec = *(nuvec_s *)&tmp.m30;
        }
        if (mtxs != 0) {
          *mtx = tmp;
        }
      }
    }
  }
}

struct DwaAnim;
extern i32 (*MakeLayerList)(CHARACTER_MODEL_LAYERS *, i16 *, u32);
void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices, DwaAnim *animation_a,
                            f32 frame_a, DwaAnim *animation_b, f32 frame_b,
                            f32 blend);
void **FUN_007133c0(i32 count, i16 *indices, DwaAnim *animation, f32 frame);
void FUN_00713060(NUHGOBJ_EVAL *, i32, void *, NUMTX *);
void FUN_00737d60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i);
struct ANI3_HEADER;
struct NUHGOBJ_JOINT_OVERRIDE;
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time,
                      i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices);

#define DWAC(i) ((DwaAnim *)model->model_data_c[i])
#define ANIB(i) ((ANI3_HEADER *)model->model_data_b[i])
#define MODOK(i, arr)                                                          \
  ((i) >= 0 && (i) < apicharsys->model_id_capacity && model->arr[i] != NULL)
// FUNCTION: LEGOBATMAN 0x0059a370
void EvalModelAnim(CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet,
                   NUMTX *world_matrix, NUMTX *joint_matrices,
                   void ***dwa_output, nuvec_s *locator_positions,
                   NUMTX *locator_matrices, u32 layer_mask) {
  i16 render_indices[32];
  i32 render_count = MakeLayerList(model, render_indices, layer_mask);
  if (render_count < 1) {
    return;
  }
  if (dwa_output != NULL) {
    if (packet->blending != 0 &&
        MODOK(packet->blend_animation_a, model_data_c) &&
        MODOK(packet->blend_animation_b, model_data_c)) {
      f32 fraction = packet->blend_elapsed / packet->blend_duration;
      *dwa_output = NuHGobjEvalDwaBlend2(
          render_count, render_indices, DWAC(packet->blend_animation_a),
          packet->blend_source_time, DWAC(packet->blend_animation_b),
          packet->blend_target_time, fraction);
    } else if (packet->blending != 0 &&
               MODOK(packet->blend_animation_b, model_data_c)) {
      *dwa_output = FUN_007133c0(render_count, render_indices,
                                 DWAC(packet->blend_animation_b),
                                 packet->blend_target_time);
    } else if (packet->blending != 0 &&
               MODOK(packet->blend_animation_a, model_data_c)) {
      *dwa_output = FUN_007133c0(render_count, render_indices,
                                 DWAC(packet->blend_animation_a),
                                 packet->blend_source_time);
    } else if (packet->blending == 0 &&
               MODOK(packet->animation_index, model_data_c)) {
      *dwa_output =
          FUN_007133c0(render_count, render_indices,
                       DWAC(packet->animation_index), packet->current_time);
    } else {
      *dwa_output = NULL;
    }
  }
  if (packet->blending != 0 && MODOK(packet->blend_animation_a, model_data_b) &&
      MODOK(packet->blend_animation_b, model_data_b)) {
    f32 fraction = packet->blend_elapsed / packet->blend_duration;
    FUN_00737d60(
        (i32)model->hierarchy, (u32 *)ANIB(packet->blend_animation_a),
        packet->blend_source_time, (i32)ANIB(packet->blend_animation_b),
        packet->blend_target_time, fraction, 0, 0, (i32)joint_matrices);
  } else if (packet->blending != 0 &&
             MODOK(packet->blend_animation_b, model_data_b)) {
    NuHGobjEvalAnim2(model->hierarchy, ANIB(packet->blend_animation_b),
                     packet->blend_target_time, 0, NULL, joint_matrices);
  } else if (packet->blending != 0 &&
             MODOK(packet->blend_animation_a, model_data_b)) {
    NuHGobjEvalAnim2(model->hierarchy, ANIB(packet->blend_animation_a),
                     packet->blend_source_time, 0, NULL, joint_matrices);
  } else if (packet->blending == 0 &&
             MODOK(packet->animation_index, model_data_b)) {
    NuHGobjEvalAnim2(model->hierarchy, ANIB(packet->animation_index),
                     packet->current_time, 0, NULL, joint_matrices);
  } else {
    FUN_00713060(model->hierarchy, 0, NULL, joint_matrices);
  }
  FUN_0059a2c0((PoiLayersAt59a2c0 *)model, world_matrix, joint_matrices,
               locator_positions, locator_matrices);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/apiobject.c
// FUNCTION: LEGOBATMAN 0x0059a6d0
f32 BlendTimeBetweenAnims(CHARACTER_MODEL_LAYERS *model, i32 source_animation,
                          i32 target_animation) {
  f32 time;
  if (model->animation_configs[source_animation] == NULL) {
    return 0.0f;
  }
  if (model->animation_configs[target_animation] == NULL) {
    return 0.0f;
  }
  time = model->animation_configs[target_animation]->blend_in_time;
  if (model->animation_configs[source_animation]->blend_out_time < time) {
    time = model->animation_configs[source_animation]->blend_out_time;
  }
  return time;
}

// FUNCTION: LEGOBATMAN 0x0059a730
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation) {
  if (packet == 0)
    return;
  packet->requested_animation = animation;
  packet->previous_animation = packet->requested_animation;
  packet->animation_index = packet->previous_animation;
  packet->previous_time = 1.0f;
  packet->blend_target_time = packet->previous_time;
  packet->current_time = packet->blend_target_time;
  packet->blending = 0;
  packet->flags = 4;
  packet->overlay_animation = -1;
  packet->current_reversed = 0;
  packet->blend_source_reversed = 0;
  packet->blend_target_reversed = 0;
}

struct MINIANIMPACKET_s {
  f32 current_time;           // 0x00
  f32 previous_time;          // 0x04
  f32 blend_elapsed;          // 0x08
  f32 blend_duration;         // 0x0c
  f32 blend_source_time;      // 0x10
  f32 blend_target_time;      // 0x14
  u8 flags;                   // 0x18
  u8 blending;                // 0x19
  i16 blend_animation_a;      // 0x1a
  i16 blend_animation_b;      // 0x1c
  i16 current_animation_id;   // 0x1e
  i16 previous_animation_id;  // 0x20
  i16 requested_animation_id; // 0x22
};

// FUNCTION: LEGOBATMAN 0x0059a770
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation) {
  if (packet != 0) {
    packet->requested_animation_id = animation;
    packet->previous_animation_id = packet->requested_animation_id;
    packet->current_animation_id = packet->previous_animation_id;
    packet->previous_time = 1.0f;
    packet->blend_target_time = packet->previous_time;
    packet->current_time = packet->blend_target_time;
    packet->blending = 0;
    packet->flags = 4;
  }
}

f32 NuRandFloat(void);

// FUNCTION: LEGOBATMAN 0x0059a7a0
void SetMiniAnimTimeRandom(CHARACTERMODEL_s *model, MINIANIMPACKET_s *packet) {
  if (model == 0 || packet == 0)
    return;
  if (model->model_data_b[packet->requested_animation_id] != 0)
    packet->current_time =
        NuRandFloat() *
            (NuAnimEndFrame(
                 model->model_data_b[packet->requested_animation_id]) -
             1.0f) +
        1.0f;
}

// FUNCTION: LEGOBATMAN 0x0059a7f0
void SetAnimTimeRandom(CHARACTERMODEL_s *model, ANIMPACKET_s *packet) {
  if (model == 0 || packet == 0)
    return;
  if (model->model_data_b[packet->requested_animation] != 0)
    packet->current_time =
        NuRandFloat() *
            (NuAnimEndFrame(model->model_data_b[packet->requested_animation]) -
             1.0f) +
        1.0f;
}

// FUNCTION: LEGOBATMAN 0x0059a840
f32 GetAnimTimeRandom(CHARACTERMODEL_s *model, i32 animation) {
  if (model == 0 || model->model_data_b[animation] == 0)
    return 0.0f;
  return NuRandFloat() *
             (NuAnimEndFrame(model->model_data_b[animation]) - 1.0f) +
         1.0f;
}

// FUNCTION: LEGOBATMAN 0x0059b220
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini_packet,
                           ANIMPACKET_s *packet) {
  packet->current_time = mini_packet->current_time;
  packet->previous_time = mini_packet->previous_time;
  packet->blend_elapsed = mini_packet->blend_elapsed;
  packet->blend_duration = mini_packet->blend_duration;
  packet->blend_source_time = mini_packet->blend_source_time;
  packet->blend_target_time = mini_packet->blend_target_time;
  packet->flags = mini_packet->flags;
  packet->blending = mini_packet->blending;
  packet->blend_animation_a = mini_packet->blend_animation_a;
  packet->blend_animation_b = mini_packet->blend_animation_b;
  packet->animation_index = mini_packet->current_animation_id;
  packet->previous_animation = mini_packet->previous_animation_id;
  packet->requested_animation = mini_packet->requested_animation_id;
  packet->blend_source_reversed = 0;
  packet->blend_target_reversed = 0;
  packet->current_reversed = 0;
  packet->overlay_animation = -1;
}

// FUNCTION: LEGOBATMAN 0x0059b2a0
void AnimPacket_FullToMini(ANIMPACKET_s *packet,
                           MINIANIMPACKET_s *mini_packet) {
  mini_packet->current_time = packet->current_time;
  mini_packet->previous_time = packet->previous_time;
  mini_packet->blend_elapsed = packet->blend_elapsed;
  mini_packet->blend_duration = packet->blend_duration;
  mini_packet->blend_source_time = packet->blend_source_time;
  mini_packet->blend_target_time = packet->blend_target_time;
  mini_packet->flags = packet->flags;
  mini_packet->blending = packet->blending;
  mini_packet->blend_animation_a = packet->blend_animation_a;
  mini_packet->blend_animation_b = packet->blend_animation_b;
  mini_packet->current_animation_id = packet->animation_index;
  mini_packet->previous_animation_id = packet->previous_animation;
  mini_packet->requested_animation_id = packet->requested_animation;
}

void UpdateAnimPacket(CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                      f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 extra);

// FUNCTION: LEGOBATMAN 0x0059b310
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step) {
  ANIMPACKET_s packet;
  AnimPacket_MiniToFull(mini_packet, &packet);
  UpdateAnimPacket(model, &packet, frame_step, movement_speed, blend_step,
                   0.0f);
  AnimPacket_FullToMini(&packet, mini_packet);
}

// FUNCTION: LEGOBATMAN 0x0059b370
i32 AnimBlendingFromTo(CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                       i32 source_animation, i32 target_animation) {
  if (packet->blending != 0 && source_animation != -1 &&
      packet->blend_animation_a == source_animation && target_animation != -1 &&
      packet->blend_animation_b == target_animation) {
    if (model != 0) {
      if (source_animation == -1 || model->model_data_b[source_animation] == 0)
        return 0;
      if (target_animation == -1 || model->model_data_b[target_animation] == 0)
        return 0;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059b3c0
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source) {
  if (animation == -1)
    return 0;
  if (packet->blending != 0) {
    if (target != 0 && packet->blend_animation_b == animation)
      return &packet->blend_target_time;
    if (source != 0 && packet->blend_animation_a == animation)
      return &packet->blend_source_time;
  } else {
    if (packet->animation_index == animation)
      return &packet->current_time;
  }
  return 0;
}

// from saga legoapi/items/base/apiobject.cpp
// FUNCTION: LEGOBATMAN 0x0059b480
i32 CurrentAnim(ANIMPACKET_s *packet) {
  if (packet->blending != 0)
    return packet->blend_animation_b;
  return packet->animation_index;
}

// FUNCTION: LEGOBATMAN 0x0059b4a0
i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z) {
  if (animation != -1 && model->model_data_b[animation] != 0) {
    CHARACTERANIM_s *info = (CHARACTERANIM_s *)model->model_data_a[animation];
    if (info->speed_x != 0.0f || info->action_speed != 0.0f) {
      if (x != 0)
        *x = info->speed_x;
      if (z != 0)
        *z = info->action_speed;
      return 1;
    }
  }
  if (x != 0)
    *x = 0.0f;
  if (z != 0)
    *z = 0.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059b540
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation) {
  if (animation != -1 && model->model_data_b[animation] != 0)
    return ((CHARACTERANIM_s *)model->model_data_a[animation])->action_speed;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0059b570
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame) {
  if (animation == -1 || model->model_data_b[animation] == 0 || frame < 0 ||
      frame > 3)
    return 0.0f;
  CHARACTERANIM_s *info = (CHARACTERANIM_s *)model->model_data_a[animation];
  return info->event_frames[frame];
}

// FUNCTION: LEGOBATMAN 0x0059b5b0
f32 AnimStopFrame(CHARACTERMODEL_s *model, i32 animation) {
  if (animation != -1 && model->model_data_b[animation] != 0)
    return ((CHARACTERANIM_s *)model->model_data_a[animation])->stop_frame;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0059b5e0
void AnimListFrameArray(CHARACTERMODEL_s *model, i32 animation, f32 *frames) {
  if (animation != -1 && model->model_data_b[animation] != 0) {
    CHARACTERANIM_s *info = (CHARACTERANIM_s *)model->model_data_a[animation];
    frames[0] = info->event_frames[0];
    frames[1] = info->event_frames[1];
    frames[2] = info->event_frames[2];
    frames[3] = info->event_frames[3];
  }
}

struct APICHARACTERMODELLIST_s {
  i16 model_id; // 0x00
  i16 pad02;
};

struct Unk59b640Info {
  u8 pad0[0x31];
  u8 f31;
  u16 f32;
  u16 f34;
  u16 f36;
};

// FUNCTION: LEGOBATMAN 0x0059b640
i32 Unk59b640(Unk59b640Info *info, i32 a, i32 b) {
  if (a != -1) {
    i16 *ids = apicharsys->playermodelids;
    i32 ia = ids[a];
    if (ia != -1) {
      APICHARACTERMODEL *models = apicharsys->models;
      APICHARACTERMODEL *ma = &models[ia];
      if (b != -1) {
        i32 ib = ids[b];
        if (ib != -1) {
          APICHARACTERMODEL *mb = &models[ib];
          if (info->f31 != 0) {
            u16 x = info->f32;
            if ((i16)x != -1) {
              u16 y = info->f34;
              if ((i16)y != -1) {
                if (ma->model_data_b[(i16)x] != 0 &&
                    ma->model_data_b[(i16)y] != 0 &&
                    mb->model_data_b[(i16)x] != 0 &&
                    mb->model_data_b[(i16)y] != 0)
                  return 1;
              }
            }
          } else {
            u16 z = info->f36;
            if ((i16)z != -1) {
              if (ma->model_data_b[(i16)z] != 0 &&
                  mb->model_data_b[(i16)z] != 0)
                return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}

struct TransMtlView {
  char pad0[0x40];
  u32 f0 : 4;
  u32 f4 : 4;
  u32 u_addr : 2;
  u32 v_addr : 2;
  u32 f12 : 2;
  u32 z_mode : 2;
  u32 f16 : 7;
  u32 alpha_ref : 8;
  u32 f31 : 1;
  char pad44[0x54 - 0x44];
  f32 r, g, b;
  char pad60[0x70 - 0x60];
  f32 opacity;
  char pad74[2];
  u16 sort_priority;
};
extern TransMtlView *g_unk02a14dc0;
extern TransMtlView *g_unk02a14dc4;
TransMtlView *NuMtlCreate3D(i32 count);
void NuMtlUpdate(TransMtlView *mtl);

// FUNCTION: LEGOBATMAN 0x0059b710
void APITransparentInit(void) {
  g_unk02a14dc0 = NuMtlCreate3D(1);
  g_unk02a14dc0->u_addr = 1;
  g_unk02a14dc0->v_addr = 1;
  g_unk02a14dc0->r = 0.0f;
  g_unk02a14dc0->g = 0.0f;
  g_unk02a14dc0->b = 0.0f;
  g_unk02a14dc0->opacity = 1.0f;
  g_unk02a14dc0->f0 = 2;
  g_unk02a14dc0->z_mode = 0;
  g_unk02a14dc0->alpha_ref = 0;
  g_unk02a14dc0->sort_priority = 0;
  NuMtlUpdate(g_unk02a14dc0);

  g_unk02a14dc4 = NuMtlCreate3D(1);
  g_unk02a14dc4->u_addr = 1;
  g_unk02a14dc4->v_addr = 1;
  g_unk02a14dc4->r = 0.0f;
  g_unk02a14dc4->g = 0.0f;
  g_unk02a14dc4->b = 0.0f;
  g_unk02a14dc4->opacity = 1.0f;
  g_unk02a14dc4->f0 = 2;
  g_unk02a14dc4->z_mode = 1;
  g_unk02a14dc4->alpha_ref = 0;
  g_unk02a14dc4->sort_priority = 0;
  NuMtlUpdate(g_unk02a14dc4);
}

extern int g_unk00a94774;
extern void *nurndr_forced_mtl;
void NuSpecialMtlMap(int count, void **materials);
void NuSpecialConstAlpha(int enabled, float alpha);
void FUN_0073ab20(void *obj, int a2, int count, short *idx, int a5, int a6,
                  int a7);

// STUB: LEGOBATMAN 0x0059b860
void FUN_0059b860(char *obj, int a2, int count, short *idx, int a5, int a6,
                  int a7) {
  int first = 0;
  int second = 0;
  if (g_unk00a94774 != 1 && g_unk02a14dc0 != 0) {
    if (count > 1) {
      int i = 0;
      int last = count - 1;
      for (; i < count && i < count; i++) {
        if (idx[i] == 6) {
          first = last;
          idx[i] = idx[count - 1];
          count--;
          last--;
        }
        if (idx[i] == 0) {
          second = last;
          idx[i] = idx[count - 1];
          count--;
          last--;
        }
      }
    }
    nurndr_forced_mtl = g_unk02a14dc0;
    NuSpecialMtlMap(2, (void **)&g_unk02a14dc0);
    int saved = (unsigned char)obj[0x1a0];
    obj[0x1a0] = 1;
    NuSpecialConstAlpha(1, 0.0f);
    FUN_0073ab20(obj, a2, count, idx, a5, a6, a7);
    NuSpecialConstAlpha(0, 0.0f);
    NuSpecialMtlMap(0, 0);
    nurndr_forced_mtl = 0;
    obj[0x1a0] = saved;
    if (first != 0) {
      idx[first] = 6;
    }
    if (second != 0) {
      idx[second] = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0059c3d0
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index) {
  if (list != 0) {
    i32 i = 0;
    for (; list->model_id != -1; list++, i++) {
      if (list->model_id == id) {
        if (out_index != 0)
          *out_index = i;
        return 1;
      }
    }
  }
  if (out_index != 0)
    *out_index = -1;
  return 0;
}

struct ACTIONINFO_s {
  char *name; // 0x00
  u32 flags;  // 0x04
};

struct EXTRAACTIONDATA_s {
  char *name; // 0x00
  i32 action; // 0x04
};

// GLOBAL: LEGOBATMAN 0x00a94780
ACTIONINFO_s *APIActionInfo;

// GLOBAL: LEGOBATMAN 0x00a94784
EXTRAACTIONDATA_s *APIExtraActionData;

// FUNCTION: LEGOBATMAN 0x0059c430
void SetActionInfo(ACTIONINFO_s *action_info,
                   EXTRAACTIONDATA_s *extra_action_data) {
  APIActionInfo = action_info;
  APIExtraActionData = extra_action_data;
}

// FUNCTION: LEGOBATMAN 0x0059c450
u32 ActionInfoFlags(i32 action) {
  if (APIActionInfo != 0 && action >= 0 &&
      action < apicharsys->model_id_capacity)
    return APIActionInfo[action].flags;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059c480
const char *ActionInfoName(i32 action) {
  if (APIActionInfo != 0 && action >= 0 &&
      action < apicharsys->model_id_capacity)
    return APIActionInfo[action].name;
  return "?";
}

// STUB: LEGOBATMAN 0x0059c4b0
// close: orig tests extra->name with cmp [esi],0 and reloads it for the
// NuStrICmp call (check-then-reload); ours carries it in eax.
i32 ActionFromName(const char *name) {
  if (apicharsys == 0)
    return -1;

  if (APIActionInfo != 0) {
    for (i32 action = 0; action < apicharsys->model_id_capacity; ++action) {
      if (NuStrICmp(APIActionInfo[action].name, name) == 0)
        return action;
    }
  }

  if (APIExtraActionData != 0) {
    EXTRAACTIONDATA_s *extra = APIExtraActionData;
    while (extra->name != 0) {
      if (NuStrICmp(extra->name, name) == 0)
        return extra->action;
      extra++;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0059c530
u32 ParseAnimStance(char *name, i32 alternate) {
  if (NuStrICmp(name, "left") == 0)
    return alternate != 0 ? 0x8000 : 0x40000;
  if (NuStrICmp(name, "right") == 0)
    return alternate != 0 ? 0x10000 : 0x80000;
  return alternate != 0 ? 0x4000 : 0x20000;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_apiobject_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}

struct NUFPAR {
  char pad0[0x910];
  char *word_buffer_ptr;
};
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void NuStrLwr(char *dst, const char *src);
void NuMemCpy(void *dst, const void *src, u32 n);
void FUN_00595e80(char *file);

// FUNCTION: LEGOBATMAN 0x0059c5a0
CHARACTERDATA *ConfigureCharacterList(char *file, VARIPTR *buffer_start,
                                      VARIPTR *buffer_end, i32 maximum,
                                      i32 *count_out, i32 game_stride,
                                      void **game_data_out) {
  NUFPAR *parser;
  CHARACTERDATA *first;
  CHARACTERDATA *current;
  i16 directory_offsets[500];
  i16 filename_offsets[500];
  char strings[10000];
  i32 count;
  i32 offset;
  i32 inside;
  i32 index;
  i32 length;
  parser = NuFParCreate(file);
  if (parser == NULL) {
    FUN_00595e80(file);
  }
  if (maximum > 500) {
    maximum = 500;
  }
  buffer_start->addr = (buffer_start->addr + 3u) & ~3u;
  first = (CHARACTERDATA *)buffer_start->void_ptr;
  current = first;
  count = 0;
  memset(strings, 0, sizeof(strings));
  strings[0] = 0;
  offset = 0;
  inside = 0;
  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (*parser->word_buffer_ptr == 0) {
      continue;
    }
    if (inside != 0) {
      if (NuStrICmp(parser->word_buffer_ptr, "char_end") == 0) {
        inside = 0;
        if (directory_offsets[count] != -1 && filename_offsets[count] != -1) {
          ++count;
          ++current;
        }
      } else if (NuStrICmp(parser->word_buffer_ptr, "dir") == 0) {
        if (NuFParGetWord(parser) != 0) {
          length = NuStrLen(parser->word_buffer_ptr);
          if (offset + length + 1 < 10000) {
            NuStrLwr(strings + offset, parser->word_buffer_ptr);
            directory_offsets[count] = (i16)offset;
            offset += length + 1;
          }
        }
      } else if (NuStrICmp(parser->word_buffer_ptr, "file") == 0) {
        if (NuFParGetWord(parser) != 0) {
          length = NuStrLen(parser->word_buffer_ptr);
          if (offset + length + 1 < 10000) {
            NuStrLwr(strings + offset, parser->word_buffer_ptr);
            filename_offsets[count] = (i16)offset;
            offset += length + 1;
          }
        }
      }
    } else if (NuStrICmp(parser->word_buffer_ptr, "char_start") == 0 &&
               count < maximum) {
      inside = 1;
      directory_offsets[count] = filename_offsets[count] = -1;
      current->name_id = -1;
      current->model_flags = 0;
      current->dir = NULL;
      current->name = NULL;
      current->animations = NULL;
      current->animation_count = 0;
      current->move_fn = NULL;
      current->animate_fn = NULL;
      current->post_animate_fn = NULL;
      current->game_character = NULL;
      current->effects = NULL;
      current->scaled_radius = 1.0f;
      current->collision_radius = 0.5f;
      current->bottom = -0.5f;
      current->top = 0.5f;
      current->model_scale = 1.0f;
      current->icon_model = -1;
      current->ai_path_capabilities = 0;
      current->extra_flags = 0;
    }
  }
  NuFParDestroy(parser);
  if (count > 0) {
    buffer_start->void_ptr = current;
    NuMemCpy(buffer_start->void_ptr, strings, (u32)offset);
    for (index = 0; index < count; ++index) {
      first[index].dir =
          (char *)buffer_start->void_ptr + directory_offsets[index];
      first[index].name =
          (char *)buffer_start->void_ptr + filename_offsets[index];
    }
    buffer_start->addr = (buffer_start->addr + offset + 3u) & ~3u;
    if (game_stride > 0) {
      if (game_data_out != NULL) {
        *game_data_out = buffer_start->void_ptr;
      }
      for (index = 0; index < count; ++index) {
        first[index].game_character = buffer_start->void_ptr;
        buffer_start->addr += game_stride;
      }
    }
    buffer_start->addr = (buffer_start->addr + 3u) & ~3u;
    if (count_out != NULL) {
      *count_out = count;
    }
    return first;
  }
  FUN_00595e80(file);
  return NULL;
}
