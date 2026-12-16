// gameapi/unk_005a1700.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005a1700
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005a1700(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "../nu2api/numath/nuvec.h"

typedef struct KEEP_SCREEN_PLANE { // size 0x18
  NUVEC point;                     // 0x00
  NUVEC normal;                    // 0x0c
} KEEP_SCREEN_PLANE;

void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);

struct CamResetView {
  u8 pad0[0x218];
  f32 f218, f21c, f220, f224, f228, f22c, f230, f234, f238, f23c;
};
extern CamResetView *GameCam;

// FUNCTION: LEGOBATMAN 0x005a1720
void CamResetFloats_005a1720(CamResetView *cam) {
  if (cam == 0) {
    cam = GameCam;
  }
  cam->f238 = 0.0f;
  cam->f23c = 0.0f;
  cam->f230 = 0.0f;
  cam->f234 = 0.0f;
  cam->f228 = 0.0f;
  cam->f22c = 0.0f;
  cam->f218 = 0.0f;
  cam->f21c = 0.0f;
  cam->f220 = 0.0f;
  cam->f224 = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/camera.cpp
// FUNCTION: LEGOBATMAN 0x005a1db0
static void MakePlayPlane(KEEP_SCREEN_PLANE *plane, NUVEC *a, NUVEC *b,
                          NUVEC *c, NUVEC *d) {
  NUVEC first_edge;
  NUVEC second_edge;
  plane->point.x = (a->x + b->x + c->x + d->x) * 0.25f;
  plane->point.y = (a->y + b->y + c->y + d->y) * 0.25f;
  plane->point.z = (a->z + b->z + c->z + d->z) * 0.25f;
  NuVecSub(&first_edge, b, a);
  NuVecSub(&second_edge, c, a);
  NuVecCross(&plane->normal, &first_edge, &second_edge);
  NuVecNorm(&plane->normal, &plane->normal);
}

struct PlayCorner {
  NUVEC near_point;
  NUVEC far_point;
};
struct numtx_s {
  f32 m[16];
};
struct PlayCam {
  u8 pad0[0x78];
  numtx_s target_mtx;
  numtx_s render_mtx;
  u8 pad_f8[0x24];
  NUVEC position;
};
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;
extern NUVEC PlayPlaneCorners[4];
extern f32 PP_dist;
extern i32 PlayPlanesUseRenderMtx;
extern KEEP_SCREEN_PLANE PlayPlane[6];
void NuVecMtxRotate(NUVEC *out, NUVEC *v, numtx_s *m);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);

// FUNCTION: LEGOBATMAN 0x005a1e30
void MakePlayPlanes(PlayCam *camera) {
  NUVEC ray;
  PlayCorner corners[4];
  i32 i;
  for (i = 0; i < 4; i++) {
    ray.x = PlayPlaneCorners[i].x * PANEL3DMULX;
    ray.y = PlayPlaneCorners[i].y * PANEL3DMULY;
    ray.z = PlayPlaneCorners[i].z;
    NuVecMtxRotate(&ray, &ray,
                   PlayPlanesUseRenderMtx != 0 ? &camera->render_mtx
                                               : &camera->target_mtx);
    NuVecAdd(&corners[i].near_point, &ray, &camera->position);
    NuVecNorm(&ray, &ray);
    corners[i].far_point.x = corners[i].near_point.x + PP_dist * ray.x;
    corners[i].far_point.y = (PP_dist * ray.y) + corners[i].near_point.y;
    corners[i].far_point.z = corners[i].near_point.z + PP_dist * ray.z;
  }
  // Plane order is near, left, right, top, bottom, far.
  MakePlayPlane(&PlayPlane[1], &corners[0].near_point, &corners[0].far_point,
                &corners[2].far_point, &corners[2].near_point);
  MakePlayPlane(&PlayPlane[2], &corners[1].far_point, &corners[1].near_point,
                &corners[3].near_point, &corners[3].far_point);
  MakePlayPlane(&PlayPlane[3], &corners[0].near_point, &corners[1].near_point,
                &corners[1].far_point, &corners[0].far_point);
  MakePlayPlane(&PlayPlane[4], &corners[2].near_point, &corners[2].far_point,
                &corners[3].far_point, &corners[3].near_point);
  MakePlayPlane(&PlayPlane[0], &corners[0].near_point, &corners[2].near_point,
                &corners[3].near_point, &corners[1].near_point);
  MakePlayPlane(&PlayPlane[5], &corners[0].far_point, &corners[1].far_point,
                &corners[3].far_point, &corners[2].far_point);
}
