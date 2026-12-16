// nu2api/nu3d/unk_0069cae0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x0069cae0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069cae0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
struct VirtualStackAllocator { // size 0x10
  u8 owns_memory;              // 0x0
  u8 *cursor;                  // 0x4
  u8 *end;                     // 0x8
  u8 *base;                    // 0xc
  VirtualStackAllocator();
  VirtualStackAllocator(i32);
  VirtualStackAllocator(void *, u32);
  VirtualStackAllocator(VirtualStackAllocator &, u32);
  ~VirtualStackAllocator();
  void setExternalMemoryPool(void *, u32);
  void TakeFrom(VirtualStackAllocator &parent, u32 size);
  i32 GetUsed2() const;
};

// TCS layout, from saga-pc gamelib/util/CRC16.h
struct ShaderLexicalSlice { // size 0x8
  const char *begin;        // 0x0
  i32 length;               // 0x4

  ShaderLexicalSlice(const char *text, i32 size) : begin(text), length(size) {}

  bool Equals(const char *text);
  bool StartsWith(const char *text);
  char *HeapCopy();
  char *ArenaCopy(VirtualStackAllocator *arena);
  i32 AsInteger(i32 skipped_prefix);
  const char *GetBegin();
  const char *At(i32 offset);
  bool NotEquals(const char *text);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069cda0
const char *ShaderLexicalSlice::At(i32 offset) { return begin + offset; }

// FUNCTION: LEGOBATMAN 0x0069cdb0
bool ShaderLexicalSlice::Equals(const char *text) {
  const char *source = begin;
  i32 i;
  for (i = 0; i < length; i++) {
    if (*source != *text) {
      return false;
    }
    source++;
    text++;
  }
  return *text == 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069cdf0
bool ShaderLexicalSlice::StartsWith(const char *text) {
  const char *source = begin;
  while (*text != 0) {
    if (*text++ != *source++) {
      return false;
    }
  }
  return true;
}

// FUNCTION: LEGOBATMAN 0x0069ce20
char *ShaderLexicalSlice::HeapCopy() {
  char *copy = new char[length + 1];
  memcpy(copy, begin, length);
  copy[length] = 0;
  return copy;
}

// FUNCTION: LEGOBATMAN 0x0069ce50
char *ShaderLexicalSlice::ArenaCopy(VirtualStackAllocator *arena) {
  i32 size = length + 1;
  i32 align = size;
  if (size >= 0x10) {
    align = 0x10;
  }
  u32 result = ((u32)arena->cursor + align - 1) & ~(align - 1);
  arena->cursor = (u8 *)(size + result);
  memcpy((void *)result, begin, length);
  ((char *)result)[length] = 0;
  return (char *)result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069cea0
i32 ShaderLexicalSlice::AsInteger(i32 skipped_prefix) {
  i32 result = 0;
  const char *p = begin + length - 1;
  i32 multiplier = 1;
  for (i32 i = 0; i < length - skipped_prefix; ++i) {
    result += (*p-- - '0') * multiplier;
    multiplier *= 10;
  }
  return result;
}

#define SHADER_CHAR_NEWLINE 0x10 /* '\n' and '\r' */

#define SHADER_CHAR_BLANK 0x8 /* space and tab */

#define SHADER_CHAR_OPERATOR 0x4 /* | & ( > < = ! - + and 0x80 */

#define SHADER_CHAR_DIGIT 0x2

#define SHADER_CHAR_IDENTIFIER 0x1 /* letters and '_' */

static u8 ShaderLexicalClasses[256] = {0};

struct ShaderLexClassBits {
  u8 identifier : 1;
  u8 digit : 1;
};
struct ShaderCompilerBufferAllocator {
  char *data;
  i32 length;
};

// STUB: LEGOBATMAN 0x0069cee0
bool __stdcall ShaderLexicalReaderNext(ShaderCompilerBufferAllocator *input,
                                       i32 *cursor, ShaderLexicalSlice *slice) {
  const char *p = input->data + *cursor;
  while (*cursor < input->length &&
         ShaderLexicalClasses[(u8)*p] == SHADER_CHAR_BLANK) {
    ++*cursor;
    ++p;
  }
  if (*cursor >= input->length) {
    return false;
  }
  slice->begin = p;
  slice->length = 0;
  i32 first = *cursor;
  if ((ShaderLexicalClasses[(u8)input->data[first]] & SHADER_CHAR_IDENTIFIER) !=
      0) {
    do {
      ++*cursor;
      ++p;
    } while (*cursor < input->length &&
             (ShaderLexicalClasses[(u8)*p] &
              (SHADER_CHAR_IDENTIFIER | SHADER_CHAR_DIGIT)) != 0);
    slice->length = *cursor - first;
    return true;
  }
  u8 token = (u8)*p;
  if ((i32)((ShaderLexicalClasses[token] >> 1) & 1) == 1) {
    do {
      ++*cursor;
      ++p;
    } while (*cursor < input->length &&
             (i32)((ShaderLexicalClasses[(u8)*p] >> 1) & 1) == 1);
    slice->length = *cursor - first;
    return true;
  }
  if (token == '(') {
    *cursor = first + 1;
    slice->length = 1;
    return true;
  }
  if (token == ')') {
    *cursor = first + 1;
    slice->length = 1;
    return true;
  }
  if (token == '&') {
    *cursor = first + 1;
    if (*cursor < input->length && (u8)p[1] == token) {
      ++*cursor;
    }
    slice->length = *cursor - first;
    return true;
  }
  if (token == '|') {
    *cursor = first + 1;
    if (*cursor < input->length && (u8)p[1] == token) {
      ++*cursor;
    }
    slice->length = *cursor - first;
    return true;
  }
  if (token == '<') {
    *cursor = first + 1;
    if (*cursor < input->length && (u8)p[1] == '=') {
      ++*cursor;
    }
    slice->length = *cursor - first;
    return true;
  }
  if (token == '>') {
    *cursor = first + 1;
    if (*cursor < input->length && (u8)p[1] == '=') {
      ++*cursor;
    }
    slice->length = *cursor - first;
    return true;
  }
  if (token == '=') {
    *cursor = first + 1;
    if (*cursor < input->length && (u8)p[1] == '=') {
      ++*cursor;
    }
    slice->length = *cursor - first;
    return true;
  }
  if (token == ',') {
    *cursor = first + 1;
    slice->length = 1;
    return true;
  }
  if (token == '!') {
    *cursor = first + 1;
    if (*cursor < input->length && (u8)p[1] == '=') {
      ++*cursor;
    }
    slice->length = *cursor - first;
    return true;
  }
  if (token == '"') {
    do {
      ++*cursor;
      ++p;
    } while (*cursor < input->length && *p != '"');
    slice->length = *cursor - first;
    return true;
  }
  if (token == '*' || token == '[' || token == ']') {
    *cursor = first + 1;
    slice->length = 1;
    return true;
  }
  return false;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d150
extern "C" void ShaderLexicalClassesInit(void) {
  if (ShaderLexicalClasses['A'] != 0) {
    return;
  }
  ShaderLexicalClasses['_'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['Z'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['z'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['Y'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['y'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['X'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['x'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['W'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['w'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['V'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['v'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['U'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['u'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['T'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['t'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['S'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['s'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['R'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['r'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['Q'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['q'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['P'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['p'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['O'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['o'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['N'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['n'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['M'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['m'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['L'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['l'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['K'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['k'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['J'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['j'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['I'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['i'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['H'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['h'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['G'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['g'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['F'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['f'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['E'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['e'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['D'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['d'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['C'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['c'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['B'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['b'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['A'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['a'] = SHADER_CHAR_IDENTIFIER;
  ShaderLexicalClasses['9'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['8'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['7'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['6'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['5'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['4'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['3'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['2'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['1'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['0'] = SHADER_CHAR_DIGIT;
  ShaderLexicalClasses['|'] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses['&'] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses['('] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses['>'] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses['<'] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses['='] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses['!'] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses['-'] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses['+'] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses[0x80] = SHADER_CHAR_OPERATOR;
  ShaderLexicalClasses['\t'] = SHADER_CHAR_BLANK;
  ShaderLexicalClasses[' '] = SHADER_CHAR_BLANK;
  ShaderLexicalClasses['\n'] = SHADER_CHAR_NEWLINE;
  ShaderLexicalClasses['\r'] = SHADER_CHAR_NEWLINE;
}
