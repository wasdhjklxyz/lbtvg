// gameapi/unk_006320d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x006320d0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006320f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006320d0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

struct ListEntry006326a0 {
  char pad0[0xa80];
  u32 bit0 : 1;
  u32 bit1 : 1;
  char pad1[0xa84 - 0xa84 + 0];
};

struct List006326a0 {
  char *entries;
  char pad0[2];
  i16 count;
};

struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *special);

struct V3_00632630 {
  u32 x, y, z;
};

struct EntryPos00632630 {
  V3_00632630 cur;
  V3_00632630 prev;
  char pad[0xa84 - 0x18];
};

struct EntryList00632630 {
  EntryPos00632630 *entries;
  char pad0[2];
  i16 count;
};

void *GameBufferAlloc(void *buf, void *buf_end, i32 size);

struct FUN_00632110_sys {
  char *forces;
  short count;
  short pad6;
};

struct FUN_00632110_ctx {
  char pad0[0x104];
  char buf104[4];
  char buf108[4];
  char pad10c[0x20];
  char *info;
  char pad130[0x515c];
  FUN_00632110_sys *sys;
};

// FUNCTION: LEGOBATMAN 0x00632110
void FUN_00632110(FUN_00632110_ctx *w) {
  w->sys = 0;
  if ((u8)w->info[0x11b] > 0) {
    w->sys = (FUN_00632110_sys *)GameBufferAlloc(w->buf104, w->buf108, 8);
    w->sys->pad6 = 0;
    w->sys->count = (u8)w->info[0x11b];
    w->sys->forces =
        (char *)GameBufferAlloc(w->buf104, w->buf108, w->sys->count * 0xa84);
    for (i32 i = 0; i < w->sys->count; i++) {
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa64) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa68) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa6c) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa64) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa68) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa6c) = -1;
    }
  }
}

extern "C" void *memset(void *, int, unsigned int);
struct Entry006323a0 {
  char pad0[0xa60];
  u32 a;
  u32 b;
  u32 c;
  u32 d;
  char pad70[0x10];
  u32 flag : 1;
};
struct List006323a0 {
  Entry006323a0 *entries;
  char pad4[2];
  i16 count;
};

struct RailSys00632230 {
  char *entries;
  u16 count;
  i16 used;
};
struct Rail00632230World;
struct Big006326e0;
extern Big006326e0 *g_unk00ab364c;
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
Rail00632230World *WorldInfo_CurrentlyActive(void);
void FUN_00427de0(char *obj, i32 a, i32 b, i32 c);
void *FUN_0065ecb0(Rail00632230World *owner, char *name);

// FUNCTION: LEGOBATMAN 0x00632230
i32 RailSys_CreateRailCreature(RailSys00632230 *sys, char *obj, i32 arg) {
  char name[32];
  Rail00632230World *world = WorldInfo_CurrentlyActive();
  if (sys != 0 && sys->count != 0 && obj != 0) {
    i32 i;
    char *e = 0;
    for (i = 0; i < (i16)sys->count; i++) {
      if (!(sys->entries[i * 0xa84 + 0xa80] & 1)) {
        e = sys->entries + i * 0xa84;
        if (i >= sys->used) {
          sys->used = (i16)(i + 1);
        }
        break;
      }
    }
    if (e == 0) {
      return -1;
    }
    memset(e, 0, 0xa84);
    *(u32 *)(e + 0xa80) |= 1;
    *(i32 *)(e + 0xa64) = -1;
    *(i32 *)(e + 0xa68) = -1;
    *(i32 *)(e + 0xa6c) = -1;
    *(i32 *)(e + 0xa64) = (obj - (char *)g_unk00ab364c) / 0x1648;
    *(i32 *)(e + 0xa68) = *(i16 *)(obj + 0x15b0);
    if (arg != -1) {
      *(i32 *)(e + 0xa6c) = arg;
    }
    FUN_00427de0(obj, -1, *(i16 *)(obj + 0x15b0), 1);
    NuSPrintf(name, "rail_%d", i + 1);
    *(void **)(e + 0xa60) = FUN_0065ecb0(world, name);
    return i;
  }
  return -1;
}

// STUB: LEGOBATMAN 0x006323a0
void Unk006323a0(List006323a0 *list) {
  i32 i;
  if (list == 0) {
    return;
  }
  for (i = 0; i < list->count; i++) {
    u32 b, d, c, a;
    u8 flag;
    c = list->entries[i].c;
    d = list->entries[i].d;
    flag = (u8)list->entries[i].flag;
    b = list->entries[i].b;
    a = list->entries[i].a;
    memset(&list->entries[i], 0, sizeof(Entry006323a0));
    list->entries[i].c = c;
    list->entries[i].d = d;
    list->entries[i].b = b;
    list->entries[i].a = a;
    list->entries[i].flag = flag;
  }
}

struct CHARACTERMODEL_s;
struct MINIANIMPACKET_s;
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);
struct Obj00632480 {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x1648 - 0x258];
};
struct Entry00632480 {
  char pad0[0x18];
  char pk1[0x24];
  char pk2[0xa64 - 0x3c];
  i32 obj;
  i32 chr;
  char pad[0xa80 - 0xa6c];
  u32 flags;
};
struct CharSys00632480 {
  char pad0[0x18];
  char *models;
  u16 *map;
};
struct List00632480 {
  char *entries;
  char pad4[2];
  i16 count;
};
extern CharSys00632480 *apicharsys;
extern f32 FRAMETIME;
extern const f64 g_unk008522b0;
extern i32 HIGHGAMEOBJECT;
extern Obj00632480 *g_objs00632480;

// STUB: LEGOBATMAN 0x00632480
void FUN_00632480(List00632480 *list, f32 blend) {
  i32 i;
  char *p;
  if (list == 0) {
    return;
  }
  char *base = list->entries;
  for (i = 0, p = base + 0xa80; i < list->count; i++, p += 0xa84) {
    u32 flags = *(u32 *)p;
    if (flags & 1) {
      Obj00632480 *o;
      i32 oi = *(i32 *)(p - 0x1c);
      if (oi != -1 && oi < HIGHGAMEOBJECT) {
        o = &g_objs00632480[oi];
      } else {
        o = 0;
      }
      if (g_unk00a96060 > 0.0f) {
        if (o && (o->flags & 0x1000)) {
          if ((flags & 4) && o->b257) {
            *(u32 *)p = flags & ~4;
          } else {
            i32 c = *(i32 *)(p - 0x18);
            u16 m = apicharsys->map[c];
            if (m != 0xffff) {
              UpdateMiniAnimPacket(
                  (CHARACTERMODEL_s *)(apicharsys->models + (i16)m * 0x6c),
                  (MINIANIMPACKET_s *)(p - 0xa68), FRAMETIME * g_unk008522b0,
                  1.0f, blend);
              UpdateMiniAnimPacket(
                  (CHARACTERMODEL_s *)(apicharsys->models +
                                       (i16)apicharsys->map[c] * 0x6c),
                  (MINIANIMPACKET_s *)(p - 0xa44), FRAMETIME * g_unk008522b0,
                  1.0f, blend);
            }
          }
        } else {
          *(u32 *)p = flags & ~1;
        }
      }
    }
  }
}

// STUB: LEGOBATMAN 0x00632630
void SetEntryPos(EntryList00632630 *list, i32 index, u32 *pos) {
  if (list && index >= 0 && index <= list->count) {
    if (NuSpecialExistsFn((nuhspecial_s *)pos)) {
      EntryPos00632630 *e = &list->entries[index];
      e->prev = e->cur;
      e = &list->entries[index];
      e->cur = *(V3_00632630 *)pos;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006326a0
void SetEntryFlag1(List006326a0 *list, i32 index, i32 on) {
  if (list && index >= 0 && index <= list->count) {
    ((ListEntry006326a0 *)(list->entries + index * 0xa84))->bit1 = (on != 0);
  }
}

struct Entry006326e0 {
  char pad0[0xa64];
  i32 key;
  char pad1[0xa84 - 0xa68];
};
struct Big006326e0 {
  char pad0[0x1648];
};
extern Big006326e0 *g_unk00ab364c;

// FUNCTION: LEGOBATMAN 0x006326e0
i32 FUN_006326e0(List006326a0 *list, Big006326e0 *e) {
  if (list != 0 && e != 0) {
    i32 key = e - g_unk00ab364c;
    i32 i = 0;
    i32 count = list->count;
    if (count > 0) {
      Entry006326e0 *p = (Entry006326e0 *)list->entries;
      do {
        if (p->key == key)
          return i;
        i++;
        p++;
      } while (i < count);
    }
  }
  return -1;
}
