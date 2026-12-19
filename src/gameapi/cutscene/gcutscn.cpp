#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec4.h"
#include "cutscene_types.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006c8ed0
static void NuMtxCopyInline(f32 *dst, f32 *src);

// FUNCTION: LEGOBATMAN 0x006c8f90
static void NuPrim2DAddCLR(u32 c);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006c8d60
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006c8d80
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x006c8dc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006c8e60
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006c8eb0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// gameapi/cutscene/gcutscn.cpp: certain range 0x006c9ca0..0x006ceef0.

struct GCutscene;

typedef void (*GCutsceneCallback)(void *);
typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t,
                                      void *user);

// Case-insensitive string compare (lives in the nupad_gen.cpp range).
extern int StrCaseCmp_006dc3a0(const char *a, const char *b);

// GLOBAL: LEGOBATMAN 0x00ad7590
GCutsceneItemCallback g_cutsceneCallback_ad7590;
// GLOBAL: LEGOBATMAN 0x00ad7598
GCutsceneCallback g_cutsceneCallback_ad7598;
// GLOBAL: LEGOBATMAN 0x00ad759c
GCutsceneCallback g_cutsceneCallback_ad759c;
// GLOBAL: LEGOBATMAN 0x00ad75a0
GCutsceneCallback g_cutsceneCallback_ad75a0;
// GLOBAL: LEGOBATMAN 0x00ad75a4
GCutsceneCallback g_cutsceneCallback_ad75a4;
// GLOBAL: LEGOBATMAN 0x00ad75a8
GCutsceneCallback g_cutsceneCallback_ad75a8;
// GLOBAL: LEGOBATMAN 0x00ad75b4
GCutsceneCallback g_cutsceneCallback_ad75b4;

// GLOBAL: LEGOBATMAN 0x029f400c
unsigned char g_unk_029f400c;
// GLOBAL: LEGOBATMAN 0x029f400d
unsigned char g_unk_029f400d;

// Sequence header: items pointer, then a 16-bit count.
struct GCutsceneSeq {
  void *items;
  unsigned short count;
};

struct GCutsceneData {
  unsigned char pad[0x18];
  GCutsceneSeq *seq18;
};

struct GCutscene {
  unsigned char pad[0x18];
  int field_18;
  unsigned char pad2[0x58 - 0x1c];
  GCutsceneData *data;
};

// Named table entries, stride 0x34: name pointer first, a byte at +0xa.
struct Unk006ce710Item {
  const char *name;
  unsigned char pad[6];
  unsigned char value_a;
  unsigned char pad2[0x34 - 0xb];
};

struct Unk006ce710Table {
  unsigned char pad[8];
  int count;
  Unk006ce710Item *items;
};

// Per-item 4-byte state, flags in bytes 2 and 3.
struct Unk006ce710Entry {
  unsigned char pad[2];
  unsigned char flags2;
  unsigned char flags3;
};

struct Unk006ce710 {
  unsigned char pad[8];
  Unk006ce710Table *table;
  Unk006ce710Entry *entries;
};

// Element of the +0x64 array in Unk006ca3c0, stride 0x20.
struct Unk006ca3c0Entry {
  unsigned char pad[0x10];
  int id;
  unsigned char pad2[0x20 - 0x14];
};

struct Unk006ca3c0 {
  unsigned char pad[0x60];
  int entryCount;
  Unk006ca3c0Entry *entries;
};

struct Unk006ca380Item {
  unsigned char pad[0x9a];
  unsigned char type;
};

struct Unk006ca380 {
  unsigned char pad[0xc];
  Unk006ca380Item **items;
  int itemCount;
};

#include "../../nu2api/numath/numtx.h"

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

#include "../../nu2api/nu3d/nu3d_types.h"
#include "../../nu2api/nu3d/nuspecial.h"

typedef union DWA_CURVE_CELL { // size 0x4
  f32 constant;
  void *encoded;
} DWA_CURVE_CELL;
typedef union DWA_FRAME_HEADER {
  f32 duration;
  i32 magic;
} DWA_FRAME_HEADER;
typedef union DWA_NODE_COUNT {
  i16 legacy;
  u16 modern;
} DWA_NODE_COUNT;
typedef struct NUANIMDATA2 { // size 0x14
  DWA_FRAME_HEADER header;   // 0x00
  DWA_NODE_COUNT node_count; // 0x04
  i16 curve_count;           // 0x06
  i16 chunk_count;           // 0x08
  u16 modern_frame_count;    // 0x0a
  DWA_CURVE_CELL *curves;    // 0x0c
  i8 *curve_types;           // 0x10
} NUANIMDATA2;
typedef struct NUANIMDATA2_SKELETAL { // size 0x18
  NUANIMDATA2 prefix;                 // 0x00
  i8 *node_flags;                     // 0x14
} NUANIMDATA2_SKELETAL;
typedef struct ANI3_HEADER { // size 0x3c
  i32 magic;                 // 0x00
  u16 node_count;            // 0x04
  u16 key_count;             // 0x06
  u16 key_stride;            // 0x08
  u16 frame_count;           // 0x0a
  u16 curve_count;           // 0x0c
  u16 first_frame;           // 0x0e
  u8 end_frame;              // 0x10
  u8 constant_index;         // 0x11
  u8 fixed_up;               // 0x12
  u8 format_flags;           // 0x13
  u16 next_block;            // 0x14
  u16 declared_end_frame;    // 0x16
  u8 pad_18[4];              // 0x18
  f32 minimum;               // 0x1c
  f32 scale;                 // 0x20
  ANI3_SCALEMIN *scale_min;  // 0x24
  i16 *constants;            // 0x28
  u16 *curve_types;          // 0x2c
  u8 *keys;                  // 0x30
  u8 *node_flags;            // 0x34
  void *extra_data;          // 0x38
} ANI3_HEADER;
f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);
void NuAnimData2CalcTime(NUANIMDATA2 *, f32, NUANIM_TIME2 *);

struct nugscn_s;
typedef struct nugscn_s NUGSCN;
struct NUHGOBJ_EVAL;
typedef struct NUHGOBJ_EVAL NUHGOBJ_EVAL;
typedef struct state_anim_s { // size 0xc
  u16 count;
  u16 unknown_0002;
  f32 *times;
  u8 *values;
} STATE_ANIM;
typedef struct cut_load_bounds_s { // size 0x18
  NUVEC min;
  NUVEC max;
} CUT_LOAD_BOUNDS;

struct nugscn_s;
struct cut_load_character_animation_s;
struct cut_load_locator_instance_system_s;

struct ANI3_HEADER;
struct CUT_LOOKAT_STATE;
struct NUHGOBJ_EVAL;
struct cut_load_locator_instance_s;
struct instnugcutscene_s;
struct numtl_s;
struct nuhspecial_s;

typedef struct CUT_LOCATOR_ANIMATION { // size 0x54
  NUMTX base_matrix;                   // 0x00
  NUVEC pivot;                         // 0x40
  f32 locator_scale;                   // 0x4c
  struct ANI3_HEADER *animation;       // 0x50
} CUT_LOCATOR_ANIMATION;

typedef struct CUT_CHARACTER_ANIMATION { // size 0x64
  NUMTX base_matrix;                     // 0x00
  u8 unknown_40[4];                      // 0x40
  struct ANI3_HEADER *animation;         // 0x44
  struct NUANIMDATA2 *face_animation;    // 0x48
  struct NUANIMDATA2 *extra_animation;   // 0x4c
  u8 unknown_50[0x4];                    // 0x50
  void *locator;                         // 0x54
  f32 animation_rate;                    // 0x58
  u8 flags;                              // 0x5c
  u8 animation_index;                    // 0x5d
  u8 has_locator;                        // 0x5e
  u8 unknown_5f;                         // 0x5f
  u8 locator_index;                      // 0x60
  u8 blend_time;                         // 0x61
  u8 unknown_62;                         // 0x62
  i8 start_frame;                        // 0x63
} CUT_CHARACTER_ANIMATION;

typedef struct cut_scene_load_s CUT_SCENE_LOAD;
typedef struct cut_load_character_s CUT_LOAD_CHARACTER;
typedef struct cut_load_character_instance_s CUT_LOAD_CHARACTER_INSTANCE;
typedef struct cut_locator_function_entry_s CUT_LOCATOR_FUNCTION_ENTRY;
#ifdef __cplusplus
#endif

typedef struct CUT_RIGID_ANIMATION { // size 0x50
  NUMTX base_matrix;                 // 0x00
  char *name;                        // 0x40
  struct nugscn_s *scene;            // 0x44
  void *special_object;              // 0x48
  struct ANI3_HEADER *animation;     // 0x4c
} CUT_RIGID_ANIMATION;

#ifdef __cplusplus
#endif

/* cut_load_character_s.flags */
#define CUT_CHARACTER_MODEL_ONLY                                               \
  0x2 /* drawn from a loaded character model (CutSceneFindModel's model_only), \
         not a player */
#define CUT_CHARACTER_SHADOW 0x10 /* casts the blob shadow */
#define CUT_CHARACTER_REFLECTION                                               \
  0x20 /* drawn reflected within CutReflectRange */

#ifdef __cplusplus
#endif

/* cut_load_locator_s.flags */
#define CUTLOC_PIVOT 0x4 /* the matrix is moved by the locator's pivot */
#define CUTLOC_VISIBLE                                                         \
  0x8 /* shown when its animation has no visibility curve */
#define CUTLOC_FINITE_SHOT                                                     \
  0x10 /* its debris effect fires once (AddScaledFiniteShotDebrisEffect) */
#define CUTLOC_PERSISTENT                                                      \
  0x20 /* its debris effect is one instance that follows the locator           \
          (AddDebrisEffect) */

typedef struct cut_load_locator_s {       // size 0x64
  NUMTX matrix;                           // 0x00
  NUVEC pivot;                            // 0x40
  f32 scale;                              // 0x4c
  struct NUANIMDATA2_SKELETAL *animation; // 0x50
  u32 unknown_54;                         // 0x54
  u8 flags;                               // 0x58
  u8 type_index;                          // 0x59
  u8 joint_index;                         // 0x5a
  u8 tracks_self;                         // 0x5b
  u8 unknown_5c[8];                       // 0x5c
} CUT_LOAD_LOCATOR;

/* cut_load_locator_type_s.flags: what drives the locators of the type, from
 * CutSceneLocatorFixUp and the locator update, which take the first bit set in
 * this order: DEBRIS, FUNCTION, VFX, SFX, LOOK_AT. */
#define CUTLOCATOR_DEBRIS                                                      \
  0x1 /* a debris effect by name (LookupDebrisEffectPage) */
#define CUTLOCATOR_FUNCTION                                                    \
  0x2 /* a locator function by name (CutFindLocatorFunction) */
#define CUTLOCATOR_SFX                                                         \
  0x4 /* a sound (NuCutSceneRequestSFX, NuCutSceneSFXUpdate) */
#define CUTLOCATOR_LOOK_AT 0x8 /* CutSceneLocatorLookAtUpdate */
#define CUTLOCATOR_VFX 0x10    /* a visual effect (LookupLocatorVfxFn) */

typedef struct cut_load_locator_type_s { // size 0xc
  char *name;                            // 0x0
  u8 flags;                              // 0x4
  u8 unknown_05;                         // 0x5
  u16 function_index;                    // 0x6
  u32 unknown_08;                        // 0x8
} CUT_LOAD_LOCATOR_TYPE;

typedef struct cut_load_locator_system_s { // size 0xc
  CUT_LOAD_LOCATOR *locators;              // 0x0
  CUT_LOAD_LOCATOR_TYPE *types;            // 0x4
  u8 count;                                // 0x8
  u8 type_count;                           // 0x9
  u8 unknown_0a[2];                        // 0xa
} CUT_LOAD_LOCATOR_SYSTEM;

typedef struct cut_load_rigid_s {         // size 0x5c
  NUMTX matrix;                           // 0x00
  char *name;                             // 0x40
  struct nugscn_s *scene;                 // 0x44
  void *special;                          // 0x48
  struct NUANIMDATA2_SKELETAL *animation; // 0x4c
  STATE_ANIM *state_animation;            // 0x50

  union { // size 0x4
    i32 index;
    CUT_LOAD_LOCATOR *pointer;
  } locator; // 0x54

  u8 flags;         // 0x58
  u8 uses_locator;  // 0x59
  u8 locator_index; // 0x5a
  u8 unknown_5b;    // 0x5b
} CUT_LOAD_RIGID;

/* CUT_LOAD_RIGID.flags */
#define CUTRIGID_VISIBLE                                                       \
  0x1 /* the state animation's visibility when it is instanced and found */
#define CUTRIGID_INSTANCED 0x2 /* NuGCutRigidForceInstanced */
#define CUTRIGID_FOUND 0x4     /* the fix-up found its special in the scene */

typedef struct cut_load_rigid_system_s {
  CUT_LOAD_RIGID *rigids;
  u16 count;
  u16 unused;
} CUT_LOAD_RIGID_SYSTEM;

struct cut_load_character_s {             // size 0x64
  NUMTX matrix;                           // 0x00
  char *name;                             // 0x40
  struct NUANIMDATA2_SKELETAL *animation; // 0x44
  struct ANI3_HEADER *face_animation;     // 0x48
  struct NUANIMDATA2 *extra_animation;    // 0x4c
  void *model;                            // 0x50

  union { // size 0x4
    i32 index;
    CUT_LOAD_LOCATOR *pointer;
  } locator; // 0x54

  f32 animation_rate; // 0x58
  u8 flags;           // 0x5c
  u8 animation_index; // 0x5d
  u8 locator_count;   // 0x5e
  u8 unknown_5f;      // 0x5f
  u8 locator_index;   // 0x60
  u8 blend_time;      // 0x61
  u8 unknown_62;      // 0x62
  i8 start_frame;     // 0x63
};

/* A character's per-instance animation state; the draw blends from animation_a
 * to animation_b. */
struct cut_load_character_instance_s { // size 0x18
  void *model;                         // 0x00
  f32 blend_progress;                  // 0x04
  u8 unknown_08[4];                    // 0x08
  f32 frame_a;                         // 0x0c
  f32 frame_b;                         // 0x10
  u8 flags;                            // 0x14
  u8 current_animation;                // 0x15
  u8 animation_a;                      // 0x16
  u8 animation_b;                      // 0x17
};

typedef struct cut_load_character_system_s {
  CUT_LOAD_CHARACTER *characters;
  u16 count;
} CUT_LOAD_CHARACTER_SYSTEM;

typedef struct cut_load_camera_s { // size 0x50
  NUMTX matrix;                    // 0x00
  u8 flags;                        // 0x40
  u8 unknown_41;                   // 0x41
  u8 animation_node;               // 0x42
  u8 focus_flags;                  // 0x43
  u8 unknown_44[12];               // 0x44
} CUT_LOAD_CAMERA;

typedef struct cut_load_camera_system_s { // size 0x24
  i32 count;                              // 0x00
  CUT_LOAD_CAMERA *cameras;               // 0x04
  void *animation;                        // 0x08
  STATE_ANIM *state_animation;            // 0x0c
  i8 starting_camera;                     // 0x10
  i8 target_camera_map[11];               // 0x11
  void *focus_animation;                  // 0x1c
  STATE_ANIM *focus_state_animation;      // 0x20
} CUT_LOAD_CAMERA_SYSTEM;

typedef struct cut_load_trigger_event_s { // size 0xc
  i16 index;                              // 0x0
  u16 unknown_02;                         // 0x2
  char *name;                             // 0x4
  STATE_ANIM *state_animation;            // 0x8
} CUT_LOAD_TRIGGER_EVENT;

typedef struct cut_load_trigger_system_s {
  i32 count;
  CUT_LOAD_TRIGGER_EVENT *events;
} CUT_LOAD_TRIGGER_SYSTEM;

/* cut_scene_load_s.flags, from the cut scene loader and the stream code; 0x2
 * (kept over a reload) is not named yet. */
#define CUTSCENE_STREAMED                                                      \
  0x1 /* the animation streams through two stream buffers */
#define CUTSCENE_HAS_SFX 0x4 /* a locator type requested a sound */
#define CUTSCENE_STREAM_PENDING                                                \
  0x8 /* a stream part not yet swapped in: its pointers are fixed up then */

struct cut_scene_load_s {                                      // size 0x5c
  i32 version;                                                 // 0x00
  i32 string_delta;                                            // 0x04
  f32 duration;                                                // 0x08
  char *strings;                                               // 0x0c
  CUT_LOAD_CAMERA_SYSTEM *camera_system;                       // 0x10
  CUT_LOAD_RIGID_SYSTEM *rigid_system;                         // 0x14
  CUT_LOAD_CHARACTER_SYSTEM *character_system;                 // 0x18
  CUT_LOAD_LOCATOR_SYSTEM *locator_system;                     // 0x1c
  CUT_LOAD_BOUNDS *bounds;                                     // 0x20
  CUT_LOAD_TRIGGER_SYSTEM *trigger_system;                     // 0x24
  i32 relocation_delta;                                        // 0x28
  char *filename;                                              // 0x2c
  void *stream_buffer_0;                                       // 0x30
  void *stream_buffer_1;                                       // 0x34
  u32 flags;                                                   // 0x38
  i32 stream_buffer_size;                                      // 0x3c
  u8 last_stream;                                              // 0x40
  u8 unknown_41;                                               // 0x41
  u16 total_stream_frames;                                     // 0x42
  struct nugscn_s *scene;                                      // 0x44
  void *extra_scene;                                           // 0x48
  u32 stream_buffer_offset;                                    // 0x4c
  struct cut_load_character_animation_s *character_animations; // 0x50
  u16 *focus_indices;                                          // 0x54
  i32 loaded_size;                                             // 0x58
};

typedef struct cut_load_camera_target_s { // size 0x10
  NUVEC *target;                          // 0x0
  f32 start_frame;                        // 0x4
  f32 duration;                           // 0x8
  i8 target_index;                        // 0xc
  u8 unknown_0d[3];                       // 0xd
} CUT_LOAD_CAMERA_TARGET;

typedef struct cut_load_camera_state_s { // size 0x4
  u8 flags;                              // 0x0
  u8 event_index;                        // 0x1
  u8 unknown_02[2];                      // 0x2
} CUT_LOAD_CAMERA_STATE;

typedef struct cut_load_camera_instance_s { // size 0x10
  CUT_LOAD_CAMERA_TARGET *targets;          // 0x0
  CUT_LOAD_CAMERA_STATE *states;            // 0x4
  u8 state_index;                           // 0x8
  i8 camera_index;                          // 0x9
  u8 next_target_index;                     // 0xa
  u8 target_capacity;                       // 0xb
  u8 target_count;                          // 0xc
  u8 focus_state_index;                     // 0xd
  i8 focus_index;                           // 0xe
  u8 unknown_0f;                            // 0xf
} CUT_LOAD_CAMERA_INSTANCE;

typedef struct cut_load_rigid_instance_s { // size 0x10
  nuhspecial_s special;                    // 0x0
  u8 state_index;                          // 0xc
  u8 visible;                              // 0xd
  u8 unknown_0e[2];                        // 0xe
} CUT_LOAD_RIGID_INSTANCE;

typedef struct cut_load_rigid_instance_system_s {
  CUT_LOAD_RIGID_INSTANCE *rigids;
} CUT_LOAD_RIGID_INSTANCE_SYSTEM;

typedef struct cut_load_character_instance_system_s {
  CUT_LOAD_CHARACTER_INSTANCE *characters;
} CUT_LOAD_CHARACTER_INSTANCE_SYSTEM;

typedef struct cut_load_focus_target_s { // size 0x18
  u32 unknown_00[5];                     // 0x00
  CUT_LOAD_LOCATOR *self;                // 0x14
} CUT_LOAD_FOCUS_TARGET;

typedef struct cut_load_sound_state_s {
  u32 unknown_00[4];
} CUT_LOAD_SOUND_STATE;

typedef struct cut_load_locator_instance_s { // size 0x8
  f32 frame;                                 // 0x0

  union { // size 0x4
    i32 index;
    CUT_LOAD_FOCUS_TARGET *focus;
    CUT_LOAD_SOUND_STATE *sound;
  } effect; // 0x4
} CUT_LOAD_LOCATOR_INSTANCE;

typedef struct cut_load_locator_instance_system_s {
  CUT_LOAD_LOCATOR_INSTANCE *locators;
} CUT_LOAD_LOCATOR_INSTANCE_SYSTEM;

typedef struct cut_load_trigger_entry_s { // size 0x34
  char *name;                             // 0x00
  u8 unknown_04[0x30];                    // 0x04
} CUT_LOAD_TRIGGER_ENTRY;

typedef struct cut_load_trigger_flag_s { // size 0x4
  u16 unknown_00;                        // 0x0
  u8 flags;                              // 0x2
  u8 unknown_03;                         // 0x3
} CUT_LOAD_TRIGGER_FLAG;

typedef struct cut_load_trigger_owner_s { // size 0x10
  u8 unknown_00[8];                       // 0x0
  i32 count;                              // 0x8

  union { // size 0x4
    CUT_LOAD_TRIGGER_ENTRY *entries;
    CUT_LOAD_TRIGGER_FLAG *trigger_states;
  }; // 0xc
} CUT_LOAD_TRIGGER_OWNER;

typedef struct cut_load_trigger_state_s { // size 0x4
  u8 state_index;                         // 0x0
  u8 unknown_01[3];                       // 0x1
} CUT_LOAD_TRIGGER_STATE;

typedef struct cut_load_trigger_instance_s {
  CUT_LOAD_TRIGGER_OWNER *owner;
  CUT_LOAD_TRIGGER_STATE *states;
} CUT_LOAD_TRIGGER_INSTANCE;

/* A locator function by name (CutFindLocatorFunction): reset when its scene
 * restarts, update every frame. */
struct cut_locator_function_entry_s { // size 0x14
  char *name;                         // 0x00
  u32 unknown_04;                     // 0x04
  void (*reset)(struct instnugcutscene_s *, CUT_LOAD_LOCATOR_SYSTEM *,
                CUT_LOAD_LOCATOR_INSTANCE *,
                CUT_LOAD_LOCATOR *); // 0x08
  u32 unknown_0c;                    // 0x0c
  void (*update)(struct instnugcutscene_s *, CUT_LOAD_LOCATOR_SYSTEM *,
                 CUT_LOAD_LOCATOR_INSTANCE *, CUT_LOAD_LOCATOR *, f32, NUMTX *,
                 i32); // 0x10
};

/* cut_script_node_s.type: the cut scene script command each node holds
 * (CutScriptParseBlock keywords). */
#define CUTSCRIPT_START 0            /* STARTCUTSCENEINST */
#define CUTSCRIPT_PLAY 1             /* PLAYCUTSCENEINST forward|backward */
#define CUTSCRIPT_CHAIN 2            /* CHAINCUTSCENEINST */
#define CUTSCRIPT_REPEAT 3           /* REPEATCUTSCENEINST */
#define CUTSCRIPT_RESET 4            /* RESETCUTSCENEINST */
#define CUTSCRIPT_SET_TRIGGER_FLAG 5 /* SETTRIGGERFLAG */
#define CUTSCRIPT_RESET_TRIGGER 6    /* RESETTRIGGER */
#define CUTSCRIPT_SET_VISIBILITY 7   /* SETVISIBILITY */
#define CUTSCRIPT_IF_PARAM 8         /* IFPARAM ... ELSE ... ENDIF */
#define CUTSCRIPT_SET_PARAM 9        /* SETPARAM */
#define CUTSCRIPT_IF_TRIGGER_PULLED                                            \
  10 /* IFTRIGGERPULLED, IFTRIGGERNOTPULLED (branches swapped) */
#define CUTSCRIPT_ENABLE_TRIGGER 11 /* ENABLETRIGGER */
#define CUTSCRIPT_PAUSE 12          /* PAUSECUTSCENEINST */
#define CUTSCRIPT_UNPAUSE 13        /* UNPAUSECUTSCENEINST */
#define CUTSCRIPT_APP_COMMAND 14    /* APPCOMMAND */

typedef struct CUT_LOOKAT_LOCATOR_INFO { // size 0x60
  u8 unknown_00[0x5b];                   // 0x00
  u8 character_id;                       // 0x5b
  u8 joint;                              // 0x5c
  u8 material;                           // 0x5d
  u8 secondary_material;                 // 0x5e
  u8 tertiary_material;                  // 0x5f
} CUT_LOOKAT_LOCATOR_INFO;

typedef struct CUT_LOOKAT_STATE {   // size 0x18
  NUHGOBJ_EVAL *hierarchy;          // 0x00
  f32 blend;                        // 0x04
  u16 character;                    // 0x08
  u16 material;                     // 0x0a
  u16 texture;                      // 0x0c
  u16 secondary_material;           // 0x0e
  u16 tertiary_material;            // 0x10
  u16 joint;                        // 0x12
  CUT_LOOKAT_LOCATOR_INFO *locator; // 0x14
} CUT_LOOKAT_STATE;

typedef struct cut_sound_voice_lifecycle_s { // size 0x88
  u8 unknown_00[0x80];                       // 0x00
  f32 first;                                 // 0x80
  f32 second;                                // 0x84
} CUT_SOUND_VOICE_LIFECYCLE;

typedef struct cut_sound_owner_lifecycle_s { // size 0x10
  u8 unknown_00[0xc];                        // 0x0
  CUT_SOUND_VOICE_LIFECYCLE **voices;        // 0xc
} CUT_SOUND_OWNER_LIFECYCLE;

typedef struct cut_sound_handle_lifecycle_s { // size 0x14
  CUT_SOUND_OWNER_LIFECYCLE *owner;           // 0x00
  u8 unknown_04[4];                           // 0x04
  i16 active;                                 // 0x08
  u16 third_voice;                            // 0x0a
  u8 unknown_0c[2];                           // 0x0c
  u16 first_voice;                            // 0x0e
  u16 second_voice;                           // 0x10
} CUT_SOUND_HANDLE_LIFECYCLE;

typedef struct cut_script_node_s CUT_SCRIPT_NODE;
typedef struct cut_script_s CUT_SCRIPT;

typedef struct cut_trigger_shape_s { // size 0x8
  i32 type;                          // 0x0
  void *data;                        // 0x4
} CUT_TRIGGER_SHAPE;

typedef struct cut_trigger_sphere_s {
  NUVEC centre;
  f32 radius;
} CUT_TRIGGER_SPHERE;

typedef struct cut_trigger_box_s { // size 0x58
  NUMTX matrix;                    // 0x00
  NUVEC min;                       // 0x40
  NUVEC max;                       // 0x4c
} CUT_TRIGGER_BOX;

typedef struct cut_trigger_cylinder_s { // size 0x14
  NUVEC base;                           // 0x00
  f32 height;                           // 0x0c
  f32 radius;                           // 0x10
} CUT_TRIGGER_CYLINDER;

typedef struct cut_trigger_entry_s { // size 0x34
  char *name;                        // 0x00
  i32 kind;                          // 0x04
  i16 threshold;                     // 0x08
  u8 initial_state;                  // 0x0a
  u8 unknown_0b;                     // 0x0b
  u8 flags;                          // 0x0c
  u8 unknown_0d[3];                  // 0x0d
  f32 radius;                        // 0x10
  NUVEC min;                         // 0x14
  NUVEC max;                         // 0x20
  i16 shape_count;                   // 0x2c
  i16 scene_instance;                // 0x2e
  CUT_TRIGGER_SHAPE *shapes;         // 0x30
} CUT_TRIGGER_ENTRY;

typedef struct cut_trigger_file_s {
  i32 version;
  i32 delta;
  i32 count;
  CUT_TRIGGER_ENTRY *entries;
} CUT_TRIGGER_FILE;

typedef struct cut_trigger_state_s { // size 0x4
  i16 count;                         // 0x0
  u8 state;                          // 0x2
  u8 pulled;                         // 0x3
} CUT_TRIGGER_STATE;
typedef struct cut_trigger_set_s CUT_TRIGGER_SET;

typedef struct cut_app_command_s { // size 0x8
  char *name;                      // 0x0
  void (*fn)(char *);              // 0x4
} CUT_APP_COMMAND;

struct cut_script_node_s { // size 0x18
  CUT_SCRIPT_NODE *next;   // 0x00
  i32 type;                // 0x04

  union { // size 0x4
    char *name;
    i32 param;
    u8 bytes[4];
  } a; // 0x08

  union { // size 0x4
    char *name;
    i32 value;
    CUT_SCRIPT_NODE *block;
  } b; // 0x0c

  CUT_SCRIPT_NODE *c; // 0x10
  CUT_SCRIPT_NODE *d; // 0x14
};

struct cut_script_s {     // size 0xc
  CUT_SCRIPT *next;       // 0x0
  char *name;             // 0x4
  CUT_SCRIPT_NODE *nodes; // 0x8
};

struct cut_trigger_set_s {   // size 0x3c
  CUT_TRIGGER_SET *next;     // 0x00
  CUT_TRIGGER_SET *prev;     // 0x04
  CUT_TRIGGER_FILE *file;    // 0x08
  CUT_TRIGGER_STATE *states; // 0x0c
  NUGSCN *scene;             // 0x10
  CUT_SCRIPT *scripts;       // 0x14
  i8 params[32];             // 0x18
  u32 flags;                 // 0x38
};

typedef struct instnugcutscene_s {    // size 0xf8
  struct instnugcutscene_s *next;     // 0x00
  struct instnugcutscene_s *previous; // 0x04
  char name[16];                      // 0x08
  NUMTX matrix;                       // 0x18
  CUT_SCENE_LOAD *scene;              // 0x58
  CUT_SCENE_LOAD *saved_scene;        // 0x5c
  NUVEC center;                       // 0x60
  NUVEC bounds_min;                   // 0x6c
  NUVEC bounds_max;                   // 0x78
  f32 radius_squared;                 // 0x84

  union { // size 0x4
    u32 flags_88;

    struct {                        // size 0x4
      u32 flags_88_bits_0_1 : 2;    // 0x88:0
      u32 paused : 1;               // 0x88:2
      u32 flags_88_bits_3_12 : 10;  // 0x88:3
      i32 repeat_count : 5;         // 0x88:13
      u32 flags_88_bit_18 : 1;      // 0x88:18
      u32 synchro : 8;              // 0x88:19
      u32 flags_88_bit_27 : 1;      // 0x88:27
      i32 active_stream_buffer : 1; // 0x88:28
    };
  }; // 0x88

  union { // size 0x4
    u32 flags_8c;

    struct {               // size 0x4
      i32 skip_frames : 4; // 0x8c:0
    };
  }; // 0x8c

  f32 current_frame;                                           // 0x90
  f32 render_frame;                                            // 0x94
  f32 rate;                                                    // 0x98
  CUT_LOAD_CAMERA_INSTANCE *camera_instance;                   // 0x9c
  CUT_LOAD_RIGID_INSTANCE_SYSTEM *rigid_instance;              // 0xa0
  CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *character_instance;      // 0xa4
  struct cut_load_locator_instance_system_s *locator_instance; // 0xa8
  CUT_LOAD_TRIGGER_INSTANCE *trigger_instance;                 // 0xac
  struct instnugcutscene_s *chained_instance;                  // 0xb0
  void (*end_callback)(struct instnugcutscene_s *);            // 0xb4
  u32 unknown_b8;                                              // 0xb8

  union { // size 0x8

    struct {                 // size 0x8
      void *stream_buffer_0; // 0xbc
      void *stream_buffer_1; // 0xc0
    };

    void *stream_buffers[2];
  }; // 0xbc

  struct nugscn_s *scene_owner;                     // 0xc4
  CUT_LOAD_TRIGGER_OWNER *extra_scene_owner;        // 0xc8
  u8 unknown_cc[12];                                // 0xcc
  u16 skip_countdown;                               // 0xd8
  u8 unknown_da[5];                                 // 0xda
  u8 stream_index;                                  // 0xdf
  f32 accumulated_duration;                         // 0xe0
  f32 elapsed;                                      // 0xe4
  f32 alpha;                                        // 0xe8
  void *pending_stream;                             // 0xec
  u32 allocation_size;                              // 0xf0
  struct instnugcutscene_s *queued_stream_instance; // 0xf4
} INSTNUGCUTSCENE;

/* A cut scene the defragmenter tracks (instNuGCutSceneAddCleanUpItem). */
typedef struct cut_cleanup_entry_s { // size 0x10
  void *handle;                      // 0x0
  CUT_SCENE_LOAD *scene;             // 0x4
  f32 accumulated_duration;          // 0x8
  u8 flags;                          // 0xc
  u8 unknown_0d[3];                  // 0xd
} CUT_CLEANUP_ENTRY;

struct Unk006ca670Row {
  unsigned char pad[4];
  unsigned char flags;
  unsigned char pad2[7];
};

struct Unk006ca670Item {
  unsigned char pad[0x59];
  unsigned char rowIndex;
  unsigned char pad2[0x64 - 0x5a];
};

struct Unk006ca670 {
  unsigned char (*items2)[0x64];
  Unk006ca670Row *rows;
  unsigned char count;
};

struct Unk006ca670Entry {
  float value;
  int mark;
};

struct Unk006ca670Out {
  Unk006ca670Entry *entries;
};

struct LkLocator {
  char pad0[0x5b];
  u8 character_id;
  u8 joint;
  u8 material;
  u8 secondary_material;
  u8 tertiary_material;
};
struct LkAnim {
  u8 character_id;
  char pad[0xf];
};
struct LkCharSys {
  char pad0[4];
  u16 count;
};
struct LkScene {
  char pad0[0x18];
  LkCharSys *character_system;
  char pad1c[0x50 - 0x1c];
  LkAnim *character_animations;
};
struct LkHier {
  char pad0[0xc];
  i32 *materials;
  char pad1[0x178 - 0x10];
  i32 joint_override_map_count;
  u8 *joint_override_map;
};
struct LkState {
  void *hierarchy;
  char pad4[4];
  u16 character;
  u16 material;
  u16 texture;
  u16 secondary_material;
  u16 tertiary_material;
  u16 joint;
  LkLocator *locator_slot_dummy;
};
struct LkInstance {
  char pad0[0x58];
  LkScene *scene;
};
extern LkHier *(*NuCutSceneGetHGObj)(LkInstance *, i32);
int FindUnk006ca380Item(Unk006ca380 *o, int type);
int FindUnk006ca3c0Entry(Unk006ca3c0 *o, int id);

struct CutLocAnim;
struct CutLocEntry {
  char pad0[0x50];
  CutLocAnim *animation;
  char pad54[0x64 - 0x54];
};
struct CutLocType {
  char *name;
  char pad4[8];
};
struct CutLocSys {
  CutLocEntry *locators;
  CutLocType *types;
  u8 count;
  u8 type_count;
};
struct CutLocScene {
  char pad0[0xc];
  char *strings;
  char pad10[0xc];
  CutLocSys *locator_system;
};
extern CutLocAnim *FUN_0072c390(CutLocAnim *h, u32 base, i32 mode, u32 extra);

// STUB: LEGOBATMAN 0x006c9d70
void CutLocatorFixPtrs(CutLocScene *scene, i32 string_delta,
                       i32 relocation_delta, i32 mode) {
  CutLocSys *system;
  i32 i;
  u32 old = (u32)scene->locator_system;
  if (old != 0) {
    system = (CutLocSys *)(old + string_delta);
    scene->locator_system = system;
    system->locators =
        system->locators ? (CutLocEntry *)((u32)system->locators + string_delta)
                         : 0;
    if (system->locators != 0 && relocation_delta != 0) {
      for (i = 0; i < system->count; ++i) {
        CutLocEntry *locator = &system->locators[i];
        if (locator->animation != 0) {
          locator->animation =
              FUN_0072c390(locator->animation, relocation_delta, mode, 0);
        }
      }
    }
    system->types =
        system->types ? (CutLocType *)((u32)system->types + string_delta) : 0;
    if (system->types != 0) {
      for (i = 0; i < system->type_count; ++i) {
        CutLocType *type = &system->types[i];
        if (type->name != 0) {
          if (mode == 0) {
            type->name = scene->strings + (u32)type->name - 1;
          } else {
            type->name = (char *)((u32)type->name + string_delta);
          }
        }
      }
    }
  }
}

struct CutLocAni3View {
  char pad0[0x34];
  u8 *node_flags;
};
struct CutLocAni3Loc {
  char pad0[0x30];
  nuvec_s translation;
};
struct CutLocAni3Ref {
  char pad0[0x50];
  CutLocAni3View *animation;
};
struct CutAngVec3 {
  i32 x, y, z;
};
extern f64 AIPathAngularScale;
f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame,
                                       char *curve_mask);
void NuMtxSetIdentity(numtx_s *m);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxSetRotateXYZUnk(numtx_s *m, CutAngVec3 *a);
// FUNCTION: LEGOBATMAN 0x006c9e40
f32 *PCCutLocatorAni3(CutLocAni3Ref *locator, numtx_s *matrix, f32 frame) {
  f32 *values =
      NuAnimCurveExtractAllNodeCurves_3(locator->animation, 0, frame, 0);
  nuvec_s translation;
  nuvec_s rotation;
  if (locator->animation->node_flags[0] & 1) {
    CutAngVec3 angle;
    rotation.x = values[3];
    rotation.y = values[4];
    rotation.z = values[5];
    angle.x = (i32)(rotation.x * AIPathAngularScale);
    angle.y = (i32)(rotation.y * AIPathAngularScale);
    angle.z = (i32)(rotation.z * AIPathAngularScale);
    NuMtxSetRotateXYZUnk(matrix, &angle);
  } else {
    NuMtxSetIdentity(matrix);
  }
  translation.x = values[0];
  translation.y = values[1];
  translation.z = values[2];
  NuMtxTranslate(matrix, &translation);
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
  NuMtxTranslate(matrix, &((CutLocAni3Loc *)locator)->translation);
  return values;
}

struct CutLoadLocatorView {
  char pad0[0x50];
  struct {
    char pad0[0xc];
    u16 curve_count;
  } *animation;
};

// FUNCTION: LEGOBATMAN 0x006c9f40
f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix,
                          NUANIM_TIME2 *time) {
  DWA_CURVE_CELL *curves;
  i8 *types;
  NUVEC translation;
  NUVEC rotation;
  if (locator->animation != NULL) {
    if ((locator->animation->prefix.header.magic & 0xffffff00) == 0x414e4900) {
      return PCCutLocatorAni3((CutLocAni3Ref *)locator, matrix, frame);
    }
    curves = locator->animation->prefix.curves;
    types = locator->animation->prefix.curve_types;
    if (locator->animation->node_flags[0] & 1) {
      CutAngVec3 angle;
      rotation.x = types[3] == 0
                       ? curves[3].constant
                       : NuAnimCurve2CalcValEx(&curves[3], time, (types)[3]);
      rotation.y = types[4] == 0
                       ? curves[4].constant
                       : NuAnimCurve2CalcValEx(&curves[4], time, (types)[4]);
      rotation.z = types[5] == 0
                       ? curves[5].constant
                       : NuAnimCurve2CalcValEx(&curves[5], time, (types)[5]);
      angle.x = (i32)(rotation.x * AIPathAngularScale);
      angle.y = (i32)(rotation.y * AIPathAngularScale);
      angle.z = (i32)(rotation.z * AIPathAngularScale);
      NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
      NuMtxSetIdentity(matrix);
    }
    translation.x = types[0] == 0
                        ? curves[0].constant
                        : NuAnimCurve2CalcValEx(&curves[0], time, (types)[0]);
    translation.y = types[1] == 0
                        ? curves[1].constant
                        : NuAnimCurve2CalcValEx(&curves[1], time, (types)[1]);
    translation.z = types[2] == 0
                        ? curves[2].constant
                        : NuAnimCurve2CalcValEx(&curves[2], time, (types)[2]);
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTranslate(matrix, (NUVEC *)&locator->matrix.m30);
  } else {
    *matrix = locator->matrix;
  }
  return NULL;
}
f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame,
                                       char *curve_mask);
extern char CutLocatorSfxFilter[];
extern char CutLocatorFilter[];
extern char CutLocatorScaleFilter[];
// FUNCTION: LEGOBATMAN 0x006ca120
i32 NuGCutLocatorIsVisble_3(CutLoadLocatorView *locator, f32 frame, f32 *scale,
                            f32 *rate) {
  char *filter;
  f32 *values;
  i32 result;
  if (locator->animation->curve_count == 4) {
    filter = CutLocatorSfxFilter;
  } else if (locator->animation->curve_count == 8) {
    filter = CutLocatorFilter;
  } else {
    filter = CutLocatorScaleFilter;
  }
  values =
      NuAnimCurveExtractAllNodeCurves_3(locator->animation, 0, frame, filter);
  if (locator->animation->curve_count == 4) {
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds half away from zero.
    return values[3] < 0.0f ? (i32)((f64)values[3] - 0.5)
                            : (i32)((f64)values[3] + 0.5);
  }
  result =
      (i32)(values[7] < 0.0f ? (f64)values[7] - 0.5 : (f64)values[7] + 0.5);
  if (result != 0 && scale != 0) {
    *scale = values[6];
  }
  if (rate != 0) {
    if (locator->animation->curve_count <= 8) {
      *rate = 1.0f;
    } else {
      *rate = values[8];
    }
  }
  return result;
}

struct CutLocView2 {
  char pad0[0x4c];
  f32 f4c;
  char pad1[0x50 - 0x50 + 0];
};

struct CutLocAnimHdr {
  u32 magic;
  char pad0[2];
  u16 type;
  char pad1[4];
  f32 *values;
  char *flags;
};

struct CutLocView3 {
  char pad0[0x4c];
  f32 f4c;
  CutLocAnimHdr *anim;
  char pad1[4];
  u8 flags;
};

f32 FUN_0070a8b0(f32 *v, i32 t, i32 mode);
i32 FUN_0073c990(f32 v);

// FUNCTION: LEGOBATMAN 0x006ca1e0
i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame,
                          NUANIM_TIME2 *time, f32 *scale, f32 *rate) {
  DWA_CURVE_CELL *curves;
  i8 *types;
  i32 visible;
  f32 evaluated;
  if (locator->animation != NULL) {
    if ((((NUANIMDATA2 *)locator->animation)->header.magic & 0xffffff00) ==
        0x414e4900) {
      return NuGCutLocatorIsVisble_3((CutLoadLocatorView *)locator, frame,
                                     scale, rate);
    }
    if (rate != NULL) {
      *rate = 1.0f;
    }
    curves = ((NUANIMDATA2 *)locator->animation)->curves;
    types = ((NUANIMDATA2 *)locator->animation)->curve_types;
    if (((NUANIMDATA2 *)locator->animation)->curve_count == 4) {
      if (types[3] == 0) {
        evaluated = curves[3].constant;
      } else {
        evaluated = NuAnimCurve2CalcValEx(&curves[3], time, types[3]);
      }
      visible = (i32)evaluated;
    } else {
      if (types[7] == 0) {
        evaluated = curves[7].constant;
      } else {
        evaluated = NuAnimCurve2CalcValEx(&curves[7], time, types[7]);
      }
      visible = (i32)evaluated;
      if (visible != 0 && scale != NULL) {
        if (types[6] == 0) {
          evaluated = curves[6].constant;
        } else {
          evaluated = NuAnimCurve2CalcValEx(&curves[6], time, types[6]);
        }
        *scale = evaluated;
      }
    }
  } else {
    visible = locator->flags & CUTLOC_VISIBLE;
    if (visible != 0 && scale != NULL) {
      *scale = locator->scale;
    }
  }
  return visible;
}

// FUNCTION: LEGOBATMAN 0x006ca330
// GLOBAL: LEGOBATMAN 0x00ad75c4
CUT_LOCATOR_FUNCTION_ENTRY *CutSceneLocatorFunctions;

static i32 CutFindLocatorFunction(char *name) {
  i32 i = 0;
  if (CutSceneLocatorFunctions != NULL) {
    for (; CutSceneLocatorFunctions[i].name != NULL; ++i) {
      if (NuStrICmp(name, CutSceneLocatorFunctions[i].name) == 0) {
        return i;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006ca3f0
void instGetLookAtLocatorInfo(LkInstance *instance, LkState *state) {
  LkLocator *locator = *(LkLocator **)((char *)state + 0x14);
  LkScene *scene;
  LkAnim *animations;
  LkHier *hierarchy;
  i32 i;
  i32 character_id;
  i32 joint;
  if (locator == 0 || NuCutSceneGetHGObj == 0) {
    return;
  }
  character_id = locator->character_id;
  *(LkLocator **)((char *)state + 0x14) = 0;
  scene = instance->scene;
  animations = scene->character_animations;
  for (i = 0; i < scene->character_system->count; ++i) {
    if ((u8)animations[i].character_id == character_id) {
      state->character = (u16)(i + 1);
      break;
    }
  }
  if (state->character == 0) {
    return;
  }
  hierarchy = NuCutSceneGetHGObj(instance, state->character - 1);
  state->hierarchy = hierarchy;
  if (hierarchy == 0) {
    return;
  }
  joint = locator->joint;
  if (joint >= 0 && joint < hierarchy->joint_override_map_count) {
    state->joint = (u16)(hierarchy->joint_override_map[joint] + 1);
  }
  state->material =
      (u16)FindUnk006ca380Item((Unk006ca380 *)hierarchy, locator->material);
  if (state->material != 0) {
    state->texture = (u16)FindUnk006ca3c0Entry(
        (Unk006ca3c0 *)hierarchy, hierarchy->materials[state->material - 1]);
  }
  state->secondary_material = (u16)FindUnk006ca380Item(
      (Unk006ca380 *)hierarchy, locator->secondary_material);
  state->tertiary_material = (u16)FindUnk006ca380Item(
      (Unk006ca380 *)hierarchy, locator->tertiary_material);
}

// FUNCTION: LEGOBATMAN 0x006ca670
static void CutSceneLocatorSysStart(Unk006ca670 *sys, Unk006ca670Out *out) {
  Unk006ca670Out *out_local = out;

  int temp3;
  unsigned char temp5;
  Unk006ca670 *sys_local = sys;
  unsigned int i;
  i = 0;
  while (i < sys_local->count) {
    Unk006ca670Entry *e;
    Unk006ca670Entry *temp;

    temp = out_local->entries;
    e = &temp[i];
    e->value = 0.0f;
    temp5 = sys_local->items2[i][0x59];
    temp3 = sys_local->rows[temp5].flags & 0x10;
    if (temp3) {
      e->mark = -1;
    }
    i++;
  }
}

void Unk006ca670User(Unk006ca670 *sys, Unk006ca670Out *out) {
  CutSceneLocatorSysStart(sys, out);
}

// FUNCTION: LEGOBATMAN 0x006ca6c0
void CutSceneLocatorSysReset(INSTNUGCUTSCENE *instance) {
  CUT_LOAD_LOCATOR_SYSTEM *system = instance->scene->locator_system;
  CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *states =
      (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)instance->locator_instance;
  u32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_LOCATOR_INSTANCE *state = &states->locators[i];
    CUT_LOAD_LOCATOR *locator = &system->locators[i];
    CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
    if ((type->flags & CUTLOCATOR_FUNCTION) != 0 &&
        type->function_index != 0xffff &&
        CutSceneLocatorFunctions[type->function_index].reset != 0) {
      CutSceneLocatorFunctions[type->function_index].reset(instance, system,
                                                           state, locator);
    }
    if ((type->flags & CUTLOCATOR_VFX) != 0 && type->function_index != 0xffff) {
      state->effect.index = -1;
    }
  }
}

extern i32 CutSceneLookupAllDebrisPages;
extern i32 (*LookupLocatorVfxFn)(char *);
extern u16 (*NuCutSceneRequestSFX)(char *);
i32 LookupDebrisEffectPage(char *name, i32 page);
i32 LookupDebrisEffectPageOnly(char *name, i32 page);
char *NuStrRChr(char *s, char c);
void Unk_006c8d40(char *name);
// FUNCTION: LEGOBATMAN 0x006ca770
void CutSceneLocatorFixUp(CUT_SCENE_LOAD *scene, i32 page) {
  CUT_LOAD_LOCATOR_SYSTEM *system = scene->locator_system;
  u32 i;
  for (i = 0; i < system->type_count; ++i) {
    CUT_LOAD_LOCATOR_TYPE *type = &system->types[i];
    if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
      if (CutSceneLookupAllDebrisPages != 0) {
        type->function_index = (u16)LookupDebrisEffectPage(type->name, page);
      } else {
        type->function_index =
            (u16)LookupDebrisEffectPageOnly(type->name, page);
      }
    } else if ((type->flags & CUTLOCATOR_FUNCTION) != 0) {
      type->function_index = (u16)CutFindLocatorFunction(type->name);
    } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
      if (LookupLocatorVfxFn != NULL) {
        char *underscore = NuStrRChr(type->name, '_');
        if (underscore != NULL && underscore[1] >= '0' &&
            underscore[1] <= '9') {
          *underscore = 0;
        }
        type->function_index = (u16)LookupLocatorVfxFn(type->name);
      } else {
        type->function_index = 65535;
      }
    } else if ((type->flags & CUTLOCATOR_SFX) != 0 &&
               NuCutSceneRequestSFX != NULL) {
      type->function_index = (u16)NuCutSceneRequestSFX(type->name);
      if (type->function_index != 65535) {
        scene->flags |= CUTSCENE_HAS_SFX;
      }
    }
    if (type->function_index == 65535) {
      Unk_006c8d40(type->name);
    }
  }
}

extern void (*ReleaseLocatorVfxFn)(i32);
void DebFreeInstantly(i32 *p);
// FUNCTION: LEGOBATMAN 0x006ca890
static void CutSceneEndLocatorsPC(CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance,
                                  CUT_LOAD_LOCATOR_SYSTEM *system) {
  u32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_LOCATOR_INSTANCE *state = &instance->locators[i];
    CUT_LOAD_LOCATOR *locator;
    CUT_LOAD_LOCATOR_TYPE *type;
    state->frame = 0.0f;
    locator = &system->locators[i];
    type = &system->types[locator->type_index];
    if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
      CUT_SOUND_HANDLE_LIFECYCLE *sound =
          (CUT_SOUND_HANDLE_LIFECYCLE *)state->effect.sound;
      CUT_SOUND_OWNER_LIFECYCLE *owner;
      if (sound->active != 0 && (owner = sound->owner) != NULL) {
        CUT_SOUND_VOICE_LIFECYCLE *voice;
        if (sound->first_voice != 0) {
          voice = owner->voices[sound->first_voice - 1];
          voice->first = 0.0f;
          voice->second = 0.0f;
        }
        if (sound->second_voice != 0) {
          voice = owner->voices[sound->second_voice - 1];
          voice->first = 0.0f;
          voice->second = 0.0f;
        }
        if (sound->third_voice != 0) {
          voice = owner->voices[sound->third_voice - 1];
          voice->first = 0.0f;
          voice->second = 0.0f;
        }
      }
    } else if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
      if ((locator->flags & CUTLOC_PERSISTENT) != 0 &&
          state->effect.index > -1) {
        DebFreeInstantly(&state->effect.index);
      }
    } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
      if (ReleaseLocatorVfxFn != NULL) {
        ReleaseLocatorVfxFn(state->effect.index);
      }
      state->effect.index = -1;
      state->frame = 0.0f;
    }
  }
}

// Keeps the static above alive; its callers sit in other files.
void Unk_KeepCutSceneEndLocatorsPC(CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance,
                                   CUT_LOAD_LOCATOR_SYSTEM *system) {
  CutSceneEndLocatorsPC(instance, system);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/cutscene_include.cpp
// FUNCTION: LEGOBATMAN 0x006ca9a0
void CalculateLocatorDirection(i32 direction, NUMTX *matrix, NUVEC *out) {
  switch (direction) {
  case 0:
  case 1:
    out->z = 0.0f;
    out->x = 0.0f;
    out->y = 1.0f;
    return;
  case 2:
    out->z = 0.0f;
    out->x = 0.0f;
    out->y = -1.0f;
    return;
  case 3:
    out->x = -1.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    break;
  case 4:
    out->x = 1.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    break;
  case 5:
    out->x = 0.0f;
    out->y = -1.0f;
    out->z = 0.0f;
    break;
  case 6:
    out->x = 0.0f;
    out->y = 1.0f;
    out->z = 0.0f;
    break;
  case 7:
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 1.0f;
    break;
  case 8:
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = -1.0f;
    break;
  default:
    return;
  }
  NuVecMtxRotate(out, out, matrix);
}

struct HgJointView {
  numtx_s bind_matrix;
  char pad40[0x10];
  u8 parent_index;
  char pad[0x60 - 0x51];
};
struct HgObjView {
  char pad0[0x16c];
  HgJointView *joints;
};
void NuMtxMulVU0(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuMtxTransposeR(numtx_s *m, numtx_s *m0);

// FUNCTION: LEGOBATMAN 0x006caaf0
void CutGetJointOverrideMatrix(HgObjView *hierarchy, i32 index, NUMTX *matrix) {
  HgJointView *joint = &hierarchy->joints[index];
  *matrix = numtx_identity;
  for (;;) {
    if (joint->bind_matrix.m00 != 1.0f || joint->bind_matrix.m11 != 1.0f ||
        joint->bind_matrix.m22 != 1.0f) {
      NuMtxMulVU0(matrix, &joint->bind_matrix, matrix);
    }
    if (joint->parent_index == 0xff) {
      break;
    }
    joint = &hierarchy->joints[joint->parent_index];
  }
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
  NuMtxTransposeR(matrix, matrix);
}

struct CutRigAnim;
struct CutRigState;
struct CutRigEntry {
  char pad0[0x40];
  char *name;
  char pad44[8];
  CutRigAnim *animation;
  CutRigState *state_animation;
  char pad54[0x5c - 0x54];
};
struct CutRigSys {
  CutRigEntry *rigids;
  u16 count;
};
struct CutRigScene {
  char pad0[0xc];
  char *strings;
  char pad10[4];
  CutRigSys *rigid_system;
};

void Unk_006c8d20(char *name);
typedef struct CutDebrisType { // only the fields used here
  u8 unknown_00[0x16];         // 0x00
  i16 frequency;               // 0x16
} CutDebrisType;
// GLOBAL: LEGOBATMAN 0x00a28cb8
extern CutDebrisType **debtab;
// GLOBAL: LEGOBATMAN 0x0095dec0
extern f32 debris_time_increment;
// GLOBAL: LEGOBATMAN 0x00ad75d0
f32 CutSceneDebrisAxisSize = 0;
// GLOBAL: LEGOBATMAN 0x00ad75d4
i32 CutSceneDebrisProcessMode = 0;
void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position,
                                     NUVEC *orientation, NUVEC *momentum,
                                     i32 count, f32 scale);
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);
void AddDebrisEffect(i32 *key, i32 effect, f32 x, f32 y, f32 z);
void FUN_0057dd70(i32 handle, f32 value);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisOrientationMtx(i32 handle, NUMTX *source);
void DebrisPosOrientationMtx(i32 handle, NUMTX *source);
void NuRndrAxisArrowsMtx(void *matrix, f32 length, void *material);
void DebFreeInstantly(i32 *handle);
i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count,
                                       f32 time, NUMTX *emitter,
                                       NUMTX *particle, f32 scale);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

// STUB: LEGOBATMAN 0x006cabb0
static void CutSceneLocatorDebrisUpdate(CUT_LOAD_LOCATOR *locator,
                                        CUT_LOAD_LOCATOR_SYSTEM *system,
                                        CUT_LOAD_LOCATOR_INSTANCE *instance,
                                        f32 frame, NUMTX *parent) {
  u16 effect = system->types[locator->type_index].function_index;
  CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
  NUANIM_TIME2 time;
  f32 scale;
  f32 rate;
  NUMTX matrix;
  NUVEC *position;
  if (effect == 0xffff) {
    return;
  }
  if (debtab[effect] == NULL) {
    Unk_006c8d20(type->name);
  }
  if (locator->animation != NULL) {
    NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
  }
  if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, &rate) != 0) {
    if (scale < 0.0f && (locator->flags & CUTLOC_FINITE_SHOT) == 0) {
      scale = (f32)debtab[effect]->frequency * (0.0f - scale);
    }
    if ((f64)scale > 0.10000000149011612) {
      if ((locator->flags & CUTLOC_FINITE_SHOT) != 0 &&
          instance->effect.index != 0) {
        return;
      }
      NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
      if ((locator->flags & CUTLOC_PIVOT) != 0) {
        NuMtxPreTranslate(&matrix, &locator->pivot);
      }
      if (parent != NULL) {
        NuMtxMul(&matrix, &matrix, parent);
      }
      position = (NUVEC *)&matrix.m30;
      if ((locator->flags & CUTLOC_FINITE_SHOT) != 0) {
        i32 finite = -1;
        AddScaledFiniteShotDebrisEffect(&finite, effect, position, 0, 0, 1,
                                        rate);
        DebrisEmitterOrientationMtx(finite, &matrix);
        instance->effect.index = 1;
      } else if ((locator->flags & CUTLOC_PERSISTENT) != 0) {
        if (instance->effect.index == -1) {
          AddDebrisEffect(&instance->effect.index, effect, position->x,
                          position->y, position->z);
          FUN_0057dd70(instance->effect.index, 0.0f);
        }
        if (instance->effect.index > -1) {
          if (CutSceneDebrisProcessMode == 1) {
            DebrisEmitterPos(instance->effect.index, position->x, position->y,
                             position->z);
          } else if (CutSceneDebrisProcessMode == 2) {
            DebrisOrientationMtx(instance->effect.index, &matrix);
          } else {
            DebrisPosOrientationMtx(instance->effect.index, &matrix);
          }
        }
        if (CutSceneDebrisAxisSize > 0.0f) {
          NuRndrAxisArrowsMtx(&matrix, CutSceneDebrisAxisSize, 0);
        }
      } else {
        AddScaledVariableShotDebrisEffect2(effect, position, (i32)scale,
                                           debris_time_increment, &matrix, 0,
                                           rate);
      }
      return;
    }
  }
  if ((locator->flags & CUTLOC_PERSISTENT) != 0) {
    if (instance->effect.index > -1) {
      DebFreeInstantly(&instance->effect.index);
    }
  } else {
    instance->effect.index = 0;
  }
  instance->frame = 0.0f;
}

// Keeps the static above alive; its real caller (0x006d0ba0) is in another
// file.
void Unk_KeepCutSceneLocatorDebrisUpdate(CUT_LOAD_LOCATOR *locator,
                                         CUT_LOAD_LOCATOR_SYSTEM *system,
                                         CUT_LOAD_LOCATOR_INSTANCE *instance,
                                         f32 frame, NUMTX *parent) {
  CutSceneLocatorDebrisUpdate(locator, system, instance, frame, parent);
}
extern CutRigAnim *FUN_0072c390(CutRigAnim *h, u32 base, i32 mode, u32 extra);
extern CutRigState *StateAnimFixPtrs(CutRigState *state, i32 delta);

extern void (*UpdateLocatorVfxFn)(i32, NUMTX *);
extern i32 (*TriggerLocatorVfxFn)(i32, NUMTX *);
extern void (*ReleaseLocatorVfxFn)(i32);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

// FUNCTION: LEGOBATMAN 0x006cae70
static void CutSceneLocatorVfxUpdate(CUT_LOAD_LOCATOR *locator,
                                     CUT_LOAD_LOCATOR_SYSTEM *system,
                                     CUT_LOAD_LOCATOR_INSTANCE *instance,
                                     f32 frame, NUMTX *parent) {
  i32 effect = system->types[locator->type_index].function_index;
  NUANIM_TIME2 time;
  f32 scale = 0.0f;
  NUMTX matrix;
  __declspec(align(16)) NUMTX aligned_matrix;
  if (effect < 0 || TriggerLocatorVfxFn == NULL ||
      ReleaseLocatorVfxFn == NULL) {
    return;
  }
  if (locator->animation != NULL) {
    NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
  }
  if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, NULL) != 0 &&
      (f64)scale > 0.10000000149011612) {
    NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
    if ((locator->flags & CUTLOC_PIVOT) != 0) {
      NuMtxPreTranslate(&matrix, &locator->pivot);
    }
    if (parent != NULL) {
      NuMtxMul(&matrix, &matrix, parent);
    }
    NuMtxCopyInline((f32 *)&aligned_matrix, (f32 *)&matrix);
    if (instance->effect.index >= 0 && UpdateLocatorVfxFn != NULL) {
      UpdateLocatorVfxFn(instance->effect.index, &aligned_matrix);
    } else {
      instance->effect.index = TriggerLocatorVfxFn(effect, &aligned_matrix);
    }
  } else {
    if (instance->effect.index >= 0) {
      ReleaseLocatorVfxFn(instance->effect.index);
    }
    instance->effect.index = -1;
  }
}

// Keeps the static above alive; its real caller (0x006d0ba0) is in another
// file.
void Unk_KeepCutSceneLocatorVfxUpdate(CUT_LOAD_LOCATOR *locator,
                                      CUT_LOAD_LOCATOR_SYSTEM *system,
                                      CUT_LOAD_LOCATOR_INSTANCE *instance,
                                      f32 frame, NUMTX *parent) {
  CutSceneLocatorVfxUpdate(locator, system, instance, frame, parent);
}

// STUB: LEGOBATMAN 0x006cafd0
void CutRigidFixPtrs(CutRigScene *scene, i32 string_delta, i32 relocation_delta,
                     i32 mode) {
  CutRigSys *system;
  i32 i;
  if (scene->rigid_system != 0) {
    system = (CutRigSys *)((u32)scene->rigid_system + string_delta);
    scene->rigid_system = system;
    system->rigids = system->rigids
                         ? (CutRigEntry *)((u32)system->rigids + string_delta)
                         : 0;
    if (system->rigids != 0) {
      for (i = 0; i < system->count; ++i) {
        CutRigEntry *rigid = &system->rigids[i];
        if (rigid->name != 0) {
          rigid->name = mode == 0 ? scene->strings + (u32)rigid->name - 1
                                  : (char *)((u32)rigid->name + string_delta);
        }
        if (relocation_delta != 0) {
          if (rigid->animation != 0) {
            rigid->animation =
                FUN_0072c390(rigid->animation, relocation_delta, mode, 0);
          }
          rigid->state_animation =
              StateAnimFixPtrs(rigid->state_animation, relocation_delta);
        }
      }
    }
  }
}

struct RfHandle {
  void *scene;
  void *special;
  void *display_special;
};
struct RfRigid {
  char pad0[0x40];
  char *name;
  void *scene;
  void *special;
  char pad4c[8];
  i32 locator;
  u8 flags;
  u8 uses_locator;
  u8 locator_index;
  char pad5b;
};
struct RfSys {
  RfRigid *rigids;
  u16 count;
};
struct RfLocSys {
  char *locators;
};
struct RfScene {
  char pad0[0x14];
  RfSys *rigid_system;
  char pad18[4];
  RfLocSys *locator_system;
};
extern "C" int NuSpecialFind(void *scene, void *out, char *name, i32 flags);
void Unk_006c8d40(char *name);

// FUNCTION: LEGOBATMAN 0x006cb090
static void CutSceneRigidFixUp(RfScene *scene, void *gscene) {
  RfSys *system = scene->rigid_system;
  RfLocSys *locators = scene->locator_system;
  RfHandle handle;
  i32 i;
  if (gscene != 0) {
    for (i = 0; i < system->count; ++i) {
      RfRigid *rigid = &system->rigids[i];
      if (NuSpecialFind(gscene, &handle, rigid->name, 1) != 0) {
        rigid->flags |= 4;
        rigid->scene = handle.scene;
        if (handle.display_special != 0) {
          rigid->special = handle.display_special;
        } else {
          rigid->special = handle.special;
        }
      } else {
        Unk_006c8d40(rigid->name);
      }
      if (rigid->uses_locator != 0 && rigid->locator < 255) {
        rigid->locator_index = (u8)rigid->locator;
        rigid->locator = (i32)(locators->locators + rigid->locator * 0x64);
      } else {
        rigid->locator_index = 255;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006cb150
static void CutSceneRigidFixUpExtra(void *gscene, CUT_SCENE_LOAD *scene) {
  CUT_LOAD_RIGID_SYSTEM *system = scene->rigid_system;
  nuhspecial_s handle;
  i32 i;
  if (gscene != 0) {
    for (i = 0; i < system->count; ++i) {
      CUT_LOAD_RIGID *rigid = &system->rigids[i];
      if ((rigid->flags & CUTRIGID_FOUND) == 0) {
        if (NuSpecialFind(gscene, &handle, rigid->name, 1) != 0) {
          rigid->flags |= CUTRIGID_FOUND;
          rigid->scene = handle.scene;
          if (handle.display_special != NULL) {
            rigid->special = handle.display_special;
          } else {
            rigid->special = handle.special;
          }
        } else {
          Unk_006c8d40(rigid->name);
        }
      }
    }
  }
}

struct CutSysView {
  char *items;
  unsigned short count;
};
struct CutObjView {
  char pad0[0x14];
  CutSysView *sys;
};
void FUN_006c9030(int);
void FUN_006c8d40(int);

// STUB: LEGOBATMAN 0x006cb1e0
static int FUN_006cb1e0(CutObjView *obj, int dir) {
  CutSysView *sys = obj->sys;
  int n = 0;
  for (int i = 0; i < sys->count; i++) {
    char *e = sys->items + i * 0x5c;
    if ((e[0x58] & 4) == 0) {
      int v = *(int *)(e + 0x40);
      if (dir >= 0) {
        FUN_006c9030(v);
      } else {
        FUN_006c8d40(v);
      }
      n++;
    }
  }
  return n;
}
int Unk_KeepFUN_006cb1e0(CutObjView *obj, int dir) {
  return FUN_006cb1e0(obj, dir);
}

struct CutChrAnim;
struct CutChrEntry {
  char pad0[0x40];
  char *name;
  CutChrAnim *animation;
  CutChrAnim *face_animation;
  CutChrAnim *extra_animation;
  char pad50[0x64 - 0x50];
};
struct CutChrAnimEntry {
  char pad0[4];
  CutChrAnim *animation;
  char pad8[8];
};
struct CutChrSys {
  CutChrEntry *characters;
  u16 count;
};
struct CutChrScene {
  i32 version;
  char pad4[8];
  char *strings;
  char pad10[8];
  CutChrSys *character_system;
  char pad1c[0x50 - 0x1c];
  CutChrAnimEntry *character_animations;
};
extern CutChrAnim *FUN_0072c390(CutChrAnim *h, u32 base, i32 mode, u32 extra);

struct CutRigAni3Ref {
  char pad0[0x30];
  nuvec_s translation;
  char pad1[0x10];
  CutLocAni3View *animation;
};
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
// FUNCTION: LEGOBATMAN 0x006cb440
void PCCutRigidAni3(CutRigAni3Ref *rigid, f32 frame, numtx_s *matrix) {
  f32 *values =
      NuAnimCurveExtractAllNodeCurves_3(rigid->animation, 0, frame, 0);
  u32 flags = rigid->animation->node_flags[0];
  nuvec_s translation;
  nuvec_s scale;
  nuvec_s rotation;
  if (flags & 1) {
    CutAngVec3 angle;
    rotation.x = values[3];
    rotation.y = values[4];
    rotation.z = values[5];
    angle.x = (i32)(rotation.x * AIPathAngularScale);
    angle.y = (i32)(rotation.y * AIPathAngularScale);
    angle.z = (i32)(rotation.z * AIPathAngularScale);
    NuMtxSetRotateXYZUnk(matrix, &angle);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if (flags & 8) {
    scale.x = values[6];
    scale.y = values[7];
    scale.z = values[8];
    NuMtxPreScale(matrix, &scale);
  }
  translation.x = values[0];
  translation.y = values[1];
  translation.z = values[2];
  NuMtxTranslate(matrix, &translation);
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
  NuMtxTranslate(matrix, &rigid->translation);
}

struct Unk6cb840Set {
  char *data;
  u16 count;
};
struct Unk6cb840A {
  char pad0[0x14];
  Unk6cb840Set *set;
};
struct Unk6cb840 {
  char pad0[0x58];
  Unk6cb840A *a;
  char pad1[0xa0 - 0x5c];
  char **sp;
};

// FUNCTION: LEGOBATMAN 0x006cb570
void NuGCutRigidCalcMtx(CUT_LOAD_RIGID *rigid, f32 frame, NUMTX *matrix) {
  NUANIM_TIME2 time;
  DWA_CURVE_CELL *curves;
  i8 *types;
  u8 flags;
  NUVEC translation;
  NUVEC scale;
  if (rigid->animation != NULL) {
    if ((rigid->animation->prefix.header.magic & 0xffffff00) == 0x414e4900) {
      PCCutRigidAni3((CutRigAni3Ref *)rigid, frame, matrix);
      return;
    }
    types = rigid->animation->prefix.curve_types;
    curves = rigid->animation->prefix.curves;
    flags = rigid->animation->node_flags[0];
    NuAnimData2CalcTime(&rigid->animation->prefix, frame, &time);
    if (flags & 1) {
      f32 rx = types[3] == 0
                   ? curves[3].constant
                   : NuAnimCurve2CalcValEx(&curves[3], &time, (types)[3]);
      f32 ry = types[4] == 0
                   ? curves[4].constant
                   : NuAnimCurve2CalcValEx(&curves[4], &time, (types)[4]);
      f32 rz = types[5] == 0
                   ? curves[5].constant
                   : NuAnimCurve2CalcValEx(&curves[5], &time, (types)[5]);
      CutAngVec3 angle;
      angle.x = (i32)(rx * AIPathAngularScale);
      angle.y = (i32)(ry * AIPathAngularScale);
      angle.z = (i32)(rz * AIPathAngularScale);
      NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
      NuMtxSetIdentity(matrix);
    }
    if (flags & 8) {
      scale.x = types[6] == 0
                    ? curves[6].constant
                    : NuAnimCurve2CalcValEx(&curves[6], &time, (types)[6]);
      scale.y = types[7] == 0
                    ? curves[7].constant
                    : NuAnimCurve2CalcValEx(&curves[7], &time, (types)[7]);
      scale.z = types[8] == 0
                    ? curves[8].constant
                    : NuAnimCurve2CalcValEx(&curves[8], &time, (types)[8]);
      NuMtxPreScale(matrix, &scale);
    }
    translation.x = types[0] == 0
                        ? curves[0].constant
                        : NuAnimCurve2CalcValEx(&curves[0], &time, (types)[0]);
    translation.y = types[1] == 0
                        ? curves[1].constant
                        : NuAnimCurve2CalcValEx(&curves[1], &time, (types)[1]);
    translation.z = types[2] == 0
                        ? curves[2].constant
                        : NuAnimCurve2CalcValEx(&curves[2], &time, (types)[2]);
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTranslate(matrix, (NUVEC *)&rigid->matrix.m30);
  } else {
    *matrix = rigid->matrix;
  }
}
extern "C" void NuSpecialSetVisibility(void *special, i32 visible);
extern "C" void NuSpecialSetDrawMtx(void *special, void *mtx);
// STUB: LEGOBATMAN 0x006cb840
static void FUN_006cb840(Unk6cb840 *p) {
  Unk6cb840Set *s = p->a->set;
  char **sp = p->sp;
  for (u32 i = 0; i < s->count; i++) {
    char *sv = *sp + i * 0x10;
    char *m = s->data + i * 0x5c;
    sv[0xc] = 0;
    u8 f = (u8)m[0x58];
    if (f & 4) {
      if (f & 2) {
        sv[0xd] = f & 1;
      } else {
        NuSpecialSetVisibility(sv, (f & 1) ? 1 : 0);
        NuSpecialSetDrawMtx(sv, m);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006cb8e0
static void CutSceneRigidSysStart(CUT_LOAD_RIGID_INSTANCE_SYSTEM *states,
                                  CUT_LOAD_RIGID_SYSTEM *system) {
  u32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_RIGID *rigid = &system->rigids[i];
    CUT_LOAD_RIGID_INSTANCE *state = &states->rigids[i];
    state->state_index = 0;
    if ((rigid->flags & CUTRIGID_FOUND) != 0 &&
        (rigid->flags & CUTRIGID_INSTANCED) != 0) {
      state->visible = rigid->flags & CUTRIGID_VISIBLE;
    }
  }
}

// STUB: LEGOBATMAN 0x006cb9c0
void CutCharacterFixPtrs(CutChrScene *scene, i32 string_delta,
                         i32 relocation_delta, i32 mode) {
  CutChrSys *system;
  i32 i;
  if (scene->character_system != 0) {
    system = (CutChrSys *)((u32)scene->character_system + string_delta);
    scene->character_system = system;
    system->characters =
        system->characters
            ? (CutChrEntry *)((u32)system->characters + string_delta)
            : 0;
    if (system->characters != 0) {
      for (i = 0; i < system->count; ++i) {
        CutChrEntry *character = &system->characters[i];
        if (character->name != 0) {
          if (mode == 0) {
            character->name = scene->strings + (u32)character->name - 1;
          } else {
            character->name = (char *)((u32)character->name + string_delta);
          }
        }
        if (relocation_delta != 0) {
          if (character->animation != 0) {
            character->animation =
                FUN_0072c390(character->animation, relocation_delta, mode, 0);
          }
          if (character->face_animation != 0) {
            character->face_animation = FUN_0072c390(character->face_animation,
                                                     relocation_delta, mode, 0);
          }
          if (character->extra_animation != 0) {
            character->extra_animation = FUN_0072c390(
                character->extra_animation, relocation_delta, mode, 0);
          }
        }
      }
    }
    if ((scene->version & 0xff) >= 4) {
      scene->character_animations =
          scene->character_animations
              ? (CutChrAnimEntry *)((u32)scene->character_animations +
                                    string_delta)
              : 0;
      if (system->characters != 0 && scene->character_animations != 0) {
        for (i = 0; i < system->count; ++i) {
          if (scene->character_animations[i].animation != 0) {
            scene->character_animations[i].animation =
                FUN_0072c390(scene->character_animations[i].animation,
                             relocation_delta, mode, 0);
          }
        }
      }
    }
  }
}

struct CutDestroyChar_s {
  char pad0[0x5c];
  u32 flags;
};
struct CutDestroySys_s {
  char *characters;
  u16 count;
};
struct CutDestroyScene_s {
  char pad0[0x18];
  CutDestroySys_s *character_system;
};
struct CutDestroyInst_s {
  char pad0[0x58];
  CutDestroyScene_s *scene;
  char pad5c[0xa4 - 0x5c];
  char **character_instance;
};
extern void (*NuCutSceneCharacterDestroyData)(void *character, void *state);

// STUB: LEGOBATMAN 0x006cbc60
void CutSceneDestroyCharactersPC(CutDestroyInst_s *instance) {
  CutDestroySys_s *system = instance->scene->character_system;
  char **characters = instance->character_instance;
  i32 i;
  if (system != 0 && system->count != 0) {
    for (i = 0; i < system->count; ++i) {
      char *state = *characters + i * 0x18;
      CutDestroyChar_s *character =
          (CutDestroyChar_s *)(system->characters + i * 0x64);
      if ((character->flags & 2) != 0 && NuCutSceneCharacterDestroyData != 0) {
        NuCutSceneCharacterDestroyData(character, state);
      }
    }
  }
}

struct CutCamView {
  char pad0[9];
  signed char camera_index;
};
struct CutCharSys {
  char *characters;
  unsigned short count;
};
struct CutScnView {
  char pad0[0x18];
  CutCharSys *character_system;
};
struct CutCharInstSys {
  char *characters;
};
struct InstCutView {
  char pad0[0x58];
  CutScnView *scene;
  char pad1[0x88 - 0x5c];
  u32 flags_88;
  char pad2[0x9c - 0x8c];
  CutCamView *camera_instance;
  char pad3[0xa4 - 0xa0];
  CutCharInstSys *character_instance;
};
extern void (*NuCutSceneCharacterRelease)(void *, void *);

struct EndCharSource {
  char pad0[0x5c];
  u8 flags;
  char pad1[0x64 - 0x5d];
};
struct EndCharState {
  void *model;
  char pad[0x18 - 4];
};
struct EndCharSys {
  EndCharSource *characters;
  u16 count;
};
struct EndCharScene {
  char pad0[0x18];
  EndCharSys *character_system;
};
struct EndCharInstSys {
  EndCharState *characters;
};
struct EndCharInstance {
  char pad0[0x58];
  EndCharScene *scene;
  char pad1[0xa4 - 0x5c];
  EndCharInstSys *character_instance;
};
typedef void (*EndCharEvalFn)(void *, void *, void *, void *, f32);
extern int nu_current_thread_id;

extern GCutsceneItemCallback g_cutsceneCallback_ad758c;

// STUB: LEGOBATMAN 0x006cbcd0
void GCutsceneFireItemCallback2(GCutscene *cs, float t, void *user) {
  GCutscene *c = cs;
  void *u = user;
  if (g_cutsceneCallback_ad758c) {
    GCutsceneSeq *seq = c->data->seq18;
    for (int i = 0; i < seq->count; i++)
      g_cutsceneCallback_ad758c(i, c, t, u);
  }
}

// STUB: LEGOBATMAN 0x006cbd70
void CutSceneEndCharactersPC(EndCharInstance *owner, f32 frame) {
  EndCharInstance *instance = owner;
  EndCharScene *scene = instance->scene;
  EndCharSys *system = scene->character_system;
  EndCharInstSys *characters = instance->character_instance;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    EndCharSource *source = &system->characters[i];
    EndCharState *character = &characters->characters[i];
    if (character->model != 0) {
      if ((source->flags & 2) == 0 &&
          (EndCharEvalFn)g_cutsceneCallback_ad7598 != 0) {
        ((EndCharEvalFn)g_cutsceneCallback_ad7598)(owner, scene, character,
                                                   source, frame);
      }
      i32 tid = nu_current_thread_id;
      if (tid == 0 && NuCutSceneCharacterRelease != 0) {
        NuCutSceneCharacterRelease(character, source);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006cbe20
static void CutSceneReleaseInstanceCharacters(InstCutView *instance) {
  CutCharSys *system = instance->scene->character_system;
  CutCharInstSys *states = instance->character_instance;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    char *state = &states->characters[i * 0x18];
    if (*(void **)state != 0 && NuCutSceneCharacterRelease != 0) {
      NuCutSceneCharacterRelease(state, &system->characters[i * 0x64]);
    }
  }
}

#include <string.h>
struct Ani3CurveView {
  char pad0[0x2c];
  i16 *curve_types;
};
extern f64 g_unk00851018;

// FUNCTION: LEGOBATMAN 0x006cbe80
i32 PCCutAni3CurveInteger(Ani3CurveView *animation, f32 *values, i32 index) {
  if (animation->curve_types[index] != 10) {
    return (i32)(values[index] < 0.0f ? values[index] - g_unk00851018
                                      : values[index] + g_unk00851018);
  }
  i32 raw;
  memcpy(&raw, &values[index], sizeof(raw));
  return raw;
}

nuvec_s NuMtxGetScale(numtx_s *m);
void FUN_00691da0(numtx_s *m, nuvec_s *s);

// FUNCTION: LEGOBATMAN 0x006cbed0
void PCCutCharacterAni3(CUT_CHARACTER_ANIMATION *character, f32 frame,
                        NUMTX *matrix, i32 *visible, u32 *animation_index,
                        f32 *animation_rate, f32 *blend_time, f32 *start_frame,
                        i32 *layer_mask) {
  ANI3_HEADER *animation = character->animation;
  f32 *values = NuAnimCurveExtractAllNodeCurves_3(animation, 0, frame, NULL);
  u32 flags = animation->node_flags[0];
  NUVEC scale;
  CutAngVec3 angle;
  if (animation->curve_count > 6) {
    *visible = (i32)(values[6] < 0.0f ? values[6] - 0.5 : values[6] + 0.5);
  } else {
    *visible = character->flags & 1;
  }
  if (animation_index != NULL) {
    if (animation->curve_count > 7) {
      *(i32 *)animation_index =
          (i32)(values[7] < 0.0f ? values[7] - 0.5 : values[7] + 0.5);
    } else {
      *animation_index = character->animation_index;
    }
    if (start_frame != NULL) {
      if (*animation_index != 0 && *animation_index != 255) {
        if (animation->curve_count > 10) {
          *start_frame = values[10];
        } else {
          *start_frame = character->start_frame;
        }
      } else {
        *start_frame = 0.0f;
      }
    }
  } else if (start_frame != NULL) {
    *start_frame = 0.0f;
  }
  if (*visible == 0) {
    return;
  }
  if (layer_mask != NULL) {
    if (animation->curve_count > 11) {
      *layer_mask =
          PCCutAni3CurveInteger((Ani3CurveView *)animation, values, 11);
    } else {
      *layer_mask = -1;
    }
  }
  if (flags & 1) {
    angle.x = (i32)(values[3] * AIPathAngularScale);
    angle.y = (i32)(values[4] * AIPathAngularScale);
    angle.z = (i32)(values[5] * AIPathAngularScale);
    NuMtxSetRotateXYZUnk(matrix, &angle);
  } else {
    NuMtxSetIdentity(matrix);
  }
  scale = NuMtxGetScale(&character->base_matrix);
  FUN_00691da0(matrix, &scale);
  NuMtxTranslate(matrix, (NUVEC *)values);
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
  if (animation_rate != NULL) {
    if (animation->curve_count > 9) {
      *animation_rate = values[9];
    } else {
      *animation_rate = character->animation_rate;
    }
  }
  if (blend_time != NULL) {
    if (animation->curve_count > 8) {
      *blend_time = values[8];
    } else {
      *blend_time = character->blend_time;
    }
  }
}

// STUB: LEGOBATMAN 0x006cc110
void NuGCutCharAnimProcess(CUT_LOAD_CHARACTER *character, f32 frame,
                           NUMTX *matrix, i32 *visible, u32 *animation_index,
                           f32 *animation_rate, f32 *blend_time,
                           f32 *start_frame, i32 *layer_mask) {
  NUANIM_TIME2 time;
  DWA_CURVE_CELL *curves;
  i8 *types;
  i32 flags;
  NUVEC translation;
  nuvec_s scale;
  if (character->animation != NULL) {
    if ((character->animation->prefix.header.magic & 0xffffff00) ==
        0x414e4900) {
      PCCutCharacterAni3((CUT_CHARACTER_ANIMATION *)character, frame, matrix,
                         visible, animation_index, animation_rate, blend_time,
                         start_frame, layer_mask);
      return;
    }
    NuAnimData2CalcTime(&character->animation->prefix, frame, &time);
    curves = character->animation->prefix.curves;
    types = character->animation->prefix.curve_types;
    flags = character->animation->node_flags[0];
    if (character->animation->prefix.curve_count > 6) {
      f32 value = types[6] == 0
                      ? curves[6].constant
                      : NuAnimCurve2CalcValEx(&curves[6], &time, (types)[6]);
      *visible = (i32)value;
    } else {
      *visible = character->flags & 1;
    }
    if (animation_index != NULL) {
      if (character->animation->prefix.curve_count > 7) {
        f32 value = types[7] == 0
                        ? curves[7].constant
                        : NuAnimCurve2CalcValEx(&curves[7], &time, (types)[7]);
        if (value < 0.0f) {
          *animation_index = 255;
        } else {
          *animation_index = (i32)value;
        }
      } else {
        *animation_index = character->animation_index;
      }
      if (start_frame != NULL) {
        if (*animation_index == 0 || *animation_index == 255) {
          *start_frame = 0.0f;
        } else if (character->animation->prefix.curve_count > 10) {
          f32 value = types[10] == 0 ? curves[10].constant
                                     : NuAnimCurve2CalcValEx(&curves[10], &time,
                                                             (types)[10]);
          *start_frame = value;
        } else {
          *start_frame = character->start_frame;
        }
      }
    } else if (start_frame != NULL) {
      *start_frame = 0.0f;
    }
    if (*visible == 0) {
      return;
    }
    if (layer_mask != NULL) {
      if (character->animation->prefix.curve_count > 11) {
        f32 value = types[11] == 0 ? curves[11].constant
                                   : NuAnimCurve2CalcValEx(&curves[11], &time,
                                                           (types)[11]);
        *layer_mask = (i32)value;
      } else {
        *layer_mask = -1;
      }
    }
    if (flags & 1) {
      CutAngVec3 angle;
      NUVEC rotation;
      rotation.x = types[3] == 0
                       ? curves[3].constant
                       : NuAnimCurve2CalcValEx(&curves[3], &time, (types)[3]);
      rotation.y = types[4] == 0
                       ? curves[4].constant
                       : NuAnimCurve2CalcValEx(&curves[4], &time, (types)[4]);
      rotation.z = types[5] == 0
                       ? curves[5].constant
                       : NuAnimCurve2CalcValEx(&curves[5], &time, (types)[5]);
      angle.x = (i32)(rotation.x * AIPathAngularScale);
      angle.y = (i32)(rotation.y * AIPathAngularScale);
      angle.z = (i32)(rotation.z * AIPathAngularScale);
      NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
      NuMtxSetIdentity(matrix);
    }
    translation.x = types[0] == 0
                        ? curves[0].constant
                        : NuAnimCurve2CalcValEx(&curves[0], &time, (types)[0]);
    translation.y = types[1] == 0
                        ? curves[1].constant
                        : NuAnimCurve2CalcValEx(&curves[1], &time, (types)[1]);
    translation.z = types[2] == 0
                        ? curves[2].constant
                        : NuAnimCurve2CalcValEx(&curves[2], &time, (types)[2]);
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    scale = NuMtxGetScale(&character->matrix);
    NuMtxPreScale(matrix, &scale);
    if (animation_rate != NULL) {
      if (character->animation->prefix.curve_count > 9) {
        f32 value = types[9] == 0
                        ? curves[9].constant
                        : NuAnimCurve2CalcValEx(&curves[9], &time, (types)[9]);
        *animation_rate = value;
      } else {
        *animation_rate = character->animation_rate;
      }
    }
    if (blend_time != NULL) {
      if (character->animation->prefix.curve_count > 8) {
        f32 value = types[8] == 0
                        ? curves[8].constant
                        : NuAnimCurve2CalcValEx(&curves[8], &time, (types)[8]);
        *blend_time = value;
      } else {
        *blend_time = character->blend_time;
      }
    }
  } else {
    *visible = character->flags & 1;
    if (animation_index != NULL) {
      *animation_index = character->animation_index;
    }
    *matrix = character->matrix;
    if (animation_rate != NULL) {
      *animation_rate = character->animation_rate;
    }
    if (blend_time != NULL) {
      *blend_time = character->blend_time;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006cc620
void GCutsceneSetCallback_ad7590(GCutsceneItemCallback fn) {
  g_cutsceneCallback_ad7590 = fn;
}

// FUNCTION: LEGOBATMAN 0x006cc630
void GCutsceneSetCallback_ad7598(GCutsceneCallback fn) {
  g_cutsceneCallback_ad7598 = fn;
}

// FUNCTION: LEGOBATMAN 0x006cc650
void GCutsceneSetCallback_ad759c(GCutsceneCallback fn) {
  g_cutsceneCallback_ad759c = fn;
}

// FUNCTION: LEGOBATMAN 0x006cc670
void GCutsceneSetCallback_ad75a4(GCutsceneCallback fn) {
  g_cutsceneCallback_ad75a4 = fn;
}

// FUNCTION: LEGOBATMAN 0x006cc680
void GCutsceneSetCallback_ad75a8(GCutsceneCallback fn) {
  g_cutsceneCallback_ad75a8 = fn;
}

// FUNCTION: LEGOBATMAN 0x006cc6e0
void GCutsceneSetCallback_ad75b4(GCutsceneCallback fn) {
  g_cutsceneCallback_ad75b4 = fn;
}

// FUNCTION: LEGOBATMAN 0x006cc6f0
static void CutTriggerFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta) {
  CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
  i32 i;
  if (system != NULL) {
    system = (CUT_LOAD_TRIGGER_SYSTEM *)((u32)system + string_delta);
    scene->trigger_system = system;
    system->events =
        system->events
            ? (CUT_LOAD_TRIGGER_EVENT *)((u32)system->events + string_delta)
            : NULL;
    if (system->events != NULL) {
      for (i = 0; i < system->count; ++i) {
        CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
        event->name =
            event->name ? (char *)((u32)event->name + string_delta) : NULL;
        event->state_animation = (STATE_ANIM *)StateAnimFixPtrs(
            (CutRigState *)event->state_animation, string_delta);
      }
    }
  }
}
void Unk_KeepCutTriggerFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta) {
  CutTriggerFixPtrs(scene, string_delta);
}

struct TfEvent {
  i16 index;
  i16 pad2;
  char *name;
  i32 pad8;
};
struct TfSys {
  i32 count;
  TfEvent *events;
};
struct TfScene {
  char pad0[0x24];
  TfSys *trigger_system;
};
struct TfEntry {
  char *name;
  char pad[0x30];
};
struct TfOwner {
  char pad0[8];
  i32 count;
  TfEntry *entries;
};
void Unk_006c8d20(char *name);

// STUB: LEGOBATMAN 0x006cc760
static void CutSceneTriggerFixUp(CUT_SCENE_LOAD *scene,
                                 CUT_LOAD_TRIGGER_OWNER *owner) {
  i32 j;
  CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
    for (j = 0; j < owner->count; ++j) {
      event->index = -1;
      if (NuStrICmp(event->name, owner->entries[j].name) == 0) {
        event->index = (i16)j;
        break;
      }
    }
    if (event->index == -1) {
      Unk_006c8d20(event->name);
    }
  }
}
void Unk_KeepCutSceneTriggerFixUp(CUT_SCENE_LOAD *scene,
                                  CUT_LOAD_TRIGGER_OWNER *owner) {
  CutSceneTriggerFixUp(scene, owner);
}

struct TfOwnerStates {
  char pad0[0xc];
  char *trigger_states;
};
struct TfInst {
  TfOwnerStates *owner;
  u8 *states;
};
struct TfInstance {
  char pad0[0x58];
  TfScene *scene;
  char pad1[0xac - 0x5c];
  TfInst *trigger_instance;
};
struct TfAnim;
i32 StateAnimEvaluate(TfAnim *a, u8 *idx, u8 *value, f32 t);

struct Unk006cc7f0Alloc {
  void *Alloc(i32 size, i32 flags, const char *file, i32 line);
};
extern Unk006cc7f0Alloc *g_Unk00ad7584;
extern "C" void *memset(void *, int, unsigned int);
struct Unk006cc7f0Cnt {
  char pad0[0x24];
  i32 *count;
};
struct Unk006cc7f0Out {
  i32 a;
  void *b;
};

// STUB: LEGOBATMAN 0x006cc7f0
static Unk006cc7f0Out *Unk006cc7f0(Unk006cc7f0Cnt *self, u8 **arena, i32 a) {
  i32 n = *self->count;
  Unk006cc7f0Out *o;
  if (arena) {
    o = (Unk006cc7f0Out *)(((u32)*arena + 0xf) & 0xfffffff0);
    *arena = (u8 *)o + 8;
    o->b = 0;
    o->a = a;
    o->b = *arena;
    *arena += n * 4;
    memset(o->b, 0, n * 4);
    return o;
  }
  o = (Unk006cc7f0Out *)g_Unk00ad7584->Alloc(8, 1, __FILE__, 0x18e3);
  o->a = a;
  o->b = g_Unk00ad7584->Alloc(n * 4, 1, __FILE__, 0x18e5);
  return o;
}
Unk006cc7f0Out *Unk_KeepUnk006cc7f0(Unk006cc7f0Cnt *self, u8 **arena, i32 a) {
  return Unk006cc7f0(self, arena, a);
}

// FUNCTION: LEGOBATMAN 0x006cc930
static void CutSceneTriggerSysReset(TfInstance *instance) {
  TfInst *states = instance->trigger_instance;
  TfSys *system = instance->scene->trigger_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    TfEvent *event = &system->events[i];
    u8 value;
    u8 *state = &states->states[i * 4];
    *state = 0;
    if (StateAnimEvaluate(*(TfAnim **)((char *)event + 8), state, &value,
                          1.0f) != 0) {
      if (value != 0) {
        states->owner->trigger_states[event->index * 4 + 2] |= 1;
      } else {
        states->owner->trigger_states[event->index * 4 + 2] &= ~1;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006cc880
static void CutSceneTriggerSysUpdate(INSTNUGCUTSCENE *instance, f32 frame) {
  CUT_LOAD_TRIGGER_INSTANCE *states = instance->trigger_instance;
  CUT_LOAD_TRIGGER_SYSTEM *system = instance->scene->trigger_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
    u8 value;
    if (event->state_animation != NULL) {
      CUT_LOAD_TRIGGER_STATE *state = &states->states[i];
      if (StateAnimEvaluate((TfAnim *)event->state_animation,
                            &state->state_index, &value, frame) != 0) {
        if (value != 0) {
          states->owner->trigger_states[event->index].flags |= 1;
        } else {
          states->owner->trigger_states[event->index].flags &= ~1;
        }
      }
    }
  }
}
void Unk_KeepCutSceneTriggerSysUpdate(INSTNUGCUTSCENE *instance, f32 frame) {
  CutSceneTriggerSysUpdate(instance, frame);
}

// GLOBAL: LEGOBATMAN 0x00ad7500
extern CUT_CLEANUP_ENTRY *g_Defrag_ad7500;
// GLOBAL: LEGOBATMAN 0x00ad7508
extern void *g_Defrag_ad7508;
// GLOBAL: LEGOBATMAN 0x00ad7524
extern void *g_Defrag_ad7524;
// GLOBAL: LEGOBATMAN 0x00ad7528
extern void *g_Defrag_ad7528;
// GLOBAL: LEGOBATMAN 0x00ad752c
extern void *g_Defrag_ad752c;
// GLOBAL: LEGOBATMAN 0x00ad7530
extern INSTNUGCUTSCENE *(*g_Defrag_ad7530)(void *);
// GLOBAL: LEGOBATMAN 0x00ad75d8
extern i32 g_Defrag_ad75d8;
void FUN_006f5b20(i32 a, i32 b, void *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

// FUNCTION: LEGOBATMAN 0x006ccbc0
void DisplayCutSceneMemory(void) {
  CUT_CLEANUP_ENTRY *entry;
  CUT_CLEANUP_ENTRY *end;
  INSTNUGCUTSCENE *instance;
  CUT_SCENE_LOAD *scene;
  f32 scale;
  f32 start_x;
  f32 end_x;
  if (g_Defrag_ad7508 == NULL || g_Defrag_ad75d8 == 0 ||
      g_Defrag_ad7528 == NULL) {
    return;
  }
  NuPrimPushCoordSystemInline(0);
  FUN_006f5b20(16, 5, NULL);
  if (g_Defrag_ad752c == NULL) {
    scale = 580.0 / (f32)((u32)g_Defrag_ad7508 - (u32)g_Defrag_ad7528);
    NuPrim2DAddCLR(0x40000080);
    NuPrim2DAddXYZ(30.0f, 206.0f, 0.0f);
    NuPrim2DAddCLR(0x40000080);
    NuPrim2DAddXYZ(610.0f, 210.0f, 0.0f);
    end = g_Defrag_ad7500 + g_Defrag_ad75d8;
    for (entry = g_Defrag_ad7500; entry < end; ++entry) {
      if ((entry->flags & 4) == 0) {
        continue;
      }
      instance = g_Defrag_ad7530(entry->handle);
      scene = instance->scene;
      start_x = ((u32)scene - (u32)g_Defrag_ad7528) * scale;
      end_x = ((u32)scene + scene->loaded_size - (u32)g_Defrag_ad7528) * scale;
      NuPrim2DAddCLR(0x40008080);
      start_x = (f32)(start_x + 30.0);
      NuPrim2DAddXYZ(start_x, 206.0f, 0.0f);
      NuPrim2DAddCLR(0x40008080);
      end_x = (f32)(end_x + 30.0);
      NuPrim2DAddXYZ(end_x, 210.0f, 0.0f);
      start_x = ((u32)instance - (u32)g_Defrag_ad7528) * scale;
      end_x =
          ((u32)instance + instance->allocation_size - (u32)g_Defrag_ad7528) *
          scale;
      NuPrim2DAddCLR(0x40800080);
      start_x = (f32)(start_x + 30.0);
      NuPrim2DAddXYZ(start_x, 206.0f, 0.0f);
      NuPrim2DAddCLR(0x40800080);
      end_x = (f32)(end_x + 30.0);
      NuPrim2DAddXYZ(end_x, 210.0f, 0.0f);
    }
  } else {
    scale = 580.0 / (f32)((u32)g_Defrag_ad7508 - (u32)g_Defrag_ad7528);
    NuPrim2DAddCLR(0x40000080);
    NuPrim2DAddXYZ(30.0f, 206.0f, 0.0f);
    NuPrim2DAddCLR(0x40000080);
    NuPrim2DAddXYZ(610.0f, 208.0f, 0.0f);
    end = g_Defrag_ad7500 + g_Defrag_ad75d8;
    for (entry = g_Defrag_ad7500; entry < end; ++entry) {
      if ((entry->flags & 4) == 0) {
        continue;
      }
      instance = g_Defrag_ad7530(entry->handle);
      scene = instance->scene;
      start_x = ((u32)scene - (u32)g_Defrag_ad7528) * scale;
      end_x = ((u32)scene + scene->loaded_size - (u32)g_Defrag_ad7528) * scale;
      NuPrim2DAddCLR(0x40008080);
      start_x = (f32)(start_x + 30.0);
      NuPrim2DAddXYZ(start_x, 206.0f, 0.0f);
      NuPrim2DAddCLR(0x40008080);
      end_x = (f32)(end_x + 30.0);
      NuPrim2DAddXYZ(end_x, 208.0f, 0.0f);
    }
    scale = 580.0 / (f32)((u32)g_Defrag_ad7524 - (u32)g_Defrag_ad752c);
    NuPrim2DAddCLR(0x40000060);
    NuPrim2DAddXYZ(30.0f, 209.0f, 0.0f);
    NuPrim2DAddCLR(0x40000060);
    NuPrim2DAddXYZ(610.0f, 211.0f, 0.0f);
    for (entry = g_Defrag_ad7500; entry < end; ++entry) {
      if ((entry->flags & 4) == 0) {
        continue;
      }
      instance = g_Defrag_ad7530(entry->handle);
      start_x = ((u32)instance - (u32)g_Defrag_ad752c) * scale;
      end_x =
          ((u32)instance + instance->allocation_size - (u32)g_Defrag_ad752c) *
          scale;
      NuPrim2DAddCLR(0x40800080);
      start_x = (f32)(start_x + 30.0);
      NuPrim2DAddXYZ(start_x, 209.0f, 0.0f);
      NuPrim2DAddCLR(0x40800080);
      end_x = (f32)(end_x + 30.0);
      NuPrim2DAddXYZ(end_x, 211.0f, 0.0f);
    }
  }
  NuPrimFlushCount();
  NuPrimPopCoordSystemInline();
}

// FUNCTION: LEGOBATMAN 0x006cd190
void SetUnk029f400c(unsigned char a, unsigned char b) {
  g_unk_029f400c = a;
  g_unk_029f400d = b;
}

struct Unk006ce780Trigger {
  const char *name;
  unsigned char pad[0x34 - 4];
};

struct Unk006ce780Defs {
  unsigned char pad[8];
  int count;
  Unk006ce780Trigger *triggers;
};

struct Unk006ce780State {
  unsigned char b0, b1, b2, b3;
};

struct Unk006ce780 {
  unsigned char pad[8];
  Unk006ce780Defs *defs;
  Unk006ce780State *states;
};

void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
static f32 CutTriggerFabs(f32 f) {
  u32 b = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&b;
}

typedef struct nufpar_s {
  char pad0[0x910];
  char *word_buf;
} NUFPAR;

union CutVariPtr {
  u32 addr;
  char *char_ptr;
  void *void_ptr;
};
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
int sprintf(char *, const char *, ...);

static CUT_SCRIPT_NODE *CutScriptNodeAlloc(i32 type, CutVariPtr *buffer,
                                           CUT_SCRIPT_NODE *prev,
                                           CUT_SCRIPT_NODE **head) {
  CUT_SCRIPT_NODE *node = NULL;
  buffer->addr = (buffer->addr + 0xf) & ~0xfU;
  switch (type) {
  case CUTSCRIPT_START:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_PLAY:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_CHAIN:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_REPEAT:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_RESET:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_SET_TRIGGER_FLAG:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_RESET_TRIGGER:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_SET_VISIBILITY:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_IF_PARAM:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x18;
    memset(node, 0, 0x18);
    break;
  case CUTSCRIPT_SET_PARAM:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_IF_TRIGGER_PULLED:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x14;
    memset(node, 0, 0x14);
    break;
  case CUTSCRIPT_ENABLE_TRIGGER:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_PAUSE:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_UNPAUSE:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_APP_COMMAND:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  }
  node->type = type;
  if (prev != NULL) {
    prev->next = node;
  } else {
    *head = node;
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x006cd280
CUT_SCRIPT_NODE *CutScriptParseBlock(NUFPAR *fp, CutVariPtr *buffer,
                                     i32 unused) {
  CUT_SCRIPT_NODE *head = NULL;
  CUT_SCRIPT_NODE *prev = NULL;
  CUT_SCRIPT_NODE *node;
  while (NuFParGetLine(fp) != 0) {
    NuFParGetWord(fp);
    if (NuStrICmp(fp->word_buf, "ENDSCRIPT") == 0) {
      break;
    }
    if (NuStrICmp(fp->word_buf, "STARTCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_START, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "PLAYCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_PLAY, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      NuFParGetWord(fp);
      if (NuStrICmp(fp->word_buf, "forward") == 0) {
        node->b.value = 1;
      } else if (NuStrICmp(fp->word_buf, "backward") == 0) {
        node->b.value = 0;
      } else {
        ((void (*)(void))Unk_006c8d40)();
      }
    } else if (NuStrICmp(fp->word_buf, "CHAINCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_CHAIN, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      NuFParGetWord(fp);
      node->b.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->b.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "REPEATCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_REPEAT, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      node->b.value = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "RESETCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_RESET, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "PAUSECUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_PAUSE, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "UNPAUSECUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_UNPAUSE, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "SETTRIGGERFLAG") == 0) {
      node =
          CutScriptNodeAlloc(CUTSCRIPT_SET_TRIGGER_FLAG, buffer, prev, &head);
      prev = node;
      node->a.bytes[0] = (u8)NuFParGetInt(fp);
      NuFParGetWord(fp);
      node->b.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->b.name, fp->word_buf);
      NuFParGetWord(fp);
      node->a.bytes[1] = NuStrICmp(fp->word_buf, "ON") == 0;
    } else if (NuStrICmp(fp->word_buf, "RESETTRIGGER") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_RESET_TRIGGER, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "SETVISIBILITY") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_SET_VISIBILITY, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->b.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->b.name, fp->word_buf);
      NuFParGetWord(fp);
      node->a.bytes[0] = NuStrICmp(fp->word_buf, "ON") == 0;
    } else if (NuStrICmp(fp->word_buf, "IFPARAM") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_IF_PARAM, buffer, prev, &head);
      prev = node;
      node->a.param = NuFParGetInt(fp);
      node->b.value = NuFParGetInt(fp);
      node->c = CutScriptParseBlock(fp, buffer, unused);
      if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
        node->d = CutScriptParseBlock(fp, buffer, unused);
      }
    } else if (NuStrICmp(fp->word_buf, "SETPARAM") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_SET_PARAM, buffer, prev, &head);
      prev = node;
      node->a.param = NuFParGetInt(fp);
      node->b.value = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "IFTRIGGERPULLED") == 0) {
      node =
          CutScriptNodeAlloc(CUTSCRIPT_IF_TRIGGER_PULLED, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      node->b.block = CutScriptParseBlock(fp, buffer, unused);
      if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
        node->c = CutScriptParseBlock(fp, buffer, unused);
      }
    } else if (NuStrICmp(fp->word_buf, "IFTRIGGERNOTPULLED") == 0) {
      node =
          CutScriptNodeAlloc(CUTSCRIPT_IF_TRIGGER_PULLED, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      node->c = CutScriptParseBlock(fp, buffer, unused);
      if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
        node->b.block = CutScriptParseBlock(fp, buffer, unused);
      }
    } else if (NuStrICmp(fp->word_buf, "ENABLETRIGGER") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_ENABLE_TRIGGER, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
      break;
    } else if (NuStrICmp(fp->word_buf, "ENDIF") == 0) {
      break;
    } else if (NuStrICmp(fp->word_buf, "APPCOMMAND") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_APP_COMMAND, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      NuFParGetWord(fp);
      node->b.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->b.name, fp->word_buf);
    }
  }
  return head;
}
i32 NuFParGetWord(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x006cdc90
static CUT_SCRIPT *CutScriptRead(NUFPAR *fp, CutVariPtr *buffer, i32 unused) {
  CUT_SCRIPT *script;
  buffer->addr = (buffer->addr + 0xf) & ~0xfU;
  script = (CUT_SCRIPT *)buffer->void_ptr;
  buffer->addr += sizeof(CUT_SCRIPT);
  memset(script, 0, sizeof(CUT_SCRIPT));
  NuFParGetWord(fp);
  script->name = buffer->char_ptr;
  buffer->addr += strlen(fp->word_buf) + 1;
  sprintf(script->name, fp->word_buf);
  script->nodes = CutScriptParseBlock(fp, buffer, unused);
  return script;
}

CUT_SCRIPT *Unk_KeepCutScriptRead(NUFPAR *fp, CutVariPtr *buffer, i32 unused) {
  return CutScriptRead(fp, buffer, unused);
}

// FUNCTION: LEGOBATMAN 0x006ce030
// from saga-pc nu2api/cutscene_include.cpp
i32 CutTriggerEntryTestMtx(CUT_TRIGGER_ENTRY *entry, NUMTX *mtx, NUVEC *pos,
                           f32 radius) {
  NUMTX inverse;
  NUVEC delta;
  NUVEC local_pos;
  NUVEC extent;
  NUVEC centre;
  NUVEC box_pos;
  NUVEC box_extent;
  NUVEC base;
  CUT_TRIGGER_SHAPE *shape;
  CUT_TRIGGER_SPHERE *sphere;
  CUT_TRIGGER_BOX *box;
  CUT_TRIGGER_CYLINDER *cylinder;
  f32 dist;
  i32 i;
  delta.x = pos->x - mtx->m30;
  delta.y = pos->y - mtx->m31;
  delta.z = pos->z - mtx->m32;
  if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z >
      (entry->radius + radius) * (entry->radius + radius)) {
    return 0;
  }
  if ((entry->flags & 1) != 0) {
    NuMtxInvH(&inverse, mtx);
    NuVecMtxTransform(&local_pos, pos, &inverse);
    extent.x = extent.y = extent.z = radius;
    NuVecMtxTransform(&extent, &extent, &inverse);
    NuVecSub(&extent, &extent, &*(NUVEC *)&inverse.m30);
    extent.x = CutTriggerFabs(extent.x);
    extent.y = CutTriggerFabs(extent.y);
    extent.z = CutTriggerFabs(extent.z);
  }
  for (i = 0; i < entry->shape_count; ++i) {
    shape = &entry->shapes[i];
    switch (shape->type) {
    case 1:
      sphere = (CUT_TRIGGER_SPHERE *)shape->data;
      NuVecMtxTransform(&centre, &sphere->centre, mtx);
      dist = NuVecDistSqr(pos, &centre, &delta);
      if (dist < (sphere->radius + radius) * (sphere->radius + radius)) {
        return 1;
      }
      break;
    case 2:
      box = (CUT_TRIGGER_BOX *)shape->data;
      NuVecMtxTransform(&box_pos, &local_pos, &box->matrix);
      NuVecMtxTransform(&box_extent, &extent, &box->matrix);
      NuVecSub(&box_extent, &box_extent, &*(NUVEC *)&box->matrix.m30);
      box_extent.x = CutTriggerFabs(box_extent.x);
      box_extent.y = CutTriggerFabs(box_extent.y);
      box_extent.z = CutTriggerFabs(box_extent.z);
      if (box_pos.x - box_extent.x > box->max.x ||
          box_pos.x + box_extent.x < box->min.x ||
          box_pos.y - box_extent.y > box->max.y ||
          box_pos.y + box_extent.y < box->min.y ||
          box_pos.z - box_extent.z > box->max.z ||
          box_pos.z + box_extent.z < box->min.z) {
        break;
      }
      return 1;
    case 3:
      cylinder = (CUT_TRIGGER_CYLINDER *)shape->data;
      NuVecMtxTransform(&base, &cylinder->base, mtx);
      if (pos->y < base.y - radius ||
          pos->y > base.y + cylinder->height + radius) {
        break;
      }
      dist = (pos->x - base.x) * (pos->x - base.x) +
             (pos->z - base.z) * (pos->z - base.z);
      if (dist < (cylinder->radius + radius) * (cylinder->radius + radius)) {
        return 1;
      }
      break;
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x006ce380
i32 CutTriggerEntryTest(CUT_TRIGGER_ENTRY *entry, NUVEC *pos, f32 radius) {
  NUVEC extent;
  NUVEC local_pos;
  NUVEC box_extent;
  NUVEC delta;
  CUT_TRIGGER_SHAPE *shape;
  CUT_TRIGGER_SPHERE *sphere;
  CUT_TRIGGER_BOX *box;
  CUT_TRIGGER_CYLINDER *cylinder;
  f32 dist;
  i32 i;
  if (pos->x - radius > entry->max.x) {
    return 0;
  }
  if (pos->x + radius < entry->min.x) {
    return 0;
  }
  if (pos->y - radius > entry->max.y) {
    return 0;
  }
  if (pos->y + radius < entry->min.y) {
    return 0;
  }
  if (pos->z - radius > entry->max.z) {
    return 0;
  }
  if (pos->z + radius < entry->min.z) {
    return 0;
  }
  extent.x = extent.y = extent.z = radius;
  for (i = 0; i < entry->shape_count; ++i) {
    shape = &entry->shapes[i];
    switch (shape->type) {
    case 1:
      sphere = (CUT_TRIGGER_SPHERE *)shape->data;
      dist = NuVecDistSqr(pos, &sphere->centre, &delta);
      if (dist < (sphere->radius + radius) * (sphere->radius + radius)) {
        return 1;
      }
      break;
    case 2:
      box = (CUT_TRIGGER_BOX *)shape->data;
      NuVecMtxTransform(&local_pos, pos, &box->matrix);
      NuVecMtxTransform(&box_extent, &extent, &box->matrix);
      NuVecSub(&box_extent, &box_extent, (NUVEC *)&box->matrix.m30);
      box_extent.x = CutTriggerFabs(box_extent.x);
      box_extent.y = CutTriggerFabs(box_extent.y);
      box_extent.z = CutTriggerFabs(box_extent.z);
      if (local_pos.x - box_extent.x > box->max.x ||
          local_pos.x + box_extent.x < box->min.x ||
          local_pos.y - box_extent.y > box->max.y ||
          local_pos.y + box_extent.y < box->min.y ||
          local_pos.z - box_extent.z > box->max.z ||
          local_pos.z + box_extent.z < box->min.z) {
        break;
      }
      return 1;
    case 3:
      cylinder = (CUT_TRIGGER_CYLINDER *)shape->data;
      if (pos->y < cylinder->base.y - radius ||
          pos->y > cylinder->height + cylinder->base.y + radius) {
        break;
      }
      dist = (pos->x - cylinder->base.x) * (pos->x - cylinder->base.x) +
             (pos->z - cylinder->base.z) * (pos->z - cylinder->base.z);
      if (dist < (cylinder->radius + radius) * (cylinder->radius + radius)) {
        return 1;
      }
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ce780
void CutTriggerEnable(Unk006ce780 *cs, const char *name) {
  Unk006ce780Defs *d = cs->defs;
  int i;
  for (i = 0; i < d->count; i++) {
    if (NuStrICmp(d->triggers[i].name, name) == 0) {
      cs->states[i].b2 = 0xff;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ce7d0
int CutTriggerIsPulled(Unk006ce780 *cs, const char *name) {
  Unk006ce780Defs *d = cs->defs;
  int i;
  for (i = 0; i < d->count; i++) {
    if (NuStrICmp(d->triggers[i].name, name) == 0)
      return cs->states[i].b3 & 1;
  }
  return 0;
}

struct CutSceneFixView {
  char pad0[4];
  i32 string_delta;
  char pad8[4];
  char *strings;
  void *camera_system;
  void *rigid_system;
  void *character_system;
  void *locator_system;
  char *bounds;
  void *trigger_system;
};
void CutCameraFixPtrs(CutSceneFixView *scene, i32 string_delta, i32 mode);
void CutLocatorFixPtrs(CutSceneFixView *scene, i32 string_delta,
                       i32 relocation_delta, i32 mode);
void CutRigidFixPtrs(CutSceneFixView *scene, i32 string_delta,
                     i32 relocation_delta, i32 mode);
void CutCharacterFixPtrs(CutSceneFixView *scene, i32 string_delta,
                         i32 relocation_delta, i32 mode);
void CutTriggerFixPtrs(CutSceneFixView *scene, i32 string_delta);
// STUB: LEGOBATMAN 0x006ce900
void NuGCutSceneFixPtrs(CutSceneFixView *scene, i32 relocation_delta,
                        i32 mode) {
  scene->strings =
      scene->strings ? (char *)((u32)scene->strings + scene->string_delta) : 0;
  if (scene->camera_system != 0) {
    CutCameraFixPtrs(scene, relocation_delta, mode);
  }
  if (scene->locator_system != 0) {
    CutLocatorFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->rigid_system != 0) {
    CutRigidFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->character_system != 0) {
    CutCharacterFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->trigger_system != 0) {
    CutTriggerFixPtrs(scene, scene->string_delta);
  }
  scene->bounds =
      scene->bounds ? (char *)((u32)scene->bounds + scene->string_delta) : 0;
}

// Tail-calls the callback (jmp) with the argument written back to the slot.
// FUNCTION: LEGOBATMAN 0x006cecf0
void GCutsceneNotify_ad75a0(GCutscene *cs) {
  if (cs->field_18 != 0 && g_cutsceneCallback_ad75a0 != 0)
    g_cutsceneCallback_ad75a0(cs);
}

// Returns 1-based index of the entry with the given id, 0 if none.
// FUNCTION: LEGOBATMAN 0x006ca3c0
int FindUnk006ca3c0Entry(Unk006ca3c0 *o, int id) {
  int i = 0;
  if (o->entryCount > 0) {
    Unk006ca3c0Entry *e = o->entries;
    do {
      i++;
      if (e->id == id)
        return i;
      e++;
    } while (i < o->entryCount);
  }
  return 0;
}

// Returns 1-based index of the item with the given type byte, 0 if none.
// FUNCTION: LEGOBATMAN 0x006ca380
int FindUnk006ca380Item(Unk006ca380 *o, int type) {
  int i = 0;
  if (o->itemCount > 0) {
    Unk006ca380Item **p = o->items;
    do {
      i++;
      if ((*p)->type == type)
        return i;
      p++;
    } while (i < o->itemCount);
  }
  return 0;
}

// Original hoists the ebx/ebp arg loads above the g_cb test; every shape
// tried sinks them below it. Static twin with cs in ebx: 0x006cbcd0 (its
// callers past 0x006d1000 prove gcutscn.cpp extends at least that far).
// STUB: LEGOBATMAN 0x006cbd20
void GCutsceneFireItemCallback(GCutscene *cs, float t, void *user) {
  if (g_cutsceneCallback_ad7590) {
    GCutsceneSeq *seq = cs->data->seq18;
    for (int i = 0; i < seq->count; i++)
      g_cutsceneCallback_ad7590(i, cs, t, user);
  }
}

// Sets or clears bit (bit - 1) of flags2 on the entry whose item is named key.
// FUNCTION: LEGOBATMAN 0x006ce710
void SetUnk006ce710Flag(Unk006ce710 *o, const char *key, int bit, int set) {
  Unk006ce710Table *t = o->table;
  for (int i = 0; i < t->count; i++) {
    if (StrCaseCmp_006dc3a0(t->items[i].name, key) == 0) {
      unsigned char m = (unsigned char)(1 << (bit - 1));
      if (set)
        o->entries[i].flags2 |= m;
      else
        o->entries[i].flags2 &= ~m;
      return;
    }
  }
}

// Returns a pointer to flags3 of the matched entry; falls off the end if none.
// FUNCTION: LEGOBATMAN 0x006ce890
unsigned char *ResetUnk006ce710Entry(Unk006ce710 *o, const char *key) {
  if (o) {
    Unk006ce710Table *t = o->table;
    for (int i = 0; i < t->count; i++) {
      if (StrCaseCmp_006dc3a0(t->items[i].name, key) == 0) {
        o->entries[i].flags2 = t->items[i].value_a;
        unsigned char *p = &o->entries[i].flags3;
        *p &= ~1;
        return p;
      }
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gcutscn(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_gcutscn(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

extern unsigned char CutSceneCameraCTRL;

#pragma warning(suppress : 4100)
struct CutSceneView_ced80 {
  char pad0[0x14];
  void *rigid_system;
};
void CutSceneRigidFixUpExtra(void *scene, void *gscene);

struct CutFixView {
  i32 version;
  char pad4[0x10];
  void *rigid_system;
  void *character_system;
  void *locator_system;
  char pad20[4];
  TfSys *trigger_system;
  char pad28[0x1c];
  void *scene;
  void *extra_scene;
};
// (CutSceneRigidFixUp defined above)
void CutSceneLocatorFixUp(void *scene, i32 page);

// FUNCTION: LEGOBATMAN 0x006ced10
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra_scene, i32 page) {
  CutFixView *scene = (CutFixView *)asset;
  if (scene != 0) {
    if (scene->version >= 2) {
      scene->scene = gscene;
      scene->extra_scene = extra_scene;
    }
    if (scene->rigid_system != 0) {
      CutSceneRigidFixUp((RfScene *)scene, gscene);
    }
    if (scene->character_system != 0) {
      if (g_cutsceneCallback_ad759c != 0) {
        g_cutsceneCallback_ad759c(scene);
      }
    }
    if (scene->locator_system != 0) {
      CutSceneLocatorFixUp(scene, page);
    }
    if (scene->trigger_system != 0 && extra_scene != NULL) {
      CutSceneTriggerFixUp((CUT_SCENE_LOAD *)scene,
                           (CUT_LOAD_TRIGGER_OWNER *)extra_scene);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ced80
void NuGCutSceneFixUpExtra(void *asset, NUGSCN *gscene) {
  CUT_SCENE_LOAD *scene = (CUT_SCENE_LOAD *)asset;
  if (scene != NULL && scene->rigid_system != NULL) {
    CutSceneRigidFixUpExtra(gscene, scene);
  }
}

// FUNCTION: LEGOBATMAN 0x006cf080
void instNuGCutSceneStop(InstCutView *owner) {
  InstCutView *instance = owner;
  instance->flags_88 &= ~0x1006U;
  if (instance->character_instance != 0) {
    CutSceneReleaseInstanceCharacters(instance);
  }
  if (instance->camera_instance != 0 &&
      instance->camera_instance->camera_index >= 0) {
    CutSceneCameraCTRL = 0;
  }
}

void instNuGCutSceneStart(INSTNUGCUTSCENE *);

struct Unk6cf0c0Hdr {
  char pad0[9];
  char f9;
};
struct Unk6cf0c0 {
  char pad0[0x58];
  i32 f58;
  i32 f5c;
  char pad1[0x88 - 0x60];
  u32 f88;
  u32 f8c;
  f32 f90;
  f32 f94;
  f32 f98;
  Unk6cf0c0Hdr *f9c;
  i32 fa0;
  i32 fa4;
  i32 fa8;
  i32 fac;
  i32 fb0;
  i32 fb4;
};

// FUNCTION: LEGOBATMAN 0x006cf0c0
void Unk_006cf0c0(Unk6cf0c0 *p) {
  if (p) {
    p->f88 &= 0xffffeff8;
    p->f8c &= 0xffffefbf;
    p->f90 = 1.0f;
    p->f94 = 1.0f;
    p->fb0 = 0;
    p->fb4 = 0;
    if (p->f98 < 0.0f) {
      p->f98 = -p->f98;
    }
    p->f58 = p->f5c;
    if (p->fa0) {
      FUN_006cb840((Unk6cb840 *)p);
    }
    if (p->fa8) {
      CutSceneLocatorSysReset((INSTNUGCUTSCENE *)p);
    }
    if (p->fac) {
      CutSceneTriggerSysReset((TfInstance *)p);
    }
    if (p->fa4 && g_cutsceneCallback_ad75a4) {
      g_cutsceneCallback_ad75a4(p);
    }
    Unk6cf0c0Hdr *h = p->f9c;
    if (h && h->f9 >= 0) {
      g_Unk00ad7555 = 0;
    }
  }
}

static void CutCameraSysStart(CUT_LOAD_CAMERA_INSTANCE *state,
                              CUT_LOAD_CAMERA_SYSTEM *system) {
  u32 i;
  state->state_index = 0;
  state->camera_index = system->starting_camera;
  state->next_target_index = 0;
  for (i = 0; i < (u32)system->count; ++i) {
    CUT_LOAD_CAMERA_STATE *camera_state = &state->states[i];
    camera_state->flags &= ~2;
    camera_state->event_index = 0;
  }
}

static void CutTriggerSysStart(INSTNUGCUTSCENE *instance) {
  CUT_LOAD_TRIGGER_INSTANCE *states = instance->trigger_instance;
  CUT_LOAD_TRIGGER_SYSTEM *system = instance->scene->trigger_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    states->states[i].state_index = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006cf190
void instNuGCutSceneStart(INSTNUGCUTSCENE *instance) {
  instance->current_frame = 1.0f;
  instance->render_frame = 1.0f;
  instance->flags_8c &= ~0x1000;
  instance->flags_88 = (instance->flags_88 & ~0x1001U) | 2;
  if (instance->rate < 0.0f) {
    instance->rate = -instance->rate;
  }
  if (instance->camera_instance != NULL) {
    CutCameraSysStart(instance->camera_instance,
                      instance->scene->camera_system);
  }
  if (instance->rigid_instance != NULL) {
    CutSceneRigidSysStart(instance->rigid_instance,
                          instance->scene->rigid_system);
  }
  if (instance->locator_instance != NULL) {
    CutSceneLocatorSysStart((Unk006ca670 *)instance->scene->locator_system,
                            (Unk006ca670Out *)instance->locator_instance);
  }
  if (instance->trigger_instance != NULL) {
    CutTriggerSysStart(instance);
  }
  if (instance->skip_countdown != 0 && instance->stream_index == 0) {
    instance->flags_88 |= 0x40000000;
    instance->flags_8c = (instance->flags_8c & ~5U) | 0xa;
  }
}

// FUNCTION: LEGOBATMAN 0x006cf2a0
void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward) {
  if ((instance->flags_88 & 2) != 0) {
    if (forward != 0) {
      if (instance->rate < 0.0f) {
        instance->rate = -instance->rate;
      }
    } else if (instance->rate > 0.0f) {
      instance->rate = -instance->rate;
    }
  } else if ((instance->flags_88 & 0x1000) != 0) {
    if (forward == 0) {
      instance->flags_88 = (instance->flags_88 & ~0x1000) | 2;
      instance->current_frame = (f32)(instance->scene->duration - 1.0);
      if (instance->rate > 0.0f) {
        instance->rate = -instance->rate;
      }
    }
  } else if (forward != 0) {
    if (instance->rate < 0.0f) {
      instance->rate = -instance->rate;
    }
    instNuGCutSceneStart(instance);
  }
}

struct CsNode;
struct CsNode {
  CsNode *next;
  i32 type;
  union {
    char *name;
    i8 bytes[2];
    i32 param;
  } a;
  union {
    char *name;
    i32 value;
    CsNode *block;
  } b;
  CsNode *c;
  CsNode *d;
};
struct CsSet {
  char pad0[0x18];
  i8 params[32];
};
struct CsAppCommand {
  char *name;
  void (*fn)(char *);
};
struct CsInstance {
  char pad0[0x58];
  void *scene;
  char pad5c[0x88 - 0x5c];
  u32 flags_88;
  char pad8c[0xb0 - 0x8c];
  CsInstance *chained_instance;
};
struct CsSpecialInst {
  char pad0[0x44];
  u32 flags;
};
struct CsSpecial {
  char pad0[0x40];
  CsSpecialInst *instance;
};
struct CsHandle {
  void *scene;
  CsSpecial *special;
  void *display_special;
};
extern CsAppCommand *g_unk00ad75dc;
CsInstance *instNuGCutSceneFindActive(char *name);
void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward);

struct Unk6cf6b0Scene {
  char pad0[8];
  f32 f8;
  char pad1[0x2c - 0xc];
  i32 f2c;
  char pad2[0x40 - 0x30];
  u8 f40;
};
struct Unk6cf6b0 {
  char pad0[0x58];
  Unk6cf6b0Scene *f58;
  Unk6cf6b0Scene *f5c;
  char pad1[0x88 - 0x60];
  u32 f88;
  u32 f8c;
  f32 f90;
  char pad94[4];
  f32 f98;
  char pad9c[0xbc - 0x9c];
  void *fbc[2];
  char pad_c4[0xdf - 0xc4];
  u8 fdf;
  char pade0[0xec - 0xe0];
  void *fec;
};
extern i32 g_Unk0099f174;
extern Unk6cf6b0 *g_Unk00ad7578;
void Unk_006c8d50(i32 arg);
void copyAnims(void *target, void *source);
void CutSceneSwapStreamAsset(void *instance);

// STUB: LEGOBATMAN 0x006cf6b0
static void Unk_006cf6b0(Unk6cf6b0 *p, f32 dt) {
  u8 cur = p->fdf;
  if (cur == p->f5c->f40) {
    p->f90 = (f32)(p->f58->f8 - 1.0);
  }
  p->f90 = p->f90 - p->f98 * dt;
  if (g_Unk00ad7578 != 0)
    return;
  if (cur == (u32)p->f5c->f40 - 1) {
    p->fdf = p->f58->f40 - 1;
    if (p->f88 & 0x10000000) {
      p->fec = p->fbc[0];
    } else {
      p->fec = p->fbc[1];
    }
    g_Unk00ad7578 = p;
    return;
  }
  if (p->f8c & 0x80) {
    Unk_006c8d50(p->f58->f2c);
  } else if (p->fec) {
    Unk_006c8d50(p->f58->f2c);
  } else {
    if (p->f88 & 0x10000000) {
      p->f88 &= 0xefffffff;
      p->fec = p->fbc[1];
    } else {
      p->f88 |= 0x10000000;
      p->fec = p->fbc[0];
    }
    Unk_006c8d50(p->f58->f2c);
  }
  if (g_Unk0099f174 < 2) {
    copyAnims(p->f58, p->fbc[(p->f88 << 3) >> 31 & 1]);
  } else {
    CutSceneSwapStreamAsset(p);
  }
  p->fdf = p->f58->f40;
  instNuGCutSceneStart((INSTNUGCUTSCENE *)p);
  p->f90 = (f32)(p->f58->f8 - 1.0);
}
void Unk_KeepUnk_006cf6b0(Unk6cf6b0 *p, f32 dt) { Unk_006cf6b0(p, dt); }

struct CutNUMTL {
  char pad0[0x74];
  i16 texture_id; // 0x74
  char pad76[0xa];
  f32 delta_u; // 0x80
  f32 delta_v; // 0x84
};
typedef struct CutNUMTL NUMTL;
typedef struct nuhgobj_texture_anim_s { // size 0x20
  char *name;                           // 0x00
  u32 unknown_04;                       // 0x04
  i16 *frames;                          // 0x08
  i16 frame_count;                      // 0x0c
  i16 unknown_0e;                       // 0x0e
  NUMTL *material;                      // 0x10
  u8 unknown_14[12];                    // 0x14
} CUT_HGOBJ_TEXTURE_ANIM;
struct NUHGOBJ_EVAL {
  u8 unknown_0[0xc];                // 0x00
  NUMTL **materials;                // 0x0c
  u8 unknown_10[0x64 - 0x10];       // 0x10
  CUT_HGOBJ_TEXTURE_ANIM *textures; // 0x64
};
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, struct ANI3_HEADER *animation,
                      f32 time, i32 flags, void *overrides, NUMTX *joints);
void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);
f32 NuVecNorm(NUVEC *out, NUVEC *v);
void NuMtlUpdate(NUMTL *mtl);

// STUB: LEGOBATMAN 0x006cfdf0
static void CutSceneLocatorLookAtUpdate(CUT_LOAD_LOCATOR *locator,
                                        CUT_LOAD_LOCATOR_INSTANCE *instance,
                                        f32 frame, NUMTX *parent,
                                        INSTNUGCUTSCENE *owner) {
  CUT_LOOKAT_STATE *state;
  NUHGOBJ_EVAL *hierarchy;
  NUMTL *eye_material;
  CUT_LOAD_CHARACTER *character;
  CUT_LOAD_CHARACTER_INSTANCE *character_instance;
  CUT_HGOBJ_TEXTURE_ANIM *texture;
  NUMTL *material;
  NUMTX locator_matrix;
  NUMTX character_matrix;
  NUMTX joint_offset;
  NUMTX joint_world;
  NUMTX inverse;
  NUMTX joints[256];
  NUVEC4 direction;
  NUVEC4 local_direction;
  f32 *values;
  f32 x = 0.0f;
  f32 y = 0.0f;
  f32 amount;
  f32 limit;
  f32 dx;
  f32 dy;
  i32 visible;
  i32 first;
  i32 second;
  i32 minimum_frame = 0;
  i32 selected_frame;
  u32 animation_index;
  f32 animation_rate;
  f32 blend;
  f32 start;
  i32 layers;
  i32 magic = locator->animation->prefix.header.magic;
  if ((magic & 0xffffff00) != 0x414e4900) {
    return;
  }
  state = (CUT_LOOKAT_STATE *)instance->effect.index;
  instGetLookAtLocatorInfo((LkInstance *)owner, (LkState *)state);
  if (state->character == 0 || state->hierarchy == NULL) {
    return;
  }
  hierarchy = state->hierarchy;
  values = NuGCutLocatorCalcMtx(locator, frame, &locator_matrix, NULL);
  if ((locator->flags & CUTLOC_PIVOT) != 0) {
    NuMtxPreTranslate(&locator_matrix, &locator->pivot);
  }
  if (parent != NULL) {
    NuMtxMul(&locator_matrix, &locator_matrix, parent);
  }
  first = (i32)(values[3] < 0.0f ? (f64)values[3] - 0.5 : (f64)values[3] + 0.5);
  second =
      (i32)(values[4] < 0.0f ? (f64)values[4] - 0.5 : (f64)values[4] + 0.5);
  if (state->secondary_material != 0) {
    if (first != 0) {
      character =
          &owner->scene->character_system->characters[state->character - 1];
      character_instance =
          &owner->character_instance->characters[state->character - 1];
      NuGCutCharAnimProcess(character, character_instance->frame_a,
                            &character_matrix, &visible, &animation_index,
                            &animation_rate, &blend, &start, &layers);
      if (visible == 0) {
        return;
      }
      NuHGobjEvalAnim2(hierarchy, character->face_animation,
                       character_instance->frame_a, 0, NULL, joints);
      CutGetJointOverrideMatrix((HgObjView *)hierarchy, state->joint - 1,
                                &joint_offset);
      NuMtxMulVU0(&joint_world, &joint_offset, &joints[state->joint - 1]);
      NuMtxMulVU0(&joint_world, &joint_world, &character_matrix);
      direction.x = joint_world.m30 - locator_matrix.m30;
      direction.y = joint_world.m31 - locator_matrix.m31;
      direction.z = joint_world.m32 - locator_matrix.m32;
      direction.w = 0.0f;
      NuMtxTransposeR(&inverse, &joint_world);
      NuVec4MtxRotateVU0(&local_direction, &direction, &inverse);
      NuVecNorm((NUVEC *)&local_direction, (NUVEC *)&local_direction);
      if ((f64)local_direction.z > 0.10000000149011612) {
        x = local_direction.x * 0.5;
        y = local_direction.y * 0.5;
      }
    }
    eye_material = hierarchy->materials[state->secondary_material - 1];
    if ((f64)x > 0.23999999463558197) {
      x = 0.24f;
    }
    if ((f64)x < -0.23999999463558197) {
      x = -0.24f;
    }
    {
      u32 abs_bits = *(u32 *)&x & 0x7fffffff;
      amount = *(f32 *)&abs_bits;
    }
    selected_frame = (i32)(((f64)amount / -0.23999999463558197) * 8192.0);
    limit =
        (f32)(((f64)NuSinApprox(0x4000 - selected_frame) - 0.699999988079071) *
              0.18000000715255737 / 0.30000001192092896);
    if (y > limit) {
      y = limit;
    }
    if (y < -limit) {
      y = -limit;
    }
    dx = (f32)(((f64)x - eye_material->delta_u) * 0.125);
    eye_material->delta_u += dx;
    dy = (f32)((-(f64)y - eye_material->delta_v) * 0.125);
    eye_material->delta_v += dy;
    if (eye_material->delta_v < -0.15f) {
      minimum_frame = 1;
    }
  }
  if (state->texture == 0) {
    return;
  }
  if (second != 0) {
    state->blend = owner->elapsed * 30.0 + state->blend;
    if (state->blend > 3.0f) {
      state->blend = 3.0f;
    }
  } else {
    state->blend = state->blend - owner->elapsed * 10.0;
    if (state->blend < 0.0f) {
      state->blend = 0.0f;
    }
  }
  // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds the blend to the
  // nearest frame.
  selected_frame = (i32)((f64)state->blend + 0.5);
  if (selected_frame < minimum_frame) {
    selected_frame = minimum_frame;
  }
  material = hierarchy->materials[state->material - 1];
  texture = &hierarchy->textures[state->texture - 1];
  if (selected_frame < texture->frame_count) {
    material->texture_id = texture->frames[selected_frame];
    NuMtlUpdate(material);
  }
}

void Unk_KeepCutSceneLocatorLookAtUpdate(CUT_LOAD_LOCATOR_INSTANCE *instance,
                                         CUT_LOAD_LOCATOR *locator, f32 frame,
                                         NUMTX *parent,
                                         INSTNUGCUTSCENE *owner) {
  CutSceneLocatorLookAtUpdate(locator, instance, frame, parent, owner);
}

// STUB: LEGOBATMAN 0x006d0330
#define CS_DIAG(...) ((void (*)(...))Unk_006c8d40)(__VA_ARGS__)

void CutScriptExecute(CsNode *node, void *scene, CsSet *set) {
  CsInstance *instance;

  CsHandle special;
  CsAppCommand *command;
  i32 count;
  i32 done;
  for (; node != NULL; node = node->next) {
    done = 0;
    switch (node->type) {
    case 0:
      instance = instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        instNuGCutSceneStart((INSTNUGCUTSCENE *)instance);
        done = 1;
      }
      CS_DIAG(node->a.name);
      break;
    case 1:
      instance = instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        instNuGCutScenePlay((INSTNUGCUTSCENE *)instance, node->b.value);
        done = 1;
      }
      if (node->b.value != 0) {
        CS_DIAG(node->a.name);
      } else {
        CS_DIAG(node->a.name);
      }
      break;
    case 2: {
      instance = instNuGCutSceneFindActive(node->a.name);
      CsInstance *chain = instNuGCutSceneFindActive(node->b.name);
      if (instance != NULL && chain != NULL) {
        if (instance->scene == NULL) {
          ((void (*)(void))Unk_006c8d20)();
        }
        instance->chained_instance = chain;
        done = 1;
      }
      CS_DIAG(node->a.name, node->b.name);
      break;
    }
    case 3:
      instance = instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        count = node->b.value;
        if (count > 31) {
          CS_DIAG(count);
          count = 31;
        }
        instance->flags_88 ^= ((count << 13) ^ instance->flags_88) & 0x3e000;
        done = 1;
      }
      CS_DIAG(node->a.name, node->b.value);
      break;
    case 4:
      instance = instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        Unk_006cf0c0((Unk6cf0c0 *)instance);
        done = 1;
      }
      CS_DIAG(node->a.name);
      break;
    case 5:
      if (set != NULL) {
        SetUnk006ce710Flag((Unk006ce710 *)set, node->b.name,
                           (i8)node->a.bytes[0], (i8)node->a.bytes[1]);
        done = 1;
      }
      if (node->a.bytes[1] != 0) {
        CS_DIAG((i8)node->a.bytes[0], node->b.name);
      } else {
        CS_DIAG((i8)node->a.bytes[0], node->b.name);
      }
      break;
    case 6:
      if (set != NULL) {
        ResetUnk006ce710Entry((Unk006ce710 *)set, node->a.name);
        done = 1;
      }
      CS_DIAG(node->a.name);
      break;
    case 7:
      if (scene != NULL &&
          NuSpecialFind(scene, (RfHandle *)&special, node->b.name, 1) != 0) {
        if (node->a.bytes[0] != 0) {
          special.special->instance->flags |= 1;
        } else {
          special.special->instance->flags &= ~1;
        }
        done = 1;
      }
      CS_DIAG(node->b.name);
      break;
    case 8:
      if (node->a.param < 32 && set->params[node->a.param] == node->b.value) {
        CS_DIAG(node->a.param, node->b.value);
        CutScriptExecute(node->c, scene, set);
      } else {
        CS_DIAG(node->a.param, node->b.value);
        CutScriptExecute(node->d, scene, set);
      }
      break;
    case 9:
      if (node->a.param < 32) {
        set->params[node->a.param] = (i8)node->b.value;
        done = 1;
      }
      CS_DIAG(node->a.param, node->b.value);
      break;
    case 10:
      if (CutTriggerIsPulled((Unk006ce780 *)set, node->a.name) != 0) {
        CS_DIAG(node->a.name);
        CutScriptExecute(node->b.block, scene, set);
      } else {
        CS_DIAG(node->a.name);
        CutScriptExecute(node->c, scene, set);
      }
      break;
    case 11:
      CutTriggerEnable((Unk006ce780 *)set, node->a.name);
      CS_DIAG(node->a.name);
      continue;
    case 12:
      instance = instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        instance->flags_88 |= 4;
        done = 1;
      }
      CS_DIAG(node->a.name);
      break;
    case 13:
      instance = instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        instance->flags_88 &= ~4;
        done = 1;
      }
      CS_DIAG(node->a.name);
      break;
    case 14:
      command = g_unk00ad75dc;
      CS_DIAG(command->name);
      for (; command != NULL && command->name != NULL; ++command) {
        if (NuStrICmp(node->a.name, command->name) == 0) {
          if (command->fn != NULL) {
            command->fn(node->b.name);
            done = 1;
          }
          break;
        }
      }
      if (done) {
        continue;
      }
      break;
    }
    if (done == 0) {
      CS_DIAG();
    }
  }
}
