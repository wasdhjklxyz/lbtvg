// nu2api/numath/nugraph_gen.cpp (leaked __FILE__, anchor 0x0068e660).

#include "../nucore/common.h"
#include <stddef.h>

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

struct nuvec_s;

// GLOBAL: LEGOBATMAN 0x00ad3bd4
static nuvec_s *curve;
// GLOBAL: LEGOBATMAN 0x00ad3bd8
static nuvec_s *control;

// from saga legoapi/render/core/nugraph.cpp
// FUNCTION: LEGOBATMAN 0x0068e660
extern "C" void nugraphFreeTempCurveData(void) {
  if (curve != NULL)
    NuMemFreeFn(curve, __FILE__, 0x1f7);
  curve = NULL;
  if (control != NULL)
    NuMemFreeFn(control, __FILE__, 0x1f9);
  control = NULL;
}

#include "nuvec.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct nugraph_s {  // size 0x5c
  i8 interpolation; // 0x00
  i8 point_count;   // 0x01
  u8 pad_02[2];     // 0x02
  f32 x[8];         // 0x04
  f32 y[8];         // 0x24
  f32 x_scale;      // 0x44
  f32 y_scale;      // 0x48
  f32 x_extent;     // 0x4c
  f32 y_extent;     // 0x50
  f32 x_offset;     // 0x54
  f32 y_offset;     // 0x58
};

static i32 curve_points;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068e7e0
extern "C" f32 nugraphGetXatT(nugraph_s *graph, f32 t) {
  i32 index;
  t *= (f32)curve_points;
  // MATCH-EXCEPTION: The native index conversion adds 0.5 then truncates,
  // including for negative positions.
  // NOLINTNEXTLINE(bugprone-incorrect-roundings): retain the native index
  // conversion.
  index = (i32)(t + 0.5f);
  if (index >= curve_points) {
    index = curve_points - 1;
  }
  if (curve == NULL) {
    return 0.0f;
  }
  return curve[index].x;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068e820
extern "C" f32 nugraphGetYatT(nugraph_s *graph, f32 t) {
  i32 index;
  t *= (f32)curve_points;
  // MATCH-EXCEPTION: The native index conversion adds 0.5 then truncates,
  // including for negative positions.
  // NOLINTNEXTLINE(bugprone-incorrect-roundings): retain the native index
  // conversion.
  index = (i32)(t + 0.5f);
  if (index >= curve_points) {
    index = curve_points - 1;
  }
  if (curve == NULL) {
    return 0.0f;
  }
  return curve[index].y;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068e860
f32 nugraphGetYatX(nugraph_s *graph, f32 x, i32 iterations) {
  f32 current_x = 0.0f;
  f32 upper_parameter = 1.0f;
  f32 lower_parameter = 0.0f;
  f32 lower_x = 0.0f;
  f32 upper_x = 1.0f;
  f32 bound_y;
  f32 current_y;
  f32 parameter = 0.0f;
  f32 parameter_squared = 0.0f;
  f32 step = 0.5f;
  i32 last_index = graph->point_count - 1;
  i32 segment;
  i32 i;
  NUVEC p0;
  NUVEC p1;
  NUVEC p2;
  NUVEC p3;
  x = x / (graph->x_extent * graph->x_scale);
  x -= graph->x_offset;
  if (x > 1.0f) {
    x = 1.0f;
  }
  if (x < 0.0f) {
    x = 0.0f;
  }
  if (iterations <= 0) {
    iterations = 3;
  }
  for (segment = 1; segment < graph->point_count; ++segment) {
    if (x <= graph->x[segment]) {
      switch (graph->interpolation) {
      case 0:
        p1.x = graph->x[segment - 1];
        p1.y = graph->y[segment - 1];
        p2.x = graph->x[segment];
        p2.y = graph->y[segment];
        current_x = (x - p1.x) / (p2.x - p1.x);
        current_y = p1.y + (p2.y - p1.y) * current_x;
        return current_y;
      case 1:
        if (segment >= 2) {
          p0.x = graph->x[segment - 2];
          p0.y = graph->y[segment - 2];
        } else {
          p0.x = graph->x[0] + (graph->x[0] - graph->x[1]) * (f64)0.1f;
          p0.y = graph->y[0] + (graph->y[0] - graph->y[1]) * (f64)0.1f;
        }
        p1.x = graph->x[segment - 1];
        p1.y = graph->y[segment - 1];
        p2.x = graph->x[segment];
        p2.y = graph->y[segment];
        if (segment <= graph->point_count - 2) {
          p3.x = graph->x[segment + 1];
          p3.y = graph->y[segment + 1];
        } else {
          p3.x = graph->x[last_index] +
                 (graph->x[last_index] - graph->x[last_index - 1]) * (f64)0.1f;
          p3.y = graph->y[last_index] +
                 (graph->y[last_index] - graph->y[last_index - 1]) * (f64)0.1f;
        }
        lower_x = p1.x;
        upper_x = p2.x;
        current_x = p1.x;
        for (i = 0; i < iterations; ++i) {
          if (current_x < x) {
            lower_parameter = parameter;
            lower_x = current_x;
            parameter += step;
          } else {
            upper_parameter = parameter;
            upper_x = current_x;
            parameter -= step;
          }
          step *= 0.5f;
          parameter_squared = parameter * parameter;
          current_x = 0.5 * (2.0 * p1.x + (p2.x - p0.x) * parameter +
                             (2.0 * p0.x - 5.0 * p1.x + 4.0 * p2.x - p3.x) *
                                 parameter_squared +
                             (3.0 * p1.x - p0.x - 3.0 * p2.x + p3.x) *
                                 (parameter * parameter_squared));
        }
        current_y = 0.5 * (2.0 * p1.y + (p2.y - p0.y) * parameter +
                           (2.0 * p0.y - 5.0 * p1.y + 4.0 * p2.y - p3.y) *
                               parameter_squared +
                           (3.0 * p1.y - p0.y - 3.0 * p2.y + p3.y) *
                               (parameter * parameter_squared));
        if (current_x < x) {
          bound_y =
              0.5 * (2.0 * p1.y + (p2.y - p0.y) * upper_parameter +
                     (2.0 * p0.y - 5.0 * p1.y + 4.0 * p2.y - p3.y) *
                         (upper_parameter * upper_parameter) +
                     (3.0 * p1.y - p0.y - 3.0 * p2.y + p3.y) *
                         (upper_parameter * upper_parameter * upper_parameter));
          return current_y + (bound_y - current_y) * (x - current_x) /
                                 (upper_x - current_x);
        } else {
          bound_y =
              0.5 * (2.0 * p1.y + (p2.y - p0.y) * lower_parameter +
                     (2.0 * p0.y - 5.0 * p1.y + 4.0 * p2.y - p3.y) *
                         (lower_parameter * lower_parameter) +
                     (3.0 * p1.y - p0.y - 3.0 * p2.y + p3.y) *
                         (lower_parameter * lower_parameter * lower_parameter));
          return current_y + (bound_y - current_y) * (x - current_x) /
                                 (lower_x - current_x);
        }
      case 2:
        return 0.0f;
      }
    }
  }
  return 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068eed0
extern "C" f32 nugraphGetYatXScaled(nugraph_s *graph, f32 x, i32 iterations) {
  return graph->y_extent * graph->y_scale *
         nugraphGetYatX(graph, x, iterations);
}

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

int NuFileWrite(int file, void *data, int size);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f210
extern "C" i32 nugraphFileSaveGraphOnlyToFile(nugraph_s *graph, NUFILE file) {
  i32 version = 2;
  if (file != 0) {
    NuFileWrite(file, &version, sizeof(version));
    NuFileWrite(file, graph, sizeof(*graph));
    return 1;
  }
  return 0;
}
