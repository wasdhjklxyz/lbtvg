// nu2api/gamelib/unk_0067e270.cpp: TU of unknown name, found by its
// header-static copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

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

typedef struct SOCK_s {
  u8 pad0[0x074];
  f32 mid_force_inner_radius; // 0x074, saga-pc socksys.h
  f32 mid_force_outer_radius; // 0x078, saga-pc socksys.h
  u8 pad_7c[0x090 - 0x07c];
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
  u8 pad3[0x184 - 0x0c4];
} SOCK;

typedef struct SOCKSYS_s {
  SOCK *sock; // 0x00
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
