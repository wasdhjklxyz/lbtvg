// nu2api/nuwin32/d3dCalls_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nucore/common.h"
#include <stddef.h>

extern void *g_unk009d08d8;
extern i32 PCDeviceLastResult;
extern "C" i32 __stdcall D3DXCreateTextureFromFileInMemoryEx(
    void *device, const void *data, u32 size, u32 width, u32 height, u32 levels,
    u32 usage, i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
    void *information, void *palette, void **resource);

extern "C" i32 __stdcall Unk_0076a146(void *device, u32 a, u32 b, u32 c);

extern "C" i64 NuFileSize(char *filepath);
extern "C" void *NuFileLoad(char *filepath);
extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);
extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);

// FUNCTION: LEGOBATMAN 0x00531230
extern "C" void PCDeviceLoadFileLockedUnk(char *path, u32 c) {
  BeginUnk009d58f4Section();
  u32 size = (u32)NuFileSize(path);
  if (size > 0) {
    void *data = NuFileLoad(path);
    if (data != NULL) {
      PCDeviceLastResult = Unk_0076a146(g_unk009d08d8, (u32)data, size, c);
      NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x41c);
    }
  }
  EndUnk009d58f4Section();
}

// FUNCTION: LEGOBATMAN 0x00531350
extern "C" void PCDeviceUnk00531350(u32 a, u32 b, u32 c) {
  PCDeviceLastResult = Unk_0076a146(g_unk009d08d8, a, b, c);
}

// FUNCTION: LEGOBATMAN 0x00531370
extern "C" void PCDeviceUnk00531370(u32 a, u32 b, u32 c) {
  PCDeviceLastResult = Unk_0076a146(g_unk009d08d8, a, b, c);
}

// FUNCTION: LEGOBATMAN 0x00531390
extern "C" void PCDeviceCreateTextureFromMemoryEx(
    const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage,
    i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
    void *information, void *palette, void **resource) {
  PCDeviceLastResult = D3DXCreateTextureFromFileInMemoryEx(
      g_unk009d08d8, data, size, width, height, levels, usage, format, pool,
      filter, mip_filter, colour_key, information, palette, resource);
}

extern "C" i32 __stdcall Unk_0076a164(void *device, u32 a, u32 b, u32 c);

// FUNCTION: LEGOBATMAN 0x005313f0
extern "C" void PCDeviceUnk005313f0(u32 a, u32 b, u32 c) {
  PCDeviceLastResult = Unk_0076a164(g_unk009d08d8, a, b, c);
}

extern "C" i64 NuFileSize(char *filepath);
extern "C" void *NuFileLoad(char *filepath);
extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);

// FUNCTION: LEGOBATMAN 0x00531410
extern "C" void PCDeviceLoadFileUnk(char *path, u32 c) {
  u32 size = (u32)NuFileSize(path);
  if (size > 0) {
    void *data = NuFileLoad(path);
    if (data != NULL) {
      PCDeviceLastResult = Unk_0076a164(g_unk009d08d8, (u32)data, size, c);
      NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x470);
    }
  }
}
