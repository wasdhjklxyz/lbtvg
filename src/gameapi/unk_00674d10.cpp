// gameapi/unk_00674d10.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00674d10
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00674d10(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct IdEntry16 {
  char pad0[6];
  short id;
  char pad8[8];
};
struct IdListOwner {
  char pad0[0x47e8];
  int count;
  IdEntry16 *entries;
};

extern "C" void *memset(void *, int, unsigned int);
struct IdListInit {
  char pad0[0x104];
  unsigned int pos;
  char pad108[0x47e0 - 0x108];
  int f47e0;
  char *buf47e4;
  int f47e8;
  char *buf47ec;
};

// FUNCTION: LEGOBATMAN 0x00674d30
int Unk_InitIdList(IdListInit *o) {
  if (o == 0)
    return 0;
  o->pos = (o->pos + 3) & ~3;
  o->buf47e4 = (char *)o->pos;
  o->pos += 0x780;
  o->f47e0 = 0;
  memset(o->buf47e4, 0, 0x780);
  o->pos = (o->pos + 0xf) & ~0xf;
  o->buf47ec = (char *)o->pos;
  o->pos = (o->pos + 0x603) & ~3;
  o->f47e8 = 0;
  memset(o->buf47ec, 0, 0x600);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006753d0
void Unk_CollectEntryIds(int *out, int *out_count, IdListOwner *owner) {
  if (owner != 0 && owner->count > 0) {
    for (int i = 0; i < owner->count; i++) {
      int id = owner->entries[i].id;
      if (id != -1) {
        out[*out_count] = id;
        (*out_count)++;
      }
    }
  }
}
