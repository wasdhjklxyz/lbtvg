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
