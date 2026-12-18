#pragma once
// Prototypes after ref/saga/src/nu2api/nucore/nustring.h.

#include "common.h"

i32 NuStrICmp(const char *a, const char *b);
char *NuStrIStr(char *str, char *sub);
i32 NuStrLen(const char *str);
i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *str, const char *ext);
i32 NuSPrintf(char *dest, const char *format, ...);
int NuAToI(const char *str);
f32 NuAToF(char *str);

char *NuStrChr(char *s, char c);
int NuStrCmp(const char *a, const char *b);
int NuStrFixExt(char *dst, char *src, char *ext, int dst_size);
int NuStrFixExtPlatform(char *dst, char *src, char *ext, int dst_size,
                        char *platform_string);
void NuStrLwr(char *dst, const char *src);
int NuStrNCpy(char *dst, const char *src, int n);
void NuStrUpr(char *dst, const char *src);
