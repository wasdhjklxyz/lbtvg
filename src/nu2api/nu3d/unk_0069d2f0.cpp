// nu2api/nu3d/unk_0069d2f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0069d2f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069d2f0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d450
extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel) {
  return (shared ? 0x4000u : 0u) | (vertex ? 0x2000u : 0u) |
         (pixel ? 0x1000u : 0u) | 0x20u;
}

#include <stddef.h>
#include <string.h>

#define SHADER_CHAR_OPERATOR 0x4 /* | & ( > < = ! - + and 0x80 */

// TCS layout, from saga-pc nu2api/shader_lexical.cpp
struct ShaderLexicalTokenPredicate {
  i32 IsSpecialToken(const char *);
};

static u8 ShaderLexicalClasses[256] = {0};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d490
i32 ShaderLexicalTokenPredicate::IsSpecialToken(const char *token) {
  return (ShaderLexicalClasses[(u8)token[0]] & SHADER_CHAR_OPERATOR) != 0 ||
         strcmp(token, "defined") == 0;
}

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

bool Equals(const char *text);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d4f0
bool ShaderLexicalSlice::NotEquals(const char *text) { return !Equals(text); }

// TCS layout, from saga-pc gamelib/util/CRC16.h
struct ShaderCompilerBufferAllocator { // size 0x10
  char *data;                          // 0x0
  i32 length;                          // 0x4
  i32 capacity;                        // 0x8
  u8 owns_memory;                      // 0xc
  ShaderCompilerBufferAllocator(i32, bool);
  ShaderCompilerBufferAllocator(VirtualStackAllocator &, i32);
  ~ShaderCompilerBufferAllocator();
  char *CopyText();
  void Resize(i32);
  void AppendBytes(const char *, i32);
  i32 Find(const char *text, i32 start);
  bool MatchesAt(i32 start, const char *text);
  void OverwriteText(i32 start, const char *text);
  void WriteBytes(i32 offset, const void *source, i32 count);
  void AppendText(const char *);
  ShaderCompilerBufferAllocator &operator<<(const char *);
  ShaderCompilerBufferAllocator &operator<<(i32);
  void AppendInt(i32);
  void AppendSlice(const ShaderLexicalSlice &slice);
  ShaderCompilerBufferAllocator &operator<<(const ShaderLexicalSlice &slice);
  void AppendChar(char value);
  char *TerminatedText();

  i32 GetLength() { return length; }

  char *GetData() { return data; }

  void Clear() { length = 0; }

  void SetLength(i32 new_length) {
    if (capacity < new_length) {
      Resize(new_length);
    }
    length = new_length;
  }
};

struct ShaderCompilerParser {
  char dirs[1];

  void SetIncludeDirectories(const char *src);
  bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
};

// FUNCTION: LEGOBATMAN 0x0069d6e0
void ShaderCompilerParser::SetIncludeDirectories(const char *src) {
  char *dst = dirs;
  const char *s = src;
  char c;
  do {
    c = *s;
    dst[s - src] = c;
    s++;
  } while (c != 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d760
extern "C" bool ShaderLineIsDirective(ShaderCompilerBufferAllocator *line,
                                      i32 *position) {
  for (i32 i = 0; i < line->length; ++i) {
    u8 c = line->data[i];
    if (c != ' ' && c != '\t') {
      if (c == '#') {
        *position = i;
        return true;
      }
      break;
    }
  }
  return false;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d7c0
i32 ShaderConditionPrecedence(const char *token) {
  if (strcmp(token, "&&") == 0) {
    return 1;
  }
  if (strcmp(token, "||") == 0) {
    return 1;
  }
  if (strcmp(token, "==") == 0) {
    return 2;
  }
  if (strcmp(token, "<=") == 0) {
    return 2;
  }
  if (strcmp(token, ">=") == 0) {
    return 2;
  }
  if (strcmp(token, "<") == 0) {
    return 2;
  }
  if (strcmp(token, ">") == 0) {
    return 2;
  }
  if (strcmp(token, "!=") == 0) {
    return 2;
  }
  if (strcmp(token, "!") == 0) {
    return 3;
  }
  if (strcmp(token, "defined") == 0) {
    return 4;
  }
  if (strcmp(token, "\x80") == 0) {
    return 10;
  }
  return 1000;
}

// name is a pairing hint (saga-pc-guess): verify
struct ShaderConditionNode {
  ShaderConditionNode *left;  // 0x0
  ShaderConditionNode *right; // 0x4

  ShaderConditionNode *AppendOperand(ShaderConditionNode *operand);
};

// FUNCTION: LEGOBATMAN 0x0069d530
ShaderConditionNode *
ShaderConditionNode::AppendOperand(ShaderConditionNode *operand) {
  if (left != NULL) {
    if (right != NULL) {
      return NULL;
    }
    right = operand;
  } else {
    left = operand;
  }
  return operand;
}

#include <new>

// SYNTHETIC: LEGOBATMAN 0x0069d3e0 std::bad_alloc::`scalar deleting destructor'

void Unk_BadAllocUser_unk_0069d2f0() {
  std::bad_alloc *p = new std::bad_alloc();
  delete p;
}

// FUNCTION: LEGOBATMAN 0x0069db60
bool ShaderCompilerParser::NextIncludeDirectory(const char *paths, i32 *cursor,
                                                char *directory) {
  if (*cursor >= (i32)strlen(paths)) {
    return false;
  }
  paths += *cursor;
  while (*paths != 0 && *paths != ';') {
    *directory++ = *paths++;
    ++*cursor;
  }
  *directory = 0;
  if (*paths == ';') {
    ++*cursor;
  }
  return true;
}
