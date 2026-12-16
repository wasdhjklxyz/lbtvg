// batman/unk_0040a860.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gizmo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0040a860
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0040a880
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0040a940
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0040a960
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0040a860(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

// The rest of this TU is the Mac's Attracto file (saga
// legoapi/gizmos/traps/attracto.cpp, Attractos_Load .. Attractos_RegisterGizmo
// 0x40bf60); callbacks named by their RegisterGizmo slot.

typedef struct ATTRACTO_s {
  numtx_s transform;       // 0x00
  char name[0x10];         // 0x40
  nuvec_s pos;             // 0x50
  u16 angle;               // 0x5c
  u8 capacity;             // 0x5e
  u8 collected_count;      // 0x5f
  i16 platform_id;         // 0x60
  i8 f62;                  // 0x62
  u8 active : 1;           // 0x63
  u8 visible : 1;          // 0x63 bit 1
  u8 filled : 1;           // 0x63 bit 2
  u8 drawn : 1;            // 0x63 bit 3
  nuvec_s active_position; // 0x64
  f32 scale;               // 0x70
  f32 timer;               // 0x74
  u16 ground_angle_z;      // 0x78
  u16 ground_angle_x;      // 0x7a
} ATTRACTO;

typedef struct ATTRACTOPROGRESS_s {
  u8 counts[32];  // 0x00
  u32 visible[1]; // 0x20, bit per attracto
  u32 active[1];  // 0x24
  u32 filled[1];  // 0x28
} ATTRACTOPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

typedef struct GIZMOSYS_s GIZMOSYS;
i32 NuStrLen(const char *s);
void AddGizmo(GIZMOSYS *gizmo_sys, i32 type_id, void *a, void *object);

// GLOBAL: LEGOBATMAN 0x0093578c
static char *Attracto_OutputName = "Filled";

i32 EdFileReadInt();
i16 EdFileReadShort();
u8 EdFileReadUnsignedChar();
char EdFileReadChar();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x0040a9a0
i32 Attractos_Load(void *context, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  if (world->attracto_count == 0) {
    i32 version = EdFileReadInt();
    world->attracto_count = EdFileReadInt();
    ATTRACTO *attracto = world->attractos;
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
      EdFileRead(attracto->name, 0x10);
      EdFileReadNuVec(&attracto->pos);
      attracto->angle = EdFileReadShort();
      attracto->capacity = EdFileReadUnsignedChar();
      if (attracto->capacity < 1)
        attracto->capacity = 1;
      else if (attracto->capacity >= 255)
        attracto->capacity = 255;
      if (version == 2) {
        char legacy_name[0x10];
        i32 length = (i8)EdFileReadChar();
        EdFileRead(legacy_name, length);
      }
    }
    return 1;
  }
  return 0;
}

extern "C" i16 NewPlatPickupInst(numtx_s *m, i32 type);

// FUNCTION: LEGOBATMAN 0x0040aab0
void Attractos_InitTerrain(WORLDINFO_s *world) {
  for (i32 i = 0; i < world->attracto_count; i++)
    world->attractos[i].platform_id =
        NewPlatPickupInst(&world->attractos[i].transform, 4);
}

// FUNCTION: LEGOBATMAN 0x0040ab10
void *Attractos_ReserveBufferSpace(void *context) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  world->attractos = NULL;
  world->attracto_count = 0;
  if (world->current_level->max_attractos > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->attractos = (ATTRACTO *)world->buf104.void_ptr;
    world->buf104.addr +=
        world->current_level->max_attractos * sizeof(ATTRACTO);
  }
  return world->attractos;
}

// FUNCTION: LEGOBATMAN 0x0040ab70
void Attracto_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    ATTRACTO *attracto = (ATTRACTO *)gizmo->object;
    attracto->active = active != 0;
  }
}

struct nuhspecial_s;
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" void DeletePlatinst(i32 id);
void NuMtxSetIdentity(numtx_s *m);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x0040aba0
void Attracto_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo == NULL || gizmo->object == NULL)
    return;
  ATTRACTO *attracto = (ATTRACTO *)gizmo->object;
  attracto->visible = visible != 0;
  if (attracto->visible && attracto->platform_id == -1) {
    FindPlatInst(NuSpecialGetInstanceix(
        (nuhspecial_s *)((u8 *)g_unk00960894->p2b04 + 0x370)));
    numtx_s matrix;
    NuMtxSetIdentity(&matrix);
    NuMtxSetRotationY(&matrix, 0);
    NuMtxRotateY(&matrix, attracto->angle);
    NuMtxTranslate(&matrix, &attracto->pos);
    attracto->transform = matrix;
    attracto->platform_id = NewPlatPickupInst(&attracto->transform, 4);
  } else if (!attracto->visible && attracto->platform_id != -1) {
    DeletePlatinst(attracto->platform_id);
    attracto->platform_id = -1;
  }
}

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NewTerrPlatformsOff(void);
struct GameObject_s;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
i32 qrand(void);

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

typedef struct SHARDSYS_s {
  i16 *list; // 0x00
  u8 pad4[4];
  i32 count; // 0x08
} SHARDSYS;

// GLOBAL: LEGOBATMAN 0x00960964
extern SHARDSYS *ShardSys;

// FUNCTION: LEGOBATMAN 0x0040acb0
static void ResetAttractoUnk0040acb0(ATTRACTO *attracto) {
  attracto->active_position.y = 0.0f;
  attracto->active_position.x = 0.0f;
  attracto->active_position.z = 0.5549f;
  NuVecRotateY(&attracto->active_position, &attracto->active_position,
               attracto->angle);
  NuVecAdd(&attracto->active_position, &attracto->active_position,
           &attracto->pos);
  NewTerrPlatformsOff();
  f32 ground = GameShadow(NULL, &attracto->active_position, g_unk009ca98c, -1);
  attracto->active_position.y = ground;
  if (ground != 2000000.0) {
    attracto->active_position.y = ground + 0.005f;
    FindAnglesZX(&ShadNorm, &attracto->ground_angle_z,
                 &attracto->ground_angle_x);
  }
  attracto->active = 1;
  attracto->visible = 1;
  attracto->filled = 0;
  attracto->drawn = 0;
  attracto->f62 = qrand() / (0xffff / ShardSys->count + 1);
  NuMtxSetRotationY(&attracto->transform, attracto->angle);
  NuMtxTranslate(&attracto->transform, &attracto->pos);
}

// FUNCTION: LEGOBATMAN 0x0040adb0
void Attractos_Reset(void *context, void *unused, void *data) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  ATTRACTOPROGRESS *progress = (ATTRACTOPROGRESS *)data;
  if (world == NULL)
    return;
  ATTRACTO *attracto = world->attractos;
  if (attracto == NULL)
    return;
  for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
    ResetAttractoUnk0040acb0(attracto);
    if (progress != NULL && i < 32) {
      attracto->collected_count = progress->counts[i];
      i32 word = i / 32;
      u32 mask = 1 << (i & 31);
      attracto->visible = (progress->visible[word] & mask) != 0;
      attracto->active = (progress->active[word] & mask) != 0;
      attracto->filled = (progress->filled[word] & mask) != 0;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x00960a28
extern i32 g_unk00960a28;
// GLOBAL: LEGOBATMAN 0x00960a2c
extern i16 g_unk00960a2c[];

f32 NuFmod(f32 a, f32 b);
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);
void NuVecMtxTranslate(nuvec_s *out, nuvec_s *v, numtx_s *m);

// FUNCTION: LEGOBATMAN 0x0040ae90
void Attractos_Update(void *context, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  if (world == NULL)
    return;
  ATTRACTO *attracto = world->attractos;
  if (attracto == NULL)
    return;
  for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
    if (attracto->filled) {
      if (attracto->collected_count != 0) {
        if (attracto->timer < 0.1f) {
          attracto->timer += FRAMETIME * 3.0f;
        } else {
          f32 t = attracto->collected_count * 2.25f + g_unk00a96020;
          nuvec_s pos;
          pos.x =
              NuSinApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
              (1.0f -
               NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
          pos.y =
              NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.25f +
              0.38f;
          pos.z =
              NuCosApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
              (1.0f -
               NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
          NuVecMtxTranslate(&pos, &pos, &attracto->transform);
          AddGameDebris(world->p138,
                        g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)],
                        &pos);
          attracto->collected_count--;
          attracto->timer = 0.0f;
        }
      }
    } else if (attracto->timer > 0.0f) {
      attracto->timer -= FRAMETIME;
    }
    f32 target;
    if (g_unk009cabf4 != 0)
      target = 1.0f;
    else if (attracto->active && attracto->visible && !attracto->filled)
      target = 1.0f;
    else
      target = 0.0f;
    if (attracto->scale != target)
      attracto->scale = SeekLinearF(attracto->scale, target, FRAMETIME * 4.0f);
  }
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *out);

// FUNCTION: LEGOBATMAN 0x0040b2e0
ATTRACTO *Attracto_FindNearest(WORLDINFO_s *world, nuvec_s *position,
                               GameObject_s *object, f32 *distance) {
  ATTRACTO *attracto = world->attractos;
  ATTRACTO *nearest = NULL;
  f32 best = 1.0e9f;
  for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
    f32 candidate;
    if (object != NULL) {
      if (!attracto->visible || !attracto->active || attracto->filled)
        continue;
      candidate = NuVecDistSqr(position, &attracto->active_position, NULL);
    } else {
      candidate = NuVecDistSqr(position, &attracto->pos, NULL);
    }
    if (candidate < best) {
      best = candidate;
      nearest = attracto;
    }
  }
  if (distance != NULL)
    *distance = best;
  return nearest;
}

typedef struct GIZBUILDIT_s {
  u8 pad0[0x44];
  f32 step_timer;    // 0x44
  f32 step_duration; // 0x48
  u8 pad4c[0x70 - 0x4c];
  u8 anim_object_count; // 0x70
  u8 pad71[2];
  u8 built_object_count; // 0x73
} GIZBUILDIT;

typedef struct LEVOBJ_s {
  u8 special[0xc]; // 0x00, nuhspecial_s
  u8 padc[2];
  u8 active; // 0x0e
  u8 padf;
} LEVOBJ;

// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x00a96078
extern f32 g_unk00a96078;
struct VUFNT;
// GLOBAL: LEGOBATMAN 0x00ab39cc
extern VUFNT *InteractiveDisplayQFont3DZ;

i32 NuSpecialDrawAt(void *special, numtx_s *mtx);
void Unk005b2480(WORLDINFO_s *world, nuvec_s *pos, i32 angle_z, i32 angle_x,
                 f32 scale, f32 alpha, i32 a, i32 b);
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void Unk006c3d00(VUFNT *font, char *text, f32 a, f32 b, f32 c, f32 d, f32 e,
                 i32 f, u32 colour, numtx_s *mtx, i32 g);

// FUNCTION: LEGOBATMAN 0x0040b3c0
void Attractos_Draw(void *context, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  LEVOBJ *lev = (LEVOBJ *)world->p2b04;
  if (lev[55].active == 0)
    return;
  ATTRACTO *attracto = world->attractos;
  if (attracto == NULL)
    return;
  f32 spin = NuFmod(g_unk00a96020, 5.0f);
  f32 phase = NuFmod(g_unk00a96028, 0.5f);
  for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
    attracto->drawn = 0;
    if (!attracto->visible)
      continue;
    numtx_s m = attracto->transform;
    attracto->drawn =
        NuSpecialDrawAt(&((LEVOBJ *)world->p2b04)[55].special, &m);
    if (!attracto->filled && attracto->active && attracto->scale > 0.0f)
      Unk005b2480(world, &attracto->active_position, attracto->ground_angle_z,
                  attracto->ground_angle_x, attracto->scale, 1.0f, -1, -1);
    if (attracto->visible && attracto->active && !attracto->filled) {
      char text[16];
      i32 remaining = attracto->capacity - attracto->collected_count;
      if (remaining >= 10)
        NuSPrintf(text, "%i", remaining);
      else
        NuSPrintf(text, "0%i", remaining);
      numtx_s text_mtx = attracto->transform;
      NuMtxPreRotateY(&text_mtx, 0x8000);
      Unk006c3d00(InteractiveDisplayQFont3DZ, text, 0.0002f, 0.52f, -0.35f,
                  0.75f, 0.75f, 0,
                  ((u8)((g_unk00a96078 * 0.2f + 0.6f) * 128.0f) << 24) |
                      0xffffff,
                  &text_mtx, 0);
    }
    f32 t = g_unk00a96020;
    i32 shard = attracto->f62;
    for (i32 k = 0; k < attracto->collected_count; k++) {
      for (i32 j = 0; j < ShardSys->count; j++) {
        if (((LEVOBJ *)world->p2b04)[ShardSys->list[shard]].active != 0)
          break;
        shard++;
        if (shard == ShardSys->count)
          shard = 0;
      }
      if (((LEVOBJ *)world->p2b04)[ShardSys->list[shard]].active != 0) {
        nuvec_s pos;
        pos.x = NuSinApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
                (1.0f -
                 NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
        pos.y = NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.25f +
                0.38f;
        pos.z = NuCosApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
                (1.0f -
                 NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
        nuvec_s scale;
        scale.x = scale.y = scale.z = 0.7f;
        if (k == attracto->collected_count - 1 && attracto->timer > 0.0f)
          NuVecScale(
              &scale, &scale,
              1.0f - (NuCosApprox(
                          (i32)(attracto->timer / 0.1f * 16384.0f + 32768.0f)) +
                      1.0f));
        m = attracto->transform;
        NuMtxTranslate(&m, &pos);
        NuMtxPreScale(&m, &scale);
        NuMtxPreRotateZ(&m, (u16)(NuFmod(t, 3.0f) / 3.0f * 65536.0f));
        NuMtxPreRotateX(&m, (u16)(NuFmod(t, 4.0f) * 0.25f * 65536.0f));
        NuSpecialDrawAt(
            &((LEVOBJ *)world->p2b04)[ShardSys->list[shard]].special, &m);
      }
      t += 2.25f;
      shard++;
      if (shard == ShardSys->count)
        shard = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040bbe0
void Attracto_SetBuildItStepTime(GIZBUILDIT *buildit) {
  i32 total = buildit->anim_object_count;
  i32 built = buildit->built_object_count;
  i32 threshold =
      total * 0.5f > (f32)(total - 10) ? total * 0.5f : (f32)(total - 10);
  f32 time = 0.3f;
  buildit->step_duration = time;
  if (built >= threshold)
    built = total - built;
  if (built > 10)
    built = 10;
  else if (built < 0)
    built = 0;
  f32 scale = built / 10.0f + 1.0f;
  time = time / scale;
  buildit->step_timer = buildit->step_duration = time;
}

// FUNCTION: LEGOBATMAN 0x0040bcc0
i32 Attractos_GetMaxGizmos(void *context) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  return world != NULL ? world->current_level->max_attractos : 0;
}

// FUNCTION: LEGOBATMAN 0x0040bce0
void Attractos_AddGizmos(GIZMOSYS *gizmo_sys, i32 type, void *context,
                         void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  for (i32 i = 0; i < world->attracto_count; i++) {
    if (NuStrLen(world->attractos[i].name) != 0)
      AddGizmo(gizmo_sys, type, NULL, &world->attractos[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0040bd60
char *Attracto_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((ATTRACTO *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0040bd80
i32 Attracto_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  return ((ATTRACTO *)gizmo->object)->filled;
}

// FUNCTION: LEGOBATMAN 0x0040bda0
char *Attracto_GetOutputName(GIZMO *gizmo, i32 output) {
  return Attracto_OutputName;
}

// FUNCTION: LEGOBATMAN 0x0040bdb0
i32 Attracto_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x0040bdc0
void *Attractos_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(ATTRACTOPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0040bde0
void Attractos_ClearProgress(void *world, void *data) {
  if (data != NULL) {
    ATTRACTOPROGRESS *progress = (ATTRACTOPROGRESS *)data;
    memset(progress->counts, 0, sizeof(progress->counts));
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
    progress->filled[0] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0040be20
void Attractos_StoreProgress(void *context, void *unused, void *data) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  ATTRACTOPROGRESS *progress = (ATTRACTOPROGRESS *)data;
  if (progress == NULL)
    return;
  memset(progress->counts, 0, sizeof(progress->counts));
  memset(progress->visible, 0xff, 8);
  progress->filled[0] = 0;
  if (world != NULL && world->attractos != NULL) {
    ATTRACTO *attracto = world->attractos;
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
      if (i >= 32)
        break;
      progress->counts[i] = attracto->collected_count;
      i32 word = i / 32;
      u32 mask = 1 << (i & 31);
      if (!attracto->visible)
        progress->visible[word] &= ~mask;
      if (!attracto->active)
        progress->active[word] &= ~mask;
      if (attracto->filled)
        progress->filled[word] |= mask;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040bf00
nuvec_s *Attracto_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((ATTRACTO *)gizmo->object)->pos;
}

// FUNCTION: LEGOBATMAN 0x0040bf20
void Attracto_GetPos_Top(ATTRACTO *attracto, nuvec_s *position) {
  if (attracto != NULL && position != NULL) {
    *position = attracto->pos;
    position->y = 1.0f + position->y;
  }
}

// FUNCTION: LEGOBATMAN 0x0040bf60
ADDGIZMOTYPE *Attractos_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00935874
  static char *name = "Attracto";
  // GLOBAL: LEGOBATMAN 0x009be5e0
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(ATTRACTOPROGRESS);
  addtype.fns.get_max_gizmos_fn = Attractos_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Attractos_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = Attractos_Update;
  addtype.fns.draw_fn = Attractos_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Attracto_GetGizmoName;
  addtype.fns.get_output_fn = Attracto_GetOutput;
  addtype.fns.get_output_name_fn = Attracto_GetOutputName;
  addtype.fns.get_num_outputs_fn = Attracto_GetNumOutputs;
  addtype.fns.activate_fn = Attracto_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = Attracto_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Attracto_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Attractos_AllocateProgressData;
  addtype.fns.clear_progress_fn = Attractos_ClearProgress;
  addtype.fns.store_progress_fn = Attractos_StoreProgress;
  addtype.fns.reset_fn = Attractos_Reset;
  addtype.fns.reserve_buffer_space_fn = Attractos_ReserveBufferSpace;
  addtype.fns.load_fn = Attractos_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  return &addtype;
}

struct Unk0040c410Target {
  char pad0[0x64];
  f32 x;
  char pad68[4];
  f32 z;
};
struct Unk0040c410Obj {
  char pad0[0x5c];
  f32 x;
  char pad60[4];
  f32 z;
  char pad68[0x9bc - 0x68];
  Unk0040c410Target *target;
  char pad9c0[0x1440 - 0x9c0];
  f32 out_x;
  char pad1444[4];
  f32 out_z;
};

struct Unk0040c390Def {
  char pad0[0x225];
  i8 slot;
};

struct Unk0040c390Inner {
  char pad0[0x24];
  Unk0040c390Def *def;
};

struct Unk0040c390Owner {
  char pad0[0x14];
  i32 slots[1];
};

struct Unk0040c390Obj {
  char pad0[0x50];
  Unk0040c390Owner *owner;
  Unk0040c390Inner *inner;
  char pad58[0x80 - 0x58];
  u32 pos[3];
  char pad8c[0xbc8 - 0x8c];
  u32 slotpos[1][16];
  char padc08[0x1310 - 0xc08];
  u8 flags;
};

// FUNCTION: LEGOBATMAN 0x0040c390
void Unk0040c390(Unk0040c390Obj *obj, u32 *out) {
  out[0] = obj->pos[0];
  out[1] = obj->pos[1];
  out[2] = obj->pos[2];
  if (obj->flags & 0x20) {
    i32 s = obj->inner->def->slot;
    if (s != -1 && obj->owner->slots[s] != 0) {
      u32 *p = obj->slotpos[s];
      out[0] = p[0];
      out[1] = p[1];
      out[2] = p[2];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0040c410
i32 Unk_0040c410(Unk0040c410Obj *obj) {
  Unk0040c410Target *t = obj->target;
  obj->out_x = (t->x - obj->x) * 5.0;
  obj->out_z = (t->z - obj->z) * 5.0;
  return 0;
}

struct Unk0040c920Obj {
  char pad0[0x94c];
  f32 screen[3];
  u32 v[3];
};

extern u32 v000[3];
void NuCameraTransformScreenClip(f32 *screen, f32 *world, i32 count,
                                 void *clip);

struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct Unk40c450Obj {
  u16 id;
};
struct Unk40c450World {
  char pad0[0x520c];
  char *list;
  i32 count;
};
struct Unk40c450Sub {
  char pad0[0x14];
  u8 f14;
};
struct Unk40c450Player {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x1fc - 0x8c];
  u8 f1fc;
  char pad1fd[0x1144 - 0x1fd];
  Unk40c450Sub *sub;
  char pad1148[0x15ac - 0x1148];
  u16 f15ac;
};
extern Unk40c450Player *Player[8];
struct Unk40c450Ent {
  char pad0[0x63];
  u8 flags;
  nuvec_s pos;
  char pad70[0x7c - 0x70];
};

// STUB: LEGOBATMAN 0x0040c450
i32 FUN_0040c450(Unk40c450Obj *o) {
  Unk40c450World *w = (Unk40c450World *)WorldInfo_CurrentlyActive();
  if (o->id == 0x1a3 && w->count != 0) {
    char *list = w->list;
    char *e;
    i32 i;
    for (i = 0, e = list + 0x63; i < w->count; i++, e += 0x7c) {
      u8 fl = *e;
      if ((fl & 1) && (fl & 2) && !(fl & 4)) {
        for (i = 0; i < 8; i++) {
          Unk40c450Player *p = Player[i];
          if (p != 0 && (p->f1fc & 0x80) && p->f15ac != 0 && p->sub != 0 &&
              (p->sub->f14 & 0x80)) {
            if (NuVecDistSqr(&p->pos, (nuvec_s *)(e + 1), 0) < 0.16f) {
              return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0040c920
static void FUN_0040c920(Unk0040c920Obj *obj) {
  u32 tmp[3];
  Unk0040c390((Unk0040c390Obj *)obj, tmp);
  NuCameraTransformScreenClip(obj->screen, (f32 *)tmp, 1, 0);
  obj->screen[2] = 1.0f;
  obj->v[0] = v000[0];
  obj->v[1] = v000[1];
  obj->v[2] = v000[2];
}

extern f32 f_851364;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk0040c990Obj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x988 - 0x8c];
  f32 f988;
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  u16 w9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 b9db;
  char pad9dc[0x9e4 - 0x9dc];
  u32 flags9e4;
};

// STUB: LEGOBATMAN 0x0040c990
static void FUN_0040c990(Unk0040c990Obj *obj) {
  obj->f98c = 0.0f;
  f32 c = f_851364;
  obj->flags9e4 &= ~0x200;
  obj->f998 = c;
  obj->b9db = 0x52;
  obj->w9d0 = 0x9a;
  obj->f988 = 0.0f;
  FUN_0040c920((Unk0040c920Obj *)obj);
  GameAudio_PlaySfx(0xac, &obj->pos, 0, 0);
}
