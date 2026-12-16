// nu2api/nu3d/unk_00595380.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00595380
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00595380(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk595Obj;
struct Unk595Vtbl {
  void *slot0;
  void *slot1;
  void(__stdcall *Release)(Unk595Obj *);
};
struct Unk595Obj {
  Unk595Vtbl *vtbl;
};
extern Unk595Obj *g_unk00a94728;
extern Unk595Obj *g_unk00a9472c;
extern Unk595Obj *g_unk00a94730;

// FUNCTION: LEGOBATMAN 0x005953a0
void FUN_005953a0(void) {
  if (g_unk00a94730 != 0) {
    g_unk00a94730->vtbl->Release(g_unk00a94730);
    g_unk00a94730 = 0;
  }
  if (g_unk00a94728 != 0) {
    g_unk00a94728->vtbl->Release(g_unk00a94728);
    g_unk00a94728 = 0;
  }
  if (g_unk00a9472c != 0) {
    g_unk00a9472c->vtbl->Release(g_unk00a9472c);
    g_unk00a9472c = 0;
  }
}

struct Unk595520Vtbl {
  void *f0;
  void *f4;
  void(__stdcall *release)(void *);
};
struct Unk595520If {
  Unk595520Vtbl *vt;
};
struct Unk595520Slot {
  char pad0[0x10];
  Unk595520If *obj[4];
};

// FUNCTION: LEGOBATMAN 0x00595520
void FUN_00595520(int a, char *p, unsigned char flag) {
  char *arr[3];
  unsigned int i;
  arr[0] = p;
  arr[1] = p + 0x20;
  arr[2] = p + 0xb8;
  for (i = 0; i < 3; i++) {
    if (flag == 0 || i == 2) {
      Unk595520Slot *s = (Unk595520Slot *)arr[i];
      if (s->obj[0]) {
        s->obj[0]->vt->release(s->obj[0]);
        s->obj[0] = 0;
      }
      if (s->obj[1]) {
        s->obj[1]->vt->release(s->obj[1]);
        s->obj[1] = 0;
      }
      if (s->obj[2]) {
        s->obj[2]->vt->release(s->obj[2]);
        s->obj[2] = 0;
      }
      if (s->obj[3]) {
        s->obj[3]->vt->release(s->obj[3]);
        s->obj[3] = 0;
      }
    }
  }
}

struct Unk595910Obj;
struct Unk595910Vtbl {
  char pad0[0x4c];
  i32(__stdcall *query)(Unk595910Obj *, i32, void *, i32, i32);
};
struct Unk595910Obj {
  Unk595910Vtbl *vtbl;
};
struct Unk595910Pair {
  u32 lo;
  u32 hi;
};

// FUNCTION: LEGOBATMAN 0x00595910
void FUN_00595910(char *obj) {
  i32 flag = *(i32 *)(obj + 0x54);
  i32 i = 0;
  if (i < *(i32 *)(obj + 0x40)) {
    Unk595910Obj **src = (Unk595910Obj **)(obj + 0x14);
    u32 *dst = (u32 *)(obj + 0x60);
    do {
      Unk595910Pair buf;
      i32 f = i != flag ? 0x10 : 0x8000;
      if (src[-1]->vtbl->query(src[-1], 0, &buf, 0, f) >= 0) {
        dst[-1] = buf.hi;
        dst[0] = buf.lo;
      }
      if (src[0]->vtbl->query(src[0], 0, &buf, 0, f) >= 0) {
        dst[2] = buf.hi;
        dst[3] = buf.lo;
      }
      if (src[1]->vtbl->query(src[1], 0, &buf, 0, f) >= 0) {
        dst[5] = buf.hi;
        dst[6] = buf.lo;
      }
      if (src[2] != 0) {
        if (src[2]->vtbl->query(src[2], 0, &buf, 0, f) >= 0) {
          dst[8] = buf.hi;
          dst[9] = buf.lo;
        }
      }
      i++;
      src += 8;
      dst += 12;
    } while (i < *(i32 *)(obj + 0x40));
  }
}

struct Unk595a20Obj;
struct Unk595a20Vtbl {
  char pad0[0x50];
  void(__stdcall *f50)(Unk595a20Obj *, i32);
  void(__stdcall *f54)(Unk595a20Obj *, i32 *);
  char pad1[0x7c - 0x58];
  void(__stdcall *f7c)(Unk595a20Obj *, Unk595a20Obj *, i32);
};
struct Unk595a20Obj {
  Unk595a20Vtbl *vtbl;
};
extern i32(__stdcall *g_unk02a17c84)(void *, i32);

// FUNCTION: LEGOBATMAN 0x00595a20
void FUN_00595a20(void *a1, char *obj, char *rects) {
  i32 i;
  Unk595a20Obj *dev = (Unk595a20Obj *)a1;
  i = 0;
  if (i < *(i32 *)(obj + 0x40)) {
    i32 *d = (i32 *)(obj + 0x68);
    Unk595a20Obj **s = (Unk595a20Obj **)(obj + 0x14);
    do {
      s[-1]->vtbl->f50(s[-1], 0);
      d[-3] = 0;
      s[0]->vtbl->f50(s[0], 0);
      d[0] = 0;
      s[1]->vtbl->f50(s[1], 0);
      d[3] = 0;
      if (s[2] != 0) {
        s[2]->vtbl->f50(s[2], 0);
        d[6] = 0;
      }
      i++;
      s += 8;
      d += 12;
    } while (i < *(i32 *)(obj + 0x40));
  }
  Unk595a20Obj **sl = (Unk595a20Obj **)(obj + *(i32 *)(obj + 0x54) * 0x20);
  i32 cnt = g_unk02a17c84(rects, 0);
  if (cnt > 0) {
    i32 *r = (i32 *)(rects + 0x3c);
    i32 n = cnt;
    do {
      i32 b[4];
      b[0] = r[-2];
      b[1] = r[-1];
      b[2] = r[0] + r[-2];
      b[3] = r[1] + r[-1];
      sl[0x10 / 4 + 0]->vtbl->f54(sl[4], b);
      if (sl[7] != 0) {
        sl[7]->vtbl->f54(sl[7], b);
      }
      b[0] >>= 1;
      b[1] >>= 1;
      b[2] >>= 1;
      b[3] >>= 1;
      sl[5]->vtbl->f54(sl[5], b);
      sl[6]->vtbl->f54(sl[6], b);
      r += 4;
    } while (--n != 0);
    dev->vtbl->f7c(dev, sl[4], *(i32 *)(obj + 0xc8));
    dev->vtbl->f7c(dev, sl[5], *(i32 *)(obj + 0xcc));
    dev->vtbl->f7c(dev, sl[6], *(i32 *)(obj + 0xd0));
    if (sl[7] != 0) {
      dev->vtbl->f7c(dev, sl[7], *(i32 *)(obj + 0xd4));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00595e80
void Unk_00595e80(void) {}

// FUNCTION: LEGOBATMAN 0x00595e90
void Unk_00595e90(void) {}
