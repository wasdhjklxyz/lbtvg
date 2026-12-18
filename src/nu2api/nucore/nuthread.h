#pragma once
// Critical sections and signals (nucore/pc/nufile_pc.cpp).

#include "common.h"

extern "C" i32 NuThreadCreateCriticalSection(void);
extern "C" void NuThreadCriticalSectionBegin(i32 cs);
extern "C" void NuThreadCriticalSectionEnd(i32 cs);
extern "C" void NuThreadDestroyCriticalSection(i32 cs);
extern "C" void NuThreadSignalSend(i32 thread);
