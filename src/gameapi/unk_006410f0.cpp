// gameapi/unk_006410f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x006410f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006410f0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct ItemTable {
  char *items;
  i32 count;
};

// GLOBAL: LEGOBATMAN 0x00965a14
extern ItemTable *g_itemTable;
// GLOBAL: LEGOBATMAN 0x00aca450
extern u32 g_itemMask;

extern i32 CharIDFromName(char *name);

// FUNCTION: LEGOBATMAN 0x00641110
void Unk_InitItemTable(char *items, i32 count) {
  if (items != 0 && count >= 1) {
    g_itemTable->items = items;
    g_itemTable->count = count;
    if (g_itemTable->count > 0x20) {
      g_itemTable->count = 0x20;
    }
    for (i32 i = 0; i < g_itemTable->count; i++) {
      char *it = g_itemTable->items + i * 0x50;
      *(u8 *)(g_itemTable->items + i * 0x50 + 0x4c) = (u8)i;
      *(i16 *)(g_itemTable->items + i * 0x50 + 0x48) =
          (i16)CharIDFromName(*(char **)(g_itemTable->items + i * 0x50));
      *(i16 *)(g_itemTable->items + i * 0x50 + 0x4a) =
          (i16)CharIDFromName(*(char **)(g_itemTable->items + i * 0x50 + 4));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006411c0
i32 Unk_FindItemIndex(char *item) {
  ItemTable *t = g_itemTable;
  i32 count = t->count;
  i32 i = 0;
  char *p;
  if (count > 0) {
    p = t->items;
    do {
      if (p == item)
        return i;
      i++;
      p += 0x50;
    } while (i < count);
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006411f0
char *Unk_FindItemByByte19(char key) {
  ItemTable *t = g_itemTable;
  i32 count = t->count;
  i32 i = 0;
  char *p;
  if (count > 0) {
    char *items = t->items;
    p = items + 0x19;
    do {
      if (*p == key)
        return items + i * 0x50;
      i++;
      p += 0x50;
    } while (i < count);
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00641230
char *Unk_FindItemByIdsMask(i32 id, u32 mask) {
  ItemTable *t = g_itemTable;
  i32 count = t->count;
  i32 off = 0;
  i32 i = 0;
  if (count > 0) {
    do {
      char *p;
      if (id == -1 || *(i16 *)(t->items + off + 0x48) == id ||
          *(i16 *)((p = t->items + off) + 0x4a) == id) {
        if ((*(u32 *)(t->items + off + 0x14) & mask) == mask) {
          return t->items + i * 0x50;
        }
      }
      i++;
      off += 0x50;
    } while (i < count);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006412a0
char *Unk_FindItemByIds(i32 id) {
  ItemTable *t = g_itemTable;
  i32 i;
  i32 count = t->count;
  char *items;
  char *p;
  i = 0;
  if (count > 0) {
    items = t->items;
    p = items + 0x4a;
    do {
      if (*(i16 *)(p - 2) == id || *(i16 *)p == id) {
        return items + i * 0x50;
      }
      i++;
      p += 0x50;
    } while (i < count);
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00641310
i32 Unk_ItemMaskTest(char *item) {
  ItemTable *t = g_itemTable;
  i32 i = 0;
  i32 idx = -1;
  char *p;
  i32 count = t->count;
  if (count > 0) {
    p = t->items;
    for (; i < count; p += 0x50, i++) {
      if (p == item) {
        idx = i;
        break;
      }
    }
  }
  if (idx < 0) {
    return 0;
  }
  return (g_itemMask & (1 << idx)) != 0;
}

extern u32 *g_unk00ad0c10;

// FUNCTION: LEGOBATMAN 0x00641360
char *FUN_00641360(u32 mask) {
  i32 i = 0;
  i32 count = g_itemTable->count;
  if (count > 0) {
    u32 bits = *g_unk00ad0c10;
    i32 off = 0;
    do {
      if ((bits & (1 << i)) &&
          (mask & *(u32 *)(g_itemTable->items + off + 0x14)) == mask)
        return g_itemTable->items + i * 0x50;
      i++;
      off += 0x50;
    } while (i < count);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006413c0
char *Unk_NextItem(char *obj) {
  return g_itemTable->items +
         ((*(u8 *)(obj + 0x4c) + 1) % g_itemTable->count) * 0x50;
}

// FUNCTION: LEGOBATMAN 0x006413e0
char *Unk_FindItemByIdReverse(i32 id, i32 useMask) {
  ItemTable *t = g_itemTable;
  i32 i = t->count - 1;
  if (i >= 0) {
    i32 off = i * 0x50;
    do {
      if (!useMask || (g_itemMask & (1 << i))) {
        char *p = t->items + off;
        if (*(i16 *)(p + 0x48) == id || *(i16 *)(p + 0x4a) == id)
          return t->items + i * 0x50;
      }
      i--;
      off -= 0x50;
    } while (i >= 0);
  }
  return 0;
}

struct Unk641450Inner {
  char pad0[0x4c];
  u8 b4c;
};
struct Unk641450Obj {
  char pad0[0x1fc];
  u32 f1fc;
  char pad1[0x1144 - 0x200];
  Unk641450Inner *inner;
  char pad2[0x15b0 - 0x1148];
  i16 s15b0;
};
void Unk_005d52f0(i32 id);
extern i32 g_unk00960db0;
extern i32 g_unk00960db4;
extern i32 g_unk00966474;
extern i32 g_unk00966478;
extern i32 g_unk00ad0c0c;

// STUB: LEGOBATMAN 0x00641450
void FUN_00641450(Unk641450Obj *o) {
  if (o->f1fc & 0x80) {
    i32 state = g_unk00ad0c0c;
    if (state == 0) {
      g_unk00ad0c0c = 1;
      g_unk00966474 = o->inner->b4c;
      g_unk00966478 = o->s15b0;
      Unk_005d52f0(g_unk00960db0);
      return;
    }
    if (o->inner) {
      if (state == 1 && o->inner->b4c != g_unk00966474) {
        g_unk00ad0c0c = 2;
        Unk_005d52f0(g_unk00960db4);
        return;
      }
    }
    if (state == 1) {
      Unk_005d52f0(g_unk00960db0);
      return;
    }
    if (state == 2) {
      Unk_005d52f0(g_unk00960db4);
    }
  }
}

struct Unk641500Inner {
  char pad0[0x14];
  u32 mask;
};
struct Unk641500Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x1144 - 0x258];
  Unk641500Inner *inner;
};
extern Unk641500Player *Player[8];

// STUB: LEGOBATMAN 0x00641500
static i32 FindPlayerWithMask(u32 mask) {
  for (i32 i = 0; i < 8; i++) {
    Unk641500Player *p = Player[i];
    if (p != 0 && (p->flags & 0x1000) != 0 && p->b257 == 0 &&
        (i8)p->flags < 0 && p->inner != 0 && (p->inner->mask & mask) == mask) {
      FUN_00641450((Unk641450Obj *)Player[i]);
      return 1;
    }
  }
  return 0;
}
