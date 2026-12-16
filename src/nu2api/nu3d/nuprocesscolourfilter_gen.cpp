// nu2api/nu3d/nuprocesscolourfilter_gen.cpp: leaked __FILE__ at 0x701e80.
// NuProcessColourFilterGen (RTTI vtable 0x897cfc; saga
// nupostfilter_generic.cpp).

#include <math.h>

#include "../nucore/common.h"

struct NuPostFilterGen {
  NuPostFilterGen() : enabled(false) {}
  virtual ~NuPostFilterGen() {}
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

struct NuProcessColourFilterGen : NuPostFilterGen {
  NuProcessColourFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  u8 pad0c[0x10 - 0xc];
  i32 f10;  // 0x10
  bool b14; // 0x14
};

// FUNCTION: LEGOBATMAN 0x00701e40
NuProcessColourFilterGen::NuProcessColourFilterGen() {
  b14 = false;
  f10 = 0;
}

// STUB: LEGOBATMAN 0x00701e80
extern "C" void *NuMemAllocFn(int size, const char *file, int line);
f32 FUN_00689060(f32 f);
u8 *NuProcessColourBuildGradient(i32 width, i32 height) {
  u8 *buf =
      (u8 *)NuMemAllocFn(width * height * 4,
                         "c:\\tt\\legobatman1_clean\\batman_"
                         "resub2\\nu2api\\nu3d\\nuprocesscolourfilter_gen.cpp",
                         0x23);
  u8 *p = buf;
  for (i32 j = 0; j < height; j++) {
    f32 v = (f32)j / (f32)(height - 1);
    v = (v - 0.5) / 0.3606737554073334;
    v = (f32)log((f64)v);
    f32 g = 1.0f / v;
    for (i32 i = 0; i < width; i++) {
      f32 u = (f32)i / (f32)(width - 1);
      u = (f32)pow(u, g);
      u8 c = (u8)(i32)FUN_00689060(u * 255.0);
      *p++ = c;
      *p++ = c;
      *p++ = c;
      *p++ = 0xff;
    }
  }
  return buf;
}

// SYNTHETIC: LEGOBATMAN 0x00729ad0 NuProcessColourFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00701e60
void NuProcessColourFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x00701e70
void NuProcessColourFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x00701fe0
void NuProcessColourFilterGen::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x00701ff0
void NuProcessColourFilterGen::destroyTextureResources() {}
