// nu2api/nu3d/unk_0069e110.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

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
};

void operator delete(void *p);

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
};

void operator delete[](void *p) throw();

struct ShaderParserInclude {
  char *name;                         // 0x0
  ShaderCompilerBufferAllocator text; // 0x4

  ~ShaderParserInclude();
};

// FUNCTION: LEGOBATMAN 0x0069e130
ShaderParserInclude::~ShaderParserInclude() {
  if (name != 0) {
    delete[] name;
    name = 0;
  }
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
