// gameapi/edsplines_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// STUB: LEGOBATMAN 0x005b0510
// nearest-point search over a spline, same arguments as 0x5b0690 (pos,
// SPLINEPOS_s *, spline, looping, i16, i16); not attempted. Not
// InitSplinePosition (that is 0x5b2c20, utilities_unk.cpp).
#if 0
void Unk005b0510(nuvec_s *pos, SPLINEPOS_s *position, nugspline_s *spline,
                 i32 looping, i16 first, i16 last) {}
#endif

#include "../nu2api/numath/nuvec.h"
typedef nuvec_s NUVEC;
typedef struct nugspline_s {
  i16 length;
  i16 pt_size;
  char *name;
  NUVEC *pts;
} NUGSPLINE;
i32 LineIntersectXY(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, NUVEC *first,
                    NUVEC *second);

struct SPLINEPOS_s {
  nugspline_s *spline;
  i16 segment;
  u8 looping;
  u8 finished;
  f32 distance;
  f32 segment_length;
  nuvec_s position;
  f32 along;
};
extern const f32 g_unk00851344;
extern const f32 g_unk0085eab8;
f32 XZLinesClosest(NUVEC *a0, NUVEC *a1, NUVEC *b0, NUVEC *b1, f32 *ta,
                   f32 *tb);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// STUB: LEGOBATMAN 0x005b0690
void GetNearestSplinePos(nugspline_s *sa, i32 loop_a, SPLINEPOS_s *pa,
                         nugspline_s *sb, i32 loop_b, SPLINEPOS_s *pb) {
  f32 best = g_unk00851344;
  i32 i, j, count_a, count_b, n;
  NUVEC tmp;
  f32 ta, tb;

  ((i32 *)pa)[1] = 0;
  ((i32 *)pa)[2] = 0;
  ((i32 *)pa)[3] = 0;
  ((i32 *)pa)[4] = 0;
  ((i32 *)pa)[5] = 0;
  ((i32 *)pa)[6] = 0;
  ((i32 *)pa)[7] = 0;
  ((i32 *)pb)[1] = 0;
  ((i32 *)pb)[2] = 0;
  ((i32 *)pb)[3] = 0;
  ((i32 *)pb)[4] = 0;
  ((i32 *)pb)[5] = 0;
  ((i32 *)pb)[6] = 0;
  ((i32 *)pb)[7] = 0;
  pa->spline = sa;
  pa->looping = (u8)loop_a;
  pb->spline = sb;
  pb->looping = (u8)loop_b;
  if (sa == NULL || sb == NULL || sa->length == 0 || sb->length == 0) {
    return;
  }
  count_a = sa->length;
  if (loop_a) {
    count_a++;
  }
  count_b = sb->length;
  if (loop_b) {
    count_b++;
  }
  n = count_a - 1;
  for (i = 0; i < n; i++) {
    NUVEC *a0 = &sa->pts[i % sa->length];
    NUVEC *a1 = &sa->pts[(i + 1) % sa->length];
    for (j = 0; j < count_b; j++) {
      i32 k = j % sb->length;
      NUVEC *b0 = &sb->pts[k];
      NUVEC *b1 = &sb->pts[(j + 1) % sb->length];
      f32 d = XZLinesClosest(a0, a1, b0, b1, &ta, &tb);
      if (d < best) {
        best = d;
        pa->segment = (i16)(i % sa->length);
        pa->distance = ta;
        pb->segment = (i16)k;
        pb->distance = tb;
        if (best == 0.0f) {
          break;
        }
      }
    }
  }
  pa->segment_length = NuVecDist(&sa->pts[(pa->segment + 1) % sa->length],
                                 &sa->pts[pa->segment], &tmp);
  pa->distance *= pa->segment_length;
  MoveSplinePosition(pa, g_unk0085eab8);
  pb->segment_length = NuVecDist(&sb->pts[(pb->segment + 1) % sb->length],
                                 &sb->pts[pb->segment], &tmp);
  pb->distance *= pb->segment_length;
  MoveSplinePosition(pb, g_unk0085eab8);
}

// STUB: LEGOBATMAN 0x005b0900
i32 OutSideSplineArea(NUVEC *position, NUGSPLINE *spline, NUVEC *edge_end,
                      NUVEC *edge_start, i32 inside) {
  f32 best = 1000000000.0f;
  i32 closest_index;
  i32 count;
  i32 i;
  NUVEC closest;

  if (position == 0 || spline == 0) {
    return 0;
  }
  {
    NUVEC ray_start;
    NUVEC ray_end;
    NUVEC end;
    f32 end_y;
    i32 intersections;
    i32 odd;
    ray_end = *position;
    ray_start = *position;
    end_y = ray_start.y;
    ray_start.y = -ray_start.z;
    ray_start.z = end_y;
    ray_end.z = ray_end.y;
    ray_end.y = 100000.0f;
    end = spline->pts[0];
    end_y = end.y;
    end.y = -end.z;
    end.z = end_y;
    intersections = 0;
    for (i = 1; i < spline->length; ++i) {
      NUVEC start = end;
      end = spline->pts[i];
      end_y = end.y;
      end.y = -end.z;
      end.z = end_y;
      intersections +=
          LineIntersectXY(&ray_start, &ray_end, &start, &end, 0, 0);
    }
    odd = intersections & 1;
    if (inside == 0) {
      if (odd != 0) {
        return 0;
      }
    } else if (odd == 0) {
      return 0;
    }
  }
  closest_index = 0;
  closest = spline->pts[0];
  count = spline->length;
  for (i = 0; i < count - 1; ++i) {
    NUVEC point = spline->pts[i];
    NUVEC delta;
    f32 distance;
    delta.x = point.x - position->x;
    delta.z = point.z - position->z;
    distance = delta.x * delta.x + delta.z * delta.z;
    if (distance < best) {
      closest = point;
      closest_index = i;
      best = distance;
    }
  }
  {
    NUVEC next_point;
    NUVEC previous_point;
    NUVEC end_point;
    NUVEC start_point;
    i32 previous;
    i32 next;
    f32 ax;
    f32 az;
    f32 bx;
    f32 bz;
    f32 next_distance;
    f32 previous_distance;
    if (closest_index == 0) {
      next = closest_index + 1;
      previous = count - 2;
    } else if (closest_index == count - 2) {
      next = 0;
      previous = closest_index - 1;
    } else {
      next = closest_index + 1;
      previous = closest_index - 1;
    }
    next_point = spline->pts[next];
    previous_point = spline->pts[previous];
    ax = next_point.x - position->x;
    az = next_point.z - position->z;
    bx = previous_point.x - position->x;
    bz = previous_point.z - position->z;
    next_distance = ax * ax + az * az;
    previous_distance = bx * bx + bz * bz;
    if (previous_distance <= next_distance) {
      end_point = closest;
      start_point = previous_point;
    } else {
      end_point = next_point;
      start_point = closest;
    }
    if (edge_end != 0) {
      *edge_end = end_point;
    }
    if (edge_start != 0) {
      *edge_start = start_point;
    }
  }
  return 1;
}
