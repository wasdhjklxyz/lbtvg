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

// FUNCTION: LEGOBATMAN 0x006eaf50
void NuRndrSetAmbientLightPS(NUVEC *colour) {
  PCRndrAmbientR = colour->x;
  PCRndrAmbientG = colour->y;
  PCRndrAmbientB = colour->z;
  PCRndrGlobalId++;
  PCRndrAmbientId++;
  PCRndrAmbientFlag = 0;
}
