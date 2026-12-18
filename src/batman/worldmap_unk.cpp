// batman/worldmap_unk.cpp: WorldMap (Mac WorldMap::*); file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00518430
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00518250
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00518270
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00518330
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00518350
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00518380
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005183b0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005183e0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00518410
static void NuVec4NormInline(f32 *out, f32 *v);

struct WORLDINFO_s;

extern "C" int NuSPrintf(char *buf, char *fmt, ...);
char *NuStrIStr(char *str, const char *sub);

struct nugscn_s;

// Raw view of numtl_s: only the field WorldMap resets.
struct WMMTL_s {
  u8 pad00[0x74];
  u16 u74; // 0x74
};

void NuMtlUpdate(WMMTL_s *mtl);
void NuGScnRemove(nugscn_s *scene);

// Mac WorldMapLocation, see src/batman/unk_00679840.cpp.
struct WMLOCATION_s {
  u8 pad00[0x20];
  void *area; // 0x20
  u8 pad24[0x30 - 0x24];
  i32 open;     // 0x30
  i32 complete; // 0x34
  u8 pad38[0x50 - 0x38];
};

// 0x14 bytes each; only the location pointer is evidenced.
struct WMBEACON_s {
  WMLOCATION_s *location; // 0x00
  f32 f4;                 // 0x04, ring position
  f32 f8;                 // 0x08
  f32 fc;                 // 0x0c
  i32 i10;                // 0x10
};

// Raw views for UpdatePlayerCharacterIcons.
struct WMCHARMODEL_s {
  u8 pad00[0xc];
  char *file; // 0x0c
  u8 pad10[0x16 - 0x10];
  i16 icon; // 0x16
};

struct WMPLAYER_s {
  u8 pad00[0x54];
  WMCHARMODEL_s *p54; // 0x54
};

struct WMCDATA_s {
  u8 pad00[0x16];
  i16 icon; // 0x16
  u8 pad18[0x48 - 0x18];
};

// GLOBAL: LEGOBATMAN 0x00ab3960
extern WMPLAYER_s *g_unk00ab3960[2];
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
// GLOBAL: LEGOBATMAN 0x00acb81c
extern WMCDATA_s *CDataList;
// GLOBAL: LEGOBATMAN 0x009c5870
extern i32 g_unk009c5870;
// GLOBAL: LEGOBATMAN 0x00acb6c8
extern i16 *g_unk00acb6c8;
// GLOBAL: LEGOBATMAN 0x00945e54
extern char *g_unk00945e54[]; // per-episode cutscene names

i32 GetMenuID();
i32 MenuHasParentWithId(i32 id);
void Hub_SetLevelSelectedCutscene(char *name);

class WorldMapBase {
public:
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
};

float NuRandFloat(void);

struct numtl_s;
class DynamicMaterialManager {
public:
  void *GetMaterial(char const *a, char const *b, int c);
  static i32 IsDynamicMaterial(numtl_s *mtl);
};

// GLOBAL: LEGOBATMAN 0x00ad2af8
extern DynamicMaterialManager g_dynamicMaterialManager;

struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" WMMTL_s *NuSpecialGetMtl(nuhspecial_s *special, int index);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

class HiresTextureManager {
public:
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;
};

struct numtl_s;
union variptr_u;
struct nuvec_s;

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
class InteractiveDisplay {
public:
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
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16

  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  void RenderStrobePattern();
  void RenderInterlacePattern();
  void RenderOverlay();
  void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
};

class WorldMap : public InteractiveDisplay {
public:
  char *GetPointerSpecialName(WORLDINFO_s *world, int pointer) const;
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  void RenderLocations();
  void RenderFadeLayer();
  void RenderSelectedLocationInfo();
  void RenderPointer();
  void Render();
  void UpdateOverallMode();
  i32 IsBeaconVisible(int index) const;
  void ToggleInteractive(int on, int instant); // WorldMapBase
  WMLOCATION_s *GetLocation(const void *area);
  void FUN_005c40b0(void *out, WMLOCATION_s *loc);
  void RenderTrueHeroInfo(f32 dt);

  u8 pad004[0x10 - 4];
  char level_name[0x40]; // 0x010, WorldMapBase
  u8 pad050[0x22c - 0x50];
  f32 depth; // 0x22c, InteractiveDisplay render depth
  u8 pad230[0x338 - 0x230];
  f32 f338; // 0x338
  u8 pad33c[0x344 - 0x33c];
  i32 episode_id; // 0x344, WorldMapBase
  i32 mode;       // 0x348, WorldMapBase
  u8 pad34c[0x360 - 0x34c];
  i32 current_location; // 0x360, WorldMapBase
  u8 pad364[0x370 - 0x364];
  WMLOCATION_s locations[0x10]; // 0x370, 0x50 each (count unproven)
  i32 location_count;           // 0x870
  u8 pad874[0x954 - 0x874];
  void *area954;      // 0x954
  nugscn_s *scene958; // 0x958
  u8 pad95c[0x980 - 0x95c];
  WMBEACON_s *beacons;  // 0x980
  f32 f984;             // 0x984
  f32 f988;             // 0x988
  f32 location_depth;   // 0x98c
  i32 i990;             // 0x990
  WMMTL_s *mtl994;      // 0x994, circle_a
  WMMTL_s *mtl998;      // 0x998
  WMMTL_s *mtl99c;      // 0x99c
  WMMTL_s *mtl9a0;      // 0x9a0
  WMMTL_s *mtl9a4;      // 0x9a4
  f32 f9a8;             // 0x9a8
  f32 f9ac;             // 0x9ac
  WMLOCATION_s *loc9b0; // 0x9b0
  i32 i9b4;             // 0x9b4
  f32 f9b8;             // 0x9b8
  i32 i9bc;             // 0x9bc
  nugscn_s *scene;      // 0x9c0
  void *icons[8];       // 0x9c4
};

// GLOBAL: LEGOBATMAN 0x009cf69c
extern char g_unk009cf69c[]; // shared name buffer

// Mac: class VuVec (16-byte aligned).
struct __declspec(align(16)) VuVec {
  f32 x, y, z, w;
  VuVec DividedBy(f32 s) const;
};

// FUNCTION: LEGOBATMAN 0x00518470
VuVec VuVec::DividedBy(f32 s) const {
  VuVec r;
  f32 inv = 1.0f / s;
  r.x = x * inv;
  r.y = y * inv;
  r.z = z * inv;
  return r;
}

struct ThisRet_00518560 {
  ThisRet_00518560 *Self();
};

struct Field20_00518530 {
  char pad0[0x20];
  int field20;
  bool Has20();
};

struct Depth_00518500 {
  char pad0[0x22c];
  f32 depth;
  void StepDepth();
};

// FUNCTION: LEGOBATMAN 0x00518500
void Depth_00518500::StepDepth() { depth = (f32)(depth - (f64)0.05f); }

// FUNCTION: LEGOBATMAN 0x00518530
bool Field20_00518530::Has20() { return field20 != 0; }

// FUNCTION: LEGOBATMAN 0x00518560
ThisRet_00518560 *ThisRet_00518560::Self() { return this; }

struct Field870_005185b0 {
  char pad0[0x870];
  int field870;
  int Get870();
};

// FUNCTION: LEGOBATMAN 0x005185b0
int Field870_005185b0::Get870() { return field870; }

extern "C" f32 NuFsqrt(f32 f);
extern VuVec g_unk00945ec0;

struct Color_00518630 {
  char pad0[0x890];
  f32 r;
  f32 g;
  f32 b;
  u32 Pack(u32 a);
};

// STUB: LEGOBATMAN 0x00518630
u32 Color_00518630::Pack(u32 a) {
  struct {
    f32 r, g, b;
  } c = {r, g, b};
  return (((((u32)(i32)(c.b * 255.0) & 0xff) | ((a & 0xff) << 8)) << 8 |
           ((u32)(i32)(c.g * 255.0) & 0xff))
          << 8) |
         ((u32)(i32)(c.r * 255.0) & 0xff);
}

f32 SeekValF(f32 current, f32 target, f32 rate);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
i32 GetMenuID();

// STUB: LEGOBATMAN 0x00519f60
void WorldMap::RenderTrueHeroInfo(f32 dt) {
  VuVec pos;
  f32 target;
  WMLOCATION_s *loc = GetLocation(area954);
  if ((i32)loc != i9b4) {
    if (loc != 0) {
      FUN_005c40b0(&pos, loc);
      GameAudio_PlaySfx(0xbf, &pos, 0, 0);
    } else if (loc9b0 != 0) {
      FUN_005c40b0(&pos, loc9b0);
      GameAudio_PlaySfx(0xc0, &pos, 0, 0);
    }
    i9b4 = (i32)loc;
  }
  loc9b0 = loc != 0 ? loc : loc9b0;
  if (loc != 0 && GetMenuID() != 0x13) {
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  f9ac = SeekValF(f9ac, target, (f32)(dt * 500.0));
  if (loc != 0) {
    target = 0.3f;
  } else {
    target = 1.0f;
  }
  f9b8 = SeekValF(f9b8, target, (f32)(dt * 250.0));
}

// FUNCTION: LEGOBATMAN 0x0051a0e0
VuVec FUN_0051a0e0(const VuVec &v, f32 s) {
  VuVec r = g_unk00945ec0;
  f32 q = v.y / v.x;
  f32 t = 1.0f + q * q * s * s;
  f32 u = t / (s * s);
  f32 w = 1.0f / u;
  r.x = NuFsqrt(w);
  if (v.x < 0.0f) {
    r.x = (f32)(r.x * -1.0);
  }
  r.y = r.x * q;
  return r;
}

struct WMSquareMtl {
  char pad0[0x54];
  f32 r, g, b;
};

struct WMSquare {
  char pad0[0x22c];
  f32 depth;
  char pad230[0x9d4 - 0x230];
  WMSquareMtl *mtl9d4;
  WMSquareMtl *mtl9d8;
  WMSquareMtl *mtl9dc;
  WMSquareMtl *mtl9e0;
  void RenderSquare(const VuVec &pos, f32 size, u32 *color, WMSquareMtl *mtl,
                    f32 depth);
  void FUN_0051ad50(const VuVec &pos, i32 alt, f32 alpha);
  void FUN_0051ab80(const VuVec &pos, i32 a, i32 b, f32 alpha);
};

extern const f64 g_unk00851438;
extern const f64 g_unk00850fd8;
extern f32 g_unk00945f28;

// STUB: LEGOBATMAN 0x0051ab80
void WMSquare::FUN_0051ab80(const VuVec &pos, i32 a, i32 b, f32 alpha) {
  volatile u8 d;
  volatile u8 al = (u8)(alpha * g_unk00851438);
  i32 sel = (a != 0 || b != 0);
  VuVec p = pos;
  WMSquareMtl *mtl = sel ? mtl9d8 : mtl9d4;
  if (mtl == 0)
    return;
  u8 bb = 0xff;
  d = bb;
  u8 g;
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  u8 c;
  if (!dyn) {
    bb = (u8)(mtl->r * g_unk00850fd8);
    g = (u8)(mtl->g * g_unk00850fd8);
    c = (u8)(mtl->b * g_unk00850fd8);
  } else {
    c = d;
    g = c;
  }
  u32 color = (((al << 8) | c) << 8 | g) << 8 | bb;
  RenderSquare(p, g_unk00945f28, &color, mtl, depth);
}

// STUB: LEGOBATMAN 0x0051ad50
void WMSquare::FUN_0051ad50(const VuVec &pos, i32 alt, f32 alpha) {
  u8 a = (u8)(alpha * g_unk00851438);
  VuVec p = pos;
  WMSquareMtl *mtl = alt ? mtl9e0 : mtl9dc;
  u8 b = 0xff;
  volatile u8 d = b;
  u8 g;
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  u8 c;
  if (mtl && !dyn) {
    b = (u8)(mtl->r * g_unk00850fd8);
    g = (u8)(mtl->g * g_unk00850fd8);
    c = (u8)(mtl->b * g_unk00850fd8);
  } else {
    c = d;
    g = c;
  }
  u32 color = (((a << 8) | c) << 8 | g) << 8 | b;
  RenderSquare(p, g_unk00945f28, &color, mtl, depth);
}

// FUNCTION: LEGOBATMAN 0x0051b2b0
void WorldMap::InitializeLevel(WORLDINFO_s *world) {
  ((WorldMapBase *)this)->InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    nuhspecial_s sp;
    mtl994 = 0;
    NuSpecialFind(scene958, &sp, "circle_a", 0);
    if (NuSpecialExistsFn(&sp))
      mtl994 = NuSpecialGetMtl(&sp, 0);
    if (mtl998 != 0) {
      mtl998->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_locations/map_location_outer",
          world);
      NuMtlUpdate(mtl998);
    }
    if (mtl99c != 0) {
      mtl99c->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_locations/map_location_inner",
          world);
      NuMtlUpdate(mtl99c);
    }
    if (mtl9a0 != 0) {
      mtl9a0->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_icons/rescue_no", world);
      NuMtlUpdate(mtl9a0);
    }
    if (mtl9a4 != 0) {
      mtl9a4->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_icons/rescue_yes", world);
      NuMtlUpdate(mtl9a4);
    }
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff\\interactivedisplay\\worldmap\\map_icons\\map_icons.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    char *names[8] = {"minkit_OFF",   "minikit_ON",   "bar_OFF",
                      "bar_ON",       "truehero_OFF", "truehero_ON",
                      "redBrick_OFF", "redBrick_ON"};
    if (scene != 0) {
      for (i32 i = 0; i < 8; i++)
        icons[i] = GetFirstSpecialMaterial(scene, names[i]);
    }
    f9ac = 0.0f;
    loc9b0 = &locations[1];
    i9bc = 0;
    f9b8 = 1.0f;
    f9a8 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0051b0e0
void WorldMap::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
  ((WorldMapBase *)this)->InitializePerm(name, buf, end);
  i32 count = location_count;
  beacons = (WMBEACON_s *)buf->void_ptr;
  buf->addr += count * sizeof(WMBEACON_s);
  for (i32 i = 0; i < count; i++) {
    f32 base = (f32)i / (f32)count;
    f32 pos = base + (NuRandFloat() - 0.5f) / (f32)count;
    WMBEACON_s *beacon = &beacons[i];
    beacon->location = &locations[i];
    beacon->i10 = 0;
    beacon->fc = 0.0f;
    beacon->f8 = 0.0f;
    beacon->f4 = pos;
  }
  f984 = 1.0f;
  f988 = 0.0f;
  location_depth = 0.0f;
  mtl994 = 0;
  mtl998 = (WMMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_locations/map_location_outer",
      level_name, 2);
  mtl99c = (WMMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_locations/map_location_inner",
      level_name, 2);
  mtl9a0 = (WMMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_icons/rescue_no", level_name, 3);
  mtl9a4 = (WMMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_icons/rescue_yes", level_name, 3);
  scene = 0;
  i9b4 = 0;
  f9ac = 0.0f;
  loc9b0 = &locations[1];
  f9b8 = 1.0f;
  f9a8 = 0.0f;
  i9bc = 0;
}

// FUNCTION: LEGOBATMAN 0x00518880
void WorldMap::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0)
    i9bc = 0;
}

// FUNCTION: LEGOBATMAN 0x005188b0
void WorldMap::DumpLevel(WORLDINFO_s *world) {
  ((WorldMapBase *)this)->DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    mode = 0;
    i990 = 0;
    if (mtl994 != 0)
      mtl994 = 0;
    if (mtl998 != 0) {
      mtl998->u74 = 0;
      NuMtlUpdate(mtl998);
    }
    if (mtl99c != 0) {
      mtl99c->u74 = 0;
      NuMtlUpdate(mtl99c);
    }
    if (mtl9a0 != 0) {
      mtl9a0->u74 = 0;
      NuMtlUpdate(mtl9a0);
    }
    if (mtl9a4 != 0) {
      mtl9a4->u74 = 0;
      NuMtlUpdate(mtl9a4);
    }
    if (scene != 0) {
      NuGScnRemove(scene);
      scene = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005189c0
void WorldMap::UpdateOverallMode() {
  if (g_unk009c5870 == 0 && GetMenuID() == 0x10 &&
      *g_unk00acb6c8 == episode_id) {
    if (!IsInteractiveMode()) {
      Hub_SetLevelSelectedCutscene(g_unk00945e54[episode_id]);
      ToggleInteractive(1, 0);
    }
    return;
  }
  if (MenuHasParentWithId(0x10) && *g_unk00acb6c8 == episode_id) {
    i990 = 1;
    mode = 2;
    return;
  }
  if (mode != 0)
    f338 = 0.0f;
  mode = 0;
  i990 = 0;
}

// FUNCTION: LEGOBATMAN 0x00518aa0
void UpdatePlayerCharacterIcons() {
  for (i32 i = 0; i < 2; i++) {
    if (g_unk00ab3960[i] && g_unk00ab3960[i]->p54 && PlayerID[i] >= 0 &&
        CDataList && NuStrIStr(g_unk00ab3960[i]->p54->file, "dummychar"))
      g_unk00ab3960[i]->p54->icon = CDataList[PlayerID[i]].icon;
  }
}

// STUB: LEGOBATMAN 0x00518b20
// orig computes the element address (lea) then loads [eax]; ours folds it
i32 WorldMap::IsBeaconVisible(int index) const {
  WMLOCATION_s *loc = beacons[index].location;
  if (loc->area == 0)
    return 0;
  if (index == current_location)
    return 0;
  if (loc->open || loc->complete)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00519370
char *WorldMap::GetPointerSpecialName(WORLDINFO_s *world, int pointer) const {
  char *suffix = "A";
  if (pointer == 1)
    suffix = "B";
  else if (pointer == 2)
    suffix = "C";
  if (NuStrIStr((char *)world, "batcave_f") != 0)
    NuSPrintf(g_unk009cf69c, "villain_pointer_%s", suffix);
  else
    NuSPrintf(g_unk009cf69c, "hero_pointer_%s", suffix);
  return g_unk009cf69c;
}

// FUNCTION: LEGOBATMAN 0x0051c580
void WorldMap::Render() {
  depth = 0.0f;
  depth += 0.05f;
  RenderBackground(0x66, 0x66, 0x66, 0);
  depth += 0.05f;
  RenderLocations();
  location_depth = depth;
  depth += 0.05f;
  RenderSelectedLocationInfo();
  depth += 0.05f;
  RenderPointer();
  depth += 0.05f;
  RenderFadeLayer();
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_worldmap_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_worldmap_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00518380(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00518410(f32 *v) { NuVec4NormInline(v, v + 4); }
