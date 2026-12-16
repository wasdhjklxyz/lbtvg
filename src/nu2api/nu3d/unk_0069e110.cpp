// nu2api/nu3d/unk_0069e110.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include <xmemory>

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct ShaderIterDeref {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

// FUNCTION: LEGOBATMAN 0x0069dc50
void **ShaderIterDeref::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct ShaderIterDiff {
  void *container;
  void **ptr;
  i32 Diff(const ShaderIterDiff &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069dd30
i32 ShaderIterDiff::Diff(const ShaderIterDiff &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct ShaderIterEq {
  void *container;
  void **ptr;
  bool Equal(const ShaderIterEq &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069dd60
bool ShaderIterEq::Equal(const ShaderIterEq &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr == other.ptr;
}

struct ShaderIterAdd {
  struct View {
    char pad0[4];
    void **begin;
    void **end;
  } *container;
  void **ptr;
  ShaderIterAdd &Add(i32 n);
};

// FUNCTION: LEGOBATMAN 0x0069ddc0
ShaderIterAdd &ShaderIterAdd::Add(i32 n) {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  void **p = ptr + n;
  if (p > container->end || p < container->begin) {
    _invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

struct ShaderParserInclude;

// FUNCTION: LEGOBATMAN 0x0069de60
template ShaderParserInclude **
std::_Allocate<ShaderParserInclude *>(unsigned int, ShaderParserInclude **);

// FUNCTION: LEGOBATMAN 0x0069dec0
template char *std::_Allocate<char>(unsigned int, char *);

// FUNCTION: LEGOBATMAN 0x0069e110
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069e110(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

i32 ShaderConditionPrecedence(const char *token);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069e370
extern "C" bool ShaderConditionHigherPrecedence(const char *left,
                                                const char *right) {
  return ShaderConditionPrecedence(left) > ShaderConditionPrecedence(right);
}

// MSVC8 std::string layout (SSO buffer of 16).
struct StdString {
  u32 proxy;
  union {
    char buf[16];
    char *ptr;
  } u;
  u32 size;
  u32 cap;

  ~StdString();
  StdString(const char *s);
  StdString &assign(const char *s, u32 n);
  StdString &FUN_006a0190(const StdString &s, u32 off, u32 n);
  void FUN_0069f110(u32 n, u32 keep);
};

void operator delete(void *p);

struct ShaderIterIncB {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  ShaderIterIncB &Inc();
};

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// FUNCTION: LEGOBATMAN 0x0069e430
ShaderIterIncB &ShaderIterIncB::Inc() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return *this;
}

struct ShaderIterDerefB {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

// FUNCTION: LEGOBATMAN 0x0069e3e0
void **ShaderIterDerefB::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct ShaderIterDiffB {
  void *container;
  void **ptr;
  i32 Diff(const ShaderIterDiffB &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069e4b0
i32 ShaderIterDiffB::Diff(const ShaderIterDiffB &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct ShaderIterNe {
  void *container;
  void **ptr;
  bool NotEqual(const ShaderIterNe &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069e520
bool ShaderIterNe::NotEqual(const ShaderIterNe &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr != other.ptr;
}

struct ShaderIterPostInc {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  ShaderIterPostInc PostInc(int);
};

struct ShaderParseNode {
  u32 w0, w1, w2, w3, w4;
};
struct ShaderParsePool {
  char pad0[4];
  u32 cur;
};
struct ShaderParseStack {
  char pad0[0x114];
  ShaderParseNode *first;
  u32 *link;
  ShaderParsePool *pool;
  char pad1[0x134 - 0x120];
  ShaderParseNode *stack[1];
  char pad2[0x2c4 - 0x138];
  i32 depth;
  ShaderParseNode *stack2[1];
  char pad3[0x458 - 0x2cc];
  i32 depth2;
  void FlushText();
  void PushNode(u32 arg);
  void PushNode2(u32 arg);
};

// FUNCTION: LEGOBATMAN 0x0069e920
void ShaderParseStack::PushNode(u32 arg) {
  FlushText();
  link = (u32 *)((char *)stack[depth - 1] + 0xc);
  ShaderParsePool *p = pool;
  u32 a = (p->cur + 3) & ~3u;
  p->cur = a + 0x14;
  ShaderParseNode *n;
  if (a) {
    n = (ShaderParseNode *)a;
    n->w0 = 0;
    n->w1 = 0;
    n->w2 = 0;
    n->w3 = 0;
    n->w4 = arg;
  } else {
    n = 0;
  }
  if (link == 0) {
    first = n;
    link = (u32 *)((char *)n + 4);
  } else {
    *link = (u32)n;
    link = (u32 *)((char *)n + 4);
  }
  stack[depth] = n;
  depth += 1;
  link = (u32 *)((char *)n + 8);
}

// FUNCTION: LEGOBATMAN 0x0069e860
void ShaderParseStack::PushNode2(u32 arg) {
  FlushText();
  ShaderParsePool *p = pool;
  u32 a = (p->cur + 3) & ~3u;
  p->cur = a + 0x14;
  ShaderParseNode *n;
  if (a) {
    n = (ShaderParseNode *)a;
    n->w0 = 0;
    n->w1 = 0;
    n->w2 = 0;
    n->w3 = 0;
    n->w4 = arg;
  } else {
    n = 0;
  }
  if (link == 0) {
    first = n;
    link = (u32 *)((char *)n + 4);
  } else {
    *link = (u32)n;
    link = (u32 *)((char *)n + 4);
  }
  stack[depth] = n;
  depth += 1;
  stack2[depth2] = n;
  depth2 += 1;
  link = (u32 *)((char *)n + 8);
}

struct VirtualStackAllocator;
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);
struct ShaderParseStr {
  u32 w0, w1;
  char *a;
  char *b;
};
struct ShaderParseStrOwner {
  char pad0[0x114];
  ShaderParseStr *first;
  u32 *link;
  ShaderParsePool *pool;
  void FlushText();
  void PushStr(const char *s1, const char *s2);
};

// FUNCTION: LEGOBATMAN 0x0069e740
void ShaderParseStrOwner::PushStr(const char *s1, const char *s2) {
  FlushText();
  char *a = ShaderCloneArenaString(s1, (VirtualStackAllocator *)pool);
  char *b;
  if (s2) {
    b = ShaderCloneArenaString(s2, (VirtualStackAllocator *)pool);
  } else {
    b = 0;
  }
  ShaderParsePool *p = pool;
  u32 x = (p->cur + 3) & ~3u;
  p->cur = x + 0x10;
  ShaderParseStr *n;
  if (x) {
    n = (ShaderParseStr *)x;
    n->w0 = 1;
    n->w1 = 0;
    n->a = a;
    n->b = b;
  } else {
    n = 0;
  }
  if (link == 0) {
    first = n;
    link = (u32 *)((char *)n + 4);
  } else {
    *link = (u32)n;
    link = (u32 *)((char *)n + 4);
  }
}

struct ShaderParseBig {
  u32 w0, w1, w2, w3, w4;
  char *s1;
  u32 w6;
  char *s2;
  u32 w8, w9;
};
struct ShaderParseBigOwner {
  char pad0[0x114];
  ShaderParseBig *first;
  u32 *link;
  ShaderParsePool *pool;
  void FlushText();
  void PushBig(u32 a1, u32 a2, u32 a3, const char *s1, u32 a5, u32 a6, u32 a7,
               const char *s2);
};

// STUB: LEGOBATMAN 0x0069eb40
void ShaderParseBigOwner::PushBig(u32 a1, u32 a2, u32 a3, const char *s1,
                                  u32 a5, u32 a6, u32 a7, const char *s2) {
  FlushText();
  char *a = ShaderCloneArenaString(s1, (VirtualStackAllocator *)pool);
  char *b = s2 ? ShaderCloneArenaString(s2, (VirtualStackAllocator *)pool) : 0;
  ShaderParsePool *p = pool;
  u32 x = (p->cur + 3) & ~3u;
  p->cur = x + 0x28;
  ShaderParseBig *n;
  if (x) {
    n = (ShaderParseBig *)x;
    n->w2 = a1;
    n->w3 = a2;
    n->w4 = a3;
    n->w6 = a5;
    n->s2 = b;
    n->w0 = 3;
    n->w1 = 0;
    n->s1 = a;
    n->w8 = a7;
    n->w9 = (u32)s2;
  } else {
    n = 0;
  }
  if (link == 0) {
    first = n;
    link = (u32 *)((char *)n + 4);
  } else {
    *link = (u32)n;
    link = (u32 *)((char *)n + 4);
  }
}

// FUNCTION: LEGOBATMAN 0x0069ef60
ShaderIterPostInc ShaderIterPostInc::PostInc(int) {
  ShaderIterPostInc tmp = *this;
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return tmp;
}

struct ShaderIterAdd2 {
  struct View {
    char pad0[4];
    void **begin;
    void **end;
  } *container;
  void **ptr;
  ShaderIterAdd2 &Add(i32 n);
};

// FUNCTION: LEGOBATMAN 0x0069e560
ShaderIterAdd2 &ShaderIterAdd2::Add(i32 n) {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  void **p = ptr + n;
  if (p > container->end || p < container->begin) {
    _invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

extern "C" int __cdecl memmove_s(void *, unsigned int, const void *,
                                 unsigned int);
extern void Unk0076a091_Xran();

struct Unk0069f030String {
  char pad0[4];
  union {
    char buf[16];
    char *ptr;
  } u;
  u32 size;
  u32 res;
  char *Myptr() { return res >= 16 ? u.ptr : u.buf; }
  Unk0069f030String &erase(u32 pos, u32 n);
};

// FUNCTION: LEGOBATMAN 0x0069f030
Unk0069f030String &Unk0069f030String::erase(u32 pos, u32 n) {
  if (size < pos) {
    Unk0076a091_Xran();
  }
  u32 rem = size - pos;
  if (rem < n) {
    n = rem;
  }
  if (n > 0) {
    memmove_s(Myptr() + pos, res - pos, Myptr() + pos + n, rem - n);
    u32 newsize = size - n;
    size = newsize;
    Myptr()[newsize] = 0;
  }
  return *this;
}

// FUNCTION: LEGOBATMAN 0x0069f2a0
void FUN_0069f2a0(u32 *first, u32 *last, const u32 *value) {
  while (first != last) {
    *first = *value;
    ++first;
  }
}

extern "C" int __cdecl memmove_s(void *, unsigned int, const void *,
                                 unsigned int);

// FUNCTION: LEGOBATMAN 0x0069f2c0
int *CopyBackwardInts(int *first, int *last, int *dest_end) {
  int count = last - first;
  int *dest = dest_end - count;
  if (count > 0) {
    memmove_s(dest, count * 4, first, count * 4);
  }
  return dest;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x0069fe30
StdString::~StdString() {
  if (cap >= 16) {
    operator delete(u.ptr);
  }
  cap = 15;
  size = 0;
  u.buf[0] = 0;
}

struct ShaderVecIter {
  void *container;
  void *ptr;
};

struct ShaderVecBegin {
  char pad0[4];
  void *first;
  void *last;
  ShaderVecIter Begin();
};

// FUNCTION: LEGOBATMAN 0x0069fe60
ShaderVecIter ShaderVecBegin::Begin() {
  ShaderVecIter it;
  void *p = first;
  it.container = 0;
  if (p > last) {
    _invalid_parameter_noinfo();
  }
  it.container = this;
  it.ptr = p;
  return it;
}

struct ShaderVecEnd {
  char pad0[4];
  void *first;
  void *last;
  ShaderVecIter End();
};

// FUNCTION: LEGOBATMAN 0x0069fe90
ShaderVecIter ShaderVecEnd::End() {
  ShaderVecIter it;
  void *p = last;
  it.container = 0;
  if (first > p) {
    _invalid_parameter_noinfo();
  }
  it.container = this;
  it.ptr = p;
  return it;
}

struct ShaderVecFree {
  int pad0;
  void *first;
  void *last;
  void *end;
  void Clear();
};

struct ShaderVecErase {
  char pad0[8];
  int *end;
  ShaderVecIter erase(ShaderVecIter first, ShaderVecIter last);
};

// FUNCTION: LEGOBATMAN 0x0069fec0
ShaderVecIter ShaderVecErase::erase(ShaderVecIter first, ShaderVecIter last) {
  if (first.container == 0 || first.container != last.container) {
    _invalid_parameter_noinfo();
  }
  int *f = (int *)first.ptr;
  int *l = (int *)last.ptr;
  if (f != l) {
    int count = end - l;
    int *e = f + count;
    if (count > 0) {
      memmove_s(f, count * 4, l, count * 4);
    }
    end = e;
  }
  ShaderVecIter it;
  it.container = first.container;
  it.ptr = f;
  return it;
}

// FUNCTION: LEGOBATMAN 0x0069ff20
void ShaderVecFree::Clear() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

struct ExcBase070 {
  char pad4[0xc];
  ExcBase070();
  ExcBase070(const ExcBase070 &);
  virtual ~ExcBase070();
};

struct Str070 {
  union {
    char buf[0x10];
    char *ptr;
  } u;
  i32 size;
  u32 cap;
  ~Str070() {
    if (cap >= 16) {
      operator delete(u.ptr);
    }
    cap = 15;
    size = 0;
    u.buf[0] = 0;
  }
};

struct LogicError070 : ExcBase070 {
  Str070 msg;
  ~LogicError070();
};

// FUNCTION: LEGOBATMAN 0x006a0070
LogicError070::~LogicError070() {}

// FUNCTION: LEGOBATMAN 0x006a00c0
extern "C" const char *__fastcall logic_error_what(void *this_,
                                                   int /*unused*/) {
  struct LogicError {
    char pad0[0x10];    // offset 0x0 to 0xf
    char storage[0x10]; // offset 0x10 to 0x1f
    char pad1[0x4];     // offset 0x20 to 0x23
    u32 capacity;       // offset 0x24
  };
  LogicError *self = (LogicError *)this_;
  if (self->capacity >= 0x10u) {
    return *(const char *const *)&self->storage[0];
  }
  return self->storage;
}

struct ShaderCompilerBufferAllocator { // size 0x10
  u8 pad00[0x10];

  ~ShaderCompilerBufferAllocator() throw();
  ShaderCompilerBufferAllocator(i32 size, bool owns);
};
extern "C" void ShaderLexicalClassesInit(void);

void operator delete[](void *p) throw();

struct ShaderParserInclude {
  char *name;                         // 0x0
  ShaderCompilerBufferAllocator text; // 0x4

  ~ShaderParserInclude();
  ShaderParserInclude *Destroy(u32 flags);
};

// FUNCTION: LEGOBATMAN 0x0069e130
ShaderParserInclude::~ShaderParserInclude() {
  if (name != 0) {
    delete[] name;
    name = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0069e3a0
ShaderParserInclude *ShaderParserInclude::Destroy(u32 flags) {
  this->~ShaderParserInclude();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

#include <string.h>

// std::vector<ShaderParserInclude *> helpers (MSVC8 <vector>); the vector
// object is only `this`, unused.
struct ShaderParserIncludeVector {
  ShaderParserInclude **Ufill(ShaderParserInclude **first, u32 count,
                              ShaderParserInclude *const *value);
  ShaderParserInclude **Ucopy(ShaderParserInclude *const *first,
                              ShaderParserInclude *const *last,
                              ShaderParserInclude **dest);
};

#include <vector>
struct ShaderParserNode {
  int pad0;
  ShaderParserNode *next;
};
struct VirtualStackAllocator;
class ShaderCompilerParser { // size 0x45c
public:
  char include_directories[0x100];             // 0x000
  std::vector<ShaderParserInclude *> includes; // 0x100
  u8 pad110[0x114 - 0x110];
  ShaderParserNode *head;       // 0x114
  ShaderParserNode **tail;      // 0x118
  VirtualStackAllocator *arena; // 0x11c
  u8 emit_text;                 // 0x120
  u8 pad121[3];
  ShaderCompilerBufferAllocator alloc124;          // 0x124
  ShaderParserNode *branches[(0x2c4 - 0x134) / 4]; // 0x134
  i32 branch_count;
  ShaderParserNode *scopes[(0x458 - 0x2c8) / 4]; // 0x2c8
  i32 scope_count;

  ShaderCompilerParser();
  ~ShaderCompilerParser();
  void ClearIncludes();
  void FlushText();
  void BeginElse();
  void AddFlagNode(u8 flag);
  void AddValueNode(int value);
  void AddTextNode(const char *text);
  void AddCmdNode(int a, int b, const char *text);
  void EndIf();
  void LoadSourceLines(ShaderCompilerBufferAllocator *input, i32 offset);
  ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset,
                          u8 emit, VirtualStackAllocator *memory);
};

// FUNCTION: LEGOBATMAN 0x0069e900
void ShaderCompilerParser::BeginElse() {
  FlushText();
  *(char **)((char *)this + 0x118) =
      ((char **)((char *)this + 0x130))[*(i32 *)((char *)this + 0x2c4)] + 0xc;
}

// FUNCTION: LEGOBATMAN 0x0069e9c0
void ShaderCompilerParser::EndIf() {
  FlushText();
  while (branches[branch_count - 1] != scopes[scope_count - 1]) {
    --branch_count;
  }
  --branch_count;
  tail = &branches[branch_count]->next;
  --scope_count;
}

struct VirtualStackAllocator {
  int pad0;
  int cursor;
};
struct ShaderParserTextNode {
  int type;
  ShaderParserNode *next;
  u8 flag;
};

// FUNCTION: LEGOBATMAN 0x0069ea40
void ShaderCompilerParser::AddFlagNode(u8 flag) {
  FlushText();
  VirtualStackAllocator *a = arena;
  int p = (a->cursor + 3) & ~3;
  a->cursor = p + 0xc;
  ShaderParserTextNode *n;
  if (p != 0) {
    n = (ShaderParserTextNode *)p;
    n->type = 5;
    n->next = NULL;
    n->flag = flag;
  } else {
    n = NULL;
  }
  if (tail == NULL) {
    head = (ShaderParserNode *)n;
  } else {
    *tail = (ShaderParserNode *)n;
  }
  tail = &((ShaderParserNode *)n)->next;
}

struct ShaderParserValueNode {
  int type;
  ShaderParserNode *next;
  int value;
};

// FUNCTION: LEGOBATMAN 0x0069ec10
void ShaderCompilerParser::AddValueNode(int value) {
  FlushText();
  VirtualStackAllocator *a = arena;
  int p = (a->cursor + 3) & ~3;
  a->cursor = p + 0xc;
  ShaderParserValueNode *n;
  if (p != 0) {
    n = (ShaderParserValueNode *)p;
    n->type = 6;
    n->next = NULL;
    n->value = value;
  } else {
    n = NULL;
  }
  if (tail == NULL) {
    head = (ShaderParserNode *)n;
  } else {
    *tail = (ShaderParserNode *)n;
  }
  tail = &((ShaderParserNode *)n)->next;
}

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

struct ShaderParserStrNode {
  int type;
  ShaderParserNode *next;
  char *text;
};

// FUNCTION: LEGOBATMAN 0x0069e7e0
void ShaderCompilerParser::AddTextNode(const char *text) {
  FlushText();
  char *s = ShaderCloneArenaString(text, arena);
  VirtualStackAllocator *a = arena;
  int p = (a->cursor + 3) & ~3;
  a->cursor = p + 0xc;
  ShaderParserStrNode *n;
  if (p != 0) {
    n = (ShaderParserStrNode *)p;
    n->type = 2;
    n->next = NULL;
    n->text = s;
  } else {
    n = NULL;
  }
  if (tail == NULL) {
    head = (ShaderParserNode *)n;
  } else {
    *tail = (ShaderParserNode *)n;
  }
  tail = &((ShaderParserNode *)n)->next;
}

struct ShaderParserCmdNode {
  int type;
  ShaderParserNode *next;
  int a;
  int b;
  char *text;
};

// FUNCTION: LEGOBATMAN 0x0069eab0
void ShaderCompilerParser::AddCmdNode(int a, int b, const char *text) {
  FlushText();
  char *s = ShaderCloneArenaString(text, arena);
  VirtualStackAllocator *v = arena;
  int p = (v->cursor + 3) & ~3;
  v->cursor = p + 0x14;
  ShaderParserCmdNode *n;
  if (p != 0) {
    n = (ShaderParserCmdNode *)p;
    n->type = 4;
    n->next = NULL;
    n->a = a;
    n->b = b;
    n->text = s;
  } else {
    n = NULL;
  }
  if (tail == NULL) {
    head = (ShaderParserNode *)n;
  } else {
    *tail = (ShaderParserNode *)n;
  }
  tail = &((ShaderParserNode *)n)->next;
}

struct ShaderParserBlobNode {
  int type;
  ShaderParserNode *next;
  char *data;
  int size;
};

// FUNCTION: LEGOBATMAN 0x0069e2e0
void ShaderCompilerParser::FlushText() {
  int n = *(int *)((char *)this + 0x128);
  if (n > 0) {
    VirtualStackAllocator *v = arena;
    char *data = (char *)v->cursor;
    v->cursor += n;
    memcpy(data, *(void **)((char *)this + 0x124), n);
    v = arena;
    int p = (v->cursor + 3) & ~3;
    v->cursor = p + 0x10;
    ShaderParserBlobNode *node;
    if (p != 0) {
      node = (ShaderParserBlobNode *)p;
      node->type = 7;
      node->next = NULL;
      node->data = data;
      node->size = n;
    } else {
      node = NULL;
    }
    if (tail == NULL) {
      head = (ShaderParserNode *)node;
    } else {
      *tail = (ShaderParserNode *)node;
    }
    tail = &((ShaderParserNode *)node)->next;
    *(int *)((char *)this + 0x128) = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0069e6d0
ShaderParserNode *
ShaderCompilerParser::Parse(ShaderCompilerBufferAllocator *input, i32 offset,
                            u8 emit, VirtualStackAllocator *memory) {
  arena = memory;
  emit_text = emit;
  head = NULL;
  tail = NULL;
  branch_count = 0;
  scope_count = 0;
  LoadSourceLines(input, offset);
  FlushText();
  ShaderParserNode *result = head;
  arena = NULL;
  emit_text = 0;
  return result;
}

struct ShaderVecFree2 {
  int pad0;
  void *first;
  void *last;
  void *end;
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x006a0120
void ShaderVecFree2::Clear() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

struct ShaderVecClear : ShaderVecErase {
  void clear();
};

// FUNCTION: LEGOBATMAN 0x006a0150
void ShaderVecClear::clear() {
  int *b = (int *)*(void **)((char *)this + 8);
  if (*(void **)((char *)this + 4) > (void *)b) {
    _invalid_parameter_noinfo();
  }
  int *f = *(int **)((char *)this + 4);
  if ((void *)f > *(void **)((char *)this + 8)) {
    _invalid_parameter_noinfo();
  }
  ShaderVecIter a, z;
  a.container = this;
  a.ptr = f;
  z.container = this;
  z.ptr = b;
  erase(a, z);
}

extern "C" int memcpy_s(void *, u32, const void *, u32);
void __cdecl FUN_0076a052(void);

// FUNCTION: LEGOBATMAN 0x006a0190
StdString &StdString::FUN_006a0190(const StdString &s, u32 off, u32 n) {
  if (s.size < off) {
    Unk0076a091_Xran();
  }
  u32 cnt = s.size - off;
  if (n < cnt) {
    cnt = n;
  }
  if (this == &s) {
    ((Unk0069f030String *)this)->erase(cnt + off, (u32)-1);
    ((Unk0069f030String *)this)->erase(0, off);
    return *this;
  }
  if (cnt > 0xfffffffe) {
    FUN_0076a052();
  }
  if (cap < cnt) {
    FUN_0069f110(cnt, size);
  } else if (cnt == 0) {
    size = cnt;
    (cap >= 16 ? u.ptr : u.buf)[0] = 0;
    return *this;
  }
  if (cnt > 0) {
    memcpy_s(cap >= 16 ? u.ptr : u.buf, cap,
             (s.cap >= 16 ? s.u.ptr : s.u.buf) + off, cnt);
    size = cnt;
    (cap >= 16 ? u.ptr : u.buf)[cnt] = 0;
  }
  return *this;
}

// FUNCTION: LEGOBATMAN 0x006a0270
StdString &StdString::assign(const char *s, u32 n) {
  if (!(s < (cap >= 16 ? u.ptr : u.buf)) &&
      (cap >= 16 ? u.ptr : u.buf) + size > s) {
    char *p = cap >= 16 ? u.ptr : u.buf;
    return FUN_006a0190(*this, s - p, n);
  }
  if (n > 0xfffffffe) {
    FUN_0076a052();
  }
  if (cap < n) {
    FUN_0069f110(n, size);
  } else if (n == 0) {
    size = 0;
    (cap >= 16 ? u.ptr : u.buf)[0] = 0;
    return *this;
  }
  if (n > 0) {
    memcpy_s(cap >= 16 ? u.ptr : u.buf, cap, s, n);
    size = n;
    (cap >= 16 ? u.ptr : u.buf)[n] = 0;
  }
  return *this;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x006a03a0
void ShaderCompilerParser::ClearIncludes() {
  for (std::vector<ShaderParserInclude *>::iterator i = includes.begin();
       i < includes.end(); ++i) {
    delete *i;
  }
  includes.clear();
}

// FUNCTION: LEGOBATMAN 0x006a04a0
ShaderParserInclude **
ShaderParserIncludeVector::Ufill(ShaderParserInclude **first, u32 count,
                                 ShaderParserInclude *const *value) {
  u32 n = count;
  ShaderParserInclude **ptr = first;
  for (; n > 0; --n, ++ptr) {
    *ptr = *value;
  }
  return first + count;
}

// FUNCTION: LEGOBATMAN 0x006a0370
ShaderParserInclude **
ShaderParserIncludeVector::Ucopy(ShaderParserInclude *const *first,
                                 ShaderParserInclude *const *last,
                                 ShaderParserInclude **dest) {
  i32 count = last - first;
  ShaderParserInclude **end = dest + count;
  if (count != 0) {
    memmove_s(dest, count * sizeof(*first), first, count * sizeof(*first));
  }
  return end;
}

#include <stdlib.h>

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// std::_Vector_const_iterator<ShaderParserInclude *> (checked iterator).
struct ShaderParserIncludeConstIterator {
  void *container;           // 0x0
  ShaderParserInclude **ptr; // 0x4

  bool operator<(const ShaderParserIncludeConstIterator &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069dbc0
bool ShaderParserIncludeConstIterator::operator<(
    const ShaderParserIncludeConstIterator &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr < other.ptr;
}

struct ShaderParserIncludeVecView {
  char pad0[8];
  ShaderParserInclude **end;
};

struct ShaderParserIncludeIterInc {
  ShaderParserIncludeVecView *container;
  ShaderParserInclude **ptr;
  ShaderParserIncludeIterInc &Inc();
};

// FUNCTION: LEGOBATMAN 0x0069dce0
ShaderParserIncludeIterInc &ShaderParserIncludeIterInc::Inc() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return *this;
}

struct ExceptionBase0 {
  char pad0[8];
  virtual ~ExceptionBase0();
};

struct StrAssignView {
  u32 proxy;
  char buf[16];
  u32 size;
  u32 cap;
  void assign(const void *src, u32 pos, u32 n);
};

struct LogicErrorLike : ExcBase070 {
  Str070 msg;
  LogicErrorLike(const void *what);
  virtual ~LogicErrorLike();
  LogicErrorLike(const LogicErrorLike &o);
  LogicErrorLike *Destroy(i32 flags);
};

// STUB: LEGOBATMAN 0x006a0500
LogicErrorLike::LogicErrorLike(const void *what) {
  StrAssignView *m = (StrAssignView *)((char *)this + 0xc);
  m->size = 0;
  m->cap = 15;
  m->buf[0] = 0;
  m->assign(what, 0, (u32)-1);
}

// FUNCTION: LEGOBATMAN 0x006a0590
LogicErrorLike::~LogicErrorLike() {}

// STUB: LEGOBATMAN 0x006a05d0
LogicErrorLike *LogicErrorLike::Destroy(i32 flags) {
  this->LogicErrorLike::~LogicErrorLike();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

// STUB: LEGOBATMAN 0x006a0620
ShaderCompilerParser::~ShaderCompilerParser() { ClearIncludes(); }

// STUB: LEGOBATMAN 0x006a06a0
StdString::StdString(const char *s) {
  const char *p = s;
  cap = 15;
  size = 0;
  u.buf[0] = 0;
  const char *first = p + 1;
  do {
  } while (*p++);
  assign(s, p - first);
}

struct PtrVecIter {
  void *container;
  int **ptr;
};

struct PtrVecPushBack {
  int pad0;
  int **first;
  int **last;
  int **end_cap;
  PtrVecIter insert(PtrVecIter where, int *const &val);
  void push_back(int *const &val);
};

struct StrTmpView {
  u32 proxy;
  char buf[16];
  u32 size;
  u32 cap;
  void assign(const char *s, u32 n);
  ~StrTmpView();
  StrTmpView(const char *p, u32 n) {
    cap = 15;
    size = 0;
    buf[0] = 0;
    assign(p, n);
  }
  const void *self() const { return this; }
};

struct LengthErrorLike : LogicErrorLike {
  LengthErrorLike(const void *what) : LogicErrorLike(what) {}
  virtual ~LengthErrorLike();
};

// FUNCTION: LEGOBATMAN 0x006a06e0
void ThrowVectorTooLong() {
  throw LengthErrorLike(StrTmpView("vector<T> too long", 0x12).self());
}

// STUB: LEGOBATMAN 0x006a0760
LogicErrorLike::LogicErrorLike(const LogicErrorLike &o) : ExcBase070(o) {
  StrAssignView *m = (StrAssignView *)((char *)this + 0xc);
  m->size = 0;
  m->cap = 15;
  m->buf[0] = 0;
  m->assign((const char *)&o + 0xc, 0, (u32)-1);
}

struct PtrVecInsert {
  char pad0[4];
  int **first;
  int **last;
  int **end;
  void InsertN(ShaderVecIter where, u32 count, int *const &val);
  ShaderVecIter insert(ShaderVecIter where, int *const &val);
};

// FUNCTION: LEGOBATMAN 0x006a0850
void PtrVecInsert::InsertN(ShaderVecIter where, u32 count, int *const &val) {
  ShaderParserIncludeVector *self = (ShaderParserIncludeVector *)this;
  ShaderParserInclude *tmp = (ShaderParserInclude *)val;
  u32 cap = first == 0 ? 0 : (u32)(end - first);
  if (count != 0) {
    if (0x3fffffff - (first == 0 ? 0 : (u32)(last - first)) < count) {
      ThrowVectorTooLong();
    }
    if (cap < (first == 0 ? 0 : (u32)(last - first)) + count) {
      u32 half = cap >> 1;
      if (0x3fffffff - half < cap) {
        cap = 0;
      } else {
        cap = cap + half;
      }
      if (cap < (first == 0 ? 0 : (u32)(last - first)) + count) {
        cap = (first == 0 ? 0 : (u32)(last - first)) + count;
      }
      ShaderParserInclude **nb = std::_Allocate<ShaderParserInclude *>(cap, 0);
      ShaderParserInclude **p = self->Ucopy(
          (ShaderParserInclude **)first, (ShaderParserInclude **)where.ptr, nb);
      p = self->Ufill(p, count, &tmp);
      self->Ucopy((ShaderParserInclude **)where.ptr,
                  (ShaderParserInclude **)last, p);
      u32 sz = (first == 0 ? 0 : (u32)(last - first)) + count;
      if (first != 0) {
        operator delete(first);
      }
      end = (int **)(nb + cap);
      last = (int **)(nb + sz);
      first = (int **)nb;
    } else {
      int **l = last;
      int **w = (int **)where.ptr;
      u32 bytes = count * 4;
      if ((u32)(l - w) < count) {
        self->Ucopy((ShaderParserInclude **)w, (ShaderParserInclude **)l,
                    (ShaderParserInclude **)w + count);
        self->Ufill((ShaderParserInclude **)last, count - (u32)(last - w),
                    &tmp);
        last += count;
        FUN_0069f2a0((u32 *)w, (u32 *)(last - count), (const u32 *)&tmp);
      } else {
        int **m = l - count;
        last = (int **)self->Ucopy((ShaderParserInclude **)m,
                                   (ShaderParserInclude **)l,
                                   (ShaderParserInclude **)l);
        CopyBackwardInts((int *)w, (int *)m, (int *)l);
        FUN_0069f2a0((u32 *)w, (u32 *)((char *)w + bytes), (const u32 *)&tmp);
      }
    }
  }
}

// STUB: LEGOBATMAN 0x006a0a20
ShaderVecIter PtrVecInsert::insert(ShaderVecIter where, int *const &val) {
  int **f = first;
  u32 size = f == 0 ? 0 : (u32)(last - f);
  u32 off;
  if (size == 0) {
    off = 0;
  } else {
    if (f > last) {
      _invalid_parameter_noinfo();
    }
    if (where.container == 0 || where.container != this) {
      _invalid_parameter_noinfo();
    }
    off = (int **)where.ptr - f;
  }
  InsertN(where, 1, val);
  int **p = first;
  if (p > last) {
    _invalid_parameter_noinfo();
  }
  where.ptr = p;
  p = p + off;
  if (p > last || p < first) {
    _invalid_parameter_noinfo();
  }
  ShaderVecIter it;
  it.container = this;
  it.ptr = p;
  return it;
}

// FUNCTION: LEGOBATMAN 0x006a0ab0
ShaderCompilerParser::ShaderCompilerParser()
    : alloc124((ShaderLexicalClassesInit(), 0x1000), true) {
  include_directories[0] = 0;
  head = 0;
  tail = 0;
  emit_text = 0;
  arena = 0;
  memset(branches, 0, 0x190);
  branch_count = 0;
  memset(scopes, 0, 0x190);
  scope_count = 0;
}

// STUB: LEGOBATMAN 0x006a0b70
void PtrVecPushBack::push_back(int *const &val) {
  int **f = first;
  u32 size = f == 0 ? 0 : (u32)(last - f);
  if (f && size < (u32)(end_cap - f)) {
    int **p = last;
    *p = val;
    last = p + 1;
    return;
  }
  int **l = last;
  if (f > l) {
    _invalid_parameter_noinfo();
  }
  PtrVecIter w;
  w.container = this;
  w.ptr = l;
  insert(w, val);
}

// FUNCTION: LEGOBATMAN 0x006a10a0
void Unk_006a10a0(void) {}

// FUNCTION: LEGOBATMAN 0x006a10b0
void Unk_006a10b0(void) {}

// FUNCTION: LEGOBATMAN 0x006a10c0
void Unk_006a10c0(void) {}
