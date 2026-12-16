// nu2api/nu3d/unk_00698530.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00698530
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00698530(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

class ShaderCompilerBufferAllocator {
public:
  ShaderCompilerBufferAllocator(i32 size, bool owns);
  ~ShaderCompilerBufferAllocator();
  void Resize(i32 size);
  void AppendBytes(const char *source, i32 count);
  char *CopyTerminated();

  void *buffer;   // 0x0
  i32 length;     // 0x4
  i32 capacity;   // 0x8
  u8 owns_buffer; // 0xc
};

struct Unk699cc0Varip {
  char pad0[4];
  u32 pos;
};

struct Unk699cc0 {
  u32 buffer;
  i32 length;
  i32 capacity;
  u8 owns;
  __declspec(noinline) Unk699cc0 *Init(Unk699cc0Varip *buf, i32 size);
  ~Unk699cc0();
};

#include <string.h>

struct ShaderConditionNode {
  ShaderConditionNode *left;
  ShaderConditionNode *right;
  const char *token;
};

struct ShaderMacroDefinition {
  char pad0[4];
  const char *value;
};

int NuAToI(const char *s);

struct ShaderCompilerDictionary {
  bool EvaluateCondition(ShaderConditionNode *node, i32 *result);
  ShaderMacroDefinition *FindDefinition(const char *name);
  bool IsNumericToken(const char *s);
};

struct VirtualStackAllocator;
struct NuPadUnk006d7400 {
  char pad[0x10];
  NuPadUnk006d7400(int *pool, int size);
  ~NuPadUnk006d7400();
};
extern "C" void ShaderLexicalClassesInit(void);
extern const char g_str0086fb90[];
extern const char g_str0086fb08[];
extern const char g_str0086fb88[];
extern const char g_str00851479[];

struct PreInterpretorEntry {
  u8 flag;
  char pad1[0xf];
  i32 value;
  PreInterpretorEntry() : flag(0), value(0) {}
};

class PreInterpretor {
public:
  PreInterpretor(VirtualStackAllocator &alloc, i32 lang);
  char pad0[0x578];
  i32 f578;
  char pad57c[0x98c - 0x57c];
  i32 f98c;
  PreInterpretorEntry entries[8];
  i32 fa30;
  NuPadUnk006d7400 pool_a;
  NuPadUnk006d7400 pool_b;
  u8 fa54, fa55, fa56, fa57, fa58, fa59;
  const char *fa5c;
  u8 fa60;
  i32 fa64;
  i32 fa68;
  char padA6C[4];
  i32 fa70, fa74;
  const char *fa78;
  Unk699cc0 buf;
  i32 fa8c;
};

// STUB: LEGOBATMAN 0x00698550
PreInterpretor::PreInterpretor(VirtualStackAllocator &alloc, i32 lang)
    : pool_a((int *)&alloc, 0x4000), pool_b((int *)&alloc, 0x4800) {
  buf.Init((Unk699cc0Varip *)&alloc, 0x100);
  fa8c = 0;
  ShaderLexicalClassesInit();
  fa68 = lang;
  f578 = 0;
  f98c = 0;
  fa30 = 0;
  fa54 = 1;
  fa55 = 0;
  fa56 = 0;
  fa64 = 4;
  fa70 = 8;
  fa74 = 2;
  fa60 = 0;
  if (lang - 1 == 0) {
    fa57 = 1;
    fa58 = 1;
    fa59 = 1;
    fa5c = g_str0086fb90;
    fa78 = g_str0086fb08;
  } else {
    fa57 = 0;
    fa58 = 0;
    fa59 = 0;
    fa5c = g_str0086fb88;
    fa78 = g_str00851479;
  }
}

// FUNCTION: LEGOBATMAN 0x00698700
bool ShaderCompilerDictionary::EvaluateCondition(ShaderConditionNode *node,
                                                 i32 *result) {
  for (;;) {
    if (strcmp(node->token, "defined") == 0) {
      *result = FindDefinition(node->left->left->token) != NULL;
      return true;
    }
    if (strcmp(node->token, "\x80") != 0) {
      break;
    }
    node = node->left;
  }
  const char *token = node->token;
  if (strcmp(token, "!") == 0) {
    if (!EvaluateCondition(node->left, result)) {
      return false;
    }
    *result = *result == 0;
    return true;
  }
  i32 left;
  i32 right;
  if (strcmp(token, "&&") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left != 0 && right != 0;
    return true;
  }
  if (strcmp(token, "||") == 0) {
    if (EvaluateCondition(node->left, &left) && left != 0) {
      *result = left;
      return true;
    }
    if (!EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = right;
    return true;
  }
  if (strcmp(token, "==") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left == right;
    return true;
  }
  if (strcmp(token, "<=") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left <= right;
    return true;
  }
  if (strcmp(token, ">=") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left >= right;
    return true;
  }
  if (strcmp(token, "<") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left < right;
    return true;
  }
  if (strcmp(token, ">") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left > right;
    return true;
  }
  if (strcmp(token, "!=") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left != right;
    return true;
  }
  ShaderMacroDefinition *definition = FindDefinition(token);
  const char *value;
  if (definition != NULL) {
    ShaderMacroDefinition *next;
    do {
      next = FindDefinition(definition->value);
      if (next != NULL) {
        definition = next;
      }
    } while (next != NULL);
    value = definition->value;
  } else {
    // This input is reloaded after the definition lookup.
    value = reinterpret_cast<const volatile ShaderConditionNode *>(node)->token;
  }
  if (value == NULL || !IsNumericToken(value)) {
    return false;
  }
  *result = NuAToI(const_cast<char *>(value));
  return true;
}

struct Unk699740Out {
  char pad0[0x10];
  void FUN_00699f20(const char *s);
};
struct Unk699740Var {
  i32 type;
  i32 index;
  i32 id;
  const char *text;
  i32 kind;
  char pad14[0xc];
  const char *getSemanticString() const;
  i32 flag;
};
class Unk699740Interp {
public:
  const char *getDefineMarker(const Unk699740Var &v);
  void addSymbol(const char *name, const char *value, bool constant);
  void Emit(Unk699740Out *out);
  void EmitDefines(Unk699740Out *out);
  i32 FUN_00697f40(const char *name);
  char pad0[0x57c];
  Unk699740Var *vars[0x104];
  i32 count;
};
extern const char g_str0086fb18[];
extern const char g_str0086fb14[];
extern const char g_str00859b14[];
extern const char g_str0086fbc8[];
extern const char *g_unk0099ac20[];
extern const char g_str0085cd2c[];

struct Named698350 {
  char *name;
  char *value;
  u8 constant;
};
struct Table698350 {
  Named698350 *items[0x15e];
  i32 count;
  char pad57c[0xa38 - 0x57c];
  char *pool;
  Named698350 *Find(const char *name);
};

static inline char *PoolCopy698b10(Table698350 *t, const char *s) {
  if (s == NULL) {
    return NULL;
  }
  size_t n = strlen(s);
  char *p = t->pool;
  t->pool += n + 1;
  memcpy(p, s, n + 1);
  return p;
}

// STUB: LEGOBATMAN 0x00698b10
void Unk699740Interp::addSymbol(const char *name, const char *value,
                                bool constant) {
  Table698350 *t = (Table698350 *)this;
  Named698350 *e = t->Find(name);
  if (e != NULL) {
    char *p = PoolCopy698b10(t, value);
    e->value = p;
    e->constant = constant;
    return;
  }
  char *nm = PoolCopy698b10(t, name);
  char *v = PoolCopy698b10(t, value);
  Named698350 *ne = (Named698350 *)(((u32)t->pool + 0xb) & 0xfffffff4);
  t->pool = (char *)ne + 0xc;
  Named698350 *slot;
  if (ne != NULL) {
    ne->name = nm;
    ne->value = v;
    ne->constant = constant;
    slot = ne;
  } else {
    slot = NULL;
  }
  t->items[t->count] = slot;
  t->count++;
}

// FUNCTION: LEGOBATMAN 0x00699740
void Unk699740Interp::Emit(Unk699740Out *out) {
  for (i32 i = 0; i < count; i++) {
    Unk699740Var *v = vars[i];
    if (v->type == 0x2002 && v->flag > 0) {
      const char *marker = getDefineMarker(*v);
      out->FUN_00699f20(g_str0086fb18);
      out->FUN_00699f20(marker);
      out->FUN_00699f20(g_str0086fb14);
      addSymbol(marker, 0, false);
      out->FUN_00699f20(g_unk0099ac20[v->index]);
      out->FUN_00699f20(g_str00859b14);
      out->FUN_00699f20(v->text);
      out->FUN_00699f20(g_str0086fbc8);
    }
  }
}

#include <stdio.h>

// FUNCTION: LEGOBATMAN 0x00699820
void Unk699740Interp::EmitDefines(Unk699740Out *out) {
  char buf[0x40];
  for (i32 i = 0; i < count; i++) {
    Unk699740Var *v = vars[i];
    if (v->type == 0x1004 && v->flag > 0) {
      if (v->id >= 0) {
        sprintf(buf, "[%d] ", v->id);
      } else if (v->id == -2) {
        sprintf(buf, "[%d] ", FUN_00697f40(v->text));
      } else {
        buf[0] = 0;
      }
      const char *marker = getDefineMarker(*v);
      out->FUN_00699f20(g_str0086fb18);
      out->FUN_00699f20(marker);
      out->FUN_00699f20(g_str0086fb14);
      addSymbol(marker, 0, false);
      out->FUN_00699f20(g_unk0099ac20[v->index]);
      out->FUN_00699f20(g_str00859b14);
      out->FUN_00699f20(v->text);
      out->FUN_00699f20(buf);
      if (v->kind != 1) {
        out->FUN_00699f20(g_str0085cd2c);
        out->FUN_00699f20(v->getSemanticString());
      }
      out->FUN_00699f20(g_str0086fbc8);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00699cc0
Unk699cc0 *Unk699cc0::Init(Unk699cc0Varip *buf, i32 size) {
  i32 s = size;
  i32 align = (s < 0x10) ? s : 0x10;
  u32 p = (buf->pos + align - 1) & ~(align - 1);
  buf->pos = p + s;
  buffer = p;
  capacity = s;
  length = 0;
  owns = 0;
  return this;
}

// FUNCTION: LEGOBATMAN 0x00699d00
ShaderCompilerBufferAllocator::~ShaderCompilerBufferAllocator() {
  if (buffer != NULL && owns_buffer) {
    free(buffer);
    buffer = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00699c90
ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(i32 size,
                                                             bool owns) {
  buffer = malloc(size);
  capacity = size;
  owns_buffer = owns;
  length = 0;
}

// FUNCTION: LEGOBATMAN 0x00699d20
char *ShaderCompilerBufferAllocator::CopyTerminated() {
  char *copy = new char[length + 1];
  memcpy(copy, buffer, length);
  copy[length] = 0;
  return copy;
}

// FUNCTION: LEGOBATMAN 0x00699d50
void ShaderCompilerBufferAllocator::Resize(i32 size) {
  char *memory = new char[size];
  i32 copied = length < size ? length : size;
  memcpy(memory, buffer, copied);
  delete[] (char *)buffer;
  buffer = memory;
  capacity = size;
  if (length > size) {
    length = size;
  }
}

// FUNCTION: LEGOBATMAN 0x00699da0
void ShaderCompilerBufferAllocator::AppendBytes(const char *source, i32 count) {
  if (length + count > capacity) {
    Resize((3 * (length + count)) / 2);
  }
  strncpy((char *)buffer + length, source, count);
  length += count;
}
