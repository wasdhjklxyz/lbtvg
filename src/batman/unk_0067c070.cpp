// batman/unk_0067c070.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067c070
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067c110
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067c120
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067c070(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// GLOBAL: LEGOBATMAN 0x00ad3988
extern i32 g_nuWindArg;
// GLOBAL: LEGOBATMAN 0x00ad398c
extern i32 g_nuWindCount;
// GLOBAL: LEGOBATMAN 0x00ad3990
extern u8 *g_nuWindBuf;

// GLOBAL: LEGOBATMAN 0x00ad397c
extern i32 g_nuWindState0;
// GLOBAL: LEGOBATMAN 0x00ad3980
extern i32 g_nuWindState1;
// GLOBAL: LEGOBATMAN 0x00ad3984
extern i32 g_nuWindState2;

// FUNCTION: LEGOBATMAN 0x0067c140
void NuWindInit(void) {
  i32 n = g_nuWindCount;
  i32 i;
  g_nuWindState2 = 0;
  g_nuWindState1 = 0;
  g_nuWindState0 = 0;
  for (i = 0; i < n; i++) {
    *(u16 *)(g_nuWindBuf + i * 0x4c) = 0;
  }
}

struct NUWINDGROUP_s {
  u16 in_use;
  u8 pad2[0x4a];
};

// from saga-pc nu2api/nuwind.c
// FUNCTION: LEGOBATMAN 0x0067c180
u8 *NuWindAllocateGrp(void) {
  i32 index;
  for (index = 0; index < g_nuWindCount; ++index) {
    if (((NUWINDGROUP_s *)g_nuWindBuf)[index].in_use == 0) {
      ((NUWINDGROUP_s *)g_nuWindBuf)[index].in_use = 1;
      return (u8 *)&((NUWINDGROUP_s *)g_nuWindBuf)[index];
    }
  }
  return 0;
}

struct NuWMtx {
  char pad0[0x2c];
  f32 m23;
  f32 m30;
  f32 m31;
  f32 m32;
  f32 m33;
};
struct NuWGrp {
  u16 in_use;
  u8 pad2[2];
  void *scene;
  void *special;
  NuWMtx *matrices;
  u8 pad10[0xc];
  u8 drawn;
  u8 visible;
  i16 matrix_count;
  u8 pad20[0x10];
  f32 near_distance;
  f32 far_distance;
  u8 pad38[0x14];
};
struct NuWSpecial {
  u32 scene;
  u32 special;
};
extern NuWGrp *g_nuWindCur;
extern f32 g_nuWindCamX;
extern f32 g_nuWindCamY;
extern f32 g_nuWindCamZ;
extern int NuSpecialDrawAt(u32 *sp, NuWMtx *mtx);

struct NuWSrc {
  void *scene;
  u32 pad4;
  void *display_special;
};
struct NuWNewGrp {
  u16 in_use;
  u16 flags;
  void *scene;
  void *special;
  NuWMtx *matrices;
  struct {
    f32 x, y, z;
  } center;
  u8 pad1c[2];
  i16 matrix_count;
  f32 value20;
  f32 value24;
  f32 radius_squared;
  f32 radius;
  f32 near_distance;
  f32 far_distance;
  f32 extended_radius_squared;
  f32 distance_range;
  f32 max_bend;
  f32 max_bend_squared;
  f32 contact_stiffness;
};

// FUNCTION: LEGOBATMAN 0x0067c1d0
NuWNewGrp *NuWindCreateMtx(NuWSrc *source, NuWMtx *matrices, i16 count,
                           f32 value20, f32 value24, i32 flags,
                           f32 near_distance, f32 far_distance) {
  NuWNewGrp *group = (NuWNewGrp *)NuWindAllocateGrp();
  NuWMtx *matrix = matrices;
  i32 index;
  f32 min_x;
  f32 min_y;
  f32 min_z;
  f32 max_x;
  f32 max_y;
  f32 max_z;
  if (group == 0 || matrix == 0) {
    if (group)
      group->in_use = 0;
    return 0;
  }
  group->matrices = matrices;
  group->scene = source->scene;
  group->special = source->display_special;
  group->matrix_count = count;
  group->value20 = value20;
  group->value24 = value24;
  group->flags = (u16)flags;
  group->near_distance = near_distance;
  group->far_distance = far_distance;
  group->extended_radius_squared = far_distance * far_distance;
  group->distance_range = group->far_distance - group->near_distance;
  group->contact_stiffness = 0.2f;
  group->max_bend = 0.025f;
  group->max_bend_squared = 0.00062500004f;

  min_x = min_y = min_z = 10000000.0f;
  max_x = max_y = max_z = -10000000.0f;
  for (index = 0; index < count; ++index, ++matrix) {
    if (matrix->m30 < min_x) {
      min_x = matrix->m30;
    }
    if (matrix->m31 < min_y) {
      min_y = matrix->m31;
    }
    if (matrix->m32 < min_z) {
      min_z = matrix->m32;
    }
    if (matrix->m30 > max_x) {
      max_x = matrix->m30;
    }
    if (matrix->m31 > max_y && matrix->m31 < 2000000.0) {
      max_y = matrix->m31;
    }
    if (matrix->m32 > max_z) {
      max_z = matrix->m32;
    }
  }
  group->center.x = 0.5 * (max_x + min_x);
  group->center.y = 0.5 * (max_y + min_y);
  group->center.z = 0.5 * (max_z + min_z);
  group->radius_squared =
      1.5 + ((0.5 * (max_x - min_x)) * ((max_x - min_x) * 0.5) +
             ((max_y - min_y) * 0.5) * (0.5 * (max_y - min_y)) +
             ((max_z - min_z) * 0.5) * (0.5 * (max_z - min_z)));
  group->extended_radius_squared += group->radius_squared;
  group->radius = NuFsqrt(group->radius_squared);
  return group;
}

struct Unk67d130Args {
  int v[8];
};
int FUN_0067c6b0(Unk67d130Args *a);

// FUNCTION: LEGOBATMAN 0x0067d130
int FUN_0067d130(int a) {
  Unk67d130Args s = {0};
  s.v[0] = a;
  return FUN_0067c6b0(&s);
}

// STUB: LEGOBATMAN 0x0067d170
void NuWindDraw(void) {
  i32 instance;
  i32 index;
  NuWMtx *matrix;
  NuWGrp *group;
  f32 near_squared;
  f32 far_squared;
  f32 saved_m23;
  f32 saved_m33;
  f32 distance_squared;
  u32 special[2];
  special[1] = 0;
  group = (NuWGrp *)g_nuWindBuf;
  for (index = 0; index < g_nuWindCount; ++index, ++group) {
    if (group->in_use != 0 && group->visible != 0) {
      g_nuWindCur = group;
      near_squared = group->near_distance * group->near_distance;
      far_squared = group->far_distance * group->far_distance;
      group->drawn = 0;
      for (instance = 0, matrix = group->matrices;
           instance < group->matrix_count; ++instance, ++matrix) {
        saved_m23 = matrix->m23;
        saved_m33 = matrix->m33;
        matrix->m33 = 1.0f;
        distance_squared =
            (matrix->m30 - g_nuWindCamX) * (matrix->m30 - g_nuWindCamX) +
            (matrix->m31 - g_nuWindCamY) * (matrix->m31 - g_nuWindCamY) +
            (matrix->m32 - g_nuWindCamZ) * (matrix->m32 - g_nuWindCamZ);
        if (distance_squared < far_squared) {
          if (near_squared > distance_squared) {
            matrix->m23 = 0.0f;
          } else {
            matrix->m23 = 1.0e-11f;
          }
          special[0] = (u32)group->scene;
          special[1] = (u32)group->special;
          if (NuSpecialDrawAt(special, matrix) != 0) {
            group->drawn = 1;
          }
        }
        matrix->m23 = saved_m23;
        matrix->m33 = saved_m33;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067d2a0
void NuWindSetup(u8 **mem, i32 unused, i32 arg, i32 count) {
  g_nuWindCount = count;
  g_nuWindArg = arg;
  *mem = (u8 *)(((u32)*mem + 0xf) & ~0xf);
  g_nuWindBuf = *mem;
  *mem += count * 0x4c;
}
