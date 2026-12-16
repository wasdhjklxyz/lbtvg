// gameapi/, file unknown: Customiser (Mac Customiser::*; saga
// legoapi/characters/core/customiser.cpp).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0060fa50
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0060fa80
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0060fae0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0060f8e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0060f980
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0060f990
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0060f9b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0060f9d0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x0060f9f0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x0060fa10
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x0060fa30
static void NuVec4NormInline(f32 *out, f32 *v);

struct nuvec_s;

void PlaySfx(char *name, nuvec_s *position);
i32 Hub_ClearStats();
void Text_FillInExtendedSaveInfo();
extern "C" i32 TriggerAutoSave();
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);

struct TIMER_s;
struct GAMEMENU_s {
  u8 pad[0xe0];
};
extern "C" void MenuRememberCursor(GAMEMENU_s *menu);
void MenuReset(void);
void ResetTimer(TIMER_s *timer, float time);

// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 GameMenuLevel;
// GLOBAL: LEGOBATMAN 0x00a9600c
extern TIMER_s g_unk00a9600c; // customiser timer
// GLOBAL: LEGOBATMAN 0x00aca830
extern u8 g_unk00aca830;
// GLOBAL: LEGOBATMAN 0x00aca850
extern f32 g_unk00aca850;
// GLOBAL: LEGOBATMAN 0x00acad78
extern i32 g_unk00acad78;

// GLOBAL: LEGOBATMAN 0x009c59d0
extern u8 *g_unk009c59d0; // the current character settings (0x78 bytes)
// GLOBAL: LEGOBATMAN 0x00acad30
extern u8 *g_unk00acad30; // the settings as last saved

// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 g_unk00ab0950;
// GLOBAL: LEGOBATMAN 0x00acad64
extern i32 g_unk00acad64;

class Customiser {
public:
  static i32 HasChangedSinceSave();
  static void MenuEnd();
  static void MenuSaveAndExit();
};

extern u32 g_unk00acaf84;
extern u32 g_unk00acaf88;
extern u32 g_unk00acaf8c;
extern u32 g_unk00acaf90;

extern i32 g_unk00acacf4;

// STUB: LEGOBATMAN 0x0060fb00
static f32 NuSinApproxUnk(i32 angle);
static void CustomiserEulerToMtxUnk(i32 *angles, f32 *m) {
  f32 cx = NuSinApproxUnk(angles[0] + 0x4000);
  f32 sx = NuSinApproxUnk(angles[0]);
  f32 cy = NuSinApproxUnk(angles[1] + 0x4000);
  f32 sy = NuSinApproxUnk(angles[1]);
  f32 cz = NuSinApproxUnk(angles[2] + 0x4000);
  f32 sz = NuSinApproxUnk(angles[2]);
  m[0] = cx * cy;
  m[1] = sx * cy;
  m[2] = -sy;
  m[4] = cx * sy * sz - sx * cz;
  m[5] = sx * sy * sz + cx * cz;
  m[6] = cy * sz;
  m[8] = cx * sy * cz + sx * sz;
  m[9] = sx * sy * cz - cx * sz;
  m[10] = cy * cz;
}
static f32 NuSinApproxUnk(i32 angle) { return (f32)angle; }

// STUB: LEGOBATMAN 0x0060fc10
static void CustomiserMtxMulUnk(f32 *dst, f32 *c, f32 *e) {
  f32 t[16];
  t[0] = c[0] * e[0] + c[1] * e[4] + e[8] * c[2] + e[12] * c[3];
  t[1] = e[5] * c[1] + c[0] * e[1] + e[9] * c[2] + e[13] * c[3];
  t[2] = e[6] * c[1] + c[0] * e[2] + e[10] * c[2] + e[14] * c[3];
  t[3] = 0.0f;
  t[4] = c[5] * e[4] + e[0] * c[4] + c[6] * e[8] + e[12] * c[7];
  t[5] = c[5] * e[5] + c[4] * e[1] + c[6] * e[9] + e[13] * c[7];
  t[6] = c[5] * e[6] + c[4] * e[2] + c[6] * e[10] + e[14] * c[7];
  t[7] = 0.0f;
  t[8] = c[9] * e[4] + e[0] * c[8] + c[10] * e[8] + c[11] * e[12];
  t[9] = c[9] * e[5] + c[8] * e[1] + c[10] * e[9] + c[11] * e[13];
  t[10] = c[9] * e[6] + c[8] * e[2] + c[10] * e[10] + c[11] * e[14];
  t[11] = 0.0f;
  t[12] = c[13] * e[4] + e[0] * c[12] + c[14] * e[8] + c[15] * e[12];
  t[13] = c[13] * e[5] + c[12] * e[1] + c[14] * e[9] + c[15] * e[13];
  t[14] = c[13] * e[6] + c[12] * e[2] + c[14] * e[10] + c[15] * e[14];
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

// FUNCTION: LEGOBATMAN 0x0060fef0
i32 Customiser_GetUnk00acacf4(void) { return g_unk00acacf4; }

extern i32 g_unk_acad38[];
extern i32 g_unk_acad5c[];

// FUNCTION: LEGOBATMAN 0x0060ff20
void Unk_0060ff20(i32 i, i32 v) {
  g_unk_acad5c[i] = 0;
  g_unk_acad38[i] = v;
}

// FUNCTION: LEGOBATMAN 0x0060ff40
void Unk0060ff40(u32 *buf, u32 buf_end) {
  g_unk00acaf90 = 0;
  g_unk00acaf8c = 0;
  g_unk00acaf88 = 0;
  g_unk00acaf84 = 0;
  u32 cur = *buf;
  if (cur + 0x200000 <= buf_end) {
    g_unk00acaf88 = cur;
    g_unk00acaf84 = cur;
    *buf += 0x200000;
    g_unk00acaf8c = *buf;
  }
}

// STUB: LEGOBATMAN 0x0060ff90
u8 *Unk_0060ff90(i32 idx, i32 saved) {
  u32 *base = (u32 *)g_unk00acad30;
  i32 off = idx * 15;
  u32 *p = base;
  if (saved == 0) {
    p = (u32 *)g_unk009c59d0;
  }
  return (u8 *)(p + off);
}

// STUB: LEGOBATMAN 0x0060ffc0
// inlined memcmp gets different registers (count in esi, pointers ecx/edx)
i32 Customiser::HasChangedSinceSave() {
  u8 *cur = g_unk009c59d0;
  u8 *saved = g_unk00acad30;
  if (memcmp(cur, saved, 0x78) != 0 ||
      memcmp(cur + 0x18, saved + 0x18, 0x20) != 0 || cur[0x38] != saved[0x38] ||
      cur[0x74] != saved[0x74])
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00610160
void Customiser::MenuEnd() {
  g_unk00aca830 = 1;
  g_unk00aca850 = 0.6f;
  MenuRememberCursor(&GameMenu[GameMenuLevel]);
  MenuReset();
  ResetTimer(&g_unk00a9600c, 0.0f);
  g_unk00acad78 = 0;
}

struct CustomiserChars {
  char pad0[0x84];
  i16 id_a;
  i16 id_b;
};

struct CustomiserModel {
  char pad0[3];
  u8 loaded;
};

extern CustomiserChars *g_unk00acad34;
CustomiserModel *APICharacterLoaded(i32 character_id);

extern i32 g_unk009c5874;
extern i32 g_unk00963508;
struct CustomiserOwnerView {
  char pad0[0x2b08];
  i32 *table;
};

struct PlayerView00610300 {
  char pad0[0x15b0];
  i16 id;
};
struct Chars00610300 {
  char pad0[0x84];
  i16 ids[2];
};
extern PlayerView00610300 *Player[8];
extern i32 g_unk00acad38[];

struct Customiser006101c0 {
  i32 f0;
  char pad4[0x24];
  f32 f28;
  i32 f2c;
  i32 f30;
  char pad34[0xc];
  i32 f40;
  i32 f44;
  i32 f48;
  char pad4c[0x30];
  i32 f7c;
  char pad80[0x40];
  i32 fc0;
  i32 fc4;
  i32 fc8;
  i32 fcc;
  char padd0[0x190];
  i32 f260;
  void FUN_00672490(i32 a, i32 b);
  Customiser006101c0 *Init();
};

// FUNCTION: LEGOBATMAN 0x006101c0
Customiser006101c0 *Customiser006101c0::Init() {
  Customiser006101c0 *p = this;
  i32 z = 0;
  p->f0 = z;
  p->f260 = z;
  p->fcc = z;
  p->fc8 = z;
  p->fc4 = z;
  p->fc0 = z;
  p->f48 = z;
  p->FUN_00672490(z, 0xf);
  p->FUN_00672490(1, 0xf);
  p->f7c = z;
  p->f28 = 0.0f;
  p->f44 = z;
  p->f40 = z;
  p->f30 = z;
  p->f2c = z;
  return p;
}

struct Unk610260Item {
  char *name;
  char pad[0x28];
};
struct Unk610260Chars {
  char pad[0x38];
  Unk610260Item *items;
};
i16 FUN_005ee0f0(char *name);
void *PlayerItemType_FindFromIx(i32 ix);

// FUNCTION: LEGOBATMAN 0x00610260
void *Unk_FindItemType_00610260(i32 i) {
  Unk610260Item *it = ((Unk610260Chars *)g_unk00acad34)->items +
                      ((u16 *)g_unk009c59d0)[i * 30 + 3];
  if (it == NULL) {
    return NULL;
  }
  i32 t = (u16)FUN_005ee0f0(it->name);
  return PlayerItemType_FindFromIx((i16)t);
}

// FUNCTION: LEGOBATMAN 0x00610300
i32 Customiser_GetSlotState_00610300(i32 i) {
  if (g_unk00acad38[i] == 2) {
    PlayerView00610300 *p = Player[0];
    Chars00610300 *c = (Chars00610300 *)g_unk00acad34;
    if (p == NULL || p->id != c->ids[i]) {
      if (Player[1] == NULL || Player[1]->id != c->ids[i]) {
        g_unk00acad38[i] = 0;
      }
    }
  }
  return g_unk00acad38[i];
}

struct Item00610c80 {
  i32 id;
  u32 flags;
  char pad[0x28 - 8];
};
struct CData00610c80 {
  char pad0[0x10];
  Item00610c80 *items;
  char pad1[0x48 - 0x14];
};
extern CData00610c80 *CDataList;

// FUNCTION: LEGOBATMAN 0x00610c80
void Customiser_ClearFlags_00610c80(i32 keep) {
  if (g_unk00acad34 != NULL) {
    for (i32 k = 0; k < 2; k++) {
      Item00610c80 *it =
          CDataList[((Chars00610300 *)g_unk00acad34)->ids[k]].items;
      if (it != NULL && it->id != 0) {
        do {
          if (keep == 0) {
            it->flags &= ~0x400;
          }
          it++;
        } while (it->id != 0);
      }
    }
  }
}

struct Ent00610ce0 {
  i32 v;
  char padA[0x10];
  i32 w;
  char padB[12];
};
struct World00610ce0 {
  char pad0[0x5294];
  Ent00610ce0 *tbl[1];
};
extern World00610ce0 *WORLD;

// STUB: LEGOBATMAN 0x00610ce0
i32 Customiser_Lookup_00610ce0(i32 a, i32 b) {
  if (WORLD->tbl[b] == NULL)
    return 0;
  if ((g_unk00acacf4 == 0) & 2)
    return 0;
  i32 r = -1;
  if (((CustomiserChars *)g_unk00acad34)->id_a == a)
    r = 0;
  if (((CustomiserChars *)g_unk00acad34)->id_b == a)
    r = 1;
  else if (r < 0)
    return 0;
  i32 *e = &WORLD->tbl[b][((u16 *)g_unk009c59d0)[r * 30 + b]].v;
  return *e;
}

// STUB: LEGOBATMAN 0x00610d60
i32 Customiser_Lookup_00610d60(i32 a, i32 b) {
  if (WORLD->tbl[b] == NULL)
    return 0;
  if ((g_unk00acacf4 == 0) & 2)
    return 0;
  i32 r = -1;
  if (((CustomiserChars *)g_unk00acad34)->id_a == a)
    r = 0;
  if (((CustomiserChars *)g_unk00acad34)->id_b == a)
    r = 1;
  else if (r < 0)
    return 0;
  Ent00610ce0 *e = &WORLD->tbl[b][((u16 *)g_unk009c59d0)[r * 30 + b]];
  return e->w;
}

struct CustSlot611070 {
  i32 ptr0;
  char pad4[0xc];
  i16 v10;
  char pad12[2];
  i32 p14;
  char pad18[4];
  i32 idx1c;
  struct CustSlotHolder611070 *h20;
};
struct CustSlotMtlList611070 {
  char pad0[0xc];
  void **arr;
};
struct CustSlotHolder611070 {
  char pad0[4];
  CustSlotMtlList611070 *list;
};
struct CustSlotMtl611070 {
  char pad0[0x74];
  i16 v74;
};
struct CustApiChars611070 {
  char pad0[0x1c];
  i16 *tab;
};
extern char g_unkaca988[];
extern CustApiChars611070 *apicharsys;
void FUN_007325c0(void *p);
void FUN_00728460(void *p);
void NuMtlUpdate(CustSlotMtl611070 *mtl);

// STUB: LEGOBATMAN 0x00611070
void CustomiserFlushMaterials(i32 a) {
  if (a != 0 || !g_unk00acad34 || !(g_unk00acacf4 & 1)) {
    return;
  }
  g_unk00acacf4 &= ~1;
  CustSlot611070 *base = (CustSlot611070 *)g_unkaca988;
  for (i32 off = 0x84; off < 0x88; off += 2) {
    i16 id = *(i16 *)((char *)g_unk00acad34 + off);
    if (apicharsys->tab[id] != -1) {
      CustSlot611070 *e = base;
      for (i32 i = 0; i < 0xb; i++, e++) {
        if (**(i32 **)((char *)g_unk00acad34 + i * 4) == 0 || i == 4) {
          continue;
        }
        if (e->ptr0) {
          FUN_007325c0((void *)e->ptr0);
          e->ptr0 = 0;
        } else if (e->p14) {
          i32 k = e->idx1c;
          ((CustSlotMtl611070 *)e->h20->list->arr[k])->v74 = e->v10;
          NuMtlUpdate((CustSlotMtl611070 *)e->h20->list->arr[k]);
          FUN_00728460((void *)e->p14);
        }
      }
    }
    base = (CustSlot611070 *)((char *)base + 0x18c);
  }
}

// FUNCTION: LEGOBATMAN 0x00611160
i32 CustomiserEntryLoaded(CustomiserOwnerView *o) {
  if (g_unk00acad34 != NULL && g_unk009c5874 == 0 && g_unk00963508 > -1 &&
      o != NULL && o->table != NULL && o->table[g_unk00963508] != 0) {
    return 1;
  }
  return 0;
}

struct Chars006115a0 {
  char pad0[0x118];
  i32 v[22];
};

// STUB: LEGOBATMAN 0x006115a0
void FUN_006115a0() {
  Chars006115a0 *c = (Chars006115a0 *)g_unk00acad34;
  i32 m = -1;
  if (c != 0) {
    c->v[0] = m;
    c->v[1] = m;
    c->v[2] = m;
    c->v[3] = m;
    c->v[4] = m;
    c->v[5] = m;
    c->v[6] = m;
    c->v[7] = m;
    c->v[8] = m;
    c->v[9] = m;
    c->v[10] = m;
    c->v[11] = m;
    c->v[12] = m;
    c->v[13] = m;
    c->v[14] = m;
    c->v[15] = m;
    c->v[16] = m;
    c->v[17] = m;
    c->v[18] = m;
    c->v[19] = m;
    c->v[20] = m;
    c->v[21] = m;
  }
}

struct Obj00672ed0 {
  i16 Fn(i32 i);
};
struct CData00611850 {
  char pad0[0x16];
  i16 f16;
  char pad18[0x48 - 0x18];
};
extern char **TTab;
extern i16 g_unk009cdaac;

struct Unk611640Mtl {
  char pad0[0x74];
  u16 f74;
  char pad76[0x9a - 0x76];
  u8 f9a;
};
struct Unk611640List {
  char pad0[0xc];
  Unk611640Mtl **arr;
  i32 count;
};
struct Unk611640Model {
  char pad0[3];
  u8 loaded;
  Unk611640List *list;
};
struct Unk611640Slot {
  char pad0[5];
  i8 f5;
};
void NuMtlUpdate(Unk611640Mtl *mtl);

// STUB: LEGOBATMAN 0x00611640
void FUN_00611640() {
  CustomiserChars *obj = g_unk00acad34;
  if (obj) {
    i16 *ids = &obj->id_a;
    i32 *vals = (i32 *)((char *)obj + 0x118);
    Unk611640Slot **q = (Unk611640Slot **)obj;
    for (i32 i = 0; i < 2; i++, ids++, vals += 11) {
      Unk611640Model *model = (Unk611640Model *)APICharacterLoaded(*ids);
      if (model && model->loaded) {
        i32 *v = vals;
        for (i32 j = 0; j < 11; j++, v++, q++) {
          if (*v != -1) {
            for (i32 k = 0; k < model->list->count; k++) {
              if (model->list->arr[k]->f9a == (*q)->f5) {
                model->list->arr[k]->f74 = (u16)*v;
                NuMtlUpdate(model->list->arr[k]);
              }
            }
          }
        }
        q = (Unk611640Slot **)obj;
      }
    }
  }
}

// STUB: LEGOBATMAN 0x00611850
void FUN_00611850(i32 a, i32 b) {
  i32 i;
  i32 off = 0;
  for (i = 0; i < 2; i++, off += 0x3c) {
    if (a == -1 || i == a) {
      CustomiserChars *c = g_unk00acad34;
      if (c != NULL) {
        ((CData00611850 *)CDataList)[(&c->id_a)[i]].f16 =
            ((Obj00672ed0 *)&g_unk00acad30)->Fn(i);
      }
      if (b == 0) {
        char *p = (char *)g_unk009c59d0 + off + 0x18;
        *p = 0;
        sprintf(p, "%s %i", TTab[g_unk009cdaac], i + 1);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00612290
i32 CustomiserCharactersLoaded() {
  CustomiserModel *a;
  CustomiserModel *b;
  if (g_unk00acad34 == NULL) {
    return 0;
  }
  a = APICharacterLoaded(g_unk00acad34->id_a);
  b = APICharacterLoaded(g_unk00acad34->id_b);
  if (a != NULL && a->loaded != 0 && b != NULL) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006122e0
void Customiser::MenuSaveAndExit() {
  PlaySfx("menuBack", 0);
  g_unk00acad64 = 1;
  if (g_unk00ab0950 == 0 && HasChangedSinceSave()) {
    Hub_ClearStats();
    Text_FillInExtendedSaveInfo();
    if (TriggerAutoSave() != 0) {
      MenuEnd();
      return;
    }
    MenuEnd();
    NewMenuBatte(1000, -1, -1);
    return;
  }
  MenuEnd();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_customiser_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_customiser_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_customiser_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_0060f9d0(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_0060fa30(f32 *v) { NuVec4NormInline(v, v + 4); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_0060fae0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

i32 NuStrLen(const char *s);
char *NuStrUpr(char *dst, const char *src);
#define G9C (*(char **)&g_unk009c59d0)
char *FUN_0060ff90(i32 a, i32 b);

struct CustItem00612c20 {
  i32 ptr0;
  char pad4[0x10];
  i32 p14;
  char pad18[0xc];
};
struct CustOwner00612c20 {
  char pad0[0x5294];
  CustItem00612c20 *items[0xb];
  char pad_52c0[0x2c];
};
extern i32 g_unk00acacf0;
extern void *g_unk00acaf80;
void FUN_00611640();
void NuMtlDestroy(void *material);

// STUB: LEGOBATMAN 0x00612c20
void FUN_00612c20(CustOwner00612c20 *owner) {
  if (g_unk00acad34 != NULL && (g_unk00acacf4 & 2)) {
    g_unk00acacf4 &= ~2;
    if (g_unk00acacf4 == 0) {
      FUN_00611640();
    }
    if (owner == NULL) {
      owner = (CustOwner00612c20 *)g_unk00acacf0;
      if (owner == NULL) {
        return;
      }
    }
    i32 *slot = (i32 *)((char *)owner + 0x52c0);
    i32 off = -0x5268 - (i32)owner;
    for (i32 i = 0; i < 0xb; i++, slot++) {
      CustItem00612c20 *it = *(CustItem00612c20 **)((char *)slot - 0x2c);
      if (it != NULL) {
        for (i32 j = 0; j < *(i32 *)((char *)g_unk00acad34 + off + (i32)slot);
             j++, it++) {
          if (it->ptr0 != 0) {
            if (it->ptr0 != *slot) {
              FUN_007325c0((void *)it->ptr0);
            }
            it->ptr0 = 0;
          } else if (it->p14 != 0) {
            FUN_00728460((void *)it->p14);
          }
        }
        if (*slot != 0) {
          FUN_007325c0((void *)*slot);
          *slot = 0;
        }
      }
    }
    if (g_unk00acaf80 != NULL) {
      NuMtlDestroy(g_unk00acaf80);
    }
    if (*(i32 *)((char *)owner + 0x52ec) != 0) {
      FUN_007325c0((void *)*(i32 *)((char *)owner + 0x52ec));
      *(i32 *)((char *)owner + 0x52ec) = 0;
    }
    g_unk00acad30 = NULL;
    g_unk00acacf0 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00612d50
void Customiser_UpperNames_00612d50(void) {
  i32 i;
  i32 len;
  for (i = 0; i < 2; i++) {
    NuStrUpr(G9C + i * 0x3c + 0x18, G9C + i * 0x3c + 0x18);
    len = NuStrLen(G9C + i * 0x3c + 0x18);
    for (; len < 0xc; len++) {
      FUN_0060ff90(i, 0)[len + 0x18] = ' ';
    }
    G9C[i * 0x3c + 0x24] = 0;
    FUN_00611850(i, 0);
  }
}

// STUB: LEGOBATMAN 0x006145d0
void Customiser_CopyNames_006145d0(void) {
  i32 i = 0;
  i32 k;
  i32 j;
  i32 s;
  i32 off = 0;
  if (g_unk00acad34 != NULL) {
    for (s = 0xda4; s < 0xdd4; s += 0x18) {
      for (k = 0, j = s; k < 0x16; k += 2, j += 2) {
        u8 *d = Unk_0060ff90(i, 0);
        *(u16 *)(d + k) = *(u16 *)((u8 *)g_unk00acad34 + j);
      }
      g_unk009c59d0[off + 0x3a] = 1;
      off += 0x3c;
      i++;
    }
  }
  Customiser_UpperNames_00612d50();
}

extern f32 g_unk00acad68[];
void FUN_006125f0(i32 a, void *b, u32 c, i32 d);
void ResetAnimPacket(void *packet, i32 animation);
void SetAnimTimeRandom(void *model, void *packet);

// STUB: LEGOBATMAN 0x00614650
void FUN_00614650(CustomiserOwnerView *o) {
  if (g_unk00acaf90 == 1) {
    g_unk00acaf90 = 2;
    FUN_006125f0(0, &g_unk00acaf88, g_unk00acaf8c, 1);
    g_unk00acaf90 = 3;
  }
  char *c = (char *)g_unk00acad34;
  if (c != NULL && g_unk009c5874 == 0 && g_unk00963508 > -1 && o != NULL &&
      o->table != NULL && o->table[g_unk00963508] != 0) {
    if (g_unk00acad34 != NULL) {
      c = (char *)g_unk00acad34;
      f32 *pf = g_unk00acad68;
      u8 *pb = (u8 *)(c + 0xb88);
      f32 *pq = (f32 *)(c + 0xb8c);
      char *pk = c + 0x88;
      for (i32 off = 0x84; off < 0x88; off += 2) {
        *pf = 0.0f;
        ResetAnimPacket(pk, -1);
        void *m =
            APICharacterLoaded(*(i16 *)((char *)off + (i32)g_unk00acad34));
        if (m) {
          SetAnimTimeRandom(m, pk);
        }
        pf++;
        *pq = 0.0f;
        *pb = 2;
        pq++;
        pk += 0x48;
        pb++;
      }
    }
  }
}
