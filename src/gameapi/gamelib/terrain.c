// gameapi/gamelib/terrain.c: the __FILE__ string in TerrainInitEx
// (0x5632c0) names it. Starting point: ref/saga/src/legoapi/render/core/
// terrain.cpp (TCS era; Batman's layouts differ in places). C: the Mac
// symbols are unmangled and its statics are local 'b'/'t'.
//
// TU extent: the header-static copies NuFdiv (0x557d40) and NuSinApprox
// (0x557ef0) are called from 0x557f90..0x5737c0 and 0x56b1c0..0x582450, so
// the object runs from ~0x557d00 to past 0x582450: crc, sfx, debris and edpp
// code share it (as on the Mac, where PlatSkin*, Ter*, debris*, sfx* and
// edpp* statics are one object's). Those parts still live in crc_unk.c,
// sfx_unk.cpp, game_deb_unk.cpp and edtoolsall_plain_unk.cpp; the header
// static copies are annotated in crc_unk.c. Exe order inside the terrain part
// does not follow saga's file order; the Mac's local order mostly does.

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct nuvec_s {
  f32 x;
  f32 y;
  f32 z;
} NUVEC;

// saga's tertype, 0x64 bytes.
typedef struct tertype {
  f32 min_x; // 0x00
  f32 max_x;
  f32 min_y;
  f32 max_y;
  f32 min_z;
  f32 max_z;
  NUVEC vectors[4]; // 0x18
  NUVEC normals[2]; // 0x48
  u8 material[2];   // 0x60
  u8 flags;         // 0x62
  u8 normal_flags;  // 0x63
} TERRAIN_SHAPE;

typedef union TERRAIN_SCAN_WORD {
  struct {
    i16 shape_count;
    i16 terrain_group;
  } header;
  TERRAIN_SHAPE *shape;
  u32 opaque_bits;
} TERRAIN_SCAN_WORD;

#define TERRAIN_GROUP_PLATFORM(group) (CurTerr->platforms[(group)->scene_index])
#define TERRAIN_GROUP_MATRIX(group) (TERRAIN_GROUP_PLATFORM(group).scene_object)

enum {
  NUTRIGTABLE_COUNT = 32768,
  TERRAIN_HIT_TYPE_NONE = 0,
  TERRAIN_HIT_TYPE_FACE = 1,
  TERRAIN_HIT_TYPE_CYLINDER = 2,
  TERRAIN_HIT_TYPE_VERTEX = 3,
  TERRAIN_HIT_TYPE_SPHERE = 4,
  TERRAIN_HIT_TYPE_SECOND_NORMAL = 16,
  TERRAIN_HIT_TYPE_CLASS_MASK = 15,
  TERRAIN_HIT_EDGE_0_1 = 1,
  TERRAIN_HIT_EDGE_2_0 = 3,
  TERRAIN_HIT_EDGE_1_2 = 2,
  TERRAIN_HIT_EDGE_1_3 = 4,
  TERRAIN_HIT_EDGE_3_2 = 5,
  TERRAIN_TRACK_FLAG_CONNECTED = 1,
  TERRAIN_TRACK_CONTACT_ACTIVE = 4,
  TERRAIN_QUERY_FLAG_PREVIOUS_NORMAL = 1,
  TERRAIN_SURFACE_CLASS_MASK = 0x7c,
  TERRAIN_SURFACE_CLASS_WALL_OVERRIDE = 4,
  TERRAIN_IMPACT_RESULT_WALL = 1,
  TERRAIN_IMPACT_RESULT_GROUND = 2,
  TERRAIN_IMPACT_RESULT_STATIC_WALL = 16
};

typedef struct TERRAIN_SPHERE {
  NUVEC position;
  f32 radius;
} TERRAIN_SPHERE;

typedef struct TerrainQuery_s {
  u8 flags;
  u8 pad_0x001[3];
  NUVEC start_position;           // 0x04
  NUVEC start_movement;           // 0x10
  NUVEC position;                 // 0x1c
  NUVEC movement;                 // 0x28
  u8 scan_result;                 // 0x34
  u8 shape_adjusted;              // 0x35
  i16 object_index;               // 0x36
  f32 radius;                     // 0x38
  f32 horizontal_movement_length; // 0x3c
  u8 *hit_flags;                  // 0x40
  f32 movement_pitch;             // 0x44
  f32 movement_yaw;               // 0x48
  f32 movement_length;            // 0x4c
  f32 collision_radius;           // 0x50
  f32 collision_radius_sq;        // 0x54
  f32 inverse_collision_radius;   // 0x58
  f32 object_scale;               // 0x5c
  f32 object_scale_sq;            // 0x60
  f32 inverse_object_scale;       // 0x64
  f32 inverse_object_scale_sq;    // 0x68
  i16 terrain_group_index;        // 0x6c
  u8 pad_0x06e[2];
  NUVEC local_start;              // 0x70
  NUVEC local_end;                // 0x7c
  u8 hit_type;                    // 0x88
  u8 hit_edge;                    // 0x89
  i16 scan_group_index;           // 0x8a
  void *scan_list;                // 0x8c
  TERRAIN_SHAPE *surface;         // 0x90
  TERRAIN_SHAPE *working_surface; // 0x94
  f32 hit_time;                   // 0x98
  f32 unclamped_hit_time;         // 0x9c
  f32 separation_epsilon;         // 0xa0
  f32 compare_epsilon;            // 0xa4
  NUVEC movement_normal;          // 0xa8
  NUVEC impact_normal;            // 0xb4
  NUVEC platform_position;        // 0xc0
  NUVEC platform_normal;          // 0xcc
  NUVEC previous_movement_normal; // 0xd8
  u32 pad_0x0e4[0x18 / 4];
  NUVEC transformed_vertices[4]; // 0xfc
  u32 pad_0x12c[0x1c / 4];
  u8 scan_list_storage[0x800]; // 0x148
} TerrainQuery_s;

typedef struct TERRAIN_GROUP {
  NUVEC origin;       // 0x00
  void *data;         // 0x0c
  NUVEC bounds_min;   // 0x10
  NUVEC bounds_max;   // 0x1c
  u32 platform_flags; // 0x28
  i32 chunk_type;     // 0x2c
  i16 scene_index;    // 0x30
  i16 field_0x32;
  f32 radius; // 0x34
} TERRAIN_GROUP;

typedef struct numtx_s {
  f32 m00, m01, m02, m03;
  f32 m10, m11, m12, m13;
  f32 m20, m21, m22, m23;
  f32 m30, m31, m32, m33;
} NUMTX;

typedef struct TERRAIN_PLATFORM {
  NUMTX previous_matrix;
  NUMTX *scene_object; // 0x40
  i32 field_0x44;
  i16 terrain_group_index; // 0x48
  i16 scene_object_index;  // 0x4a
  u32 rotating : 1;        // 0x4c
  u32 hit : 1;
  u32 display_list_backed : 1;
  i16 bounce_frames; // 0x50
  u8 pad_0x52[2];
  f32 bounce_impulse;  // 0x54
  f32 bounce_offset;   // 0x58
  f32 bounce_velocity; // 0x5c
  f32 bounce_spring;   // 0x60
  f32 bounce_damping;  // 0x64
  u32 *instance_flags; // 0x68
} TERRAIN_PLATFORM;

typedef struct TERRAIN_TRACK_SLOT {
  void *id;
  i16 platform_index; // 0x04
  u16 flags;
  i16 platform_contact_state;
  i16 wall_contact_state;
  NUVEC impact_normal; // 0x0c
} TERRAIN_TRACK_SLOT;

typedef struct TERRAIN_AXIS_FREEDOM_SHAPE {
  NUVEC offset;
  f32 angle; // 0x0c
  f32 radius;
} TERRAIN_AXIS_FREEDOM_SHAPE;

typedef struct PLATSKININFO {
  void *matrix;
  void *skin_data;
  void *matrix_data; // 0x08
  f32 scale;
  void *terrain_data; // 0x10
  i16 terrain_group;
  i16 cache_slot;
  i16 flags;
  i16 mirrored;
} PLATSKININFO;

typedef struct SKINMEMINFO {
  i32 last_use;   // TerrainUpadteCnt when the slot was last used
  i16 skin_index; // PlatSkinInfo index in the slot, or -1
  i16 pad;
} SKINMEMINFO;

typedef struct nuvec4_s {
  f32 x;
  f32 y;
  f32 z;
  f32 w;
} NUVEC4;

typedef struct TERRAIN_SKIN_BLEND {
  NUMTX end_matrix;            // 0x00
  NUVEC row_amplitude;         // 0x40
  u8 pad_0x4c[4];              // 0x4c
  NUVEC translation_amplitude; // 0x50
} TERRAIN_SKIN_BLEND;

extern f32 NuTrigTable[32768];

typedef struct TERRAIN_CELL {
  i16 first_group;
  i16 group_count;
  f32 min_x;
  f32 min_z;
  f32 max_x;
  f32 max_z;
} TERRAIN_CELL;

typedef struct TERRAIN_INDEX_LEVEL {
  i16 entry_count;
  u8 pad_0x002[2];
  f32 center_x;
  f32 center_z;
  u8 scan_list[0x800];
} TERRAIN_INDEX_LEVEL;

typedef struct TERRSET {
  TERRAIN_GROUP *groups; // 0x00
  u32 pad04[(0x68 - 4) / 4];
  TERRAIN_PLATFORM *platforms;    // 0x68
  i16 active_platform_groups[96]; // 0x6c
  i32 active_platform_count;      // 0x12c
  f32 platform_query_min_x;       // 0x130
  u32 pad134;
  f32 platform_query_min_z; // 0x138
  f32 platform_query_max_x; // 0x13c
  u32 pad140;
  f32 platform_query_max_z; // 0x144
  void *spatial_nodes;      // 0x148
  i16 group_count;          // 0x14c
  u16 file_version;
  i32 group_index_count;                // 0x150
  i32 removed_platform_count;           // 0x154
  i16 removed_platforms[32];            // 0x158
  TERRAIN_TRACK_SLOT track_slots[64];   // 0x198
  TERRAIN_CELL cells[257];              // 0x798
  i32 minimum_height;                   // 0x1bac
  i32 used_cell_count;                  // 0x1bb0
  i16 *group_indices;                   // 0x1bb4
  TERRAIN_INDEX_LEVEL index_levels[17]; // 0x1bb8
  i32 max_group_indices;                // 0xa484
  i32 max_groups;                       // 0xa488
  i32 max_platforms;                    // 0xa48c
} TERRSET;

typedef struct PLATCALLBACK {
  void (*function)(void *);
  void *argument;
} PLATCALLBACK;

typedef struct TERRAIN_SPATIAL_NODE {
  u16 point_count;   // 0x0
  u16 material_mask; // 0x2
  NUVEC points[1];   // 0x4
} TERRAIN_SPATIAL_NODE;

typedef struct TERRPICKUPSET {
  TERRAIN_GROUP *groups; // 0x00
  void *shape_data;
  i32 group_count;
  i16 group_for_type[128];             // 0x0c
  TERRAIN_PLATFORM platforms[32];      // 0x10c
  TERRAIN_SPATIAL_NODE *spatial_nodes; // 0xe8c
  u8 pad_0xe90[0xa490 - 0xe90];
} TERRPICKUPSET;

// One 0x34-byte descriptor per chunk of a .ter file; chunk_count is only
// meaningful in the first.
typedef struct TERRAIN_FILE_CHUNK {
  i16 chunk_count;
  u16 version;
  u32 data_word_count; // 0x04
  NUVEC origin;        // 0x08
  i16 chunk_type;      // 0x14
  u16 field_0x16;
  u32 pad_0x18[0x14 / 4];
  u32 field_0x2c; // 0x2c
  u16 field_0x30;
  i16 field_0x32;
} TERRAIN_FILE_CHUNK;

typedef struct TERRAIN_SHAPE_BATCH {
  i16 marker;
  i16 shape_count;
  f32 min_x;
  f32 max_x;
  f32 min_z;
  f32 max_z;
} TERRAIN_SHAPE_BATCH;

typedef struct TERRAIN_WALL_POINT {
  NUVEC position;
  u8 material[4]; // 0x0c
} TERRAIN_WALL_POINT;

typedef struct TERRAIN_HANDLE_WALL_PAIR {
  TERRAIN_WALL_POINT *first;
  TERRAIN_WALL_POINT *second;
} TERRAIN_HANDLE_WALL_PAIR;

i32 NuAtan2DA(f32 dx, f32 dy);
f32 NuFsqrt(f32 f);
i32 NewRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags);
f32 NewShadowEx(NUVEC *position, f32 a, f32 height_above, f32 height_below,
                i32 terrain_mask);
void NewScanRot(NUVEC *position, i32 terrain_mask);
void ScanTerrainHandel(i32 terrain_mask, i16 *handle);
i32 HitPoly(f32 primary_start, f32 primary_end, f32 secondary_start,
            f32 secondary_end, TERRAIN_SHAPE *surface);
void SkinPlatform(TERRAIN_GROUP *group, u8 *stream, PLATSKININFO *info);
void TerrainSkinPrepareGroup(i32 group_index, u8 *output, PLATSKININFO *info);
f32 NewCast(NUVEC *position, f32 height_above, f32 roof_range);

// GLOBAL: LEGOBATMAN 0x009f78f4
TERRSET *CurTerr;
// GLOBAL: LEGOBATMAN 0x009e9564
static TerrainQuery_s *TerI;
// GLOBAL: LEGOBATMAN 0x009e89c4
i32 terrhitflags;
// GLOBAL: LEGOBATMAN 0x009eaea8
static TERRPICKUPSET *PickupTerr;
// GLOBAL: LEGOBATMAN 0x00a0f9c8
static TERRAIN_SHAPE *TerrPoly;
// GLOBAL: LEGOBATMAN 0x009e894f
static u8 TerrWallInfo;
// GLOBAL: LEGOBATMAN 0x009eaee8
static u8 TerrWallTab[4];
// GLOBAL: LEGOBATMAN 0x009f7888
static TERRAIN_SHAPE *ShadPoly;
// GLOBAL: LEGOBATMAN 0x009f79b8
static TERRAIN_SHAPE *EShadPoly;
// GLOBAL: LEGOBATMAN 0x009e9534
static TERRAIN_SHAPE *ShadRoofPoly;
// GLOBAL: LEGOBATMAN 0x009e8190
static TERRAIN_SHAPE *EShadRoofPoly;
// GLOBAL: LEGOBATMAN 0x009f5efc
static i16 NuTerrPlatsOff;
// GLOBAL: LEGOBATMAN 0x00a28b08
static i16 castnum;
// GLOBAL: LEGOBATMAN 0x009f7a54
static i32 TerrPolyObj;
// GLOBAL: LEGOBATMAN 0x009f78f0
static i32 curSphereter;
// GLOBAL: LEGOBATMAN 0x009e9368
static TERRAIN_SPHERE SphereData[16];
// GLOBAL: LEGOBATMAN 0x00a0f7e8
static TERRAIN_SHAPE TerrPolyInfo;
// GLOBAL: LEGOBATMAN 0x009e8978
static void *crashdata;
// GLOBAL: LEGOBATMAN 0x00a28ab0
static i32 PlatImpactId;
// GLOBAL: LEGOBATMAN 0x009f78f8
static TERRAIN_SHAPE PlatImpactTer;
// GLOBAL: LEGOBATMAN 0x00a28ad8
static NUVEC PlatImpactNorm;
// GLOBAL: LEGOBATMAN 0x009e9538
static i32 PlatCrush;
// GLOBAL: LEGOBATMAN 0x00a0f8ec
static void *TempScanStack;
// GLOBAL: LEGOBATMAN 0x00a0fa44
static void *TempStackPtr;
// GLOBAL: LEGOBATMAN 0x0095df70
static i32 TerrPlatDis = -1;
// GLOBAL: LEGOBATMAN 0x009eaec4
static i32 g_unk_009eaec4[8]; // edpp page in use
// GLOBAL: LEGOBATMAN 0x00a0f84c
static void *g_unk_00a0f84c[8]; // edpp page argument
// GLOBAL: LEGOBATMAN 0x0095df4c
i32 g_unk_0095df4c;
// GLOBAL: LEGOBATMAN 0x00a29578
static void *TerImpactData;
// GLOBAL: LEGOBATMAN 0x00a0fa40
static i32 *TerImpactDataCount;
// GLOBAL: LEGOBATMAN 0x00a0fa3c
static i32 TerImpactDataMax;
// GLOBAL: LEGOBATMAN 0x0095df74
static f32 TerConTol = 0.1f;
// GLOBAL: LEGOBATMAN 0x00a0f870
static f32 TerrWallDeflectYScale;
// GLOBAL: LEGOBATMAN 0x00a0f8c0
static i32 TerrShapeAdjCnt;
// GLOBAL: LEGOBATMAN 0x009e9568
static i32 PlatSkinMax;
// GLOBAL: LEGOBATMAN 0x00a0f8c4
static PLATSKININFO *PlatSkinInfo;
// GLOBAL: LEGOBATMAN 0x009eaef4
static u8 *PlatSkinMem;
// GLOBAL: LEGOBATMAN 0x00a0f7cc
static u8 *PlatSkinMemEnd;
// GLOBAL: LEGOBATMAN 0x009f789c
static i32 PlatSkinMaxSize;
// GLOBAL: LEGOBATMAN 0x00a0f86c
static i32 PlatSkinCnt;
// GLOBAL: LEGOBATMAN 0x0095df6c
static i32 PlatSkinResetTotal = -1;
// GLOBAL: LEGOBATMAN 0x009eaef0
static i32 PlatSkinMaxStore;
// GLOBAL: LEGOBATMAN 0x00a28b24
static SKINMEMINFO *SkinMemInfo;
// GLOBAL: LEGOBATMAN 0x009f7898
static i32 TerrainUpadteCnt;
// GLOBAL: LEGOBATMAN 0x009eaee4
static TERRAIN_SHAPE *ScaleTerrain;
// GLOBAL: LEGOBATMAN 0x00a29570
static void *ScaleTerrainT1;
// GLOBAL: LEGOBATMAN 0x00a29574
static void *ScaleTerrainT2;
// GLOBAL: LEGOBATMAN 0x009f5ef8
static TERRAIN_WALL_POINT *WallSplList;
// GLOBAL: LEGOBATMAN 0x009eaea0
static i32 WallSplCount;
// GLOBAL: LEGOBATMAN 0x00a2956c
i32 WallSplinesOnly;
// GLOBAL: LEGOBATMAN 0x00a29568
i32 IgnoreWallSplines;
// GLOBAL: LEGOBATMAN 0x00a28b0c
static i32 terraincnt;
// GLOBAL: LEGOBATMAN 0x009e8980
static i32 platinrange;
// GLOBAL: LEGOBATMAN 0x0095df78
f32 TerrPlatScanDist = 10.0f;
// GLOBAL: LEGOBATMAN 0x00a0f9bc
static i32 PlatCodeCallback;
// GLOBAL: LEGOBATMAN 0x009e89c8
static PLATCALLBACK PlatCallback[8];
// GLOBAL: LEGOBATMAN 0x00a0fa48
static TERRAIN_SHAPE **TerrOverRideScan;
// GLOBAL: LEGOBATMAN 0x009f7a44
NUVEC ShadNorm;
// GLOBAL: LEGOBATMAN 0x00a28b18
NUVEC EShadNorm;
// GLOBAL: LEGOBATMAN 0x009e81c4
f32 EShadY;
// GLOBAL: LEGOBATMAN 0x009e9560
f32 ShadRoofY;
// GLOBAL: LEGOBATMAN 0x009eaebc
f32 EShadRoofY;
// GLOBAL: LEGOBATMAN 0x009f788c
static i16 ecastnum;
// GLOBAL: LEGOBATMAN 0x00a0f9cc
static u16 shadhit;
// GLOBAL: LEGOBATMAN 0x009f7a98
static u16 eshadhit;
// GLOBAL: LEGOBATMAN 0x00a0f874
static f32 wallover;
// GLOBAL: LEGOBATMAN 0x009f7800
static i32 plathitid;
// GLOBAL: LEGOBATMAN 0x00a0fa4c
static i32 curPickInst;
// GLOBAL: LEGOBATMAN 0x00a0f8c8
static TERRAIN_TRACK_SLOT *CurTrackInfo;
// GLOBAL: LEGOBATMAN 0x009e953c
static TERRAIN_AXIS_FREEDOM_SHAPE *TerrShape;
// GLOBAL: LEGOBATMAN 0x0095df9c
static char *errstr[] = {"ERR_UNKNOWN",   "ERR_NOTERR", "ERR_MAXTERLIST",
                         "ERR_MAXTERR",   "ERR_INOUT",  "ERR_PLATSKINMAX",
                         "ERR_NOINSTANCE"};

// FUNCTION: LEGOBATMAN 0x00562c90
i32 edppGetNewPage(void *arg) {
  i32 i;
  i32 page = -1;
  for (i = 2; i < 8; i++) {
    if (g_unk_009eaec4[i] == 0) {
      page = i;
      break;
    }
  }
  if (page != -1) {
    g_unk_009eaec4[page] = 1;
    g_unk_00a0f84c[page] = arg;
    g_unk_0095df4c = page;
  }
  return page;
}

// FUNCTION: LEGOBATMAN 0x00562ce0
void TerrainSetImpactData(void *impact_data, i32 *impact_count,
                          i32 maximum_impacts) {
  TerImpactData = impact_data;
  TerImpactDataCount = impact_count;
  *impact_count = 0;
  TerImpactDataMax = maximum_impacts;
}

// FUNCTION: LEGOBATMAN 0x00562d10
void TerrainSetPlatConnectTol(f32 tolerance) { TerConTol = tolerance; }

// FUNCTION: LEGOBATMAN 0x00562d20
void TerrainSetWallDeflectYScale(f32 scale) { TerrWallDeflectYScale = scale; }

void Unk_00557d10();
// GLOBAL: LEGOBATMAN 0x009e8978
void *TerrainCrashData;

// STUB: LEGOBATMAN 0x00562d30
i32 ReadTerrain(unsigned char *base_path, i32 first_group, i16 **buffer,
                TERRSET *terrain) {
  TERRAIN_FILE_CHUNK *chunks;
  TERRAIN_FILE_CHUNK *chunk;
  i32 size;
  i32 i;
  i32 group_count;
  i32 first;
  i32 j;
  TERRAIN_SPATIAL_NODE *node;
  NUVEC *block;
  f32 min_x;
  f32 max_x;
  f32 min_z;
  f32 max_z;
  char path[100];

  TerrainCrashData = NULL;
  Unk_00557d10(buffer);
  strcpy(path, (char *)base_path);
  strcat(path, ".ter");
  size = NuFileLoadBuffer(path, *buffer, 0x7fffffff);
  Unk_00557d10(path, size);
  if (size == 0) {
    return -1;
  }

  chunks = (TERRAIN_FILE_CHUNK *)((u8 *)*buffer + 2 * *(u32 *)*buffer);
  *buffer += 2;
  group_count = 0;
  for (i = 0, chunk = chunks; i < chunks->chunk_count; i++, chunk++) {
    if (chunk->field_0x16 == 0x1ca) {
      Unk_00557d10(path);
    }
  }
  terrain->file_version = chunks->version;
  terrain->spatial_nodes = NULL;
  for (i = 0, chunk = chunks; i < chunks->chunk_count; i++, chunk++) {
    switch (chunk->chunk_type) {
    case 0:
    case 1:
      terrain->groups[first_group].field_0x32 = chunk->field_0x32;
      terrain->groups[first_group].chunk_type = chunk->chunk_type;
      terrain->groups[first_group].scene_index = chunk->field_0x16;
      group_count++;
      terrain->groups[first_group].origin.x = chunk->origin.x;
      terrain->groups[first_group].origin.y = chunk->origin.y;
      terrain->groups[first_group].origin.z = chunk->origin.z;
      terrain->groups[first_group].data = *buffer;
      terrain->groups[first_group].platform_flags = chunk->field_0x2c;
      first_group++;
      break;
    case 2:
      if (*(u32 *)*buffer == 0x12345678) {
        *(void **)*buffer = terrain->spatial_nodes;
        terrain->spatial_nodes = (u8 *)*buffer + 4;
        ((TERRAIN_SPATIAL_NODE *)terrain->spatial_nodes)->point_count--;
      }
      break;
    case 3:
      TerrainCrashData = *buffer;
      break;
    }
    *buffer += chunk->data_word_count;
  }

  for (node = terrain->spatial_nodes; node != NULL;
       node = ((TERRAIN_SPATIAL_NODE **)node)[-1]) {
    for (first = 0; first < node->point_count; first += 16) {
      block = &node->points[first];
      if (block[0].y == 2147483648.0f) {
        continue;
      }
      if (first + 15 < node->point_count) {
        min_x = max_x = block[0].x;
        min_z = max_z = block[0].z;
        for (j = first + 1; j <= first + 16; ++j) {
          if (min_x > node->points[j].x) {
            min_x = node->points[j].x;
          }
          if (node->points[j].x > max_x) {
            max_x = node->points[j].x;
          }
          if (min_z > node->points[j].z) {
            min_z = node->points[j].z;
          }
          if (node->points[j].z > max_z) {
            max_z = node->points[j].z;
          }
        }
        block[0].y = min_x;
        block[1].y = max_x;
        block[2].y = min_z;
        block[3].y = max_z;
      } else {
        block[0].y = 2147483648.0f;
      }
    }
  }
  return group_count;
}

// FUNCTION: LEGOBATMAN 0x00563210
void TerrFlush(void) { TerrShapeAdjCnt = 0; }

// FUNCTION: LEGOBATMAN 0x00563220
void TerrTempMemory(u8 **buffer) {
  if (ScaleTerrainT1 == NULL)
    ScaleTerrainT1 = *buffer;
  *buffer += 0xc800;
  if (ScaleTerrainT2 == NULL)
    ScaleTerrainT2 = *buffer;
  *buffer += 0xc800;
  if (TempScanStack == NULL)
    TempScanStack = *buffer;
  *buffer += 0x2000;
  if (WallSplList == NULL)
    WallSplList = *buffer;
  *buffer += 0x600;
}

#define IS_SNAN(x) (*(u32 *)&(x) == 0xffc00000)

// FUNCTION: LEGOBATMAN 0x00563290
void NuVecCheckForSNANs(NUVEC *v) {
  if (IS_SNAN(v->x) || IS_SNAN(v->y) || IS_SNAN(v->z)) {
    v->x = 0.0f;
    v->y = 1.0f;
    v->z = 0.0f;
  }
}

#undef IS_SNAN

void *NuScratchAlloc32(i32 size);
void NuScratchRelease(void);
i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);

// FUNCTION: LEGOBATMAN 0x00564070
i32 ReadTerrainPickup(char *base_path, i16 **buffer, TERRPICKUPSET *terrain) {
  char path[100];
  TERRAIN_FILE_CHUNK *chunks;
  TERRAIN_FILE_CHUNK *chunk;
  i32 i;
  i32 group_count;
  strcpy(path, base_path);
  strcat(path, ".ter");
  NuFileLoadBuffer(path, *buffer, 0x7fffffff);
  chunks = (TERRAIN_FILE_CHUNK *)((u8 *)*buffer + *(u32 *)*buffer * 2);
  *buffer += 2;
  crashdata = NULL;
  group_count = 0;
  for (i = 0, chunk = chunks; i < chunks->chunk_count; i++, chunk++) {
    switch (chunk->chunk_type) {
    case 0:
    case 1:
      terrain->groups[group_count].field_0x32 = chunk->field_0x32;
      if (terrain->groups[group_count].field_0x32 >= 0 &&
          terrain->groups[group_count].field_0x32 < 128)
        terrain->group_for_type[terrain->groups[group_count].field_0x32] =
            group_count;
      terrain->groups[group_count].chunk_type = chunk->chunk_type;
      terrain->groups[group_count].scene_index = chunk->field_0x16;
      terrain->groups[group_count].origin.x = chunk->origin.x;
      terrain->groups[group_count].origin.y = chunk->origin.y;
      terrain->groups[group_count].origin.z = chunk->origin.z;
      terrain->groups[group_count].data = *buffer;
      terrain->groups[group_count].platform_flags = chunk->field_0x2c;
      group_count++;
      break;
    case 2:
      if (*(u32 *)*buffer == 0x12345678) {
        *(TERRAIN_SPATIAL_NODE **)*buffer = terrain->spatial_nodes;
        terrain->spatial_nodes = (TERRAIN_SPATIAL_NODE *)((u8 *)*buffer + 4);
        terrain->spatial_nodes->point_count--;
      }
      break;
    case 3:
      crashdata = *buffer;
      break;
    }
    *buffer += chunk->data_word_count;
  }
  return group_count;
}

// FUNCTION: LEGOBATMAN 0x00564210
// one scheduling swap left: orig computes the final loop's `add ecx, 0x30`
// before `lea edx, [ebp+0x14c]`, ours the other way round.
void terrainpickupinit(char *path, void **buffer) {
  TERRPICKUPSET *terrain;
  TERRAIN_GROUP *group;
  TERRAIN_SHAPE_BATCH *batch;
  TERRAIN_SHAPE *shape;
  NUVEC minimum;
  NUVEC maximum;
  f32 radius_squared;
  f32 length_squared;
  i32 i;
  i32 j;
  terrain = *buffer;
  *buffer = (u8 *)*buffer + sizeof(TERRPICKUPSET);
  terrain->groups = *buffer;
  *buffer = (u8 *)*buffer + 32 * sizeof(TERRAIN_GROUP);
  terrain->shape_data = *buffer;
  *buffer = (u8 *)*buffer + 0x1c00;
  memset(terrain->groups, 0, 32 * sizeof(TERRAIN_GROUP));
  for (i = 0, group = terrain->groups; i < 32; i++, group++)
    group->chunk_type = -1;
  for (i = 0; i < 32; i++) {
    terrain->platforms[i].scene_object = NULL;
    terrain->platforms[i].bounce_impulse = 0.0f;
    terrain->platforms[i].bounce_offset = 0.0f;
    terrain->platforms[i].bounce_velocity = 0.0f;
    terrain->platforms[i].bounce_damping = 0.0f;
    terrain->platforms[i].bounce_spring = 0.0f;
  }
  for (i = 0; i < 128; i++)
    terrain->group_for_type[i] = -1;
  curPickInst = 0;
  terraincnt = 0;
  curSphereter = 0;
  platinrange = 0;
  ShadPoly = NULL;
  TerrPoly = NULL;
  TerrWallInfo = 0;
  PlatImpactId = -1;
  terrain->group_count = ReadTerrainPickup(path, (i16 **)buffer, terrain);
  for (i = 0, group = terrain->groups; i < 32; i++, group++) {
    if (group->chunk_type == 0 || group->chunk_type == 1) {
      radius_squared = 0.0f;
      minimum.x = 200000000.0f;
      minimum.y = 200000000.0f;
      minimum.z = 200000000.0f;
      maximum.x = -200000000.0f;
      maximum.y = -200000000.0f;
      maximum.z = -200000000.0f;
      batch = group->data;
      while (batch->marker >= 0) {
        shape = (TERRAIN_SHAPE *)(batch + 1);
        for (j = batch->shape_count; j > 0; j--, shape++) {
          if (shape->material[0] == 0xff) {
            shape->material[0] = shape->material[1];
            shape->material[1] = 0;
            shape->flags |= 0x80;
          }
          if (shape->min_x < minimum.x)
            minimum.x = shape->min_x;
          if (shape->min_y < minimum.y)
            minimum.y = shape->min_y;
          if (shape->min_z < minimum.z)
            minimum.z = shape->min_z;
          if (shape->max_x > maximum.x)
            maximum.x = shape->max_x;
          if (shape->max_y > maximum.y)
            maximum.y = shape->max_y;
          if (shape->max_z > maximum.z)
            maximum.z = shape->max_z;
          length_squared = shape->vectors[0].x * shape->vectors[0].x +
                           shape->vectors[0].y * shape->vectors[0].y +
                           shape->vectors[0].z * shape->vectors[0].z;
          if (radius_squared < length_squared)
            radius_squared = length_squared;
          length_squared = shape->vectors[1].x * shape->vectors[1].x +
                           shape->vectors[1].y * shape->vectors[1].y +
                           shape->vectors[1].z * shape->vectors[1].z;
          if (radius_squared < length_squared)
            radius_squared = length_squared;
          length_squared = shape->vectors[2].x * shape->vectors[2].x +
                           shape->vectors[2].y * shape->vectors[2].y +
                           shape->vectors[2].z * shape->vectors[2].z;
          if (radius_squared < length_squared)
            radius_squared = length_squared;
          length_squared = shape->vectors[3].x * shape->vectors[3].x +
                           shape->vectors[3].y * shape->vectors[3].y +
                           shape->vectors[3].z * shape->vectors[3].z;
          if (radius_squared < length_squared)
            radius_squared = length_squared;
        }
        batch = (TERRAIN_SHAPE_BATCH *)shape;
      }
      group->radius = NuFsqrt(radius_squared);
      group->chunk_type = 0;
      terraincnt++;
      group->bounds_min.x = minimum.x;
      group->bounds_min.y = minimum.y;
      group->bounds_min.z = minimum.z;
      group->bounds_max.x = maximum.x;
      group->bounds_max.y = maximum.y;
      group->bounds_max.z = maximum.z;
    }
  }
  group = terrain->groups;
  for (i = 0; i < 32; i++) {
    group->scene_index = i;
    group++;
    terrain->platforms[i].scene_object = NULL;
  }
  PickupTerr = terrain;
}

// FUNCTION: LEGOBATMAN 0x00564570
void noterraininit(void) {
  terraincnt = 0;
  curSphereter = 0;
  platinrange = 0;
  ShadPoly = NULL;
  TerI = NuScratchAlloc32(sizeof(TerrainQuery_s));
  NuScratchRelease();
  CurTerr = NULL;
  TerrFlush();
}

// FUNCTION: LEGOBATMAN 0x005645b0
void TerrainSetCur(void *terrain) { CurTerr = terrain; }

// FUNCTION: LEGOBATMAN 0x005645c0
TERRSET *TerrainGetCur(void) { return CurTerr; }

// FUNCTION: LEGOBATMAN 0x005645d0
void PlatformUpdateCallback(void (*function)(void *), void *argument) {
  if (PlatCodeCallback < 8) {
    PlatCallback[PlatCodeCallback].function = function;
    PlatCallback[PlatCodeCallback].argument = argument;
    PlatCodeCallback++;
  }
}

// FUNCTION: LEGOBATMAN 0x00564600
void PlatformRemoveCallback(void (*function)(void *)) {
  i32 i;
  for (i = 0; i < PlatCodeCallback; i++) {
    if (PlatCallback[i].function == function) {
      PlatCallback[i].function = PlatCallback[PlatCodeCallback - 1].function;
      PlatCodeCallback--;
      PlatCallback[i].argument = PlatCallback[PlatCodeCallback].argument;
      i--;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00564650
void TerrSetPlatScanDist(f32 dist) { TerrPlatScanDist = dist; }

// GLOBAL: LEGOBATMAN 0x009e8950
i32 cntrots;
// GLOBAL: LEGOBATMAN 0x029f3d20
NUMTX CameraMtx;

// STUB: LEGOBATMAN 0x00564660
void TerrainPlatformNewUpdate(void) {
  f32 min_x;
  i16 *group_index;
  i32 i;
  f32 max_z;
  f64 back_z;
  f64 product_x;
  f64 product_z;
  f32 max_x;
  f64 back_x;
  f32 negative_distance;
  f32 min_z;
  f32 x;
  if (CurTerr != NULL) {
    for (i = 0; i < 64; ++i) {
      if (CurTerr->track_slots[i].id != NULL) {
        if (CurTerr->track_slots[i].platform_contact_state > 0) {
          --CurTerr->track_slots[i].platform_contact_state;
        }
        if (CurTerr->track_slots[i].wall_contact_state > 0) {
          --CurTerr->track_slots[i].wall_contact_state;
        }
      }
    }
    for (i = 0; i < 16; ++i) {
      if (CurTerr->index_levels[i].entry_count > 0) {
        --CurTerr->index_levels[i].entry_count;
      }
    }
  }
  for (i = 0; i < PlatCodeCallback; ++i) {
    PlatCallback[i].function(PlatCallback[i].argument);
  }
  PlatCodeCallback = 0;
  cntrots = 0;
  if (CurTerr == NULL) {
    return;
  }
  negative_distance = -TerrPlatScanDist;
  back_x = CameraMtx.m20 * TerrPlatScanDist * 0.25;
  min_x = max_x = CameraMtx.m00 * negative_distance * 0.25 - back_x;
  back_z = CameraMtx.m22 * TerrPlatScanDist * 0.25;
  min_z = max_z = CameraMtx.m02 * negative_distance * 0.25 - back_z;
  product_x = CameraMtx.m00 * TerrPlatScanDist;
  x = CameraMtx.m20 * TerrPlatScanDist - product_x * (f64)0.35f;
  if (x < min_x) {
    min_x = x;
  }
  if (x > max_x) {
    max_x = x;
  }
  product_z = CameraMtx.m02 * TerrPlatScanDist;
  x = CameraMtx.m22 * TerrPlatScanDist - product_z * (f64)0.35f;
  if (x < min_z) {
    min_z = x;
  }
  if (x > max_z) {
    max_z = x;
  }
  x = CameraMtx.m20 * TerrPlatScanDist + product_x * (f64)0.35f;
  if (x < min_x) {
    min_x = x;
  }
  if (x > max_x) {
    max_x = x;
  }
  x = CameraMtx.m22 * TerrPlatScanDist + product_z * (f64)0.35f;
  if (x < min_z) {
    min_z = x;
  }
  if (x > max_z) {
    max_z = x;
  }
  x = product_x * 0.25 - back_x;
  if (x < min_x) {
    min_x = x;
  }
  if (x > max_x) {
    max_x = x;
  }
  x = product_z * 0.25 - back_z;
  if (x < min_z) {
    min_z = x;
  }
  if (x > max_z) {
    max_z = x;
  }
  min_x += CameraMtx.m30 - 1.0f;
  max_x += CameraMtx.m30 + 1.0f;
  min_z += CameraMtx.m32 - 1.0f;
  max_z += CameraMtx.m32 + 1.0f;
  CurTerr->platform_query_min_x = min_x;
  CurTerr->platform_query_max_x = max_x;
  CurTerr->platform_query_min_z = min_z;
  CurTerr->platform_query_max_z = max_z;
  CurTerr->active_platform_count = 0;
  group_index = &CurTerr->group_indices[CurTerr->cells[256].first_group];
  for (i = 0; i < CurTerr->cells[256].group_count; ++i, ++group_index) {
    TERRAIN_GROUP *group = &CurTerr->groups[*group_index];
    i32 index = group->scene_index;
    TERRAIN_PLATFORM *platform = &CurTerr->platforms[index];
    if (platform->instance_flags != NULL) {
      if (platform->display_list_backed) {
        if ((*platform->instance_flags & 2) == 0) {
          continue;
        }
      } else if ((*platform->instance_flags & 1) == 0) {
        continue;
      }
    }
    if (group->chunk_type == 0) {
      continue;
    }
    if (platform->scene_object != NULL) {
      if (platform->bounce_frames != 0) {
        if (platform->bounce_frames > 124) {
          CurTerr->platforms[index].bounce_velocity =
              (CurTerr->platforms[index].bounce_impulse -
               CurTerr->platforms[index].bounce_damping *
                   CurTerr->platforms[index].bounce_velocity) +
              CurTerr->platforms[index].bounce_velocity;
        } else {
          CurTerr->platforms[index].bounce_velocity =
              CurTerr->platforms[index].bounce_velocity -
              CurTerr->platforms[index].bounce_damping *
                  CurTerr->platforms[index].bounce_velocity;
        }
        CurTerr->platforms[index].bounce_velocity =
            (-CurTerr->platforms[index].bounce_offset *
                 NuFabs(CurTerr->platforms[index].bounce_offset) *
                 CurTerr->platforms[index].bounce_spring * 0.5 -
             CurTerr->platforms[index].bounce_offset *
                 CurTerr->platforms[index].bounce_spring) +
            CurTerr->platforms[index].bounce_velocity;
        CurTerr->platforms[index].bounce_offset +=
            CurTerr->platforms[index].bounce_velocity;
        --CurTerr->platforms[index].bounce_frames;
        CurTerr->platforms[index].scene_object->m31 +=
            CurTerr->platforms[index].bounce_offset;
      }
      group->origin.x = CurTerr->platforms[index].scene_object->m30;
      group->origin.y = CurTerr->platforms[index].scene_object->m31;
      group->origin.x = CurTerr->platforms[index].scene_object->m32;
    }
    if (CurTerr->platforms[index].hit) {
      CurTerr->platforms[index].bounce_frames = 128;
    }
    CurTerr->platforms[index].hit = 0;
    CurTerr->platforms[index].field_0x44 = 0;
    if (CurTerr->platforms[index].rotating) {
      if (group->origin.x - group->radius > max_x ||
          group->radius + group->origin.x < min_x ||
          group->origin.z - group->radius > max_z) {
        continue;
      }
      if (group->origin.z + group->radius < min_z) {
        continue;
      }
    } else {
      if (group->bounds_min.x + group->origin.x > max_x ||
          group->bounds_max.x + group->origin.x < min_x ||
          group->bounds_min.z + group->origin.z > max_z ||
          group->bounds_max.z + group->origin.z < min_z) {
        continue;
      }
    }
    if (CurTerr->active_platform_count < 96) {
      CurTerr->active_platform_groups[CurTerr->active_platform_count] =
          *group_index;
      ++CurTerr->active_platform_count;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00564d60
NUVEC TerCrossProduct(NUVEC *a, NUVEC *b) {
  NUVEC result;
  result.x = a->y * b->z - a->z * b->y;
  result.y = a->z * b->x - b->z * a->x;
  result.z = a->x * b->y - b->x * a->y;
  return result;
}

void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1,
                     i32 colour);

// STUB: LEGOBATMAN 0x00564da0
void TerrDraw(TERRAIN_SHAPE *terrain, i16 index) {
  NUVEC *origin;
  i32 i;
  f32 t;
  f64 x;
  f64 y;
  f64 z;
  u8 blue = index & 0x80;
  u8 green = index << 6;

  if (!(terrain->normals[1].y > 65535.0)) {
    for (i = 0; i <= 1; ++i) {
      t = (f32)i;
      NuRndrLine3dDbg(CurTerr->groups[index].origin.x + terrain->vectors[0].x +
                          (terrain->vectors[1].x - terrain->vectors[0].x) * t,
                      CurTerr->groups[index].origin.y + terrain->vectors[0].y +
                          (terrain->vectors[1].y - terrain->vectors[0].y) * t,
                      CurTerr->groups[index].origin.z + terrain->vectors[0].z +
                          (terrain->vectors[1].z - terrain->vectors[0].z) * t,
                      CurTerr->groups[index].origin.x + terrain->vectors[2].x +
                          (terrain->vectors[3].x - terrain->vectors[2].x) * t,
                      CurTerr->groups[index].origin.y + terrain->vectors[2].y +
                          (terrain->vectors[3].y - terrain->vectors[2].y) * t,
                      CurTerr->groups[index].origin.z + terrain->vectors[2].z +
                          (terrain->vectors[3].z - terrain->vectors[2].z) * t,
                      (green << 8) + blue);
    }
    for (i = 0; i <= 1; ++i) {
      t = (f32)i;
      NuRndrLine3dDbg(CurTerr->groups[index].origin.x + terrain->vectors[0].x +
                          (terrain->vectors[2].x - terrain->vectors[0].x) * t,
                      CurTerr->groups[index].origin.y + terrain->vectors[0].y +
                          (terrain->vectors[2].y - terrain->vectors[0].y) * t,
                      CurTerr->groups[index].origin.z + terrain->vectors[0].z +
                          (terrain->vectors[2].z - terrain->vectors[0].z) * t,
                      CurTerr->groups[index].origin.x + terrain->vectors[1].x +
                          (terrain->vectors[3].x - terrain->vectors[1].x) * t,
                      CurTerr->groups[index].origin.y + terrain->vectors[1].y +
                          (terrain->vectors[3].y - terrain->vectors[1].y) * t,
                      CurTerr->groups[index].origin.z + terrain->vectors[1].z +
                          (terrain->vectors[3].z - terrain->vectors[1].z) * t,
                      (green << 8) + blue);
    }
  }
  origin = &CurTerr->groups[index].origin;
  z = (f64)origin->z + terrain->vectors[0].z;
  y = (f64)origin->y + terrain->vectors[0].y;
  x = (f64)origin->x + terrain->vectors[0].x;
  NuRndrLine3dDbg(x, y, z, x + terrain->normals[0].x * (f64)0.4f,
                  y + terrain->normals[0].y * (f64)0.4f,
                  z + terrain->normals[0].z * (f64)0.4f, (green << 8) + blue);
  if (terrain->normals[1].y < 65536.0) {
    origin = &CurTerr->groups[index].origin;
    z = (f64)origin->z + terrain->vectors[3].z;
    y = (f64)origin->y + terrain->vectors[3].y;
    x = (f64)origin->x + terrain->vectors[3].x;
    NuRndrLine3dDbg(x, y, z, x + terrain->normals[1].x * (f64)0.4f,
                    y + terrain->normals[1].y * (f64)0.4f,
                    z + terrain->normals[1].z * (f64)0.4f, (green << 8) + blue);
  }
}

void TerrDrawPlat(TERRAIN_SHAPE *terrain, i16 index);
void SphereDrawEx(NUVEC *centre, f32 radius, f32 vertical_scale, i32 colour);
void NuVec4MtxTransformVU0(NUVEC4 *out, NUVEC4 *in, void *m);

// STUB: LEGOBATMAN 0x00565490
void TerrDrawPlat(TERRAIN_SHAPE *terrain, i16 index) {
  TERRAIN_PLATFORM *platform;
  i32 i;
  NUVEC4 points[5];
  NUVEC4 *normal;
  NUVEC *origin;
  i32 colour;
  f32 t;
  i32 visible;
  i8 blue = (i8)(index & 0xf0);
  i8 green = (i8)(index << 4);

  if (CurTerr->platforms[CurTerr->groups[index].scene_index].instance_flags !=
      NULL) {
    if (CurTerr->platforms[CurTerr->groups[index].scene_index]
            .display_list_backed) {
      visible = *CurTerr->platforms[CurTerr->groups[index].scene_index]
                     .instance_flags &
                2;
      if (!visible) {
        return;
      }
    } else if (!(*CurTerr->platforms[CurTerr->groups[index].scene_index]
                      .instance_flags &
                 1)) {
      return;
    }
  }

  for (i = 0; i < 4; ++i) {
    points[i].x = terrain->vectors[i].x;
    points[i].y = terrain->vectors[i].y;
    points[i].z = terrain->vectors[i].z;
    points[i].w = 0.0f;
  }
  normal = &points[4];
  normal->x = terrain->normals[0].x * (f64)0.4f;
  normal->y = terrain->normals[0].y * (f64)0.4f;
  normal->z = terrain->normals[0].z * (f64)0.4f;
  normal->w = 0.0f;
  colour = (terrain->flags & 0x80) ? 0x0000ffff : 0x00ff0000;

  if (CurTerr->platforms[CurTerr->groups[index].scene_index].rotating) {
    NuVec4MtxTransformVU0(
        &points[0], &points[0],
        (CurTerr->platforms[CurTerr->groups[index].scene_index].scene_object));
    NuVec4MtxTransformVU0(
        &points[1], &points[1],
        (CurTerr->platforms[CurTerr->groups[index].scene_index].scene_object));
    NuVec4MtxTransformVU0(
        &points[2], &points[2],
        (CurTerr->platforms[CurTerr->groups[index].scene_index].scene_object));
    NuVec4MtxTransformVU0(
        &points[3], &points[3],
        (CurTerr->platforms[CurTerr->groups[index].scene_index].scene_object));
    NuVec4MtxTransformVU0(
        normal, normal,
        (CurTerr->platforms[CurTerr->groups[index].scene_index].scene_object));
  }

  if (terrain->normals[1].y > 65535.0) {
    for (i = 0; i <= 1; ++i) {
      t = (f32)i;
      NuRndrLine3dDbg(CurTerr->groups[index].origin.x + points[0].x,
                      CurTerr->groups[index].origin.y + points[0].y,
                      CurTerr->groups[index].origin.z + points[0].z,
                      CurTerr->groups[index].origin.x + points[1].x +
                          (points[2].x - points[1].x) * t,
                      CurTerr->groups[index].origin.y + points[1].y +
                          (points[2].y - points[1].y) * t,
                      CurTerr->groups[index].origin.z + points[1].z +
                          (points[2].z - points[1].z) * t,
                      colour);
    }
    for (i = 0; i <= 1; ++i) {
      t = (f32)i;
      NuRndrLine3dDbg(CurTerr->groups[index].origin.x + points[1].x,
                      CurTerr->groups[index].origin.y + points[1].y,
                      CurTerr->groups[index].origin.z + points[1].z,
                      CurTerr->groups[index].origin.x + points[0].x +
                          (points[2].x - points[0].x) * t,
                      CurTerr->groups[index].origin.y + points[0].y +
                          (points[2].y - points[0].y) * t,
                      CurTerr->groups[index].origin.z + points[0].z +
                          (points[2].z - points[0].z) * t,
                      colour);
    }
  } else {
    for (i = 0; i <= 1; ++i) {
      t = (f32)i;
      NuRndrLine3dDbg(CurTerr->groups[index].origin.x + points[0].x +
                          (points[1].x - points[0].x) * t,
                      CurTerr->groups[index].origin.y + points[0].y +
                          (points[1].y - points[0].y) * t,
                      CurTerr->groups[index].origin.z + points[0].z +
                          (points[1].z - points[0].z) * t,
                      CurTerr->groups[index].origin.x + points[2].x +
                          (points[3].x - points[2].x) * t,
                      CurTerr->groups[index].origin.y + points[2].y +
                          (points[3].y - points[2].y) * t,
                      CurTerr->groups[index].origin.z + points[2].z +
                          (points[3].z - points[2].z) * t,
                      colour);
    }
    for (i = 0; i <= 1; ++i) {
      t = (f32)i;
      NuRndrLine3dDbg(CurTerr->groups[index].origin.x + points[0].x +
                          (points[2].x - points[0].x) * t,
                      CurTerr->groups[index].origin.y + points[0].y +
                          (points[2].y - points[0].y) * t,
                      CurTerr->groups[index].origin.z + points[0].z +
                          (points[2].z - points[0].z) * t,
                      CurTerr->groups[index].origin.x + points[1].x +
                          (points[3].x - points[1].x) * t,
                      CurTerr->groups[index].origin.y + points[1].y +
                          (points[3].y - points[1].y) * t,
                      CurTerr->groups[index].origin.z + points[1].z +
                          (points[3].z - points[1].z) * t,
                      colour);
    }
  }
  NuRndrLine3dDbg(CurTerr->groups[index].origin.x + points[0].x,
                  CurTerr->groups[index].origin.y + points[0].y,
                  CurTerr->groups[index].origin.z + points[0].z,
                  CurTerr->groups[index].origin.x + points[0].x + normal->x,
                  CurTerr->groups[index].origin.y + points[0].y + normal->y,
                  CurTerr->groups[index].origin.z + points[0].z + normal->z,
                  (green << 8) + blue);
}

// FUNCTION: LEGOBATMAN 0x005662f0
void TerrDrawImpactPol(void) {
  TERRAIN_SHAPE *surface;
  if (TerI == NULL || TerI->surface == NULL)
    return;
  surface = TerI->surface;
  if (surface >= ScaleTerrain && surface < ScaleTerrain + 0x200)
    surface = *(TERRAIN_SHAPE **)surface;
  TerrDraw(surface, TerI->terrain_group_index);
}

// FUNCTION: LEGOBATMAN 0x00566330
void DrawPlatform(i32 index) {
  TERRAIN_GROUP *group;
  TERRAIN_SHAPE_BATCH *batch;
  TERRAIN_SHAPE *shape;
  i32 i;
  if (CurTerr == NULL || index < 0)
    return;
  group = &CurTerr->groups[CurTerr->platforms[index].terrain_group_index];
  if (group->chunk_type == 0 || group->chunk_type == 1) {
    batch = group->data;
    while (batch->marker >= 0) {
      shape = (TERRAIN_SHAPE *)(batch + 1);
      for (i = batch->shape_count; i > 0; i--, shape++)
        TerrDrawPlat(shape, CurTerr->platforms[index].terrain_group_index);
      batch = (TERRAIN_SHAPE_BATCH *)shape;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005663b0
void DrawMSitu(i32 index) {
  TERRAIN_GROUP *group = &CurTerr->groups[index];
  TERRAIN_SHAPE_BATCH *batch;
  TERRAIN_SHAPE *shape;
  i32 i;
  if ((group->chunk_type == 0 || group->chunk_type == 1) &&
      group->data != NULL) {
    batch = group->data;
    while (batch->marker >= 0) {
      shape = (TERRAIN_SHAPE *)(batch + 1);
      for (i = batch->shape_count; i > 0; i--, shape++)
        TerrDraw(shape, index);
      batch = (TERRAIN_SHAPE_BATCH *)shape;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00566690
void SphereDraw(NUVEC *centre, f32 radius, f32 vertical_scale) {
  SphereDrawEx(centre, radius, vertical_scale, 0x00400000);
}

// STUB: LEGOBATMAN 0x00566770
NUVEC *TerrainSkin(NUVEC *result, PLATSKININFO *info, NUVEC *position,
                   f32 weight, i32 mode) {
  NUVEC4 point;
  NUMTX matrix;
  NUVEC4 *rows;
  switch (mode) {
  case 1:
    point.x = position->x;
    point.y = position->y;
    point.z = position->z;
    point.w = 1.0f;
    NuVec4MtxTransformVU0(&point, &point, info->matrix);
    break;
  default:
    if (weight < 0.0f) {
      weight = position->z / info->scale;
      if (weight < 0.0f)
        weight = 0.0f;
    }
    if (weight > 1.0f)
      weight = 1.0f;
    point.x = position->x;
    point.y = position->y;
    rows = info->matrix_data;
    if (rows != NULL)
      weight = (i32)(weight * 8.0 + 0.5) * 0.125;
    else
      weight = (i32)(weight * 10.0 + 0.5) / 10.0;
    point.z = position->z - info->scale * weight;
    point.w = 1.0f;
    if (rows != NULL) {
      i32 sample = (i32)(weight * -8.0);
      matrix.m00 = rows[-sample].x;
      matrix.m01 = rows[-sample].y;
      matrix.m02 = rows[-sample].z;
      matrix.m03 = rows[-sample].w;
      matrix.m10 = rows[11 - sample].x;
      matrix.m11 = rows[11 - sample].y;
      matrix.m12 = rows[11 - sample].z;
      matrix.m13 = rows[11 - sample].w;
      matrix.m20 = rows[22 - sample].x;
      matrix.m21 = rows[22 - sample].y;
      matrix.m22 = rows[22 - sample].z;
      matrix.m23 = rows[22 - sample].w;
      matrix.m30 = rows[33 - sample].x;
      matrix.m31 = rows[33 - sample].y;
      matrix.m32 = rows[33 - sample].z;
      matrix.m33 = rows[33 - sample].w;
    } else {
      NUMTX *start = info->matrix;
      TERRAIN_SKIN_BLEND *blend = info->skin_data;
      i32 angle = (i32)(weight * 32768.0);
#define SIN_LUT NuTrigTable[angle >> 1 & 0x7fff]
      matrix.m00 =
          (weight * blend->end_matrix.m00 + start->m00 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.x + 1.0f);
      matrix.m01 =
          (weight * blend->end_matrix.m01 + start->m01 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.x + 1.0f);
      matrix.m02 =
          (weight * blend->end_matrix.m02 + start->m02 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.x + 1.0f);
      matrix.m03 =
          (weight * blend->end_matrix.m03 + start->m03 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.x + 1.0f);
      matrix.m10 =
          (weight * blend->end_matrix.m10 + start->m10 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.y + 1.0f);
      matrix.m11 =
          (weight * blend->end_matrix.m11 + start->m11 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.y + 1.0f);
      matrix.m12 =
          (weight * blend->end_matrix.m12 + start->m12 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.y + 1.0f);
      matrix.m13 =
          (weight * blend->end_matrix.m13 + start->m13 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.y + 1.0f);
      matrix.m20 =
          (weight * blend->end_matrix.m20 + start->m20 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.z + 1.0f);
      matrix.m21 =
          (weight * blend->end_matrix.m21 + start->m21 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.z + 1.0f);
      matrix.m22 =
          (weight * blend->end_matrix.m22 + start->m22 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.z + 1.0f);
      matrix.m23 =
          (weight * blend->end_matrix.m23 + start->m23 * (1.0f - weight)) *
          (SIN_LUT * blend->row_amplitude.z + 1.0f);
      matrix.m30 = weight * blend->end_matrix.m30 +
                   start->m30 * (1.0f - weight) +
                   SIN_LUT * blend->translation_amplitude.x;
      matrix.m31 = weight * blend->end_matrix.m31 +
                   start->m31 * (1.0f - weight) +
                   SIN_LUT * blend->translation_amplitude.y;
      matrix.m32 = weight * blend->end_matrix.m32 +
                   start->m32 * (1.0f - weight) +
                   SIN_LUT * blend->translation_amplitude.z;
      matrix.m33 =
          weight * blend->end_matrix.m33 + start->m33 * (1.0f - weight);
#undef SIN_LUT
    }
    NuVec4MtxTransformVU0(&point, &point, &matrix);
    break;
  }
  result->x = point.x;
  result->y = point.y;
  result->z = point.z;
  return result;
}

typedef struct TERRAIN_SKIN_STREAM {
  i16 kind;
  i16 count;
  f32 min_x;
  f32 max_x;
  f32 min_z;
  f32 max_z;
  TERRAIN_SHAPE polygons[1];
} TERRAIN_SKIN_STREAM;
extern i32 SkinFlipTab[8];

// STUB: LEGOBATMAN 0x00566b60
void SkinPlatform(TERRAIN_GROUP *group, u8 *stream, PLATSKININFO *info) {
  TERRAIN_SKIN_STREAM *output = (TERRAIN_SKIN_STREAM *)stream;
  TERRAIN_SKIN_STREAM *input;
  TERRAIN_SKIN_STREAM *cursor;
  TERRAIN_SHAPE *source;
  TERRAIN_SHAPE *polygon;
  NUVEC *p;
  NUVEC transformed;
  NUVEC4 a;
  NUVEC4 b;
  NUVEC cross0;
  NUVEC cross1;
  i32 count;
  i32 vertex;
  f32 z;
  f32 min_x;
  f32 min_y;
  f32 min_z;
  f32 max_x;
  f32 max_y;
  f32 max_z;
  f32 pmin_x;
  f32 pmin_y;
  f32 pmin_z;
  f32 pmax_x;
  f32 pmax_y;
  f32 pmax_z;
  if (CurTerr == NULL) {
    return;
  }
  if (group->chunk_type != 0 && group->chunk_type != 1) {
    return;
  }
  input = group->data;
  cursor = output;
  while (input->kind >= 0) {
    cursor->kind = input->kind;
    cursor->count = input->count;
    min_x = min_y = min_z = 123456789.0f;
    max_x = max_y = max_z = -123456789.0f;
    count = input->count;
    source = input->polygons;
    polygon = cursor->polygons;
    for (; count > 0; --count) {
      if (source->normals[1].y > 65535.0) {
        vertex = 2;
      } else {
        vertex = 3;
      }
      pmin_x = pmin_y = pmin_z = 123456789.0f;
      *polygon = *source;
      pmax_x = pmax_y = pmax_z = -123456789.0f;
      for (p = &polygon->vectors[vertex]; vertex >= 0; --vertex, --p) {
        *p = *TerrainSkin(
            &transformed, info,
            &source->vectors[SkinFlipTab[vertex + info->mirrored * 4]], -1.0f,
            info->flags);
        p->x = p->x - ((NUMTX *)info->matrix)->m30;
        p->y = p->y - ((NUMTX *)info->matrix)->m31;
        p->z = p->z - ((NUMTX *)info->matrix)->m32;
        z = p->z;
        if (p->x < min_x) {
          min_x = p->x;
        }
        if (p->x > max_x) {
          max_x = p->x;
        }
        if (p->y < min_y) {
          min_y = p->y;
        }
        if (p->y > max_y) {
          max_y = p->y;
        }
        if (z < min_z) {
          min_z = z;
        }
        if (z > max_z) {
          max_z = z;
        }
        if (p->x < pmin_x) {
          pmin_x = p->x;
        }
        if (p->x > pmax_x) {
          pmax_x = p->x;
        }
        if (p->y < pmin_y) {
          pmin_y = p->y;
        }
        if (p->y > pmax_y) {
          pmax_y = p->y;
        }
        if (z < pmin_z) {
          pmin_z = z;
        }
        if (z > pmax_z) {
          pmax_z = z;
        }
      }
      polygon->min_x = pmin_x - 0.05;
      polygon->min_y = pmin_y - 0.05;
      polygon->min_z = pmin_z - 0.05;
      polygon->max_x = pmax_x + 0.05;
      polygon->max_y = pmax_y + 0.05;
      polygon->max_z = pmax_z + 0.05;
      if (source->normals[1].y < 65535.0) {
        a.x = polygon->vectors[1].x - polygon->vectors[3].x;
        a.y = polygon->vectors[1].y - polygon->vectors[3].y;
        a.z = polygon->vectors[1].z - polygon->vectors[3].z;
        b.x = polygon->vectors[2].x - polygon->vectors[3].x;
        b.y = polygon->vectors[2].y - polygon->vectors[3].y;
        b.z = polygon->vectors[2].z - polygon->vectors[3].z;
        {
          f32 length;
          f32 inverse;
          cross1.x = a.y * b.z - a.z * b.y;
          cross1.y = a.z * b.x - a.x * b.z;
          cross1.z = a.x * b.y - a.y * b.x;
          polygon->normals[1] = cross1;
          length = NuFsqrt(polygon->normals[1].x * polygon->normals[1].x +
                           polygon->normals[1].y * polygon->normals[1].y +
                           polygon->normals[1].z * polygon->normals[1].z);
          inverse = NuFdiv(1.0f, length);
          polygon->normals[1].x = polygon->normals[1].x * inverse;
          polygon->normals[1].y = polygon->normals[1].y * inverse;
          polygon->normals[1].z = polygon->normals[1].z * inverse;
        }
      }
      a.x = polygon->vectors[2].x - polygon->vectors[0].x;
      a.y = polygon->vectors[2].y - polygon->vectors[0].y;
      a.z = polygon->vectors[2].z - polygon->vectors[0].z;
      b.x = polygon->vectors[1].x - polygon->vectors[0].x;
      b.y = polygon->vectors[1].y - polygon->vectors[0].y;
      b.z = polygon->vectors[1].z - polygon->vectors[0].z;
      {
        f32 length;
        f32 inverse;
        cross0.x = a.y * b.z - a.z * b.y;
        cross0.y = a.z * b.x - a.x * b.z;
        cross0.z = a.x * b.y - a.y * b.x;
        polygon->normals[0] = cross0;
        length = NuFsqrt(polygon->normals[0].x * polygon->normals[0].x +
                         polygon->normals[0].y * polygon->normals[0].y +
                         polygon->normals[0].z * polygon->normals[0].z);
        inverse = NuFdiv(1.0f, length);
        polygon->normals[0].x = polygon->normals[0].x * inverse;
        polygon->normals[0].y = polygon->normals[0].y * inverse;
        polygon->normals[0].z = polygon->normals[0].z * inverse;
      }
      ++source;
      ++polygon;
    }
    cursor->min_x = min_x - 0.05;
    cursor->max_x = max_x + 0.05;
    cursor->min_z = min_z - 0.05;
    cursor->max_z = max_z + 0.05;
    input = (TERRAIN_SKIN_STREAM *)source;
    cursor = (TERRAIN_SKIN_STREAM *)polygon;
  }
  cursor->kind = -1;
  cursor->count = -1;
  group->data = output;
}

// FUNCTION: LEGOBATMAN 0x00567130
NUVEC TerrainStaticMtx(PLATSKININFO *info, NUVEC *position) {
  NUVEC4 point;
  NUVEC result;
  point.x = position->x;
  point.y = position->y;
  point.z = position->z;
  point.w = 1.0f;
  NuVec4MtxTransformVU0(&point, &point, info->matrix_data);
  result.x = point.x;
  result.y = point.y;
  result.z = point.z;
  return result;
}

// FUNCTION: LEGOBATMAN 0x00567180
void TerrainSkinAllocate(TERRAIN_GROUP *group) {
  i32 selected;
  i32 candidate;
  i32 oldest;
  i16 previous;
  i32 scene_index = group->scene_index;
  SKINMEMINFO *records;
  PLATSKININFO *infos;

  if (-1 - scene_index >= PlatSkinCnt)
    return;
  TerrainUpadteCnt++;
  if (group->data != NULL) {
    selected = PlatSkinInfo[-1 - scene_index].cache_slot;
  } else {
    records = SkinMemInfo;
    selected = 0;
    if (records[0].skin_index != -1) {
      oldest = records[0].last_use;
      for (candidate = selected + 1; candidate < PlatSkinMaxStore;
           candidate++) {
        if (records[candidate].skin_index == -1) {
          selected = candidate;
          break;
        }
        if (records[candidate].last_use < oldest) {
          oldest = records[candidate].last_use;
          selected = candidate;
        }
      }
    }
    previous = records[selected].skin_index;
    infos = PlatSkinInfo;
    if (previous >= 0) {
      CurTerr->groups[infos[previous].terrain_group].data = NULL;
      for (candidate = 0; candidate < 16; candidate++)
        CurTerr->index_levels[candidate].entry_count = 0;
    }
    group->data = infos[-1 - group->scene_index].terrain_data;
    infos[-1 - group->scene_index].cache_slot = (i16)selected;
    records[selected].skin_index = -1 - group->scene_index;
    SkinPlatform(group, PlatSkinMem + PlatSkinMaxSize * selected,
                 &infos[-(group->scene_index + 1)]);
  }
  SkinMemInfo[selected].last_use = TerrainUpadteCnt;
}

// FUNCTION: LEGOBATMAN 0x005672e0
void DerotateMovementVector(void) {
  TerI->movement_yaw = (f32)NuAtan2DA(TerI->movement.x, TerI->movement.z);
  TerI->movement_pitch = (f32)NuAtan2DA(
      -TerI->movement.y, NuFsqrt(TerI->movement.x * TerI->movement.x +
                                 TerI->movement.z * TerI->movement.z));
  TerI->movement_length = NuFsqrt(TerI->movement.x * TerI->movement.x +
                                  TerI->movement.y * TerI->movement.y +
                                  TerI->movement.z * TerI->movement.z);
}

// STUB: LEGOBATMAN 0x00567390
// frame: orig keeps cos in one local and sin/rotated_z in the dead `source`
// parameter slot (8-byte frame); ours uses three locals (12 bytes).
void RotateVec(NUVEC *source, NUVEC *destination) {
  TerrainQuery_s *query = TerI;
  i32 pitch = (i32)query->movement_pitch;
  f32 cos_pitch = NuCosApprox(pitch);
  f32 sin_pitch = NuSinApprox(pitch);
  f32 rotated_z = source->y * sin_pitch + source->z * cos_pitch;
  destination->y = source->y * cos_pitch - source->z * sin_pitch;
  destination->z = rotated_z * NuCosApprox((i32)query->movement_yaw) -
                   source->x * NuSinApprox((i32)query->movement_yaw);
  destination->x = source->x * NuCosApprox((i32)query->movement_yaw) +
                   rotated_z * NuSinApprox((i32)query->movement_yaw);
}
// FUNCTION: LEGOBATMAN 0x00567460
void RotateTerrain(TERRAIN_SHAPE *surface) {
  TerrainQuery_s *query = TerI;
  i32 pitch = (i32)query->movement_pitch;
  f32 sin_pitch = NuSinApprox(pitch);
  f32 cos_pitch = NuCosApprox(pitch);
  i32 yaw = (i32)query->movement_yaw;
  f32 sin_yaw = NuSinApprox(yaw);
  f32 cos_yaw = NuCosApprox(yaw);
  f32 rotated_z;
  query->transformed_vertices[0].y =
      surface->vectors[0].y * cos_pitch - surface->vectors[0].z * sin_pitch;
  rotated_z =
      surface->vectors[0].y * sin_pitch + surface->vectors[0].z * cos_pitch;
  query->transformed_vertices[0].z =
      rotated_z * cos_yaw - surface->vectors[0].x * sin_yaw;
  query->transformed_vertices[0].x =
      rotated_z * sin_yaw + surface->vectors[0].x * cos_yaw;
  query->transformed_vertices[1].y =
      surface->vectors[1].y * cos_pitch - surface->vectors[1].z * sin_pitch;
  rotated_z =
      surface->vectors[1].y * sin_pitch + surface->vectors[1].z * cos_pitch;
  query->transformed_vertices[1].z =
      rotated_z * cos_yaw - surface->vectors[1].x * sin_yaw;
  query->transformed_vertices[1].x =
      rotated_z * sin_yaw + surface->vectors[1].x * cos_yaw;
  query->transformed_vertices[2].y =
      surface->vectors[2].y * cos_pitch - surface->vectors[2].z * sin_pitch;
  rotated_z =
      surface->vectors[2].y * sin_pitch + surface->vectors[2].z * cos_pitch;
  query->transformed_vertices[2].z =
      rotated_z * cos_yaw - surface->vectors[2].x * sin_yaw;
  query->transformed_vertices[2].x =
      rotated_z * sin_yaw + surface->vectors[2].x * cos_yaw;
  if (surface->normals[1].y < 65536.0f) {
    query->transformed_vertices[3].y =
        surface->vectors[3].y * cos_pitch - surface->vectors[3].z * sin_pitch;
    rotated_z =
        surface->vectors[3].y * sin_pitch + surface->vectors[3].z * cos_pitch;
    query->transformed_vertices[3].z =
        rotated_z * cos_yaw - surface->vectors[3].x * sin_yaw;
    query->transformed_vertices[3].x =
        rotated_z * sin_yaw + surface->vectors[3].x * cos_yaw;
  }
}
// FUNCTION: LEGOBATMAN 0x00567620
void DeRotateTerrain(TERRAIN_SHAPE *surface) {
  TerrainQuery_s *query = TerI;
  f32 sin_pitch = NuSinApprox((i32)-query->movement_pitch);
  f32 cos_pitch = NuCosApprox(-(i32)query->movement_pitch);
  f32 sin_yaw = NuSinApprox((i32)-query->movement_yaw);
  f32 cos_yaw = NuCosApprox(-(i32)query->movement_yaw);
  f32 rotated_z;
  i32 i;
  for (i = 0; i < 3; i++) {
    rotated_z = (surface->vectors[i].z - query->local_start.z) * cos_yaw -
                (surface->vectors[i].x - query->local_start.x) * sin_yaw;
    query->transformed_vertices[i].x =
        (surface->vectors[i].z - query->local_start.z) * sin_yaw +
        (surface->vectors[i].x - query->local_start.x) * cos_yaw;
    query->transformed_vertices[i].y =
        (surface->vectors[i].y - query->local_start.y) * cos_pitch -
        rotated_z * sin_pitch;
    query->transformed_vertices[i].z =
        (surface->vectors[i].y - query->local_start.y) * sin_pitch +
        rotated_z * cos_pitch;
  }
  if (surface->normals[1].y < 65536.0f) {
    rotated_z = (surface->vectors[3].z - query->local_start.z) * cos_yaw -
                (surface->vectors[3].x - query->local_start.x) * sin_yaw;
    query->transformed_vertices[3].x =
        (surface->vectors[3].z - query->local_start.z) * sin_yaw +
        (surface->vectors[3].x - query->local_start.x) * cos_yaw;
    query->transformed_vertices[3].y =
        (surface->vectors[3].y - query->local_start.y) * cos_pitch -
        rotated_z * sin_pitch;
    query->transformed_vertices[3].z =
        (surface->vectors[3].y - query->local_start.y) * sin_pitch +
        rotated_z * cos_pitch;
  }
}

// FUNCTION: LEGOBATMAN 0x00567830
void DeRotatePoint(NUVEC *point) {
  TerrainQuery_s *query = TerI;
  f32 sin_pitch = NuSinApprox((i32)-query->movement_pitch);
  f32 cos_pitch = NuCosApprox(-(i32)query->movement_pitch);
  f32 sin_yaw = NuSinApprox((i32)-query->movement_yaw);
  f32 cos_yaw = NuCosApprox(-(i32)query->movement_yaw);
  f32 rotated_z = (point->z - query->position.z) * cos_yaw -
                  (point->x - query->position.x) * sin_yaw;
  point->x = (point->z - query->position.z) * sin_yaw +
             (point->x - query->position.x) * cos_yaw;
  point->z =
      (TerI->collision_radius + point->y - query->position.y) * sin_pitch +
      rotated_z * cos_pitch;
  point->y =
      (TerI->collision_radius + point->y - query->position.y) * cos_pitch -
      rotated_z * sin_pitch;
}
// FUNCTION: LEGOBATMAN 0x00567910
i16 InsideLineF(f32 px, f32 pz, f32 ax, f32 az, f32 bx, f32 bz) {
  if ((px - ax) * (bz - az) + (pz - az) * (ax - bx) < 0.0f)
    return 0;
  return 1;
}

// Projects onto the plane across the normal's largest component; the call
// order keeps the polygon's winding in that projection.
// FUNCTION: LEGOBATMAN 0x00567960
i16 InsidePolLines(f32 px, f32 py, f32 pz, f32 ax, f32 ay, f32 az, f32 bx,
                   f32 by, f32 bz, NUVEC *normal) {
  if (NuFabs(normal->y) >= NuFabs(normal->x) &&
      NuFabs(normal->y) >= NuFabs(normal->z)) {
    if (normal->y < 0.0f) {
      if (InsideLineF(px, pz, 0.0f, 0.0f, ax, az) != 0 &&
          InsideLineF(px, pz, bx, bz, 0.0f, 0.0f) != 0 &&
          InsideLineF(px, pz, ax, az, bx, bz) != 0)
        return 1;
      return 0;
    }
    if (InsideLineF(px, pz, ax, az, 0.0f, 0.0f) != 0 &&
        InsideLineF(px, pz, 0.0f, 0.0f, bx, bz) != 0 &&
        InsideLineF(px, pz, bx, bz, ax, az) != 0)
      return 1;
    return 0;
  }
  if (NuFabs(normal->x) >= NuFabs(normal->y) &&
      NuFabs(normal->x) >= NuFabs(normal->z)) {
    if (normal->x < 0.0f) {
      if (InsideLineF(py, pz, ay, az, 0.0f, 0.0f) != 0 &&
          InsideLineF(py, pz, 0.0f, 0.0f, by, bz) != 0 &&
          InsideLineF(py, pz, by, bz, ay, az) != 0)
        return 1;
      return 0;
    }
    if (InsideLineF(py, pz, 0.0f, 0.0f, ay, az) != 0 &&
        InsideLineF(py, pz, by, bz, 0.0f, 0.0f) != 0 &&
        InsideLineF(py, pz, ay, az, by, bz) != 0)
      return 1;
    return 0;
  }
  if (normal->z < 0.0f) {
    if (InsideLineF(py, px, 0.0f, 0.0f, ay, ax) != 0 &&
        InsideLineF(py, px, by, bx, 0.0f, 0.0f) != 0 &&
        InsideLineF(py, px, ay, ax, by, bx) != 0)
      return 1;
  } else if (InsideLineF(py, px, ay, ax, 0.0f, 0.0f) != 0 &&
             InsideLineF(py, px, 0.0f, 0.0f, by, bx) != 0 &&
             InsideLineF(py, px, by, bx, ay, ax) != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00567e90
TERRAIN_TRACK_SLOT *ScanTerrId(void *id) {
  i32 i;
  if (CurTerr == NULL)
    return NULL;
  for (i = 0; i < 64; i++) {
    if (CurTerr->track_slots[i].id == id)
      return &CurTerr->track_slots[i];
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00567ed0
void ScanTerrIDRemovePlat(i32 platform_index) {
  i32 i;
  for (i = 0; i < 64; i++) {
    if (CurTerr->track_slots[i].platform_index == platform_index)
      CurTerr->track_slots[i].id = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00567f10
TERRAIN_TRACK_SLOT *AllocTerrId(void) {
  TERRSET *terrain = CurTerr;
  i32 i;
  if (terrain == NULL)
    return NULL;
  for (i = 0; i < 64; i++) {
    if (terrain->track_slots[i].id == NULL)
      return &terrain->track_slots[i];
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00567f40
i32 TerrainFreeId(void *id) {
  TERRSET *terrain = CurTerr;
  i32 i;
  if (terrain == NULL)
    return 0;
  {
    for (i = 0; i < 64; i++) {
      if (CurTerr->track_slots[i].id == id) {
        CurTerr->track_slots[i].id = NULL;
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00567f80
void TerrainTrackFlush(void) {
  i32 i;
  if (CurTerr != NULL) {
    for (i = 0; i < 64; i++)
      CurTerr->track_slots[i].id = NULL;
  }
}

// STUB: LEGOBATMAN 0x00567fb0
void NewScan(NUVEC *position, i32 terrain_mask, i32 scan_platforms) {
  NUVEC saved_position = *position;
  i32 hit_index = -1;
  i32 oldest_index = -1;
  i32 oldest_age = 0x7fffffff;
  TERRAIN_SCAN_WORD *group_header;
  TERRAIN_SCAN_WORD *cursor;
  TERRAIN_SCAN_WORD *limit;
  TERRAIN_SCAN_WORD *entry;
  i32 shape_count;
  f32 max_x;
  f32 max_z;
  f32 min_x;
  f32 min_z;
  f32 local_max_x;
  f32 local_max_z;
  f32 local_min_x;
  f32 local_min_z;
  i32 i;

  for (i = 0; i < 16; ++i) {
    TERRAIN_INDEX_LEVEL *level = &CurTerr->index_levels[i];
    i16 age = level->entry_count;
    if (age > 0) {
      f64 dx = (saved_position.x + 1.0) - level->center_x;
      if (dx < 2.0) {
        f64 dz = (saved_position.z + 1.0) - level->center_z;
        if (dz < 2.0 && dx > 0.0 && dz > 0.0) {
          hit_index = i;
          break;
        }
      }
    }
    if (age < oldest_age) {
      oldest_age = age;
      oldest_index = i;
    }
  }

  if (hit_index >= 0) {
    group_header = (TERRAIN_SCAN_WORD *)TerI->scan_list_storage;
    max_x = saved_position.x + 0.1f;
    max_z = saved_position.z + 0.1f;
    CurTerr->index_levels[hit_index].entry_count = 8;
    min_x = saved_position.x - 0.1f;
    min_z = saved_position.z - 0.1f;
    entry = (TERRAIN_SCAN_WORD *)CurTerr->index_levels[hit_index].scan_list;
    cursor = group_header + 1;
    shape_count = 0;
    limit = cursor + 508;
    for (;;) {
      i16 count = entry->header.shape_count;
      i32 group_index;
      TERRAIN_SCAN_WORD *shapes;
      TERRAIN_GROUP *group;
      if (count <= 0) {
        break;
      }
      group_index = entry->header.terrain_group;
      shapes = entry + 1;
      group = &CurTerr->groups[group_index];
      if ((max_x >= group->bounds_min.x && max_z >= group->bounds_min.z &&
           group->bounds_max.x >= min_x && group->bounds_max.z > min_z) &&
          group->chunk_type != -1) {
        i32 remaining;
        local_max_x = max_x - group->origin.x;
        local_max_z = max_z - group->origin.z;
        local_min_x = min_x - group->origin.x;
        local_min_z = min_z - group->origin.z;
        remaining = count;
        while (remaining >= 4) {
          {
            TERRAIN_SHAPE *shape = shapes[0].shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }
          {
            TERRAIN_SHAPE *shape = shapes[1].shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }
          {
            TERRAIN_SHAPE *shape = shapes[2].shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }
          {
            TERRAIN_SHAPE *shape = shapes[3].shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }
          shapes += 4;
          remaining -= 4;
        }
        while (remaining > 0) {
          TERRAIN_SHAPE *shape = shapes->shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
          ++shapes;
          --remaining;
        }
        if (shape_count != 0) {
          group_header->header.shape_count = (i16)shape_count;
          group_header->header.terrain_group = (i16)(group_index);
          group_header = cursor;
          cursor++;
          shape_count = 0;
        }
      } else {
        shapes += count;
      }
      entry = shapes;
    }
  } else {
    i32 cell_index;
    max_x = saved_position.x + 1.0f;
    max_z = saved_position.z + 1.0f;
    group_header =
        (TERRAIN_SCAN_WORD *)CurTerr->index_levels[oldest_index].scan_list;
    cursor = group_header + 1;
    min_x = saved_position.x - 1.0f;
    limit = cursor + 508;
    min_z = saved_position.z - 1.0f;
    shape_count = 0;
    for (cell_index = 0; cell_index < CurTerr->used_cell_count; ++cell_index) {
      i16 *group_indices;
      i32 cell_group;
      if (!(max_x >= CurTerr->cells[cell_index].min_x &&
            max_z >= CurTerr->cells[cell_index].min_z &&
            CurTerr->cells[cell_index].max_x >= min_x &&
            CurTerr->cells[cell_index].max_z >= min_z)) {
        continue;
      }
      group_indices =
          CurTerr->group_indices + CurTerr->cells[cell_index].first_group;
      for (cell_group = 0; cell_group < CurTerr->cells[cell_index].group_count;
           ++cell_group, ++group_indices) {
        TERRAIN_GROUP *group = &CurTerr->groups[*group_indices];
        TERRAIN_SKIN_STREAM *batch;
        if (!(max_x >= group->bounds_min.x && max_z >= group->bounds_min.z &&
              group->bounds_max.x >= min_x && group->bounds_max.z > min_z) ||
            group->chunk_type == -1) {
          continue;
        }
        local_max_x = max_x - group->origin.x;
        local_max_z = max_z - group->origin.z;
        local_min_x = min_x - group->origin.x;
        local_min_z = min_z - group->origin.z;
        if (group->scene_index < 0) {
          TerrainSkinAllocate(group);
        }
        batch = group->data;
        while (batch->kind >= 0) {
          i16 count = batch->count;
          TERRAIN_SHAPE *shape = batch->polygons;
          if ((local_max_x >= batch->min_x && batch->max_x > local_min_x &&
               local_max_z >= batch->min_z && batch->max_z > local_min_z)) {
            i32 remaining = count;
            while (remaining > 0) {
              if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                   local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                  cursor < limit) {
                (cursor++)->shape = shape;
                ++shape_count;
              }
              ++shape;
              --remaining;
            }
          } else {
            shape += count;
          }
          batch = ((TERRAIN_SKIN_STREAM *)(shape));
        }
        if (shape_count != 0) {
          group_header->header.shape_count = (i16)shape_count;
          group_header->header.terrain_group = *group_indices;
          group_header = cursor;
          cursor++;
          shape_count = 0;
        }
      }
    }
    CurTerr->index_levels[oldest_index].entry_count = 8;
    CurTerr->index_levels[oldest_index].center_x = position->x;
    CurTerr->index_levels[oldest_index].center_z = position->z;
    group_header->header.shape_count = 0;
    group_header->header.terrain_group = 0;
    shape_count = 0;
    group_header = (TERRAIN_SCAN_WORD *)TerI->scan_list_storage;
    cursor = group_header + 1;
    limit = cursor + 508;
    max_x = saved_position.x + 0.1f;
    max_z = saved_position.z + 0.1f;
    min_x = saved_position.x - 0.1f;
    min_z = saved_position.z - 0.1f;
    entry = (TERRAIN_SCAN_WORD *)CurTerr->index_levels[oldest_index].scan_list;
    for (;;) {
      i16 count = entry->header.shape_count;
      i32 group_index;
      TERRAIN_SCAN_WORD *shapes;
      TERRAIN_GROUP *group;
      if (count <= 0) {
        break;
      }
      group_index = entry->header.terrain_group;
      shapes = entry + 1;
      group = &CurTerr->groups[group_index];
      if ((max_x >= group->bounds_min.x && max_z >= group->bounds_min.z &&
           group->bounds_max.x >= min_x && group->bounds_max.z > min_z) &&
          group->chunk_type != -1) {
        i32 remaining;
        local_max_x = max_x - group->origin.x;
        local_max_z = max_z - group->origin.z;
        local_min_x = min_x - group->origin.x;
        local_min_z = min_z - group->origin.z;
        remaining = count;
        while (remaining >= 4) {
          {
            TERRAIN_SHAPE *shape = shapes[0].shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }
          {
            TERRAIN_SHAPE *shape = shapes[1].shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }
          {
            TERRAIN_SHAPE *shape = shapes[2].shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }
          {
            TERRAIN_SHAPE *shape = shapes[3].shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }
          shapes += 4;
          remaining -= 4;
        }
        while (remaining > 0) {
          TERRAIN_SHAPE *shape = shapes->shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
          ++shapes;
          --remaining;
        }
        if (shape_count != 0) {
          group_header->header.shape_count = (i16)shape_count;
          group_header->header.terrain_group = (i16)(group_index);
          group_header = cursor;
          cursor++;
          shape_count = 0;
        }
      } else {
        shapes += count;
      }
      entry = shapes;
    }
  }

  min_x = min_x - 0.05f;
  max_x = max_x + 0.05f;
  min_z = min_z - 0.05f;
  max_z = max_z + 0.05f;
  if (scan_platforms != 0) {
    i16 *platform_groups =
        CurTerr->group_indices + CurTerr->cells[256].first_group;
    i32 platform_index;
    for (platform_index = 0; platform_index < CurTerr->cells[256].group_count;
         ++platform_index, ++platform_groups) {
      TERRAIN_GROUP *group = &CurTerr->groups[*platform_groups];
      TERRAIN_PLATFORM *platform = &TERRAIN_GROUP_PLATFORM(group);
      TERRAIN_SKIN_STREAM *batch;
      if (platform->instance_flags != NULL) {
        u32 *scene_state = platform->instance_flags;
        if (platform->display_list_backed) {
          u32 state_flags = *scene_state;
          if ((state_flags & 2) == 0) {
            continue;
          }
        } else if ((*scene_state & 1) == 0) {
          continue;
        }
      }
      if (platform->scene_object != NULL) {
        if (TERRAIN_GROUP_MATRIX(group)->m30 >
            TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) {
          local_min_x = min_x - group->origin.x;
          local_max_x =
              (f32)((TERRAIN_GROUP_MATRIX(group)->m30 -
                     TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) *
                        1.5 +
                    max_x - group->origin.x);
        } else {
          local_max_x = max_x - group->origin.x;
          local_min_x =
              (f32)((TERRAIN_GROUP_MATRIX(group)->m30 -
                     TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) *
                        1.5 +
                    min_x - group->origin.x);
        }
        if (TERRAIN_GROUP_MATRIX(group)->m32 >
            TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) {
          local_min_z = min_z - group->origin.z;
          local_max_z =
              (f32)((TERRAIN_GROUP_MATRIX(group)->m32 -
                     TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) *
                        1.5 +
                    max_z - group->origin.z);
        } else {
          local_max_z = max_z - group->origin.z;
          local_min_z =
              (f32)((TERRAIN_GROUP_MATRIX(group)->m32 -
                     TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) *
                        1.5 +
                    min_z - group->origin.z);
        }
      } else {
        local_max_x = max_x - group->origin.x;
        local_min_x = min_x - group->origin.x;
        local_max_z = max_z - group->origin.z;
        local_min_z = min_z - group->origin.z;
      }
      if (!(local_max_x >= group->bounds_min.x &&
            local_max_z >= group->bounds_min.z &&
            group->bounds_max.x >= local_min_x &&
            group->bounds_max.z > local_min_z) ||
          group->chunk_type == -1) {
        continue;
      }
      batch = group->data;
      while (batch->kind >= 0) {
        TERRAIN_SHAPE *shape = batch->polygons;
        i32 count = batch->count;
        if ((local_max_x >= batch->min_x && batch->max_x > local_min_x &&
             local_max_z >= batch->min_z && batch->max_z > local_min_z)) {
          i32 remaining;
          for (remaining = count; remaining > 0; --remaining, ++shape) {
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }
        } else {
          shape += count;
        }
        batch = ((TERRAIN_SKIN_STREAM *)(shape));
      }
      if (shape_count != 0) {
        group_header->header.shape_count = (i16)shape_count;
        group_header->header.terrain_group = *platform_groups;
        group_header = cursor;
        cursor++;
        shape_count = 0;
      }
    }
  }
  group_header->header.shape_count = 0;
  group_header->header.terrain_group = 0;
}

// FUNCTION: LEGOBATMAN 0x0056b0a0
f32 NewShadowEx(NUVEC *position, f32 a, f32 height_above, f32 height_below,
                i32 terrain_mask) {
  NUVEC local;
  EShadRoofY = 2000000.0f;
  EShadY = 2000000.0f;
  EShadNorm.y = 1.0f;
  TerrPolyObj = -1;
  ShadRoofY = 2000000.0f;
  castnum = -1;
  ecastnum = -1;
  ShadNorm.y = 1.0f;
  EShadRoofPoly = NULL;
  eshadhit = 0;
  EShadPoly = NULL;
  ShadRoofPoly = NULL;
  shadhit = 0;
  ShadPoly = NULL;
  if (CurTerr == NULL)
    return 2000000.0f;
  TerI = (TerrainQuery_s *)NuScratchAlloc32(0x948);
  ScaleTerrain = ScaleTerrainT1;
  local = *position;
  NewScanRot(&local, terrain_mask);
  NewCast(&local, height_above, height_below);
  NuScratchRelease();
  NuTerrPlatsOff = 0;
  return local.y;
}

// FUNCTION: LEGOBATMAN 0x0056b190
f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask) {
  return NewShadowEx(position, a, height, height, terrain_mask);
}

// STUB: LEGOBATMAN 0x0056b1c0
i32 CheckCylinder(i32 first_vertex, i32 second_vertex, i32 *vertex_mask,
                  i32 remaining_vertex_mask) {
  NUVEC edge_direction;
  f64 horizontal_length_sq_wide;
  f32 line_distance_sq;
  f32 edge_length;
  f32 inverse_edge_length;
  f32 horizontal_perpendicular[2];
  NUVEC line_cross_vector;
  f32 closest_height;
  NUVEC cylinder_side;
  f32 height_offset;
  f32 hit_distance;
  f32 negative_start_radius;
  f32 distance;
  f32 horizontal_length_sq;
  f32 line_cross;
  f32 cylinder_side_z;
  f32 closest_parameter;
  // Reject an edge when both endpoints lie outside the swept sphere's
  // expanded bounds. Once an edge is rejected this way, its endpoint bits
  // can be removed from the later vertex tests as well.
  if ((TerI->transformed_vertices[first_vertex].x > TerI->collision_radius &&
       TerI->transformed_vertices[second_vertex].x > TerI->collision_radius) ||
      (TerI->transformed_vertices[first_vertex].x < -TerI->collision_radius &&
       TerI->transformed_vertices[second_vertex].x < -TerI->collision_radius) ||
      (TerI->transformed_vertices[first_vertex].y > TerI->collision_radius &&
       TerI->transformed_vertices[second_vertex].y > TerI->collision_radius) ||
      (TerI->transformed_vertices[first_vertex].y < -TerI->collision_radius &&
       TerI->transformed_vertices[second_vertex].y < -TerI->collision_radius) ||
      (TerI->transformed_vertices[first_vertex].z < -TerI->collision_radius &&
       TerI->transformed_vertices[second_vertex].z < -TerI->collision_radius) ||
      (TerI->transformed_vertices[first_vertex].z >
           TerI->movement_length + TerI->collision_radius &&
       TerI->transformed_vertices[second_vertex].z >
           TerI->movement_length + TerI->collision_radius)) {
    *vertex_mask &= remaining_vertex_mask;
    return 0;
  }

  edge_direction.x = TerI->transformed_vertices[second_vertex].x -
                     TerI->transformed_vertices[first_vertex].x;
  edge_direction.y = TerI->transformed_vertices[second_vertex].y -
                     TerI->transformed_vertices[first_vertex].y;
  horizontal_length_sq_wide =
      edge_direction.x * edge_direction.x + edge_direction.y * edge_direction.y;
  horizontal_length_sq = horizontal_length_sq_wide;

  // An almost vertical edge has no stable radial cylinder in the XY plane.
  // It can only overlap the sphere at the start of the sweep when it crosses
  // z = 0.
  if (horizontal_length_sq < 1.0e-12f) {
    if ((TerI->transformed_vertices[first_vertex].z <= 0.0f &&
         TerI->transformed_vertices[second_vertex].z >= 0.0f) ||
        (TerI->transformed_vertices[first_vertex].z >= 0.0f &&
         TerI->transformed_vertices[second_vertex].z <= 0.0f)) {
      f32 distance = TerI->transformed_vertices[second_vertex].x *
                         TerI->transformed_vertices[second_vertex].x +
                     TerI->transformed_vertices[second_vertex].y *
                         TerI->transformed_vertices[second_vertex].y;
      if (distance <= TerI->collision_radius_sq) {
        distance = NuFsqrt(distance);
        if (distance - TerI->collision_radius < TerI->hit_time) {
          NUVEC local_normal;
          local_normal.x = -TerI->transformed_vertices[second_vertex].x;
          local_normal.y = -TerI->transformed_vertices[second_vertex].y;
          local_normal.z = 0.0f;
          RotateVec(&local_normal, &local_normal);
          if (TerI->working_surface->normals[0].y * local_normal.y +
                  TerI->working_surface->normals[0].x * local_normal.x +
                  TerI->working_surface->normals[0].z * local_normal.z >
              0.0) {
            f32 inverse_distance;
            TerI->hit_time = distance - TerI->collision_radius;
            inverse_distance = NuFdiv(1.0f, distance);
            TerI->hit_type =
                TERRAIN_HIT_TYPE_CYLINDER | TERRAIN_HIT_TYPE_SECOND_NORMAL;
            TerI->movement_normal.x =
                -TerI->transformed_vertices[second_vertex].x * inverse_distance;
            TerI->movement_normal.y =
                -TerI->transformed_vertices[second_vertex].y * inverse_distance;
            TerI->movement_normal.z = 0.0f;
            return 1;
          }
        }
      }
    }
    return 0;
  }

  // Squared radial distance from the movement axis to the infinite line
  // containing the edge. This avoids a square root for the common miss.
  line_cross = TerI->transformed_vertices[first_vertex].x * edge_direction.y -
               TerI->transformed_vertices[first_vertex].y * edge_direction.x;
  if (line_cross * line_cross >
      TerI->collision_radius_sq * horizontal_length_sq) {
    *vertex_mask &= remaining_vertex_mask;
    return 0;
  }

  line_distance_sq = NuFdiv(line_cross, horizontal_length_sq) * line_cross;
  edge_direction.z = TerI->transformed_vertices[second_vertex].z -
                     TerI->transformed_vertices[first_vertex].z;
  edge_length =
      NuFsqrt(edge_direction.z * edge_direction.z + horizontal_length_sq_wide);
  inverse_edge_length = NuFdiv(1.0f, edge_length);
  edge_direction.x *= inverse_edge_length;
  edge_direction.y *= inverse_edge_length;
  edge_direction.z *= inverse_edge_length;

  horizontal_perpendicular[0] = -edge_direction.y;
  horizontal_perpendicular[1] = edge_direction.x;
  line_cross_vector.x = -TerI->transformed_vertices[first_vertex].x;
  line_cross_vector.y = -TerI->transformed_vertices[first_vertex].y;
  line_cross_vector.z = -TerI->transformed_vertices[first_vertex].z;
  NuVecCross(&line_cross_vector, &line_cross_vector, &edge_direction);

  closest_height =
      -NuFdiv(line_cross_vector.y * horizontal_perpendicular[1] +
                  line_cross_vector.x * horizontal_perpendicular[0],
              horizontal_perpendicular[0] * horizontal_perpendicular[0] +
                  horizontal_perpendicular[1] * horizontal_perpendicular[1]);

  // This normal lies in the plane formed by the edge and the movement axis.
  // Its z component tells how far along the sweep the cylinder surface is
  // reached.
  cylinder_side.x = edge_direction.x * edge_direction.z;
  cylinder_side.y = -(edge_direction.y * edge_direction.z);
  cylinder_side.z = -edge_direction.x * edge_direction.x -
                    edge_direction.y * edge_direction.y;
  cylinder_side_z =
      NuFdiv(cylinder_side.z, NuFsqrt(cylinder_side.x * cylinder_side.x +
                                      cylinder_side.y * cylinder_side.y +
                                      cylinder_side.z * cylinder_side.z));
  height_offset = NuFdiv(NuFsqrt(TerI->collision_radius_sq - line_distance_sq),
                         cylinder_side_z);

  if (height_offset < 0.0f) {
    hit_distance = height_offset + closest_height;
  } else {
    hit_distance = closest_height - height_offset;
  }
  if (hit_distance >= 0.0f && hit_distance <= TerI->movement_length) {
    f32 edge_parameter =
        -TerI->transformed_vertices[first_vertex].x * edge_direction.x +
        -TerI->transformed_vertices[first_vertex].y * edge_direction.y +
        (hit_distance - TerI->transformed_vertices[first_vertex].z) *
            edge_direction.z;
    if (edge_parameter > 0.0f && edge_parameter <= edge_length) {
      if (NuFdiv(hit_distance, TerI->movement_length) < TerI->hit_time) {
        TerI->hit_type = TERRAIN_HIT_TYPE_CYLINDER;
        TerI->hit_time = NuFdiv(hit_distance, TerI->movement_length);
        TerI->movement_normal.x = -(edge_parameter * edge_direction.x +
                                    TerI->transformed_vertices[first_vertex].x);
        TerI->movement_normal.y = -(edge_parameter * edge_direction.y +
                                    TerI->transformed_vertices[first_vertex].y);
        TerI->movement_normal.z =
            hit_distance - (edge_parameter * edge_direction.z +
                            TerI->transformed_vertices[first_vertex].z);
        *vertex_mask &= remaining_vertex_mask;
        return 1;
      }
      *vertex_mask &= remaining_vertex_mask;
      return 0;
    }
  }

  // No forward-time hit was found. Test whether the sphere already overlaps
  // the finite edge at the start of the sweep.
  negative_start_radius = -TerI->collision_radius;
  if (TerI->transformed_vertices[first_vertex].z < negative_start_radius &&
      TerI->transformed_vertices[second_vertex].z < negative_start_radius) {
    return 0;
  }
  if (TerI->transformed_vertices[first_vertex].z > TerI->collision_radius &&
      TerI->transformed_vertices[second_vertex].z > TerI->collision_radius) {
    return 0;
  }

  closest_parameter =
      -edge_direction.x * TerI->transformed_vertices[first_vertex].x -
      TerI->transformed_vertices[first_vertex].y * edge_direction.y -
      TerI->transformed_vertices[first_vertex].z * edge_direction.z;
  if (closest_parameter < 0.0f ||
      closest_parameter > (TerI->transformed_vertices[second_vertex].x -
                           TerI->transformed_vertices[first_vertex].x) *
                                  edge_direction.x +
                              (TerI->transformed_vertices[second_vertex].y -
                               TerI->transformed_vertices[first_vertex].y) *
                                  edge_direction.y +
                              (TerI->transformed_vertices[second_vertex].z -
                               TerI->transformed_vertices[first_vertex].z) *
                                  edge_direction.z) {
    return 0;
  }

  // The normalized direction is no longer needed after the closest
  // parameter has been bounded, so reuse it for the closest point itself.
  edge_direction.x = edge_direction.x * closest_parameter +
                     TerI->transformed_vertices[first_vertex].x;
  edge_direction.y = edge_direction.y * closest_parameter +
                     TerI->transformed_vertices[first_vertex].y;
  edge_direction.z = edge_direction.z * closest_parameter +
                     TerI->transformed_vertices[first_vertex].z;
  distance = edge_direction.x * edge_direction.x +
             edge_direction.y * edge_direction.y +
             edge_direction.z * edge_direction.z;
  if (distance < TerI->collision_radius_sq) {
    distance = NuFsqrt(distance);
    if (distance - TerI->collision_radius < TerI->hit_time) {
      NUVEC rotated;
      NUVEC *surface_normal;
      RotateVec(&edge_direction, &rotated);
      surface_normal = &TerI->working_surface->normals[0];
      if (surface_normal->y * rotated.y + surface_normal->x * rotated.x +
              surface_normal->z * rotated.z <
          0.0) {
        f32 inverse_distance;
        TerI->hit_type =
            TERRAIN_HIT_TYPE_CYLINDER | TERRAIN_HIT_TYPE_SECOND_NORMAL;
        TerI->hit_time = distance - TerI->collision_radius;
        inverse_distance = 1.0f / distance;
        TerI->movement_normal.x = -edge_direction.x * inverse_distance;
        TerI->movement_normal.y = -edge_direction.y * inverse_distance;
        TerI->movement_normal.z = -edge_direction.z * inverse_distance;
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0056ba30
i32 CheckSphere(i32 vertex_index) {
  f32 distance_sq;
  f32 radial_extent;
  f32 distance;
  f64 overlap_time;
  f32 primary_distance;
  f32 hit_time;

  if (TerI->transformed_vertices[vertex_index].z < -TerI->collision_radius ||
      TerI->transformed_vertices[vertex_index].z >
          TerI->movement_length + TerI->collision_radius)
    return 0;
  distance_sq = TerI->transformed_vertices[vertex_index].x *
                    TerI->transformed_vertices[vertex_index].x +
                TerI->transformed_vertices[vertex_index].y *
                    TerI->transformed_vertices[vertex_index].y;
  if (distance_sq > TerI->collision_radius_sq)
    return 0;
  radial_extent = NuFsqrt(TerI->collision_radius_sq - distance_sq);
  if (TerI->transformed_vertices[vertex_index].z - radial_extent < 0.0f ||
      TerI->transformed_vertices[vertex_index].z - radial_extent >
          TerI->movement_length) {
    distance_sq += TerI->transformed_vertices[vertex_index].z *
                   TerI->transformed_vertices[vertex_index].z;
    if (distance_sq < TerI->collision_radius_sq) {
      distance = NuFsqrt(distance_sq);
      overlap_time = distance - TerI->collision_radius;
      if (overlap_time < TerI->hit_time) {
        primary_distance = (TerI->local_start.x -
                            TerI->working_surface->vectors[vertex_index].x) *
                               TerI->working_surface->normals[0].x +
                           (TerI->local_start.y -
                            TerI->working_surface->vectors[vertex_index].y) *
                               TerI->working_surface->normals[0].y +
                           (TerI->local_start.z -
                            TerI->working_surface->vectors[vertex_index].z) *
                               TerI->working_surface->normals[0].z;
        if (primary_distance > 0.0f) {
          TerI->hit_time = overlap_time;
          radial_extent = NuFdiv(1.0f, distance);
          TerI->hit_type =
              TERRAIN_HIT_TYPE_VERTEX | TERRAIN_HIT_TYPE_SECOND_NORMAL;
          TerI->movement_normal.x =
              -TerI->transformed_vertices[vertex_index].x * radial_extent;
          TerI->movement_normal.y =
              -TerI->transformed_vertices[vertex_index].y * radial_extent;
          TerI->movement_normal.z =
              -TerI->transformed_vertices[vertex_index].z * radial_extent;
          return 1;
        }
      }
    }
    return 0;
  }
  hit_time = (TerI->transformed_vertices[vertex_index].z - radial_extent) /
             TerI->movement_length;
  if (hit_time < TerI->hit_time) {
    TerI->hit_time = hit_time;
    TerI->hit_type = TERRAIN_HIT_TYPE_VERTEX;
    TerI->movement_normal.x = -TerI->transformed_vertices[vertex_index].x;
    TerI->movement_normal.y = -TerI->transformed_vertices[vertex_index].y;
    TerI->movement_normal.z = -radial_extent;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0056bc60
i32 CheckSphereTer(NUVEC *position, f32 radius) {
  f32 distance_sq;
  f32 combined_radius_sq;
  f32 inverse_distance;

  if (position->z < -TerI->collision_radius - radius ||
      position->z > radius + TerI->collision_radius + TerI->movement_length)
    return 0;
  distance_sq = position->x * position->x + position->y * position->y;
  combined_radius_sq =
      (radius + TerI->collision_radius) * (radius + TerI->collision_radius);
  if (distance_sq > combined_radius_sq)
    return 0;
  radius = NuFsqrt(combined_radius_sq - distance_sq);
  if (position->z - radius < 0.0f ||
      position->z - radius > TerI->movement_length) {
    distance_sq += position->z * position->z;
    if (distance_sq < combined_radius_sq) {
      inverse_distance = NuFdiv(1.0f, NuFsqrt(distance_sq));
      TerI->hit_time = 0.0f;
      TerI->hit_type = TERRAIN_HIT_TYPE_SPHERE | TERRAIN_HIT_TYPE_SECOND_NORMAL;
      TerI->movement_normal.x = -position->x * inverse_distance;
      TerI->movement_normal.y = -position->y * inverse_distance;
      TerI->movement_normal.z = -position->z * inverse_distance;
      return 1;
    }
    return 0;
  }
  distance_sq = (position->z - radius) / TerI->movement_length;
  if (distance_sq < TerI->hit_time) {
    TerI->hit_time = distance_sq;
    TerI->hit_type = TERRAIN_HIT_TYPE_SPHERE;
    TerI->movement_normal.x = -position->x;
    TerI->movement_normal.y = -position->y;
    TerI->movement_normal.z = -radius;
    return 1;
  }
  return 0;
}

i32 HitWallSpline(void);

// STUB: LEGOBATMAN 0x0056be00
i32 HitPoly(f32 primary_start, f32 primary_end, f32 secondary_start,
            f32 secondary_end, TERRAIN_SHAPE *surface) {
  i32 collision_found = 0;
  i32 test_face;
  f32 candidate_time;
  NUVEC contact_point;

  contact_point.x = TerI->local_start.x -
                    surface->normals[0].x * TerI->collision_radius -
                    surface->vectors[0].x;
  contact_point.y = TerI->local_start.y -
                    surface->normals[0].y * TerI->collision_radius -
                    surface->vectors[0].y;
  contact_point.z = TerI->local_start.z -
                    surface->normals[0].z * TerI->collision_radius -
                    surface->vectors[0].z;
  test_face = 1;
  if (primary_start > 0.0f && primary_end < 0.0f) {
    candidate_time = primary_start / (primary_start - primary_end);
    contact_point.x += TerI->movement.x * candidate_time;
    contact_point.y += TerI->movement.y * candidate_time;
    contact_point.z += TerI->movement.z * candidate_time;
  } else if (primary_start <= 0.0f && primary_end <= 0.0f &&
             primary_start >= -TerI->collision_radius &&
             primary_end >= -TerI->collision_radius) {
    candidate_time = primary_start;
    contact_point.x -= primary_start * surface->normals[0].x;
    contact_point.y -= primary_start * surface->normals[0].y;
    contact_point.z -= primary_start * surface->normals[0].z;
  } else {
    test_face = 0;
  }
  if (test_face != 0 &&
      InsidePolLines(contact_point.x, contact_point.y, contact_point.z,
                     surface->vectors[1].x - surface->vectors[0].x,
                     surface->vectors[1].y - surface->vectors[0].y,
                     surface->vectors[1].z - surface->vectors[0].z,
                     surface->vectors[2].x - surface->vectors[0].x,
                     surface->vectors[2].y - surface->vectors[0].y,
                     surface->vectors[2].z - surface->vectors[0].z,
                     &surface->normals[0]) != 0 &&
      candidate_time <= TerI->hit_time) {
    if (primary_start > 0.0f) {
      TerI->hit_type = TERRAIN_HIT_TYPE_FACE;
    } else {
      TerI->hit_type = TERRAIN_HIT_TYPE_FACE | TERRAIN_HIT_TYPE_SECOND_NORMAL;
    }
    collision_found = 1;
    TerI->hit_time = candidate_time;
    TerI->movement_normal.x = surface->normals[0].x;
    TerI->movement_normal.y = surface->normals[0].y;
    TerI->movement_normal.z = surface->normals[0].z;
    TerI->shape_adjusted = surface->normal_flags & 1;
  }
  if (surface->normals[1].y < 65536.0f) {
    contact_point.x = TerI->local_start.x -
                      surface->normals[1].x * TerI->collision_radius -
                      surface->vectors[3].x;
    contact_point.y = TerI->local_start.y -
                      surface->normals[1].y * TerI->collision_radius -
                      surface->vectors[3].y;
    contact_point.z = TerI->local_start.z -
                      surface->normals[1].z * TerI->collision_radius -
                      surface->vectors[3].z;
    test_face = 1;
    if (secondary_start > 0.0f && secondary_end < 0.0f) {
      candidate_time = secondary_start / (secondary_start - secondary_end);
      contact_point.x += TerI->movement.x * candidate_time;
      contact_point.y += TerI->movement.y * candidate_time;
      contact_point.z += TerI->movement.z * candidate_time;
    } else if (secondary_start <= 0.0f && secondary_end <= 0.0f &&
               secondary_start >= -TerI->collision_radius &&
               secondary_end >= -TerI->collision_radius) {
      candidate_time = secondary_start;
      contact_point.x -= secondary_start * surface->normals[1].x;
      contact_point.y -= secondary_start * surface->normals[1].y;
      contact_point.z -= secondary_start * surface->normals[1].z;
    } else {
      test_face = 0;
    }
    if (test_face != 0 &&
        InsidePolLines(contact_point.x, contact_point.y, contact_point.z,
                       surface->vectors[2].x - surface->vectors[3].x,
                       surface->vectors[2].y - surface->vectors[3].y,
                       surface->vectors[2].z - surface->vectors[3].z,
                       surface->vectors[1].x - surface->vectors[3].x,
                       surface->vectors[1].y - surface->vectors[3].y,
                       surface->vectors[1].z - surface->vectors[3].z,
                       &surface->normals[1]) != 0 &&
        candidate_time < TerI->hit_time) {
      TerI->hit_time = candidate_time;
      if (secondary_start > 0.0f) {
        TerI->hit_type = TERRAIN_HIT_TYPE_FACE;
      } else {
        TerI->hit_type = TERRAIN_HIT_TYPE_FACE | TERRAIN_HIT_TYPE_SECOND_NORMAL;
      }
      collision_found = 1;
      TerI->movement_normal.x = surface->normals[1].x;
      TerI->movement_normal.y = surface->normals[1].y;
      TerI->movement_normal.z = surface->normals[1].z;
      TerI->shape_adjusted = (surface->normal_flags >> 1) & 1;
    }
  }

  if (TerI->collision_radius != 0.0f) {
    i32 vertex_mask;
    i32 hit;
    TerI->working_surface = surface;
    vertex_mask = 0xf;
    DeRotateTerrain(surface);

    if (primary_start >= -TerI->collision_radius) {
      if (CheckCylinder(0, 1, &vertex_mask, 0xc) != 0) {
        TerI->hit_edge = TERRAIN_HIT_EDGE_0_1;
        collision_found |= 1;
        TerI->shape_adjusted = surface->normal_flags & 1;
      }
      if (CheckCylinder(2, 0, &vertex_mask, 0xa) != 0) {
        TerI->hit_edge = TERRAIN_HIT_EDGE_2_0;
        collision_found |= 1;
        TerI->shape_adjusted = surface->normal_flags & 1;
      }
    }
    hit = CheckCylinder(1, 2, &vertex_mask, 0x9);
    if (hit != 0) {
      TerI->hit_edge = TERRAIN_HIT_EDGE_1_2;
      collision_found |= 1;
      TerI->shape_adjusted =
          ((surface->normal_flags >> 1) | surface->normal_flags) & 1;
    }

    if (surface->normals[1].y < 65536.0f &&
        secondary_start >= -TerI->collision_radius) {
      if (CheckCylinder(1, 3, &vertex_mask, 0x5) != 0) {
        TerI->hit_edge = TERRAIN_HIT_EDGE_1_3;
        collision_found |= 1;
        TerI->shape_adjusted = (surface->normal_flags >> 1) & 1;
      }
      hit = CheckCylinder(3, 2, &vertex_mask, 0x3);
      if (hit != 0) {
        TerI->hit_edge = TERRAIN_HIT_EDGE_3_2;
        collision_found |= 1;
        TerI->shape_adjusted = (surface->normal_flags >> 1) & 1;
      }
      if ((vertex_mask & (1 << 3)) != 0) {
        const i32 vertex_hit = CheckSphere(3);
        if (vertex_hit != 0) {
          collision_found = 1;
          TerI->shape_adjusted = (surface->normal_flags >> 1) & 1;
        }
      }
    }

    if (primary_start >= -TerI->collision_radius) {
      if ((vertex_mask & (1 << 0)) != 0) {
        const i32 vertex_hit = CheckSphere(0);
        if (vertex_hit != 0) {
          collision_found = 1;
          TerI->shape_adjusted = surface->normal_flags & 1;
        }
      }
      if ((vertex_mask & (1 << 1)) != 0) {
        const i32 vertex_hit = CheckSphere(1);
        if (vertex_hit != 0) {
          collision_found = 1;
          TerI->shape_adjusted =
              ((surface->normal_flags >> 1) | surface->normal_flags) & 1;
        }
      }
    }
    if ((vertex_mask & (1 << 2)) != 0) {
      const i32 vertex_hit = CheckSphere(2);
      if (vertex_hit != 0) {
        collision_found = 1;
        TerI->shape_adjusted =
            ((surface->normal_flags >> 1) | surface->normal_flags) & 1;
      }
    }
  }

  if (collision_found != 0) {
    TerI->surface = surface;
  }
  TerI->unclamped_hit_time = TerI->hit_time;
  if (TerI->hit_time < 0.0f) {
    TerI->hit_time = 0.0f;
  }
  return collision_found;
}

// STUB: LEGOBATMAN 0x0056c4a0
i32 HitWallSpline() {
  f32 hit = 0.0f;
  NUVEC normal;
  NUVEC edge;
  f32 temp;
  f32 absolute_x;
  f32 absolute_z;
  i32 i;
  normal.y = 0.0f;
  if (WallSplCount == 0) {
    return hit;
  }
  for (i = 0; i < WallSplCount; i += 2) {
    f32 end_distance;
    f32 start_distance;
    f32 along;
    i32 swept;
    if (!(NuFabs(TerI->position.x - WallSplList[i].position.x) < 64.0f &&
          NuFabs(TerI->position.z - WallSplList[i].position.z) < 64.0f)) {
      continue;
    }
    normal.x = WallSplList[i + 1].position.z - WallSplList[i].position.z;
    normal.z = WallSplList[i].position.x - WallSplList[i + 1].position.x;
    NuVecNorm(&normal, &normal);
    end_distance =
        ((TerI->movement.x + TerI->position.x) - WallSplList[i].position.x) *
            normal.x +
        ((TerI->movement.z + TerI->position.z) - WallSplList[i].position.z) *
            normal.z -
        TerI->collision_radius;
    start_distance = (TerI->position.x - WallSplList[i].position.x) * normal.x +
                     (TerI->position.z - WallSplList[i].position.z) * normal.z -
                     TerI->collision_radius;
    if ((end_distance < 0.0f || start_distance < 0.0f) &&
        start_distance > -TerI->collision_radius) {
      f32 time;
      f32 x;
      f32 z;
      f32 side;
      edge.x = WallSplList[i + 1].position.x - WallSplList[i].position.x;
      edge.z = WallSplList[i + 1].position.z - WallSplList[i].position.z;
      if (start_distance < 0.0f) {
        time = start_distance;
        x = (TerI->position.x - normal.x * start_distance) -
            normal.x * TerI->collision_radius;
        z = (TerI->position.z - normal.z * start_distance) -
            normal.z * TerI->collision_radius;
      } else {
        time = start_distance / (start_distance - end_distance);
        x = (TerI->movement.x * time + TerI->position.x) -
            normal.x * TerI->collision_radius;
        z = (TerI->movement.z * time + TerI->position.z) -
            normal.z * TerI->collision_radius;
      }
      side = (x - WallSplList[i].position.x) * edge.x +
             (z - WallSplList[i].position.z) * edge.z;
      if (side >= -0.00005f) {
        side = -edge.x * (x - WallSplList[i + 1].position.x) -
               (z - WallSplList[i + 1].position.z) * edge.z;
        if (side >= -0.00005f && time < TerI->hit_time) {
          if (start_distance > 0.0f) {
            TerI->hit_type = TERRAIN_HIT_TYPE_FACE;
          } else {
            TerI->hit_type =
                TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_FACE;
          }
          TerI->hit_time = time;
          TerrWallInfo = 1;
          TerI->movement_normal.x = normal.x;
          TerI->movement_normal.y = normal.y;
          TerI->movement_normal.z = normal.z;
          TerI->terrain_group_index = -1;
          TerI->shape_adjusted = 4;
          TerI->surface = NULL;
          TerrWallTab[0] = WallSplList[i].material[0];
          TerrWallTab[1] = WallSplList[i].material[1];
          hit = 1.0f;
        }
      }
    }
    if (!(NuFabs(WallSplList[i].position.x - TerI->position.x) < 64.0f &&
          NuFabs(WallSplList[i].position.z - TerI->position.z) < 64.0f)) {
      continue;
    }
    if (!(((TerI->collision_radius + 0.005f +
            TerI->horizontal_movement_length) *
           (TerI->collision_radius + 0.005f +
            TerI->horizontal_movement_length)) >
          (WallSplList[i].position.x - TerI->position.x) *
                  (WallSplList[i].position.x - TerI->position.x) +
              (WallSplList[i].position.z - TerI->position.z) *
                  (WallSplList[i].position.z - TerI->position.z))) {
      continue;
    }
    edge.x = TerI->movement.x;
    edge.y = 0.0f;
    edge.z = TerI->movement.z;
    NuVecNorm(&edge, &edge);
    along = (WallSplList[i].position.x - TerI->position.x) * edge.x +
            (WallSplList[i].position.z - TerI->position.z) * edge.z;
    swept = 0;
    if (along >= 0.0f) {
      NUVEC closest;
      f32 padded_radius;
      closest.x = edge.x * along + TerI->position.x;
      closest.z = edge.z * along + TerI->position.z;
      padded_radius = TerI->collision_radius + 0.0005f;
      if ((WallSplList[i].position.x - closest.x) *
                  (WallSplList[i].position.x - closest.x) +
              (WallSplList[i].position.z - closest.z) *
                  (WallSplList[i].position.z - closest.z) <=
          padded_radius * padded_radius) {
        f32 side_x = WallSplList[i].position.x - closest.x;
        f32 side_z = WallSplList[i].position.z - closest.z;
        f32 inside = TerI->collision_radius * TerI->collision_radius -
                     side_x * side_x - side_z * side_z;
        f32 distance = along - NuFsqrt(inside);
        if (distance >= -0.0005f &&
            TerI->movement.x * TerI->movement.x +
                    TerI->movement.z * TerI->movement.z >=
                distance * distance) {
          f32 movement_sq = TerI->movement.x * TerI->movement.x +
                            TerI->movement.z * TerI->movement.z;
          f32 time = TerrainDivideNonzeroPC(distance, NuFsqrt(movement_sq));
          if (time < 0.0f) {
            time = 0.0f;
          }
          if (!(TerI->hit_time > time)) {
            continue;
          }
          normal.x =
              edge.x * distance + TerI->position.x - WallSplList[i].position.x;
          normal.z =
              distance * edge.z + TerI->position.z - WallSplList[i].position.z;
          NuVecNorm(&normal, &normal);
          TerI->hit_type = 1;
          TerI->hit_time = time;
          swept = 1;
        }
      }
    }
    if (!swept) {
      f32 distance_sq = (WallSplList[i].position.x - TerI->position.x) *
                            (WallSplList[i].position.x - TerI->position.x) +
                        (WallSplList[i].position.z - TerI->position.z) *
                            (WallSplList[i].position.z - TerI->position.z);
      f32 padded_radius = TerI->collision_radius + 0.0005f;
      if (distance_sq > padded_radius * padded_radius) {
        continue;
      }
      normal.x = TerI->position.x - WallSplList[i].position.x;
      normal.z = TerI->position.z - WallSplList[i].position.z;
      NuVecNorm(&normal, &normal);
      TerI->hit_type = 0x11;
      TerI->hit_time =
          (NuFsqrt(distance_sq) - TerI->collision_radius) - 0.0005f;
    }
    TerrWallInfo = 1;
    TerI->movement_normal.x = normal.x;
    TerI->movement_normal.y = normal.y;
    TerI->movement_normal.z = normal.z;
    TerI->shape_adjusted = 4;
    TerI->terrain_group_index = -1;
    TerI->surface = NULL;
    TerrWallTab[0] = WallSplList[i].material[0];
    TerrWallTab[1] = WallSplList[i].material[1];
    hit = 1.0f;
  }
  TerI->unclamped_hit_time = TerI->hit_time;
  if (TerI->hit_time < 0.0f) {
    TerI->hit_time = 0.0f;
  }
  return hit;
}

// FUNCTION: LEGOBATMAN 0x0056cbb0
i32 HitTerrain(void) {
  f32 primary_start = 0.0f;
  f32 secondary_start = 0.0f;
  f32 secondary_end = 0.0f;
  i16 *scan = (i16 *)TerrOverRideScan;
  f32 radius;
  i32 collision_found;
  f64 horizontal_length;
  i32 sphere_index;

  if (scan == NULL)
    scan = (i16 *)TerI->scan_list_storage;
  radius = TerI->collision_radius;
  collision_found = 0;
  TerI->shape_adjusted = 0;
  TerI->hit_time = 999.9f;
  TerI->hit_type = TERRAIN_HIT_TYPE_NONE;
  TerI->terrain_group_index = -1;
  HitWallSpline();
  horizontal_length = NuFsqrt(TerI->movement.x * TerI->movement.x +
                              TerI->movement.z * TerI->movement.z);
  TerI->horizontal_movement_length = horizontal_length;
  for (;;) {
    while (scan[0] > 0) {
      TERRAIN_GROUP *groups = CurTerr->groups;
      TERRAIN_SHAPE **entry = (TERRAIN_SHAPE **)(scan + 2);
      i32 count;
      TerI->local_start.x = TerI->position.x - groups[scan[1]].origin.x;
      TerI->local_start.y = TerI->position.y - groups[scan[1]].origin.y;
      TerI->local_start.z = TerI->position.z - groups[scan[1]].origin.z;
      TerI->local_end.x =
          TerI->movement.x + TerI->position.x - groups[scan[1]].origin.x;
      TerI->local_end.y =
          TerI->movement.y + TerI->position.y - groups[scan[1]].origin.y;
      TerI->local_end.z =
          TerI->movement.z + TerI->position.z - groups[scan[1]].origin.z;
      for (count = scan[0]; count > 0; --count, ++entry) {
        TERRAIN_SHAPE *surface = *entry;
        i32 crosses_surface = 0;
        f32 primary_end = ((TerI->local_end.y - surface->vectors[0].y) *
                               surface->normals[0].y +
                           (TerI->local_end.x - surface->vectors[0].x) *
                               surface->normals[0].x +
                           (TerI->local_end.z - surface->vectors[0].z) *
                               surface->normals[0].z) -
                          radius - TerI->compare_epsilon;
        if (primary_end < 0.0f) {
          primary_start = ((TerI->local_start.y - surface->vectors[0].y) *
                               surface->normals[0].y +
                           (TerI->local_start.x - surface->vectors[0].x) *
                               surface->normals[0].x +
                           (TerI->local_start.z - surface->vectors[0].z) *
                               surface->normals[0].z) -
                          radius;
          if (primary_start > -radius)
            crosses_surface = 1;
        }
        if (surface->normals[1].y < 65536.0f) {
          secondary_end = ((TerI->local_end.y - surface->vectors[3].y) *
                               surface->normals[1].y +
                           (TerI->local_end.x - surface->vectors[3].x) *
                               surface->normals[1].x +
                           (TerI->local_end.z - surface->vectors[3].z) *
                               surface->normals[1].z) -
                          radius - TerI->compare_epsilon;
          if (secondary_end < 0.0f) {
            secondary_start = ((TerI->local_start.y - surface->vectors[3].y) *
                                   surface->normals[1].y +
                               (TerI->local_start.x - surface->vectors[3].x) *
                                   surface->normals[1].x +
                               (TerI->local_start.z - surface->vectors[3].z) *
                                   surface->normals[1].z) -
                              radius;
            if (secondary_start > -radius)
              crosses_surface = 1;
          }
        }
        if (crosses_surface != 0) {
          i32 hit = HitPoly(primary_start, primary_end, secondary_start,
                            secondary_end, surface);
          if (hit != 0) {
            TerI->terrain_group_index = scan[1];
            collision_found = 1;
            if ((TerI->hit_type & TERRAIN_HIT_TYPE_SECOND_NORMAL) != 0 &&
                (TerI->surface->flags & 0x80) != 0)
              PlatCrush = TerI->surface->material[0] + 1;
          }
        }
      }
      scan = (i16 *)entry;
    }
    if (scan[0] >= 0)
      break;
    do {
      scan += abs(scan[0]) * 2 + 2;
    } while (scan[0] < 0);
  }
  for (sphere_index = 0; sphere_index < curSphereter; ++sphere_index) {
    NUVEC sphere_position = SphereData[sphere_index].position;
    sphere_position.y = TerI->inverse_object_scale * sphere_position.y -
                        TerI->object_scale * TerI->collision_radius;
    DeRotatePoint(&sphere_position);
    collision_found |=
        CheckSphereTer(&sphere_position, SphereData[sphere_index].radius);
  }
  if (TerI->hit_type != TERRAIN_HIT_TYPE_NONE &&
      TerI->terrain_group_index != -1) {
    TERRAIN_GROUP *group = &CurTerr->groups[TerI->terrain_group_index];
    if (group->chunk_type == 1)
      plathitid = group->scene_index;
  }
  TerrOverRideScan = NULL;
  return collision_found;
}

// FUNCTION: LEGOBATMAN 0x0056cf80
i32 HitTerrPoly(TERRAIN_SHAPE *surface, i32 group_index) {
  f32 primary_start = 0.0f;
  f32 secondary_start = 0.0f;
  f32 secondary_end = 0.0f;
  f32 radius = TerI->collision_radius;
  i32 result = 0;
  f64 horizontal_length;
  NUVEC *origin;
  i32 test;
  f32 end_z;
  f32 primary_end;

  TerI->hit_type = result;
  TerI->hit_time = 999.9f;
  horizontal_length = NuFsqrt(TerI->movement.x * TerI->movement.x +
                              TerI->movement.z * TerI->movement.z);
  TerI->horizontal_movement_length = horizontal_length;
  origin = &CurTerr->groups[group_index].origin;
  TerI->local_start.x = TerI->position.x - origin->x;
  test = 0;
  TerI->local_start.y = TerI->position.y - origin->y;
  TerI->local_start.z = TerI->position.z - origin->z;
  TerI->local_end.x = (TerI->position.x + TerI->movement.x) - origin->x;
  TerI->local_end.y = (TerI->position.y + TerI->movement.y) - origin->y;
  end_z = (TerI->position.z + TerI->movement.z) - origin->z;
  TerI->local_end.z = end_z;
  primary_end =
      (((TerI->local_end.x - surface->vectors[0].x) * surface->normals[0].x +
        (TerI->local_end.y - surface->vectors[0].y) * surface->normals[0].y) +
       (end_z - surface->vectors[0].z) * surface->normals[0].z) -
      radius - TerI->compare_epsilon;
  if (primary_end < 0.0f) {
    primary_start =
        ((TerI->local_start.x - surface->vectors[0].x) * surface->normals[0].x +
         (TerI->local_start.y - surface->vectors[0].y) *
             surface->normals[0].y) +
        (TerI->local_start.z - surface->vectors[0].z) * surface->normals[0].z -
        radius;
    if (primary_start > -radius)
      test = 1;
  }
  if (surface->normals[1].y < 65536.0f) {
    secondary_end =
        (((TerI->local_end.x - surface->vectors[3].x) * surface->normals[1].x +
          (TerI->local_end.y - surface->vectors[3].y) * surface->normals[1].y) +
         (end_z - surface->vectors[3].z) * surface->normals[1].z) -
        radius - TerI->compare_epsilon;
    if (secondary_end < 0.0f) {
      secondary_start = ((TerI->local_start.x - surface->vectors[3].x) *
                             surface->normals[1].x +
                         (TerI->local_start.y - surface->vectors[3].y) *
                             surface->normals[1].y) +
                        (TerI->local_start.z - surface->vectors[3].z) *
                            surface->normals[1].z -
                        radius;
      if (secondary_start > -radius)
        test = 1;
    }
  }
  if (test != 0 && HitPoly(primary_start, primary_end, secondary_start,
                           secondary_end, surface)) {
    TerI->terrain_group_index = group_index;
    result = 1;
  }
  return result;
}

void ScanWallSplineTerrain(i32 scan_type, i32 terrain_mask, i32 scan_flags);
void NuVec4MtxTransformVU0x3(NUVEC4 *out, NUVEC4 *in, NUMTX *m);

// The scan box around the query's sweep; returns the scan radius. Scan result
// 1 boxes the swept segment, the others a sphere around the start position.
static __forceinline f32 TerrainComputeScanBounds(f32 *min_x, f32 *min_y,
                                                  f32 *min_z, f32 *max_x,
                                                  f32 *max_y, f32 *max_z) {
  f32 scan_radius;
  switch (TerI->scan_result) {
  default:
    scan_radius = NuFsqrt(TerI->movement.x * TerI->movement.x +
                          TerI->movement.y * TerI->movement.y +
                          TerI->movement.z * TerI->movement.z);
    scan_radius = TerI->collision_radius + 0.1f + scan_radius;
    *max_x = TerI->position.x + 0.05f + scan_radius;
    *max_y = TerI->position.y + 0.05f + TerI->object_scale * scan_radius;
    *max_z = TerI->position.z + 0.05f + scan_radius;
    *min_x = TerI->position.x - 0.05f - scan_radius;
    *min_y = TerI->position.y - 0.05f - TerI->object_scale * scan_radius;
    *min_z = TerI->position.z - 0.05f - scan_radius;
    return scan_radius;
  case 1:
    break;
  }
  if (TerI->movement.x > 0.0f) {
    *min_x = TerI->position.x - 0.02f - TerI->collision_radius;
    *max_x =
        TerI->position.x + TerI->movement.x + 0.02f + TerI->collision_radius;
  } else {
    *min_x =
        TerI->position.x + TerI->movement.x - 0.02f - TerI->collision_radius;
    *max_x = TerI->position.x + 0.02f + TerI->collision_radius;
  }
  if (TerI->movement.y > 0.0f) {
    *min_y = TerI->position.y - 0.02f - TerI->collision_radius;
    *max_y =
        TerI->position.y + TerI->movement.y + 0.02f + TerI->collision_radius;
  } else {
    *min_y =
        TerI->position.y + TerI->movement.y - 0.02f - TerI->collision_radius;
    *max_y = TerI->position.y + 0.02f + TerI->collision_radius;
  }
  if (TerI->movement.z > 0.0f) {
    *min_z = TerI->position.z - 0.02f - TerI->collision_radius;
    *max_z =
        TerI->position.z + TerI->movement.z + 0.02f + TerI->collision_radius;
  } else {
    *min_z =
        TerI->position.z + TerI->movement.z - 0.02f - TerI->collision_radius;
    *max_z = TerI->position.z + 0.02f + TerI->collision_radius;
  }
  return NuFsqrt((*min_x - *max_x) * (*min_x - *max_x) +
                 (*min_y - *max_y) * (*min_y - *max_y) +
                 (*min_z - *max_z) * (*min_z - *max_z));
}

// Closes the open scan group: writes its shape count and group index into the
// header slot and opens the next one.
static __forceinline void TerrainFinishScanGroup(u8 **group_header,
                                                 TERRAIN_SHAPE ***cursor,
                                                 i32 *group_shape_count,
                                                 i32 group_index) {
  if (*group_shape_count != 0) {
    i16 *header = (i16 *)*group_header;
    header[0] = (i16)*group_shape_count;
    header[1] = (i16)group_index;
    *group_header = (u8 *)*cursor;
    *cursor = (TERRAIN_SHAPE **)(*group_header + sizeof(TERRAIN_SHAPE *));
    *group_shape_count = 0;
  }
}

// Appends a candidate shape to the scan list; under a non-unit object scale
// it appends a scaled copy from ScaleTerrain.
#define TERRAIN_STORE_SCAN_SHAPE(source, group)                                \
  if (TerI->object_scale == 1.0f) {                                            \
    *cursor++ = source;                                                        \
    ++group_shape_count;                                                       \
  } else {                                                                     \
    i32 i;                                                                     \
    ScaleTerrain[scaled_shape_count].material[0] = source->material[0];        \
    ScaleTerrain[scaled_shape_count].material[1] = source->material[1];        \
    ScaleTerrain[scaled_shape_count].flags = source->flags;                    \
    ScaleTerrain[scaled_shape_count].normal_flags = source->normal_flags;      \
    for (i = 0; i < 3; i++) {                                                  \
      ScaleTerrain[scaled_shape_count].vectors[i].x = source->vectors[i].x;    \
      ScaleTerrain[scaled_shape_count].vectors[i].z = source->vectors[i].z;    \
      ScaleTerrain[scaled_shape_count].vectors[i].y =                          \
          (source->vectors[i].y + (group)->origin.y) *                         \
              TerI->inverse_object_scale -                                     \
          (group)->origin.y;                                                   \
    }                                                                          \
    if (source->normals[1].y < 65535.0f) {                                     \
      ScaleTerrain[scaled_shape_count].vectors[3].x = source->vectors[3].x;    \
      ScaleTerrain[scaled_shape_count].vectors[3].z = source->vectors[3].z;    \
      ScaleTerrain[scaled_shape_count].vectors[3].y =                          \
          (source->vectors[3].y + (group)->origin.y) *                         \
              TerI->inverse_object_scale -                                     \
          (group)->origin.y;                                                   \
      {                                                                        \
        f32 inverse_length = NuFdiv(                                           \
            1.0f, NuFsqrt(source->normals[1].x * source->normals[1].x +        \
                          source->normals[1].y * source->normals[1].y *        \
                              TerI->object_scale_sq +                          \
                          source->normals[1].z * source->normals[1].z));       \
        ScaleTerrain[scaled_shape_count].normals[1].x =                        \
            source->normals[1].x * inverse_length;                             \
        ScaleTerrain[scaled_shape_count].normals[1].y =                        \
            TerI->object_scale * source->normals[1].y * inverse_length;        \
        ScaleTerrain[scaled_shape_count].normals[1].z =                        \
            source->normals[1].z * inverse_length;                             \
      }                                                                        \
    } else {                                                                   \
      ScaleTerrain[scaled_shape_count].normals[1].y = 65536.0f;                \
    }                                                                          \
    {                                                                          \
      f32 inverse_length =                                                     \
          NuFdiv(1.0f, NuFsqrt(source->normals[0].x * source->normals[0].x +   \
                               source->normals[0].y * source->normals[0].y *   \
                                   TerI->object_scale_sq +                     \
                               source->normals[0].z * source->normals[0].z));  \
      ScaleTerrain[scaled_shape_count].normals[0].x =                          \
          source->normals[0].x * inverse_length;                               \
      ScaleTerrain[scaled_shape_count].normals[0].y =                          \
          TerI->object_scale * source->normals[0].y * inverse_length;          \
      ScaleTerrain[scaled_shape_count].normals[0].z =                          \
          source->normals[0].z * inverse_length;                               \
    }                                                                          \
    *cursor++ = &ScaleTerrain[scaled_shape_count];                             \
    ++group_shape_count;                                                       \
    ++scaled_shape_count;                                                      \
  }

#define WALL_PAIR(idx)                                                         \
  {                                                                            \
    NUVEC *a = &node->points[idx];                                             \
    NUVEC *b = &node->points[(idx) + 1];                                       \
    if (((a->x >= min_x && b->x <= max_x) ||                                   \
         (b->x >= min_x && a->x <= max_x)) &&                                  \
        ((a->z >= min_z && b->z <= max_z) ||                                   \
         (b->z >= min_z && a->z <= max_z)) &&                                  \
        wall_count < 64) {                                                     \
      entry->position = *a;                                                    \
      entry->material[0] = material_low;                                       \
      entry->material[1] = mask;                                               \
      entry->material[2] = 0;                                                  \
      entry->material[3] = 0;                                                  \
      ++entry;                                                                 \
      ++wall_count;                                                            \
      entry->position = *b;                                                    \
      entry->material[0] = material_low;                                       \
      entry->material[1] = mask;                                               \
      entry->material[2] = 0;                                                  \
      entry->material[3] = 0;                                                  \
      ++entry;                                                                 \
      ++wall_count;                                                            \
    }                                                                          \
  }
// STUB: LEGOBATMAN 0x0056d1b0
void ScanWallSplineTerrain(i32 scan_type, i32 terrain_mask, i32 scan_flags) {
  f32 min_x;
  f32 min_y;
  f32 min_z;
  f32 max_x;
  f32 max_y;
  f32 max_z;
  i16 *terminator;
  i32 wall_count;
  TERRAIN_SPATIAL_NODE *node;

  WallSplinesOnly = 0;
  ScaleTerrain = ScaleTerrainT1;
  terminator = (i16 *)TerI->scan_list_storage;
  platinrange = 0;
  TerI->scan_group_index = -1;
  TerrainComputeScanBounds(&min_x, &min_y, &min_z, &max_x, &max_y, &max_z);
  terminator[0] = 0;
  terminator[1] = 0;
  min_x -= 0.02f;
  min_z -= 0.02f;
  max_x += 0.02f;
  max_z += 0.02f;
  wall_count = 0;
  WallSplCount = wall_count;
  for (node = CurTerr->spatial_nodes; node != NULL;
       node = ((TERRAIN_SPATIAL_NODE **)node)[-1]) {
    u8 *material_bytes = (u8 *)&node->material_mask;
    u32 material_low;
    u32 mask;
    i32 first;
    if (material_bytes[1] != 0 && (material_bytes[1] & terrain_mask) == 0)
      continue;
    material_low = material_bytes[0];
    mask = material_bytes[1];
    for (first = 0; first < node->point_count; first += 16) {
      NUVEC *points = node->points + first;
      i32 end;
      TERRAIN_WALL_POINT *entry;
      i32 i;
      if (points[0].y != 2147483648.0f) {
        if (points[1].y >= min_x && max_x >= points[0].y &&
            points[3].y >= min_z && max_z >= points[2].y) {
          end = first + 16;
          if (end > node->point_count)
            end = node->point_count;
        } else {
          end = 0;
        }
      } else {
        end = node->point_count;
      }
      entry = WallSplList + wall_count;
      i = first;
      for (; i <= end - 4; i += 4) {
        WALL_PAIR(i)
        WALL_PAIR(i + 1)
        WALL_PAIR(i + 2)
        WALL_PAIR(i + 3)
      }
      for (; i < end; ++i) {
        WALL_PAIR(i)
      }
      WallSplCount = wall_count;
    }
  }
  TerrOverRideScan = NULL;
}

// Fills TerI's scan list with the shapes near the query's sweep: static
// cells, pickup instances, then platforms (rotating ones transformed into
// ScaleTerrain), and finally the wall splines.
// STUB: LEGOBATMAN 0x0056d8d0
void ScanTerrain(i32 scan_type, i32 terrain_mask, i32 scan_flags) {
  i32 scaled_shape_count = 0;
  u8 *group_header;
  TERRAIN_SHAPE **cursor;
  u8 *limit;
  i32 group_shape_count;
  TERRAIN_GROUP *terrain_groups;
  f32 min_x;
  f32 min_y;
  f32 min_z;
  f32 max_x;
  f32 max_y;
  f32 max_z;
  f32 scan_radius;
  i32 cell_index;
  i32 pick_index;
  i16 *terminator;
  i32 wall_count;
  TERRAIN_SPATIAL_NODE *node;
  NUVEC4 vertices[4];

  if (WallSplinesOnly != 0) {
    ScanWallSplineTerrain(scan_type, terrain_mask, scan_flags);
    return;
  }

  ScaleTerrain = ScaleTerrainT1;
  platinrange = 0;
  TerI->scan_group_index = -1;

  group_header = TerI->scan_list_storage;
  cursor = (TERRAIN_SHAPE **)(group_header + sizeof(TERRAIN_SHAPE *));
  limit = TerI->scan_list_storage + sizeof(TerI->scan_list_storage) - 12;
  group_shape_count = 0;

  terrain_groups = CurTerr->groups;
  scan_radius =
      TerrainComputeScanBounds(&min_x, &min_y, &min_z, &max_x, &max_y, &max_z);
  if (TerI->object_scale > 1.0f)
    scan_radius += (TerI->object_scale - 1.0) * TerI->collision_radius;

  for (cell_index = 0; cell_index < CurTerr->used_cell_count; ++cell_index) {
    TERRAIN_CELL *cell = &CurTerr->cells[cell_index];
    i16 *group_indices;
    i32 cell_group;
    if (!(max_x >= cell->min_x && max_z >= cell->min_z &&
          min_x <= cell->max_x && min_z <= cell->max_z))
      continue;

    group_indices = CurTerr->group_indices + cell->first_group;
    for (cell_group = 0; cell_group < cell->group_count;
         ++cell_group, ++group_indices) {
      i32 group_index = *group_indices;
      TERRAIN_GROUP *group = &terrain_groups[group_index];
      f32 group_max_x;
      f32 group_max_y;
      f32 group_max_z;
      f32 group_min_x;
      f32 group_min_y;
      f32 group_min_z;
      TERRAIN_SHAPE_BATCH *batch;
      if (!(max_x >= group->bounds_min.x && max_y >= group->bounds_min.y &&
            max_z >= group->bounds_min.z && min_x <= group->bounds_max.x &&
            min_y < group->bounds_max.y && min_z < group->bounds_max.z) ||
          group->chunk_type == -1)
        continue;

      group_max_x = max_x - group->origin.x;
      group_max_y = max_y - group->origin.y;
      group_max_z = max_z - group->origin.z;
      group_min_x = min_x - group->origin.x;
      group_min_y = min_y - group->origin.y;
      group_min_z = min_z - group->origin.z;

      if (group->scene_index < 0)
        TerrainSkinAllocate(group);

      batch = group->data;
      while (batch->marker >= 0) {
        TERRAIN_SHAPE *shapes = (TERRAIN_SHAPE *)(batch + 1);
        i32 shape_count = batch->shape_count;
        if (group_max_x >= batch->min_x && group_min_x < batch->max_x &&
            group_max_z >= batch->min_z && group_min_z < batch->max_z) {
          TERRAIN_SHAPE *candidate = shapes;
          i32 remaining;
          for (remaining = shape_count; remaining > 0;
               --remaining, ++candidate) {
            TERRAIN_SHAPE *shape;
            if (!(group_max_x >= candidate->min_x &&
                  group_min_x < candidate->max_x &&
                  group_max_z >= candidate->min_z &&
                  group_min_z < candidate->max_z &&
                  group_max_y >= candidate->min_y &&
                  group_min_y < candidate->max_y) ||
                (u8 *)cursor >= limit)
              continue;
            if (candidate->material[1] != 0 &&
                (candidate->material[1] & terrain_mask) == 0)
              continue;
            if ((candidate->flags & scan_flags) == 0x40)
              continue;

            shape = candidate;
            TERRAIN_STORE_SCAN_SHAPE(shape, group);
          }
        }
        batch = (TERRAIN_SHAPE_BATCH *)(shapes + shape_count);
      }
      TerrainFinishScanGroup(&group_header, &cursor, &group_shape_count,
                             group_index);
    }
  }

  if (curPickInst != 0) {
    for (pick_index = 0; pick_index < curPickInst; ++pick_index) {
      i32 group_index = CurTerr->max_groups + pick_index;
      TERRAIN_GROUP *group = &terrain_groups[group_index];
      f32 local_max_x = max_x - group->origin.x;
      f32 local_max_y = max_y - group->origin.y;
      f32 local_max_z = max_z - group->origin.z;
      f32 local_min_x = min_x - group->origin.x;
      f32 local_min_y = min_y - group->origin.y;
      f32 local_min_z = min_z - group->origin.z;
      TERRAIN_SHAPE_BATCH *batch;
      if (!(local_max_x >= group->bounds_min.x &&
            local_max_y >= group->bounds_min.y &&
            local_max_z >= group->bounds_min.z &&
            local_min_x <= group->bounds_max.x &&
            local_min_y < group->bounds_max.y &&
            local_min_z < group->bounds_max.z) ||
          group->chunk_type == -1)
        continue;

      batch = group->data;
      while (batch->marker >= 0) {
        TERRAIN_SHAPE *shapes = (TERRAIN_SHAPE *)(batch + 1);
        i32 shape_count = batch->shape_count;
        if (local_max_x >= batch->min_x && local_min_x < batch->max_x &&
            local_max_z >= batch->min_z && local_min_z < batch->max_z) {
          TERRAIN_SHAPE *candidate = shapes;
          i32 remaining;
          for (remaining = shape_count; remaining > 0;
               --remaining, ++candidate) {
            TERRAIN_SHAPE *shape;
            if (!(local_max_x >= candidate->min_x &&
                  local_min_x < candidate->max_x &&
                  local_max_z >= candidate->min_z &&
                  local_min_z < candidate->max_z &&
                  local_max_y >= candidate->min_y &&
                  local_min_y < candidate->max_y) ||
                (u8 *)cursor >= limit)
              continue;
            if (candidate->material[1] != 0 &&
                (candidate->material[1] & terrain_mask) == 0)
              continue;
            if ((candidate->flags & scan_flags) == 0x40)
              continue;

            shape = candidate;
            TERRAIN_STORE_SCAN_SHAPE(shape, group);
          }
        }
        batch = (TERRAIN_SHAPE_BATCH *)(shapes + shape_count);
      }
      TerrainFinishScanGroup(&group_header, &cursor, &group_shape_count,
                             CurTerr->max_groups + pick_index);
    }
  }
  TerI->scan_list = group_header;
  min_x -= 0.05f;
  max_x += 0.05f;
  min_y -= 0.05f;
  max_y += 0.05f;
  min_z -= 0.05f;
  max_z += 0.05f;
  if (scan_type != 0) {
    i16 *groups;
    i32 count;
    i32 i;
    if (min_x > CurTerr->platform_query_min_x &&
        CurTerr->platform_query_max_x > max_x &&
        min_z > CurTerr->platform_query_min_z &&
        CurTerr->platform_query_max_z > max_z) {
      groups = CurTerr->active_platform_groups;
      count = CurTerr->active_platform_count;
    } else {
      TERRAIN_CELL *cell = &CurTerr->cells[256];
      groups = CurTerr->group_indices + cell->first_group;
      count = cell->group_count;
    }
    for (i = 0; i < count; ++i, ++groups) {
      i32 platform_group_index = *groups;
      TERRAIN_GROUP *group = &terrain_groups[platform_group_index];
      TERRAIN_PLATFORM *platform;
      f32 local_min_x;
      f32 local_min_y;
      f32 local_min_z;
      f32 local_max_x;
      f32 local_max_y;
      f32 local_max_z;
      if (group->origin.x - group->radius > max_x ||
          group->origin.x + group->radius < min_x ||
          group->origin.z - group->radius > max_z ||
          group->origin.z + group->radius < min_z)
        continue;
      platform = &CurTerr->platforms[group->scene_index];
      if (platform->instance_flags != NULL) {
        u32 visible_mask = platform->display_list_backed ? 2 : 1;
        if ((*platform->instance_flags & visible_mask) == 0)
          continue;
      }
      if (platform->scene_object != NULL) {
        if (CurTerr->platforms[group->scene_index].scene_object->m30 >
            CurTerr->platforms[group->scene_index].previous_matrix.m30) {
          local_min_x = min_x - group->origin.x;
          local_max_x =
              (CurTerr->platforms[group->scene_index].scene_object->m30 -
               CurTerr->platforms[group->scene_index].previous_matrix.m30) +
              max_x - group->origin.x;
        } else {
          local_max_x = max_x - group->origin.x;
          local_min_x =
              (CurTerr->platforms[group->scene_index].scene_object->m30 -
               CurTerr->platforms[group->scene_index].previous_matrix.m30) +
              min_x - group->origin.x;
        }
        if (CurTerr->platforms[group->scene_index].scene_object->m31 >
            CurTerr->platforms[group->scene_index].previous_matrix.m31) {
          local_min_y = min_y - group->origin.y;
          local_max_y =
              (CurTerr->platforms[group->scene_index].scene_object->m31 -
               CurTerr->platforms[group->scene_index].previous_matrix.m31) +
              max_y - group->origin.y;
        } else {
          local_max_y = max_y - group->origin.y;
          local_min_y =
              (CurTerr->platforms[group->scene_index].scene_object->m31 -
               CurTerr->platforms[group->scene_index].previous_matrix.m31) +
              min_y - group->origin.y;
        }
        if (CurTerr->platforms[group->scene_index].scene_object->m32 >
            CurTerr->platforms[group->scene_index].previous_matrix.m32) {
          local_min_z = min_z - group->origin.z;
          local_max_z =
              (CurTerr->platforms[group->scene_index].scene_object->m32 -
               CurTerr->platforms[group->scene_index].previous_matrix.m32) +
              max_z - group->origin.z;
        } else {
          local_max_z = max_z - group->origin.z;
          local_min_z =
              (CurTerr->platforms[group->scene_index].scene_object->m32 -
               CurTerr->platforms[group->scene_index].previous_matrix.m32) +
              min_z - group->origin.z;
        }
      } else {
        local_max_x = max_x - group->origin.x;
        local_min_x = min_x - group->origin.x;
        local_max_y = max_y - group->origin.y;
        local_min_y = min_y - group->origin.y;
        local_max_z = max_z - group->origin.z;
        local_min_z = min_z - group->origin.z;
      }
      if (platform->rotating) {
        f32 y;
        f32 x;
        f32 z;
        f32 reach;
        f32 distance_sq;
        TERRAIN_SHAPE_BATCH *batch;
        if (group->chunk_type == -1)
          continue;
        y = (min_y + max_y) * 0.5f - group->origin.y;
        x = (max_x + min_x) * 0.5f - group->origin.x;
        z = (max_z + min_z) * 0.5f - group->origin.z;
        reach = group->radius + scan_radius;
        distance_sq = x * x + y * y + z * z;
        if (!(reach * reach > distance_sq))
          continue;
        batch = group->data;
        while (batch->marker >= 0) {
          TERRAIN_SHAPE *shapes = (TERRAIN_SHAPE *)(batch + 1);
          i32 shape_count = batch->shape_count;
          TERRAIN_SHAPE *shape = shapes;
          i32 remaining;
          for (remaining = shape_count; remaining > 0; --remaining, ++shape) {
            if ((u8 *)cursor >= limit)
              continue;
            if (shape->material[1] != 0 &&
                (shape->material[1] & terrain_mask) == 0)
              continue;
            if ((shape->flags & scan_flags) == 0x40)
              continue;

            vertices[0].x = shape->vectors[0].x;
            vertices[0].y = shape->vectors[0].y;
            vertices[0].z = shape->vectors[0].z;
            vertices[0].w = 0.0f;
            vertices[1].x = shape->vectors[1].x;
            vertices[1].y = shape->vectors[1].y;
            vertices[1].z = shape->vectors[1].z;
            vertices[1].w = 0.0f;
            vertices[2].x = shape->vectors[2].x;
            vertices[2].y = shape->vectors[2].y;
            vertices[2].z = shape->vectors[2].z;
            vertices[2].w = 0.0f;
            NuVec4MtxTransformVU0x3(
                vertices, vertices,
                CurTerr->platforms[group->scene_index].scene_object);
            if (shape->normals[1].y < 65535.0f) {
              vertices[3].x = shape->vectors[3].x;
              vertices[3].y = shape->vectors[3].y;
              vertices[3].z = shape->vectors[3].z;
              vertices[3].w = 0.0f;
              NuVec4MtxTransformVU0(
                  &vertices[3], &vertices[3],
                  CurTerr->platforms[group->scene_index].scene_object);
            } else {
              vertices[3] = vertices[2];
            }
            if (!(vertices[0].x > local_min_x || vertices[1].x > local_min_x ||
                  vertices[2].x > local_min_x || vertices[3].x > local_min_x))
              continue;
            if (!(vertices[0].x < local_max_x || vertices[1].x < local_max_x ||
                  vertices[2].x < local_max_x || vertices[3].x < local_max_x))
              continue;
            if (!(vertices[0].z > local_min_z || vertices[1].z > local_min_z ||
                  vertices[2].z > local_min_z || vertices[3].z > local_min_z))
              continue;
            if (!(vertices[0].z < local_max_z || vertices[1].z < local_max_z ||
                  vertices[2].z < local_max_z || vertices[3].z < local_max_z))
              continue;
            ScaleTerrain[scaled_shape_count].material[0] = shape->material[0];
            ScaleTerrain[scaled_shape_count].material[1] = shape->material[1];
            ScaleTerrain[scaled_shape_count].flags = shape->flags;
            ScaleTerrain[scaled_shape_count].normal_flags = shape->normal_flags;
            platinrange = 1;
            ScaleTerrain[scaled_shape_count].vectors[0].x = vertices[0].x;
            ScaleTerrain[scaled_shape_count].vectors[0].z = vertices[0].z;
            ScaleTerrain[scaled_shape_count].vectors[0].y =
                (vertices[0].y + group->origin.y) * TerI->inverse_object_scale -
                group->origin.y;
            ScaleTerrain[scaled_shape_count].vectors[1].x = vertices[1].x;
            ScaleTerrain[scaled_shape_count].vectors[1].z = vertices[1].z;
            ScaleTerrain[scaled_shape_count].vectors[1].y =
                (vertices[1].y + group->origin.y) * TerI->inverse_object_scale -
                group->origin.y;
            ScaleTerrain[scaled_shape_count].vectors[2].x = vertices[2].x;
            ScaleTerrain[scaled_shape_count].vectors[2].z = vertices[2].z;
            ScaleTerrain[scaled_shape_count].vectors[2].y =
                (vertices[2].y + group->origin.y) * TerI->inverse_object_scale -
                group->origin.y;
            if (shape->normals[1].y < 65535.0f) {
              ScaleTerrain[scaled_shape_count].vectors[3].x = vertices[3].x;
              ScaleTerrain[scaled_shape_count].vectors[3].z = vertices[3].z;
              ScaleTerrain[scaled_shape_count].vectors[3].y =
                  (vertices[3].y + group->origin.y) *
                      TerI->inverse_object_scale -
                  group->origin.y;
              vertices[0].x = ScaleTerrain[scaled_shape_count].vectors[1].x -
                              ScaleTerrain[scaled_shape_count].vectors[3].x;
              vertices[0].y = ScaleTerrain[scaled_shape_count].vectors[1].y -
                              ScaleTerrain[scaled_shape_count].vectors[3].y;
              vertices[0].z = ScaleTerrain[scaled_shape_count].vectors[1].z -
                              ScaleTerrain[scaled_shape_count].vectors[3].z;
              vertices[1].x = ScaleTerrain[scaled_shape_count].vectors[2].x -
                              ScaleTerrain[scaled_shape_count].vectors[3].x;
              vertices[1].y = ScaleTerrain[scaled_shape_count].vectors[2].y -
                              ScaleTerrain[scaled_shape_count].vectors[3].y;
              vertices[1].z = ScaleTerrain[scaled_shape_count].vectors[2].z -
                              ScaleTerrain[scaled_shape_count].vectors[3].z;
              {
                NUVEC cross;
                cross.x = vertices[0].y * vertices[1].z -
                          vertices[0].z * vertices[1].y;
                cross.y = vertices[0].z * vertices[1].x -
                          vertices[1].z * vertices[0].x;
                cross.z = vertices[0].x * vertices[1].y -
                          vertices[1].x * vertices[0].y;
                ScaleTerrain[scaled_shape_count].normals[1] = cross;
              }
              {
                f32 inverse = NuFdiv(
                    1.0f,
                    NuFsqrt(ScaleTerrain[scaled_shape_count].normals[1].x *
                                ScaleTerrain[scaled_shape_count].normals[1].x +
                            ScaleTerrain[scaled_shape_count].normals[1].y *
                                ScaleTerrain[scaled_shape_count].normals[1].y +
                            ScaleTerrain[scaled_shape_count].normals[1].z *
                                ScaleTerrain[scaled_shape_count].normals[1].z));
                ScaleTerrain[scaled_shape_count].normals[1].x *= inverse;
                ScaleTerrain[scaled_shape_count].normals[1].y *= inverse;
                ScaleTerrain[scaled_shape_count].normals[1].z *= inverse;
              }
            } else {
              ScaleTerrain[scaled_shape_count].normals[1].y = 65536.0f;
            }
            {
              f32 length;
              f32 inverse;
              vertices[0].x = ScaleTerrain[scaled_shape_count].vectors[2].x -
                              ScaleTerrain[scaled_shape_count].vectors[0].x;
              vertices[0].y = ScaleTerrain[scaled_shape_count].vectors[2].y -
                              ScaleTerrain[scaled_shape_count].vectors[0].y;
              vertices[0].z = ScaleTerrain[scaled_shape_count].vectors[2].z -
                              ScaleTerrain[scaled_shape_count].vectors[0].z;
              vertices[1].x = ScaleTerrain[scaled_shape_count].vectors[1].x -
                              ScaleTerrain[scaled_shape_count].vectors[0].x;
              vertices[1].y = ScaleTerrain[scaled_shape_count].vectors[1].y -
                              ScaleTerrain[scaled_shape_count].vectors[0].y;
              vertices[1].z = ScaleTerrain[scaled_shape_count].vectors[1].z -
                              ScaleTerrain[scaled_shape_count].vectors[0].z;
              {
                NUVEC cross;
                cross.x = vertices[0].y * vertices[1].z -
                          vertices[0].z * vertices[1].y;
                cross.y = vertices[0].z * vertices[1].x -
                          vertices[1].z * vertices[0].x;
                cross.z = vertices[0].x * vertices[1].y -
                          vertices[1].x * vertices[0].y;
                ScaleTerrain[scaled_shape_count].normals[0] = cross;
              }
              length =
                  NuFsqrt(ScaleTerrain[scaled_shape_count].normals[0].x *
                              ScaleTerrain[scaled_shape_count].normals[0].x +
                          ScaleTerrain[scaled_shape_count].normals[0].y *
                              ScaleTerrain[scaled_shape_count].normals[0].y +
                          ScaleTerrain[scaled_shape_count].normals[0].z *
                              ScaleTerrain[scaled_shape_count].normals[0].z);
              inverse = length == 0.0f ? 0.0f : 1.0f / length;
              ScaleTerrain[scaled_shape_count].normals[0].x *= inverse;
              ScaleTerrain[scaled_shape_count].normals[0].y *= inverse;
              ScaleTerrain[scaled_shape_count].normals[0].z *= inverse;
            }
            *cursor++ = &ScaleTerrain[scaled_shape_count];
            ++group_shape_count;
            ++scaled_shape_count;
          }
          batch = (TERRAIN_SHAPE_BATCH *)(shapes + shape_count);
        }
      } else {
        TERRAIN_SHAPE_BATCH *batch;
        if (!(local_max_x >= group->bounds_min.x &&
              local_max_y >= group->bounds_min.y &&
              local_max_z >= group->bounds_min.z &&
              local_min_x <= group->bounds_max.x &&
              local_min_y < group->bounds_max.y &&
              local_min_z < group->bounds_max.z) ||
            group->chunk_type == -1)
          continue;
        batch = group->data;
        while (batch->marker >= 0) {
          TERRAIN_SHAPE *shapes = (TERRAIN_SHAPE *)(batch + 1);
          i32 shape_count = batch->shape_count;
          if (local_max_x >= batch->min_x && local_min_x < batch->max_x &&
              local_max_z >= batch->min_z && local_min_z < batch->max_z) {
            TERRAIN_SHAPE *candidate = shapes;
            i32 remaining;
            for (remaining = shape_count; remaining > 0;
                 --remaining, ++candidate) {
              TERRAIN_SHAPE *shape;
              if (!(local_max_x >= candidate->min_x &&
                    local_min_x < candidate->max_x &&
                    local_max_z >= candidate->min_z &&
                    local_min_z < candidate->max_z &&
                    local_max_y >= candidate->min_y &&
                    local_min_y < candidate->max_y) ||
                  (u8 *)cursor >= limit)
                continue;
              if (candidate->material[1] != 0 &&
                  (candidate->material[1] & terrain_mask) == 0)
                continue;
              if ((candidate->flags & scan_flags) == 0x40)
                continue;

              platinrange = 1;
              shape = candidate;
              TERRAIN_STORE_SCAN_SHAPE(shape, group);
            }
          }
          batch = (TERRAIN_SHAPE_BATCH *)(shapes + shape_count);
        }
      }
      TerrainFinishScanGroup(&group_header, &cursor, &group_shape_count,
                             platform_group_index);
    }
  }

  terminator = (i16 *)group_header;
  terminator[0] = 0;
  terminator[1] = 0;
  wall_count = 0;
  min_x -= 0.02f;
  min_z -= 0.02f;
  node = CurTerr->spatial_nodes;
  WallSplCount = wall_count;
  max_x += 0.02f;
  max_z += 0.02f;
  if (IgnoreWallSplines != 0) {
    IgnoreWallSplines = 0;
  } else {
    for (; node != NULL; node = ((TERRAIN_SPATIAL_NODE **)node)[-1]) {
      u8 *material_bytes = (u8 *)&node->material_mask;
      u32 material_low;
      u32 mask;
      i32 first;
      if (material_bytes[1] != 0 && (material_bytes[1] & terrain_mask) == 0)
        continue;
      material_low = material_bytes[0];
      mask = material_bytes[1];
      for (first = 0; first < node->point_count; first += 16) {
        NUVEC *points = node->points + first;
        i32 end;
        TERRAIN_WALL_POINT *entry;
        i32 i;
        if (points[0].y != 2147483648.0f) {
          if (points[1].y >= min_x && max_x >= points[0].y &&
              points[3].y >= min_z && max_z >= points[2].y) {
            end = first + 16;
            if (end > node->point_count)
              end = node->point_count;
          } else {
            end = 0;
          }
        } else {
          end = node->point_count;
        }
        entry = WallSplList + wall_count;
        i = first;
        while (i < end) {
          NUVEC *a = &node->points[i];
          NUVEC *b = &node->points[i + 1];
          ++i;
          if (!((a->x >= min_x && b->x < max_x) ||
                (b->x >= min_x && a->x <= max_x)))
            continue;
          if (!((a->z >= min_z && b->z < max_z) ||
                (b->z >= min_z && a->z <= max_z)))
            continue;
          if (wall_count < 64) {
            entry->position = *a;
            entry->material[0] = material_low;
            entry->material[1] = mask;
            entry->material[2] = 0;
            entry->material[3] = 0;
            ++entry;
            ++wall_count;
            entry->position = *b;
            entry->material[0] = material_low;
            entry->material[1] = mask;
            entry->material[2] = 0;
            entry->material[3] = 0;
            ++entry;
            ++wall_count;
          }
        }
      }
    }
    WallSplCount = wall_count;
  }
  TerrOverRideScan = NULL;
}

// Stores each run's x/z bounds in the y of its first four points. `first`
// never advances, so with 3+ points this never returns (as in the exe).
// FUNCTION: LEGOBATMAN 0x0056f610
void TerrainScanWallSpline(TERRAIN_SPATIAL_NODE *node) {
  u32 first = 0;
  while ((node->point_count - 3) >= (i32)first) {
    NUVEC minimum;
    NUVEC maximum;
    i32 count = 16;
    i32 i;
    if (node->point_count + 1 < count)
      count = node->point_count + 1;
    maximum = node->points[first];
    minimum = maximum;
    for (i = 1; i < count; ++i) {
      if (node->points[first + i].x < minimum.x)
        minimum.x = node->points[first + i].x;
      if (node->points[first + i].z < minimum.z)
        minimum.z = node->points[first + i].z;
      if (node->points[first + i].x > maximum.x)
        maximum.x = node->points[first + i].x;
      if (node->points[first + i].z > maximum.z)
        maximum.z = node->points[first + i].z;
    }
    node->points[first].y = minimum.x;
    node->points[first + 1].y = maximum.x;
    node->points[first + 2].y = minimum.z;
    node->points[first + 3].y = maximum.z;
  }
  if (first < (u32)(node->point_count + 1))
    node->points[first].y = 2147483648.0f;
}

// FUNCTION: LEGOBATMAN 0x0056f8c0
void TerrainAddWallSpline(void *node, TERRSET *terrain) {
  ((void **)node)[-1] = terrain->spatial_nodes;
  terrain->spatial_nodes = node;
}

// FUNCTION: LEGOBATMAN 0x0056f8e0
void TerrainRemoveWallSpline(void *node, TERRSET *terrain) {
  void *previous;
  void *next;
  if (terrain == NULL)
    return;
  previous = terrain->spatial_nodes;
  if (previous == NULL)
    return;
  if (previous == node) {
    terrain->spatial_nodes = ((void **)node)[-1];
    return;
  }
  next = previous;
  do {
    previous = next;
    next = ((void **)previous)[-1];
    if (next == node) {
      ((void **)previous)[-1] = ((void **)node)[-1];
      return;
    }
  } while (next != NULL);
}

// FUNCTION: LEGOBATMAN 0x0056f920
void FullDeflect(NUVEC *normal, NUVEC *movement, NUVEC *result) {
  f32 deflection = (-movement->y * normal->y) + (-movement->x * normal->x) +
                   (-movement->z * normal->z) + 0.0003f;
  result->x = normal->x * deflection + movement->x;
  result->y = normal->y * deflection + movement->y;
  result->z = normal->z * deflection + movement->z;
}

// FUNCTION: LEGOBATMAN 0x0056f980
void FullDeflectSmallY(NUVEC *normal, NUVEC *movement, NUVEC *result) {
  f32 deflection = (-movement->y * normal->y) + (-movement->x * normal->x) +
                   (-movement->z * normal->z) + 0.0003f;
  result->x = normal->x * deflection + movement->x;
  result->y = normal->y * deflection * TerrWallDeflectYScale + movement->y;
  result->z = normal->z * deflection + movement->z;
}

// FUNCTION: LEGOBATMAN 0x0056f9e0
i32 FullDeflectTest(NUVEC *normal, NUVEC *movement, NUVEC *result) {
  f32 deflection = (-movement->y * normal->y) + (-movement->x * normal->x) +
                   (-movement->z * normal->z) + 0.0003f;
  result->x = normal->x * deflection + movement->x;
  result->y = normal->y * deflection + movement->y;
  result->z = normal->z * deflection + movement->z;
  return deflection > 0.0f;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0056fa50
void FullDeflectSize(NUVEC *normal, NUVEC *movement, NUVEC *result) {
  const f32 reverse_x = -movement->x;
  const f32 reverse_y = -movement->y;
  const f32 reverse_z = -movement->z;
  f32 deflection =
      reverse_y * normal->y + reverse_x * normal->x + reverse_z * normal->z;
  f32 original_length = (movement->z * movement->z) +
                        (movement->y * movement->y + movement->x * movement->x);
  f32 deflected_length;
  original_length = NuFsqrt(original_length);
  result->x = (normal->x * deflection) + movement->x;
  result->y = (normal->y * deflection) + movement->y;
  result->z = (normal->z * deflection) + movement->z;
  deflected_length = NuFsqrt(result->x * result->x + result->y * result->y +
                             result->z * result->z);
  if (deflected_length != 0.0f) {
    f32 scale = (original_length * 0.75) / deflected_length + 0.25;
    result->x *= scale;
    result->y *= scale;
    result->z *= scale;
  }
}

// FUNCTION: LEGOBATMAN 0x0056fb50
void FullReflect(NUVEC *normal, NUVEC *movement, NUVEC *result) {
  f32 reflection = (-movement->y * normal->y) + (-movement->x * normal->x) +
                   (-movement->z * normal->z);
  result->x = normal->x * reflection * 2.0f + movement->x;
  result->y = normal->y * reflection * 2.0f + movement->y;
  result->z = normal->z * reflection * 2.0f + movement->z;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0056fbb0
void FullReflectTest(NUVEC *normal, NUVEC *movement, NUVEC *result) {
  const f32 reverse_x = -movement->x;
  const f32 reverse_y = -movement->y;
  const f32 reverse_z = -movement->z;
  f32 deflection =
      reverse_y * normal->y + reverse_x * normal->x + reverse_z * normal->z;
  f32 original_length = movement->y * movement->y + movement->x * movement->x +
                        movement->z * movement->z;
  f32 deflected_length;
  original_length = NuFsqrt(original_length);
  result->x = (normal->x * deflection) * 2.0 + movement->x;
  result->y = (normal->y * deflection) * 2.0 + movement->y;
  result->z = (normal->z * deflection) * 2.0 + movement->z;
  deflected_length = NuFsqrt(result->x * result->x + result->y * result->y +
                             result->z * result->z);
  if (deflected_length != 0.0f) {
    f32 scale = original_length / deflected_length;
    result->x *= scale;
    result->y *= scale;
    result->z *= scale;
  }
}

// FUNCTION: LEGOBATMAN 0x0056fcb0
void NewTerrStoreAnyInfo(void) {
  TerrainQuery_s *query = TerI;
  if (query->surface == NULL || query->terrain_group_index == -1)
    return;
  if (query->surface->material[0] != 0)
    TerrPolyInfo.material[0] = query->surface->material[0];
  if (query->surface->material[1] != 0)
    TerrPolyInfo.material[1] = query->surface->material[1];
  if (query->surface->flags != 0)
    TerrPolyInfo.flags = query->surface->flags;
  if (query->surface->normal_flags != 0)
    TerrPolyInfo.normal_flags = query->surface->normal_flags;
}

// FUNCTION: LEGOBATMAN 0x0056fd10
void TerrainMoveImpactData(void) {
  TerrainQuery_s *query = TerI;
  switch (query->hit_type) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
    if (query->terrain_group_index != -1) {
      NewTerrStoreAnyInfo();
      TerrPoly = &TerrPolyInfo;
      TerrPolyObj = query->terrain_group_index;
    }
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0056fd80
void TerrainImpactNorm(void) {
  TerrainQuery_s *query;
  f32 normal_length;
  f32 inverse_normal_length;

  TerrainMoveImpactData();
  query = TerI;
  switch (query->hit_type) {
  case 4:
  case 0x14:
    terrhitflags |= 4;
  case 2:
  case 3:
  case 0x12:
  case 0x13:
    RotateVec(&query->movement_normal, &query->movement_normal);
    if ((query->hit_type & 0x10) == 0) {
      TerI->movement_normal.x *= TerI->inverse_collision_radius;
      TerI->movement_normal.y *= TerI->inverse_collision_radius;
      TerI->movement_normal.z *= TerI->inverse_collision_radius;
    }
  case 1:
  case 0x11:
    if (query->object_scale == 1.0f) {
      query->impact_normal.x = query->movement_normal.x;
      query->impact_normal.y = query->movement_normal.y;
      query->impact_normal.z = query->movement_normal.z;
      return;
    }
    normal_length =
        NuFsqrt(query->movement_normal.x * query->movement_normal.x +
                query->movement_normal.y * query->movement_normal.y *
                    query->inverse_object_scale_sq +
                query->movement_normal.z * query->movement_normal.z);
    if (normal_length != 0.0f)
      inverse_normal_length = 1.0f / normal_length;
    else
      inverse_normal_length = 0.0f;
    query = TerI;
    query->impact_normal.x = query->movement_normal.x * inverse_normal_length;
    query->impact_normal.y = query->movement_normal.y *
                             query->inverse_object_scale *
                             inverse_normal_length;
    query->impact_normal.z = query->movement_normal.z * inverse_normal_length;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0056fef0
void RayImpact(NUVEC *movement) {
  TerrainMoveImpactData();
  switch (TerI->hit_type) {
  case 1:
  case 2:
  case 3:
  case 4: {
    f32 time = TerI->hit_time - TerI->separation_epsilon;
    TerI->hit_time = time;
    if (time < 0.0f)
      TerI->hit_time = 0.0f;
    movement->x = TerI->movement.x * TerI->hit_time;
    movement->y = TerI->movement.y * TerI->hit_time;
    movement->z = TerI->movement.z * TerI->hit_time;
    break;
  }
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
    movement->x = 0.0f;
    movement->y = 0.0f;
    movement->z = 0.0f;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0056ffb0
void PlatformConnect(char *track_id, NUVEC *position_delta,
                     NUVEC *movement_delta, i32 platform_index) {
  if (CurTrackInfo != NULL) {
    CurTrackInfo->flags |= 1;
    CurTrackInfo->platform_index = (i16)platform_index;
    CurTrackInfo->platform_contact_state = 4;
  } else {
    CurTrackInfo = AllocTerrId();
    if (CurTrackInfo != NULL) {
      CurTrackInfo->id = track_id;
      CurTrackInfo->flags |= 1;
      CurTrackInfo->platform_index = (i16)platform_index;
      CurTrackInfo->platform_contact_state = 4;
      position_delta->y = 0.0f;
      movement_delta->y = 0.0f;
    }
  }
  castnum = CurTerr->platforms[platform_index].terrain_group_index;
}

// FUNCTION: LEGOBATMAN 0x00570050
void TerrainWallAng(f32 value) { wallover = value; }

// parked (no annotation): 0x00570060
// does not compile yet: TerrainQuery_s view lacks fields; platform flag/track
// enums
#if 0
void TerrainImpact(NUVEC *position, NUVEC *movement, u8 *hit_flags) {
  f32 walkable_normal_y = 0.0f;
  TERRAIN_TRACK_SLOT *track;
  TerrainQuery_s *query;
  TerrainMoveImpactData();

  query = TerI;
  if (query->hit_type != TERRAIN_HIT_TYPE_NONE) {
    TERRAIN_SHAPE *surface = query->surface;
    if (surface != NULL) {
      walkable_normal_y = query->movement_normal.x * surface->normals[0].x +
                          query->movement_normal.y * surface->normals[0].y +
                          query->movement_normal.z * surface->normals[0].z;
    } else {
      walkable_normal_y = 0.707f;
    }

    if ((query->terrain_group_index != -1 &&
         CurTerr->groups[query->terrain_group_index].chunk_type ==
             TERRAIN_CHUNK_GROUP_SECONDARY)) {
      if ((query->hit_type & TERRAIN_HIT_TYPE_CLASS_MASK) >
              TERRAIN_HIT_TYPE_FACE &&
          walkable_normal_y < (f64)0.95f) {
        walkable_normal_y = 0.98f;
      } else {
        walkable_normal_y = 0.707f;
      }
    } else if (query->shape_adjusted != 0) {
      walkable_normal_y = 1.1f;
    } else {
      walkable_normal_y = -1.1f;
    }

    if (query->terrain_group_index >= 0 &&
        (surface->normal_flags & TERRAIN_SURFACE_CLASS_MASK) ==
            TERRAIN_SURFACE_CLASS_WALL_OVERRIDE) {
      query->position.x += query->movement_normal.x * (f64)0.0015f;
      query->position.z += query->movement_normal.z * (f64)0.0015f;
      walkable_normal_y = 1.1f;
    }
    if (wallover != 0.0f) {
      walkable_normal_y = wallover;
    }
  }

  switch (query->hit_type) {
  case TERRAIN_HIT_TYPE_NONE:
    hit_flags[0] = 0;
    position->x = query->movement.x + query->position.x;
    position->y =
        (query->movement.y + query->position.y) * query->object_scale -
        query->collision_radius * query->object_scale;
    position->z = query->movement.z + query->position.z;
    query->flags &= ~TERRAIN_QUERY_FLAG_PREVIOUS_NORMAL;
    break;
  case TERRAIN_HIT_TYPE_CYLINDER:
  case TERRAIN_HIT_TYPE_VERTEX:
  case TERRAIN_HIT_TYPE_SPHERE:
    if (!(query->terrain_group_index >= 0 &&
          (query->surface->normal_flags & TERRAIN_SURFACE_CLASS_MASK) ==
              TERRAIN_SURFACE_CLASS_WALL_OVERRIDE)) {
      walkable_normal_y = 0.707f;
    }
    // Fall through to the shared first-normal response.
  case TERRAIN_HIT_TYPE_FACE: {
    f64 travelled_x;
    f64 travelled_y;
    f64 travelled_z;
    query->hit_time -= query->separation_epsilon;
    if (query->hit_time < 0.0f) {
      query->hit_time = 0.0f;
    }

    travelled_x = query->movement.x * query->hit_time;
    query->position.x += travelled_x;
    travelled_y = query->movement.y * query->hit_time;
    query->position.y += travelled_y;
    travelled_z = query->movement.z * query->hit_time;
    query->position.z += travelled_z;
    query->movement.x -= travelled_x;
    query->movement.y -= travelled_y;
    query->movement.z -= travelled_z;

    if (query->impact_normal.y < walkable_normal_y) {
      hit_flags[0] = 0;
      terrhitflags |= TERRAIN_IMPACT_RESULT_WALL;
      if (!(query->terrain_group_index != -1 &&
            CurTerr->groups[query->terrain_group_index].chunk_type ==
                TERRAIN_CHUNK_GROUP_SECONDARY)) {
        terrhitflags |= TERRAIN_IMPACT_RESULT_STATIC_WALL;
      }

      query->position.x += query->movement_normal.x * (f64)0.0006f;
      query->position.z += query->movement_normal.z * (f64)0.0006f;
      query->movement.x += query->movement_normal.x * (f64)0.0006f;
      query->movement.z += query->movement_normal.z * (f64)0.0006f;
      movement->x += query->movement_normal.x * (f64)0.0009f;
      movement->z += query->movement_normal.z * (f64)0.0009f;

      FullDeflect(&query->movement_normal, &query->movement, &query->movement);
      FullDeflectSmallY(&query->impact_normal, movement, movement);

      track = CurTrackInfo;
      if (track == NULL) {
        track = AllocTerrId();
        CurTrackInfo = track;
        track->id = query->hit_flags;
        track->flags = TERRAIN_TRACK_FLAG_NONE;
        track->platform_index = 0;
        track->platform_contact_state = TERRAIN_TRACK_CONTACT_NONE;
      }
      track->wall_contact_state = TERRAIN_TRACK_CONTACT_ACTIVE;
      track->impact_normal = query->impact_normal;
      TerrWallNorm = query->impact_normal;
    } else {
      FullDeflect(&query->movement_normal, &query->movement, &query->movement);
      FullDeflect(&query->impact_normal, movement, movement);

      terrhitflags |= TERRAIN_IMPACT_RESULT_GROUND;
      hit_flags[0] = 1;
      hit_flags[1] = 1;
      query->position.y += query->movement_normal.y * (f64)0.0003f;

      if ((query->terrain_group_index != -1 &&
           CurTerr->groups[query->terrain_group_index].chunk_type ==
               TERRAIN_CHUNK_GROUP_SECONDARY)) {
        TERRAIN_PLATFORM_FLAG_COLLIDE D;
        CurTerr
            ->platforms[CurTerr->groups[query->terrain_group_index].scene_index]
            .flags |=
      }
    }
    query->flags &= ~TERRAIN_QUERY_FLAG_PREVIOUS_NORMAL;
    break;
  }
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_CYLINDER:
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_VERTEX:
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_SPHERE:
    walkable_normal_y = 0.707f;
    // Fall through to the shared second-normal response.
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_FACE: {
    NUVEC response_normal = query->movement_normal;
    if ((query->flags & TERRAIN_QUERY_FLAG_PREVIOUS_NORMAL) != 0) {
      if (response_normal.x * query->previous_movement_normal.x +
              response_normal.y * query->previous_movement_normal.y +
              response_normal.z * query->previous_movement_normal.z <
          0.0) {
        NUVEC corrected_normal;
        FullDeflect(&response_normal, &query->previous_movement_normal,
                    &corrected_normal);
        f32 correction_alignment = corrected_normal.x * response_normal.x +
                                   corrected_normal.y * response_normal.y +
                                   corrected_normal.z * response_normal.z;
        if (correction_alignment > 0.25f) {
          response_normal.x = corrected_normal.x / correction_alignment;
          response_normal.y = corrected_normal.y / correction_alignment;
          response_normal.z = corrected_normal.z / correction_alignment;
        }
      }
    }

    if (query->impact_normal.y < walkable_normal_y) {
      f64 contact_push = (f64)0.0035f - query->unclamped_hit_time * (f64)1.05f;
      f64 movement_push;
      query->position.x += response_normal.x * contact_push;
      query->position.y += response_normal.y * contact_push;
      query->position.z += response_normal.z * contact_push;
      movement_push = (f64)0.0035f - query->unclamped_hit_time * (f64)0.35f;
      query->movement.x += response_normal.x * movement_push;
      query->movement.y += response_normal.y * movement_push;
      query->movement.z += response_normal.z * movement_push;
      hit_flags[0] = 1;

      FullDeflect(&response_normal, &query->movement, &query->movement);
      FullDeflectSmallY(&query->impact_normal, movement, movement);

      track = CurTrackInfo;
      if (track == NULL) {
        track = AllocTerrId();
        CurTrackInfo = track;
        track->id = query->hit_flags;
        track->flags = TERRAIN_TRACK_FLAG_NONE;
        track->platform_index = 0;
        track->platform_contact_state = TERRAIN_TRACK_CONTACT_NONE;
      }
      track->wall_contact_state = TERRAIN_TRACK_CONTACT_ACTIVE;
      track->impact_normal = query->impact_normal;
    } else {
      f64 contact_push;
      contact_push = (f64)0.0035f - query->unclamped_hit_time * (f64)1.05f;
      query->position.x += response_normal.x * contact_push;
      query->position.y += response_normal.y * contact_push;
      query->position.z += response_normal.z * contact_push;
      query->position.y += response_normal.y * (f64)0.01f;
      query->movement.y += response_normal.y * (f64)0.01f;

      FullDeflect(&response_normal, &query->movement, &query->movement);
      FullDeflect(&query->impact_normal, movement, movement);
    }
    query->flags |= TERRAIN_QUERY_FLAG_PREVIOUS_NORMAL;
    query->previous_movement_normal = query->movement_normal;
    break;
  }
  }

  if (query->hit_type != TERRAIN_HIT_TYPE_NONE &&
      query->hit_type < TERRAIN_HIT_TYPE_SECOND_NORMAL &&
      (query->terrain_group_index != -1 &&
       CurTerr->groups[query->terrain_group_index].chunk_type ==
           TERRAIN_CHUNK_GROUP_SECONDARY) &&
      query->impact_normal.y >= walkable_normal_y) {
    PlatformConnect(((char *)(query->hit_flags)), &query->movement, movement,
                    CurTerr->groups[query->terrain_group_index].scene_index);
  }

  if (TerImpactData != NULL && *TerImpactDataCount < TerImpactDataMax &&
      query->hit_type != TERRAIN_HIT_TYPE_NONE) {
    TERRAIN_IMPACT_RECORD *records = ((TERRAIN_IMPACT_RECORD *)(TerImpactData));
    i32 *count = TerImpactDataCount;
    records[*count].position.x =
        query->position.x - query->movement_normal.x * query->collision_radius;
    records[*count].position.y =
        (query->position.y -
         query->movement_normal.y * query->collision_radius) *
        query->object_scale;
    records[*count].position.z =
        query->position.z - query->movement_normal.z * query->collision_radius;
    records[*count].normal = query->movement_normal;
    if (query->surface != NULL) {
      records[*count].material[0] = query->surface->material[0];
      records[*count].material[1] = query->surface->material[1];
      records[*count].flags = query->surface->flags;
      records[*count].normal_flags = query->surface->normal_flags;
    } else if (TerrWallInfo != 0) {
      records[*count].material[0] = TerrWallTab[0];
      records[*count].material[1] = TerrWallTab[1];
      records[*count].flags = 0;
      records[*count].normal_flags = 0;
    }
    ++*count;
  }
}
#endif

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005708d0
i32 TerrainImpactPlatform(unsigned char *hit_flags) {
  TerrainMoveImpactData();

  switch (TerI->hit_type) {
  case TERRAIN_HIT_TYPE_NONE:
    hit_flags[0] = 0;
    TerI->position.x += TerI->movement.x;
    TerI->position.y += TerI->movement.y;
    TerI->position.z += TerI->movement.z;
    return 0;
  case TERRAIN_HIT_TYPE_FACE:
  case TERRAIN_HIT_TYPE_CYLINDER:
  case TERRAIN_HIT_TYPE_VERTEX:
  case TERRAIN_HIT_TYPE_SPHERE:
    TerI->hit_time -= TerI->separation_epsilon;
    if (TerI->hit_time < 0.0f) {
      TerI->hit_time = 0.0f;
    }

    TerI->position.x += TerI->movement.x * TerI->hit_time;
    TerI->position.y += TerI->movement.y * TerI->hit_time;
    TerI->position.z += TerI->movement.z * TerI->hit_time;

    if (TerI->impact_normal.y < 0.707f) {
      hit_flags[0] = 0;
      return 0;
    }

    hit_flags[0] = 1;
    hit_flags[1] = 1;
    TerI->position.y += TerI->movement_normal.y * 0.004f;
    return 0;
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_FACE:
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_CYLINDER:
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_VERTEX:
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_SPHERE:
    return 1;
  }
  return 1;
}

// STUB: LEGOBATMAN 0x005709f0
i32 TerrainPlatformMoveCheck(NUVEC *position, NUVEC *normal, i32 platform_index,
                             i32 resolve_impact, i32 keep_embedded_disabled) {
  i32 group_index = CurTerr->platforms[platform_index].terrain_group_index;
  i16 *entry = ((i16 *)(TerI->scan_list));
  f32 saved_unclamped_time;
  f32 saved_time;
  i16 saved_scan_group;
  NUVEC saved_movement_normal;
  NUVEC saved_impact_normal;
  u16 saved_hit_type;
  TERRAIN_SHAPE *saved_surface;
  i16 saved_group;
  NUVEC saved_movement;
  while (entry[0] > 0) {
    if (entry[1] == group_index) {
      entry[0] = ((i16)(-abs(entry[0])));
    }
    entry += abs(entry[0]) * 2 + 2;
  }
  if (position->y > TerI->position.y &&
      position->y < TerI->position.y + (f64)0.01f) {
    TerI->position.y = position->y;
  }
  saved_time = TerI->hit_time;
  saved_movement = TerI->movement;
  saved_group = TerI->terrain_group_index;
  saved_unclamped_time = TerI->unclamped_hit_time;
  saved_hit_type = TerI->hit_type;
  saved_surface = TerI->surface;
  saved_scan_group = TerI->scan_group_index;
  saved_movement_normal = TerI->movement_normal;
  saved_impact_normal = TerI->impact_normal;
  TerI->movement.x = position->x - TerI->position.x;
  TerI->movement.y = position->y - TerI->position.y;
  TerI->movement.z = position->z - TerI->position.z;
  DerotateMovementVector();
  HitTerrain();
  if (resolve_impact != 0 && TerI->hit_type != TERRAIN_HIT_TYPE_NONE) {
    TerrainImpactNorm();
    TerrainImpactPlatform(TerI->hit_flags);
    if (normal != NULL) {
      *normal = TerI->movement_normal;
    }
    *position = TerI->position;
  }
  TerI->hit_time = saved_time;
  TerI->unclamped_hit_time = saved_unclamped_time;
  TerI->movement = saved_movement;
  TerI->terrain_group_index = saved_group;
  TerI->surface = saved_surface;
  TerI->scan_group_index = saved_scan_group;
  TerI->movement_normal = saved_movement_normal;
  TerI->impact_normal = saved_impact_normal;
  entry = ((i16 *)(TerI->scan_list));
  if (TerI->hit_type < TERRAIN_HIT_TYPE_SECOND_NORMAL ||
      keep_embedded_disabled == 0) {
    while (entry[0] != 0) {
      if (entry[1] == group_index) {
        entry[0] = ((i16)(abs(entry[0])));
      }
      entry += abs(entry[0]) * 2 + 2;
    }
  }
  if (TerI->hit_type != TERRAIN_HIT_TYPE_NONE) {
    TerI->hit_type = ((u8)(saved_hit_type));
    return 0;
  }
  TerI->hit_type = ((u8)(saved_hit_type));
  return 1;
}

// parked (no annotation): 0x00570c80
// does not compile yet: saga-pc body does not compile: needs
// tertype->TERRAIN_SHAPE field renames (vertices->vectors, packed_metadata),
// tertempmat/tertempvec4 statics, platform flags bitfields; not yet adapted
#if 0
i32 TerrainPlatformEmbedded(NUVEC *movement_delta) {
  i32 transformed_count = 0;
  TerrainQuery_s *old_query = TerI;
  i32 platform_index =
      CurTerr->groups[old_query->terrain_group_index].scene_index;
  i32 saved_sphere;
  TerrainQuery_s *new_query;
  NUVEC4 *vertices;
  TERRAIN_SHAPE **cursor;
  i16 *header;
  i32 count;
  TERRAIN_GROUP *group;
  TERRAIN_SKIN_STREAM *batch;
  u8 flags[2];
  f32 start_y;
  if (CurTerr->platforms[platform_index].scene_object == NULL) {
    return 1;
  }
  if (CurTerr->platforms[platform_index].previous_matrix.m30 ==
          CurTerr->platforms[platform_index].scene_object->m30 &&
      CurTerr->platforms[platform_index].previous_matrix.m31 ==
          CurTerr->platforms[platform_index].scene_object->m31 &&
      CurTerr->platforms[platform_index].previous_matrix.m32 ==
          CurTerr->platforms[platform_index].scene_object->m32) {
    if (!(CurTerr->platforms[platform_index].flags &
          TERRAIN_PLATFORM_FLAG_ROTATING)) {
      return 1;
    }
    if (CurTerr->platforms[platform_index].previous_matrix.m00 ==
            CurTerr->platforms[platform_index].scene_object->m00 &&
        CurTerr->platforms[platform_index].previous_matrix.m01 ==
            CurTerr->platforms[platform_index].scene_object->m01 &&
        CurTerr->platforms[platform_index].previous_matrix.m02 ==
            CurTerr->platforms[platform_index].scene_object->m02 &&
        CurTerr->platforms[platform_index].previous_matrix.m10 ==
            CurTerr->platforms[platform_index].scene_object->m10 &&
        CurTerr->platforms[platform_index].previous_matrix.m11 ==
            CurTerr->platforms[platform_index].scene_object->m11 &&
        CurTerr->platforms[platform_index].previous_matrix.m12 ==
            CurTerr->platforms[platform_index].scene_object->m12 &&
        CurTerr->platforms[platform_index].previous_matrix.m20 ==
            CurTerr->platforms[platform_index].scene_object->m20 &&
        CurTerr->platforms[platform_index].previous_matrix.m21 ==
            CurTerr->platforms[platform_index].scene_object->m21 &&
        CurTerr->platforms[platform_index].previous_matrix.m22 ==
            CurTerr->platforms[platform_index].scene_object->m22) {
      return 1;
    }
  }
  saved_sphere = curSphereter;
  curSphereter = 0;
  ScaleTerrain = ((TERRAIN_SHAPE *)(ScaleTerrainT2));
  new_query = ((TerrainQuery_s *)(NuScratchAlloc32(sizeof(TerrainQuery_s))));
  TerI = new_query;
  vertices = ((NUVEC4 *)((((u32)(NuScratchAlloc32(0xd0))) + 31) & ~15u));
  TerI->collision_radius = old_query->collision_radius;
  TerI->object_scale = old_query->object_scale;
  TerI->inverse_object_scale_sq = old_query->inverse_object_scale_sq;
  TerI->inverse_collision_radius = old_query->inverse_collision_radius;
  TerI->separation_epsilon = old_query->separation_epsilon;
  TerI->inverse_object_scale = old_query->inverse_object_scale;
  TerI->compare_epsilon = old_query->compare_epsilon;
  TerI->collision_radius_sq = old_query->collision_radius_sq;
  TerI->object_scale_sq = old_query->object_scale_sq;
  TerI->object_index = old_query->object_index;
  TerI->hit_flags = old_query->hit_flags;
  TerI->scan_result = old_query->scan_result;
  TerI->radius = old_query->radius;
  TerI->movement.x = (CurTerr->platforms[platform_index].previous_matrix.m30 -
                      CurTerr->platforms[platform_index].scene_object->m30) *
                     (f64)1.73f;
  TerI->movement.y = (CurTerr->platforms[platform_index].previous_matrix.m31 -
                      CurTerr->platforms[platform_index].scene_object->m31) *
                     (f64)1.73f * TerI->inverse_object_scale;
  TerI->movement.z = (CurTerr->platforms[platform_index].previous_matrix.m32 -
                      CurTerr->platforms[platform_index].scene_object->m32) *
                     (f64)1.73f;
  if (CurTerr->platforms[platform_index].flags &
      TERRAIN_PLATFORM_FLAG_ROTATING) {
    NuMtxInvRSS(&tertempmat,
                &CurTerr->platforms[platform_index].previous_matrix);
    tertempvec4.x = old_query->position.x -
                    CurTerr->platforms[platform_index].previous_matrix.m30;
    tertempvec4.y =
        (old_query->position.y - TerI->collision_radius) * TerI->object_scale -
        CurTerr->platforms[platform_index].previous_matrix.m31;
    tertempvec4.z = old_query->position.z -
                    CurTerr->platforms[platform_index].previous_matrix.m32;
    tertempvec4.w = 1.0f;
    NuVec4MtxTransformVU0(&tertempvec4, &tertempvec4, &tertempmat);
    NuVec4MtxTransformVU0(&tertempvec4, &tertempvec4,
                          CurTerr->platforms[platform_index].scene_object);
    TerI->movement.x = (old_query->position.x - tertempvec4.x) * (f64)1.3f;
    TerI->movement.y =
        (old_query->position.y - (TerI->inverse_object_scale * tertempvec4.y +
                                  TerI->collision_radius)) *
        (f64)1.3f;
    TerI->movement.z = (old_query->position.z - tertempvec4.z) * (f64)1.3f;
  }
  cursor = ((TERRAIN_SHAPE **)(TerI->scan_list_storage + 4));
  header = ((i16 *)(TerI->scan_list_storage));
  TerI->movement.x -= old_query->movement_normal.x * (f64)0.01f;
  TerI->movement.y -= old_query->movement_normal.y * (f64)0.01f;
  TerI->movement.z -= old_query->movement_normal.z * (f64)0.01f;
  TerI->position.x = old_query->position.x - TerI->movement.x * (f64)0.91f;
  TerI->position.y = old_query->position.y - TerI->movement.y * (f64)0.91f;
  TerI->position.z = old_query->position.z - TerI->movement.z * (f64)0.91f;

  count = 0;
  group = &CurTerr->groups[old_query->terrain_group_index];
  batch = group->data;
  if (TerI->object_scale == 1.0f) {
    if (CurTerr->platforms[platform_index].flags &
        TERRAIN_PLATFORM_FLAG_ROTATING) {
      while (batch->header.kind >= 0) {
        TERRAIN_SHAPE *source = batch->polygons;
        i32 remaining;
        for (remaining = batch->header.count; remaining > 0;
             --remaining, ++source) {
          f32 length;
          f32 inverse;
          if (source->material[1] != 0) {
            continue;
          }
          TERRAIN_LOAD_VERTEX(vertices[0], source->vectors[0]);
          TERRAIN_LOAD_VERTEX(vertices[1], source->vectors[1]);
          TERRAIN_LOAD_VERTEX(vertices[2], source->vectors[2]);
          NuVec4MtxTransformVU0x3(vertices, vertices,
                                  TERRAIN_GROUP_MATRIX(group));
          if (source->normals[1].y < 65535.0) {
            TERRAIN_LOAD_VERTEX(vertices[3], source->vectors[3]);
            NuVec4MtxTransformVU0(&vertices[3], &vertices[3],
                                  TERRAIN_GROUP_MATRIX(group));
          } else {
            vertices[3] = vertices[2];
          }
          ScaleTerrain[transformed_count].packed_metadata =
              source->packed_metadata;
          TERRAIN_STORE_VERTEX(ScaleTerrain[transformed_count].vertices[0],
                               vertices[0]);
          TERRAIN_STORE_VERTEX(ScaleTerrain[transformed_count].vertices[1],
                               vertices[1]);
          TERRAIN_STORE_VERTEX(ScaleTerrain[transformed_count].vertices[2],
                               vertices[2]);
          if (source->normals[1].y < 65535.0) {
            f32 length;
            f32 inverse;
            TERRAIN_STORE_VERTEX(ScaleTerrain[transformed_count].vertices[3],
                                 vertices[3]);
            vertices[0].x = ScaleTerrain[transformed_count].vertices[1].x -
                            ScaleTerrain[transformed_count].vertices[3].x;
            vertices[0].y = ScaleTerrain[transformed_count].vertices[1].y -
                            ScaleTerrain[transformed_count].vertices[3].y;
            vertices[0].z = ScaleTerrain[transformed_count].vertices[1].z -
                            ScaleTerrain[transformed_count].vertices[3].z;
            vertices[1].x = ScaleTerrain[transformed_count].vertices[2].x -
                            ScaleTerrain[transformed_count].vertices[3].x;
            vertices[1].y = ScaleTerrain[transformed_count].vertices[2].y -
                            ScaleTerrain[transformed_count].vertices[3].y;
            vertices[1].z = ScaleTerrain[transformed_count].vertices[2].z -
                            ScaleTerrain[transformed_count].vertices[3].z;
            {
              NUVEC4 *edge_a = &vertices[0];
              NUVEC4 *edge_b = &vertices[1];
              NUVEC cross;
              cross.x = edge_b->z * edge_a->y - edge_b->y * edge_a->z;
              cross.y = edge_b->x * edge_a->z - edge_b->z * edge_a->x;
              cross.z = edge_a->x * edge_b->y - edge_b->x * edge_a->y;
              ScaleTerrain[transformed_count].normals[1] = cross;
            }
            length = NuFsqrt(ScaleTerrain[transformed_count].normals[1].x *
                                 ScaleTerrain[transformed_count].normals[1].x +
                             ScaleTerrain[transformed_count].normals[1].y *
                                 ScaleTerrain[transformed_count].normals[1].y +
                             ScaleTerrain[transformed_count].normals[1].z *
                                 ScaleTerrain[transformed_count].normals[1].z);
            inverse = 0.0f != length ? 1.0f / length : 0.0f;
            ScaleTerrain[transformed_count].normals[1].x *= inverse;
            ScaleTerrain[transformed_count].normals[1].y *= inverse;
            ScaleTerrain[transformed_count].normals[1].z *= inverse;
          } else {
            ScaleTerrain[transformed_count].normals[1].y = 65536.0f;
          }
          vertices[0].x = ScaleTerrain[transformed_count].vertices[2].x -
                          ScaleTerrain[transformed_count].vertices[0].x;
          vertices[0].y = ScaleTerrain[transformed_count].vertices[2].y -
                          ScaleTerrain[transformed_count].vertices[0].y;
          vertices[0].z = ScaleTerrain[transformed_count].vertices[2].z -
                          ScaleTerrain[transformed_count].vertices[0].z;
          vertices[1].x = ScaleTerrain[transformed_count].vertices[1].x -
                          ScaleTerrain[transformed_count].vertices[0].x;
          vertices[1].y = ScaleTerrain[transformed_count].vertices[1].y -
                          ScaleTerrain[transformed_count].vertices[0].y;
          vertices[1].z = ScaleTerrain[transformed_count].vertices[1].z -
                          ScaleTerrain[transformed_count].vertices[0].z;
          {
            NUVEC4 *edge_a = &vertices[0];
            NUVEC4 *edge_b = &vertices[1];
            NUVEC cross;
            cross.x = edge_b->z * edge_a->y - edge_b->y * edge_a->z;
            cross.y = edge_b->x * edge_a->z - edge_b->z * edge_a->x;
            cross.z = edge_a->x * edge_b->y - edge_b->x * edge_a->y;
            ScaleTerrain[transformed_count].normals[0] = cross;
          }
          length = NuFsqrt(ScaleTerrain[transformed_count].normals[0].x *
                               ScaleTerrain[transformed_count].normals[0].x +
                           ScaleTerrain[transformed_count].normals[0].y *
                               ScaleTerrain[transformed_count].normals[0].y +
                           ScaleTerrain[transformed_count].normals[0].z *
                               ScaleTerrain[transformed_count].normals[0].z);
          inverse = 0.0f == length ? 0.0f : 1.0f / length;
          ScaleTerrain[transformed_count].normals[0].x *= inverse;
          ScaleTerrain[transformed_count].normals[0].y *= inverse;
          ScaleTerrain[transformed_count].normals[0].z *= inverse;
          *cursor++ = &ScaleTerrain[transformed_count];
          ++count;
          ++transformed_count;
        }
        batch = ((TERRAIN_SKIN_STREAM *)(source));
      }
    } else {
      while (batch->header.kind >= 0) {
        TERRAIN_SHAPE *source = batch->polygons;
        i32 remaining;
        for (remaining = batch->header.count; remaining > 0;
             --remaining, ++source) {
          if (source->material[1] != 0) {
            continue;
          }
          *cursor++ = source;
          ++count;
        }
        batch = ((TERRAIN_SKIN_STREAM *)(source));
      }
    }
  } else if (CurTerr->platforms[platform_index].flags &
             TERRAIN_PLATFORM_FLAG_ROTATING) {
    while (batch->header.kind >= 0) {
      TERRAIN_SHAPE *source = batch->polygons;
      i32 remaining;
      for (remaining = batch->header.count; remaining > 0;
           --remaining, ++source) {
        f32 length;
        f32 inverse;
        if (source->material[1] != 0) {
          continue;
        }
        TERRAIN_LOAD_VERTEX(vertices[0], source->vectors[0]);
        TERRAIN_LOAD_VERTEX(vertices[1], source->vectors[1]);
        TERRAIN_LOAD_VERTEX(vertices[2], source->vectors[2]);
        NuVec4MtxTransformVU0x3(vertices, vertices,
                                TERRAIN_GROUP_MATRIX(group));
        if (source->normals[1].y < 65535.0) {
          TERRAIN_LOAD_VERTEX(vertices[3], source->vectors[3]);
          NuVec4MtxTransformVU0(&vertices[3], &vertices[3],
                                TERRAIN_GROUP_MATRIX(group));
        } else {
          vertices[3] = vertices[2];
        }
        ScaleTerrain[transformed_count].packed_metadata =
            source->packed_metadata;
        ScaleTerrain[transformed_count].vertices[0].x = vertices[0].x;
        ScaleTerrain[transformed_count].vertices[0].z = vertices[0].z;
        ScaleTerrain[transformed_count].vertices[0].y =
            (vertices[0].y + group->origin.y) * TerI->inverse_object_scale -
            group->origin.y;
        ScaleTerrain[transformed_count].vertices[1].x = vertices[1].x;
        ScaleTerrain[transformed_count].vertices[1].z = vertices[1].z;
        ScaleTerrain[transformed_count].vertices[1].y =
            (vertices[1].y + group->origin.y) * TerI->inverse_object_scale -
            group->origin.y;
        ScaleTerrain[transformed_count].vertices[2].x = vertices[2].x;
        ScaleTerrain[transformed_count].vertices[2].z = vertices[2].z;
        ScaleTerrain[transformed_count].vertices[2].y =
            (vertices[2].y + group->origin.y) * TerI->inverse_object_scale -
            group->origin.y;
        if (source->normals[1].y < 65535.0) {
          f32 length;
          f32 inverse;
          ScaleTerrain[transformed_count].vertices[3].x = vertices[3].x;
          ScaleTerrain[transformed_count].vertices[3].z = vertices[3].z;
          ScaleTerrain[transformed_count].vertices[3].y =
              (vertices[3].y + group->origin.y) * TerI->inverse_object_scale -
              group->origin.y;
          vertices[0].x = ScaleTerrain[transformed_count].vertices[1].x -
                          ScaleTerrain[transformed_count].vertices[3].x;
          vertices[0].y = ScaleTerrain[transformed_count].vertices[1].y -
                          ScaleTerrain[transformed_count].vertices[3].y;
          vertices[0].z = ScaleTerrain[transformed_count].vertices[1].z -
                          ScaleTerrain[transformed_count].vertices[3].z;
          vertices[1].x = ScaleTerrain[transformed_count].vertices[2].x -
                          ScaleTerrain[transformed_count].vertices[3].x;
          vertices[1].y = ScaleTerrain[transformed_count].vertices[2].y -
                          ScaleTerrain[transformed_count].vertices[3].y;
          vertices[1].z = ScaleTerrain[transformed_count].vertices[2].z -
                          ScaleTerrain[transformed_count].vertices[3].z;
          {
            NUVEC4 *edge_a = &vertices[0];
            NUVEC4 *edge_b = &vertices[1];
            NUVEC cross;
            cross.x = edge_a->y * edge_b->z - edge_a->z * edge_b->y;
            cross.y = edge_b->x * edge_a->z - edge_b->z * edge_a->x;
            cross.z = edge_a->x * edge_b->y - edge_b->x * edge_a->y;
            ScaleTerrain[transformed_count].normals[1] = cross;
          }
          length = NuFsqrt((ScaleTerrain[transformed_count].normals[1].z *
                            ScaleTerrain[transformed_count].normals[1].z) +
                           (ScaleTerrain[transformed_count].normals[1].x *
                                ScaleTerrain[transformed_count].normals[1].x +
                            ScaleTerrain[transformed_count].normals[1].y *
                                ScaleTerrain[transformed_count].normals[1].y));
          inverse = length != 0.0f ? 1.0f / length : 0.0f;
          ScaleTerrain[transformed_count].normals[1].x *= inverse;
          ScaleTerrain[transformed_count].normals[1].y *= inverse;
          ScaleTerrain[transformed_count].normals[1].z *= inverse;
        } else {
          ScaleTerrain[transformed_count].normals[1].y = 65536.0f;
        }
        vertices[0].x = ScaleTerrain[transformed_count].vertices[2].x -
                        ScaleTerrain[transformed_count].vertices[0].x;
        vertices[0].y = ScaleTerrain[transformed_count].vertices[2].y -
                        ScaleTerrain[transformed_count].vertices[0].y;
        vertices[0].z = ScaleTerrain[transformed_count].vertices[2].z -
                        ScaleTerrain[transformed_count].vertices[0].z;
        vertices[1].x = ScaleTerrain[transformed_count].vertices[1].x -
                        ScaleTerrain[transformed_count].vertices[0].x;
        vertices[1].y = ScaleTerrain[transformed_count].vertices[1].y -
                        ScaleTerrain[transformed_count].vertices[0].y;
        vertices[1].z = ScaleTerrain[transformed_count].vertices[1].z -
                        ScaleTerrain[transformed_count].vertices[0].z;
        {
          NUVEC4 *edge_a = &vertices[0];
          NUVEC4 *edge_b = &vertices[1];
          NUVEC cross;
          cross.x = edge_b->z * edge_a->y - edge_b->y * edge_a->z;
          cross.y = edge_b->x * edge_a->z - edge_b->z * edge_a->x;
          cross.z = edge_a->x * edge_b->y - edge_b->x * edge_a->y;
          ScaleTerrain[transformed_count].normals[0] = cross;
        }
        length = NuFsqrt(ScaleTerrain[transformed_count].normals[0].x *
                             ScaleTerrain[transformed_count].normals[0].x +
                         ScaleTerrain[transformed_count].normals[0].y *
                             ScaleTerrain[transformed_count].normals[0].y +
                         ScaleTerrain[transformed_count].normals[0].z *
                             ScaleTerrain[transformed_count].normals[0].z);
        inverse = 0.0f == length ? 0.0f : 1.0f / length;
        ScaleTerrain[transformed_count].normals[0].x =
            inverse * ScaleTerrain[transformed_count].normals[0].x;
        ScaleTerrain[transformed_count].normals[0].y =
            inverse * ScaleTerrain[transformed_count].normals[0].y;
        ScaleTerrain[transformed_count].normals[0].z =
            inverse * ScaleTerrain[transformed_count].normals[0].z;
        *cursor++ = &ScaleTerrain[transformed_count];
        ++count;
        ++transformed_count;
      }
      batch = ((TERRAIN_SKIN_STREAM *)(source));
    }
  } else {
    while (batch->header.kind >= 0) {
      TERRAIN_SHAPE *source = batch->polygons;
      i32 remaining;
      for (remaining = batch->header.count; remaining > 0;
           --remaining, ++source) {
        f32 length;
        f32 inverse;
        if (source->material[1] != 0) {
          continue;
        }
        ScaleTerrain[transformed_count].packed_metadata =
            source->packed_metadata;
        ScaleTerrain[transformed_count].vertices[0].x = source->vectors[0].x;
        ScaleTerrain[transformed_count].vertices[0].z = source->vectors[0].z;
        ScaleTerrain[transformed_count].vertices[0].y =
            (source->vectors[0].y + group->origin.y) *
                TerI->inverse_object_scale -
            group->origin.y;
        ScaleTerrain[transformed_count].vertices[1].x = source->vectors[1].x;
        ScaleTerrain[transformed_count].vertices[1].z = source->vectors[1].z;
        ScaleTerrain[transformed_count].vertices[1].y =
            (source->vectors[1].y + group->origin.y) *
                TerI->inverse_object_scale -
            group->origin.y;
        ScaleTerrain[transformed_count].vertices[2].x = source->vectors[2].x;
        ScaleTerrain[transformed_count].vertices[2].z = source->vectors[2].z;
        ScaleTerrain[transformed_count].vertices[2].y =
            (source->vectors[2].y + group->origin.y) *
                TerI->inverse_object_scale -
            group->origin.y;
        if (source->normals[1].y < 65535.0) {
          f32 length;
          f32 inverse;
          ScaleTerrain[transformed_count].vertices[3].x = source->vectors[3].x;
          ScaleTerrain[transformed_count].vertices[3].z = source->vectors[3].z;
          ScaleTerrain[transformed_count].vertices[3].y =
              (source->vectors[3].y + group->origin.y) *
                  TerI->inverse_object_scale -
              group->origin.y;
          length = NuFsqrt(source->normals[1].y * source->normals[1].y *
                               TerI->object_scale_sq +
                           source->normals[1].x * source->normals[1].x +
                           source->normals[1].z * source->normals[1].z);
          inverse = 0.0f != length ? 1.0f / length : 0.0f;
          ScaleTerrain[transformed_count].normals[1].x =
              inverse * source->normals[1].x;
          ScaleTerrain[transformed_count].normals[1].y =
              TerI->object_scale * source->normals[1].y * inverse;
          ScaleTerrain[transformed_count].normals[1].z =
              inverse * source->normals[1].z;
        } else {
          ScaleTerrain[transformed_count].normals[1].y = 65536.0f;
        }
        length = NuFsqrt(source->normals[0].y * source->normals[0].y *
                             TerI->object_scale_sq +
                         source->normals[0].x * source->normals[0].x +
                         source->normals[0].z * source->normals[0].z);
        inverse = length != 0.0f ? 1.0f / length : 0.0f;
        ScaleTerrain[transformed_count].normals[0].x =
            source->normals[0].x * inverse;
        ScaleTerrain[transformed_count].normals[0].y =
            TerI->object_scale * source->normals[0].y * inverse;
        ScaleTerrain[transformed_count].normals[0].z =
            inverse * source->normals[0].z;
        *cursor++ = &ScaleTerrain[transformed_count];
        ++count;
        ++transformed_count;
      }
      batch = ((TERRAIN_SKIN_STREAM *)(source));
    }
  }
  if (count != 0) {
    header[0] = count;
    header[1] = old_query->terrain_group_index;
    header = ((i16 *)(cursor));
  }
  header[0] = 0;
  header[1] = 0;
  DerotateMovementVector();
  HitTerrain();
  TerrainImpactNorm();
  if (TerrainImpactPlatform(flags) != 0) {
    NuScratchRelease();
    NuScratchRelease();
    ScaleTerrain = ScaleTerrainT1;
    curSphereter = saved_sphere;
    TerI = old_query;
    return 1;
  }
  new_query->start_position = new_query->position;
  TerI->position.y = new_query->start_position.y + (f64)0.025f;
  TerI->movement.x = 0.0f;
  TerI->movement.y = -0.05f;
  TerI->movement.z = 0.0f;
  DerotateMovementVector();
  TerrOverRideScan = ((TERRAIN_SHAPE **)(old_query->scan_list_storage));
  HitTerrain();
  start_y = new_query->start_position.y;
  TerI->position.y = start_y;
  if (TerI->hit_type != TERRAIN_HIT_TYPE_NONE &&
      TerI->hit_type < TERRAIN_HIT_TYPE_SECOND_NORMAL) {
    new_query->start_position.y =
        TerI->hit_time * TerI->movement.y + start_y + (f64)0.001f + (f64)0.025f;
  } else {
    new_query->start_position.y = 2000000.0f;
  }
  TerI = old_query;
  flags[0] = 0;
  if (!(new_query->start_position.y >= 2000000.0)) {
    f32 delta = new_query->start_position.y - new_query->position.y;
    if (!(delta < -0.008f)) {
      if (delta < 0.01f) {
        new_query->position.y = delta + new_query->position.y;
        flags[0] = 1;
      } else if (new_query->movement.x * new_query->movement.x +
                     new_query->movement.z * new_query->movement.z >
                 (delta - (f64)0.0025f) * (delta - (f64)0.0025f)) {
        new_query->position.y = delta + new_query->position.y;
        flags[0] = 1;
      }
    }
  } else {
    new_query->start_position.y = new_query->position.y;
  }
  if (!TerrainPlatformMoveCheck(&new_query->position, NULL, platform_index, 1,
                                1)) {
    flags[0] = 0;
  }
  TerI->position = new_query->position;
  if (flags[0] != 0 && CurTerr->groups[castnum].chunk_type == 1) {
    TerI->hit_flags[1] = 1;
    PlatformConnect(((char *)(old_query->hit_flags)), &old_query->movement,
                    movement_delta, CurTerr->groups[castnum].scene_index);
  } else if (CurTrackInfo != NULL) {
    CurTrackInfo->flags &= ~TERRAIN_TRACK_FLAG_CONNECTED;
  }
  NuScratchRelease();
  NuScratchRelease();
  ScaleTerrain = ScaleTerrainT1;
  TerI = old_query;
  curSphereter = saved_sphere;
  return 0;
}
#endif

// FUNCTION: LEGOBATMAN 0x00571d20
void StorePlatImpact(void) {
  u8 hit_type = TerI->hit_type;
  TERRAIN_GROUP *group;
  NUVEC impact_normal;
  f32 inverse_normal_length;

  if (hit_type == TERRAIN_HIT_TYPE_NONE || TerI->terrain_group_index == -1)
    return;
  group = &CurTerr->groups[TerI->terrain_group_index];
  if (group->chunk_type != 1)
    return;
  castnum = TerI->terrain_group_index;
  impact_normal = TerI->movement_normal;
  switch (hit_type) {
  case TERRAIN_HIT_TYPE_CYLINDER:
  case TERRAIN_HIT_TYPE_VERTEX:
  case TERRAIN_HIT_TYPE_SPHERE:
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_CYLINDER:
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_VERTEX:
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_SPHERE:
    RotateVec(&impact_normal, &impact_normal);
    if ((hit_type & TERRAIN_HIT_TYPE_SECOND_NORMAL) == 0) {
      impact_normal.x *= TerI->inverse_collision_radius;
      impact_normal.y *= TerI->inverse_collision_radius;
      impact_normal.z *= TerI->inverse_collision_radius;
    }
  case TERRAIN_HIT_TYPE_FACE:
  case TERRAIN_HIT_TYPE_SECOND_NORMAL | TERRAIN_HIT_TYPE_FACE:
    if (TerI->object_scale != 1.0f) {
      inverse_normal_length =
          NuFdiv(1.0f, NuFsqrt(impact_normal.x * impact_normal.x +
                               impact_normal.y * impact_normal.y *
                                   TerI->inverse_object_scale_sq +
                               impact_normal.z * impact_normal.z));
      impact_normal.x *= inverse_normal_length;
      impact_normal.y *= TerI->inverse_object_scale * inverse_normal_length;
      impact_normal.z *= inverse_normal_length;
    }
    PlatImpactId = CurTerr->groups[TerI->terrain_group_index].scene_index;
    PlatImpactNorm = impact_normal;
    PlatImpactTer = *TerI->surface;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00571ee0
i32 TerrainIntensityInfo(void) {
  if (TerrPoly != NULL)
    return (i32)TerrPoly->normal_flags - 8;
  if (TerrWallInfo != 0)
    return (i32)TerrWallTab[3] - 8;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00571f10
i32 TerrainInfo(void) {
  if (TerrPoly != NULL)
    return TerrPoly->material[0];
  if (TerrWallInfo != 0)
    return TerrWallTab[0];
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00571f40
i32 TerrainInfoExtra(void) {
  if (TerrPoly != NULL)
    return TerrPoly->material[1];
  if (TerrWallInfo != 0)
    return TerrWallTab[1];
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00571f70
i32 ShadowInfo(void) { return ShadPoly != NULL ? ShadPoly->material[0] : -1; }

// FUNCTION: LEGOBATMAN 0x00571f90
i32 ShadowIntensityInfo(void) {
  return ShadPoly ? (i32)ShadPoly->normal_flags - 8 : -1;
}

// FUNCTION: LEGOBATMAN 0x00571fb0
void ShadowDir(NUVEC *direction) {
  if (ShadPoly != NULL) {
    direction->x = ShadPoly->vectors[1].x - ShadPoly->vectors[0].x;
    direction->y = ShadPoly->vectors[1].y - ShadPoly->vectors[0].y;
    direction->z = ShadPoly->vectors[1].z - ShadPoly->vectors[0].z;
  }
}

// FUNCTION: LEGOBATMAN 0x00571fe0
i32 EShadowInfo(void) {
  return EShadPoly != NULL ? EShadPoly->material[1] : -1;
}

// FUNCTION: LEGOBATMAN 0x00572000
i32 ShadowRoofInfo(void) {
  return ShadRoofPoly != NULL ? ShadRoofPoly->material[0] : -1;
}

// FUNCTION: LEGOBATMAN 0x00572020
i32 EShadowRoofInfo(void) {
  return EShadRoofPoly != NULL ? EShadRoofPoly->material[1] : -1;
}

// FUNCTION: LEGOBATMAN 0x00572040
void NewTerrPlatformsOff(void) { NuTerrPlatsOff = 1; }

// FUNCTION: LEGOBATMAN 0x00572050
i32 NewShadowOnPlatform(void) {
  TERRAIN_GROUP *group;
  if (CurTerr == NULL || castnum == -1)
    return -1;
  group = &CurTerr->groups[castnum];
  if (group->chunk_type != 1)
    return -1;
  return group->scene_index;
}

// FUNCTION: LEGOBATMAN 0x00572090
i32 NewShadowOnMSitu(void) {
  if (castnum != -1)
    return castnum;
  if (TerrPolyObj != -1)
    return TerrPolyObj;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005720b0
void AddCollisionSphere(NUVEC *position, f32 radius) {
  if (curSphereter < 16) {
    SphereData[curSphereter].position = *position;
    SphereData[curSphereter].radius = radius;
    curSphereter++;
  }
}

// FUNCTION: LEGOBATMAN 0x00572100
void AddPickupTerr(i32 type, NUVEC *position) {
  i16 source;
  TERRAIN_GROUP *group;
  if (CurTerr == NULL)
    return;
  source = PickupTerr->group_for_type[type];
  if (source == -1 || curPickInst >= 128)
    return;
  CurTerr->groups[CurTerr->max_groups + curPickInst] =
      PickupTerr->groups[source];
  CurTerr->groups[CurTerr->max_groups + curPickInst].origin = *position;
  curPickInst++;
}

// FUNCTION: LEGOBATMAN 0x005721a0
i32 AddPickupTerrRot(i32 type, NUMTX *matrix, NUMTX *previous, i32 rotating) {
  TERRAIN_GROUP *group;
  i16 source;
  i32 i;
  i32 index;
  if (CurTerr == NULL)
    return -1;
  if (previous == NULL && rotating == 0) {
    AddPickupTerr(type, (NUVEC *)&matrix->m30);
    return -1;
  }
  if (CurTerr->group_index_count >= CurTerr->max_group_indices)
    return -1;
  if (CurTerr->group_count >= CurTerr->max_groups)
    return -1;
  if (matrix == NULL)
    return -1;
  if (previous == NULL && rotating != 0)
    return -1;
  source = PickupTerr->group_for_type[type];
  if (source == -1)
    return -1;
  if (CurTerr->removed_platform_count >= 32)
    return -1;
  index = -1;
  for (i = 0; i < CurTerr->max_platforms; i++) {
    if (CurTerr->platforms[i].scene_object == NULL) {
      index = i;
      break;
    }
  }
  if (index == -1)
    return -1;
  group = &CurTerr->groups[CurTerr->group_count];
  *group = PickupTerr->groups[source];
  group->scene_index = index;
  group->chunk_type = 1;
  CurTerr->platforms[index].scene_object = matrix;
  if (rotating != 0) {
    CurTerr->platforms[index].previous_matrix = *previous;
    CurTerr->platforms[index].rotating = 1;
  } else {
    if (previous != NULL) {
      CurTerr->platforms[index].previous_matrix.m30 = previous->m30;
      CurTerr->platforms[index].previous_matrix.m31 = previous->m31;
      CurTerr->platforms[index].previous_matrix.m32 = previous->m32;
    } else {
      CurTerr->platforms[index].previous_matrix.m30 = matrix->m30;
      CurTerr->platforms[index].previous_matrix.m31 = matrix->m31;
      CurTerr->platforms[index].previous_matrix.m32 = matrix->m32;
    }
    CurTerr->platforms[index].rotating = 0;
  }
  group->origin.x = matrix->m30;
  group->origin.y = matrix->m31;
  group->origin.z = matrix->m32;
  CurTerr->platforms[index].terrain_group_index = CurTerr->group_count;
  CurTerr->platforms[index].scene_object_index = 0;
  CurTerr->platforms[index].instance_flags = NULL;
  CurTerr->group_indices[CurTerr->group_index_count] = CurTerr->group_count;
  CurTerr->group_index_count++;
  CurTerr->platforms[index].bounce_impulse = 0.0f;
  CurTerr->platforms[index].bounce_offset = 0.0f;
  CurTerr->platforms[index].bounce_velocity = 0.0f;
  CurTerr->platforms[index].bounce_damping = 0.0f;
  CurTerr->platforms[index].bounce_spring = 0.0f;
  CurTerr->platforms[index].hit = 0;
  if (CurTerr->active_platform_count < 96) {
    CurTerr->active_platform_groups[CurTerr->active_platform_count] =
        CurTerr->group_count;
    CurTerr->active_platform_count++;
  }
  CurTerr->group_count++;
  CurTerr->cells[256].group_count++;
  CurTerr->removed_platforms[CurTerr->removed_platform_count] = index;
  CurTerr->removed_platform_count++;
  return index;
}
// FUNCTION: LEGOBATMAN 0x00572490
void NewTerrHitInfo(u8 *info) {
  info[0] = TerrPolyInfo.material[0];
  info[1] = TerrPolyInfo.material[1];
  info[2] = TerrPolyInfo.flags;
  info[3] = TerrPolyInfo.normal_flags;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005724c0
void TerrainSideClamp(NUVEC *axis, NUVEC *position) {
  f32 forward = axis->x * TerrShape->offset.x + TerrShape->offset.z * axis->z;
  f32 side = axis->z * TerrShape->offset.x - axis->x * TerrShape->offset.z;
  TERRAIN_AXIS_FREEDOM_SHAPE *shape = TerrShape;
  f32 negative_radius;
  if (forward > shape->radius) {
    forward = shape->radius;
  }
  negative_radius = -shape->radius;
  if (forward < negative_radius) {
    forward = negative_radius;
  }
  if (side > shape->radius * (f64)0.2f) {
    side = shape->radius * (f64)0.2f;
  }
  if (side < negative_radius * (f64)0.2f) {
    side = negative_radius * (f64)0.2f;
  }

  position->x -= axis->x * forward + side * axis->z - shape->offset.x;
  position->z -= forward * axis->z - axis->x * side - shape->offset.z;

  shape->offset.x = axis->x * forward + side * axis->z;
  shape->offset.z = forward * axis->z - side * axis->x;
}

// FUNCTION: LEGOBATMAN 0x005725b0
i32 TerrShapeSideStep(NUVEC *position, NUVEC *movement, u8 *hit_flags) {
  i32 push;
  i32 angle;
  NUVEC axis;
  switch (TerI->hit_type) {
  case TERRAIN_HIT_TYPE_NONE:
    return 1;
  case TERRAIN_HIT_TYPE_CYLINDER:
  case TERRAIN_HIT_TYPE_VERTEX:
    if (TerI->impact_normal.y < 0.5f) {
      push = 0;
    } else {
      push = 1;
    }
    break;
  default:
    if (TerI->impact_normal.y >= 0.707f || TerI->impact_normal.y < -0.8f) {
      return 1;
    }
    push = 0;
    break;
  }

  angle = (i32)TerrShape->angle;
  axis.x = NuSinApprox(angle + 0x4000);
  axis.y = 0.0f;
  axis.z = -NuSinApprox(angle);

  TerI->start_position.x = TerI->position.x;
  TerI->start_position.y = TerI->position.y;
  TerI->start_position.z = TerI->position.z;
  TerI->start_movement.x = TerI->movement.x;
  TerI->start_movement.y = TerI->movement.y;
  TerI->start_movement.z = TerI->movement.z;
  TerI->movement.y = 0.0f;

  if (push == 1) {
    TerI->movement.x = TerI->movement_normal.x * TerrShape->radius * (f64)0.15f;
    TerI->movement.z = TerI->movement_normal.z * TerrShape->radius * (f64)0.15f;
    TerrShape->offset.x +=
        TerI->movement_normal.x * TerrShape->radius * (f64)0.05f;
    TerrShape->offset.z +=
        TerI->movement_normal.z * TerrShape->radius * (f64)0.05f;
  } else {
    f32 axis_impact;
    axis_impact =
        TerI->impact_normal.x * axis.x + TerI->impact_normal.z * axis.z;
    if (axis_impact == 0.0f) {
      axis_impact =
          (TerrShape->offset.x * axis.x + TerrShape->offset.z * axis.z) /
          TerrShape->radius;
      if (axis_impact == 0.0f) {
        return 1;
      }
    }
    if (axis_impact < 0.0f) {
      axis_impact = -NuFsqrt(-axis_impact);
    } else {
      axis_impact = NuFsqrt(axis_impact);
    }
    TerI->movement.x =
        axis_impact * axis.x * TerrShape->radius + TerrShape->offset.x;
    TerI->movement.z =
        axis_impact * axis.z * TerrShape->radius + TerrShape->offset.z;
  }

  {
    u8 side_step_hit_flags[2];
    NUVEC impact_result;
    do {
      DerotateMovementVector();
      HitTerrain();
      TerrainImpactNorm();
      TerrainImpact(&impact_result, &impact_result, side_step_hit_flags);

      TerrShapeAdjCnt--;
    } while (TerrShapeAdjCnt > 0 && TerI->hit_type != TERRAIN_HIT_TYPE_NONE);
  }

  if (TerI->hit_type == TERRAIN_HIT_TYPE_NONE) {
    TerI->position.x = TerI->movement.x + TerI->position.x;
    TerI->position.y = TerI->movement.y + TerI->position.y;
    TerI->position.z = TerI->movement.z + TerI->position.z;
  }

  TerrShape->offset.x += TerI->start_position.x - TerI->position.x;
  TerrShape->offset.z += TerI->start_position.z - TerI->position.z;
  TerI->hit_type = TERRAIN_HIT_TYPE_FACE;
  TerI->movement.x = TerI->start_movement.x;
  TerI->movement.y = TerI->start_movement.y;
  TerI->movement.z = TerI->start_movement.z;
  TerrainSideClamp(&axis, &TerI->position);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00572b10
i32 NewTerrainOnAPlatform(void *id) {
  if (CurTerr == NULL)
    return 0;
  CurTrackInfo = ScanTerrId(id);
  if (CurTrackInfo == NULL)
    return 0;
  return CurTrackInfo->platform_contact_state;
}

// FUNCTION: LEGOBATMAN 0x00572b60
f32 NewRayCastGetTOFI(void) { return TerI->hit_time; }

// FUNCTION: LEGOBATMAN 0x00572b70
i32 NewRayCastGetImpactTerrainType(void) {
  return TerI->surface != NULL ? TerI->surface->material[0] : 0;
}

// FUNCTION: LEGOBATMAN 0x00572b90
void NewRayCastGetImpactNormal(NUVEC *normal) {
  if (TerI != NULL)
    *normal = TerI->movement_normal;
}

// FUNCTION: LEGOBATMAN 0x00572bc0
f32 NewRayCastGetEmbedDist(void) { return TerI->unclamped_hit_time; }

// FUNCTION: LEGOBATMAN 0x00572bd0
i32 NewRayCastHitWallSpline(void) { return TerI->shape_adjusted; }

i32 HitTerrain(void);

// STUB: LEGOBATMAN 0x00572be0
// two scheduling diffs: the `position` load lands in the NuFdiv join block,
// and TerI after HitTerrain goes to ecx (orig eax) with the ShadNorm copy
// registers rotated. Not HitTerrain (in the TU now, no change); maybe
// ScanTerrain (not written yet, same TU).
i32 NewRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags) {
  plathitid = -1;
  TerrPolyObj = -1;
  TerrPoly = NULL;
  TerrWallInfo = 0;
  castnum = -1;
  if (CurTerr == NULL)
    return 0;
  TerI = NuScratchAlloc32(sizeof(TerrainQuery_s));
  TerI->object_scale = 1.0f;
  TerI->object_scale_sq = 1.0f;
  TerI->inverse_object_scale = 1.0f;
  TerI->inverse_object_scale_sq = 1.0f;
  TerrOverRideScan = NULL;
  TerI->collision_radius = radius;
  TerI->inverse_collision_radius = NuFdiv(1.0f, radius);
  TerI->collision_radius_sq = radius * radius;
  TerI->start_position.x = TerI->position.x = position->x;
  TerI->start_position.y = TerI->position.y = position->y;
  TerI->start_position.z = TerI->position.z = position->z;
  TerI->movement = *movement;
  TerI->start_movement = *movement;
  TerI->object_index = -1;
  TerI->hit_flags = NULL;
  TerI->scan_result = 1;
  TerI->separation_epsilon = 0.01f;
  TerI->compare_epsilon = 0.00001f;
  ScanTerrain(1, 0, scan_flags ? 0x40 : 0);
  DerotateMovementVector();
  HitTerrain();
  if (TerI->hit_type != 0) {
    RayImpact(movement);
    TerrainImpactNorm();
    ShadNorm = TerI->movement_normal;
  }
  NuScratchRelease();
  return TerI->hit_type;
}

// FUNCTION: LEGOBATMAN 0x00572d70
i32 NewRayCastEx(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags) {
  return NewRayCast(position, movement, radius, scan_flags);
}

// STUB: LEGOBATMAN 0x00572d90
// saga-pc's body; same post-call register diffs as NewRayCast above. An i32
// HitTerrain, `*=` and defining HitTerrain changed nothing: maybe needs
// ScanTerrain defined in this TU first (brain/vc8/inlining-and-tu.md).
i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask) {
  f32 inverse_scale;
  plathitid = -1;
  TerrPolyObj = -1;
  TerrPoly = NULL;
  TerrWallInfo = 0;
  castnum = -1;
  if (CurTerr == NULL)
    return 0;
  TerI = NuScratchAlloc32(sizeof(TerrainQuery_s));
  TerI->object_scale = scale_y;
  TerI->object_scale_sq = scale_y * scale_y;
  TerrOverRideScan = NULL;
  if (scale_y != 0.0f)
    inverse_scale = 1.0f / scale_y;
  else
    inverse_scale = 0.0f;
  TerI->inverse_object_scale = inverse_scale;
  TerI->inverse_object_scale_sq = inverse_scale * inverse_scale;
  TerI->collision_radius = radius;
  if (radius == 0.0f)
    TerI->inverse_collision_radius = 0.0f;
  else
    TerI->inverse_collision_radius = NuFdiv(1.0f, radius);
  TerI->collision_radius_sq = radius * radius;
  TerI->start_position.x = TerI->position.x = position->x;
  TerI->start_position.y = TerI->position.y = position->y;
  TerI->start_position.z = TerI->position.z = position->z;
  TerI->movement = *movement;
  TerI->start_movement = *movement;
  TerI->object_index = -1;
  TerI->hit_flags = NULL;
  TerI->scan_result = 1;
  TerI->separation_epsilon = 0.01f;
  TerI->compare_epsilon = 0.00001f;
  ScanTerrain(1, terrain_mask, scan_flags != 0 ? 0x40 : 0);
  TerI->position.y *= TerI->inverse_object_scale;
  TerI->movement.y = TerI->movement.y * TerI->inverse_object_scale;
  DerotateMovementVector();
  HitTerrain();
  if (TerI->hit_type != 0) {
    RayImpact(movement);
    TerrainImpactNorm();
    ShadNorm = TerI->movement_normal;
    movement->y *= TerI->object_scale;
  }
  NuScratchRelease();
  return TerI->hit_type;
}

// FUNCTION: LEGOBATMAN 0x005737c0
void NewTerrAxisFreedom(TERRAIN_AXIS_FREEDOM_SHAPE *shape, NUVEC *position) {
  NUVEC axis;
  TerrShape = shape;
  TerrShapeAdjCnt = 2;
  axis.x = NuCosApprox((i32)shape->angle);
  axis.y = 0.0f;
  axis.z = -NuSinApprox((i32)shape->angle);
  TerrainSideClamp(&axis, position);
}

// FUNCTION: LEGOBATMAN 0x00573820
void NewShapeInit(NUVEC *offset) {
  offset->x = 0.0f;
  offset->y = 0.0f;
  offset->z = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00573830
void *CrashDataPtr(void) { return crashdata; }

// FUNCTION: LEGOBATMAN 0x00573840
i32 CheckForPlatInst(i32 instance) {
  i32 i;
  i32 found = -1;
  for (i = 0; i < CurTerr->max_platforms; i++) {
    TERRAIN_PLATFORM *platform = &CurTerr->platforms[i];
    if (platform->scene_object != NULL &&
        platform->scene_object_index == instance) {
      found = i;
      break;
    }
  }
  if (found == -1)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00573890
i32 NewPlatInst(void *object, i32 instance) {
  i32 i;
  i32 index;
  i32 source;
  if (CurTerr == NULL)
    return -1;
  if (CurTerr->group_index_count >= CurTerr->max_group_indices)
    return -1;
  if (CurTerr->group_count >= CurTerr->max_groups)
    return -1;
  if (object == NULL)
    return -1;
  index = -1;
  for (i = 0; i < CurTerr->max_platforms; i++) {
    if (CurTerr->platforms[i].scene_object == NULL) {
      index = i;
      break;
    }
  }
  if (index == -1)
    return -1;
  source = -1;
  for (i = 0; i < CurTerr->max_platforms; i++) {
    if (CurTerr->platforms[i].scene_object != NULL &&
        CurTerr->platforms[i].scene_object_index == instance) {
      source = i;
      break;
    }
  }
  if (source == -1)
    return -1;
  CurTerr->groups[CurTerr->group_count] =
      CurTerr->groups[CurTerr->platforms[source].terrain_group_index];
  CurTerr->groups[CurTerr->group_count].scene_index = index;
  CurTerr->groups[CurTerr->group_count].chunk_type = 1;
  CurTerr->platforms[index].scene_object = object;
  CurTerr->platforms[index].terrain_group_index = CurTerr->group_count;
  CurTerr->platforms[index].scene_object_index = instance;
  CurTerr->platforms[index].instance_flags = NULL;
  CurTerr->platforms[index].rotating = CurTerr->platforms[source].rotating;
  CurTerr->group_indices[CurTerr->group_index_count] = CurTerr->group_count;
  CurTerr->group_index_count++;
  CurTerr->platforms[index].bounce_impulse = 0.0f;
  CurTerr->platforms[index].bounce_offset = 0.0f;
  CurTerr->platforms[index].bounce_velocity = 0.0f;
  CurTerr->platforms[index].bounce_damping = 0.0f;
  CurTerr->platforms[index].bounce_spring = 0.0f;
  CurTerr->group_count++;
  CurTerr->cells[256].group_count++;
  return index;
}

// FUNCTION: LEGOBATMAN 0x00573aa0
i32 NewPlatInstMSitu(void *object, i32 source) {
  i32 i;
  i32 index;
  if (CurTerr == NULL)
    return -1;
  if (CurTerr->group_index_count >= CurTerr->max_group_indices)
    return -1;
  if (CurTerr->group_count >= CurTerr->max_groups)
    return -1;
  if (object == NULL)
    return -1;
  index = -1;
  for (i = 0; i < CurTerr->max_platforms; i++) {
    if (CurTerr->platforms[i].scene_object == NULL) {
      index = i;
      break;
    }
  }
  if (index == -1)
    return -1;
  if (source == -1)
    return -1;
  CurTerr->groups[CurTerr->group_count] = CurTerr->groups[source];
  CurTerr->groups[CurTerr->group_count].scene_index = index;
  CurTerr->groups[CurTerr->group_count].chunk_type = 1;
  CurTerr->platforms[index].scene_object = object;
  CurTerr->platforms[index].terrain_group_index = CurTerr->group_count;
  CurTerr->platforms[index].scene_object_index = source;
  CurTerr->platforms[index].instance_flags = NULL;
  CurTerr->platforms[index].rotating = 0;
  CurTerr->platforms[index].bounce_impulse = 0.0f;
  CurTerr->platforms[index].bounce_offset = 0.0f;
  CurTerr->platforms[index].bounce_velocity = 0.0f;
  CurTerr->platforms[index].bounce_damping = 0.0f;
  CurTerr->platforms[index].bounce_spring = 0.0f;
  CurTerr->group_indices[CurTerr->group_index_count] = CurTerr->group_count;
  CurTerr->group_index_count++;
  CurTerr->cells[256].group_count++;
  CurTerr->group_count++;
  return index;
}

// FUNCTION: LEGOBATMAN 0x00573c60
i32 NewMSituTerrEx(NUVEC *position, void *data, NUVEC *minimum, NUVEC *maximum,
                   f32 radius) {
  if (CurTerr == NULL)
    return -1;
  if (CurTerr->group_index_count >= CurTerr->max_group_indices)
    return -1;
  if (CurTerr->group_count >= CurTerr->max_groups)
    return -1;
  CurTerr->groups[CurTerr->group_count].field_0x32 = -1;
  CurTerr->groups[CurTerr->group_count].scene_index = -1;
  CurTerr->groups[CurTerr->group_count].platform_flags &= ~1;
  CurTerr->groups[CurTerr->group_count].chunk_type = 0;
  CurTerr->groups[CurTerr->group_count].origin = *position;
  CurTerr->groups[CurTerr->group_count].data = data;
  CurTerr->groups[CurTerr->group_count].bounds_min = *minimum;
  CurTerr->groups[CurTerr->group_count].bounds_max = *maximum;
  CurTerr->groups[CurTerr->group_count].radius = radius;
  CurTerr->group_indices[CurTerr->group_index_count] = CurTerr->group_count;
  CurTerr->group_index_count++;
  CurTerr->cells[256].group_count++;
  CurTerr->group_count++;
  return CurTerr->group_count - 1;
}

// FUNCTION: LEGOBATMAN 0x00573e30
i32 NewPlatPickupInst(void *object, i32 type) {
  TERRSET *terrain = CurTerr;
  i16 source;
  i32 i;
  i32 index;
  TERRAIN_GROUP *group;
  if (terrain == NULL)
    return -1;
  if (terrain->group_index_count >= terrain->max_group_indices ||
      terrain->group_count >= terrain->max_groups)
    return -1;
  if (object == NULL)
    return -1;
  source = PickupTerr->group_for_type[type];
  if (source == -1)
    return -1;
  index = -1;
  for (i = 0; i < terrain->max_platforms; i++) {
    if (terrain->platforms[i].scene_object == NULL) {
      index = i;
      break;
    }
  }
  if (index == -1)
    return -1;
  group = &terrain->groups[terrain->group_count];
  *group = PickupTerr->groups[source];
  group->chunk_type = 1;
  group->scene_index = index;
  CurTerr->platforms[index].scene_object = object;
  CurTerr->platforms[index].rotating = 0;
  group->origin.x = ((f32 *)object)[12];
  group->origin.y = ((f32 *)object)[13];
  group->origin.z = ((f32 *)object)[14];
  CurTerr->platforms[index].terrain_group_index = CurTerr->group_count;
  CurTerr->platforms[index].scene_object_index = 0;
  CurTerr->platforms[index].instance_flags = NULL;
  CurTerr->group_indices[CurTerr->group_index_count] = CurTerr->group_count;
  CurTerr->group_index_count++;
  CurTerr->platforms[index].bounce_impulse = 0.0f;
  CurTerr->platforms[index].bounce_offset = 0.0f;
  CurTerr->platforms[index].bounce_velocity = 0.0f;
  CurTerr->platforms[index].bounce_damping = 0.0f;
  CurTerr->platforms[index].bounce_spring = 0.0f;
  CurTerr->platforms[index].hit = 0;
  CurTerr->group_count++;
  CurTerr->cells[256].group_count++;
  return index;
}

// FUNCTION: LEGOBATMAN 0x00574010
void ReassignPickupInst(i32 index, i32 type) {
  i16 source_index;
  TERRAIN_GROUP *source;
  TERRAIN_GROUP *group;
  if (CurTerr == NULL || index == -1)
    return;
  source_index = PickupTerr->group_for_type[type];
  if (source_index == -1)
    return;
  group = &CurTerr->groups[CurTerr->platforms[index].terrain_group_index];
  source = &PickupTerr->groups[source_index];
  group->data = source->data;
  group->bounds_min = source->bounds_min;
  group->bounds_max = source->bounds_max;
  group->radius = source->radius;
}

// FUNCTION: LEGOBATMAN 0x005740a0
i32 FindPlatInst(i32 instance) {
  i32 i;
  i32 found = -1;
  if (instance != -1) {
    for (i = 0; i < CurTerr->max_platforms; i++) {
      TERRAIN_PLATFORM *platform = &CurTerr->platforms[i];
      if (platform->scene_object != NULL &&
          platform->scene_object_index == instance) {
        found = i;
        break;
      }
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005740f0
void PlatInstRotate(i32 index, i32 rotate) {
  if (index >= 0 && index < CurTerr->max_platforms)
    CurTerr->platforms[index].rotating = rotate;
}

// FUNCTION: LEGOBATMAN 0x00574120
void PlatInstBounce(i32 index, f32 impulse, f32 spring, f32 damping) {
  if (index >= 0 && index < CurTerr->max_platforms) {
    if (CurTerr->platforms[index].bounce_impulse == 0.0f) {
      CurTerr->platforms[index].bounce_offset = 0.0f;
      CurTerr->platforms[index].bounce_velocity = 0.0f;
    }
    CurTerr->platforms[index].bounce_impulse = impulse;
    CurTerr->platforms[index].bounce_spring = spring;
    CurTerr->platforms[index].bounce_damping = damping;
  }
}

// FUNCTION: LEGOBATMAN 0x005741a0
i32 PlatInstGetHit(i32 index) {
  if (CurTerr != NULL && index >= 0 && index < CurTerr->max_platforms)
    return CurTerr->platforms[index].hit;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005741d0
void PlatInstCenter(i32 index, NUVEC *position) {
  if (CurTerr != NULL && index >= 0 && index < CurTerr->max_platforms)
    *position =
        CurTerr->groups[CurTerr->platforms[index].terrain_group_index].origin;
}

// FUNCTION: LEGOBATMAN 0x00574220
void PlatOnOff(i32 index, i32 enabled) {
  if (CurTerr != NULL && index >= 0 && index < CurTerr->max_platforms) {
    i32 group = CurTerr->platforms[index].terrain_group_index;
    if (enabled != 0) {
      CurTerr->groups[group].chunk_type = 1;
      return;
    }
    CurTerr->groups[group].chunk_type = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x00574270
i32 DeletePlatinst(i32 index) {
  i32 i;
  i32 j;
  if (index < 0 || index >= CurTerr->max_platforms)
    return 0;
  if (CurTerr->platforms[index].scene_object == NULL)
    return 0;
  CurTerr->group_count--;
  CurTerr->group_index_count--;
  CurTerr->platforms[CurTerr->groups[CurTerr->group_count].scene_index]
      .terrain_group_index = CurTerr->platforms[index].terrain_group_index;
  CurTerr->groups[CurTerr->platforms[index].terrain_group_index] =
      CurTerr->groups[CurTerr->group_count];
  CurTerr->groups[CurTerr->group_count].chunk_type = -1;
  CurTerr->platforms[index].scene_object = NULL;
  for (i = 0, j = CurTerr->cells[256].first_group;
       i < CurTerr->cells[256].group_count; i++, j++) {
    if (CurTerr->group_indices[j] == CurTerr->group_count) {
      CurTerr->group_indices[j] =
          CurTerr->group_indices[CurTerr->group_index_count];
      break;
    }
  }
  CurTerr->cells[256].group_count--;
  ScanTerrIDRemovePlat(index);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005743c0
void UpdatePlatinst(i32 index, void *object) {
  if (index >= 0 && index < CurTerr->max_platforms)
    CurTerr->platforms[index].scene_object = object;
}

// FUNCTION: LEGOBATMAN 0x005743f0
void OffPlat(void) {}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00574400
i32 PlatImpactInfo(NUVEC *normal, i32 *material0, i32 *material1) {
  i32 id;
  if (PlatImpactId != -1) {
    *normal = PlatImpactNorm;
    *material0 = PlatImpactTer.material[0];
    *material1 = PlatImpactTer.material[1];
  }
  id = PlatImpactId;
  PlatImpactId = -1;
  return id;
}

// FUNCTION: LEGOBATMAN 0x00574450
i32 PlatformCrush(void) { return PlatCrush; }

// FUNCTION: LEGOBATMAN 0x00574460
void NewScanInit(void) {
  TempStackPtr = TempScanStack;
  TerrPlatDis = -1;
}

i16 *NewScanHandelFull(NUVEC *position, NUVEC *movement, f32 radius,
                       i32 scan_type, i32 terrain_mask);
i16 *NewScanHandelSubset(i16 *subset, NUVEC *position, NUVEC *movement,
                         f32 radius, i32 terrain_mask);

// STUB: LEGOBATMAN 0x005755e0
i16 *NewScanHandelSubset(i16 *subset, NUVEC *position, NUVEC *movement,
                         f32 radius, i32 terrain_mask) {
  TERRAIN_SCAN_WORD *group_header;
  TERRAIN_SCAN_WORD *cursor;
  TERRAIN_SCAN_WORD *limit;
  TERRAIN_SCAN_WORD *result;
  i32 shape_count;
  f32 max_x;
  f32 min_x;
  f32 max_z;
  f32 min_z;
  f32 max_y;
  f32 min_y;
  f32 scan_radius;
  TERRAIN_HANDLE_WALL_PAIR *walls;
  TERRAIN_HANDLE_WALL_PAIR *source;

  if (subset == NULL) {
    return NULL;
  }
  group_header = ((TERRAIN_SCAN_WORD *)(TempStackPtr));
  cursor = ((TERRAIN_SCAN_WORD *)(TempStackPtr)) + 1;
  result = group_header;
  limit = cursor + 508;
  if (((u8 *)(cursor)) > ((u8 *)(ScaleTerrainT1)) + 0x63c18) {
    return NULL;
  }
  if (((u8 *)(limit)) > ((u8 *)(ScaleTerrainT1)) + 0x63da8) {
    limit = ((TERRAIN_SCAN_WORD *)(((u8 *)(ScaleTerrainT1)) + 0x63da8));
  }
  if (movement->x > 0.0f) {
    min_x = position->x - 0.02f - radius;
    max_x = position->x + movement->x + 0.02f + radius;
  } else {
    min_x = position->x + movement->x - 0.02f - radius;
    max_x = position->x + 0.02f + radius;
  }
  if (movement->y > 0.0f) {
    min_y = position->y - 0.02f - radius;
    max_y = position->y + movement->y + 0.02f + radius;
  } else {
    min_y = position->y + movement->y - 0.02f - radius;
    max_y = position->y + 0.02f + radius;
  }
  if (movement->z > 0.0f) {
    min_z = position->z - 0.02f - radius;
    max_z = position->z + movement->z + 0.02f + radius;
  } else {
    min_z = position->z + movement->z - 0.02f - radius;
    max_z = position->z + 0.02f + radius;
  }
  shape_count = 0;
  {
    // Uses the squared extent plus the margin directly as the sphere radius.
    scan_radius =
        ((min_x - max_x) * (min_x - max_x) + (min_y - max_y) * (min_y - max_y) +
         (min_z - max_z) * (min_z - max_z)) +
        0.05f;
  }
  while (subset[0] > 0) {
    i32 group_index = subset[1];
    TERRAIN_SCAN_WORD *shapes = ((TERRAIN_SCAN_WORD *)(subset)) + 1;
    TERRAIN_GROUP *group = &CurTerr->groups[group_index];
    f32 local_min_x;
    f32 local_max_x;
    f32 local_min_z;
    f32 local_max_z;
    f32 local_min_y;
    f32 local_max_y;
    TERRAIN_PLATFORM *platform;
    if (group->chunk_type == 1 &&
        (platform = &TERRAIN_GROUP_PLATFORM(group))->scene_object != NULL) {
      if (TERRAIN_GROUP_MATRIX(group)->m30 >
          TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) {
        local_min_x = min_x - group->origin.x;
        local_max_x =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m30 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) *
                      1.5 +
                  max_x - group->origin.x);
      } else {
        local_max_x = max_x - group->origin.x;
        local_min_x =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m30 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) *
                      1.5 +
                  min_x - group->origin.x);
      }
      if (TERRAIN_GROUP_MATRIX(group)->m31 >
          TERRAIN_GROUP_PLATFORM(group).previous_matrix.m31) {
        local_min_y = min_y - group->origin.y;
        local_max_y =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m31 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m31) *
                      1.5 +
                  max_y - group->origin.y);
      } else {
        local_max_y = max_y - group->origin.y;
        local_min_y =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m31 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m31) *
                      1.5 +
                  min_y - group->origin.y);
      }
      if (TERRAIN_GROUP_MATRIX(group)->m32 >
          TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) {
        local_min_z = min_z - group->origin.z;
        local_max_z =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m32 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) *
                      1.5 +
                  max_z - group->origin.z);
      } else {
        local_max_z = max_z - group->origin.z;
        local_min_z =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m32 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) *
                      1.5 +
                  min_z - group->origin.z);
      }
      if (!platform->rotating) {
        if ((local_max_x >= group->bounds_min.x &&
             local_max_y >= group->bounds_min.y &&
             local_max_z >= group->bounds_min.z &&
             group->bounds_max.x >= local_min_x &&
             group->bounds_max.y > local_min_y &&
             group->bounds_max.z > local_min_z)) {
          i32 remaining;
          remaining = subset[0];
          while (remaining >= 4) {
            {
              TERRAIN_SHAPE *shape = shapes[0].shape;
              if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                   local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                   local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                  cursor < limit &&
                  TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
                (cursor++)->shape = shape;
                ++shape_count;
              }
            }
            {
              TERRAIN_SHAPE *shape = shapes[1].shape;
              if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                   local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                   local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                  cursor < limit &&
                  TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
                (cursor++)->shape = shape;
                ++shape_count;
              }
            }
            {
              TERRAIN_SHAPE *shape = shapes[2].shape;
              if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                   local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                   local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                  cursor < limit &&
                  TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
                (cursor++)->shape = shape;
                ++shape_count;
              }
            }
            {
              TERRAIN_SHAPE *shape = shapes[3].shape;
              if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                   local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                   local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                  cursor < limit &&
                  TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
                (cursor++)->shape = shape;
                ++shape_count;
              }
            }
            shapes += 4;
            remaining -= 4;
          }
          while (remaining > 0) {
            TERRAIN_SHAPE *shape = shapes->shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                 local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
            ++shapes;
            --remaining;
          }

          if (shape_count != 0) {
            group_header->header.shape_count = (i16)shape_count;
            group_header->header.terrain_group = (i16)(group_index);
            group_header = cursor;
            cursor++;
            shape_count = 0;
          }
        } else {
          shapes += subset[0];
        }
      } else {
        f64 dy;
        f64 dx;
        f64 dz;
        f32 distance_sq;
        dy = ((min_y + max_y) * 0.5 - group->origin.y) *
             TerI->inverse_object_scale;
        dx = (min_x + max_x) * 0.5 - group->origin.x;
        dz = (min_z + max_z) * 0.5 - group->origin.z;
        distance_sq = dx * dx + dy * dy + dz * dz;
        if (distance_sq <
            (group->radius + scan_radius) * (group->radius + scan_radius)) {
          i32 remaining;
          for (remaining = subset[0]; remaining > 0; --remaining, ++shapes) {
            TERRAIN_SHAPE *shape = shapes->shape;

            if (cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask) &&
                ((shape->vectors[0].x > local_min_x ||
                  shape->vectors[1].x > local_min_x ||
                  shape->vectors[2].x > local_min_x ||
                  shape->vectors[3].x > local_min_x) &&
                 (shape->vectors[0].x < local_max_x ||
                  shape->vectors[1].x < local_max_x ||
                  shape->vectors[2].x < local_max_x ||
                  shape->vectors[3].x < local_max_x) &&
                 (shape->vectors[0].z > local_min_z ||
                  shape->vectors[1].z > local_min_z ||
                  shape->vectors[2].z > local_min_z ||
                  shape->vectors[3].z > local_min_z) &&
                 (shape->vectors[0].z < local_max_z ||
                  shape->vectors[1].z < local_max_z ||
                  shape->vectors[2].z < local_max_z ||
                  shape->vectors[3].z < local_max_z))) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }

          if (shape_count != 0) {
            group_header->header.shape_count = (i16)shape_count;
            group_header->header.terrain_group = (i16)(group_index);
            group_header = cursor;
            cursor++;
            shape_count = 0;
          }
        } else {
          shapes += subset[0];
        }
      }
    } else if ((max_x >= group->bounds_min.x && max_y >= group->bounds_min.y &&
                max_z >= group->bounds_min.z && group->bounds_max.x >= min_x &&
                group->bounds_max.y > min_y && group->bounds_max.z > min_z)) {
      i32 remaining;
      local_max_x = max_x - group->origin.x;
      local_min_x = min_x - group->origin.x;
      local_max_y = max_y - group->origin.y;
      local_min_y = min_y - group->origin.y;
      local_max_z = max_z - group->origin.z;
      local_min_z = min_z - group->origin.z;
      remaining = subset[0];
      while (remaining >= 4) {
        {
          TERRAIN_SHAPE *shape = shapes[0].shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z &&
               local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
        }
        {
          TERRAIN_SHAPE *shape = shapes[1].shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z &&
               local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
        }
        {
          TERRAIN_SHAPE *shape = shapes[2].shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z &&
               local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
        }
        {
          TERRAIN_SHAPE *shape = shapes[3].shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z &&
               local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
        }
        shapes += 4;
        remaining -= 4;
      }
      while (remaining > 0) {
        TERRAIN_SHAPE *shape = shapes->shape;
        if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
             local_max_z >= shape->min_z && shape->max_z > local_min_z &&
             local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
            cursor < limit && TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
          (cursor++)->shape = shape;
          ++shape_count;
        }
        ++shapes;
        --remaining;
      }

      if (shape_count != 0) {
        group_header->header.shape_count = (i16)shape_count;
        group_header->header.terrain_group = (i16)(group_index);
        group_header = cursor;
        cursor++;
        shape_count = 0;
      }
    } else {
      // Skips one extra word after a rejected static group.
      shapes += subset[0] + 1;
    }
    subset = ((i16 *)(shapes));
  }
  group_header->header.shape_count = 0;
  group_header->header.terrain_group = 0;
  min_x = min_x - 0.02f;
  min_z = min_z - 0.02f;
  max_x = max_x + 0.02f;
  max_z = max_z + 0.02f;
  walls = ((TERRAIN_HANDLE_WALL_PAIR *)(group_header + 1));
  source = ((TERRAIN_HANDLE_WALL_PAIR *)(subset + 2));
  while ((i32)source->first > 0) {
    TERRAIN_WALL_POINT *wall = source->first;
    if (((wall[0].position.x >= min_x && wall[1].position.x <= max_x) ||
         (wall[1].position.x >= min_x && wall[0].position.x <= max_x)) &&
        ((wall[0].position.z >= min_z && wall[1].position.z <= max_z) ||
         (wall[1].position.z >= min_z && wall[0].position.z <= max_z)) &&
        (wall->material[1] == 0 || (wall->material[1] & terrain_mask) != 0)) {
      walls->first = wall;
      walls->second = source->first;
      ++walls;
    }
    ++source;
  }
  group_header = ((TERRAIN_SCAN_WORD *)(walls));
  group_header->header.shape_count = 0;
  group_header->header.terrain_group = 0;
  TempStackPtr = ((u8 *)(group_header + 1));
  return ((i16 *)(result));
}

// FUNCTION: LEGOBATMAN 0x005762d0
i16 *NewScanHandel(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_type,
                   i16 *subset) {
  i16 *handle;
  if (CurTerr == NULL)
    return NULL;
  TerrPlatDis = -1;
  TerI = NuScratchAlloc32(sizeof(TerrainQuery_s));
  TerI->object_scale = 1.0f;
  TerI->object_scale_sq = 1.0f;
  TerI->inverse_object_scale = 1.0f;
  TerI->inverse_object_scale_sq = 1.0f;
  TerI->collision_radius = radius;
  TerI->inverse_collision_radius = NuFdiv(1.0f, radius);
  TerI->collision_radius_sq = radius * radius;
  TerI->start_position.x = TerI->position.x = position->x;
  TerI->start_position.y = TerI->position.y = position->y;
  TerI->start_position.z = TerI->position.z = position->z;
  TerI->movement = *movement;
  TerI->start_movement = *movement;
  TerI->object_index = -1;
  TerI->hit_flags = NULL;
  TerI->scan_result = 1;
  if (subset == NULL)
    handle = NewScanHandelFull(position, movement, radius, scan_type, 0xff);
  else
    handle = NewScanHandelSubset(subset, position, movement, radius, 0xff);
  NuScratchRelease();
  return handle;
}

// FUNCTION: LEGOBATMAN 0x005763f0
void NewRaySetDisablePalt(i32 disabled) { TerrPlatDis = disabled; }

// STUB: LEGOBATMAN 0x00576400
void ScanTerrainHandel(i32 terrain_mask, i16 *handle) {
  TERRAIN_SCAN_WORD *group_header;
  TERRAIN_SCAN_WORD *cursor;
  TERRAIN_SCAN_WORD *limit;
  i32 shape_count;
  f32 max_x;
  f32 min_x;
  f32 max_z;
  f32 min_z;
  f32 max_y;
  f32 min_y;
  f32 scan_radius;
  TERRAIN_WALL_POINT **walls;
  TERRAIN_WALL_POINT *wall_list;
  i32 wall_count;

  if (handle == NULL) {
    return;
  }
  group_header = (TERRAIN_SCAN_WORD *)TerI->scan_list_storage;
  cursor = (TERRAIN_SCAN_WORD *)TerI->scan_list_storage + 1;
  limit = cursor + 508;
  platinrange = 0;
  TerI->scan_group_index = -1;
  switch (TerI->scan_result) {
  default: {
    f32 movement_sq = TerI->movement.x * TerI->movement.x +
                      TerI->movement.y * TerI->movement.y +
                      TerI->movement.z * TerI->movement.z;
    f32 reach = (f32)(0.02f + TerI->collision_radius_sq + movement_sq);
    max_x = TerI->position.x + reach;
    max_y = TerI->position.y + TerI->object_scale * reach;
    max_z = TerI->position.z + reach;
    min_x = TerI->position.x - reach;
    min_y = TerI->position.y - TerI->object_scale * reach;
    min_z = TerI->position.z - reach;
    scan_radius = NuFsqrt((f32)(reach + 1.0));
    break;
  }
  case 1: {
    if (TerI->movement.x > 0.0f) {
      min_x = TerI->position.x - 0.02f - TerI->collision_radius;
      max_x =
          TerI->movement.x + TerI->position.x + 0.02f + TerI->collision_radius;
    } else {
      min_x =
          TerI->movement.x + TerI->position.x - 0.02f - TerI->collision_radius;
      max_x = TerI->position.x + 0.02f + TerI->collision_radius;
    }
    if (TerI->movement.y > 0.0f) {
      min_y = TerI->position.y - 0.02f - TerI->collision_radius;
      max_y =
          TerI->movement.y + TerI->position.y + 0.02f + TerI->collision_radius;
    } else {
      min_y =
          TerI->movement.y + TerI->position.y - 0.02f - TerI->collision_radius;
      max_y = TerI->position.y + 0.02f + TerI->collision_radius;
    }
    if (TerI->movement.z > 0.0f) {
      min_z = TerI->position.z - 0.02f - TerI->collision_radius;
      max_z =
          TerI->movement.z + TerI->position.z + 0.02f + TerI->collision_radius;
    } else {
      min_z =
          TerI->movement.z + TerI->position.z - 0.02f - TerI->collision_radius;
      max_z = TerI->position.z + 0.02f + TerI->collision_radius;
    }
    scan_radius = NuFsqrt((f32)(((min_x - max_x) * (min_x - max_x) +
                                 (min_y - max_y) * (min_y - max_y) +
                                 (min_z - max_z) * (min_z - max_z)) +
                                (f64)1.02f));
    break;
  }
  }
  shape_count = 0;
  while (handle[0] > 0) {
    i32 group_index = handle[1];
    TERRAIN_SCAN_WORD *shapes = ((TERRAIN_SCAN_WORD *)(handle)) + 1;
    TERRAIN_GROUP *group = &CurTerr->groups[group_index];
    f32 local_min_x;
    f32 local_max_x;
    f32 local_min_z;
    f32 local_max_z;
    f32 local_min_y;
    f32 local_max_y;
    TERRAIN_PLATFORM *platform;
    if (group->chunk_type == 1 &&
        (platform = &TERRAIN_GROUP_PLATFORM(group))->scene_object != NULL) {
      if (TERRAIN_GROUP_MATRIX(group)->m30 >
          TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) {
        local_min_x = min_x - group->origin.x;
        local_max_x =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m30 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) *
                      1.5 +
                  max_x - group->origin.x);
      } else {
        local_max_x = max_x - group->origin.x;
        local_min_x =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m30 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) *
                      1.5 +
                  min_x - group->origin.x);
      }
      if (TERRAIN_GROUP_MATRIX(group)->m31 >
          TERRAIN_GROUP_PLATFORM(group).previous_matrix.m31) {
        local_min_y = min_y - group->origin.y;
        local_max_y =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m31 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m31) *
                      1.5 +
                  max_y - group->origin.y);
      } else {
        local_max_y = max_y - group->origin.y;
        local_min_y =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m31 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m31) *
                      1.5 +
                  min_y - group->origin.y);
      }
      if (TERRAIN_GROUP_MATRIX(group)->m32 >
          TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) {
        local_min_z = min_z - group->origin.z;
        local_max_z =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m32 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) *
                      1.5 +
                  max_z - group->origin.z);
      } else {
        local_max_z = max_z - group->origin.z;
        local_min_z =
            (f32)((TERRAIN_GROUP_MATRIX(group)->m32 -
                   TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) *
                      1.5 +
                  min_z - group->origin.z);
      }
      if (group->scene_index == TerrPlatDis) {
        shapes += handle[0];
      } else if (!platform->rotating) {
        if ((local_max_x >= group->bounds_min.x &&
             local_max_y >= group->bounds_min.y &&
             local_max_z >= group->bounds_min.z &&
             group->bounds_max.x >= local_min_x &&
             group->bounds_max.y > local_min_y &&
             group->bounds_max.z > local_min_z)) {
          i32 remaining;
          remaining = handle[0];
          while (remaining >= 4) {
            {
              TERRAIN_SHAPE *shape = shapes[0].shape;
              if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                   local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                   local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                  cursor < limit &&
                  TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
                (cursor++)->shape = shape;
                ++shape_count;
              }
            }
            {
              TERRAIN_SHAPE *shape = shapes[1].shape;
              if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                   local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                   local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                  cursor < limit &&
                  TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
                (cursor++)->shape = shape;
                ++shape_count;
              }
            }
            {
              TERRAIN_SHAPE *shape = shapes[2].shape;
              if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                   local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                   local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                  cursor < limit &&
                  TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
                (cursor++)->shape = shape;
                ++shape_count;
              }
            }
            {
              TERRAIN_SHAPE *shape = shapes[3].shape;
              if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                   local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                   local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                  cursor < limit &&
                  TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
                (cursor++)->shape = shape;
                ++shape_count;
              }
            }
            shapes += 4;
            remaining -= 4;
          }
          while (remaining > 0) {
            TERRAIN_SHAPE *shape = shapes->shape;
            if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
                 local_max_z >= shape->min_z && shape->max_z > local_min_z &&
                 local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
                cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
            ++shapes;
            --remaining;
          }

          if (shape_count != 0) {
            group_header->header.shape_count = (i16)shape_count;
            group_header->header.terrain_group = (i16)(group_index);
            group_header = cursor;
            cursor++;
            shape_count = 0;
          }
        } else {
          shapes += handle[0];
        }
      } else {
        f64 dy;
        f64 dx;
        f64 dz;
        dy = ((min_y + max_y) * 0.5 - group->origin.y) *
             TerI->inverse_object_scale;
        dx = (min_x + max_x) * 0.5 - group->origin.x;
        dz = (min_z + max_z) * 0.5 - group->origin.z;
        if ((dx * dx + dy * dy + dz * dz) <
            (group->radius + scan_radius) * (group->radius + scan_radius)) {
          i32 remaining;
          for (remaining = handle[0]; remaining > 0; --remaining, ++shapes) {
            TERRAIN_SHAPE *shape = shapes->shape;

            if (cursor < limit &&
                TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask) &&
                ((shape->vectors[0].x > local_min_x ||
                  shape->vectors[1].x > local_min_x ||
                  shape->vectors[2].x > local_min_x ||
                  shape->vectors[3].x > local_min_x) &&
                 (shape->vectors[0].x < local_max_x ||
                  shape->vectors[1].x < local_max_x ||
                  shape->vectors[2].x < local_max_x ||
                  shape->vectors[3].x < local_max_x) &&
                 (shape->vectors[0].z > local_min_z ||
                  shape->vectors[1].z > local_min_z ||
                  shape->vectors[2].z > local_min_z ||
                  shape->vectors[3].z > local_min_z) &&
                 (shape->vectors[0].z < local_max_z ||
                  shape->vectors[1].z < local_max_z ||
                  shape->vectors[2].z < local_max_z ||
                  shape->vectors[3].z < local_max_z))) {
              (cursor++)->shape = shape;
              ++shape_count;
            }
          }

          if (shape_count != 0) {
            group_header->header.shape_count = (i16)shape_count;
            group_header->header.terrain_group = (i16)(group_index);
            group_header = cursor;
            cursor++;
            shape_count = 0;
          }
        } else {
          shapes += handle[0];
        }
      }
    } else if ((max_x >= group->bounds_min.x && max_y >= group->bounds_min.y &&
                max_z >= group->bounds_min.z && group->bounds_max.x >= min_x &&
                group->bounds_max.y > min_y && group->bounds_max.z > min_z)) {
      i32 remaining;
      local_max_x = max_x - group->origin.x;
      local_min_x = min_x - group->origin.x;
      local_max_y = max_y - group->origin.y;
      local_min_y = min_y - group->origin.y;
      local_max_z = max_z - group->origin.z;
      local_min_z = min_z - group->origin.z;
      remaining = handle[0];
      while (remaining >= 4) {
        {
          TERRAIN_SHAPE *shape = shapes[0].shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z &&
               local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
        }
        {
          TERRAIN_SHAPE *shape = shapes[1].shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z &&
               local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
        }
        {
          TERRAIN_SHAPE *shape = shapes[2].shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z &&
               local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
        }
        {
          TERRAIN_SHAPE *shape = shapes[3].shape;
          if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
               local_max_z >= shape->min_z && shape->max_z > local_min_z &&
               local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
              cursor < limit &&
              TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
            (cursor++)->shape = shape;
            ++shape_count;
          }
        }
        shapes += 4;
        remaining -= 4;
      }
      while (remaining > 0) {
        TERRAIN_SHAPE *shape = shapes->shape;
        if ((local_max_x >= shape->min_x && shape->max_x > local_min_x &&
             local_max_z >= shape->min_z && shape->max_z > local_min_z &&
             local_max_y >= shape->min_y && shape->max_y > local_min_y) &&
            cursor < limit && TERRAIN_SHAPE_MATERIAL_OK(shape, terrain_mask)) {
          (cursor++)->shape = shape;
          ++shape_count;
        }
        ++shapes;
        --remaining;
      }

      if (shape_count != 0) {
        group_header->header.shape_count = (i16)shape_count;
        group_header->header.terrain_group = (i16)(group_index);
        group_header = cursor;
        cursor++;
        shape_count = 0;
      }
    } else {
      shapes += handle[0];
    }
    handle = ((i16 *)(shapes));
  }
  group_header->header.shape_count = 0;
  group_header->header.terrain_group = 0;
  WallSplCount = 0;
  wall_count = 0;
  walls = ((TERRAIN_WALL_POINT **)(handle)) + 1;
  min_x = min_x - 0.02f;
  min_z = min_z - 0.02f;
  max_x = max_x + 0.02f;
  max_z = max_z + 0.02f;
  wall_list = WallSplList;
  while (*walls != NULL) {
    if ((((*walls)[0].position.x >= min_x && (*walls)[1].position.x <= max_x) ||
         ((*walls)[1].position.x >= min_x &&
          (*walls)[0].position.x <= max_x)) &&
        (((*walls)[0].position.z >= min_z && (*walls)[1].position.z <= max_z) ||
         ((*walls)[1].position.z >= min_z &&
          (*walls)[0].position.z <= max_z)) &&
        wall_count < 64) {
      wall_list[wall_count++] = (*walls)[0];
      wall_list[wall_count++] = (*walls)[1];
    }
    ++walls;
  }
  WallSplCount = wall_count;
  TerrPlatDis = -1;
}

// FUNCTION: LEGOBATMAN 0x00577320
f32 NewShadowHandelEx(NUVEC *position, f32 a, f32 height_above,
                      f32 height_below, i32 terrain_mask, i16 *handle) {
  if (CurTerr == NULL)
    return 2000000.0f;
  if (handle == NULL)
    return 0.0f;
  EShadRoofY = 2000000.0f;
  EShadY = 2000000.0f;
  EShadNorm.y = 1.0f;
  TerrPolyObj = -1;
  ShadRoofY = 2000000.0f;
  castnum = -1;
  ecastnum = -1;
  ShadNorm.y = 1.0f;
  EShadRoofPoly = NULL;
  eshadhit = 0;
  EShadPoly = NULL;
  ShadRoofPoly = NULL;
  shadhit = 0;
  ShadPoly = NULL;
  TerI = (TerrainQuery_s *)NuScratchAlloc32(sizeof(TerrainQuery_s));
  TerI->object_scale = 1.0f;
  TerI->object_scale_sq = 1.0f;
  TerI->inverse_object_scale = 1.0f;
  TerI->inverse_object_scale_sq = 1.0f;
  TerI->collision_radius = 0.1f;
  TerI->inverse_collision_radius = 10.0f;
  TerI->collision_radius_sq = 0.010000001f;
  TerI->position.x = position->x;
  TerI->position.y = position->y - 20.0;
  TerI->position.z = position->z;
  TerI->object_index = -1;
  TerI->scan_result = 1;
  TerI->movement.x = TerI->movement.z = 0.0f;
  TerI->movement.y = 40.0f;
  ScaleTerrain = ScaleTerrainT1;
  {
    NUVEC local = *position;
    ScanTerrainHandel(terrain_mask, handle);
    NewCast(&local, height_above, height_below);
    NuScratchRelease();
    NuTerrPlatsOff = 0;
    return local.y;
  }
}

// FUNCTION: LEGOBATMAN 0x00577480
i32 TerrainPlatId(void) { return plathitid; }

// FUNCTION: LEGOBATMAN 0x00577490
void TerrainPlatGetMtx(i32 index, f32 **previous, void **current) {
  if (index > -1) {
    *previous = &CurTerr->platforms[index].previous_matrix.m00;
    *current = CurTerr->platforms[index].scene_object;
  }
}

// STUB: LEGOBATMAN 0x00577680
void ScanTerrainPlatform(i32 group_index, i32 terrain_mask) {
  TERRAIN_SCAN_WORD *group_header;
  TERRAIN_SCAN_WORD *cursor;
  TERRAIN_SCAN_WORD *limit;
  i32 shape_count;
  i32 scaled_count;
  f32 max_x;
  f32 min_x;
  f32 max_y;
  f32 min_y;
  f32 max_z;
  f32 min_z;
  f32 scan_radius_sq;
  f32 scan_radius;
  NUVEC4 *vertices;
  TERRAIN_GROUP *group;
  TERRAIN_PLATFORM *platform;
  f32 local_min_x;
  f32 local_max_x;
  f32 local_min_z;
  f32 local_max_z;
  f32 local_min_y;
  f32 local_max_y;

  scaled_count = 0;
  vertices = ((NUVEC4 *)((((u32)(NuScratchAlloc32(0xd0))) + 31) & ~15u));
  ScaleTerrain = ScaleTerrainT1;
  group_header = (TERRAIN_SCAN_WORD *)TerI->scan_list_storage;
  cursor = ((TERRAIN_SCAN_WORD *)(TerI->scan_list_storage)) + 1;
  limit = cursor + 508;
  shape_count = 0;
  platinrange = 0;
  TerI->scan_group_index = -1;
  switch (TerI->scan_result) {
  default: {
    f32 reach;
    f32 movement_sq = TerI->movement.x * TerI->movement.x +
                      TerI->movement.y * TerI->movement.y +
                      TerI->movement.z * TerI->movement.z;
    reach = (f32)(0.02f + TerI->collision_radius_sq + movement_sq);
    max_x = TerI->position.x + reach;
    max_y = TerI->position.y + TerI->object_scale * reach;
    max_z = TerI->position.z + reach;
    min_x = TerI->position.x - reach;
    min_y = TerI->position.y - TerI->object_scale * reach;
    min_z = TerI->position.z - reach;
    scan_radius = NuFsqrt((f32)(reach + 1.0));
    break;
  }
  case 1: {
    f32 extent_sq;
    if (TerI->movement.x > 0.0f) {
      min_x = (f32)(TerI->position.x - 0.02f - TerI->collision_radius);
      max_x = (f32)(TerI->movement.x + TerI->position.x + 0.02f +
                    TerI->collision_radius);
    } else {
      min_x = (f32)(TerI->movement.x + TerI->position.x - 0.02f -
                    TerI->collision_radius);
      max_x = (f32)(TerI->position.x + 0.02f + TerI->collision_radius);
    }
    if (TerI->movement.y > 0.0f) {
      min_y = (f32)(TerI->position.y - 0.02f - TerI->collision_radius);
      max_y = (f32)(TerI->movement.y + TerI->position.y + 0.02f +
                    TerI->collision_radius);
    } else {
      min_y = (f32)(TerI->movement.y + TerI->position.y - 0.02f -
                    TerI->collision_radius);
      max_y = (f32)(TerI->position.y + 0.02f + TerI->collision_radius);
    }
    if (TerI->movement.z > 0.0f) {
      min_z = (f32)(TerI->position.z - 0.02f - TerI->collision_radius);
      max_z = (f32)(TerI->movement.z + TerI->position.z + 0.02f +
                    TerI->collision_radius);
    } else {
      min_z = (f32)(TerI->movement.z + TerI->position.z - 0.02f -
                    TerI->collision_radius);
      max_z = (f32)(TerI->position.z + 0.02f + TerI->collision_radius);
    }
    extent_sq = (min_x - max_x) * (min_x - max_x) +
                (min_y - max_y) * (min_y - max_y) +
                (min_z - max_z) * (min_z - max_z);
    scan_radius =
        NuFsqrt((f32)(extent_sq + (TerI->collision_radius + (f64)1.02f)));
    break;
  }
  }
  TerI->scan_list = group_header;
  min_x = (f32)(min_x - 0.05f);
  max_x = (f32)(max_x + 0.05f);
  min_y = (f32)(min_y - 0.05f);
  max_y = (f32)(max_y + 0.05f);
  min_z = (f32)(min_z - 0.05f);
  max_z = (f32)(max_z + 0.05f);
  group = &CurTerr->groups[group_index];
  platform = &TERRAIN_GROUP_PLATFORM(group);
  if (platform->scene_object != NULL) {
    if (TERRAIN_GROUP_MATRIX(group)->m30 >
        TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) {
      local_min_x = min_x - group->origin.x;
      local_max_x = (f32)((TERRAIN_GROUP_MATRIX(group)->m30 -
                           TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) *
                              1.5 +
                          max_x - group->origin.x);
    } else {
      local_max_x = max_x - group->origin.x;
      local_min_x = (f32)((TERRAIN_GROUP_MATRIX(group)->m30 -
                           TERRAIN_GROUP_PLATFORM(group).previous_matrix.m30) *
                              1.5 +
                          min_x - group->origin.x);
    }
    if (TERRAIN_GROUP_MATRIX(group)->m31 >
        TERRAIN_GROUP_PLATFORM(group).previous_matrix.m31) {
      local_min_y = min_y - group->origin.y;
      local_max_y = (f32)((TERRAIN_GROUP_MATRIX(group)->m31 -
                           TERRAIN_GROUP_PLATFORM(group).previous_matrix.m31) *
                              1.5 +
                          max_y - group->origin.y);
    } else {
      local_max_y = max_y - group->origin.y;
      local_min_y = (f32)((TERRAIN_GROUP_MATRIX(group)->m31 -
                           TERRAIN_GROUP_PLATFORM(group).previous_matrix.m31) *
                              1.5 +
                          min_y - group->origin.y);
    }
    if (TERRAIN_GROUP_MATRIX(group)->m32 >
        TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) {
      local_min_z = min_z - group->origin.z;
      local_max_z = (f32)((TERRAIN_GROUP_MATRIX(group)->m32 -
                           TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) *
                              1.5 +
                          max_z - group->origin.z);
    } else {
      local_max_z = max_z - group->origin.z;
      local_min_z = (f32)((TERRAIN_GROUP_MATRIX(group)->m32 -
                           TERRAIN_GROUP_PLATFORM(group).previous_matrix.m32) *
                              1.5 +
                          min_z - group->origin.z);
    }
  } else {
    local_max_x = max_x - group->origin.x;
    local_min_x = min_x - group->origin.x;
    local_max_y = max_y - group->origin.y;
    local_min_y = min_y - group->origin.y;
    local_max_z = max_z - group->origin.z;
    local_min_z = min_z - group->origin.z;
  }
  if ((platform->rotating)) {
    f64 dy =
        ((min_y + max_y) * 0.5 - group->origin.y) * TerI->inverse_object_scale;
    f64 dx = (min_x + max_x) * 0.5 - group->origin.x;
    f64 dz = (min_z + max_z) * 0.5 - group->origin.z;
    // Reuses the local minimum X slot for the distance, so the vertex test
    // below sees it.
    local_min_x = dx * dx + dy * dy + dz * dz;
    if (group->chunk_type != -1 &&
        local_min_x <
            (group->radius + scan_radius) * (group->radius + scan_radius)) {
      TERRAIN_SHAPE_BATCH *batch = group->data;
      while (batch->marker >= 0) {
        i32 count = batch->shape_count;
        TERRAIN_SHAPE *source = (TERRAIN_SHAPE *)(batch + 1);
        i32 remaining;
        for (remaining = count; remaining > 0; --remaining, ++source) {
          f32 length;
          f32 inverse;
          platinrange = 1;
          if (cursor >= limit ||
              !TERRAIN_SHAPE_MATERIAL_OK(source, terrain_mask)) {
            continue;
          }
          vertices[0].x = source->vectors[0].x;
          vertices[0].y = source->vectors[0].y;
          vertices[0].z = source->vectors[0].z;
          vertices[0].w = 0.0f;
          vertices[1].x = source->vectors[1].x;
          vertices[1].y = source->vectors[1].y;
          vertices[1].z = source->vectors[1].z;
          vertices[1].w = 0.0f;
          vertices[2].x = source->vectors[2].x;
          vertices[2].y = source->vectors[2].y;
          vertices[2].z = source->vectors[2].z;
          vertices[2].w = 0.0f;
          NuVec4MtxTransformVU0x3(vertices, vertices,
                                  TERRAIN_GROUP_MATRIX(group));
          if (source->normals[1].y < 65535.0) {
            vertices[3].x = source->vectors[3].x;
            vertices[3].y = source->vectors[3].y;
            vertices[3].z = source->vectors[3].z;
            vertices[3].w = 0.0f;
            NuVec4MtxTransformVU0(&vertices[3], &vertices[3],
                                  TERRAIN_GROUP_MATRIX(group));
          } else {
            vertices[3] = vertices[2];
          }
          if (!((vertices[0].x > local_min_x || vertices[1].x > local_min_x ||
                 vertices[2].x > local_min_x || vertices[3].x > local_min_x) &&
                (vertices[0].x < local_max_x || vertices[1].x < local_max_x ||
                 vertices[2].x < local_max_x || vertices[3].x < local_max_x) &&
                (vertices[0].z > local_min_z || vertices[1].z > local_min_z ||
                 vertices[2].z > local_min_z || vertices[3].z > local_min_z) &&
                (vertices[0].z < local_max_z || vertices[1].z < local_max_z ||
                 vertices[2].z < local_max_z || vertices[3].z < local_max_z))) {
            continue;
          }
          memcpy(ScaleTerrain[scaled_count].material, source->material, 4);
          ScaleTerrain[scaled_count].vectors[0].x = vertices[0].x;
          ScaleTerrain[scaled_count].vectors[0].z = vertices[0].z;
          ScaleTerrain[scaled_count].vectors[0].y =
              (group->origin.y + vertices[0].y) * TerI->inverse_object_scale -
              group->origin.y;
          ScaleTerrain[scaled_count].vectors[1].x = vertices[1].x;
          ScaleTerrain[scaled_count].vectors[1].z = vertices[1].z;
          ScaleTerrain[scaled_count].vectors[1].y =
              (vertices[1].y + group->origin.y) * TerI->inverse_object_scale -
              group->origin.y;
          ScaleTerrain[scaled_count].vectors[2].x = vertices[2].x;
          ScaleTerrain[scaled_count].vectors[2].z = vertices[2].z;
          ScaleTerrain[scaled_count].vectors[2].y =
              (vertices[2].y + group->origin.y) * TerI->inverse_object_scale -
              group->origin.y;
          if (source->normals[1].y < 65535.0) {
            f32 length;
            f32 inverse;
            ScaleTerrain[scaled_count].vectors[3].x = vertices[3].x;
            ScaleTerrain[scaled_count].vectors[3].z = vertices[3].z;
            ScaleTerrain[scaled_count].vectors[3].y =
                (vertices[3].y + group->origin.y) * TerI->inverse_object_scale -
                group->origin.y;
            vertices[0].x = ScaleTerrain[scaled_count].vectors[1].x -
                            ScaleTerrain[scaled_count].vectors[3].x;
            vertices[0].y = ScaleTerrain[scaled_count].vectors[1].y -
                            ScaleTerrain[scaled_count].vectors[3].y;
            vertices[0].z = ScaleTerrain[scaled_count].vectors[1].z -
                            ScaleTerrain[scaled_count].vectors[3].z;
            vertices[1].x = ScaleTerrain[scaled_count].vectors[2].x -
                            ScaleTerrain[scaled_count].vectors[3].x;
            vertices[1].y = ScaleTerrain[scaled_count].vectors[2].y -
                            ScaleTerrain[scaled_count].vectors[3].y;
            vertices[1].z = ScaleTerrain[scaled_count].vectors[2].z -
                            ScaleTerrain[scaled_count].vectors[3].z;
            {
              NUVEC *cross_a = (NUVEC *)&vertices[0];
              NUVEC *cross_b = (NUVEC *)&vertices[1];
              NUVEC cross;
              cross.x = cross_b->z * cross_a->y - cross_b->y * cross_a->z;
              cross.y = cross_a->z * cross_b->x - cross_b->z * cross_a->x;
              cross.z = cross_b->y * cross_a->x - cross_b->x * cross_a->y;
              ScaleTerrain[scaled_count].normals[1] = cross;
            }
            length = NuFsqrt(ScaleTerrain[scaled_count].normals[1].x *
                                 ScaleTerrain[scaled_count].normals[1].x +
                             ScaleTerrain[scaled_count].normals[1].y *
                                 ScaleTerrain[scaled_count].normals[1].y +
                             ScaleTerrain[scaled_count].normals[1].z *
                                 ScaleTerrain[scaled_count].normals[1].z);
            inverse = length != 0.0f ? 1.0f / length : 0.0f;
            ScaleTerrain[scaled_count].normals[1].x *= inverse;
            ScaleTerrain[scaled_count].normals[1].y *= inverse;
            ScaleTerrain[scaled_count].normals[1].z *= inverse;
          } else {
            ScaleTerrain[scaled_count].normals[1].y = 65536.0f;
          }
          vertices[0].x = ScaleTerrain[scaled_count].vectors[2].x -
                          ScaleTerrain[scaled_count].vectors[0].x;
          vertices[0].y = ScaleTerrain[scaled_count].vectors[2].y -
                          ScaleTerrain[scaled_count].vectors[0].y;
          vertices[0].z = ScaleTerrain[scaled_count].vectors[2].z -
                          ScaleTerrain[scaled_count].vectors[0].z;
          vertices[1].x = ScaleTerrain[scaled_count].vectors[1].x -
                          ScaleTerrain[scaled_count].vectors[0].x;
          vertices[1].y = ScaleTerrain[scaled_count].vectors[1].y -
                          ScaleTerrain[scaled_count].vectors[0].y;
          vertices[1].z = ScaleTerrain[scaled_count].vectors[1].z -
                          ScaleTerrain[scaled_count].vectors[0].z;
          {
            NUVEC *cross_a = (NUVEC *)&vertices[0];
            NUVEC *cross_b = (NUVEC *)&vertices[1];
            NUVEC cross;
            cross.x = cross_b->z * cross_a->y - cross_b->y * cross_a->z;
            cross.y = cross_a->z * cross_b->x - cross_b->z * cross_a->x;
            cross.z = cross_b->y * cross_a->x - cross_b->x * cross_a->y;
            ScaleTerrain[scaled_count].normals[0] = cross;
          }
          length = NuFsqrt(ScaleTerrain[scaled_count].normals[0].x *
                               ScaleTerrain[scaled_count].normals[0].x +
                           ScaleTerrain[scaled_count].normals[0].y *
                               ScaleTerrain[scaled_count].normals[0].y +
                           ScaleTerrain[scaled_count].normals[0].z *
                               ScaleTerrain[scaled_count].normals[0].z);
          inverse = length != 0.0f ? 1.0f / length : 0.0f;
          ScaleTerrain[scaled_count].normals[0].x *= inverse;
          ScaleTerrain[scaled_count].normals[0].y *= inverse;
          ScaleTerrain[scaled_count].normals[0].z *= inverse;
          (cursor++)->shape = &ScaleTerrain[scaled_count];
          ++shape_count;
          ++scaled_count;
        }
        batch = ((TERRAIN_SKIN_STREAM *)(source));
      }
      if (shape_count != 0) {
        group_header->header.shape_count = (i16)shape_count;
        group_header->header.terrain_group = (i16)group_index;
        group_header = cursor;
      }
    }
  } else {
    if (local_max_x >= group->bounds_min.x &&
        local_max_y >= group->bounds_min.y &&
        local_max_z >= group->bounds_min.z &&
        local_min_x <= group->bounds_max.x &&
        local_min_y < group->bounds_max.y &&
        local_min_z < group->bounds_max.z && group->chunk_type != -1) {
      TERRAIN_SHAPE_BATCH *batch = group->data;
      while (batch->marker >= 0) {
        i32 count = batch->shape_count;
        TERRAIN_SHAPE *source = (TERRAIN_SHAPE *)(batch + 1);
        if (local_max_x >= batch->min_x && batch->max_x > local_min_x &&
            local_max_z >= batch->min_z && batch->max_z > local_min_z) {
          i32 remaining;
          for (remaining = count; remaining > 0; --remaining, ++source) {
            if (!(local_max_x >= source->min_x && source->max_x > local_min_x &&
                  local_max_z >= source->min_z && source->max_z > local_min_z &&
                  local_max_y >= source->min_y &&
                  source->max_y > local_min_y)) {
              continue;
            }
            platinrange = 1;
            if (cursor >= limit ||
                !TERRAIN_SHAPE_MATERIAL_OK(source, terrain_mask)) {
              continue;
            }
            if (TerI->object_scale == 1.0f) {
              (cursor++)->shape = source;
              ++shape_count;
            } else {
              f32 inverse;
              memcpy(ScaleTerrain[scaled_count].material, source->material, 4);
              ScaleTerrain[scaled_count].vectors[0].x = source->vectors[0].x;
              ScaleTerrain[scaled_count].vectors[0].z = source->vectors[0].z;
              ScaleTerrain[scaled_count].vectors[0].y =
                  (source->vectors[0].y + group->origin.y) *
                      TerI->inverse_object_scale -
                  group->origin.y;
              ScaleTerrain[scaled_count].vectors[1].x = source->vectors[1].x;
              ScaleTerrain[scaled_count].vectors[1].z = source->vectors[1].z;
              ScaleTerrain[scaled_count].vectors[1].y =
                  (source->vectors[1].y + group->origin.y) *
                      TerI->inverse_object_scale -
                  group->origin.y;
              ScaleTerrain[scaled_count].vectors[2].x = source->vectors[2].x;
              ScaleTerrain[scaled_count].vectors[2].z = source->vectors[2].z;
              ScaleTerrain[scaled_count].vectors[2].y =
                  (source->vectors[2].y + group->origin.y) *
                      TerI->inverse_object_scale -
                  group->origin.y;
              if (source->normals[1].y < 65535.0) {
                f32 inverse;
                ScaleTerrain[scaled_count].vectors[3].x = source->vectors[3].x;
                ScaleTerrain[scaled_count].vectors[3].z = source->vectors[3].z;
                ScaleTerrain[scaled_count].vectors[3].y =
                    (source->vectors[3].y + group->origin.y) *
                        TerI->inverse_object_scale -
                    group->origin.y;
                inverse = NuFdiv(
                    1.0f, NuFsqrt(source->normals[1].x * source->normals[1].x +
                                  source->normals[1].y * source->normals[1].y *
                                      TerI->object_scale_sq +
                                  source->normals[1].z * source->normals[1].z));
                ScaleTerrain[scaled_count].normals[1].x =
                    source->normals[1].x * inverse;
                ScaleTerrain[scaled_count].normals[1].y =
                    TerI->object_scale * source->normals[1].y * inverse;
                ScaleTerrain[scaled_count].normals[1].z =
                    inverse * source->normals[1].z;
              } else {
                ScaleTerrain[scaled_count].normals[1].y = 65536.0f;
              }
              inverse = NuFdiv(
                  1.0f, NuFsqrt(source->normals[0].x * source->normals[0].x +
                                source->normals[0].y * source->normals[0].y *
                                    TerI->object_scale_sq +
                                source->normals[0].z * source->normals[0].z));
              ScaleTerrain[scaled_count].normals[0].x =
                  source->normals[0].x * inverse;
              ScaleTerrain[scaled_count].normals[0].y =
                  TerI->object_scale * source->normals[0].y * inverse;
              ScaleTerrain[scaled_count].normals[0].z =
                  inverse * source->normals[0].z;
              (cursor++)->shape = &ScaleTerrain[scaled_count];
              ++shape_count;
              ++scaled_count;
            }
          }
        } else {
          source += count;
        }
        batch = ((TERRAIN_SKIN_STREAM *)(source));
      }
      if (shape_count != 0) {
        group_header->header.shape_count = (i16)shape_count;
        group_header->header.terrain_group = (i16)group_index;
        group_header = cursor;
      }
    }
  }
  NuScratchRelease();
  group_header->header.shape_count = 0;
  group_header->header.terrain_group = 0;
}

// FUNCTION: LEGOBATMAN 0x00578720
void DrawHitTerrain(void) {
  i16 *scan;
  if (CurTerr == NULL)
    return;
  TerI = NuScratchAlloc32(sizeof(TerrainQuery_s));
  scan = (i16 *)TerI->scan_list_storage;
  for (;;) {
    while (scan[0] > 0) {
      i32 count = scan[0];
      TERRAIN_SHAPE **surfaces = (TERRAIN_SHAPE **)(scan + 2);
      for (; count > 0; count--, surfaces++) {
        i16 group = scan[1];
        TERRAIN_SHAPE *surface = *surfaces;
        if (CurTerr->groups[group].chunk_type == 0)
          TerrDraw(surface, group);
        else
          TerrDrawPlat(surface, group);
      }
      scan = (i16 *)surfaces;
    }
    if (scan[0] >= 0)
      break;
    do {
      scan = (i16 *)((u8 *)scan + abs(scan[0]) * 4 + 4);
    } while (scan[0] < 0);
  }
  NuScratchRelease();
}

// STUB: LEGOBATMAN 0x005787d0
void TerrainSkinPrepareGroup(i32 group_index, u8 *stream, PLATSKININFO *info) {
  TERRAIN_SKIN_STREAM *output = (TERRAIN_SKIN_STREAM *)stream;
  TERRAIN_GROUP *group;
  TERRAIN_SKIN_STREAM *input;
  TERRAIN_SHAPE *source;
  TERRAIN_SHAPE *polygon;
  NUVEC *p;
  NUVEC transformed;
  i32 count;
  i32 vertex;
  i32 bytes;
  f32 z;
  f32 length_squared;
  f32 min_x;
  f32 min_y;
  f32 min_z;
  f32 max_x;
  f32 max_y;
  f32 max_z;
  f32 radius_squared;
  if (CurTerr == NULL || group_index < 0) {
    return;
  }
  min_x = min_y = min_z = 123456789.0f;
  group = &CurTerr->groups[group_index];
  max_x = max_y = max_z = -123456789.0f;
  radius_squared = 0.0f;
  if (group->chunk_type == 0 || group->chunk_type == 1) {
    input = group->data;
    while (input->kind >= 0) {
      output->kind = input->kind;
      output->count = input->count;
      count = input->count;
      source = input->polygons;
      polygon = output->polygons;
      for (; count > 0; --count) {
        NUVEC a;
        NUVEC b;
        f32 squared;
        f32 inverse;
        if (source->normals[1].y > 65535.0) {
          vertex = 2;
        } else {
          vertex = 3;
        }
        *polygon = *source;
        for (p = &polygon->vectors[vertex]; vertex >= 0; --vertex, --p) {
          *p = *TerrainSkin(
              &transformed, info,
              &source->vectors[SkinFlipTab[vertex + info->mirrored * 4]], -1.0f,
              info->flags);
          p->x = p->x - ((NUMTX *)info->matrix)->m30;
          p->y = p->y - ((NUMTX *)info->matrix)->m31;
          z = p->z - ((NUMTX *)info->matrix)->m32;
          p->z = z;
          if (p->x < min_x) {
            min_x = p->x;
          }
          if (p->x > max_x) {
            max_x = p->x;
          }
          if (p->y < min_y) {
            min_y = p->y;
          }
          if (p->y > max_y) {
            max_y = p->y;
          }
          if (z < min_z) {
            min_z = z;
          }
          if (z > max_z) {
            max_z = z;
          }
          length_squared = p->x * p->x + p->y * p->y + z * z;
          if (radius_squared < length_squared) {
            radius_squared = length_squared;
          }
        }
        if (source->normals[1].y < 65535.0) {
          NUVEC a;
          NUVEC b;
          f32 squared;
          f32 inverse;
          a.x = polygon->vectors[1].x - polygon->vectors[3].x;
          a.y = polygon->vectors[1].y - polygon->vectors[3].y;
          a.z = polygon->vectors[1].z - polygon->vectors[3].z;
          b.x = polygon->vectors[2].x - polygon->vectors[3].x;
          b.y = polygon->vectors[2].y - polygon->vectors[3].y;
          b.z = polygon->vectors[2].z - polygon->vectors[3].z;
          polygon->normals[1] = TerCrossProduct(&a, &b);
          squared = polygon->normals[1].x * polygon->normals[1].x +
                    polygon->normals[1].y * polygon->normals[1].y +
                    polygon->normals[1].z * polygon->normals[1].z;
          inverse = squared != 0.0f ? 1.0f / NuFsqrt(squared) : 0.0f;
          polygon->normals[1].x = polygon->normals[1].x * inverse;
          polygon->normals[1].y = polygon->normals[1].y * inverse;
          polygon->normals[1].z = polygon->normals[1].z * inverse;
        }
        a.x = polygon->vectors[2].x - polygon->vectors[0].x;
        a.y = polygon->vectors[2].y - polygon->vectors[0].y;
        a.z = polygon->vectors[2].z - polygon->vectors[0].z;
        b.x = polygon->vectors[1].x - polygon->vectors[0].x;
        b.y = polygon->vectors[1].y - polygon->vectors[0].y;
        b.z = polygon->vectors[1].z - polygon->vectors[0].z;
        polygon->normals[0] = TerCrossProduct(&a, &b);
        squared = polygon->normals[0].x * polygon->normals[0].x +
                  polygon->normals[0].y * polygon->normals[0].y +
                  polygon->normals[0].z * polygon->normals[0].z;
        inverse = squared != 0.0f ? 1.0f / NuFsqrt(squared) : 0.0f;
        polygon->normals[0].x = polygon->normals[0].x * inverse;
        polygon->normals[0].y = polygon->normals[0].y * inverse;
        polygon->normals[0].z = polygon->normals[0].z * inverse;
        ++source;
        ++polygon;
      }
      input = (TERRAIN_SKIN_STREAM *)source;
      output = (TERRAIN_SKIN_STREAM *)polygon;
    }
    output->kind = -1;
    output->count = -1;
    bytes = ((u8 *)input - (u8 *)group->data) + 4;
  } else {
    bytes = 0;
  }
  group->origin.x = ((NUMTX *)info->matrix)->m30;
  group->origin.y = ((NUMTX *)info->matrix)->m31;
  group->origin.z = ((NUMTX *)info->matrix)->m32;
  group->bounds_min.x = min_x - (f64)0.1f + group->origin.x;
  group->bounds_min.y = min_y - (f64)0.1f + group->origin.y;
  group->bounds_min.z = min_z - (f64)0.1f + group->origin.z;
  group->bounds_max.x = max_x + (f64)0.1f + group->origin.x;
  group->bounds_max.y = max_y + (f64)0.1f + group->origin.y;
  group->bounds_max.z = max_z + (f64)0.1f + group->origin.z;
  group->radius = NuFsqrt(radius_squared);
  if (bytes > PlatSkinMaxSize) {
    PlatSkinMaxSize = bytes;
  }
}

// from saga-pc gameapi/gameliball.cpp (TerrainSkinInitArena there)
// FUNCTION: LEGOBATMAN 0x00578d20
void PlatSkinMemRigister(void *start, void *end, i32 maximum) {
  PlatSkinInfo = start;
  PlatSkinMem = (u8 *)(PlatSkinInfo + maximum);
  PlatSkinMaxSize = 0;
  PlatSkinMax = maximum;
  PlatSkinCnt = 0;
  PlatSkinMemEnd = end;
  PlatSkinResetTotal = CurTerr->group_count;
}

// FUNCTION: LEGOBATMAN 0x00578d70
void PlatSkinMemReset(void) {
  i32 i;
  if (PlatSkinResetTotal >= 0) {
    CurTerr->group_count = PlatSkinResetTotal;
    for (i = 0; i < 16; i++)
      CurTerr->index_levels[i].entry_count = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00578db0
i32 TerrainSkinCreateInfo(NUMTX *matrix, void *blend, void *sample_rows,
                          f32 scale, i32 source_scene_index, i16 mode,
                          TERRSET *source_terrain) {
  i32 count;
  i32 index;
  i32 found;
  if (CurTerr == NULL || source_terrain == NULL)
    return -1;
  count = CurTerr->group_count;
  if (count >= CurTerr->max_groups)
    return -3;
  if (matrix == NULL || blend == NULL)
    return -4;
  if (PlatSkinCnt >= PlatSkinMax)
    return -5;
  found = -1;
  for (index = 0; index < source_terrain->max_platforms; ++index) {
    if (source_terrain->platforms[index].scene_object != NULL &&
        source_terrain->platforms[index].scene_object_index ==
            source_scene_index) {
      found = index;
      break;
    }
  }
  if (found == -1)
    return -6;
  CurTerr->groups[count] =
      source_terrain
          ->groups[source_terrain->platforms[found].terrain_group_index];
  CurTerr->groups[CurTerr->group_count].chunk_type = 0;
  PlatSkinInfo[PlatSkinCnt].matrix = matrix;
  PlatSkinInfo[PlatSkinCnt].skin_data = blend;
  PlatSkinInfo[PlatSkinCnt].matrix_data = sample_rows;
  PlatSkinInfo[PlatSkinCnt].scale = scale;
  PlatSkinInfo[PlatSkinCnt].flags = mode;
  if (matrix->m20 * matrix->m02 - matrix->m22 * matrix->m00 > 0.0)
    PlatSkinInfo[PlatSkinCnt].mirrored = 1;
  else
    PlatSkinInfo[PlatSkinCnt].mirrored = 0;
  TerrainSkinPrepareGroup(CurTerr->group_count, PlatSkinMem,
                          &PlatSkinInfo[PlatSkinCnt]);
  PlatSkinInfo[PlatSkinCnt].terrain_group = CurTerr->group_count;
  PlatSkinInfo[PlatSkinCnt].terrain_data =
      CurTerr->groups[CurTerr->group_count].data;
  CurTerr->groups[CurTerr->group_count].scene_index = (i16)(-1 - PlatSkinCnt);
  CurTerr->groups[CurTerr->group_count].data = NULL;
  ++CurTerr->group_count;
  ++PlatSkinCnt;
  return CurTerr->group_count - 1;
}

// FUNCTION: LEGOBATMAN 0x00578fe0
i32 TerrainSkinCreateInfoCurrent(NUMTX *matrix, void *blend, void *sample_rows,
                                 f32 scale, i32 source_scene_index, i16 mode) {
  return TerrainSkinCreateInfo(matrix, blend, sample_rows, scale,
                               source_scene_index, mode, CurTerr);
}

// FUNCTION: LEGOBATMAN 0x00579600
TERRAIN_GROUP *TerrainGetModelByInst(i32 instance) {
  i32 i;
  i32 found = -1;
  if (CurTerr == NULL)
    return NULL;
  for (i = 0; i < CurTerr->max_platforms; i++) {
    TERRAIN_PLATFORM *platform = &CurTerr->platforms[i];
    if (platform->scene_object != NULL &&
        platform->scene_object_index == instance) {
      found = i;
      break;
    }
  }
  if (found == -1)
    return NULL;
  return &CurTerr->groups[CurTerr->platforms[found].terrain_group_index];
}

// FUNCTION: LEGOBATMAN 0x00579670
char *TerrErrorString(i32 error) {
  i32 index = -error;
  if (index >= 7)
    index = 0;
  return errstr[index];
}

typedef struct TerrSndInfo40 {
  char pad0[0x14];
  i16 group;
  char pad16[0x40 - 0x16];
} TerrSndInfo40;
typedef struct TerrSndGroup8 {
  i16 start;
  i16 count;
  i32 pad4;
} TerrSndGroup8;
extern TerrSndInfo40 *g_soundInfo;
extern TerrSndGroup8 g_groups[];
extern i16 g_groupBuffer[];

// FUNCTION: LEGOBATMAN 0x005796f0
void TerrainForEachSoundId(i32 *list, void (*cb)(i32)) {
  i32 id;
  i32 g;
  i32 i;
  i32 n;
  if (g_soundInfo == NULL) {
    return;
  }
  id = *list;
  if (id == -1) {
    return;
  }
  do {
    list++;
    if (id >= 0) {
      cb(id);
      g = g_soundInfo[id].group;
      if (g != -1) {
        n = g_groups[g].count;
        for (i = 0; i < n; i++) {
          cb(g_groupBuffer[g_groups[g].start + i]);
        }
      }
    }
    id = *list;
  } while (id != -1);
}
