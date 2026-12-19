// nu2api/gamelib/unk_0067e270.cpp: TU of unknown name, found by its
// header-static copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x0067e270
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0067e290
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0067e2d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067e370
static f32 NuCosApprox(i32 angle);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067e270(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}

#include "../nucore/common.h"
#include <stddef.h>

typedef struct nufpar_s {
  u32 pad0[0x910 / 4];
  char *word_buf; // 0x910
} NUFPAR;

#include "../numath/nuvec.h"

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
  i16 length;                // 0x0
  i16 pt_size;               // 0x2
  char *name;                // 0x4
  NUVEC *pts;                // 0x8
} NUGSPLINE;

typedef struct SOCKROT_s {
  u16 x;
  u16 y;
} SOCKROT;

typedef struct SOCKSEGMENT_s { // size 0x80
  NUVEC min;                   // 0x00
  NUVEC max;                   // 0x0c
  NUVEC planes[6];             // 0x18
  NUVEC midpoint;              // 0x60
  NUVEC next_midpoint;         // 0x6c
  f32 length;                  // 0x78
  f32 distance_from_start;     // 0x7c
} SOCKSEGMENT;

typedef struct SOCKPOSITION_s { // size 0x38
  u8 unknown_00;                // 0x00
  i8 sock_index;                // 0x01
  i16 segment;                  // 0x02
  f32 ratio;                    // 0x04
  NUVEC midpoint;               // 0x08
  NUVEC camera_position;        // 0x14
  SOCKROT camera_rotation;      // 0x20
  SOCKROT midpoint_rotation;    // 0x24
  i16 next_segment;             // 0x28
  i8 candidate_count;           // 0x2a
  u8 flags;                     // 0x2b
  f32 distance;                 // 0x2c
  f32 normalized_distance;      // 0x30
  u32 candidate_mask;           // 0x34
} SOCKPOSITION;

// LB1 layout: 0x184 bytes, 32 per system. Offsets up to 0xd8 follow saga-pc
// socksys.h; from 0xdc LB1 has a single overlap mask dword.
typedef struct SOCK_s {
  NUGSPLINE *cam;     // 0x00
  NUGSPLINE *a;       // 0x04
  NUGSPLINE *b;       // 0x08
  NUGSPLINE *c;       // 0x0c
  NUGSPLINE *d;       // 0x10
  NUGSPLINE *mid;     // 0x14
  NUGSPLINE *left;    // 0x18
  NUGSPLINE *right;   // 0x1c
  NUGSPLINE *look;    // 0x20
  NUGSPLINE *lateral; // 0x24
  NUGSPLINE *trackin; // 0x28
  NUGSPLINE *limit;   // 0x2c
  u16 length;         // 0x30
  u8 valid;           // 0x32
  union {
    u8 looped;
    u8 looping; // 0x33
  };
  SOCKSEGMENT *segments;          // 0x34
  SOCKROT *cam_rotations;         // 0x38
  SOCKROT *mid_rotations;         // 0x3c
  NUVEC min;                      // 0x40
  NUVEC max;                      // 0x4c
  NUVEC center;                   // 0x58
  f32 extent;                     // 0x64
  u16 flags;                      // 0x68 (0x100 = turned off)
  u8 pad6a[0x6d - 0x6a];          // 0x6a
  u8 look_ahead_segments;         // 0x6d
  u8 pad6e[0x74 - 0x6e];          // 0x6e
  f32 mid_force_inner_radius;     // 0x074, saga-pc socksys.h
  f32 mid_force_outer_radius;     // 0x078, saga-pc socksys.h
  f32 look_scale;                 // 0x07c
  f32 look_width;                 // 0x080
  f32 look_height;                // 0x084
  f32 look_ratio_xz;              // 0x088
  f32 look_ratio_y;               // 0x08c
  f32 camera_position_seek;       // 0x090
  f32 camera_angle_seek;          // 0x094
  f32 loop_length;                // 0x098
  f32 camera_local_x_ratio;       // 0x09c
  f32 camera_vertical_ratio;      // 0x0a0
  f32 camera_lateral_ratio;       // 0x0a4
  NUVEC camera_arena_offset;      // 0x0a8, saga-pc socksys.h
  f32 camera_rail_offset;         // 0x0b4, saga-pc socksys.h
  NUVEC camera_arena_blend;       // 0x0b8, saga-pc socksys.h
  f32 camera_distance_to_target;  // 0x0c4
  f32 camera_pullback_ratio;      // 0x0c8
  f32 single_player_pullback;     // 0x0cc
  f32 two_player_pullback;        // 0x0d0
  f32 camera_height_above_ground; // 0x0d4
  f32 camera_shake;               // 0x0d8
  u32 overlap_exclusion_mask[1];  // 0xdc
  char name[0x10];                // 0xe0
  f32 overlap_blend_ratio;        // 0xf0
  u8 pad3[0x184 - 0xf4];
} SOCK;

typedef struct SOCKSYS_s {
  SOCK *socks; // 0x00
  i32 count;   // 0x04
} SOCKSYS;

typedef struct nugscn_s NUGSCN;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushComCTX(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParInterpretWordCTX(NUFPAR *parser, void *ctx);
void NuFParDestroy(NUFPAR *parser);
i32 NuStrICmp(const char *a, const char *b);

// GLOBAL: LEGOBATMAN 0x02a14dcc
extern NUGSCN *sockpar_scene;
// GLOBAL: LEGOBATMAN 0x00ad39b8
extern VARIPTR *sockpar_buffer_ptr;
// GLOBAL: LEGOBATMAN 0x00ad39cc
extern VARIPTR *sockpar_buffer_end;
// GLOBAL: LEGOBATMAN 0x02a14e2c
extern SOCK *sockpar_sock;
// GLOBAL: LEGOBATMAN 0x009693f8
extern u8 SockSys_ConfigKeywords[];

#include "../numath/nuvec.h"

static f32 DistanceToPlane(NUVEC *point, NUVEC *plane_point, NUVEC *normal) {
  return normal->x * (point->x - plane_point->x) +
         normal->y * (point->y - plane_point->y) +
         normal->z * (point->z - plane_point->z);
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067e3b0
static void AdjustMinMaxBox(NUVEC *pnt, NUVEC *min, NUVEC *max) {
  if (pnt->x < min->x) {
    min->x = pnt->x;
  }
  if (pnt->x > max->x) {
    max->x = pnt->x;
  }
  if (pnt->y < min->y) {
    min->y = pnt->y;
  }
  if (pnt->y > max->y) {
    max->y = pnt->y;
  }
  if (pnt->z < min->z) {
    min->z = pnt->z;
  }
  if (pnt->z > max->z) {
    max->z = pnt->z;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067e430
f32 SockSplineLength(NUGSPLINE *spline, i32 closed) {
  i32 segment_count;
  i32 segment;
  i32 next;
  f32 length;
  NUVEC *previous;
  NUVEC *point;
  NUVEC difference;

  if (spline == NULL || spline->length < 2) {
    return 0.0f;
  }
  if (closed != 0) {
    segment_count = spline->length;
  } else {
    segment_count = spline->length - 1;
  }
  length = 0.0f;
  previous = spline->pts;
  for (segment = 0; segment < segment_count; ++segment) {
    if (segment == spline->length - 1) {
      next = 0;
    } else {
      next = segment + 1;
    }
    point = &spline->pts[next];
    NuVecSub(&difference, point, previous);
    length += NuVecMag(&difference);
    previous = point;
  }
  return length;
}

// FUNCTION: LEGOBATMAN 0x0067e4c0
static i32 SockOnOrOutsidePlane(NUVEC *point, NUVEC *plane_point,
                                NUVEC *normal) {
  return normal->x * (point->x - plane_point->x) +
             normal->y * (point->y - plane_point->y) +
             normal->z * (point->z - plane_point->z) >=
         0.0f;
}

// FUNCTION: LEGOBATMAN 0x0067e500
int TriangleWindingTest(f32 ax, f32 ay, f32 bx, f32 by, f32 cx, f32 cy) {
  return ((ax - bx) * (cy - by) + (ay - by) * (bx - cx)) >= 0.0;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067e580
f32 RatioBetweenPlanes(NUVEC *point, NUVEC *point_a, NUVEC *normal_a,
                       NUVEC *point_b, NUVEC *normal_b) {
  f32 distance_a;
  f32 distance_b;

  distance_a = DistanceToPlane(point, point_a, normal_a);
  distance_b = DistanceToPlane(point, point_b, normal_b);
  return distance_a / (distance_a + distance_b);
}

typedef i32 NUANG;

NUANG NuAtan2D(f32 dx, f32 dy);

extern "C" int sprintf(char *, const char *, ...);
// GLOBAL: LEGOBATMAN 0x009693c0
static const char *tSockCAM = "sock_cam_";
// GLOBAL: LEGOBATMAN 0x009693c4
static const char *tSockA = "sock_a_";
// GLOBAL: LEGOBATMAN 0x009693c8
static const char *tSockB = "sock_b_";
// GLOBAL: LEGOBATMAN 0x009693cc
static const char *tSockC = "sock_c_";
// GLOBAL: LEGOBATMAN 0x009693d0
static const char *tSockD = "sock_d_";
// GLOBAL: LEGOBATMAN 0x009693d4
static const char *tSockMID = "sock_mid_";
// GLOBAL: LEGOBATMAN 0x009693d8
static const char *tSockLEFT = "sock_left_";
// GLOBAL: LEGOBATMAN 0x009693dc
static const char *tSockRIGHT = "sock_right_";
// GLOBAL: LEGOBATMAN 0x009693e0
static const char *tSockLOOK = "sock_look_";
// GLOBAL: LEGOBATMAN 0x009693e4
static const char *tSockLATERAL = "sock_lateral_";
// GLOBAL: LEGOBATMAN 0x009693e8
static const char *tSockTRACKIN = "sock_trackin_";
// GLOBAL: LEGOBATMAN 0x009693ec
static const char *tSockLIMIT = "sock_limit_";
NUGSPLINE *NuSplineFind(NUGSCN *scene, char *name);
void Unk_0067e260(void);
#define SOCK_FLAG_NO_CD 1

// FUNCTION: LEGOBATMAN 0x0067e5f0
f32 FUN_0067e5f0(NUVEC *a, NUVEC *b, NUVEC *c) {
  u16 ang = (u16)-NuAtan2D(c->x - b->x, c->z - b->z);
  f32 r = (a->x - b->x) * NuSinApprox(ang + 0x4000) +
          (a->z - b->z) * NuSinApprox(ang);
  return NuFabs(r);
}

// FUNCTION: LEGOBATMAN 0x0067e680
f32 FUN_0067e680(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, NUVEC *e) {
  f32 da = FUN_0067e5f0(a, b, c);
  f32 db = FUN_0067e5f0(a, d, e);
  return da / (da + db);
}

// FUNCTION: LEGOBATMAN 0x0067e6d0
// from saga-pc nu2api/socksysall.c
void SockSysFindInScene(SOCKSYS *sock_sys, NUGSCN *gscn) {
  i32 i;
  i32 j;
  SOCK *sock;
  i32 len;
  float extent_z;

  char name[256];

  if ((gscn != NULL) && (sock_sys != NULL)) {
    sock = sock_sys->socks;
    for (i = 0; i < 0x20; i++, sock++) {
      if (sock->cam != NULL) {
        continue;
      }
      sock->look_scale = 1.0f;
      sock->look_width = 1.0f;
      sock->look_height = 1.0f;
      sock->look_ratio_xz = 1.0f;
      sock->look_ratio_y = 1.0f;
      sock->camera_position_seek = 5.0f;
      sock->camera_angle_seek = 5.0f;
      sprintf(sock->name, "%.2i", i);
      sock->overlap_blend_ratio = 0.5f;
      sprintf(name, "%s%.2i", tSockCAM, i);
      sock->cam = NuSplineFind(gscn, name);
      if (sock->cam == NULL) {
        ((void (*)(char *))Unk_0067e260)(name);
        continue;
      }
      len = sock->cam->length;
      if (len >= 2) {
        sock->length = len - 1;
        sprintf(name, "%s%.2i", tSockA, i);
        sock->a = NuSplineFind(gscn, name);
        if (sock->a == NULL) {
          continue;
        }
        if (sock->a->length != len) {
          continue;
        }
        sprintf(name, "%s%.2i", tSockB, i);
        sock->b = NuSplineFind(gscn, name);
        if (sock->b == NULL) {
          continue;
        }
        if (sock->b->length != len) {
          continue;
        }
        sprintf(name, "%s%.2i", tSockC, i);
        sock->c = NuSplineFind(gscn, name);
        if (sock->c == NULL) {
          sock->flags |= SOCK_FLAG_NO_CD;
        } else if (sock->c->length != len) {
          sock->flags |= SOCK_FLAG_NO_CD;
        }
        if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
          sprintf(name, "%s%.2i", tSockD, i);
          sock->d = NuSplineFind(gscn, name);
          if (sock->d == NULL) {
            sock->flags |= SOCK_FLAG_NO_CD;
          } else if (sock->d->length != len) {
            sock->flags |= SOCK_FLAG_NO_CD;
          }
        }
        sprintf(name, "%s%.2i", tSockMID, i);
        sock->mid = NuSplineFind(gscn, name);
        if ((sock->mid != NULL) && (sock->mid->length != len)) {
          sock->mid = NULL;
        }
        sprintf(name, "%s%.2i", tSockLEFT, i);
        sock->left = NuSplineFind(gscn, name);
        if ((sock->left != NULL) && (sock->left->length != len)) {
          sock->left = NULL;
        }
        sprintf(name, "%s%.2i", tSockRIGHT, i);
        sock->right = NuSplineFind(gscn, name);
        if ((sock->right != NULL) && (sock->right->length != len)) {
          sock->right = NULL;
        }
        sprintf(name, "%s%.2i", tSockLOOK, i);
        sock->look = NuSplineFind(gscn, name);
        if ((sock->look != NULL) && (sock->look->length != len)) {
          sock->look = NULL;
        }
        sprintf(name, "%s%.2i", tSockLATERAL, i);
        sock->lateral = NuSplineFind(gscn, name);
        if ((sock->lateral != NULL) && (sock->lateral->length != len)) {
          sock->lateral = NULL;
        }
        sprintf(name, "%s%.2i", tSockTRACKIN, i);
        sock->trackin = NuSplineFind(gscn, name);
        if ((sock->trackin != NULL) && (sock->trackin->length != len)) {
          sock->trackin = NULL;
        }
        sprintf(name, "%s%.2i", tSockLIMIT, i);
        sock->limit = NuSplineFind(gscn, name);
        sock->max = sock->a->pts[0];
        sock->min = sock->max;
        for (j = 0; j < len; j++) {
          AdjustMinMaxBox(&sock->a->pts[j], &sock->min, &sock->max);
          AdjustMinMaxBox(&sock->b->pts[j], &sock->min, &sock->max);
          if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
            AdjustMinMaxBox(&sock->c->pts[j], &sock->min, &sock->max);
            AdjustMinMaxBox(&sock->d->pts[j], &sock->min, &sock->max);
          }
        }
        sock->center.x = (sock->min.x + sock->max.x) * 0.5f;
        sock->center.y = (sock->min.y + sock->max.y) * 0.5f;
        sock->center.z = (sock->min.z + sock->max.z) * 0.5f;
        sock->extent = sock->max.x - sock->center.x;
        extent_z = sock->max.z - sock->center.z;
        if (extent_z < sock->extent) {
          sock->extent = extent_z;
        }
        sock->valid = 1;
        sock_sys->count++;
      }
    }
  }
}

struct SockSysBlock {
  void *data;
  i32 f4;
};
void _SockSysFindInScene(SockSysBlock *blk, void *scene);

// FUNCTION: LEGOBATMAN 0x0067eb60
SockSysBlock *FUN_0067eb60(u8 **cursor, u8 *end, void *scene) {
  SockSysBlock *blk = (SockSysBlock *)(((u32)*cursor + 3) & ~3);
  *cursor = (u8 *)blk;
  if ((u8 *)blk + 0x3088 >= end) {
    return NULL;
  }
  *cursor = (u8 *)blk + 8;
  blk->data = *cursor;
  *cursor += 0x3080;
  blk->f4 = 0;
  memset(blk->data, 0, 0x3080);
  _SockSysFindInScene(blk, scene);
  return blk;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067ebc0
static void SockEdgeAnglesXY(NUVEC *from, NUVEC *to, u16 *x, u16 *y) {
  f32 dx;
  f32 dz;

  dx = to->x - from->x;
  dz = to->z - from->z;
  *x = (u16)-NuAtan2D(to->y - from->y, NuFsqrt(dx * dx + dz * dz));
  *y = (u16)NuAtan2D(dx, dz);
}

static i32 SockAngleDifference(u16 from, u16 to) {
  i32 difference = to - from;
  if (difference > 0x8000) {
    difference -= 0x10000;
  } else if (difference < -0x8000) {
    difference += 0x10000;
  }
  return difference;
}

// FUNCTION: LEGOBATMAN 0x0067ec40
// from saga-pc nu2api/socksysall.c
SOCKROT *SockRailAngles(SOCK *sock, NUGSPLINE *spline, SOCKROT *rotations) {
  i32 point;
  i32 length;
  for (point = 0; point < (length = sock->cam->length); ++point, ++rotations) {
    i32 previous;
    i32 next;
    NUVEC previous_pos;
    NUVEC position;
    NUVEC next_pos;
    f32 midpoint_scale;
    u16 x[2];
    u16 y[2];
    i32 edge_count;

    previous = point - 1;
    if (previous < 0) {
      previous = length - 1;
    }
    next = point + 1;
    if (next >= length) {
      next = 0;
    }
    if (spline != NULL) {
      previous_pos = spline->pts[previous];
      position = spline->pts[point];
      next_pos = spline->pts[next];
    } else {
      NuVecAdd(&previous_pos, &sock->a->pts[previous], &sock->b->pts[previous]);
      if ((sock->flags & 1) == 0) {
        NuVecAdd(&previous_pos, &previous_pos, &sock->c->pts[previous]);
        NuVecAdd(&previous_pos, &previous_pos, &sock->d->pts[previous]);
        midpoint_scale = 0.25f;
      } else {
        midpoint_scale = 0.5f;
      }
      NuVecScale(&previous_pos, &previous_pos, midpoint_scale);
      NuVecAdd(&position, &sock->a->pts[point], &sock->b->pts[point]);
      if ((sock->flags & 1) == 0) {
        NuVecAdd(&position, &position, &sock->c->pts[point]);
        NuVecAdd(&position, &position, &sock->d->pts[point]);
        midpoint_scale = 0.25f;
      } else {
        midpoint_scale = 0.5f;
      }
      NuVecScale(&position, &position, midpoint_scale);
      NuVecAdd(&next_pos, &sock->a->pts[next], &sock->b->pts[next]);
      if ((sock->flags & 1) == 0) {
        NuVecAdd(&next_pos, &next_pos, &sock->c->pts[next]);
        NuVecAdd(&next_pos, &next_pos, &sock->d->pts[next]);
        midpoint_scale = 0.25f;
      } else {
        midpoint_scale = 0.5f;
      }
      NuVecScale(&next_pos, &next_pos, midpoint_scale);
    }
    x[0] = x[1] = 0;
    y[0] = y[1] = 0;
    edge_count = 2;
    if (point == 0) {
      if (sock->looping == 0) {
        SockEdgeAnglesXY(&position, &next_pos, &x[0], &y[0]);
        edge_count = 1;
      }
    } else if (point == sock->cam->length - 1 && sock->looping == 0) {
      SockEdgeAnglesXY(&previous_pos, &position, &x[0], &y[0]);
      edge_count = 1;
    }
    if (edge_count == 2) {
      SockEdgeAnglesXY(&previous_pos, &position, &x[0], &y[0]);
      SockEdgeAnglesXY(&position, &next_pos, &x[1], &y[1]);
    }
    rotations->x = x[0];
    rotations->y = y[0];
    if (edge_count > 1) {
      rotations->x += SockAngleDifference(x[0], x[1]) / 2;
      rotations->y += SockAngleDifference(y[0], y[1]) / 2;
    }
  }
  return rotations;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067efc0
void SockSysPointAlongSpline(NUVEC *result, NUGSPLINE *spline, i32 segment,
                             i32 next_segment, f32 ratio) {
  NUVEC *from;
  NUVEC *to;

  from = &spline->pts[segment];
  to = &spline->pts[next_segment];
  result->x = from->x + (to->x - from->x) * ratio;
  result->y = from->y + (to->y - from->y) * ratio;
  result->z = from->z + (to->z - from->z) * ratio;
}

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

// FUNCTION: LEGOBATMAN 0x0067f020
i32 SockSysTrackInSplineInfo(SOCKSYS *system, SOCKPOSITION *position,
                             NUVEC *point, f32 *distance) {
  if (position != NULL && position->sock_index != -1 && system != NULL &&
      system->socks[position->sock_index].valid != 0 &&
      system->socks[position->sock_index].trackin != NULL) {
    NUVEC temporary;

    if (point == NULL) {
      point = &temporary;
    }
    SockSysPointAlongSpline(point, system->socks[position->sock_index].trackin,
                            position->segment, position->next_segment,
                            position->ratio);
    if (distance != NULL) {
      *distance = NuVecDist(point, &position->midpoint, NULL);
    }
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ad39c0
extern NUVEC temp_sockmidpos;
// GLOBAL: LEGOBATMAN 0x00ad39d0
extern NUVEC temp_sockcampos;

// FUNCTION: LEGOBATMAN 0x0067f0b0
static void FillSockPosition(SOCKSYS *sock_sys, SOCKPOSITION *position) {
  SOCK *sock;
  i32 segment;
  i32 next;
  i32 delta;

  if (sock_sys == NULL) {
    return;
  }
  sock = &sock_sys->socks[position->sock_index];
  segment = position->segment;
  next = position->next_segment;
  SockSysPointAlongSpline(&temp_sockcampos, sock->cam, segment, next,
                          position->ratio);

  delta = SockAngleDifference(sock->cam_rotations[segment].x,
                              sock->cam_rotations[next].x);
  position->camera_rotation.x =
      (u16)((f32)delta * position->ratio + sock->cam_rotations[segment].x);
  delta = SockAngleDifference(sock->cam_rotations[segment].y,
                              sock->cam_rotations[next].y);
  position->camera_rotation.y =
      (u16)((f32)delta * position->ratio + sock->cam_rotations[segment].y);

  delta = SockAngleDifference(sock->mid_rotations[segment].x,
                              sock->mid_rotations[next].x);
  position->midpoint_rotation.x =
      (u16)((f32)delta * position->ratio + sock->mid_rotations[segment].x);
  delta = SockAngleDifference(sock->mid_rotations[segment].y,
                              sock->mid_rotations[next].y);
  position->midpoint_rotation.y =
      (u16)((f32)delta * position->ratio + sock->mid_rotations[segment].y);

  position->distance = (f32)position->segment + position->ratio;
  position->normalized_distance =
      position->distance /
      (f32)(sock->looped != 0 ? sock->length + 1 : sock->length);
}

// FUNCTION: LEGOBATMAN 0x0067f330
static void SockSysPointAlongMID(SOCK *sock, SOCKPOSITION *position,
                                 NUVEC *result) {
  NUVEC *from;
  NUVEC *to;

  if (sock->mid != NULL) {
    from = &sock->mid->pts[position->segment];
    to = &sock->mid->pts[position->next_segment];
  } else {
    from = &sock->segments[position->segment].midpoint;
    to = &sock->segments[position->segment].next_midpoint;
  }
  if (result == NULL) {
    result = &temp_sockmidpos;
  }
  result->x = from->x + (to->x - from->x) * position->ratio;
  result->y = from->y + (to->y - from->y) * position->ratio;
  result->z = from->z + (to->z - from->z) * position->ratio;
}

f32 NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
i32 TriangleWindingTest(f32 ax, f32 ay, f32 bx, f32 by, f32 cx, f32 cy);
f32 FUN_0067e680(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, NUVEC *e);
// GLOBAL: LEGOBATMAN 0x02a14f60
extern u32 TempSLoc[2];

// FUNCTION: LEGOBATMAN 0x0067f3a0
static f32 BestSockPosition(SOCKSYS *sock_sys, NUVEC *point,
                            SOCKPOSITION *result, i32 sock_index,
                            i32 prior_segment) {
  NUVEC *a0 = NULL;
  NUVEC *b0 = NULL;
  NUVEC *c0 = NULL;
  NUVEC *d0 = NULL;
  NUVEC *a1 = NULL;
  NUVEC *b1 = NULL;
  NUVEC *c1 = NULL;
  NUVEC *d1 = NULL;
  i32 segment = 0;
  i32 next = 0;
  i32 initial_segment = 0;
  i32 ascending_segment = 0;
  i32 descending_segment = 0;
  i32 direction = 0;
  i32 exhausted_directions = 0;
  i32 segment_count = 0;
  SOCK *sock = NULL;
  f32 distance_squared = 0.0f;
  SOCKSEGMENT *segment_data = NULL;
  i32 inside;
  sock = &sock_sys->socks[sock_index];
  result->sock_index = -1;
  if (sock->valid == 0) {
    return 0.0f;
  }

  if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
    if (point->x < sock->min.x || point->x > sock->max.x ||
        point->y < sock->min.y || point->y > sock->max.y ||
        point->z < sock->min.z || point->z > sock->max.z) {
      return 0.0f;
    }
  } else {
    if (point->x < sock->min.x || point->x > sock->max.x ||
        point->z < sock->min.z || point->z > sock->max.z) {
      return 0.0f;
    }
  }

  if (sock->looping != 0) {
    segment_count = sock->length + 1;
  } else {
    segment_count = sock->length;
  }
  if (prior_segment == -1) {
    initial_segment = segment_count / 2;
  } else {
    initial_segment = prior_segment;
  }
  ascending_segment = initial_segment + 1;
  descending_segment = initial_segment - 1;
  direction = 0;
  exhausted_directions = 0;

  for (;;) {
    if (direction == 0) {
      segment = initial_segment;
    } else if (direction == 1) {
      segment = ascending_segment;
      ++ascending_segment;
    } else {
      segment = descending_segment;
      --descending_segment;
    }

    if (segment >= 0 && segment < segment_count) {
      next = segment + 1;
      if (next == segment_count && sock->looping != 0) {
        next = 0;
      }
      a0 = &sock->a->pts[segment];
      b0 = &sock->b->pts[segment];
      a1 = &sock->a->pts[next];
      b1 = &sock->b->pts[next];
      segment_data = &sock->segments[segment];
      inside = 0;
      if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
        c0 = &sock->c->pts[segment];
        d0 = &sock->d->pts[segment];
        c1 = &sock->c->pts[next];
        d1 = &sock->d->pts[next];
        if (point->x >= segment_data->min.x &&
            point->x <= segment_data->max.x &&
            point->y >= segment_data->min.y &&
            point->y <= segment_data->max.y &&
            point->z >= segment_data->min.z &&
            point->z <= segment_data->max.z) {
          if (SockOnOrOutsidePlane(point, a0, &segment_data->planes[0]) &&
              SockOnOrOutsidePlane(point, a1, &segment_data->planes[1]) &&
              SockOnOrOutsidePlane(point, b1, &segment_data->planes[2]) &&
              SockOnOrOutsidePlane(point, c1, &segment_data->planes[3]) &&
              SockOnOrOutsidePlane(point, d1, &segment_data->planes[4]) &&
              SockOnOrOutsidePlane(point, b1, &segment_data->planes[5])) {
            inside = 1;
          }
        }
      } else if (point->x >= segment_data->min.x &&
                 point->x <= segment_data->max.x &&
                 point->z >= segment_data->min.z &&
                 point->z <= segment_data->max.z) {
        if (TriangleWindingTest(point->x, point->z, b0->x, b0->z, a0->x,
                                a0->z) &&
            TriangleWindingTest(point->x, point->z, a0->x, a0->z, a1->x,
                                a1->z) &&
            TriangleWindingTest(point->x, point->z, a1->x, a1->z, b1->x,
                                b1->z) &&
            TriangleWindingTest(point->x, point->z, b1->x, b1->z, b0->x,
                                b0->z)) {
          inside = 1;
        }
      }
      if (inside != 0) {
        result->sock_index = (i8)sock_index;
        result->segment = (i16)segment;
        if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
          result->ratio =
              RatioBetweenPlanes(point, a0, &segment_data->planes[0], c1,
                                 &segment_data->planes[5]);
        } else {
          result->ratio = FUN_0067e680(point, b0, a0, b1, a1);
        }
        result->next_segment = (i16)next;
        SockSysPointAlongMID(sock, result, &temp_sockmidpos);
        distance_squared = NuVecDistSqr(point, &temp_sockmidpos, NULL);
        FillSockPosition(sock_sys, result);
        memcpy(TempSLoc, result, sizeof(TempSLoc));
        return distance_squared;
      }
    } else {
      exhausted_directions |= direction;
    }
    if (exhausted_directions == 3) {
      return 1000000.0f;
    }
    if (direction == 1) {
      direction = 2;
    } else {
      direction = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067f890
void MoveSockPosition(SOCKSYS *system, SOCKPOSITION *source, f32 distance,
                      SOCKPOSITION *result) {
  i32 direction;
  i32 length;
  NUVEC *from;
  NUVEC *to;
  SOCK *sock;
  NUVEC *point;

  *result = *source;
  if (system == NULL || result->sock_index == -1 || distance == 0.0f) {
    return;
  }

  if (distance > 0.0f) {
    direction = 1;
  } else {
    direction = 2;
    distance = -distance;
  }

  sock = &system->socks[result->sock_index];
  point = &result->midpoint;
  if (sock->looped != 0) {
    length = sock->length + 1;
  } else {
    length = sock->length;
  }
  for (;;) {
    NUVEC *target;
    f32 remaining;

    result->next_segment = (i16)(result->segment + 1);
    if (result->next_segment == length && sock->looped != 0) {
      result->next_segment = 0;
    }
    if (sock->mid != NULL) {
      from = &sock->mid->pts[result->segment];
      to = &sock->mid->pts[result->next_segment];
    } else {
      from = &sock->segments[result->segment].midpoint;
      to = &sock->segments[result->segment].next_midpoint;
    }
    target = direction == 1 ? to : from;
    remaining = NuVecDist(point, target, NULL);
    if (distance > remaining) {
      *point = *target;
      result->ratio = 0.0f;
      distance -= remaining;
      if (direction == 1) {
        if (sock->looped != 0) {
          ++result->segment;
          if (result->segment == length) {
            result->segment = 0;
          }
        } else {
          if (result->segment >= length) {
            break;
          }
          ++result->segment;
        }
      } else {
        if (sock->looped != 0) {
          --result->segment;
          if (result->segment == -1) {
            result->segment = sock->length;
          }
        } else {
          if (result->segment <= 0) {
            break;
          }
          --result->segment;
        }
      }
      continue;
    }
    if (remaining > 0.0f && distance > 0.0f) {
      f32 ratio;

      ratio = distance / remaining;
      point->x += (target->x - point->x) * ratio;
      point->y += (target->y - point->y) * ratio;
      point->z += (target->z - point->z) * ratio;
      if (sock->mid != NULL) {
        from = &sock->mid->pts[result->segment];
        to = &sock->mid->pts[result->next_segment];
      } else {
        from = &sock->segments[result->segment].midpoint;
        to = &sock->segments[result->segment].next_midpoint;
      }
      result->ratio = NuVecDist(from, point, NULL) / NuVecDist(from, to, NULL);
    } else {
      result->ratio = 0.0f;
    }
    break;
  }
  FillSockPosition(system, result);
  result->camera_position = temp_sockcampos;
}

// GLOBAL: LEGOBATMAN 0x02a14f58
extern SOCKPOSITION *TempBestSPos;
// GLOBAL: LEGOBATMAN 0x02a14e40
extern SOCKPOSITION TempSPosList[4];
// GLOBAL: LEGOBATMAN 0x02a14e18
extern i32 TempSPosCount;
// GLOBAL: LEGOBATMAN 0x02a14e20
extern NUVEC temp_pos;

// FUNCTION: LEGOBATMAN 0x0067fb30
void ComplexSockAngles(SOCKROT *angles) {
  SOCKPOSITION *positions;
  i32 count;

  positions = TempSPosList;
  count = TempSPosCount;
  if (count > 0) {
    angles->x = positions[0].midpoint_rotation.x;
    angles->y = positions[0].midpoint_rotation.y;
    if (count > 1) {
      NUVEC midpoint;

      midpoint = positions[0].midpoint;
      {
        i32 i;

        for (i = 1; i < count; ++i) {
          NUVEC from;
          NUVEC to;
          NUVEC direction;
          NUVEC offset;
          f32 distance;
          f32 ratio;
          f32 projection;

          from = midpoint;
          to = positions[i].midpoint;

          NuVecSub(&direction, &to, &from);
          distance =
              NuFsqrt(direction.x * direction.x + direction.y * direction.y +
                      direction.z * direction.z);
          ratio = NuFdiv(1.0f, distance);
          direction.x *= ratio;
          direction.y *= ratio;
          direction.z *= ratio;
          NuVecSub(&offset, &temp_pos, &from);
          projection = offset.x * direction.x + offset.y * direction.y +
                       offset.z * direction.z;
          if (projection > 0.0f) {
            if (projection >= 1.0f) {
              angles->x = positions[i].midpoint_rotation.x;
              angles->y = positions[i].midpoint_rotation.y;
              midpoint = to;
            } else {
              ratio = projection / distance;
              {
                i32 difference = positions[i].midpoint_rotation.x - angles->x;
                if (difference > 0x8000) {
                  difference -= 0x10000;
                } else if (difference < -0x8000) {
                  difference += 0x10000;
                }
                angles->x += (u16)((f32)difference * ratio);
              }
              {
                i32 difference = positions[i].midpoint_rotation.y - angles->y;
                if (difference > 0x8000) {
                  difference -= 0x10000;
                } else if (difference < -0x8000) {
                  difference += 0x10000;
                }
                angles->y += (u16)((f32)difference * ratio);
              }
              midpoint.x += (to.x - midpoint.x) * ratio;
              midpoint.y += (to.y - midpoint.y) * ratio;
              midpoint.z += (to.z - midpoint.z) * ratio;
            }
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067fdf0
void SetSockPostion(SOCKSYS *system, SOCKPOSITION *position, u32 index,
                    i32 segment, f32 fraction) {
  SOCK *sock;
  i32 length;

  position->sock_index = -1;
  if (system == NULL) {
    return;
  }
  if (index > 0x1f) {
    return;
  }
  sock = &system->socks[index];
  if (sock->looped != 0) {
    length = sock->length + 1;
    if (segment > length) {
      segment = 0;
    }
  } else {
    length = sock->length;
    if (segment > length) {
      segment = length;
    }
  }
  if (segment < 0) {
    segment = 0;
  }
  if (fraction < 0.0f) {
    fraction = 0.0f;
  } else if (fraction > 1.0f) {
    fraction = 1.0f;
  }
  position->sock_index = (i8)index;
  position->segment = (i16)segment;
  position->ratio = fraction;
  position->next_segment = (i16)(segment + 1);
  if (position->next_segment == length && sock->looped != 0) {
    position->next_segment = 0;
  }
  position->candidate_count = 1;
  position->flags = 0;
  position->candidate_mask = 1u << index;
  FillSockPosition(system, position);
  position->camera_position = temp_sockcampos;
  SockSysPointAlongMID(sock, position, &position->midpoint);
}

// FUNCTION: LEGOBATMAN 0x0067ff50
f32 MidDistanceFromSockStart(SOCKSYS *system, SOCKPOSITION *position) {
  if (system != NULL && position->sock_index != -1) {
    SOCKSEGMENT *segment;

    segment = &system->socks[position->sock_index].segments[position->segment];
    return segment->distance_from_start + segment->length * position->ratio;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0067ff90
SOCK *FindSock(SOCKSYS *sys, char *name) {
  if (sys != NULL) {
    SOCK *sock = sys->socks;
    i32 index;
    for (index = 0; index < 32; ++index, ++sock) {
      if (sock->valid && NuStrICmp(name, sock->name) == 0) {
        return sock;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0067ffe0
i32 SockSegmentsAhead(SOCK *sock, i32 segment, i32 *from_segment,
                      i32 *to_segment) {
  i32 advanced = 0;
  i32 segments_ahead;
  if (sock->look_ahead_segments > 0) {
    *from_segment = segment;
    segments_ahead = sock->look_ahead_segments;
    if (sock->looping != 0) {
      for (; segments_ahead > 0; --segments_ahead) {
        ++*from_segment;
        if (*from_segment == sock->length + 1) {
          *from_segment = 0;
        }
      }
      *to_segment = *from_segment + 1;
      if (*to_segment == sock->length + 1) {
        *to_segment = 0;
      }
      advanced = 1;
    } else {
      while (segments_ahead > 0 && *from_segment < sock->length - 1) {
        ++*from_segment;
        --segments_ahead;
        *to_segment = *from_segment + 1;
        advanced = 1;
      }
    }
  }
  return advanced;
}

// from saga-pc nu2api/socksysall.c (exact there, same size)
// FUNCTION: LEGOBATMAN 0x00680140
void SockParMidRangeOuter(NUFPAR *parser, void *) {
  const f32 radius = NuFParGetFloat(parser);
  if (radius >= 0.0f && radius > sockpar_sock->mid_force_inner_radius) {
    sockpar_sock->mid_force_outer_radius = radius;
  } else {
    sockpar_sock->mid_force_outer_radius = sockpar_sock->mid_force_inner_radius;
  }
}

// FUNCTION: LEGOBATMAN 0x006801a0
void FUN_006801a0(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "y") == 0) {
      sockpar_sock->flags |= 2;
    } else if (NuStrICmp(parser->word_buf, "xz") == 0) {
      sockpar_sock->flags |= 4;
    } else if (NuStrICmp(parser->word_buf, "xyz") == 0) {
      sockpar_sock->flags |= 4;
      sockpar_sock->flags ^= 4;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00680270
// does not compile yet: C2039: 'look_width' : is not a member of 'SOCK_s'

// from saga-pc nu2api/socksysall.c
void SockParCamLookRatio(NUFPAR *parser, void *context) {
  f32 ratio = NuFParGetFloat(parser);
  if (ratio < 0.0f) {
    ratio = 0.0f;
  }
  sockpar_sock->look_width = ratio;
  sockpar_sock->look_height = ratio;
  sockpar_sock->look_ratio_xz = ratio;
  sockpar_sock->look_ratio_y = ratio;
}

// FUNCTION: LEGOBATMAN 0x006802d0
void SockParCamLockRatioY(NUFPAR *parser, void *) {
  f32 ratio = NuFParGetFloat(parser);
  if (ratio < 0.0f) {
    ratio = 0.0f;
  }
  *(f32 *)((u8 *)sockpar_sock + 0x84) = ratio;
  *(f32 *)((u8 *)sockpar_sock + 0x8c) = ratio;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x00680320
void SockParCamPosSeek(NUFPAR *parser, void *) {
  sockpar_sock->camera_position_seek = NuFabs(NuFParGetFloat(parser));
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x00680360
void SockParCamAngSeek(NUFPAR *parser, void *) {
  sockpar_sock->camera_angle_seek = NuFabs(NuFParGetFloat(parser));
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x006803c0
void SockParCamLateralRatio(NUFPAR *parser, void *) {
  const f32 ratio = NuFParGetFloat(parser);
  sockpar_sock->camera_local_x_ratio = ratio;
  sockpar_sock->camera_lateral_ratio = ratio;
}

// from saga-pc nu2api/socksysall.c (exact there, same size)
// FUNCTION: LEGOBATMAN 0x00680410
void SockParCamOffset(NUFPAR *parser, void *) {
  sockpar_sock->camera_arena_offset.x = NuFParGetFloat(parser);
  sockpar_sock->camera_arena_offset.y = NuFParGetFloat(parser);
  sockpar_sock->camera_arena_offset.z = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c (exact there, same size)
// FUNCTION: LEGOBATMAN 0x006804f0
void SockParOffsetBlendRatio(NUFPAR *parser, void *) {
  const f32 ratio = NuFParGetFloat(parser);
  sockpar_sock->camera_arena_blend.z = ratio;
  sockpar_sock->camera_arena_blend.y = ratio;
  sockpar_sock->camera_arena_blend.x = ratio;
}

// FUNCTION: LEGOBATMAN 0x00680670
void SockParCamBehind(NUFPAR *parser, void *) {
  const f32 ratio = NuFParGetFloat(parser);
  *(u16 *)((u8 *)sockpar_sock + 0x68) |= 0x80;
  sockpar_sock->camera_local_x_ratio = ratio;
  sockpar_sock->camera_vertical_ratio = ratio;
  sockpar_sock->camera_lateral_ratio = ratio;
}

i32 NuStrLen(const char *s);
i32 NuStrCpy(char *dst, const char *src);

int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x006807b0
void FUN_006807b0(NUFPAR *parser, void *) {
  while (NuFParGetWord(parser) != 0) {
    int n = NuAToI(parser->word_buf);
    *(u32 *)((u8 *)sockpar_sock + 0xdc + (n / 32) * 4) |= 1 << (n & 31);
  }
}

// FUNCTION: LEGOBATMAN 0x00680820
i32 SockParseName(NUFPAR *parser, void *) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x10) {
    return NuStrCpy((char *)sockpar_sock + 0xe0, parser->word_buf);
  }
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x00680950
i32 GetSockEdgeEnum(char *name) {
  if (NuStrICmp(name, "SIDE") == 0) {
    return 0;
  }
  if (NuStrICmp(name, "END") == 0) {
    return 1;
  }
  return -1;
}

struct SockEdgeView {
  char pad0[0x138];
  i32 count; // 0x138
  struct {
    i32 id;
    char name[0x20];
  } e[1]; // 0x13c
};

// FUNCTION: LEGOBATMAN 0x00680b60
i32 FUN_00680b60(NUFPAR *parser, void *) {
  SockEdgeView *v = (SockEdgeView *)sockpar_sock;
  v = (SockEdgeView *)sockpar_sock;
  ((SockEdgeView *)sockpar_sock)->e[((SockEdgeView *)sockpar_sock)->count].id =
      NuFParGetInt(parser);
  NuFParGetWord(parser);
  return NuStrCpy(((SockEdgeView *)sockpar_sock)
                      ->e[((SockEdgeView *)sockpar_sock)->count++]
                      .name,
                  parser->word_buf);
}

// from saga legoapi/props/system/socksysall.cpp (32 socks here, not 64)
// FUNCTION: LEGOBATMAN 0x00680d60
extern "C" void SockSys_Configure(SOCKSYS *sock_sys, char *config, i32 unused,
                                  VARIPTR *buf, VARIPTR *buf_end,
                                  NUGSCN *gscn) {
  NUFPAR *parser;
  i32 inside_sock;
  i32 sock_index;

  if (sock_sys == NULL || config == NULL || gscn == NULL)
    return;

  parser = NuFParCreateMem("socks", config, 0xffff);
  if (parser == NULL)
    return;

  sockpar_scene = gscn;
  sockpar_buffer_ptr = buf;
  sockpar_buffer_end = buf_end;
  NuFParPushComCTX(parser, SockSys_ConfigKeywords);

  inside_sock = 0;
  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (parser->word_buf[0] == '\0')
      continue;

    if (inside_sock) {
      if (NuStrICmp(parser->word_buf, "sock_end") == 0)
        inside_sock = 0;
      else
        NuFParInterpretWordCTX(parser, NULL);
    } else if (NuStrICmp(parser->word_buf, "sock_start") == 0) {
      sock_index = NuFParGetInt(parser);
      if ((u32)sock_index <= 0x1f) {
        inside_sock = 1;
        sockpar_sock = &sock_sys->socks[sock_index];
      }
    }
  }
  NuFParDestroy(parser);
}

struct Unk681ca0Sock {
  char pad0[0x68];
  i16 flags;
  char pad6a[0x184 - 0x6a];
};
struct Unk681ca0Sys {
  Unk681ca0Sock *socks;
};

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

// FUNCTION: LEGOBATMAN 0x00680e60
void PerspectMidPoint(NUVEC *result, NUVEC *first, NUVEC *second,
                      NUVEC *camera_position) {
  f32 distance[2];
  f32 ratio;

  distance[0] = NuVecDist(camera_position, first, NULL);
  distance[1] = NuVecDist(camera_position, second, NULL);
  ratio = distance[0] / (distance[0] + distance[1]);
  result->x = (second->x - first->x) * ratio + first->x;
  result->y = (second->y - first->y) * ratio + first->y;
  result->z = (second->z - first->z) * ratio + first->z;
}

extern u32 g_unk00ad39bc[];

f32 NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);

// FUNCTION: LEGOBATMAN 0x00680ee0
f32 CalculateDistanceToNearestSide(NUVEC *position, SOCKPOSITION *resolved,
                                   i32 unused, SOCKSYS *system) {
  SOCK *sock;
  f32 distance;
  NUVEC *a0;
  NUVEC *a1;
  NUVEC *b0;
  NUVEC *b1;
  f32 distance_a;
  f32 distance_b;
  NUVEC *d0;
  NUVEC *d1;
  f32 distance_d;
  NUVEC a;
  NUVEC b;
  NUVEC d;
  NUVEC flat;
  flat = *position;
  sock = &system->socks[resolved->sock_index];
  distance = 0.0f;
  flat.y = 0.0f;
  if (sock->flags & SOCK_FLAG_NO_CD) {
    a0 = &sock->a->pts[resolved->next_segment - 1];
    a1 = &sock->a->pts[resolved->next_segment];
    a.x = a0->x + (a1->x - a0->x) * resolved->ratio;
    a.y = 0.0f;
    a.z = a0->z + (a1->z - a0->z) * resolved->ratio;
    b0 = &sock->b->pts[resolved->next_segment - 1];
    b1 = &sock->b->pts[resolved->next_segment];
    b.x = b0->x + (b1->x - b0->x) * resolved->ratio;
    b.y = 0.0f;
    b.z = b0->z + (b1->z - b0->z) * resolved->ratio;
    distance_a = NuVecDistSqr(&flat, &a, NULL);
    distance_b = NuVecDistSqr(&flat, &b, NULL);
    distance = distance_a < distance_b ? distance_a : distance_b;
  } else {
    a0 = &sock->a->pts[resolved->next_segment - 1];
    a1 = &sock->a->pts[resolved->next_segment];
    a.x = a0->x + (a1->x - a0->x) * resolved->ratio;
    a.y = 0.0f;
    a.z = a0->z + (a1->z - a0->z) * resolved->ratio;
    d0 = &sock->d->pts[resolved->next_segment - 1];
    d1 = &sock->d->pts[resolved->next_segment];
    d.x = d0->x + (d1->x - d0->x) * resolved->ratio;
    d.y = 0.0f;
    d.z = d0->z + (d1->z - d0->z) * resolved->ratio;
    distance_a = NuVecDistSqr(&flat, &a, NULL);
    distance_d = NuVecDistSqr(&flat, &d, NULL);
    distance = distance_a < distance_d ? distance_a : distance_d;
  }
  return distance > 0.0f ? NuFsqrt(distance) : 0.0f;
}

f32 FUN_00692770(NUVEC *v);

// FUNCTION: LEGOBATMAN 0x00681040
f32 CalculateDistanceToNearestEnd(NUVEC *position, SOCKPOSITION *resolved,
                                  i32 unused, SOCKSYS *system) {
  NUVEC flat = *position;
  SOCK *sock = &system->socks[resolved->sock_index];
  f32 distance = 0.0f;
  NUVEC *first_a;
  NUVEC *first_b;
  NUVEC *last_a;
  NUVEC *last_b;
  f32 start_distance;
  f32 along;
  f32 ratio;
  f32 end_distance;
  f32 end_along;
  f32 length;
  f32 end_length;

  union {
    f32 value;
    u32 bits;
  } magnitude, end_magnitude;

  NUVEC a;
  NUVEC b;
  NUVEC c;
  NUVEC d;
  NUVEC edge0;
  NUVEC projected0;
  NUVEC edge1;
  NUVEC projected1;
  NUVEC scaled0;
  NUVEC scaled1;
  NUVEC temporary;
  NUVEC end_temporary;
  flat.y = 0.0f;
  first_a = sock->a->pts;
  first_b = (sock->flags & SOCK_FLAG_NO_CD) ? sock->b->pts : sock->d->pts;
  a = *first_a;
  b = *first_b;
  a.y = b.y = 0.0f;
  last_a = &sock->a->pts[sock->a->length - 1];
  last_b = (sock->flags & SOCK_FLAG_NO_CD) ? &sock->b->pts[sock->b->length - 1]
                                           : &sock->d->pts[sock->d->length - 1];
  c = *last_a;
  d = *last_b;
  c.y = d.y = 0.0f;
  start_distance = FUN_0067e5f0(position, first_a, first_b);
  NuVecSub(&temporary, &flat, &a);
  length = FUN_00692770(&temporary);
  magnitude.bits = *(u32 *)&length & 0x7fffffffu;
  along = NuFsqrt(magnitude.value * magnitude.value -
                  start_distance * start_distance);
  NuVecSub(&edge0, &b, &a);
  edge0.y = 0.0f;
  ratio = along / FUN_00692770(&edge0);
  scaled0.x = edge0.x * ratio;
  scaled0.y = edge0.y * ratio;
  scaled0.z = edge0.z * ratio;
  NuVecAdd(&projected0, &a, &scaled0);
  end_distance = FUN_0067e5f0(position, last_a, last_b);
  NuVecSub(&end_temporary, &flat, &c);
  end_length = FUN_00692770(&end_temporary);
  end_magnitude.bits = *(u32 *)&end_length & 0x7fffffffu;
  end_along = NuFsqrt(end_magnitude.value * end_magnitude.value -
                      end_distance * end_distance);
  NuVecSub(&edge1, &d, &c);
  edge1.y = 0.0f;
  ratio = end_along / FUN_00692770(&edge1);
  scaled1.x = edge1.x * ratio;
  scaled1.y = edge1.y * ratio;
  scaled1.z = edge1.z * ratio;
  NuVecAdd(&projected1, &c, &scaled1);
  distance = start_distance < end_distance ? start_distance : end_distance;
  return distance;
}

// FUNCTION: LEGOBATMAN 0x00681380
void Unk_00681380(Unk681ca0Sock **socks, u32 index) {
  g_unk00ad39bc[0] = 0;
  for (i32 i = 0; i < 0x20; i += 4) {
    if (!((*socks)[i].flags & 0x100))
      g_unk00ad39bc[(u32)(i) >> 5] |= 1 << ((i) & 0x1f);
    (*socks)[i].flags |= 0x100;
    if (!((*socks)[i + 1].flags & 0x100))
      g_unk00ad39bc[(u32)(i + 1) >> 5] |= 1 << ((i + 1) & 0x1f);
    (*socks)[i + 1].flags |= 0x100;
    if (!((*socks)[i + 2].flags & 0x100))
      g_unk00ad39bc[(u32)(i + 2) >> 5] |= 1 << ((i + 2) & 0x1f);
    (*socks)[i + 2].flags |= 0x100;
    if (!((*socks)[i + 3].flags & 0x100))
      g_unk00ad39bc[(u32)(i + 3) >> 5] |= 1 << ((i + 3) & 0x1f);
    (*socks)[i + 3].flags |= 0x100;
  }
  (*socks)[index].flags &= ~0x100;
}

// FUNCTION: LEGOBATMAN 0x006814b0
void FUN_006814b0(Unk681ca0Sock **socks) {
  for (i32 i = 0; i < 0x20; i += 4) {
    if (g_unk00ad39bc[(u32)i >> 5] & (1 << (i & 0x1f)))
      (*socks)[i].flags &= ~0x100;
    if (g_unk00ad39bc[(u32)(i + 1) >> 5] & (1 << ((i + 1) & 0x1f)))
      (*socks)[i + 1].flags &= ~0x100;
    if (g_unk00ad39bc[(u32)(i + 2) >> 5] & (1 << ((i + 2) & 0x1f)))
      (*socks)[i + 2].flags &= ~0x100;
    if (g_unk00ad39bc[(u32)(i + 3) >> 5] & (1 << ((i + 3) & 0x1f)))
      (*socks)[i + 3].flags &= ~0x100;
  }
}

#define SOCK_FLAG_TURN_OFF 0x100

// FUNCTION: LEGOBATMAN 0x00681ca0
void SockOn(SOCKSYS *sys, i32 index) {
  if (sys != NULL && (u32)index <= 31 &&
      (sys->socks[index].flags & SOCK_FLAG_TURN_OFF) != 0) {
    sys->socks[index].flags &= ~SOCK_FLAG_TURN_OFF;
  }
}

// FUNCTION: LEGOBATMAN 0x00681cd0
void SockOff(SOCKSYS *sys, i32 index) {
  if (sys != NULL && (u32)index <= 31 &&
      (sys->socks[index].flags & SOCK_FLAG_TURN_OFF) == 0) {
    sys->socks[index].flags |= SOCK_FLAG_TURN_OFF;
  }
}

void NuVecSurfaceNormal(NUVEC *out, NUVEC *a, NUVEC *b, NUVEC *c);

static void SetSockBit(SOCK *sock, i32 index) {
  sock->overlap_exclusion_mask[index / 32] |= 1 << (index & 31);
}

// FUNCTION: LEGOBATMAN 0x00681d60
void SockSys_GenerateData(SOCKSYS *sock_sys, VARIPTR *buf, VARIPTR buf_end) {
  SOCK *sock;
  i32 sock_index;

  if (sock_sys == NULL) {
    return;
  }

  sock = sock_sys->socks;
  for (sock_index = 0; sock_index < 0x20; ++sock_index, ++sock) {
    SOCKSEGMENT *segment;
    i32 segment_index;
    f32 distance_from_start;

    if (sock->valid == 0) {
      continue;
    }

    if (buf->addr + sock->cam->length * sizeof(SOCKROT) >= buf_end.addr) {
      return;
    }
    sock->cam_rotations = (SOCKROT *)buf->void_ptr;
    buf->void_ptr = SockRailAngles(sock, sock->cam, sock->cam_rotations);

    if (buf->addr + sock->cam->length * sizeof(SOCKROT) >= buf_end.addr) {
      return;
    }
    sock->mid_rotations = (SOCKROT *)buf->void_ptr;
    buf->void_ptr = SockRailAngles(sock, sock->mid, sock->mid_rotations);

    if (buf->addr + sock->cam->length * sizeof(SOCKSEGMENT) >= buf_end.addr) {
      return;
    }
    sock->segments = (SOCKSEGMENT *)buf->void_ptr;
    segment = sock->segments;
    distance_from_start = 0.0f;
    for (segment_index = 0; segment_index < sock->cam->length;
         ++segment_index, ++segment) {
      i32 next = (segment_index + 1) % sock->cam->length;

      if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
        NuVecSurfaceNormal(&segment->planes[0], &sock->a->pts[segment_index],
                           &sock->b->pts[segment_index],
                           &sock->d->pts[segment_index]);
        NuVecSurfaceNormal(&segment->planes[1], &sock->a->pts[next],
                           &sock->b->pts[next], &sock->b->pts[segment_index]);
        NuVecSurfaceNormal(&segment->planes[2], &sock->b->pts[next],
                           &sock->c->pts[next], &sock->c->pts[segment_index]);
        NuVecSurfaceNormal(&segment->planes[3], &sock->c->pts[next],
                           &sock->d->pts[next], &sock->d->pts[segment_index]);
        NuVecSurfaceNormal(&segment->planes[4], &sock->d->pts[next],
                           &sock->a->pts[next], &sock->a->pts[segment_index]);
        NuVecSurfaceNormal(&segment->planes[5], &sock->b->pts[next],
                           &sock->a->pts[next], &sock->c->pts[next]);
        NuVecAdd(&segment->midpoint, &sock->a->pts[segment_index],
                 &sock->b->pts[segment_index]);
        NuVecAdd(&segment->midpoint, &segment->midpoint,
                 &sock->c->pts[segment_index]);
        NuVecAdd(&segment->midpoint, &segment->midpoint,
                 &sock->d->pts[segment_index]);
        NuVecScale(&segment->midpoint, &segment->midpoint, 0.25f);
        NuVecAdd(&segment->next_midpoint, &sock->a->pts[next],
                 &sock->b->pts[next]);
        NuVecAdd(&segment->next_midpoint, &segment->next_midpoint,
                 &sock->c->pts[next]);
        NuVecAdd(&segment->next_midpoint, &segment->next_midpoint,
                 &sock->d->pts[next]);
        NuVecScale(&segment->next_midpoint, &segment->next_midpoint, 0.25f);
        segment->max = sock->a->pts[segment_index];
        segment->min = segment->max;
        AdjustMinMaxBox(&sock->b->pts[segment_index], &segment->min,
                        &segment->max);
        AdjustMinMaxBox(&sock->c->pts[segment_index], &segment->min,
                        &segment->max);
        AdjustMinMaxBox(&sock->d->pts[segment_index], &segment->min,
                        &segment->max);
        AdjustMinMaxBox(&sock->a->pts[next], &segment->min, &segment->max);
        AdjustMinMaxBox(&sock->b->pts[next], &segment->min, &segment->max);
        AdjustMinMaxBox(&sock->c->pts[next], &segment->min, &segment->max);
        AdjustMinMaxBox(&sock->d->pts[next], &segment->min, &segment->max);
      } else {
        NuVecAdd(&segment->midpoint, &sock->a->pts[segment_index],
                 &sock->b->pts[segment_index]);
        NuVecScale(&segment->midpoint, &segment->midpoint, 0.5f);
        NuVecAdd(&segment->next_midpoint, &sock->a->pts[next],
                 &sock->b->pts[next]);
        NuVecScale(&segment->next_midpoint, &segment->next_midpoint, 0.5f);
        segment->max = sock->a->pts[segment_index];
        segment->min = segment->max;
        AdjustMinMaxBox(&sock->b->pts[segment_index], &segment->min,
                        &segment->max);
        AdjustMinMaxBox(&sock->a->pts[next], &segment->min, &segment->max);
        AdjustMinMaxBox(&sock->b->pts[next], &segment->min, &segment->max);
      }

      if (sock->mid != NULL) {
        segment->length = NuVecDist(&sock->mid->pts[segment_index],
                                    &sock->mid->pts[next], NULL);
      } else {
        segment->length =
            NuVecDist(&sock->segments[segment_index].midpoint,
                      &sock->segments[segment_index].next_midpoint, NULL);
      }
      segment->distance_from_start = distance_from_start;
      distance_from_start += segment->length;
    }

    if (sock->mid != NULL) {
      sock->loop_length = SockSplineLength(sock->mid, sock->looped);
    } else {
      i32 segment_count;

      sock->loop_length = 0.0f;
      segment_count = sock->length;
      if (sock->looped != 0) {
        ++segment_count;
      }
      for (segment_index = 0; segment_index < segment_count; ++segment_index) {
        sock->loop_length +=
            NuVecDist(&sock->segments[segment_index].midpoint,
                      &sock->segments[segment_index].next_midpoint, NULL);
      }
    }
    buf->void_ptr = segment;
  }

  buf->addr = (buf->addr + 15) & ~15u;
  sock = sock_sys->socks;
  for (sock_index = 0; sock_index < 0x20; ++sock_index, ++sock) {
    SOCK *other;
    i32 other_index;

    if (sock->valid == 0) {
      continue;
    }
    other = sock_sys->socks;
    for (other_index = 0; other_index < 0x20; ++other, ++other_index) {
      i32 ignore_y;
      i32 segment_count;
      i32 other_segment_count;
      i32 segment;
      i32 overlap;

      if (other_index == sock_index || other->valid == 0) {
        continue;
      }
      if ((sock->flags & SOCK_FLAG_NO_CD) != 0 ||
          (other->flags & SOCK_FLAG_NO_CD) != 0) {
        ignore_y = 1;
      } else {
        ignore_y = 0;
      }
      if (sock->max.x < other->min.x || sock->min.x > other->max.x ||
          sock->max.z < other->min.z || sock->min.z > other->max.z ||
          (!ignore_y &&
           (sock->max.y < other->min.y || sock->min.y > other->max.y))) {
        SetSockBit(sock, other_index);
      } else {
        segment_count = sock->length;
        if (sock->looped != 0) {
          ++segment_count;
        }
        other_segment_count = other->length;
        if (other->looped != 0) {
          ++other_segment_count;
        }
        overlap = 0;
        for (segment = 0; segment < segment_count; ++segment) {
          i32 other_segment;

          for (other_segment = 0; other_segment < other_segment_count;
               ++other_segment) {
            if (sock->segments[segment].max.x >=
                    other->segments[other_segment].min.x &&
                sock->segments[segment].min.x <=
                    other->segments[other_segment].max.x &&
                sock->segments[segment].max.z >=
                    other->segments[other_segment].min.z &&
                sock->segments[segment].min.z <=
                    other->segments[other_segment].max.z &&
                (ignore_y || (sock->segments[segment].max.y >=
                                  other->segments[other_segment].min.y &&
                              sock->segments[segment].min.y <=
                                  other->segments[other_segment].max.y))) {
              overlap = 1;
              break;
            }
          }
          if (overlap) {
            break;
          }
        }
        if (!overlap) {
          SetSockBit(sock, other_index);
        }
      }
    }
  }
}

static i32 SockBitSet(SOCK *sock, i32 index) {
  if (sock->overlap_exclusion_mask[index / 32] & (1 << (index & 31))) {
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x009693f0
static i32 complexsockposition_forcesock = -1;

// FUNCTION: LEGOBATMAN 0x00682430
void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock,
                         i32 prior_segment, SOCKPOSITION *result) {
  f32 best_distance;
  SOCKPOSITION *best;
  i32 checked;
  i32 candidate_count;
  i32 sockets_to_check;
  i32 forced_sock;
  u32 candidate_mask;
  i32 fallback_search;
  i32 excluded_socket_seen;
  i32 original_prior_sock;
  SOCKPOSITION *positions;
  f32 distance;

  fallback_search = 0;
  if (sock_sys == NULL) {
    result->sock_index = -1;
    result->segment = -1;
    result->flags = 0;
    return;
  }

  original_prior_sock = prior_sock;
  forced_sock = complexsockposition_forcesock;
  complexsockposition_forcesock = -1;
  positions = TempSPosList;
  memset(positions, 0, sizeof(SOCKPOSITION) * 4);
  candidate_count = 0;
  best = NULL;
  best_distance = 1000000.0f;
  temp_pos = *position;

  sockets_to_check = 0x20;
  if (forced_sock != -1) {
    prior_sock = forced_sock;
    prior_segment = -1;
    sockets_to_check = 1;
  }
  if (prior_sock == -1) {
    prior_sock = 0;
    prior_segment = -1;
  }

retry:
  candidate_mask = 0;
  excluded_socket_seen = 0;

  for (checked = 0; checked < sockets_to_check; ++checked) {
    if ((sock_sys->socks[prior_sock].flags & SOCK_FLAG_TURN_OFF) == 0) {
      if (forced_sock == -1 && !fallback_search && original_prior_sock != -1 &&
          prior_sock != original_prior_sock &&
          SockBitSet(&sock_sys->socks[original_prior_sock], prior_sock)) {
        excluded_socket_seen = 1;
      } else {
        distance =
            BestSockPosition(sock_sys, position, &positions[candidate_count],
                             prior_sock, prior_segment);
        if (positions[candidate_count].sock_index != -1) {
          positions[candidate_count].midpoint = temp_sockmidpos;
          positions[candidate_count].camera_position = temp_sockcampos;
          if (best == NULL || distance < best_distance) {
            best = &positions[candidate_count];
            best_distance = distance;
          }
          candidate_mask |= 1U << prior_sock;
          ++candidate_count;
          if (candidate_count == 4) {
            break;
          }
        }
      }
    }
    prior_sock = (prior_sock + 1) % 0x20;
    prior_segment = -1;
  }

  if (best != NULL) {
    *result = *best;
    result->candidate_mask = candidate_mask;
    result->flags = 0;
    if (fallback_search) {
      result->flags |= 1;
    }
  } else if (excluded_socket_seen) {
    fallback_search = 1;
    prior_sock = 0;
    prior_segment = -1;
    forced_sock = -1;
    candidate_count = 0;
    sockets_to_check = 0x20;
    goto retry;
  } else {
    result->sock_index = -1;
    result->segment = -1;
    result->flags = 0;
  }
  result->candidate_count = (i8)candidate_count;
  TempBestSPos = best;
  TempSPosCount = candidate_count;
  memcpy(TempSLoc, result, sizeof(TempSLoc));
}

extern "C" void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
f32 NuVecDot(NUVEC *a, NUVEC *b);
f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask);

static f32 SockFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

static f32 EnforceSockYLimits(f32 y, SOCKPOSITION *position,
                              SOCKSYS *sock_sys) {
  if (sock_sys != NULL) {
    if (y < position->camera_position.y) {
      y = position->camera_position.y;
    } else if (sock_sys->socks[position->sock_index].mid != NULL &&
               position->midpoint.y < y) {
      y = position->midpoint.y;
    }
  }
  return y;
}

// STUB: LEGOBATMAN 0x006826d0
i32 SockSysCamera(SOCKSYS *sock_sys, NUVEC *fallback_camera_position,
                  i32 socket_changed, NUVEC *player_camera_positions,
                  NUVEC *player_positions, i32 player_count,
                  SOCKPOSITION *camera_socket_position, NUVEC *camera_position,
                  NUVEC *camera_target, f32 *overlap_blend, f32 *position_seek,
                  f32 *angle_seek, f32 *camera_shake, f32 *separation_scale) {
  NUVEC average_camera_position;
  NUVEC average_player_position;
  NUVEC accumulated_target;
  NUVEC candidate_camera;
  NUVEC look_position;
  NUVEC displacement;
  NUVEC local_right;
  NUVEC local_x;
  NUVEC local_y;
  i32 i;
  f32 magnitude;
  f32 side;
  f32 half_width;
  f32 height_sum;
  f32 pair_offset;
  f32 working_scale;
  f32 two_player_pullback;
  f32 single_player_pullback;
  f32 camera_height_above_ground;
  i32 contributing_sockets;
  SOCKPOSITION *candidate;
  SOCK *sock;
  f32 projection_x;
  f32 projection_y;
  f32 lateral_ratio;
  i32 have_limit;
  u16 pitch;
  u16 yaw;
  NUVEC scratch;
  i32 player;
  f32 rounded_player_count;

  scratch.x = 0.0f;
  scratch.y = 0.0f;
  scratch.z = 0.0f;
  if (sock_sys == NULL) {
    return 0;
  }

  average_camera_position.x = average_camera_position.y =
      average_camera_position.z = 0.0f;
  average_player_position.x = average_player_position.y =
      average_player_position.z = 0.0f;
  for (player = 0; player < player_count; ++player) {
    NuVecAdd(&average_camera_position, &average_camera_position,
             &player_camera_positions[player]);
    NuVecAdd(&average_player_position, &average_player_position,
             &player_positions[player]);
  }
  rounded_player_count = (f32)player_count;
  working_scale = 1.0f / rounded_player_count;
  NuVecScale(&average_camera_position, &average_camera_position, working_scale);
  NuVecScale(&average_player_position, &average_player_position, working_scale);

  if (player_count == 2 && socket_changed == 0) {
    PerspectMidPoint(camera_target, &player_camera_positions[0],
                     &player_camera_positions[1], fallback_camera_position);
  } else {
    *camera_target = average_camera_position;
  }

  ComplexSockPosition(sock_sys, &average_camera_position,
                      camera_socket_position->sock_index,
                      camera_socket_position->segment, camera_socket_position);
  if (camera_socket_position->sock_index == -1) {
    *camera_position = *fallback_camera_position;
    return 0;
  }

  camera_position->x = camera_position->y = camera_position->z = 0.0f;
  accumulated_target.x = accumulated_target.y = accumulated_target.z = 0.0f;
  contributing_sockets = 0;
  if (overlap_blend != NULL) {
    *overlap_blend = 0.0f;
  }
  if (position_seek != NULL) {
    *position_seek = 0.0f;
  }
  if (angle_seek != NULL) {
    *angle_seek = 0.0f;
  }
  if (camera_shake != NULL) {
    *camera_shake = 0.0f;
  }
  if (separation_scale != NULL) {
    *separation_scale = 0.0f;
  }

  single_player_pullback = 0.0f;
  two_player_pullback = 0.0f;
  camera_height_above_ground = 0.0f;
  for (i = 0; i < TempSPosCount; ++i) {
    candidate = &TempSPosList[i];
    if (socket_changed == 0 ||
        candidate->sock_index == camera_socket_position->sock_index ||
        SockBitSet(&sock_sys->socks[camera_socket_position->sock_index],
                   candidate->sock_index) == 0) {
      sock = &sock_sys->socks[candidate->sock_index];

      if ((sock->flags & 0x80) != 0) {
        local_x.x = 1.0f;
        local_x.y = 0.0f;
        local_x.z = 0.0f;
        local_y.x = 0.0f;
        local_y.y = 1.0f;
        local_y.z = 0.0f;
        NuVecSub(&scratch, &average_camera_position, &candidate->midpoint);
        NuVecRotateX(&local_x, &local_x, candidate->camera_rotation.x);
        NuVecRotateY(&local_x, &local_x, candidate->camera_rotation.y);
        NuVecRotateX(&local_y, &local_y, candidate->camera_rotation.x);
        NuVecRotateY(&local_y, &local_y, candidate->camera_rotation.y);
        projection_x = NuVecDot(&scratch, &local_x);
        projection_y = NuVecDot(&scratch, &local_y);
        projection_x *= sock->camera_local_x_ratio;
        projection_y *= sock->camera_vertical_ratio;
        NuVecScale(&local_x, &local_x, projection_x);
        NuVecScale(&local_y, &local_y, projection_y);
        NuVecAdd(&candidate_camera, &local_x, &local_y);
        NuVecAdd(&candidate_camera, &candidate_camera,
                 &candidate->camera_position);
      } else {
        candidate_camera = candidate->camera_position;
      }

      if (sock->camera_rail_offset != 0.0f) {
        scratch.x = scratch.y = 0.0f;
        scratch.z = 1.0f;
        NuVecRotateX(&scratch, &scratch, candidate->camera_rotation.x);
        NuVecRotateY(&scratch, &scratch, candidate->camera_rotation.y);
        working_scale = sock->camera_rail_offset;
        candidate_camera.x =
            (f64)scratch.x * working_scale + candidate_camera.x;
        candidate_camera.y =
            (f64)scratch.y * working_scale + candidate_camera.y;
        candidate_camera.z =
            (f64)scratch.z * working_scale + candidate_camera.z;
      }

      if (sock->lateral != NULL) {
        SockSysPointAlongSpline(&scratch, sock->lateral, candidate->segment,
                                candidate->next_segment, candidate->ratio);
        local_right.x = 1.0f;
        local_right.z = 0.0f;
        local_right.y = 0.0f;
        NuVecRotateY(&local_right, &local_right,
                     candidate->midpoint_rotation.y);
        displacement.x = scratch.x - candidate->midpoint.x;
        displacement.z = scratch.z - candidate->midpoint.z;
        side = (f64)local_right.x * displacement.x +
               (f64)local_right.z * displacement.z;
        magnitude = side;

        SockSysPointAlongSpline(&scratch, sock->a, candidate->segment,
                                candidate->next_segment, candidate->ratio);
        displacement.x = scratch.x - candidate->midpoint.x;
        displacement.z = scratch.z - candidate->midpoint.z;
        half_width = NuFsqrt((f64)displacement.x * displacement.x +
                             (f64)displacement.z * displacement.z);
        SockSysPointAlongSpline(&scratch, sock->b, candidate->segment,
                                candidate->next_segment, candidate->ratio);
        displacement.x = scratch.x - candidate->midpoint.x;
        displacement.z = scratch.z - candidate->midpoint.z;
        half_width += NuFsqrt((f64)displacement.x * displacement.x +
                              (f64)displacement.z * displacement.z);
        half_width = (f64)half_width * 0.5;
        if (half_width > 0.0f) {
          lateral_ratio = (f64)magnitude / half_width * working_scale;
        } else {
          lateral_ratio = 0.0f;
        }
      } else {
        lateral_ratio = sock->camera_lateral_ratio;
      }

      if (lateral_ratio != 0.0f && (sock->flags & 0x80) == 0) {
        displacement.x =
            ((f64)average_camera_position.x - candidate->midpoint.x) *
            lateral_ratio;
        displacement.z =
            ((f64)average_camera_position.z - candidate->midpoint.z) *
            lateral_ratio;
        if (sock->left != NULL || sock->right != NULL) {
          magnitude = NuFsqrt((f64)displacement.x * displacement.x +
                              (f64)displacement.z * displacement.z);
          local_right.x = 1.0f;
          local_right.z = 0.0f;
          local_right.y = 0.0f;
          NuVecRotateY(&local_right, &local_right,
                       candidate->midpoint_rotation.y);
          side = (f64)local_right.x * displacement.x +
                 (f64)local_right.z * displacement.z;
          have_limit = 0;
          if (side < 0.0f) {
            if (sock->left != NULL) {
              SockSysPointAlongSpline(&scratch, sock->left, candidate->segment,
                                      candidate->next_segment,
                                      candidate->ratio);
              have_limit = 1;
            }
          } else if (sock->right != NULL) {
            SockSysPointAlongSpline(&scratch, sock->right, candidate->segment,
                                    candidate->next_segment, candidate->ratio);
            have_limit = 1;
          }
          if (have_limit) {
            NUVEC limit_offset;

            limit_offset.x = scratch.x - candidate->camera_position.x;
            limit_offset.z = scratch.z - candidate->camera_position.z;
            half_width = NuFsqrt((f64)limit_offset.x * limit_offset.x +
                                 (f64)limit_offset.z * limit_offset.z);
            if (magnitude > half_width) {
              working_scale = (f64)half_width / magnitude;
              displacement.x = (f64)displacement.x * working_scale;
              displacement.z = (f64)displacement.z * working_scale;
            }
          }
        }
        candidate_camera.x += displacement.x;
        candidate_camera.z += displacement.z;
      }

      if (sock->camera_vertical_ratio != 0.0f && (sock->flags & 0x80) == 0) {
        displacement.y =
            (f64)sock->camera_vertical_ratio *
            ((f64)average_camera_position.y - candidate->midpoint.y);
        candidate_camera.y += displacement.y;
      }

      if ((sock->camera_arena_blend.x > 0.0f ||
           sock->camera_arena_blend.y > 0.0f ||
           sock->camera_arena_blend.z > 0.0f) &&
          (sock->camera_arena_offset.x != 0.0f ||
           sock->camera_arena_offset.y != 0.0f ||
           sock->camera_arena_offset.z != 0.0f)) {
        NuVecAdd(&scratch, &average_player_position,
                 &sock->camera_arena_offset);
        if (sock->camera_arena_blend.x < 1.0f) {
          candidate_camera.x = ((f64)scratch.x - candidate_camera.x) *
                                   sock->camera_arena_blend.x +
                               candidate_camera.x;
        } else {
          candidate_camera.x = scratch.x;
        }
        if (sock->camera_arena_blend.y < 1.0f) {
          candidate_camera.y = ((f64)scratch.y - candidate_camera.y) *
                                   sock->camera_arena_blend.y +
                               candidate_camera.y;
        } else {
          candidate_camera.y = scratch.y;
        }
        if (sock->camera_arena_blend.z < 1.0f) {
          candidate_camera.z = ((f64)scratch.z - candidate_camera.z) *
                                   sock->camera_arena_blend.z +
                               candidate_camera.z;
        } else {
          candidate_camera.z = scratch.z;
        }
        if ((sock->flags & 0x20) != 0) {
          candidate_camera.y =
              EnforceSockYLimits(candidate_camera.y, candidate, sock_sys);
        }
      } else if (sock->camera_arena_offset.y != 0.0f) {
        height_sum = 0.0f;
        for (player = 0; player < player_count; ++player) {
          height_sum += player_camera_positions[player].y;
          height_sum += sock->camera_arena_offset.y;
        }
        candidate_camera.y = (f64)height_sum / rounded_player_count;
        if ((sock->flags & 0x20) != 0) {
          candidate_camera.y =
              EnforceSockYLimits(candidate_camera.y, candidate, sock_sys);
        }
      }

      if (sock->camera_distance_to_target != 0.0f) {
        if ((sock->flags & 0x2000) != 0) {
          scratch.x = camera_target->x - candidate_camera.x;
          scratch.y = 0.0f;
          scratch.z = camera_target->z - candidate_camera.z;
        } else {
          NuVecSub(&scratch, camera_target, &candidate_camera);
        }
        NuVecNorm(&scratch, &scratch);
        candidate_camera.x =
            (f64)camera_target->x - sock->camera_distance_to_target * scratch.x;
        candidate_camera.z =
            (f64)camera_target->z - sock->camera_distance_to_target * scratch.z;
        if ((sock->flags & 0x2000) == 0) {
          candidate_camera.y = (f64)camera_target->y -
                               sock->camera_distance_to_target * scratch.y;
        }
      } else {
        if (sock->camera_pullback_ratio != 0.0f) {
          candidate_camera.x = ((f64)camera_target->x - candidate_camera.x) *
                                   sock->camera_pullback_ratio +
                               candidate_camera.x;
          candidate_camera.y = ((f64)camera_target->y - candidate_camera.y) *
                                   sock->camera_pullback_ratio +
                               candidate_camera.y;
          candidate_camera.z = ((f64)camera_target->z - candidate_camera.z) *
                                   sock->camera_pullback_ratio +
                               candidate_camera.z;
        }
      }

      if (!(sock->look_ratio_xz == 1.0f && sock->look_ratio_y == 1.0f &&
            sock->look_ahead_segments == 0)) {
        if (sock->look != NULL) {
          SockSysPointAlongSpline(&look_position, sock->look,
                                  candidate->segment, candidate->next_segment,
                                  candidate->ratio);
        } else {
          i32 look_from;
          i32 look_to;

          look_position.x = look_position.y = 0.0f;
          look_position.z = NuVecDist(&candidate_camera, camera_target, NULL);
          if (SockSegmentsAhead(sock, candidate->segment, &look_from,
                                &look_to) != 0) {
            {
              i32 difference = sock->cam_rotations[look_to].x -
                               sock->cam_rotations[look_from].x;
              if (difference > 0x8000) {
                difference -= 0x10000;
              } else if (difference < -0x8000) {
                difference += 0x10000;
              }
              pitch = (u16)(i32)(sock->cam_rotations[look_from].x +
                                 difference * candidate->ratio);
            }
            {
              i32 difference = sock->cam_rotations[look_to].y -
                               sock->cam_rotations[look_from].y;
              if (difference > 0x8000) {
                difference -= 0x10000;
              } else if (difference < -0x8000) {
                difference += 0x10000;
              }
              yaw = (u16)(i32)(sock->cam_rotations[look_from].y +
                               difference * candidate->ratio);
            }
            NuVecRotateX(&look_position, &look_position, pitch);
            NuVecRotateY(&look_position, &look_position, yaw - 0x1555);
          } else {
            NuVecRotateX(&look_position, &look_position,
                         candidate->camera_rotation.x);
            NuVecRotateY(&look_position, &look_position,
                         candidate->camera_rotation.y);
          }
          NuVecAdd(&look_position, &look_position, &candidate_camera);
        }
        accumulated_target.x =
            ((f64)camera_target->x - look_position.x) * sock->look_ratio_xz +
            look_position.x + accumulated_target.x;
        accumulated_target.y =
            ((f64)camera_target->y - look_position.y) * sock->look_ratio_y +
            look_position.y + accumulated_target.y;
        accumulated_target.z =
            ((f64)camera_target->z - look_position.z) * sock->look_ratio_xz +
            look_position.z + accumulated_target.z;
      } else {
        NuVecAdd(&accumulated_target, &accumulated_target, camera_target);
      }

      NuVecAdd(camera_position, camera_position, &candidate_camera);
      if (overlap_blend != NULL) {
        *overlap_blend += sock->overlap_blend_ratio;
      }
      if (position_seek != NULL) {
        *position_seek += sock->camera_position_seek;
      }
      if (angle_seek != NULL) {
        *angle_seek += sock->camera_angle_seek;
      }
      if (camera_shake != NULL) {
        *camera_shake += sock->camera_shake;
      }
      single_player_pullback += sock->single_player_pullback;
      two_player_pullback += sock->two_player_pullback;
      camera_height_above_ground += sock->camera_height_above_ground;
      ++contributing_sockets;
    }
  }

  if (contributing_sockets > 0) {
    working_scale = 1.0 / (f64)contributing_sockets;
    NuVecScale(camera_position, camera_position, working_scale);
    if (overlap_blend != NULL) {
      *overlap_blend *= working_scale;
    }
    if (position_seek != NULL) {
      *position_seek *= working_scale;
    }
    if (angle_seek != NULL) {
      *angle_seek *= working_scale;
    }
    if (camera_shake != NULL) {
      *camera_shake *= working_scale;
    }
    single_player_pullback *= working_scale;
    two_player_pullback *= working_scale;
    if (separation_scale != NULL) {
      *separation_scale = two_player_pullback * working_scale;
    }
    NuVecScale(camera_target, &accumulated_target, working_scale);
    camera_height_above_ground *= working_scale;
  }

  if (camera_height_above_ground > 0.0f) {
    height_sum = NewShadow(camera_position, 0.0f, 5.0f, -1);
    if (height_sum != 2000000.0f &&
        camera_position->y < (f64)height_sum + camera_height_above_ground) {
      camera_position->y = (f64)height_sum + camera_height_above_ground;
    }
  }

  if (player_count == 1 && single_player_pullback != 0.0f) {
    working_scale = NuVecDist(camera_target, camera_position, &scratch);
    if (working_scale > 1.0f) {
      NuVecNorm(&scratch, &scratch);
      if ((f64)working_scale - single_player_pullback < 1.0) {
        single_player_pullback = working_scale - 1.0f;
      }
      camera_position->x =
          (f64)scratch.x * single_player_pullback + camera_position->x;
      camera_position->y =
          (f64)scratch.y * single_player_pullback + camera_position->y;
      camera_position->z =
          (f64)scratch.z * single_player_pullback + camera_position->z;
    }
  }
  if (player_count == 2 && two_player_pullback != 0.0f) {
    // The reference has distinct spatial and planar pullback blocks.
    if (camera_socket_position->sock_index != -1 &&
        (sock_sys->socks[camera_socket_position->sock_index].flags & 0x400) !=
            0) {
      if ((sock_sys->socks[camera_socket_position->sock_index].flags &
           0x4000) != 0) {
        pair_offset = SockFabs(player_camera_positions[0].y -
                               player_camera_positions[1].y);
      } else {
        pair_offset = NuVecXZDist(&player_camera_positions[0],
                                  &player_camera_positions[1], NULL);
      }
      pair_offset *= -two_player_pullback;
      working_scale = NuVecXZDist(camera_target, camera_position, &scratch);
      NuVecNorm(&scratch, &scratch);
      if ((f64)working_scale - pair_offset < 1.0) {
        pair_offset = working_scale - 1.0f;
      }
      camera_position->x = (f64)scratch.x * pair_offset + camera_position->x;
      camera_position->z = (f64)scratch.z * pair_offset + camera_position->z;
    } else {
      if ((sock_sys->socks[camera_socket_position->sock_index].flags &
           0x4000) != 0) {
        pair_offset = SockFabs(player_camera_positions[0].y -
                               player_camera_positions[1].y);
      } else {
        pair_offset = NuVecDist(&player_camera_positions[0],
                                &player_camera_positions[1], NULL);
      }
      pair_offset *= -two_player_pullback;
      working_scale = NuVecDist(camera_target, camera_position, &scratch);
      NuVecNorm(&scratch, &scratch);
      if ((f64)working_scale - pair_offset < 1.0) {
        pair_offset = working_scale - 1.0f;
      }
      camera_position->x = (f64)scratch.x * pair_offset + camera_position->x;
      camera_position->y = (f64)scratch.y * pair_offset + camera_position->y;
      camera_position->z = (f64)scratch.z * pair_offset + camera_position->z;
    }
  }
  return 1;
}
