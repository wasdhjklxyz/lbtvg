// batman/unk_00481b80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00481b80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00481b80(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Special00481d70 {
  int a, b, c;
};
struct World00481d70 {
  char pad0[0x140];
  void *scn140;
};
extern World00481d70 *WORLD;
char *NuStrIStr(char *str, const char *sub);
int NuStrLen(const char *s);
int NuSpecialFind(void *scene, Special00481d70 *out, char *name, i32 flags);
int NuSpecialExistsFn(Special00481d70 *sp);
void NuSpecialSetVisibility(Special00481d70 *special, i32 visible);

// STUB: LEGOBATMAN 0x00481d70
void FUN_00481d70(void *a, void *b, char **args, i32 count) {
  i32 i = 0;
  i32 visible = 1;
  Special00481d70 special = {0, 0, 0};
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      s += NuStrLen("name=");
      NuSpecialFind(WORLD->scn140, &special, s, 1);
    } else if (NuStrIStr(args[i], "FALSE") != 0) {
      visible = 0;
    }
  }
  if (NuSpecialExistsFn(&special) != 0)
    NuSpecialSetVisibility(&special, visible);
}

i32 GizmoGetTypeIDByName(void *gizmo_sys, char *name);
void *GizmoFindByName(void *gizmo_sys, i32 type_id, char *name);
void GizmoSetVisibility(void *gizmo_sys, void *gizmo, i32 visible, i32 a);

// FUNCTION: LEGOBATMAN 0x00481e60
void FUN_00481e60(void **sys, void *b, char **args, i32 count) {
  i32 i = 0;
  char *name = 0;
  i32 visible = 1;
  i32 type_id = -1;
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name=");
    } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
      s += NuStrLen("name=");
      type_id = GizmoGetTypeIDByName(*sys, s);
    } else if (NuStrIStr(args[i], "FALSE") != 0) {
      visible = 0;
    }
  }
  if (name != 0) {
    void *gizmo = GizmoFindByName(*sys, type_id, name);
    if (gizmo != 0)
      GizmoSetVisibility(*sys, gizmo, visible, 1);
  }
}

void GizmoActivate(void *gizmo_sys, void *gizmo, i32 active, i32 b);

struct Entry00482180 {
  char pad0[0xa];
  u16 bit0 : 1;
  u16 bit1 : 1;
  u16 pad1 : 6;
  u16 bit8 : 1;
  u16 pad2 : 7;
  char pad3[0x1c - 0xc];
  char *name;
};
struct List00482180 {
  int a;
  int count;
  char *entries;
};
int NuStrICmp(const char *a, const char *b);

struct Entry00481fa0 {
  char pad0[0x17];
  u8 id;
  u16 f0 : 1;
  u16 f1 : 1;
  u16 f2 : 1;
  u16 f3 : 1;
  u16 f4 : 3;
  u16 f7 : 1;
};
struct List00481fa0 {
  Entry00481fa0 *first;
  int b;
  int count;
};
struct World00481fa0 {
  char pad0[0x5220];
  List00481fa0 *list;
};
struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);
i32 NuAToI(const char *s);

// STUB: LEGOBATMAN 0x00481fa0
void FUN_00481fa0(void *a, void *b, char **args, i32 count) {
  i32 i = 0;
  Entry00481fa0 *found = 0;
  i32 id = -1;
  i32 flag = 1;
  if (count > 0) {
    do {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        found = (Entry00481fa0 *)GizmoPickup_FindByName((WORLDINFO_s *)WORLD,
                                                        s + NuStrLen("name="));
      } else if ((s = NuStrIStr(args[i], "id=")) != 0) {
        id = NuAToI(s + NuStrLen("id") + 1);
      } else if (NuStrIStr(args[i], "FALSE") != 0) {
        flag = 0;
      }
      i++;
    } while (i < count);
  }
  if (found != 0) {
    u32 v = flag & 1;
    found->f1 = v;
    found->f2 = v;
    found->f7 = v;
    return;
  }
  if (id >= 0) {
    Entry00481fa0 *e = ((World00481fa0 *)WORLD)->list->first;
    i = 0;
    if (e != 0) {
      do {
        if (i >= ((World00481fa0 *)WORLD)->list->count) {
          break;
        }
        if (e->f3 == 0 && e->id == id) {
          u32 v = flag & 1;
          e->f1 = v;
          e->f2 = v;
          e->f7 = v;
        }
        i++;
        e = (Entry00481fa0 *)((char *)e + 0x2c);
      } while (e != 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00482180
void FUN_00482180(List00482180 *list, void *b, char **args, i32 count) {
  i32 i = 0;
  char *name = 0;
  i32 flag = 1;
  i32 complete = 0;
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name") + 1;
    } else if (NuStrICmp(args[i], "FALSE") == 0) {
      flag = 0;
    } else if (NuStrICmp(args[i], "Complete") == 0) {
      complete = 1;
    }
  }
  if (list != 0 && name != 0) {
    for (i32 j = 0; j < list->count; j++) {
      i32 off = j * 0x20;
      char *n = *(char **)(list->entries + off + 0x1c);
      if (n != 0 && NuStrICmp(n, name) == 0) {
        ((Entry00482180 *)(list->entries + off))->bit0 = flag;
        if (flag == 0) {
          ((Entry00482180 *)(list->entries + off))->bit8 = 0;
        } else if (complete != 0) {
          ((Entry00482180 *)(list->entries + off))->bit1 = 1;
          ((Entry00482180 *)(list->entries + off))->bit0 = 0;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004823d0
void FUN_004823d0(void **sys, void *b, char **args, i32 count) {
  i32 i = 0;
  char *name = 0;
  i32 active = 1;
  i32 type_id = -1;
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name=");
    } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
      s += NuStrLen("type=");
      type_id = GizmoGetTypeIDByName(*sys, s);
    } else if (NuStrIStr(args[i], "FALSE") != 0) {
      active = 0;
    }
  }
  if (name != 0) {
    void *gizmo = GizmoFindByName(*sys, type_id, name);
    if (gizmo != 0)
      GizmoActivate(*sys, gizmo, active, 1);
  }
}

extern i32 g_unk00960a3c;
extern i32 g_unk009656d8;
extern char *g_unk00ab3960[2];
void *ActivateCharacter(char *name, void *pos, i32 has_roty, i32 roty);
void DeactivateCharacter(char *name);
void ReleaseTakeOver(void *obj, i32 a);
void FUN_005cc940(void *p);
i32 FUN_0073c990(f32 v);
i32 NuAToI(const char *s);
char *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x00482510
void GizAction_ActivateChar(void **flow, void *b, char **params, i32 count) {
  char *name = 0;
  i32 activate = 1;
  i32 has_roty = 0;
  char *buildit = 0;
  char *mechanic = 0;
  char *world = WorldInfo_CurrentlyActive();
  i32 roty = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    } else if (NuStrICmp(params[i], "TRUE") == 0) {
      activate = 1;
    } else if (NuStrICmp(params[i], "FALSE") == 0) {
      activate = 0;
    } else if ((value = NuStrIStr(params[i], "buildit=")) != 0) {
      value += NuStrLen("buildit=");
      void **gizmo = (void **)GizmoFindByName(*flow, g_unk00960a3c, value);
      if (gizmo != 0 && *gizmo != 0)
        buildit = (char *)*gizmo;
    } else if ((value = NuStrIStr(params[i], "mechanic=")) != 0) {
      value += NuStrLen("mechanic=");
      void **gizmo = (void **)GizmoFindByName(*flow, g_unk009656d8, value);
      if (gizmo != 0 && *gizmo != 0)
        mechanic = (char *)*gizmo;
    } else if ((value = NuStrIStr(params[i], "roty=")) != 0) {
      value += NuStrLen("roty=");
      roty = (i32)(NuAToI(value) * 182.04444885253906);
      has_roty = 1;
    }
  }
  if (activate != 0) {
    if (name != 0) {
      char *pos = 0;
      if (buildit != 0) {
        pos = buildit + 0x34;
        if (has_roty == 0) {
          roty = *(u16 *)(buildit + 0x78);
          has_roty = 1;
        }
      }
      if (mechanic != 0)
        pos = mechanic + 0x10;
      if (ActivateCharacter(name, pos, has_roty, roty) == 0 && buildit != 0)
        FUN_005cc940(buildit);
    }
  } else if (name != 0) {
    if (g_unk00ab3960[0] != 0 &&
        (*(u32 *)(g_unk00ab3960[0] + 0x1fc) & 0x1000) &&
        *(u8 *)(g_unk00ab3960[0] + 0x257) == 0 &&
        *(u8 *)(g_unk00ab3960[0] + 0x3c8) != 0xff) {
      char *c = (char *)(*(char **)(*(char **)(world + 0x2bf8) + 0x224)) +
                *(u8 *)(g_unk00ab3960[0] + 0x3c8) * 0xa8;
      if (c != 0 && NuStrICmp(c, name) == 0)
        ReleaseTakeOver(g_unk00ab3960[0], 0);
    }
    if (g_unk00ab3960[1] != 0 &&
        (*(u32 *)(g_unk00ab3960[1] + 0x1fc) & 0x1000) &&
        *(u8 *)(g_unk00ab3960[1] + 0x257) == 0 &&
        *(u8 *)(g_unk00ab3960[1] + 0x3c8) != 0xff) {
      char *c = (char *)(*(char **)(*(char **)(world + 0x2bf8) + 0x224)) +
                *(u8 *)(g_unk00ab3960[0] + 0x3c8) * 0xa8;
      if (c != 0 && NuStrICmp(c, name) == 0)
        ReleaseTakeOver(g_unk00ab3960[1], 0);
    }
    DeactivateCharacter(name);
  }
}
