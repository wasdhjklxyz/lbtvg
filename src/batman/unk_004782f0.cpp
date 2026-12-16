// batman/unk_004782f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004782f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004782f0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk_00478320 {
  f32 a;
  f32 b;
  void SetB(f32 v);
};
// FUNCTION: LEGOBATMAN 0x00478320
void Unk_00478320::SetB(f32 v) { b = v; }

struct Unk478810Ent {
  u16 w[12];
  u8 b18;
  u8 b19;
  u8 b1a;
  u8 flags1b;
  u8 pad1c[4];
};
struct Unk478810Obj {
  u8 pad0[0x84];
  u8 b84;
};
extern Unk478810Ent *EDataList;
extern u8 *g_unk009c59cc;

extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *dst, const char *src);
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
i32 qrand(void);
struct WORLDINFO_s;

// STUB: LEGOBATMAN 0x00478330
void Status_SceneName(WORLDINFO_s *world, char *out) {
  char hero[] = "stuff\\status\\hero_";
  char villain[] = "stuff\\status\\villain_";
  char name[4];
  i32 mode = 0;
  u32 flags;
  if (world == 0) {
    return;
  }
  for (i32 k = 0; k < 8; k++) {
    ((i32 *)out)[k] = 0;
  }
  char *p = *(char **)((char *)world + 0x130);
  name[3] = 0;
  name[2] = 0;
  name[1] = 0;
  name[0] = 0;
  flags = *(u32 *)(p + 0x7c);
  if (flags & 4) {
    if (!(flags & 0x4000) && (flags & 0x8000)) {
      mode = 1;
    }
  } else if (flags & 0x4000) {
    mode = 2;
  } else if (flags & 0x8000) {
    mode = 3;
  }
  switch (mode) {
  case 0:
    NuStrCpy(out, hero);
    NuSPrintf(name, "%d", qrand() / 21846 + 1);
    break;
  case 1:
    NuStrCpy(out, villain);
    NuSPrintf(name, "%d", qrand() / 21846 + 1);
    break;
  case 2:
    NuStrCpy(out, hero);
    NuSPrintf(name, "%d",
              *(char *)(*(char **)((char *)world + 0x130) + 0x8e) + 1);
    break;
  case 3:
    NuStrCpy(out, villain);
    NuSPrintf(name, "%d",
              *(char *)(*(char **)((char *)world + 0x130) + 0x8e) - 2);
    break;
  }
  NuStrCat(out, name);
}

struct Unk4785a0Special {
  i32 a;
  i32 b;
  i32 c;
};
struct Unk4785a0Ent {
  i32 id;
  i32 f4;
  char *name;
  Unk4785a0Special *special;
  char pad10[0x2c - 0x10];
};
extern Unk4785a0Ent g_unk0093d7bc[];
extern f32 g_unk0093d774;
extern f32 g_unk0093d778;
extern f32 g_unk009c61ec;
extern f32 g_unk009c61f0;
i32 NuSpecialFind(void *scene, Unk4785a0Special *dest, char *name, i32 flags);
i32 NuSpecialExistsFn(Unk4785a0Special *sp);
i32 NuSpecialCompare(Unk4785a0Special *a, Unk4785a0Special *b);
void NuSpecialGetBounds(Unk4785a0Special *special, f32 *min, f32 *max);

// STUB: LEGOBATMAN 0x004785a0
void FUN_004785a0(char *obj) {
  i32 count = 0;
  if (obj != 0) {
    Unk4785a0Special *specials;
    if (*(Unk4785a0Special **)(obj + 0x53c0) == 0) {
      u32 p = (*(u32 *)(obj + 0x104) + 3) & ~3u;
      *(u32 *)(obj + 0x104) = p;
      if (p + 0x6c <= *(u32 *)(obj + 0x108)) {
        *(u32 *)(obj + 0x53c0) = p;
        *(u32 *)(obj + 0x104) = p + 0x6c;
      }
    }
    specials = *(Unk4785a0Special **)(obj + 0x53c0);
    i32 k = 0;
    i32 j;
    if (g_unk0093d7bc[0].id != -1) {
      do {
        Unk4785a0Special found;
        found.a = 0;
        found.b = 0;
        found.c = 0;
        if (NuSpecialFind(*(void **)(obj + 0x140), &found,
                          g_unk0093d7bc[k].name, 0)) {
          j = 0;
          Unk4785a0Special *s = specials;
          do {
            if (NuSpecialExistsFn(s)) {
              if (NuSpecialCompare(s, &found) != 0) {
                g_unk0093d7bc[k].special = &specials[j];
                break;
              }
              j++;
              s++;
            } else {
              count++;
              specials[j] = found;
              g_unk0093d7bc[k].special = &specials[j];
              break;
            }
          } while (j <= count);
          f32 mn[3];
          f32 mx[3];
          NuSpecialGetBounds(specials, mn, mx);
          g_unk0093d774 = mx[1] - mn[1];
          g_unk0093d778 = mx[0] - mn[0];
          g_unk009c61ec = -g_unk0093d774;
          g_unk009c61f0 = -g_unk0093d778;
        }
        k++;
      } while (g_unk0093d7bc[k].id != -1);
    }
  }
}

// STUB: LEGOBATMAN 0x00478810
void FUN_00478810(Unk478810Obj *obj) {
  i32 k;
  i32 i;
  i32 n;
  if (obj == 0) {
    return;
  }
  n = EPISODECOUNT;
  i = 0;
  k = -1;
  for (; i < n; i++) {
    if (EDataList[i].flags1b & 1) {
      k++;
      i32 id = obj->b84;
      if (((u16 *)EDataList)[i * 16 + EDataList[i].b19 + 1] == id) {
        i32 j = -1;
        for (i = 0; i < n; i++) {
          if (EDataList[i].flags1b & 2) {
            j++;
            if (j == k) {
              g_unk009c59cc[((i16 *)EDataList)[i * 16 + 2] * 12 + 0x77da] = 1;
              return;
            }
          }
        }
        return;
      }
    }
  }
}

struct Unk0047c3c0Obj {
  char pad0[0x28];
  u32 *total;
  char pad2c[0x90 - 0x2c];
  u32 f90;
  u32 f94;
};
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);
void FUN_0064d030(Unk0047c3c0Obj *obj);

// FUNCTION: LEGOBATMAN 0x0047c3c0
void FUN_0047c3c0(i32 unused, Unk0047c3c0Obj *obj) {
  IncreaseScore(obj->total, obj->f90 + obj->f94, 0);
  obj->f90 = 0;
  obj->f94 = 0;
  FUN_0064d030(obj);
}
