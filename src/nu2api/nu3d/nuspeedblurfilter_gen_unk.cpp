// nu2api/nu3d: NuSpeedBlurFilterGen (RTTI vtable 0x897cd4; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "../numath/nuvec4.h"
void NuVec4Scale(NUVEC4 *out, NUVEC4 *input, f32 scale);
void NuMtxInvH(NUMTX *mi, const NUMTX *m0);

struct nueffecttex_s;

nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                   i32 format, i32 usage);
void Unk006e49c0(nueffecttex_s *tex, i32 a, i32 b, i32 c); // sampler state
void Unk006e4b90(nueffecttex_s *tex, i32 a, i32 b);        // address mode
void Unk006e47f0(nueffecttex_s *tex); // releases the effect texture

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

struct NuSpeedBlurFilterGen : NuPostFilterGen {
  NuSpeedBlurFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  u8 pad0c[0x14 - 0xc];
  nueffecttex_s *texture;     // 0x14
  struct NuSpeedBlurCam *cam; // 0x18
  NUVEC4 computeBlurVec();
};

// FUNCTION: LEGOBATMAN 0x00701bf0
NuSpeedBlurFilterGen::NuSpeedBlurFilterGen() {}

// SYNTHETIC: LEGOBATMAN 0x00701c00 NuSpeedBlurFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00701c20
void NuSpeedBlurFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x00701c30
void NuSpeedBlurFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x00701c40
void NuSpeedBlurFilterGen::initTextureResources(i32 width, i32 height) {
  texture = NuEffectTexCreate2D(width / 2, height / 2, 1, 0x21, 2);
  Unk006e49c0(texture, 2, 2, 0);
  Unk006e4b90(texture, 2, 2);
}

// FUNCTION: LEGOBATMAN 0x00701c90
void NuSpeedBlurFilterGen::destroyTextureResources() { Unk006e47f0(texture); }

static f32 motionFactorPanClamp = 0.02f;

static f32 motionFactorPull = -0.024f;

static f32 motionFactorPan = 0.01f;

struct NuSpeedBlurCam {
  char pad0[4];
  NUMTX view;
  NUMTX proj;
  char pad84[4];
  f32 scale;
};

void FUN_006853e0(NUVEC4 *out, NUVEC4 *v, NUMTX *m);

// STUB: LEGOBATMAN 0x00701ca0
NUVEC4 NuSpeedBlurFilterGen::computeBlurVec() {
  f32 buf[5];
  NUVEC4 &a = *(NUVEC4 *)buf;
  NUVEC4 &b = *(NUVEC4 *)(buf + 1);
  NUMTX inv1;
  f32 lo, hi;

  {
    NUMTX inv0;
    NuMtxInvH(&inv0, &cam->view);
    NuMtxInvH(&inv1, &cam->proj);
    FUN_006853e0(&a, (NUVEC4 *)&inv0.m30, &cam->proj);
  }
  if (a.w < 0.0f) {
    FUN_006853e0(&b, (NUVEC4 *)&inv1.m30, &cam->view);
    b.x *= -1.0;
    b.y *= -1.0;
    b.z *= -1.0;
  }
  {
    f32 s = 1.0f / b.w;
    NuVec4Scale(&b, &b, s);
  }
  b.x *= motionFactorPanClamp;
  b.y *= motionFactorPanClamp;
  b.z *= motionFactorPan;
  NuVec4Scale(&b, &b, cam->scale);
  hi = motionFactorPull;
  lo = -hi;
  if (b.x < lo)
    b.x = lo;
  else if (b.x > hi)
    b.x = hi;
  if (b.y < lo)
    b.y = lo;
  else if (b.y > hi)
    b.y = hi;
  NUVEC4 r;
  r.x = b.x;
  r.y = b.y;
  r.z = b.z;
  r.w = 0.0f;
  return r;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00701e20
void NuSpeedBlurSetMotionFactors(f32 pan, f32 pull, f32 clamp) {
  motionFactorPan = pan;
  motionFactorPull = pull;
  motionFactorPanClamp = clamp;
}
