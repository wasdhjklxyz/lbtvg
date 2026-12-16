// gameapi/supercounter_unk.cpp: SuperCounter config helpers (Mac
// SuperCounterConfig_*); file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "gameapi_types.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00652240
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct SUPERCOUNTER {
  u8 data[0x518];
  u8 field_518; // 0x518
  u8 field_519; // 0x519
  u8 field_51a; // 0x51a
  u8 pad51b;
} SUPERCOUNTER;

// FUNCTION: LEGOBATMAN 0x00652260
void SuperCounterConfig_Reset(SUPERCOUNTER *counter) {
  memset(counter, 0, sizeof(SUPERCOUNTER));
  counter->field_518 = 0xff;
  counter->field_519 = 0xff;
  counter->field_51a = 0xff;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_supercounter_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

struct WORLDINFO_s;
struct SC_PICKUP {
  u8 pad0[0x14];
  char name[0x18];
  i16 level_index;
  u8 pad1a[0x34 - 0x2e];
};
struct SC_COUNTER {
  u8 pad0[0x514];
  u16 pickup_count;
};
struct SC_WORLD {
  u8 pad0[0x124];
  i32 area_index;
};
struct SC_MINI {
  char name[8];
  i16 level;
  i16 pad;
};
struct SC_LEVELSAVE {
  char minikit_names[10][8];
  u8 minikit_count;
  u8 pad51[3];
};
extern SC_MINI g_unk00ad10e0[];
extern SC_LEVELSAVE *g_unk00aca8fc;
int NuStrICmp(const char *a, const char *b);
struct SC_AREA {
  u8 pad0[0x87];
  u8 super_counter_count;
  SC_COUNTER *super_counters;
};
struct SC_WORLD2 {
  u8 pad0[0x120];
  i32 level_idx;
  u8 pad124[0xc];
  SC_AREA *area;
};

struct SCElem51c {
  char pad0[0x516];
  u16 f516;
  char pad518[0x51c - 0x518];
};
struct SCArea {
  char pad0[0x87];
  u8 count;
  SCElem51c *elems;
  char pad8c[0xbc - 0x8c];
};
extern SCArea *ADataList;

// FUNCTION: LEGOBATMAN 0x00652620
void SC_ClearAreaElems(i32 area) {
  i32 i;
  if (area != -1 && ADataList[area].elems != 0) {
    for (i = 0; i < ADataList[area].count; i++) {
      ADataList[area].elems[i].f516 = 0;
    }
  }
}

struct Unk652680Gizmo;
Unk652680Gizmo *GizmoFindByName(void *gizmo_sys, i32 type_id, char *name);
int NuSpecialFind(void *scene, void *out, char *name, int flag);

// STUB: LEGOBATMAN 0x00652680
void SuperCounter_InitItems_00652680(u8 *w) {
  u8 *lvl = *(u8 **)(w + 0x130);
  if (lvl == 0) {
    return;
  }
  u8 *arr = *(u8 **)(lvl + 0x88);
  if (arr == 0) {
    return;
  }
  i32 off = 0;
  for (i32 i = 0; i < lvl[0x87]; i++) {
    u8 *it = arr + off;
    i32 j = 0;
    if (*(u16 *)(it + 0x514) != 0) {
      do {
        *(Unk652680Gizmo **)it =
            GizmoFindByName(*(void **)(w + 0x2b0c), -1, (char *)(it + 0x14));
        *(void **)(it + 4) = 0;
        i32 *v = (i32 *)(it + 8);
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        char *name = (char *)(it + 0x1c);
        if (*name) {
          if (it[0x30] == 0) {
            *(void **)(it + 4) =
                GizmoFindByName(*(void **)(w + 0x2b0c), -1, name);
          } else {
            NuSpecialFind(*(void **)(w + 0x140), v, name, 1);
          }
        }
        j++;
        it += 0x34;
      } while (j <
               *(u16 *)(*(u8 **)(*(u8 **)(w + 0x130) + 0x88) + off + 0x514));
    }
    lvl = *(u8 **)(w + 0x130);
    off += 0x51c;
    arr = *(u8 **)(lvl + 0x88);
  }
}

struct SCVec3 {
  f32 x, y, z;
};
struct SCPickupView {
  u8 pad0[4];
  void *position_gizmo;
  u8 position_special[1];
};
struct SCGizmoPickup {
  u8 pad0[8];
  SCVec3 position;
  u8 pad14[4];
  u16 flags;
};
struct SCCounterView {
  u8 pad0[0x514];
  u16 pickup_count;
  u16 collected_count;
  u8 red, green, blue;
};
struct SCCamView {
  u8 pad0[0x11c];
  SCVec3 position;
};
struct SCWorldView {
  u8 pad0[0x2b0c];
  void *gizmo_sys;
};
extern SCCamView *GameCam;
extern SCWorldView *WORLD;
int Players_AveragePos(SCVec3 *position, void *socket_position);
SCCounterView *SuperCounters_FindPickup(SCWorldView *world, void *gizmo,
                                        SCVec3 *position,
                                        SCPickupView **pickup);
void *GizmoGetPos(void *gizmo_sys, void *gizmo);
int NuSpecialExistsFn(void *sp);
SCVec3 *NuSpecialGetDrawPos(void *sp);
void AddGameMsgCount(SCVec3 *position, i32 count, i32 total, u8 red, u8 green,
                     u8 blue, f32 scale);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

extern const f32 g_unk00851344;
f32 NuVecDistSqr(void *a, void *b, void *d);
struct SCFPickup {
  void *gizmo;
  void *position_gizmo;
  u8 pad8[0x24];
  i16 level_idx_dummy;
};
struct SCFElem {
  u8 pad0[0x2c];
  i16 level;
  u8 pad2e[6];
};
struct SCFCounter {
  SCFElem e[1];
};
struct SCFArea {
  u8 pad0[0x87];
  u8 count;
  u8 *counters;
};
struct SCFWorld {
  u8 pad0[0x120];
  i32 level;
  u8 pad124[0xc];
  SCFArea *area;
};

// FUNCTION: LEGOBATMAN 0x00652780
u8 *SuperCounters_FindNearestPickup(u8 *world, void *gizmo, void *position,
                                    u8 **out) {
  SCFArea *area = *(SCFArea **)(world + 0x130);
  u8 *counter;
  if (area == 0 || (counter = area->counters) == 0) {
    if (out) {
      *out = 0;
    }
    return 0;
  }
  f32 best = g_unk00851344;
  u8 *best_counter = 0;
  u8 *best_pickup = 0;
  for (i32 i = 0; i < (i32)(*(SCFArea **)(world + 0x130))->count; i++) {
    u8 *p = counter;
    for (i32 j = 0; j < *(u16 *)(counter + 0x514); j++) {
      if (*(i16 *)(p + 0x2c) == *(i32 *)(world + 0x120) &&
          *(void **)p == gizmo) {
        void *target = *(void **)(p + 4);
        if (target == 0) {
          if (out) {
            *out = p;
          }
          return counter;
        }
        void *pos = GizmoGetPos(*(void **)(world + 0x2b0c), target);
        if (pos) {
          f32 d = NuVecDistSqr(position, pos, 0);
          if (d < best) {
            best = d;
            best_counter = counter;
            best_pickup = p;
          }
        }
      }
      p += 0x34;
    }
    counter += 0x51c;
  }
  if (out) {
    *out = best_pickup;
  }
  return best_counter;
}

// FUNCTION: LEGOBATMAN 0x006528c0
extern "C" void SuperCounter_ActivateGizmoPickup(void *gizmo,
                                                 SCGizmoPickup *gizmo_pickup) {
  SCVec3 position;
  if (Players_AveragePos(&position, NULL) == 0) {
    position = GameCam->position;
  }
  SCPickupView *pickup;
  SCCounterView *counter =
      SuperCounters_FindPickup(WORLD, gizmo, &position, &pickup);
  if (counter != NULL) {
    gizmo_pickup->flags &= (u16)~6;
    if (counter->collected_count < counter->pickup_count) {
      ++counter->collected_count;
      if (counter->collected_count == counter->pickup_count) {
        gizmo_pickup->flags |= 6;
      }
      SCVec3 *message_position;
      void *special;
      if (pickup->position_gizmo != NULL) {
        message_position =
            (SCVec3 *)GizmoGetPos(WORLD->gizmo_sys, pickup->position_gizmo);
      } else if (special = &pickup->position_special,
                 NuSpecialExistsFn(special) != 0) {
        message_position = NuSpecialGetDrawPos(special);
      } else {
        message_position = &gizmo_pickup->position;
      }
      AddGameMsgCount(message_position, counter->collected_count,
                      counter->pickup_count, counter->red, counter->green,
                      counter->blue, 0.75f);
      GameAudio_PlaySfx(0x76, NULL, 0, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006529f0
SC_COUNTER *SuperCounter_FindFromNameAndLevel(char *name, SC_WORLD2 *world,
                                              SC_PICKUP **pickup_out) {
  if (world->area != NULL && world->area->super_counters != NULL) {
    SC_COUNTER *counter = world->area->super_counters;
    for (i32 counter_index = 0;
         counter_index < world->area->super_counter_count;
         ++counter_index, counter = (SC_COUNTER *)((u8 *)counter + 0x51c)) {
      SC_PICKUP *pickup = (SC_PICKUP *)counter;
      for (i32 pickup_index = 0; pickup_index < counter->pickup_count;
           ++pickup_index, ++pickup) {
        if (pickup->level_index == world->level_idx &&
            NuStrICmp(pickup->name, name) == 0) {
          if (pickup_out != NULL) {
            *pickup_out = pickup;
          }
          return counter;
        }
      }
    }
  }

  if (pickup_out != NULL) {
    *pickup_out = NULL;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00652ab0
i32 SuperCounter_AnyCollected(SUPERCOUNTER *counter_, WORLDINFO_s *world_) {
  SC_COUNTER *counter = (SC_COUNTER *)counter_;
  SC_WORLD *world = (SC_WORLD *)world_;
  SC_PICKUP *pickup = (SC_PICKUP *)counter;
  i32 index;
  i32 saved;
  SC_LEVELSAVE *save;
  for (index = 0; index < counter->pickup_count; ++index, ++pickup) {
    if (world->area_index != -1) {
      for (saved = 0; saved < g_unk00aca428; ++saved) {
        if (g_unk00ad10e0[saved].level == pickup->level_index &&
            NuStrICmp(g_unk00ad10e0[saved].name, pickup->name) == 0) {
          return 1;
        }
      }
    }
    if (g_unk00aca8fc != NULL) {
      save = &g_unk00aca8fc[pickup->level_index];
      for (saved = 0; saved < save->minikit_count; ++saved) {
        if (NuStrICmp(save->minikit_names[saved], pickup->name) == 0) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct Item00652b90 {
  char pad0[0x51b];
  u8 flags;
  char pad1[0x51c - 0x51c];
};

struct Counter00652b90 {
  char pad0[0x87];
  u8 count;
  Item00652b90 *items;
};

struct Owner00652b90 {
  char pad0[0x130];
  Counter00652b90 *counter;
};

// FUNCTION: LEGOBATMAN 0x00652b90
void Counter_ClearFlag_00652b90(Owner00652b90 *o) {
  int i;
  if (o->counter && o->counter->items) {
    for (i = 0; i < o->counter->count; i++) {
      o->counter->items[i].flags &= 0xfd;
    }
  }
}

struct Unk00653000Entry {
  char pad0[0x31];
  signed char id;
  char pad32[0x34 - 0x32];
};

struct Unk00653000Obj {
  char pad0[0x514 - 0];
  u16 count;
};

// FUNCTION: LEGOBATMAN 0x00652bf0
void FUN_00652bf0(char *obj, u16 *mask, i32 n) {
  if (obj != NULL && mask != NULL && n >= 1 && n > 0) {
    u16 *p = (u16 *)(obj + 0x516);
    i32 r = n;
    do {
      if (mask[2] & 1) {
        p[0] = p[-1];
      } else {
        p[0] = 0;
        for (u32 k = 0; (i32)k < 25; k += 5) {
          if (mask[k >> 4] & (1 << (k & 15)))
            p[0]++;
          if (mask[(k + 1) >> 4] & (1 << ((k + 1) & 15)))
            p[0]++;
          if (mask[(k + 2) >> 4] & (1 << ((k + 2) & 15)))
            p[0]++;
          if (mask[(k + 3) >> 4] & (1 << ((k + 3) & 15)))
            p[0]++;
          if (mask[(k + 4) >> 4] & (1 << ((k + 4) & 15)))
            p[0]++;
        }
        if (p[0] > p[-1])
          p[0] = p[-1];
      }
      p = (u16 *)((char *)p + 0x51c);
      mask += 3;
    } while (--r != 0);
  }
}

extern i32 HIGHGAMEOBJECT;
extern char *Obj;

// STUB: LEGOBATMAN 0x00652d00
void FUN_00652d00(char *base, u16 *mask, i32 count) {
  if (base == NULL || mask == NULL || count < 1) {
    return;
  }
  if (count <= 0) {
    return;
  }
  char *entry = base + 0x514;
  i32 n = count;
  do {
    for (i32 i = 0; i < *(u16 *)entry; i++) {
      if (mask[i / 16] & (1 << (i % 16))) {
        i32 v = *(i16 *)(entry - 0x4e6 + i * 0x34);
        if (v != -1) {
          for (i32 j = 0; j < HIGHGAMEOBJECT; j++) {
            u32 *flags = (u32 *)(Obj + j * 0x1648 + 0x1fc);
            if ((*(u8 *)flags & 1) &&
                *(i16 *)(Obj + j * 0x1648 + 0x15b0) == v) {
              *flags &= ~1u;
              *(u32 *)(Obj + j * 0x1648 + 0x1fc) &= ~0x1000u;
            }
          }
        }
      }
    }
    mask += 3;
    entry += 0x51c;
    n--;
  } while (n != 0);
}

// FUNCTION: LEGOBATMAN 0x00652e50
i32 SuperCounter_CharCheck(i32 id1, SCVec3 *pos, i32 id3, char *base,
                           char *mask, i32 count) {
  if (pos == NULL || id1 == -1 || id3 == -1 || base == NULL || mask == NULL ||
      count < 1) {
    return 0;
  }
  for (i32 k = 0; k < count; k++, base += 0x51c, mask += 6) {
    if (*(u16 *)(base + 0x516) < *(u16 *)(base + 0x514)) {
      for (i32 i = 0; i < *(u16 *)(base + 0x514); i++) {
        if (*(i16 *)(base + 0x2e + i * 0x34) == id1 &&
            *(i16 *)(base + 0x2c + i * 0x34) == id3) {
          u16 *m = (u16 *)mask;
          if (m == NULL || !(m[i / 16] & (1 << (i % 16)))) {
            *(u16 *)(base + 0x516) = *(u16 *)(base + 0x516) + 1;
            m[i / 16] |= (u16)(1 << (i % 16));
            if (*(u16 *)(base + 0x516) >= *(u16 *)(base + 0x514)) {
              *(u16 *)(base + 0x516) = *(u16 *)(base + 0x514);
              mask[4] |= 1;
            }
            AddGameMsgCount(pos, *(u16 *)(base + 0x516), *(u16 *)(base + 0x514),
                            *(u8 *)(base + 0x518), *(u8 *)(base + 0x519),
                            *(u8 *)(base + 0x51a), 0.75f);
            GameAudio_PlaySfx(0x76, NULL, 0, 0);
            return 1;
          }
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00653000
i32 FUN_00653000(i32 id, Unk00653000Obj *obj, u16 *mask) {
  if (id != -1 && obj != NULL) {
    Unk00653000Entry *e = (Unk00653000Entry *)obj;
    for (i32 i = 0; i < (i32)obj->count; i++, e++) {
      if (e->id == id) {
        if (mask != NULL && (mask[i / 16] & (1 << (i % 16)))) {
          return 3;
        }
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00653080
i32 FUN_00653080(SCVec3 *pos, i32 id, char *base, char *mask, i32 count) {
  if (pos == NULL || id == -1 || base == NULL || mask == NULL || count < 1) {
    return 0;
  }
  {
    for (i32 k = 0; k < count; k++, base += 0x51c, mask += 6) {
      for (i32 i = 0; i < *(u16 *)(base + 0x514); i++) {
        if (*(i8 *)(base + 0x31 + i * 0x34) == id) {
          u16 *m = (u16 *)mask;
          if (m != NULL && (m[i / 16] & (1 << (i % 16)))) {
            return 1;
          }
          if (*(u16 *)(base + 0x516) < *(u16 *)(base + 0x514)) {
            *(u16 *)(base + 0x516) = *(u16 *)(base + 0x516) + 1;
            m[i / 16] |= (u16)(1 << (i % 16));
            if (*(u16 *)(base + 0x516) >= *(u16 *)(base + 0x514)) {
              *(u16 *)(base + 0x516) = *(u16 *)(base + 0x514);
              mask[4] |= 1;
            }
            AddGameMsgCount(pos, *(u16 *)(base + 0x516), *(u16 *)(base + 0x514),
                            *(u8 *)(base + 0x518), *(u8 *)(base + 0x519),
                            *(u8 *)(base + 0x51a), 0.75f);
            GameAudio_PlaySfx(0x76, NULL, 0, 0);
            return 2;
          }
          return 1;
        }
      }
    }
  }
  return 0;
}

extern "C" int NuSPrintf(char *buf, char *fmt, ...);
int NuStrLen(const char *s);
struct SCMsg {
  u8 pad0[0x28];
  f32 f28;
  u8 b2c;
  u8 b2d;
  u8 pad2e[6];
  u8 b34;
  u8 pad35;
  u16 f36;
};
SCMsg *CheckGizAIMessage(void *sys, const char *name, void *out);
extern void *gizaimessagesys;
extern char *CDataList;

// STUB: LEGOBATMAN 0x00653250
void SuperCounter_CreateAIMessages(i32 area, i32 level, u8 *counter, u16 *save,
                                   i32 n) {
  char buf[0x40];
  if (level != -1 && counter != 0 && save != 0 && n >= 1) {
    for (i32 k = 0; k < n; k++) {
      u8 *c = counter + k * 0x51c;
      i32 found = 0;
      i32 i = 0;
      u8 *p = c + 0x2e;
      if (*(u16 *)(c + 0x514) > 0) {
        do {
          if (area != -1) {
            i32 cnt = *((u8 *)ADataList + area * 0xbc + 0x85);
            for (i32 j = 0; j < cnt && found == 0; j++) {
              if (((i16 *)((u8 *)ADataList + 0x60))[area * 0x5e + j] ==
                  *(i16 *)(p - 2)) {
                found = 1;
              }
            }
          }
          i16 id = *(i16 *)p;
          if (id != -1 && (found != 0 || *(i16 *)(p - 2) == level)) {
            f32 f = 0.0f;
            if (save != 0) {
              i32 mask = 1 << (i % 16);
              if (save[i / 16] & mask) {
                f = 1.0f;
              }
            }
            NuSPrintf(buf, "supercount_%s",
                      *(char **)(CDataList + (i16)id * 0x48 + 0xc));
            if (NuStrLen(buf) + 5 >= 0x20) {
              buf[26] = 0;
            }
            SCMsg *m = CheckGizAIMessage(gizaimessagesys, buf, 0);
            if (m != 0) {
              m->f36 |= 1;
              m->f28 = f;
              m->b2c = 0;
              m->b2d = 1;
              m->b34 = 2;
            }
          }
          i++;
          p += 0x34;
        } while (i < *(u16 *)(c + 0x514));
      }
      save += 3;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00653440
void Unk_00653440(void) {}

// FUNCTION: LEGOBATMAN 0x00653450
void Unk_00653450(void) {}
