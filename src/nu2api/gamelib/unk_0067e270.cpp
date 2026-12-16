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

typedef struct SOCKCAM_s {
  i16 length;
} SOCKCAM;

typedef struct SOCKPTS_s {
  i16 length;
  u8 pad2[6];
  NUVEC *pts; // 0x08
} SOCKPTS;

typedef struct SOCKROT_s {
  u16 x;
  u16 y;
} SOCKROT;

typedef struct SOCK_s {
  SOCKPTS *cam;     // 0x00
  SOCKPTS *a;       // 0x04
  SOCKPTS *b;       // 0x08
  SOCKPTS *c;       // 0x0c
  SOCKPTS *d;       // 0x10
  SOCKPTS *mid;     // 0x14
  SOCKPTS *left;    // 0x18
  SOCKPTS *right;   // 0x1c
  SOCKPTS *look;    // 0x20
  SOCKPTS *lateral; // 0x24
  SOCKPTS *trackin; // 0x28
  SOCKPTS *limit;   // 0x2c
  i16 length;       // 0x30
  u8 valid;
  u8 looping; // 0x33
  u8 pad34[0x40 - 0x34];
  NUVEC min;    // 0x40
  NUVEC max;    // 0x4c
  NUVEC center; // 0x58
  f32 extent;   // 0x64
  u16 flags;    // 0x68
  u8 pad6c[0x074 - 0x6c];
  f32 mid_force_inner_radius; // 0x074, saga-pc socksys.h
  f32 mid_force_outer_radius; // 0x078, saga-pc socksys.h
  f32 look_scale;             // 0x07c
  f32 look_width;             // 0x080
  f32 look_height;            // 0x084
  f32 look_ratio_xz;          // 0x088
  f32 look_ratio_y;           // 0x08c
  f32 camera_position_seek;   // 0x090
  f32 camera_angle_seek;      // 0x094
  u8 pad1[0x04];              // 0x098
  f32 camera_local_x_ratio;   // 0x09c
  f32 camera_vertical_ratio;  // 0x0a0
  f32 camera_lateral_ratio;   // 0x0a4
  f32 camera_arena_offset[3]; // 0x0a8, saga-pc socksys.h NUVEC
                              // camera_arena_offset
  f32 camera_rail_offset;     // 0x0b4, saga-pc socksys.h
  f32 camera_arena_blend[3];  // 0x0b8, saga-pc socksys.h NUVEC
  u8 pad_c4[0xe0 - 0xc4];
  char name[0x10];         // 0xe0
  f32 overlap_blend_ratio; // 0xf0
  u8 pad3[0x184 - 0xf4];
} SOCK;

typedef struct SOCKSYS_s {
  SOCK *sock; // 0x00
  i32 count;  // 0x04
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

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
  i16 length;                // 0x0
  i16 pt_size;               // 0x2
  char *name;                // 0x4
  NUVEC *pts;                // 0x8
} NUGSPLINE;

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
extern char *tSockCAM, *tSockA, *tSockB, *tSockC, *tSockD, *tSockMID,
    *tSockLEFT, *tSockRIGHT, *tSockLOOK, *tSockLATERAL, *tSockTRACKIN,
    *tSockLIMIT;
SOCKPTS *NuSplineFind(NUGSCN *scene, char *name);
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

// STUB: LEGOBATMAN 0x0067e6d0
// from saga-pc nu2api/socksysall.c
void SockSysFindInScene(SOCKSYS *sock_sys, NUGSCN *gscn) {
  i32 i;
  i32 j;
  SOCK *sock;
  i32 len;
  float extent_z;

  char name[256];

  if ((gscn != NULL) && (sock_sys != NULL)) {
    sock = sock_sys->sock;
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

struct SockPos {
  u8 pad0;
  i8 sock;
  i16 seg;
  f32 ratio;
  NUVEC pos;
  u8 pad14[0x28 - 0x14];
  i16 next_seg;
};

// STUB: LEGOBATMAN 0x0067f020
i32 FUN_0067f020(SOCKSYS *sys, SockPos *p, NUVEC *out, f32 *dist) {
  NUVEC tmp;
  SOCK *socks;
  SOCK *s;
  if (p == NULL || p->sock == -1 || sys == NULL) {
    return 0;
  }
  socks = sys->sock;
  s = &socks[p->sock];
  if (s->valid == 0 || s->trackin == NULL) {
    return 0;
  }
  if (out == NULL) {
    out = &tmp;
  }
  SockSysPointAlongSpline(out, (NUGSPLINE *)s->trackin, p->seg, p->next_seg,
                          p->ratio);
  if (dist != NULL) {
    *dist = NuVecDist(out, &p->pos, 0);
  }
  return 1;
}

struct MidSegView {
  char pad0[0x60];
  nuvec_s midpoint;
  nuvec_s next_midpoint;
  char pad78[0x80 - 0x78];
};
struct MidPtsView {
  char pad0[8];
  nuvec_s *pts;
};
struct MidSockView {
  char pad0[0x14];
  MidPtsView *mid;
  char pad18[0x34 - 0x18];
  MidSegView *segments;
};
struct MidPosView {
  char pad0[2];
  i16 segment;
  f32 ratio;
  char pad8[0x28 - 8];
  i16 next_segment;
};
extern nuvec_s temp_sockmidpos;

// FUNCTION: LEGOBATMAN 0x0067f330
static void SockSysPointAlongMID(MidSockView *sock, MidPosView *position,
                                 nuvec_s *result) {
  nuvec_s *from;
  nuvec_s *to;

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

struct SockAheadView {
  u8 pad0[0x30];
  u16 length;
  u8 pad32[1];
  u8 looping;
  u8 pad34[0x6d - 0x34];
  u8 look_ahead_segments;
};

struct SockPosView {
  nuvec_s midpoint; // 0x00
  u8 pad0c[0x1c - 0xc];
  u16 rot[2]; // 0x1c
  u8 pad20[0x38 - 0x20];
};
extern SockPosView TempSPosList[];
extern i32 TempSPosCount;
extern nuvec_s temp_pos;

// STUB: LEGOBATMAN 0x0067fb30
void ComplexSockAngles(u16 *angles) {
  SockPosView *positions;
  i32 count;

  positions = TempSPosList;
  count = TempSPosCount;
  if (count > 0) {
    angles[0] = positions[0].rot[0];
    angles[1] = positions[0].rot[1];
    if (count > 1) {
      nuvec_s midpoint;

      midpoint = positions[0].midpoint;
      {
        i32 i;

        for (i = 1; i < count; ++i) {
          nuvec_s from;
          nuvec_s to;
          nuvec_s direction;
          nuvec_s offset;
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
              angles[0] = positions[i].rot[0];
              angles[1] = positions[i].rot[1];
              midpoint = to;
            } else {
              ratio = projection / distance;
              {
                i32 difference = positions[i].rot[0] - angles[0];
                if (difference > 0x8000) {
                  difference -= 0x10000;
                } else if (difference < -0x8000) {
                  difference += 0x10000;
                }
                angles[0] += (u16)((f32)difference * ratio);
              }
              {
                i32 difference = positions[i].rot[1] - angles[1];
                if (difference > 0x8000) {
                  difference -= 0x10000;
                } else if (difference < -0x8000) {
                  difference += 0x10000;
                }
                angles[1] += (u16)((f32)difference * ratio);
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

struct SockNamedEntry {
  char pad0[0x32];
  char active;
  char pad1[0xad];
  char name[1];
  char pad2[0x184 - 0xe1];
};

struct SockNamedView {
  SockNamedEntry *entries;
};

struct CurveElem {
  char pad0[0x78];
  f32 scale;
  f32 bias;
};
struct CurveGroup {
  char pad0[0x34];
  CurveElem *elems;
  char pad1[0x184 - 0x38];
};
struct CurveHolder {
  CurveGroup *groups;
};
struct CurveRef {
  char b0;
  signed char group;
  i16 elem;
  f32 t;
};

struct SockSetPos {
  u8 pad0;
  u8 index1;
  i16 segment2;
  f32 ratio;
  u8 pad8[0x14 - 8];
  i32 v14, v18, v1c;
  u8 pad20[0x28 - 0x20];
  i16 next_segment;
  u8 b2a;
  u8 b2b;
  u8 pad2c[0x34 - 0x2c];
  u32 mask;
};
struct SockSetEntry {
  u8 pad0[0x30];
  u16 length;
  u8 pad32;
  u8 looping;
};
struct SockSetHolder {
  SockSetEntry *entries;
};
extern i32 g_unk00ad39d0, g_unk00ad39d4, g_unk00ad39d8;
void FUN_0067f0b0(SockSetHolder *h);

// STUB: LEGOBATMAN 0x0067fdf0
void FUN_0067fdf0(SockSetHolder *holder, SockSetPos *pos, u32 index,
                  i32 segment, f32 ratio) {
  pos->index1 = 0xff;
  if (holder == 0 || index > 0x1f)
    return;
  SockSetEntry *e = (SockSetEntry *)((char *)holder->entries + index * 0x184);
  i32 length = e->length;
  if (e->looping != 0) {
    length += 1;
    if (segment > length)
      segment = 0;
  } else if (segment > length) {
    segment = length;
  }
  if (segment < 0)
    segment = 0;
  if (ratio < 0.0f)
    ratio = 0.0f;
  else if (ratio > 1.0f)
    ratio = 1.0f;
  pos->next_segment = segment + 1;
  pos->ratio = ratio;
  pos->index1 = index;
  pos->segment2 = segment;
  if (pos->next_segment == length && e->looping != 0)
    pos->next_segment = 0;
  pos->b2a = 1;
  pos->b2b = 0;
  pos->mask = 1 << index;
  FUN_0067f0b0(holder);
  pos->v14 = g_unk00ad39d0;
  pos->v18 = g_unk00ad39d4;
  pos->v1c = g_unk00ad39d8;
  SockSysPointAlongMID((MidSockView *)e, (MidPosView *)pos,
                       (nuvec_s *)((char *)pos + 8));
}

// FUNCTION: LEGOBATMAN 0x0067ff50
f32 FUN_0067ff50(CurveHolder *h, CurveRef *r) {
  if (h && (u8)r->group != 0xff) {
    CurveElem *e =
        (CurveElem *)((char *)h->groups[r->group].elems + (r->elem << 7));
    return e->scale * r->t + e->bias;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0067ff90
SockNamedEntry *SockFindEntryByName(SockNamedView *view, char *name) {
  SockNamedEntry *entry;
  i32 i;
  if (view != NULL) {
    entry = view->entries;
    for (i = 0; i < 32; i++) {
      if (entry->active != 0 && NuStrICmp(name, entry->name) == 0) {
        return entry;
      }
      entry++;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0067ffe0
i32 SockSegmentsAhead(SockAheadView *sock, i32 segment, i32 *from_segment,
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
  sockpar_sock->camera_arena_offset[0] = NuFParGetFloat(parser);
  sockpar_sock->camera_arena_offset[1] = NuFParGetFloat(parser);
  sockpar_sock->camera_arena_offset[2] = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c (exact there, same size)
// FUNCTION: LEGOBATMAN 0x006804f0
void SockParOffsetBlendRatio(NUFPAR *parser, void *) {
  const f32 ratio = NuFParGetFloat(parser);
  sockpar_sock->camera_arena_blend[2] = ratio;
  sockpar_sock->camera_arena_blend[1] = ratio;
  sockpar_sock->camera_arena_blend[0] = ratio;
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

// STUB: LEGOBATMAN 0x00680b60
i32 FUN_00680b60(NUFPAR *parser) {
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
        sockpar_sock = &sock_sys->sock[sock_index];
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

// STUB: LEGOBATMAN 0x00680e60
void NuVecLerpByDist(NUVEC *out, NUVEC *a, NUVEC *b, NUVEC *p) {
  f32 d1, d2, t;
  d1 = NuVecDist(p, a, 0);
  d2 = NuVecDist(p, b, 0);
  t = d1 / (d1 + d2);
  out->x = a->x + (b->x - a->x) * t;
  out->y = a->y + (b->y - a->y) * t;
  out->z = a->z + (b->z - a->z) * t;
}

extern u32 g_unk00ad39bc[];

struct Unk680ee0Path {
  char pad0[4];
  void *unk4;
  NUVEC *pts;
};

struct Unk680ee0Elem {
  char pad0[4];
  struct {
    char pad0[8];
    NUVEC *pts;
  } *a;
  struct {
    char pad0[8];
    NUVEC *pts;
  } *b;
  char pad0c[4];
  struct {
    char pad0[8];
    NUVEC *pts;
  } *c;
  char pad14[0x68 - 0x14];
  u32 flags;
  char pad6c[0x184 - 0x6c];
};

struct Unk680ee0Node {
  char pad0[1];
  i8 elem;
  char pad2[2];
  f32 t;
  char pad8[0x20];
  i16 idx;
};

f32 NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);

// STUB: LEGOBATMAN 0x00680ee0
f32 Unk_00680ee0(NUVEC *p, Unk680ee0Node *n, void *unused, Unk680ee0Elem **e) {
  f32 r;
  NUVEC q, q2, q3;
  NUVEC pos = *p;
  pos.y = 0.0f;
  Unk680ee0Elem *el = &(*e)[n->elem];
  NUVEC *s = (NUVEC *)((char *)el->a->pts + n->idx * 12);
  f32 d1, d2;
  q.x = (s[0].x - s[-1].x) * n->t + s[-1].x;
  q.y = 0.0f;
  q.z = (s[0].z - s[-1].z) * n->t + s[-1].z;
  if (el->flags & 1) {
    s = (NUVEC *)((char *)el->b->pts + n->idx * 12);
    q2.x = (s[0].x - s[-1].x) * n->t + s[-1].x;
    q2.y = 0.0f;
    q2.z = (s[0].z - s[-1].z) * n->t + s[-1].z;
    d1 = NuVecDistSqr(&pos, &q, 0);
    d2 = NuVecDistSqr(&pos, &q2, 0);
    r = d1 > d2 ? d2 : d1;
  } else {
    s = (NUVEC *)((char *)el->c->pts + n->idx * 12);
    q3.x = (s[0].x - s[-1].x) * n->t + s[-1].x;
    q3.y = 0.0f;
    q3.z = (s[0].z - s[-1].z) * n->t + s[-1].z;
    r = NuVecDistSqr(&pos, &q, 0);
    NuVecDistSqr(&pos, &q3, 0);
  }
  if (r > 0.0f)
    r = NuFsqrt(r);
  else
    r = 0.0f;
  return r;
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

// STUB: LEGOBATMAN 0x00681ca0
void Unk_00681ca0(Unk681ca0Sys *sys, u32 index) {
  if (sys != NULL && index <= 0x1f) {
    Unk681ca0Sock *s = &sys->socks[index];
    if (s->flags & 0x100) {
      s->flags &= ~0x100;
    }
  }
}
