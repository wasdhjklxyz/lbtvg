#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "cutscene_types.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006c8ed0
static void NuMtxCopyInline(f32 *dst, f32 *src);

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

// STUB: LEGOBATMAN 0x006ca1e0
i32 FUN_006ca1e0(CutLocView3 *loc, f32 frame, i32 time, f32 *scale, f32 *rate) {
  i32 result;
  if (loc->anim) {
    if ((loc->anim->magic & 0xffffff00) == 0x414e4900) {
      return NuGCutLocatorIsVisble_3((CutLoadLocatorView *)loc, frame, scale,
                                     rate);
    }
    if (rate) {
      *rate = 1.0f;
    }
    f32 *v = loc->anim->values;
    char *fl = loc->anim->flags;
    if (loc->anim->type == 4) {
      f32 f;
      if (fl[3] == 0) {
        f = v[3];
      } else {
        f = FUN_0070a8b0(v + 3, time, fl[3]);
      }
      return FUN_0073c990(f);
    }
    f32 f;
    if (fl[7] == 0) {
      f = v[7];
    } else {
      f = FUN_0070a8b0(v + 7, time, fl[7]);
    }
    result = FUN_0073c990(f);
    if (result != 0 && scale != 0) {
      if (fl[6] == 0) {
        *scale = v[6];
      } else {
        *scale = FUN_0070a8b0(v + 6, time, fl[6]);
      }
    }
    return result;
  }
  result = loc->flags & 8;
  if (result != 0 && scale != 0) {
    *scale = loc->f4c;
  }
  return result;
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

struct LocSysType {
  char pad0[4];
  u8 flags;
  char pad5;
  u16 function_index;
  char pad8[4];
};
struct LocSysLocator {
  char pad0[0x59];
  u8 type_index;
  char pad5a[0x64 - 0x5a];
};
struct LocSysState {
  char pad0[4];
  i32 effect_index;
};
struct LocSysInstStates {
  LocSysState *locators;
};
struct LocSysSystem {
  LocSysLocator *locators;
  LocSysType *types;
  u8 count;
};
struct LocSysScene {
  char pad0[0x1c];
  LocSysSystem *locator_system;
};
struct LocSysInstance {
  char pad0[0x58];
  LocSysScene *scene;
  char pad1[0xa8 - 0x5c];
  LocSysInstStates *locator_instance;
};
struct LocSysFunc {
  char pad0[8];
  void (*reset)(LocSysInstance *, LocSysSystem *, LocSysState *,
                LocSysLocator *);
  char pad1[8];
};
extern LocSysFunc *CutSceneLocatorFunctions;

// FUNCTION: LEGOBATMAN 0x006ca6c0
void CutSceneLocatorSysReset(LocSysInstance *instance) {
  LocSysSystem *system = instance->scene->locator_system;
  LocSysInstStates *states = instance->locator_instance;
  u32 i;
  for (i = 0; i < system->count; ++i) {
    LocSysState *state = &states->locators[i];
    LocSysLocator *locator = &system->locators[i];
    LocSysType *type = &system->types[locator->type_index];
    if ((type->flags & 2) != 0 && type->function_index != 0xffff &&
        CutSceneLocatorFunctions[type->function_index].reset != 0) {
      CutSceneLocatorFunctions[type->function_index].reset(instance, system,
                                                           state, locator);
    }
    if ((type->flags & 0x10) != 0 && type->function_index != 0xffff) {
      state->effect_index = -1;
    }
  }
}

struct CutFixType {
  char *name;
  u8 flags;
  u8 pad5;
  u16 function_index;
  char pad8[4];
};
struct CutFixSys {
  char pad0[4];
  CutFixType *types;
  char pad8;
  u8 type_count;
};
struct CutFixScene {
  char pad0[0x1c];
  CutFixSys *locator_system;
  char pad20[0x38 - 0x20];
  u32 flags;
};
extern i32 CutSceneLookupAllDebrisPages;
extern i32 (*LookupLocatorVfxFn)(char *);
extern u16 (*NuCutSceneRequestSFX)(char *);
i32 LookupDebrisEffectPage(char *name, i32 page);
i32 LookupDebrisEffectPageOnly(char *name, i32 page);
i32 CutFindLocatorFunction(char *name);
char *NuStrRChr(char *s, char c);
void Unk_006c8d40(char *name);
// STUB: LEGOBATMAN 0x006ca770
void CutSceneLocatorFixUp(CutFixScene *scene, i32 page) {
  CutFixSys *system = scene->locator_system;
  u32 i;
  for (i = 0; i < system->type_count; ++i) {
    CutFixType *type = &system->types[i];
    if ((type->flags & 1) != 0) {
      if (CutSceneLookupAllDebrisPages != 0) {
        type->function_index = (u16)LookupDebrisEffectPage(type->name, page);
      } else {
        type->function_index =
            (u16)LookupDebrisEffectPageOnly(type->name, page);
      }
    } else if ((type->flags & 2) != 0) {
      type->function_index = (u16)CutFindLocatorFunction(type->name);
    } else if ((type->flags & 0x10) != 0) {
      if (LookupLocatorVfxFn != 0) {
        char *underscore = NuStrRChr(type->name, '_');
        if (underscore != 0 && underscore[1] >= '0' && underscore[1] <= '9') {
          *underscore = 0;
        }
        type->function_index = (u16)LookupLocatorVfxFn(type->name);
      } else {
        type->function_index = 65535;
      }
    } else if ((type->flags & 4) != 0 && NuCutSceneRequestSFX != 0) {
      type->function_index = (u16)NuCutSceneRequestSFX(type->name);
      if (type->function_index != 65535) {
        scene->flags |= 4;
      }
    }
    if (type->function_index == 65535) {
      Unk_006c8d40(type->name);
    }
  }
}

struct CutEndVoice {
  char pad0[0x80];
  f32 first;
  f32 second;
};
struct CutEndOwner {
  char pad0[0xc];
  CutEndVoice **voices;
};
struct CutEndSound {
  CutEndOwner *owner;
  char pad0[4];
  u16 active;
  u16 third_voice;
  char pad1[2];
  u16 first_voice;
  u16 second_voice;
};
struct CutEndState {
  f32 frame;
  union {
    CutEndSound *sound;
    i32 index;
  } effect;
};
struct CutEndInstSys {
  CutEndState *locators;
};
struct CutEndLoc {
  char pad0[0x58];
  u8 flags;
  u8 type_index;
  char pad1[10];
};
struct CutEndType {
  char pad0[4];
  u8 flags;
  char pad1[7];
};
struct CutEndSys {
  CutEndLoc *locators;
  CutEndType *types;
  u8 count;
};
extern void (*ReleaseLocatorVfxFn)(i32);
void DebFreeInstantly(i32 *p);
// STUB: LEGOBATMAN 0x006ca890
static void CutSceneEndLocatorsPC(CutEndInstSys *instance, CutEndSys *system) {
  u32 i;
  for (i = 0; i < system->count; ++i) {
    CutEndState *state = &instance->locators[i];
    CutEndLoc *locator;
    CutEndType *type;
    state->frame = 0.0f;
    locator = &system->locators[i];
    type = &system->types[locator->type_index];
    if ((type->flags & 8) != 0) {
      CutEndSound *sound = state->effect.sound;
      CutEndOwner *owner;
      if (sound->active != 0 && (owner = sound->owner) != 0) {
        CutEndVoice *voice;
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
    } else if ((type->flags & 1) != 0) {
      if ((locator->flags & 0x20) != 0 && state->effect.index > -1) {
        DebFreeInstantly(&state->effect.index);
      }
    } else if ((type->flags & 0x10) != 0) {
      if (ReleaseLocatorVfxFn != 0) {
        ReleaseLocatorVfxFn(state->effect.index);
      }
      state->effect.index = -1;
      state->frame = 0.0f;
    }
  }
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
extern CutRigAnim *FUN_0072c390(CutRigAnim *h, u32 base, i32 mode, u32 extra);
extern CutRigState *StateAnimFixPtrs(CutRigState *state, i32 delta);

struct CutLocAnimView {
  char prefix[1];
};
struct CutLocView {
  char pad0[0x40];
  nuvec_s pivot;
  char pad4c[4];
  CutLocAnimView *animation;
  char pad54[4];
  u8 flags;
  u8 type_index;
};
struct CutLocTypeView {
  char pad0[6];
  u16 function_index;
  char pad8[4];
};
struct CutLocSysView {
  char pad0[4];
  CutLocTypeView *types;
};
struct CutLocInstView {
  char pad0[4];
  i32 index;
};
struct CutLocTime {
  char d[0x10];
};
extern void (*UpdateLocatorVfxFn)(i32, NUMTX *);
extern i32 (*TriggerLocatorVfxFn)(i32, NUMTX *);
extern void (*ReleaseLocatorVfxFn)(i32);
void FUN_0070b060(CutLocAnimView *anim, f32 frame, CutLocTime *time);
i32 FUN_006ca1e0(CutLocView *loc, f32 frame, CutLocTime *time, f32 *scale,
                 void *unused);
void FUN_006c9f40(CutLocView *loc, f32 frame, NUMTX *m, CutLocTime *time);
extern const f64 g_unk008510a8;
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

// STUB: LEGOBATMAN 0x006cae70
static void CutSceneLocatorVfxUpdate(CutLocView *locator, CutLocSysView *system,
                                     CutLocInstView *instance, f32 frame,
                                     NUMTX *parent) {
  i32 effect = system->types[locator->type_index].function_index;
  CutLocTime time;
  f32 scale = 0.0f;
  NUMTX matrix;
  __declspec(align(16)) NUMTX aligned_matrix;
  if (effect < 0 || TriggerLocatorVfxFn == 0 || ReleaseLocatorVfxFn == 0) {
    return;
  }
  if (locator->animation != 0) {
    FUN_0070b060(locator->animation, frame, &time);
  }
  if (FUN_006ca1e0(locator, frame, &time, &scale, 0) != 0 &&
      (f64)scale > g_unk008510a8) {
    FUN_006c9f40(locator, frame, &matrix, &time);
    if ((locator->flags & 4) != 0) {
      NuMtxPreTranslate(&matrix, &locator->pivot);
    }
    if (parent != 0) {
      NuMtxMul(&matrix, &matrix, parent);
    }
    NuMtxCopyInline((f32 *)&aligned_matrix, (f32 *)&matrix);
    if (instance->index >= 0 && UpdateLocatorVfxFn != 0) {
      UpdateLocatorVfxFn(instance->index, &aligned_matrix);
    } else {
      instance->index = TriggerLocatorVfxFn(effect, &aligned_matrix);
    }
  } else {
    if (instance->index >= 0) {
      ReleaseLocatorVfxFn(instance->index);
    }
    instance->index = -1;
  }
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
extern "C" int NuSpecialFind(void *scene, RfHandle *out, char *name, i32 flags);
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

// STUB: LEGOBATMAN 0x006cb150
// does not compile yet: C2065: 'CUT_SCENE_LOAD' : undeclared identifier
#if 0
// from saga-pc nu2api/cutscene_include.cpp
void CutSceneRigidFixUpExtra(CUT_SCENE_LOAD *scene, NUGSCN *gscene) {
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
                        if (handle.display_special != 0) {
                            rigid->special = handle.display_special;
                        } else {
                            rigid->special = handle.special;
                        }
                    } else {
                        CutSceneMissingObjectDiagnostic(rigid->name);
                    }
                }
            }
        }
    }
#endif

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

// STUB: LEGOBATMAN 0x006cc6f0
// does not compile yet: C2065: 'CUT_SCENE_LOAD' : undeclared identifier
#if 0
// from saga-pc nu2api/cutscene_include.cpp
void CutTriggerFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta) {
        CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
        i32 i;
        if (system != 0) {
            system = (CUT_LOAD_TRIGGER_SYSTEM *)((u32)system + string_delta);
            scene->trigger_system = system;
            system->events = system->events ? (CUT_LOAD_TRIGGER_EVENT *)((u32)system->events + string_delta) : NULL;
            if (system->events != 0) {
                for (i = 0; i < system->count; ++i) {
                    CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
                    event->name = event->name ? (char *)((u32)event->name + string_delta) : NULL;
                    event->state_animation = StateAnimFixPtrs(event->state_animation, string_delta);
                }
            }
        }
    }
#endif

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
i32 NuStrICmp(const char *a, const char *b);
void Unk_006c8d20(char *name);

// STUB: LEGOBATMAN 0x006cc760
static void CutSceneTriggerFixUp(TfScene *scene, TfOwner *owner) {
  i32 i;
  i32 j;
  TfSys *system = scene->trigger_system;
  for (i = 0; i < system->count; ++i) {
    TfEvent *event = &system->events[i];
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
  i32 **count;
};
struct Unk006cc7f0Out {
  i32 a;
  void *b;
};

// STUB: LEGOBATMAN 0x006cc7f0
static Unk006cc7f0Out *Unk006cc7f0(Unk006cc7f0Cnt *self, u8 **arena, i32 a) {
  i32 n = **self->count;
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

// STUB: LEGOBATMAN 0x006cc880
static void CutSceneTriggerSysUpdate(TfInstance *instance, f32 frame) {
  TfInst *states = instance->trigger_instance;
  TfSys *system = instance->scene->trigger_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    TfEvent *event = &system->events[i];
    u8 value;
    TfAnim *anim = *(TfAnim **)((char *)event + 8);
    if (anim != 0) {
      u8 *state = &states->states[i * 4];
      if (StateAnimEvaluate(anim, state, &value, frame) != 0) {
        if (value != 0) {
          states->owner->trigger_states[event->index * 4 + 2] |= 1;
        } else {
          states->owner->trigger_states[event->index * 4 + 2] &= ~1;
        }
      }
    }
  }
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

int NuStrICmp(const char *a, const char *b);

typedef nuvec_s NUVEC;
typedef numtx_s NUMTX;
struct CutTrigShape {
  i32 type;
  void *data;
};
struct CUT_TRIGGER_ENTRY {
  u8 pad0[0xc];
  i32 flags;
  f32 radius;
  u8 pad14[0x2c - 0x14];
  i16 shape_count;
  u8 pad2e[2];
  CutTrigShape *shapes;
};
struct CUT_TRIGGER_SPHERE {
  NUVEC centre;
  f32 radius;
};
struct CUT_TRIGGER_BOX {
  NUMTX matrix;
  NUVEC min;
  NUVEC max;
};
struct CUT_TRIGGER_CYLINDER {
  NUVEC base;
  f32 height;
  f32 radius;
};
void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
static f32 CutTriggerFabs(f32 f) {
  u32 b = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&b;
}

struct CutScriptNode {
  void *a;
  char *name;
  void *commands;
};
struct CutFPar {
  char pad0[0x910];
  char *word_buf;
};
i32 NuFParGetWord(CutFPar *parser);
void *NuScriptLoadCommands(CutFPar *parser, char **mem, void *arg);

// STUB: LEGOBATMAN 0x006cdc90
static CutScriptNode *CutScriptLoadNode(CutFPar *parser, void *arg,
                                        char **mem) {
  CutScriptNode *node = (CutScriptNode *)(((u32)*mem + 15) & 0xfffffff0);
  *mem = (char *)node + 12;
  node->a = 0;
  node->name = 0;
  node->commands = 0;
  NuFParGetWord(parser);
  node->name = *mem;
  *mem += strlen(parser->word_buf) + 1;
  strcpy(node->name, parser->word_buf);
  node->commands = NuScriptLoadCommands(parser, mem, arg);
  return node;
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
  CutTrigShape *shape;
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
      CutSceneTriggerFixUp((TfScene *)scene, (TfOwner *)extra_scene);
    }
  }
}

// STUB: LEGOBATMAN 0x006ced80
void NuGCutSceneFixUpExtra(void *asset, void *gscene) {
  CutSceneView_ced80 *scene = (CutSceneView_ced80 *)asset;
  if (scene != 0 && scene->rigid_system != 0) {
    CutSceneRigidFixUpExtra(scene, gscene);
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

struct PlayCamSys_s {
  u32 count;
  char pad0[0xc];
  u8 initial;
};
struct PlayCamInst_s {
  char pad0[4];
  u8 *entries;
  u8 f8;
  u8 f9;
  u8 fa;
};
struct PlayTrigSys_s {
  i32 count;
};
struct PlayTrigInst_s {
  char pad0[4];
  u8 *entries;
};
struct PlayScene_s {
  char pad0[8];
  f32 duration;
  char pad1[4];
  PlayCamSys_s *camera_system;
  void *rigid_system;
  void *pad18;
  void *locator_system;
  void *pad20;
  PlayTrigSys_s *trigger_system;
};
struct PlayInst_s {
  char pad0[0x58];
  PlayScene_s *scene;
  char pad1[0x88 - 0x5c];
  u32 flags_88;
  u32 flags_8c;
  f32 current_frame;
  f32 render_frame;
  f32 rate;
  PlayCamInst_s *camera_instance;
  void *rigid_instance;
  char pad_a4[4];
  void *locator_instance;
  PlayTrigInst_s *trigger_instance;
  char pad_b0[0xd8 - 0xb0];
  u16 skip_countdown;
  char pad_da[5];
  u8 stream_index;
};
void instNuGCutSceneStart(PlayInst_s *);

void CutSceneRigidSysStart(void *inst, void *sys);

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
      CutSceneLocatorSysReset((LocSysInstance *)p);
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

// STUB: LEGOBATMAN 0x006cf190
void instNuGCutSceneStart(PlayInst_s *instance) {
  instance->current_frame = 1.0f;
  instance->render_frame = 1.0f;
  instance->flags_8c &= ~0x1000;
  instance->flags_88 = (instance->flags_88 & ~0x1001U) | 2;
  if (instance->rate < 0.0f) {
    instance->rate = -instance->rate;
  }
  if (instance->camera_instance != 0) {
    PlayCamInst_s *ci = instance->camera_instance;
    PlayCamSys_s *cs = instance->scene->camera_system;
    u32 i;
    ci->f8 = 0;
    ci->f9 = cs->initial;
    ci->fa = 0;
    for (i = 0; i < cs->count; i++) {
      ci->entries[i * 4] &= ~2;
      ci->entries[i * 4 + 1] = 0;
    }
  }
  if (instance->rigid_instance != 0) {
    CutSceneRigidSysStart(instance->rigid_instance,
                          instance->scene->rigid_system);
  }
  if (instance->locator_instance != 0) {
    CutSceneLocatorSysStart((Unk006ca670 *)instance->scene->locator_system,
                            (Unk006ca670Out *)instance->locator_instance);
  }
  if (instance->trigger_instance != 0) {
    PlayTrigSys_s *ts = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < ts->count; i++) {
      instance->trigger_instance->entries[i * 4] = 0;
    }
  }
  if (instance->skip_countdown != 0 && instance->stream_index == 0) {
    instance->flags_88 |= 0x40000000;
    instance->flags_8c = (instance->flags_8c & ~5U) | 0xa;
  }
}

// FUNCTION: LEGOBATMAN 0x006cf2a0
void instNuGCutScenePlay(PlayInst_s *instance, i32 forward) {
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
void instNuGCutScenePlay(PlayInst_s *instance, i32 forward);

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
  instNuGCutSceneStart((PlayInst_s *)p);
  p->f90 = (f32)(p->f58->f8 - 1.0);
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
        instNuGCutSceneStart((PlayInst_s *)instance);
        done = 1;
      }
      CS_DIAG(node->a.name);
      break;
    case 1:
      instance = instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        instNuGCutScenePlay((PlayInst_s *)instance, node->b.value);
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
