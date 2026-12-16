// gameapi/unk_006632e0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x006632e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006632e0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk663300Pool {
  i32 count;
  char *items;
  NULISTHDR list;
  i32 f10;
  i32 f14;
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" void *memset(void *dst, int c, unsigned int n);
extern i32 g_unk00ad2110;

// STUB: LEGOBATMAN 0x00663300
void Unk_InitPool663300(Unk663300Pool *p) {
  i32 i = 0;
  if (p != 0) {
    p->list.head = p->list.tail = 0;
    p->f10 = p->f14 = 0;
    memset(p->items, 0, p->count * 0x38);
    i32 off = 0;
    for (; i < p->count; i++) {
      NuListAppend(&p->list, (NULISTLNK *)(p->items + off));
      off += 0x38;
    }
  }
  g_unk00ad2110 = 0;
}

// FUNCTION: LEGOBATMAN 0x00663380
void Unk_ClearListF28(char *obj) {
  if (obj) {
    NULISTHDR *list = (NULISTHDR *)(obj + 0x10);
    NULISTLNK *n = NuListGetHead(list);
    while (n) {
      *(f32 *)((char *)n + 0x28) = 0.0f;
      n = NuListGetNext(list, n);
    }
  }
}
