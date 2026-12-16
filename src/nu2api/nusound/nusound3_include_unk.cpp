// nu2api/nusound/nusound3_include_unk.cpp: placed by tools/new.py; file name
// unproven.

#include "../nucore/common.h"
#include "../numusic/numusic_unk.h"
#include "nusound_types.h"

typedef struct nusound_filename_info_s nusound_filename_info_s;

// GLOBAL: LEGOBATMAN 0x00a95dc0
extern NuMusic music_man;
// GLOBAL: LEGOBATMAN 0x0095d910
extern char *audio_ps2_music_ext;
// GLOBAL: LEGOBATMAN 0x00a958f0
extern i16 *ActionPairTab;
// GLOBAL: LEGOBATMAN 0x00a95d84
extern i16 *AmbientPairTab;

// FUNCTION: LEGOBATMAN 0x005a0780
i32 ActionFromQuiet(i32 idx) {
  if (idx != -1) {
    i16 *tab = ActionPairTab;
    for (i32 entry = 0; tab[entry * 14] != -1; entry++) {
      if (tab[entry * 14] == idx)
        return tab[entry * 14 + 1];
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005a07e0
i32 AmbientFromQuiet(i32 idx) {
  if (idx != -1) {
    i16 *tab = AmbientPairTab;
    for (i32 entry = 0; tab[entry * 2] != -1; entry++) {
      if (tab[entry * 2] == idx)
        return tab[entry * 2 + 1];
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005a0830
nusound_filename_info_s *ConfigureMusic(char *file, VARIPTR *bufferStart,
                                        VARIPTR *bufferEnd) {
  nusound_filename_info_s *finfo;

  music_man.Initialise("audio\\music.cfg", 0, bufferStart, *bufferEnd);
  music_man.GetSoundFiles(&finfo, 0);

  audio_ps2_music_ext = ".mib";

  u8 *p = (u8 *)((bufferStart->addr + 3) & ~3);
  *(i32 *)p = 0;
  p += 0x1c;
  *(i16 *)p = -1;
  ActionPairTab = (i16 *)p;
  p += 0x1c;
  *(i16 *)p = -1;
  AmbientPairTab = (i16 *)p;
  p += 4;
  bufferStart->void_ptr = p;

  return finfo;
}

#include "../numath/nuvec.h"

struct GAMECAMERA_s {
  u8 pad0[0x11c];
  NUVEC pos;                // 0x11c
  NUVEC desired_position;   // 0x128
  NUVEC blend_start_target; // 0x134
  NUVEC target;             // 0x140
  NUVEC blend_end_target;   // 0x14c
  u8 pad158[0x164 - 0x158];
  NUVEC blend_start_position; // 0x164
  u8 pad170[0x17c - 0x170];
  NUVEC blend_end_position; // 0x17c
  u8 pad188[0x1bc - 0x188];
  f32 blend_time;      // 0x1bc
  f32 blend_duration;  // 0x1c0
  f32 blend_curve;     // 0x1c4
  f32 judder_time;     // 0x1c8
  f32 judder_duration; // 0x1cc
  u8 pad1d0[0x204 - 0x1d0];
  u16 blend_start_pitch;   // 0x204
  u16 desired_pitch;       // 0x206
  u16 blend_start_yaw;     // 0x208
  u16 desired_yaw;         // 0x20a
  u16 blend_start_roll;    // 0x20c
  u16 desired_roll;        // 0x20e
  u8 judder_reverse;       // 0x210
  u8 judder_axis;          // 0x211
  u8 reset_blend;          // 0x212
  u8 blend_mode;           // 0x213
  i8 mode;                 // 0x214
  u8 previous_mode;        // 0x215
  u8 previous_camera_mode; // 0x216
};

struct LEVELDATA_s {
  u8 pad0[0xdd];
  u8 camera_judder_distance;
};

struct WORLDINFO_s {
  u8 pad0[0x12c];
  LEVELDATA_s *current_level;
};

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

i32 qrand(void);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

static inline f32 NuFabs(f32 f) {
  *(u32 *)&f &= 0x7fffffff;
  return f;
}

// GLOBAL: LEGOBATMAN 0x00a95d98
extern f32 g_unk00a95d98;
// GLOBAL: LEGOBATMAN 0x00a958f4
extern f32 g_unk00a958f4;
// GLOBAL: LEGOBATMAN 0x00a958e8
extern i32 g_unk00a958e8;
// GLOBAL: LEGOBATMAN 0x00a95ab4
extern i32 g_unk00a95ab4;
// GLOBAL: LEGOBATMAN 0x0095edac
extern i32 g_unk0095edac;
// GLOBAL: LEGOBATMAN 0x00a95ab0
extern i32 g_unk00a95ab0;
// GLOBAL: LEGOBATMAN 0x00a958ec
extern i32 g_unk00a958ec;
// GLOBAL: LEGOBATMAN 0x00a95dbc
extern i32 g_unk00a95dbc;
// GLOBAL: LEGOBATMAN 0x00a95aa8
extern i32 g_unk00a95aa8;
// GLOBAL: LEGOBATMAN 0x00a95904
extern i32 g_unk00a95904;
// GLOBAL: LEGOBATMAN 0x0095edb0
extern i32 g_unk0095edb0;
// GLOBAL: LEGOBATMAN 0x00a958f8
extern i32 g_unk00a958f8;
// GLOBAL: LEGOBATMAN 0x0095edb4
extern i32 g_unk0095edb4;

struct Unk5a08a0Obj {
  char pad0[0x64];
  u32 flags;
  char pad68[0x130 - 0x68];
  i32 s0;
  i32 pad134;
  i32 s1;
  i32 pad13c;
  i32 s2;
};
extern Unk5a08a0Obj *g_unk00aca8a8;
extern Unk5a08a0Obj *g_unk00aca8c0;
extern i32 g_unk0095edbc[];
extern i32 g_unk0095ed7c[];

// FUNCTION: LEGOBATMAN 0x005a08a0
static void FUN_005a08a0(Unk5a08a0Obj *o, i32 **a, i32 **b, i32 **c, i32 flag) {
  if (o != 0) {
    if (o == g_unk00aca8a8 && flag == 0) {
      if (g_unk0095edbc[0] != -1 || g_unk0095edbc[2] != -1 ||
          g_unk0095edbc[4] != -1) {
        *a = &g_unk0095edbc[0];
        *b = &g_unk0095edbc[2];
        *c = &g_unk0095edbc[4];
        return;
      }
    }
    if ((o->flags & 0xe2) == 2 || (o->flags & 0x400) != 0 ||
        o == g_unk00aca8a8 || o == g_unk00aca8c0) {
      if (o->s0 != -1 || o->s1 != -1 || o->s2 != -1) {
        *a = &o->s0;
        *b = &o->s1;
        *c = &o->s2;
        return;
      }
    }
  }
  *a = &g_unk0095ed7c[0];
  *b = &g_unk0095ed7c[2];
  *c = &g_unk0095ed7c[4];
}

extern i32 g_unk00a28b50;
extern i32 g_unk00a95aac;
extern i32 g_unk0095edb8;
extern i32 g_unk00a95d94;
extern i32 (*g_unk00a95d9c)(void);
struct Unk5a0960Flag {
  char pad0[7];
  char on;
};

// STUB: LEGOBATMAN 0x005a0960
void FUN_005a0960(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag) {
  i32 *a;
  i32 *c;
  i32 *b;
  i32 old;
  g_unk0095edb8 = g_unk0095edb4;
  old = g_unk00a95aac;
  g_unk00a95aac = 0;
  if (g_unk00a28b4c != 0 || g_unk00a28b50 != 0)
    return;
  g_unk00a95aac = g_unk00a95d9c ? g_unk00a95d9c() : 0;
  if (same != 0) {
    if (g_unk00a95aac == old)
      return;
  } else {
    g_unk00a95d98 = 0.0f;
    g_unk00a95d94 = g_unk00a95ab4;
  }
  FUN_005a08a0(o, &a, &b, &c, flag);
  music_man.SelectTrackByHandle(1, a[g_unk00a95aac]);
  music_man.SelectTrackByHandle(2, b[g_unk00a95aac]);
  music_man.SelectTrackByHandle(0x20, c[g_unk00a95aac]);
  if (f->on != 0) {
    if (g_unk00a95d94 != 0) {
      if (music_man.GetTrackHandle(2, 0) != -1)
        music_man.PlayTrack(2);
      else if (music_man.GetTrackHandle(1, 0) != -1)
        music_man.PlayTrack(1);
      else
        music_man.PlayTrack(0x20);
    } else {
      if (music_man.GetTrackHandle(1, 0) != -1)
        music_man.PlayTrack(1);
      else if (music_man.GetTrackHandle(2, 0) != -1)
        music_man.PlayTrack(2);
      else
        music_man.PlayTrack(0x20);
    }
  } else {
    music_man.PlayTrack(0x20);
  }
}

// FUNCTION: LEGOBATMAN 0x005a0dc0
void MusicClearAll(void) {
  g_unk00a95d98 = 0.0f;
  g_unk00a958f4 = 0.0f;
  g_unk00a958e8 = 0;
  g_unk00a95ab4 = 0;
  g_unk0095edac = -1;
  g_unk00a95ab0 = 0;
  g_unk00a958ec = 0;
  g_unk00a95dbc = 0;
  g_unk00a95aa8 = 0;
  g_unk00a95904 = 0;
  g_unk0095edb0 = 1;
  g_unk00a958f8 = 0;
  g_unk0095edb4 = -1;
}

// FUNCTION: LEGOBATMAN 0x005a0e20
void Unk_005a0e20(void) {}

// FUNCTION: LEGOBATMAN 0x005a0e30
void Unk_005a0e30(void) {}

struct NuFParView005a0e40 {
  char pad0[0x910];
  char *word_buf;
};
struct GameAudioView005a0e40 {
  i32 a;
  i32 b;
  i16 sfx[201];
};
struct SfxNamePair005a0e40 {
  char *name;
  u32 idx;
};
extern "C" void *memset(void *, int, unsigned);
extern GameAudioView005a0e40 *GameAudio;
extern GameAudioView005a0e40 GameAudio_Default;
extern SfxNamePair005a0e40 g_sfxNames005a0e40[];
NuFParView005a0e40 *NuFParCreate(char *filename);
i32 NuFParGetLine(NuFParView005a0e40 *p);
i32 NuFParGetWord(NuFParView005a0e40 *p);
void NuFParDestroy(NuFParView005a0e40 *p);
i32 NuStrCpy(char *dst, const char *src);
i32 NuStrICmp(const char *a, const char *b);
i32 GetSfxId(char *name);
void SetUnk006bf590(i32 a, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x005a0e40
void LoadGameAudioSfx(char *filename, i32 a, i32 b) {
  char buf[64];
  GameAudio = &GameAudio_Default;
  memset(&GameAudio_Default, 0, 0x19c);
  for (i32 i = 0; i < 201; i++)
    GameAudio_Default.sfx[i] = -1;
  GameAudio_Default.a = a;
  GameAudio_Default.b = b;
  NuFParView005a0e40 *p = NuFParCreate(filename);
  if (p != 0) {
    while (NuFParGetLine(p)) {
      if (NuFParGetWord(p)) {
        NuStrCpy(buf, p->word_buf);
        if (NuFParGetWord(p)) {
          GetSfxId(p->word_buf);
          for (SfxNamePair005a0e40 *e = g_sfxNames005a0e40; e->name != 0; e++) {
            if (NuStrICmp(buf, e->name) == 0) {
              u32 idx = e->idx;
              if (idx <= 200)
                GameAudio->sfx[idx] = GetSfxId(p->word_buf);
            }
          }
        }
      }
    }
    NuFParDestroy(p);
  }
  SetUnk006bf590(GameAudio->sfx[66], GameAudio->sfx[67], GameAudio->sfx[68],
                 GameAudio->sfx[69]);
}

// FUNCTION: LEGOBATMAN 0x005a21e0
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source) {
  if (camera == 0)
    camera = GameCam;
  f32 absolute_amount = NuFabs(amount);
  if (!(absolute_amount > camera->judder_time))
    return;
  if (source != 0) {
    f32 distance = NuVecDist(&camera->pos, source, 0);
    f32 maximum_distance =
        (f32)(u8)WORLD->current_level->camera_judder_distance;
    if (distance < maximum_distance) {
      f32 attenuated_amount =
          ((maximum_distance - distance) / maximum_distance) * absolute_amount;
      if (attenuated_amount > camera->judder_time) {
        camera->judder_duration = attenuated_amount;
        camera->judder_time = attenuated_amount;
        if (amount < 0.0f)
          camera->judder_reverse = 1;
        else
          camera->judder_reverse = 0;
      }
    }
  } else {
    camera->judder_duration = absolute_amount;
    camera->judder_time = absolute_amount;
    if (amount < 0.0f)
      camera->judder_reverse = 1;
    else
      camera->judder_reverse = 0;
  }
  camera->judder_axis = (u8)axis;
}

// FUNCTION: LEGOBATMAN 0x005a2310
void GameCam_HitJudder(void) {
  f32 amount = VehicleArea != 0 ? -0.3f : -0.2f;
  if (qrand() < 0x8000) {
    amount = -amount;
  }
  GameCam_Judder(GameCam, amount, qrand() / 0x5556, 0);
}

struct SceNumtx {
  f32 m[4][4];
};
struct SceNuvec {
  f32 x, y, z;
};
// GLOBAL: LEGOBATMAN 0x029f3d20
extern SceNumtx g_camera_mtx_029f3d20;
void NuMtxInvR(SceNumtx *m, SceNumtx *m0);
void NuMtxScale(SceNumtx *m, SceNuvec *s);
i32 NuRndrSetFxMtx_006ecb20(SceNumtx *m);

// FUNCTION: LEGOBATMAN 0x005a23d0
void GameCam_RandomJudder(void) {
  f32 amount = qrand() < 0x8000 ? -0.25f : 0.25f;
  GameCam_Judder(GameCam, amount, 2, 0);
}

// FUNCTION: LEGOBATMAN 0x005a2460
void SetCameraEffectMatrix(void) {
  SceNumtx effect_matrix;
  SceNuvec scale;
  scale.x = 0.5f;
  scale.y = 0.5f;
  scale.z = 0.5f;
  NuMtxInvR(&effect_matrix, &g_camera_mtx_029f3d20);
  NuMtxScale(&effect_matrix, &scale);
  effect_matrix.m[3][0] = 0.5f;
  effect_matrix.m[3][1] = 0.5f;
  effect_matrix.m[3][2] = 0.0f;
  effect_matrix.m[3][3] = 1.0f;
  effect_matrix.m[2][3] = 0.0f;
  effect_matrix.m[1][3] = 0.0f;
  effect_matrix.m[0][3] = 0.0f;
  NuRndrSetFxMtx_006ecb20(&effect_matrix);
}

extern i32 g_specular_flag_029f1be8;
extern i32 g_specular_flag_029f1bfc;
i32 NuRndrSetSpecularLightPS(const void *direction, const void *intensity);
// FUNCTION: LEGOBATMAN 0x005a24d0
void SetCameraMatrices(void) {
  g_specular_flag_029f1be8 = 1;
  g_specular_flag_029f1bfc = 0;
  NuRndrSetSpecularLightPS(0, 0);
  SetCameraEffectMatrix();
}

// STUB: LEGOBATMAN 0x005a2500
void FUN_005a2500(i32 a1, NUVEC *a, i32 a3, NUVEC *p, i32 a5, NUVEC *b,
                  NUVEC *out) {
  f32 d1, d2, t;
  d1 = NuVecDist(p, a, 0);
  d2 = NuVecDist(p, b, 0);
  t = d1 / (d1 + d2);
  out->x = (b->x - a->x) * t + a->x;
  out->y = (b->y - a->y) * t + a->y;
  out->z = (b->z - a->z) * t + a->z;
}

struct SndRec {
  char pad0[0x68];
  u16 flags;
  char pad6a[0x184 - 0x6a];
};
struct SndBank {
  SndRec *recs;
};
struct SndInst {
  char pad0[1];
  i8 slot;
  char pad2[0x2c - 2];
  f32 f2c;
};
struct SndRange {
  u16 id;
  i16 slot;
  f32 lo;
  f32 hi;
  i32 next;
};
struct SndRangeTbl {
  i32 count;
  SndRange r[1];
};
extern SndRangeTbl *g_a96378;

// STUB: LEGOBATMAN 0x005a25c0
static i32 Snd_RangeAllowed(SndBank *bank, SndInst *s, i32 id) {
  if (bank != 0 && s->slot != -1 && (bank->recs[s->slot].flags & 0x800)) {
    if (g_a96378 != 0 && g_a96378->count != 0) {
      SndRange *r = g_a96378->r;
      do {
        if (r->id != 0xffff && (i16)r->id == id && s->slot == r->slot) {
          if (s->f2c >= r->lo && s->f2c <= r->hi) {
            return 0;
          }
        }
        r++;
      } while (r[-1].next != 0);
    }
    return 1;
  }
  return 0;
}

extern i32 g_unk00a9637c;
extern u8 *Player[2];

// STUB: LEGOBATMAN 0x005a2640
i32 FUN_005a2640(u8 *obj, SndBank *bank, i32 id) {
  if (!(*(u32 *)((u8 *)WORLD->current_level + 0x64) & 0x200000) &&
      VehicleArea == 0)
    return 0;
  if (g_unk00a9637c != 0)
    return 0;
  if (obj[0x24c] != 0xff) {
    u8 *other;
    if ((obj[0x1fc] & 0x80)) {
      other = Player[0];
      if (obj == other)
        other = Player[1];
      else if (obj != Player[1])
        goto self;
      if (other != 0 && (other[0x1fc] & 0x80)) {
        if (!Snd_RangeAllowed(bank, (SndInst *)(other + 0x870), id))
          return 0;
      }
    }
  self:
    if (Snd_RangeAllowed(bank, (SndInst *)(obj + 0x870), id))
      return 1;
  }
  return 0;
}

struct CamResetView {
  u8 pad0[1];
  i8 b1;
  i16 w2;
  u8 pad4[0x1b8 - 4];
  i32 f1b8;
  f32 f1bc, f1c0;
  u8 pad1c4[4];
  f32 f1c8;
  u8 pad1cc[4];
  f32 f1d0, f1d4, f1d8, f1dc, f1e0, f1e4, f1e8, f1ec, f1f0, f1f4;
  u8 pad1f8[0x214 - 0x1f8];
  i8 b214;
  i8 b215;
};
struct CamResetLevel {
  u8 pad0[0xdb];
  u8 b0db;
  u8 b0dc;
};
struct CamResetWorld {
  u8 pad0[0x12c];
  CamResetLevel *level;
};
extern i32 MiniCutCam;
extern i32 ObstacleCamSpl;
extern void FUN_005a1720(CamResetView *cam);
extern void FUN_00616390(void);

// FUNCTION: LEGOBATMAN 0x005a26f0
void FUN_005a26f0(CamResetView *cam) {
  if (cam == 0) {
    cam = (CamResetView *)GameCam;
  }
  cam->f1c8 = 0.0f;
  cam->b215 = -1;
  cam->f1d0 = 0.0f;
  cam->b214 = -1;
  cam->f1d4 = 0.0f;
  cam->w2 = -1;
  cam->f1d8 = 0.0f;
  cam->b1 = -1;
  cam->f1dc = 1.0f;
  cam->f1c0 = 0.0f;
  cam->f1bc = 0.0f;
  ObstacleCamSpl = 0;
  MiniCutCam = 0;
  cam->f1e0 = (f32)((CamResetWorld *)WORLD)->level->b0db;
  cam->f1e4 = (f32)((CamResetWorld *)WORLD)->level->b0dc;
  cam->f1b8 = 0;
  cam->f1ec = 0.0f;
  cam->f1e8 = 0.0f;
  cam->f1f4 = 0.0f;
  cam->f1f0 = 0.0f;
  FUN_005a1720(cam);
  FUN_00616390();
}

// FUNCTION: LEGOBATMAN 0x005a27c0
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode) {
  if (camera == 0)
    camera = GameCam;
  if (!(duration > 0.0f) || camera->mode == -1)
    return;

  camera->blend_start_pitch = camera->desired_pitch;
  camera->blend_start_yaw = camera->desired_yaw;
  camera->blend_start_roll = camera->desired_roll;
  camera->blend_mode = mode == 0 ? 1 : 2;
  camera->previous_camera_mode = camera->previous_mode;
  camera->reset_blend = 1;
  camera->blend_curve = curve;
  camera->blend_time = 0.0f;
  camera->blend_duration = duration;
  camera->blend_start_target = camera->target;
  camera->blend_start_position = camera->desired_position;
  camera->blend_end_target = camera->target;
  camera->blend_end_position = camera->desired_position;
}

struct Unk5a28f0 {
  char pad0[0x1fc];
  i32 f1fc;
  char pad1[0x3c];
  f32 f23c;
};

// STUB: LEGOBATMAN 0x005a28f0
i32 FUN_005a28f0(Unk5a28f0 *cam) {
  if (cam == 0) {
    cam = (Unk5a28f0 *)GameCam;
  }
  return (u16)cam->f23c + cam->f1fc;
}
