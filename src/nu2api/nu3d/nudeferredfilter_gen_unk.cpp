// nu2api/nu3d: NuDeferredFilterGen (RTTI vtable 0x897e34; saga
// NuDeferredFilterGen.h, nupostfilter_generic.cpp). PC layout; file name by
// analogy with the nuprocesscolourfilter_gen.cpp anchor; unproven.

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"

struct nueffecttex_s;

void Unk006e47f0(nueffecttex_s *tex); // releases the effect texture
nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                   i32 format, i32 usage);
void Unk006e4980(nueffecttex_s *tex, i32 a, i32 b); // NuEffectTexSetLODs
void Unk006e4b90(nueffecttex_s *tex, i32 a,
                 i32 b);                          // NuEffectTexSetAddressing2D
void Unk006e49b0(nueffecttex_s *tex, i32 colour); // NuEffectTexSetBorderColour
void Unk006e49c0(nueffecttex_s *tex, i32 a, i32 b,
                 i32 c);             // NuEffectTexSetFilters
i32 Unk006e4900(nueffecttex_s *tex); // NuEffectTexGetWidth
i32 Unk006e4910(nueffecttex_s *tex); // NuEffectTexGetHeight
i32 Unk006e4950(nueffecttex_s *tex); // NuEffectTexGetLevels

struct nushaderprogram_s;
void Unk00530ca0(i32 state, i32 value); // render state

struct NuPostFilter {
  static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                   i32 dst_level, nushaderprogram_s *program,
                   nueffecttex_s *extra);
  static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
};

// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c; // copy program
// GLOBAL: LEGOBATMAN 0x029f3e48
extern nushaderprogram_s *g_unk029f3e48; // blur program

// GLOBAL: LEGOBATMAN 0x029dcc08
extern nueffecttex_s *g_unk029dcc08; // default effect texture

struct NuPostFilterGen {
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

struct NuDeferredFilterGen : NuPostFilterGen {
  NuDeferredFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void resetAll();
  virtual bool isEnabled();
  virtual void template_blurLuminanceMap(); // 9

  nueffecttex_s *tex0c;    // 0x0c
  nueffecttex_s *i10;      // 0x10
  nueffecttex_s *i14;      // 0x14
  nueffecttex_s *tex18;    // 0x18
  bool b1c;                // 0x1c
  nueffecttex_s *tex20[2]; // 0x20
  nueffecttex_s *tex28[2]; // 0x28
  nueffecttex_s *tex30[2]; // 0x30
  i32 i38;                 // 0x38
  union {
    i32 i3c; // 0x3c, zeroed as an int in resetAll
    f32 f3c; // and as a float in the ctor
  };
  i32 i40;                     // 0x40
  i32 i44;                     // 0x44
  i32 dynamic_light_count;     // 0x48
  i32 i4c;                     // 0x4c
  i32 deferred_geometry_count; // 0x50
};

// FUNCTION: LEGOBATMAN 0x007080e0
NuDeferredFilterGen::NuDeferredFilterGen() {
  enabled = false;
  i38 = 0;
  f3c = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00708100
bool NuDeferredFilterGen::isEnabled() {
  return enabled && (dynamic_light_count != 0 || deferred_geometry_count > 0);
}

// SYNTHETIC: LEGOBATMAN 0x00708120 NuDeferredFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00708140
void NuDeferredFilterGen::initResources() { resetAll(); }

// FUNCTION: LEGOBATMAN 0x00708150
void NuDeferredFilterGen::destroyResources() {}

// STUB: LEGOBATMAN 0x00708160
// b1c = (width / 2 == width): original materialises it via xor ecx/sete cl
// with width in esi; 10 spellings tried
void NuDeferredFilterGen::initTextureResources(i32 width, i32 height) {
  for (i32 i = 0; i < 2; i++) {
    tex30[i] = tex20[i];
    Unk006e4980(tex20[i], 0, 1);
    Unk006e4b90(tex20[i], 3, 3);
    Unk006e49b0(tex20[i], -1);
    Unk006e49c0(tex20[i], 1, 1, 0);
  }
  b1c = width / 2 == width;
  if (!b1c)
    tex0c = g_unk029dcc08;
  else
    tex0c = NuEffectTexCreate2D(width, height, 1, 0x21, 2);
  if (nuapi.unkcc != 0) {
    i32 h = Unk006e4910(tex0c);
    i32 w = Unk006e4900(tex0c);
    i10 = NuEffectTexCreate2D(w, h, 1, 0x21, 2);
  } else
    i10 = 0;
  i14 = tex0c;
  if (!b1c)
    tex18 = g_unk029dcc08;
  else
    tex18 = NuEffectTexCreate2D(0x200, 0x200, 4, 0x21, 2);
  program = Unk006e4950(tex18) > 4 ? 4 : Unk006e4950(tex18);
  if (program == 0)
    program = 4;
}

// FUNCTION: LEGOBATMAN 0x00708280
void NuDeferredFilterGen::destroyTextureResources() {
  for (i32 i = 0; i < 2; i++) {
    if (tex28[i] != 0) {
      Unk006e47f0(tex28[i]);
      tex28[i] = 0;
    }
    if (tex20[i] != 0) {
      Unk006e47f0(tex20[i]);
      tex20[i] = 0;
    }
  }
  i14 = 0;
  i10 = 0;
}

// FUNCTION: LEGOBATMAN 0x007082d0
void NuDeferredFilterGen::resetAll() {
  i38 = 0;
  i3c = 0;
  i40 = 0;
  i44 = 0;
  dynamic_light_count = 0;
  i4c = 0;
  deferred_geometry_count = 0;
}

// STUB: LEGOBATMAN 0x007082f0
void FUN_007082f0() {}

// FUNCTION: LEGOBATMAN 0x007089c0
void NuDeferredFilterGen::template_blurLuminanceMap() {
  Unk00530ca0(0x16, 1);
  Unk00530ca0(0xf, 0);
  Unk00530ca0(0x1b, 0);
  Unk00530ca0(7, 0);
  Unk00530ca0(0x34, 0);
  NuPostFilter::copy(tex18, 0, i14, 0, g_unk029f3e2c, 0);
  NuPostFilter::blur7x7(tex18, 0, tex18, 1, 2, program - 1, true, 1.0f,
                        g_unk029f3e48);
}

i32 NuFileWrite(i32 file, void *data, i32 size);
i32 NuFileWriteInt(i32 file, i32 value);
i32 NuFilePos(i32 file);
extern i32 g_unk029e6518;
extern i32 g_unk029f18a0[];

struct PCEffectTexView;
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
struct DeferredItem {
  i32 pad0;
  char flag;
};
void FUN_00706d40(DeferredItem *item, i32 a, i32 b, i32 c);
struct DeferredItemList {
  char pad0[0x4c];
  DeferredItem **items;
  i32 count;
  void FUN_00708c80(i32 a, i32 b, i32 c);
};

// FUNCTION: LEGOBATMAN 0x00708c80
void DeferredItemList::FUN_00708c80(i32 a, i32 b, i32 c) {
  for (i32 i = 0; i != 8; i++) {
    PCGraphicsBindEffectTexture(0, i);
  }
  for (i32 i = 0; i != count; i++) {
    DeferredItem *item = items[i];
    if (item->flag != 0) {
      FUN_00706d40(item, a, b, c);
    }
  }
}

// STUB: LEGOBATMAN 0x00708d00
i32 NuFileWriteBlockHeader(i32 file, void *data, void *data2) {
  NuFileWrite(file, data, 4);
  g_unk029f18a0[g_unk029e6518] = NuFilePos(file);
  g_unk029e6518++;
  NuFileWriteInt(file, 0);
  if (data2 != 0) {
    NuFileWrite(file, data2, 4);
  }
  return g_unk029e6518 - 1;
}

__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

// STUB: LEGOBATMAN 0x00708dc0
static void NuFileEndBlock(i32 file) {
  i32 start = g_unk029f18a0[g_unk029e6518];
  g_unk029e6518--;
  i32 end = NuFilePos(file);
  NuFileSeek(file, start, 0);
  NuFileWriteInt(file, end - start - 4);
  NuFileSeek(file, end, 0);
}

u32 NuFileWriteUnsignedInt(i32 file, u32 value);
i32 NuFileWriteUnsignedShort(i32 file, u16 value);

struct Unk708e10Data {
  u32 a, b, c;
  u16 d, e;
  u32 f, g, h, i, j, k;
};

// STUB: LEGOBATMAN 0x00708e10
static void Unk_WriteHeader(Unk708e10Data *s, i32 file) {
  NuFileWriteUnsignedInt(file, s->a);
  NuFileWriteUnsignedInt(file, s->b);
  NuFileWriteUnsignedInt(file, s->c);
  NuFileWriteUnsignedShort(file, s->d);
  NuFileWriteUnsignedShort(file, s->e);
  NuFileWriteUnsignedInt(file, s->f);
  NuFileWriteUnsignedInt(file, s->g);
  NuFileWriteUnsignedInt(file, s->h);
  NuFileWriteUnsignedInt(file, s->i);
  NuFileWriteUnsignedInt(file, s->j);
  NuFileWriteUnsignedInt(file, s->k);
}

i32 NuFileWriteShort(i32 file, i16 value);
struct Unk708f60Data {
  i32 i[12];
  u16 s[4];
};
// STUB: LEGOBATMAN 0x00708f60
static void Unk_WriteBody(Unk708f60Data *d, i32 file) {
  NuFileWriteInt(file, d->i[0]);
  NuFileWriteInt(file, d->i[1]);
  NuFileWriteInt(file, d->i[2]);
  NuFileWriteInt(file, d->i[3]);
  NuFileWriteInt(file, d->i[4]);
  NuFileWriteInt(file, d->i[5]);
  NuFileWriteInt(file, d->i[6]);
  NuFileWriteInt(file, d->i[7]);
  NuFileWriteInt(file, d->i[8]);
  NuFileWriteInt(file, d->i[9]);
  NuFileWriteInt(file, d->i[10]);
  NuFileWriteInt(file, d->i[11]);
  NuFileWriteShort(file, d->s[0]);
  NuFileWriteShort(file, d->s[1]);
  NuFileWriteShort(file, d->s[2]);
  NuFileWriteShort(file, d->s[3]);
}
