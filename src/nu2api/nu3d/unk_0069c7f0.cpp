// nu2api/nu3d, file unknown: HLSLShaderBuilder (RTTI vtable 0x86f85c; Mac
// HLSLShaderBuilder::*), buildHeader overloads.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0069ae20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct nushadermtldesc_s;
struct numtl_s;

class PreInterpretor {
public:
  void addSymbol(char const *name, char const *value, bool constant);
};

class ShaderMtlDescFilter {
public:
  ShaderMtlDescFilter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a,
                      i32 b);

  u32 pad[0x20 / 4];
};

class ShaderBuilderGen {
public:
  virtual void Vfn0();
  virtual void Vfn1();
  virtual void Vfn2();
  virtual void Vfn3();
  virtual void Vfn4();
  // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
  virtual void buildHeader(ShaderMtlDescFilter const *filter,
                           PreInterpretor &interp);
  virtual void buildHeader(nushadermtldesc_s const *desc,
                           PreInterpretor &interp);
};

class HLSLShaderBuilder : public ShaderBuilderGen {
public:
  // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
  virtual void buildHeader(ShaderMtlDescFilter const *filter,
                           PreInterpretor &interp);
  virtual void buildHeader(nushadermtldesc_s const *desc,
                           PreInterpretor &interp);
};

class ShaderBuildView {
public:
  void *compile(void *a, void *b, void *c, i32 flags, void *d);
  char pad0[0x208];
  void *result;
  char pad20c[0xca0 - 0x20c];
  char buf_ca0[0x10];
  char buf_cb0[4];
  bool compileInto(void *a, void *b);
};

// FUNCTION: LEGOBATMAN 0x0069ae80
bool ShaderBuildView::compileInto(void *a, void *b) {
  result = compile(a, b, buf_ca0, 0x10400, buf_cb0);
  return result != 0;
}

// The filter overload, called non-virtually from HLSLShaderBuilder's
// (0x69c830); its address lies in this TU. 5.7 KB of FUNC_UVSET_* /
// varying_uvSet* symbol setup; not attempted. Kept out of the compiler's sight
// so the caller still sees an opaque call.
// STUB: LEGOBATMAN 0x0069b0a0
#if 0
void ShaderBuilderGen::buildHeader(ShaderMtlDescFilter const *filter,
                                   PreInterpretor &interp) {}
#endif

struct ShaderBlob;

struct ShaderBlobVtbl {
  void *pad[2];
  void(__stdcall *Release)(ShaderBlob *self);
  void *(__stdcall *GetData)(ShaderBlob *self);
  i32(__stdcall *GetSize)(ShaderBlob *self);
};

struct ShaderBlob {
  ShaderBlobVtbl *vtbl;
};

struct ShaderCompiler;

struct ShaderCompilerVtbl {
  void *pad[2];
  void(__stdcall *Release)(ShaderCompiler *self);
  void *pad2[56];
  void(__stdcall *Run)(ShaderCompiler *self, i32 a, ShaderBlob **out, i32 b);
};

struct ShaderCompiler {
  ShaderCompilerVtbl *vtbl;
};

void NuMemCpy(void *destination, const void *source, u32 count);
i32 __stdcall ShaderCreateBlob(i32 size, ShaderBlob **out);
i32 __stdcall ShaderAssemble(const char *src, i32 len, i32 a, i32 b, i32 c,
                             ShaderCompiler **out, i32 d);

// FUNCTION: LEGOBATMAN 0x0069c750
i32 __stdcall ShaderBlob_Compile(const char *src, i32 len, void *dest,
                                 i32 unused) {
  ShaderBlob *blob;
  ShaderCompiler *compiler;
  ShaderCreateBlob(0x80, &blob);
  ShaderAssemble(src, len, 0, 0, 0, &compiler, 0);
  compiler->vtbl->Run(compiler, 0, &blob, 0);
  i32 size = blob->vtbl->GetSize(blob);
  NuMemCpy(dest, blob->vtbl->GetData(blob), size);
  blob->vtbl->Release(blob);
  if (compiler)
    compiler->vtbl->Release(compiler);
  return size;
}

// FUNCTION: LEGOBATMAN 0x0069c7f0
void HLSLShaderBuilder::buildHeader(nushadermtldesc_s const *desc,
                                    PreInterpretor &interp) {
  ShaderMtlDescFilter filter(desc, 0, 0, 0);
  buildHeader(&filter, interp);
}

// FUNCTION: LEGOBATMAN 0x0069c830
void HLSLShaderBuilder::buildHeader(ShaderMtlDescFilter const *filter,
                                    PreInterpretor &interp) {
  ShaderBuilderGen::buildHeader(filter, interp);
  interp.addSymbol("BUILD_VERTEX_SHADER", 0, false);
  interp.addSymbol("BUILD_PIXEL_SHADER", 0, false);
  interp.addSymbol("HLSL_LANGUAGE", 0, false);
  interp.addSymbol("COLOR_FACTOR", "2.0", true);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0069c7f0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}
