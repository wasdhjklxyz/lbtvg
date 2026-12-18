// nu2api/nu3d/unk_00699f00.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"

// FUNCTION: LEGOBATMAN 0x00699f00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00699f00(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <string.h>

struct Unk_0069a240 {
  u32 FUN_0069a240();
  char *p;
  char pad[0xc];
  u8 flag;
};

struct Unk_0069a060 {
  u32 FUN_0069a060();
  char *p;
  char pad[0xc];
  u8 flag;
  char pad2[5];
  u8 flag2;
};

// FUNCTION: LEGOBATMAN 0x00699f20
void Unk_00699f20::FUN_00699f20(const char *s) { AppendBytes(s, strlen(s)); }

struct Unk_00699f50 {
  void AppendBytes(const char *, i32);
  void FUN_00699f50(i32 v);
};

extern "C" int Unk_0073cd6b2(char *buf, const char *fmt, ...);

// FUNCTION: LEGOBATMAN 0x00699f50
void Unk_00699f50::FUN_00699f50(i32 v) {
  char buf[64];
  Unk_0073cd6b2(buf, "%d", v);
  AppendBytes(buf, strlen(buf));
}

// FUNCTION: LEGOBATMAN 0x0069a060
u32 Unk_0069a060::FUN_0069a060() {
  if (flag == 0 && flag2 == 0) {
    return (*(u32 *)(p + 0x1b8) >> 25) & 1;
  }
  return 0;
}

struct Unk_0069a130 {
  u32 FUN_0069a130();
  char *p;
  char pad[0xc];
  u8 flag;
};

// FUNCTION: LEGOBATMAN 0x0069a130
u32 Unk_0069a130::FUN_0069a130() {
  if (flag == 0) {
    u32 v = *(u32 *)(p + 0x1b8);
    if ((v & 0x20) && (v & 0x8000)) {
      return 1;
    }
  }
  return 0;
}

struct Unk_0069a180 {
  u32 FUN_0069a180();
  char *p;
  char pad[0xc];
  u8 flag;
  char pad2[5];
  u8 flag2;
};

// FUNCTION: LEGOBATMAN 0x0069a180
u32 Unk_0069a180::FUN_0069a180() {
  if (flag == 0 && flag2 == 0) {
    return (*(u32 *)(p + 0x1b8) >> 10) & 1;
  }
  return 0;
}

struct Unk_0069a1b0 {
  u32 FUN_0069a1b0();
  char *p;
  char pad[0xc];
  u8 flag;
  char pad2[5];
  u8 flag2;
};

// FUNCTION: LEGOBATMAN 0x0069a1b0
u32 Unk_0069a1b0::FUN_0069a1b0() {
  if (flag == 0 && flag2 == 0) {
    return (*(u32 *)(p + 0x1b8) >> 3) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a240
u32 Unk_0069a240::FUN_0069a240() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 3) & 1;
}

extern "C" int Unk_0073cd6b(char *buf, const char *fmt, double v);

struct Unk_0069a310 {
  u32 FUN_0069a310();
  char *p;
  char pad[8];
  u8 flags;
  char pad2[3];
  u8 flag;
};

// FUNCTION: LEGOBATMAN 0x0069a310
u32 Unk_0069a310::FUN_0069a310() {
  if (flag == 0 && (*(u32 *)(p + 0x1b8) & 0x4000000) &&
      !(*(u8 *)(p + 0x1bc) & 4) && !(flags & 0x40) && *(u8 *)(p + 0xa8) > 0) {
    return 1;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0069a500
void FUN_0069a500(char *buf, f32 v) { Unk_0073cd6b(buf, "%f", v); }

extern "C" int Unk_0073cd6b4(char *buf, const char *fmt, double a, double b,
                             double c, double d);

// STUB: LEGOBATMAN 0x0069a550
void FormatFloat4(char *buf, f32 x, f32 y, f32 z, f32 w) {
  Unk_0073cd6b4(buf, "float4(%f, %f, %f, %f)", x, y, z, w);
}

// STUB: LEGOBATMAN 0x0069a590
static void FormatColour4(u32 colour, char *buf) {
  Unk_0073cd6b4(buf, "float4(%f, %f, %f, %f)", (colour & 0xff) / 255.0,
                ((colour >> 8) & 0xff) / 255.0, ((colour >> 16) & 0xff) / 255.0,
                (colour >> 24) / 255.0);
}

class Unk69a610VSA;

class Unk69a610Interp {
public:
  Unk69a610Interp(Unk69a610VSA &a, int lang);
  ~Unk69a610Interp();
  u8 pad[0xca0 - 0x20c];
};

class Unk69a610Buf {
public:
  Unk69a610Buf(void *buf, i32 size);
  ~Unk69a610Buf();
  u8 pad[0x10];
};

class Unk69a610Pool {
public:
  Unk69a610Pool(int *pool, int size);
  ~Unk69a610Pool();
  u8 pad[4];
};

class Unk69a610Obj {
public:
  Unk69a610Obj(Unk69a610VSA &a, int lang);
  virtual ~Unk69a610Obj();
  char save_dir[0x100];
  char include_dirs[0x100];
  i32 f204;
  i32 f208;
  Unk69a610Interp m20c;
  Unk69a610Buf mca0;
  Unk69a610Pool mcb0;
};

// FUNCTION: LEGOBATMAN 0x0069a610
Unk69a610Obj::Unk69a610Obj(Unk69a610VSA &a, int lang)
    : f204(0), f208(0), m20c(a, lang), mca0(&a, 0x51400),
      mcb0((int *)&a, 0x48800) {
  save_dir[0] = 0;
}

struct BSGSym {
  char pad0[0x20];
  i32 f20;
};

struct BSGBuf {
  char *data;
  i32 len;
  i32 cap;
  void Resize(i32 size);
};

struct BSGInterp {
  char pad0[0x578];
  i32 f578;
  BSGSym *syms[0x1b];
  char pad1[0x98c - 0x57c - 0x1b * 4];
  i32 count;
  char pad2[0xa38 - 0x990];
  i32 fa38;
  char pad3[4];
  i32 fa40;
  void FUN_00697fb0(BSGBuf *b);
  void FUN_006999b0(i32 a, BSGBuf *b);
  void addSymbol(const char *a, const char *b, bool c);
};

class BSGObj {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6(const void *a, BSGInterp *b);
  char pad[0x208 - 4];
  i32 f208;
  BSGInterp interp;
  char pad2[0xc78 - 0x20c - sizeof(BSGInterp)];
  i32 fc78;
  void buildShaderCode(const void *filter, BSGBuf *vs, BSGBuf *ps);
};

extern const char s_ShaderBuilderDebug[];

struct SCPAlloc {
  char *data;
  i32 len;
  i32 cap;
  void Resize(i32 size);
};
struct SCPNode;
struct SCPArena;
struct SCParser {
  char pad[0x45c];
  SCParser();
  ~SCParser();
  void SetIncludeDirectories(const char *src);
  SCPNode *Parse(SCPAlloc *input, i32 offset, u8 emit, SCPArena *memory);
};
extern "C" void *memset(void *, int, unsigned);
extern "C" char *strncpy(char *, const char *, unsigned);

struct Unk69a6b0Obj {
  char pad0[0x104];
  char dirs[1];
  SCPNode *Run(const char *src, i32 len, SCPAlloc *buf, i32 off, SCPArena *mem);
};

// STUB: LEGOBATMAN 0x0069a6b0
SCPNode *Unk69a6b0Obj::Run(const char *src, i32 len, SCPAlloc *buf, i32 off,
                           SCPArena *mem) {
  i32 n = len;
  if (n < 0) {
    n = (i32)strlen(src);
  }
  i32 total = off + n;
  buf->len = 0;
  if (buf->cap < total) {
    buf->Resize(total);
  }
  buf->len = total;
  strncpy(buf->data + off, src, n);
  memset(buf->data, 0x20, off);
  for (i32 i = 0; i < off; i += 100) {
    buf->data[i] = 10;
  }
  SCParser parser;
  parser.SetIncludeDirectories(dirs);
  return parser.Parse(buf, off, 1, mem);
}

// FUNCTION: LEGOBATMAN 0x0069a800
void BSGObj::buildShaderCode(const void *filter, BSGBuf *vs, BSGBuf *ps) {
  BSGSym *temp;
  BSGBuf *ps2 = ps;
  i32 temp4;
  BSGInterp *in = &interp;
  BSGBuf *vs2 = vs;
  const void *filter_local = filter;
  for (i32 i = 0; i < in->count; i++) {
    BSGSym *temp2 = in->syms[i];

    temp = temp2;
    temp->f20 = 0;
  }
  in->fa38 = in->fa40;
  in->f578 = 0;
  v6(filter_local, in);
  in->FUN_006999b0(f208, 0);
  temp4 = f208;
  in->FUN_006999b0(temp4, 0);
  in->addSymbol(s_ShaderBuilderDebug, 0, false);
  if (vs2 != 0) {
    vs2->len = 0;
    fc78 = 0;
    in->FUN_00697fb0(vs2);
    in->FUN_006999b0(f208, vs2);
    if (vs2->len > 0 && vs2->data[vs2->len - 1] != 0) {
      if (vs2->len + 1 > vs2->cap) {
        vs2->Resize((3 + (vs2->len * 3)) / 2);
      }
      i32 n = vs2->len;
      vs2->data[n] = 0;
      vs2->len++;
    }
  }
  if (ps2 != 0) {
    ps2->len = 0;
    fc78 = 1;
    in->FUN_00697fb0(ps2);
    in->FUN_006999b0(f208, ps2);
    if (ps2->len > 0 && ps2->data[ps2->len - 1] != 0) {
      if (ps2->len + 1 > ps2->cap) {
        int temp22 = ps2->len * 3 + 3;

        ps2->Resize((temp22) / 2);
      }
      i32 n = ps2->len;
      char *d = ps2->data;
      d[n] = 0;
      ps2->len = ps2->len++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0069a950
void Unk_0069a950(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_compiler.cpp
// FUNCTION: LEGOBATMAN 0x0069a9f0
bool ShaderNextDirectory(const char *list, i32 *position, char *entry) {
  if (*position >= (i32)strlen(list)) {
    return false;
  }
  list += *position;
  while (*list != 0 && *list != ';') {
    *entry++ = *list++;
    ++*position;
  }
  *entry = 0;
  if (*list == ';') {
    ++*position;
  }
  return true;
}
