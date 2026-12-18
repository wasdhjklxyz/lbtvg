#pragma once
// Engine file API (nucore/nupad_gen.cpp).

#include "common.h"

void NuFileClose(int file);
int NuFileOpen(char *path, int mode);
