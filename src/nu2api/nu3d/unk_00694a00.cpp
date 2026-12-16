// nu2api/nu3d, file unknown: ShaderBuilderGen (RTTI vtable 0x86f83c; Mac
// ShaderBuilderGen::*).

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00694350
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

// Members with destructors (types unknown; dtors at 0x697e40, 0x699d00,
// 0x6d7440).
class ShaderBuilderUnk20c {
public:
  ~ShaderBuilderUnk20c();
  u8 pad[0xca0 - 0x20c];
};

class ShaderBuilderUnkca0 {
public:
  ~ShaderBuilderUnkca0();
  u8 pad[0x10];
};

class ShaderBuilderUnkcb0 {
public:
  ~ShaderBuilderUnkcb0();
  u8 pad[4];
};

struct StringBuffer;

class ShaderBuilderGen {
public:
  virtual ~ShaderBuilderGen();
  virtual void Vfn1();
  virtual void Vfn2();
  virtual void Vfn3();
  virtual void Vfn4();
  // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
  virtual void buildHeader(ShaderMtlDescFilter const *filter,
                           PreInterpretor &interp);
  virtual void buildHeader(nushadermtldesc_s const *desc,
                           PreInterpretor &interp);

  void buildShaderCode(ShaderMtlDescFilter const *filter, StringBuffer *a,
                       StringBuffer *b);
  void SetIncludeDirectories(char const *dirs);
  void SetSaveDirectory(char const *dir);

  char save_dir[0x100];     // 0x4
  char include_dirs[0x104]; // 0x104
  i32 f208;                 // 0x208
  ShaderBuilderUnk20c m20c; // 0x20c
  ShaderBuilderUnkca0 mca0; // 0xca0
  ShaderBuilderUnkcb0 mcb0; // 0xcb0
};

struct PC_SHADER_PARAMETER_LOCAL {
  i16 register_index;
  u16 unknown_02;
  u32 metadata;
  PC_SHADER_PARAMETER_LOCAL *next;
  void SetValuesByType(i32 first_element, i32 count, const f32 *values);
  void SetTransposedMatrixValues(i32 first_element, i32 count,
                                 const f32 *values);
  void SetValues(i32 first_element, i32 count, const f32 *values);
  void SetClassValues(i32 first_element, i32 count, const f32 *values);
  void FUN_00694140(i32 first_element, i32 count, const f32 *values);
};

struct ShaderParamTableView {
  char pad0[0x1c];
  PC_SHADER_PARAMETER_LOCAL params[1];
};

// STUB: LEGOBATMAN 0x00694370
void PC_SHADER_PARAMETER_LOCAL::SetValuesByType(i32 first_element, i32 count,
                                                const f32 *values) {
  PC_SHADER_PARAMETER_LOCAL *p = this;
  switch ((i32)(p->metadata << 4) >> 28) {
  case 1:
    p->SetValues(first_element, count, values);
    break;
  case 2:
    p->SetClassValues(first_element, count, values);
    break;
  case 3:
    p->SetTransposedMatrixValues(first_element, count, values);
    break;
  case 4:
    return;
  default:
    return;
  }
}

extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);
void FUN_00696130(void *p);

struct ComLike {
  struct VT {
    void *s0;
    void *s1;
    void(__stdcall *release)(ComLike *);
  } *vt;
};

struct Obj00694660 {
  char pad0[0x5a4];
  ComLike *a;
  ComLike *b;
};

// FUNCTION: LEGOBATMAN 0x00694660
void FUN_00694660(Obj00694660 *o) {
  BeginUnk009d58f4Section();
  if (o->a) {
    o->a->vt->release(o->a);
    o->a = 0;
  }
  if (o->b) {
    o->b->vt->release(o->b);
    o->b = 0;
  }
  EndUnk009d58f4Section();
  FUN_00696130(o);
}

// FUNCTION: LEGOBATMAN 0x006946c0
void ShaderParamSetValuesByIndex(ShaderParamTableView *table, i32 index,
                                 i32 first_element, i32 count,
                                 const f32 *values) {
  PC_SHADER_PARAMETER_LOCAL *p = &table->params[index];
  if (p->register_index >= 0) {
    switch ((i32)(p->metadata << 4) >> 28) {
    case 1:
      p->SetValues(first_element, count, values);
      return;
    case 2:
      p->SetClassValues(first_element, count, values);
      return;
    case 3:
      p->FUN_00694140(first_element, count, values);
      return;
    case 4:
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00694740
void FUN_00694740(ShaderParamTableView *t, i32 index, i32 first_element,
                  i32 count, const f32 *values) {
  PC_SHADER_PARAMETER_LOCAL *p = &t->params[index];
  if (p->register_index >= 0) {
    switch ((i32)(p->metadata << 4) >> 28) {
    case 1:
      p->SetValues(first_element, count, values);
      break;
    case 2:
      p->SetClassValues(first_element, count, values);
      break;
    case 3:
      p->SetTransposedMatrixValues(first_element, count, values);
      break;
    case 4:
      return;
    default:
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00694890
ShaderBuilderGen::~ShaderBuilderGen() { f208 = 0; }

// SYNTHETIC: LEGOBATMAN 0x00694950 ShaderBuilderGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00694970
void ShaderBuilderGen::SetIncludeDirectories(char const *dirs) {
  strcpy(include_dirs, dirs);
}

// FUNCTION: LEGOBATMAN 0x00694990
void ShaderBuilderGen::SetSaveDirectory(char const *dir) {
  strcpy(save_dir, dir);
}

struct ShaderBuilderFlagView {
  char pad0[0xc6c];
  char flag;
  void SetFlag(char v);
};

struct ShaderBuilderSub {
  void FUN_00697eb0();
};

struct ShaderBuilderFwdView {
  char pad0[0x20c];
  ShaderBuilderSub sub;
  void FUN_006949b0();
};

// FUNCTION: LEGOBATMAN 0x006949b0
void ShaderBuilderFwdView::FUN_006949b0() { sub.FUN_00697eb0(); }

// FUNCTION: LEGOBATMAN 0x006949d0
void ShaderBuilderFlagView::SetFlag(char v) { flag = v; }

// FUNCTION: LEGOBATMAN 0x00694a00
void ShaderBuilderGen::buildHeader(nushadermtldesc_s const *desc,
                                   PreInterpretor &interp) {
  ShaderMtlDescFilter filter(desc, 0, 0, 0);
  buildHeader(&filter, interp);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00694a00(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

struct Unk00695120Elem {
  ~Unk00695120Elem();
  char pad[0x5b0];
};

class Unk00695120Table {
public:
  virtual ~Unk00695120Table();
  Unk00695120Table *Destroy(u32 flags);
  Unk00695120Elem elems[1000];
};

void NuShaderObjectInit(char *shader);

struct NuShaderObject {
  NuShaderObject();
};

// FUNCTION: LEGOBATMAN 0x00694b70
NuShaderObject::NuShaderObject() { NuShaderObjectInit((char *)this); }

struct NuShaderObjectUnk {
  void Unk00694290();
  void Unk00694b80();
};

// STUB: LEGOBATMAN 0x00694b80
void NuShaderObjectUnk::Unk00694b80() { Unk00694290(); }

void FUN_00693c70(u32 *key, ShaderMtlDescFilter *filter, i32 c);
void Create_Bink_shaders(void *s, u32 *key, u32 k, i32 c, i32 d, i32 e, i32 f,
                         i32 g);

struct Unk694f70Slot {
  char pad0[0x5ac];
  u32 flags;
};

struct Unk694f70Mgr {
  char pad0[0x16378c];
  ShaderBuilderGen *gen;
  u32 b0[2];
  u32 pad1[2];
  u32 b1[2];
  bool Build(ShaderMtlDescFilter *filter, bool c, Unk694f70Slot *slot, u32 key);
};

// STUB: LEGOBATMAN 0x00694f70
bool Unk694f70Mgr::Build(ShaderMtlDescFilter *filter, bool c,
                         Unk694f70Slot *slot, u32 key) {
  u32 key2 = 0;
  char *f = (char *)filter;
  FUN_00693c70(&key2, filter, c != 0);
  b0[1] = 0;
  b1[1] = 0;
  gen->buildShaderCode(filter, (StringBuffer *)b0, (StringBuffer *)b1);
  Create_Bink_shaders(slot, &key2, key, b0[0], b0[1], b1[0], b1[1],
                      *(i32 *)((char *)gen + 0xc70));
  struct Bits {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
  };
  Bits *bits = (Bits *)&slot->flags;
  bits->b0 = f[0x10] == 0;
  bits->b1 = f[0x12] != 0;
  u8 v2;
  if (f[0x10]) {
    v2 = 0;
  } else {
    v2 = *(u8 *)(*(char **)f + 0x1ba) & 1;
  }
  bits->b2 = v2;
  bits->b3 = f[0x15] != 0;
  bits->b4 = f[0x14] != 0;
  bits->b5 = f[0x10] != 0;
  bits->b6 = f[0x17] != 0;
  return true;
}

// FUNCTION: LEGOBATMAN 0x00695120
Unk00695120Table::~Unk00695120Table() {}

// FUNCTION: LEGOBATMAN 0x00695140
extern "C" bool __stdcall CreateShader(i32 a, i32 b, i32 c, i32 d) {
  return false;
}

// FUNCTION: LEGOBATMAN 0x00695150
extern "C" void __stdcall FUN_00695150(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00695160
Unk00695120Table *Unk00695120Table::Destroy(u32 flags) {
  this->Unk00695120Table::~Unk00695120Table();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}
