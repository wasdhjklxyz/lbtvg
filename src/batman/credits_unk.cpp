// batman/, file unknown: credits / titles scene (0x004a6c60..0x004aacb0).

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004a6270
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004a6330
static f32 NuCosApprox(i32 angle);

struct V3 {
  int x, y, z;
};
extern V3 g_credits_v[6];
void FUN_006eaf90(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5);
// STUB: LEGOBATMAN 0x004a6350
void FUN_004a6350(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5) {
  g_credits_v[0] = *a0;
  g_credits_v[1] = *a2;
  g_credits_v[2] = *a4;
  g_credits_v[3] = *a1;
  g_credits_v[4] = *a3;
  g_credits_v[5] = *a5;
  FUN_006eaf90(a0, a1, a2, a3, a4, a5);
}

// FUNCTION: LEGOBATMAN 0x004a6470
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Episode data entries indexed by WORLDINFO_s::i2974; bit 0 of +0x1b
// selects hero vs villain.
struct EDATA_s {
  u8 pad0[0x1b];
  u8 flags1b; // 0x1b
  u8 pad1[0x20 - 0x1c];
};

struct Unk_LastAData {
  u8 pad0[0x8e];
  char b8e; // 0x8e
};

// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EDATA_s *EDataList;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 EPISODECOUNT;
// GLOBAL: LEGOBATMAN 0x00aca558
extern Unk_LastAData *LastAData;

i32 qrand(void);

// GLOBAL: LEGOBATMAN 0x009ca3f0
extern nuhspecial_s Credits_Specials[];
// GLOBAL: LEGOBATMAN 0x009ca954
extern i32 Credits_SpecialCount;
// GLOBAL: LEGOBATMAN 0x00aca840
extern f32 g_unk_00aca840;
// GLOBAL: LEGOBATMAN 0x00aca844
extern f32 g_unk_00aca844;

void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

struct Unk4a64e0Entry {
  i16 id;
  u8 b2;
  u8 b3;
};
extern Unk4a64e0Entry g_unk009ca018[];
extern i32 g_unk009ca950;
extern i16 g_unk00ab36f8[];

// STUB: LEGOBATMAN 0x004a64e0
static i32 Unk_AddCreditEntry(i32 id, u8 flag) {
  i32 count;
  i32 i;
  if (id == -1) {
    return 0;
  }
  count = g_unk009ca950;
  if (count >= 0x30) {
    return 0;
  }
  if (count < 2) {
    g_unk00ab36f8[count] = (i16)id;
  }
  for (i = 0; i < count; i++) {
    if (g_unk009ca018[i].id == id) {
      return 0;
    }
  }
  g_unk009ca018[count].id = (i16)id;
  g_unk009ca018[count].b2 = 1;
  g_unk009ca018[count].b3 = flag;
  count++;
  g_unk009ca950 = count;
  g_unk009ca018[count].id = -1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004a6c60
void Credits_Init_Game(WORLDINFO_s *world) {
  char name[64];

  if (world->scn148 != 0 && world->i2974 != -1) {
    Credits_SpecialCount = 0;
    for (i32 j = 0; j < 3; j++) {
      for (i32 i = 0; i < 6; i++) {
        if (EDataList[world->i2974].flags1b & 1)
          NuSPrintf(name, "hero_%i", i + 1);
        else
          NuSPrintf(name, "villain_%i", i + 1);
        if (NuSpecialFind(world->scn148,
                          &Credits_Specials[Credits_SpecialCount], name,
                          1) != 0)
          NuSpecialSetVisibility(&Credits_Specials[Credits_SpecialCount], 0);
        Credits_SpecialCount++;
      }
    }
  }
  g_unk_00aca840 = g_unk_00aca844 = 0.0f;
}

struct SCENESPECIALPROGRESS {
  u32 a;
  u32 b;
};
struct SCENEPROGRESS {
  SCENESPECIALPROGRESS specials[1];
};

int NuSpecialGetNumSpecials(nugscn_s *scene);
int NuSpecialGetFirst(nugscn_s *scene, nuhspecial_s *special, int flags);
void NuSpecialGetNext(nuhspecial_s *special);
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

extern nuhspecial_s g_unk009ca300[];
extern f32 g_unk009ca25c;
extern f32 g_unk009ca260;
extern f32 g_unk00a96020;
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 GetMenuID();
i32 NuSpecialExistsFn(nuhspecial_s *special);

extern i32 Text_Language;
i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *dst, const char *src);

// STUB: LEGOBATMAN 0x004a6f40
static void Credits_TitlePath_004a6f40(char *dst) {
  char buf[0x40];
  NuStrCpy(dst, "levels\\titles\\");
  switch (Text_Language) {
  case 4:
    NuStrCpy(buf, "titles_french");
    break;
  case 5:
    NuStrCpy(buf, "titles_german");
    break;
  case 6:
    NuStrCpy(buf, "titles_italian");
    break;
  case 7:
    NuStrCpy(buf, "titles_spanish");
    break;
  case 8:
    NuStrCpy(buf, "titles_danish");
    break;
  default:
    if (Text_Language == 3)
      NuStrCpy(buf, "titles_us");
    else
      NuStrCpy(buf, "titles_uk");
    break;
  }
  NuStrCat(dst, buf);
}

// FUNCTION: LEGOBATMAN 0x004a7190
void Titles_Update(WORLDINFO_s *world) {
  if (NuSpecialExistsFn(&g_unk009ca300[0]) != 0) {
    i32 menu = GetMenuID();
    f32 target = (menu == -1 || menu == 0 || menu == 1) ? 1.0f : 0.0f;
    g_unk009ca25c = SeekLinearF(g_unk009ca25c, target, FRAMETIME + FRAMETIME);
  }
  g_unk009ca260 = SeekLinearF(g_unk009ca260, 1.0f, FRAMETIME + FRAMETIME);
  g_unk_00aca844 = (GetMenuID() == 0 && g_unk00a96020 >= 4.0f) ? 1.0f : 0.0f;
  g_unk_00aca840 =
      SeekLinearF(g_unk_00aca840, g_unk_00aca844, FRAMETIME + FRAMETIME);
}

struct UnkBitWorld {
  u8 pad0[0x2e7c];
  u32 bits[4]; // 0x2e7c
};
// FUNCTION: LEGOBATMAN 0x004a7560
i32 Unk_SetWorldFlagBit(UnkBitWorld *world, u32 index, i32 clear) {
  if (world != 0 && index < 0x80) {
    if (clear != 0)
      world->bits[index >> 5] &= ~(1 << (index & 0x1f));
    else
      world->bits[index >> 5] |= 1 << (index & 0x1f);
    return 1;
  }
  return 0;
}

extern u32 LevelProgressData;

void Particles_SetDebrisAlwaysOn(char *name, i32 on);

#include <string.h>
extern char g_credits_flags_9f7808[0x80];

// FUNCTION: LEGOBATMAN 0x004a75c0
void Credits_FillFlags(char *p) {
  if (p != NULL) {
    for (int i = 0; i < 0x80; i++) {
      g_credits_flags_9f7808[i] =
          (((u32 *)(p + 0x2e7c))[(u32)i >> 5] & (1u << (i & 0x1f))) == 0;
    }
  } else {
    memset(g_credits_flags_9f7808, 1, 0x80);
  }
}

// FUNCTION: LEGOBATMAN 0x004a7780
void CreditsClearDebris(char *obj) {
  if (obj) {
    char *p = obj + 0x2dbc;
    for (int i = 0; i < 12; i++) {
      if (*p) {
        Particles_SetDebrisAlwaysOn(p, 0);
      }
      p += 0x10;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004a77c0
void FUN_004a77c0(u32 *p) {
  *p = (*p + 0xf) & ~0xfU;
  LevelProgressData = *p;
  *p += 0x22ec0;
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, u32 alpha);
extern char g_unk00851578[];
extern f32 g_unk00963450;
extern f32 g_unk0096345c;
extern f32 g_unk0093faa4;

struct Unk4a7890Src {
  char pad0[0x24];
  f32 f24;
  f32 f28;
  f32 f2c;
  f32 f30;
};
struct Unk4a7890A {
  char pad0[0x134];
  char *p134;
};
i32 NuStrLen(const char *s);
i32 NuStrICmp(const char *a, const char *b);

extern const f32 g_unk00852224;
void GizmoSysClearLevelProgress(void *world, i32 progress_index);
void GameAnimSys_ClearProgressUnk00603b40(i32 index);

// STUB: LEGOBATMAN 0x004a77e0
void FUN_004a77e0(i32 index, char *src) {
  if (index >= 0) {
    memset(*(char **)&LevelProgressData + index * 0x2e90, 0, 0x2e90);
    *(f32 *)(*(char **)&LevelProgressData + index * 0x2e90 + 0x2814) =
        g_unk00852224;
    *(i32 *)(*(char **)&LevelProgressData + index * 0x2e90 + 0x2824) = 0;
    if (src) {
      memcpy(*(char **)&LevelProgressData + index * 0x2e90, src + 0x164,
             0x2800);
    }
  }
  GizmoSysClearLevelProgress(0, index);
  GameAnimSys_ClearProgressUnk00603b40(index);
}

// STUB: LEGOBATMAN 0x004a7890
static void FUN_004a7890(Unk4a7890A *a, char *base, Unk4a7890Src *src) {
  if (base == 0 || src == 0)
    return;
  if (NuStrLen((const char *)src) == 0)
    return;
  for (i32 i = 0; i < 0x20; i++) {
    char *name = base + 0x2828 + i * 0x20;
    if (NuStrLen(name) == 0) {
      NuStrCpy(a->p134 + i * 0x20 + 0x2828, (const char *)src);
    } else if (NuStrICmp(name, (const char *)src) != 0) {
      continue;
    }
    f32 *d = (f32 *)(base + 0x2838 + i * 0x20);
    d[0] = src->f24;
    d[1] = src->f28;
    d[2] = src->f2c;
    d[3] = src->f30;
    return;
  }
}

// STUB: LEGOBATMAN 0x004a7970
void FUN_004a7970(Unk4a7890A *a, Unk4a7890Src *src) {
  if (a->p134 == 0 || src == 0)
    return;
  if (NuStrLen((const char *)src) == 0)
    return;
  for (i32 i = 0; i < 0x20; i++) {
    if (NuStrLen(a->p134 + 0x2828 + i * 0x20) == 0)
      return;
    if (NuStrICmp(a->p134 + 0x2828 + i * 0x20, (const char *)src) != 0)
      continue;
    src->f24 = ((f32 *)a->p134)[i * 8 + 0xa0e];
    src->f28 = ((f32 *)a->p134)[i * 8 + 0xa0f];
    src->f2c = *(f32 *)(a->p134 + (i + 0x142) * 0x20);
    src->f30 = ((f32 *)a->p134)[i * 8 + 0xa11];
    return;
  }
}

// STUB: LEGOBATMAN 0x004a7a80
static void FUN_004a7a80(Unk4a7890Src *src, char *base) {
  for (i32 i = 0; i < *(i32 *)(base + 0x2bfc); i++) {
    FUN_004a7890((Unk4a7890A *)(base + 0x2c00 + i * 0xdc), base, src);
  }
}

extern i32 HIGHGAMEOBJECT;
extern char *g_unk00ab364c;
extern i32 g_unk009629c4;
extern i32 g_unk00aca34c;
extern void *vehicle_scene;
extern void *area_scene;
extern void *big_icon_scene;
void FreeTorpedoPacket(void **packet);
void RemoveGameObject(char *object, i32 unused);
i32 Customiser_GetUnk00acacf4(void);
void FUN_00611070(i32 a);
void FUN_00612c20(i32 a);
void APIDumpCharacterModels(i32 mode);
void IconScenes_Dump();
void CharScenes_AreaDump();
void FUN_007325c0(void *scene);
void Particles_DumpAreaPage();

struct Obj4a9b20 {
  char pad0[0x1f8];
  u32 f1f8;
  u8 f1fc;
  char pad1[0x114c - 0x1fd];
  void *f114c;
  char pad2[0x1648 - 0x1150];
};
extern Obj4a9b20 *g_unk00ab364c_arr;

struct Unk4a8340Level {
  char pad0[0x64];
  u32 f64;
};
struct Unk4a8340Entry {
  char pad0[0x7c];
  u32 flags;
  char pad80[0x94 - 0x80];
  i16 s94;
  char pad96[0xbc - 0x96];
};
extern char g_unk009ca0e0[0x48];
extern i32 g_unk009ca988;
extern i32 g_unk009ca968;
extern i32 g_unk009ca96c;
extern f32 g_unk009ca978;
extern i32 g_unk0093fa60;
extern i32 g_unk0093fa64;
extern Unk4a8340Entry *ADataList;
extern i32 FreePlay;
extern Unk4a8340Level *LastLData;
extern char g_unk00ab365e;
extern char g_unk00ab3672;
extern i16 g_unk009363b4;
extern i16 g_unk009363b8;

// STUB: LEGOBATMAN 0x004a8340
void FUN_004a8340(void) {
  g_unk009ca988 = 0;
  g_unk009ca968 = 0;
  g_unk009ca96c = 0;
  memset(g_unk009ca0e0, 0, 0x48);
  g_unk009ca978 = 0.0f;
  g_unk0093fa64 = -1;
  g_unk0093fa60 = -1;
  if (g_unk009629c4 != -1) {
    g_unk0093fa60 = ADataList[g_unk009629c4].s94;
    Unk4a8340Entry *e = &ADataList[g_unk009629c4];
    if (FreePlay != 0 && (e->flags & 4) == 0) {
      if (e->flags & 0x8000) {
        g_unk0093fa60 = -1;
      }
      if (LastLData != 0 && (LastLData->f64 & 0x1000000)) {
        i32 r;
        if (g_unk00ab365e != 0) {
          if (g_unk00ab3672 == 0) {
            r = 0;
          } else {
            r = qrand() / 0x8000;
          }
        } else if (g_unk00ab3672 != 0) {
          r = 1;
        } else {
          r = qrand() / 0x8000;
        }
        i32 v = g_unk00ab36f8[r];
        g_unk0093fa60 = v;
        if (v == g_unk009363b4 || v == g_unk009363b8) {
          i32 w = g_unk00ab36f8[(r - 1) & 1];
          g_unk0093fa60 = w;
          if (w == g_unk009363b4 || w == g_unk009363b8) {
            g_unk0093fa60 = -1;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004a9b20
void FUN_004a9b20() {
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
    if (g_unk00ab364c_arr[i].f1fc & 1) {
      FreeTorpedoPacket(&g_unk00ab364c_arr[i].f114c);
      RemoveGameObject((char *)&g_unk00ab364c_arr[i], 1);
    }
  }
  if (g_unk009629c4 == -1 || g_unk009629c4 != g_unk00aca34c) {
    if (Customiser_GetUnk00acacf4() & 1) {
      FUN_00611070(0);
    }
    if (Customiser_GetUnk00acacf4() & 2) {
      FUN_00612c20(0);
    }
    APIDumpCharacterModels(0);
    IconScenes_Dump();
    CharScenes_AreaDump();
    if (big_icon_scene) {
      FUN_007325c0(big_icon_scene);
    }
    big_icon_scene = 0;
    if (area_scene) {
      FUN_007325c0(area_scene);
    }
    area_scene = 0;
    if (vehicle_scene) {
      FUN_007325c0(vehicle_scene);
    }
    vehicle_scene = 0;
    Particles_DumpAreaPage();
  }
}

// FUNCTION: LEGOBATMAN 0x004a9c60
void FUN_004a9c60(f32 a) {
  u8 alpha = (u8)(i32)(a * 64.0);
  SmartTextEx(g_unk00851578, 0.0f, g_unk00963450, 1.0f, g_unk0093faa4,
              g_unk0093faa4, g_unk0093faa4, 0, 0xff, 0xdf, 0, g_unk0096345c, 1,
              0, 0, alpha);
}

extern i32 g_unk009629c4;
extern char *g_unk009c59cc;
extern i32 g_unk00aca418, g_unk00aca420, g_unk00aca424, g_unk00aca428;
extern i32 g_unk00aca42c, g_unk00aca430, g_unk00aca434, g_unk00aca43c;
extern i32 g_unk00aca440, g_unk00aca444, g_unk00aca448, g_unk00aca44c;
extern i32 g_unk00aca450, g_unk00aca454, g_unk00aca458;
extern i32 g_unk00ab0854, g_unk00ab086c, g_unk00acb068;

// FUNCTION: LEGOBATMAN 0x004a7ad0
void FUN_004a7ad0(void) {
  i32 v;
  g_unk00aca428 = 0;
  if (g_unk009629c4 != -1) {
    v = *(u8 *)(g_unk009c59cc + g_unk009629c4 * 12 + 0x77dd);
  } else {
    v = 0;
  }
  g_unk00aca424 = v;
  g_unk00aca42c = v;
  g_unk00aca434 = 0;
  g_unk00aca450 = *(i32 *)(g_unk009c59cc + 0x7bb4);
  g_unk00aca458 &= ~1;
  g_unk00acb068 = 0;
  g_unk00ab086c = 0;
  g_unk00ab0854 = 0;
  g_unk00aca418 = 0;
  g_unk00aca420 = 0;
  g_unk00aca440 = 0;
  g_unk00aca448 = 0;
  g_unk00aca444 = 0;
  g_unk00aca44c = 0;
  g_unk00aca430 = 0;
  g_unk00aca43c = 0;
  g_unk00aca454 = 0;
}

#include <string.h>
struct SPROG_ENTRY {
  u32 frame : 11;
  u32 visible : 1;
  u32 playing : 1;
  u32 waiting : 1;
  u32 repeating : 1;
  u32 unused : 17;
  f32 tfactor;
};
struct SPROG {
  SPROG_ENTRY specials[0x500];
};
struct SPROG_SCN {
  char pad0[0x54];
  void **anim_data;
};
struct SPROG_ANIM {
  char pad0[0x40];
  f32 tfactor;
  char pad44[8];
  f32 ltime;
  u32 flags;
  f32 fparam1;
  char pad58[4];
  u16 animation_index;
};
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
void *NuSpecialGetInstAnim(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x004a9d10
void StoreSceneProgress(SPROG_SCN *scene, SPROG *progress, i32 copy_tfactor) {
  nuhspecial_s special;
  SPROG_ANIM *animation;
  i32 count;
  i32 i;

  if (scene == NULL || progress == NULL) {
    return;
  }
  memset(progress, 0, sizeof(*progress));
  count = NuSpecialGetNumSpecials((nugscn_s *)scene);
  for (i = 0; i < count; ++i) {
    if (i != 0) {
      NuSpecialGetNext(&special);
    } else {
      NuSpecialGetFirst((nugscn_s *)scene, &special, 1);
    }
    progress->specials[i].visible = NuSpecialGetVisibilityFn(&special);
    if (scene->anim_data == NULL) {
      continue;
    }
    animation = (SPROG_ANIM *)NuSpecialGetInstAnim(&special);
    if (animation == NULL ||
        scene->anim_data[animation->animation_index] == NULL) {
      continue;
    }
    if (animation->ltime <= 2048.0f && animation->ltime >= 0.0f) {
      progress->specials[i].frame = (u32)animation->ltime;
    } else {
      progress->specials[i].frame = 1;
    }
    progress->specials[i].playing = animation->flags & 1;
    progress->specials[i].waiting = (animation->flags >> 2) & 1;
    progress->specials[i].repeating = (animation->flags >> 3) & 1;
    progress->specials[i].tfactor = animation->tfactor;
    if (copy_tfactor != 0) {
      animation->fparam1 = animation->tfactor;
    }
  }
}

struct RS_M {
  f32 m[16];
};
struct RS_ANIM {
  RS_M matrix;
  f32 tfactor;
  char pad44[8];
  f32 ltime;
  u32 flags;
  char pad54[4];
  f32 prev_eval_time;
  u16 animation_index;
  char pad5e[2];
};
struct RS_SCN {
  char pad0[0x4c];
  RS_ANIM *instance_animations;
  RS_M *instance_animation_matrices;
  void **instance_animation_data;
};
struct RS_PROG {
  SPROG_ENTRY specials[0x500];
};
extern "C" void NuAnimData2CalcMatrix(void *data, int a, f32 t, void *mtx);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *m);
void NuSpecialUpdate(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x004a9ef0
void ResetScene(RS_SCN *scene, RS_PROG *progress) {
  i32 count;
  i32 i;
  nuhspecial_s special;
  RS_ANIM *animation;
  void *data;
  RS_M *base;
  u32 packed;
  if (scene == NULL || progress == NULL) {
    return;
  }
  count = NuSpecialGetNumSpecials((nugscn_s *)scene);
  if (count == 0) {
    return;
  }
  for (i = 0; i < count; ++i) {
    if (i != 0) {
      NuSpecialGetNext(&special);
    } else {
      NuSpecialGetFirst((nugscn_s *)scene, &special, 1);
    }
    packed = ((u32 *)progress)[i * 2];
    NuSpecialSetVisibility(&special, (packed >> 11) & 1);
    base = (RS_M *)NuSpecialGetMtx(&special);
    NuSpecialSetDrawMtx(&special, (numtx_s *)base);
    NuSpecialUpdate(&special);
    if (scene->instance_animation_data == NULL) {
      continue;
    }
    animation = (RS_ANIM *)NuSpecialGetInstAnim(&special);
    if (animation == NULL) {
      continue;
    }
    data = scene->instance_animation_data[animation->animation_index];
    if (data == NULL) {
      continue;
    }
    animation->ltime = (f32)(((u32 *)progress)[i * 2] & 0x7ff);
    packed = ((u32 *)progress)[i * 2];
    animation->flags = (animation->flags & ~1u) | ((packed >> 12) & 1);
    packed = ((u32 *)progress)[i * 2];
    animation->flags = (animation->flags & ~4u) | ((packed >> 11) & 4);
    packed = ((u32 *)progress)[i * 2];
    animation->flags = (animation->flags & ~8u) | ((packed >> 11) & 8);
    animation->tfactor = ((f32 *)progress)[i * 2 + 1];
    animation->prev_eval_time = animation->ltime;
    NuAnimData2CalcMatrix(data, 0, animation->ltime, &animation->matrix);
    scene->instance_animation_matrices[animation - scene->instance_animations] =
        animation->matrix;
    animation->matrix.m[12] += base->m[12];
    animation->matrix.m[13] += base->m[13];
    animation->matrix.m[14] += base->m[14];
  }
}

// FUNCTION: LEGOBATMAN 0x004aa100
extern "C" SCENESPECIALPROGRESS *FindSceneStateObj(nugscn_s *scene,
                                                   SCENEPROGRESS *progress,
                                                   nuhspecial_s *target) {
  i32 count;
  i32 i;
  nuhspecial_s special;
  if (scene != 0 && progress != 0 && target != 0) {
    count = NuSpecialGetNumSpecials(scene);
    if (count == 0) {
      return 0;
    }
    for (i = 0; i < count; ++i) {
      if (i != 0) {
        NuSpecialGetNext(&special);
      } else {
        NuSpecialGetFirst(scene, &special, 1);
      }
      if (NuSpecialCompare(&special, target)) {
        return &progress->specials[i];
      }
    }
  }
  return 0;
}

extern nuvec_s v000;

// STUB: LEGOBATMAN 0x004aa1b0
void FUN_004aa1b0(char *obj) {
  nuvec_s a = v000;
  nuvec_s b = v000;
  float lo[3], hi[3];
  char *p;
  if (obj == 0)
    return;
  p = *(char **)(obj + 0x140);
  if (p == 0)
    return;
  int n = *(int *)(p + 0xf4) * 2;
  if (n > 0) {
    int off = 0;
    unsigned cnt = (*(int *)(p + 0xf4) * 2 - 1U) / 2 + 1;
    do {
      char *fl = *(char **)(p + 0x110);
      float *e;
      float lw[3], up[3];
      if (fl != 0 && (*(unsigned *)(fl + 0x74) & 0x4000)) {
        e = (float *)(*(char **)(p + 0xfc) + off);
        lw[0] = e[0] - e[4];
        lw[1] = e[1] - e[5];
        lw[2] = e[2] - e[6];
        up[0] = e[4] + e[0];
        up[1] = e[1] + e[5];
        up[2] = e[2] + e[6];
      } else {
        e = (float *)(*(char **)(p + 0xfc) + off);
        lw[0] = e[0];
        lw[1] = e[1];
        lw[2] = e[2];
        up[0] = e[4];
        up[1] = e[5];
        up[2] = e[6];
      }
      if (lw[0] < lo[0])
        lo[0] = lw[0];
      if (up[0] > hi[0])
        hi[0] = up[0];
      if (lw[1] < lo[1])
        lo[1] = lw[1];
      if (up[1] > hi[1])
        hi[1] = up[1];
      if (lw[2] < lo[2])
        lo[2] = lw[2];
      if (up[2] > hi[2])
        hi[2] = up[2];
      off += 0x20;
    } while (--cnt);
  }
  *(float *)(obj + 0x158) = a.y;
  *(float *)(obj + 0x15c) = a.z;
  *(float *)(obj + 0x14c) = b.y;
  *(float *)(obj + 0x160) = b.x;
  *(float *)(obj + 0x150) = b.z;
  *(float *)(obj + 0x154) = lo[0];
}

// FUNCTION: LEGOBATMAN 0x004aacb0
void Credits_LoadImages(WORLDINFO_s *wi) {
  char name[64];
  wi->i2974 = -1;
  if (LastAData)
    wi->i2974 = LastAData->b8e;
  if (wi->i2974 == -1) {
    if (EPISODECOUNT > 0)
      wi->i2974 = qrand() / (0xffff / EPISODECOUNT + 1);
    if (wi->i2974 == -1)
      return;
  }
  NuStrCpy(name, "levels\\titles\\pictures");
  if (EDataList[wi->i2974].flags1b & 1)
    NuStrCat(name, "_1.gsc");
  else
    NuStrCat(name, "_2.gsc");
  wi->scn148 = NuGScnRead(&wi->buf104, wi->bufEnd108, name);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_credits_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha);
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x004aaf20
void Credits_Update_Game(void) {
  i32 flag;

  Credits_GetInfo(0, &flag, 0);
  g_unk_00aca844 = (flag == 0) ? 1.0f : 0.0f;
  g_unk_00aca840 =
      SeekLinearF(g_unk_00aca840, g_unk_00aca844, FRAMETIME * 2.0f);
}

extern i32 g_unk_00aca694;

struct LEVELFIXUP;
void Levels_FixUp(LEVELFIXUP *fixup);
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
extern LEVELFIXUP LevelFixupTable[];
extern LEVELDATA_s *TITLES_LDATA;
extern LEVELDATA_s *STATUS_LDATA;
extern LEVELDATA_s *CREDITS_LDATA;
extern LEVELDATA_s *BatcaveLevels[6];
extern LEVELDATA_s *BatcaveLevelE;
extern LEVELDATA_s *BatcaveLevelA;
extern LEVELDATA_s *Chapter1IntroALevel;
extern LEVELDATA_s *GothamStreetsIntroLevel;
extern LEVELDATA_s *LDataList;
extern i32 LEVELCOUNT;
extern i32 TitleSeqTracks[6];
extern NuMusic music_man;

void Titles_Init(void);
void Titles_Draw(void);
void UpdateStatusScreen(void);
void DrawStatusScreen(void);
void Credits_Load(void);
void Credits_InitGame2(void);
void Credits_DrawGame(void);
void Credits_DrawPanel(void);
void Level_Thunk_401cad(void);
void Level_Thunk_401906(void);
void Level_Thunk_4017b7(void);
void Level_Thunk_4026fd(void);
void Level_Thunk_40190b(void);
void Level_Thunk_402671(void);
void Level_Thunk_401753(void);
void Level_Thunk_401299(void);
void Level_StatusUpdate2(void);

extern i32 GAMEDEMO;
extern i32 Text_Language;
extern i32 g_a96070;
char *Text_GetLanguagePath(i32 language);

// FUNCTION: LEGOBATMAN 0x004aac20
static void DemoLevelPath(char *dst) {
  i32 flag = 0;
  if (g_a96070 == flag) {
    flag = 1;
  }
  NuStrCpy(dst, "demo_");
  if (flag) {
    if (Text_Language == 5) {
      NuStrCat(dst, "usfrench");
    } else if (Text_Language == 6) {
      NuStrCat(dst, "usspanish");
    } else {
      NuStrCat(dst, "us");
    }
  } else {
    NuStrCat(dst, Text_GetLanguagePath(Text_Language));
  }
}

// STUB: LEGOBATMAN 0x004ab260
void FUN_004ab260(WORLDINFO_s *world) {
  char name[64];
  nugscn_s *z = 0;
  g_unk009ca300[0].scene = z;
  g_unk009ca300[0].special = (nuspecial_s *)z;
  g_unk009ca300[0].display_special = (NUDISPLAYSPECIAL *)z;
  if (world->scn148 != z) {
    DemoLevelPath(name);
    NuSpecialFind(world->scn148, g_unk009ca300, name, 1);
  }
  if (GAMEDEMO != 0) {
    g_unk_00aca840 = 0.0f;
  }
}

extern f32 FRAMETIME;
extern i32 GAMEDEMO;
extern i32 g_unk00aca89c;
i32 FUN_0073c990(f32 v);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// STUB: LEGOBATMAN 0x004ab2f0
void FUN_004ab2f0(void) {
  g_unk_00aca840 = g_unk_00aca840 + FRAMETIME;
  if (g_unk_00aca840 > 9.3f && GAMEDEMO == 1 && g_unk00aca89c == 0) {
    g_unk_00aca840 = 9.3f;
  }
  if (NuSpecialExistsFn(g_unk009ca300) != 0 && g_unk_00aca840 < 9.9f) {
    numtx_s mtx = *NuSpecialGetDrawMtx(g_unk009ca300);
    f32 alpha;
    if (g_unk_00aca840 <= 9.3f) {
      alpha = 1.0f;
    } else {
      alpha = NuSinApprox(
          0x4000 -
          FUN_0073c990((f32)(((g_unk_00aca840 - 9.3) / 0.6) * -16384.0)));
    }
    NuSpecialDrawAtAlpha(g_unk009ca300, &mtx, alpha);
  }
}

// FUNCTION: LEGOBATMAN 0x004ab420
void FixUpLevels(void) {
  LEVELDATA_s *level;
  i32 index;
  Levels_FixUp(LevelFixupTable);
  level = Level_FindByName("titles", 0);
  TITLES_LDATA = level;
  if (level != 0) {
    level->fns[1] = (void (*)(void))Titles_Init;
    TITLES_LDATA->fns[4] = (void (*)(void))Titles_Update;
    TITLES_LDATA->fns[7] = (void (*)(void))Titles_Draw;
    TITLES_LDATA->flags &= ~0xa;
    TITLES_LDATA->music_tracks[0][0] = TITLES_LDATA->music_tracks[0][1] =
        music_man.GetTrackHandle(1, "titles");
    TITLES_LDATA->music_tracks[1][0] = TITLES_LDATA->music_tracks[1][1] =
        music_man.GetTrackHandle(2, "titles");
    TITLES_LDATA->music_tracks[2][0] = TITLES_LDATA->music_tracks[2][1] =
        music_man.GetTrackHandle(0x20, "titles");
    TitleSeqTracks[1] = TitleSeqTracks[0] =
        music_man.GetTrackHandle(1, "title_seq");
    TitleSeqTracks[3] = TitleSeqTracks[2] =
        music_man.GetTrackHandle(2, "title_seq");
    TitleSeqTracks[5] = TitleSeqTracks[4] =
        music_man.GetTrackHandle(0x20, "title_seq");
  }
  level = Level_FindByName("status", 0);
  STATUS_LDATA = level;
  if (level != 0) {
    level->fns[4] = (void (*)(void))UpdateStatusScreen;
    STATUS_LDATA->fns[7] = (void (*)(void))DrawStatusScreen;
    STATUS_LDATA->flags |= 0x400;
    STATUS_LDATA->flags &= ~0xa;
  }
  level = Level_FindByName("credits", 0);
  CREDITS_LDATA = level;
  if (level != 0) {
    level->flags = 0;
    CREDITS_LDATA->fns[0] = (void (*)(void))Credits_Load;
    CREDITS_LDATA->fns[1] = (void (*)(void))Credits_InitGame2;
    CREDITS_LDATA->fns[4] = (void (*)(void))Credits_Update_Game;
    CREDITS_LDATA->fns[6] = (void (*)(void))Credits_DrawGame;
    CREDITS_LDATA->fns[7] = (void (*)(void))Credits_DrawPanel;
  }
  BatcaveLevels[0] = Level_FindByName("batcave_a", 0);
  BatcaveLevels[1] = Level_FindByName("batcave_b", 0);
  BatcaveLevels[2] = Level_FindByName("batcave_c", 0);
  BatcaveLevels[3] = Level_FindByName("batcave_d", 0);
  BatcaveLevels[4] = Level_FindByName("batcave_e", 0);
  BatcaveLevels[5] = Level_FindByName("batcave_f", 0);
  BatcaveLevelA = BatcaveLevels[0];
  BatcaveLevelE = BatcaveLevels[4];
  level = LDataList;
  for (index = 0; index < LEVELCOUNT; ++index, ++level) {
    if ((level->flags & 0x1000000) != 0) {
      level->fns[0] = Level_Thunk_401cad;
      level->fns[1] = Level_Thunk_401906;
      level->fns[2] = Level_Thunk_4017b7;
      level->fns[4] = Level_Thunk_4026fd;
      level->fns[5] = 0;
      level->fns[6] = Level_Thunk_40190b;
      level->fns[7] = Level_Thunk_402671;
      level->fns[8] = Level_Thunk_401753;
      level->fns[9] = Level_Thunk_401299;
    } else if ((level->flags & 0x400) != 0 || level == STATUS_LDATA) {
      level->fns[2] = Level_StatusUpdate2;
      level->fns[4] = (void (*)(void))UpdateStatusScreen;
      level->fns[7] = (void (*)(void))DrawStatusScreen;
    }
  }
  Chapter1IntroALevel = Level_FindByName("chapter1_introa", 0);
  GothamStreetsIntroLevel = Level_FindByName("gothamstreets_intro", 0);
}

#if 0
// from saga-pc legogame/levels.cpp
extern "C" void FixUpLevels(struct level_fixup_s *fixup) {
    LEVELDATA *level;
    i32 index;
    Levels_FixUp(fixup);
    level = Level_FindByName("titles", NULL);
    TITLES_LDATA = level;
    if (level != NULL) {
        TITLES_LDATA->init = Titles_Init;
        TITLES_LDATA->update = Titles_Update;
        TITLES_LDATA->draw = Titles_Draw;
        TITLES_LDATA->flags &= ~(LEVEL_GAMEPLAY | LEVEL_TERRAIN);
        TITLES_LDATA->music_index = GetMusicIndex("titles", MusicInfo, -1);
        TITLES_LDATA->music_tracks[0] = TITLES_LDATA->music_tracks[1] = music_man.GetTrackHandle(1, "titles");
        TITLES_LDATA->music_tracks[2] = TITLES_LDATA->music_tracks[3] = music_man.GetTrackHandle(2, "titles");
        TITLES_LDATA->music_tracks[4] = TITLES_LDATA->music_tracks[5] = music_man.GetTrackHandle(0x20, "titles");
    }
    level = Level_FindByName("status", NULL);
    STATUS_LDATA = level;
    if (level != NULL) {
        STATUS_LDATA->update = UpdateStatusScreen;
        STATUS_LDATA->draw_panel = DrawStatusScreen;
        STATUS_LDATA->flags |= LEVEL_STATUS;
        STATUS_LDATA->flags &= ~(LEVEL_GAMEPLAY | LEVEL_TERRAIN);
    }
    level = Level_FindByName("credits", NULL);
    CREDITS_LDATA = level;
    if (level != NULL) {
        level->flags = 0;
        CREDITS_LDATA->load = Credits_Load;
        CREDITS_LDATA->init = Credits_Init_Game;
        CREDITS_LDATA->update = Credits_Update_Game;
        CREDITS_LDATA->draw = Credits_Draw_Game;
        CREDITS_LDATA->draw_panel = Credits_DrawPanel;
    }
    if (StartupGameFlag0 == 0) {
        if (StartupGameFlag1 != 0) {
            level = Level_FindByName("losttemple_a", NULL);
            dat_0087b2c4 = level;
            level = Level_FindByName("losttemple_c", NULL);
            UpdateSockets_LDATA = level;
            if (level != NULL) {
                UpdateSockets_LDATA->reset = LostTempleC_Reset;
                UpdateSockets_LDATA->update = LostTempleC_Update;
            }
            level = Level_FindByName("losttemple_d", NULL);
            dat_0087b2cc = level;
            level = Level_FindByName("losttemple_e", NULL);
            dat_0087b2d0 = level;
            level = Level_FindByName("losttemple_f", NULL);
            dat_0087b2d4 = level;
            level = Level_FindByName("losttemple_outrowin", NULL);
            dat_0087b2d8 = level;
            level = Level_FindByName("losttemple_outrolose", NULL);
            dat_0087b2dc = level;
            level = Level_FindByName("map", NULL);
            HUB_LDATA = level;
            if (level != NULL) {
                HUB_LDATA->load = Hub_Load;
                HUB_LDATA->init = Hub_Init;
                HUB_LDATA->reset = Hub_Reset;
                HUB_LDATA->update = Hub_Update;
                HUB_LDATA->draw = Hub_Draw3D;
                HUB_LDATA->draw_panel = Hub_DrawPanel;
            }
            level = Level_FindByName("speederchase_a", NULL);
            SPEEDERCHASEA_LDATA = level;
            if (level != NULL) {
                SPEEDERCHASEA_LDATA->init = SpeederChaseA_Init;
                SPEEDERCHASEA_LDATA->reset = SpeederChaseA_Reset;
                SPEEDERCHASEA_LDATA->update = SpeederChaseA_Update;
                SPEEDERCHASEA_LDATA->draw_panel = SpeederChaseA_Panel;
            }
            level = Level_FindByName("negotiations_a", NULL);
            NEGOTIATIONSA_LDATA = level;
            level = Level_FindByName("negotiations_b", NULL);
            NEGOTIATIONSB_LDATA = level;
            level = Level_FindByName("negotiations_c", NULL);
            NEGOTIATIONSC_LDATA = level;
            level = Level_FindByName("gungan_a", NULL);
            GUNGAN_A_LDATA = level;
            if (level != NULL) {
                GUNGAN_A_LDATA->init = GunganA_Init;
                GUNGAN_A_LDATA->update = GunganA_Update;
            }
            level = Level_FindByName("rescue_c", NULL);
            RESCUEC_LDATA = level;
            level = Level_FindByName("PodRace_Arrival1", NULL);
            WorldArchiveOneLevels[0] = level;
            level = Level_FindByName("PodRace_Arrival2", NULL);
            WorldArchiveOneLevels[1] = level;
            level = Level_FindByName("PodRace_Arrival3", NULL);
            WorldArchiveOneLevels[2] = level;
            level = Level_FindByName("PodRace_Arrival4", NULL);
            WorldArchiveOneLevels[3] = level;
            level = Level_FindByName("PodRace_Intro", NULL);
            WorldArchiveOneLevels[4] = level;
            level = Level_FindByName("PodRace_B", NULL);
            WorldArchiveOneLevels[5] = level;
            level = Level_FindByName("PodRace_C", NULL);
            WorldArchiveOneLevels[6] = level;
            level = Level_FindByName("PodRace_A", NULL);
            WorldArchiveOneLevels[7] = level;
            level = Level_FindByName("PodRace_Outro1", NULL);
            WorldArchiveOneLevels[8] = level;
            level = Level_FindByName("PodRace_Outro2", NULL);
            WorldArchiveOneLevels[9] = level;
            level = Level_FindByName("PodRace_Status", NULL);
            WorldArchiveOneLevels[10] = level;
            level = Level_FindByName("ANewHope_Intro", NULL);
            WorldArchiveThreeLevels[0] = level;
            level = Level_FindByName("ANewHope_A", NULL);
            WorldArchiveThreeLevels[1] = level;
            level = Level_FindByName("ANewHope_B", NULL);
            WorldArchiveThreeLevels[2] = level;
            level = Level_FindByName("ANewHope_Status", NULL);
            WorldArchiveThreeLevels[3] = level;
            level = Level_FindByName("podrace_b", NULL);
            PODRACEB_LDATA = level;
            if (level != NULL) {
                PODRACEB_LDATA->init = PodRaceBInit;
                PODRACEB_LDATA->reset = PodRaceBReset;
                PODRACEB_LDATA->update = PodRaceBUpdate;
                PODRACEB_LDATA->always_update = PodRaceAlwasyUpdate;
                PODRACEB_LDATA->draw_panel = PodRacePanel;
            }
            level = Level_FindByName("podrace_a", NULL);
            PODRACEA_LDATA = level;
            if (level != NULL) {
                PODRACEA_LDATA->init = PodRaceAInit;
                PODRACEA_LDATA->reset = PodRaceAReset;
                PODRACEA_LDATA->update = PodRaceA_Update;
                PODRACEA_LDATA->always_update = PodRaceA_AlwaysUpdate;
                PODRACEA_LDATA->draw = PodRaceA_Draw;
                PODRACEA_LDATA->draw_panel = PodRacePanel;
            }
            level = Level_FindByName("podrace_c", NULL);
            dat_0087b0b4 = level;
            if (level != NULL) {
                dat_0087b0b4->init = PodRaceCInit;
                dat_0087b0b4->reset = PodRaceCReset;
                dat_0087b0b4->update = PodRaceCUpdate;
                dat_0087b0b4->always_update = PodRaceAlwasyUpdate;
                dat_0087b0b4->draw_panel = PodRacePanel;
            }
            level = Level_FindByName("PodRace_Outro1", NULL);
            dat_0087b0b8 = level;
            level = Level_FindByName("podrace_status", NULL);
            dat_0087b0bc = level;
            level = Level_FindByName("PodSprint_A", NULL);
            PODSPRINTA_LDATA = level;
            if (level != NULL) {
                PODSPRINTA_LDATA->init = PodSprintA_Init;
                PODSPRINTA_LDATA->reset = PodSprintA_Reset;
                PODSPRINTA_LDATA->update = PodSprintA_Update;
                PODSPRINTA_LDATA->draw_panel = PodSprintA_Panel;
            }
            level = Level_FindByName("AnakinsFlight_B", NULL);
            ANAKINSFLIGHTB_LDATA = level;
            if (level != NULL) {
                ANAKINSFLIGHTB_LDATA->init = AnakinsFlightB_Init;
                ANAKINSFLIGHTB_LDATA->update = AnakinsFlightB_Update;
                ANAKINSFLIGHTB_LDATA->draw = AnakinsFlightB_Draw;
            }
            level = Level_FindByName("retake_b", NULL);
            RETAKEB_LDATA = level;
            level = Level_FindByName("retake_d", NULL);
            RETAKED_LDATA = level;
            level = Level_FindByName("retake_e", NULL);
            RETAKEE_LDATA = level;
            level = Level_FindByName("retake_g", NULL);
            RETAKEG_LDATA = level;
            if (level != NULL) {
                RETAKEG_LDATA->init = RetakeG_Init;
                RETAKEG_LDATA->reset = RetakeG_Reset;
                RETAKEG_LDATA->update = RetakeG_Update;
                RETAKEG_LDATA->draw_panel = RetakeG_Panel;
            }
            level = Level_FindByName("Maul_A", NULL);
            MAULA_LDATA = level;
            if (level != NULL) {
                MAULA_LDATA->init = MaulA_Init;
                MAULA_LDATA->reset = MaulA_Reset;
                MAULA_LDATA->update = MaulA_Update;
                MAULA_LDATA->draw_panel = MaulA_Panel;
            }
            level = Level_FindByName("Maul_B", NULL);
            dat_0087b0dc = level;
            level = Level_FindByName("Maul_D", NULL);
            MAULD_LDATA = level;
            if (level != NULL) {
                MAULD_LDATA->init = MaulD_Init;
                MAULD_LDATA->update = MaulD_Update;
            }
            level = Level_FindByName("Maul_E", NULL);
            MAULE_LDATA = level;
            if (level != NULL) {
                MAULE_LDATA->init = MaulE_Init;
                MAULE_LDATA->update = MaulE_Update;
            }
            level = Level_FindByName("Maul_F", NULL);
            MAULF_LDATA = level;
            if (level != NULL) {
                MAULF_LDATA->init = MaulF_Init;
                MAULF_LDATA->reset = MaulF_Reset;
                MAULF_LDATA->update = MaulF_Update;
                MAULF_LDATA->draw_panel = MaulF_Panel;
            }
            level = Level_FindByName("Jedi_B", NULL);
            JEDI_B_LDATA = level;
            if (level != NULL) {
                JEDI_B_LDATA->init = JediB_Init;
                JEDI_B_LDATA->reset = JediB_Reset;
                JEDI_B_LDATA->update = JediB_Update;
                JEDI_B_LDATA->draw_panel = JediB_DrawPanel;
            }
            level = Level_FindByName("Jedi_Outro", NULL);
            dat_0087b0f0 = level;
            level = Level_FindByName("gunship_a", NULL);
            GUNSHIPA_LDATA = level;
            if (level != NULL) {
                GUNSHIPA_LDATA->init = GunshipA_Init;
                GUNSHIPA_LDATA->update = GunshipA_Update;
                GUNSHIPA_LDATA->draw = GunshipA_Draw;
            }
            level = Level_FindByName("gunship_b", NULL);
            GUNSHIPB_LDATA = level;
            if (level != NULL) {
                GUNSHIPB_LDATA->reset = GunshipB_Reset;
            }
            level = Level_FindByName("bonus_gunship_a", NULL);
            BONUS_GUNSHIPA_LDATA = level;
            if (level != NULL) {
                BONUS_GUNSHIPA_LDATA->reset = BonusGunshipA_Reset;
                BONUS_GUNSHIPA_LDATA->update = BonusGunshipA_Update;
            }
            level = Level_FindByName("bonus_gunship_b", NULL);
            BONUS_GUNSHIPB_LDATA = level;
            if (level != NULL) {
                BONUS_GUNSHIPB_LDATA->init = BonusGunshipB_Init;
                BONUS_GUNSHIPB_LDATA->reset = BonusGunshipB_Reset;
                BONUS_GUNSHIPB_LDATA->update = BonusGunshipB_Update;
                BONUS_GUNSHIPB_LDATA->draw_panel = BonusGunshipB_Panel;
            }
            level = Level_FindByName("pursuit_a", NULL);
            CollisionVehicleExcludedLevel = level;
            if (level != NULL) {
                CollisionVehicleExcludedLevel->init = BountyHunterPursuitA_Init;
                CollisionVehicleExcludedLevel->reset = BountyHunterPursuitA_Reset;
                CollisionVehicleExcludedLevel->update = BountyHunterPursuitA_Update;
            }
            level = Level_FindByName("pursuit_b", NULL);
            BOUNTYHUNTERPURSUITB_LDATA = level;
            if (level != NULL) {
                BOUNTYHUNTERPURSUITB_LDATA->init = BountyHunterPursuitB_Init;
                BOUNTYHUNTERPURSUITB_LDATA->reset = BountyHunterPursuitB_Reset;
                BOUNTYHUNTERPURSUITB_LDATA->update = BountyHunterPursuitB_Update;
            }
            level = Level_FindByName("pursuit_c", NULL);
            BOUNTYHUNTERPURSUITC_LDATA = level;
            if (level != NULL) {
                BOUNTYHUNTERPURSUITC_LDATA->init = BountyHunterPursuitC_Init;
                BOUNTYHUNTERPURSUITC_LDATA->reset = BountyHunterPursuitC_Reset;
                BOUNTYHUNTERPURSUITC_LDATA->update = BountyHunterPursuitC_Update;
            }
            level = Level_FindByName("pursuit_d", NULL);
            BOUNTYHUNTERPURSUITD_LDATA = level;
            if (level != NULL) {
                BOUNTYHUNTERPURSUITD_LDATA->init = BountyHunterPursuitD_Init;
                BOUNTYHUNTERPURSUITD_LDATA->reset = BountyHunterPursuitD_Reset;
                BOUNTYHUNTERPURSUITD_LDATA->update = BountyHunterPursuitD_Update;
            }
            level = Level_FindByName("pursuit_e", NULL);
            BOUNTYHUNTERPURSUITE_LDATA = level;
            level = Level_FindByName("dogfight_a", NULL);
            DOGFIGHTA_LDATA = level;
            if (level != NULL) {
                DOGFIGHTA_LDATA->init = ChrisDogFightAInit;
                DOGFIGHTA_LDATA->reset = ChrisDogFightAReset;
                DOGFIGHTA_LDATA->update = ChrisDogFightAUpdate;
                DOGFIGHTA_LDATA->draw = ChrisDogFightADraw;
            }
            level = Level_FindByName("Factory_B", NULL);
            FACTORYB_LDATA = level;
            if (level != NULL) {
                FACTORYB_LDATA->init = FactoryB_Init;
                FACTORYB_LDATA->reset = FactoryB_Reset;
                FACTORYB_LDATA->update = FactoryB_Update;
                FACTORYB_LDATA->draw = FactoryB_Draw;
            }
            level = Level_FindByName("Factory_D", NULL);
            FACTORYD_LDATA = level;
            level = Level_FindByName("Factory_F", NULL);
            FACTORYF_LDATA = level;
            level = Level_FindByName("Factory_G", NULL);
            FACTORYG_LDATA = level;
            if (level != NULL) {
                FACTORYG_LDATA->init = FactoryG_Init;
                FACTORYG_LDATA->update = FactoryG_Update;
            }
            level = Level_FindByName("Dooku_C", NULL);
            DOOKUC_LDATA = level;
            if (level != NULL) {
                DOOKUC_LDATA->reset = DookuC_Reset;
                DOOKUC_LDATA->update = DookuC_Update;
                DOOKUC_LDATA->draw_panel = DookuC_DrawPanel;
            }
            level = Level_FindByName("Dooku_Outro", NULL);
            dat_0087b140 = level;
            level = Level_FindByName("Kamino_A", NULL);
            dat_0087b12c = level;
            if (level != NULL) {
                dat_0087b12c->always_update = KaminoA_AlwaysUpdate;
            }
            level = Level_FindByName("Kamino_C", NULL);
            KAMINOC_LDATA = level;
            if (level != NULL) {
                KAMINOC_LDATA->reset = KaminoC_Reset;
                KAMINOC_LDATA->init = KaminoC_Init;
                KAMINOC_LDATA->update = KaminoC_Update;
            }
            level = Level_FindByName("Kamino_Outro1", NULL);
            dat_0087b138 = level;
            if (level != NULL) {
                dat_0087b138->init = KaminoOutro_Init;
            }
            level = Level_FindByName("Kamino_A", NULL);
            dat_0087b12c = level;
            level = Level_FindByName("Kamino_C", NULL);
            KAMINOC_LDATA = level;
            level = Level_FindByName("Kamino_E", NULL);
            KAMINOE_LDATA = level;
            if (level != NULL) {
                KAMINOE_LDATA->reset = KaminoE_Reset;
                KAMINOE_LDATA->init = KaminoE_Init;
                KAMINOE_LDATA->always_update = KaminoE_AlwaysUpdate;
                KAMINOE_LDATA->update = KaminoE_Update;
                KAMINOE_LDATA->draw = KaminoE_Draw;
            }
            level = Level_FindByName("Dogfight_A", NULL);
            DOGFIGHTA_LDATA = level;
            level = Level_FindByName("Cruiser_A", NULL);
            dat_0087b164 = level;
            if (level != NULL) {
                dat_0087b164->init = CruiserAInit;
                dat_0087b164->update = CruiserAUpdate;
            }
            level = Level_FindByName("Cruiser_C", NULL);
            CRUISERC_LDATA = level;
            if (level != NULL) {
                CRUISERC_LDATA->reset = CruiserCReset;
                CRUISERC_LDATA->update = CruiserCUpdate;
                CRUISERC_LDATA->draw_panel = CruiserCPanel;
            }
            level = Level_FindByName("Cruiser_D", NULL);
            CRUISERD_LDATA = level;
            if (level != NULL) {
                CRUISERD_LDATA->init = CruiserDInit;
                CRUISERD_LDATA->reset = CruiserDReset;
                CRUISERD_LDATA->update = CruiserDUpdate;
            }
            level = Level_FindByName("Cruiser_E", NULL);
            dat_0087b170 = level;
            level = Level_FindByName("cruiser_g", NULL);
            CRUISERG_LDATA = level;
            level = Level_FindByName("Grievous_A", NULL);
            GRIEVOUSA_LDATA = level;
            if (level != NULL) {
                GRIEVOUSA_LDATA->init = GrievousA_Init;
                GRIEVOUSA_LDATA->reset = GrievousA_Reset;
                GRIEVOUSA_LDATA->update = GrievousA_Update;
            }
            level = Level_FindByName("temple_b", NULL);
            dat_0087b148 = level;
            level = Level_FindByName("temple_c", NULL);
            TEMPLEC_LDATA = level;
            if (level != NULL) {
                TEMPLEC_LDATA->always_update = TempleC_AlwaysUpdate;
            }
            level = Level_FindByName("temple_status", NULL);
            dat_0087b150 = level;
            level = Level_FindByName("Kashyyyk_A", NULL);
            dat_0087b154 = level;
            if (level != NULL) {
                dat_0087b154->init = KashyyykA_Init;
                dat_0087b154->reset = KashyyykA_Reset;
                dat_0087b154->update = KashyyykA_Update;
                dat_0087b154->draw_panel = KashyyykA_Panel;
            }
            level = Level_FindByName("Kashyyyk_B", NULL);
            KASHYYYKB_LDATA = level;
            if (level != NULL) {
                KASHYYYKB_LDATA->init = KashyyykB_Init;
                KASHYYYKB_LDATA->reset = KashyyykB_Reset;
                KASHYYYKB_LDATA->update = KashyyykB_Update;
            }
            level = Level_FindByName("Kashyyyk_C", NULL);
            KASHYYYKC_LDATA = level;
            if (level != NULL) {
                KASHYYYKC_LDATA->init = KashyyykC_Init;
                KASHYYYKC_LDATA->update = KashyyykC_Update;
            }
            level = Level_FindByName("Kashyyyk_D", NULL);
            KASHYYYKD_LDATA = level;
            if (level != NULL) {
                KASHYYYKD_LDATA->init = KashyyykD_Init;
                KASHYYYKD_LDATA->reset = KashyyykD_Reset;
                KASHYYYKD_LDATA->update = KashyyykD_Update;
            }
            level = Level_FindByName("vader_a", NULL);
            VADERA_LDATA = level;
            if (level != NULL) {
                VADERA_LDATA->init = VaderA_Init;
                VADERA_LDATA->reset = VaderA_Reset;
                VADERA_LDATA->update = VaderA_Update;
                VADERA_LDATA->draw_panel = VaderA_DrawPanel;
            }
            level = Level_FindByName("vader_b", NULL);
            dat_0087b17c = level;
            if (level != NULL) {
                dat_0087b17c->init = VaderB_Init;
                dat_0087b17c->reset = VaderB_Reset;
                dat_0087b17c->update = VaderB_Update;
                dat_0087b17c->draw_panel = VaderB_DrawPanel;
            }
            level = Level_FindByName("vader_c", NULL);
            VADERC_LDATA = level;
            if (level != NULL) {
                VADERC_LDATA->init = VaderC_Init;
                VADERC_LDATA->reset = VaderC_Reset;
                VADERC_LDATA->update = VaderC_Update;
                VADERC_LDATA->draw_panel = VaderC_DrawPanel;
            }
            level = Level_FindByName("BlockadeRunner_B", NULL);
            dat_0087b194 = level;
            if (level != NULL) {
                dat_0087b194->init = BlockadeRunnerB_Init;
                dat_0087b194->update = BlockadeRunnerB_Update;
            }
            level = Level_FindByName("BlockadeRunner_C", NULL);
            ObstacleReturnLevel = level;
            if (level != NULL) {
                ObstacleReturnLevel->init = BlockadeRunnerC_Init;
            }
            level = Level_FindByName("BlockadeRunner_D", NULL);
            BLOCKADERUNNERD_LDATA = level;
            if (level != NULL) {
                BLOCKADERUNNERD_LDATA->reset = BlockadeRunnerD_Reset;
                BLOCKADERUNNERD_LDATA->update = BlockadeRunnerD_Update;
            }
            level = Level_FindByName("moseisley_a", NULL);
            MOSEISLEYA_LDATA = level;
            level = Level_FindByName("moseisley_b", NULL);
            MOSEISLEYB_LDATA = level;
            if (level != NULL) {
                MOSEISLEYB_LDATA->init = MosEisleyB_Init;
            }
            level = Level_FindByName("moseisley_c", NULL);
            MOSEISLEYC_LDATA = level;
            level = Level_FindByName("moseisley_d", NULL);
            dat_0087b1bc = level;
            if (level != NULL) {
                dat_0087b1bc->always_update = MosEisleyD_AlwaysUpdate;
            }
            level = Level_FindByName("moseisley_e", NULL);
            dat_0087b1c0 = level;
            if (level != NULL) {
                dat_0087b1c0->init = MosEisleyE_Init;
                dat_0087b1c0->reset = MosEisleyE_Reset;
                dat_0087b1c0->update = MosEisleyE_Update;
            }
            level = Level_FindByName("tatooine_a", NULL);
            TATOOINEA_LDATA = level;
            level = Level_FindByName("tatooine_b", NULL);
            TATOOINEB_LDATA = level;
            level = Level_FindByName("tatooine_d", NULL);
            dat_0087b1a8 = level;
            level = Level_FindByName("tatooine_e", NULL);
            TATOOINEE_LDATA = level;
            level = Level_FindByName("deathstarrescue_a", NULL);
            DEATHSTARRESCUEA_LDATA = level;
            level = Level_FindByName("deathstarrescue_b", NULL);
            DEATHSTARRESCUEB_LDATA = level;
            if (level != NULL) {
                DEATHSTARRESCUEB_LDATA->init = DeathStarRescueB_Init;
                DEATHSTARRESCUEB_LDATA->update = DeathStarRescueB_Update;
                DEATHSTARRESCUEB_LDATA->always_update = DeathStarRescueB_AlwaysUpdate;
            }
            level = Level_FindByName("deathstarrescue_c", NULL);
            DEATHSTARRESCUEC_LDATA = level;
            if (level != NULL) {
                DEATHSTARRESCUEC_LDATA->always_update = DeathStarRescueC_AlwaysUpdate;
            }
            level = Level_FindByName("deathstarrescue_d", NULL);
            dat_0087b1d0 = level;
            level = Level_FindByName("deathstarrescue_e", NULL);
            DEATHSTARRESCUEE_LDATA = level;
            level = Level_FindByName("deathstarescape_a", NULL);
            DEATHSTARESCAPEA_LDATA = level;
            if (level != NULL) {
                DEATHSTARESCAPEA_LDATA->update = DeathStarEscapeA_Update;
            }
            level = Level_FindByName("deathstarescape_b", NULL);
            DEATHSTARESCAPEB_LDATA = level;
            if (level != NULL) {
                DEATHSTARESCAPEB_LDATA->init = DeathStarEscapeB_Init;
                DEATHSTARESCAPEB_LDATA->update = DeathStarEscapeB_Update;
                DEATHSTARESCAPEB_LDATA->always_update = DeathStarEscapeB_AlwaysUpdate;
                DEATHSTARESCAPEB_LDATA->draw = DeathStarEscapeB_Draw;
            }
            level = Level_FindByName("deathstarescape_c", NULL);
            DEATHSTARESCAPEC_LDATA = level;
            if (level != NULL) {
                DEATHSTARESCAPEC_LDATA->init = DeathStarEscapeC_Init;
                DEATHSTARESCAPEC_LDATA->update = DeathStarEscapeC_Update;
                DEATHSTARESCAPEC_LDATA->reset = DeathStarEscapeC_Reset;
            }
            level = Level_FindByName("deathstarescape_d", NULL);
            DEATHSTARESCAPED_LDATA = level;
            if (level != NULL) {
                DEATHSTARESCAPED_LDATA->update = DeathStarEscapeD_Update;
            }
            level = Level_FindByName("deathstarbattle_a", NULL);
            DEATHSTARBATTLEA_LDATA = level;
            level = Level_FindByName("deathstarbattle_b", NULL);
            DEATHSTARBATTLEB_LDATA = level;
            level = Level_FindByName("deathstarbattle_c", NULL);
            DEATHSTARBATTLEC_LDATA = level;
            if (level != NULL) {
                DEATHSTARBATTLEC_LDATA->always_update = DeathStarBattleC_AlwaysUpdate;
            }
            level = Level_FindByName("deathstarbattle_d", NULL);
            DEATHSTARBATTLED_LDATA = level;
            if (level != NULL) {
                DEATHSTARBATTLED_LDATA->init = DeathStarBattleDInit;
                DEATHSTARBATTLED_LDATA->update = DeathStarBattleDUpdate;
                DEATHSTARBATTLED_LDATA->draw = DeathStarBattleDDraw;
                DEATHSTARBATTLED_LDATA->reset = DeathStarBattleDReset;
            }
            level = Level_FindByName("hothbattle_a", NULL);
            HOTHBATTLEA_LDATA = level;
            if (level != NULL) {
                HOTHBATTLEA_LDATA->init = HothBattleA_Init;
                HOTHBATTLEA_LDATA->reset = HothBattleA_Reset;
                HOTHBATTLEA_LDATA->update = HothBattleA_Update;
                HOTHBATTLEA_LDATA->draw = HothBattleA_Draw;
            }
            level = Level_FindByName("hothbattle_b", NULL);
            dat_0087b200 = level;
            level = Level_FindByName("hothbattle_c", NULL);
            dat_0087b204 = level;
            if (level != NULL) {
                dat_0087b204->init = HothBattleC_Init;
                dat_0087b204->reset = HothBattleC_Reset;
                dat_0087b204->update = HothBattleC_Update;
                dat_0087b204->draw = HothBattleC_Draw;
            }
            level = Level_FindByName("hothbattle_d", NULL);
            dat_0087b208 = level;
            level = Level_FindByName("hothbattle_e", NULL);
            HOTHBATTLEE_LDATA = level;
            if (level != NULL) {
                HOTHBATTLEE_LDATA->init = HothBattleE_Init;
                HOTHBATTLEE_LDATA->update = HothBattleE_Update;
                HOTHBATTLEE_LDATA->draw = HothBattleE_Draw;
                HOTHBATTLEE_LDATA->draw_panel = HothBattleE_Panel;
            }
            level = Level_FindByName("HothBattle_Outro", NULL);
            dat_0087b210 = level;
            level = Level_FindByName("hothescape_a", NULL);
            HOTHESCAPEA_LDATA = level;
            if (level != NULL) {
                HOTHESCAPEA_LDATA->init = HothEscapeA_Init;
                HOTHESCAPEA_LDATA->update = HothEscapeA_Update;
                HOTHESCAPEA_LDATA->reset = HothEscapeA_Reset;
            }
            level = Level_FindByName("hothescape_b", NULL);
            dat_0087b218 = level;
            if (level != NULL) {
                dat_0087b218->init = HothEscapeB_Init;
                dat_0087b218->update = HothEscapeB_Update;
                dat_0087b218->reset = HothEscapeB_Reset;
            }
            level = Level_FindByName("hothescape_c", NULL);
            HOTHESCAPEC_LDATA = level;
            if (level != NULL) {
                HOTHESCAPEC_LDATA->init = HothEscapeC_Init;
                HOTHESCAPEC_LDATA->update = HothEscapeC_Update;
                HOTHESCAPEC_LDATA->always_update = HothEscapeC_AlwaysUpdate;
                HOTHESCAPEC_LDATA->reset = HothEscapeC_Reset;
            }
            level = Level_FindByName("hothescape_d", NULL);
            dat_0087b220 = level;
            if (level != NULL) {
                dat_0087b220->init = HothEscapeD_Init;
                dat_0087b220->update = HothEscapeD_Update;
                dat_0087b220->reset = HothEscapeD_Reset;
            }
            level = Level_FindByName("AsteroidChase_A", NULL);
            ASTEROIDCHASEA_LDATA = level;
            if (level != NULL) {
                ASTEROIDCHASEA_LDATA->init = AsteroidChaseA_Init;
                ASTEROIDCHASEA_LDATA->reset = AsteroidChaseA_Reset;
                ASTEROIDCHASEA_LDATA->update = AsteroidChaseA_Update;
            }
            level = Level_FindByName("AsteroidChase_B", NULL);
            dat_0087b228 = level;
            if (level != NULL) {
                dat_0087b228->init = AsteroidChaseB_Init;
                dat_0087b228->reset = AsteroidChaseB_Reset;
                dat_0087b228->update = AsteroidChaseB_Update;
            }
            level = Level_FindByName("AsteroidChase_C", NULL);
            ASTEROIDCHASEC_LDATA = level;
            if (level != NULL) {
                ASTEROIDCHASEC_LDATA->init = AsteroidChaseC_Init;
                ASTEROIDCHASEC_LDATA->reset = AsteroidChaseC_Reset;
                ASTEROIDCHASEC_LDATA->update = AsteroidChaseC_Update;
            }
            level = Level_FindByName("AsteroidChase_D", NULL);
            ASTEROIDCHASED_LDATA = level;
            if (level != NULL) {
                ASTEROIDCHASED_LDATA->init = AsteroidChaseD_Init;
                ASTEROIDCHASED_LDATA->update = AsteroidChaseD_Update;
                ASTEROIDCHASED_LDATA->draw = AsteroidChaseD_Panel;
            }
            level = Level_FindByName("AsteroidChase_Midtro", NULL);
            ASTEROIDCHASEMITRO_LDATA = level;
            level = Level_FindByName("dagobah_a", NULL);
            dat_0087b258 = level;
            level = Level_FindByName("dagobah_d", NULL);
            dat_0087b264 = level;
            level = Level_FindByName("dagobah_e", NULL);
            dat_0087b268 = level;
            level = Level_FindByName("dagobah_e", NULL);
            dat_0087b268 = level;
            if (level != NULL) {
                dat_0087b268->init = DagobahE_Init;
            }
            level = Level_FindByName("dagobah_b", NULL);
            DAGOBAHB_LDATA = level;
            if (level != NULL) {
                DAGOBAHB_LDATA->init = DagobahB_Init;
                DAGOBAHB_LDATA->reset = DagobahB_Reset;
            }
            level = Level_FindByName("dagobah_c", NULL);
            DAGOBAHC_LDATA = level;
            if (level != NULL) {
                DAGOBAHC_LDATA->init = DagobahC_Init;
                DAGOBAHC_LDATA->draw_panel = DagobahC_Panel;
            }
            level = Level_FindByName("CloudCityTrap_A", NULL);
            CLOUDCITYTRAPA_LDATA = level;
            if (level != NULL) {
                CLOUDCITYTRAPA_LDATA->init = CloudCityTrapA_Init;
                CLOUDCITYTRAPA_LDATA->update = CloudCityTrapA_Update;
                CLOUDCITYTRAPA_LDATA->reset = CloudCityTrapA_Reset;
            }
            level = Level_FindByName("CloudCityTrap_B", NULL);
            CLOUDCITYTRAPB_LDATA = level;
            if (level != NULL) {
                CLOUDCITYTRAPB_LDATA->init = CloudCityTrapB_Init;
                CLOUDCITYTRAPB_LDATA->update = CloudCityTrapB_Update;
            }
            level = Level_FindByName("CloudCityTrap_C", NULL);
            CLOUDCITYTRAPC_LDATA = level;
            if (level != NULL) {
                CLOUDCITYTRAPC_LDATA->reset = CloudCityTrapC_Reset;
                CLOUDCITYTRAPC_LDATA->update = CloudCityTrapC_Update;
                CLOUDCITYTRAPC_LDATA->draw_panel = CloudCityTrapC_Panel;
            }
            level = Level_FindByName("CloudCityTrap_Outro", NULL);
            dat_0087b250 = level;
            level = Level_FindByName("cloudcityescape_a", NULL);
            CLOUDCITYESCAPEA_LDATA = level;
            if (level != NULL) {
                CLOUDCITYESCAPEA_LDATA->init = CloudCityEscapeA_Init;
                CLOUDCITYESCAPEA_LDATA->reset = CloudCityEscapeA_Reset;
                CLOUDCITYESCAPEA_LDATA->update = CloudCityEscapeA_Update;
                CLOUDCITYESCAPEA_LDATA->draw_panel = CloudCityEscapeA_Panel;
            }
            level = Level_FindByName("cloudcityescape_b", NULL);
            dat_0087b23c = level;
            level = Level_FindByName("cloudcityescape_c", NULL);
            CLOUDCITYESCAPEC_LDATA = level;
            if (level != NULL) {
                CLOUDCITYESCAPEC_LDATA->init = CloudCityEscapeC_Init;
                CLOUDCITYESCAPEC_LDATA->update = CloudCityEscapeC_Update;
            }
            level = Level_FindByName("jabbaspalace_a", NULL);
            JABBASPALACEA_LDATA = level;
            if (level != NULL) {
                JABBASPALACEA_LDATA->init = JabbasPalaceA_Init;
                JABBASPALACEA_LDATA->reset = JabbasPalaceA_Reset;
                JABBASPALACEA_LDATA->update = JabbasPalaceA_Update;
            }
            level = Level_FindByName("jabbaspalace_b", NULL);
            JABBASPALACEB_LDATA = level;
            if (level != NULL) {
                JABBASPALACEB_LDATA->init = JabbasPalaceB_Init;
                JABBASPALACEB_LDATA->reset = JabbasPalaceB_Reset;
            }
            level = Level_FindByName("jabbaspalace_d", NULL);
            JABBASPALACED_LDATA = level;
            if (level != NULL) {
                JABBASPALACED_LDATA->reset = JabbasPalaceD_Reset;
            }
            level = Level_FindByName("jabbaspalace_e", NULL);
            JABBASPALACEE_LDATA = level;
            if (level != NULL) {
                JABBASPALACEE_LDATA->init = JabbasPalaceE_Init;
                JABBASPALACEE_LDATA->reset = JabbasPalaceE_Reset;
                JABBASPALACEE_LDATA->update = JabbasPalaceE_Update;
                JABBASPALACEE_LDATA->draw_panel = JabbasPalaceE_Panel;
            }
            level = Level_FindByName("jabbaspalace_Outro", NULL);
            dat_0087b2b0 = level;
            level = Level_FindByName("endorbattle_a", NULL);
            ENDORBATTLEA_LDATA = level;
            if (level != NULL) {
                ENDORBATTLEA_LDATA->init = EndorBattleA_Init;
                ENDORBATTLEA_LDATA->update = EndorBattleA_Update;
            }
            level = Level_FindByName("endorbattle_b", NULL);
            ENDORBATTLEB_LDATA = level;
            level = Level_FindByName("endorbattle_c", NULL);
            ENDORBATTLEC_LDATA = level;
            level = Level_FindByName("endorbattle_d", NULL);
            ENDORBATTLED_LDATA = level;
            level = Level_FindByName("DeathStar2Battle_A", NULL);
            DEATHSTAR2BATTLEA_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLEA_LDATA->always_update = DeathStar2BattleA_AlwaysUpdate;
            }
            level = Level_FindByName("DeathStar2Battle_B", NULL);
            DEATHSTAR2BATTLEB_LDATA = level;
            level = Level_FindByName("DeathStar2Battle_D", NULL);
            DEATHSTAR2BATTLED_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLED_LDATA->init = DeathStar2BattleD_Init;
                DEATHSTAR2BATTLED_LDATA->update = DeathStar2BattleD_Update;
            }
            level = Level_FindByName("DeathStar2Battle_E", NULL);
            DEATHSTAR2BATTLEE_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLEE_LDATA->init = DeathStar2BattleFire_Init;
                DEATHSTAR2BATTLEE_LDATA->update = DeathStar2BattleFire_Update;
                DEATHSTAR2BATTLEE_LDATA->draw = DeathStar2BattleFire_Draw;
            }
            level = Level_FindByName("DeathStar2Battle_F", NULL);
            DEATHSTAR2BATTLEF_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLEF_LDATA->init = DeathStar2BattleFire_Init;
                DEATHSTAR2BATTLEF_LDATA->update = DeathStar2BattleFire_Update;
                DEATHSTAR2BATTLEF_LDATA->draw = DeathStar2BattleFire_Draw;
            }
            level = Level_FindByName("DeathStar2Battle_G", NULL);
            DEATHSTAR2BATTLEG_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLEG_LDATA->init = DeathStar2BattleFire_Init;
                DEATHSTAR2BATTLEG_LDATA->update = DeathStar2BattleFire_Update;
                DEATHSTAR2BATTLEG_LDATA->draw = DeathStar2BattleFire_Draw;
            }
            level = Level_FindByName("DeathStar2Battle_Midtro", NULL);
            dat_0087b284 = level;
            level = Level_FindByName("EmperorFight_A", NULL);
            EMPERORFIGHTA_LDATA = level;
            if (level != NULL) {
                EMPERORFIGHTA_LDATA->init = EmperorFightA_Init;
                EMPERORFIGHTA_LDATA->reset = EmperorFightA_Reset;
                EMPERORFIGHTA_LDATA->update = EmperorFightA_Update;
                EMPERORFIGHTA_LDATA->draw_panel = EmperorFightA_Panel;
            }
            level = Level_FindByName("SarlaccPit_A", NULL);
            SARLACCPITA_LDATA = level;
            if (level != NULL) {
                SARLACCPITA_LDATA->reset = SarlaccPitA_Reset;
                SARLACCPITA_LDATA->draw = SarlaccPitA_Draw;
            }
            level = Level_FindByName("SarlaccPit_B", NULL);
            SARLACCPITB_LDATA = level;
            if (level != NULL) {
                SARLACCPITB_LDATA->init = SarlaccPitB_Init;
                SARLACCPITB_LDATA->reset = SarlaccPitB_Reset;
                SARLACCPITB_LDATA->update = SarlaccPitB_Update;
            }
            level = Level_FindByName("SarlaccPit_C", NULL);
            SARLACCPITC_LDATA = level;
            if (level != NULL) {
                SARLACCPITC_LDATA->init = SarlaccPitC_Init;
                SARLACCPITC_LDATA->reset = SarlaccPitC_Reset;
                SARLACCPITC_LDATA->update = SarlaccPitC_Update;
            }
            level = Level_FindByName("lego_city", NULL);
            LEGOCITY_LDATA = level;
            if (level != NULL) {
                LEGOCITY_LDATA->reset = LegoCity_Reset;
                LEGOCITY_LDATA->update = LegoCity_Update;
            }
            level = Level_FindByName("new_town", NULL);
            NEWTOWN_LDATA = level;
            if (level != NULL) {
                NEWTOWN_LDATA->init = NewTown_Init;
                NEWTOWN_LDATA->reset = NewTown_Reset;
                NEWTOWN_LDATA->update = NewTown_Update;
            }
        } else {
            level = Level_FindByName("batcave_a", NULL);
            dat_0087af58 = level;
            HUB_LDATA = level;
            level = Level_FindByName("rooftops_a", NULL);
            dat_0087af5c = level;
            level = Level_FindByName("fairgroundbad_a", NULL);
            FAIRGROUNDBADA_LDATA = level;
            if (level != NULL) {
                FAIRGROUNDBADA_LDATA->init = FairgroundbadA_Init;
                FAIRGROUNDBADA_LDATA->update = FairgroundbadA_Update;
                FAIRGROUNDBADA_LDATA->draw = FairgroundbadA_Draw;
            }
        }
    }
    for (index = 0, level = LDataList; index < LEVELCOUNT; ++index, ++level) {
        if ((level->flags & LEVEL_STATUS) != 0 || level == STATUS_LDATA) {
            level->update = UpdateStatusScreen;
            level->draw_panel = DrawStatusScreen;
        }
    }
}
#endif

struct AREAFIXUP;
void Areas_FixUp(AREAFIXUP *fixup);
extern AREAFIXUP g_unk00940990;
// FUNCTION: LEGOBATMAN 0x004ab9d0
void FUN_004ab9d0() { Areas_FixUp(&g_unk00940990); }

extern void *g_unk00aca8a8;
extern void *g_unk00aca8c0;

// FUNCTION: LEGOBATMAN 0x004ab9e0
void CreditsGetUnk004ab9e0(char *obj, i32 *out) {
  void *v = *(void **)(obj + 0x12c);
  if (v == g_unk00aca8a8) {
    *out = 0;
    return;
  }
  if (v == g_unk00aca8c0) {
    *out = 0x14;
  }
}

// FUNCTION: LEGOBATMAN 0x004aba90
i32 Credits_GetUnk00aca694(void) { return g_unk_00aca694; }

struct CreditsObj_s {
  char pad0[0x134];
  void *p134;
};
void FUN_00644650(CreditsObj_s *obj);
void Unk00401c35(CreditsObj_s *obj, void *p, i32 a);
void FUN_005edce0(CreditsObj_s *obj);

extern "C" void NuMemCpy(void *destination, const void *source, u32 count);
void FUN_0041e450(char *out);
void Unk00601f70(char *a, char *b);
void GizmoSysStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                           i32 progress_index);
void GameAnimSys_StoreProgress(GAMEANIMSYS_s *system, i32 index);
void FUN_00655110(char *src, unsigned int *dst);

struct LP2e90 {
  char pad[0x2814];
  f32 f2814;
  char pad2[0xc];
  i32 f2824;
  char pad3[0x2e90 - 0x2828];
};
extern LP2e90 *g_lp;
extern char *g_unk009c59e0;
extern i32 g_unk009ca294;
extern char *g_unk00aca554;
void FUN_005edc80(void);
struct Unk12 {
  i32 a, b, c;
};

// STUB: LEGOBATMAN 0x004abac0
void FUN_004abac0(i32 area, i32 flag) {
  FUN_005edc80();
  i32 i;
  for (i = 0; i < 12; i++) {
    FUN_004a77e0(i, 0);
  }
  g_unk009ca294 = *(i32 *)(g_unk009c59cc + 0x7bb4);
  if (flag != 0 && area != -1) {
    i32 j;
    g_unk00aca42c = 0;
    *(Unk12 *)(g_unk009c59cc + area * 12 + 0x77d8) =
        *(Unk12 *)(g_unk009c59e0 + area * 12 + 0x77d8);
    for (j = 0; j < *(u8 *)(g_unk00aca554 + area * 0xbc + 0x85); j++) {
      i32 k = *(i16 *)(g_unk00aca554 + area * 0xbc + 0x60 + j * 2);
      memcpy(g_unk009c59cc + k * 0x54 + 0x14, g_unk009c59e0 + k * 0x54 + 0x14,
             0x54);
    }
  }
}

// STUB: LEGOBATMAN 0x004abc30
void FUN_004abc30(char *edi, char *esi, i32 flag) {
  i32 idx;
  if (edi == 0)
    return;
  if (flag) {
    char *w = *(char **)(edi + 0x130);
    if (w == 0)
      return;
    idx = *(u8 *)(w + 0x85);
  } else {
    idx = *(signed char *)(*(char **)(edi + 0x12c) + 0xd8);
  }
  FUN_0041e450(esi);
  Unk00601f70(edi, esi);
  GizmoSysStoreProgress(*(GIZMOSYS_s **)(edi + 0x2b0c), edi, idx);
  if (esi) {
    FUN_00655110(*(char **)(edi + 0x2b10), (unsigned int *)(esi + 0x2c28));
    StoreSceneProgress(*(SPROG_SCN **)(edi + 0x140), (SPROG *)esi, 0);
  }
  GameAnimSys_StoreProgress(*(GAMEANIMSYS_s **)(edi + 0x2968), idx);
  FUN_004a7a80((Unk4a7890Src *)esi, edi);
  if (esi) {
    char *p = *(char **)(edi + 0x134);
    if (esi != p) {
      NuMemCpy(esi + 0x2dbc, p + 0x2dbc, 0xc0);
    }
    struct F4abc30 {
      u32 b0 : 1;
      u32 b1 : 1;
      u32 b2 : 1;
    };
    F4abc30 *fl = (F4abc30 *)(esi + 0x2800);
    fl->b2 = *(u32 *)(edi + 0x5304);
    fl->b1 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x004abd60
void CreditsObjRelease(CreditsObj_s *obj) {
  FUN_00644650(obj);
  if (obj != 0) {
    Unk00401c35(obj, obj->p134, 0);
  }
  FUN_005edce0(obj);
}
