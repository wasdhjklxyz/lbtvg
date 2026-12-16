// gameapi/unk_00656750.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00656750
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00656750(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Special00656990 {
  u32 v[3];
};

struct World00656990 {
  char pad0[0x140];
  void *scn140;
};

extern "C" int NuSpecialFind(void *scene, Special00656990 *out, char *name,
                             int flag);
extern "C" void NuSpecialSetVisibility(Special00656990 *special, int visible);

struct SpecialList00656990 {
  char pad0[2];
  char count;
  char pad1[5];
  Special00656990 specials[16];

  void AddHidden(World00656990 *world, char *name);
};

extern "C" int NuSpecialExistsFn(void *sp);

struct List00656910 {
  char pad1;
  u8 flags0 : 2;
  u8 pad0 : 6;
  char count2;
  char count3;
  char pad4[4];
  Special00656990 a[16];
  struct {
    u8 b0;
    char pad1[7];
    Special00656990 sp;
    char pad14[4];
  } b[16];
  char pad[0x3d0 - 0xc8 - 0x18 * 16];
  f32 f3d0;
  void Reset();
};

struct MtlFlags;
extern "C" void NuMtlDestroy(MtlFlags *material);
struct MtlPair006567a0 {
  char pad0[0x3dc];
  MtlFlags *a;
  MtlFlags *b;
  void Destroy();
};

// FUNCTION: LEGOBATMAN 0x006567a0
void MtlPair006567a0::Destroy() {
  if (b) {
    NuMtlDestroy(b);
  }
  if (a) {
    NuMtlDestroy(a);
  }
}

struct NUMTL_P;
extern "C" NUMTL_P *NuMtlCreate(int n);
extern "C" void NuMtlUpdate(NUMTL_P *mtl);
extern "C" void NuMemCpy(void *dst, const void *src, u32 n);
extern "C" void *memset(void *, int, unsigned);
extern char *g_defaultMtl29edb64;

struct NUMTL_P {
  char pad0[0x40];
  u32 flags;
  char pad1[0x54 - 0x44];
  u32 col[3];
  char pad2[0x70 - 0x60];
  f32 f70;
};

struct Lightning006567d0 {
  char b0;
  u8 flags1;
  char b2;
  char b3;
  u32 d4;
  char pad8[0xc0];
  char padc8[0x308];
  f32 f3d0;
  char pad3d4[8];
  NUMTL_P *m3dc;
  NUMTL_P *m3e0;
  void Init(u32 r, u32 g, u32 b);
};

// STUB: LEGOBATMAN 0x006567d0
void Lightning006567d0::Init(u32 r, u32 g, u32 b) {
  f32 v[3];
  f3d0 = 0.0f;
  b0 = 0;
  flags1 = (flags1 & 0xe0) | 0x20;
  b2 = 0;
  d4 = 0;
  b3 = 0;
  memset(pad8, 0, 0xc0);
  memset(padc8, 0, 0x300);
  v[0] = 0.25f;
  v[1] = 0.25f;
  v[2] = 0.25f;
  m3dc = NuMtlCreate(1);
  m3e0 = NuMtlCreate(1);
  NuMemCpy((char *)m3dc + 0x40, g_defaultMtl29edb64 + 0x40, 8);
  NuMemCpy((char *)m3e0 + 0x40, g_defaultMtl29edb64 + 0x40, 8);
  m3dc->flags = (m3dc->flags & 0xfffffff2) | 2;
  m3dc->f70 = 0.0f;
  m3dc->col[0] = r;
  m3dc->col[1] = g;
  m3dc->col[2] = b;
  NuMtlUpdate(m3dc);
  m3e0->flags = (m3e0->flags & 0xfffffff3) | 3;
  m3e0->f70 = 0.0f;
  m3e0->col[0] = r;
  m3e0->col[1] = g;
  m3e0->col[2] = b;
  NuMtlUpdate(m3e0);
}

// FUNCTION: LEGOBATMAN 0x00656910
void List00656910::Reset() {
  i32 i;
  flags0 = 0;
  f3d0 = 0.0f;
  pad1 = 0;
  for (i = 0; i < count2; i++) {
    NuSpecialSetVisibility(&a[i], 0);
  }
  for (i = 0; i < count3; i++) {
    b[i].b0 = 0;
    if (NuSpecialExistsFn(&b[i].sp)) {
      NuSpecialSetVisibility(&b[i].sp, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00656990
void SpecialList00656990::AddHidden(World00656990 *world, char *name) {
  if (count < 16) {
    NuSpecialFind(world->scn140, &specials[count], name, 0);
    NuSpecialSetVisibility(&specials[count], 0);
    count++;
  }
}

struct NUFPAR;
struct WORLDINFO {
  char pad0[0x53b4];
  SpecialList00656990 *hidden;
};
extern "C" int NuFParGetWord(NUFPAR *parser);
WORLDINFO *WorldInfo_CurrentlyLoading(void);

struct ParserView {
  char pad0[0x910];
  char *name;
};

struct Obj00656ba0 {
  char pad0[1];
  u8 f0 : 1;
  u8 f1 : 1;
  u8 f2 : 1;
  u8 f3 : 1;
  u8 f4 : 1;
  u8 f5 : 1;
  u8 f6 : 2;
  char pad2[0x3d0 - 2];
  f32 f3d0;
  f32 f3d4;

  void Set(i32 unused, i32 randomise, i32 flag);
};
extern "C" f32 NuRandFloat(void);
extern i32 g_unk00967214;

struct Entry00656a10 {
  void *id;
  Special00656990 sp;
  u32 pad[2];
};

struct List00656a10 {
  char pad0[3];
  char count;
  char pad1[0xc8];
  Entry00656a10 e[32];

  int Add(void *id, Special00656990 *sp);
};

// FUNCTION: LEGOBATMAN 0x00656a10
int List00656a10::Add(void *id, Special00656990 *sp) {
  if (count >= 32) {
    return 0;
  }
  e[count].id = id;
  e[count].sp = *sp;
  NuSpecialSetVisibility(sp, 0);
  count += 1;
  return 1;
}

extern i32 g_unk00967214;
float NuRandFloat(void);

struct ParticleView {
  u8 b0;
  u8 flags;
  char pad2[0x3c6];
  f32 f3c8;
  char pad3cc[4];
  f32 f3d0;
  f32 f3d4;
  f32 f3d8;
  void Init(i32 flag, i32 bit);
  void Update();
};

struct Pick00656a70 {
  char pad0[2];
  char n;
  char pad3[5];
  char slots[1][12];
  char *Pick();
};

// FUNCTION: LEGOBATMAN 0x00656a70
char *Pick00656a70::Pick() {
  if (n == 0)
    return 0;
  return slots[(int)(NuRandFloat() * n)];
}

// FUNCTION: LEGOBATMAN 0x00656b10
void ParticleView::Init(i32 flag, i32 bit) {
  g_unk00967214 = 1;
  u8 r = (u8)(NuRandFloat() * -3.0);
  flags |= 1;
  b0 = (u8)(3 - r);
  if (flag != 0) {
    f32 v = (f32)(NuRandFloat() + 1.5);
    flags |= 8;
    f3d0 = v;
    f3d4 = v;
  }
  flags = (flags & 0xdb) | ((bit & 1) << 5);
}

// FUNCTION: LEGOBATMAN 0x00656ba0
void Obj00656ba0::Set(i32 unused, i32 randomise, i32 flag) {
  f0 = 1;
  g_unk00967214 = 1;
  if (randomise) {
    f32 r = (f32)(NuRandFloat() + 3.5);
    f3 = 1;
    f3d0 = r;
    f3d4 = r;
  }
  f2 = 0;
  f5 = flag;
}

extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00656c50
void ParticleView::Update() {
  if ((flags & 0x10) && b0 == 0) {
    if (f3c8 <= 0.0f && f3d0 <= 0.0f) {
      if (f3d8 <= 0.0f) {
        f3d8 = (f32)(NuRandFloat() * 10.0 + 5.0);
      } else {
        f32 t = f3d8 - FRAMETIME;
        f3d8 = t;
        if (t <= 0.0f) {
          Init(0, 0);
        }
      }
    }
  }
}

struct World00656ce0Inner {
  char pad0[4];
  char *p4;
};
struct World00656ce0List {
  World00656ce0Inner **items;
  i32 count;
};
struct World00656ce0 {
  char pad0[0x2af0];
  World00656ce0List *list;
};
World00656ce0 *WorldInfo_CurrentlyActive(void);

struct Obj00656ce0 {
  char pad0[3];
  char count;
  Special00656990 *cur;
  char pad8[0xc8 - 8];
  struct {
    u8 on;
    char pad1[3];
    i32 value;
    Special00656990 sp;
    char pad14[4];
  } e[16];
  char pad248[0x3c8 - 0xc8 - 0x18 * 16];
  f32 f3c8;
  f32 f3cc;
  void Trigger();
};

// FUNCTION: LEGOBATMAN 0x00656ce0
void Obj00656ce0::Trigger() {
  World00656ce0List *list = WorldInfo_CurrentlyActive()->list;
  if (list != 0) {
    i32 n = list->count;
    i32 i = 0;
    if (n > 0) {
      World00656ce0Inner **pp = list->items;
      World00656ce0Inner *w;
      do {
        w = *pp;
        if (w->p4 != 0 && (w->p4[0x88] & 2))
          break;
        i++;
        pp++;
      } while (i < n);
      for (i32 j = 0; j < count; j++) {
        if (e[j].on == 0 && *(f32 *)(w->p4 + 0x90) >= (f32)e[j].value) {
          if (NuSpecialExistsFn(&e[j].sp))
            cur = &e[j].sp;
          NuSpecialSetVisibility(cur, 1);
          e[j].on = 1;
          f3c8 = 0.1f;
          NuRandFloat();
          f3cc = f3c8 - 0.0001f;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00657120
void ParseHiddenSpecial(ParserView *parser) {
  if (NuFParGetWord((NUFPAR *)parser)) {
    WorldInfo_CurrentlyLoading()->hidden->AddHidden(
        (World00656990 *)WorldInfo_CurrentlyLoading(), parser->name);
  }
}
