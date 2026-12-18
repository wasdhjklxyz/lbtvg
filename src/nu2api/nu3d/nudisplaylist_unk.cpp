// nu2api/nu3d/nudisplaylist_unk.cpp: between nuanim_gen.cpp (0x0072c750) and
// job_occlusion.cpp (0x0073bbc0); NuSpecialDrawAt sits next to the display
// list renderer it calls.

#include "../nu2api_types.h"
#include "nu3d_types.h"
#include "nuspecial.h"

int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *mtx, int a, int b,
                             int c);

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
struct vufnt_s {                              // size 0x4c
  u8 unknown_0000[6];                         // 0x00
  u16 flags;                                  // 0x06
  i32 size;                                   // 0x08
  i32 glyph_count;                            // 0x0c
  i32 unicode_count;                          // 0x10
  f32 height;                                 // 0x14
  f32 baseline;                               // 0x18
  f32 space_width;                            // 0x1c
  i32 mode;                                   // 0x20
  f32 ic_gap;                                 // 0x24
  void *legacy_font;                          // 0x28
  f32 *x_scale;                               // 0x2c
  f32 *y_scale;                               // 0x30
  VUFNTCHAR *glyphs;                          // 0x34
  VUCHARIDX *unicode_map;                     // 0x38
  void *hdr;                                  // 0x3c
  struct numtl_s *material;                   // 0x40
  u32 *color_abgr;                            // 0x44
  struct nuqfnt_render_data_s *platform_data; // 0x48
};

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct font_stream_anchor_s { // size 0x5
  u8 prefix[4];                       // 0x0
  u8 stream_anchor;                   // 0x4
} FONT_STREAM_ANCHOR;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

f32 NuQFntPrintJustifiedRSW(void *, VUFNT *, u16 *, f32, f32, f32, f32, f32,
                            f32, f32, u32, NUMTX *);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00739f90
f32 NuQFntPrintJustifiedW(VUFNT *font, u16 *text, f32 x, f32 y, f32 z, f32 sx,
                          f32 sy, f32 width, f32 line_spacing, u32 colour,
                          NUMTX *matrix) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return NuQFntPrintJustifiedRSW(
      &((FONT_STREAM_ANCHOR *)font->material)->stream_anchor, font, text, x, y,
      z, sx, sy, width, line_spacing, colour, matrix);
}

struct Unk0073a5b0 {
  char pad[0x180];
  char sub[6][0x2d0];
  Unk0073a5b0 *Init();
};
struct Unk00738fb0 {
  void Init();
};

// FUNCTION: LEGOBATMAN 0x0073a5b0
Unk0073a5b0 *Unk0073a5b0::Init() {
  char *p = sub[0];
  for (int i = 5; i >= 0; i--) {
    ((Unk00738fb0 *)p)->Init();
    p += 0x2d0;
  }
  return this;
}

struct Unk0073a920Item {
  char pad0[5];
  char flag5;
};
extern int g_unk00b09808[32];
struct Unk0073a920 {
  char pad0[0xc];
  int f0c;
  int f10;
  int f14;
  char pad18[0x30];
  Unk0073a920Item *f48;
  Unk0073a920Item **list;
  int count;
  void FUN_00739780(Unk0073a920Item *item);
  void FUN_007082f0(Unk0073a920Item *item, bool first, int a, int b);
  int Run(int a, int b);
};

// STUB: LEGOBATMAN 0x0073a920
int Unk0073a920::Run(int a, int b) {
  int i;
  int n;
  int total;
  int *g;
  for (g = &g_unk00b09808[1]; g != &g_unk00b09808[33]; g += 2) {
    g[-1] = -1;
    g[0] = -1;
  }
  Unk0073a920Item *first = f48;
  total = 0;
  if (first) {
    total = 1;
  }
  if (count != 0) {
    Unk0073a920Item **pp = list;
    int c = count;
    do {
      if ((*pp)->flag5) {
        total++;
      }
      pp++;
      c--;
    } while (c != 0);
  }
  f14 = (total % 2) ? f0c : f10;
  n = 0;
  if (first) {
    FUN_00739780(first);
    FUN_007082f0(f48, 1, a, b);
    n = 1;
  }
  for (i = 0; i != count; i++) {
    if (list[i]->flag5) {
      FUN_00739780(list[i]);
      FUN_007082f0(list[i], n == 0, a, b);
      n++;
    }
  }
  return n > 0;
}

// FUNCTION: LEGOBATMAN 0x0073aa10
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx) {
  if (sp && sp->scene && sp->display_special)
    return NuDisplayListRndrSpecial(sp, mtx, 0, 0, 0);
  return 0;
}

#include "../numath/nuvec4.h"

#include "nugscn_unk.h"

void NuDisplaySceneRndr(struct nudisplay_list_s *);

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
int NuRndrGobj(void *object, numtx_s *matrix);

// FUNCTION: LEGOBATMAN 0x0073aaa0
i32 NuSpecialDrawWith(nuhspecial_s *special, NUMTX *matrix) {
  NUMTX combined;
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special != NULL) {
    NuMtxMul(&combined, &special->display_special->instance_mtx, matrix);
    return NuDisplayListRndrSpecial(special, &combined, 0, 0, 0);
  }
  NuMtxMul(&combined, (numtx_s *)special->special, matrix);
  return NuRndrGobj(
      special->scene->objects[special->special->instance->object_index],
      &combined);
}

struct Unk73b110Entry {
  char pad0[0xb8];
  u8 flags;
  char padb9[7];
  i32 idx;
  i32 handle;
  char pad[0xd0 - 0xc8];
};

struct Unk73b110Item {
  char pad0[0x48];
  u8 *bits;
  char pad4c[0x20];
  i32 count;
  Unk73b110Entry *entries;
  char pad74[2];
  u8 flags;
  char pad77;
  void *vis;
};

struct Unk73b110Vis {
  char pad0[0x18];
  i32 f18;
  u8 *bits;
};

struct Unk73b110Local {
  i32 pad0[0x44];
  Unk73b110Item *item;
  i32 pad114[0x52];
};

extern i32 g_unk009a7270;
extern i32 g_unk029f4618;
extern i32 nuspecial_shadow_manager;
void *FUN_007380a0(void *a, void *b);
int NuDisplayListRndrSpecial(void *sp, void *mtx, int a, int b, int c);

// STUB: LEGOBATMAN 0x0073b110
void FUN_0073b110(Unk73b110Item *item, Unk73b110Vis *vis, i32 param3) {
  i32 a, b, i;
  Unk73b110Local local;
  void *p;
  Unk73b110Entry *e;
  struct {
    void *scene;
    void *special;
    void *e;
  } h;

  vis = (Unk73b110Vis *)FUN_007380a0(item->vis, &param3);
  a = (vis != 0 && g_unk009a7270 != 0 && vis->f18 != 0 && g_unk009a7214 != 0);
  b = (g_unk029f2b68 != 0 && nuspecial_shadow_manager != 0);
  if ((item->flags & 1) == 0 && g_unk029f4618 == 0) {
    p = item->vis;
    if (p == 0) {
      local.item = item;
      p = &local;
    }
    h.scene = p;
    for (i = 0; i < item->count; i++) {
      if ((item->entries[i].flags & 2) == 0) {
        continue;
      }
      e = &item->entries[i];
      h.e = e;
      if (b != 0 && (item->bits[e->idx] & 0x20) == 0) {
        continue;
      }
      if (a != 0 && (item->bits[e->idx] & 8) == 0 &&
          ((vis->bits[e->idx >> 3] >> (e->idx & 7)) & 1) == 0) {
        continue;
      }
      if (e != 0 && e->handle != -1 && e->handle != 0) {
        NuDisplayListRndrSpecial(&h, (void *)e->handle, 0, 0, 0);
      } else {
        NuDisplayListRndrSpecial(&h, (char *)e + 0x40, 0, 0, 0);
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073bb60
void NuGScnRndr(NUGSCN *scene) {
  if (scene->additional_scenes != NULL && scene->frame_reset_marker > 0) {
    NuDisplaySceneRndr(
        scene->additional_scenes[scene->frame_reset_marker - 1]->display_list);
  } else {
    NuDisplaySceneRndr(scene->display_list);
  }
  ++scene->frame_reset_marker;
}
