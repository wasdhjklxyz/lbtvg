// batman/unk_004dbbc0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004dbbc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004dbc80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004dbca0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004dbcd0
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x004dbd60
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x004dbd80
static void NuPrimPopCoordSystemInline(void);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004dbbc0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004dbcd0(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004dbd60(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

void Arcade_ResetPanel();

extern f32 goldbricktime;

extern f32 CoinTotalScale;

extern f32 cointotaltime;

extern f32 DrawCoinTotalTime;

extern f32 RedBrickScale;

extern f32 DrawRedBrickTime;

extern f32 redbrickslidetime;

extern f32 BuildUpScale;

extern f32 builduptime;

extern f32 DrawBuildUpTime;

extern f32 MiniKitScale;

extern f32 DrawMiniKitTime;

extern f32 statstime;

extern i32 dat_00aca904;
extern f32 dat_00aca890;

extern f32 g_unk009437d8;
extern f32 g_unk009437dc;
extern f32 g_unk009c8f24[];

// FUNCTION: LEGOBATMAN 0x004dbdd0
f32 FUN_004dbdd0(i32 index) {
  if (index == -1) {
    return g_unk009437d8;
  }
  if (index != 0 && index != 1) {
    return g_unk009437d8;
  }
  return g_unk009437d8 +
         (g_unk009437dc - g_unk009437d8) *
             (1.0f -
              (NuSinApprox(0x4000 - (i32)(g_unk009c8f24[index] * -32768.0)) +
               1.0f) *
                  0.5);
}

// FUNCTION: LEGOBATMAN 0x004dd4d0
void PanelAddWobble(f32 *value) {
  if (dat_00aca904 != 0) {
    *value += NuSinApprox((i32)(dat_00aca890 * 16384.0)) * 0.1f;
  }
}

struct WorldView04de700 {
  char pad0[0x12c];
  struct {
    char pad[0x64];
    u32 flags;
  } *f12c;
  char pad1[0x2b08 - 0x130];
  char *splines;
};
extern WorldView04de700 *WORLD;
struct NUVEC;
struct NUGSPLINE;
i32 OutSideSplineArea(NUVEC *position, NUGSPLINE *spline, NUVEC *edge_end,
                      NUVEC *a, i32 b);

extern f32 g_unk00965308;
extern f32 g_unk0094385c;
extern double g_unk00851110;
extern "C" int NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *dst, const char *src);
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text);
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

// FUNCTION: LEGOBATMAN 0x004dd510
void FUN_004dd510(f32 y, f32 time, f32 limit, i32 flag, i32 show_hours) {
  char time_buf[256];
  char text[256];
  Text_MakeTime(time, show_hours, 1, 1, time_buf);
  u32 g;
  if (limit <= 0.0f || time < limit) {
    g = 0xbf;
  } else {
    g = 0x1f;
  }
  f32 scale = g_unk00965308;
  FUN_006c2fd0(time_buf, 0.0f, y, 1.0f, scale, scale, scale, 0, 0xff, g, 0,
               0x80);
  if (limit > 0.0f) {
    Text_MakeTime(limit, show_hours, 1, 1, time_buf);
    NuStrCpy(text, (char *)0x854448);
    NuStrCat(text, time_buf);
    NuStrCat(text, (char *)0x854444);
    scale = g_unk00965308 * g_unk00851110;
    f32 x = flag == 0 ? -g_unk0094385c : g_unk0094385c;
    x += y;
    FUN_006c2fd0(text, 0.0f, x, 1.0f, scale, scale, scale, 0, 0xff, 0xff, 0xff,
                 0x30);
  }
}

// STUB: LEGOBATMAN 0x004de700
i32 FUN_004de700(char *obj) {
  if (WORLD->f12c->flags & 0x800) {
    return 1;
  }
  for (i32 i = 0x4c; i <= 0x5c; i += 4) {
    struct Slot {
      int v;
    } *s = (Slot *)(WORLD->splines + i);
    if (s->v != 0) {
      if (OutSideSplineArea((NUVEC *)(obj + 0x80), *(NUGSPLINE **)s, 0, 0, 0) ==
          0) {
        return 1;
      }
    }
  }
  return 0;
}

f32 NuFmod(f32 a, f32 b);
i32 FUN_0073c990(f32 v);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, u32 alpha);
extern f32 g_unk00a96028, g_unk009437cc, g_unk009437d0;
extern char **TTab;
extern i16 g_unk009cd9d4;

// STUB: LEGOBATMAN 0x004de800
void FUN_004de800(f32 a) {
  f32 s = (f32)(NuSinApprox(FUN_0073c990(
                    (f32)(NuFmod(g_unk00a96028, 0.5f) * 2.0f * 65536.0))) *
                    0.2 +
                0.5);
  SmartTextEx(TTab[g_unk009cd9d4], 0.0f, g_unk009437cc, 1.0f, g_unk009437d0,
              g_unk009437d0, g_unk009437d0, 0, 0xff, 0xff, 0xff, 1.5f, 1, 0, 0,
              FUN_0073c990(s * 128.0 * a));
}

// from saga-pc legogame/panel.cpp
// FUNCTION: LEGOBATMAN 0x004dfbc0
void Panel_Clear() {
  statstime = 0.0f;
  DrawMiniKitTime = 0.0f;
  MiniKitScale = 1.0f;
  DrawBuildUpTime = 0.0f;
  builduptime = 0.0f;
  BuildUpScale = 1.0f;
  redbrickslidetime = 0.0f;
  DrawRedBrickTime = 0.0f;
  RedBrickScale = 1.0f;
  DrawCoinTotalTime = 0.0f;
  cointotaltime = 0.0f;
  CoinTotalScale = 1.0f;
  goldbricktime = 0.0f;
  Arcade_ResetPanel();
}

// GLOBAL: LEGOBATMAN 0x00ab39c4
extern i32 g_unk_00ab39c4;
// GLOBAL: LEGOBATMAN 0x00ab39c8
extern i32 g_unk_00ab39c8;
// FUNCTION: LEGOBATMAN 0x004dfe10
void Unk_SetPair_004dfe10(i32 a, i32 b) {
  g_unk_00ab39c4 = a;
  g_unk_00ab39c8 = b;
}

extern i32 g_unk0094c070;
extern i32 g_unk009d0efc;
extern f32 g_unk00943794;
extern f32 g_unk00943798;
extern f32 g_unk00943898;
extern f32 g_unk0094389c;
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;

extern "C" int NuSPrintf(char *buf, char *fmt, ...);
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern f32 FRAMETIME;
extern f32 g_unk0094388c;
extern f32 g_unk00943890;
extern f32 g_unk00943894;
extern f32 g_unk009606c0;
extern f32 g_unk00a97d70;

// FUNCTION: LEGOBATMAN 0x004e0af0
void FUN_004e0af0(i32 value, i32 flag, i32 reset) {
  char buf[16];
  if (reset != 0) {
    g_unk00943890 = 1.0f;
    g_unk00943894 = 0.0f;
    return;
  }
  if (flag != 0) {
    g_unk00943890 = 2.0f;
  }
  g_unk00943890 = SeekLinearF(g_unk00943890, 1.0f, FRAMETIME + FRAMETIME);
  if (g_unk00a97d70 == 0.0f) {
    if (g_unk00943894 < 1.0f) {
      g_unk00943894 = g_unk00943894 + (FRAMETIME + FRAMETIME);
      if (g_unk00943894 > 1.0f) {
        g_unk00943894 = 1.0f;
      }
    }
    NuSPrintf(buf, "%d", value);
    f32 t = g_unk0094388c * g_unk00943890;
    FUN_006c2fd0(buf, 0.0f, g_unk009606c0, 1.0f, t, t, t, 0, 0xff, 0, 0xff,
                 (u8)(i32)(g_unk00943894 * 128.0));
  }
}

// FUNCTION: LEGOBATMAN 0x004e0cc0
void Unk_SetPanel3DMul_004e0cc0(i32 flag) {
  f32 w;
  f32 h;
  if (flag) {
    i32 mode = g_unk0094c070;
    if (mode == 3) {
      mode = g_unk009d0efc;
    }
    if (mode == 2) {
      w = 700.0f;
      h = 407.0f;
    } else {
      w = g_unk00943898;
      h = g_unk0094389c;
    }
  } else {
    w = 640.0f;
    h = 448.0f;
  }
  PANEL3DMULX = (f32)(640.0 / (640.0 / w * g_unk00943794));
  PANEL3DMULY = (f32)(224.0 / (224.0 / h * g_unk00943798));
}

class InteractiveDisplayManager {
public:
  void UpdateInternal(f32 dt);
  static void Render(i32 scene);
  static InteractiveDisplayManager m_oSingleton;
};
struct FadeSystem {
  void Update();
  void Draw();
};
struct Unk4e2520Disp {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10(i32 a);
};
extern FadeSystem g_unk00a97d6c;
extern Unk4e2520Disp *g_unk00ad2a50;
extern void *g_unk00aca8a8;
extern i32 g_unk029dcd40;
extern i32 g_unk00b0bab8[];
extern f32 FRAMETIME;
extern f32 g_unk009cadec;
extern i32 g_unk00a97cec;
void NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void SetQFont2D(void);
void FUN_0063e140(f32 a);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
extern "C" void DrawPauseFade(void);
void Unk00402635(void);
void FUN_006ef3d0(i32 mode);
void FUN_006f5b20(i32 a, i32 b, i32 c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

// STUB: LEGOBATMAN 0x004e2520
void FUN_004e2520(void) {
  NuRndrBeginScene(1);
  SetQFont2D();
  FUN_0063e140(1.0f);
  InteractiveDisplayManager::m_oSingleton.UpdateInternal(FRAMETIME);
  InteractiveDisplayManager::Render(0);
  NuRndrEndScene();
  NuRndrBeginScene(1);
  SetQFont2D();
  FUN_0063e140(1.0f);
  NuRndrClear(0xe00, 0xff000000, 1.0f);
  DrawPauseFade();
  Unk00402635();
  g_unk00a97d6c.Update();
  g_unk00ad2a50->v10(0);
  NuRndrEndScene();
  g_unk00a97d6c.Draw();
  if (WORLD != 0 && (void *)WORLD->f12c == g_unk00aca8a8) {
    u32 a = FUN_0073c990((1.0f - g_unk009cadec) * 255.0);
    NuRndrBeginScene(1);
    g_unk029dcd40++;
    FUN_006ef3d0(2);
    FUN_006f5b20(16, 5, g_unk00a97cec);
    NuPrim2DAddCLR(a << 24);
    NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
    NuPrim2DAddCLR(a << 24);
    NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
    NuPrimFlushCount();
    i32 d = g_unk029dcd40;
    i32 cs = g_unk00b0bab8[d - 1];
    g_unk029dcd40 = d - 1;
    FUN_006ef3d0(cs);
    NuRndrEndScene();
  }
}
