// nu2api/nu3d/unk_00594d70.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00594d70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00594d70(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern i32 g_unk00a946a0;
extern f32 g_unk00a946a4;
extern f32 *g_unk00a946a8;
extern f32 *g_unk00a946ac;
extern i32 g_unk00a946b0;
extern f32 g_unk00adf664;
extern f64 g_unk00858b40;
extern f32 g_unk00868768;
void Unk_00711090(i32 a);
i32 FUN_0073c990(f32 v);

struct SubParser00594dc0 {
  char pad0[0x90c];
  char *line;
  char *word;
};
struct SubEntry00594dc0 {
  f32 time;
  char *text;
};
struct SubPos00594dc0 {
  i32 v[3];
};
SubParser00594dc0 *_NuFParCreate(char *filename);
void FUN_006d3e40(SubParser00594dc0 *p, SubPos00594dc0 *pos);
void FUN_006d3e80(SubParser00594dc0 *p, SubPos00594dc0 *pos);
int _NuFParGetLine(SubParser00594dc0 *p);
int _NuFParGetWord(SubParser00594dc0 *p);
f32 _NuFParGetFloatRDP(SubParser00594dc0 *p);
void NuFParDestroy(SubParser00594dc0 *p);
int _NuStrICmp(const char *a, const char *b);
int _NuStrLen(const char *s);
int _NuStrCpy(char *dst, const char *src);
char *_NuStringTableGetByName(char *name);

// STUB: LEGOBATMAN 0x00594dc0
void _NuFmvInitSubtitles(char *filename, u8 **mem, SubEntry00594dc0 *buf) {
  SubPos00594dc0 pos;
  i32 from_strings;
  g_unk00a946a4 = 0.0f;
  from_strings = 0;
  g_unk00a946b0 = (i32)buf;
  g_unk00a946a0 = 0;
  if (filename != 0) {
    SubParser00594dc0 *p = _NuFParCreate(filename);
    if (p != 0) {
      FUN_006d3e40(p, &pos);
      _NuFParGetLine(p);
      if (*p->line != 0) {
        _NuFParGetWord(p);
        if (_NuStrICmp("FROMSTRINGS", p->word) == 0) {
          from_strings = 1;
        } else {
          FUN_006d3e80(p, &pos);
        }
      }
      SubEntry00594dc0 *e = buf - 1;
      _NuFParGetLine(p);
      while (*p->line != 0) {
        e->time = _NuFParGetFloatRDP(p);
        _NuFParGetWord(p);
        if (from_strings != 0) {
          e->text = _NuStringTableGetByName(p->word);
        } else {
          char *src = p->word;
          char *dst = (char *)*mem;
          *mem = (u8 *)(dst + _NuStrLen(src) + 1);
          _NuStrCpy(dst, src);
          e->text = dst;
        }
        _NuFParGetLine(p);
        g_unk00a946a0++;
        e--;
      }
      NuFParDestroy(p);
      i32 n = g_unk00a946a0;
      if (n != 0) {
        SubEntry00594dc0 *dst = (SubEntry00594dc0 *)(((i32)*mem + 3) & ~3);
        *mem = (u8 *)(((i32)*mem + 3 & ~3) + n * 8);
        g_unk00a946a8 = (f32 *)dst;
        SubEntry00594dc0 *src = buf;
        for (i32 i = n; i > 0; i--) {
          src--;
          dst->time = src->time;
          dst->text = src->text;
          dst++;
        }
        g_unk00a946ac = g_unk00a946a8;
      }
    }
  }
}

// STUB: LEGOBATMAN 0x00594f50
void FUN_00594f50(f32 dt) {
  if (g_unk00a946a0 == 0) {
    return;
  }
  Unk_00711090(g_unk00a946b0);
  if (dt > 0.0f) {
    g_unk00a946a4 += dt;
  } else {
    switch (FUN_0073c990(g_unk00adf664)) {
    case 0x19:
    case 0x1a:
      g_unk00a946a4 = (f32)(g_unk00a946a4 + g_unk00858b40);
      break;
    case 0x2b:
      g_unk00a946a4 = g_unk00868768;
      break;
    }
  }
  f32 *p = g_unk00a946ac;
  if (g_unk00a946a4 > *p) {
    f32 v = *p;
    f32 *end = g_unk00a946a8 + g_unk00a946a0 * 2;
    while (p < end && *p == v) {
      p += 2;
    }
    if (p < end && *p <= g_unk00a946a4) {
      g_unk00a946ac = p;
    }
  }
}
