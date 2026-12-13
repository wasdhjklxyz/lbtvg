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
