// nu2api/nu3d/pc/NuMovieGrab_PC.cpp: __FILE__ anchors at
// 0x006ea240..0x006ea2d0.

#include "../../nucore/common.h"
#include <stdio.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

typedef struct numoviegrabinfo_s {
  i32 width;    // 0x00
  i32 height;   // 0x04
  i32 bpp;      // 0x08
  void *buffer; // 0x0c
} NUMOVIEGRABINFO;

typedef struct nudisplaymode_s {
  i32 width;
  i32 height;
  i32 f8;
  i32 fc;
} NUDISPLAYMODE;

// GLOBAL: LEGOBATMAN 0x009d0eec
extern NUDISPLAYMODE *g_unk009d0eec; // display mode table

// GLOBAL: LEGOBATMAN 0x009d0ef0
extern i32 g_unk009d0ef0; // current display mode index

void Unk006e47f0(void *shader);

// GLOBAL: LEGOBATMAN 0x029f1b38
extern void *g_nuInstSurfGeomUnk029f1b38;
// GLOBAL: LEGOBATMAN 0x029f1b3c
extern void *g_nuInstSurfGeomUnk029f1b3c;

struct NuInstSurfGeom {
  static i32 DestroyPS();
};

// FUNCTION: LEGOBATMAN 0x006e8f20
i32 NuInstSurfGeom::DestroyPS() {
  Unk006e47f0(g_nuInstSurfGeomUnk029f1b38);
  Unk006e47f0(g_nuInstSurfGeomUnk029f1b3c);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x029dcc11
extern char g_nuScreenDumpPending;
// GLOBAL: LEGOBATMAN 0x029d1048
extern char *g_nuScreenDumpName;
// GLOBAL: LEGOBATMAN 0x029d104c
extern i32 g_nuScreenDumpIndex;
// GLOBAL: LEGOBATMAN 0x029d1050
extern i32 g_nuScreenDumpUnk029d1050;
// GLOBAL: LEGOBATMAN 0x029d1054
extern i32 g_nuScreenDumpUnk029d1054;

void Unk00529d40(i32 a, i32 b);
void *Unk006dd970(char *name, i32 mode);
i32 Unk00529c10();
i32 Unk00529c20();
void Unk006d3260(void *file, i32 a, i32 b);
void Unk006dcb00(void *file);
void Unk00529c30();

extern i32 PCDeviceHardwareVertexProcessingPC;

struct MovieGrabChunk {
  i32 f0;
  i32 f4;
  i32 f8;
  i32 fc;
};
extern i32 g_unk029f1ab0;
extern i32 g_unk029f1ab4[];
extern MovieGrabChunk g_unk029f1ac4[];
extern i32(__stdcall *g_unk02a17948)(i32, i32, void *, void *, i32, i32);
i32 FUN_006e8f40(i32 n, i32 *handles);

// STUB: LEGOBATMAN 0x006e8fc0
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz,
                          u32(__stdcall *fn)(void *)) {
  i32 n = g_unk029f1ab0;
  i32 chunk = (end - start) / n;
  if (chunk < minsz) {
    chunk = minsz;
  }
  if (chunk > end - start) {
    chunk = end - start;
  }
  i32 count = 0;
  i32 pos = 0;
  for (i32 i = 0; i < g_unk029f1ab0; i++) {
    g_unk029f1ac4[i].f4 = pos;
    pos += chunk;
    g_unk029f1ac4[i].fc = -1;
    if (pos > end) {
      g_unk029f1ac4[i].f0 = -1;
      g_unk029f1ac4[i].f4 = 0;
      g_unk029f1ac4[i].f8 = 0;
      break;
    }
    g_unk029f1ac4[i].f0 = i;
    g_unk029f1ac4[i].f8 = pos;
    count++;
  }
  g_unk029f1ac4[count - 1].f8 = end;
  for (i32 i = 1; i < count; i++) {
    g_unk029f1ab4[i] = g_unk02a17948(0, 0, (void *)fn, &g_unk029f1ac4[i], 0, 0);
  }
  fn(&g_unk029f1ac4[0]);
  return FUN_006e8f40(count - 1, &g_unk029f1ab4[1]) != 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e90a0
i32 PcGeometryBackendAvailable(void) {
  return PCDeviceHardwareVertexProcessingPC >= 4;
}

#include "../../numath/nuvec4.h"

#include "../../numath/nuvec.h"

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct VuVec { // size 0x10

  union { // size 0xc

    struct { // size 0xc
      f32 x; // 0x0
      f32 y; // 0x4
      f32 z; // 0x8
    };

    NUVEC xyz;
  }; // 0x0

  f32 w; // 0xc
#ifdef __cplusplus
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  VuVec DividedBy(f32 value) const;
  f32 Dot(const VuVec &other) const;
#endif
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef __declspec(align(16)) VuVec PC_GEOMETRY_BASIS_VECTOR;

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_CORNER { // size 0x10
  NUVEC position;                   // 0x0
  f32 w;                            // 0xc
} PC_GEOMETRY_CORNER;

// TCS layout, from saga-pc nu2api/nuinstsurfgeom_gen.h
struct PC_GEOMETRY_SORT_ITEM { // size 0xc
  u32 output_index;            // 0x0
  f32 distance_squared;        // 0x4
  u32 unknown_08;              // 0x8
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_OUTPUT { // size 0x50
  PC_GEOMETRY_CORNER corners[4];    // 0x00
  NUVEC basis_axis;                 // 0x40
  f32 distance_squared;             // 0x4c
} PC_GEOMETRY_OUTPUT;

static f32 Nu3dPcIncludesVuVecLengthSq(const VuVec &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

static void fun_005f7500(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
}

extern "C" NUVEC4 PcGeometryDistanceOrigin;

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);

struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

// FUNCTION: LEGOBATMAN 0x006e9250
i32 FUN_006e9250(char *p, i32 arg) {
  FUN_005314f0(0, 0, arg, 0x2000, *(Unk_VtObj2 **)(p + 0x18));
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e9280
i32 FUN_006e9280(char *p) {
  FUN_00531520(*(Unk_VtObj **)(p + 0x18));
  return 1;
}

struct RelObj {
  virtual void __stdcall v0();
  virtual void __stdcall v1();
  virtual void __stdcall Release();
};
struct RelHolder {
  char pad0[0x18];
  RelObj *a;
  RelObj *b;
  RelObj *c;
};
// FUNCTION: LEGOBATMAN 0x006e92a0
i32 FUN_006e92a0(RelHolder *h) {
  if (h->c)
    h->c->Release();
  if (h->b)
    h->b->Release();
  if (h->a)
    h->a->Release();
  return 1;
}

struct Unk006e94b0Arg {
  char pad0[4];
  u32 start;
  u32 end;
  u32 done;
};
extern char *g_nuInstSurfGeomUnk029f3ecc;
extern f32 NuVecNorm(void *out, void *v);
extern void NuVecCross(void *out, void *l, void *r);

// FUNCTION: LEGOBATMAN 0x006e94b0
i32 __stdcall FUN_006e94b0(Unk006e94b0Arg *a) {
  f32 t1[3];
  for (u32 i = a->start; i < a->end; i++) {
    char *p = g_nuInstSurfGeomUnk029f3ecc + i * 0x40;
    NuVecNorm(p + 0x10, p + 0x10);
    NuVecNorm(p + 0x20, p + 0x20);
    NuVecCross(t1, p + 0x10, p + 0x20);
    NuVecCross(p + 0x20, t1, p + 0x10);
  }
  a->done = 1;
  return 1;
}

struct Unk006e9c90Arg {
  char pad0[8];
  i32 f8;
};
struct Unk006e9c90Item {
  i32 v;
  i32 pad[3];
};
extern i32 g_unk029f1b14;
extern Unk006e9c90Arg *g_unk029f1b18;
extern i32 g_unk029f1b1c;
extern i32 g_unk029f1ab0;
extern Unk006e9c90Item g_unk029f1ad0[];
i32 __stdcall FUN_006e9550(void *a);
void FUN_006e8fc0(i32 a, i32 b, i32 c, i32(__stdcall *fn)(void *));

// FUNCTION: LEGOBATMAN 0x006e9c90
u8 FUN_006e9c90(i32 a, Unk006e9c90Arg *b, i32 *c) {
  g_unk029f1b14 = a;
  g_unk029f1b18 = b;
  g_unk029f1b1c = *c;
  FUN_006e8fc0(0, b->f8, 0x64, FUN_006e9550);
  for (i32 i = 0; i < g_unk029f1ab0; i++) {
    if (g_unk029f1ad0[i].v > 0) {
      *c += g_unk029f1ad0[i].v;
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e9cf0
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output,
                              PC_GEOMETRY_SORT_ITEM *items, i32 count) {
  PC_GEOMETRY_BASIS_VECTOR origin;
  origin.x = PcGeometryDistanceOrigin.x;
  origin.y = PcGeometryDistanceOrigin.y;
  origin.z = PcGeometryDistanceOrigin.z;
  for (i32 i = 0; i < count; ++i) {
    PC_GEOMETRY_BASIS_VECTOR delta;
    NUVEC *position = &output[i].corners[2].position;
    NUVEC difference;
    fun_005f7500(difference, origin.xyz, *position);
    delta.xyz = difference;
    output[i].distance_squared = Nu3dPcIncludesVuVecLengthSq(delta);
  }
  for (i32 i = 0; i < count; ++i) {
    items[i].distance_squared = output[items[i].output_index].distance_squared;
  }
  return 1;
}

struct MovieGrabEntry50 {
  i32 v[20];
};
struct MovieGrabSrc {
  char pad0[0xc];
  i32 *indices;
};
extern MovieGrabEntry50 *g_nuInstSurfGeomUnk029f3ed8;

struct MovieSortElem {
  int a;
  float key;
  int c;
};

// STUB: LEGOBATMAN 0x006e9f50
int MovieQuickSort(MovieSortElem *arr, int unused, int lo, int hi) {
  int origLo = lo;
  int origHi = hi;
  int mid = lo + (hi - lo) / 2;
  MovieSortElem t = arr[lo];
  arr[lo] = arr[mid];
  arr[mid] = t;
  MovieSortElem pivot = arr[lo];
  if (lo < hi)
    do {
      while (arr[hi].key < pivot.key && lo < hi) {
        hi--;
      }
      if (lo != hi) {
        t = arr[lo];
        arr[lo] = arr[hi];
        arr[hi] = t;
        lo++;
      }
      while (arr[lo].key > pivot.key && lo < hi) {
        lo++;
      }
      if (lo != hi) {
        t = arr[hi];
        arr[hi] = arr[lo];
        arr[lo] = t;
        hi--;
      }
      arr[lo] = pivot;
    } while (lo < hi);
  if (origLo < lo) {
    MovieQuickSort(arr, unused, origLo, lo - 1);
  }
  if (origHi > lo) {
    MovieQuickSort(arr, unused, lo + 1, origHi);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ea120
i32 NuMovieGrabCopyEntries(MovieGrabSrc *src, MovieGrabEntry50 *dest,
                           i32 count) {
  i32 i;
  for (i = 0; i < count; ++i) {
    dest[i] = g_nuInstSurfGeomUnk029f3ed8[src->indices[i * 3]];
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ea1a0
extern "C" void NuScreenDump(void) {
  char name[0x100];
  if (g_nuScreenDumpPending) {
    sprintf(name, "%s_%d.bmp", g_nuScreenDumpName, g_nuScreenDumpIndex);
    Unk00529d40(g_nuScreenDumpUnk029d1050, g_nuScreenDumpUnk029d1054);
    void *file = Unk006dd970(name, 1);
    if (file != NULL) {
      Unk006d3260(file, Unk00529c20(), Unk00529c10());
      Unk006dcb00(file);
    }
    Unk00529c30();
    g_nuScreenDumpPending = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ea240
i32 NuMovieGrabAttachFrameBuffer(NUMOVIEGRABINFO *info) {
  NUDISPLAYMODE mode = g_unk009d0eec[g_unk009d0ef0];
  info->width = mode.width;
  info->height = mode.height;
  info->buffer =
      NuMemAllocFn(info->bpp * mode.height * mode.width + 0x3c, __FILE__, 0x2e);
  return info->buffer != 0;
}

// FUNCTION: LEGOBATMAN 0x006ea2a0
void NuMovieGrabDetachFrameBuffer(NUMOVIEGRABINFO *info) {
  if (info->buffer != 0) {
    NuMemFreeFn(info->buffer, __FILE__, 0x3f);
    info->buffer = 0;
  }
}

class CD3DCoreGrab {
public:
  i32 Unk0052bbf0(i32 width, i32 height, u8 **bitmap);
  void FUN_0052b1c0();
  void FUN_0052b0e0(char flag);
  void FUN_0052bb00(char a, char b, i32 mode);
};

// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

extern "C" void *memcpy(void *dst, const void *src, unsigned int size);

// Grabs the back buffer as a .bmp image and copies its pixels out.
// FUNCTION: LEGOBATMAN 0x006ea2d0
i32 NuMovieGrabGetFrame(NUMOVIEGRABINFO *info) {
  if (info->buffer == 0)
    return 0;
  i32 width = info->width;
  i32 height = info->height;
  u8 *bitmap = 0;
  i32 size = g_d3dCoreGrab.Unk0052bbf0(width, height, &bitmap);
  if (size == *(i32 *)(bitmap + 2)) {
    u8 *pixels = bitmap + 0x36;
    if (info->bpp == 4) {
      memcpy(info->buffer, pixels, width * height * 4);
    } else if (info->bpp == 3) {
      for (i32 y = 0; y < info->height; y++) {
        for (i32 x = 0; x < info->width; x++) {
          ((u8 *)info->buffer)[(info->width * y + x) * 3] =
              pixels[(info->width * y + x) * 4];
          ((u8 *)info->buffer)[(info->width * y + x) * 3 + 1] =
              pixels[(info->width * y + x) * 4 + 1];
          ((u8 *)info->buffer)[(info->width * y + x) * 3 + 2] =
              pixels[(info->width * y + x) * 4 + 2];
        }
      }
    }
    NuMemFreeFn(bitmap, __FILE__, 0x87);
    return 1;
  }
  NuMemFreeFn(bitmap, __FILE__, 0x8c);
  return 0;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
struct PC_HG_SHADOW_STATE { // size 0x10

  union { // size 0xc

    struct {      // size 0xc
      i32 state0; // 0x0
      i32 state1; // 0x4
      i32 state2; // 0x8
    };

    NUVEC direction;
  }; // 0x0

  union { // size 0x4

    struct {            // size 0x4
      u8 unknown_0c[3]; // 0xc
      i8 state_byte;    // 0xf
    };

    u32 packed_colour;
  }; // 0xc
};

extern f32 PCShadowFarValue;

extern f32 PCShadowNearValue;

extern struct PC_HG_SHADOW_STATE PCShadowState;

// FUNCTION: LEGOBATMAN 0x006ea3d0
void Unk_006ea3d0(void) {}

struct Unk006ea580Surface {
  char pad0[4];
  u16 width;
  u16 height;
};
extern i32 g_unk_029dcc24;
extern Unk006ea580Surface *g_unk_029dcc28;
extern i32 g_unk_009d0a10;
extern i32 g_unk_009d0a14;
void Unk_006e40d0(void);

struct Unk006ea3e0Surface {
  char pad0[0x34];
  i32 f34;
};
extern i32 g_unk_029dcc2c;
extern i32 g_unk_00adf68c;
extern "C" void PCDeviceClear(u32 count, const void *rectangles, u32 flags,
                              u32 color, f32 z, u32 stencil);

// FUNCTION: LEGOBATMAN 0x006ea3e0
void NuMovieGrabClear(u32 flags, u32 color, f32 z) {
  i32 mode = g_unk_029dcc24;
  u32 f = 0;
  if (mode != 4 || g_unk_029dcc28 != 0) {
    if (flags & 0x100)
      f = 1;
  }
  if (mode != 4 || g_unk_029dcc2c != 0) {
    if (flags & 0x200)
      f |= 6;
    if (flags & 0x800)
      f |= 4;
  }
  if (flags != 0) {
    PCDeviceClear(0, 0, f,
                  ((color & 0xff) << 16) + ((color >> 16) & 0xff) +
                      (color & 0xff000000) + (color & 0xff00),
                  z, 0);
    mode = g_unk_029dcc24;
  }
  if (mode > 0) {
    if (mode > 2) {
      if (mode == 4 && g_unk_029dcc28 != 0) {
        ((Unk006ea3e0Surface *)g_unk_029dcc28)->f34 = g_unk_00adf68c;
        return;
      }
    } else {
      g_d3dCoreGrab.FUN_0052b0e0(mode == 2);
    }
  }
}

struct Unk006ea520Obj {
  char pad0[0x30];
  i32 f30;
};
extern i32 g_unk_009a2194;
extern Unk006ea520Obj *g_unk029dcc08;
void FUN_006ea4b0(Unk006ea520Obj *obj);

struct Unk006ea4b0Grab {
  void FUN_0052d240(Unk006ea520Obj *obj);
  void FUN_0052d320(Unk006ea520Obj *obj);
};
void FUN_006e40d0(Unk006ea520Obj *obj);

// FUNCTION: LEGOBATMAN 0x006ea4b0
void FUN_006ea4b0(Unk006ea520Obj *obj) {
  switch (g_unk_029dcc24) {
  case 1:
  case 2:
    if (obj != 0)
      obj->f30 = g_unk_00adf68c;
    ((Unk006ea4b0Grab *)&g_d3dCoreGrab)->FUN_0052d240(obj);
    return;
  case 3:
    if (obj != 0)
      obj->f30 = g_unk_00adf68c;
    ((Unk006ea4b0Grab *)&g_d3dCoreGrab)->FUN_0052d320(obj);
    return;
  case 4:
    FUN_006e40d0(obj);
    return;
  default:
    FUN_006e40d0(obj);
  }
}

// FUNCTION: LEGOBATMAN 0x006ea520
void FUN_006ea520(i32 v) {
  if (g_unk_009a2194 == v) {
    if (v != -1) {
      return;
    }
  } else if (v != -1) {
    g_unk_009a2194 = v;
  }
  if (g_unk029dcc08 != 0) {
    g_unk029dcc08->f30 = g_unk_00adf68c;
  }
  FUN_006ea4b0(g_unk029dcc08);
}

// FUNCTION: LEGOBATMAN 0x006ea560
void FUN_006ea560(char flag) { g_d3dCoreGrab.FUN_0052bb00(flag, flag, 0); }

// FUNCTION: LEGOBATMAN 0x006ea580
void Unk_006ea580(i32 *width, i32 *height) {
  if (g_unk_029dcc24 > 0) {
    if (g_unk_029dcc24 > 3) {
      if (g_unk_029dcc24 == 4) {
        *width = g_unk_029dcc28->width;
        *height = g_unk_029dcc28->height;
        return;
      }
    } else {
      *width = g_unk_009d0a10;
      *height = g_unk_009d0a14;
      return;
    }
  }
  Unk_006e40d0();
  *height = 0;
  *width = 0;
}

struct PcEffSurfReset {
  void Reset();
};
extern PcEffSurfReset g_unk_029dddd0;
extern PcEffSurfReset g_unk_029ddd94;

// FUNCTION: LEGOBATMAN 0x006ea5f0
void FUN_006ea5f0(void) {
  g_unk_029dddd0.Reset();
  g_unk_029ddd94.Reset();
}

// FUNCTION: LEGOBATMAN 0x006ea610
void Unk_006ea610(void) {}

// FUNCTION: LEGOBATMAN 0x006ea620
void FUN_006ea620(void) { g_d3dCoreGrab.FUN_0052b1c0(); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ea640
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance,
                        f32 far_distance) {
  PCShadowState.direction = *direction;
  PCShadowNearValue = near_distance;
  PCShadowFarValue = far_distance;
  PCShadowState.packed_colour =
      ((colour >> 1) & 0x007f7f7fu) + (colour & 0xff000000u) * 2u;
}

#include "../../numath/numtx.h"

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
struct PC_HG_SHADOW_PACKET { // size 0x68
  NUMTX matrix;              // 0x00
  void *ellipse;             // 0x40
  void *cylinder;            // 0x44
  void *third_shape;         // 0x48
  i32 state0;                // 0x4c
  i32 state1;                // 0x50
  i32 state2;                // 0x54
  i32 state_byte;            // 0x58
  f32 near_value;            // 0x5c
  f32 far_value;             // 0x60
  u8 ellipse_count;          // 0x64
  u8 cylinder_count;         // 0x65
  u8 third_count;            // 0x66
  u8 sequence;               // 0x67
};

extern i32 PCShadowPacketSequence;

extern struct PC_HG_SHADOW_PACKET PCShadowPackets[280];

extern i32 PCShadowPacketCount;

extern i32 g_unk029dcc50;
extern "C" void PCDeviceReleaseTexture(void **texture);
extern void *g_unk029dcc44;

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, void *data,
                                          u32 stride);
extern i32 g_unk029f4634;
extern char *g_unk029f4638;
extern u32 g_unk029f463c;
extern u32 *g_unk029e3c58;
extern i32 *g_unk029ee870;

extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetTextureStageState(u32 stage, u32 type, u32 value);
extern "C" void PCDeviceSetVertexDeclaration(void *decl);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
extern "C" void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);
extern void *g_unk009d0fb4;
extern void *g_unk029dcc30;

struct MovieVtx {
  f32 x, y, z, rhw;
  u32 color;
  f32 u, v;
};

struct MovieVB;
struct MovieVBVtbl {
  void *pad0[2];
  u32(__stdcall *Release)(MovieVB *);
  void *pad1[8];
  i32(__stdcall *Lock)(MovieVB *, u32, u32, void **, u32);
  i32(__stdcall *Unlock)(MovieVB *);
};
struct MovieVB {
  MovieVBVtbl *vtbl;
};
extern MovieVB *g_unk029dcc30_vb;
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 pool,
                                           u32 fvf, void *out);
extern u32 g_unk009d0a10;
extern u32 g_unk009d0a14;

// FUNCTION: LEGOBATMAN 0x006ea690
void MovieGrab_CreateQuadVB() {
  MovieVtx *v;
  if (g_unk029dcc30_vb) {
    g_unk029dcc30_vb->vtbl->Release(g_unk029dcc30_vb);
    g_unk029dcc30_vb = 0;
  }
  PCDeviceCreateVertexBuffer(0x70, 0, 0, 1, &g_unk029dcc30_vb);
  if (g_unk029dcc30_vb->vtbl->Lock(g_unk029dcc30_vb, 0, 0, (void **)&v, 0) >=
      0) {
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 0.5f;
    v[0].rhw = 1.0f;
    v[0].color = 0x80000000;
    v[1].x = (f32)g_unk009d0a10;
    v[1].y = 0.0f;
    v[1].z = 0.5f;
    v[1].rhw = 1.0f;
    v[1].color = 0x80000000;
    v[2].x = (f32)g_unk009d0a10;
    v[2].y = (f32)g_unk009d0a14;
    v[2].z = 0.5f;
    v[2].rhw = 1.0f;
    v[2].color = 0x80000000;
    v[3].x = 0.0f;
    v[3].y = (f32)g_unk009d0a14;
    v[3].z = 0.5f;
    v[3].rhw = 1.0f;
    v[3].color = 0x80000000;
    g_unk029dcc30_vb->vtbl->Unlock(g_unk029dcc30_vb);
  }
}

// FUNCTION: LEGOBATMAN 0x006ea7e0
void MovieGrab_SetupQuadState() {
  PCDeviceSetVertexShader(0);
  PCDeviceSetPixelShader(0);
  PCDeviceSetRenderState(0xe, 0);
  PCDeviceSetRenderState(0x89, 0);
  PCDeviceSetRenderState(0x1d, 0);
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTextureStageState(0, 1, 2);
  PCDeviceSetTextureStageState(0, 2, 0);
  PCDeviceSetTextureStageState(0, 4, 2);
  PCDeviceSetTextureStageState(0, 5, 0);
  PCDeviceSetTextureStageState(1, 1, 1);
  PCDeviceSetTextureStageState(1, 4, 1);
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 6);
  PCDeviceSetRenderState(0x37, 2);
  PCDeviceSetRenderState(0x35, 2);
  PCDeviceSetRenderState(0x36, 2);
  PCDeviceSetRenderState(0x39, 0);
  PCDeviceSetRenderState(0x3a, 0xff);
  PCDeviceSetRenderState(0x3b, 0xff);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0xab, 1);
  PCDeviceSetRenderState(0x13, 8);
  PCDeviceSetRenderState(0x14, 7);
  PCDeviceSetVertexDeclaration(g_unk009d0fb4);
  PCDeviceSetStreamSource(0, g_unk029dcc30, 0, 0x1c);
  PCDeviceDrawPrimitive(6, 0, 2);
}

// FUNCTION: LEGOBATMAN 0x006ea930
void FUN_006ea930() {
  PCDeviceDrawPrimitiveUPPc(4, g_unk029f4634 / 3, g_unk029f4638, 0xc);
  for (u32 i = 0; i < g_unk029f463c; i++) {
    PCDeviceDrawPrimitiveUPPc(6, g_unk029ee870[i] - 2,
                              g_unk029f4638 + g_unk029e3c58[i] * 12, 0x48);
  }
}

// FUNCTION: LEGOBATMAN 0x006eab50
void FUN_006eab50() { PCDeviceReleaseTexture(&g_unk029dcc44); }

void FUN_006ea690(void);

// FUNCTION: LEGOBATMAN 0x006eab60
void MovieReleaseTextureAndFinish() {
  PCDeviceReleaseTexture(&g_unk029dcc44);
  FUN_006ea690();
}

// FUNCTION: LEGOBATMAN 0x006eab80
void FUN_006eab80(i32 v) { g_unk029dcc50 = v; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006eabc0
void PCEnqueueHierarchyShadowGroup(NUMTX *matrix, void *ellipse,
                                   i32 ellipse_count, void *cylinder,
                                   i32 cylinder_count, void *third,
                                   i32 third_count) {
  if (PCShadowPacketCount >= 280) {
    return;
  }
  PCShadowPackets[PCShadowPacketCount].near_value = PCShadowNearValue;
  PCShadowPackets[PCShadowPacketCount].far_value = PCShadowFarValue;
  PCShadowPackets[PCShadowPacketCount].state0 = PCShadowState.state0;
  PCShadowPackets[PCShadowPacketCount].state1 = PCShadowState.state1;
  PCShadowPackets[PCShadowPacketCount].state2 = PCShadowState.state2;
  PCShadowPackets[PCShadowPacketCount].state_byte = PCShadowState.state_byte;
  PCShadowPackets[PCShadowPacketCount].matrix = *matrix;
  PCShadowPackets[PCShadowPacketCount].ellipse = ellipse;
  PCShadowPackets[PCShadowPacketCount].ellipse_count = (u8)ellipse_count;
  PCShadowPackets[PCShadowPacketCount].cylinder = cylinder;
  PCShadowPackets[PCShadowPacketCount].cylinder_count = (u8)cylinder_count;
  PCShadowPackets[PCShadowPacketCount].third_shape = third;
  PCShadowPackets[PCShadowPacketCount].third_count = (u8)third_count;
  PCShadowPackets[PCShadowPacketCount].sequence = (u8)PCShadowPacketSequence;
  ++PCShadowPacketCount;
  ++PCShadowPacketSequence;
}

// GLOBAL: LEGOBATMAN 0x00b102d4
extern i32 PCRndrGlobalId;
// GLOBAL: LEGOBATMAN 0x00b102d8
extern u16 PCRndrAmbientId;
// GLOBAL: LEGOBATMAN 0x00b102ec
extern i32 PCRndrAmbientFlag;
// GLOBAL: LEGOBATMAN 0x00b102f0
extern f32 PCRndrAmbientR;
// GLOBAL: LEGOBATMAN 0x00b102f4
extern f32 PCRndrAmbientG;
// GLOBAL: LEGOBATMAN 0x00b102f8
extern f32 PCRndrAmbientB;

struct Unk6eaf10 {
  i32 f0;
  i32 f4;
  char pad8[2];
  i16 fa;
  i32 fc;
  i16 f10;
  char pad12[6];
  i16 f18;
  i16 f1a;
  char pad1c[4];
  i16 f20;
};

struct Unk6eac90Group {
  void *ellipse;
  void *cylinder;
  void *third;
  u8 ellipse_count;
  u8 cylinder_count;
  u8 third_count;
  u8 joint;
};
struct Unk6eac90Obj {
  char pad0[0x19c];
  Unk6eac90Group *groups;
  u8 disabled;
};
extern u8 g_shadowsEnabled;
extern i32 g_shadowMethod;
extern i32 g_unk009a727c;
extern i32 g_unk029f2b34;
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

// FUNCTION: LEGOBATMAN 0x006eac90
void FUN_006eac90(Unk6eac90Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap) {
  if (g_shadowsEnabled != 0 && g_shadowMethod == 1) {
    Unk6eac90Group *g = obj->groups;
    if (g != NULL && obj->disabled == 0 && g->joint != 0xff) {
      do {
        if (PCShadowPacketCount < 0x118 && g_unk009a727c != 0) {
          NUMTX tmp;
          if (remap != NULL)
            NuMtxMulVU0(&tmp, &base[remap[g->joint]], parent);
          else
            NuMtxMulVU0(&tmp, &base[g->joint], parent);
          PCEnqueueHierarchyShadowGroup(&tmp, g->ellipse, g->ellipse_count,
                                        g->cylinder, g->cylinder_count,
                                        g->third, g->third_count);
          g_unk029f2b34 = 1;
        }
        g++;
      } while (g->joint != 0xff);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006eaf10
void FUN_006eaf10(Unk6eaf10 *o) {
  o->f0 = 0;
  o->f4 = -1;
  o->fc = -1;
  o->f10 = -1;
  o->f18 = -1;
  o->f1a = -1;
  o->fa = -1;
  o->f20 = -1;
}
// write it here

// FUNCTION: LEGOBATMAN 0x006eaf40
void Unk_006eaf40(void) {}

// FUNCTION: LEGOBATMAN 0x006eaf50
void NuRndrSetAmbientLightPS(NUVEC *colour) {
  PCRndrAmbientR = colour->x;
  PCRndrAmbientG = colour->y;
  PCRndrAmbientB = colour->z;
  PCRndrGlobalId++;
  PCRndrAmbientId++;
  PCRndrAmbientFlag = 0;
}

struct SpecMtx {
  f32 m[16];
};
struct SpecState {
  SpecMtx mtx;
  NUVEC colour;
  NUVEC direction;
};
extern SpecState PCRndrSpecular; // 0x00b10448

struct ViewportMtxCopy;
ViewportMtxCopy *FUN_007163b0(void);
struct V3 {
  f32 x, y, z;
};
extern V3 g_unkb102fc, g_unkb10308, g_unkb10314, g_unkb10320, g_unkb1032c,
    g_unkb10338;
void NuVecMtxRotate(V3 *out, V3 *v, void *m);
f32 NuVecNorm(V3 *out, V3 *v);

// FUNCTION: LEGOBATMAN 0x006eaf90
void FUN_006eaf90(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5) {
  void *vp = (void *)FUN_007163b0();
  g_unkb10320 = *a1;
  g_unkb1032c = *a3;
  g_unkb10338 = *a5;
  NuVecMtxRotate(&g_unkb102fc, a0, vp);
  NuVecMtxRotate(&g_unkb10308, a2, vp);
  NuVecMtxRotate(&g_unkb10314, a4, vp);
  NuVecNorm(&g_unkb102fc, &g_unkb102fc);
  NuVecNorm(&g_unkb10308, &g_unkb10308);
  NuVecNorm(&g_unkb10314, &g_unkb10314);
  ++PCRndrGlobalId;
  ++PCRndrAmbientId;
  PCRndrAmbientFlag = 0;
}

extern V3 g_unkb10344, g_unkb10350, g_unkb1035c, g_unkb10368, g_unkb10374,
    g_unkb10380;

// FUNCTION: LEGOBATMAN 0x006eb080
void FUN_006eb080(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5) {
  void *vp = (void *)FUN_007163b0();
  g_unkb10368 = *a1;
  g_unkb10374 = *a3;
  g_unkb10380 = *a5;
  NuVecMtxRotate(&g_unkb10344, a0, vp);
  NuVecMtxRotate(&g_unkb10350, a2, vp);
  NuVecMtxRotate(&g_unkb1035c, a4, vp);
  NuVecNorm(&g_unkb10344, &g_unkb10344);
  NuVecNorm(&g_unkb10350, &g_unkb10350);
  NuVecNorm(&g_unkb1035c, &g_unkb1035c);
  ++PCRndrGlobalId;
  ++PCRndrAmbientId;
  PCRndrAmbientFlag = 0;
}

// FUNCTION: LEGOBATMAN 0x006eb2d0
void NuRndrStateSetSpecularLightEx(const NUVEC *direction,
                                   const SpecMtx *matrix, const NUVEC *colour) {
  PCRndrSpecular.mtx = *matrix;
  PCRndrSpecular.colour = *colour;
  PCRndrSpecular.direction = *direction;
  ++PCRndrGlobalId;
  ++PCRndrAmbientId;
  PCRndrAmbientFlag = 0;
}

struct DLVertexGroupCursor {
  union {
    u32 addr;
    u32 *u32_ptr;
    f32 *f32_ptr;
  };
};
struct DLVertexGroupSource {
  u8 count;
  u8 pad1;
  u8 flags;
  u8 pad3;
  i8 *values;
};
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
extern DLVertexGroupSource *NuPrimVertexGroupSource;

extern u32 **g_unk029f3d18;

struct ViewportMtxCopy {
  f32 m[16];
};
extern ViewportMtxCopy g_unkb104bc;
extern i32 g_unkb104b8;
extern f32 g_unkb104fc, g_unkb10500, g_unkb10504, g_unkb10508, g_unkb1050c,
    g_unkb10510;
extern f32 g_unkb10538, g_unkb1053c, g_unkb10540, g_unkb10544;
extern u16 g_unkb102e0;
extern i32 g_unk029f3f74, g_unk029f3f78;
extern i32 g_rndr_state_global_id;
ViewportMtxCopy *FUN_007163b0(void);
f32 *FUN_007163c0(void);
void NuVpGetPosition2(f32 *x, f32 *y);
void NuVpGetSize2(f32 *width, f32 *height);

// FUNCTION: LEGOBATMAN 0x006eb340
void FUN_006eb340(void) {
  f32 *scissor = FUN_007163c0();
  g_unkb104bc = *FUN_007163b0();
  g_unkb104fc = scissor[0];
  g_unkb10500 = scissor[5];
  g_unkb10504 = scissor[10];
  g_unkb10508 = scissor[11];
  g_unkb1050c = scissor[14];
  g_unkb10510 = scissor[15];
  NuVpGetPosition2(&g_unkb10538, &g_unkb1053c);
  NuVpGetSize2(&g_unkb10540, &g_unkb10544);
  {
    f64 sx = (f64)g_unk029f3f74 / 640.0;
    g_rndr_state_global_id += 1;
    g_unkb102e0 += 1;
    g_unkb104b8 = 0;
    g_unkb10538 *= sx;
    g_unkb10540 *= sx;
  }
  {
    f64 sy = (f64)g_unk029f3f78 / 224.0;
    g_unkb1053c *= sy;
    g_unkb10544 *= sy;
  }
}

struct Unk6eb4c0Vec4 {
  f32 x, y, z, w;
};
struct Unk6eb4c0Out {
  f32 a[3];
  f32 one;
  Unk6eb4c0Vec4 b[3];
  Unk6eb4c0Vec4 c[3];
  Unk6eb4c0Vec4 d[3];
  Unk6eb4c0Vec4 e[3];
  u32 m[16];
  u32 t[3];
};

// STUB: LEGOBATMAN 0x006eb4c0
void FUN_006eb4c0(char *o) {
  Unk6eb4c0Out *out;
  i32 i;
  *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
  u32 **g = g_unk029f3d18;
  out = (Unk6eb4c0Out *)*g;
  *g = (u32 *)((char *)out + 0x11c);
  out->a[0] = *(f32 *)(o + 0x28);
  out->a[1] = *(f32 *)(o + 0x2c);
  out->a[2] = *(f32 *)(o + 0x30);
  out->one = 1.0f;
  {
    f32 *dp = (f32 *)out + 5;
    f32 *sp = (f32 *)(o + 0x5c);
    for (i = 3; i != 0; i--) {
      dp[-1] = sp[-1];
      dp[0] = sp[0];
      dp[1] = sp[1];
      dp[2] = 1.0f;
      ((u32 *)dp)[7] = ((u32 *)sp)[-13];
      ((u32 *)dp)[8] = ((u32 *)sp)[-12];
      u32 t = ((u32 *)sp)[-11];
      dp[10] = 1.0f;
      ((u32 *)dp)[9] = t;
      dp += 4;
      sp += 3;
    }
  }
  {
    f32 *dp = (f32 *)out + 0x1d;
    f32 *sp = (f32 *)(o + 0xa4);
    for (i = 3; i != 0; i--) {
      dp[-1] = sp[-1];
      dp[0] = sp[0];
      dp[1] = sp[1];
      dp[2] = 1.0f;
      ((u32 *)dp)[7] = ((u32 *)sp)[-13];
      ((u32 *)dp)[8] = ((u32 *)sp)[-12];
      u32 t = ((u32 *)sp)[-11];
      dp[10] = 1.0f;
      ((u32 *)dp)[9] = t;
      dp += 4;
      sp += 3;
    }
  }
  for (i = 0; i < 16; i++)
    out->m[i] = *(u32 *)(o + 0x180 + i * 4);
  out->t[0] = *(u32 *)(o + 0x1c0);
  out->t[1] = *(u32 *)(o + 0x1c4);
  out->t[2] = *(u32 *)(o + 0x1c8);
}

// STUB: LEGOBATMAN 0x006eb5c0
void FUN_006eb5c0(char *o) {
  f32 one;
  u32 **g = g_unk029f3d18;
  u32 **g2;
  u32 *p;
  *g = (u32 *)(((u32)*g + 15) & ~15);
  g2 = g_unk029f3d18;
  one = 1.0f;
  **g2 = *(u8 *)(o + 0x1d9);
  *g2 += 1;
  p = *g2;
  if (*(u8 *)(o + 0x1d9) != 0) {
    *(f32 *)p = *(f32 *)(o + 0x1dc);
  } else {
    *(f32 *)p = one;
  }
  *g2 = ++p;
  if (*(u8 *)(o + 0x1da) != 0) {
    *g2 = ++p;
    *(f32 *)(p - 1) = *(f32 *)(o + 0x1e4);
    *g2 = ++p;
    *(f32 *)(p - 1) = *(f32 *)(o + 0x1e8);
    *g2 = ++p;
    *(f32 *)(p - 1) = *(f32 *)(o + 0x1ec);
  } else {
    *(f32 *)p = one;
    p += 3;
    *(f32 *)(p - 2) = one;
    *g2 = p;
    *(f32 *)(p - 1) = one;
  }
}

// STUB: LEGOBATMAN 0x006eb650
void FUN_006eb650(char *o) {
  u32 **g = g_unk029f3d18;
  *g = (u32 *)(((u32)*g + 15) & ~15);
  u32 **g2 = g_unk029f3d18;
  **g2 = *(u32 *)(o + 0x280);
  *g2 += 1;
}

// STUB: LEGOBATMAN 0x006eb680
void FUN_006eb680(char *o) {
  u32 **g = g_unk029f3d18;
  u32 **g2;
  u32 *p;
  *g = (u32 *)(((u32)*g + 15) & ~15);
  g2 = g_unk029f3d18;
  **g2 = *(u32 *)(o + 0x250);
  *g2 += 1;
  p = *g2;
  if (*(u32 *)(o + 0x250) != 0) {
    u32 v = *(u32 *)(o + 0x25c);
    *p = v;
    *g2 += 1;
    p = *g2;
    *(f32 *)p = *(f32 *)(o + 0x254);
    *g2 = ++p;
    *(f32 *)p = *(f32 *)(o + 0x258);
    *g2 = ++p;
    *(f32 *)p = *(f32 *)(o + 0x260);
    *g2 = ++p;
    *(f32 *)p = *(f32 *)(o + 0x264);
    *g2 = ++p;
    *(f32 *)p = *(f32 *)(o + 0x268);
    *g2 = ++p;
  }
}

// FUNCTION: LEGOBATMAN 0x006eb710
void *DisplayListBuildVertexGroupPacket(void *unused) {
  DLVertexGroupCursor *cursor;
  u32 *packet;
  f32 *output;
  i8 *values;
  i32 i;

  if (NuPrimVertexGroupSource != 0) {
    NuDisplayListStreamCursor->addr =
        (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
    cursor = NuDisplayListStreamCursor;
    packet = cursor->u32_ptr;
    *packet = NuPrimVertexGroupSource->count;
    cursor->addr += sizeof(u32);
    *cursor->u32_ptr = NuPrimVertexGroupSource->flags;
    cursor->addr += sizeof(u32);
    output = cursor->f32_ptr;
    cursor->addr += ((NuPrimVertexGroupSource->count + 3) / 4) * 0x10;
    values = NuPrimVertexGroupSource->values;
    for (i = 0; i < NuPrimVertexGroupSource->count; ++i) {
      *output++ = (f32)*values++;
    }
    return packet;
  }
  return 0;
}

struct MovieInitBlock {
  int d[0xa7];
};
extern MovieInitBlock DAT_00b102c8;

// FUNCTION: LEGOBATMAN 0x006eb810
void FUN_006eb810(MovieInitBlock *p) {
  *p = DAT_00b102c8;
  p->d[0x24c / 4] = 0;
  p->d[0x1f0 / 4] = 0;
  p->d[0x24 / 4] = 0;
  p->d[0x26c / 4] = 0;
}
// write it here

extern u8 DAT_00b104a1;
extern u8 DAT_00b104a2;
extern f32 DAT_00b104a4;
extern f32 DAT_00b104ac;
extern f32 DAT_00b104b0;
extern f32 DAT_00b104b4;
extern u16 DAT_00b102d2;
extern i32 DAT_00b10534;

void FUN_006eb840(char *p);

// FUNCTION: LEGOBATMAN 0x006eb8a0
void FUN_006eb8a0(void) { FUN_006eb840((char *)&DAT_00b102c8); }

extern u16 DAT_00b102e2;
extern char g_mtx029960d0[], g_mtx00b05940[];
extern f32 g_f009a1958;
extern i32 g_i00b10514, g_i00b10518;
void NuMtxSetIdentity(numtx_s *m);
extern "C" void *memset(void *, int, unsigned int);

// FUNCTION: LEGOBATMAN 0x006eb8c0
void FUN_006eb8c0(void) {
  memset(&DAT_00b102c8, 0, 0x29c);
  NuMtxSetIdentity((numtx_s *)g_mtx029960d0);
  NuMtxSetIdentity((numtx_s *)g_mtx00b05940);
  g_f009a1958 = 1.0f;
  g_rndr_state_global_id += 1;
  DAT_00b102e2 += 1;
  g_i00b10518 = 0;
  g_i00b10514 = 0;
  FUN_006eb340();
}

// FUNCTION: LEGOBATMAN 0x006eb920
void FUN_006eb920(u8 a, u8 b, f32 c, f32 *v) {
  DAT_00b104a4 = c;
  DAT_00b104a1 = a;
  DAT_00b104a2 = b;
  if (v) {
    DAT_00b104ac = v[0];
    DAT_00b104b0 = v[1];
    DAT_00b104b4 = v[2];
  }
  i32 one = 1;
  PCRndrGlobalId += one;
  DAT_00b102d2 += one;
  DAT_00b10534 = 0;
}

extern u16 DAT_00b102e0;
extern u16 DAT_00b102e2;
extern u16 DAT_00b102e8;

// STUB: LEGOBATMAN 0x006eb840
void FUN_006eb840(char *p) {
  i32 z = 0;
  p[0x1d9] = 0;
  p[0x1da] = 0;
  *(i32 *)(p + 0x24c) = 0;
  *(i32 *)(p + 0x24) = 0;
  *(i32 *)(p + 0x1f0) = 0;
  *(i32 *)(p + 0x26c) = 0;
  *(i32 *)(p + 0x284) = 0;
  i32 m = -1;
  DAT_00b102c8.d[0] = 0;
  DAT_00b102c8.d[1] = m;
  PCRndrGlobalId = m;
  PCRndrAmbientId = (u16)m;
  DAT_00b102e0 = (u16)m;
  DAT_00b102e2 = (u16)m;
  DAT_00b102d2 = (u16)m;
  DAT_00b102e8 = (u16)m;
}
