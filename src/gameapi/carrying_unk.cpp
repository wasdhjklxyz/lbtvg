// gameapi/carrying_unk.cpp: placed by tools/new.py; file name unproven.

#include "gameobject_unk.h"

// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 LEGOCONTEXT_SUPERCARRY;

// FUNCTION: LEGOBATMAN 0x00645450
i32 SuperCarry_Carrying(GameObject_s *object) {
  if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY) {
    if (object->b9d9 == 2 || object->b9d9 == 3 || object->b9d9 == 6)
      return 1;
  }
  return 0;
}

struct GIZMOBLOWUPTYPE_s;

struct GIZMOBLOWUP_s {
  u8 pad0[0xb0];
  GIZMOBLOWUPTYPE_s *type; // 0xb0
};

struct Unk645490Tech {
  char pad0[0xa0];
  u32 fa0;
  char pad1[0x122 - 0xa4];
  u8 b122;
};
struct Unk645490Obj {
  char pad0[0x9bc];
  Unk645490Tech *tech;
  char pad1[0x9db - 0x9c0];
  char b9db;
  char pad2[0x9e4 - 0x9dc];
  u32 f9e4;
};
void FUN_00642b70(void *key);
void FUN_00643ec0(void *obj, i32 mode);

// STUB: LEGOBATMAN 0x00645490
void FUN_00645490(Unk645490Obj *o) {
  if (LEGOCONTEXT_SUPERCARRY != -1) {
    if (o->b9db == LEGOCONTEXT_SUPERCARRY) {
      Unk645490Tech *t = o->tech;
      if (t != 0 && (t->b122 & 1) && (t->fa0 & 0x50800000) == 0 &&
          (o->f9e4 & 0x20000000) == 0) {
        FUN_00642b70(o);
        FUN_00643ec0(o, 1);
        o->b9db = (char)0xff;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00645500
GIZMOBLOWUP_s *SuperCarry_CarryingType(GameObject_s *object,
                                       GIZMOBLOWUPTYPE_s *type) {
  if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY &&
      type != 0) {
    // 0x9bc holds the carried blowup while super-carrying.
    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)object->techno;
    if (blowup != 0 && blowup->type == type && object->b9d9 != 4 &&
        object->b9d9 != 1)
      return blowup;
  }
  return 0;
}

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00646f60
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00647000
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct HUBMINIKITPIECE_s {
  nuhspecial_s special; // 0x00
  numtx_s matrix;       // 0x0c
  u8 pad4c[0x64 - 0x4c];
  u8 direction; // 0x64
  u8 pad65[2];
  u8 direction_index; // 0x67
};

struct MINIKIT {
  nugscn_s *gscn;            // 0x00
  HUBMINIKITPIECE_s *pieces; // 0x04
  u8 piece_count;            // 0x08
  i8 field_0x9;              // 0x09
  i16 id;                    // 0x0a
  nuhspecial_s shadow;       // 0x0c
};

struct MiniKitCharData_s {
  u8 pad0[0xc];
  char *file; // 0x0c
  u8 pad10[0x48 - 0x10];
};

// GLOBAL: LEGOBATMAN 0x00acb81c
extern MiniKitCharData_s *CDataList;
// GLOBAL: LEGOBATMAN 0x00966804
extern char *minikit_direction_names[6];

int sprintf(char *buf, const char *fmt, ...);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);

extern i32 CHARCOUNT;

extern MINIKIT **Char_MiniKit;

// from saga-pc legoapi/minikits.cpp
// FUNCTION: LEGOBATMAN 0x00647020
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end) {
  buffer->addr = (buffer->addr + 3) & ~3u;
  Char_MiniKit = (MINIKIT **)buffer->void_ptr;
  buffer->addr += (u32)CHARCOUNT * 4u;
}

extern char g_unk0096683c[];
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *str, const char *ext);

// FUNCTION: LEGOBATMAN 0x00647050
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf,
                  variptr_u *buf_end) {
  char path[256];
  minikit->gscn = 0;
  minikit->pieces = 0;
  minikit->piece_count = 0;
  minikit->field_0x9 = -1;
  minikit->id = (i16)id;
  if (id != -1) {
    i32 plane;
    NuStrCpy(path, g_unk0096683c);
    NuStrCat(path, CDataList[id].file);
    NuStrCat(path, "\\");
    NuStrCat(path, CDataList[id].file);
    NuStrCat(path, ".gsc");
    buf->addr = (buf->addr + 3) & ~3;
    plane = NuMtlSetCurrentRenderPlane(1);
    minikit->gscn = NuGScnRead(buf, *buf_end, path);
    NuMtlSetCurrentRenderPlane(plane);
  }
}

struct PulseMsg_s {
  char *text;     // 0x00
  void *position; // 0x04
  u32 pad8;
  f32 scale; // 0x0c
  u32 pad10;
  u8 r, g, b; // 0x14
  u8 alpha;   // 0x17
  u32 flags;  // 0x18
  u32 pad1c[12];
  u16 w4c;
  u8 b4e;
  u8 b4f;
};

extern PulseMsg_s AddGameMsg_Default;
extern char *g_unk00a95800;
extern f32 g_unk00a96028;
f32 NuFmod(f32 a, f32 b);
void *AddGameMsg(PulseMsg_s *message);

// FUNCTION: LEGOBATMAN 0x00645550
void *AddPulseGameMsg(void *position, f32 intensity) {
  PulseMsg_s msg;
  msg = AddGameMsg_Default;
  msg.scale = 2.5f;
  msg.text = g_unk00a95800;
  msg.position = position;
  msg.flags = 0x87;
  msg.b4f = 4;
  msg.alpha =
      (u8)(i32)((f32)(u8)(i32)(NuSinApprox(
                                   (u16)(i32)(NuFmod(g_unk00a96028, 0.5f) *
                                              2.0f * 65536.0f)) *
                                   48.0 +
                               80.0) *
                intensity);
  return AddGameMsg(&msg);
}

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// STUB: LEGOBATMAN 0x00647150
// logic and layout right; orig pushes esi only after the gscn test (cmp
// [ebp], 0), ours pushes it first and compares against a zeroed esi.
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf,
                        variptr_u *buf_end) {
  if (minikit->gscn != 0) {
    i32 direction_counts[6] = {0};
    char name[64];

    buf->addr = (buf->addr + 3) & ~3;
    minikit->pieces = (HUBMINIKITPIECE_s *)buf->addr;
    minikit->piece_count = 0;

    for (i32 index = 0; index < count; ++index) {
      for (i32 direction = 0; direction < 6; ++direction) {
        sprintf(name, "%s_%s_%i", CDataList[minikit->id].file,
                minikit_direction_names[direction], index);
        if (NuSpecialFind(minikit->gscn,
                          &minikit->pieces[minikit->piece_count].special, name,
                          1) == 0)
          continue;
        minikit->pieces[minikit->piece_count].matrix = *NuSpecialGetInstanceMtx(
            &minikit->pieces[minikit->piece_count].special);
        minikit->pieces[minikit->piece_count].direction = direction;
        minikit->pieces[minikit->piece_count].direction_index =
            direction_counts[direction]++;
        ++minikit->piece_count;
      }
    }

    sprintf(name, "%s_shadow", CDataList[minikit->id].file);
    NuSpecialFind(minikit->gscn, &minikit->shadow, name, 1);

    if (minikit->piece_count > 0)
      buf->addr += minikit->piece_count * sizeof(HUBMINIKITPIECE_s);
    else
      minikit->pieces = 0;
  } else {
    minikit->field_0x9 = -1;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_carrying_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include <stddef.h>

extern "C" void NuRndrEndReflectionRender(void);

void NuRndrStartReflectionRender(i32);

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc legoapi/minikits.cpp
// FUNCTION: LEGOBATMAN 0x00647310
void CharMiniKit_Draw(i32 id, NUMTX *matrix, i32 reflection_axis,
                      f32 reflection_plane, f32 reflection_height) {
  MINIKIT *kit;
  i32 i;
  if (Char_MiniKit == NULL) {
    return;
  }
  kit = Char_MiniKit[id];
  if (kit == NULL) {
    return;
  }
  for (i = 0; i < kit->piece_count; ++i) {
    NUMTX draw_matrix;
    NUMTX reflected;
    if (NuSpecialExistsFn(&kit->pieces[i].special) == 0) {
      continue;
    }
    draw_matrix = kit->pieces[i].matrix;
    NuMtxMul(&draw_matrix, &draw_matrix, matrix);
    NuSpecialDrawAt(&kit->pieces[i].special, &draw_matrix);
    if (reflection_axis != 0 && reflection_plane != 2000000.0f &&
        MatrixReflection(&draw_matrix, reflection_axis, reflection_plane,
                         reflection_height, &reflected) != 0) {
      NuRndrStartReflectionRender(0);
      NuSpecialDrawAt(&kit->pieces[i].special, &reflected);
      NuRndrEndReflectionRender();
    }
  }
}

struct AreaData006477f0 {
  char pad0[0x7c];
  u32 flags;
  char pad1[0xbc - 0x80];
};
extern AreaData006477f0 *ADataList;
extern int AREACOUNT;

struct Unk647660Flags {
  char pad0[0x7c];
  u32 flags;
};
struct Unk647660Obj {
  char pad0[0x130];
  Unk647660Flags *f130;
  char pad134[0x297c - 0x134];
  void *p297c;
  i32 i2980;
  u8 b2984;
  char pad2985[0x29c8 - 0x2985];
  i32 **p29c8;
};
extern i32 CHARCOUNT;
extern i32 *g_unk00ad1158;
extern i32 g_unk00ad10cc;
extern i32 g_unk00a958bc;
void FUN_007325c0(void *p);

// FUNCTION: LEGOBATMAN 0x00647660
void Unk647660_Free(Unk647660Obj *o) {
  i32 i;
  if (o->p297c) {
    FUN_007325c0(o->p297c);
    o->p297c = 0;
    o->i2980 = 0;
    o->b2984 = 0;
  }
  if (o->p29c8) {
    if (o->f130 && (o->f130->flags & 5) == 5) {
      if (g_unk00ad1158) {
        for (i = 0; i < CHARCOUNT; i++) {
          if (o->p29c8[i] && *o->p29c8[i]) {
            FUN_007325c0((void *)*o->p29c8[i]);
            *o->p29c8[i] = 0;
          }
          g_unk00ad1158[i] = 0;
        }
        g_unk00a958bc = g_unk00ad10cc;
      }
    } else {
      for (i = 0; i < AREACOUNT; i++) {
        if (o->p29c8[i] && *o->p29c8[i]) {
          FUN_007325c0((void *)*o->p29c8[i]);
          *o->p29c8[i] = 0;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006477f0
int AreaCheck_006477f0(char *p, u32 mask) {
  if (!p) {
    return 1;
  }
  u32 m = mask | 0x10;
  for (int i = 0; i < AREACOUNT; i++) {
    if ((m & ADataList[i].flags) == m && p[6 + i * 12] == 0) {
      return 0;
    }
  }
  return 1;
}

struct Unk00647eb0Msg {
  char pad0[0xe2];
  u16 fe2;
  char pade4[0xfa - 0xe4];
  u16 ffa;
};
extern f32 g_unk00a95ff0;
i32 FindGameMsgs(i32 type, i32 unused, i32 clear, i32 player, void *buf,
                 Unk00647eb0Msg **out);

struct Unk00647b60Obj {
  char pad0[0xc0];
  f32 fc0;
  char padc4[0xe0 - 0xc4];
  u16 fe0;
  u16 fe2;
  char pade4[0xfa - 0xe4];
  u16 ffa;
};
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00647b60
void FUN_00647b60(Unk00647b60Obj *o) {
  o->fe2 = (u16)(i32)((f32)o->ffa / o->fc0 * FRAMETIME +
                      (FRAMETIME * 16384.0 + (f64)o->fe2));
  o->fe0 = (u16)(i32)(NuSinApprox(o->fe2 * 2) * 1820.0);
}

// FUNCTION: LEGOBATMAN 0x00647eb0
void FUN_00647eb0(void) {
  Unk00647eb0Msg *msgs[0x80];
  i32 n = FindGameMsgs(5, 0, 0, -1, 0, msgs);
  for (i32 i = 0; i < n; i++) {
    msgs[i]->fe2 = (u16)(i32)(NuFmod(g_unk00a95ff0, 4.0f) * 0.25 * 65536.0);
    msgs[i]->ffa = 0;
  }
}

struct Unk00647f80Save {
  char pad0[5];
  u8 count5;
  char pad6[6];
};
struct Unk00647f80Rec {
  char name[8];
  i16 idx;
  char pada[2];
};
struct Unk00647f80Entry {
  char names[0x50];
  u8 n;
  char pad51[3];
};
extern Unk00647f80Save *g_unk00aca594;
extern Unk00647f80Entry *g_unk00aca8fc;
extern i32 g_unk00aca428;
extern Unk00647f80Rec g_unk00ad10e0[];

// FUNCTION: LEGOBATMAN 0x00647f80
void FUN_00647f80(i32 idx) {
  if (idx != -1 && g_unk00aca594 != 0 && g_unk00aca8fc != 0) {
    for (i32 i = 0; i < g_unk00aca428; i++) {
      if (g_unk00aca594[idx].count5 < 10)
        g_unk00aca594[idx].count5++;
      i32 k = g_unk00ad10e0[i].idx;
      if (g_unk00aca8fc[k].n < 10) {
        NuStrCpy(g_unk00aca8fc[k].names + g_unk00aca8fc[k].n * 8,
                 g_unk00ad10e0[i].name);
        g_unk00aca8fc[k].n++;
      }
    }
  }
}

struct Unk00648040Ent {
  void *ptr;
  i32 val;
  u8 flag;
  char pad[0x0f];
};
struct Unk00648040Obj {
  char pad[0x2994];
  Unk00648040Ent ents[2];
};
void FUN_007325c0(void *p);

// FUNCTION: LEGOBATMAN 0x00648040
void FUN_00648040(Unk00648040Obj *o) {
  for (i32 i = 0; i < 2; i++) {
    if (o->ents[i].ptr != 0) {
      FUN_007325c0(o->ents[i].ptr);
      o->ents[i].ptr = 0;
      o->ents[i].val = 0;
      o->ents[i].flag = 0;
    }
  }
}
