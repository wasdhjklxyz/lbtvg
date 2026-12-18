#pragma once
// Memory helpers. NuMemCpy is the engine's (nucore/numem_unk.cpp); memset and
// memcpy are the CRT's, called from engine code with C linkage.

#include "common.h"

extern "C" void *memset(void *, int, unsigned int);
extern "C" void *memcpy(void *, const void *, unsigned int);

void NuMemCpy(void *destination, const void *source, u32 count);
