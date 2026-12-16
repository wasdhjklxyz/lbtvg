// nu2api/nu3d, file unknown (just before NuMovieGrab_PC.cpp): NuEdgeAAFilter's
// texture resources (RTTI vtable 0x898334, slots 3 and 4).

#include "../nucore/common.h"

struct nueffecttex_s;

// GLOBAL: LEGOBATMAN 0x029dcc08
extern nueffecttex_s *g_unk029dcc08; // the back buffer's effect texture

// A render-target attachment (unknown class) embedded in the PC filters.
struct NUATTACH_s {
  void Unk006e85e0(nueffecttex_s *tex, i32 a, i32 b); // attach
  void Unk006e8580();                                 // release
};

struct NuPostFilterGen {
  virtual ~NuPostFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  NUATTACH_s attachment; // 0x0c
};

struct PC_SURFACE_OBJ;
struct PC_TEXLEVEL_DESC {
  u32 d0, d1, d2, d3, d4, d5;
  u32 width;
  u32 height;
};
struct PC_RESOURCE_OBJ;
struct PC_RESOURCE_VTBL {
  u8 pad0[0x44];
  i32(__stdcall *get_level_desc)(PC_RESOURCE_OBJ *self, u32 level,
                                 PC_TEXLEVEL_DESC *desc);
  i32(__stdcall *get_surface_level)(PC_RESOURCE_OBJ *self, u32 level,
                                    PC_SURFACE_OBJ **out);
};
struct PC_RESOURCE_OBJ {
  PC_RESOURCE_VTBL *methods;
};
struct PC_SURFACE_VTBL {
  void *query;
  void *addref;
  void(__stdcall *release)(void *self);
};
struct PC_SURFACE_OBJ {
  PC_SURFACE_VTBL *methods;
};
struct PC_EFFECT_TEXTURE {
  PC_RESOURCE_OBJ *resource;
  u16 width;
  u16 height;
  char pad[0x20];
  PC_SURFACE_OBJ *surface;
  char pad2c[4];
  i32 stamp;
};
struct PC_EFFECT_SURFACE {
  PC_EFFECT_TEXTURE *texture;
  u8 owns_texture;
  u8 pad5[3];
  PC_SURFACE_OBJ *surface;
  u16 level;
  u8 padE[2];
  i32 face;
  u16 width;
  u16 height;
  void Reset();
  void Set(PC_EFFECT_TEXTURE *tex, u32 lvl, char owns);
  static void ReleaseResources();
  static void RestoreResources();
};
extern PC_EFFECT_SURFACE *PcSurfaceRegistry[256];

struct CD3DCoreGrabView {
  void FUN_0052b470(i32 a, f32 x, f32 y, f32 z, f32 w, i32 b);
  void FUN_0052b200();
  void FUN_0052b2a0();
  void FUN_0052b2f0(char flag);
  void FUN_0052b3f0(char flag);
};
extern CD3DCoreGrabView g_d3dCoreGrab;

struct Unk6e4dd0Tex;
extern void PCGraphicsResizeEffectTexture(Unk6e4dd0Tex *texture, i32 width,
                                          i32 height, i32 levels);
extern u32 g_unk009a18e8;
extern u32 g_unk009a18ec;
extern u32 g_unk009d091c;
extern Unk6e4dd0Tex *g_unk029f3e5c;
extern nueffecttex_s *g_unk029dcc0c;

// FUNCTION: LEGOBATMAN 0x006e83b0
void FUN_006e83b0(u32 width, u32 height) {
  u32 w = width < 0x200 ? width : 0x200;
  g_unk009a18e8 = w;
  u32 h = height < 0x200 ? height : 0x200;
  g_unk009a18ec = h;
  if (g_unk009d091c & 2 || g_unk009d091c & 0x100) {
    w = 1;
    h = w;
    while (w <= (width < 0x200 ? width : 0x200)) {
      w += w;
    }
    w >>= 1;
    g_unk009a18e8 = w;
    while (h <= (height < 0x200 ? height : 0x200)) {
      h += h;
    }
    h >>= 1;
    g_unk009a18ec = h;
  }
  PCGraphicsResizeEffectTexture(g_unk029f3e5c, w, h, -1);
  PCGraphicsResizeEffectTexture((Unk6e4dd0Tex *)g_unk029dcc08, g_unk009a18e8,
                                g_unk009a18ec, -1);
  PCGraphicsResizeEffectTexture((Unk6e4dd0Tex *)g_unk029dcc0c, width, height,
                                -1);
}

// FUNCTION: LEGOBATMAN 0x006e84a0
void FUN_006e84a0() { g_d3dCoreGrab.FUN_0052b200(); }

// FUNCTION: LEGOBATMAN 0x006e84b0
void FUN_006e84b0() { g_d3dCoreGrab.FUN_0052b2a0(); }

// FUNCTION: LEGOBATMAN 0x006e84c0
void FUN_006e84c0(char flag) { g_d3dCoreGrab.FUN_0052b2f0(flag); }

// FUNCTION: LEGOBATMAN 0x006e84d0
void FUN_006e84d0(char flag) { g_d3dCoreGrab.FUN_0052b3f0(flag); }

// FUNCTION: LEGOBATMAN 0x006e84e0
void FUN_006e84e0(i32 a, f32 x, f32 y, f32 z, f32 w, i32 b) {
  g_d3dCoreGrab.FUN_0052b470(a, x, y, z, w, b);
}

// FUNCTION: LEGOBATMAN 0x006e8570
void __stdcall Unk_006e8570(int a, int b) {}

extern void FUN_006e47f0(PC_EFFECT_TEXTURE *tex);
extern void FUN_006ffb50();
// GLOBAL: LEGOBATMAN 0x029dcc0c
extern nueffecttex_s *g_unk029dcc0c;

// FUNCTION: LEGOBATMAN 0x006e8480
void FUN_006e8480() {
  FUN_006ffb50();
  FUN_006e47f0((PC_EFFECT_TEXTURE *)g_unk029dcc08);
  FUN_006e47f0((PC_EFFECT_TEXTURE *)g_unk029dcc0c);
}

// FUNCTION: LEGOBATMAN 0x006e8580
void PC_EFFECT_SURFACE::Reset() {
  if (texture != 0 && texture->surface != 0) {
    surface = 0;
  }
  if (surface != 0) {
    surface->methods->release(surface);
    surface = 0;
  }
  if (texture != 0 && owns_texture) {
    FUN_006e47f0(texture);
  }
  texture = 0;
  owns_texture = 0;
  level = 0;
  face = 0;
  height = width = 0;
}

extern i32 g_unk00adf68c;

// FUNCTION: LEGOBATMAN 0x006e85e0
void PC_EFFECT_SURFACE::Set(PC_EFFECT_TEXTURE *tex, u32 lvl, char owns) {
  if (texture == tex && level == lvl)
    return;
  Reset();
  texture = tex;
  owns_texture = owns;
  surface = 0;
  level = lvl;
  face = 0;
  width = 0;
  height = 0;
  if (tex != 0) {
    if (tex->surface != 0) {
      surface = tex->surface;
      width = tex->width;
      height = tex->height;
    } else {
      PC_TEXLEVEL_DESC description;
      tex->resource->methods->get_surface_level(tex->resource, (u16)lvl,
                                                &surface);
      texture->resource->methods->get_level_desc(texture->resource, level,
                                                 &description);
      width = (u16)description.width;
      height = (u16)description.height;
    }
    if (texture != 0)
      texture->stamp = g_unk00adf68c;
  }
}

// FUNCTION: LEGOBATMAN 0x006e86e0
void PC_EFFECT_SURFACE::ReleaseResources() {
  for (u32 index = 0;
       index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]);
       ++index) {
    PC_EFFECT_SURFACE *item = PcSurfaceRegistry[index];
    if (item != 0 && item->surface != 0) {
      if (item->texture->surface == 0) {
        item->surface->methods->release(item->surface);
      }
      PcSurfaceRegistry[index]->surface = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e8720
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PC_EFFECT_SURFACE::RestoreResources() {
  for (u32 index = 0;
       index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]);
       ++index) {
    if (PcSurfaceRegistry[index] != 0) {
      if (PcSurfaceRegistry[index]->texture != 0) {
        if (PcSurfaceRegistry[index]->texture->surface != 0) {
          PcSurfaceRegistry[index]->surface =
              PcSurfaceRegistry[index]->texture->surface;
          PcSurfaceRegistry[index]->width =
              PcSurfaceRegistry[index]->texture->width;
          PcSurfaceRegistry[index]->height =
              PcSurfaceRegistry[index]->texture->height;
        } else {
          PC_TEXLEVEL_DESC description;
          PcSurfaceRegistry[index]
              ->texture->resource->methods->get_surface_level(
                  PcSurfaceRegistry[index]->texture->resource,
                  PcSurfaceRegistry[index]->level,
                  &PcSurfaceRegistry[index]->surface);
          PcSurfaceRegistry[index]->texture->resource->methods->get_level_desc(
              PcSurfaceRegistry[index]->texture->resource,
              PcSurfaceRegistry[index]->level, &description);
          PcSurfaceRegistry[index]->width = (u16)description.width;
          PcSurfaceRegistry[index]->height = (u16)description.height;
        }
      } else {
        PcSurfaceRegistry[index]->surface = 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e8c80
void __stdcall Unk_006e8c80(int, int) {}

// FUNCTION: LEGOBATMAN 0x006e8c90
void Unk_006e8c90(void) {}

// FUNCTION: LEGOBATMAN 0x006e8ca0
void __stdcall Unk_006e8ca0(int, int) {}

// FUNCTION: LEGOBATMAN 0x006e8cc0
void __stdcall Unk_006e8cc0(int, int) {}

// FUNCTION: LEGOBATMAN 0x006e8cd0
void Unk_006e8cd0(void) {}

// FUNCTION: LEGOBATMAN 0x006e8ce0
void __stdcall Unk_006e8ce0(int, int) {}

// FUNCTION: LEGOBATMAN 0x006e8ea0
void Unk_006e8ea0(void) {}

// FUNCTION: LEGOBATMAN 0x006e8ec0
void NuEdgeAAFilter::initTextureResources(i32 width, i32 height) {
  NuEdgeAAFilterGen::initTextureResources(width, height);
  attachment.Unk006e85e0(g_unk029dcc08, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x006e8ef0
void NuEdgeAAFilter::destroyTextureResources() {
  NuEdgeAAFilterGen::destroyTextureResources();
  attachment.Unk006e8580();
}
