#pragma once

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "../numath/nuvec.h"

struct ANI3_JOINT;
struct InstSurfSlot;
struct ShaderConditionNode;
struct ShaderMacroDefinition;
struct VirtualStackAllocator;
struct nulight_s;
struct numtl_s;
typedef i32 NUANG;

typedef struct ANI3_BUFFER { // size 0x10
  i32 joint_count;           // 0x0
  i16 max_joints;            // 0x4
  u8 use_quaternions;        // 0x6
  u8 pad_07;                 // 0x7

  union { // size 0x4
    ANI3_JOINT *joints;
    f32 *animation_values;
  }; // 0x8

  u8 *joint_flags; // 0xc
} ANI3_BUFFER;

typedef struct ANI3_SCALEMIN { // size 0x8
  f32 scale;                   // 0x0
  f32 minimum;                 // 0x4
} ANI3_SCALEMIN;

typedef struct BURN_PARAMETERS { // size 0x54
  i32 enabled;                   // 0x00
  f32 start_angle;               // 0x04
  f32 min_intensity;             // 0x08
  f32 end_angle;                 // 0x0c
  f32 max_intensity;             // 0x10
  f32 intensity;                 // 0x14
  i32 intensity_mode;            // 0x18
  f32 dispersion;                // 0x1c
  f32 fragment_glow;             // 0x20
  f32 threshold;                 // 0x24
  i32 source_available;          // 0x28
  f32 source_direction_x;        // 0x2c
  f32 source_direction_y;        // 0x30
  f32 source_direction_z;        // 0x34
  f32 source_inner_radius;       // 0x38
  f32 source_inner_intensity;    // 0x3c
  f32 source_outer_radius;       // 0x40
  f32 source_outer_intensity;    // 0x44
  f32 source_falloff_power;      // 0x48
  f32 source_fade_start;         // 0x4c
  f32 source_fade_end;           // 0x50
} BURN_PARAMETERS;

struct CD3DCoreGrabView {
  u8 pad_0x0[0x1];
  int Unk0052bbf0(int width, int height, void **bitmap);
  void FUN_0052b470(i32 a, f32 x, f32 y, f32 z, f32 w, i32 b);
  void FUN_0052b200();
  void FUN_0052b2a0();
  void FUN_0052b2f0(char flag);
  void FUN_0052b3f0(char flag);
};

typedef struct FRAME_PAD {      // size 0xa4
  i32 device;                   // 0x00
  i32 slot;                     // 0x04
  i32 stage;                    // 0x08
  i32 id;                       // 0x0c
  i32 digital_left_x;           // 0x10
  i32 digital_left_y;           // 0x14
  i32 digital_right_x;          // 0x18
  i32 digital_right_y;          // 0x1c
  f32 left_x_normal;            // 0x20
  f32 left_y_normal;            // 0x24
  f32 left_x_unknown;           // 0x28
  f32 left_y_unknown;           // 0x2c
  f32 left_x_unknown2;          // 0x30
  f32 left_y_unknown2;          // 0x34
  f32 right_x_normal;           // 0x38
  f32 right_y_normal;           // 0x3c
  f32 right_x_unknown;          // 0x40
  f32 right_y_unknown;          // 0x44
  f32 right_x_unknown2;         // 0x48
  f32 right_y_unknown2;         // 0x4c
  u8 reserved_50[0x20];         // 0x50
  u32 digital_buttons;          // 0x70
  u32 digital_buttons_prev;     // 0x74
  u32 digital_buttons_pressed;  // 0x78
  u32 digital_buttons_released; // 0x7c

  union { // size 0x4
    u32 flags;

    struct {                           // size 0x4
      i32 has_analog_sticks : 1;       // 0x80:0
      i32 has_analog_buttons : 1;      // 0x80:1
      i32 is_valid : 1;                // 0x80:2
      i32 must_have_analog_sticks : 1; // 0x80:3
    };
  }; // 0x80

  u8 reserved_84[4];        // 0x84
  u8 deadzone;              // 0x88
  u8 deadzone_max;          // 0x89
  u8 button_threshold;      // 0x8a
  u8 reserved_8b[5];        // 0x8b
  u8 analog_right_x;        // 0x90
  u8 analog_right_y;        // 0x91
  u8 analog_left_x;         // 0x92
  u8 analog_left_y;         // 0x93
  u8 analog_left_pad_right; // 0x94
  u8 analog_left_pad_left;  // 0x95
  u8 analog_left_pad_up;    // 0x96
  u8 analog_left_pad_down;  // 0x97
  u8 analog_triangle;       // 0x98
  u8 analog_circle;         // 0x99
  u8 analog_cross;          // 0x9a
  u8 analog_square;         // 0x9b
  u8 analog_l1;             // 0x9c
  u8 analog_r1;             // 0x9d
  u8 analog_l2;             // 0x9e
  u8 analog_r2;             // 0x9f
  u8 extra_axis_x;          // 0xa0
  u8 extra_axis_y;          // 0xa1
  u8 reserved_a2[2];        // 0xa2
} FRAME_PAD;

struct InstSurfSlots {
  InstSurfSlot *first;
  InstSurfSlot *items[32];
  i32 count;
  void ReleaseAll();
  bool Add(InstSurfSlot *slot);
};

typedef struct NUANGVEC { // size 0xc
  NUANG x;                // 0x0
  NUANG y;                // 0x4
  NUANG z;                // 0x8
} NUANGVEC;

typedef struct NUANIM_LEGACY_KEY { // size 0x10
  f32 time;                        // 0x0
  f32 reciprocal_span;             // 0x4
  f32 tangent;                     // 0x8
  f32 value;                       // 0xc
} NUANIM_LEGACY_KEY;

typedef struct NUANIM_LEGACY_CURVE { // size 0x10
  u8 key_mask[4];                    // 0x0
  NUANIM_LEGACY_KEY *keys;           // 0x4
  i32 key_count;                     // 0x8
  u32 flags;                         // 0xc
} NUANIM_LEGACY_CURVE;

typedef struct NUANIM_LEGACY_SET { // size 0x10
  u32 flags;                       // 0x0
  f32 *constants;                  // 0x4
  NUANIM_LEGACY_CURVE **curves;    // 0x8
  i8 curve_count;                  // 0xc
  u8 unknown_0d[3];                // 0xd
} NUANIM_LEGACY_SET;

typedef struct NUANIM_TIME2 { // size 0x18
  f32 time;                   // 0x00
  f32 time_offset;            // 0x04
  i32 chunk;                  // 0x08
  u32 time_mask;              // 0x0c
  u32 time_byte;              // 0x10
  i32 chunk_frame;            // 0x14
} NUANIM_TIME2;

typedef struct NUHGOBJ_EVAL_JOINT { // size 0x60
  NUMTX bind_matrix;                // 0x00
  NUVEC pivot;                      // 0x40
  u8 unknown_4c_4f[4];              // 0x4c
  u8 parent_index;                  // 0x50
  u8 flags;                         // 0x51
  u8 unknown_52_5f[14];             // 0x52
} NUHGOBJ_EVAL_JOINT;

typedef struct NUHGOBJ_JOINT_OVERRIDE { // size 0x34
  NUVEC rotation;                       // 0x00
  NUVEC translation;                    // 0x0c
  NUVEC scale;                          // 0x18
  i16 rotation_max[3];                  // 0x24
  i16 rotation_min[3];                  // 0x2a
  u8 joint_index;                       // 0x30
  u8 flags;                             // 0x31
  u8 unknown_32[2];                     // 0x32
} NUHGOBJ_JOINT_OVERRIDE;

typedef struct NUHGOBJ_POI { // size 0x50
  NUMTX matrix;              // 0x00
  u8 unknown_40[4];          // 0x40
  u8 joint_index;            // 0x44
  u8 unknown_45[11];         // 0x45
} NUHGOBJ_POI;

typedef struct NUHGOBJ_TEXTURE_ANIM { // size 0x20
  char *name;                         // 0x00
  u32 unknown_04;                     // 0x04
  i16 *frames;                        // 0x08
  i16 frame_count;                    // 0x0c
  i16 unknown_0e;                     // 0x0e
  struct numtl_s *material;           // 0x10
  u8 unknown_14[12];                  // 0x14
} NUHGOBJ_TEXTURE_ANIM;

struct NuDataPortEntry {
  u32 u00;
  u32 u04;
  i32 refs; // 0x08
};

class NuDataPortManager {
public:
  i32 registerPort(char const *name, void *data);

  NuDataPortEntry ports[1];
};

struct NuDynamicLight {
  unsigned int data[0x12f0 / 4];
  static void destroy(NuDynamicLight *light);
};

struct NuInstSurfGeom {
  u8 pad_0x0[0x1];
  static i32 Destroy();
  static i32 DestroyPS();
};

class NuShadowLightManagerUnk {
public:
  u8 pad_0x0[0x1];
  void AddUnk0070a420(void *light);
  void AddUnk0070a420(nulight_s *light);
  void ResetUnk0070a470();
};

typedef struct PC_TEXTURE_ANIM_LIST {    // size 0xc
  void *first;                           // 0x0
  struct PC_TEXTURE_ANIM_LIST *next;     // 0x4
  struct PC_TEXTURE_ANIM_LIST *previous; // 0x8
} PC_TEXTURE_ANIM_LIST;

struct ShaderCompilerDictionary {
  u8 pad_0x0[0x1];
  void AppendConditionText(ShaderConditionNode *node, char *buffer);
  bool EvaluateCondition(ShaderConditionNode *node, i32 *result);
  ShaderMacroDefinition *FindDefinition(const char *name);
  bool IsNumericToken(const char *s);
};

struct ShaderLexicalSlice { // size 0x8
  const char *begin;        // 0x0
  i32 length;               // 0x4

  ShaderLexicalSlice(const char *text, i32 size) : begin(text), length(size) {}

  bool Equals(const char *text);
  bool StartsWith(const char *text);
  char *HeapCopy();
  char *ArenaCopy(VirtualStackAllocator *arena);
  i32 AsInteger(i32 skipped_prefix);
  const char *GetBegin();
  const char *At(i32 offset);
  bool NotEquals(const char *text);
};

struct Unk_00699f20 {
  u8 pad_0x0[0x10];
  void FUN_00699f20(const char *s);
  void AppendBytes(const char *, i32);
};

typedef struct vucharidx_s { // size 0x4
  u16 unicode;               // 0x0
  u16 index;                 // 0x2
} VUCHARIDX;

typedef struct vufntchar_s { // size 0xc
  f32 x;                     // 0x0
  f32 y;                     // 0x4
  f32 width;                 // 0x8
} VUFNTCHAR;

struct OcclusionManager;
struct PC_EFFECT_SURFACE;
struct numtx_s;
typedef float f32;
typedef struct numtx_s NUMTX;
typedef unsigned int u32;
typedef unsigned short u16;

extern NUMTX g_unk009a6ed0;
extern NUMTX g_unk009a6fd0;
extern OcclusionManager g_OcclusionManager;
extern PC_EFFECT_SURFACE *PcSurfaceRegistry[256];
extern PC_TEXTURE_ANIM_LIST *ntal_first;
extern const char g_str00851479[];
extern const char g_str00859b14[];
extern const char g_str0086fb14[];
extern const char g_str0086fb18[];
extern f32 g_unk008675bc;
extern f32 zx;
extern f32 zy;
extern i32 g_rndr_state_global_id;
extern i32 g_unk009a7214;
extern i32 g_unk009d1014;
extern i32 g_unk009d101c;
extern i32 g_unk029edb20[16];
extern i32 g_unk029f1ab0;
extern i32 g_unk029f2b34;
extern i32 g_unk029f2b68;
extern i32 g_unk029f3f40;
extern i32 numtl_renderplane;
extern u16 DAT_00b102e2;
extern u32 NuQFntMode;
extern u32 g_unk009d091c;
extern u8 g_unk0299656c[32];
