// batman/unk_00529c30.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
extern void *g_unk009d58fc;
extern int g_unk009d5900;

// FUNCTION: LEGOBATMAN 0x00529c30
void FUN_00529c30() {
  if (g_unk009d58fc != 0) {
    NuMemFreeFn(g_unk009d58fc, ".\\d3dApiCalls.cpp", 0x339);
  }
  g_unk009d5900 = 0;
  g_unk009d58fc = 0;
}

struct CNuConsoleView {
  void CloseOutputUnk0052e540();
};
struct KbView {
  void Shutdown();
};
struct CoreView {
  void FUN_0052c160();
};
extern CNuConsoleView g_nuConsole;
extern KbView g_unk009d0888;
extern CoreView g_d3dCoreGrab;
void FUN_00528eb0(int);

// FUNCTION: LEGOBATMAN 0x00529c60
void PcDestroyPlatform(void) {
  g_nuConsole.CloseOutputUnk0052e540();
  g_unk009d0888.Shutdown();
  FUN_00528eb0(0);
  g_d3dCoreGrab.FUN_0052c160();
}

struct CoreView2 {
  void FUN_0052d030();
};
struct Unk529c90Obj {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void m3(int a, int b);
};
struct PC_EFFECT_SURFACE {
  static void RestoreResources();
};
extern Unk529c90Obj *g_unk029f3e18;
extern int g_unk029f3f74;
extern int g_unk029f3f78;
void FUN_006ff9c0();
void FUN_006e53d0(int a);
void Unk_006ea610(void);
void PCFMVRestoreVideoResources();
void FUN_006ef490(void);
void MovieReleaseTextureAndFinish();
void FUN_006ee350(void);
void Unk_00560a20(void);
void FUN_004020e5(void);
void NuTexUnk006e6330();
void NuGScnRestoreDynamicBuffers(void);
void PCDeviceSetDefaultRenderStates(void);
void FUN_006f6d20();

// FUNCTION: LEGOBATMAN 0x00529c90
void FUN_00529c90(int mode) {
  ((CoreView2 *)&g_d3dCoreGrab)->FUN_0052d030();
  if (mode != 0) {
    FUN_006ff9c0();
  }
  FUN_006e53d0(mode == 1);
  PC_EFFECT_SURFACE::RestoreResources();
  Unk_006ea610();
  if (g_unk029f3e18) {
    g_unk029f3e18->m3(g_unk029f3f74, g_unk029f3f78);
  }
  PCFMVRestoreVideoResources();
  FUN_006ef490();
  MovieReleaseTextureAndFinish();
  FUN_006ee350();
  Unk_00560a20();
  FUN_004020e5();
  NuTexUnk006e6330();
  NuGScnRestoreDynamicBuffers();
  PCDeviceSetDefaultRenderStates();
  FUN_006f6d20();
}
