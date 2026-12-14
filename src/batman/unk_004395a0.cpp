// batman/unk_004395a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../nu2api/numath/numtx.h"

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockrot_s { // size 0x4
  u16 x;                   // 0x0
  u16 y;                   // 0x2
} SOCKROT;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockposition_s { // size 0x38
  u8 unknown_00;                // 0x00
  i8 sock_index;                // 0x01
  i16 segment;                  // 0x02
  f32 ratio;                    // 0x04
  NUVEC midpoint;               // 0x08
  NUVEC camera_position;        // 0x14
  SOCKROT camera_rotation;      // 0x20

  union { // size 0x4
    SOCKROT midpoint_rotation;

    struct {              // size 0x4
      u16 midpoint_pitch; // 0x24
      u16 heading;        // 0x26
    };
  }; // 0x24

  i16 next_segment;        // 0x28
  i8 candidate_count;      // 0x2a
  u8 flags;                // 0x2b
  f32 distance;            // 0x2c
  f32 normalized_distance; // 0x30
  u32 candidate_mask;      // 0x34
} SOCKPOSITION;

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct gamecamera_s { // size 0x230

  union { // size 0x38
    SOCKPOSITION sock_position;

    struct {         // size 0x2
      u8 unknown_00; // 0x000
      u8 sock;       // 0x001
    };
  }; // 0x000

  NUMTX mtx;                        // 0x038
  NUMTX target_mtx;                 // 0x078
  NUMTX render_mtx;                 // 0x0b8
  NUVEC shaken_right;               // 0x0f8
  NUVEC shaken_up;                  // 0x104
  NUVEC dir;                        // 0x110
  NUVEC position;                   // 0x11c
  NUVEC target;                     // 0x128
  NUVEC blend_start_position;       // 0x134
  NUVEC desired_position;           // 0x140
  NUVEC blend_end_position;         // 0x14c
  NUVEC blend_destination_position; // 0x158
  NUVEC blend_start_target;         // 0x164
  u8 unknown_170[0xc];              // 0x170
  NUVEC blend_end_target;           // 0x17c
  NUVEC blend_destination_target;   // 0x188
  NUVEC shake_offset;               // 0x194
  NUVEC shake_direction;            // 0x1a0
  NUVEC shake_target;               // 0x1ac
  i32 seek_override;                // 0x1b8
  f32 blend_time;                   // 0x1bc
  f32 blend_duration;               // 0x1c0
  f32 blend_curve;                  // 0x1c4
  f32 judder_time;                  // 0x1c8
  f32 judder_duration;              // 0x1cc
  f32 shake_amplitude;              // 0x1d0
  f32 shake_intensity;              // 0x1d4
  f32 shake_decay;                  // 0x1d8
  f32 shake_freq;                   // 0x1dc
  f32 position_seek;                // 0x1e0
  f32 angle_seek;                   // 0x1e4
  f32 pullback_target;              // 0x1e8
  f32 pullback;                     // 0x1ec
  f32 lateral_target;               // 0x1f0
  f32 lateral;                      // 0x1f4
  i32 pitch;                        // 0x1f8

  union { // size 0x4
    i32 yaw;
    i32 input_yaw;
  }; // 0x1fc

  i32 roll;                  // 0x200
  f32 look_pitch_target;     // 0x204
  f32 look_yaw_target;       // 0x208
  f32 look_pitch;            // 0x20c
  f32 look_yaw;              // 0x210
  f32 adjusted_pitch_offset; // 0x214
  f32 adjusted_yaw_offset;   // 0x218
  u16 blend_start_pitch;     // 0x21c
  u16 desired_pitch;         // 0x21e
  u16 blend_start_yaw;       // 0x220
  u16 desired_yaw;           // 0x222
  u16 blend_start_roll;      // 0x224
  u16 desired_roll;          // 0x226
  u8 judder_reverse;         // 0x228
  u8 judder_axis;            // 0x229
  u8 reset_blend;            // 0x22a
  u8 blend_mode;             // 0x22b
  i8 mode;                   // 0x22c
  i8 previous_mode;          // 0x22d
  u8 previous_camera_mode;   // 0x22e
} GAMECAMERA;

void NuLightSpeedBlurOldCameraPos(struct numtx_s *camera);

extern GAMECAMERA *GameCam;

#include <stddef.h>

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {         // size 0xc
  f32 superstory_time_limit;   // 0x0
  i32 superstory_score_target; // 0x4

  union { // size 0x4
    u32 flags;

    struct {                  // size 0x4
      u8 superstory_complete; // 0x8
      u8 reserved_0x9[3];     // 0x9
    };
  }; // 0x8
};

void ReCalculateCompletionPoints(void);

extern i32 EPISODECOUNT;

extern struct EPISODESAVE_s *EpisodeSave;

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x00436db0
void Episodes_CompleteAllSuperStories(void) {
  i32 i;

  if (EpisodeSave != NULL) {
    for (i = 0; i < EPISODECOUNT; i++) {
      EpisodeSave[i].superstory_complete = 1;
      if (EpisodeSave[i].superstory_score_target == 0) {
        EpisodeSave[i].superstory_score_target = 1234560;
      }
      if (EpisodeSave[i].superstory_time_limit <= 0.0f) {
        EpisodeSave[i].superstory_time_limit = 3598.76f;
      }
    }
    ReCalculateCompletionPoints();
  }
}

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x00437420
void SpeedBlur_Update(void) {
  static NUMTX cameraMtxs[2];
  static i32 lastCameraMtx = -1;
  if (lastCameraMtx < 0) {
    cameraMtxs[0] = cameraMtxs[1] = GameCam->render_mtx;
    lastCameraMtx = 0;
  }
  NuLightSpeedBlurOldCameraPos(&cameraMtxs[lastCameraMtx]);
  lastCameraMtx = 1 - lastCameraMtx;
  cameraMtxs[lastCameraMtx] = GameCam->render_mtx;
}

// FUNCTION: LEGOBATMAN 0x004395a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00439660
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00439680
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004395a0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// from saga-pc legogame/game_deb.cpp (defined in gameapi/utilities_unk.cpp:
// temp_xrot 0xaa0560, temp_yrot 0xab0568)
extern u16 temp_xrot;
extern u16 temp_yrot;
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x00439f80
void BuildRippleMtx(numtx_s *matrix, nuvec_s *normal, nuvec_s *position, u16,
                    u16) {
  FindAnglesXY(normal, NULL, NULL);
  NuMtxSetRotationX(matrix, temp_xrot);
  NuMtxRotateY(matrix, temp_yrot);
  NuMtxTranslate(matrix, position);
}
