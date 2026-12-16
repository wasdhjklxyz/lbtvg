// batman/unk_0067b780.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067b780
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067b780(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>

extern i16 *NuFadeData;

static i32 NuFadeMaxDataPC;

extern i32 NuFadeObjDataIndex;

// saga-pc nu2api/nu3d/nuobject.h, size 0x40; only `active` has evidence here.
struct PC_NUFADEGROUP_s {
  i16 active; // 0x00
  u8 pad2[0x40 - 2];
};

// GLOBAL: LEGOBATMAN 0x00ad396c
static i32 NuFadeMaxGroupsPC;

// GLOBAL: LEGOBATMAN 0x00ad3974
struct PC_NUFADEGROUP_s *NuFadeObjGroup = NULL;

// from saga-pc nu2api/nuobject.c (exact there, same size)
// FUNCTION: LEGOBATMAN 0x0067b880
struct PC_NUFADEGROUP_s *NuFadeObjAllocateGrp(void) {
  i32 index;
  for (index = 0; index < NuFadeMaxGroupsPC; ++index) {
    if (!NuFadeObjGroup[index].active) {
      NuFadeObjGroup[index].active = 1;
      return &NuFadeObjGroup[index];
    }
  }
  return NULL;
}

// from saga-pc nu2api/nuobject.c
// FUNCTION: LEGOBATMAN 0x0067b8d0
i16 *NuFadeObjAllocData(i32 count) {
  if (NuFadeObjDataIndex + count < NuFadeMaxDataPC) {
    NuFadeObjDataIndex += count;
    return &NuFadeData[NuFadeObjDataIndex - count];
  }
  return NULL;
}

// STUB: LEGOBATMAN 0x0067c010
void NuFadeObjSetup(variptr_u *buffer, variptr_u *buffer_end, i32 max_data,
                    i32 max_groups) {
  buffer->addr = (buffer->addr + 15) & ~15;
  NuFadeObjGroup = (struct PC_NUFADEGROUP_s *)buffer->void_ptr;
  NuFadeMaxGroupsPC = max_groups;
  buffer->addr = (buffer->addr + max_groups * 0x40 + 15) & ~15;
  NuFadeMaxDataPC = max_data;
  NuFadeData = (i16 *)buffer->void_ptr;
  buffer->addr += max_data * 2;
}
