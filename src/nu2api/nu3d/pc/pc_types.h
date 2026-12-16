#pragma once

#include "../../nucore/common.h"

class CD3DCoreGrab {
public:
  u8 pad_0x0[0x1];
  void FUN_0052afb0();
  void FUN_0052b750(const void *vp);
  void FUN_0052af60();
  i32 Unk0052bbf0(i32 width, i32 height, u8 **bitmap);
  void FUN_0052b1c0();
  void FUN_0052b0e0(char flag);
  void FUN_0052bb00(char a, char b, i32 mode);
};

typedef float f32;

extern const f32 g_unk008510f4;
