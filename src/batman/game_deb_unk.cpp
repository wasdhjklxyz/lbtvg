// batman/game_deb_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

i32 LookupDebrisEffectPageIgnore(char *name, i32 page, i32 ignore);

// from saga legoapi/render/fx/game_deb.cpp
// FUNCTION: LEGOBATMAN 0x0055fd40
i32 LookupDebrisEffectPage(char *name, i32 page) {
  return LookupDebrisEffectPageIgnore(name, page, 0);
}

struct debinftype {
  char name[0x11]; // 0x00
  u8 page;         // 0x11
};

// GLOBAL: LEGOBATMAN 0x00a28cb4
extern i32 EDPP_MAX_TYPES;
// GLOBAL: LEGOBATMAN 0x00a28cb8
extern debinftype **debtab;
// GLOBAL: LEGOBATMAN 0x009eaec4
extern i32 edpp_page_used[8];

i32 NuStrICmp(const char *a, const char *b);

// from saga legoapi/render/fx/game_deb.cpp
// FUNCTION: LEGOBATMAN 0x0055fd60
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page) {
  if (name == NULL)
    return -1;
  if ((u8)page <= 7 && edpp_page_used[page] != 0) {
    for (i32 i = 1; i < EDPP_MAX_TYPES; ++i) {
      if (debtab[i] != NULL && debtab[i]->page == (u8)page &&
          NuStrICmp(debtab[i]->name, name) == 0)
        return i;
    }
  }
  for (i32 i = 1; i < EDPP_MAX_TYPES; ++i) {
    if (debtab[i] != NULL &&
        ((debtab[i]->page == 0 && edpp_page_used[0] != 0) ||
         (debtab[i]->page == 1 && edpp_page_used[1] != 0)) &&
        NuStrICmp(debtab[i]->name, name) == 0)
      return i;
  }
  return -1;
}

#include "../nu2api/numath/nuvec4.h"

#include "../gameapi/gameobject_unk.h"

#include "../nu2api/nu3d/nuspecial.h"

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

// TCS layout, from saga-pc gameapi/edtools/edanim_internal.h
typedef struct edanim_param_s { // size 0x2d4
  i32 instance_id;              // 0x000
  i32 effect_count;             // 0x004
  i32 sound_count;              // 0x008
  i32 control_mode;             // 0x00c
  i32 control_switch;           // 0x010
  f32 control_distance;         // 0x014
  f32 switch_delay;             // 0x018
  char effect_names[8][16];     // 0x01c
  i32 effect_ids[8];            // 0x09c
  i32 effect_intervals[8];      // 0x0bc
  i32 effect_flags[8];          // 0x0dc
  f32 effect_positions[8][3];   // 0x0fc
  i16 effect_angles[8];         // 0x15c
  i16 effect_angle_ranges[8];   // 0x16c
  f32 previous_time;            // 0x17c
  char sound_names[8][16];      // 0x180
  i32 sound_ids[8];             // 0x200
  i32 sound_flags[8];           // 0x220
  f32 sound_values[8];          // 0x240
  NUVEC sound_positions[8];     // 0x260
  i32 platform_id;              // 0x2c0
  f32 bounce_impulse;           // 0x2c4
  f32 bounce_spring;            // 0x2c8
  f32 bounce_damping;           // 0x2cc
  i8 page;                      // 0x2d0
  u8 unknown_2d1[3];            // 0x2d1
} EDANIM_PARAM;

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

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);

extern EDANIM_PARAM AnimParams[64];

extern NUGSCN *edanim_page_scene[8];

NUVEC *edmainQueryLocVec(void);

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00560c40
float edanimPlayerAnimDistance(i32 parameter_index) {
  if (edmainQueryLocVec() != NULL) {
    nuhspecial_s special;
    NuGScnGetSpecial(&special,
                     edanim_page_scene[AnimParams[parameter_index].page],
                     AnimParams[parameter_index].instance_id);
    return NuVecDist(NuSpecialGetPos(&special), edmainQueryLocVec(), NULL);
  }
  return 0.0f;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern i32 edanim_nearest_param_id;

extern i32 edanim_nearest;

extern NUGSCN *edbits_base_scene;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561170
void edanimSoundPlace(i32 sound_index, NUVEC *position) {
  nuhspecial_s special;
  NuGScnGetSpecial(&special, edbits_base_scene, edanim_nearest);
  NuVecSub(&AnimParams[edanim_nearest_param_id].sound_positions[sound_index],
           position, NuSpecialGetPos(&special));
}

extern i32 edanim_emitroty;

extern i32 edanim_emitrotz;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561270
void edanimParticlePlace(i32 particle_index, NUVEC *position) {
  nuhspecial_s special;
  NuGScnGetSpecial(&special, edbits_base_scene, edanim_nearest);
  NuVecSub((NUVEC *)AnimParams[edanim_nearest_param_id]
               .effect_positions[particle_index],
           position, NuSpecialGetPos(&special));
  AnimParams[edanim_nearest_param_id].effect_angles[particle_index] =
      edanim_emitrotz;
  AnimParams[edanim_nearest_param_id].effect_angle_ranges[particle_index] =
      edanim_emitroty;
}
