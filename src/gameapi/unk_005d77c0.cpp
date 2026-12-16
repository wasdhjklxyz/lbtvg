// gameapi/unk_005d77c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005d77c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005d77c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "../nu2api/numath/nuvec.h"

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);

void NuVecAdd(NUVEC *dst, const NUVEC *a, const NUVEC *b);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/streaks.cpp
// STUB: LEGOBATMAN 0x005d78d0
void StreakBezierPointPrivate(NUVEC *result, NUVEC *start, NUVEC *end,
                              NUVEC *start_tangent, NUVEC *end_tangent,
                              i32 negate_start, i32 negate_end, f32 amount) {
  NUVEC negative_start;
  NUVEC negative_end;
  NUVEC control_a;
  NUVEC control_b;
  if (negate_start != 0) {
    NuVecScale(&negative_start, start_tangent, -1.0f);
    start_tangent = &negative_start;
  }
  if (negate_end != 0) {
    NuVecScale(&negative_end, end_tangent, -1.0f);
    end_tangent = &negative_end;
  }
  NuVecAdd(&control_a, start, start_tangent);
  NuVecAdd(&control_b, end, end_tangent);
  f32 inverse = 1.0f - amount;
  f32 start_weight = inverse * inverse * inverse;
  f32 end_weight = amount * amount * amount;
  f64 three_amount = static_cast<f64>(amount) * 3.0;
  f32 control_a_weight = static_cast<f32>(inverse * three_amount * inverse);
  f32 control_b_weight = static_cast<f32>(amount * three_amount * inverse);
  result->x = start->x * start_weight + control_a.x * control_a_weight +
              control_b.x * control_b_weight + end->x * end_weight;
  result->y = start->y * start_weight + control_a.y * control_a_weight +
              control_b.y * control_b_weight + end->y * end_weight;
  result->z = start->z * start_weight + control_a.z * control_a_weight +
              control_b.z * control_b_weight + end->z * end_weight;
}

struct Unk5d83f0A {
  Unk5d83f0A *next;
  Unk5d83f0A *prev;
  char pad8[4];
  short idx;
  char padE[6];
  int f14;
  char pad18[8];
};
struct Unk5d83f0B {
  Unk5d83f0B *next;
  Unk5d83f0B *prev;
  char pad8[0xe0];
};
extern Unk5d83f0A *g_unk00ac6f68;
extern Unk5d83f0A *g_unk00ac6f60;
struct Unk5d7ee0Node;
extern Unk5d7ee0Node *g_unk00ac6f64;
extern Unk5d83f0B *g_unk00ac6f50;
extern int g_unk00ac6f58;
extern Unk5d83f0B *g_unk00ac6f5c;

struct Unk5d7ee0Child {
  Unk5d7ee0Child *next;
  Unk5d7ee0Child *prev;
  char pad8[0xdc];
  f32 time;
};
struct Unk5d7ee0Node {
  Unk5d7ee0Node *next;
  Unk5d7ee0Node *prev;
  Unk5d7ee0Child *child;
  char padC[4];
  int f10;
  Unk5d7ee0Node **f14;
};

// FUNCTION: LEGOBATMAN 0x005d7ee0
void FUN_005d7ee0(f32 dt) {
  if (dt != 0.0f) {
    Unk5d7ee0Node *n = g_unk00ac6f64;
    if (n != 0) {
      Unk5d7ee0Node *free_list = (Unk5d7ee0Node *)g_unk00ac6f60;
      do {
        Unk5d7ee0Node *next = n->next;
        if (n->f10 == 0) {
          Unk5d7ee0Node **p = n->f14;
          if (p != 0 && *p == n) {
            *p = 0;
            n->f14 = 0;
          }
        }
        Unk5d7ee0Child *c = n->child;
        n->f10 = 0;
        while (c != 0) {
          f32 t = c->time - dt;
          c->time = t;
          if (t <= 0.0f && c->next == 0) {
            if (c->prev != 0) {
              c->prev->next = c->next;
            } else {
              n->child = c->next;
            }
            if (c->next != 0) {
              c->next->prev = c->prev;
            }
            c->next = (Unk5d7ee0Child *)g_unk00ac6f5c;
            g_unk00ac6f5c = (Unk5d83f0B *)c;
            break;
          }
          c = c->next;
        }
        if (n->child == 0) {
          if (n->prev != 0) {
            n->prev->next = n->next;
          } else {
            g_unk00ac6f64 = n->next;
          }
          if (n->next != 0) {
            n->next->prev = n->prev;
          }
          Unk5d7ee0Node **p = n->f14;
          n->next = free_list;
          free_list = n;
          if (p != 0) {
            *p = 0;
            n->f14 = 0;
          }
        }
        n = next;
      } while (n != 0);
      g_unk00ac6f60 = (Unk5d83f0A *)free_list;
    }
  }
}

// STUB: LEGOBATMAN 0x005d83f0
void FUN_005d83f0(void) {
  Unk5d83f0B *b;
  Unk5d83f0A *a = g_unk00ac6f68;
  int i;
  for (i = 0; i < 32; i++) {
    a[i].next = &a[i + 1];
    a[i].idx = i;
    a[i].f14 = 0;
    a[i].prev = &a[i - 1];
  }
  a[i - 1].next = 0;
  a->prev = 0;
  g_unk00ac6f60 = a;
  g_unk00ac6f64 = 0;
  b = g_unk00ac6f50;
  for (i = 0; i < 128; i++) {
    b[i].next = &b[i + 1];
    b[i].prev = &b[i - 1];
  }
  b[127].next = 0;
  b->prev = 0;
  g_unk00ac6f58 = 0;
  g_unk00ac6f5c = b;
}

struct Unk5d8480Mtl {
  char pad0[0x40];
  u32 flags40;
  char pad44[0x64 - 0x44];
  f32 f64;
  char pad68[0x70 - 0x68];
  f32 f70;
  u16 s74;
  u16 s76;
  char pad78[0x99 - 0x78];
  u8 b99;
  char pad9a[0x270 - 0x9a];
  u32 flags270;
};
extern "C" Unk5d8480Mtl *NuMtlCreate3D(i32 count);
void NuMtlUpdate(Unk5d8480Mtl *mtl);
i32 FUN_006e6060(char *path, u32 *cursor, void *tex);
extern const f32 g_unk00850fac;
extern u32 g_unk00ac6f68_u;
extern u32 g_unk00ac6f50_u;
extern Unk5d8480Mtl *g_unk00ac6f6c;
extern Unk5d8480Mtl *g_unk00ac6f54;

// STUB: LEGOBATMAN 0x005d8480
void FUN_005d8480(u32 *cursor, void *tex, char *path) {
  g_unk00ac6f50_u = (*cursor + 3) & 0xfffffffc;
  g_unk00ac6f68_u = (g_unk00ac6f50_u + 0x7403) & 0xfffffffc;
  *cursor = g_unk00ac6f68_u + 0x400;
  g_unk00ac6f6c = NuMtlCreate3D(1);
  g_unk00ac6f6c->flags40 &= 0xfffffcff;
  g_unk00ac6f6c->flags40 &= 0xfffff3ff;
  g_unk00ac6f6c->f70 = 1.0f;
  f32 five_a = g_unk00850fac;
  g_unk00ac6f6c->flags40 = (g_unk00ac6f6c->flags40 & 0xffff7fff) | 0x4000;
  g_unk00ac6f6c->flags40 = (g_unk00ac6f6c->flags40 & 0xfffffff2) | 2;
  g_unk00ac6f6c->flags40 = (g_unk00ac6f6c->flags40 & 0xffffffdf) | 0x10;
  g_unk00ac6f6c->s76 = 500;
  g_unk00ac6f6c->flags40 = (g_unk00ac6f6c->flags40 & 0xfffeffff) | 0x20000;
  g_unk00ac6f6c->flags40 |= 0x40000;
  *cursor = (*cursor + 3) & 0xfffffffc;
  g_unk00ac6f6c->b99 = 0x90;
  g_unk00ac6f6c->f64 = five_a;
  g_unk00ac6f6c->s74 = FUN_006e6060(path, cursor, tex);
  g_unk00ac6f6c->flags270 |= 0x100000;
  g_unk00ac6f6c->flags270 |= 0x4000;
  NuMtlUpdate(g_unk00ac6f6c);
  g_unk00ac6f54 = NuMtlCreate3D(1);
  g_unk00ac6f54->flags40 &= 0xfffffcff;
  g_unk00ac6f54->flags40 &= 0xfffff3ff;
  g_unk00ac6f54->f70 = 1.0f;
  f32 five_b = g_unk00850fac;
  g_unk00ac6f54->flags40 &= 0xffff3fff;
  g_unk00ac6f54->flags40 = (g_unk00ac6f54->flags40 & 0xfffffff2) | 2;
  g_unk00ac6f54->flags40 = (g_unk00ac6f54->flags40 & 0xffffffdf) | 0x10;
  g_unk00ac6f54->flags40 = (g_unk00ac6f54->flags40 & 0xfffeffff) | 0x20000;
  g_unk00ac6f54->flags40 |= 0x40000;
  g_unk00ac6f54->b99 = 0x90;
  g_unk00ac6f54->f64 = five_b;
  g_unk00ac6f54->s76 = 1;
  g_unk00ac6f54->s74 = g_unk00ac6f6c->s74;
  NuMtlUpdate(g_unk00ac6f54);
}
