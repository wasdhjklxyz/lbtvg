// batman/, file unknown: inline virtuals of the level-object classes,
// emitted between 0x4f6c80 and 0x4f7530 (before LoadPerm2).

#include "../gameapi/cutscene/cutscene_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include <string.h>

struct SpecialSlot {
  u32 v[3];
};
extern void *g_unk009ccedc;
extern SpecialSlot g_unk009ccee0[2];
extern char g_unk009440e8[2][0x20];
extern "C" int NuSpecialFind(void *scene, SpecialSlot *out, char *name,
                             int flag);

struct SpecialE {
  f32 f0, f1, f2, pad0c, f4, f5, f6, pad1c;
  i32 i20;
  f32 f24;
  i32 i28, i2c, i30, i34, i38;
  f32 f3c;
  i32 i40;
  char pad44[0xc];
};
struct SpecialInit {
  char pad0[0x10];
  SpecialE e[16];
  char pad510[4];
  f32 f514, f518, f51c, f520, f524, f528, f52c, f530, f534, f538, f53c, f540,
      f544;
  void Init();
};
extern f32 g_unk008515b0, g_unk00851108, g_unk0085d410, g_unk0085d418,
    g_unk0085d41c, g_unk00859ad4, g_unk00944260;

struct ClearView2 {
  i32 i0;
  char pad4[8];
  char a[0x22c];
  char pad238[0x258 - 0x238];
  char b[0x22c];
  i32 i484;
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x004f4470
void ClearView2::Clear() {
  memset(b, 0, 0x22c);
  i0 = 0;
  i484 = 0;
  memset(a, 0, 0x22c);
}

// STUB: LEGOBATMAN 0x004f4540
void SpecialInit::Init() {
  f32 zero = 0.0f;
  f32 twenty = 20.0f;
  f32 one = 1.0f;
  SpecialE *p = e;
  i32 i = 15;
  do {
    p->i20 = 0;
    p->f2 = zero;
    p->i28 = 0;
    p->f1 = zero;
    p->i2c = -1;
    p->f0 = zero;
    p->i30 = 0;
    p->f6 = zero;
    p->i34 = 0;
    p->f5 = zero;
    p->i38 = -1;
    p->f4 = zero;
    p->i40 = 0;
    p->f24 = twenty;
    p->f3c = one;
    p++;
  } while (--i >= 0);
  f518 = g_unk0085d41c;
  f51c = g_unk0085d418;
  f520 = g_unk00851108;
  f524 = g_unk0085d410;
  f514 = one;
  f528 = g_unk00944260;
  f52c = g_unk00859ad4;
  f530 = one;
  f540 = one;
  f534 = zero;
  f538 = zero;
  f53c = zero;
  f544 = zero;
}

// FUNCTION: LEGOBATMAN 0x004f4650
void ClearSpecialSlots(void) {
  g_unk009ccee0[0].v[0] = 0;
  g_unk009ccee0[0].v[1] = 0;
  g_unk009ccee0[0].v[2] = 0;
  g_unk009ccee0[1].v[0] = 0;
  g_unk009ccee0[1].v[1] = 0;
  g_unk009ccee0[1].v[2] = 0;
}

extern char g_unk0094409c[];
extern "C" void *_NuGScnRead(u32 *p, i32 a, char *name);

// FUNCTION: LEGOBATMAN 0x004f4680
i32 FUN_004f4680(u32 *p, i32 a) {
  *p = (*p + 3) & ~3;
  void *s = _NuGScnRead(p, a, g_unk0094409c);
  g_unk009ccedc = s;
  return s != 0;
}

// STUB: LEGOBATMAN 0x004f46c0
void FindSpecialSlots(void) {
  i32 name = (i32)g_unk009440e8;
  SpecialSlot *out = g_unk009ccee0;
  void *scene = g_unk009ccedc;
  for (; name < (i32)g_unk009440e8 + 0x40; name += 0x20, out++) {
    out->v[0] = 0;
    out->v[1] = 0;
    out->v[2] = 0;
    if (scene != 0) {
      NuSpecialFind(scene, out, (char *)name, 1);
      scene = g_unk009ccedc;
    }
  }
}

struct SpecialMtx {
  u32 v[16];
};
extern void *g_unk009cd0c8;
extern char g_unk00944078[];
extern "C" SpecialMtx *NuSpecialGetDrawMtx(SpecialSlot *sp);

struct Unk4f4ea0Game {
  char pad0[0x10];
  u8 f10;
};
struct Unk4f4ea0Cam {
  char pad0[0x48];
  f32 f48;
};
extern Unk4f4ea0Game *g_unk009c59cc;
extern u32 g_unk0094c070;
extern Unk4f4ea0Cam *pNuCam;
extern f32 g_unk009d0f00;

extern void FUN_007325c0(void *);

// FUNCTION: LEGOBATMAN 0x004f4e40
void FUN_004f4e40() {
  if (g_unk009ccedc != 0) {
    FUN_007325c0(g_unk009ccedc);
    g_unk009ccedc = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004f4ea0
void FUN_004f4ea0() {
  if (g_unk009c59cc->f10 != 0) {
    f32 r;
    switch (g_unk0094c070) {
    case 1:
      r = 16.0f / 9.0f;
      break;
    case 2:
      r = 1.6f;
      break;
    case 3:
      r = g_unk009d0f00;
      break;
    case 0:
      r = 4.0f / 3.0f;
      break;
    default:
      r = 4.0f / 3.0f;
      break;
    }
    pNuCam->f48 = 1.0f / r;
  } else {
    pNuCam->f48 = 0.75f;
  }
}

struct Unk4f5000Tbl {
  char pad0[8];
  const char *name;
  int pad0c;
};
extern Unk4f5000Tbl g_unk00944158[4];
void Unk_004f4330(char *name);

struct Unk4f5000Ent {
  char pad0[0x40];
  char *name; // 0x40
  char pad44[0x50 - 0x44];
  Unk4f5000Tbl *tbl; // 0x50
  i32 f54;
  char pad58[0x5c - 0x58];
  u8 f5c;
  char pad5d;
  u8 f5e;
  char pad5f;
  u8 f60;
  char pad61[0x64 - 0x61];
};
struct Unk4f5000List {
  Unk4f5000Ent *base;
  u16 count;
};
struct Unk4f5000Obj {
  char pad0[0x18];
  Unk4f5000List *list;
  i32 *p1c;
};

// STUB: LEGOBATMAN 0x004f5000
void Unk4f5000(Unk4f5000Obj *obj) {
  Unk4f5000List *list = obj->list;
  i32 i = 0;
  i32 off;
  for (off = 0; i < list->count; i++) {
    Unk4f5000Ent *e = (Unk4f5000Ent *)((char *)list->base + off);
    Unk4f5000Tbl *found;
    const char **p = &g_unk00944158[0].name;
    char *name;
    i32 j = 0;
    e->f5c |= 2;
    name = e->name;
    for (; (i32)p < (i32)&g_unk00944158[4].name; p += 4, j++) {
      if (NuStrICmp(name, *(const char **)((char *)p - 8 + 8)) == 0) {
        found = &g_unk00944158[j];
        goto have;
      }
    }
    found = 0;
  have:
    e->tbl = found;
    if (found == 0)
      Unk_004f4330(e->name);
    i32 *pp = obj->p1c;
    if (e->f5e != 0 && e->f54 < 0xff) {
      e->f60 = (u8)e->f54;
      e->f54 = e->f54 * 0x64 + *pp;
    } else {
      e->f60 = 0xff;
    }
    off += 0x64;
  }
}

extern void *g_unk009cd0c0;
extern void FUN_004f5d40();

extern void Legal_GetName(char *buf);

struct BatIdentChar {
  void *result;
  char *dir;
  char *file;
  int pad;
};
extern int g_unk00944150;
extern BatIdentChar g_unk00944158b[4];
extern int g_unk009cd0b8;
extern void *g_unk009ccf08;
extern void *g_unk009ccf0c;
extern void *g_unk009ccefc;
extern void *g_unk009ccf00;
extern f32 g_unk009cd078, g_unk009cd07c, g_unk009cd080, g_unk009cd084;
extern f32 g_unk009cd088, g_unk009cd08c, g_unk009cd090, g_unk009cd094;
extern u8 g_unk009cd098, g_unk009cd099;
extern f32 g_unk009ccf68, g_unk009ccf64, g_unk009ccf60;
extern f32 g_unk00a95fe4;
extern i32 g_unk009cd0a0;
extern f32 g_unk009cd0bc;
extern void *g_unk009ccef8;
void *FUN_006ce9a0(const char *name, u32 *p, void **end, int flag);
void *FUN_00732530(char *name, u32 *p, void *end);
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra_scene, i32 page);
void *FUN_006ceef0(void *asset, int a, int b, const char *name, u32 *p, int c,
                   int d);
void *FUN_0058bd60(const char *name, u32 *p, void *end);
void *edrtlBurnoutLoad(const char *name, u32 *p, void *end);

struct bgprocinfo_s;
extern u32 g_permbufferPtr;
// STUB: LEGOBATMAN 0x004f5440
void LoadPermData(bgprocinfo_s *arg) {
  u32 *p = &g_permbufferPtr;
  void *end = arg;
  char buf[0x7c];
  if (g_unk00944150 != 0) {
    g_unk009cd0b8 = 1;
    *p = (*p + 3) & ~3;
    g_unk009ccf08 = FUN_006ce9a0("cut\\ident\\batident.cu2", p, &end, 0);
    if (g_unk009ccf08 == 0) {
      g_unk00944150 = 0;
    } else {
      g_unk009cd0b8 = 2;
      for (BatIdentChar *c = g_unk00944158b; c < &g_unk00944158b[4]; c++) {
        *p = (*p + 3) & ~3;
        NuStrCpy(buf, "chars\\");
        NuStrCat(buf, c->dir);
        NuStrCat(buf, "\\");
        NuStrCat(buf, c->file);
        NuStrCat(buf, ".ghg");
        c->result = FUN_00732530(buf, p, end);
      }
      *p = (*p + 3) & ~3;
      g_unk009cd0b8 = 3;
      void *scn = _NuGScnRead(p, (i32)end,
                              "levels\\ttbatident\\ttbatident\\ttbatident.gsc");
      g_unk009ccef8 = scn;
      NuGCutSceneFixUp(g_unk009ccf08, scn, 0, -1);
      g_unk009ccf0c = FUN_006ceef0(g_unk009ccf08, 0, 0, "ttbatident", p, 0, 0);
      if (g_unk009ccf0c == 0) {
        g_unk00944150 = 0;
      } else {
        g_unk009cd0b8 = 4;
        g_unk009ccefc = FUN_0058bd60(
            "levels\\ttbatident\\ttbatident\\ttbatident.rtl", p, end);
        g_unk009ccf00 = edrtlBurnoutLoad(
            "levels\\ttbatident\\ttbatident\\ttbatident.bur", p, end);
        g_unk009cd078 = 775.0f;
        g_unk009cd07c = 790.0f;
        g_unk009cd098 = 0;
        g_unk009cd099 = 0;
        g_unk009cd080 = 800.0f;
        g_unk009cd0b8 = 5;
        g_unk009cd084 = 815.0f;
        g_unk009cd088 = 0.0f;
        g_unk009cd08c = 0.0f;
        g_unk009cd090 = 0.0f;
        g_unk009cd094 = 0.0f;
        g_unk009ccf68 = 30.0f;
        *(f32 *)((char *)g_unk009ccf0c + 0x98) = g_unk00a95fe4 * 30.0;
        *(u32 *)((char *)g_unk009ccf0c + 0x88) &= ~8u;
        g_unk009ccf64 = 0.0f;
        g_unk009ccf60 = 0.0f;
        g_unk009cd0a0 = -1;
        g_unk00ad7555 = 0;
      }
    }
  }
  if (g_unk00944150 == 0) {
    g_unk009cd0bc = 999.999f;
  }
}

// STUB: LEGOBATMAN 0x004f6080
static int FUN_004f6080(SpecialMtx *mtx, SpecialSlot *out) {
  char name[0x34];
  out->v[0] = 0;
  out->v[1] = 0;
  out->v[2] = 0;
  if (g_unk009cd0c0 != 0) {
    Legal_GetName(name);
    if (NuSpecialFind(g_unk009cd0c0, out, name, 1) != 0) {
      *mtx = *NuSpecialGetDrawMtx(out);
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6130
void FUN_004f6130() {
  if (g_unk009cd0c0 != 0) {
    FUN_007325c0(g_unk009cd0c0);
    g_unk009cd0c0 = 0;
  }
  if (g_unk009ccedc != 0) {
    FUN_007325c0(g_unk009ccedc);
    g_unk009ccedc = 0;
  }
  FUN_004f5d40();
}

struct Slot944158 {
  void *p;
  char pad[12];
};
extern Slot944158 g_slots944158[4];
extern void *g_unk009ccef8;
extern void FUN_00732690(void *);

// FUNCTION: LEGOBATMAN 0x004f5d40
void FUN_004f5d40() {
  Slot944158 *s = g_slots944158;
  do {
    if (s->p != 0)
      FUN_00732690(s->p);
    s++;
  } while ((i32)s < (i32)(g_slots944158 + 4));
  if (g_unk009ccef8 != 0) {
    FUN_007325c0(g_unk009ccef8);
    g_unk009ccef8 = 0;
  }
}

// STUB: LEGOBATMAN 0x004f6180
static int FindSpecialMtx_004f6180(SpecialSlot *out, SpecialMtx *mtx) {
  out->v[0] = 0;
  out->v[1] = 0;
  out->v[2] = 0;
  if (g_unk009cd0c8 != 0 &&
      NuSpecialFind(g_unk009cd0c8, out, g_unk00944078, 1) != 0) {
    *mtx = *NuSpecialGetDrawMtx(out);
    return 1;
  }
  return 0;
}

struct nugscn_s;
nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
extern variptr_u things_buffer;
extern variptr_u things_buffer_end;
extern nugscn_s *g_unk00a958b4;
extern char *g_unk00940f38;
extern char *g_unk0093837c;

// FUNCTION: LEGOBATMAN 0x004f67d0
void LoadPermLoadSaveIconScene(void) {
  if (g_unk009c5a04 != 0) {
    g_unk0093837c = g_unk00940f38;
    g_unk00a958b4 =
        NuGScnRead(&things_buffer, things_buffer_end, "stuff\\pc_bits.gsc");
  } else {
    g_unk00a958b4 =
        NuGScnRead(&things_buffer, things_buffer_end, "stuff\\save_icon.gsc");
  }
}

// FUNCTION: LEGOBATMAN 0x004f6840
int Ret6_004f6840() { return 6; }

// FUNCTION: LEGOBATMAN 0x004f6850
int Ret6_004f6850() { return 6; }

extern f32 g_unk00944148;
extern f32 g_unk0094414c;

extern i32 g_unk00a97ce8;
void FUN_0071af80(i32 a, i32 b, i32 c, i32 d, u32 e, i32 f);

// FUNCTION: LEGOBATMAN 0x004f6860
void FUN_004f6860(i32 unused, i32 unused2, f32 v) {
  u32 c = ((u32)(i32)(v * 100.0) << 24) | 0xffffff;
  FUN_0071af80(0, 0, 0x2800, 0xe20, c, g_unk00a97ce8);
}

// FUNCTION: LEGOBATMAN 0x004f6970
f32 FUN_004f6970(f32 t, f32 a) {
  if (t > 0.0f) {
    f32 total = g_unk00944148 + (g_unk00944148 + a) + g_unk0094414c;
    if (total > t) {
      if (t < g_unk00944148)
        return t / g_unk00944148;
      f32 u = g_unk00944148 + a;
      if (u > t)
        return 1.0f;
      f32 v = u + g_unk00944148;
      if (v > t)
        return 1.0f - (t - u) / (v - u);
    }
  }
  return 0.0f;
}

struct Unk4f6a50 {
  int f0, f4, f8;
  char b0[0x22c];
  char pad238[8];
  int f240, f244, f248, f24c, f250;
  char f254;
  char pad255[3];
  char b258[0x22c];
  int f484;
  Unk4f6a50 *FUN_004f6a50();
};
// FUNCTION: LEGOBATMAN 0x004f6a50
Unk4f6a50 *Unk4f6a50::FUN_004f6a50() {
  f240 = 0;
  f244 = 0;
  f24c = 0;
  f250 = 0;
  f4 = 0;
  f8 = 0;
  f254 = 0;
  memset(b258, 0, 0x22c);
  f0 = 0;
  f484 = 0;
  memset(b0, 0, 0x22c);
  return this;
}

struct Unk4f6ad0 {
  int f0, f4, f8;
  char b0[0x22c];
  int f238, f23c, f240, f244, f248, f24c, f250;
  char f254;
  char pad255[3];
  char b258[0x22c];
  int f484;
  void FUN_004f6ad0(int *cursor, int unused, int size);
};
// STUB: LEGOBATMAN 0x004f6ad0
void Unk4f6ad0::FUN_004f6ad0(int *cursor, int unused, int size) {
  *cursor = (*cursor + 0xf) & ~0xf;
  f238 = *cursor;
  *cursor += size;
  int *a = &f238;
  int *b = &f23c;
  int v = *cursor;
  f240 = (int)a;
  *b = v;
  f244 = (int)b;
  f24c = 0;
  f250 = v - *a;
  f4 = 0;
  f8 = 0;
  f254 = 0;
  f248 = 0;
  memset(b258, 0, 0x22c);
  f0 = 0;
  f484 = 0;
  memset(b0, 0, 0x22c);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004f6c10
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004f4340
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f4400
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f4420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// The Mac names end in A: windows.h maps GetClassName to GetClassNameA.

struct WORLDINFO_s;
union variptr_u;

extern "C" f32 NuFsqrt(f32 f);

// Mac: class VuVec (16 bytes, the display corners and axes).
struct VuVec {
  f32 x, y, z, w;
  f32 LengthSq() const { return x * x + y * y + z * z; }
  f32 Length() const { return NuFsqrt(LengthSq()); }
};

// Mac: WorldMapInfo (0x554 bytes on both), constructed in WorldMapBase.
struct WorldMapInfo {
  WorldMapInfo();
  u8 pad000[0x528];
  f32 pointer_radius; // 0x528
  u8 pad52c[0x554 - 0x52c];
};

// Slot order from the PC vtable at 0x0085d75c; names of the inline ones from
// the Mac emission order (ActivateLevel, GetDoesLevelLoadRender,
// GetUsesStrobePattern, GetUsesWhiteNoise, GetUsesInterlacePattern,
// GetUsesOverlayTexture, RenderWhenPaused, IsCameraTarget, IsInteractiveMode,
// LoadSettings, GetTextScaleMultiplier, IsCameraTransitioning), which the PC
// emission order follows.
class InteractiveDisplay {
public:
  InteractiveDisplay();
  char *Unk004f7000();
  i32 Unk004f6d40() const;
  f32 Unk005c6270() const;

  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Vfn10();                                                    // 10
  virtual void Vfn11();                                                    // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual f32 GetDisplayAspectRatio() const;                               // 17
  virtual void LoadSettings(char *name);                                   // 18
  virtual f32 GetTextScaleMultiplier() const;                              // 19
  virtual void Vfn20();                                                    // 20
  virtual i32 IsCameraTransitioning() const;                               // 21

  u8 pad004[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  u8 pad090[0x1c0 - 0x90];
  VuVec v1c0; // 0x1c0
  VuVec v1d0; // 0x1d0
  u8 pad1e0[0x220 - 0x1e0];
  f32 f220; // 0x220
  u8 pad224[0x228 - 0x224];
  i32 i228; // 0x228
  u8 pad22c[0x230 - 0x22c];
  i32 i230; // 0x230
  f32 f234; // 0x234
  u8 pad238[0x338 - 0x238];
  f32 transition; // 0x338
};

// vtable 0x0085d7e4: overrides slots 8 and 16, adds 22..24.
class WorldMapBase : public InteractiveDisplay {
public:
  WorldMapBase();
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 IsInteractiveMode() const;
  virtual char *GetPointerSpecialName(WORLDINFO_s *world, i32 pointer) const;
  virtual f32 GetPointerRadiusWithMaxScale() const;
  virtual f32 GetPointerRadiusWithScale() const;

  f32 Unk004f6fb0() const;
  i32 Unk004f7070() const;

  u8 pad33c[0x340 - 0x33c];
  i32 i340; // 0x340
  i32 i344; // 0x344
  i32 mode; // 0x348, 1 = interactive, 2 = playback
  u8 pad34c[0x360 - 0x34c];
  WorldMapInfo info; // 0x360
  f32 f8b4;          // 0x8b4
};

// vtable 0x0085d874.
class WorldMap : public WorldMapBase {
public:
  WorldMap();
  virtual i32 GetDoesLevelLoadRender() const;
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 IsCameraTransitioning() const;
  virtual i32 IsCameraTarget() const;
  virtual f32 GetPointerRadiusWithMaxScale() const;
  virtual f32 GetPointerRadiusWithScale() const;
  virtual f32 GetTextScaleMultiplier() const;
  virtual i32 IsVisible() const;

  u8 pad8b8[0x984 - 0x8b8];
  f32 pointer_scale; // 0x984
  u8 pad988[0x990 - 0x988];
  i32 i990; // 0x990
};

// vtable 0x0085d96c.
class SecurityCamera : public InteractiveDisplay {
public:
  SecurityCamera();
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 IsCameraTarget() const;
  virtual i32 RenderWhenPaused() const;

  void InitializePerm(i32 type, variptr_u *buf, variptr_u *end);
  u8 pad33c[0x3ec - 0x33c];
  i32 kind; // 0x3ec
};

// vtable 0x0085d8f4: Mac inline order IsVillainMode, IsInteractiveMode,
// GetClassNameA, GetUsesWhiteNoise, GetUsesInterlacePattern,
// GetUsesOverlayTexture, (GetHighlightedMenuItemId), RenderWhenPaused,
// IsCameraTransitioning.
class ShopComputer : public InteractiveDisplay {
public:
  ShopComputer();
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 RenderWhenPaused() const;
  virtual i32 IsInteractiveMode() const;
  virtual i32 IsCameraTransitioning() const;
  virtual i32 IsVillainMode() const; // 22

  u8 pad33c[0x340 - 0x33c];
  i32 villain_mode; // 0x340
  u8 pad344[0x390 - 0x344];
  i32 f390;
  u8 pad394[0x3b0 - 0x394];
  i32 f3b0;
  u8 pad3b4[0x3b8 - 0x3b4];
  i32 f3b8;
  u8 pad3bc[0x3d8 - 0x3bc];
  i32 f3d8;
  u8 pad3dc[0x3e0 - 0x3dc];
  i32 f3e0;
  u8 pad3e4[0x400 - 0x3e4];
  i32 f400;
  u8 pad404[0x408 - 0x404];
  i32 f408;
  u8 pad40c[0x428 - 0x40c];
  i32 f428;
  u8 pad42c[0x430 - 0x42c];
  i32 f430;
  u8 pad434[0x450 - 0x434];
  i32 f450;
  u8 pad454[0x458 - 0x454];
  i32 f458;
  u8 pad45c[0x478 - 0x45c];
  i32 f478;
  u8 pad47c[0x480 - 0x47c];
  i32 f480;
  u8 pad484[0x4a0 - 0x484];
  i32 f4a0;
};

i32 GetMenuID();

// GLOBAL: LEGOBATMAN 0x009cf570
extern i32 g_unk009cf570; // security camera type the camera follows

char *NuStrIStr(char *str, const char *sub);

// vtable 0x0085d9f4: overrides slots 12 (ShouldUpdate) and 13 (IsVisible);
// the bodies are identical, the base vtable fixes which is which.
class LightFlickerOverlay : public InteractiveDisplay {
public:
  LightFlickerOverlay();
  i32 Unk004f74d0() const;
  virtual const char *GetClassNameA() const;
  virtual i32 IsVisible() const;
  virtual i32 ShouldUpdate() const;
};

// Raw view of WORLD->area (0x130) and its flags byte (0x7c).
struct LFO_AREADATA {
  u8 pad[0x7c];
  u8 flags; // 0x7c, 0x40 = lights flicker
};
struct LFO_WORLD {
  u8 pad[0x130];
  LFO_AREADATA *area; // 0x130
};

extern WORLDINFO_s *WORLD; // 0x00960894

// FUNCTION: LEGOBATMAN 0x004f6b80
InteractiveDisplay::InteractiveDisplay() {
  f220 = 1.0f;
  NuStrCpy(level_name, "");
  memset(transition_name, 0, sizeof(transition_name));
  f234 = 0.0f;
  i230 = 0;
}

// FUNCTION: LEGOBATMAN 0x004f6c80
void InteractiveDisplay::ActivateLevel(WORLDINFO_s *world) {}

// FUNCTION: LEGOBATMAN 0x004f6c90
i32 InteractiveDisplay::GetDoesLevelLoadRender() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6ca0
const char *InteractiveDisplay::GetClassNameA() const {
  return "InteractiveDisplay";
}

// FUNCTION: LEGOBATMAN 0x004f6cb0
i32 InteractiveDisplay::GetUsesStrobePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f6cc0
i32 InteractiveDisplay::GetUsesWhiteNoise() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6cd0
i32 InteractiveDisplay::GetUsesInterlacePattern() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6ce0
i32 InteractiveDisplay::GetUsesOverlayTexture() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6cf0
i32 InteractiveDisplay::RenderWhenPaused() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6d00
i32 InteractiveDisplay::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning())
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6d30
i32 InteractiveDisplay::IsInteractiveMode() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6d40
i32 InteractiveDisplay::Unk004f6d40() const { return i228; }

// FUNCTION: LEGOBATMAN 0x004f6d50
f32 InteractiveDisplay::GetDisplayAspectRatio() const {
  return v1d0.LengthSq() != 0.0f ? v1c0.Length() / v1d0.Length() : 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004f6e60
void InteractiveDisplay::LoadSettings(char *name) {}

// FUNCTION: LEGOBATMAN 0x004f6e70
f32 InteractiveDisplay::GetTextScaleMultiplier() const { return 4.5f; }

// FUNCTION: LEGOBATMAN 0x004f6e80
i32 InteractiveDisplay::IsCameraTransitioning() const {
  if (transition < 1.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6ea0
i32 InteractiveDisplay::ShouldUpdate() const {
  if (i228 && !NuStrICmp((char *)WORLD, level_name))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6ee0
WorldMapBase::WorldMapBase() {
  f8b4 = 0.0f;
  i344 = -1;
  i340 = 0;
}

// FUNCTION: LEGOBATMAN 0x004f6f70
const char *WorldMapBase::GetClassNameA() const { return "WorldMapBase"; }

// FUNCTION: LEGOBATMAN 0x004f6f80
i32 WorldMapBase::GetUsesInterlacePattern() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6f90
i32 WorldMapBase::IsInteractiveMode() const { return mode == 1; }

// FUNCTION: LEGOBATMAN 0x004f6fa0
char *WorldMapBase::GetPointerSpecialName(WORLDINFO_s *world,
                                          i32 pointer) const {
  return "";
}

// FUNCTION: LEGOBATMAN 0x004f6fb0
f32 WorldMapBase::Unk004f6fb0() const { return info.pointer_radius; }

// FUNCTION: LEGOBATMAN 0x004f6fc0
f32 WorldMapBase::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f6fd0
f32 WorldMapBase::GetPointerRadiusWithScale() const {
  return info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f6fe0
WorldMap::WorldMap() {}

// FUNCTION: LEGOBATMAN 0x004f7000
char *InteractiveDisplay::Unk004f7000() { return level_name; }

// FUNCTION: LEGOBATMAN 0x004f7010
i32 Unk004f7010() { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7020
i32 WorldMap::GetDoesLevelLoadRender() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7030
const char *WorldMap::GetClassNameA() const { return "WorldMap"; }

// FUNCTION: LEGOBATMAN 0x004f7040
i32 WorldMap::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7050
i32 WorldMap::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7060
i32 WorldMap::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7070
i32 WorldMapBase::Unk004f7070() const { return mode == 2; }

// FUNCTION: LEGOBATMAN 0x004f7080
i32 WorldMap::IsCameraTransitioning() const {
  if (transition < 1.0f && i990 == 0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f70b0
i32 WorldMap::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning() || mode == 2)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f70f0
f32 WorldMap::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius * 1.5f;
}

// FUNCTION: LEGOBATMAN 0x004f7110
f32 WorldMap::GetPointerRadiusWithScale() const {
  return pointer_scale * info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f7130
f32 WorldMap::GetTextScaleMultiplier() const {
  return NuStrIStr((char *)level_name, "batcave_f") ? 2.75f : 4.5f;
}

struct Unk00acb71c {
  u8 pad00[0x54];
  f32 f54; // 0x54
};

// GLOBAL: LEGOBATMAN 0x00acb71c
extern Unk00acb71c *g_unk00acb71c;

// FUNCTION: LEGOBATMAN 0x004f7170
i32 Unk004f7170() {
  if (g_unk00acb71c && g_unk00acb71c->f54 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f71a0
i32 WorldMap::IsVisible() const {
  if (g_unk00acb71c && g_unk00acb71c->f54 > 0.0f)
    return 0;
  if (InteractiveDisplay::IsVisible() &&
      (IsInteractiveMode() || mode == 2 || IsCameraTransitioning()))
    return 1;
  return 0;
}

// STUB: LEGOBATMAN 0x004f7210
ShopComputer::ShopComputer() : InteractiveDisplay() {
  f390 = 0;
  f3b0 = 0;
  f3b8 = 0;
  f3d8 = 0;
  f3e0 = 0;
  f400 = 0;
  f408 = 0;
  f428 = 0;
  f430 = 0;
  f450 = 0;
  f458 = 0;
  f478 = 0;
  f480 = 0;
  f4a0 = 0;
}

// FUNCTION: LEGOBATMAN 0x004f72e0
i32 ShopComputer::IsVillainMode() const { return villain_mode; }

// FUNCTION: LEGOBATMAN 0x004f72f0
i32 ShopComputer::IsInteractiveMode() const {
  if (GetMenuID() == 13 && Unk005c6270() < 3.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7330
const char *ShopComputer::GetClassNameA() const { return "ShopComputer"; }

// FUNCTION: LEGOBATMAN 0x004f7340
i32 ShopComputer::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7350
i32 ShopComputer::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7360
i32 ShopComputer::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7370
i32 ShopComputer::RenderWhenPaused() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7380
i32 ShopComputer::IsCameraTransitioning() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7390
SecurityCamera::SecurityCamera() {}

// FUNCTION: LEGOBATMAN 0x004f73f0
const char *SecurityCamera::GetClassNameA() const { return "SecurityCamera"; }

// FUNCTION: LEGOBATMAN 0x004f7400
i32 SecurityCamera::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7410
i32 SecurityCamera::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7420
i32 SecurityCamera::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7430
i32 SecurityCamera::IsCameraTarget() const { return g_unk009cf570 == kind; }

// FUNCTION: LEGOBATMAN 0x004f7450
i32 SecurityCamera::RenderWhenPaused() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7460
LightFlickerOverlay::LightFlickerOverlay() {}

// FUNCTION: LEGOBATMAN 0x004f74c0
const char *LightFlickerOverlay::GetClassNameA() const {
  return "LightFlickerOverlay";
}

// FUNCTION: LEGOBATMAN 0x004f74d0
i32 LightFlickerOverlay::Unk004f74d0() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7500
i32 LightFlickerOverlay::ShouldUpdate() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7530
i32 LightFlickerOverlay::IsVisible() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_004f6ca0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_004f6ca0(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

inline void *operator new(size_t, void *p) { return p; }
#define PERMPTR (*(u32 *)&things_buffer)
#define PERMALIGN (PERMPTR = (PERMPTR + 15) & ~15u)
class InteractiveDisplayManager {
public:
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static void AddDisplay(InteractiveDisplay *display);
};

// FUNCTION: LEGOBATMAN 0x004f7560
void LoadPerm2(void) {
  WorldMap *maps[6];
  ShopComputer *shops[2];
  SecurityCamera *cams[2];
  LightFlickerOverlay *flicker;
  i32 i;
  InteractiveDisplayManager::InitializePerm(&things_buffer, &things_buffer_end);
  for (i = 0; i < 6; i++) {
    PERMALIGN;
    maps[i] = new ((void *)PERMPTR) WorldMap();
    PERMPTR += 0x9f0;
  }
  maps[0]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero1.txt", &things_buffer,
      &things_buffer_end);
  maps[1]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero2.txt", &things_buffer,
      &things_buffer_end);
  maps[2]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero3.txt", &things_buffer,
      &things_buffer_end);
  maps[3]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain1.txt",
      &things_buffer, &things_buffer_end);
  maps[4]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain2.txt",
      &things_buffer, &things_buffer_end);
  maps[5]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain3.txt",
      &things_buffer, &things_buffer_end);
  for (i = 0; i < 6; i++)
    InteractiveDisplayManager::AddDisplay(maps[i]);
  for (i = 0; i < 2; i++) {
    PERMALIGN;
    shops[i] = new ((void *)PERMPTR) ShopComputer();
    PERMPTR += 0x520;
  }
  shops[0]->InitializePerm(
      "stuff\\interactivedisplay\\shopcomputer\\shopcomputer_hero.txt",
      &things_buffer, &things_buffer_end);
  shops[1]->InitializePerm(
      "stuff\\interactivedisplay\\shopcomputer\\shopcomputer_villain.txt",
      &things_buffer, &things_buffer_end);
  for (i = 0; i < 2; i++)
    InteractiveDisplayManager::AddDisplay(shops[i]);
  for (i = 0; i < 2; i++) {
    PERMALIGN;
    cams[i] = new ((void *)PERMPTR) SecurityCamera();
    PERMPTR += 0x410;
  }
  cams[0]->InitializePerm(1, &things_buffer, &things_buffer_end);
  cams[1]->InitializePerm(2, &things_buffer, &things_buffer_end);
  for (i = 0; i < 2; i++)
    InteractiveDisplayManager::AddDisplay(cams[i]);
  PERMALIGN;
  flicker = new ((void *)PERMPTR) LightFlickerOverlay();
  PERMPTR += 0x360;
  flicker->InitializePerm("", &things_buffer, &things_buffer_end);
  InteractiveDisplayManager::AddDisplay(flicker);
}
