// batman/, file unknown: hub functions near Hub_Reset.

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00492660
static void NuMtxSetRotationYInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x004927b0
static void NuMtxRotateXInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004928b0
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004929b0
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00492130
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00492160
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00492180
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004921c0
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00492380
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00492440
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00492460
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004925a0
static void NuMtxSetRotationXInline(f32 *m, i32 a);

void *Door_FindByName(WORLDINFO_s *wi, char *name);
GameObject_s *Unk0044c930(AISYS_s *aisys, char *name);

enum HubSwitchMode {};

// GLOBAL: LEGOBATMAN 0x009c9728
void *g_unk009c9728;
// GLOBAL: LEGOBATMAN 0x009c9720
i32 g_unk009c9720;
// GLOBAL: LEGOBATMAN 0x009c9724
f32 g_unk009c9724;

// Three {GameObject_s*, special} pairs at 0x009c9134, 0x10 apart.
// GLOBAL: LEGOBATMAN 0x009c9134
GameObject_s *g_unk009c9134;
// GLOBAL: LEGOBATMAN 0x009c9138
extern nuhspecial_s g_unk009c9138;
// GLOBAL: LEGOBATMAN 0x009c9144
GameObject_s *g_unk009c9144;
// GLOBAL: LEGOBATMAN 0x009c9148
extern nuhspecial_s g_unk009c9148;
// GLOBAL: LEGOBATMAN 0x009c9154
GameObject_s *g_unk009c9154;
// GLOBAL: LEGOBATMAN 0x009c9158
extern nuhspecial_s g_unk009c9158;

struct NUVEC4 {
  f32 x;
  f32 y;
  f32 z;
  f32 w;

  void NormaliseXYZ();
};

// STUB: LEGOBATMAN 0x00492ab0
#if 0
void *FUN_00492ab0(void *p) { return p; }
#endif

struct Vec4FromVec3 {
  f32 x, y, z, w;
  Vec4FromVec3 *Set(f32 *v);
};

// FUNCTION: LEGOBATMAN 0x00492ac0
Vec4FromVec3 *Vec4FromVec3::Set(f32 *v) {
  f32 b = v[1];
  f32 c = v[2];
  x = v[0];
  y = b;
  z = c;
  w = 1.0f;
  return this;
}

struct Vec4Rot_492b00 {
  f32 x, y, z, w;
  Vec4Rot_492b00 *Rot(const Vec4Rot_492b00 *o);
};

// FUNCTION: LEGOBATMAN 0x00492b00
Vec4Rot_492b00 *Vec4Rot_492b00::Rot(const Vec4Rot_492b00 *o) {
  f32 a = o->y;
  f32 b = o->z;
  f32 c = o->w;
  x = o->x;
  y = a;
  z = b;
  w = c;
  return this;
}

// FUNCTION: LEGOBATMAN 0x00492b50
void NUVEC4::NormaliseXYZ() { NuVec4NormInline(&x, &x); }

struct Byte5Setter {
  char pad0[5];
  char v;
  void Set(char c);
};

struct Vec4Copy_492b70 {
  float x, y, z, w;
  Vec4Copy_492b70 *Assign(const Vec4Copy_492b70 *o);
};

// FUNCTION: LEGOBATMAN 0x00492b70
Vec4Copy_492b70 *Vec4Copy_492b70::Assign(const Vec4Copy_492b70 *o) {
  x = o->x;
  y = o->y;
  z = o->z;
  w = o->w;
  return this;
}

struct Vec3Add_492ba0 {
  float x, y, z;
  Vec3Add_492ba0 *Add(const Vec3Add_492ba0 *o);
};

// FUNCTION: LEGOBATMAN 0x00492ba0
Vec3Add_492ba0 *Vec3Add_492ba0::Add(const Vec3Add_492ba0 *o) {
  x = o->x + x;
  y = o->y + y;
  z = o->z + z;
  return this;
}

struct nuvec_s;
struct numtx_s;
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

// STUB: LEGOBATMAN 0x00492c00
nuvec_s *Unk_00492c00(nuvec_s *out, nuvec_s *v, numtx_s *m) {
  NuVecMtxTransform(out, v, m);
  return out;
}

// FUNCTION: LEGOBATMAN 0x00492ca0
void Byte5Setter::Set(char c) { v = c; }

extern i32 g_unk009c9130;

struct GAMECAMERA_s;
extern GAMECAMERA_s *g_unk0095f624;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

struct Unk00492d90 {
  char pad0[0x38];
  f32 angle;
  char pad1[4];
  f32 one;
  void SetFromSin(f32 s);
};
// STUB: LEGOBATMAN 0x00492d90
void Unk00492d90::SetFromSin(f32 s) {
  i16 r = (i16)NuASin(s);
  i16 a = 0x4000;
  a -= r;
  angle = (f32)a * 0.0054931640625;
  one = 1.0f;
}

struct __declspec(align(16)) Vec3Tmp_492cb0 {
  f32 x, y, z, w;
};
struct Unk00492cb0 {
  char pad0[0x10];
  f32 x, y, z, w;
  void SetPos(const f32 *v);
};

// FUNCTION: LEGOBATMAN 0x00492cb0
void Unk00492cb0::SetPos(const f32 *v) {
  Vec3Tmp_492cb0 t;
  t.x = v[0];
  t.y = v[1];
  t.z = v[2];
  x = t.x;
  y = t.y;
  z = t.z;
  w = 1.0f;
}

struct Unk00492d00 {
  char pad0[0x20];
  f32 x, y, z, w;
  void SetPos(const f32 *v);
};

// FUNCTION: LEGOBATMAN 0x00492d00
void Unk00492d00::SetPos(const f32 *v) {
  Vec3Tmp_492cb0 t;
  t.x = v[0];
  t.y = v[1];
  t.z = v[2];
  x = t.x;
  y = t.y;
  z = t.z;
  w = 1.0f;
}

i32 Customiser_GetSlotState_00610300(i32 i);

// FUNCTION: LEGOBATMAN 0x00492e40
bool Hub_AnyCustomiserSlotState2() {
  return Customiser_GetSlotState_00610300(0) == 2 ||
         Customiser_GetSlotState_00610300(1) == 2;
}

// FUNCTION: LEGOBATMAN 0x00492e70
void Unk_00492e70(f32 duration, i32 mode) {
  GameCam_Blend(g_unk0095f624, duration, 0.0f, mode);
}

extern i32 g_unk009cf570;
extern i32 g_unk009cf574;
extern i32 g_unk009cf578;
extern i32 g_unk009cf57c;
extern f32 m_noFocusCameraTime;

// FUNCTION: LEGOBATMAN 0x00492ec0
void FUN_00492ec0(i32 a, i32 b) {
  f32 zero = 0.0f;
  if (a == 0) {
    g_unk009cf57c = 0;
    g_unk009cf578 = 0;
  }
  if (b != 0 && a != 0 && g_unk009cf578 == 0 && g_unk009cf57c == 0) {
    g_unk009cf57c = 1;
    g_unk009cf578 = 1;
  }
  if (a != 0) {
    if (g_unk009cf570 != 0) {
      g_unk009cf574 = b;
      g_unk009cf570 = a;
      return;
    }
  } else {
    m_noFocusCameraTime = zero;
  }
  GameCam_Blend(g_unk0095f624, 1.2f, zero, 1);
  g_unk009cf574 = b;
  g_unk009cf570 = a;
}

// FUNCTION: LEGOBATMAN 0x00492fb0
bool Hub_HasUnk009c9130() { return g_unk009c9130 != 0; }

void *CutScene_Find(void *cutscene_sys, char *name);
extern void *g_unk009c971c;

extern i32 FreePlay;
extern char *LDataList;
extern char *ADataList;
extern char *EDataList;
extern char *CurLevelData;
extern char *PrevLevelData;

// FUNCTION: LEGOBATMAN 0x00492fc0
void HubSelectLevelFromEvent(void) {
  if (FreePlay == 0 && CurLevelData[0xab] != -1 &&
      *(char *)(ADataList + CurLevelData[0xab] * 0xbc + 0x8f) == 0 &&
      CurLevelData[0xaa] != -1 &&
      *(i32 *)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) != 0) {
    PrevLevelData = CurLevelData;
    CurLevelData =
        LDataList +
        *(i16 *)(*(char **)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) +
                 0x60) *
            0x150;
  }
}
// write it here

// FUNCTION: LEGOBATMAN 0x00493060
void Unk_SetCutscene(char *name) {
  if (name) {
    g_unk009c971c = CutScene_Find(g_unk00960894->cutscene_sys, name);
  } else {
    g_unk009c971c = 0;
  }
}

extern i32 g_unk009c9f68;
extern i32 g_unk0099e384;
extern i32 g_unk009ca990;
extern i32 g_unk0095f834;
extern f32 g_unk00a97d74;
void *CutScene_QueueRequest(void *info, void *system, char *name, i32 extra);
void BackupMenu(void);
struct HubFadeType {
  i32 type;
};
struct HubFadeSystem {
  i32 SetFade(HubFadeType const &type, u32 frames);
  void SetStage(char stage);
};
extern HubFadeSystem g_unk00a97d6c;

// FUNCTION: LEGOBATMAN 0x004930a0
void Hub_StartLevelEntry(char *level) {
  i32 flag = 0;
  if (level[0xab] >= 0) {
    flag = *(i32 *)(ADataList + level[0xab] * 0xbc + 0x7c) & 0x800000;
  }
  CurLevelData = level;
  HubSelectLevelFromEvent();
  g_unk009c9f68 = 0;
  if (flag == 0 && g_unk009c971c != 0) {
    *(i16 *)((char *)g_unk009c971c + 0xf4) = *(i16 *)(CurLevelData + 0x62);
    CurLevelData = 0;
    CutScene_QueueRequest(g_unk009c971c,
                          *(void **)((char *)g_unk00960894 + 0x2af0), 0, 0);
    if (g_unk0099e384 != 0) {
      do {
        BackupMenu();
      } while (g_unk0099e384 != 0);
    }
  } else {
    g_unk009ca990 = 1;
    HubFadeType t;
    t.type = 6;
    g_unk00a97d6c.SetFade(t, 2);
    g_unk00a97d6c.SetStage(2);
    g_unk00a97d74 = 1.0f;
    g_unk0095f834 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x004931b0
// 8 bytes short: the conditional name select is laid out differently around the
// push of g_unk00960894
void Hub_SignalSwitchHeroVillain(HubSwitchMode mode) {
  if (mode == 1)
    g_unk009c9728 = Door_FindByName(g_unk00960894, "door_from_arkham");
  else
    g_unk009c9728 = Door_FindByName(g_unk00960894, "door_to_arkham");
  if (g_unk009c9728) {
    g_unk009c9720 = mode;
    g_unk009c9724 = 0.0f;
  }
}

void Arcade_AIKilled(i32);

void Arcade_PlayerKilled(i32 player_index, i32 extra);

extern i32 Arcade;

#include <stddef.h>

void ResetForceBack(void);

void SetForceBack(struct gameobject_s *, NUVEC *, f32, i32);

extern f32 HubForceBackRadius;

extern NUVEC HubForceBackPosition;

i32 Arcade_BothPlayersActive(void);

i32 GetMenuID();

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/hub.cpp

struct HubAreaEntry {
  i32 active;
  char pad4[0x30];
  i32 *key;
  char pad38[8];
};
struct HubAreaHdr {
  i32 active;
  char pad4[0x30];
  i32 *key;
  char pad38[8];
};
void *HubAreaInfo_Get();

extern i32 CHARCOUNT;
extern char *CDataList;
extern char *GCDataList;
extern i16 g_unk009363b4;
extern i16 g_unk009363b8;
extern i32 g_unk0096068c[2];
extern i32 HIGHGAMEOBJECT;
extern char *g_unk00ab364c;
extern "C" i32 Collection_Got(i32 id);
void *APICharacterLoaded(i32 id);

// FUNCTION: LEGOBATMAN 0x00493210
i32 Hub_FindFreeCharacter() {
  for (i32 i = 0; i < CHARCOUNT; i++) {
    if ((*(u32 *)(GCDataList + i * 0x240 + 0x148) & 0x200000) &&
        !(*(u32 *)(CDataList + i * 0x48 + 4) & 0x4002000) &&
        i != g_unk009363b4 && i != g_unk009363b8 && Collection_Got(i) &&
        APICharacterLoaded(i) && i != g_unk0096068c[0] &&
        i != g_unk0096068c[1]) {
      i32 n = HIGHGAMEOBJECT;
      i32 j = 0;
      if (n > 0) {
        char *o = g_unk00ab364c;
        do {
          if (o && *(i16 *)(o + 0x15b0) == i)
            goto next;
          j++;
          o += 0x1648;
        } while (j < n);
      }
      return i;
    }
  next:;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00493320
i32 Hub_HasAreaKey(i32 key) {
  HubAreaEntry *e = (HubAreaEntry *)HubAreaInfo_Get();
  if (e && e->active) {
    do {
      if (e->key && *e->key == key)
        return 1;
      e++;
    } while (e->active);
  }
  return 0;
}

struct TIMER;
extern TIMER JoinInTimer;
extern const char *g_unk00acaff8;
extern char Door_ExitName[];
extern f32 g_unk00a97d70;
extern i32 g_unk009c90a4;
extern i32 g_unk009cac58;
void MenuReset(void);
void ResetTimer(TIMER *timer, f32 reset_time);
i32 StartDoorPositions(void);
void NewGameMode();

struct HubSpecialView {
  char pad0[0x14];
  void **specials;        // 0x14
  HubSpecialView *parent; // 0x18
  char pad1c[0x70 - 0x1c];
  u8 count; // 0x70
};
extern "C" void NuSpecialSetVisibility(void *special, i32 visible);

extern char *g_unk009c59cc;
extern void **g_unk009ca180;
void FUN_005cd0b0(void *buildit);

struct HubE64 {
  int a;
  char pad[0x30];
  void **p34;
  char pad2[0x8];
};

// FUNCTION: LEGOBATMAN 0x00493360
void HubBuildits_Update() {
  int i = 0;
  int bit = 0;
  HubE64 *info = (HubE64 *)HubAreaInfo_Get();
  if (info != 0 && info[0].a != 0) {
    do {
      void **q = info[i].p34;
      if (q != 0) {
        if (*(u8 *)(g_unk009c59cc + 0x7bd8) & (1 << bit))
          FUN_005cd0b0(*q);
        bit++;
      }
      i++;
    } while (info[i].a != 0);
  }
  if (*(u8 *)(g_unk009c59cc + 0x7bd8) & 0x80) {
    if (g_unk009ca180 != 0)
      FUN_005cd0b0(*g_unk009ca180);
  }
}

// FUNCTION: LEGOBATMAN 0x00493400
static void Hub_SetSpecialsVisible(HubSpecialView *obj, i32 limit) {
  i32 i;
  if (obj->parent != 0)
    obj = obj->parent;
  for (i = 0; i < obj->count; i++) {
    if (obj->specials[i] != 0) {
      if (i < limit)
        NuSpecialSetVisibility((char *)obj->specials[i] + 4, 1);
      else
        NuSpecialSetVisibility((char *)obj->specials[i] + 4, 0);
    }
  }
}

void Hub_SetSpecialsVisible_User(HubSpecialView *obj, i32 limit) {
  Hub_SetSpecialsVisible(obj, limit);
}

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
void GizmoActivate(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 active, i32 b);
void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 b);

struct HubGizmoEntry {
  HubSpecialView *view;
};

struct HubE70 {
  int a;
  char pad[0x30];
  HubGizmoEntry *p34;
  char pad2[0x8];
};

// STUB: LEGOBATMAN 0x00493470
void FUN_00493470(WORLDINFO_s *arg) {
  i32 limit = *(u8 *)(g_unk009c59cc + 0x7bd6);
  WORLDINFO_s *world = arg;
  i32 i = 0;
  i32 bit = 0;
  HubE70 *info = (HubE70 *)HubAreaInfo_Get();
  if (info != 0 && info[0].a != 0) {
    do {
      if (info[i].p34 != 0) {
        if (GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)info[i].p34, 0, 0) ==
            0) {
          HubSpecialView *v = info[i].p34->view;
          if (v->count <= limit) {
            if ((*(u8 *)((char *)v + 0x7e) & 1) == 0) {
              GizmoActivate(world->gizmoSys2b0c, (GIZMO_s *)info[i].p34, 1, 0);
            }
          } else {
            GizmoSetVisibility(world->gizmoSys2b0c, (GIZMO_s *)info[i].p34, 0,
                               0);
            Hub_SetSpecialsVisible(v, limit);
          }
        }
        if (GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)info[i].p34, 0, 0) !=
            0) {
          *(u8 *)(g_unk009c59cc + 0x7bd8) |= (u8)(1 << bit);
        }
        bit++;
      }
      i++;
    } while (info[i].a != 0);
  }
}

// FUNCTION: LEGOBATMAN 0x004935c0
void FUN_004935c0() {
  MenuReset();
  ResetTimer(&JoinInTimer, 0.0f);
  NuStrCpy(Door_ExitName, g_unk00acaff8);
  StartDoorPositions();
  NewGameMode();
  g_unk00a97d70 = 1.0f;
  g_unk009c90a4 = 0;
  g_unk009cac58 = 1;
}

extern i32 hub_new_level;
extern char *LDataList;
extern char *ADataList;
extern char *g_unk009c59cc;
extern i32 g_unk009c90b8;
extern i32 g_unk009c90ac;

// FUNCTION: LEGOBATMAN 0x00493660
void FUN_00493660() {
  i32 area = *(char *)(LDataList + hub_new_level * 0x150 + 0xab);
  if ((*(i32 *)(ADataList + area * 0xbc + 0x7c) & 0x1000) == 0 &&
      *(char *)(g_unk009c59cc + area * 12 + 0x77db) != 0) {
    g_unk009c90b8 = 1;
  } else {
    g_unk009c90b8 = 0;
  }
  g_unk009c90ac = 0;
}

// FUNCTION: LEGOBATMAN 0x004942b0
void fun_00476210() {
  if (GetMenuID() == -1 && Arcade_BothPlayersActive() == 0) {
    SetForceBack(NULL, &HubForceBackPosition, HubForceBackRadius, 4);
  } else {
    ResetForceBack();
  }
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004942f0
void Arcade_Kill(i32 player_index, i32 killed_player) {
  if (Arcade != 0 && (player_index == 0 || player_index == 1)) {
    if ((killed_player == 0 || killed_player == 1)) {
      Arcade_PlayerKilled(player_index, 0);
    } else if (killed_player == -1) {
      Arcade_AIKilled(player_index);
    }
  }
}

#include <stddef.h>

// TCS layout, from saga-pc gameapi/gui/apimenu.h
typedef struct menu_s {     // size 0xe0
  f32 menu_time;            // 0x00
  f32 time_04;              // 0x04
  i16 selected_column;      // 0x08
  i16 selected_row;         // 0x0a
  i16 first_column;         // 0x0c
  i16 first_row;            // 0x0e
  i16 last_column;          // 0x10
  i16 last_row;             // 0x12
  i16 menu;                 // 0x14
  i8 previous_menu;         // 0x16
  i8 flags_17;              // 0x17
  f32 transition_time;      // 0x18
  f32 transition_duration;  // 0x1c
  f32 repeat_up_time;       // 0x20
  f32 repeat_down_time;     // 0x24
  f32 repeat_left_time;     // 0x28
  f32 repeat_right_time;    // 0x2c
  u8 repeat_up_count;       // 0x30
  u8 repeat_down_count;     // 0x31
  u8 repeat_left_count;     // 0x32
  u8 repeat_right_count;    // 0x33
  i32 selected_item;        // 0x34
  i32 selected_item_column; // 0x38
  i32 previous_item;        // 0x3c
  u32 buttons_held;         // 0x40
  u32 buttons_pressed;      // 0x44
  i32 column_count;         // 0x48
  i32 row_count;            // 0x4c
  i32 enter_state;          // 0x50
  i32 up_pressed;           // 0x54
  i32 down_pressed;         // 0x58
  i32 left_pressed;         // 0x5c
  i32 right_pressed;        // 0x60
  i32 confirm_pressed;      // 0x64
  i32 cancel_pressed;       // 0x68
  i32 up_held;              // 0x6c
  i32 down_held;            // 0x70
  i32 left_held;            // 0x74
  i32 right_held;           // 0x78
  u32 start_pressed;        // 0x7c
  u32 select_pressed;       // 0x80
  u32 action_04_pressed;    // 0x84
  u32 action_08_pressed;    // 0x88
  i32 draw_item;            // 0x8c
  f32 item_scale;           // 0x90
  f32 draw_x;               // 0x94
  f32 draw_y;               // 0x98
  f32 draw_z;               // 0x9c
  f32 draw_offset;          // 0xa0
  f32 centre_offset;        // 0xa4
  u8 reserved_a8[4];        // 0xa8
  i32 paused;               // 0xac
  i32 state_b0;             // 0xb0
  i32 state_b4;             // 0xb4
  i32 state_b8;             // 0xb8
  i32 state_bc;             // 0xbc
  i32 state_c0;             // 0xc0
  f32 *item_offsets;        // 0xc4
  f32 item_offset_scale;    // 0xc8
  u8 unknown_00cc[4];       // 0xcc
  f32 item_scale_x;         // 0xd0
  f32 item_spacing;         // 0xd4
  i32 input_disabled;       // 0xd8
  i32 state;                // 0xdc
} MENU;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, u32 alpha);

extern i32 menu_flash;

extern f32 STATSPOSY;

extern i16 dat_0088075c;

extern char **TTab;

extern i32 MenuStopDraw;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004943c0
extern "C" void Arcade_DrawEndMenu(MENU *menu) {
  if (MenuStopDraw != 0) {
    return;
  }
  SmartTextEx(TTab[dat_0088075c], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0,
              menu_flash ? 191 : 255, 0, 1.7f, 1, NULL, 0, 128);
}

struct APICHARACTERMODELLIST { // size 0x4
  i16 model_id;                // 0x0
  i16 unknown_02;              // 0x2
};

i32 qrand(void);
extern "C" i32 Collection_Got(i32 id);

extern u8 net_recievedFreePlayList;                  // 0x009cb358
extern i8 net_FreePlayModelCount;                    // 0x009cb359
extern APICHARACTERMODELLIST NetFreePlayModelList[]; // 0x009cb120
extern APICHARACTERMODELLIST FreePlayModelList[];    // 0x009ca018
extern APICHARACTERMODELLIST fplist[];               // 0x009c9188
extern i32 fpcount;                                  // 0x009c9180
extern i32 NextArea_FreePlay;                        // 0x00ab0884
extern i32 FreePlay;                                 // 0x00ab0894

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00494c70
i32 HubCopyNetworkFreePlayList(void) {
  if (net_recievedFreePlayList == 0) {
    return 0;
  }
  fpcount = 0;
  for (i32 i = 0; i < net_FreePlayModelCount; ++i) {
    FreePlayModelList[i] = NetFreePlayModelList[i];
    if (Collection_Got(NetFreePlayModelList[i].model_id) != 0) {
      fplist[fpcount++] = NetFreePlayModelList[i];
    }
  }
  fplist[fpcount].model_id = -1;
  if (fpcount > 3) {
    for (i32 shuffle = 0; shuffle < 64; ++shuffle) {
      i32 first = qrand() / (0xffff / (fpcount - 2) + 1);
      const i32 second = qrand() / (0xffff / (fpcount - 3) + 1);
      const i32 second_index = (second + first) % (fpcount - 2) + 2;
      first += 2;
      const APICHARACTERMODELLIST saved = fplist[first];
      fplist[first] = fplist[second_index];
      fplist[second_index] = saved;
    }
  }
  NextArea_FreePlay = 1;
  FreePlay = 1;
  return 1;
}

struct HUBAREAINFO;
HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);
extern i32 g_unk009c910c;
extern i32 g_unk009c96f4;

struct Customiser {
  static i32 LoadAll(WORLDINFO_s *);
};

extern f32 FRAMETIME;
i32 qrand(void);
extern u16 HubIconWibbleAngle[4];
extern f32 HubIconWibbleTime[4];
extern i32 HubIconWibbleRate[4];
// FUNCTION: LEGOBATMAN 0x00494e10
// from saga-pc legogame/hub.cpp
void HubUpdateIconWibble(void) {
  for (i32 i = 0; i < 4; ++i) {
    const f32 remaining = HubIconWibbleTime[i] - FRAMETIME;
    HubIconWibbleTime[i] = remaining;
    if (remaining <= 0) {
      HubIconWibbleRate[i] =
          (i32)(qrand() * (1.0f / 65535.0f) * 262144.0 - 131072.0);
      HubIconWibbleTime[i] = (f32)(qrand() * (1.0f / 65535.0f) * 2.0 + 1.0);
    }
    HubIconWibbleAngle[i] = (u16)(i32)((f64)HubIconWibbleAngle[i] +
                                       (f64)HubIconWibbleRate[i] * FRAMETIME);
  }
}

// STUB: LEGOBATMAN 0x00495d20
void FUN_00495d20(WORLDINFO_s *wi) { Customiser::LoadAll(wi); }

// FUNCTION: LEGOBATMAN 0x004963e0
i32 Unk_004963e0(void) {
  if (g_unk009c9130 != 0) {
    return g_unk009c96f4;
  }
  HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(g_unk009c910c);
  if (info) {
    return *(i32 *)((char *)info + 0x3c);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00496420
void Unk_00496420(void) {}

extern "C" int NuSPrintf(char *buf, char *fmt, ...);
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
i32 FUN_0073c990(f64 v);
void FUN_0040150a(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, i32 d);
extern f32 g_unk00966830;
extern f32 g_unk00966834;
extern f32 g_unk00966838;
extern f32 g_unk0093ea0c;

// STUB: LEGOBATMAN 0x00497870
static void Hub_DrawCounter(i32 cur, f32 x, f32 y, i32 max, f32 a) {
  char buf[32];
  NuSPrintf(buf, "%i/%i", cur, max);
  FUN_006c2fd0(buf, x, y, 1.0f, g_unk00966834 * g_unk0093ea0c, g_unk00966834,
               g_unk00966834, 0, 0xff, 0, 0x7f, (u8)(i32)(a * 128.0));
  FUN_0040150a(x, g_unk00966830 + y - g_unk00966838, 100, 100,
               NuSinApprox(FUN_0073c990(a * 16384.0)), 1.0f, a, 0);
}

// FUNCTION: LEGOBATMAN 0x00497d70
void InitializeDummyChars(WORLDINFO_s *wi) {
  g_unk009c9134 = Unk0044c930(wi->aiSys2bf8, "dummychar_1");
  NuSpecialFind(wi->scn140, &g_unk009c9138, "batCar_door", 0);
  g_unk009c9144 = Unk0044c930(wi->aiSys2bf8, "dummychar_3");
  NuSpecialFind(wi->scn140, &g_unk009c9148, "batBoat_door", 0);
  g_unk009c9154 = Unk0044c930(wi->aiSys2bf8, "dummychar_5");
  NuSpecialFind(wi->scn140, &g_unk009c9158, "batWing_door", 0);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_hub_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_hub_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_hub_unk(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004921c0(f32 a) { return NuASin(a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004927b0(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004925a0(f32 *v, i32 i) {
  NuMtxSetRotationXInline(v + 64, i);
}

extern f32 goldbricktime;

extern f32 cointotaltime;

extern f32 statstime;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00498790
extern "C" void Hub_ClearStats(void) {
  statstime = 0.0f;
  cointotaltime = 0.0f;
  goldbricktime = 0.0f;
}

extern i32 HubMiniKitArea;

extern f32 HubMiniKitPanelTime;

extern i32 HubEpisode;

extern f32 HubStatsTime;

extern i32 HubLastArea;

extern f32 HubEpisodeTime;

extern i32 HubArea;

extern f32 HubAreaTime;

struct Hub4988f0Inner {
  char pad0[0x1a];
  u8 episode;
};
struct Hub4988f0Obj {
  char pad0[0x18];
  Hub4988f0Inner *inner;
};
i32 Episode_CountOpenAreas(i32 episode, i32 area);
void FUN_0060cfb0();
void Hint_CancelCurrent(void);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);
extern Hub4988f0Obj *g_unk00acb6c8;

// FUNCTION: LEGOBATMAN 0x004988f0
void Unk_004988f0(Hub4988f0Obj *obj) {
  if (obj && obj->inner && Episode_CountOpenAreas(obj->inner->episode, -1)) {
    FUN_0060cfb0();
    g_unk00acb6c8 = obj;
    NewMenuBatte(0x10, -1, -1);
    Hint_CancelCurrent();
  }
}

// FUNCTION: LEGOBATMAN 0x00499190
i32 Unk_00499190() {
  i32 id = GetMenuID();
  if (id == 13 || id == 12 || id == 14 || id == 15 || id == 17 || id == 18 ||
      id == 19 || id == 16 || id == 8) {
    return 1;
  }
  return 0;
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004991e0
extern "C" void Hub_ResetPanel(void) {
  HubAreaTime = 0.0f;
  HubArea = -1;
  HubEpisodeTime = 0.0f;
  HubLastArea = -1;
  HubStatsTime = 0.0f;
  HubEpisode = -1;
  HubMiniKitPanelTime = 0.0f;
  HubMiniKitArea = -1;
}

struct APICHARACTERMODELLIST_s {
  i16 model_id;
  u8 load;
  u8 pad03;
};
struct EXTRAMODEL_s;

// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x00936434
extern i16 g_unk00936434;
// GLOBAL: LEGOBATMAN 0x009363f4
extern i16 g_unk009363f4;
// GLOBAL: LEGOBATMAN 0x009363ac
extern EXTRAMODEL_s *g_unk009363ac;
// GLOBAL: LEGOBATMAN 0x00aca8c4
extern i32 g_unk00aca8c4;
// GLOBAL: LEGOBATMAN 0x00aca894
extern u8 *HubLDataBytes;
// GLOBAL: LEGOBATMAN 0x00acb6c0
extern i32 g_unk00acb6c0;
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
// GLOBAL: LEGOBATMAN 0x00960684
extern i32 g_unk00960684[2];
// GLOBAL: LEGOBATMAN 0x0096068c
extern i32 g_unk0096068c[2];
// GLOBAL: LEGOBATMAN 0x009c90c0
extern APICHARACTERMODELLIST_s Hub_ModelList[16];
// GLOBAL: LEGOBATMAN 0x00ab36f8
extern i16 g_unk00ab36f8[3];

void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count,
                          EXTRAMODEL_s *extra, i16 *out, i32 max);

// STUB: LEGOBATMAN 0x004998e0
void Hub_MakeModelList(AREADATA_s *area) {
  i32 count;
  i32 *pair;
  i16 extra[16];
  i32 end = -1;
  i32 idx = g_unk00aca8c4;

  if (idx > end) {
    if (g_unk00960684[0] < 0) {
      g_unk00960684[0] = g_unk009363bc;
    }
    if (g_unk00960684[1] < 0) {
      g_unk00960684[1] = g_unk009363c0;
    }
    if (g_unk0096068c[0] < 0) {
      g_unk0096068c[0] = g_unk00936434;
    }
    if (g_unk0096068c[1] < 0) {
      g_unk0096068c[1] = g_unk009363f4;
    }
    if (g_unk00960684[0] == g_unk00960684[1]) {
      if (g_unk00960684[0] == g_unk009363bc) {
        g_unk00960684[1] = g_unk009363c0;
      } else {
        g_unk00960684[0] = g_unk009363bc;
      }
    }
    if (g_unk0096068c[0] == g_unk0096068c[1]) {
      if (g_unk0096068c[0] == g_unk00936434) {
        g_unk0096068c[1] = g_unk009363f4;
      } else {
        g_unk0096068c[0] = g_unk00936434;
      }
    }
    if (NuStrIStr((char *)(HubLDataBytes + idx * 0x150 + 0x40), "batcave_f") !=
        0) {
      pair = g_unk0096068c;
    } else {
      pair = g_unk00960684;
    }
    pair = g_unk00acb6c0 != 0 ? 0 : pair;
    if (pair != 0) {
      PlayerID[0] = pair[0];
      PlayerID[1] = pair[1];
    }
  }
  Hub_ModelList[1].load = 1;
  Hub_ModelList[0].load = 1;
  if (NuStrIStr((char *)(HubLDataBytes + g_unk00aca8c4 * 0x150 + 0x40),
                "batcave_a") != 0) {
    Hub_ModelList[2].load = 1;
    Hub_ModelList[3].load = 1;
    count = 4;
    if (g_unk00acb6c0 == 2) {
      Hub_ModelList[0].model_id = g_unk0096068c[0];
      Hub_ModelList[1].model_id = g_unk0096068c[1];
      Hub_ModelList[2].model_id = g_unk00960684[0];
      Hub_ModelList[3].model_id = g_unk00960684[1];
    } else {
      Hub_ModelList[0].model_id = g_unk00960684[0];
      Hub_ModelList[1].model_id = g_unk00960684[1];
      Hub_ModelList[2].model_id = g_unk0096068c[0];
      Hub_ModelList[3].model_id = g_unk0096068c[1];
    }
  } else {
    Hub_ModelList[0].model_id = PlayerID[0];
    Hub_ModelList[1].model_id = PlayerID[1];
    count = 2;
  }
  if (area != 0) {
    APICHARACTERMODELLIST_s *entry =
        *(APICHARACTERMODELLIST_s **)((u8 *)area + 0xac);
    if (entry != 0 && count < 16) {
      do {
        if (entry->model_id == end) {
          break;
        }
        Hub_ModelList[count].model_id = entry->model_id;
        Hub_ModelList[count].load = 1;
        Hub_ModelList[count].pad03 = 0;
        count++;
        entry++;
      } while (count < 16);
    }
  }
  Hub_ModelList[count].model_id = end;
  ExtraModels_MakeList(Hub_ModelList, count, g_unk009363ac, extra, 16);
  if (extra[0] != end) {
    i16 *p = extra;
    while (count < 16) {
      Hub_ModelList[count].model_id = *p;
      Hub_ModelList[count].load = 1;
      count++;
      p++;
      if (*p == end) {
        break;
      }
    }
  }
  Hub_ModelList[count].model_id = end;
  g_unk00ab36f8[0] = Hub_ModelList[0].model_id;
  g_unk00ab36f8[1] = Hub_ModelList[1].model_id;
  g_unk00ab36f8[2] = end;
}

struct HubCharInfo {
  char pad0[0x64];
  i32 flags;
  i32 bit;
};
struct HubObjView {
  char pad0[0x12c];
  HubCharInfo *info;
};
extern HubCharInfo *g_9ca7a4;
extern HubCharInfo *g_9ca7ac;
extern HubCharInfo *g_9ca7b0;
extern HubCharInfo *g_9ca7b8;
i32 Players_AveragePos(f32 *position, void *socket_position);

// FUNCTION: LEGOBATMAN 0x00499c60
i32 Hub_CheckPlayerArea(HubObjView *o) {
  f32 pos[3];
  if (o->info->flags & 0x1000000) {
    if (Players_AveragePos(pos, 0)) {
      if (o->info == g_9ca7a4 && pos[2] < -20.0f) {
        return 0;
      }
      if (o->info == g_9ca7ac || o->info == g_9ca7b0 || o->info == g_9ca7b8) {
        return 0;
      }
    }
    return 1;
  }
  return 0;
}

extern i32 Hub_Unk4017c6(HubObjView *o);

// FUNCTION: LEGOBATMAN 0x00499cf0
i32 Hub_CheckPlayerFlag(HubObjView *o) {
  if (o->info->flags & 0x1000000) {
    if (!Hub_Unk4017c6(o)) {
      return 1;
    }
  }
  return 0;
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00499d30
extern "C" i32 Hub_PanelBusy(void) {
  return HubArea != -1 || HubLastArea != -1 || HubMiniKitArea != -1 ||
         HubEpisode != -1;
}

// GLOBAL: LEGOBATMAN 0x0094c070
extern u32 g_unk0094c070;

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the custom aspect is
// kept.
struct PC_DEVICE_BACKEND { // size 0x700
  u8 pad00[0x630];         // 0x000
  f32 custom_aspect;       // 0x630

  f32 GetActiveAspect();
};

// 0: 4:3, 1: 16:9, 2: 16:10, 3: custom.
// FUNCTION: LEGOBATMAN 0x00492c30
f32 PC_DEVICE_BACKEND::GetActiveAspect() {
  switch (g_unk0094c070) {
  case 0:
    return 4.0f / 3.0f;
  case 1:
    return 16.0f / 9.0f;
  case 2:
    return 1.6f;
  case 3:
    return custom_aspect;
  default:
    return 4.0f / 3.0f;
  }
}

i32 qrand(void);

// GLOBAL: LEGOBATMAN 0x009c9734
extern u16 g_unk009c9734[4];
// GLOBAL: LEGOBATMAN 0x009c973c
extern f32 g_unk009c973c[4];

// FUNCTION: LEGOBATMAN 0x00494dd0
void fun_00476b70() {
  for (i32 i = 0; i < 4; i++) {
    g_unk009c9734[i] = qrand();
    g_unk009c973c[i] = 0.0f;
  }
}

extern i32 g_unk009c96cc;

f32 FUN_0068fd60(f32 base, f32 exponent);
extern i32 g_unk009c910c;
extern char *g_unk009c59cc;
struct HubAreaSaveView {
  char pad0[5];
  u8 b5;
  char pad6;
  u8 flags7;
  char pad8[4];
};
extern HubAreaSaveView *Game_AreaSave;

// STUB: LEGOBATMAN 0x00499d70
i32 FUN_00499d70() {
  i32 mult;
  if (*(u8 *)(g_unk009c59cc + 0x7be0) != 0) {
    u8 n = *(u8 *)(g_unk009c59cc + 0x7be0);
    f32 e = n >= 4 ? 4.0f : (f32)n;
    mult = (i32)FUN_0068fd60(5.0f, e);
  } else {
    mult = 1;
  }
  u32 cost = (10 - Game_AreaSave[g_unk009c910c].b5) * mult * 1000;
  g_unk009c96cc = cost;
  if (*(u8 *)(g_unk009c59cc + g_unk009c910c * 12 + 0x77de) == 0 &&
      (Game_AreaSave[g_unk009c910c].flags7 & 4) == 0 &&
      *(u32 *)(g_unk009c59cc + 0x7bd0) > cost) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00499e50
i32 Hub_GetUnk009c96cc() { return g_unk009c96cc; }

// FUNCTION: LEGOBATMAN 0x00499e60
i32 Unk_00499e60(i32 area) { return (Game_AreaSave[area].flags7 >> 2) & 1; }

struct HubAreaInfoView {
  char pad0[0x20];
  char *obj;
};

// STUB: LEGOBATMAN 0x00499e80
i32 Hub_GetAreaValue(i32 area) {
  HUBAREAINFO *info;
  i32 flags;
  i32 bit;
  if (Game_AreaSave[area].flags7 & 4) {
    return 10;
  }
  info = HubAreaInfo_FindFromAreaIndex(area);
  if (info != NULL) {
    flags = *(i32 *)(*(char **)((char *)info + 0x20) + 0x7c);
    bit = flags & 4;
    if (bit != 0 && (flags & 0x4000) != 0) {
      return *(u8 *)(g_unk009c59cc + 0x7bdc);
    }
    if (bit != 0 && (flags & 0x8000) != 0) {
      return *(u8 *)(g_unk009c59cc + 0x7bdd);
    }
  }
  return *(u8 *)(g_unk009c59cc + area * 12 + 0x77dd);
}

struct Area00499f20 {
  char pad0[0x7c];
  u32 flags;
};
struct World00499f20 {
  char pad0[0x130];
  Area00499f20 *area;
};
extern World00499f20 *WORLD;
extern i16 g_unk009cd710;
extern i16 g_unk009cd714;
extern i16 g_unk009cda5c;
extern i16 g_unk009cda60;
extern i16 g_unk009cda64;
extern i16 g_unk009cda68;

// FUNCTION: LEGOBATMAN 0x00499f20
void FUN_00499f20(i32 unused, i32 *a, i32 *b) {
  if (a != NULL) {
    *a = g_unk009cd710;
    if (WORLD->area != NULL) {
      u32 f = WORLD->area->flags;
      if (f & 0x4000) {
        *a = g_unk009cda5c;
      } else if (f & 0x8000) {
        *a = g_unk009cda64;
      }
    }
  }
  if (b != NULL) {
    *b = g_unk009cd714;
    if (WORLD->area != NULL) {
      u32 f = WORLD->area->flags;
      if (f & 0x4000) {
        *b = g_unk009cda60;
        return;
      }
      if (f & 0x8000) {
        *b = g_unk009cda68;
      }
    }
  }
}

extern u32 g_unk0095f738;
extern u32 g_unk0095f73c;
extern u32 g_unk0095f778;
extern u32 g_unk0095f77c;
extern i32 g_unk009c9700;
extern i32 g_unk009c9704;
extern i32 g_unk009c9708;
extern f32 g_unk009c96fc;
extern f32 g_unk009c96f8;
extern f32 g_unk009c96f0;
extern i32 g_unk009c96ec;
extern f32 g_unk009c90b0;
extern f32 g_unk009c912c;
extern f32 g_unk009cca78;
extern u8 g_unk00aca818[];
extern u8 g_unk00aca82e;
extern f32 g_unk00aca848;
extern u8 *g_unk00aca594;
extern i32 g_unk00acb6dc;
extern i32 g_unk00aca560;
extern char *g_unk00aca554;
extern nuvec_s g_unk0093ea38;
struct HubPadView {
  u32 held;
  u32 pressed;
  char pad8[0x58];
};
extern HubPadView g_unk00a9638c[2];
i32 TriggerAutoSave(void);
void PlaySfx(char *name, struct nuvec_s *position);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk49b2e0Inner {
  i16 f0;
  char pad2[0x1c - 2];
  i16 f1c;
};
struct Unk49b2e0Area {
  Unk49b2e0Inner *f0;
  char pad4[0x16 - 4];
  u8 f16;
};
Unk49b2e0Area *FUN_00401023(char *area);
extern Unk49b2e0Area g_unk009c58b8;
extern i32 g_unk0096067c;
extern i32 g_unk00960680;
extern u16 g_unk00aca814;
extern u16 g_unk00aca816;
extern f32 g_unk009c90bc;
extern i32 g_unk009c9124;
extern i32 g_unk009c911c;
extern f32 g_unk009c90a0;
extern i32 g_unk009c9120;
extern f32 g_unk009cacb0;
extern f32 g_unk009caca8;
extern f32 g_unk009cacdc;
extern f32 g_unk009cac94;
extern f32 g_unk009cacb4;
extern f32 g_unk009cacac;
extern f32 g_unk009cace0;
extern f32 g_unk009cac98;
extern i32 g_unk009c96b0;
void FUN_004949e0(i32 a, i32 b);

// STUB: LEGOBATMAN 0x0049b2e0
void FUN_0049b2e0(i32 area, i32 a, i32 b) {
  Unk49b2e0Area *p = (Unk49b2e0Area *)(g_unk00aca554 + area * 0xbc);
  if (*(u8 *)((char *)p + 0x7c) & 1)
    p = FUN_00401023((char *)p);
  else
    p = &g_unk009c58b8;
  if (p->f16 & 1) {
    if (a == -1)
      a = p->f0->f0;
    if (b == -1)
      b = p->f0->f1c;
  } else {
    b = -1;
    a |= b;
  }
  FUN_004949e0(a, b);
  if (a != -1 && b != -1) {
    g_unk00aca814 = (u16)a;
    g_unk00aca816 = (u16)b;
  } else {
    g_unk00aca814 = (u16)g_unk0096067c;
    g_unk00aca816 = (u16)g_unk00960680;
  }
  g_unk009c90bc = 0.0f;
  g_unk009c9124 = 0;
  g_unk009c911c = 0;
  g_unk009c90a0 = 1.0f;
  g_unk009c9120 = 0;
  g_unk009cacb0 = 0.0f;
  g_unk009caca8 = 0.0f;
  g_unk009cacdc = 0.0f;
  g_unk009cac94 = 0.0f;
  g_unk009cacb4 = 0.0f;
  g_unk009cacac = 0.0f;
  g_unk009cace0 = 0.0f;
  g_unk009cac98 = 0.0f;
  for (i32 i = 0; i < 4; i++) {
    g_unk009c9734[i] = qrand();
    g_unk009c973c[i] = 0.0f;
  }
  g_unk009c96b0 = area;
}

extern char g_unk009ca3c0[], g_unk009ca3cc[], g_unk009ca3d8[], g_unk009ca3e4[],
    g_unk009ca3f0[], g_unk009ca3fc[], g_unk009ca408[], g_unk009ca414[],
    g_unk009ca420[];
extern i32 AREACOUNT;

// STUB: LEGOBATMAN 0x0049d190
char *FUN_0049d190(i32 area, i32 mode) {
  char *list[72];
  i32 count;
  i32 i;
  i32 j;
  if (*(u8 *)(g_unk009c59cc + area * 12 + 0x77de) == 0 &&
      (*(u8 *)((char *)Game_AreaSave + area * 12 + 7) & 4) == 0) {
    return 0;
  }
  count = 0;
  for (i = 0; i < AREACOUNT; i++) {
    char *a = ADataList + i * 0xbc;
    if (*(u8 *)(a + 0x7a) > 0) {
      list[count++] = a;
    }
  }
  if (count > 1)
    for (i = count - 1; i > 0; i--) {
      for (j = 0; j < i; j++) {
        char *p = list[j];
        char *q = list[j + 1];
        if (*(u8 *)(p + 0x7a) > *(u8 *)(q + 0x7a)) {
          u8 t = *(u8 *)(p + 0x7a);
          *(u8 *)(p + 0x7a) = *(u8 *)(q + 0x7a);
          *(u8 *)(q + 0x7a) = t;
        }
      }
    }
  u8 v = *(u8 *)(g_unk009c59cc + area * 12 + 0x77dc);
  for (i = 0; i < count; i++) {
    if (v < *(u8 *)(list[i] + 0x7a) &&
        (i == 0 || v >= *(u8 *)(list[i - 1] + 0x7a))) {
      if (mode == 0) {
        if (i == 0)
          return g_unk009ca3c0;
        if (i == 1)
          return g_unk009ca3cc;
        return i == 2 ? g_unk009ca3d8 : 0;
      } else if (mode == 1) {
        if (i == 0)
          return g_unk009ca414;
        if (i == 1)
          return g_unk009ca3e4;
        return i == 2 ? g_unk009ca3fc : 0;
      } else if (mode == 2) {
        if (i == 0)
          return g_unk009ca420;
        if (i == 1)
          return g_unk009ca3f0;
        return i == 2 ? g_unk009ca408 : 0;
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0049e300
void Hub_UpdateKit(void) {
  i32 cancel = 0;
  i32 left = 0;
  i32 right = 0;
  if (g_unk009c9704 != 0) {
    g_unk009c9700 = 0;
    g_unk009c9704 = 0;
    g_unk009c9708 = 0;
    cancel = 1;
  }
  if (g_unk009c96fc <= 0.0f) {
    for (i32 i = 0; i < 2; i++) {
      if (g_unk00aca818[i] == 0) {
        continue;
      }
      u32 held = g_unk00a9638c[i].held;
      if ((held & g_unk0095f738) != 0 && (g_unk0095f73c & held) == 0) {
        left++;
      } else if ((g_unk0095f73c & held) != 0 && (held & g_unk0095f738) == 0) {
        right++;
      }
      if ((g_unk00a9638c[i].pressed & g_unk0095f77c) != 0) {
        if ((g_unk00aca594[g_unk009c910c * 12 + 7] & 4) != 0 &&
            g_unk009c9708 != 0) {
          if (TriggerAutoSave() != 0) {
            g_unk009c9708 = 0;
            cancel = 1;
          } else if (g_unk009c9704 == 0) {
            NewMenuBatte(0x3e8, -1, -1);
            g_unk009c9704 = 1;
          }
        } else {
          cancel = 1;
        }
      }
      if (g_unk00acb6dc != 0 &&
          (g_unk00a9638c[i].pressed & g_unk0095f778) != 0) {
        if (FUN_00499d70() != 0) {
          FUN_0060cfb0();
          Hint_CancelCurrent();
          NewMenuBatte(0xf, 1, -1);
          g_unk009c9700 = 1;
        } else if ((g_unk00aca594[g_unk009c910c * 12 + 7] & 4) == 0) {
          g_unk009cca78 = 1.5f;
          PlaySfx("Shop_NotEnufMuny", 0);
        }
      }
    }
  }
  i32 prev = g_unk009c96ec;
  i32 idx = prev;
  if (left != 0 && right == 0) {
    g_unk009c96f8 = -1.0f;
    i32 n = 0;
    do {
      idx--;
      if (idx < 0) {
        idx = g_unk00aca560;
      }
      if (++n >= g_unk00aca560) {
        break;
      }
    } while ((*(u8 *)(g_unk00aca554 + idx * 0xbc + 0x7c) & 0x10) == 0);
  } else if (right != 0 && left == 0) {
    g_unk009c96f8 = 1.0f;
    i32 n = 0;
    do {
      idx++;
      if (idx >= g_unk00aca560) {
        idx = 0;
      }
      if (++n >= g_unk00aca560) {
        break;
      }
    } while ((*(u8 *)(g_unk00aca554 + idx * 0xbc + 0x7c) & 0x10) == 0);
  } else {
    goto after;
  }
  g_unk009c96ec = idx;
  if (idx != prev) {
    g_unk009c96f0 = 0.0f;
    g_unk009c96fc = 1.0f;
    PlaySfx("JForcePush", &g_unk0093ea38);
  }
after:
  if (cancel != 0) {
    GameAudio_PlaySfx(0x44, NULL, 0, 0);
    MenuReset();
    g_unk009c90b0 = 0.0f;
    g_unk009c910c = -1;
    g_unk009c912c = 0.0f;
    g_unk00aca82e = 1;
    g_unk00aca848 = 0.6f;
  }
}
