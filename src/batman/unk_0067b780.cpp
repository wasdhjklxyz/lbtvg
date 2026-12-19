// batman/unk_0067b780.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067b780
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067b780(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>

extern i16 *NuFadeData;

static i32 NuFadeMaxDataPC;

// GLOBAL: LEGOBATMAN 0x00ad3954
extern i32 NuFadeObjDataIndex;

// saga-pc nu2api/nu3d/nuobject.h, size 0x40; only `active` has evidence here.
struct PC_NUFADEGROUP_s {
  i16 active; // 0x00
  u8 pad2[0xc - 2];
  void *terrain; // 0x0c
  u8 pad10[0x18 - 0x10];
  i16 *platforms; // 0x18
  u8 pad1c[0x2a - 0x1c];
  i16 count; // 0x2a
  u8 pad2c[0x40 - 0x2c];
};

// GLOBAL: LEGOBATMAN 0x00ad396c
static i32 NuFadeMaxGroupsPC;

// GLOBAL: LEGOBATMAN 0x00ad3974
struct PC_NUFADEGROUP_s *NuFadeObjGroup = NULL;

// GLOBAL: LEGOBATMAN 0x00ad3958
extern i32 NuFadeObjDir;
// GLOBAL: LEGOBATMAN 0x00ad395c
extern i32 NuFadeObjDir2;
// GLOBAL: LEGOBATMAN 0x00ad3950
extern i32 NuFadeObjWave;

extern "C" void *TerrainGetCur(void);
extern "C" void TerrainSetCur(void *terrain);
extern "C" void DeletePlatinst(i32 index);

// from saga-pc nu2api/nuobject.c
// FUNCTION: LEGOBATMAN 0x0067b7a0
void NuFadeObjInit(void) {
  i32 group;
  i32 i;
  i16 *platform;
  void *terrain;
  NuFadeObjDir = 0;
  NuFadeObjDir2 = 0;
  NuFadeObjWave = 0;
  NuFadeObjDataIndex = 0;
  terrain = TerrainGetCur();
  for (group = 0; group < NuFadeMaxGroupsPC; ++group) {
    if (NuFadeObjGroup[group].active) {
      TerrainSetCur(NuFadeObjGroup[group].terrain);
      platform = NuFadeObjGroup[group].platforms;
      for (i = 0; i < NuFadeObjGroup[group].count; ++i, ++platform) {
        if (*platform != -1) {
          DeletePlatinst(*platform);
        }
      }
      NuFadeObjGroup[group].active = 0;
    }
  }
  TerrainSetCur(terrain);
}

// from saga-pc nu2api/nuobject.c (exact there, same size)
// FUNCTION: LEGOBATMAN 0x0067b880
struct PC_NUFADEGROUP_s *NuFadeObjAllocateGrp(void) {
  i32 index;
  for (index = 0; index < NuFadeMaxGroupsPC; ++index) {
    if (!NuFadeObjGroup[index].active) {
      NuFadeObjGroup[index].active = 1;
      return &NuFadeObjGroup[index];
    }
  }
  return NULL;
}

// from saga-pc nu2api/nuobject.c
// FUNCTION: LEGOBATMAN 0x0067b8d0
i16 *NuFadeObjAllocData(i32 count) {
  if (NuFadeObjDataIndex + count < NuFadeMaxDataPC) {
    NuFadeObjDataIndex += count;
    return &NuFadeData[NuFadeObjDataIndex - count];
  }
  return NULL;
}

struct FadeMtx {
  f32 m[16];
};
struct FadeGrpView {
  i16 active;
  u8 pad2[2];
  void *scene;
  void *special;
  u8 pad10[8];
  FadeMtx *matrices;
  u8 pad18[0x28 - 0x18];
  u8 drawn;
  u8 in_range;
  i16 count;
  u8 pad2c[4];
  f32 near_distance;
  f32 far_distance;
  u8 pad38[8];
};
struct FadeSpecial {
  void *a;
  void *b;
  void *scene;
  void *c;
  void *special;
};
extern i32 NuFadeObjEnabled;
extern FadeGrpView *NuFadeObjCurGrp;
extern f32 FadeCamX, FadeCamY, FadeCamZ;
extern "C" i32 NuSpecialDrawAt(FadeSpecial *sp, FadeMtx *mtx);

struct FadeDispSpecial {
  u8 pad[0xc0];
  i16 instance_ix;
};
struct FadeSource {
  void *scene;
  void *pad4;
  FadeDispSpecial *special;
};
struct FadeGrpFull {
  i16 active;
  i16 flags;
  void *scene;
  void *special;
  void *terrain;
  i16 instance_index;
  u8 pad12[2];
  FadeMtx *matrices;
  i16 *platforms;
  f32 cx, cy, cz;
  u8 pad28;
  u8 in_range;
  i16 count;
  f32 radius_squared;
  f32 near_distance;
  f32 far_distance;
  f32 cull_distance_squared;
  f32 fade_range;
};

extern f32 g_unk009f7a44;
extern f32 g_unk009f7a48;
extern f32 g_unk009f7a4c;
f32 NewShadow(void *position, f32 a, f32 height, i32 terrain_mask);
i32 NuAtan2D(f32 dx, f32 dy);
extern "C" f32 NuFsqrt(f32 f);

// FUNCTION: LEGOBATMAN 0x0067b920
f32 *FUN_0067b920(f32 *out, void *pos) {
  out[1] = NewShadow(pos, 0.0f, 5.0f, 0);
  out[0] = (f32)NuAtan2D(g_unk009f7a48, g_unk009f7a4c);
  out[2] =
      -(f32)NuAtan2D(g_unk009f7a44, NuFsqrt(g_unk009f7a48 * g_unk009f7a48 +
                                            g_unk009f7a4c * g_unk009f7a4c));
  return out;
}

void NuMtxRotateZ(f32 *m, i32 a);
void NuMtxRotateX(f32 *m, i32 a);

// STUB: LEGOBATMAN 0x0067b9c0
void FUN_0067b9c0(f32 *m) {
  f32 *pos = m + 12;
  m[13] = NewShadow(pos, 0.0f, 5.0f, 0);
  f32 rot[3];
  rot[0] = (f32)NuAtan2D(g_unk009f7a48, g_unk009f7a4c);
  rot[2] =
      -(f32)NuAtan2D(g_unk009f7a44, NuFsqrt(g_unk009f7a48 * g_unk009f7a48 +
                                            g_unk009f7a4c * g_unk009f7a4c));
  f32 x = pos[0];
  f32 y = m[13];
  f32 z = m[14];
  m[14] = 0.0f;
  m[13] = 0.0f;
  pos[0] = 0.0f;
  NuMtxRotateZ(m, (i32)rot[2]);
  NuMtxRotateX(m, (i32)rot[0]);
  pos[0] = x;
  m[13] = y;
  m[14] = z;
}

// FUNCTION: LEGOBATMAN 0x0067bac0
FadeGrpFull *NuFadeObjCreateMtx(FadeSource *source, FadeMtx *matrices,
                                i16 count, f32 near_distance, f32 far_distance,
                                i32 flags) {
  FadeGrpFull *group;
  FadeMtx *matrix = matrices;
  i16 *platform;
  i32 i;
  f32 min_x;
  f32 max_x;
  f32 min_y;
  f32 max_y;
  f32 min_z;
  f32 max_z;
  group = (FadeGrpFull *)NuFadeObjAllocateGrp();
  if (NuFadeObjDataIndex + count < NuFadeMaxDataPC) {
    NuFadeObjDataIndex += count;
    platform = &NuFadeData[NuFadeObjDataIndex - count];
  } else {
    platform = NULL;
  }
  if (group != NULL && matrices != NULL && platform != NULL) {
    group->matrices = matrices;
    group->platforms = platform;
    group->scene = source->scene;
    group->special = source->special;
    group->instance_index = (i16)source->special->instance_ix;
    group->terrain = TerrainGetCur();
    group->count = count;
    group->flags = (i16)flags;
    group->near_distance = near_distance;
    group->far_distance = far_distance;
    group->cull_distance_squared = far_distance * far_distance;
    group->fade_range = group->far_distance - group->near_distance;
    min_x = min_y = min_z = 10000000.0f;
    max_x = max_y = max_z = -10000000.0f;
    for (i = 0; i < count; ++i, ++matrix, ++platform) {
      *platform = -1;
      if (matrix->m[12] < min_x) {
        min_x = matrix->m[12];
      }
      if (matrix->m[13] < min_y) {
        min_y = matrix->m[13];
      }
      if (matrix->m[14] < min_z) {
        min_z = matrix->m[14];
      }
      if (matrix->m[12] > max_x) {
        max_x = matrix->m[12];
      }
      if (matrix->m[13] > max_y && matrix->m[13] < 2000000.0) {
        max_y = matrix->m[13];
      }
      if (matrix->m[14] > max_z) {
        max_z = matrix->m[14];
      }
    }
    group->cx = (max_x + min_x) * 0.5;
    group->cy = (max_y + min_y) * 0.5;
    group->cz = (max_z + min_z) * 0.5;
    group->radius_squared = ((max_x - min_x) * 0.5) * ((max_x - min_x) * 0.5) +
                            ((max_y - min_y) * 0.5) * ((max_y - min_y) * 0.5) +
                            ((max_z - min_z) * 0.5) * ((max_z - min_z) * 0.5) +
                            1.0;
    group->cull_distance_squared += group->radius_squared;
    return group;
  }
  group->active = 0;
  return NULL;
}

struct FadePos {
  f32 x, y, z;
};
extern "C" i32 NewPlatInst(void *object, i32 instance);
extern "C" void PlatInstRotate(i32 index, i32 rotate);
// FUNCTION: LEGOBATMAN 0x0067bce0
// from saga-pc nu2api/nuobject.c
void NuFadeObjUpdateArray(FadePos **positions) {
  i32 i;
  i32 g;
  i32 p;
  i32 nearby;
  FadeMtx *matrix;
  i16 *platform;
  FadeGrpFull *group = (FadeGrpFull *)NuFadeObjGroup;
  void *terrain;
  NuFadeObjWave += 501;
  NuFadeObjDir += 133;
  NuFadeObjDir2 += 377;
  if (NuFadeObjEnabled == 0) {
    return;
  }
  terrain = TerrainGetCur();
  for (g = 0; g < NuFadeMaxGroupsPC; ++g, ++group) {
    if (group->active) {
      if ((group->cx - FadeCamX) * (group->cx - FadeCamX) +
              (group->cy - FadeCamY) * (group->cy - FadeCamY) +
              (group->cz - FadeCamZ) * (group->cz - FadeCamZ) <
          group->cull_distance_squared) {
        group->in_range = 1;
        if (group->flags) {
          TerrainSetCur(group->terrain);
          matrix = group->matrices;
          platform = group->platforms;
          for (i = 0; i < group->count; ++i, ++matrix, ++platform) {
            nearby = 0;
            for (p = 0; p < 8; ++p) {
              if (positions[p]) {
                if ((matrix->m[12] - positions[p]->x) *
                            (matrix->m[12] - positions[p]->x) +
                        (matrix->m[13] - positions[p]->y) *
                            (matrix->m[13] - positions[p]->y) +
                        (matrix->m[14] - positions[p]->z) *
                            (matrix->m[14] - positions[p]->z) <
                    4.0) {
                  nearby = 1;
                  break;
                }
              }
            }
            if (nearby) {
              if (*platform == -1) {
                *platform = (i16)NewPlatInst(matrix, group->instance_index);
                PlatInstRotate(*platform, 1);
              }
            } else if (*platform != -1) {
              DeletePlatinst(*platform);
              *platform = -1;
            }
          }
        }
      } else {
        group->in_range = 0;
      }
    }
  }
  TerrainSetCur(terrain);
}

// FUNCTION: LEGOBATMAN 0x0067be90
void NuFadeObjUpdateOne(FadePos *pos) {
  FadePos *positions[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  positions[0] = pos;
  NuFadeObjUpdateArray(positions);
}

// STUB: LEGOBATMAN 0x0067bee0
void NuFadeObjDraw(void) {
  i32 i;
  i32 g;
  FadeMtx *matrix;
  FadeGrpView *group;
  f32 near_squared;
  f32 far_squared;
  f32 distance_squared;
  FadeSpecial special;
  special.a = NULL;
  if (NuFadeObjEnabled == 0) {
    return;
  }
  group = (FadeGrpView *)NuFadeObjGroup;
  for (g = 0; g < NuFadeMaxGroupsPC; ++g, ++group) {
    if (group->active && group->in_range) {
      NuFadeObjCurGrp = group;
      group->drawn = 0;
      matrix = group->matrices;
      near_squared = group->near_distance * group->near_distance;
      far_squared = group->far_distance * group->far_distance;
      if (matrix == NULL) {
        continue;
      }
      for (i = 0; i < group->count; ++i, ++matrix) {
        distance_squared =
            (matrix->m[12] - FadeCamX) * (matrix->m[12] - FadeCamX) +
            (matrix->m[13] - FadeCamY) * (matrix->m[13] - FadeCamY) +
            (matrix->m[14] - FadeCamZ) * (matrix->m[14] - FadeCamZ);
        if (distance_squared < far_squared) {
          if (distance_squared < near_squared) {
            matrix->m[11] = 0.0f;
          } else {
            matrix->m[11] = 1.0e-11f;
          }
          special.scene = group->scene;
          special.special = group->special;
          if (NuSpecialDrawAt((FadeSpecial *)&special.scene, matrix)) {
            group->drawn = 1;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067c010
// from saga-pc nu2api/nuobject.c
void NuFadeObjSetup(variptr_u *buffer, variptr_u *buffer_end, i32 max_data,
                    i32 max_groups) {
  NuFadeMaxDataPC = max_data;
  NuFadeMaxGroupsPC = max_groups;
  buffer->addr = (buffer->addr + 15) & ~15;
  NuFadeObjGroup = (struct PC_NUFADEGROUP_s *)buffer->void_ptr;
  buffer->addr += max_groups * sizeof(struct PC_NUFADEGROUP_s);
  buffer->addr = (buffer->addr + 15) & ~15;
  NuFadeData = (i16 *)buffer->void_ptr;
  buffer->addr += max_data * sizeof(i16);
}
