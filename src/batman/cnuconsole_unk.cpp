// batman/cnuconsole_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <d3d9.h>
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0052e510
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

class CNuConsole {
public:
  void SendError(char *fmt, ...);
  void SendDebugText(char *fmt, ...);
  void ExitNow(char *fmt, ...);
  void SendWarning(char *fmt, ...);
  void SendD3DWarning(long hr, char *fmt, ...);
  void ResetFontUnk0052e580();
  void Unk0052e8e0();
  void Initialize();

  u8 active;        // 0x000
  u8 debug_enabled; // 0x001
  u8 pad_002[0x10 - 2];
  i32 i10;         // 0x010
  i32 i14;         // 0x014
  i32 i18;         // 0x018
  i32 font_size;   // 0x01c
  char font[0x80]; // 0x020
  u32 colours[5];  // 0x0a0
  i32 *pb4;        // 0x0b4
  f32 fb8;         // 0x0b8
  f32 fbc;         // 0x0bc
  f32 fc0;         // 0x0c0
  f32 fc4;         // 0x0c4
  u8 pad_0c8[0x500 - 0xc8];
  void *output;      // 0x500
  u8 output_enabled; // 0x504
};

// GLOBAL: LEGOBATMAN 0x00ad31c4
extern HWND g_hwnd_0ad31c4;
// GLOBAL: LEGOBATMAN 0x009d08d8
extern void *g_unk009d08d8;
// GLOBAL: LEGOBATMAN 0x009d5970
static char g_error_msg[0x800];
// GLOBAL: LEGOBATMAN 0x009d6170
static char g_error_text[0x800];

void FUN_0052e500(char *msg);
void FUN_006d3520(void *output, char *msg);
extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);
extern "C" const char *WINAPI DXGetErrorDescription9A(HRESULT hr);

// FUNCTION: LEGOBATMAN 0x0052e6f0
void CNuConsole::SendError(char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(g_error_text, fmt, args);
  }

  sprintf(g_error_msg,
          "Important. Do not ignore!\n\n%s\n\n(Your application has generated "
          "an error message)\n\n",
          g_error_text);
  FUN_0052e500(g_error_msg);

  switch (MessageBoxA(g_hwnd_0ad31c4, g_error_msg, "Nu2Api Runtime Error!",
                      MB_ICONERROR | MB_ABORTRETRYIGNORE)) {
  case IDABORT:
    raise(SIGABRT);
    _exit(3);
  case IDRETRY:
    DebugBreak();
  }

  sprintf(g_error_msg, "NUERROR: %s\r\n", g_error_text);
  OutputDebugStringA(g_error_msg);

  if (output_enabled && output != NULL) {
    FUN_006d3520(output, g_error_msg);
  }
}

// FUNCTION: LEGOBATMAN 0x0052e5f0
void CNuConsole::SendDebugText(char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(g_error_text, fmt, args);
  }
  sprintf(g_error_msg, "NUDEBUG: %s", g_error_text);
  if (debug_enabled)
    OutputDebugStringA(g_error_msg);
}

// FUNCTION: LEGOBATMAN 0x0052e640
void CNuConsole::ExitNow(char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(g_error_text, fmt, args);
  }
  sprintf(g_error_msg, "\n%s\n", g_error_text);
  MessageBoxA(g_hwnd_0ad31c4, g_error_msg, "Fatal Error!", MB_ICONERROR);
  raise(SIGABRT);
  _exit(3);
}

// FUNCTION: LEGOBATMAN 0x0052e7b0
void CNuConsole::SendWarning(char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(g_error_text, fmt, args);
  }
  sprintf(g_error_msg, "NUWARNING: %s\r\n", g_error_text);
  OutputDebugStringA(g_error_msg);
  if (output_enabled && output != NULL)
    FUN_006d3520(output, g_error_msg);
}

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_VERTEX { // size 0x14
  f32 x;                                // 0x00
  f32 y;                                // 0x04
  f32 z;                                // 0x08
  f32 w;                                // 0x0c
  u32 colour;                           // 0x10
} PC_NATIVE_DEBUG_VERTEX;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_HEADER { // size 0xa4
  i32 first;                            // 0x00
  i32 second;                           // 0x04
  i32 third;                            // 0x08
  i32 font_size;                        // 0x0c
  char label[128];                      // 0x10
  u32 shadow_colour;                    // 0x90
  u32 face_colour;                      // 0x94
  u32 high_colour;                      // 0x98
  u32 low_colour;                       // 0x9c
  u32 inner_colour;                     // 0xa0
} PC_NATIVE_DEBUG_HEADER;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_STATE {    // size 0x508
  u8 initialised;                         // 0x000
  u8 enabled;                             // 0x001
  u8 unknown_002[2];                      // 0x002
  i32 cursor_x;                           // 0x004
  i32 cursor_y;                           // 0x008
  i32 line_count;                         // 0x00c
  PC_NATIVE_DEBUG_HEADER header;          // 0x010
  PC_NATIVE_DEBUG_HEADER *current_header; // 0x0b4
  f32 top;                                // 0x0b8
  f32 left;                               // 0x0bc
  f32 right;                              // 0x0c0
  f32 bottom;                             // 0x0c4
  PC_NATIVE_DEBUG_VERTEX vertices[54];    // 0x0c8
  i32 log_file;                           // 0x500
  u8 write_log;                           // 0x504
  u8 unknown_505[3];                      // 0x505
#ifdef __cplusplus
  PC_NATIVE_DEBUG_STATE();
  ~PC_NATIVE_DEBUG_STATE();
  void InitializeHeader();
  void UpdateGeometry();
  void Initialize();
  void Shutdown();
  PC_NATIVE_DEBUG_STATE *DebugState();
  void SetDebugEnabled(u8 value);
#endif
} PC_NATIVE_DEBUG_STATE;

extern char PCNativeDebugFormatBuffer[];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nudebug_pc.cpp
// FUNCTION: LEGOBATMAN 0x0052e820
extern "C" void PCNativeDebugPrintAt(PC_NATIVE_DEBUG_STATE *state, i32 x, i32 y,
                                     u32 colour, const char *format, ...) {
  va_list arguments;
  if (format != NULL) {
    va_start(arguments, format);
    vsprintf(PCNativeDebugFormatBuffer, format, arguments);
    va_end(arguments);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nudebug_pc.cpp
// FUNCTION: LEGOBATMAN 0x0052e840
extern "C" void PCNativeDebugFormat(PC_NATIVE_DEBUG_STATE *state,
                                    const char *format, ...) {
  va_list arguments;
  if (format != NULL) {
    va_start(arguments, format);
    vsprintf(PCNativeDebugFormatBuffer, format, arguments);
    va_end(arguments);
  }
}

// FUNCTION: LEGOBATMAN 0x0052e860
void CNuConsole::SendD3DWarning(long hr, char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(g_error_text, fmt, args);
  }
  sprintf(g_error_msg, "NUD3DWARNING: %s, DirectDescription: %s, %s\r\n",
          g_error_text, DXGetErrorString9A(hr), DXGetErrorDescription9A(hr));
  OutputDebugStringA(g_error_msg);
  if (output_enabled && output != NULL)
    FUN_006d3520(output, g_error_msg);
}

// FUNCTION: LEGOBATMAN 0x0052e580
void CNuConsole::ResetFontUnk0052e580() {
  i14 = -1;
  i10 = -1;
  i18 = -1;
  font_size = 12;
  strcat(font, "Arial");
  colours[0] = 0xff;
  colours[1] = 0xff4c5844;
  colours[2] = 0xff889180;
  colours[3] = 0xff2d3128;
  colours[4] = 0xff3e4637;
}

void *Unk006dd970(char *name, i32 mode);

// FUNCTION: LEGOBATMAN 0x0052fd10
void CNuConsole::Initialize() {
  char path[0x400];
  fb8 = 100.0f;
  active = 1;
  fbc = 100.0f;
  fc0 = 600.0f;
  fc4 = 500.0f;
  ResetFontUnk0052e580();
  pb4 = &i10;
  Unk0052e8e0();
  if (output_enabled) {
    sprintf(path, "Log.txt");
    output = Unk006dd970(path, 1);
    if (output != NULL)
      FUN_006d3520(output, "-- Log Started --\n\n");
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_cnuconsole_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// FUNCTION: LEGOBATMAN 0x00530380
extern "C" void PCDeviceEvictManagedResources() {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  extern i32 g_unk009d6970;
  g_unk009d6970 = device->EvictManagedResources();
}

// FUNCTION: LEGOBATMAN 0x005311b0
extern "C" i32 PCDeviceTestCooperativeLevel() {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  return device->TestCooperativeLevel();
}

// FUNCTION: LEGOBATMAN 0x00531620
extern "C" void PCDeviceSetGammaRamp(const D3DGAMMARAMP *ramp) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  device->SetGammaRamp(0, D3DSGR_CALIBRATE, ramp);
}

extern i32 g_unk009d6970;
extern i32 g_unk009d6978;
extern i32 g_unk009d697c;
extern i32 g_unk009d107c;
extern u8 g_unk0094e324;

// FUNCTION: LEGOBATMAN 0x00530bf0
extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetPixelShader(shader);
}

// FUNCTION: LEGOBATMAN 0x00530ed0
extern "C" void PCDeviceSetSoftwareVertexProcessing(BOOL software) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetSoftwareVertexProcessing(software);
}

// FUNCTION: LEGOBATMAN 0x00531060
extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetVertexShader(shader);
}

// FUNCTION: LEGOBATMAN 0x005314d0
extern "C" void PCDeviceReleaseTexture(IDirect3DBaseTexture9 **texture) {
  if (*texture != NULL) {
    (*texture)->Release();
    *texture = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00531160
extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  device->SetCursorPosition(x, y, 0);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005300b0
extern "C" void PCDeviceCreatePixelShader(const DWORD *function,
                                          IDirect3DPixelShader9 **shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->CreatePixelShader(function, shader);
}

// FUNCTION: LEGOBATMAN 0x00530190
extern "C" void
PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements,
                                IDirect3DVertexDeclaration9 **decl) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->CreateVertexDeclaration(elements, decl);
}

// FUNCTION: LEGOBATMAN 0x005301b0
extern "C" void PCDeviceCreateVertexShader(const DWORD *function,
                                           IDirect3DVertexShader9 **shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->CreateVertexShader(function, shader);
}

// FUNCTION: LEGOBATMAN 0x00530f70
extern "C" void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetStreamSourceFreq(stream, setting);
}

// FUNCTION: LEGOBATMAN 0x00531000
extern "C" void PCDeviceSetTransform(D3DTRANSFORMSTATETYPE state,
                                     const D3DMATRIX *matrix) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetTransform(state, matrix);
}

// FUNCTION: LEGOBATMAN 0x00530b00
extern "C" void PCDeviceSetFVFPc(DWORD fvf) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6978 = 0;
  g_unk009d6970 = device->SetFVF(fvf);
}

// FUNCTION: LEGOBATMAN 0x00530c40
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetPixelShaderConstantF(reg, data, count);
}

// FUNCTION: LEGOBATMAN 0x00530fd0
extern "C" void PCDeviceSetTextureStageState(DWORD stage,
                                             D3DTEXTURESTAGESTATETYPE type,
                                             DWORD value) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetTextureStageState(stage, type, value);
}

// FUNCTION: LEGOBATMAN 0x005310b0
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetVertexShaderConstantF(reg, data, count);
}

// FUNCTION: LEGOBATMAN 0x005302c0
extern "C" void PCDeviceDrawPrimitive(D3DPRIMITIVETYPE type, u32 start,
                                      u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d107c++;
  g_unk009d6970 = device->DrawPrimitive(type, start, count);
}

// FUNCTION: LEGOBATMAN 0x00531180
extern "C" void PCDeviceStretchRect(IDirect3DSurface9 *src,
                                    const RECT *src_rect,
                                    IDirect3DSurface9 *dst,
                                    const RECT *dst_rect,
                                    D3DTEXTUREFILTERTYPE filter) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->StretchRect(src, src_rect, dst, dst_rect, filter);
}

// FUNCTION: LEGOBATMAN 0x00530b30
extern "C" void PCDeviceSetIndices(IDirect3DIndexBuffer9 *indices) {
  if (g_unk0094e324) {
    if ((IDirect3DIndexBuffer9 *)g_unk009d697c == indices)
      return;
    g_unk009d697c = (i32)indices;
  }
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetIndices(indices);
}

// FUNCTION: LEGOBATMAN 0x00531020
extern "C" void
PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl) {
  if (g_unk0094e324) {
    if ((IDirect3DVertexDeclaration9 *)g_unk009d6978 == decl)
      return;
    g_unk009d6978 = (i32)decl;
  }
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009d08d8;
  g_unk009d6970 = device->SetVertexDeclaration(decl);
}
