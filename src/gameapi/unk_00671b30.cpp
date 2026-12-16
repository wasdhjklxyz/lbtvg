// gameapi/unk_00671b30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// STUB: LEGOBATMAN 0x00671d10
static void MtxCopy_00671d10(f32 *dst, f32 *src) {
  for (int i = 0; i < 16; i++) {
    dst[i] = src[i];
  }
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00671d70
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00671dd0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// FUNCTION: LEGOBATMAN 0x00671b30
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00671b90
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00671c30
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00671c40
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00671c60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00671c80
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00671ca0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00671cc0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00671ce0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x00671d00
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00671b30(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00671b30(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00671c80(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00671ce0(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00671dd0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

i32 qrand(void);

struct NuVecAng_s {
  f32 x, y, z;
  i16 ax, ay, az;
};

// STUB: LEGOBATMAN 0x00671e10
static void MtxMul_00671e10(f32 *dst, f32 *c, f32 *e) {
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
  MtxCopy_00671d10(dst, t);
}

// FUNCTION: LEGOBATMAN 0x00672020
void __stdcall Vec_SetRandomZ(NuVecAng_s *v) {
  v->az = 0;
  v->z = qrand() * 1.5259021893143654e-05 * 0.5 * 0.5;
  v->ax = 0;
  v->ay = 0;
  v->y = 0.0f;
  v->x = 0.0f;
}

struct NameFlag00672220 {
  const char *name;
  u32 a;
  u32 b;
};

extern NameFlag00672220 g_nameFlags00672220[];

struct Obj00672220 {
  char pad0[0x910];
  const char *name;
};

struct Out00672220 {
  char pad0[0x14];
  u32 a;
  u32 b;
};

extern "C" int NuStrICmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x00672220
void __stdcall Obj_ApplyNameFlags(Out00672220 *out, Obj00672220 *obj) {
  NameFlag00672220 *e = g_nameFlags00672220;
  if (e->name != 0) {
    do {
      if (NuStrICmp(obj->name, e->name) == 0) {
        out->a |= e->a;
        out->b |= e->b;
        return;
      }
      e++;
    } while (e->name != 0);
  }
}

struct Unk672520View {
  char pad0[0x4c];
  i32 vals[8];
  f32 weights[8];
  i32 Get(i32 i);
};

struct Unk6723b0View {
  char pad0[0x80];
  i32 v[16];
  i32 Sum();
  i32 FindNth(i32 n);
};

struct Unk672310Inner {
  char pad0[0x2c];
  char *tbl[11];
  char pad1[0x17c - 0x58];
  u8 ids[11];
};

struct Unk672310View {
  char pad0[4];
  Unk672310Inner *inner;
  u32 Mask(u16 *idx, i32 sel, i32 unused, i32 mode);
};

extern i32 GAMEDEMO;
i32 Game_100PercentComplete();
i32 Collection_FindIndex(i32 id, void *list, i32 count);
i32 Collection_Got(i32 id);
i32 FUN_00640950(i32 a, u32 mask);

struct Entry672270 {
  char pad0[4];
  u16 id;
  char pad6[0xb];
  u8 b11;
  u16 f12;
  u32 f14;
};

// FUNCTION: LEGOBATMAN 0x00672270
i32 __stdcall Entry_Available_00672270(Entry672270 *e) {
  if (GAMEDEMO) {
    if (!(e->f12 & 0x10))
      goto ok;
    return 0;
  }
  if ((e->f12 & 0x180) && !Game_100PercentComplete())
    return 0;
  if (e->id != 0xffff) {
    if (Collection_FindIndex((i16)e->id, 0, 0) == -1)
      goto ok;
    if (!Collection_Got((i16)e->id))
      return 0;
  }
  {
    u32 m = e->f14 & 0xc;
    if (m && !FUN_00640950(-1, m))
      return 0;
  }
  if (e->b11 != 0xff && !FUN_00640950((i8)e->b11, 0))
    return 0;
ok:
  return 1;
}

// STUB: LEGOBATMAN 0x00672310
u32 Unk672310View::Mask(u16 *idx, i32 sel, i32 unused, i32 mode) {
  u32 r = 0;
  u8 *id = inner->ids;
  char **t = inner->tbl;
  for (i32 i = 0; i < 11; i++, id++, t++) {
    if (*id != 0xff && !((*t)[idx[i] * 0x2c + 0x12] & 0x40)) {
      if (mode == 0) {
        if (i != sel) {
          r |= 1 << *id;
        }
      } else if (mode == 1) {
        if (i == sel) {
          r |= 1 << *id;
        }
      }
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00672380
i32 Unk6723b0View::FindNth(i32 n) {
  i32 count = 0;
  for (i32 i = 0; i < 16; i++) {
    if (v[i] != 0) {
      if (count == n) {
        return i;
      }
      count++;
    }
  }
  return 16;
}

// FUNCTION: LEGOBATMAN 0x006723b0
i32 Unk6723b0View::Sum() {
  i32 s = 0;
  for (i32 i = 0; i < 16; i++)
    s += v[i];
  return s;
}

struct Unk672460View {
  char pad0[0x1bc];
  f32 f1bc[1];
  i32 Check(i32 i);
};

struct Unk6723e0Player {
  char pad0[0x1fc];
  u32 flags1fc;
  u32 Bit7() const { return (flags1fc >> 7) & 1; }
};
extern Unk6723e0Player *Player[2];

struct Unk6723e0View {
  char pad0[0x7c];
  i32 f7c;
  i32 Select(i32 arg);
};

// STUB: LEGOBATMAN 0x006723e0
i32 Unk6723e0View::Select(i32 arg) {
  u32 p1 = Player[0]->Bit7();

  if (p1 && (Player[1]->flags1fc & 0x80)) {
    return arg;
  }
  if (p1) {
    i32 v = f7c;
    if ((v && arg == 1) || (!v && arg == 0)) {
      return 0;
    }
  }
  if (Player[1]->flags1fc & 0x80) {
    i32 v = f7c;
    if ((v && arg == 0) || (!v && arg == 1)) {
      return 1;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00672460
i32 Unk672460View::Check(i32 i) {
  return *(f32 *)((char *)this + i * 0x60 + 0x1bc) < 2.0f;
}

struct Unk672490View {
  char pad0[0x4c];
  i32 f4c[2];
  f32 f54[16];
  i32 w[16];
  void Fn(i32 a, i32 b);
};

// STUB: LEGOBATMAN 0x00672490
void Unk672490View::Fn(i32 a, i32 b) {
  i32 total = 0;
  i32 *p = w;
  for (i32 k = 0; k < 4; k++, p += 4) {
    i32 s = p[0] + p[1];
    s += p[3];
    s += p[2];
    total += s;
  }
  for (i32 i = 0; i < total; i++) {
    i32 n = 0;
    i32 j = 0;
    do {
      if (w[j]) {
        if (n == i)
          goto found;
        n++;
      }
      j++;
    } while (j < 16);
    j = 16;
  found:
    if (j == b) {
      *(i32 *)((char *)this + a * 4 + 0x4c) = b;
      f32 f = (f32)i;
      *(f32 *)((char *)this + a * 4 + 0x64) = f;
      *(f32 *)((char *)this + a * 4 + 0x54) = f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00672520
i32 Unk672520View::Get(i32 i) {
  if (weights[i] == 0.0f)
    return vals[i];
  return 0x10;
}

extern char g_flag_00aca818;
extern char g_flag_00aca819;

struct Unk672870Vec {
  f32 x, y, z, w;
};
struct __declspec(align(16)) Unk672870Al {
  f32 x, y, z, w;
};
extern char *GameCam;

// STUB: LEGOBATMAN 0x00672870
void __stdcall FUN_00672870(Unk672870Vec *pos, Unk672870Vec *fwd,
                            Unk672870Vec *right, Unk672870Vec *up) {
  Unk672870Al ta;
  Unk672870Vec r;
  Unk672870Vec &t = *(Unk672870Vec *)&ta;
  Unk672870Vec &c = t;
  c.x = *(f32 *)(GameCam + 0x11c);
  c.y = *(f32 *)(GameCam + 0x120);
  c.z = *(f32 *)(GameCam + 0x124);
  r.x = c.x - pos->x;
  r.y = c.y - pos->y;
  r.z = c.z - pos->z;
  fwd->x = r.x;
  fwd->y = r.y;
  fwd->z = r.z;
  fwd->w = r.w;
  t = *fwd;
  t.y = 0.0f;
  NuVecCross((struct nuvec_s *)&r, (struct nuvec_s *)fwd, (struct nuvec_s *)&t);
  right->x = r.x;
  right->y = r.y;
  right->z = r.z;
  right->w = r.w;
  NuVecNorm((struct nuvec_s *)right, (struct nuvec_s *)right);
  right->w = 1.0f;
  NuVecCross((struct nuvec_s *)&t, (struct nuvec_s *)fwd,
             (struct nuvec_s *)right);
  up->x = t.x;
  up->y = t.y;
  up->z = t.z;
  up->w = t.w;
  NuVecNorm((struct nuvec_s *)up, (struct nuvec_s *)up);
  up->w = 1.0f;
}

struct nuvec_s;
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);
extern char *g_unk00936e6c;
extern char *g_unk00936e70;

// STUB: LEGOBATMAN 0x00672980
void __stdcall FUN_00672980(Unk672870Vec *pos, f32 value, i32 count) {
  if (count <= 10) {
    Unk672870Al fwd, right, up;
    FUN_00672870(pos, (Unk672870Vec *)&fwd, (Unk672870Vec *)&right,
                 (Unk672870Vec *)&up);
    f32 s = (f32)(value * 0.75 * 2.1);
    Unk672870Vec d;
    d.x = up.x * s;
    d.y = up.y * s;
    d.z = up.z * s;
    Unk672870Vec p;
    p.x = pos->x + d.x;
    p.y = d.y + pos->y;
    p.z = pos->z + d.z;
    AddGameMessage(g_unk00936e6c, (nuvec_s *)&p, 0.75f, 0, 0.75f, 255, 255, 255,
                   0x87, 0.0f);
    Unk672870Vec q;
    q.x = pos->x - d.x;
    q.y = pos->y - d.y;
    q.z = pos->z - d.z;
    p.x = q.x;
    p.y = q.y;
    p.z = q.z;
    p.w = q.w;
    AddGameMessage(g_unk00936e70, (nuvec_s *)&p, 0.75f, 0, 0.75f, 255, 255, 255,
                   0x87, 0.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x00672ad0
void __stdcall Unk_GetModes_00672ad0(i32 *a, i32 *b) {
  if (g_flag_00aca818) {
    if (!g_flag_00aca819) {
      *a = 0;
      *b = 1;
      return;
    }
  } else if (g_flag_00aca819) {
    *a = 1;
    *b = 1;
    return;
  }
  *a = 0;
  *b = 2;
}

extern char *Game_AreaSave;
i32 AreaCheck_006477f0(char *p, u32 mask);
i32 Game_100PercentComplete();

struct Unk672c00View {
  char pad0[0x12];
  u16 flags12;
  char pad14[0x14];
  i32 mode28;
};

struct Unk672b80World {
  char pad0[0x14];
  i32 f14;
  char pad18[0x130 - 0x18];
  char *p130;
  char pad134[0x5294 - 0x134];
  char *arr5294[1];
};
Unk672b80World *WorldInfo_CurrentlyActive(void);
int NuSpecialExistsFn(void *sp);

struct Unk672b80Entry {
  char pad0[4];
  char b4;
};

struct Unk672b80View {
  char pad0[4];
  Unk672b80Entry **p4;
  i32 Exists(i32 a, i32 b);
};

// STUB: LEGOBATMAN 0x00672b80
i32 Unk672b80View::Exists(i32 a, i32 b) {
  if (a == 3 || a == 4) {
    return 1;
  }
  Unk672b80World *w = WorldInfo_CurrentlyActive();
  if (w == 0 || w->p130 == 0 || !(w->p130[0x7c] & 0x40)) {
    return 1;
  }
  char *base = w->arr5294[a];
  if (base == 0) {
    return 0;
  }
  char *sp = base + b * 0x24;
  if (p4[a]->b4 != 0) {
    if (NuSpecialExistsFn(sp + 4) != 0) {
      return 1;
    }
    return 0;
  }
  if (*(i32 *)(sp + 0x14) != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00672c00
i32 __stdcall Unk_Check_00672c00(Unk672c00View *p) {
  if (p->mode28 == 1 && !AreaCheck_006477f0(Game_AreaSave, 0x4000)) {
    return 0;
  }
  if (p->mode28 == 2 && !AreaCheck_006477f0(Game_AreaSave, 0x8000)) {
    return 0;
  }
  if ((p->flags12 & 0x180) && !Game_100PercentComplete()) {
    return 0;
  }
  return 1;
}

struct Ent00672ed0 {
  u16 w0;
  u16 w2;
  u16 w4;
  char pad6[0x3a - 6];
  u8 b3a;
};
struct Rec00672ed0 {
  char pad0[4];
  i16 s4;
  i16 s6;
  char pad8[0x12 - 8];
  u8 f12;
  char pad13[0x2c - 0x13];
};
struct Tab00672ed0 {
  char pad0[0x2c];
  Rec00672ed0 *t2c;
  Rec00672ed0 *t30;
  Rec00672ed0 *t34;
};
struct Cd00672ed0 {
  char pad0[0x16];
  i16 s16;
  char pad18[0x48 - 0x18];
};
struct Cls00672ed0 {
  char pad0[4];
  Tab00672ed0 *p4;
  i32 Fn(i32 x);
};
Ent00672ed0 *FUN_0060ff90(i32 x, i32 y);
extern Cd00672ed0 *CDataList;
extern i32 g_unk009631b8;

extern i32 g_unk009c5a00;
i16 FUN_005ee0f0(char *name);
void *PlayerItemType_FindFromIx(i32 ix);

struct Ent00672d90 {
  char *name;
  char pad4[0xe];
  u16 f12;
};
struct Tab00672d90 {
  char pad0[0x2c];
  Ent00672d90 *t[1];
};
struct Cls00672d90 {
  char pad0[4];
  Tab00672d90 *p4;
  i32 Fn(i32 a, i32 b);
};

struct CustomiserInternal {
  i32 FindSetFromName(char *name);
};

// FUNCTION: LEGOBATMAN 0x00672c60
i32 CustomiserInternal::FindSetFromName(char *name) {
  if (NuStrICmp(name, "hat") == 0)
    return 0;
  if (NuStrICmp(name, "hair") == 0)
    return 1;
  if (NuStrICmp(name, "head") == 0)
    return 2;
  if (NuStrICmp(name, "cape") == 0)
    return 7;
  if (NuStrICmp(name, "body") == 0)
    return 8;
  if (NuStrICmp(name, "arm") == 0)
    return 5;
  if (NuStrICmp(name, "hand") == 0)
    return 6;
  if (NuStrICmp(name, "weapon") == 0)
    return 3;
  if (NuStrICmp(name, "special") == 0)
    return 4;
  if (NuStrICmp(name, "under_pants") == 0)
    return 9;
  if (NuStrICmp(name, "legs") == 0)
    return 10;
  return -1;
}

// STUB: LEGOBATMAN 0x00672d90
i32 Cls00672d90::Fn(i32 a, i32 b) {
  Ent00672d90 *e = (Ent00672d90 *)((char *)p4->t[a] + b * 0x2c);
  if (g_unk009c5a00 != 0) {
    if (a == 7) {
      return 0;
    }
    if (a == 3) {
      return PlayerItemType_FindFromIx(FUN_005ee0f0(e->name)) != 0;
    }
  }
  i32 ok;
  if ((e->f12 & 0x40) || ((Unk672b80View *)this)->Exists(a, b) != 0) {
    ok = 1;
  } else {
    ok = 0;
  }
  i32 c = Unk_Check_00672c00((Unk672c00View *)((char *)p4->t[a] + b * 0x2c));
  i32 av =
      Entry_Available_00672270((Entry672270 *)((char *)p4->t[a] + b * 0x2c));
  if (ok && c && av) {
    return 1;
  }
  return 0;
}

struct Cls00672e50 {
  char pad0[4];
  struct {
    char pad[0x58];
    i32 cnt[1];
  } *p4;
  i32 Fn(i32 start, i32 cat, i32 step);
};

// FUNCTION: LEGOBATMAN 0x00672e50
i32 Cls00672e50::Fn(i32 start, i32 cat, i32 step) {
  i32 n = p4->cnt[cat];
  if (p4 != 0) {
    i32 i = 0;
    if (n > 0) {
      i32 cur = start;
      do {
        cur += step;
        if (step > 0 && cur >= n) {
          cur = 0;
        } else if (step < 0 && cur < 0) {
          cur = n - 1;
        }
        if (((Cls00672d90 *)this)->Fn(cat, cur) != 0) {
          break;
        }
        i++;
      } while (i < n);
      return cur;
    }
    return start;
  }
  return start;
}

// STUB: LEGOBATMAN 0x00672ed0
i32 Cls00672ed0::Fn(i32 x) {
  Ent00672ed0 *e = FUN_0060ff90(x, 0);
  i32 v = -1;
  if (e->b3a != 0) {
    Tab00672ed0 *t = p4;
    u32 i0 = e->w0;
    Rec00672ed0 *base = t->t2c;
    Rec00672ed0 *r = &base[i0];
    u32 i4 = e->w4;
    Rec00672ed0 *b34 = t->t34;
    if (!(r->f12 & 0x20) && !(b34[i4].f12 & 1)) {
      v = r->s6;
      if (v == -1) {
        v = r->s4;
      }
    }
  }
  if (v == -1) {
    Rec00672ed0 *q = &p4->t30[e->w2];
    v = q->s6;
    if (v == -1) {
      v = q->s4;
      if (v == -1) {
        return g_unk009631b8;
      }
    }
  }
  return CDataList[v].s16;
}

#include <stdlib.h>
extern f32 g_unk009686c0;
extern f32 g_unk00a95ff0;
extern f32 g_unk00ad2a20[];
extern f32 g_unk0086ede8[];
struct Vec00674140 {
  char pad[0x40];
};
extern Vec00674140 g_unk00acae30[];
i32 Customiser_GetSlotState_00610300(i32 i);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Cls00674140 {
  char pad0[0x2c];
  i32 f2c[1];
  char pad1[0x54 - 0x30];
  f32 f54[2];
  f32 f5c[6];
  f32 f74[6];
  char pad2[0xc0 - 0x8c];
  i32 fc0[2];
  i32 fc8[1];
  void Fn(i32 i, i32 d);
};

void PlaySfx(char *name, nuvec_s *position);
void NewBuzzFrames(void *pad, i32 frames, i32 a);
void FUN_00611850(i32 x, i32 y);
extern void *g_unk00a96388[];
extern f32 g_unk0086ed20;
struct Ent00673ef0 {
  char pad0[0x3a];
  u8 b3a;
};
struct Ent00673ef0 *FUN_0060ff90_2(i32 x, i32 y);
struct Cls00673ef0 {
  char pad0[4];
  struct {
    char pad[0x58];
    i32 cnt[11];
  } *p4;
  char pad8[0x7c - 8];
  i32 f7c;
  char pad80[0x188 - 0x80];
  f32 f188[1];
  void RandomizeCharacter(i32 i);
};

struct Cls00673370 {
  char pad0[4];
  struct {
    char pad[0x58];
    i32 cnt[11];
  } *p4;
  char pad8[0x80 - 8];
  i32 f80[13];
  i32 fb4;
  i32 fb8;
  i32 fbc;
  i32 fc0;
  i32 fc4;
  i32 fc8;
  i32 fcc;
  void FUN_00673130(i32 a, i32 b);
  void Fn();
};

// FUNCTION: LEGOBATMAN 0x00673370
void Cls00673370::Fn() {
  for (i32 i = 0; i < 2; i++) {
    if (Customiser_GetSlotState_00610300(i) == 2) {
      FUN_00673130(i, 1);
    }
  }
  for (i32 i = 0; i < 16; i++) {
    f80[i] = 1;
    if (i < 11 && p4->cnt[i] == 0) {
      f80[i] = 0;
    }
  }
  fb8 = 0;
  fbc = 0;
  if (g_flag_00aca818 != 0) {
    if (g_flag_00aca819 != 0) {
      goto set;
    }
  } else {
    if (g_flag_00aca819 == 0) {
    set:
      fb4 = 0;
    }
  }
  fc4 = 0;
  fc0 = 0;
  fcc = 0;
  fc8 = 0;
}

// FUNCTION: LEGOBATMAN 0x00673ef0
void Cls00673ef0::RandomizeCharacter(i32 i) {
  PlaySfx("ToggleChar", (nuvec_s *)&g_unk00acae30[i]);
  i32 j;
  if (f7c != 0) {
    j = (i + 1) % 2;
  } else {
    j = i;
  }
  NewBuzzFrames(g_unk00a96388[j * 24], 1, 0);
  i32 k = 0;
  do {
    i32 n = p4->cnt[k];
    if (n >= 1) {
      i32 steps = qrand() / (0xffff / n + 1);
      i32 cur = 0;
      while (steps > 0) {
        cur = ((Cls00672e50 *)this)->Fn(cur, k, 1);
        steps--;
      }
      ((i16 *)FUN_0060ff90(i, 0))[k] = (i16)cur;
    }
    k++;
  } while (k < 11);
  i32 b;
  if (qrand() / 0x8000 == 0 && p4->cnt[1] != 0) {
    b = 0;
  } else {
    b = 1;
  }
  ((Ent00673ef0 *)FUN_0060ff90(i, 0))->b3a = (u8)b;
  FUN_00611850(i, 1);
  f188[i] = g_unk0086ed20;
}

struct Cls00674010 {
  char pad0[0x4c];
  i32 f4c[2];
  char pad1[0x6c - 0x54];
  f32 f6c[2];
  char pad2[0x7c - 0x74];
  i32 f7c;
  char pad3[0xc0 - 0x80];
  i32 fc0[2];
  i32 fc8[2];
  void FUN_00672490(i32 a, i32 b);
  void Fn(i32 i);
};
void FUN_0060ff20(i32 i, i32 v);
void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);

// STUB: LEGOBATMAN 0x00674010
void Cls00674010::Fn(i32 i) {
  if (Customiser_GetSlotState_00610300(i) != 0) {
    return;
  }
  if (f6c[i] != 0.0f) {
    return;
  }
  u32 v = (f6c[i] == 0.0f) ? f4c[i] : 0x10;
  switch (v - 11) {
  case 0:
    ((Cls00673ef0 *)this)->RandomizeCharacter(i);
    break;
  case 1:
    FUN_0060ff20(i, 1);
    break;
  case 2:
    f7c = (f7c + 1) % 2;
    FUN_00672490(0, 0xd);
    FUN_00672490(1, 0xd);
    GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    NewBuzzFrames(**(void ***)((char *)Player[i] + 0x112c), 1, 0);
    break;
  case 3:
    fc8[i] = 1;
    break;
  case 4:
    fc0[i] = 1;
    break;
  default:
    return;
  }
  GameAudio_PlaySfx(0x43, (nuvec_s *)&g_unk00acae30[i], 0, 0);
}

// STUB: LEGOBATMAN 0x00674140
void Cls00674140::Fn(i32 i, i32 d) {
  if (Customiser_GetSlotState_00610300(i) == 0) {
    f74[i] = 0.0f;
    if (abs(d) < 11 && d != 0) {
      f32 v = g_unk009686c0;
      fc8[i] = 0;
      fc0[i] = 0;
      f74[i] = d > 0 ? v : -v;
      if (f54[i] != f5c[i]) {
        f5c[i] = f54[i];
        goto sfx;
      }
    }
    return;
  }
  if (d == 0) {
    return;
  }
  if (g_unk00a95ff0 - g_unk00ad2a20[i] < g_unk0086ede8[i]) {
    return;
  }
  g_unk00ad2a20[i] = g_unk00a95ff0;
  i32 m = 12;
  f2c[i] += d;
  if (f2c[i] < 0) {
    do {
      f2c[i] += m;
    } while (f2c[i] < 0);
  }
  f2c[i] %= m;
sfx:
  GameAudio_PlaySfx(0x6c, (nuvec_s *)&g_unk00acae30[i], 0, 0);
}

extern char g_unk0086ed24[];
struct Cls00674230 {
  char pad0[4];
  struct {
    char pad[0x58];
    i32 cnt[11];
  } *p4;
  char pad8[0x2c - 8];
  i32 f2c[2];
  i32 f34[3];
  i32 f40[2];
  char pad48[0x4c - 0x48];
  i32 f4c[2];
  char pad54[0x6c - 0x54];
  f32 f6c[2];
  char pad74[0x188 - 0x74];
  f32 f188[2];
  void Fn(i32 i, i32 d);
};

// STUB: LEGOBATMAN 0x00674230
void Cls00674230::Fn(i32 i, i32 d) {
  if (d == 0) {
    return;
  }
  if (g_unk00a95ff0 - g_unk00ad2a20[i] < g_unk0086ede8[i]) {
    return;
  }
  g_unk00ad2a20[i] = g_unk00a95ff0;
  if (Customiser_GetSlotState_00610300(i) == 0) {
    if (f6c[i] != 0.0f) {
      return;
    }
    if (f4c[i] >= 11) {
      return;
    }
    if (f6c[i] != 0.0f) {
      return;
    }
    FUN_0060ff90(i, 0);
    i32 c = f40[i];
    if (p4->cnt[c] == 0) {
      return;
    }
    i32 st = ((u16 *)FUN_0060ff90(i, 0))[c];
    i32 r = ((Cls00672e50 *)this)->Fn(st, c, d);
    if (c == 0) {
      ((Ent00673ef0 *)FUN_0060ff90(i, 0))->b3a = 1;
    } else if (c == 1) {
      ((Ent00673ef0 *)FUN_0060ff90(i, 0))->b3a = 0;
    }
    i16 *e = (i16 *)FUN_0060ff90(i, 0);
    e[c] = (i16)r;
    f188[i] = g_unk0086ed20;
  } else {
    i32 n;
    for (n = 0; n < f2c[i]; n++) {
      if (((char *)FUN_0060ff90(i, 0))[n + 0x18] == 0) {
        ((char *)FUN_0060ff90(i, 0))[n + 0x18] = ' ';
      }
    }
    char *p = (char *)FUN_0060ff90(i, 0) + f2c[i] + 0x18;
    char ch = *p;
    i32 k;
    for (k = 0; k < 0x26; k++) {
      if (g_unk0086ed24[k] == ch) {
        break;
      }
    }
    if (k >= 0x26) {
      k = 0;
    }
    k += d;
    if (k < 0) {
      k += ((u32)(-1 - k) / 0x26 + 1) * 0x26;
    }
    k %= 0x26;
    *p = g_unk0086ed24[k];
  }
  GameAudio_PlaySfx(0x42, (nuvec_s *)&g_unk00acae30[i], 0, 0);
}
