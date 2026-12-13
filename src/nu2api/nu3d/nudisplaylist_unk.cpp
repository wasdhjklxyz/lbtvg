// nu2api/nu3d/nudisplaylist_unk.cpp: between nuanim_gen.cpp (0x0072c750) and
// job_occlusion.cpp (0x0073bbc0); NuSpecialDrawAt sits next to the display
// list renderer it calls.

#include "nuspecial.h"

int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *mtx, int a, int b,
                             int c);

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vucharidx_s { // size 0x4
  u16 unicode;               // 0x0
  u16 index;                 // 0x2
} VUCHARIDX;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufntchar_s { // size 0xc
  f32 x;                     // 0x0
  f32 y;                     // 0x4
  f32 width;                 // 0x8
} VUFNTCHAR;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
struct vufnt_s {                              // size 0x4c
  u8 unknown_0000[6];                         // 0x00
  u16 flags;                                  // 0x06
  i32 size;                                   // 0x08
  i32 glyph_count;                            // 0x0c
  i32 unicode_count;                          // 0x10
  f32 height;                                 // 0x14
  f32 baseline;                               // 0x18
  f32 space_width;                            // 0x1c
  i32 mode;                                   // 0x20
  f32 ic_gap;                                 // 0x24
  void *legacy_font;                          // 0x28
  f32 *x_scale;                               // 0x2c
  f32 *y_scale;                               // 0x30
  VUFNTCHAR *glyphs;                          // 0x34
  VUCHARIDX *unicode_map;                     // 0x38
  void *hdr;                                  // 0x3c
  struct numtl_s *material;                   // 0x40
  u32 *color_abgr;                            // 0x44
  struct nuqfnt_render_data_s *platform_data; // 0x48
};

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct font_stream_anchor_s { // size 0x5
  u8 prefix[4];                       // 0x0
  u8 stream_anchor;                   // 0x4
} FONT_STREAM_ANCHOR;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

f32 NuQFntPrintJustifiedRSW(void *, VUFNT *, u16 *, f32, f32, f32, f32, f32,
                            f32, f32, u32, NUMTX *);

extern VUFNT *system_qfont;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00739f90
f32 NuQFntPrintJustifiedW(VUFNT *font, u16 *text, f32 x, f32 y, f32 z, f32 sx,
                          f32 sy, f32 width, f32 line_spacing, u32 colour,
                          NUMTX *matrix) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return NuQFntPrintJustifiedRSW(
      &((FONT_STREAM_ANCHOR *)font->material)->stream_anchor, font, text, x, y,
      z, sx, sy, width, line_spacing, colour, matrix);
}

// FUNCTION: LEGOBATMAN 0x0073aa10
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx) {
  if (sp && sp->scene && sp->display_special)
    return NuDisplayListRndrSpecial(sp, mtx, 0, 0, 0);
  return 0;
}

#include "../numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nuvisibilityresult_s {                 // size 0x2c
  i32 instance_count;                                 // 0x00
  struct nuvisioctree_s *octree;                      // 0x04
  struct NUGSCN_s *source_scene;                      // 0x08
  struct visibility_occlusion_grid_s *occlusion_data; // 0x0c
  u8 unknown_10[4];                                   // 0x10
  struct visibility_instance_tree_s *instance_tree;   // 0x14
  void *portal_marker;                                // 0x18
  u8 *portal_bits;                                    // 0x1c
  u8 *clip_results;                                   // 0x20
  u8 *instance_tree_bits;                             // 0x24
  u32 flags;                                          // 0x28
} NUVISIBILITYRESULT;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nugscn_instance_bounds_s { // size 0x20
  NUVEC4 center;                          // 0x00
  NUVEC4 extent;                          // 0x10
} NUGSCN_INSTANCE_BOUNDS;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct NUGSCN_s {                                    // size 0x20c
  i32 *texture_ids;                                          // 0x000
  i32 texture_count;                                         // 0x004
  struct nutexdim_s **textures;                              // 0x008
  struct numtl_s **materials;                                // 0x00c
  i32 material_count;                                        // 0x010
  i32 num_objects;                                           // 0x014
  struct nugobj_s **objects;                                 // 0x018
  i32 num_instances;                                         // 0x01c
  struct nuinstance_s *instances;                            // 0x020
  i32 special_count;                                         // 0x024
  struct nuspecial_legacy_s *specials;                       // 0x028
  u32 unknown_002c;                                          // 0x02c
  i32 spline_count;                                          // 0x030
  struct nugspline_s *splines;                               // 0x034
  u32 unknown_0038[2];                                       // 0x038
  struct NUGSCN_s **additional_scenes;                       // 0x040
  i32 frame_reset_marker;                                    // 0x044
  i16 num_instance_animations;                               // 0x048
  i16 num_instance_animation_data;                           // 0x04a
  struct nuinstanim_s *instance_animations;                  // 0x04c
  struct numtx_s *instance_animation_matrices;               // 0x050
  void **instance_animation_data;                            // 0x054
  i32 num_instance_ids;                                      // 0x058
  void *instance_ids;                                        // 0x05c
  i32 num_texture_anims;                                     // 0x060
  struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x064
  u16 *texture_anim_ids;                                     // 0x068
  i32 max_portals;                                           // 0x06c
  struct NUPORTAL *portals;                                  // 0x070
  i32 num_rooms;                                             // 0x074
  struct NUGSCNROOM_s *rooms;                                // 0x078
  u32 unknown_007c[8];                                       // 0x07c
  struct NUPORTAL_FRUSTUM *portal_frusta[16];                // 0x09c
  i32 num_portal_frusta;                                     // 0x0dc
  i32 camera_room;                                           // 0x0e0
  i32 portal_depth;                                          // 0x0e4
  u32 unknown_e8[2];                                         // 0x0e8
  i32 sphere_count;                                          // 0x0f0
  i32 portal_instance_count;                                 // 0x0f4
  struct NUPORTALSPHERE *portal_spheres;                     // 0x0f8
  NUGSCN_INSTANCE_BOUNDS *portal_boxes;                      // 0x0fc
  u32 unknown_100[4];                                        // 0x100
  struct nudisplay_list_s *display_list;                     // 0x110
  u32 unknown_0114[3];                                       // 0x114
  NUVISIBILITYRESULT visibility;                             // 0x120
  u32 unknown_014c[3];                                       // 0x14c
  i32 shader_texture_animation_enabled;                      // 0x158
  u32 unknown_015c[3];                                       // 0x15c
  i32 character_version_selector;                            // 0x168
  u32 unknown_016c[0x19];                                    // 0x16c
  struct SCENE_FIXUP_NATIVE *native_scene;                   // 0x1d0

  struct {                                       // size 0xc
    u8 *data;                                    // 0x1d4
    u32 size;                                    // 0x1d8
    u32 unknown_08;                              // 0x1dc
  } ingest;                                      // 0x1d4
  struct nugscn_anim_lookup_s *end_frame_lookup; // 0x1e0
  u32 unknown_01e4[4];                           // 0x1e4
  u32 legacy_format;                             // 0x1f4
  u32 unknown_01f8[5];                           // 0x1f8
} NUGSCN;

void NuDisplaySceneRndr(struct nudisplay_list_s *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073bb60
void NuGScnRndr(NUGSCN *scene) {
  if (scene->additional_scenes != NULL && scene->frame_reset_marker > 0) {
    NuDisplaySceneRndr(
        scene->additional_scenes[scene->frame_reset_marker - 1]->display_list);
  } else {
    NuDisplaySceneRndr(scene->display_list);
  }
  ++scene->frame_reset_marker;
}
