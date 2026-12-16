// gameapi/unk_005f7790.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005f7790
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f7830
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f7840
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005f7790(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include <stddef.h>

extern char **PDebNameList;

extern i32 part_debris_count;

// from saga-pc legoapi/parts.c
// FUNCTION: LEGOBATMAN 0x005f7860
void InitPartTable(char **names) {
  i32 count = 0;
  part_debris_count = count;
  PDebNameList = names;
  if (names != NULL && *names != NULL) {
    while (*names != NULL) {
      names++;
      count++;
    }
    part_debris_count = count;
  }
}

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct partdebrisentry_s { // size 0x14
  i32 id;                          // 0x00
  char name[16];                   // 0x04
} PARTDEBRISENTRY;

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct partdebrissys_s { // size 0xc
  i32 named_count;               // 0x0
  i32 capacity;                  // 0x4
  PARTDEBRISENTRY *entries;      // 0x8
} PARTDEBRISSYS;

int NuStrICmp(const char *a, const char *b);

#include "../nu2api/nucore/common.h"

struct Unk005f78a0PartType_s {
  char name[0xb0];
  i8 flag;
  u8 pad[0x198 - 0xb1];
};
extern Unk005f78a0PartType_s part_types[128];
extern "C" void *memset(void *dst, int c, unsigned int n);
i32 NuStrCpy(char *dst, const char *src);
i32 PARTLookupTypePageOnly(char *name, i32 page);

// STUB: LEGOBATMAN 0x005f78a0
PARTDEBRISSYS *InitPartDebris(variptr_u *buf, variptr_u *end, i32 capacity,
                              i32 named_count, char **names, i32 page) {
  PARTDEBRISSYS *sys;
  i32 i;
  sys = (PARTDEBRISSYS *)((buf->addr + 15) & ~15);
  buf->addr = ((buf->addr + 15) & ~15) + sizeof(PARTDEBRISSYS);
  if (sys) {
    sys->entries = 0;
    sys->named_count = named_count;
    sys->capacity = capacity;
    sys->entries = (PARTDEBRISENTRY *)((buf->addr + 15) & ~15);
    buf->addr = ((buf->addr + 15) & ~15) + capacity * sizeof(PARTDEBRISENTRY);
    if (sys->entries) {
      memset(sys->entries, -1, capacity * sizeof(PARTDEBRISENTRY));
      i = 0;
      if (names && sys->named_count > 0) {
        for (; i < sys->named_count; ++i) {
          NuStrCpy(sys->entries[i].name, names[i]);
          sys->entries[i].id = -1;
          sys->entries[i].id =
              PARTLookupTypePageOnly(sys->entries[i].name, page);
        }
      }
      if (i < sys->capacity) {
        Unk005f78a0PartType_s *type = part_types;
        do {
          if ((i32)type >= (i32)(part_types + 128)) {
            break;
          }
          sys->entries[i].id = -1;
          if (type->flag > 0) {
            NuStrCpy(sys->entries[i].name, type->name);
            sys->entries[i].id =
                PARTLookupTypePageOnly(sys->entries[i].name, page);
            ++i;
          }
          ++type;
        } while (i < sys->capacity);
      }
      while (i < sys->capacity) {
        sys->entries[i].id = -1;
        ++i;
      }
      return sys;
    }
  }
  return 0;
}

// from saga-pc legoapi/parts.c
// FUNCTION: LEGOBATMAN 0x005f7a00
i32 FindPartDebris(PARTDEBRISSYS *system, char *name) {
  i32 index;
  if (system != NULL) {
    for (index = system->named_count; index < system->capacity; ++index) {
      if (NuStrICmp(name, system->entries[index].name) == 0) {
        return system->entries[index].id;
      }
    }
  }
  return -1;
}
