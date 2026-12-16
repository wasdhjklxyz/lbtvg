// gameapi/terrain_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005c8060
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c8100
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct LEVELDATA_s {
  unsigned char pad0[0x64];
  u32 flags; // 0x64
  unsigned char pad68[0xa2 - 0x68];
  u16 max_ter_platforms; // 0xa2
  u16 max_ter_groups;    // 0xa4
} LEVELDATA;

typedef struct PORTALDOOR_s {
  u32 pad0[3];
  u16 flags; // 0xc
  u16 pade;
} PORTALDOOR;

typedef struct WORLDINFO_s {
  unsigned char pad0[0x80];
  char config_file[0x84]; // 0x80
  u32 giz_buffer;         // 0x104
  void *giz_buffer_end;   // 0x108
  unsigned char pad10c[0x114 - 0x10c];
  i32 loaded; // 0x114
  unsigned char pad118[0x120 - 0x118];
  i32 level_idx; // 0x120
  unsigned char pad124[0x12c - 0x124];
  LEVELDATA *current_level; // 0x12c
  unsigned char pad130[0x140 - 0x130];
  struct WorldScene_s *current_gscn; // 0x140
  unsigned char pad144[0x2964 - 0x144];
  void *terrain; // 0x2964
  unsigned char pad2968[0x29d4 - 0x2968];
  u8 room_visibility_flag; // 0x29d4
  u8 rooms_visible[0x100]; // 0x29d5
  unsigned char pad2ad5[3];
  u8 *rooms_visible_ptr; // 0x2ad8
  i32 unk2adc;           // 0x2adc
  unsigned char pad2ae0[0x2ae4 - 0x2ae0];
  i32 page_anim;  // 0x2ae4
  i32 page_grass; // 0x2ae8
  unsigned char pad2aec[0x51bc - 0x2aec];
  PORTALDOOR *portal_doors; // 0x51bc
  i32 portal_door_count;    // 0x51c0
  unsigned char pad51c4[0x53c8 - 0x51c4];
} WORLDINFO;

// Only the room table is evidenced (WorldInfo_UpdateRoomVisibility).
struct WorldScene_s {
  unsigned char pad0[0x74];
  i32 num_rooms; // 0x74
  u8 *rooms;     // 0x78, 0x18 bytes per room, byte 0x10 bit 2 = visible
};

void *TerrainInitEx(i32 level_idx, u32 *buffer, void *buffer_end, i32 a,
                    char *path, void *gscn, i32 b, u32 groups, u32 groups2,
                    u32 platforms);

i32 NuFileExists(char *name);
i32 edanimLoadPage(char *path, void *scene, i32 unk);

// GLOBAL: LEGOBATMAN 0x00ab39e8
extern WORLDINFO WorldInfo[]; // 0xa790 bytes in all

// FUNCTION: LEGOBATMAN 0x005c8130
void WorldInfo_InitOnce(void) { memset(WorldInfo, 0, 0xa790); }

// GLOBAL: LEGOBATMAN 0x00960894
WORLDINFO *WORLD = &WorldInfo[0];

// from saga legoapi/world/world.cpp
// FUNCTION: LEGOBATMAN 0x005c8150
WORLDINFO *WorldInfo_CurrentlyActive(void) { return WORLD; }

// GLOBAL: LEGOBATMAN 0x00960898
extern WORLDINFO *LWORLD;

// FUNCTION: LEGOBATMAN 0x005c8160
WORLDINFO *WorldInfo_CurrentlyLoading(void) { return LWORLD; }

// FUNCTION: LEGOBATMAN 0x005c8170
i32 WorldInfo_OtherLevel(WORLDINFO *world) {
  WORLDINFO *other = &WorldInfo[0];
  if (world == &WorldInfo[0])
    other = &WorldInfo[1];
  if (other->loaded != 0)
    return other->level_idx;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005c81d0
void WorldInfo_UpdateRoomVisibility(WORLDINFO *world, i32 param) {
  u8 *vis = world->rooms_visible;
  world->room_visibility_flag = 1;
  world->rooms_visible_ptr = vis;
  memset(vis, 0, 0x100);
  WorldScene_s *gscn;
  i32 count;
  if (param == 0 && (gscn = world->current_gscn) != 0 &&
      (count = gscn->num_rooms) > 0) {
    u8 *room = gscn->rooms;
    u8 *out = world->rooms_visible_ptr;
    for (i32 i = 0; i < count; i++) {
      *out = (room[0x10] >> 2) & 1;
      room += 0x18;
      out++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c8240
void WorldInfo_LoadObjectAnimFile(WORLDINFO *world) {
  if (world->page_anim == -1) {
    char path[256];
    sprintf(path, "%s.anm", world->config_file);
    if (NuFileExists(path)) {
      world->page_anim =
          edanimLoadPage(path, world->current_gscn, world->unk2adc);
    }
  }
}

#include "../nu2api/numath/nuvec.h"
struct Line005c8350 {
  f32 x0, y0, z0, x1, y1, z1;
};
struct Wall005c8350 {
  char pad0[8];
  Line005c8350 *line;
};
struct World005c8350 {
  char pad0[0x2b08];
  Wall005c8350 **walls;
};
extern i32 g_unk00963190;
i32 InsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1);
i32 Players_AveragePos(nuvec_s *position, void *socket_position);

struct Obj005c8340 {
  void Destroy();
  Obj005c8340 *Fn(int a);
};
void FUN_00657270(void);

struct WorldScene110 {
  char pad0[0x110];
  i32 f110;
};
struct WorldView140 {
  char pad0[0x140];
  WorldScene110 *scene;
};
extern i32 g_unk00acb764;
void NuPortalInit(void);
void FUN_00731560(WorldScene110 *);
void FUN_006f04f0(WorldScene110 *);

// FUNCTION: LEGOBATMAN 0x005c82d0
void FUN_005c82d0(WorldView140 *w) {
  if (w->scene != 0) {
    if (g_unk00acb764 == 0 && w->scene->f110 == 0) {
      NuPortalInit();
      FUN_00731560(w->scene);
      WorldInfo_UpdateRoomVisibility((WORLDINFO *)w, 0);
    }
    FUN_006f04f0(w->scene);
    if (w->scene->f110 != 0) {
      WorldInfo_UpdateRoomVisibility((WORLDINFO *)w, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c8340
Obj005c8340 *Obj005c8340::Fn(int a) {
  Destroy();
  return this;
}

// STUB: LEGOBATMAN 0x005c8350
static i32 FUN_005c8350(World005c8350 *world, nuvec_s *in_pos, f32 *out, f32 a,
                        f32 b) {
  Wall005c8350 *wall;
  nuvec_s pos;
  if (g_unk00963190 != -1 && (wall = world->walls[g_unk00963190]) != NULL) {
    if (in_pos != NULL) {
      pos = *in_pos;
    } else if (!Players_AveragePos(&pos, NULL)) {
      return 0;
    }
    Line005c8350 *l = wall->line;
    if (InsideLineXZ(pos.x, pos.z, l->x0, l->z0, l->x1, l->z1))
      *out = a;
    else
      *out = b;
    return 1;
  }
  return 0;
}

extern "C" void *bgGetProcActive(void);
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u32 red,
                       u32 green, u32 blue);
f32 NuFmod(f32 a, f32 b);
extern i32 g_unk009cac28;
extern i32 g_unk00ab39d0;
extern char *LDataList;
extern f64 g_unk0086a218, g_unk0086a208, g_unk0085c9d8;

// FUNCTION: LEGOBATMAN 0x005c8670
void LevelStreaming_DrawDebugText(int idx, float time) {
  char buf[128];
  u32 r, g;
  if (g_unk009cac28 != 0 && bgGetProcActive() != 0) {
    if (g_unk00ab39d0 != 0) {
      NuSPrintf(buf, "Aborting ''%s''", LDataList + idx * 0x150 + 0x40);
      r = 0xff;
      g = 0;
    } else {
      NuSPrintf(buf, "Loading ''%s''", LDataList + idx * 0x150 + 0x40);
      r = 0;
      g = 0xff;
    }
    Text3D(
        buf,
        (f32)NuSinApprox(
            (u16)(i32)(NuFmod(time, 0.479f) / g_unk0086a208 * 65536.0)) *
            g_unk0085c9d8,
        NuSinApprox((u16)(i32)(NuFmod(time, 0.43f) / g_unk0086a218 * 65536.0)) *
                g_unk0085c9d8 -
            STATSPOSY,
        1.0f, 0.3f, 0.3f, 0.3f, 0, r, g, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005c8c50
void PortalDoors_Reset(WORLDINFO *world_info) {
  PORTALDOOR *door = world_info->portal_doors;
  if (door != 0) {
    for (i32 i = 0; i < world_info->portal_door_count; i++, door++) {
      door->flags &= ~6;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c8eb0
void LoadTerrainFile(WORLDINFO *world) {
  world->terrain = 0;
  if ((world->current_level->flags & 8) != 0) {
    LEVELDATA *level = world->current_level;
    world->giz_buffer = (world->giz_buffer + 3) & ~3;
    world->terrain = TerrainInitEx(
        world->level_idx, &world->giz_buffer, world->giz_buffer_end, 0,
        world->config_file, world->current_gscn, 0, level->max_ter_groups,
        level->max_ter_groups, level->max_ter_platforms);
  }
}

// GLOBAL: LEGOBATMAN 0x00abe184
extern i32 Grass_Available;

i32 edgraLoadPage(char *path, void *scene, void *terrain, u32 *buffer,
                  void **buffer_end);

// FUNCTION: LEGOBATMAN 0x005c8f30
void LoadGrassFile(WORLDINFO *world) {
  char path[256];

  world->page_grass = -1;
  if (Grass_Available) {
    sprintf(path, "%s.gra", world->config_file);
    if (NuFileExists(path)) {
      world->page_grass =
          edgraLoadPage(path, world->current_gscn, world->terrain,
                        &world->giz_buffer, &world->giz_buffer_end);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_terrain_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#define LOG_INFO(...)

void WorldInfo_Init(WORLDINFO *);

// from saga-pc legoapi/worldinfo.cpp
// FUNCTION: LEGOBATMAN 0x005c9600
void WorldInfo_Activate(void) {
  LOG_INFO("World activate begin: previous=%p next=%p", WORLD, LWORLD);
  WORLD = LWORLD;
  WorldInfo_Init(LWORLD);
  LOG_INFO("WorldInfo_Activate complete: world=%p", WORLD);
}

extern int LastLData;
extern int g_unk00aca8a8;
extern int g_unk009629c4;
extern int g_unk009cae34;
extern int g_unk00aca34c;
extern int g_unk00940f40;
extern int g_unk009608a8;
extern char g_unk00ab8db0[];
i32 FUN_005c9620(void *, int);

// FUNCTION: LEGOBATMAN 0x005c9800
void FUN_005c9800(void) {
  if (LastLData == g_unk00aca8a8 || g_unk009cae34 != 0 ||
      g_unk009629c4 != g_unk00aca34c || g_unk00940f40 == 0) {
    FUN_005c9620((void *)WorldInfo, -1);
    FUN_005c9620(g_unk00ab8db0, -1);
    g_unk009608a8 = -1;
  }
}

extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);
extern void PCDeviceSetDefaultRenderStates(void);
extern i32 FUN_005fa160(i32 area);
extern char *ADataList;
extern i32 g_unk00ab39d8, g_unk00ab39dc;
void FUN_00401866(void *w);
// FUNCTION: LEGOBATMAN 0x005c9860
void FUN_005c9860(void) {
  BeginUnk009d58f4Section();
  PCDeviceSetDefaultRenderStates();
  EndUnk009d58f4Section();
  i32 a = g_unk009629c4;
  if (a == -1 ||
      (!(*(u8 *)(ADataList + a * 0xbc + 0x7c) & 8) && FUN_005fa160(a) != 0)) {
    if (LWORLD == WORLD) {
      LWORLD = (LWORLD == &WorldInfo[0]) ? &WorldInfo[1] : &WorldInfo[0];
    }
  } else {
    LWORLD = &WorldInfo[0];
  }
  if (FUN_005c9620(LWORLD, g_unk00ab39d8) != 0) {
    g_unk00ab39dc = g_unk00ab39d8;
    FUN_00401866(LWORLD);
  }
  g_unk00ab39dc = -1;
  if (*(i32 *)((char *)LWORLD + 0x114) != 0) {
    g_unk009608a8 = g_unk00ab39d8;
  }
}
